// ============================================================================
// bar_shot.cpp: the bar shot and the bar trip (Semi-Auto F Up)
// ----------------------------------------------------------------------------
// THE EXAMPLE ROUTINE: copy this file's shape when you write a new one.
//
// barShot(): start in the Load Zone with a Bean Bag loaded, lined up along
// the wall.
//   1. Fast: reverse toward the bar until the back sensor reads
//      tuning::barSlowDownDis.
//   2. Slow: creep the last stretch until the robot is at the bar.
//   3. Press: push lightly against the bar for tuning::barSettleMs, so the
//      robot is still and square.
//   4. Fire. The catapult starts cocking again by itself.
//
// Why park at the bar? A shot fired while moving lands in a different place
// when the robot's speed, position or angle is a little different. Against
// the bar, all three are the same every time.
//
// barTrip(): barShot(), then returnToLoadZone(), then finish cocking.
//
// Each step gives up after tuning::shuttleLegTimeoutMs, and nothing fires
// unless the robot reached the bar. The driver can cancel at any time by
// pushing the left joystick hard forward or back.
// ============================================================================
#include "vex.h"

namespace {
// The back sensor readings, updated every time atTheBar() checks the sensor.
int latestReading = 0;
int readingBefore = 0;
// When the slow stretch started (ms), so atTheBar() can ignore the first
// moments, when the wheels are still slowing down from the fast stretch.
uint32_t slowStarted = 0;

// true once the back sensor reads tuning::barSlowDownDis or less.
bool closeToTheBar() {
  return backDistance.objectDistance(mm) <= tuning::barSlowDownDis;
}

// true once the robot is at the bar: the back sensor reads
// tuning::barContactDis or less, or the bar has stopped both wheels.
bool atTheBar() {
  readingBefore = latestReading;
  latestReading = backDistance.objectDistance(mm);
  if (latestReading <= tuning::barContactDis) {
    return true;
  }
  bool wheelsStopped =
      fabs(leftDrive.velocity(rpm)) < tuning::barStalledRpm &&
      fabs(rightDrive.velocity(rpm)) < tuning::barStalledRpm;
  return wheelsStopped && timer::system() - slowStarted > 300;
}
} // namespace

Result barShot() {
  // Safety check before anything moves: the arm must be clear of the catapult
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300); // low beep: "not allowed"
    return Result::NotReady;
  }

  // From here the routine drives, not the joysticks. When barShot() ends,
  // however it ends, the wheels stop (unless a trip is carrying on).
  DriveTakeover takeover;

  // 1. Fast: reverse until we are close to the bar
  drive::move(tuning::barReverseLeft, tuning::barReverseRight);
  Result r = waitUntil(closeToTheBar, tuning::shuttleLegTimeoutMs);
  if (r != Result::Done) {
    return r; // cancelled or timed out: don't fire
  }

  // 2. Slow: creep until we are at the bar
  drive::move(tuning::barSlowLeft, tuning::barSlowRight);
  slowStarted = timer::system();
  latestReading = backDistance.objectDistance(mm);
  r = waitUntil(atTheBar, tuning::shuttleLegTimeoutMs);
  if (r != Result::Done) {
    return r;
  }

  // 3. Press: hold lightly against the bar until the robot is still
  drive::move(tuning::barPressLeft, tuning::barPressRight);
  r = waitFor(tuning::barSettleMs);
  if (r != Result::Done) {
    return r;
  }

  // Check the arm again: it may have still been moving when we started
  if (!catapult::armIsClear()) {
    Brain.playNote(3, 1, 300);
    return Result::NotReady;
  }

  // 4. Fire, and note the readout at that moment (latestReading is the
  //    reading that found the bar; the readout also reads the sensor now)
  recordShotFired("bar", latestReading, readingBefore);
  intake::stop();
  catapult::releaseAndStartCocking(tuning::barReleaseMs);

  return Result::Done;
}

Result barTrip() {
  Result back;
  {
    // The trip keeps the wheels between its two steps. At the closing } they
    // stop and the joysticks get control back, however we leave.
    DriveTakeover takeover;

    Result shot = barShot();
    if (shot != Result::Done) {
      return shot; // it didn't fire: stop here
    }
    back = returnToLoadZone();
  } // <- the driver has the wheels again from here

  intake::start();

  // Finish cocking, even if the drive back was cancelled, so the catapult is
  // always ready for the next shot.
  finishShot();

  return back;
}
