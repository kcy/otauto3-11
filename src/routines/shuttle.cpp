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
//   3. Drive forward until the front sensor reads tuning::loadZoneDis (back
//      in the Load Zone), stop, and hand the wheels back to the driver.
//   4. Finish cocking the catapult (the driver can already drive).
// Each press uses the next fire distance in the list, then starts over.
// Each leg gives up after tuning::shuttleLegTimeoutMs. If step 1 gives up,
// it doesn't fire, and the next trip tries the same distance again. The driver can cancel at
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

// The shot readout (see routines.h). The two readings are updated every time
// reachedFireDistance() checks the sensor.
ShotRecord record;
int latestReading = 0;
int readingBefore = 0;

// true once the back sensor reads this trip's fire distance or less.
bool reachedFireDistance() {
  readingBefore = latestReading;
  latestReading = backDistance.objectDistance(mm);
  return latestReading <= shuttleNextFireDistance();
}

// Print the shot readout as one line to the VEX terminal in VS Code (comma
// separated, so it can be pasted into a spreadsheet). The header line comes
// before the first shot.
void printShot(const ShotRecord &shot) {
  if (shot.number == 1) {
    printf("shot,firedAt,readingBefore,leftRpm,rightRpm,battery%%,batteryMv,"
           "heading,cockMs\n");
  }
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%d\n", shot.number, shot.firedAt,
         shot.readingBefore, shot.leftRpm, shot.rightRpm, shot.batteryPercent,
         shot.batteryMillivolts, (int)shot.heading, shot.cockMs);
  fflush(stdout);
}
} // namespace

int shuttleNextFireDistance() { return tuning::fireDistances[nextShot]; }

const ShotRecord &lastShot() { return record; }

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
    latestReading = backDistance.objectDistance(mm);
    Result reachedFirePoint =
        waitUntil(reachedFireDistance, tuning::shuttleLegTimeoutMs);
    if (reachedFirePoint != Result::Done) {
      return reachedFirePoint; // cancelled or timed out: don't fire
    }

    // Shot readout: note everything at the moment of firing
    record.number++;
    record.firedAt = latestReading;
    record.readingBefore = readingBefore;
    record.leftRpm = leftDrive.velocity(rpm);
    record.rightRpm = rightDrive.velocity(rpm);
    record.batteryPercent = Brain.Battery.capacity();
    record.batteryMillivolts = Brain.Battery.voltage(volt) * 1000;
    record.heading = BrainInertial.rotation(degrees);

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

    // 3. Back to the Load Zone
    drive::move(tuning::shuttleForwardLeft, tuning::shuttleForwardRight);
    result = waitUntil(
        [] { return frontDistance.objectDistance(mm) <= tuning::loadZoneDis; },
        tuning::shuttleLegTimeoutMs);
  } // <- the driver has the wheels again from here

  intake::start();

  // 4. Finish cocking, even if the trip was cancelled, so the catapult is
  //    always ready for the next shot.
  record.cockMs = catapult::finishCocking(cockingStarted);
  printShot(record);

  return result;
}
