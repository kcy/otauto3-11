// ============================================================================
// arm.cpp: how the arm moves
// ----------------------------------------------------------------------------
// See include/arm.h.
// ============================================================================
#include "vex.h"

namespace arm {

void raiseToL4() {
  armMotor.spin(forward, 100, percent);
  // First wait until it is well on its way up...
  while (armMotor.position(degrees) < tuning::armL4Reached) {
    wait(10, msec);
  }
  // ...then until it slows down at the top. On the way, once it is past
  // armL4SlowFrom, switch to the gentler armL4SlowSpeed (see tuning.h).
  bool slowed = false;
  while (armMotor.velocity(rpm) > tuning::armL4SettledRpm) {
    if (!slowed && armMotor.position(degrees) >= tuning::armL4SlowFrom) {
      armMotor.spin(forward, tuning::armL4SlowSpeed, percent);
      slowed = true;
    }
    wait(10, msec);
  }
  wait(100, msec);
}

void raiseToL4AndHold() {
  raiseToL4();
  armMotor.stop(hold);
}

void lower() {
  armMotor.spin(forward, -100, percent);
  wait(400, msec); // give it time to start moving before checking its speed
  uint32_t start = timer::system();
  while (fabs(armMotor.velocity(rpm)) > tuning::armDownStallRpm &&
         timer::system() - start < 2000) {
    wait(10, msec);
  }
  armMotor.setVelocity(0, percent);
}

void startMovingToFiringHeight() {
  armMotor.setVelocity(100, percent);
  armMotor.spinToPosition(tuning::armFiringHeight, degrees, false);
}

void updateBrakeMode() {
  if (armMotor.position(degrees) < tuning::armHoldAbove) {
    armMotor.setBrake(brake);
  } else {
    armMotor.setBrake(hold);
  }
}

} // namespace arm
