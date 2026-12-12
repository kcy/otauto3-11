// ============================================================================
// drive.cpp: how the drive functions work
// ----------------------------------------------------------------------------
// See include/drive.h for what each function does and how to call it.
//
// A "PID" controller turns an error (how far off we are) into a correction:
//   P (proportional): push harder the further off we are
//   I (integral):     push harder the longer we have been off
//   D (derivative):   push less when we are closing in fast (prevents overshoot)
// ============================================================================
#include "vex.h"

namespace drive {

bool autoDriving = false;

// ---------------------------------------------------------------------------
// Heading PID: keeps the robot pointed the right way while driving
// ---------------------------------------------------------------------------

namespace {
// Everything inside this unnamed namespace is private to this file.

struct HeadingPid {
  double kp = 0, ki = 0, kd = 0;
  double lastError = 0;
  double integral = 0;
  double outputLimit = 50;    // the correction never exceeds 50%
  double integralLimit = 2000;

  // The correction to add to the left side (and subtract from the right).
  double compute(double target, double current) {
    double error = target - current;
    // Only build up the integral when we are close (within 18 degrees) and
    // haven't just crossed the target; otherwise start it again from 0.
    if (fabs(error) > 18 || error * lastError < 0) {
      integral = 0;
    } else {
      integral += error;
    }
    if (fabs(integral) > integralLimit) {
      integral = (integral > 0 ? integralLimit : -integralLimit);
    }
    double derivative = error - lastError;
    lastError = error;
    double out = error * kp + integral * ki + derivative * kd;
    if (fabs(out) > outputLimit) {
      out = (out > 0 ? outputLimit : -outputLimit);
    }
    return out;
  }

  void reset() {
    lastError = 0;
    integral = 0;
  }
};

HeadingPid headingPid;

// Turn PID gains (used by turnTo()).
double turnKp = 0, turnKi = 0, turnKd = 0, turnKf = 0;

// Keep a speed inside -100..100.
double clampSpeed(double speed) {
  if (speed > 100)
    return 100;
  if (speed < -100)
    return -100;
  return speed;
}
} // namespace

void setHeadingPid(double kp, double ki, double kd) {
  headingPid.kp = kp;
  headingPid.ki = ki;
  headingPid.kd = kd;
  headingPid.reset();
}

void setTurnPid(double kp, double ki, double kd, double kf) {
  turnKp = kp;
  turnKi = ki;
  turnKd = kd;
  turnKf = kf;
}

// ---------------------------------------------------------------------------
// Basic movement
// ---------------------------------------------------------------------------

void move(int left, int right) {
  leftDrive.spin(forward, left, percent);
  rightDrive.spin(forward, right, percent);
}

void moveRpm(int left, int right) {
  leftDrive.spin(forward, left, rpm);
  rightDrive.spin(forward, right, rpm);
}

void headingStep(double heading, double speed) {
  wait(4, msec);
  double correction =
      headingPid.compute(heading, BrainInertial.rotation(degrees));
  int left = clampSpeed(speed + correction);
  int right = clampSpeed(speed - correction);
  move(left, right);
}

void forDistance(double heading, double speed, double inches, bool stopAtEnd) {
  leftDrive.setPosition(0, degrees);
  rightDrive.setPosition(0, degrees);
  double target = fabs(inches) * tuning::motorDegreesPerInch;
  double slowDownFrom = target * 0.15; // slow down over the last 15%
  while (1) {
    // How far we have gone: the average of both wheels, in motor degrees
    double travelled =
        (fabs(leftDrive.position(degrees)) + fabs(rightDrive.position(degrees))) /
        2;
    double remaining = target - travelled;
    if (travelled >= target)
      break;
    double currentSpeed = speed;
    if (remaining < slowDownFrom) {
      // Ramp the speed down in a straight line, but never below 27%
      currentSpeed = speed * (remaining / slowDownFrom);
      if (fabs(currentSpeed) < 27) {
        currentSpeed = 27 * (currentSpeed > 0 ? 1 : -1);
      }
    }
    headingStep(heading, currentSpeed);
  }
  if (stopAtEnd) {
    move(0, 0);
  }
}

void forTime(double heading, double speed, double seconds, bool stopAtEnd) {
  Brain.Timer.reset();
  while (Brain.Timer.value() < seconds) {
    headingStep(heading, speed);
  }
  if (stopAtEnd) {
    move(0, 0);
  }
}

void turnTo(int heading, double feedforward) {
  double kf = (feedforward < 0) ? turnKf : feedforward;
  int closeCount = 0; // how many 5 ms steps in a row we've been within 4 degrees
  double integral = 0;
  double lastError = 0;
  while (1) {
    wait(5, msec);
    double error = heading - BrainInertial.rotation(degrees);
    // Same integral rule as the heading PID, but within 17 degrees
    if (fabs(error) > 17 || error * lastError < 0) {
      integral = 0;
    } else {
      integral += error;
    }
    if (fabs(integral) > 7000) {
      integral = integral / fabs(integral) * 7000;
    }
    double derivative = error - lastError;
    double power = error * turnKp + integral * turnKi + derivative * turnKd;
    // Feedforward: a fixed extra push in the turning direction
    if (error > 0)
      power += kf;
    else if (error < 0)
      power -= kf;
    // Done when within 4 degrees for more than 20 steps (about 100 ms)
    if (fabs(error) < 4) {
      closeCount++;
      if (closeCount > 20) {
        break;
      }
    } else {
      closeCount = 0;
    }
    if (power > 80) {
      power = 80;
    }
    if (power < -80) {
      power = -80;
    }
    moveRpm(power, -power);
    lastError = error;
  }
  move(0, 0);
}

// ---------------------------------------------------------------------------
// Joystick driving
// ---------------------------------------------------------------------------

void driverControl(bool wallAssist) {
  // Read the sticks, ignoring small movements (the dead zone)
  int forwardStick = Controller.AxisA.position();
  if (forwardStick <= tuning::forwardDeadband &&
      forwardStick >= -tuning::forwardDeadband) {
    forwardStick = 0;
  }
  int turnStick = Controller.AxisC.position();
  if (turnStick <= tuning::turnDeadband && turnStick >= -tuning::turnDeadband) {
    turnStick = 0;
  }

  // Wall-run steering assist (only when asked for, i.e. Automation Mode)
  double heading = BrainInertial.rotation(degrees);
  bool facingWall =
      heading > tuning::wallHeadingMin && heading < tuning::wallHeadingMax;
  if (wallAssist && facingWall && forwardStick > tuning::wallAssistMinStick) {
    move(forwardStick + tuning::wallAssistTurnScale * turnStick -
             tuning::wallAssistOffset,
         forwardStick - tuning::wallAssistTurnScale * turnStick);
  } else if (wallAssist && facingWall &&
             forwardStick < -tuning::wallAssistMinStick) {
    move(forwardStick + tuning::wallAssistTurnScale * turnStick +
             tuning::wallAssistOffset,
         forwardStick - tuning::wallAssistTurnScale * turnStick);
  } else {
    // Normal arcade drive
    move(forwardStick + tuning::turnScale * turnStick,
         forwardStick - tuning::turnScale * turnStick);
  }
}

} // namespace drive
