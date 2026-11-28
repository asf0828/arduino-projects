# Access Control

Access control system with two switches (A and B). Access is granted only when both switches are on: the green LED lights up and the display shows 1. In every other case the red LED lights up and the display shows 0. The two LEDs are never on at the same time, and the system reacts as soon as a switch changes.

## Logic design

The output is an AND gate of the two inputs: S = A · B.

| A | B | S | Green LED | Red LED | Display |
| --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | Off | On | 0 |
| 0 | 1 | 0 | Off | On | 0 |
| 1 | 0 | 0 | Off | On | 0 |
| 1 | 1 | 1 | On | Off | 1 |

## Wiring

| Component | Arduino pin |
| --- | --- |
| Switch A (middle terminal) | 2 |
| Switch B (middle terminal) | 3 |
| Segments a, b, c, d, e, f, g | 4, 5, 6, 7, 8, 9, 10 |
| Green LED (anode) | 11 |
| Red LED (anode) | 12 |
| Display common pin (cathode) | GND |

Every segment and every LED has a 330 Ω series resistor. The outer terminals of each switch go to 5 V and GND, so the input reads HIGH when the switch is on and LOW when it is off.

The sketch also prints every switch change to the serial monitor (9600 baud), which is handy as evidence that all four combinations were tested.
