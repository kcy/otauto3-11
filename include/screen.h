// ============================================================================
// screen.h: what the brain screen shows while the robot runs
// ----------------------------------------------------------------------------
// Layer: ACTIONS
// ============================================================================
#pragma once

namespace screen {

// Redraw the status screen: team number, heading, both distance sensors and
// the mode (or run-and-shoot distance in Automation Mode).
// Call it every 30 ms or so from a loop.
void drawStatus();

} // namespace screen
