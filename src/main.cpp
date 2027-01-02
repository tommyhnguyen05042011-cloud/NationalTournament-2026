#include "main.h"
#include "rw-config.h"

using namespace pros;

void initialize() {
  lift_rotation.set_position(0);
  optical.set_led_pwm(100);
  blocker.set_value(false);
  Task autoLiftTask(lift_auto);
  Task lift_macro(macro_lift);
  runPreAutonomous();
  Task toggle_task(macro_toggle);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
  runAutonomous();
}

void opcontrol() {
  runDriver();
}
