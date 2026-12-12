// ============================================================================
// modes.h: the three driving modes, picked on the brain screen at startup
// ----------------------------------------------------------------------------
//   Starter     simple driver controls, no automation
//   Semi-Auto   Starter controls + buttons that run routines (src/routines/)
//   Automation  the original competition code (src/legacy/)
//
// A mode decides which button does what. It holds almost no logic of its own:
// it calls actions (drive::, arm::, catapult::, intake::) and routines.
//
// Layer: MODES (the top layer)
// ============================================================================
#pragma once

enum class Mode { Starter, SemiAuto, Automation };

// The mode picked at startup.
extern Mode currentMode;

// Show the mode menu on the brain screen and return the mode picked.
// Arrows move, Check confirms; after 3 s with no input it starts the
// highlighted mode (Semi-Auto unless moved).
Mode chooseModeOnScreen();

// Run Starter or Semi-Auto Mode (whichever currentMode says). Never returns.
void runDriverMode();

namespace legacy {
// Run the original Automation Mode. Never returns.
void runAutomationMode();
} // namespace legacy
