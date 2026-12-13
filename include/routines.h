// ============================================================================
// routines.h: the automation pieces, in src/routines/
// ----------------------------------------------------------------------------
// A routine is one job the robot can do by itself, built from actions
// (drive::, arm::, catapult::, intake::). Semi-Auto runs a routine when a
// button is pressed; later, Full Auto will run routines one after another.
//
// Small routines chain into bigger ones. A "trip" is a shot followed by the
// drive back:   barTrip()  =  barShot()  then  returnToLoadZone()
//
// To add a routine: see "How to add a routine" in README.md.
//
// Layer: ROUTINES (uses actions; used by modes)
// ============================================================================
#pragma once

// ---------------------------------------------------------------------------
// Shots: get to the firing point and fire. They return as soon as the bag is
// in the air; the catapult is still cocking (see finishShot below).
// ---------------------------------------------------------------------------

// Bar shot (src/routines/bar_shot.cpp): reverse to the bar, slow down, press
// against it, pause, fire. Takes no settings: the bar fixes where the robot
// is and it is standing still, so there is nothing to choose.
Result barShot();

// Momentum shot (src/routines/momentum_shot.cpp): reverse toward the bar and
// fire while still moving. `shot` says where to fire and how fast to reverse:
//   momentumShot(tuning::momentumL3);
Result momentumShot(const tuning::MomentumShot &shot);

// ---------------------------------------------------------------------------
// Driving
// ---------------------------------------------------------------------------

// Drive forward along the wall until the front sensor reads
// tuning::loadZoneDis (back in the Load Zone), then stop
// (src/routines/load_zone.cpp).
Result returnToLoadZone();

// ---------------------------------------------------------------------------
// Trips: a shot, then back to the Load Zone. These take no settings, so they
// can go on a button (onPress only accepts routines with no inputs).
// ---------------------------------------------------------------------------

// barShot(), then returnToLoadZone(). Semi-Auto F Up.
Result barTrip();

// momentumShot(tuning::momentumL3), then returnToLoadZone().
Result momentumTrip();

// ---------------------------------------------------------------------------
// The shot readout (src/routines/shot_readout.cpp): what the robot measured
// at the moment of its last shot. Shown on the brain screen's "Last shot"
// page, and printed to the VEX terminal in VS Code as one line per shot.
// ---------------------------------------------------------------------------
struct ShotRecord {
  int number = 0;          // shot count since the program started (0 = none yet)
  const char *kind = "";   // which shot it was: "bar" or "momentum"
  int firedAt = 0;         // back sensor reading when it fired (mm)
  int readingBefore = 0;   // the back sensor reading just before that (mm)
  int leftRpm = 0;         // left wheel speed when it fired (about 0 for a bar shot)
  int rightRpm = 0;        // right wheel speed when it fired
  int batteryPercent = 0;
  int batteryMillivolts = 0;
  double heading = 0;      // degrees, when it fired
  int cockMs = 0;          // how long the catapult took to cock again (ms)
};

// The last shot's readout (number == 0 until the first shot).
const ShotRecord &lastShot();

// Shot routines call this at the moment they fire. It notes the wheel
// speeds, battery and heading; the routine passes in what kind of shot it is
// and the two back sensor readings.
void recordShotFired(const char *kind, int firedAt, int readingBefore);

// Trips call this after the shot: it waits for the catapult to finish
// cocking, notes how long that took, and prints the readout line.
void finishShot();
