// ESP32: opens and closes a door lock from the Serial Monitor.
// O = open, C = close

const uint8_t RELAY_PIN = 15;

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
}

void loop() {
  if (!Serial.available()) return;

  switch (toupper(Serial.read())) {
    case 'O':
      digitalWrite(RELAY_PIN, HIGH);
      Serial.println("Open");
      break;
    case 'C':
      digitalWrite(RELAY_PIN, LOW);
      Serial.println("Closed");
      break;
  }
}
