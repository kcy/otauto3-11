// ============================================================================
// shot_readout.cpp: the shot readout (what the robot measured when it fired)
// ----------------------------------------------------------------------------
// Every shot routine calls recordShotFired() at the moment it fires, and
// every trip calls finishShot() afterwards, which prints the line. The readout is shown on the
// brain screen's "Last shot" page and printed to the VEX terminal in VS Code,
// one comma-separated line per shot, ready to paste into a spreadsheet.
// See "Shot readout" in README.md for how to use it.
// ============================================================================
#include "vex.h"

namespace {
ShotRecord record;

// Print the readout as one line, starting with "shot" (cock lines start with
// "cock"), so the two kinds can be filtered apart in a spreadsheet. The
// header line comes before the first shot.
void printShot(const ShotRecord &shot) {
  if (shot.number == 1) {
    printf("shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,"
           "battery%%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,"
           "motorTempC\n");
  }
  printf("shot,%d,%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s,%d\n", shot.number,
         shot.kind, shot.trigger, shot.readingBefore, shot.atFire,
         shot.leftRpm,
         shot.rightRpm, shot.batteryPercent, shot.batteryMillivolts,
         (int)shot.heading, shot.cockMs, shot.cockTravel, shot.cockStoppedBy,
         shot.cockMotorTempC);
  fflush(stdout);
}
} // namespace

const ShotRecord &lastShot() { return record; }

void recordShotFired(const char *kind, int trigger, int readingBefore) {
  record.number++;
  record.kind = kind;
  record.trigger = trigger;
  record.readingBefore = readingBefore;
  record.atFire = backDistance.objectDistance(mm);
  record.leftRpm = leftDrive.velocity(rpm);
  record.rightRpm = rightDrive.velocity(rpm);
  record.batteryPercent = Brain.Battery.capacity();
  record.batteryMillivolts = Brain.Battery.voltage(volt) * 1000;
  record.heading = BrainInertial.rotation(degrees);

  // The cock we are firing from: the last one that finished. (A "still" here
  // on the first shot means the startup cock went to the end stop: full power.)
  const catapult::CockReport &cock = catapult::lastCock();
  record.cockMs = cock.ms;
  record.cockTravel = cock.travelDegrees;
  record.cockStoppedBy = cock.stoppedBy;
  record.cockMotorTempC = cock.motorTempC;
}

void finishShot() {
  catapult::finishCocking(); // the re-cock prints its own "cock" line
  printShot(record);
}
