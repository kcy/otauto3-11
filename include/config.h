using namespace vex;
extern brain Brain;
extern inertial BrainInertial;
extern controller Controller;
extern motor leftM;
extern distance backdis;
extern motor rightM;
extern distance frontdis;
extern touchled TouchLED;
extern motor injL;
extern motor injR;
extern motor_group inj;
// These three lines (injL, injR, inj) define the launcher motor group
extern motor arm;
extern motor intake;
// Basic configuration page: gives every motor a name so it is easy to use later
// This is the autonomous configuration page; all motors here are used in autonomous
