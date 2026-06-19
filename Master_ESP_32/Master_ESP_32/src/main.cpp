#include <Arduino.h>
#include <Wire.h>
#include "I2CScanner.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define MAX_SLAVES 30 

SlaveData dataStore[MAX_SLAVES];
byte activeSlaves[MAX_SLAVES];

const int startPin = 9;
byte totalChipsFound = 0;
byte devices[10]; 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Wire.begin();
  Serial.begin(9600);
  pinMode(startPin, OUTPUT);
  digitalWrite(startPin, LOW);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED failed"));
    for(;;);
  }
  display.clearDisplay();
  display.display();
  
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

struct SlaveData {
  float voltage;
  float current;
  float power;
  bool State;
};

// Array to hold data from all slaves
SlaveData dataStore[10]; 
unsigned long lastPoll = 0;

void loop() {
  if (millis() - lastPoll >= 5000) {
    float totalV = 0;
    float totalI = 0;
    float totalp = 0;
  

    // 1. COLLECT DATA
    for (int i = 0; i < totalChipsFound; i++) {
      byte targetAddr =devices[i];

      // Request 8 bytes from the slave (4 for V, 4 for I)
      if (Wire.requestFrom(targetAddr, (byte)9) == 9) {
        
        // Create temporary buffers
        byte vBuffer[4];
        byte iBuffer[4];

        // Read the first 4 bytes into voltage buffer
        for (int j = 0; j < 4; j++) vBuffer[j] = Wire.read();
        
        // Read the next 4 bytes into current buffer
        for (int j = 0; j < 4; j++) iBuffer[j] = Wire.read();
      
        dataStore[i].State = Wire.read();
        

        // Convert raw bytes to float using pointer casting
        // This takes the address of the buffer, tells the compiler to treat it 
        // as a float pointer, and then dereferences it to get the value.
        dataStore[i].voltage = *(float*)vBuffer;
        dataStore[i].current = *(float*)iBuffer;
        dataStore[i].power = dataStore[i].voltage * dataStore[i].current;

        // Now safely add to totals
        totalV += dataStore[i].voltage;
        totalI += dataStore[i].current;
        totalp += dataStore[i].power;
        
      } else {
        // Handle error: Slave didn't send enough data
        Serial.print("Error reading from 0x");
        Serial.println(targetAddr, HEX);
      }
    }
  
  

  updateLEDDisplay(totalV, totalI, totalp);

    // 3. SEND TO WEB SERVER
  sendDataToWebServer(dataStore, totalChipsFound);
  }
  lastPoll=millis();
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

void sendDataToWebServer(SlaveData* data, int count) {
  // Add your WiFi/HTTP code here
  Serial.println("Sending data to server...");
}
   

