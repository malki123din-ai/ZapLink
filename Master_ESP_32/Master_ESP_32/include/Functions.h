#ifndef I2C_SCANNER_H
#define I2C_SCANNER_H



#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


void I2CScanner() ;
void updateLEDDisplay(float totalV, float totalI, float totalp);

#endif