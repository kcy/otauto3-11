#include "vex.h"

// Drivetrain constants
// Wheel diameter 2.5 in; motor-to-wheel gearing 1:2 (one motor turn = two wheel turns)
const double W_DIA_IN = 2.5;
const double M2W_RATIO = 2.0;
// motor : wheel = 1:2
const double W_CIR = M_PI * W_DIA_IN * M2W_RATIO;
// about 15.71 inches
const double IN2M_DEG = 22.5;
// about 22.918 degrees per inch (the value actually used is a hand-tuned 22.5)
// =========================================

// PIDController implementation
// Compute the control output from a target value and the current measurement
double PIDController::compute(double target, double current) {
  double err = target - current;
  // Integral anti-windup: reset the integral when the error is large or changes sign
  if (fabs(err) > 18 || err * lastError < 0) {
    integral = 0;
  } else {
    integral += err;
  }
  if (fabs(integral) > integralLimit) {
    integral = (integral > 0 ? integralLimit : -integralLimit);
  }
  derivative = err - lastError;
  lastError = err;
  lastintegral = integral;
  double out = err * kp + integral * ki + derivative * kd;
  if (fabs(out) > outputLimit) {
    out = (out > 0 ? outputLimit : -outputLimit);
  }
  return out;
}

// Call before starting a new motion to clear the history
void PIDController::reset() {
  lastError = 0;
  integral = 0;
  lastintegral = 0;
  derivative = 0;
}

// Global PID controller used to hold heading while driving
PIDController headingPid;

// Turn PID gains (set in main())
// tkf: turn feedforward to overcome static friction; 0 (default) means none
double tkp = 0, tki = 0, tkd = 0, tkf = 0;
double terr, tinteg, tderi, tlasterr, tpid;
int breakauto = 0;
// Set to 1 to abort whatever motion function is running
bool c4m = false;

// Clamp speed to -100..100
static double adjust_drive_speed(double speed) {
  if (speed > 100)
    return 100;
  if (speed < -100)
    return -100;
  return speed;
}

// Helper for setting the PID gains from main()
void set_heading_pid(double p, double i, double d) {
  headingPid.kp = p;
  headingPid.ki = i;
  headingPid.kd = d;
  headingPid.reset();
}

// Level-1 wrapper: drive along the given heading at the desired speed.
// Call set_heading_pid() first to configure the PID gains.
void run_dir_speed(double degree, double speed) {
  wait(4, msec);
  // Read the current heading and compute the PID correction
  double current = BrainInertial.rotation(degrees);
  double correction = headingPid.compute(degree, current);
  int left = adjust_drive_speed(speed + correction);
  int right = adjust_drive_speed(speed - correction);
  move(left, right);
}

// Drive a given distance (inches) along a heading
// degree: target heading
// speed: motor speed (-100..100%)
// dis: distance to travel (inches)
// st: true = stop on arrival, false = keep the last speed
void run_dir_speed_dis(double degree, double speed, double dis, bool st) {
  leftM.setPosition(0, degrees);
  rightM.setPosition(0, degrees);
  // Convert distance (inches) to motor degrees
  double targetMotorDegrees = fabs(dis) * IN2M_DEG;
  double decelThreshold = targetMotorDegrees * 0.15;
  // Start slowing down over the last 15% of the distance
  while (1) {
    double avgPos =
        (fabs(leftM.position(degrees)) + fabs(rightM.position(degrees))) / 2;
    double remaining = targetMotorDegrees - avgPos;
    if (avgPos >= targetMotorDegrees)
      break;
    // Dynamic deceleration: the less distance left, the slower (linear ramp over the last 15%)
    double currentSpeed = speed;
    if (remaining < decelThreshold) {
      currentSpeed = speed * (remaining / decelThreshold);
      // linear ramp-down
      if (fabs(currentSpeed) < 27)
      // never go below speed 27
      {
        currentSpeed = 27 * (currentSpeed > 0 ? 1 : -1);
      }
    }
    run_dir_speed(degree, currentSpeed);
    if (breakauto == 1)
      break;
  }
  if (st == true) {
    move(0, 0);
  }
}

void run_dir_speed_time(double degree, double speed, double time, bool st) {
  Brain.Timer.reset();
  while (Brain.Timer.value() < time) {
    run_dir_speed(degree, speed);
    if (breakauto == 1) {
      break;
    }
  }
  if (st == true) {
    move(0, 0);
  }
}

// Turn to the given heading
// ff: feedforward gain; pass a negative number (default -1) to use the global tkf
void turnto(int degree, double ff) {
  double kf = (ff < 0) ? tkf : ff;
  int count = 0;
  tinteg = 0;
  tderi = 0;
  tlasterr = 0;
  // reset state variables
  while (1) {
    if (breakauto == 1)
      break;
    wait(5, msec);
    terr = degree - BrainInertial.rotation(degrees);
    if (fabs(terr) > 17 ||
        terr * tlasterr < 0)
        // reset the integral when the error is large or changes direction
    {
      tinteg = 0;
    } else {
      tinteg += terr;
    }
    // clamp the integral
    if (fabs(tinteg) > 7000) {
      tinteg = tinteg / fabs(tinteg) * 7000;
    }
    tderi = terr - tlasterr;
    tpid = terr * tkp + tinteg * tki + tderi * tkd;
    // Feedforward: add a fixed amount in the direction of the error to overcome static friction
    if (terr > 0)
      tpid += kf;
    else if (terr < 0)
      tpid -= kf;
    // Done when the error stays under 4 degrees for 20 cycles (about 100 ms)
    if (fabs(terr) < 4) {
      count++;
      if (count > 20) {
        break;
      }
    } else {
      count = 0;
      // reset the counter if the error grows again
    }
    if (tpid > 80) {
      tpid = 80;
    }
    if (tpid < -80) {
      tpid = -80;
    }
    tmove(tpid, -tpid);
    tlasterr = terr;
  }
  move(0, 0);
}

void move(int a, int c) {
  leftM.spin(forward, a, percent);
  rightM.spin(forward, c, percent);
}

void tmove(int a, int c) {
  leftM.spin(forward, a, rpm);
  rightM.spin(forward, c, rpm);
}

void delay(double t) {
  Brain.Timer.reset();
  while (Brain.Timer.value() < t) {
    wait(1, msec);
    if (breakauto == 1) {
      break;
    }
  }
}
