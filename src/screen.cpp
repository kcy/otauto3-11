// ============================================================================
// screen.cpp: drawing the status screen
// ----------------------------------------------------------------------------
// The IQ brain screen is 160 x 108 pixels. The layout is a table:
//
//   |        86000A          |
//   | Angle      |  -83.0    |
//   | Frontdis   |   150     |
//   | Backdis    |    65     |
//   | Mode       |  Starter  |   (Semi-Auto: Semi | next fire distance,
//                                  Automation: Shootdis | 470)
//
// In Starter and Semi-Auto, the brain's Right arrow switches to the
// "Last shot" page (the shot readout) and the Left arrow switches back.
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
    // Mode name on the left, where the next shuttle trip fires on the right
    Brain.Screen.setPenColor(green);
    Brain.Screen.printAt(28, 100, "Semi");
    Brain.Screen.printAt(103, 100, "%4d", shuttleNextFireDistance());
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
  Brain.Screen.printAt(4, 15, "Last shot #%d", shot.number);

  Brain.Screen.setPenColor(white);
  Brain.Screen.printAt(4, 33, "Fired %d p%d", shot.firedAt, shot.readingBefore);
  Brain.Screen.printAt(4, 50, "L%d R%d", shot.leftRpm, shot.rightRpm);
  Brain.Screen.printAt(4, 67, "Batt %d%% %.1fV", shot.batteryPercent,
                       shot.batteryMillivolts / 1000.0);
  Brain.Screen.printAt(4, 84, "Cock %dms", shot.cockMs);
  Brain.Screen.printAt(4, 101, "Head %.1f", shot.heading);
}

namespace {
bool showingLastShot = false;
} // namespace

void update() {
  if (Brain.buttonRight.pressing()) {
    showingLastShot = true;
  } else if (Brain.buttonLeft.pressing()) {
    showingLastShot = false;
  }
  if (showingLastShot) {
    drawLastShot();
  } else {
    drawStatus();
  }
}

} // namespace screen
