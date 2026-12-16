// ============================================================================
// catapult.h: firing and cocking the catapult
// ----------------------------------------------------------------------------
// How the catapult works: a ratchet. Its motors spin FORWARD to pull it back
// (cock it); the ratchet holds it there. Spinning BACKWARD moves a lever that
// releases the ratchet, and the catapult fires all at once. "Cocked" means
// pulled back to its end stop and ready to fire.
//
// Every cock is measured (see CockReport) and printed to the VEX terminal.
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

// Cock the catapult: pull it back as far as tuning.h says (cockFromStretch
// picks the way; 100% = until it stops against the end stop;
// tuning::cockTimeoutMs at most).
void cock();

// For startup homing (reported as "startup" in the cock log). This one always
// cocks FULL (to the end stop), whatever cockPercent or cockStretchPercent
// say, because the arm can only settle into its starting spot when the
// catapult is all the way back. So the first shot after startup is a full-
// power shot.
void cockAtStartup();

// Fire by spinning backward for `releaseMs`, then START pulling back and
// return straight away (the robot can drive while it cocks). A background
// check stops the motors the moment it is cocked, even mid-drive.
// Call finishCocking() before the next shot.
void releaseAndStartCocking(int releaseMs);

// Wait until the catapult is cocked (returns at once if it already is).
// Returns how long cocking took, in ms.
int finishCocking();

// What the robot measured during one cock. Use it to check that every cock
// pulls all the way back (the same travel every time).
struct CockReport {
  int number = 0;              // cock count since the program started
  const char *source = "";     // what asked for it: "button", "fire", "shot", "startup"
  int releaseDegrees = 0;      // how far the motors turned backward to release (0 = no release)
  int travelDegrees = 0;       // how far the motors turned forward while cocking
  int ms = 0;                  // how long cocking took
  const char *stoppedBy = "";  // why it stopped:
                               //   "still"   stopped against the end stop (full)
                               //   "stretch" reached cockStretchPercent (STRETCH)
                               //   "partial" reached cockPercent (TRAVEL)
                               //   "short"   couldn't reach its target (STRETCH):
                               //             a weak shot; low battery?
                               //   "already" was already cocked that far
                               //   "timeout" ran out of time
  int motorTempC = 0;          // the warmer catapult motor's temperature (Celsius)
  double currentAmps = 0;      // motor current just before stopping (high = pushing hard)
  int loadDegrees = -1;        // travel when the motors slowed down: where the
                               // bands started stretching (-1 = not found)
  int afterLoadDegrees = -1;   // how far the bands are stretched (-1 = not found)
  int batteryMillivolts = 0;   // battery voltage at the end of the cock
};

// The last cock's measurements (number == 0 until the first cock).
const CockReport &lastCock();

} // namespace catapult
