// ============================================================================
// drive.h: everything that moves the wheels
// ----------------------------------------------------------------------------
// Use these as drive::move(...), drive::turnTo(...) and so on.
//
// Headings are the inertial sensor's rotation in degrees (BrainInertial), so
// they keep counting past 360. Speeds are percent: positive = forward,
// negative = backward.
//
// Layer: ACTIONS (uses the hardware in config.h; used by routines and modes)
// ============================================================================
#pragma once

namespace drive {

// Set the left and right wheel speeds directly, in percent (-100 to 100).
//   drive::move(50, 50)   drive forward at half speed
//   drive::move(-50, 50)  spin in place to the left
//   drive::move(0, 0)     stop
// The wheels keep that speed until something else changes it.
void move(int left, int right);

// Same as move(), but the speeds are in rpm. Used by turnTo().
void moveRpm(int left, int right);

// Drive one step toward `heading` at `speed`, correcting the steering with
// the heading PID. It does not loop: call it over and over in your own loop.
void headingStep(double heading, double speed);

// Drive `inches` while holding `heading`, slowing down over the last 15%.
// stopAtEnd = false keeps the wheels turning, to chain moves smoothly.
void forDistance(double heading, double speed, double inches,
                 bool stopAtEnd = true);

// Drive for `seconds` while holding `heading`.
void forTime(double heading, double speed, double seconds,
             bool stopAtEnd = true);

// Turn in place to an absolute heading. Finishes when within 4 degrees for
// about 100 ms. `feedforward` < 0 (the default) uses tuning::turnKf.
void turnTo(int heading, double feedforward = -1);

// Change the heading PID gains used by headingStep(), forDistance() and
// forTime(). main() sets the defaults from tuning.h.
void setHeadingPid(double kp, double ki, double kd);

// Change the turn PID gains used by turnTo().
void setTurnPid(double kp, double ki, double kd, double kf);

// One update of joystick driving (arcade): Axis A = forward/back,
// Axis C = turn. Call it every 10 ms from a loop.
// wallAssist = true adds the Automation Mode wall-run steering assist.
void driverControl(bool wallAssist);

// true while a routine is driving the robot. The joystick loop leaves the
// wheels alone while this is true, so the two don't fight.
extern bool autoDriving;

} // namespace drive
