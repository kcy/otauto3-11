// ============================================================================
// arm.h: moving the arm that places Bean Bags on L4
// ----------------------------------------------------------------------------
// Arm angles are in degrees: 0 = all the way down (set when the robot starts).
//
// Layer: ACTIONS
// ============================================================================
#pragma once

namespace arm {

// Raise the arm to the top (L4) and wait until it gets there.
void raiseToL4();

// Raise the arm to L4, then hold it there.
void raiseToL4AndHold();

// Lower the arm until it stops at the bottom (2 s max). The arm counts as
// down when it slows below tuning::armDownStallRpm.
void lower();

// Start moving the arm to the firing height (tuning::armFiringHeight).
// Returns straight away; the arm keeps moving on its own.
void startMovingToFiringHeight();

// Pick the arm motor's stopping mode for its height: "brake" when low,
// "hold" when high (so it stays up). Call it often from a loop.
void updateBrakeMode();

// ---------------------------------------------------------------------------
// Arm commands, so Teach Mode can record them and replay can repeat them.
// The numbers are what a recording's fifth number means.
// ---------------------------------------------------------------------------
const int noCommand = 0;
const int raiseCommand = 1;        // raiseToL4AndHold() (R Up)
const int lowerCommand = 2;        // lower() (R Down tap)
const int firingHeightCommand = 3; // startMovingToFiringHeight() (R Down hold)

// The arm command given since the last time this was asked (noCommand if
// none), and forget it. Teach Mode calls it every snapshot.
int takeNewCommand();

// Start an arm command in the background and return straight away, so the
// robot can keep driving while the arm moves. Commands run one after
// another, like button presses. Replay uses it.
void startCommand(int command);

} // namespace arm
