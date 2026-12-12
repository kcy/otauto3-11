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
//   3. Drive forward until the front sensor reads tuning::loadZoneDis.
//   4. Finish cocking the catapult.
// Each press uses the next fire distance in the list, then starts over.
// Each leg gives up after tuning::shuttleLegTimeoutMs. If step 1 fails, it
// doesn't fire, and the next trip tries the same distance again. The driver
// can cancel at any time by pushing the left joystick hard forward or back.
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

  // From here until the routine ends, the routine drives, not the joysticks.
  // When it ends (however it ends) the wheels stop and the joysticks are back.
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
  //    itself while we drive back.
  intake::stop();
  drive::move(tuning::shotBrakeLeft, tuning::shotBrakeRight);
  uint32_t cockingStarted =
      catapult::releaseAndStartCocking(tuning::shuttleReleaseMs);
  drive::move(tuning::shotPivotLeft, tuning::shotPivotRight);
  wait(tuning::shotPivotMs, msec);
  intake::start();

  // The shot is fired: the next trip uses the next distance (after the last
  // one, start over at the first).
  nextShot = (nextShot + 1) % tuning::fireDistanceCount;

  // 3. Forward to the Load Zone
  drive::move(tuning::shuttleForwardLeft, tuning::shuttleForwardRight);
  Result reachedLoadZone = waitUntil(
      [] { return frontDistance.objectDistance(mm) <= tuning::loadZoneDis; },
      tuning::shuttleLegTimeoutMs);
  drive::move(0, 0);

  // 4. Finish cocking, even if the drive back was cancelled, so the catapult
  //    is always ready for the next shot.
  catapult::finishCocking(cockingStarted);

  return reachedLoadZone;
}
