#include "window_controller.h"

#include "../../drivers/actuator/actuator_driver.h"


/* Initialize all peripherals */
void windowController::begin() {
  actuatorInit();
  sensor.begin();
  rtc.begin();
}

/* Control Actuator State */
void windowController::update() {
  /* TODO: Add RTC functionality */

  unsigned long currentTime = millis();

  /* Every 15s --> read time */
  if (currentTime - lastReadTempTime >= TIME_DELAY) {
    auto [seconds, minutes, hours] = rtc.getTime();

    /* MORNING ALARM */
    if (minutes == MORNING_ALARM_MINUTE && hours == MORNING_ALARM_HOUR) {
      actuatorClose(POWER_LEVEL);
      setMinTemp(21);
      setMaxTemp(23);
      lastActuationTime = currentTime;
    }

    /* EVENING ALARM */
    if (minutes == MORNING_ALARM_MINUTE && hours == MORNING_ALARM_HOUR) {
      actuatorOpen(POWER_LEVEL);
      setMinTemp(18.5);
      setMaxTemp(22);
      lastActuationTime = currentTime;
    }
  }

  /* Every minute --> read temp */
  if (currentTime - lastReadTempTime >= SENSOR_DELAY) {
    sensor.readTemp();
  }

  /* Every thirty minutes --> control actuator state */
  if (currentTime - lastActuationTime >= ACTUATION_DELAY) {
    int temp = sensor.getTemp();
    
    if (temp < MIN_TEMP) {
      actuatorClose(POWER_LEVEL);
    }
    else if (temp > MAX_TEMP) {
      actuatorOpen(POWER_LEVEL);
    }
  }
}