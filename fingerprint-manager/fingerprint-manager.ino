// ESP32: add, test and delete fingerprints from the Serial Monitor.
// The sensor is connected to Serial2 (RX is pin 16, TX is pin 17).

#include "fingerprint.h"

Adafruit_Fingerprint fingerprint(&Serial2);

void setup() {
  Serial.begin(9600);
  fingerprint.begin(57600);

  while (!fingerprint.verifyPassword()) {
    Serial.println("Fingerprint sensor not found, trying again");
    delay(2000);
  }
  showMenu();
}

void loop() {
  if (!Serial.available()) {
    delay(10);
    return;
  }

  switch (toupper(Serial.read())) {
    case 'A': addFinger(); break;
    case 'T': testFinger(); break;
    case 'D': deleteFinger(); break;
    case 'X': deleteEveryFinger(); break;
    default: return;
  }
  showMenu();
}

void showMenu() {
  fingerprint.getTemplateCount();
  Serial.printf("\n%u fingers saved\n", fingerprint.templateCount);
  Serial.println("A = add, T = test, D = delete one, X = delete all");
}

void addFinger() {
  const uint8_t id = askForId();
  if (id == 0) return;
  Serial.println(saveFinger(fingerprint, id) ? "Saved" : "Not saved, please try again");
}

void testFinger() {
  Serial.println("Place the finger");
  const unsigned long start = millis();
  Finger result = Finger::NONE;
  while (result == Finger::NONE && millis() - start < FINGER_WAIT_MS) {
    result = checkFinger(fingerprint);
    delay(50);
  }

  switch (result) {
    case Finger::KNOWN:
      Serial.printf("This is ID %u, sure for %u points\n", fingerprint.fingerID, fingerprint.confidence);
      break;
    case Finger::UNKNOWN: Serial.println("This finger is not saved"); break;
    case Finger::UNCLEAR: Serial.println("The photo was not clear"); break;
    case Finger::NONE: Serial.println("No finger"); break;
  }
}

void deleteFinger() {
  const uint8_t id = askForId();
  if (id == 0) return;
  Serial.println(fingerprint.deleteModel(id) == FINGERPRINT_OK ? "Deleted" : "Not deleted, please try again");
}

void deleteEveryFinger() {
  Serial.println("Delete every finger? Type YES:");
  while (Serial.available()) Serial.read();
  while (!Serial.available()) delay(10);

  String answer = Serial.readStringUntil('\n');
  answer.trim();
  if (answer != "YES") {
    Serial.println("Nothing was deleted");
    return;
  }
  Serial.println(fingerprint.emptyDatabase() == FINGERPRINT_OK ? "Every finger is deleted" : "Not deleted, please try again");
}
