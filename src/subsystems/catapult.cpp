// ============================================================================
// catapult.cpp: how firing and cocking work
// ----------------------------------------------------------------------------
// See include/catapult.h. The catapult is a ratchet: spinning the motors
// forward pulls it back (cocks it); spinning them backward moves a lever that
// releases it all at once (fires it).
//
// How far it cocks: tuning::cockFromStretch picks one of two ways.
//   STRETCH (stretchTargetReached): count from where the bands start loading
//   TRAVEL  (travelTargetReached):  count from where the cock started
// Either way, 100% means "pull until it stops against the end stop".
//
// Cocking is watched by a small background loop (cockWatcher), so the motors
// stop THE MOMENT the catapult is cocked, even while a routine is busy doing
// something else, like driving back to the Load Zone. Pushing against the end
// stop for longer only heats the motors and wears the ratchet.
//
// Every cock is measured and printed to the VEX terminal as one line:
//   cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,
//        currentMilliamps,loadDeg,afterLoadDeg,batteryMv
// followed by two "profile" lines: the motor current (mA) and speed (rpm)
// every 50 degrees of travel. loadDeg is where the motors slowed down (the
// bands started loading) and afterLoadDeg is how far they turned after it.
// ============================================================================
#include "vex.h"

namespace catapult {

namespace {
// The cock in progress (only meaningful while `cocking` is true).
bool cocking = false;          // true from startCocking() until it is cocked
uint32_t cockingStarted = 0;   // when it started pulling back (ms)
double cockStartPosition = 0;  // motor position then (degrees)
double lastMovedPosition = 0;  // for the "stopped moving" check
uint32_t lastMovedTime = 0;
const char *cockSource = "";
int releaseDegrees = 0; // set by a release, reported with the next cock

// TRAVEL: how far it has been pulled back since the last release, and how
// far this cock should go (0 = all the way to the end stop).
double travelSinceRelease = 0;
double targetTravel = 0;

// STRETCH: how far the bands have been stretched since the last release, and
// how far this cock should stretch them (0 = all the way to the end stop).
// atEndStop is true once a cock has stopped against the end stop.
double stretchSinceRelease = 0;
bool atEndStop = false;
double targetStretch = 0;
// While cocking: the fastest speed so far, and where the bands started
// loading (-1 = not yet). stretchAtStart is the stretch from earlier cocks
// (for an F Down after a cock that was cut short).
double fastestRpm = 0;
int slowChecks = 0;
double loadStartTravel = -1;
double stretchAtStart = 0;

// The profile printed after each cock line
const int profileStep = 50; // degrees between profile samples
const int profileMax = 32;  // samples (32 x 50 = 1600 degrees, more than a cock)
int profileMilliamps[profileMax];
int profileRpm[profileMax];
int profileCount = 0;

CockReport report;

// How far the bands are stretched right now (0 until they start loading).
double stretchNow(double travel) {
  if (loadStartTravel < 0) {
    return 0;
  }
  return stretchAtStart + travel - loadStartTravel;
}

bool isShort(const char *stoppedBy) { return strcmp(stoppedBy, "short") == 0; }
bool isStill(const char *stoppedBy) { return strcmp(stoppedBy, "still") == 0; }

// Measure the cock that just finished (BEFORE stopping the motors, so the
// current is the current while pushing), stop the motors, and print it.
void finishAndReport(const char *stoppedBy) {
  double travel = fabs(catapultMotors.position(degrees) - cockStartPosition);
  report.number++;
  report.source = cockSource;
  report.releaseDegrees = releaseDegrees;
  report.travelDegrees = travel;
  report.ms = timer::system() - cockingStarted;
  report.stoppedBy = stoppedBy;
  double leftTemp = catapultLeft.temperature(temperatureUnits::celsius);
  double rightTemp = catapultRight.temperature(temperatureUnits::celsius);
  report.motorTempC = leftTemp > rightTemp ? leftTemp : rightTemp;
  report.currentAmps = catapultMotors.current(amp);
  report.batteryMillivolts = Brain.Battery.voltage(volt) * 1000;
  report.loadDegrees = loadStartTravel < 0 ? -1 : (int)loadStartTravel;
  report.afterLoadDegrees = loadStartTravel < 0 ? -1 : (int)stretchNow(travel);
  catapultMotors.stop();
  cocking = false;

  // Remember how far it is cocked, for an F Down that comes next
  travelSinceRelease += travel;
  if (isStill(stoppedBy)) {
    atEndStop = true; // as far as it goes
  }
  if (loadStartTravel >= 0) {
    stretchSinceRelease = stretchNow(travel);
  }
  releaseDegrees = 0;

  if (report.number == 1) {
    printf("cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,"
           "currentMilliamps,loadDeg,afterLoadDeg,batteryMv\n");
  }
  printf("cock,%d,%s,%d,%d,%d,%s,%d,%d,%d,%d,%d\n", report.number,
         report.source, report.releaseDegrees, report.travelDegrees,
         report.ms, report.stoppedBy, report.motorTempC,
         (int)(report.currentAmps * 1000), report.loadDegrees,
         report.afterLoadDegrees, report.batteryMillivolts);
  // The profile lines: one value every 50 degrees of travel (0, 50, 100...)
  if (profileCount > 0) {
    printf("cockmA,%d", report.number);
    for (int i = 0; i < profileCount; i++) {
      printf(",%d", profileMilliamps[i]);
    }
    printf("\ncockrpm,%d", report.number);
    for (int i = 0; i < profileCount; i++) {
      printf(",%d", profileRpm[i]);
    }
    printf("\n");
  }
  fflush(stdout);

  if (isShort(stoppedBy)) {
    Brain.playNote(3, 1, 200); // low beep: this shot will be weak
  }
}

// Spot where the bands start loading: the motors slow down below
// cockLoadSpeedFraction of their fastest speed so far in this cock (two
// checks in a row, so one odd reading doesn't count). The first 300 ms are
// skipped, because the motors are still getting up to speed.
void watchForLoad(uint32_t now, double travel, double rpm) {
  if (rpm > fastestRpm) {
    fastestRpm = rpm;
  }
  if (loadStartTravel >= 0 || now - cockingStarted < 300) {
    return; // already found, or too early to tell
  }
  if (rpm < fastestRpm * tuning::cockLoadSpeedFraction) {
    slowChecks++;
    if (slowChecks >= 2) {
      loadStartTravel = travel;
    }
  } else {
    slowChecks = 0;
  }
}

// TRAVEL (the earlier way): far enough from where this cock started?
bool travelTargetReached(double travel) {
  return targetTravel > 0 && travel >= targetTravel;
}

// STRETCH (the new way): far enough from where the bands started loading?
// Until the load point is found this is never true, so if it is never found
// the cock simply goes on to the end stop (full).
bool stretchTargetReached(double travel) {
  return targetStretch > 0 && loadStartTravel >= 0 &&
         stretchNow(travel) >= targetStretch;
}

// The background loop: every 10 ms, if a cock is in progress, check whether
// the catapult has pulled back far enough, stopped moving (cocked to the end
// stop) or run out of time.
int cockWatcher() {
  while (true) {
    if (cocking) {
      uint32_t now = timer::system();
      double position = catapultMotors.position(degrees);
      double travel = fabs(position - cockStartPosition);
      double speed = fabs(catapultMotors.velocity(rpm));

      // Profile for the log
      while (profileCount < profileMax &&
             travel >= profileCount * profileStep) {
        profileMilliamps[profileCount] = catapultMotors.current(amp) * 1000;
        profileRpm[profileCount] = speed;
        profileCount++;
      }
      watchForLoad(now, travel, speed); // (in both ways: for the log)

      if (tuning::cockFromStretch && stretchTargetReached(travel)) {
        finishAndReport("stretch");
      } else if (!tuning::cockFromStretch && travelTargetReached(travel)) {
        finishAndReport("partial");
      } else if (now - cockingStarted >= 300) {
        // (the motors get 300 ms to get going before checking for "stopped")
        // Stopped = moved less than cockStillDegrees in the last cockStillMs.
        // Each time they move further than that, start the count again.
        if (fabs(position - lastMovedPosition) >= tuning::cockStillDegrees) {
          lastMovedPosition = position; // still moving
          lastMovedTime = now;
        }
        if (now - lastMovedTime >= (uint32_t)tuning::cockStillMs) {
          // It can't pull any further. Usually that's the end stop (cocked).
          // In STRETCH, well before the target it means the motors are too
          // weak to get there (low battery?). We only trust "how far
          // stretched" if there was real slack first (200 degrees or more),
          // or this cock carries on from an earlier one. If the catapult was
          // already cocked (at startup, say), the motors slow down right
          // away and the load point means nothing: that's just "still".
          bool loadPointTrusted = loadStartTravel >= 200 || stretchAtStart > 0;
          bool wellShort = tuning::cockFromStretch && targetStretch > 0 &&
                           loadPointTrusted &&
                           stretchNow(travel) <
                               targetStretch - tuning::cockShortDegrees;
          finishAndReport(wellShort ? "short" : "still");
        } else if (now - cockingStarted >= (uint32_t)tuning::cockTimeoutMs) {
          finishAndReport("timeout");
        }
      } else {
        lastMovedPosition = position;
        lastMovedTime = now;
      }
    }
    wait(10, msec);
  }
  return 0;
}

// Start pulling back. The background loop stops the motors when it's cocked.
// full = true: ignore the percent settings and pull to the end stop (100%).
void startCocking(const char *source, bool full = false) {
  static vex::task watcher(cockWatcher); // started the first time we get here
  cockSource = source;
  profileCount = 0;
  fastestRpm = 0;
  slowChecks = 0;
  loadStartTravel = -1;
  stretchAtStart = 0;
  cockStartPosition = catapultMotors.position(degrees);
  lastMovedPosition = cockStartPosition;
  cockingStarted = timer::system();
  lastMovedTime = cockingStarted;

  // How far to cock, in percent (100 = all the way to the end stop)
  int travelPercent = full ? 100 : tuning::cockPercent;
  int stretchPercent = full ? 100 : tuning::cockStretchPercent;
  if (travelPercent < 0) travelPercent = 0;
  if (stretchPercent < 0) stretchPercent = 0;

  // TRAVEL target (0 = all the way to the end stop)
  targetTravel = 0;
  if (travelPercent < 100) {
    targetTravel = tuning::fullCockDegrees * travelPercent / 100.0 - travelSinceRelease;
  }
  // STRETCH target (0 = all the way to the end stop)
  targetStretch = 0;
  if (stretchPercent < 100) {
    targetStretch = tuning::fullStretchDegrees * stretchPercent / 100.0;
  }

  // Already cocked that far? (an F Down after a full or partial cock)
  if (tuning::cockFromStretch) {
    if (targetStretch > 0 &&
        (atEndStop || stretchSinceRelease >= targetStretch)) {
      finishAndReport("already");
      return;
    }
    if (stretchSinceRelease > 0) {
      // The bands are already loaded from an earlier cock that stopped
      // early: there is no slack left, so count from right here.
      loadStartTravel = 0;
      stretchAtStart = stretchSinceRelease;
    }
  } else if (travelPercent < 100 && targetTravel <= 0) {
    finishAndReport("already");
    return;
  }

  catapultMotors.spin(forward, 100, percent);
  cocking = true;
}

// Spin backward for `releaseMs` to release (fire), noting how far it turned.
void release(int releaseMs) {
  cocking = false; // a release always wins over an unfinished cock
  double before = catapultMotors.position(degrees);
  catapultMotors.spin(forward, -100, percent);
  wait(releaseMs, msec);
  releaseDegrees = fabs(catapultMotors.position(degrees) - before);
  travelSinceRelease = 0; // the catapult is down again
  stretchSinceRelease = 0;
  atEndStop = false;
}
} // namespace

const CockReport &lastCock() { return report; }

bool armIsClear() {
  return armMotor.position(degrees) > tuning::armClearOfCatapult;
}

void fire() {
  release(tuning::fireReleaseMs);
  startCocking("fire");
  finishCocking();
}

void fireIfArmClear() {
  if (!armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return;
  }
  fire();
}

void cock() {
  startCocking("button");
  finishCocking();
}

void cockAtStartup() {
  // Always full at startup: the arm can only settle into its starting spot
  // when the catapult is pulled all the way back.
  startCocking("startup", true);
  finishCocking();
}

void releaseAndStartCocking(int releaseMs) {
  release(releaseMs);
  startCocking("shot");
}

int finishCocking() {
  // The background loop does the work; just wait until it says "done"
  while (cocking) {
    wait(10, msec);
  }
  return report.ms;
}

} // namespace catapult
