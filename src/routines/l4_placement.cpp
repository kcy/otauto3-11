// ============================================================================
// l4_placement.cpp: placing Y0, Y1 and Y2 on L4, one step at a time
// ----------------------------------------------------------------------------
// The plan is in notebook/l4-placement-plan-2026-12-15.md. Its 9 steps are
// the 9 cases in runL4Step() below.
//
// In Semi-Auto, L3 (click the left joystick) runs ONE step:
//   tap          run the next step. If it finishes, the count moves on;
//                if not (cancelled, blocked, not taught yet), it stays, so
//                the next tap tries the same step again.
//   hold 1 s     back to step 1 (put the robot in the start box first)
//
// Each step starts where the step before it really ended, so run them in
// order without moving the robot in between. The brain screen shows the
// next step ("L4 next | 3 of 9").
//
// The drives are Teach Mode recordings (src/routines/l4_paths.cpp). A step
// whose recording isn't taught yet beeps and does nothing, so the sequence
// grows as the paths are taught.
//
// NOT YET TESTED ON THE ROBOT.
// ============================================================================
#include "vex.h"

namespace {
const int lastStep = 9;
int nextStep = 1;

// Which way the robot SHOULD be pointing when the next drive starts. Set in
// the start box (step 1), then each drive adds the turn it recorded. Like
// Teach Mode's "replay all", this stops a small turning error in one drive
// from being passed on to the next.
double plannedHeading = 0;

// Has this path been taught? If not, say so and beep.
bool isTaught(const Recording &path, const char *name) {
  if (path.count < 2) {
    printf("l4: %s is not taught yet\n", name);
    fflush(stdout);
    Brain.playNote(3, 1, 300); // low beep
    return false;
  }
  return true;
}

// Play one recorded drive, starting from plannedHeading.
Result drivePath(const Recording &path, const char *name) {
  if (!isTaught(path, name)) {
    return Result::NotReady;
  }
  Result r = replayFromHeading(path, tuning::teachReplayRate, plannedHeading);
  if (r == Result::Done) {
    plannedHeading += recordedTurn(path);
  }
  return r;
}

// Drive straight at `heading` (degrees, as BrainInertial.rotation() gives
// it) at `speed` percent until `arrived` says so, then stop.
// It always drives at least `minInches` first (measured by the wheels)
// before it listens to `arrived`, so one odd sensor reading at the start
// can't skip the leg. It never drives more than `maxInches`, so a sensor
// that doesn't see what it should can't send the robot into something.
// `leg` is the leg's name for the terminal, which says what ended it.
Result driveUntil(const char *leg, double heading, int speed,
                  double minInches, double maxInches, bool (*arrived)()) {
  leftDrive.setPosition(0, degrees);
  rightDrive.setPosition(0, degrees);
  double minDegrees = minInches * tuning::motorDegreesPerInch;
  double maxDegrees = maxInches * tuning::motorDegreesPerInch;
  uint32_t started = timer::system();
  while (true) {
    double travelled = (fabs(leftDrive.position(degrees)) +
                        fabs(rightDrive.position(degrees))) /
                       2;
    if (travelled >= minDegrees && arrived()) {
      printf("l4: %s ended on its sensor after %.1f in\n", leg,
             travelled / tuning::motorDegreesPerInch);
      fflush(stdout);
      break;
    }
    if (travelled >= maxDegrees) {
      printf("l4: %s drove its full %.1f in\n", leg, maxInches);
      fflush(stdout);
      break;
    }
    if (cancelRequested()) {
      return Result::Cancelled;
    }
    if (timer::system() - started > (uint32_t)tuning::l4LegTimeoutMs) {
      drive::move(0, 0);
      return Result::TimedOut;
    }
    drive::headingStep(heading, speed); // holds the heading as it drives
  }
  drive::move(0, 0);
  return Result::Done;
}

// Step 1 as moves: the same route as the recording, without its pauses,
// and each straight leg ends on a sensor reading, so it ends in the same
// place even if the start was a little off. Numbers: tuning.h, "Step 1".
Result startToY0DropByMoves() {
  DriveTakeover takeover;
  double start = plannedHeading;

  // How far each leg may stop early when its sensor reaches its number
  // (0 = the sensors don't stop the legs; the wheels measure the distance)
  double window = tuning::l4Y0StopOnSensors ? tuning::l4SensorWindowInches : 0;

  // 1. Straight out of the start box (a front reading of 0 means "no good
  //    reading", so it doesn't count)
  printf("l4: leg 1 starts, front %.0f mm\n", frontDistance.objectDistance(mm));
  fflush(stdout);
  Result r = driveUntil("leg 1", start, tuning::l4MoveSpeed,
                        tuning::l4Y0Leg1Inches - window, tuning::l4Y0Leg1Inches,
                        [] {
                          double front = frontDistance.objectDistance(mm);
                          return front > 0 && front <= tuning::l4Y0FrontMm;
                        });
  printf("l4: leg 1 ended, front %.0f mm\n", frontDistance.objectDistance(mm));
  fflush(stdout);
  if (r != Result::Done) {
    return r;
  }

  // 2. One turn (the recording took three, with pauses)
  drive::turnTo((int)round(start + tuning::l4Y0TurnDegrees));

  // 3. Straight on
  printf("l4: leg 2 starts, back %.0f mm\n", backDistance.objectDistance(mm));
  fflush(stdout);
  r = driveUntil("leg 2", start + tuning::l4Y0TurnDegrees, tuning::l4MoveSpeed,
                 tuning::l4Y0Leg2Inches - window, tuning::l4Y0Leg2Inches, [] {
                   return backDistance.objectDistance(mm) >= tuning::l4Y0BackMm;
                 });
  printf("l4: leg 2 ended, back %.0f mm\n", backDistance.objectDistance(mm));
  fflush(stdout);
  if (r != Result::Done) {
    return r;
  }

  // 4. Point the way the recording ended
  drive::turnTo((int)round(start + tuning::l4Y0FinalDegrees));
  printf("l4: step 1 ended, front %.0f mm, back %.0f mm, heading %.1f\n",
         frontDistance.objectDistance(mm), backDistance.objectDistance(mm),
         BrainInertial.rotation(degrees) - start);
  fflush(stdout);
  plannedHeading = start + tuning::l4Y0FinalDegrees;
  return Result::Done;
}

// Put the bag on L4: conveyor off, arm to the top (it slows near the top),
// then a moment for the bag to slide off. The arm stays up: each drop step
// says where it goes next.
Result putBagOnL4() {
  intake::stop();
  arm::raiseToL4();
  return waitFor(tuning::l4DropPauseMs);
}

// Drive to the approach point, start the conveyor, then drive in to the bag.
Result pickUp(const Recording &toApproach, const char *approachName,
              const Recording &toBag, const char *bagName) {
  // Both drives must be taught before the robot moves at all, or it would
  // stop at the approach point and the next tap would drive it again.
  if (!isTaught(toApproach, approachName) || !isTaught(toBag, bagName)) {
    return Result::NotReady;
  }
  Result r = drivePath(toApproach, approachName);
  if (r != Result::Done) {
    return r;
  }
  intake::start();
  return drivePath(toBag, bagName);
}

Result runL4Step(int step) {
  switch (step) {
  case 1: // Start box -> Y0 drop spot
    plannedHeading = BrainInertial.rotation(degrees);
    if (tuning::l4Y0ByMoves) {
      return startToY0DropByMoves(); // faster: see tuning.h, "Step 1"
    }
    return drivePath(startToY0Drop, "startToY0Drop");
  case 2: { // Drop Y0, then the arm all the way down
    Result r = putBagOnL4();
    arm::lower();
    return r;
  }
  case 3: // To Y1: approach point, conveyor on, in to Y1
    return pickUp(y0DropToY1Approach, "y0DropToY1Approach", y1ApproachToY1,
                  "y1ApproachToY1");
  case 4: // Y1 -> Y1 drop spot
    return drivePath(y1ToY1Drop, "y1ToY1Drop");
  case 5: { // Drop Y1, then the arm all the way down
    Result r = putBagOnL4();
    arm::lower();
    return r;
  }
  case 6: // To Y2: approach point, conveyor on, in to Y2
    return pickUp(y1DropToY2Approach, "y1DropToY2Approach", y2ApproachToY2,
                  "y2ApproachToY2");
  case 7: // Y2 -> Y2 drop spot
    return drivePath(y2ToY2Drop, "y2ToY2Drop");
  case 8: { // Drop Y2, then the arm to the height that clears the catapult
    Result r = putBagOnL4();
    arm::startMovingToFiringHeight();
    return r;
  }
  case 9: // Y2 drop spot -> Load Zone (then the shuttle trips begin)
    return drivePath(y2DropToLoadZone, "y2DropToLoadZone");
  }
  return Result::NotReady;
}
} // namespace

void l4NextStep() {
  int step = nextStep;
  Result r = runL4Step(step);
  const char *result = r == Result::Done        ? "done"
                       : r == Result::Cancelled ? "cancelled"
                       : r == Result::TimedOut  ? "blocked"
                                                : "not ready";
  printf("l4,step,%d,%s\n", step, result);
  fflush(stdout);
  if (r == Result::Done) {
    nextStep = step < lastStep ? step + 1 : 1;
    Brain.playNote(6, 5, 150); // high beep: on to the next step
  }
}

void l4BackToStep1() {
  nextStep = 1;
  Brain.playNote(5, 1, 300);
}

int l4StepToRun() { return nextStep; }
