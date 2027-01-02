#include "rw-config.h"
#include "rw/driver-control.h"
#include "rw/motor-control.h"
using namespace pros;

// IMPORTANT: Remember to add respective function declarations to include/rw-config.h
// Then add each routine to the auton selector with addAuton() in runPreAutonomous() (src/rw-user.cpp)
// Format: returnType functionName() { code }

void red_left_1wall() {}

void red_left_2wall() {
  manual = false;
  toggleRed = true;
  setPose(-60.9, 0, 270);
  liftTarget = -7000;
  claw.move(127);
  delay(550);
  liftTarget = 35000;

  // preload -> alliance goal
  boomerang(-47.5, -20.4, -1, 0, 0.3, 130, true, 6.35);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);

  // wall stack -> alliance goal
  moveToPoint(-49, -7, 1, 600, true, 10);
  claw.move(127);
  resetPositionBack();
  resetPositionLeft();
  turnToPoint(-59.5, -16, -1, 300);
  resetPositionBack();
  resetPositionLeft();
  moveToPoint(-59.5, -16, -1, 850, true, 5);
  waitForMotion();
  driverTank(0, -127);
  delay(450);
  driverTank(0, 0);
  cancelMotion();
  liftTarget = 47000;
  delay(200);
  driverTank(-100, 30);
  delay(200);
  driverTank(0, 0);
  resetPositionLeft();
  resetPositionBack();
  moveToPoint(-59.5, -14.2, 1, 500, true, 6.5);
  turnToAngle(303, 400, true, 6);
  moveToPoint(-47, -23.5, -1, 300, true, 8);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  liftTarget = -7000;
  delay(200);
  claw.move(-127);

  // // stack -> alliance goal
  // moveToPoint(-60.5, -14.2, 1, 500, true, 8);
  // claw.move(127);
  // turnToPoint(-59.5, -32, -1, 300);
  // resetPositionLeft();
  // resetPositionBack();
  // moveToPoint(-55, -37.5, -1, 800, false, 8);
  // moveToPoint(-47, -46.8, -1, 400, true, 4.5);
  // waitForMotion();
  // resetPositionLeft();
  // resetPositionBack();
  // delay(200);
  // liftTarget = 50000;
  // turnToAngle(193, 600, true, 5);
  // liftTarget = 70000;
  // moveToPoint(-47, -23.5, -1, 600, true, 6);
  // waitForMotion();
  // resetPositionRight();
  // liftTarget = -7000;
  // delay(450);
  // claw.move(-127);

  // wall stack -> neutral goal
  moveToPoint(-59, -16.2, 1, 500, true, 8);
  claw.move(127);
  turnToPoint(-59, 10.7, -1, 600);
  moveToPoint(-59, 10.7, -1, 2000, true, 8);
  waitForMotion();
  resetPositionBack();
  resetPositionRight();
  driverTank(-127, 0);
  delay(450);
  driverTank(0, 0);
  cancelMotion();
  liftTarget = 47000;
  delay(200);
  driverTank(40, -90);
  delay(200);
  driverTank(0, 0);
  resetPositionBack();
  resetPositionRight();
  moveToPoint(-59.5, 14.2, 1, 500, true, 6.5);
  turnToAngle(233, 400, true, 6);
  moveToPoint(-47, 23.5, -1, 300, true, 8);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
}

void red_right_1wall() {}

