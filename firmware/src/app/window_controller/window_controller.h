#ifndef WINDOW_CONTROLLER_H
#define WINDOW_CONTROLLER_H

#include <Arduino.h>
#include "../../drivers/temp_sensor/temp_sensor_driver.h"
#include "../../drivers/rtc/rtc_driver.h"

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
  void setMinTemp(float val) {
    MIN_TEMP = val;
  }
  void setMaxTemp(float val) {
    MAX_TEMP = val;
  }

  tempSensor sensor;
  RTC rtc;

  static constexpr int POWER_LEVEL = 100; // X/255 PWM Signal
  static constexpr unsigned long ACTUATION_DELAY = 30UL * 60UL * 1000UL; // 30 min in ms
  static constexpr unsigned long SENSOR_DELAY = 60UL * 1000UL; // 60s in ms
  static constexpr unsigned long TIME_DELAY = 15UL * 1000UL; // 15s in ms

  float MIN_TEMP = 21;
  float MAX_TEMP = 23;
  
  unsigned long lastActuationTime;
  unsigned long lastReadTempTime;

  // Alarm configurations (24-hour format)
  static constexpr uint8_t MORNING_ALARM_HOUR   = 8;
  static constexpr uint8_t MORNING_ALARM_MINUTE = 0;

  static constexpr uint8_t EVENING_ALARM_HOUR   = 22;
  static constexpr uint8_t EVENING_ALARM_MINUTE = 30;

  // Alarm trigger flags
  bool morningAlarm = false;
  bool eveningAlarm = false;
};

#endif