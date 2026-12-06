#ifndef WINDOW_CONTROLLER_H
#define WINDOW_CONTROLLER_H

#include <Arduino.h>
#include "../../drivers/temp_sensor/temp_sensor_driver.h"

class windowController {
public:
  // Constructor
  windowController() 
    : lastActuationTime(0), 
      lastReadTempTime(0) {}

  // Public methods
  void begin();
  void update();

private:
  tempSensor sensor;

  static constexpr int POWER_LEVEL = 100; // X/255 PWM Signal
  static constexpr unsigned long ACTUATION_DELAY = 600UL * 1000UL; // 10 min in ms
  static constexpr unsigned long SENSOR_DELAY = 60UL * 1000UL; // 1 min in ms

  static constexpr int MIN_TEMP      = 21;
  static constexpr int MAX_TEMP      = 23;
  
  unsigned long lastActuationTime;
  unsigned long lastReadTempTime;
};

#endif