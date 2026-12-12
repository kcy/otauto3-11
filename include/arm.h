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

// Lower the arm until it stops at the bottom (2 s max). The arm counts as
// down when it slows below `stallRpm`.
void lower(double stallRpm);

// Start moving the arm to the firing height (tuning::armFiringHeight).
// Returns straight away; the arm keeps moving on its own.
void startMovingToFiringHeight();

// Pick the arm motor's stopping mode for its height: "brake" when low,
// "hold" when high (so it stays up). Call it often from a loop.
void updateBrakeMode();

} // namespace arm
