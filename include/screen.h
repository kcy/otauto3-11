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

// Draw the "Last shot" page: the shot readout from the last shuttle trip
// (see ShotRecord in routines.h).
void drawLastShot();

// Check the brain's arrow buttons (Left = status page, Right = last shot
// page) and draw the page that is showing. Call it every 30 ms or so.
void update();

} // namespace screen
