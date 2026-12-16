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
  const char *names[4] = {"Starter", "Semi-Auto", "Automation", "Teach"};
  const Mode modes[4] = {Mode::Starter, Mode::SemiAuto, Mode::Automation,
                         Mode::Teach};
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
      } else if (!up && choice < 3) {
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
    Brain.Screen.printAt(10, 14, "Pick a mode:");
    // When this program was built (hours:minutes), to check the download
    Brain.Screen.setPenColor(white);
    char builtAt[6] = {0}; // "HH:MM" from "HH:MM:SS"
    strncpy(builtAt, __TIME__, 5);
    Brain.Screen.printAt(114, 14, builtAt);
    for (int i = 0; i < 4; i++) {
      Brain.Screen.setPenColor(i == choice ? green : white);
      int y = 31 + 15 * i; // four rows: 31, 46, 61, 76
      if (i == choice) {
        Brain.Screen.printAt(10, y, ">");
      }
      Brain.Screen.printAt(26, y, names[i]);
    }
    Brain.Screen.setPenColor(white);
    Brain.Screen.printAt(10, 92, "Arrows, Check=OK");
    Brain.Screen.printAt(10, 106, "Starting in %d", secondsLeft);
    wait(50, msec);
  }
  Brain.Screen.clearScreen();
  return modes[choice];
}
