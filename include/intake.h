// ============================================================================
// intake.h: the intake / conveyor that pulls Bean Bags into the robot
// ----------------------------------------------------------------------------
// Layer: ACTIONS
// ============================================================================
#pragma once

namespace intake {

void start();   // run forward (pull Bean Bags in) until stop() is called
void reverse(); // run backward (push Bean Bags out) until stop() is called
void stop();

// What the conveyor was last told to do: 1 = forward (pulling in),
// -1 = reverse, 0 = stopped. Teach Mode records it with every snapshot.
int state();

// Do what state() would say: 1 = start(), -1 = reverse(), 0 = stop().
// Replay uses it to repeat what the driver did with the conveyor.
void setState(int newState);

} // namespace intake
