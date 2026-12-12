// ============================================================================
// intake.cpp: how the intake / conveyor runs
// ============================================================================
#include "vex.h"

namespace intake {

void start() { intakeMotor.spin(forward, 100, percent); }

// "vex::reverse" is the motor direction; plain "reverse" here would mean this
// function itself.
void reverse() { intakeMotor.spin(vex::reverse, 100, percent); }

void stop() { intakeMotor.stop(); }

} // namespace intake
