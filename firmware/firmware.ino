#include "src/app/window_controller/window_controller.h"

windowController controller;

void setup() {
  controller.begin();
}

void loop() {
  controller.update();
}