#include "pros/misc.h"
#include "rw-config.h"
#include "rw/devices.h"
#include "pros\rtos.hpp"

using namespace pros;

int level = 0; /* keeps track of lift's current level */

bool manual = false; /* state of control, manual or macroed.
                        when manual, driver will be able
                        to move the lift to whatever degree of movement he needs */
int liftTarget;
int liftError;
float liftkP = 0.007;
bool toggleRed = true;
int toggleHue;
bool autonLift;
bool driveLift;

void macro_lift() {
    while (true) {
        if (driveLift) {
            if (!manual) {
                if (level == 0) {
                    liftTarget = -4000;
                } else if (level == 1) {
                    liftTarget = 37000;
                } else if (level == 2) {
                    liftTarget = 59000;
                } else if (level == 3) {
                    liftTarget = 81000;
                } else if (level == 4) {
                    liftTarget = 113000;
                }
                liftError = liftTarget - lift_rotation.get_position();

                if ((liftError * liftkP) < -90) {
                    lift.move(-90);
                } else {
                    lift.move(liftError * liftkP);
                }
            }
        }
        delay(20);
    }
}

void macro_toggle() {
    while (true) {
        if (controller_1.get_digital(E_CONTROLLER_DIGITAL_L2)) {
            toggle.move(-127);
        }
        else if (optical.get_proximity() > 240) {
            toggleHue = optical.get_hue();
            if (toggleRed == true) {
                if (toggleHue > 20) {
                    toggle.move(-100);
                } else {
                    toggle.move(0);
                }
            } else if (toggleRed == false) {
                if (toggleHue < 70) {
                    toggle.move(-100);
                } else {
                    toggle.move(0);
                }
            }
        }
        else if (manual && controller_1.get_digital(E_CONTROLLER_DIGITAL_Y)) {
            toggle.move(127);
        }
        else if (!manual && (liftError * liftkP) > 0) {
            toggle.move(127);
        } else {
            toggle.move(0);
        }
        delay(20);
    }
}

void lift_auto() {
    while (true) {
        if (autonLift) {
            liftError = liftTarget - lift_rotation.get_position();
            if ((liftError * liftkP) < -75) {
                lift.move(-75);
            } else {
                lift.move(liftError * liftkP);
            }
        }
        delay(20);
    }
}

// Modify autonomous, driver, or pre-auton code below. src/main.cpp calls these.

void runAutonomous() {
    // Runs the routine picked on the Brain screen (or with the controller arrows while disabled).
    // Add routines to the list in runPreAutonomous() below.
    inertial_sensor.tare();
    vertical_tracker.reset();
    horizontal_tracker.reset();
    lift_rotation.reset_position();
    runSelectedAuton();
}

// Controller sticks read -127 to 127; RW's driver functions take -100 to 100
double stick(controller_analog_e_t axis) {
    return controller_1.get_analog(axis) * 100.0 / 127.0;
}

void runDriver() {
    driveLift = false;
    stopChassis(MotorBrake::coast);
    heading_correction = false;
    while (true) {
        driverArcade(stick(E_CONTROLLER_ANALOG_LEFT_Y), stick(E_CONTROLLER_ANALOG_RIGHT_X));
        // Tune feel with driver_curve and driver_deadband in src/rw-config.cpp

        // claw control
        if (controller_1.get_digital(E_CONTROLLER_DIGITAL_R1)) {
            claw.move(-127);
        } else {
            claw.move(127);
        }

        // manual lift toggle
        if (controller_1.get_digital_new_press(E_CONTROLLER_DIGITAL_B)) {
            manual = !manual;
        }

        // lift level control
        if (manual) {
            if (controller_1.get_digital(E_CONTROLLER_DIGITAL_Y)) {
                lift.move(127);
                toggle.move(127);
            } else if (controller_1.get_digital(E_CONTROLLER_DIGITAL_RIGHT)) {
                lift.move(-80);
            } else {
                lift.move(0);
                lift.brake();
            }
        } else {
            if (controller_1.get_digital_new_press(E_CONTROLLER_DIGITAL_Y)) {
                if (level < 4) {
                    level++;
                }
            } else if (controller_1.get_digital_new_press(E_CONTROLLER_DIGITAL_RIGHT)) {
                if (level > 0) {
                    level--;
                }
            }
        }
        if (controller_1.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            runAutonomous();
        }
        delay(10);
    }
}

void runPreAutonomous() {
  // Calibrate the inertial sensor and wait for it (about 2 seconds)
  inertial_sensor.reset(true);

  // odom tracking (picks the setup from using_horizontal_tracker / using_vertical_tracker)
  startOdometry();
  startMcl();

  // Autonomous routines for the selector, in the order they appear on the Brain screen
//   addAuton("Red Left", red_left);
//   addAuton("Red Right", red_right);
//   addAuton("Blue Left", blue_left);
//   addAuton("Blue Right", blue_right);
  addAuton("Skill", skill);
  startAutonSelector();
}
