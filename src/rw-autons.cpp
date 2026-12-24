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
  boomerang(-47.5, -21.5, -1, 0, 0.4, 1800, true, 5.6);
  waitForMotion();
  resetPositionFront();
  resetPositionLeft();
  liftTarget = -1000;
  delay(500);
  claw.move(-127);
  delay(400);

  // stack #1 -> goal #1
  moveToPoint(-47, -9, 1, 700, true, 9);
  waitForMotion();
  resetPositionLeft();
  turnToPoint(-23.5, -25.8, -1, 600);
  claw.move(127);
  waitForMotion();
  resetPositionFront();
  resetPositionLeft();
  moveToPoint(-35.1, -17.5, -1, 250, false, 8);
  moveToPoint(-23.5, -25.8, -1, 1200, true, 3);
  waitForMotion();
  cancelMotion();
  delay(400);
  liftTarget = 45000;
	delay(200);
  turnToAngle(90, 1000, true, 5);
  waitForMotion();
  resetPositionRight();
  boomerang(-44, -25, -1, 90, 0.3, 2000, true, 5);
  waitForMotion();
  resetPositionRight();
  liftTarget = 19000;
	delay(300);
  claw.move(-127);
  delay(400);

  // stack #2 -> goal #1
  moveToPoint(-30, -23.5, 1, 800, true, 9);
  waitForMotion();
  resetPositionRight();
  turnToPoint(-47, -47, -1, 500);
  liftTarget = 0;
  claw.move(127);
  waitForMotion();
  resetPositionRight();
  moveToPoint(-40, -36.8, -1, 300, false, 7);
  moveToPoint(-47, -46, -1, 1200, true, 3);
  waitForMotion();
  cancelMotion();
  resetPositionLeft();
  resetPositionRight();
  delay(400);
  liftTarget = 60000;
  delay(200);
  turnToPoint(-48.7, -28, -1, 800);
  waitForMotion();
  resetPositionFront();
  resetPositionRight();
  boomerang(-48.7, -28, -1, 180, 0.35, 2000, true, 5);
  waitForMotion();
  resetPositionFront();
  resetPositionRight();
  liftTarget = 45000;
  delay(250);
  claw.move(-127);
  delay(200);

  // // matchload pin -> goal #2
  // moveToPoint(-47, -56.5, 1, 2000, true, 9);
  // delay(200);
  // claw.move(127);
  // liftTarget = 0;
  // waitForMotion();
  // resetPositionRight();
  // resetPositionFront();
  // turnToAngle(90, 800, true, 9);
  // waitForMotion();
  // resetPositionRight();
  // moveToPoint(-60.9, -58, -1, 2000, true, 5);
  // waitForMotion();
  // resetPositionRight();
  // delay(400);
  // moveToPoint(-35, -58, 1, 2000, true, 7);
  // delay(250);
  // liftTarget = 26000;
  // waitForMotion();
  // resetPositionRight();
  // turnToAngle(227, 800, true, 6);
  // moveToPoint(-23.5, -47, -1, 2000, true, 7);
  // waitForMotion();
  // resetPositionLeft();
  // resetPositionFront();
  // liftTarget = 0;
  // delay(300);
  // claw.move(-127);
  // delay(200);

  // // matchload stack -> goal #2
  // moveToPoint(-35, -57.7, 1, 800, true, 9);
  // turnToPoint(-60.9, -57.5, -1, 800);
  // claw.move(127);
  // waitForMotion();
  // resetPositionRight();
  // moveToPoint(-60.9, -57, -1, 2000, true, 7.5);
  // waitForMotion();
  // resetPositionRight();
  // delay(400);
  // moveToPoint(-35, -57.5, 1, 2000, true, 7);
  // delay(250);
  // liftTarget = 38000;
  // turnToAngle(227, 800, true, 6);
  // moveToPoint(-23.5, -47, -1, 2000, true, 7);
  // waitForMotion();
  // liftTarget = 0;
  // delay(300);
  // claw.move(-127);
  // delay(200);
}