#include "I2CScanner.h"

const int startPin = 9; 
byte totalChipsFound = 0;
byte devices[10];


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




