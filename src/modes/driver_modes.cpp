// ============================================================================
// driver_modes.cpp: Starter, Semi-Auto and Teach Mode controls
// ----------------------------------------------------------------------------
// The button maps below read like the controls tables in README.md. To change
// what a button does, change its line here.
//
// Four loops run at the same time, so one slow job doesn't freeze the rest:
//   driveTask      joystick driving (pauses while a routine drives)
//   armTask        arm buttons, so the arm can move while the catapult works
//   screenTask     the brain screen (arrow buttons switch pages)
//   runDriverMode  all other buttons; a routine runs here until it finishes
// Teach Mode adds a fifth, teach::recorderTask, which takes the snapshots.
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
  // L3 (click the left joystick): the L4 placement sequence, one step at a
  // time. Tap = run the next step; hold 1 s = back to step 1.
  tapOrHold(Controller.ButtonL3, 1000, l4NextStep, l4BackToStep1);
  // The old momentum shot used to be on L3, to compare with the bar shot.
  // To put it back, delete the line above and remove the // below.
  // onPress(Controller.ButtonL3, momentumTrip);
  onPress(Controller.ButtonEUp, catapult::fireIfArmClear);
  onHold(Controller.ButtonEDown, 500, stopEverything);
}

// Teach Mode: the Semi-Auto buttons, except that E Up and F Down record and
// replay (so there is no fire or cock button here; R3 still cocks).
void teachButtons() {
  onPress(Controller.ButtonLUp, intake::start);                     // conveyor on
  whileHeld(Controller.ButtonLDown, intake::reverse, intake::stop); // conveyor reverse
  onPress(Controller.ButtonR3, catapult::cock); // click the right joystick
  onPress(Controller.ButtonFUp, barTrip); // same routine as Semi-Auto
  onHold(Controller.ButtonEDown, 500, stopEverything);

  // E Up: tap = start / stop recording; hold 1 s = delete the last segment
  tapOrHold(Controller.ButtonEUp, 1000, teach::startOrStopRecording,
            teach::deleteLastSegment);
  // F Down: tap = replay the last segment; hold 1 s = replay all of them
  tapOrHold(Controller.ButtonFDown, 1000, teach::replayLastSegment,
            teach::replayAllSegments);
  // Touch LED: print the segments to the VEX terminal
  teach::printWhenTouched();
}

// Arm buttons (same in every mode here). They have their own loop: see armTask.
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
    screen::update(); // the brain's arrows switch pages
    wait(30, msec);
  }
  return 0;
}

} // namespace

void runDriverMode() {
  vex::task drivingLoop(driveTask);
  vex::task armLoop(armTask);
  vex::task screenLoop(screenTask);
  if (currentMode == Mode::Teach) {
    vex::task recorderLoop(teach::recorderTask);
    touchLED.setColor(green);
  }
  while (1) {
    arm::updateBrakeMode();
    if (currentMode == Mode::SemiAuto) {
      semiAutoButtons();
    } else if (currentMode == Mode::Teach) {
      teachButtons();
    } else {
      starterButtons();
    }
    wait(10, msec);
  }
}
