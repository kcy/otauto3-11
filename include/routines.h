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
