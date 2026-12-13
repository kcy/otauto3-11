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

// Draw the "Last shot" page: the shot readout from the last shot
// (see ShotRecord in routines.h).
void drawLastShot();

// Draw the Teach Mode page: what the recorder is doing, what is in memory,
// and how well the last replay followed its recording.
void drawTeach();

// Check the brain's arrow buttons and draw the page that is showing. Call
// it every 30 ms or so.
//   Starter, Semi-Auto:  Left = status page, Right = last shot page
//   Teach:               Left = Teach page,  Right = status page
void update();

} // namespace screen
