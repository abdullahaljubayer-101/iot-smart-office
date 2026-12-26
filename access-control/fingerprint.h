// Reading and saving fingerprints. This file must be the same in
// access-control/ and fingerprint-manager/.
#pragma once

#include <Adafruit_Fingerprint.h>

const unsigned long FINGER_WAIT_MS = 15000;

enum class Finger { NONE, KNOWN, UNKNOWN, UNCLEAR };

// Looks once. After KNOWN, sensor.fingerID says whose finger it is.
Finger checkFinger(Adafruit_Fingerprint &sensor) {
  const uint8_t photo = sensor.getImage();
  if (photo == FINGERPRINT_NOFINGER) return Finger::NONE;
  if (photo != FINGERPRINT_OK || sensor.image2Tz() != FINGERPRINT_OK) return Finger::UNCLEAR;

  const uint8_t search = sensor.fingerSearch();
  if (search == FINGERPRINT_OK) return Finger::KNOWN;
  if (search == FINGERPRINT_NOTFOUND) return Finger::UNKNOWN;
  return Finger::UNCLEAR;
}

bool takePhoto(Adafruit_Fingerprint &sensor, uint8_t slot) {
  const unsigned long start = millis();
  while (sensor.getImage() != FINGERPRINT_OK) {
    if (millis() - start > FINGER_WAIT_MS) return false;
    delay(50);
  }
  return sensor.image2Tz(slot) == FINGERPRINT_OK;
}

// Takes two photos of the same finger and saves them. False means nothing was saved.
bool saveFinger(Adafruit_Fingerprint &sensor, uint8_t id) {
  Serial.println(F("Place the finger"));
  if (!takePhoto(sensor, 1)) return false;

  Serial.println(F("Lift the finger"));
  const unsigned long start = millis();
  while (sensor.getImage() != FINGERPRINT_NOFINGER) {
    if (millis() - start > FINGER_WAIT_MS) return false;
    delay(50);
  }

  Serial.println(F("Place the same finger again"));
  if (!takePhoto(sensor, 2)) return false;

  return sensor.createModel() == FINGERPRINT_OK && sensor.storeModel(id) == FINGERPRINT_OK;
}

// Waits for a number from 1 to 127 in the Serial Monitor. Returns 0 for anything else.
uint8_t askForId() {
  Serial.println(F("Type an ID from 1 to 127:"));
  while (Serial.available()) Serial.read();
  while (!Serial.available()) delay(10);

  const long id = Serial.readStringUntil('\n').toInt();
  if (id >= 1 && id <= 127) return id;
  Serial.println(F("That is not a number from 1 to 127"));
  return 0;
}
