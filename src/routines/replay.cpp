// ============================================================================
// replay.cpp: drive a recorded path again
// ----------------------------------------------------------------------------
// A recording is a list of snapshots, 20 ms apart: where each wheel was and
// which way the robot pointed (see recording.h). replay() steps through them
// at the same pace. At every step it works out:
//
//   1. The plan: how fast the wheels were turning at this point of the
//      recording, split into "forward" and "turn".
//   2. How far along the robot really is (the average of the two wheels).
//      Behind the recording? Add some forward speed. Ahead? Take some off.
//   3. Which way the robot really points (the inertial sensor). Off to one
//      side? Add some turn to bring it back.
//
// Distance comes from the wheels and direction from the inertial sensor,
// because the sensor still reads true when a wheel slips in a turn.
//
// The conveyor and the arm: whenever the conveyor was switched (on, off or
// reverse) during the recording, replay switches it at the same point. Only
// the switches are repeated, so whatever the conveyor is doing when the
// replay starts carries on until the recording switched it. Arm commands
// (R Up, R Down) are given again at the point they were given, and run in
// the background so the robot keeps driving while the arm moves.
//
// The corrections are the "P" of a PID: correction = error x strength
// (tuning::replayDistanceKp and tuning::replayHeadingKp).
//
// The driver can cancel by pushing the left joystick hard forward or back.
// ============================================================================
#include "vex.h"

namespace {
ReplayReport report;

// Wait until the clock reaches `time` (ms). Keeps the steps evenly spaced.
void waitUntilTime(uint32_t time) {
  while (timer::system() < time) {
    wait(2, msec);
  }
}

// A value part-way between `from` and `to`. part = 0 gives `from`, 1 gives `to`.
double between(double from, double to, double part) {
  return from + (to - from) * part;
}

void printReport(const ReplayReport &r) {
  if (r.number == 1) {
    printf("replay,result,seconds,maxDistErr,endDistErr,maxHeadErr,endHeadErr\n");
  }
  const char *result = r.result == Result::Done        ? "done"
                       : r.result == Result::Cancelled ? "cancelled"
                       : r.result == Result::TimedOut  ? "blocked"
                                                       : "notReady";
  printf("%d,%s,%.1f,%.0f,%.0f,%.1f,%.1f\n", r.number, result, r.seconds,
         r.maxDistanceError, r.endDistanceError, r.maxHeadingError,
         r.endHeadingError);
  fflush(stdout);
}
} // namespace

const ReplayReport &lastReplay() { return report; }

double recordedTurn(const Recording &recording) {
  if (recording.count < 1) {
    return 0;
  }
  return recording.snapshots[recording.count - 1].heading / 10.0;
}

Result replay(const Recording &recording, double rate) {
  return replayFromHeading(recording, rate, BrainInertial.rotation(degrees));
}

