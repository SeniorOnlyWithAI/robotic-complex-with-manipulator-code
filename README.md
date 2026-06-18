# Robotic Complex with Manipulator

Arduino-based tracked robotic vehicle with a 4-DOF manipulator arm controlled by a PS2 wireless controller.

## Features

* Tracked movement (forward, backward, left, right)
* 4-servo manipulator arm
* Gripper open/close control
* Real-time arm movement using analog joysticks
* Control via PS2 gamepad
* Built with Adafruit Motor Shield

## Hardware

* Arduino
* Adafruit Motor Shield
* PS2 wireless controller receiver
* 2 DC motors (tracks)
* 4 servo motors
* Power supply

## Controls

### Movement

* D-Pad Up — Forward
* D-Pad Down — Backward
* D-Pad Left — Turn left
* D-Pad Right — Turn right

### Manipulator

#### Left Joystick

* X axis — Base rotation
* Y axis — Shoulder movement

#### Right Joystick

* Y axis — Elbow movement

#### Buttons

* L2 — Open gripper
* R2 — Close gripper

## Libraries

* PS2X_lib
* Adafruit Motor Shield Library
* Adafruit PWM Servo Driver Library
* Wire

## Serial Monitor

The current angles of all four servos are displayed for debugging.

## Author

SeniorOnlyWithAI
