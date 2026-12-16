// ============================================================================
// intake.cpp: how the intake / conveyor runs
// ============================================================================
#include "vex.h"

namespace intake {

namespace {
int current = 0; // what it was last told to do: 1 forward, -1 reverse, 0 stopped
}

void start() {
  intakeMotor.spin(forward, 100, percent);
  current = 1;
}

// "vex::reverse" is the motor direction; plain "reverse" here would mean this
// function itself.
void reverse() {
  intakeMotor.spin(vex::reverse, 100, percent);
  current = -1;
}

void stop() {
  intakeMotor.stop();
  current = 0;
}

int state() { return current; }

void setState(int newState) {
  if (newState > 0) {
    start();
  } else if (newState < 0) {
    reverse();
  } else {
    stop();
  }
}

} // namespace intake
