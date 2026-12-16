// ============================================================================
// screen.cpp: drawing the status screen
// ----------------------------------------------------------------------------
// The IQ brain screen is 160 x 108 pixels. The layout is a table:
//
//   |        86000A          |
//   | Angle      |  -83.0    |
//   | Frontdis   |   150     |
//   | Backdis    |    65     |
//   | Mode       |  Starter  |   (Semi-Auto: L4 next | 3 of 9,
//                                  Automation: Shootdis | 470)
//
// In Starter and Semi-Auto, the brain's Right arrow switches to the
// "Last shot" page (the shot readout) and the Left arrow switches back.
//
// Teach Mode shows the Teach page instead (what the recorder is doing and
// how well the last replay followed its recording); the Right arrow switches
// to the status table and the Left arrow switches back.
// ============================================================================
#include "vex.h"

namespace screen {

void drawStatus() {
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.clearScreen();

  // Table lines
  Brain.Screen.setPenColor(purple);
  Brain.Screen.drawLine(0, 0, 159, 0);
  Brain.Screen.drawLine(0, 21, 159, 21);
  Brain.Screen.drawLine(0, 43, 159, 43);
  Brain.Screen.drawLine(0, 64, 159, 64);
  Brain.Screen.drawLine(0, 86, 159, 86);
  Brain.Screen.drawLine(0, 107, 159, 107);
  Brain.Screen.drawLine(0, 0, 0, 108);
  Brain.Screen.drawLine(80, 21, 80, 108);
  Brain.Screen.drawLine(159, 0, 159, 108);

  Brain.Screen.setFont(mono15);
  Brain.Screen.setPenColor(orange);
  Brain.Screen.printAt(50, 15, teamNumber);

  Brain.Screen.setPenColor(white);
  Brain.Screen.printAt(21, 36, "Angle");
  Brain.Screen.printAt(96, 36, "%6.1f", BrainInertial.rotation(degrees));
  Brain.Screen.printAt(16, 57, "Frontdis");
  Brain.Screen.printAt(103, 57, "%4.0f", frontDistance.objectDistance(mm));
  Brain.Screen.printAt(20, 79, "Backdis");
  Brain.Screen.printAt(103, 79, "%4.0f", backDistance.objectDistance(mm));

  if (currentMode == Mode::Automation) {
    Brain.Screen.printAt(16, 100, "Shootdis");
    Brain.Screen.printAt(103, 100, "%4d", tuning::runShootDis);
  } else if (currentMode == Mode::SemiAuto) {
    // Semi-Auto: the L4 step the next L3 tap will run
    Brain.Screen.printAt(16, 100, "L4 next");
    Brain.Screen.setPenColor(green);
    Brain.Screen.printAt(96, 100, "%d of 9", l4StepToRun());
    Brain.Screen.setPenColor(white);
  } else if (currentMode == Mode::Teach) {
    Brain.Screen.printAt(28, 100, "Mode");
    Brain.Screen.setPenColor(green);
    Brain.Screen.printAt(96, 100, "Teach");
    Brain.Screen.setPenColor(white);
  } else {
    Brain.Screen.printAt(28, 100, "Mode");
    Brain.Screen.setPenColor(green);
    Brain.Screen.printAt(88, 100, "Starter");
    Brain.Screen.setPenColor(white);
  }
}

void drawLastShot() {
  const ShotRecord &shot = lastShot();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.clearScreen();
  Brain.Screen.setFont(mono15);

  Brain.Screen.setPenColor(orange);
  if (shot.number == 0) {
    Brain.Screen.printAt(4, 15, "Last shot");
    Brain.Screen.setPenColor(white);
    Brain.Screen.printAt(4, 40, "No shot yet");
    Brain.Screen.printAt(4, 104, "< status");
    return;
  }
  Brain.Screen.printAt(4, 15, "#%d %s", shot.number, shot.kind);

  Brain.Screen.setPenColor(white);
  // Back sensor: the reading that started the shot, and at the moment it fired
  Brain.Screen.printAt(4, 33, "Trig %d Fire %d", shot.trigger, shot.atFire);
  Brain.Screen.printAt(4, 50, "L%d R%d", shot.leftRpm, shot.rightRpm);
  Brain.Screen.printAt(4, 67, "Batt %d%% %.1fV", shot.batteryPercent,
                       shot.batteryMillivolts / 1000.0);
  // Cock it was fired from: how far it pulled back (degrees), how long it
  // took, and the first 4 letters of why it stopped (stil = at the end stop,
  // stre = stretch, part = partial, shor = short, alre = already, time = timeout)
  Brain.Screen.printAt(4, 84, "Ck %d %.1fs %.4s", shot.cockTravel,
                       shot.cockMs / 1000.0, shot.cockStoppedBy);
  Brain.Screen.printAt(4, 101, "Head %.0f %dC", shot.heading,
                       shot.cockMotorTempC);
}

void drawTeach() {
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.clearScreen();
  Brain.Screen.setFont(mono15);

  // Line 1: what the recorder is doing
  Brain.Screen.setPenColor(orange);
  Brain.Screen.printAt(4, 15, "TEACH");
  switch (teach::state()) {
  case teach::State::Armed:
    Brain.Screen.printAt(60, 15, "Drive to rec");
    break;
  case teach::State::Recording:
    Brain.Screen.setPenColor(red);
    Brain.Screen.printAt(60, 15, "REC %.1fs", teach::secondsRecording());
    break;
  case teach::State::Replaying:
    Brain.Screen.printAt(60, 15, "Replaying");
    break;
  case teach::State::Printing:
    Brain.Screen.printAt(60, 15, "Printing");
    break;
  default:
    Brain.Screen.setPenColor(green);
    Brain.Screen.printAt(60, 15, "Ready");
    break;
  }

  // Lines 2-3: what is in memory
  Brain.Screen.setPenColor(white);
  Brain.Screen.printAt(4, 33, "Segments %d of %d", teach::segmentCount(),
                       tuning::teachMaxSegments);
  Brain.Screen.printAt(4, 50, "Used %.0fs last %.1fs", teach::secondsUsed(),
                       teach::lastSegmentSeconds());

  // Lines 4-6: how well the last replay followed its recording
  const ReplayReport &r = lastReplay();
  if (r.number == 0) {
    Brain.Screen.printAt(4, 67, "No replay yet");
  } else {
    const char *result = r.result == Result::Done        ? "done"
                         : r.result == Result::Cancelled ? "cancelled"
                         : r.result == Result::TimedOut  ? "BLOCKED"
                                                         : "not ready";
    Brain.Screen.printAt(4, 67, "Replay %d %s", r.number, result);
    Brain.Screen.printAt(4, 84, "Dist max%.0f end%.0f", r.maxDistanceError,
                         r.endDistanceError);
    Brain.Screen.printAt(4, 101, "Head max%.0f end%.1f", r.maxHeadingError,
                         r.endHeadingError);
  }
}

namespace {
bool showingSecondPage = false;
} // namespace

void update() {
  if (Brain.buttonRight.pressing()) {
    showingSecondPage = true;
  } else if (Brain.buttonLeft.pressing()) {
    showingSecondPage = false;
  }
  if (currentMode == Mode::Teach) {
    // Teach Mode: Teach page first, status table second
    if (showingSecondPage) {
      drawStatus();
    } else {
      drawTeach();
    }
  } else if (showingSecondPage) {
    drawLastShot();
  } else {
    drawStatus();
  }
}

} // namespace screen
