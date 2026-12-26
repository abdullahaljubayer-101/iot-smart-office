// ESP32: turns an LED on and off and moves a servo from a web page.

#include <ESP32Servo.h>
#include <WebServer.h>
#include <WiFi.h>

#include "page.h"
#include "wifi_settings.h"

const uint8_t SERVO_PIN = 12;
const uint8_t LED_PIN = 13;
const int STEP = 10;

Servo servo;
WebServer server(80);
int angle = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  servo.attach(SERVO_PIN);
  servo.write(angle);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nOpen this address in your browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html", PAGE); });
  server.on("/led/on", HTTP_POST, [] { setLed(HIGH); });
  server.on("/led/off", HTTP_POST, [] { setLed(LOW); });
  server.on("/servo/left", HTTP_POST, [] { turnServo(STEP); });
  server.on("/servo/right", HTTP_POST, [] { turnServo(-STEP); });
  server.begin();
}

void loop() {
  server.handleClient();
  delay(2);
}

void setLed(uint8_t value) {
  digitalWrite(LED_PIN, value);
  backToPage();
}

void turnServo(int change) {
  angle = constrain(angle + change, 0, 180);
  servo.write(angle);
  backToPage();
}

void backToPage() {
  server.sendHeader("Location", "/");
  server.send(303);
}
