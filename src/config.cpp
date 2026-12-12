// ============================================================================
// config.cpp: which port each motor and sensor is plugged into
// ----------------------------------------------------------------------------
// motor(PORTn, reversed): `true` means the motor spins the other way, so that
// "forward" in the code is forward on the robot.
//
// Layer: HARDWARE. See include/config.h for what each device does.
// ============================================================================
#include "vex.h"

brain Brain;
inertial BrainInertial = inertial();
controller Controller = controller();

motor leftDrive = motor(PORT7, true);
motor rightDrive = motor(PORT10, false);

motor catapultLeft = motor(PORT8, false);
motor catapultRight = motor(PORT12, true);
motor_group catapultMotors = motor_group(catapultLeft, catapultRight);

motor armMotor = motor(PORT1, false);
motor intakeMotor = motor(PORT6, false);

distance frontDistance = distance(PORT5); // faces the Load Zone
distance backDistance = distance(PORT4);  // faces the bar

touchled touchLED = touchled(PORT2);

const char teamNumber[] = "86000A";
