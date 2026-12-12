// ============================================================================
// controls.cpp: how the button helpers work
// ----------------------------------------------------------------------------
// See include/controls.h for how to use them.
// ============================================================================
#include "vex.h"

namespace {
void waitForRelease(const controller::button &button) {
  while (button.pressing()) {
    wait(10, msec);
  }
}
} // namespace

void onPress(const controller::button &button, void (*action)()) {
  if (!button.pressing()) {
    return;
  }
  action();
  waitForRelease(button);
}

void onPress(const controller::button &button, Result (*routine)()) {
  if (!button.pressing()) {
    return;
  }
  routine();
  waitForRelease(button);
}

void whileHeld(const controller::button &button, void (*action)(),
               void (*whenReleased)()) {
  if (!button.pressing()) {
    return;
  }
  while (button.pressing()) {
    action();
    wait(10, msec);
  }
  whenReleased();
}

void onHold(const controller::button &button, int holdMs, void (*action)()) {
  if (!button.pressing()) {
    return;
  }
  uint32_t start = timer::system();
  while (button.pressing()) {
    if (timer::system() - start >= (uint32_t)holdMs) {
      action();
      break;
    }
    wait(10, msec);
  }
  waitForRelease(button);
}

void tapOrHold(const controller::button &button, int holdMs,
               void (*tapAction)(), void (*holdAction)()) {
  if (!button.pressing()) {
    return;
  }
  uint32_t start = timer::system();
  bool held = false;
  while (button.pressing()) {
    if (!held && timer::system() - start >= (uint32_t)holdMs) {
      held = true;
      holdAction();
    }
    wait(10, msec);
  }
  if (!held) {
    tapAction();
  }
}
