// ============================================================================
// arm.cpp: how the arm moves
// ----------------------------------------------------------------------------
// See include/arm.h.
// ============================================================================
#include "vex.h"

namespace arm {

namespace {
// The last arm command given (see arm.h), until Teach Mode takes it
int newCommand = noCommand;
// A command for the background loop to run (replay), 0 = none waiting
int queuedCommand = noCommand;

// Run one command and wait until it is done
void run(int command) {
  if (command == raiseCommand) {
    raiseToL4AndHold();
  } else if (command == lowerCommand) {
    lower();
  } else if (command == firingHeightCommand) {
    startMovingToFiringHeight();
  }
}

// The background loop for startCommand(): runs the waiting command, one at a
// time, like the arm buttons do. Started the first time it is needed.
int commandLoop() {
  while (true) {
    if (queuedCommand != noCommand) {
      int command = queuedCommand;
      queuedCommand = noCommand;
      run(command);
    }
    wait(10, msec);
  }
  return 0;
}
} // namespace

int takeNewCommand() {
  int command = newCommand;
  newCommand = noCommand;
  return command;
}

void startCommand(int command) {
  static vex::task loop(commandLoop); // started the first time we get here
  queuedCommand = command;
}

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
  newCommand = raiseCommand;
  raiseToL4();
  armMotor.stop(hold);
}

void lower() {
  newCommand = lowerCommand;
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
  newCommand = firingHeightCommand;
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
