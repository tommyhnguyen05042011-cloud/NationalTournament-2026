#include "rw-config.h"
#include "rw/motor-control.h"
#include "rw/path-following.h"
using namespace pros;

// IMPORTANT: Remember to add respective function declarations to include/rw-config.h
// Then add each routine to the auton selector with addAuton() in runPreAutonomous() (src/rw-user.cpp)
// Format: returnType functionName() { code }

void exampleAuton() {
  // Use this for tuning linear and turn pid
  driveTo(60, 3000);
  turnToAngle(90, 2000);
  turnToAngle(135, 2000);
  turnToAngle(150, 2000);
  turnToAngle(160, 2000);
  turnToAngle(165, 2000);
  turnToAngle(0, 2000);
  driveTo(-60, 3000);
}

void exampleAuton2() {
  moveToPoint(24, 24, 1, 2000, false);
  moveToPoint(48, 48, 1, 2000, true);
  moveToPoint(24, 24, -1, 2000, true);
  moveToPoint(0, 0, 1, 2000, true);
  correct_angle = 0;
  driveTo(24, 2000, false, 8);
  turnToAngle(90, 800, false);
  turnToAngle(180, 800, true);
}

/*
 * pathExample
 * Drives a smooth S-curve with pure pursuit, then backs along it with RAMSETE.
 * Paths use field coordinates, so the auton starts with setPose().
 */
void pathExample() {
  setPose(-36, -60, 0);
  Path out = pathFromPoints({{-36, -60}, {-36, -32}, {-12, -22}, {12, -30}, {34, -24}});
  followPath(out, 5000);
  Path back = pathFromPoints({{34, -24}, {12, -30}, {-12, -22}, {-36, -32}, {-36, -52}});
  followPathRamsete(back, 5000, true);
}

/*
 * profiledExample
 * Straight drives and turns with motion profiles: they speed up and slow down smoothly.
 */
void profiledExample() {
  driveProfiled(36, 3000);
  turnProfiled(90, 2000);
  driveProfiled(24, 3000);
  turnProfiled(0, 2000);
  driveProfiled(-36, 3000);
}

void red_left() {}

void red_right() {}

void blue_left() {}

void blue_right() {}

void skill() {
  manual = false;
  toggleRed = true;
  setPose(-60.9, 0, 270);
  liftTarget = -7000;
  claw.move(127);
  delay(650);
  liftTarget = 30000;

  // preload -> goal #1
  boomerang(-48, -21.2, -1, 0, 0.4, 1600, true, 6);
  waitForMotion();
  resetPositionFront();
  resetPositionLeft();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(300);

  // stack #1 -> goal #1
  moveToPoint(-47.5, -9, 1, 400, true, 10);
  waitForMotion();
  resetPositionLeft();
  turnToPoint(-23.5, -25.8, -1, 500);
  claw.move(127);
  waitForMotion();
  resetPositionFront();
  resetPositionLeft();
  moveToPoint(-37, -16.2, -1, 350, true, 8);
  moveToPoint(-25, -26.5, -1, 690, true, 3);
  waitForMotion();
  cancelMotion();
  delay(200);
  liftTarget = 47000;
	delay(400);
  turnToAngle(90, 600, true, 6);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-45, -24.5, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  liftTarget = -7000;
	delay(300);
  claw.move(-127);
  delay(150);

  // stack #2 -> goal #1
  moveToPoint(-30, -23.5, 1, 650, true, 11);
  waitForMotion();
  resetPositionRight();
  turnToPoint(-47, -47, -1, 500);
  liftTarget = -7000;
  claw.move(127);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-40, -36, -1, 350, false, 7);
  moveToPoint(-50, -48, -1, 850, true, 3);
  waitForMotion();
  cancelMotion();
  resetPositionLeft();
  resetPositionRight();
  liftTarget = 70000;
  delay(400);
  turnToAngle(180, 800, true, 6);
  waitForMotion();
  resetPositionFront();
  resetPositionRight();
  moveToPoint(-47, -29, -1, 1000, true, 5);
  waitForMotion();
  resetPositionFront();
  resetPositionRight();
  liftTarget = 37000;
  delay(350);
  claw.move(-127);
  liftTarget = -7000;

  // matchload pin -> goal #2
  moveToPoint(-47, -57, 1, 800, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionRight();
  resetPositionFront();
  turnToAngle(90, 800, true, 9);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-60.9, -58.7, -1, 1500, true, 5);
  waitForMotion();
  resetPositionRight();
  delay(400);
  runAsync([] {
    moveToPoint(-38, -59, 1, 1200, true, 7);
  });
  delay(250);
  liftTarget = 32000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(225, 600, true, 6);
  moveToPoint(-30.8, -51.5, -1, 600, true, 6);
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #1 -> goal #2
  moveToPoint(-47, -57.5, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-62, -58.5, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47, 1, 800, true, 8);
  });
  delay(250);
  liftTarget = 47000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(270, 800, true, 6);
  boomerang(-27, -47, -1, 270, 0.1, 600, true, 6);
  waitForMotion();
  setPose(-31.1, -47, 270);
  resetPositionLeft();
  resetPositionFront();
  liftTarget = -7000;
  delay(300);
  claw.move(-127);
  delay(200);

  // matchload stack #2 -> goal #2
  moveToPoint(-47, -56, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-60.8, -56, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47, 1, 800, true, 8);
  });
  delay(250);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(270, 800, true, 6);
  boomerang(-27, -47, -1, 270, 0.1, 600, true, 6);
  waitForMotion();
  setPose(-31.1, -47, 270);
  resetPositionLeft();
  resetPositionFront();
  liftTarget = 37000;
  delay(300);
  claw.move(-127);
  delay(200);
  liftTarget = -7000;

  // matchload stack #3 -> goal #2
  moveToPoint(-47, -57, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-60.8, -57, -1, 1500, true, 6);
  waitForMotion();
  resetPositionRight();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47, 1, 800, true, 8);
  });
  delay(250);
  liftTarget = 95000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(270, 800, true, 6);
  boomerang(-27, -47.7, -1, 270, 0.1, 600, true, 6);
  waitForMotion();
  delay(200);
  setPose(-31.1, -47, 270);
  resetPositionLeft();
  resetPositionFront();
  liftTarget = 70000;
  delay(300);
  claw.move(-127);
  delay(400);
  liftTarget = -7000;

  // matchload stack #4 -> goal #2
  moveToPoint(-47, -57, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  turnToAngle(90, 800, true);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-60.8, -57, -1, 1300, true, 6);
  waitForMotion();
  resetPositionRight();
  delay(400);
  runAsync([] {
    moveToPoint(-40.5, -47, 1, 800, true, 8);
  });
  delay(250);
  liftTarget = 70000;
  waitForMotion();
  resetPositionRight();
  turnToAngle(270, 800, true, 6);
  liftTarget = 114000;
  boomerang(-27, -47.7, -1, 270, 0.1, 600, true, 6);
  waitForMotion();
  delay(200);
  setPose(-31.1, -47, 270);
  resetPositionLeft();
  resetPositionFront();
  liftTarget = 70000;
  delay(300);
  claw.move(-127);
  delay(400);
  liftTarget = -7000;

  // matchload stack #5 -> goal #1
  moveToPoint(-47, -57, 1, 1000, true, 9);
  delay(200);
  claw.move(127);
  liftTarget = -7000;
  waitForMotion();
  resetPositionLeft();
  resetPositionFront();
  turnToAngle(90, 500, true);
  waitForMotion();
  resetPositionRight();
}