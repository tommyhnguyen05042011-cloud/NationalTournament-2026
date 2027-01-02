#pragma once
#include "pros/motors.hpp"
#include "pros/optical.hpp"
#include "pros/adi.hpp"
#include "rw/api.h"

using namespace pros;

// Your own devices (besides the ones RW uses, which are in rw/devices.h), defined in src/rw-config.cpp
extern MotorGroup lift;
extern Motor claw;
extern Rotation lift_rotation;
extern Optical optical;
extern Motor toggle;
extern adi::DigitalOut blocker;

// variables
extern int level;
extern bool manual;
extern int liftTarget;
extern int liftError;
extern float liftkP;
extern bool toggleRed;
extern int toggleHue;
extern bool driveLift;
extern bool block;

// additional macro
void macro_lift();
void macro_toggle();
void lift_auto();

// my paths
void red_left_2wall();
void red_left_1wall();
void red_right_2wall();
void red_right_1wall();
void blue_left_2wall();
void blue_left_1wall();
void blue_right_2wall();
void blue_right_1wall();
void skill();

// Called from src/main.cpp (src/rw-user.cpp)
void runPreAutonomous();
void runAutonomous();
void runDriver();