Result replayFromHeading(const Recording &recording, double rate,
                         double startHeading) {
  if (recording.count < 2 || rate <= 0) {
    Brain.playNote(3, 1, 300); // low beep: nothing to replay
    return Result::NotReady;
  }

  // From here the routine drives, not the joysticks
  DriveTakeover takeover;

  // Wheel positions are measured from here, like in the recording
  leftDrive.setPosition(0, degrees);
  rightDrive.setPosition(0, degrees);

  report.number++;
  report.maxDistanceError = 0;
  report.maxHeadingError = 0;
  Result result = Result::Done;

  const Snapshot *snapshots = recording.snapshots;
  const int last = recording.count - 1;
  // Turns "degrees per snapshot" into rpm (360 degrees a minute = 1 rpm)
  const double perSnapshotToRpm = (1000.0 / tuning::teachSnapshotMs) / 6.0;

  double playhead = 0; // where we are in the recording, in snapshots
  int checkedTo = 0; // snapshots up to here have been checked for a
                     // conveyor switch or an arm command
  int settleLeft = tuning::replaySettleMs / tuning::teachSnapshotMs;
  double distanceError = 0;
  double headingError = 0;
  uint32_t started = timer::system();
  uint32_t nextStep = started;

  while (true) {
    if (cancelRequested()) {
      result = Result::Cancelled;
      break;
    }

    // The two snapshots either side of the playhead, and how far between
    // them we are (0 to 1)
    int i = (int)playhead;
    if (i > last - 1) {
      i = last - 1;
    }
    double part = playhead - i;
    if (part > 1) {
      part = 1;
    }
    const Snapshot &before = snapshots[i];
    const Snapshot &after = snapshots[i + 1];
    bool atTheEnd = playhead >= last;

    // 0. The conveyor and the arm: did the driver switch the conveyor or
    //    give an arm command between the last snapshot we checked and here?
    //    Then do the same now.
    int reached = atTheEnd ? last : (int)playhead;
    while (checkedTo < reached) {
      checkedTo++;
      const Snapshot &s = snapshots[checkedTo];
      if (s.conveyor != snapshots[checkedTo - 1].conveyor) {
        intake::setState(s.conveyor);
      }
      if (s.arm != arm::noCommand) {
        arm::startCommand(s.arm);
      }
    }

    // 1. The plan: how fast each wheel was turning here (0 once we are at
    //    the end and just settling).
    //    The motors only report a new position about every 40 ms, so in the
    //    recording a wheel often seems to stop for one snapshot and then
    //    jump twice as far. Speed from one snapshot to the next would then
    //    go stop, fast, stop, fast, and the robot would jerk. So we measure
    //    the speed over 3 snapshots (from one before to one after), which
    //    smooths that out.
    double plannedLeft = 0;
    double plannedRight = 0;
    if (!atTheEnd) {
      int from = i > 0 ? i - 1 : 0;
      int to = i + 2 <= last ? i + 2 : last;
      int steps = to - from;
      plannedLeft = (snapshots[to].left - snapshots[from].left) / (double)steps *
                    perSnapshotToRpm * rate;
      plannedRight = (snapshots[to].right - snapshots[from].right) /
                     (double)steps * perSnapshotToRpm * rate;
    }
    double plannedForward = (plannedLeft + plannedRight) / 2;
    double plannedTurn = (plannedLeft - plannedRight) / 2;

    // 2. How far along are we? (the average of the two wheels)
    double recordedDistance = (between(before.left, after.left, part) +
                               between(before.right, after.right, part)) /
                              2;
    double actualDistance =
        (leftDrive.position(degrees) + rightDrive.position(degrees)) / 2;
    distanceError = recordedDistance - actualDistance;
    if (fabs(distanceError) > tuning::replayMaxBehind) {
      result = Result::TimedOut; // something is blocking the robot
      break;
    }

    // 3. Which way are we pointing? (from the inertial sensor)
    double recordedHeading =
        between(before.heading, after.heading, part) / 10.0;
    double actualHeading = BrainInertial.rotation(degrees) - startHeading;
    headingError = recordedHeading - actualHeading;

    if (fabs(distanceError) > report.maxDistanceError) {
      report.maxDistanceError = fabs(distanceError);
    }
    if (fabs(headingError) > report.maxHeadingError) {
      report.maxHeadingError = fabs(headingError);
    }

    // 4. Plan + correction. Turning right (clockwise) makes the heading go
    //    up and needs the left side faster, so the turn is added on the left.
    double forwardRpm = plannedForward + tuning::replayDistanceKp * distanceError;
    double turnRpm = plannedTurn + tuning::replayHeadingKp * headingError;
    drive::moveRpm(forwardRpm + turnRpm, forwardRpm - turnRpm);

    // Move the playhead on. At the end, keep correcting for a moment so the
    // robot settles, then finish.
    if (atTheEnd) {
      if (settleLeft <= 0) {
        break;
      }
      settleLeft--;
    } else {
      playhead += rate;
      if (playhead > last) {
        playhead = last;
      }
    }

    nextStep += tuning::teachSnapshotMs;
    waitUntilTime(nextStep);
  }

  report.result = result;
  report.seconds = (timer::system() - started) / 1000.0;
  report.endDistanceError = distanceError;
  report.endHeadingError = headingError;
  printReport(report);
  return result;
}
