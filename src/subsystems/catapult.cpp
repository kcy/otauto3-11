// ============================================================================
// catapult.cpp: how firing and cocking work
// ----------------------------------------------------------------------------
// See include/catapult.h. "Cocked" means the motors have stopped moving
// because the catapult is pushing against its end stop.
//
// Every cock is measured and printed to the VEX terminal as one line:
//   cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
// ============================================================================
#include "vex.h"

namespace catapult {

namespace {
// When the current cock started pulling back (ms), and where the motors
// were then (degrees), so we can measure how far it pulled.
uint32_t cockingStarted = 0;
double cockStartPosition = 0;
const char *cockSource = "";
int releaseDegrees = 0; // set by a release, reported with the next cock

CockReport report;

// Start pulling back, and note where and when we started.
void startCocking(const char *source) {
  cockSource = source;
  cockStartPosition = catapultMotors.position(degrees);
  catapultMotors.spin(forward, 100, percent);
  cockingStarted = timer::system();
}

// Spin backward for `releaseMs` to release (fire), noting how far it turned.
void release(int releaseMs) {
  double before = catapultMotors.position(degrees);
  catapultMotors.spin(forward, -100, percent);
  wait(releaseMs, msec);
  releaseDegrees = fabs(catapultMotors.position(degrees) - before);
}

// Measure the cock that just finished (call it BEFORE stopping the motors,
// so the current is the current while pushing), print it, and stop.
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
  releaseDegrees = 0;

  if (report.number == 1) {
    printf("cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,"
           "currentMilliamps\n");
  }
  printf("cock,%d,%s,%d,%d,%d,%s,%d,%d\n", report.number, report.source,
         report.releaseDegrees, report.travelDegrees, report.ms,
         report.stoppedBy, report.motorTempC,
         (int)(report.currentAmps * 1000));
  fflush(stdout);
}
} // namespace

const CockReport &lastCock() { return report; }

bool armIsClear() {
  return armMotor.position(degrees) > tuning::armClearOfCatapult;
}

void fire() {
  release(tuning::fireReleaseMs);
  startCocking("fire");
  wait(300, msec); // give the motors time to speed up before checking speed
  while (catapultMotors.velocity(rpm) > 2) { // until it stalls (cocked)
    wait(10, msec);
  }
  finishAndReport("slow");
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

void releaseAndStartCocking(int releaseMs) {
  release(releaseMs);
  startCocking("shot");
}

int finishCocking() {
  // Give the motors 300 ms to get going before checking for "stopped"
  while (timer::system() - cockingStarted < 300) {
    wait(10, msec);
  }
  // Cocked = the motors have stopped moving: they have moved less than
  // cockStillDegrees in the last cockStillMs. Each time they move further
  // than that, start the count again from there.
  double lastMovedPosition = catapultMotors.position(degrees);
  uint32_t lastMovedTime = timer::system();
  while (true) {
    uint32_t now = timer::system();
    double position = catapultMotors.position(degrees);
    if (fabs(position - lastMovedPosition) >= tuning::cockStillDegrees) {
      lastMovedPosition = position; // still moving
      lastMovedTime = now;
    }
    if (now - lastMovedTime >= (uint32_t)tuning::cockStillMs) {
      finishAndReport("still"); // stopped against the end stop: cocked
      break;
    }
    if (now - cockingStarted >= (uint32_t)tuning::cockTimeoutMs) {
      finishAndReport("timeout");
      break;
    }
    wait(10, msec);
  }
  return report.ms;
}

} // namespace catapult