void red_right_2wall() {
  manual = false;
  toggleRed = true;
  setPose(0, -60.9, 270);
  liftTarget = -7000;
  claw.move(127);
  delay(550);
  liftTarget = 35000;

  // preload -> alliance goal
  boomerang(-20.4, -47.5, -1, 90, 0.3, 130, true, 6.35);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);

  // wall stack -> alliance goal
  moveToPoint(-7, -49, 1, 600, true, 10);
  claw.move(127);
  resetPositionBack();
  resetPositionLeft();
  turnToPoint(-16, -59.5, -1, 300);
  resetPositionBack();
  resetPositionLeft();
  moveToPoint(-16, -59.5, -1, 850, true, 5);
  waitForMotion();
  driverTank(0, -127);
  delay(450);
  driverTank(0, 0);
  cancelMotion();
  liftTarget = 47000;
  delay(200);
  driverTank(-100, 30);
  delay(200);
  driverTank(0, 0);
  resetPositionLeft();
  resetPositionBack();
  moveToPoint(-14.2, -59.5, 1, 500, true, 6.5);
  turnToAngle(147, 400, true, 6);
  moveToPoint(-23.5, -47, -1, 300, true, 8);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  liftTarget = -7000;
  delay(200);
  claw.move(-127);

  // stack -> alliance goal
  moveToPoint(-14.2, -60.5, 1, 500, true, 8);
  claw.move(127);
  turnToPoint(-32, -59.5, -1, 300);
  resetPositionLeft();
  resetPositionBack();
  moveToPoint(-37.5, -55, -1, 800, false, 8);
  moveToPoint(-47, -46.8, -1, 400, true, 4.5);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  delay(200);
  liftTarget = 50000;
  turnToAngle(257, 600, true, 5);
  liftTarget = 70000;
  moveToPoint(-23.5, -47, -1, 600, true, 6);
  waitForMotion();
  resetPositionRight();
  liftTarget = -7000;
  delay(350);
  claw.move(-127);

  // wall stack -> neutral goal
  moveToPoint(-32, -59.5, 1, 500, true, 8);
  claw.move(127);
  turnToPoint(10.7, -59.5, -1, 600);
  moveToPoint(10.7, -59.5, -1, 2000, true, 8);
  waitForMotion();
  resetPositionBack();
  resetPositionRight();
  driverTank(-127, 0);
  delay(450);
  driverTank(0, 0);
  cancelMotion();
  liftTarget = 47000;
  delay(200);
  driverTank(40, -90);
  delay(200);
  driverTank(0, 0);
  resetPositionBack();
  resetPositionRight();
  moveToPoint(14.2, -59.5, 1, 500, true, 6.5);
  turnToAngle(217, 400, true, 6);
  moveToPoint(23.5, -47, -1, 300, true, 8);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
}

void blue_left_1wall() {}

void blue_left_2wall() {}

void blue_right_1wall() {}

void blue_right_2wall() {};

