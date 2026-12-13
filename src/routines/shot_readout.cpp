// ============================================================================
// shot_readout.cpp: the shot readout (what the robot measured when it fired)
// ----------------------------------------------------------------------------
// Every shot routine calls recordShotFired() at the moment it fires, and
// every trip calls finishShot() afterwards. The readout is shown on the
// brain screen's "Last shot" page and printed to the VEX terminal in VS Code,
// one comma-separated line per shot, ready to paste into a spreadsheet.
// See "Shot readout" in README.md for how to use it.
// ============================================================================
#include "vex.h"

namespace {
ShotRecord record;

// Print the readout as one line. The header line comes before the first shot.
void printShot(const ShotRecord &shot) {
  if (shot.number == 1) {
    printf("shot,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%%,"
           "batteryMv,heading,cockMs\n");
  }
  printf("%d,%s,%d,%d,%d,%d,%d,%d,%d,%d\n", shot.number, shot.kind,
         shot.firedAt, shot.readingBefore, shot.leftRpm, shot.rightRpm,
         shot.batteryPercent, shot.batteryMillivolts, (int)shot.heading,
         shot.cockMs);
  fflush(stdout);
}
} // namespace

const ShotRecord &lastShot() { return record; }

void recordShotFired(const char *kind, int firedAt, int readingBefore) {
  record.number++;
  record.kind = kind;
  record.firedAt = firedAt;
  record.readingBefore = readingBefore;
  record.leftRpm = leftDrive.velocity(rpm);
  record.rightRpm = rightDrive.velocity(rpm);
  record.batteryPercent = Brain.Battery.capacity();
  record.batteryMillivolts = Brain.Battery.voltage(volt) * 1000;
  record.heading = BrainInertial.rotation(degrees);
  record.cockMs = 0;
}

void finishShot() {
  record.cockMs = catapult::finishCocking();
  printShot(record);
}
