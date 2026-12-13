// ============================================================================
// legacy_automation.cpp: the original Automation Mode (competition code)
// ----------------------------------------------------------------------------
// This is the original code by Shen Qiang ("Mr. No-Rush"), kept working while
// the new Semi-Auto routines are built. Only names were changed (for example
// leftM -> leftDrive, run_dir_speed_dis -> drive::forDistance); the logic and
// every number in the paths are exactly as before.
//
// The plan: as new routines in src/routines/ replace pieces of this file,
// this file gets smaller. When Full Auto is rebuilt from routines, it is
// deleted. Don't copy its style for new code: copy src/routines/ instead.
//
// How Automation Mode works (see README.md for the controls):
//   - Four things run at the same time: the main loop below (intake,
//     catapult, Touch LED), armTask (arm buttons and the screen), driveTask
//     (joysticks) and autorun (waits for an autonomous routine to start).
//   - Autonomous routines ask the main loop to fire by setting
//     autoinjstate = true; the main loop then calls catapult::fire().
//
// Layer: MODES (Automation Mode). Everything here is private to this file
// except legacy::runAutomationMode().
// ============================================================================
#include "vex.h"

namespace legacy {

namespace {
// true while an autonomous routine is armed or running
bool autostate = false;
// set by an autonomous routine to ask the main loop to fire once
bool autoinjstate = false;
// arm level counter: how many times R Up has been pressed (L4++)
int L4 = 0;
// how many times F Down has been pressed; picks the path after each shot
int fdcount = 0;

int autorun();
int driveTask();
int armTask();
void autoqualification();
void autoskill();
} // namespace

// Starts Automation Mode. Never returns.
void runAutomationMode() {
  vex::task autor(autorun);
  vex::task chasiss(driveTask);
  vex::task L4thre(armTask);
  while (1) {
    arm::updateBrakeMode();

    // When the autonomous code requests a shot, fire once
    if (autoinjstate == true) {
      catapult::fire();
      autoinjstate = false;
    }

    // In auto mode, pushing joystick axis A forward exits the autonomous program
    if (autostate == true) {
      touchLED.setColor(blue);
      if (Controller.AxisA.position() > 50) {
        touchLED.setColor(red);
        autostate = false;
        task::stop(autor);
      }
    }

    if (autostate == false) {
      // Manual mode: handle auto start, intake and launcher control
      if (touchLED.pressing())
      // Prepare for autonomous / semi-autonomous
      {
        Brain.playNote(6, 5, 300);
        touchLED.setColor(green);
        BrainInertial.setRotation(0,degrees);
        wait(0.2,seconds);
        armMotor.setVelocity(100, percent);
        armMotor.setTimeout(3, sec);
        armMotor.spinToPosition(0, degrees, true);
        L4=0;
        fdcount = 0;
        Brain.Timer.reset();
        while (touchLED.pressing())
        {
          if(Brain.Timer.value() > 1.0) 
          {
            touchLED.setColor(blue);
            while(touchLED.pressing())
            {
              wait(10,msec);
            }
            vex::task autor(autorun);
            autostate = true;
          }
          wait(10, msec);
        }
      }
      if (Controller.ButtonLUp.pressing())
      {
        while (Controller.ButtonLUp.pressing())
        {
          wait(10, msec);
        }
        intakeMotor.spin(forward,100,percent);
      }
      else if (Controller.ButtonLDown.pressing())
      {
        while (Controller.ButtonLDown.pressing())
        {
          wait(10, msec);
          intakeMotor.spin(reverse,100,percent);
        }
        intakeMotor.stop();
      }
      // R3 (click the right joystick): cock the catapult
      if (Controller.ButtonR3.pressing())
      {
        catapult::cock();
        while (Controller.ButtonR3.pressing())
        {
          wait(10, msec);
        }
      }
      if(Controller.ButtonEUp.pressing()&&armMotor.position(degrees)>200)
      {
        Brain.Timer.reset();
        while(Controller.ButtonEUp.pressing())
        {
          if(Brain.Timer.value()>2)
          {
            catapultMotors.spin(forward,-100,percent);
            wait(0.3, sec);
            // Stop everything: background tasks and all moving parts
            Brain.programStop();
            return;
          }
          wait(10, msec);
        }
      }
      if ((Controller.ButtonFDown.pressing()
           /* Joystick-triggered shot (disabled): delete this text and the comment markers to enable it ||
              (Controller.AxisA.position() < -80 &&
               backDistance.objectDistance(mm) < 25) */) &&
          L4 > 1 && armMotor.position(degrees) > 200) {
        // FDown: use the back distance sensor to choose the close-range or long-range shot
        fdcount++;
        if (backDistance.objectDistance(mm) < tuning::runShootDis+10) {
          // Shoot against the bar (close range)
          drive::autoDriving = true;
          drive::move(-92, -100);
          while (backDistance.objectDistance(mm) > 65) {
            wait(10, msec);
          }
          intakeMotor.stop();
          drive::move(-100, -100);
          catapultMotors.spin(forward, -100, percent);
          wait(0.2, sec);
          BrainInertial.setRotation(-83, degrees);
          catapultMotors.spin(forward, 100, percent);
          intakeMotor.spin(forward, 100, percent);

          drive::setHeadingPid(0.6, 0.00, 0.7);
          if (fdcount == 1) {
            drive::forDistance(-46, 85, 25, false);
            drive::setHeadingPid(0.4, 0.00, 0.7);
            drive::forDistance(-46, 85, 13, false);
          } else if (fdcount == 2) {
            drive::forDistance(-35, 85, 30, false);
            drive::setHeadingPid(0.4, 0.00, 0.7);
            drive::forDistance(-35, 85, 15, false);

          } else {
            drive::forDistance(-30, 85, 30, false);
            drive::setHeadingPid(0.4, 0.00, 0.7);
            drive::forDistance(-30, 85, 22, false);

          }
          // drive::forDistance(-53, 35, 10, false);

          catapultMotors.stop();
          drive::autoDriving = false;
        } else {
          // Long-range shot
          drive::autoDriving = true;
          drive::move(-100, -100);
          while (backDistance.objectDistance(mm) > tuning::runShootDis) {
            wait(10, msec);
          }
          intakeMotor.stop();
          BrainInertial.setRotation(-87, degrees);
          catapultMotors.spin(forward, -100, percent);
          wait(0.20, sec);
          catapultMotors.spin(forward, 100, percent);
          intakeMotor.spin(forward, 100, percent);
          drive::setHeadingPid(0.6, 0.00, 0.7);
          if (fdcount == 1) {
            drive::forDistance(-40, 85, 29, false);
          } else if (fdcount == 2) {
            drive::forDistance(-32, 85, 39, false);
          } else {
            drive::forDistance(-25, 85, 44, false);
          }
          drive::autoDriving = false;
        }
        while (catapultLeft.velocity(rpm) > 3 || catapultRight.velocity(rpm) > 3) {
          wait(10, msec);
        }
        catapultMotors.stop();
        while (Controller.ButtonFDown.pressing()) {
          wait(10, msec);
        }
      }
      if ((Controller.ButtonFUp.pressing()
      /* Joystick-triggered shot (disabled): delete this text and the comment markers to enable it ||(Controller.AxisA.position()<-80&&backDistance.objectDistance(mm)<25)*/)
      &&L4>1&&armMotor.position(degrees)>200)
      // Launch control
      {
        // Regular launch
        if(backDistance.objectDistance(mm)<tuning::runShootDis+10)
        {
          drive::autoDriving=true;
          drive::move(-92,-100);
          while(backDistance.objectDistance(mm)>65)
          {
            wait(5, msec);
          }
          intakeMotor.stop();
          catapultMotors.spin(forward,-100,percent);
          wait(0.20, sec);
          //wait(0.1,seconds);
          catapultMotors.spin(forward,100,percent);
          drive::move(88,100);
          wait(0.55, sec);
          drive::autoDriving=false;
          intakeMotor.spin(forward,100,percent);
          //wait(0.3,seconds); 
          while(catapultLeft.velocity(rpm)>3||catapultRight.velocity(rpm)>3)
          {
            wait(10, msec);
          }
          catapultMotors.stop();
          while (Controller.ButtonFUp.pressing())
          {
            wait(10, msec);
          }
        }
        else
        // Long shot
        {
          drive::autoDriving=true;
          drive::move(-86,-100);
          while(backDistance.objectDistance(mm)>tuning::runShootDis)
          {
            wait(10, msec);
          }
          while(backDistance.objectDistance(mm)>tuning::runShootDis)
          {
            wait(5, msec);
          }
          drive::move(-40,-100);
          intakeMotor.stop();
          //drive::autoDriving=true;
          catapultMotors.spin(forward,-100,percent);
          wait(0.18, sec);
          drive::move(-10,100);
          catapultMotors.spin(forward,100,percent);
          wait(0.33, sec);
          drive::move(84,100);
          wait(0.55, sec);
          drive::autoDriving=false;
          intakeMotor.spin(forward,100,percent);
          //wait(0.3,seconds); 
          while(catapultLeft.velocity(rpm)>3||catapultRight.velocity(rpm)>3)
          {
            wait(10, msec);
          }
          catapultMotors.stop();
          while (Controller.ButtonFUp.pressing())
          {
            wait(10, msec);
          }
        }
        //
      }
    }
    wait(10, msec);
  }
}

namespace {

// Arm buttons and the brain screen (the original "L4thred" task).
int armTask() {
  while (1) {
    wait(30, msec);
    screen::drawStatus();

    if (autostate == false) {
      if (Controller.ButtonRUp.pressing()) {
        touchLED.setColor(red);
        autostate = false;
        leftDrive.setStopping(brake);
        rightDrive.setStopping(brake);
        //task::stop(autorun);
        while (Controller.ButtonRUp.pressing()) {
          wait(10, msec);
        }
        L4++;
        arm::raiseToL4();
        armMotor.spin(forward,-100,percent);
        if (L4 < 3) 
        {
         wait(400, msec);
          while(fabs(armMotor.velocity(rpm))>3)
          {
            wait(10, msec);
          }
          armMotor.setVelocity(0, percent);
        } 
        else {
          armMotor.setVelocity(100, percent);
          armMotor.spinToPosition(270, degrees, false);
        }
      } 
      else if (Controller.ButtonRDown.pressing()) {
        while (Controller.ButtonRDown.pressing()) {
          wait(10, msec);
        }
        L4 = 2;
        armMotor.spin(forward,-100,percent);
         wait(400, msec);
          while(fabs(armMotor.velocity(rpm))>8)
          {
            wait(10, msec);
          }
          armMotor.setVelocity(0, percent);
      }
    }
  }
}

// Waits for an autonomous routine to be started, then runs it.
int autorun() {
  while (1) {
    if (autostate == true && Controller.ButtonFUp.pressing()) {
      autoqualification();
      // Semi-auto program entry
      // L4 = 3;
      touchLED.setColor(red);
      autostate = false;
      break;
    } else if (autostate == true &&
               (touchLED.pressing() || Controller.ButtonEDown.pressing())) {
      // Full-auto program entry
      autoskill();
      autostate = false;
      break;
      
    }
    wait(10, msec);
  }
  return 0;
}

// Joystick driving (the original "chas" task), with the wall-run assist.
// While an autonomous routine runs, pushing Axis A hard cancels it.
int driveTask() {
  while (1) {
    if (autostate == false) {
      if (drive::autoDriving == false) {
        drive::driverControl(true);
      }
    } else {
      if (Controller.AxisA.position() > 90 ||
          Controller.AxisA.position() < -90) {
        touchLED.setColor(red);
        autostate = false;
        task::stop(autorun);

        leftDrive.setBrake(brake);
        rightDrive.setBrake(brake);
      }
    }
    wait(10, msec);
  }
  return 0;
}

// Qualification (teamwork) routine: place the preload and two field yellows
// on L4. The CHECKPOINT comments mark each step, so "it went wrong at
// checkpoint 4" points to one block. The numbers were tuned on the original
// author's robot. Every heading is measured from where the robot pointed
// when the Touch LED was pressed.
void autoqualification() {
  // Qualification routine: initialize the mechanisms, then handle the field targets in order
  drive::setHeadingPid(0.4, 0.01, 1);
  leftDrive.setBrake(brake);
  rightDrive.setBrake(brake);
  touchLED.setColor(red);
  BrainInertial.resetRotation();
  BrainInertial.setRotation(0, degrees);
  intakeMotor.spin(forward, 100, percent);

  // CHECKPOINT 1: drive to L4. About 10 in forward, curving to heading -37,
  // with the arm rising slowly.
  armMotor.spin(forward, 30, percent);
  drive::forDistance(-37, 30, 5, false);
  drive::forTime(-37, 34, 0.7, true);

  // CHECKPOINT 2: place the preload. Arm to the top, then back down.
  arm::raiseToL4();
  L4 = 1;
  armMotor.setVelocity(100, percent);
  armMotor.spinToPosition(0, degrees, false);
  // drive::forTime(-28, -20, 0.2, true);
  // rightDrive.setVelocity(40, percent);

  // CHECKPOINT 3: collect yellow 1. Swing right (right wheel backs up), drive
  // 3.5 in forward over the yellow with the intake on, then back up.
  rightDrive.setPosition(0, degrees);
  rightDrive.setVelocity(70, percent);
  rightDrive.spinToPosition(-73, degrees, true);

  // Turn and collect the first target on the floor
  intakeMotor.spin(forward, 100, percent);
  drive::forDistance(3, 40, 3.5, true);
  wait(0.3, seconds);
  rightDrive.setPosition(0, degrees);
  drive::move(-50, -50);
  while (rightDrive.position(degrees) > -80) {
    wait(2, msec);
  }
  //wait(1,seconds);
  //armMotor.spin(forward,80,percent);
  //drive::forTime(-25,22,1.3,false);
  //drive::turnTo(-28);
  //drive::move(-25,25);

  // CHECKPOINT 4: find the L4 post. Turn left slowly until the front sensor
  // sees the post (closer than tuning::l4PostSeenDis), keep turning until it
  // loses it again, then stop. No time limit: cancel if it keeps spinning.
  leftDrive.setVelocity(-26, rpm);
  rightDrive.setVelocity(26, rpm);
  while (frontDistance.objectDistance(mm) > tuning::l4PostSeenDis) {
    wait(2, msec);
  }
  while (frontDistance.objectDistance(mm) < tuning::l4PostSeenDis) {
    wait(2, msec);
  }
  leftDrive.stop(hold);
  rightDrive.stop(hold);
  wait(0.3, seconds);

  // CHECKPOINT 5: place yellow 1. Drive in for 0.4 s steering to heading -30
  // with the arm rising, tip the yellow onto L4, arm back down.
  armMotor.spin(forward, 100, percent);
  // wait(0.2, seconds);
  drive::forTime(-30, 30, 0.4, false);
  arm::raiseToL4();
  L4 = 2;
  armMotor.setVelocity(100, percent);
  armMotor.spinToPosition(0, degrees, false);
  /*rightDrive.setPosition(0,degrees);
  drive::move(-60,-60);
  while(rightDrive.position(degrees)>-50)
  {
    wait(8,msec);
  }*/

  // CHECKPOINT 6: collect yellow 2 and find the post again. Pivot back past
  // the post (sensor sees it, then loses it), drive 10 in at heading 28 over
  // the yellow, back up, then turn left until the sensor sees the post
  // (closer than 360 mm this time, because the robot is further away).
  drive::move(0, -60);
  while (frontDistance.objectDistance(mm) > tuning::l4PostSeenDis) {
    wait(2, msec);
  }
  while (frontDistance.objectDistance(mm) < tuning::l4PostSeenDis) {
    wait(2, msec);
  }
  rightDrive.setPosition(0, degrees);
  while (rightDrive.position(degrees) > -28) {
    wait(8, msec);
  }
  leftDrive.stop(hold);
  rightDrive.stop(hold);
  wait(0.1, seconds);
  // Turn toward the second yellow game piece
  drive::forDistance(28,60,10,true);
  wait(0.3,seconds);
  rightDrive.setPosition(0,degrees);
  drive::move(-75,-75);
  while(rightDrive.position(degrees)>-85)
  {
    wait(8,msec);
  }
  //drive::move(-25,25);
  leftDrive.setVelocity(-45, rpm);
  rightDrive.setVelocity(45, rpm);
  while(BrainInertial.rotation(degrees)>0)
  {
    wait(2,msec);
  }
  while(frontDistance.objectDistance(mm)>360)
  {
    wait(2,msec);
  }
  
  //drive::turnTo(-30);
  //intakeMotor.setVelocity(0,percent);
  //leftDrive.spin(forward,-70,percent);
  //while(BrainInertial.rotation(degrees)>-7)
  //{
  //  wait(8,msec);
  //}
  drive::move(0, 0);
  wait(0.3, seconds);

  // CHECKPOINT 7: place yellow 2. Drive in for 0.3 s steering to heading -30,
  // tip the yellow onto L4, arm to 270 (clear of the catapult).
  armMotor.spin(forward,100,percent);
  drive::forTime(-30,35,0.3,false);
  arm::raiseToL4();
  armMotor.setVelocity(100,percent);
  armMotor.spinToPosition(270,degrees,false);
  L4=3;

  //drive::turnTo(-50);

  // CHECKPOINT 8: swing round to heading -95, facing along the wall, ready
  // for the shots.
  rightDrive.setVelocity(0,rpm);
  rightDrive.stop(hold);
  //rightDrive.spinFor(-10,degrees,false);
  leftDrive.spin(forward,-90,rpm);
  while (BrainInertial.rotation(degrees)>-95)
  {
    wait(8,msec);
  }
  rightDrive.stop(hold);
  leftDrive.stop(hold);
  // (original placeholder: "write the league autonomous program here")
  touchLED.setColor(red);
  wait(0.1, seconds);
  leftDrive.setBrake(brake);
  rightDrive.setBrake(brake);
}

// Skills routine: runs the qualification routine first, then keeps scoring.
void autoskill() {
  // Opening: do the first set of mechanism actions and move to the launch position
  // Reversing PID
  autoqualification();
  // wait(0.3, seconds);
  drive::forDistance(-117,75,14.5,true);
  //wait(0.1,seconds);
  leftDrive.setVelocity(90,percent);
  rightDrive.setVelocity(90,percent);
  leftDrive.spinFor(75,degrees,false);
  rightDrive.spinFor(-75,degrees,true);
  leftDrive.setBrake(brake);
  rightDrive.setBrake(brake);
  rightDrive.stop(brake);
  drive::move(-88, -95);
  wait(1.3, seconds);
  autoinjstate = true;
  wait(0.2, seconds);
  drive::setHeadingPid(0.4, 0.00, 0.7);
  drive::forDistance(-86, 80, 30, true);
  wait(0.1, seconds);
  drive::move(-87, -100);
  while (backDistance.objectDistance(mm) > 60)
  {
    wait(2, msec);
  }
  autoinjstate = true;
  wait(0.2, seconds);
  BrainInertial.setRotation(-83, degrees);
  for (int i = 0; i < 3; i++) {
    // drive::forDistance(-92, 90, 30, false);
    // drive::forTime(-92, 90, 0.6, false);
    drive::move(87, 100);
    wait(2.05, seconds);
    drive::move(-85, -100);
    while (backDistance.objectDistance(mm) > 60)
    {
      wait(2, msec);
    }
    while (backDistance.objectDistance(mm) > 60)
    {
      wait(2, msec);
    }
    // drive::forTime(-84, -92, 2.1, false);
    autoinjstate = true;
    wait(0.2, seconds);
    // BrainInertial.setRotation(-83, degrees);
  }
  drive::move(87, 100);
    wait(2.05, seconds);
    drive::move(-85, -100);
    while (backDistance.objectDistance(mm) > 60)
    {
      wait(2, msec);
    }
    while (backDistance.objectDistance(mm) > 60)
    {
      wait(2, msec);
    }
    // drive::forTime(-84, -92, 2.1, false);
    wait(0.2, seconds);
    autoinjstate = true;
    wait(0.2, seconds);
  BrainInertial.setRotation(-83, degrees);
  drive::setHeadingPid(0.6, 0.00, 0.7);
  drive::forDistance(-51, 85, 25, false);
  drive::setHeadingPid(0.4, 0.00, 0.7);
  drive::forDistance(-51, 85, 13, false);

  // Move to the blue target area and fire repeatedly
  drive::forDistance(-70, -70, 8.5, false);
  drive::move(-95, -86);
  wait(1.4, seconds);
  //BrainInertial.setRotation(-83, degrees);
  autoinjstate = true;
  wait(0.20, seconds);
  drive::setHeadingPid(0.4, 0.00, 0.8);
  // Start scoring the 4 blue pieces
  drive::forDistance(-95, 85, 14, false);
  drive::forDistance(-45, 42, 8.6, false);
  drive::forTime(-88, 60, 1.65, false);
  //drive::forTime(-90, 63, 1.2, false);
  //BrainInertial.setRotation(-90, degrees);
 
  // Got the first blue piece
  
  // Shuttle back and forth to collect the remaining targets
  for (int i = 0; i < 3; i++) {
    drive::setHeadingPid(0.4, 0.002, 0.8);
    drive::forDistance(-196, -45, 10, false);
    drive::setHeadingPid(0.3, 0.001, 0.6);
    while(frontDistance.objectDistance(mm) <510)
    {
      drive::headingStep(-196, -45);
    }
    drive::move(-45, -45);
    autoinjstate = true;
    wait(0.15, seconds);
    drive::setHeadingPid(0.52, 0.002, 0.5);
    while(frontDistance.objectDistance(mm) > 460)
    {
      drive::headingStep(-160, 53);
    }
    drive::setHeadingPid(0.4, 0.002, 0.7);
    
    drive::forTime(-94, 45, 1.5, false);
    // wait(2000, seconds);
  }
  drive::setHeadingPid(0.4, 0.002, 0.8);
    drive::forDistance(-196, -45, 10, false);
    drive::setHeadingPid(0.3, 0.001, 0.6);
    while(frontDistance.objectDistance(mm) <510)
    {
      drive::headingStep(-196, -45);
    }
    drive::move(-45, -45);
    autoinjstate = true;
    wait(0.15, seconds);
  intakeMotor.stop();
}

} // namespace

} // namespace legacy
