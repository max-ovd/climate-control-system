#include "temp_sensor_driver.h"

void tempSensor::begin() {
  pinMode(SENSOR_PIN, INPUT);
}

float tempSensor::readTemp() {
    /* Convert LM35DZ voltage reading --> temperature reading */
    int raw = analogRead(SENSOR_PIN);
    float voltageReading = (raw / 1024.0) * INPUT_VOLTAGE;
    float currentTemp = (voltageReading * 100.0);

    addSample(currentTemp);

   // Serial.print("Current Temp: ");
   // Serial.print(currentTemp);
   // Serial.print(" C | Avg Temp: ");
   // Serial.println(averageTemp);
}

void tempSensor::addSample(float new_temp) {
  tempSum -= temps[tempIndex];
  temps[tempIndex] = new_temp;
  tempSum += new_temp;

  tempIndex = (tempIndex + 1) % SIZE; // Advance index circularly
}

float tempSensor::getTemp() {
  return tempSum / SIZE;
}