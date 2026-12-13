// ============================================================================
// controls.h: connecting controller buttons to actions and routines
// ----------------------------------------------------------------------------
// Call these from a loop, once per button, to build a "button map":
//
//   onPress(Controller.ButtonFUp, barTrip);
//   whileHeld(Controller.ButtonLDown, intake::reverse, intake::stop);
//   onHold(Controller.ButtonEDown, 500, stopEverything);
//
// Each one checks its button once and returns straight away if it isn't
// pressed. If it is, the action runs to the end before the loop carries on,
// so one button's action never overlaps another's in the same loop.
//
// Pass the function's name without () : `intake::start`, not `intake::start()`.
//
// Layer: MODES (tools for button maps)
// ============================================================================
#pragma once

// Button pressed: run `action` once, then wait for the button to be released
// (so holding it down doesn't run it again).
void onPress(const controller::button &button, void (*action)());

// Same, for a routine (the routine's Result is ignored).
// onPress only accepts routines with no inputs. A routine that takes
// settings, like momentumShot(shot), needs a small routine with no inputs
// that calls it with the settings filled in: see momentumTrip().
void onPress(const controller::button &button, Result (*routine)());

// Button held: run `action` over and over while it is held, then run
// `whenReleased` once when it is let go.
void whileHeld(const controller::button &button, void (*action)(),
               void (*whenReleased)());

// Button held for `holdMs`: run `action`. A shorter press does nothing.
// Use it for things that must not happen by accident, like stopping.
void onHold(const controller::button &button, int holdMs, void (*action)());

// One button, two jobs: a quick tap runs `tapAction` (when released);
// holding for `holdMs` runs `holdAction` (straight away, while still held).
void tapOrHold(const controller::button &button, int holdMs,
               void (*tapAction)(), void (*holdAction)());
