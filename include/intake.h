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

} // namespace intake
