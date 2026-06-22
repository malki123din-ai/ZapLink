#include "Functions.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const int startPin = 9; 
byte totalChipsFound = 0;
byte devices[10];

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


void I2CScanner() {
  Serial.println("Scanning...");

  for (byte address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println("  !");
      devices[totalChipsFound] = address; // Store the found address

      ++totalChipsFound;
    } else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }
    delay(10); // Short delay to avoid overwhelming the bus
  }


  if (totalChipsFound == 0) {
    Serial.println("No I2C devices found\n");
  } else {
    Serial.println("done\n");
  }
}

void updateLEDDisplay(float totalV, float totalI, float totalp) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  display.setCursor(0,0);
  display.print("Total V: ");
  display.print(totalV, 2);
  display.print(" V");

  display.setCursor(0,20);
  display.print("Total I: ");
  display.print(totalI, 2);
  display.print(" A");

  display.setCursor(0,40);
  display.print("Total P: ");
  display.print(totalp, 2);
  display.print(" W");

  display.display();
}


