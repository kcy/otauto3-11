// ============================================================================
// tuning.h: every number you might want to adjust, in one place
// ----------------------------------------------------------------------------
// To tune the robot, change a number here, then Build and Download again.
// Each value says its units and what happens when you make it bigger.
//
// What is NOT here: the step-by-step paths of the original Automation Mode
// (in src/legacy/legacy_automation.cpp). Those numbers only make sense inside
// their routine, so they stay next to the code that uses them.
//
// Units: distances from the distance sensors are in mm, arm angles in
// degrees, speeds in percent (-100 to 100), times in milliseconds (ms).
// ============================================================================
#pragma once

namespace tuning {

// ---------------------------------------------------------------------------
// Driving with the joysticks
// ---------------------------------------------------------------------------

// Joystick "dead zone": stick movement smaller than this is ignored, so the
// robot doesn't creep when the sticks are not quite centered.
const int forwardDeadband = 10; // Axis A (forward/back)
const int turnDeadband = 13;    // Axis C (turning)

// How strongly Axis C turns the robot (0 to 1). Bigger = sharper turns.
const double turnScale = 0.6;

// Wall-run steering assist (Automation Mode only). When the robot faces the
// wall direction (heading between wallHeadingMin and wallHeadingMax) and the
// stick is pushed harder than wallAssistMinStick, the left side gets an
// extra wallAssistOffset so the robot stays pressed against the wall.
const double wallHeadingMin = -105;
const double wallHeadingMax = -75;
const int wallAssistMinStick = 70;
const int wallAssistOffset = 13;
const double wallAssistTurnScale = 0.5;

// ---------------------------------------------------------------------------
// Arm (degrees; 0 = all the way down)
// ---------------------------------------------------------------------------

// The arm must be above this angle before the catapult may fire, or the
// catapult would hit it. Firing with the arm lower just beeps.
const double armClearOfCatapult = 200;

// "Firing height": where R Down (hold) sends the arm. Safely above
// armClearOfCatapult.
const double armFiringHeight = 270;

// Below this angle the arm motor uses "brake"; above it, "hold" (actively
// keeps the arm up against gravity).
const double armHoldAbove = 80;

// Raising to L4: the arm goes up until it is past armL4Reached degrees and
// has slowed below armL4SettledRpm (it has reached the top).
const double armL4Reached = 150;
const double armL4SettledRpm = 7;

// Slowing the arm before it drops the Bean Bag on L4: once the arm is past
// armL4SlowFrom degrees, it carries on at armL4SlowSpeed percent, not 100.
// A slower finish puts the bag down more gently, so it is less likely to
// push the bags already there.
//   armL4SlowSpeed = 100  no slow-down (how it has always worked)
//   armL4SlowSpeed = 40   a gentle finish; try this first
// Don't go below about 15: the arm has to keep moving faster than
// armL4SettledRpm until it reaches the top.
// armL4SlowFrom can't be less than armL4Reached. Bigger = slows down later.
const double armL4SlowFrom = 220;
const double armL4SlowSpeed = 40;

// Lowering: the arm counts as "down" when it slows below this speed (rpm).
const double armDownStallRpm = 8;

// ---------------------------------------------------------------------------
// Catapult
// ---------------------------------------------------------------------------

// Fire button: how long the motors spin backward to release the catapult.
const int fireReleaseMs = 300;

// Cocking: the catapult counts as cocked when its motors have STOPPED MOVING
// (it is pushing against its stop): less than cockStillDegrees of movement
// in the last cockStillMs. Near the end of the pull the rubber bands are
// tight and the motors slow down, but they are still moving, so they keep
// pulling. (The old rule, "slower than 3 rpm", stopped too early about half
// the time.) cockTimeoutMs is the longest it will try, in case it never stops.
// It was 2300, but a full cock takes longer than that: the robot's first cock
// log showed the motors still turning hard when 2.3 s ran out, and the
// catapult was not fully back. Normally a cock ends by "still" well before
// this limit; if the cock log says "timeout", find out why before raising it.
const double cockStillDegrees = 3;
const int cockStillMs = 250;
const int cockTimeoutMs = 4000;

// HOW FAR TO COCK: two ways to choose from. Every way of cocking uses the
// one picked here (F Down, R3, E Up, the trips) except startup, which always
// cocks full so the arm can settle into its starting spot. That makes the
// first shot after startup a full-power shot.
//
//   true  = STRETCH (the new way): count from where the rubber bands start
//           stretching, set by cockStretchPercent below.
//   false = TRAVEL (the earlier way): count from where the cock started,
//           set by cockPercent below.
//
// Why two? The first part of every cock is slack: the motors spin freely
// (about 120 rpm) before they catch the catapult. The slack changes from shot
// to shot (600-700 degrees on 2026-12-13), so TRAVEL stops at a slightly
// different stretch each time. STRETCH notices the moment the motors slow
// down (the bands are loading) and counts from there, so the slack doesn't
// matter. To go back to the earlier way, change true to false.
const bool cockFromStretch = true;

// STRETCH: how far to stretch the bands, as a percent of a full stretch
// (fullStretchDegrees, from the moment the motors slow down to the end stop).
//   100 = full: pull until it stops against the end stop
//    90 = stop after 90% of fullStretchDegrees (a gentler shot), and so on
// Change it in steps of 2-5 and take several shots at each step.
//
// Bar shot results (2026-12-13, 600 ms press, 6 shots per round):
//    90  mostly L2; those that reached L3 slid off or went over (2 rounds)
//    94  4 on L2, 2 on L3 and stayed   <- set now
//   100  reached L3 but bounced off, or overshot
// Next to try: 97. Take 12-15 shots per setting if you can: 6 is a small
// sample.
const int cockStretchPercent = 94;

// How far the motors turn from the moment they slow down to the end stop.
// Measured on the robot (2026-12-13): 592-611 degrees. If the robot is
// rebuilt, read afterLoadDeg in the cock log for a few full cocks
// (cockStretchPercent = 100) and put the average here.
const int fullStretchDegrees = 600;

// How the robot spots the bands loading: the motor speed falls below this
// share of the fastest speed so far in that cock (0.85 = 85%). It compares
// with its own fastest speed, not a fixed number, so a weaker battery (which
// spins slower) doesn't fool it. Turning freely the speed wobbles about 5%;
// when the bands load it drops about 25%.
const double cockLoadSpeedFraction = 0.85;

// STRETCH only: if a cock stops (the motors can't pull any further) this many
// degrees or more before its target, the log says "short" and the brain
// beeps: the shot will be weak. Usually it means the battery is low.
const int cockShortDegrees = 30;

// TRAVEL: how far to cock, as a percent of a full cock (fullCockDegrees).
//   100 = full: pull until it stops against the end stop
//    90 = stop after 90% of fullCockDegrees (a gentler shot), and so on
// 97 put 6 of 6 bar shots on L3 in one round, but not in every round,
// because of the slack (see above).
const int cockPercent = 97;

// TRAVEL: how far the motors turn for a full cock, from released to the end
// stop. Measured on the robot (2026-12-13): 1182-1301 degrees, about 1250.
const int fullCockDegrees = 1250;

// Both ways: F Down after a partial cock does not pull further; it only
// finishes a cock that was cut short. Turn the robot on with the catapult
// released (fired), so the startup cock is measured from the bottom too.

// ---------------------------------------------------------------------------
// Semi-Auto trips: Load Zone -> shot -> Load Zone
// ---------------------------------------------------------------------------
// A trip is a shot routine followed by returnToLoadZone(). There are two
// shots: the bar shot (F Up) and the momentum shot (L3, to compare).

// Where returnToLoadZone() stops, as the front sensor reading (mm).
// To find a value: park the robot where it should stop, read Frontdis on the
// brain screen and use that number.
const int loadZoneDis = 182;

// Drive speeds (left, right) on the way back to the Load Zone. The sides
// differ on purpose: the difference keeps the robot pressed against the wall
// while it drives.
const int shuttleForwardLeft = 84;
const int shuttleForwardRight = 100;

// The longest each leg (to the bar, back to the Load Zone) may take before
// it gives up (ms).
const int shuttleLegTimeoutMs = 3000;

// ---------------------------------------------------------------------------
// Bar shot (Semi-Auto F Up): reverse to the bar, stop against it, fire
// ---------------------------------------------------------------------------
// The robot is parked and square against the bar when it fires, so every
// shot starts from the same place at the same speed (zero). That is why
// barShot() takes no settings: there is nothing to choose per shot.
// NOT YET TESTED ON THE ROBOT: these are starting values.

// 1. Fast: reverse at these speeds (left, right) until the back sensor reads
//    barSlowDownDis or less. The left/right difference holds the wall.
const int barReverseLeft = -86;
const int barReverseRight = -100;

// 2. Slow: where the robot slows down (mm from the bar, back sensor), and
//    the gentle speeds it uses for the last stretch so it doesn't slam into
//    the bar. Bigger barSlowDownDis = slows down earlier (safer, slower).
const int barSlowDownDis = 200;
const int barSlowLeft = -35;
const int barSlowRight = -40;

// The robot is "at the bar" when the back sensor reads barContactDis or
// less (65 mm is what the original code used), OR when both wheels have
// stopped turning (slower than barStalledRpm) because the bar is in the way.
// To find barContactDis: push the robot against the bar and read Backdis.
const int barContactDis = 65;
const int barStalledRpm = 5;

// 3. Press: a light push against the bar (left, right) for barSettleMs, so
//    the robot is still and square before it fires. Bigger barSettleMs =
//    steadier shot but a slower trip.
const int barPressLeft = -20;
const int barPressRight = -20;
const int barSettleMs = 600;

// 4. Fire: how long the catapult release runs (ms). The same as
//    fireReleaseMs (the E Up fire button), so a shot tuned by hand at the
//    bar with E Up lands the same from the bar trip. (The original code used
//    200 for its shot at the bar; too short could cut the shot's power.)
const int barReleaseMs = 300;

// ---------------------------------------------------------------------------
// Momentum shot: reverse toward the bar and fire while still moving
// ---------------------------------------------------------------------------
// The bar shot replaced it on F Up. It is on L3 (click the left joystick) in
// Semi-Auto so the two can be compared. See semiAutoButtons() in
// driver_modes.cpp.

// The settings for one momentum shot. momentumShot() takes one of these, so
// different targets can have different settings.
struct MomentumShot {
  int fireDistance; // back sensor reading (mm) where it fires. Bigger =
                    // fires earlier, further from the bar
  int reverseLeft;  // speeds while reversing toward the bar (percent).
  int reverseRight; // The left/right difference holds the wall
};

// The momentum shot aimed at L3 (the original long-range shot's numbers).
// To add another target, add a line like this one with its own name.
const MomentumShot momentumL3 = {470, -86, -100};

// The old list of fire distances, one per F Up press (replaced by named
// settings like momentumL3 above; kept here for now):
// const int fireDistances[] = {470};
// const int fireDistanceCount = sizeof(fireDistances) / sizeof(fireDistances[0]);

// Shot move: what the wheels do at the moment a momentum shot fires. Copied
// from the original author's long-range shot (Automation Mode F Up), which
// was tuned for firing at about 470 mm:
//   1. Brake: while the catapult releases (shuttleReleaseMs), the left side
//      slows to shotBrakeLeft while the right keeps reversing.
//   2. Pivot: for shotPivotMs, the right side drives forward while the left
//      nearly stops, turning the robot back toward the wall.
const int shotBrakeLeft = -40;
const int shotBrakeRight = -100;
const int shuttleReleaseMs = 180; // how long the catapult release runs (ms)
const int shotPivotLeft = -10;
const int shotPivotRight = 100;
const int shotPivotMs = 330;

// ---------------------------------------------------------------------------
// Driving PID (used by the drive:: functions that hold a heading or turn)
// ---------------------------------------------------------------------------

// Heading PID: keeps the robot pointed at a heading while it drives.
// Automation routines also change these mid-run with drive::setHeadingPid().
const double headingKp = 0.4;
const double headingKi = 0.01;
const double headingKd = 1;

// Turn PID: used by drive::turnTo().
const double turnKp = 0.72;
const double turnKi = 0.003;
const double turnKd = 0.9;
const double turnKf = 0; // feedforward: a push to overcome friction; 0 = off

// Motor degrees per inch of travel (2.5 in wheels, 1:2 gearing). The
// calculated value is about 22.9; 22.5 was tuned by hand on the field.
const double motorDegreesPerInch = 22.5;

// ---------------------------------------------------------------------------
// Teach Mode: recording the driver's driving and replaying it
// ---------------------------------------------------------------------------
// NOT YET TESTED ON THE ROBOT: these are starting values.

// Recording: one snapshot every teachSnapshotMs. All the segments together
// can hold teachMaxSnapshots (1500 x 20 ms = 30 seconds), in at most
// teachMaxSegments pieces. Each snapshot takes 12 bytes of the brain's
// memory (8 for the wheels, heading, conveyor and arm, 4 for the two
// distance sensors).
const int teachSnapshotMs = 20;
const int teachMaxSnapshots = 1500;
const int teachMaxSegments = 10; // (was 6; the L4 plan has 8 moves)

// A recording starts when a wheel has turned this far (degrees), and the
// part at the end where nothing moved more than this is cut off. That keeps
// the waiting before and after the drive out of the recording.
const int teachMoveThreshold = 3;

// Replay follows the recording with two corrections:
//   distance: for every degree of wheel turn the robot is behind (or ahead),
//             add (or take off) replayDistanceKp rpm of forward speed
//   heading:  for every degree the robot points the wrong way, add
//             replayHeadingKp rpm of turning
// Bigger = follows the recording more tightly, but too big makes the robot
// shake. If it drifts off the path, make them bigger; if it wobbles, smaller.
const double replayDistanceKp = 1.0;
const double replayHeadingKp = 2.0;

// Replay gives up if the robot is this far behind the recording (degrees of
// wheel turn; 180 is about 8 inches). It means something is in the way.
const double replayMaxBehind = 180;

// At the end of a replay, keep correcting for this long (ms) so the robot
// settles on the last recorded position.
const int replaySettleMs = 200;

// How fast Teach Mode's F Down replays (1.0 = as recorded).
const double teachReplayRate = 1.0;

// Printing a recording: pause this long (ms) after each line so the computer
// keeps up. If lines go missing from the printout, make it bigger.
const int teachPrintLineDelayMs = 60; // (was 20: lines were lost on 15 Dec)

// ---------------------------------------------------------------------------
// L4 placement (Semi-Auto L3, src/routines/l4_placement.cpp)
// ---------------------------------------------------------------------------
// NOT YET TESTED ON THE ROBOT: a starting value.

// After the arm reaches the top, wait this long (ms) for the bag to slide
// onto L4 before the arm moves again. If the bag comes back down with the
// arm, make it bigger.
const int l4DropPauseMs = 500;

// Step 1 (start box -> Y0 drop spot) as moves instead of the recording:
//   1. straight out of the start box for l4Y0Leg1Inches
//   2. turn to l4Y0TurnDegrees (from the heading in the start box;
//      negative = left)
//   3. straight on for l4Y0Leg2Inches
//   4. turn to l4Y0FinalDegrees
// The numbers come from the FIRST recording taught on 15 Dec 2026 (4.7 s,
// ended at -38.7 degrees). The second recording (the one kept in
// startToY0Drop) takes a different route and ends at -28.1, so for now step 1
// replays that recording: false. true = drive these moves instead (their
// numbers need updating to the new route first).
const bool l4Y0ByMoves = false;
const double l4Y0Leg1Inches = 6.5; // leg 1 (recorded: 6.5 in)
const int l4Y0TurnDegrees = -45;   // the turn (recorded: about -46)
const double l4Y0Leg2Inches = 8.3; // leg 2 (recorded: 8.3 in)
const int l4Y0FinalDegrees = -39;  // where it ends up pointing (recorded: -38.7)

// Should the sensors end the legs? On 15 Dec they didn't read the same way
// twice from these spots (the back sensor never reached 324 mm on 5 runs,
// and the robot drove on into the bags), so for now the wheels measure the
// legs and the sensors are only printed. true = a leg may stop up to
// l4SensorWindowInches early when its sensor reaches l4Y0FrontMm (leg 1) or
// l4Y0BackMm (leg 2).
const bool l4Y0StopOnSensors = false;
const double l4SensorWindowInches = 1.5;
const int l4Y0FrontMm = 235; // leg 1 (recorded: 415 -> 235 mm)
const int l4Y0BackMm = 324;  // leg 2 (recorded: 106 -> 324 mm)

// Driving speed for the two straight legs (percent). Faster stops later
// (it coasts past the sensor reading), so raise it in small steps.
const int l4MoveSpeed = 40;
// Give up on a straight leg after this long (ms): something is in the way,
// or the sensor isn't seeing what it should.
const int l4LegTimeoutMs = 3000;

// ---------------------------------------------------------------------------
// Automation Mode (the original competition code)
// ---------------------------------------------------------------------------

// Run-and-shoot distance: the back sensor reading (mm) where the F Up / F Down
// long-range shots fire. Closer than runShootDis + 10 = shoot against the bar.
const int runShootDis = 470;

// Finding the L4 post (qualification routine, checkpoints 4 and 6): while the
// robot turns, the front sensor "sees" the post when it reads less than this
// (mm). Bigger = sees the post from further away, but may also see other
// things. To find a value: point the robot at the post from where the
// routine looks for it and read Frontdis on the brain screen; use a number a
// little bigger than that.
const int l4PostSeenDis = 260;

// ---------------------------------------------------------------------------
// Battery
// ---------------------------------------------------------------------------

// Low battery warning: when the battery charge drops below this percent, the
// brain plays three low beeps and prints a line to the VEX terminal. It
// warns once per program run. The brain reports the charge in steps of 5,
// so 75 means it beeps when the charge reads 70. (On 2026-12-13, at 75% one
// catapult cock stopped short because the motors were too weak.)
// 0 = no warning.
const int lowBatteryPercent = 75;

} // namespace tuning
