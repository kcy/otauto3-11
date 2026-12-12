// ============================================================================
// mode_menu.cpp: the startup menu where you pick a mode
// ----------------------------------------------------------------------------
// Brain buttons: Left arrow moves up the list, Right arrow moves down, Check
// confirms. With no input for 3 seconds it starts the highlighted mode
// (Semi-Auto by default), so nobody ends up in Automation by accident.
// ============================================================================
#include "vex.h"

Mode currentMode = Mode::Starter;

Mode chooseModeOnScreen() {
  const char *names[3] = {"Starter", "Semi-Auto", "Automation"};
  const Mode modes[3] = {Mode::Starter, Mode::SemiAuto, Mode::Automation};
  int choice = 1; // index into names/modes: starts on 1 = Semi-Auto

  // The program is started by pressing Check, so it may still be held when
  // we get here. Wait for every brain button to be released first, or that
  // press would count as "confirm" and skip the menu.
  while (Brain.buttonCheck.pressing() || Brain.buttonLeft.pressing() ||
         Brain.buttonRight.pressing()) {
    wait(10, msec);
  }

  uint32_t deadline = timer::system() + 3000;
  while (timer::system() < deadline) {
    if (Brain.buttonLeft.pressing() || Brain.buttonRight.pressing()) {
      // One step per press: wait for the release so holding doesn't scroll
      bool up = Brain.buttonLeft.pressing();
      while (Brain.buttonLeft.pressing() || Brain.buttonRight.pressing()) {
        wait(10, msec);
      }
      if (up && choice > 0) {
        choice--;
      } else if (!up && choice < 2) {
        choice++;
      }
      deadline = timer::system() + 3000; // any press restarts the countdown
    } else if (Brain.buttonCheck.pressing()) {
      while (Brain.buttonCheck.pressing()) {
        wait(10, msec);
      }
      break;
    }

    // Draw the menu
    int secondsLeft = (deadline - timer::system() + 999) / 1000;
    Brain.Screen.clearScreen();
    Brain.Screen.setFont(mono15);
    Brain.Screen.setPenColor(orange);
    Brain.Screen.printAt(10, 16, "Pick a mode:");
    for (int i = 0; i < 3; i++) {
      Brain.Screen.setPenColor(i == choice ? green : white);
      int y = 36 + 17 * i;
      if (i == choice) {
        Brain.Screen.printAt(10, y, ">");
      }
      Brain.Screen.printAt(26, y, names[i]);
    }
    Brain.Screen.setPenColor(white);
    Brain.Screen.printAt(10, 90, "Arrows, Check=OK");
    Brain.Screen.printAt(10, 106, "Starting in %d", secondsLeft);
    wait(50, msec);
  }
  Brain.Screen.clearScreen();
  return modes[choice];
}
