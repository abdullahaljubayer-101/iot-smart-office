// ESP32: type an angle from 0 to 180 in the Serial Monitor and the servo turns to it.

#include <ESP32Servo.h>

const uint8_t SERVO_PIN = 15;

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
}

void loop() {
  if (!Serial.available()) return;

  String text = Serial.readStringUntil('\n');
  text.trim();
  if (text.isEmpty() || !isDigit(text[0])) return;

  const int angle = constrain(text.toInt(), 0, 180);
  servo.write(angle);
  Serial.println(angle);
}
