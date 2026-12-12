// ============================================================================
// config.h: the robot's hardware (motors and sensors)
// ----------------------------------------------------------------------------
// Every motor and sensor gets a name here, so the rest of the code can say
// `armMotor` instead of "the motor in port 1". The ports themselves are set
// in src/config.cpp: if you move a cable on the robot, change it there.
//
// Layer: HARDWARE (the bottom layer: everything else uses these names)
// ============================================================================
#pragma once

using namespace vex;

// The brain, its built-in inertial sensor (heading) and the controller.
// These three names are the standard VEXcode names, so they stay capitalized.
extern brain Brain;
extern inertial BrainInertial;
extern controller Controller;

// Drive: one motor per side.
extern motor leftDrive;
extern motor rightDrive;

// Catapult: two motors that always move together, used as one group.
// Spinning the group backward releases (fires) the catapult; spinning it
// forward pulls it back (cocks it) until it stops against its end position.
extern motor catapultLeft;
extern motor catapultRight;
extern motor_group catapultMotors;

// Arm: lifts Bean Bags up to L4. 0 degrees = all the way down.
extern motor armMotor;

// Intake / conveyor: pulls Bean Bags into the robot.
extern motor intakeMotor;

// Distance sensors, one at each end of the robot (readings in mm).
extern distance frontDistance; // faces the Load Zone
extern distance backDistance;  // faces the bar

// Touch LED on the robot: a button that can also light up in colors.
extern touchled touchLED;

// Team number, shown at the top of the brain screen.
extern const char teamNumber[];
