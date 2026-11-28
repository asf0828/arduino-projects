/*
  Access Control with Two Switches

  Access is granted only when both switches (A and B) are on. This is the
  behavior of an AND gate:

    S = A · B

    A | B | S | Green LED | Red LED | Display
    --+---+---+-----------+---------+--------
    0 | 0 | 0 | off       | on      |   0
    0 | 1 | 0 | off       | on      |   0
    1 | 0 | 0 | off       | on      |   0
    1 | 1 | 1 | on        | off     |   1

  Wiring:
    Switch A (middle terminal)  -> pin 2
    Switch B (middle terminal)  -> pin 3
    Segments a to g             -> pins 4 to 10 (each through a 330 ohm resistor)
    Green LED (anode)           -> pin 11 (through a 330 ohm resistor)
    Red LED (anode)             -> pin 12 (through a 330 ohm resistor)
    Display common pin          -> GND (common-cathode display)

  The outer terminals of each switch go to 5 V and GND, so the input always
  reads a defined level: HIGH (1) when the switch is on, LOW (0) when it is off.
*/

// Inputs
const int SWITCH_A = 2;
const int SWITCH_B = 3;

// Outputs
const int GREEN_LED = 11;
const int RED_LED = 12;

// Segment pins, in order a, b, c, d, e, f, g
const int SEGMENT_PINS[7] = {4, 5, 6, 7, 8, 9, 10};

// Which segments are lit (1) or dark (0) for each digit, in order a to g.
// On a common-cathode display a segment lights up when its pin is HIGH.
const byte DIGIT_0[7] = {1, 1, 1, 1, 1, 1, 0};
const byte DIGIT_1[7] = {0, 1, 1, 0, 0, 0, 0};

// Last switch state that was logged, so the serial monitor only shows changes
int lastState = -1;

// Lights the segments of the given digit pattern
void showDigit(const byte pattern[7]) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEGMENT_PINS[i], pattern[i] ? HIGH : LOW);
  }
}

void setup() {
  pinMode(SWITCH_A, INPUT);
  pinMode(SWITCH_B, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  for (int i = 0; i < 7; i++) {
    pinMode(SEGMENT_PINS[i], OUTPUT);
  }

  Serial.begin(9600);
}

void loop() {
  // Read both inputs
  bool a = digitalRead(SWITCH_A) == HIGH;
  bool b = digitalRead(SWITCH_B) == HIGH;

  // AND gate: access is granted only when A and B are both on
  bool accessGranted = a && b;

  if (accessGranted) {
    // Turn the red LED off first so both LEDs are never on at the same time
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    showDigit(DIGIT_1);
  } else {
    // Same idea in reverse: green off before red on
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    showDigit(DIGIT_0);
  }

  // Log every change of the switches to the serial monitor (9600 baud)
  int state = (a ? 2 : 0) + (b ? 1 : 0);
  if (state != lastState) {
    Serial.print("A=");
    Serial.print(a);
    Serial.print(" B=");
    Serial.print(b);
    Serial.println(accessGranted ? "  -> access granted (1)" : "  -> access denied (0)");
    lastState = state;
  }
}
