#include <Wire.h>
#include "recieveEvent.h"

#define DEFAULT_ADDR 0x22
#define PIN_CH_IN  4  // Input from previous slave
#define PIN_CH_OUT 5  // Output to next slave

volatile byte dynamicAddr = 0;
volatile bool assigned = false;

void setup() {
  pinMode(PIN_CH_IN, INPUT);
  pinMode(PIN_CH_OUT, OUTPUT);
  digitalWrite(PIN_CH_OUT, LOW);

  // 1. Wait until the 'Select' signal reaches this module
  while (digitalRead(PIN_CH_IN) == LOW) {
    // Low power sleep could be implemented here
  }

  // 2. Join the bus with a temporary address to listen for the Master
  Wire.begin(DEFAULT_ADDR);
  Wire.onReceive(receiveEvent);
}

void loop() {
  if (assigned) {
    // 3. Signal the next slave in the chain
    digitalWrite(PIN_CH_OUT, HIGH);

    // 4. Re-initialize I2C with the new unique address
    Wire.end(); 
    Wire.begin(dynamicAddr);
    
   
  }
}
