#ifndef RTC_DRIVER_H
#define RTC_DRIVER_H

#include <Arduino.h>

typedef struct {
    uint8_t s;
    uint8_t m;
    uint8_t h;
} Time;

class RTC {
public:
    void begin();
    Time getTime();

private:
    uint8_t rtcSeconds, rtcMinutes, rtcHours;

    // MCP7940N I2C address
    static constexpr uint8_t RTCADDR = 0b1101111;

    // RTC registers
    static constexpr uint8_t RTCSEC   = 0x00;
    static constexpr uint8_t RTCMIN   = 0x01;
    static constexpr uint8_t RTCHOUR  = 0x02;
    static constexpr uint8_t RTCWKDAY = 0x03;
};


#endif