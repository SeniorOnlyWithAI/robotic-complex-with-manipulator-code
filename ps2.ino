#include <Wire.h>
#include "PS2X_lib.h"
#include "Adafruit_MotorShield.h"
#include "Adafruit_MS_PWMServoDriver.h"

#define SPEED 115

Adafruit_MotorShield AFMS = Adafruit_MotorShield();
PS2X ps2x;

// Servo angle limits [Servo1, Servo2, Servo3, Servo4]
long ARM_MIN[] = {0, 0, 0, 70};
long ARM_MAX[] = {180, 180, 180, 155};

// Servos via Motor Shield (I2C)
Adafruit_Servo *Servo1 = AFMS.getServo(1); // Left  joystick X  - Base rotation
Adafruit_Servo *Servo2 = AFMS.getServo(2); // Left  joystick Y  - Shoulder
Adafruit_Servo *Servo3 = AFMS.getServo(3); // Right joystick Y  - Elbow
Adafruit_Servo *Servo4 = AFMS.getServo(4); // L2/R2 buttons     - Gripper

// DC Motors via Motor Shield
Adafruit_DCMotor *motorL = AFMS.getMotor(3); // M3 - left track
Adafruit_DCMotor *motorR = AFMS.getMotor(4); // M4 - right track

void openGripper() {
  Servo4->writeServo(ARM_MIN[3]); // L2 - open
  delay(300);
}

void closeGripper() {
  Servo4->writeServo(ARM_MAX[3]); // R2 - close
  delay(300);
}

void setup() {
  AFMS.begin(50);
  Serial.begin(9600);

  // PS2 init - keep retrying until connected
  int error = 0;
  do {
    error = ps2x.config_gamepad(13, 11, 10, 12, true, true);
    if (error == 0) break;
    delay(100);
  } while (1);

  // Move servos to start position
  Servo1->writeServo(160);
  Servo2->writeServo(120);
  Servo3->writeServo(180);
  Servo4->writeServo(70);
}

void loop() {
  ps2x.read_gamepad(false, 0);

  // --- TRACK CONTROL via D-Pad ---
  if (ps2x.Button(PSB_PAD_UP)) {
    motorL->setSpeed(SPEED); motorR->setSpeed(SPEED);
    motorL->run(FORWARD);    motorR->run(FORWARD);
  } else if (ps2x.Button(PSB_PAD_DOWN)) {
    motorL->setSpeed(SPEED); motorR->setSpeed(SPEED);
    motorL->run(BACKWARD);   motorR->run(BACKWARD);
  } else if (ps2x.Button(PSB_PAD_LEFT)) {
    motorL->setSpeed(SPEED); motorR->setSpeed(SPEED);
    motorL->run(BACKWARD);   motorR->run(FORWARD);
  } else if (ps2x.Button(PSB_PAD_RIGHT)) {
    motorL->setSpeed(SPEED); motorR->setSpeed(SPEED);
    motorL->run(FORWARD);    motorR->run(BACKWARD);
  } else {
    motorL->setSpeed(0); motorL->run(RELEASE);
    motorR->setSpeed(0); motorR->run(RELEASE);
  }

  // --- GRIPPER CONTROL ---
  // L2 - open gripper
  if (ps2x.Button(PSB_L2)) { openGripper(); }
  // R2 - close gripper
  if (ps2x.Button(PSB_R2)) { closeGripper(); }

  // --- ARM CONTROL ---

  // Left joystick X -> Servo1 (Base rotation)
  if (ps2x.Analog(PSS_LX) > 200) {
    if (Servo1->readDegrees() > ARM_MIN[0])
      Servo1->writeServo(Servo1->readDegrees() - 1);
  } else if (ps2x.Analog(PSS_LX) < 55) {
    if (Servo1->readDegrees() < ARM_MAX[0])
      Servo1->writeServo(Servo1->readDegrees() + 1);
  }

  // Left joystick Y -> Servo2 (Shoulder)
  if (ps2x.Analog(PSS_LY) > 200) {
    if (Servo2->readDegrees() > ARM_MIN[1])
      Servo2->writeServo(Servo2->readDegrees() - 1);
  } else if (ps2x.Analog(PSS_LY) < 55) {
    if (Servo2->readDegrees() < ARM_MAX[1])
      Servo2->writeServo(Servo2->readDegrees() + 1);
  }

  // Right joystick Y -> Servo3 (Elbow)
  if (ps2x.Analog(PSS_RY) > 200) {
    if (Servo3->readDegrees() > ARM_MIN[2])
      Servo3->writeServo(Servo3->readDegrees() - 1);
  } else if (ps2x.Analog(PSS_RY) < 55) {
    if (Servo3->readDegrees() < ARM_MAX[2])
      Servo3->writeServo(Servo3->readDegrees() + 1);
  }

  // Debug - print servo angles
  Serial.print("S1:"); Serial.print(Servo1->readDegrees());
  Serial.print(" S2:"); Serial.print(Servo2->readDegrees());
  Serial.print(" S3:"); Serial.print(Servo3->readDegrees());
  Serial.print(" S4:"); Serial.println(Servo4->readDegrees());

  delay(10);
}
