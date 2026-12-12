// ============================================================================
// shuttle.cpp: one shuttle trip (Semi-Auto F Up)
// ----------------------------------------------------------------------------
// THE EXAMPLE ROUTINE: copy this file's shape when you write a new one.
//
// Start with a Bean Bag loaded and the robot lined up along the wall.
//   1. Reverse toward the bar until the back sensor reads tuning::fireDis.
//   2. Fire while still moving (a "momentum" shot), then start cocking.
//   3. Drive forward until the front sensor reads tuning::loadZoneDis.
//   4. Finish cocking the catapult.
// Each leg gives up after tuning::shuttleLegTimeoutMs. If step 1 fails, it
// doesn't fire. The driver can cancel at any time by pushing the left
// joystick hard forward or back.
//
// The left and right speeds differ on purpose: the difference keeps the
// robot pressed against the wall (see tuning.h).
// ============================================================================
#include "vex.h"

Result shuttleTrip() {
  // Safety check before anything moves: the arm must be clear of the catapult
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return Result::NotReady;
  }

  // From here until the routine ends, the routine drives, not the joysticks.
  // When it ends (however it ends) the wheels stop and the joysticks are back.
  DriveTakeover takeover;

  // 1. Reverse toward the bar until it is fireDis away
  drive::move(tuning::shuttleReverseLeft, tuning::shuttleReverseRight);
  Result reachedFirePoint = waitUntil(
      [] { return backDistance.objectDistance(mm) <= tuning::fireDis; },
      tuning::shuttleLegTimeoutMs);
  if (reachedFirePoint != Result::Done) {
    return reachedFirePoint; // cancelled or timed out: don't fire
  }

  // 2. Fire while still reversing, then start cocking. Cocking carries on by
  //    itself while we drive back.
  intake::stop();
  uint32_t cockingStarted =
      catapult::releaseAndStartCocking(tuning::shuttleReleaseMs);
  intake::start();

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
