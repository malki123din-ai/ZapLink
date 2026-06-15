#include <Arduino.h>
#include <Wire.h>
#include "I2CScanner.h"

const int startPin = 9; 
byte totalChipsFound = 0;
byte devices[10]; 

void setup() {
  Wire.begin();
  Serial.begin(9600);
  pinMode(startPin, OUTPUT);
  digitalWrite(startPin, LOW);
  
  delay(1000);
  digitalWrite(startPin, HIGH); // Wake up the first chip

  Serial.println("Starting Address Assignment...");

  for (byte i = 0; i < 5; i++) { // Max possible I2C addresses
    byte newAddress = 0x10 + i;
    
    Wire.beginTransmission(0x00); // Broadcast to whoever is "Enabled"
    delay(500);
    byte error = Wire.endTransmission();
    delay(500);
    if (error == 0){
      Wire.beginTransmission(0x00);
      Wire.write(newAddress);
      Wire.endTransmission(0x00);
    }

    if (error == 0) {
      // If error is 0, a chip acknowledged the broadcast!
      totalChipsFound++;
      Serial.print("Assigned Chip #");
      Serial.print(totalChipsFound);
      Serial.print(" to Address: 0x");
      Serial.println(newAddress, HEX);
      
      delay(1500); // Give the chip time to pass the torch
    } else {
      // No one answered the broadcast? We've reached the end of the chain.
      break; 
    }
  }

  Serial.print("Enumeration complete. Total chips found: ");
  Serial.println(totalChipsFound);
  I2CScanner();
}

void loop() {

}
