#include "main.h"
#include "rw-config.h"

using namespace pros;

void initialize() {
  lift_rotation.set_position(0);
  Task autoLiftTask(lift_auto);
  Task lift_macro(macro_lift);
  // Task distanceReset_task(distanceReset);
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
