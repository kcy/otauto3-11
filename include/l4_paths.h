// ============================================================================
// l4_paths.h: the recorded drives for the L4 placement sequence
// ----------------------------------------------------------------------------
// Each one is a Teach Mode recording, pasted into src/routines/l4_paths.cpp.
// The L4 sequence (src/routines/l4_placement.cpp) plays them in this order.
// A path that hasn't been taught yet is empty; its step just beeps.
//
// See notebook/l4-placement-plan-2026-12-15.md for the plan, and
// "L4 placement" in README.md for how to teach and paste a path.
//
// Layer: ROUTINES
// ============================================================================
#pragma once

extern const Recording startToY0Drop;      // 1. start box -> Y0 drop spot at L4
extern const Recording y0DropToY1Approach; // 2. Y0 drop spot -> Y1 approach point
extern const Recording y1ApproachToY1;     // 3. Y1 approach point -> in to Y1
extern const Recording y1ToY1Drop;         // 4. Y1 -> Y1 drop spot at L4
extern const Recording y1DropToY2Approach; // 5. Y1 drop spot -> Y2 approach point
extern const Recording y2ApproachToY2;     // 6. Y2 approach point -> in to Y2
extern const Recording y2ToY2Drop;         // 7. Y2 -> Y2 drop spot at L4
extern const Recording y2DropToLoadZone;   // 8. Y2 drop spot -> Load Zone
