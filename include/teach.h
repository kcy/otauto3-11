// ============================================================================
// teach.h: Teach Mode's recorder (src/modes/teach.cpp)
// ----------------------------------------------------------------------------
// Teach Mode records the driver's driving in pieces called segments. Each
// segment starts where the robot stands, so if the robot isn't moved between
// them, the segments join up into one path.
//
// Recordings live in the brain's memory and are lost when the program stops.
// To keep one, print it (tap the Touch LED) and paste the printout into the
// code: see "Teach Mode" in README.md.
//
// Layer: MODES
// ============================================================================
#pragma once

namespace teach {

// The recorder's loop. Teach Mode starts it as a task; it takes a snapshot
// every tuning::teachSnapshotMs while a recording is running.
int recorderTask();

// E Up tap. Not recording: get ready to record (the recording itself starts
// when the wheels first move). Recording: stop and keep the segment.
void startOrStopRecording();

// E Up hold: throw away the last segment (an "undo" for a bad take).
void deleteLastSegment();

// F Down tap: replay the last segment from where the robot stands.
void replayLastSegment();

// F Down hold: replay every segment in order. Put the robot back where the
// first segment started.
void replayAllSegments();

// Call this every loop: when the Touch LED is tapped, it prints every
// segment to the VEX terminal as code, ready to paste. With nothing
// recorded, it prints one numbered test line (to check the terminal works).
void printWhenTouched();

// What the recorder is doing right now (for the brain screen).
enum class State {
  Ready,     // nothing happening
  Armed,     // waiting for the wheels to move, then it records
  Recording, // taking snapshots
  Replaying,
  Printing
};
State state();

int segmentCount();         // how many segments are in memory
double secondsUsed();       // total length of all segments (seconds)
double secondsRecording();  // length of the segment being recorded now
double lastSegmentSeconds(); // length of the last finished segment

} // namespace teach
