# Arduino Projects

A collection of Arduino Uno sketches. Each project lives in its own folder with its sketch (`.ino`) and a README that explains what it does and how to wire it. Each folder has the same name as its sketch, which the Arduino IDE requires to open it.

| Project | Description |
| --- | --- |
| [access-control](access-control/) | Access control system with two switches, two LEDs and a 7-segment display, driven by AND logic. |
| [bluetooth-pins](bluetooth-pins/) | Toggles three digital outputs with commands received from a Bluetooth module. |

## Running a project

In the Arduino IDE, open the `.ino` file inside the project folder, select the Arduino Uno board and upload it. In Tinkercad Circuits, open the Arduino code editor in Text mode and paste the contents of the `.ino` file.

## Adding a project

Create a folder named after the project in lowercase with hyphens, put a sketch with the same name inside it (`my-project/my-project.ino`) together with a `README.md`, and add a row to the table above.
