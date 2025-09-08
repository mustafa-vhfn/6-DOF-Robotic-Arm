#include <Arduino.h>
#include <Servo.h>

Servo j1;
Servo j2;
Servo j3;
Servo j4;
Servo j5;
Servo j6;

int red_led = 8;
int green_led = 9;
int tss = 10;

const int joyX_left = A1;
const int joyY_left = A0;
const int SW_left = 11;

const int joyX_right = A2;
const int joyY_right = A3;
const int SW_right = 12;

bool control_j5_j6 = true;
bool lastButtonState = HIGH;

const int center = 512;
const int deadZone = 30;

int lastAngleJ1 = 90;
int lastAngleJ2 = 90;
int lastAngleJ3 = 90;
int lastAngleJ4 = 90;
int lastAngleJ5 = 90;
int lastAngleJ6 = 90;

unsigned long lastPrint = 0;
const unsigned long printInterval = 200;

void controlMG90S(Servo &servo, int joyPin, int &lastAngle) {
  int val = analogRead(joyPin);
  if (abs(val - center) < deadZone) {
    servo.write(lastAngle);
  } else {
    int angle = map(val, 0, 1023, 0, 180);
    servo.write(angle);
    lastAngle = angle;
  }
}

void setMG90S(Servo &servo, int angle, int &lastAngle) {
  if (abs(angle - lastAngle) < 5) {
    servo.write(lastAngle);
  } else {
    angle = constrain(angle, 0, 180);
    servo.write(angle);
    lastAngle = angle;
  }
}

void setup() {
  Serial.begin(9600);
  j1.attach(2);
  j2.attach(3);
  j3.attach(4);
  j4.attach(5);
  j5.attach(6);
  j6.attach(7);

  j1.write(lastAngleJ1);
  j2.write(lastAngleJ2);
  j3.write(lastAngleJ3);
  j4.write(lastAngleJ4);
  j5.write(lastAngleJ5);
  j6.write(lastAngleJ6);

  pinMode(red_led, OUTPUT);
  pinMode(green_led, OUTPUT);
  pinMode(tss, INPUT);
  digitalWrite(tss, LOW);
  pinMode(SW_right, INPUT_PULLUP);
}

void loop() {
  int sig = digitalRead(tss);

  if (sig == 0) {
    digitalWrite(red_led, HIGH);
    digitalWrite(green_led, LOW);

    int valX_left = analogRead(joyX_left);
    int valY_left = analogRead(joyY_left);
    int valX_right = analogRead(joyX_right);

    int angleX_left = map(valX_left, 0, 1023, 0, 180);
    int angleY_left = map(valY_left, 0, 1023, 0, 180);
    int angleX_right = map(valX_right, 0, 1023, 0, 180);

    bool buttonState = digitalRead(SW_right);
    if (buttonState == LOW && lastButtonState == HIGH) {
      control_j5_j6 = !control_j5_j6;
      delay(300);
    }
    lastButtonState = buttonState;

    j1.write(angleX_left); lastAngleJ1 = angleX_left;
    j2.write(angleY_left); lastAngleJ2 = angleY_left;

    if (control_j5_j6) {
      controlMG90S(j5, joyX_right, lastAngleJ5);
      controlMG90S(j6, joyY_right, lastAngleJ6);
    } else {
      j3.write(angleX_right); lastAngleJ3 = angleX_right;
      controlMG90S(j4, joyY_right, lastAngleJ4);
    }

    if (millis() - lastPrint >= printInterval) {
      Serial.print("Joystick mode - J1:"); Serial.print(lastAngleJ1);
      Serial.print(" | J2:"); Serial.print(lastAngleJ2);
      Serial.print(" | J3:"); Serial.print(lastAngleJ3);
      Serial.print(" | J4:"); Serial.print(lastAngleJ4);
      Serial.print(" | J5:"); Serial.print(lastAngleJ5);
      Serial.print(" | J6:"); Serial.println(lastAngleJ6);
      lastPrint = millis();
    }

  } else {
    digitalWrite(red_led, LOW);
    digitalWrite(green_led, HIGH);

    if (Serial.available()) {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();

      if (cmd.startsWith("J")) {
        int separatorIndex = cmd.indexOf(':');
        if (separatorIndex > 1) {
          String jointStr = cmd.substring(1, separatorIndex);
          int joint = jointStr.toInt();
          String angleStr = cmd.substring(separatorIndex + 1);
          int angle = angleStr.toInt();
          angle = constrain(angle, 0, 180);

          if (joint >= 1 && joint <= 6) {
            switch (joint) {
              case 1: j1.write(angle); lastAngleJ1 = angle; break;
              case 2: j2.write(angle); lastAngleJ2 = angle; break;
              case 3: j3.write(angle); lastAngleJ3 = angle; break;
              case 4: setMG90S(j4, angle, lastAngleJ4); break;
              case 5: setMG90S(j5, angle, lastAngleJ5); break;
              case 6: setMG90S(j6, angle, lastAngleJ6); break;
            }
            Serial.print("Web server mode - J"); Serial.print(joint);
            Serial.print(" set to "); Serial.println(angle);
          } else {
            Serial.println("❌ Error: Invalid joint (must be between 1 and 6)");
          }
        } else {
          Serial.println("❌ Error: Invalid command format");
        }
      } else if (cmd.length() > 0) {
        Serial.println("❌ Error: Command must start with 'J'");
      }
    }
  }
  delay(10);
}
