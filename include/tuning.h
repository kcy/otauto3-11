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

// Lowering: the arm counts as "down" when it slows below this speed (rpm).
const double armDownStallRpm = 8;

// ---------------------------------------------------------------------------
// Catapult
// ---------------------------------------------------------------------------

// Fire button: how long the motors spin backward to release the catapult.
const int fireReleaseMs = 300;

// Cocking: the catapult counts as cocked when its motors slow below
// cockedStallRpm (it is pushing against its stop). cockTimeoutMs is the
// longest it will try, in case it never stops.
const double cockedStallRpm = 3;
const int cockTimeoutMs = 2300;

// ---------------------------------------------------------------------------
// Semi-Auto shuttle trip (F Up): Load Zone -> bar -> fire -> Load Zone
// ---------------------------------------------------------------------------

// Where each trip fires, as the back sensor reading (mm) while reversing
// toward the bar. Each F Up press uses the next number in the list; after
// the last one it starts over at the first. A trip that doesn't fire
// (cancelled or timed out) tries the same number again next time.
//
// These are "momentum" shots: the robot is still moving when it fires (see
// "Shot move" below). Bigger = fires earlier, further from the bar.
// To find a value: put the robot where it should fire, read Backdis on the
// brain screen. Change it in steps of about 25 mm and test.
//
// You can change, add or remove numbers: the list is counted for you.
const int fireDistances[] = {470};
const int fireDistanceCount = sizeof(fireDistances) / sizeof(fireDistances[0]);

// Drive speeds (left, right). The sides differ on purpose: the difference
// keeps the robot pressed against the wall while it drives.
// (These match the original long-range shot.)
const int shuttleReverseLeft = -86;
const int shuttleReverseRight = -100;
const int shuttleForwardLeft = 84;
const int shuttleForwardRight = 100;

// Where the trip stops in the Load Zone, as the front sensor reading (mm).
// To find a value: park the robot where it should stop, read Frontdis on the
// brain screen and use that number.
const int loadZoneDis = 150;

// The longest each leg (to the bar, back to the Load Zone) may take before
// it gives up (ms).
const int shuttleLegTimeoutMs = 3000;

// Shot move: what the wheels do at the moment of firing. Copied from the
// original author's long-range shot (Automation Mode F Up), which was tuned
// for firing at about 470 mm:
//   1. Brake: while the catapult releases (shuttleReleaseMs), the left side
//      slows to shotBrakeLeft while the right keeps reversing.
//   2. Pivot: for shotPivotMs, the right side drives forward while the left
//      nearly stops, turning the robot back toward the wall.
//   3. Then the robot drives forward (shuttleForwardLeft/Right) back to the
//      Load Zone (loadZoneDis) and stops.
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
// Automation Mode (the original competition code)
// ---------------------------------------------------------------------------

// Run-and-shoot distance: the back sensor reading (mm) where the F Up / F Down
// long-range shots fire. Closer than runShootDis + 10 = shoot against the bar.
const int runShootDis = 470;

} // namespace tuning
