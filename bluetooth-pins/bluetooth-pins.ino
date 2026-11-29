/*
  Bluetooth Pins

  Receives single-character commands from a Bluetooth module (HC-05 or HC-06)
  and switches three digital outputs. Each output can drive an LED, a relay
  module or any load through its own driver circuit.

  Commands:
    '1'  toggles pin 2
    '2'  toggles pin 4
    '3'  toggles pin 7
    '4'  turns all three outputs off

  Bluetooth module wiring:
    Module TX  -> Arduino pin 10 (software RX)
    Module RX  -> Arduino pin 11 (software TX)
*/

#include <SoftwareSerial.h>

// Software serial pins (RX, TX)
const int BT_RX_PIN = 10;
const int BT_TX_PIN = 11;
const long BT_BAUD_RATE = 38400;  // Must match the module's configured baud rate

// Controlled outputs
const int OUTPUT_1 = 2;
const int OUTPUT_2 = 4;
const int OUTPUT_3 = 7;

SoftwareSerial bluetoothModule(BT_RX_PIN, BT_TX_PIN);

// Switches an output from on to off, or from off to on
void toggle(int pin) {
  digitalWrite(pin, !digitalRead(pin));
}

void turnAllOff() {
  digitalWrite(OUTPUT_1, LOW);
  digitalWrite(OUTPUT_2, LOW);
  digitalWrite(OUTPUT_3, LOW);
}

// Runs once at startup: opens the Bluetooth link and prepares the outputs
void setup() {
  // Start the software serial port that talks to the Bluetooth module
  bluetoothModule.begin(BT_BAUD_RATE);

  // Configure the three controlled pins as outputs
  pinMode(OUTPUT_1, OUTPUT);
  pinMode(OUTPUT_2, OUTPUT);
  pinMode(OUTPUT_3, OUTPUT);

  // Start from a known state with every output off
  turnAllOff();
}

// Runs continuously: waits for a command and applies it to the outputs
void loop() {
  // Nothing to do until a command arrives
  if (!bluetoothModule.available()) {
    return;
  }

  char command = bluetoothModule.read();

  switch (command) {
    case '1':
      toggle(OUTPUT_1);
      break;
    case '2':
      toggle(OUTPUT_2);
      break;
    case '3':
      toggle(OUTPUT_3);
      break;
    case '4':
      turnAllOff();
      break;
  }
}
