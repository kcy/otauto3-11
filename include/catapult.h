// ============================================================================
// catapult.h: firing and cocking the catapult
// ----------------------------------------------------------------------------
// How the catapult works: its motors spin BACKWARD to release it (fire), and
// FORWARD to pull it back again (cock it) until it stops against its end
// position. "Cocked" means pulled back and ready to fire.
//
// Layer: ACTIONS
// ============================================================================
#pragma once

#include <stdint.h>

namespace catapult {

// true when the arm is high enough that firing won't hit it
// (above tuning::armClearOfCatapult).
bool armIsClear();

// Fire, then cock again. Waits until the catapult is cocked.
// Does NOT check the arm: use fireIfArmClear() for button presses.
void fire();

// Fire only if the arm is clear; otherwise beep and do nothing.
// Use this one for button presses.
void fireIfArmClear();

// Cock the catapult: pull it back until it stops (tuning::cockTimeoutMs max).
void cock();

// Fire by spinning backward for `releaseMs`, then START pulling back and
// return straight away (the robot can drive while it cocks). Finish with
// finishCocking(), passing the time this returned.
// Returns the time (timer::system(), ms) when cocking started.
uint32_t releaseAndStartCocking(int releaseMs);

// The same, using the time the last releaseAndStartCocking() started pulling
// back. Use this when the shot and the wait are in different routines.
int finishCocking();

// Wait until the catapult is cocked, then stop its motors. `cockingStarted`
// is the time returned by releaseAndStartCocking().
// Returns how long cocking took, in ms (tuning::cockTimeoutMs if it never
// stalled).
int finishCocking(uint32_t cockingStarted);

} // namespace catapult
