// ============================================================================
// catapult.cpp: how firing and cocking work
// ----------------------------------------------------------------------------
// See include/catapult.h. "Stalled" below means the motors have slowed almost
// to a stop because the catapult is pushing against its end position.
// ============================================================================
#include "vex.h"

namespace catapult {

namespace {
// When the last releaseAndStartCocking() started pulling back (ms).
uint32_t lastCockingStarted = 0;
} // namespace

bool armIsClear() {
  return armMotor.position(degrees) > tuning::armClearOfCatapult;
}

void fire() {
  catapultMotors.spin(forward, -100, percent); // release: fires
  wait(tuning::fireReleaseMs, msec);
  catapultMotors.spin(forward, 100, percent); // pull back
  wait(300, msec); // give the motors time to speed up before checking speed
  while (catapultMotors.velocity(rpm) > 2) {   // until it stalls (cocked)
    wait(10, msec);
  }
  catapultMotors.stop();
}

void fireIfArmClear() {
  if (!armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return;
  }
  fire();
}

void cock() {
  catapultMotors.spin(forward, 100, percent);
  finishCocking(timer::system());
}

uint32_t releaseAndStartCocking(int releaseMs) {
  catapultMotors.spin(forward, -100, percent); // release: fires
  wait(releaseMs, msec);
  catapultMotors.spin(forward, 100, percent); // start pulling back
  lastCockingStarted = timer::system();
  return lastCockingStarted;
}

int finishCocking() { return finishCocking(lastCockingStarted); }

int finishCocking(uint32_t cockingStarted) {
  // Give the motors 300 ms to speed up, so "slow" really means "stalled"
  while (timer::system() - cockingStarted < 300) {
    wait(10, msec);
  }
  while (catapultMotors.velocity(rpm) > tuning::cockedStallRpm &&
         timer::system() - cockingStarted < (uint32_t)tuning::cockTimeoutMs) {
    wait(10, msec);
  }
  catapultMotors.stop();
  return timer::system() - cockingStarted;
}

} // namespace catapult
