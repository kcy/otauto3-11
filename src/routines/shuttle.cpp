// ============================================================================
// shuttle.cpp: one shuttle trip (Semi-Auto F Up)
// ----------------------------------------------------------------------------
// Start with a Bean Bag loaded and the robot lined up along the wall.
//   1. Reverse toward the bar until the back sensor reads tuning::fireDis
//      (gives up after tuning::shuttleLegTimeoutMs, without firing).
//   2. Fire while still moving (a "momentum" shot), then start cocking.
//   3. Drive forward until the front sensor reads tuning::loadZoneDis
//      (gives up after tuning::shuttleLegTimeoutMs).
//   4. Finish cocking the catapult.
// Push the left joystick hard forward or back at any time to cancel.
// The uneven left/right speeds keep the robot pressed against the wall.
// ============================================================================
#include "vex.h"

namespace {
// true while the driver pushes the left joystick hard forward or back
bool cancelRequested() {
  return Controller.AxisA.position() > 90 || Controller.AxisA.position() < -90;
}
} // namespace

void shuttleTrip() {
  // Safety: the arm must be clear of the catapult
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300);
    return;
  }
  drive::autoDriving = true; // the joysticks stop driving until we finish

  // 1. Reverse toward the bar until it is fireDis away
  bool reachedFirePoint = true;
  drive::move(tuning::shuttleReverseLeft, tuning::shuttleReverseRight);
  uint32_t start = timer::system();
  while (backDistance.objectDistance(mm) > tuning::fireDis) {
    if (cancelRequested() ||
        timer::system() - start > (uint32_t)tuning::shuttleLegTimeoutMs) {
      reachedFirePoint = false;
      break;
    }
    wait(10, msec);
  }

  if (reachedFirePoint) {
    // 2. Fire while still reversing, then start cocking
    intake::stop();
    uint32_t cockingStarted =
        catapult::releaseAndStartCocking(tuning::shuttleReleaseMs);
    intake::start();

    // 3. Forward to the Load Zone (the catapult keeps cocking meanwhile)
    drive::move(tuning::shuttleForwardLeft, tuning::shuttleForwardRight);
    start = timer::system();
    while (frontDistance.objectDistance(mm) > tuning::loadZoneDis) {
      if (cancelRequested() ||
          timer::system() - start > (uint32_t)tuning::shuttleLegTimeoutMs) {
        break;
      }
      wait(10, msec);
    }
    drive::move(0, 0);

    // 4. Finish cocking
    catapult::finishCocking(cockingStarted);
  }

  drive::move(0, 0);
  drive::autoDriving = false; // hand driving back to the joysticks
}
