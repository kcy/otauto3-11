// ============================================================================
// shuttle.cpp: one shuttle trip (Semi-Auto F Up)
// ----------------------------------------------------------------------------
// THE EXAMPLE ROUTINE: copy this file's shape when you write a new one.
//
// Start in the Load Zone with a Bean Bag loaded, lined up along the wall.
//   1. Reverse toward the bar until the back sensor reads this trip's fire
//      distance (from tuning::fireDistances).
//   2. Fire while still moving (a "momentum" shot) with the original
//      author's shot move: brake one side, then pivot back to the wall.
//   3. Drive forward for tuning::shuttleForwardMs, then hand the wheels
//      back to the driver, who drives the rest of the way to the Load Zone.
//   4. Finish cocking the catapult (the driver can already drive).
// Each press uses the next fire distance in the list, then starts over.
// If step 1 gives up (after tuning::shuttleLegTimeoutMs), it doesn't fire,
// and the next trip tries the same distance again. The driver can cancel at
// any time by pushing the left joystick hard forward or back.
//
// The left and right speeds differ on purpose: the difference keeps the
// robot pressed against the wall (see tuning.h).
// ============================================================================
#include "vex.h"

namespace {
// Which number in tuning::fireDistances the next trip uses (0 = the first).
// It moves on only after a shot has actually fired.
int nextShot = 0;
} // namespace

int shuttleNextFireDistance() { return tuning::fireDistances[nextShot]; }

Result shuttleTrip() {
  // Safety check before anything moves: the arm must be clear of the catapult
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return Result::NotReady;
  }

  uint32_t cockingStarted;
  Result result;
  {
    // Inside these { } the routine drives, not the joysticks. At the closing
    // } the wheels stop and the joysticks get control back, however we leave.
    DriveTakeover takeover;

    // 1. Reverse toward the bar until we reach this trip's fire distance
    drive::move(tuning::shuttleReverseLeft, tuning::shuttleReverseRight);
    Result reachedFirePoint = waitUntil(
        [] {
          return backDistance.objectDistance(mm) <= shuttleNextFireDistance();
        },
        tuning::shuttleLegTimeoutMs);
    if (reachedFirePoint != Result::Done) {
      return reachedFirePoint; // cancelled or timed out: don't fire
    }

    // 2. The shot move (from the original long-range shot, see tuning.h):
    //    brake one side while the catapult releases, then pivot back toward
    //    the wall while the catapult starts cocking. Cocking carries on by
    //    itself from here.
    intake::stop();
    drive::move(tuning::shotBrakeLeft, tuning::shotBrakeRight);
    cockingStarted = catapult::releaseAndStartCocking(tuning::shuttleReleaseMs);
    drive::move(tuning::shotPivotLeft, tuning::shotPivotRight);
    wait(tuning::shotPivotMs, msec);

    // The shot is fired: the next trip uses the next distance (after the last
    // one, start over at the first).
    nextShot = (nextShot + 1) % tuning::fireDistanceCount;

    // 3. Drive forward for a moment, then hand back to the driver
    drive::move(tuning::shuttleForwardLeft, tuning::shuttleForwardRight);
    result = waitFor(tuning::shuttleForwardMs);
  } // <- the driver has the wheels again from here

  intake::start();

  // 4. Finish cocking, even if the trip was cancelled, so the catapult is
  //    always ready for the next shot.
  catapult::finishCocking(cockingStarted);

  return result;
}
