#include "main.h"
#include "rw-config.h"
#include "rw/motor-control.h"
#include "rw/path-following.h"
#include "rw/path.h"

using namespace pros;

void initialize() {
  lift_rotation.set_position(0);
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
