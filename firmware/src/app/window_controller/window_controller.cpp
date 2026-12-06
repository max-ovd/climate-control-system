#include "window_controller.h"

#include "../../drivers/actuator/actuator_driver.h"
#include "../../drivers/temp_sensor/temp_sensor_driver.h"
//#include "../../drivers/rtc/rtc_driver.h"

/* Initialize all peripherals */
void windowController::begin() {
  actuatorInit();
}

/* Control Actuator State */
void windowController::update() {
  /* TODO: Add RTC functionality */

  unsigned long currentTime = millis();

  /* Every minute --> read temp */
  if (currentTime - lastReadTempTime >= SENSOR_DELAY) {
    sensor.readTemp();
  }

  /* Every ten minutes --> control actuator state */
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