#include "actuator_driver.h"
#include <Arduino.h>

static void actuatorStop();

void actuatorInit() {
  pinMode(EN, OUTPUT);
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);

  /* ensure actuator starts at rest */
  digitalWrite(EN, HIGH);
  actuatorStop();
  digitalWrite(EN, LOW);
}

void actuatorOpen(const int POWER_LEVEL) {
  analogWrite(RPWM, POWER_LEVEL);
  analogWrite(LPWM, 0);

  delay(ACTUATION_DURATION);
  actuatorStop();
}

void actuatorClose(const int POWER_LEVEL) {
  analogWrite(RPWM, 0);
  analogWrite(LPWM, POWER_LEVEL);

  delay(ACTUATION_DURATION);
  actuatorStop();
}

static void actuatorStop() {
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
}
