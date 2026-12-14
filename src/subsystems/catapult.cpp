// ============================================================================
// catapult.cpp: how firing and cocking work
// ----------------------------------------------------------------------------
// See include/catapult.h. "Cocked" means the motors have stopped moving
// because the catapult is pushing against its end stop.
//
// How far it cocks is set by tuning::cockPercent (100 = to the end stop).
//
// Cocking is watched by a small background loop (cockWatcher), so the motors
// stop THE MOMENT the catapult is cocked, even while a routine is busy doing
// something else, like driving back to the Load Zone. Pushing against the end
// stop for longer only heats the motors and wears the ratchet.
//
// Every cock is measured and printed to the VEX terminal as one line:
//   cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,
//        currentMilliamps,loadDeg,afterLoadDeg
// followed by two "profile" lines: the motor current (mA) and speed (rpm)
// every 50 degrees of travel. They show where the motors stop turning freely
// (slack) and start stretching the rubber bands: loadDeg is our guess at that
// point, the first time the current reaches tuning::cockLoadAmps, and
// afterLoadDeg is the travel after it. This is measuring only: it does not
// change how far the catapult cocks.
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
// How far it has been pulled back since the last release, and how far this
// cock should go (0 = all the way to the end stop).
double travelSinceRelease = 0;
double targetTravel = 0;

// Measuring where the bands start loading (see the top of this file)
const int profileStep = 50; // degrees between profile samples
const int profileMax = 32;  // samples (32 x 50 = 1600 degrees, more than a cock)
int profileMilliamps[profileMax];
int profileRpm[profileMax];
int profileCount = 0;
double loadStartTravel = -1; // -1 = the current never reached cockLoadAmps

CockReport report;

// Measure the cock that just finished (BEFORE stopping the motors, so the
// current is the current while pushing), stop the motors, and print it.
void finishAndReport(const char *stoppedBy) {
  report.number++;
  report.source = cockSource;
  report.releaseDegrees = releaseDegrees;
  report.travelDegrees =
      fabs(catapultMotors.position(degrees) - cockStartPosition);
  report.ms = timer::system() - cockingStarted;
  report.stoppedBy = stoppedBy;
  double leftTemp = catapultLeft.temperature(temperatureUnits::celsius);
  double rightTemp = catapultRight.temperature(temperatureUnits::celsius);
  report.motorTempC = leftTemp > rightTemp ? leftTemp : rightTemp;
  report.currentAmps = catapultMotors.current(amp);
  catapultMotors.stop();
  travelSinceRelease += report.travelDegrees;
  releaseDegrees = 0;
  cocking = false;

  report.loadDegrees = loadStartTravel < 0 ? -1 : (int)loadStartTravel;
  report.afterLoadDegrees =
      loadStartTravel < 0 ? -1 : report.travelDegrees - report.loadDegrees;

  if (report.number == 1) {
    printf("cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,"
           "currentMilliamps,loadDeg,afterLoadDeg\n");
  }
  printf("cock,%d,%s,%d,%d,%d,%s,%d,%d,%d,%d\n", report.number, report.source,
         report.releaseDegrees, report.travelDegrees, report.ms,
         report.stoppedBy, report.motorTempC,
         (int)(report.currentAmps * 1000), report.loadDegrees,
         report.afterLoadDegrees);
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
}

// The background loop: every 10 ms, if a cock is in progress, check whether
// the catapult has pulled back far enough (cockPercent), stopped moving
// (cocked to the end stop) or run out of time.
int cockWatcher() {
  while (true) {
    if (cocking) {
      uint32_t now = timer::system();
      double position = catapultMotors.position(degrees);

      // Measuring only: the profile, and where the bands start loading. (The
      // first 300 ms are skipped, because getting the motors up to speed
      // draws a lot of current too.)
      double travel = fabs(position - cockStartPosition);
      double amps = catapultMotors.current(amp);
      while (profileCount < profileMax &&
             travel >= profileCount * profileStep) {
        profileMilliamps[profileCount] = amps * 1000;
        profileRpm[profileCount] = fabs(catapultMotors.velocity(rpm));
        profileCount++;
      }
      if (loadStartTravel < 0 && now - cockingStarted >= 300 &&
          amps >= tuning::cockLoadAmps) {
        loadStartTravel = travel;
      }

      // A partial cock (cockPercent below 100) stops once it is far enough
      if (targetTravel > 0 &&
          fabs(position - cockStartPosition) >= targetTravel) {
        finishAndReport("partial");
      } else if (now - cockingStarted >= 300) {
        // (the motors get 300 ms to get going before checking for "stopped")
        // Cocked = moved less than cockStillDegrees in the last cockStillMs.
        // Each time they move further than that, start the count again.
        if (fabs(position - lastMovedPosition) >= tuning::cockStillDegrees) {
          lastMovedPosition = position; // still moving
          lastMovedTime = now;
        }
        if (now - lastMovedTime >= (uint32_t)tuning::cockStillMs) {
          finishAndReport("still"); // stopped against the end stop: cocked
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
void startCocking(const char *source) {
  static vex::task watcher(cockWatcher); // started the first time we get here
  cockSource = source;
  profileCount = 0;
  loadStartTravel = -1;
  cockStartPosition = catapultMotors.position(degrees);
  lastMovedPosition = cockStartPosition;
  cockingStarted = timer::system();
  lastMovedTime = cockingStarted;

  targetTravel = 0; // 0 = all the way to the end stop
  if (tuning::cockPercent < 100) {
    int pct = tuning::cockPercent < 0 ? 0 : tuning::cockPercent;
    targetTravel =
        tuning::fullCockDegrees * pct / 100.0 - travelSinceRelease;
    if (targetTravel <= 0) {
      finishAndReport("already"); // already pulled back that far
      return;
    }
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
  startCocking("startup");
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
