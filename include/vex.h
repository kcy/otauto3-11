// ============================================================================
// vex.h: include this one file at the top of every .cpp file
// ----------------------------------------------------------------------------
// It pulls in the VEX library and every header in this project, so any file
// can use any device, action or routine.
//
// The layers, from bottom to top (each uses only the ones below it):
//   HARDWARE  config.h               motors and sensors
//   TUNING    tuning.h               numbers to adjust
//   ACTIONS   drive.h, arm.h, catapult.h, intake.h, screen.h,
//             automation.h (tools for routines: Result, waitUntil, DriveTakeover)
//   ROUTINES  routines.h             automation pieces
//   MODES     modes.h, controls.h    which button does what
// ============================================================================
#ifndef VEX_H_
#define VEX_H_

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "iq2_cpp.h"

#include "config.h"
#include "tuning.h"

#include "arm.h"
#include "catapult.h"
#include "drive.h"
#include "intake.h"
#include "screen.h"

#include "automation.h"
#include "recording.h"
#include "l4_paths.h"

#include "routines.h"

#include "controls.h"
#include "modes.h"
#include "teach.h"

#endif
