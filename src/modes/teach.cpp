// ============================================================================
// teach.cpp: Teach Mode's recorder
// ----------------------------------------------------------------------------
// See include/teach.h for what each function does, and "Teach Mode" in
// README.md for how to use it.
//
// How a recording goes:
//   1. E Up: "armed". The Touch LED turns orange. Nothing is saved yet.
//   2. The wheels move: recording starts. The recorder loop saves one
//      snapshot every 20 ms.
//   3. E Up again (or memory is full): recording stops. The still part at
//      the end is cut off, and what is left becomes a segment.
//
// All the segments share one block of memory, one after another:
//
//   | segment 1 | segment 2 | segment 3 |   free   |
//
// Next to every snapshot the recorder also saves what the two distance
// sensors read at that moment (sensorReadings, same numbering). Replay
// doesn't use them: they are printed so we can see what the sensors saw
// along the drive and at the place it ended.
//
// Only the recorder loop writes snapshots and finishes segments. The buttons
// just ask it to (armed / stopRequested), so the two never trip over each
// other.
// ============================================================================
#include "vex.h"

namespace teach {

namespace {
// Every segment's snapshots, one segment after another.
Snapshot snapshots[tuning::teachMaxSnapshots];
// What the distance sensors read when each snapshot was taken (mm).
// sensorReadings[i] goes with snapshots[i]. 9999 = nothing in view.
struct SensorReading {
  int16_t front; // frontDistance, faces the Load Zone
  int16_t back;  // backDistance, faces the bar
};
SensorReading sensorReadings[tuning::teachMaxSnapshots];
// segmentStart[k] is where segment k begins. segmentStart[segments] is where
// the next one will begin (the first free slot).
int segmentStart[tuning::teachMaxSegments + 1] = {0};
int segments = 0;
// Where the next snapshot goes while recording.
int writeIndex = 0;

State currentState = State::Ready;
bool stopRequested = false;
// The heading when this recording was armed: headings are measured from it.
double headingAtStart = 0;

// Segment k (0 = the first) as a Recording that replay() can use.
Recording segment(int k) {
  Recording r = {snapshots + segmentStart[k],
                 segmentStart[k + 1] - segmentStart[k]};
  return r;
}

double toSeconds(int snapshotCount) {
  return snapshotCount * tuning::teachSnapshotMs / 1000.0;
}

// Keep a number inside what a snapshot can hold.
int16_t toInt16(double value) {
  if (value > 32767) {
    return 32767;
  }
  if (value < -32768) {
    return -32768;
  }
  return (int16_t)value;
}

void lowBeep() { Brain.playNote(3, 1, 300); }  // "no" / thrown away
void highBeep() { Brain.playNote(6, 5, 150); } // "ok"

// Save what the distance sensors read now, to go with snapshot `index`.
void saveSensors(int index) {
  sensorReadings[index].front = toInt16(frontDistance.objectDistance(mm));
  sensorReadings[index].back = toInt16(backDistance.objectDistance(mm));
}

// Save one snapshot of where the robot is now.
void takeSnapshot() {
  Snapshot &s = snapshots[writeIndex];
  s.left = toInt16(leftDrive.position(degrees));
  s.right = toInt16(rightDrive.position(degrees));
  s.heading =
      toInt16((BrainInertial.rotation(degrees) - headingAtStart) * 10);
  s.conveyor = intake::state();
  s.arm = arm::takeNewCommand();
  saveSensors(writeIndex);
  writeIndex++;
}

// Stop recording: cut off the still part at the end and keep the segment.
void finishSegment() {
  int first = segmentStart[segments];

  // Walk back from the end to the last snapshot where a wheel was still
  // somewhere else: everything after it is the robot standing still.
  const Snapshot &end = snapshots[writeIndex - 1];
  int lastMoving = first;
  for (int i = writeIndex - 1; i >= first; i--) {
    if (abs(snapshots[i].left - end.left) > tuning::teachMoveThreshold ||
        abs(snapshots[i].right - end.right) > tuning::teachMoveThreshold) {
      lastMoving = i;
      break;
    }
  }
  // Keep a short still tail (5 snapshots = 0.1 s) so replay ends at rest
  int keepTo = lastMoving + 1 + 5;
  if (keepTo < writeIndex) {
    writeIndex = keepTo;
  }

  if (writeIndex - first < 10) {
    // Less than 0.2 s of driving: not worth keeping
    writeIndex = first;
    lowBeep();
  } else {
    segments++;
    segmentStart[segments] = writeIndex;
    highBeep();
  }
  stopRequested = false;
  currentState = State::Ready;
  touchLED.setColor(green);
}

// Wait until the clock reaches `time` (ms). Keeps snapshots evenly spaced.
void waitUntilTime(uint32_t time) {
  while (timer::system() < time) {
    wait(2, msec);
  }
}
} // namespace

int recorderTask() {
  uint32_t nextSnapshot = timer::system();
  while (1) {
    if (currentState == State::Armed) {
      // Waiting for the first movement. The recording begins with one
      // snapshot at the start (all zeros), then where the robot is now.
      if (fabs(leftDrive.position(degrees)) >= tuning::teachMoveThreshold ||
          fabs(rightDrive.position(degrees)) >= tuning::teachMoveThreshold) {
        Snapshot zero = {0, 0, 0, (int8_t)intake::state(), 0};
        snapshots[writeIndex] = zero;
        saveSensors(writeIndex);
        writeIndex++;
        takeSnapshot();
        currentState = State::Recording;
      }
    } else if (currentState == State::Recording) {
      if (stopRequested || writeIndex >= tuning::teachMaxSnapshots) {
        finishSegment(); // E Up, or memory is full
      } else {
        takeSnapshot();
      }
    }
    nextSnapshot += tuning::teachSnapshotMs;
    waitUntilTime(nextSnapshot);
  }
  return 0;
}

void startOrStopRecording() {
  if (currentState == State::Recording) {
    // Ask the recorder loop to stop, and wait until it has
    stopRequested = true;
    while (currentState == State::Recording) {
      wait(10, msec);
    }
    return;
  }

  if (currentState == State::Armed) {
    // Armed but the robot never moved: just cancel
    currentState = State::Ready;
    touchLED.setColor(green);
    lowBeep();
    return;
  }

  if (currentState != State::Ready) {
    return; // replaying or printing
  }

  // Is there room for another segment? (at least 1 second of memory)
  if (segments >= tuning::teachMaxSegments ||
      segmentStart[segments] + 50 > tuning::teachMaxSnapshots) {
    lowBeep();
    return;
  }

  // Everything is measured from here
  leftDrive.setPosition(0, degrees);
  rightDrive.setPosition(0, degrees);
  headingAtStart = BrainInertial.rotation(degrees);
  arm::takeNewCommand(); // forget arm commands from before this recording
  writeIndex = segmentStart[segments];
  stopRequested = false;
  touchLED.setColor(orange);
  highBeep();
  currentState = State::Armed; // the recorder loop takes it from here
}

void deleteLastSegment() {
  if (currentState != State::Ready || segments == 0) {
    return;
  }
  segments--;
  writeIndex = segmentStart[segments];
  lowBeep();
}

void replayLastSegment() {
  if (currentState != State::Ready || segments == 0) {
    lowBeep();
    return;
  }
  currentState = State::Replaying;
  touchLED.setColor(blue);
  replay(segment(segments - 1), tuning::teachReplayRate);
  touchLED.setColor(green);
  currentState = State::Ready;
}

void replayAllSegments() {
  if (currentState != State::Ready || segments == 0) {
    lowBeep();
    return;
  }
  currentState = State::Replaying;
  touchLED.setColor(blue);
  {
    // Keep the wheels between segments
    DriveTakeover takeover;

    // Each segment gets the heading it SHOULD start at: where the first one
    // started, plus how much the segments before it turned. That way a
    // small turning error in one segment isn't passed on to the next.
    double heading = BrainInertial.rotation(degrees);
    for (int k = 0; k < segments; k++) {
      Result r =
          replayFromHeading(segment(k), tuning::teachReplayRate, heading);
      if (r != Result::Done) {
        break; // cancelled or blocked: stop here
      }
      heading += recordedTurn(segment(k));
    }
  }
  touchLED.setColor(green);
  currentState = State::Ready;
}

void printWhenTouched() {
  if (!touchLED.pressing()) {
    return;
  }
  while (touchLED.pressing()) {
    wait(10, msec);
  }
  if (currentState != State::Ready) {
    return;
  }
  if (segments == 0) {
    // Nothing recorded: print a test line, to check the terminal works
    static int testNumber = 0;
    testNumber++;
    printf("// terminal test %d: Teach Mode, no segments recorded yet\n",
           testNumber);
    fflush(stdout);
    highBeep();
    return;
  }

  currentState = State::Printing;
  touchLED.setColor(purple);

  // The printout is C++ code: copy it from the VEX terminal into the
  // project. Each line is followed by a short pause so none get lost.
  printf("\n// ---- copy from here ----\n");
  for (int k = 0; k < segments; k++) {
    Recording r = segment(k);
    printf("// segment %d of %d: %.1f s, %d snapshots, turned %.1f degrees\n",
           k + 1, segments, toSeconds(r.count), r.count, recordedTurn(r));
    printf("const Snapshot segment%dData[] = {\n", k + 1);
    for (int i = 0; i < r.count; i++) {
      const Snapshot &s = r.snapshots[i];
      bool endOfLine = (i % 5 == 4) || (i == r.count - 1);
      printf("%s{%d, %d, %d, %d, %d},", (i % 5 == 0) ? "  " : " ", s.left,
             s.right, s.heading, s.conveyor, s.arm);
      if (endOfLine) {
        // The number of the line's first snapshot, as a comment: they go up
        // by 5, so a line lost on the way to the computer is easy to spot.
        printf(" // %d\n", i - i % 5);
      }
      if (endOfLine) {
        fflush(stdout);
        wait(tuning::teachPrintLineDelayMs, msec);
      }
    }
    printf("};\n");
    printf("const Recording segment%d = {segment%dData, %d};\n", k + 1, k + 1,
           r.count);
    fflush(stdout);
    wait(tuning::teachPrintLineDelayMs, msec);

    // What the distance sensors saw, as comments, so the lines above can
    // still be pasted into the project as they are.
    const SensorReading *sensors = sensorReadings + segmentStart[k];
    printf("// segment %d ended with: heading %.1f, front %d mm, back %d mm\n",
           k + 1, recordedTurn(r), sensors[r.count - 1].front,
           sensors[r.count - 1].back);
    printf("// segment %d sensors: front/back (mm) at each snapshot, "
           "9999 = nothing in view\n",
           k + 1);
    for (int i = 0; i < r.count; i++) {
      bool endOfLine = (i % 8 == 7) || (i == r.count - 1);
      if (i % 8 == 0) {
        printf("// %4d:", i);
      }
      printf(" %d/%d%s", sensors[i].front, sensors[i].back,
             endOfLine ? "\n" : ",");
      if (endOfLine) {
        fflush(stdout);
        wait(tuning::teachPrintLineDelayMs, msec);
      }
    }
  }
  printf("// ---- to here: %d segments, %d snapshots ----\n", segments,
         segmentStart[segments]);
  printf("// Check: each data line ends with // and a number that goes up by "
         "5. A skipped or broken number means that line was lost: print "
         "again.\n");
  fflush(stdout);

  highBeep();
  touchLED.setColor(green);
  currentState = State::Ready;
}

State state() { return currentState; }

int segmentCount() { return segments; }

double secondsUsed() { return toSeconds(segmentStart[segments]); }

double secondsRecording() {
  if (currentState != State::Recording) {
    return 0;
  }
  return toSeconds(writeIndex - segmentStart[segments]);
}

double lastSegmentSeconds() {
  if (segments == 0) {
    return 0;
  }
  return toSeconds(segmentStart[segments] - segmentStart[segments - 1]);
}

} // namespace teach
