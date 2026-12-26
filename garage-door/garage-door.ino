// ESP32: a garage door you open and close from your phone.

#include <ESP32Servo.h>
#include <WebServer.h>
#include <WiFi.h>

#include "page.h"
#include "wifi_settings.h"

const uint8_t SERVO_PIN = 15;
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 180;
const int STEP = 5;
const unsigned long STEP_EVERY_MS = 250;

Servo door;
WebServer server(80);

int angle = CLOSED_ANGLE;
int target = CLOSED_ANGLE;
unsigned long lastStep = 0;

void setup() {
  Serial.begin(115200);
  door.attach(SERVO_PIN);
  door.write(angle);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nOpen this address in your browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html", PAGE); });
  server.on("/status", HTTP_GET, sendStatus);
  server.on("/open", HTTP_POST, [] {
    target = OPEN_ANGLE;
    sendStatus();
  });
  server.on("/close", HTTP_POST, [] {
    target = CLOSED_ANGLE;
    sendStatus();
  });
  server.begin();
}

void loop() {
  server.handleClient();
  moveDoor();
  delay(2);
}

// Moves a little at a time, so you can change your mind while the door is moving.
void moveDoor() {
  if (angle == target || millis() - lastStep < STEP_EVERY_MS) return;
  lastStep = millis();
  angle += angle < target ? STEP : -STEP;
  door.write(angle);
}

void sendStatus() {
  const char *status = "Closed";
  if (angle != target) {
    status = target == OPEN_ANGLE ? "Opening" : "Closing";
  } else if (angle == OPEN_ANGLE) {
    status = "Open";
  }
  server.send(200, "text/plain", status);
}
