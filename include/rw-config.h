#pragma once
#include "pros/motors.hpp"
#include "pros/optical.hpp"
#include "rw/api.h"

using namespace pros;

// Your own devices (besides the ones RW uses, which are in rw/devices.h), defined in src/rw-config.cpp
extern MotorGroup lift;
extern Motor claw;
extern Rotation lift_rotation;
extern Optical optical;
extern Motor toggle;

// variables
extern int level;
extern bool manual;
extern int liftTarget;
extern int liftError;
extern float liftkP;
extern bool toggleRed;
extern int toggleHue;
extern bool autonLift;
extern bool driveLift;

// additional macro
void macro_lift();
void macro_toggle();
void lift_auto();

// e.g auton paths
void exampleAuton();
void exampleAuton2();
void pathExample();
void profiledExample();

// my paths
void red_left();
void red_right();
void blue_left();
void blue_right();
void skill();

// Called from src/main.cpp (src/rw-user.cpp)
void runPreAutonomous();
void runAutonomous();
void runDriver();
