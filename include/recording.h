// ============================================================================
// recording.h: what a recorded drive is
// ----------------------------------------------------------------------------
// Teach Mode records the driver's driving as a list of snapshots, taken
// tuning::teachSnapshotMs apart (20 ms = 50 a second). replay() makes the
// robot drive the same path again. See "Teach Mode" in README.md.
//
// Layer: ACTIONS (used by routines and modes)
// ============================================================================
#pragma once

// Where the robot was at one moment. Everything is measured from the moment
// the recording started, so a recording can be replayed from anywhere.
struct Snapshot {
  int16_t left;    // left wheel position (degrees the wheel motor has turned)
  int16_t right;   // right wheel position (degrees)
  int16_t heading; // heading change (tenths of a degree: 905 = 90.5 degrees)
  int8_t conveyor; // the conveyor: 1 = on (pulling in), -1 = reverse, 0 = off
  int8_t arm;      // an arm command given at this moment: 0 = none,
                   // 1 = raise to L4 (R Up), 2 = lower (R Down tap),
                   // 3 = to the firing height (R Down hold)
  // Older recordings have only three or four numbers; the missing ones
  // count as 0.
};

// One recorded drive: a list of snapshots and how many there are.
struct Recording {
  const Snapshot *snapshots;
  int count;
};
