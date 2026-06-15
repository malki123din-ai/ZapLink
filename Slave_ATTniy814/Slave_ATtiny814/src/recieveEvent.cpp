#include "recieveEvent.h"
#include <Wire.h>

volatile byte dynamicAddr = 0;
volatile bool assigned = false;

void receiveEvent(int howMany) {
  if (Wire.available()) {
    dynamicAddr = Wire.read();
    assigned = true;
  }
}

