#include "pros/misc.h"
#include "rw-config.h"
#include "rw/auton-selector.h"
#include "rw/devices.h"
#include "pros/rtos.hpp"
#include "rw/driver-control.h"
#include "rw/motor-control.h"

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
bool driveLift;
bool block = false;

void macro_lift() {
    while (true) {
        if (driveLift) {
            if (!manual) {
                if (level == 0) {
                    liftTarget = -7000;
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
        else if (optical.get_proximity() > 250) {
            toggleHue = optical.get_hue();
            if (toggleRed == true) {
                if (toggleHue > 40) {
                    toggle.move(-80);
                } else {
                    toggle.move(0);
                }
            } else if (toggleRed == false) {
                if (toggleHue < 190) {
                    toggle.move(-80);
                } else {
                    toggle.move(0);
                }
            }
        }
        else if (manual && controller_1.get_digital(E_CONTROLLER_DIGITAL_Y)) {
            toggle.move(127);
        }
        else if (!manual && liftError > 1500) {
            toggle.move(liftError * 0.001);
        } else {
            toggle.move(0);
        }
        delay(20);
    }
}

void lift_auto() {
    while (true) {
        if (!driveLift) {
            liftError = liftTarget - lift_rotation.get_position();
            if ((liftError * liftkP) < -90) {
                lift.move(-90);
            } else {
                lift.move(liftError * liftkP);
            }
        }
        delay(20);
    }
}

void runAutonomous() {
    driveLift = false;
    manual = false;
    runSelectedAuton();
}

double stick(controller_analog_e_t axis) {
    return controller_1.get_analog(axis) * 100.0 / 127.0;
}

void runDriver() {
    int time = 105000;
    driveLift = true;
    stopChassis(MotorBrake::coast);
    heading_correction = false;
    while (true) {
        driverArcade(stick(E_CONTROLLER_ANALOG_LEFT_Y), stick(E_CONTROLLER_ANALOG_RIGHT_X));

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

        if (time < 2300) {
            block = false;
        } else if (controller_1.get_digital_new_press(E_CONTROLLER_DIGITAL_R1)) {
            block = !block;
        }
        blocker.set_value(block);

        time = time - 10;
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
//   addAuton("Red Left 1Wall", red_left_1wall);
  addAuton("Red Left 2Wall", red_left_2wall);
//   addAuton("Red Right 1Wall", red_right_1wall);
//   addAuton("Red Right 2Wall", red_right_2wall);
//   addAuton("Blue Left 1Wall", blue_left_1wall);
//   addAuton("Blue Left 2Wall", blue_left_2wall);
//   addAuton("Blue Right 1Wall", blue_right_1wall);
//   addAuton("Blue Right 2Wall", blue_right_2wall);
//   addAuton("Skill", skill);
  startAutonSelector();
}
