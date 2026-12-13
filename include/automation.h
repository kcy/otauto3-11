// ============================================================================
// automation.h: tools every routine uses
// ----------------------------------------------------------------------------
// Every routine follows the same three rules, and these tools make them easy:
//
//   1. It returns a Result, so whoever started it knows how it went.
//   2. Every wait has a time limit and can be cancelled: use waitUntil().
//   3. If it drives, it takes over the wheels with a DriveTakeover, which
//      gives them back to the joysticks automatically when the routine ends.
//
// Cancelling: the driver pushes the left joystick (Axis A) hard forward or
// back. waitUntil() notices and returns Result::Cancelled.
//
// Layer: ACTIONS (tools for routines)
// ============================================================================
#pragma once

// How a routine (or a wait) finished.
enum class Result {
  Done,      // finished normally
  Cancelled, // the driver cancelled it
  TimedOut,  // something took too long (a sensor never saw what we waited for)
  NotReady   // it couldn't start (for example, the arm was in the way)
};

// true while the driver pushes the left joystick hard forward or back.
bool cancelRequested();

// Wait until `condition` is true. Checks every 10 ms.
//   Result::Done       the condition became true
//   Result::Cancelled  the driver cancelled first
//   Result::TimedOut   `timeoutMs` passed first
//
// `condition` is a function that returns true or false. Write it right in
// the call with [] { ... }, which makes a small unnamed function:
//
//   Result r = waitUntil([] { return backDistance.objectDistance(mm) <= 65; },
//                        3000);
//   if (r != Result::Done) return r;   // stop the routine if it didn't work
Result waitUntil(bool (*condition)(), int timeoutMs);

// Wait for `ms` milliseconds, unless the driver cancels first.
//   Result::Done       the time passed
//   Result::Cancelled  the driver cancelled first
Result waitFor(int ms);

// Takes over the wheels from the joysticks for as long as it exists.
// Create one at the start of a routine that drives:
//
//   Result myRoutine() {
//     DriveTakeover takeover;   // joysticks stop driving from here...
//     drive::move(50, 50);
//     ...
//     return Result::Done;
//   }                           // ...and get the wheels back here
//
// When the routine ends, however it ends (finished, cancelled, timed out),
// the wheels stop and the joysticks get control back. You can't forget.
//
// Chaining routines: a "trip" that runs several driving routines in a row
// makes its own DriveTakeover first. Then the wheels stay with the trip
// between the steps, and go back to the joysticks only when the trip ends.
class DriveTakeover {
public:
  DriveTakeover();
  ~DriveTakeover(); // runs automatically when the routine ends
};
