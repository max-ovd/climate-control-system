/** 
  * Adapted from: KEVIN DARRAH
  * Link: https://www.kevindarrah.com/download/arduino_code/MCP7940.ino
*/

#include <Wire.h>
#include "rtc_driver.h"


void RTC::begin() {
  Wire.setClock(100000);
  Wire.begin();

  // Enable battery backup
  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCWKDAY);
  Wire.endTransmission();

  Wire.requestFrom(RTCADDR, (uint8_t) 1);
  uint8_t rtcWeekdayRegister = Wire.read();

  rtcWeekdayRegister |= 0x08;

  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCWKDAY);
  Wire.write(rtcWeekdayRegister);
  Wire.endTransmission();

  // Force 24-hour mode
  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCHOUR);
  Wire.endTransmission();

  Wire.requestFrom(RTCADDR, (uint8_t) 1);
  uint8_t hourRegister = Wire.read();

  hourRegister &= 0x3F;

  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCHOUR);
  Wire.write(hourRegister);
  Wire.endTransmission();

  // Start oscillator
  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCSEC);
  Wire.endTransmission();

  Wire.requestFrom(RTCADDR, (uint8_t) 1);
  uint8_t rtcSecondRegister = Wire.read();

  rtcSecondRegister |= 0x80;

  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCSEC);
  Wire.write(rtcSecondRegister);
  Wire.endTransmission();
}

Time RTC::getTime() {
  // Read seconds, minutes, and hours
  Wire.beginTransmission(RTCADDR);
  Wire.write(RTCSEC);
  Wire.endTransmission();

  Wire.requestFrom(RTCADDR, (uint8_t) 3);

  rtcSeconds = Wire.read() & 0x7F;
  rtcMinutes = Wire.read() & 0x7F;
  rtcHours = Wire.read() & 0x3F;

  // Convert BCD to decimal
  rtcSeconds = (rtcSeconds >> 4) * 10 + (rtcSeconds & 0x0F);
  rtcMinutes = (rtcMinutes >> 4) * 10 + (rtcMinutes & 0x0F);
  rtcHours   = (rtcHours >> 4) * 10 + (rtcHours & 0x0F);

  return {rtcSeconds, rtcMinutes, rtcHours};
}