#include <Arduino.h>
#include <Wire.h>
#include "HLW8032.h"

const int inputPin  = PIN_PA3;
const int outputPin = PIN_PA4;
const int ledPin    = PIN_PB2;
const int relayPin  = PIN_PB3;
const int buttonPin = PIN_PB0;

volatile byte receivedAddress = 0;

byte myAddress       = 0;
bool i2cStarted      = false;
bool addressAssigned = false;
bool state           = LOW;
volatile int receiveddata = 0;

float voltage = 0.0;
float current = 0.0;

unsigned long lastDebounceTime   = 0;
const unsigned long debounceDelay = 50;

Hlw8032 HL;

// Called automatically by the library when a complete valid frame is parsed
void onPowerData(int magic, float Vrms, float Irms, float P, float CF) {
    voltage = Vrms;
    current = Irms;
}

void receiveEvent(int bytes) {
    if (Wire.available()) {
        if (!addressAssigned) {
            receivedAddress = Wire.read();
        } else {
            receiveddata = Wire.read();
        }
    }
    while (Wire.available()) Wire.read();
}

void requestEvent() {
    Wire.write(state);
    Wire.write((uint8_t*)&voltage, sizeof(voltage));
    Wire.write((uint8_t*)&current, sizeof(current));
}

void setup() {
    pinMode(inputPin,  INPUT);
    pinMode(outputPin, OUTPUT);
    pinMode(ledPin,    OUTPUT);
    pinMode(relayPin,  OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);

    digitalWrite(outputPin, LOW);
    digitalWrite(ledPin,    LOW);

    // Register the callback — fires whenever a valid frame arrives
    HL.onReceiveCallBack(onPowerData);

    // Start Serial for HLW8032 — 4800 baud is standard for this chip
    Serial.begin(4800);

    while (!addressAssigned) {
        // Keep feeding the HLW8032 parser while waiting for address
        while (Serial.available()) {
            HL.rxProcess(Serial.read());
        }

        if (digitalRead(inputPin) == HIGH && !i2cStarted) {
            Wire.begin(0x00);
            Wire.onReceive(receiveEvent);
            i2cStarted = true;
        }

        if (i2cStarted && receivedAddress != 0 && myAddress == 0) {
            myAddress = receivedAddress;

            Wire.end();
            Wire.begin(myAddress);
            Wire.onReceive(receiveEvent);

            digitalWrite(outputPin, HIGH);

            digitalWrite(ledPin, HIGH);
            delay(1000);
            digitalWrite(ledPin, LOW);
            delay(1000);
            addressAssigned = true;
        }
    }

    Wire.onRequest(requestEvent);
    digitalWrite(ledPin, HIGH);
}

void loop() {
    // Feed every incoming byte to the parser — callback fires on complete frame
    while (Serial.available()) {
        HL.rxProcess(Serial.read());
    }

    // Handle relay toggle command from Master
    if (receiveddata == 1) {
        state = !state;
        digitalWrite(relayPin, state ? HIGH : LOW);
        digitalWrite(ledPin,   state ? HIGH : LOW);
        receiveddata = 0;
    }

    // Handle physical button with debounce
    if (digitalRead(buttonPin) == LOW && (millis() - lastDebounceTime) > debounceDelay) {
        state = !state;
        digitalWrite(relayPin, state ? HIGH : LOW);
        digitalWrite(ledPin,   state ? HIGH : LOW);
        lastDebounceTime = millis();
    }
}
