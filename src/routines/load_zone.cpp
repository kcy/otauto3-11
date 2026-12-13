// ============================================================================
// load_zone.cpp: drive back to the Load Zone
// ----------------------------------------------------------------------------
// Drives forward along the wall until the front sensor reads
// tuning::loadZoneDis, then stops. Gives up after
// tuning::shuttleLegTimeoutMs. The driver can cancel by pushing the left
// joystick hard forward or back.
//
// The left and right speeds differ on purpose: the difference keeps the
// robot pressed against the wall (see tuning.h).
// ============================================================================
#include "vex.h"

Result returnToLoadZone() {
  DriveTakeover takeover;
  drive::move(tuning::shuttleForwardLeft, tuning::shuttleForwardRight);
  return waitUntil(
      [] { return frontDistance.objectDistance(mm) <= tuning::loadZoneDis; },
      tuning::shuttleLegTimeoutMs);
}
