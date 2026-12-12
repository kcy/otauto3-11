// ============================================================================
// routines.h: the automation pieces, one per file in src/routines/
// ----------------------------------------------------------------------------
// A routine is one job the robot can do by itself, built from actions
// (drive::, arm::, catapult::, intake::). Semi-Auto runs a routine when a
// button is pressed; later, Full Auto will run routines one after another.
//
// To add a routine: see "How to add a routine" in README.md.
//
// Layer: ROUTINES (uses actions; used by modes)
// ============================================================================
#pragma once

// Shuttle trip (src/routines/shuttle.cpp): Load Zone -> toward the bar ->
// fire on the way -> back to the Load Zone. Each trip fires at the next
// distance in tuning::fireDistances.
Result shuttleTrip();

// The back sensor distance (mm) where the next shuttle trip will fire.
int shuttleNextFireDistance();

// The shot readout: what the robot measured at the moment of its last
// shuttle shot. Shown on the brain screen's "Last shot" page, and printed to
// the VEX terminal in VS Code as one line per shot.
struct ShotRecord {
  int number = 0;          // shot count since the program started (0 = none yet)
  int firedAt = 0;         // back sensor reading that triggered the shot (mm)
  int readingBefore = 0;   // the back sensor reading just before that (mm)
  int leftRpm = 0;         // left wheel speed when it fired
  int rightRpm = 0;        // right wheel speed when it fired
  int batteryPercent = 0;
  int batteryMillivolts = 0;
  double heading = 0;      // degrees, when it fired
  int cockMs = 0;          // how long the catapult took to cock again (ms)
};

// The last shot's readout (number == 0 until the first shot).
const ShotRecord &lastShot();
