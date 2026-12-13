// ============================================================================
// driver_modes.cpp: Starter Mode and Semi-Auto Mode controls
// ----------------------------------------------------------------------------
// The button maps below read like the controls tables in README.md. To change
// what a button does, change its line here.
//
// Four loops run at the same time, so one slow job doesn't freeze the rest:
//   driveTask      joystick driving (pauses while a routine drives)
//   armTask        arm buttons, so the arm can move while the catapult works
//   screenTask     the brain screen (arrow buttons switch pages)
//   runDriverMode  all other buttons; a routine runs here until it finishes
// ============================================================================
#include "vex.h"

namespace {

// Stop all motors and end the program.
void stopEverything() {
  leftDrive.stop();
  rightDrive.stop();
  intakeMotor.stop();
  catapultMotors.stop();
  armMotor.stop();
  Brain.programStop();
}

// ---------------------------------------------------------------------------
// Button maps
// ---------------------------------------------------------------------------

// Buttons that work the same in Starter and Semi-Auto.
void sharedButtons() {
  onPress(Controller.ButtonLUp, intake::start);                     // conveyor on
  whileHeld(Controller.ButtonLDown, intake::reverse, intake::stop); // conveyor reverse
  onPress(Controller.ButtonFDown, catapult::cock);
  onPress(Controller.ButtonR3, catapult::cock); // click the right joystick
}

void starterButtons() {
  sharedButtons();
  onPress(Controller.ButtonFUp, catapult::fireIfArmClear);
  onHold(Controller.ButtonEUp, 500, stopEverything);
  onHold(Controller.ButtonEDown, 500, stopEverything);
}

void semiAutoButtons() {
  sharedButtons();
  onPress(Controller.ButtonFUp, barTrip); // routine: bar shot, then back to the Load Zone
  // The old momentum shot, to compare with the bar shot. To try it, remove
  // the // at the start of the next line (L3 = click the left joystick):
  // onPress(Controller.ButtonL3, momentumTrip);
  onPress(Controller.ButtonEUp, catapult::fireIfArmClear);
  onHold(Controller.ButtonEDown, 500, stopEverything);
}

// Arm buttons (same in both modes). They have their own loop: see armTask.
void armButtons() {
  onPress(Controller.ButtonRUp, arm::raiseToL4AndHold);
  // R Down: tap = all the way down; hold 0.5 s = firing height
  tapOrHold(Controller.ButtonRDown, 500, arm::lower,
            arm::startMovingToFiringHeight);
}

// ---------------------------------------------------------------------------
// The loops
// ---------------------------------------------------------------------------

int driveTask() {
  while (1) {
    if (!drive::autoDriving) {
      drive::driverControl(false); // false = no wall-run assist
    }
    wait(10, msec);
  }
  return 0;
}

int armTask() {
  while (1) {
    // The arm buttons pause while a routine is driving, so the arm can't be
    // lowered into the catapult's path in the middle of a shot.
    if (!drive::autoDriving) {
      armButtons();
    }
    wait(10, msec);
  }
  return 0;
}

int screenTask() {
  while (1) {
    screen::update(); // arrows switch between status and last-shot pages
    wait(30, msec);
  }
  return 0;
}

} // namespace

void runDriverMode() {
  vex::task drivingLoop(driveTask);
  vex::task armLoop(armTask);
  vex::task screenLoop(screenTask);
  while (1) {
    arm::updateBrakeMode();
    if (currentMode == Mode::SemiAuto) {
      semiAutoButtons();
    } else {
      starterButtons();
    }
    wait(10, msec);
  }
}
