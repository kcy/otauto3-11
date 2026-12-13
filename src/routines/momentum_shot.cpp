// ============================================================================
// momentum_shot.cpp: the momentum shot and the momentum trip
// ----------------------------------------------------------------------------
// The bar shot (bar_shot.cpp) replaced it on Semi-Auto F Up. It is on L3
// (click the left joystick) in Semi-Auto so the two can be compared.
//
// momentumShot(shot): start in the Load Zone with a Bean Bag loaded, lined up
// along the wall.
//   1. Reverse toward the bar (at shot.reverseLeft / shot.reverseRight) until
//      the back sensor reads shot.fireDistance.
//   2. Fire while still moving, with the original author's shot move: brake
//      one side, then pivot back to the wall (see tuning.h).
//
// momentumTrip(): momentumShot(tuning::momentumL3), then returnToLoadZone(),
// then finish cocking.
//
// If step 1 gives up (tuning::shuttleLegTimeoutMs), it doesn't fire. The
// driver can cancel at any time by pushing the left joystick hard forward or
// back.
// ============================================================================
#include "vex.h"

namespace {
// Where this shot fires (mm). waitUntil() needs a function with no inputs,
// so momentumShot() puts the distance here for reachedFireDistance() to read.
int fireDistance = 0;

// The back sensor readings, updated every time reachedFireDistance() checks.
int latestReading = 0;
int readingBefore = 0;

// true once the back sensor reads this shot's fire distance or less.
bool reachedFireDistance() {
  readingBefore = latestReading;
  latestReading = backDistance.objectDistance(mm);
  return latestReading <= fireDistance;
}
} // namespace

Result momentumShot(const tuning::MomentumShot &shot) {
  // Safety check before anything moves: the arm must be clear of the catapult
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return Result::NotReady;
  }

  DriveTakeover takeover;

  // 1. Reverse toward the bar until we reach the fire distance
  fireDistance = shot.fireDistance;
  drive::move(shot.reverseLeft, shot.reverseRight);
  latestReading = backDistance.objectDistance(mm);
  Result r = waitUntil(reachedFireDistance, tuning::shuttleLegTimeoutMs);
  if (r != Result::Done) {
    return r; // cancelled or timed out: don't fire
  }

  // Check the arm again: it may have still been moving when we started
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300);
    return Result::NotReady;
  }

  // 2. The shot move: brake one side while the catapult releases, then pivot
  //    back toward the wall while the catapult starts cocking.
  recordShotFired("momentum", latestReading, readingBefore);
  intake::stop();
  drive::move(tuning::shotBrakeLeft, tuning::shotBrakeRight);
  catapult::releaseAndStartCocking(tuning::shuttleReleaseMs);
  drive::move(tuning::shotPivotLeft, tuning::shotPivotRight);
  wait(tuning::shotPivotMs, msec);

  return Result::Done;
}

Result momentumTrip() {
  Result back;
  {
    // The trip keeps the wheels between its two steps (see barTrip()).
    DriveTakeover takeover;

    Result shot = momentumShot(tuning::momentumL3);
    if (shot != Result::Done) {
      return shot; // it didn't fire: stop here
    }
    back = returnToLoadZone();
  } // <- the driver has the wheels again from here

  intake::start();
  finishShot();

  return back;
}
