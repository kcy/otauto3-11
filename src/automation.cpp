// ============================================================================
// automation.cpp: how the routine tools work
// ----------------------------------------------------------------------------
// See include/automation.h for how to use them.
// ============================================================================
#include "vex.h"

bool cancelRequested() {
  return Controller.AxisA.position() > 90 || Controller.AxisA.position() < -90;
}

Result waitUntil(bool (*condition)(), int timeoutMs) {
  uint32_t start = timer::system();
  while (!condition()) {
    if (cancelRequested()) {
      return Result::Cancelled;
    }
    if (timer::system() - start > (uint32_t)timeoutMs) {
      return Result::TimedOut;
    }
    wait(10, msec);
  }
  return Result::Done;
}

Result waitFor(int ms) {
  uint32_t start = timer::system();
  while (timer::system() - start < (uint32_t)ms) {
    if (cancelRequested()) {
      return Result::Cancelled;
    }
    wait(10, msec);
  }
  return Result::Done;
}

DriveTakeover::DriveTakeover() { drive::autoDriving = true; }

DriveTakeover::~DriveTakeover() {
  drive::move(0, 0);
  drive::autoDriving = false;
}
