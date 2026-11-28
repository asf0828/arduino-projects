# Bluetooth Pins

Receives characters from a Bluetooth module (HC-05 or HC-06) and switches three digital outputs on the Arduino.

| Data received | Pin | Action |
| --- | --- | --- |
| `1` | 2 | Toggle |
| `2` | 4 | Toggle |
| `3` | 7 | Toggle |
| `4` | 2, 4 and 7 | All off |

## Wiring

| Bluetooth module | Arduino |
| --- | --- |
| TX | Pin 10 |
| RX | Pin 11 |
| VCC | 5 V |
| GND | GND |

Communication uses `SoftwareSerial` at 38400 baud. If your module is configured for a different speed, change `BT_BAUD_RATE` in the sketch.
