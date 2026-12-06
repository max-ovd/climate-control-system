#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include <Arduino.h>

class tempSensor {
public:
    tempSensor() {
        tempIndex = 0;
        tempSum   = INITIAL_TEMP * SIZE;
        
        for (int i = 0; i < SIZE; i++) {
            temps[i] = INITIAL_TEMP;
        }
    }

    float temp;

    void begin();
    float readTemp();
    float getTemp();

private:
    void addSample(float);

    static constexpr int INITIAL_TEMP = 22;
    static constexpr int INPUT_VOLTAGE = 5;
    static constexpr int SENSOR_PIN    = A7;
    static constexpr int SIZE          = 10;

    int tempIndex;
    float tempSum;
    float temps[SIZE];
};


#endif