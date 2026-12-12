// ============================================================================
// driver_modes.cpp: Starter Mode and Semi-Auto Mode controls
// ----------------------------------------------------------------------------
// Both modes share the same buttons, except (Semi-Auto only):
//   F Up  runs a shuttle trip instead of just firing
//   E Up  fires in place instead of being a stop button
//
// Three loops run at the same time:
//   driveTask      joystick driving
//   armTask        arm buttons (R Up / R Down) and the brain screen
//   runDriverMode  everything else (conveyor, catapult, trips, stop)
// The arm has its own loop so it can move while the catapult is busy.
// ============================================================================
#include "vex.h"

namespace {

bool isSemiAuto() { return currentMode == Mode::SemiAuto; }

// Stop all motors and end the program.
void stopEverything() {
  leftDrive.stop();
  rightDrive.stop();
  intakeMotor.stop();
  catapultMotors.stop();
  armMotor.stop();
  Brain.programStop();
}

// Joystick driving, unless a routine is driving.
int driveTask() {
  while (1) {
    if (drive::autoDriving == false) {
      drive::driverControl(false);
    }
    wait(10, msec);
  }
  return 0;
}

// Arm buttons, plus the brain screen.
//   R Up          arm up to L4 (the top) and stay there
//   R Down tap    arm all the way down
//   R Down hold   (0.5 s) arm to firing height, from above or below
int armTask() {
  while (1) {
    wait(30, msec);
    screen::drawStatus();

    if (Controller.ButtonRUp.pressing()) {
      while (Controller.ButtonRUp.pressing()) {
        wait(10, msec);
      }
      arm::raiseToL4();
      armMotor.stop(hold);
    } else if (Controller.ButtonRDown.pressing()) {
      uint32_t start = timer::system();
      bool held = false;
      while (Controller.ButtonRDown.pressing()) {
        if (!held && timer::system() - start >= 500) {
          held = true;
          arm::startMovingToFiringHeight();
        }
        wait(10, msec);
      }
      if (!held) {
        arm::lower(tuning::armDownStallRpm);
      }
    }
  }
}

// One pass over the conveyor, catapult and stop buttons. Each action
// finishes before the next button is read.
void checkButtons() {
  // L Up: conveyor forward (starts when the button is released)
  // L Down: conveyor in reverse while held
  if (Controller.ButtonLUp.pressing()) {
    while (Controller.ButtonLUp.pressing()) {
      wait(10, msec);
    }
    intake::start();
  } else if (Controller.ButtonLDown.pressing()) {
    while (Controller.ButtonLDown.pressing()) {
      intake::reverse();
      wait(10, msec);
    }
    intake::stop();
  }

  // Semi-Auto only: E Up fires in place (no driving), then re-cocks.
  if (isSemiAuto() && Controller.ButtonEUp.pressing()) {
    catapult::fireIfArmClear();
    while (Controller.ButtonEUp.pressing()) {
      wait(10, msec);
    }
  }

  // Held for 0.5 s: stop everything. Starter: E Up or E Down.
  // Semi-Auto: E Down only (E Up fires).
  bool stopUp = !isSemiAuto() && Controller.ButtonEUp.pressing();
  if (stopUp || Controller.ButtonEDown.pressing()) {
    uint32_t start = timer::system();
    while ((!isSemiAuto() && Controller.ButtonEUp.pressing()) ||
           Controller.ButtonEDown.pressing()) {
      if (timer::system() - start >= 500) {
        stopEverything();
      }
      wait(10, msec);
    }
  }

  // F Up: Starter fires (if the arm is clear); Semi-Auto runs a shuttle trip.
  if (Controller.ButtonFUp.pressing()) {
    if (isSemiAuto()) {
      shuttleTrip();
    } else {
      catapult::fireIfArmClear();
    }
    while (Controller.ButtonFUp.pressing()) {
      wait(10, msec);
    }
  }

  // F Down or R3 (click the right joystick): cock the catapult
  if (Controller.ButtonFDown.pressing() || Controller.ButtonR3.pressing()) {
    catapult::cock();
    while (Controller.ButtonFDown.pressing() ||
           Controller.ButtonR3.pressing()) {
      wait(10, msec);
    }
  }
}

} // namespace

void runDriverMode() {
  vex::task drivingLoop(driveTask);
  vex::task armLoop(armTask);
  while (1) {
    arm::updateBrakeMode();
    checkButtons();
    wait(10, msec);
  }
}
