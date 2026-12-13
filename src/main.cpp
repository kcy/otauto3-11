// ============================================================================
// main.cpp: where the program starts
// ----------------------------------------------------------------------------
// Team 86000A, VEX IQ (2nd gen), Level Up season.
// Original competition code by Shen Qiang ("Mr. No-Rush"); reorganized so
// students can read it and build new automation one piece at a time.
//
// What happens when the program starts:
//   1. Set up the PID gains and motor brake modes.
//   2. Set the heading to 0 (keep the robot still and square at startup).
//   3. Show the mode menu on the brain screen.
//   4. Home the arm and catapult (move them to their starting positions).
//   5. Run the chosen mode. Modes never return.
//
// Where to find things: see "Code layout" in README.md.
// ============================================================================
#include "vex.h"

namespace {

// Move the arm and catapult to their starting positions:
//   - nudge the arm up so the catapult can move freely
//   - cock the catapult (pull it back until it stops)
//   - lower the arm until it stops, then call that position 0 degrees
// Each step gives up after 2 s, so a disconnected motor can't freeze startup.
void homeMechanisms() {
  touchLED.setColor(green);
  armMotor.spin(forward, 100, percent);
  wait(0.2, sec);
  armMotor.stop();

  catapultMotors.spin(forward, 100, percent);
  wait(0.3, sec);
  Brain.Timer.reset();
  while (catapultMotors.velocity(rpm) > 3 && Brain.Timer.value() < 2.0) {
    wait(10, msec);
  }
  catapultMotors.stop();

  armMotor.spin(forward, -100, percent);
  wait(0.2, sec);
  Brain.Timer.reset();
  while (armMotor.velocity(rpm) < -2 && Brain.Timer.value() < 2.0) {
    wait(10, msec);
  }
  armMotor.stop();
  wait(0.5, sec);
  armMotor.setPosition(0, degrees);
}

} // namespace

int main() {
  // 1. PID gains (see tuning.h) and brake modes
  drive::setHeadingPid(tuning::headingKp, tuning::headingKi,
                       tuning::headingKd);
  drive::setTurnPid(tuning::turnKp, tuning::turnKi, tuning::turnKd,
                    tuning::turnKf);
  armMotor.setBrake(brake);
  leftDrive.setBrake(brake);
  rightDrive.setBrake(brake);
  catapultLeft.setBrake(brake);
  catapultRight.setBrake(brake);
  Brain.playNote(6, 6, 300);

  // 2. Heading = 0. (Inertial calibration is off: it takes a few seconds and
  //    the robot must not move during it. To turn it on, add:
  //    BrainInertial.calibrate(); while (BrainInertial.isCalibrating()) wait(1, msec);)
  BrainInertial.setRotation(0, degrees);

  // 3. Pick a mode before anything moves
  currentMode = chooseModeOnScreen();
  Brain.playNote(6, 5, 300);

  // Say hello on the VEX terminal, so you can check that printing from the
  // brain reaches the computer (see "Checking the VEX terminal" in README.md)
  printf("86000A v2 started: %s mode\n",
         currentMode == Mode::Starter      ? "Starter"
         : currentMode == Mode::SemiAuto   ? "Semi-Auto"
         : currentMode == Mode::Automation ? "Automation"
                                           : "Teach");
  fflush(stdout);

  // 4. Home the mechanisms
  homeMechanisms();

  // 5. Run the mode (never returns)
  if (currentMode == Mode::Automation) {
    legacy::runAutomationMode();
  } else {
    runDriverMode();
  }
}
