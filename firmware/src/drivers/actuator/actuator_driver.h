#ifndef ACTUATOR_DRIVER_H
#define ACTUATOR_DRIVER_H

/* ACTUATOR CONSTANTS */
constexpr int EN   = 8; // Enable pin (L_EN and R_EN tied together)
constexpr int RPWM = 6;
constexpr int LPWM = 5;
constexpr unsigned long ACTUATION_DURATION = 10UL * 1000UL; // 10s in ms

/* FUNCTION DECLARATIONS */
void actuatorInit();
void actuatorOpen(const int POWER_LEVEL);
void actuatorClose(const int POWER_LEVEL);

#endif