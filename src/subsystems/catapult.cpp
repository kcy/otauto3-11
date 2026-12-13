// ============================================================================
// catapult.cpp: how firing and cocking work
// ----------------------------------------------------------------------------
// See include/catapult.h. "Stalled" below means the motors have slowed almost
// to a stop because the catapult is pushing against its end position.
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
  // Give the motors 300 ms to speed up, so "slow" really means "stalled"
  while (timer::system() - cockingStarted < 300) {
    wait(10, msec);
  }
  while (catapultMotors.velocity(rpm) > tuning::cockedStallRpm &&
         timer::system() - cockingStarted < (uint32_t)tuning::cockTimeoutMs) {
    wait(10, msec);
  }
  bool timedOut =
      timer::system() - cockingStarted >= (uint32_t)tuning::cockTimeoutMs;
  finishAndReport(timedOut ? "timeout" : "slow");
  return report.ms;
}

} // namespace catapult
