// ============================================================================
// routines.h: the automation pieces, in src/routines/
// ----------------------------------------------------------------------------
// A routine is one job the robot can do by itself, built from actions
// (drive::, arm::, catapult::, intake::). Semi-Auto runs a routine when a
// button is pressed; later, Full Auto will run routines one after another.
//
// Small routines chain into bigger ones. A "trip" is a shot followed by the
// drive back:   barTrip()  =  barShot()  then  returnToLoadZone()
//
// To add a routine: see "How to add a routine" in README.md.
//
// Layer: ROUTINES (uses actions; used by modes)
// ============================================================================
#pragma once

// ---------------------------------------------------------------------------
// Shots: get to the firing point and fire. They return as soon as the bag is
// in the air; the catapult is still cocking (see finishShot below).
// ---------------------------------------------------------------------------

// Bar shot (src/routines/bar_shot.cpp): reverse to the bar, slow down, press
// against it, pause, fire. Takes no settings: the bar fixes where the robot
// is and it is standing still, so there is nothing to choose.
Result barShot();

// Momentum shot (src/routines/momentum_shot.cpp): reverse toward the bar and
// fire while still moving. `shot` says where to fire and how fast to reverse:
//   momentumShot(tuning::momentumL3);
Result momentumShot(const tuning::MomentumShot &shot);

// ---------------------------------------------------------------------------
// Driving
// ---------------------------------------------------------------------------

// Drive forward along the wall until the front sensor reads
// tuning::loadZoneDis (back in the Load Zone), then stop
// (src/routines/load_zone.cpp).
Result returnToLoadZone();

// ---------------------------------------------------------------------------
// Trips: a shot, then back to the Load Zone. These take no settings, so they
// can go on a button (onPress only accepts routines with no inputs).
// ---------------------------------------------------------------------------

// barShot(), then returnToLoadZone(). Semi-Auto F Up.
Result barTrip();

// momentumShot(tuning::momentumL3), then returnToLoadZone().
Result momentumTrip();

// ---------------------------------------------------------------------------
// L4 placement (src/routines/l4_placement.cpp): placing Y0, Y1 and Y2 on L4,
// one step per button press. The drives are Teach Mode recordings
// (include/l4_paths.h). Semi-Auto L3: tap = next step, hold = back to step 1.
// ---------------------------------------------------------------------------

// Run the next step of the L4 sequence. If it finishes, the count moves on;
// if not (cancelled, blocked, or its path isn't taught yet), it stays.
void l4NextStep();

// Go back to step 1 (put the robot in the start box first).
void l4BackToStep1();

// The step the next L3 tap will run (1 to 9).
int l4StepToRun();

// ---------------------------------------------------------------------------
// The shot readout (src/routines/shot_readout.cpp): what the robot measured
// at the moment of its last shot. Shown on the brain screen's "Last shot"
// page, and printed to the VEX terminal in VS Code as one line per shot.
// ---------------------------------------------------------------------------
struct ShotRecord {
  int number = 0;          // shot count since the program started (0 = none yet)
  const char *kind = "";   // which shot it was: "bar" or "momentum"
  int trigger = 0;         // back sensor reading that started the shot (mm):
                           // bar shot = when it found the bar, before it
                           // pressed on it; momentum shot = when it fired
  int readingBefore = 0;   // the back sensor reading just before that (mm)
  int atFire = 0;          // back sensor reading at the moment it fired (mm).
                           // For a bar shot: where the robot really fired from
  int leftRpm = 0;         // left wheel speed when it fired (about 0 for a bar shot)
  int rightRpm = 0;        // right wheel speed when it fired
  int batteryPercent = 0;
  int batteryMillivolts = 0;
  double heading = 0;      // degrees, when it fired
  // The cock this shot was FIRED FROM (the one before it, not the re-cock
  // after it; that one is on the next shot's line and its own cock line).
  int cockMs = 0;          // how long that cock took (ms)
  int cockTravel = 0;      // how far the catapult motors pulled back (degrees)
  const char *cockStoppedBy = ""; // why cocking stopped (see catapult::CockReport)
  int cockMotorTempC = 0;  // catapult motor temperature after cocking (Celsius)
};

// The last shot's readout (number == 0 until the first shot).
const ShotRecord &lastShot();

// Shot routines call this at the moment they fire. It notes the wheel
// speeds, battery, heading, back sensor and the cock it is firing from; the
// routine passes in what kind of shot it is and the two sensor readings that
// started the shot.
void recordShotFired(const char *kind, int trigger, int readingBefore);

// Trips call this after the shot: it waits for the catapult to finish
// cocking, notes how long that took, and prints the readout line.
void finishShot();

// ---------------------------------------------------------------------------
// Replay (src/routines/replay.cpp): drive a recorded path again
// ---------------------------------------------------------------------------

// Replay `recording` from where the robot stands. The robot follows the
// recorded wheel positions (how far) and the recorded heading (which way).
//   rate          1.0 = the speed it was recorded at, 1.5 = 50% faster
//   Result::Done       it reached the end of the recording
//   Result::Cancelled  the driver cancelled it
//   Result::TimedOut   the robot fell too far behind (something is in the way)
//   Result::NotReady   the recording is empty
Result replay(const Recording &recording, double rate = 1.0);

// The same, but the recording's heading is measured from `startHeading`
// (degrees, as BrainInertial.rotation() gives it) and not from where the
// robot points now. Use it to play segments one after another: giving each
// the heading it SHOULD start at stops small turning errors from adding up.
Result replayFromHeading(const Recording &recording, double rate,
                         double startHeading);

// How much the robot turned over the whole recording (degrees).
double recordedTurn(const Recording &recording);

// How well the last replay followed its recording. Shown on the Teach page
// of the brain screen and printed to the VEX terminal.
struct ReplayReport {
  int number = 0;            // replay count since the program started (0 = none yet)
  Result result = Result::Done;
  double seconds = 0;        // how long the replay took
  double maxDistanceError = 0; // biggest distance error on the way (degrees of wheel turn)
  double endDistanceError = 0; // distance error at the end
  double maxHeadingError = 0;  // biggest heading error on the way (degrees)
  double endHeadingError = 0;  // heading error at the end
};
const ReplayReport &lastReplay();