void skill() {
  manual = false;
  toggleRed = true;
  setPose(-60.9, 0, 270);
  liftTarget = -7000;
  claw.move(127);
  delay(600);
  liftTarget = 35000;

  // preload -> goal #1
  boomerang(-47.5, -20.4, -1, 0, 0.4, 1600, true, 6);
  waitForMotion();
  resetPositionLeft();
  resetPositionBack();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(200);

  // stack #1 -> goal #1
  moveToPoint(-47, -6, 1, 400, true, 10);
  waitForMotion();
  resetPositionLeft();
  turnToPoint(-23.5, -20, -1, 300);
  claw.move(127);
  waitForMotion();
  resetPositionLeft();
  moveToPoint(-35.4, -13, -1, 400, true, 8);
  moveToPoint(-23.5, -20, -1, 800, true, 3);
  waitForMotion();
  cancelMotion();
  delay(200);
  liftTarget = 47000;
	delay(200);
  turnToAngle(90, 500, true, 7);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-42, -24.5, -1, 800, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  liftTarget = -7000;
	delay(300);
  claw.move(-127);
  delay(150);

  // stack #2 -> goal #1
  moveToPoint(-30, -23.5, 1, 650, true, 11);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToPoint(-48, -51, -1, 400);
  liftTarget = -7000;
  claw.move(127);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-39, -37.2, -1, 350, false, 7);
  moveToPoint(-48, -51, -1, 850, true, 3);
  waitForMotion();
  cancelMotion();
  resetPositionLeft();
  resetPositionRight();
  resetPositionBack();
  liftTarget = 70000;
  delay(200);
  turnToAngle(170, 600, true, 6);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-47, -29, -1, 700, true, 5);
  waitForMotion();
  resetPositionRight();
  liftTarget = 37000;
  delay(350);
  claw.move(-127);
  liftTarget = -7000;

  // matchload pin -> goal #2
  moveToPoint(-50, -59, 1, 1000, true, 8);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(90, 500, true, 9);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-60.3, -59, -1, 1500, true, 5);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-38, -59, 1, 1200, true, 7);
  });
  waitUntilTraveled(10);
  liftTarget = 35000;
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToAngle(232, 600, true, 6);
  moveToPoint(-29.5, -51.9, -1, 600, true, 6);
  waitForMotion();
  resetPositionLeft();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #1 -> goal #2
  moveToPoint(-47, -59, 1, 700, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 600, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.5, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47.5, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 47000;
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToAngle(270, 800, true, 6);
  boomerang(-27, -47, -1, 265, 0.1, 600, true, 5);
  waitForMotion();
  setPose(-31, -47, 270);
  resetPositionLeft();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #2 -> goal #2
  moveToPoint(-47, -59, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.5, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47.5, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToAngle(270, 800, true, 6);
  boomerang(-27, -47, -1, 265, 0.1, 600, true, 5);
  waitForMotion();
  delay(300);
  setPose(-31, -47, 270);
  resetPositionLeft();
  liftTarget = 37000;
  delay(300);
  claw.move(-127);
  delay(200);
  liftTarget = -7000;

  // matchload stack #3 -> goal #2
  moveToPoint(-47, -58, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.6, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47.5, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToAngle(270, 800, true, 6);
  liftTarget = 95000;
  boomerang(-27, -47, -1, 265, 0.1, 600, true, 5);
  waitForMotion();
  delay(300);
  setPose(-31, -47, 270);
  resetPositionLeft();
  delay(300);
  liftTarget = 37000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #4 -> goal #2
  runAsync([] {
    moveToPoint(-47, -58, 1, 1000, true, 9);
  });
  waitUntilTraveled(10);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.3, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47.5, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  turnToAngle(270, 800, true, 6);
  liftTarget = 114000;
  delay(500);
  boomerang(-27, -47, -1, 265, 0.1, 600, true, 5);
  waitForMotion();
  delay(300);
  setPose(-31, -47, 270);
  resetPositionLeft();
  resetPositionBack();
  delay(500);
  liftTarget = 37000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #5 -> goal #1
  runAsync([] {
    moveToPoint(-47, -58, 1, 1000, true, 9);
  });
  waitUntilTraveled(10);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.3, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-48, -47, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  resetPositionLeft();
  resetPositionBack();
  turnToAngle(180, 800, true, 6);
  liftTarget = 95000;
  boomerang(-48, -27, -1, 265, 0.1, 600, true, 5);
  waitForMotion();
  setPose(-47, -31, 270);
  resetPositionLeft();
  delay(300);
  liftTarget = 37000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload pin -> toggle
  runAsync([] {
    moveToPoint(-47, -58, 1, 1000, true, 9);
  });
  waitUntilTraveled(10);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  moveToPoint(-59.3, -59, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  resetPositionBack();
  delay(400);
  runAsync([] {
    moveToPoint(-5, -59, 1, 800, true, 8);
  });
  waitUntilTraveled(10);
  liftTarget = 37000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(180, 700, true, 7);
  moveToPoint(-5, -60.9, 1, 300, true, 5);
  waitForMotion();
  delay(600);

  // center goal
  moveToPoint(-11.65, -18.3, -1, 1500, true, 8);
  turnToAngle(212.5, 800, true, 7);
  liftTarget = 70000;
  delay(200);
  moveToPoint(-4, -6.1, -1, 800, true, 7);
  waitForMotion();
  delay(200);
  liftTarget = 37000;
}