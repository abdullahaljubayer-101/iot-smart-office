// Arduino Uno: opens two offices with RFID cards, opens a third lock with a
// fingerprint, and turns the cooling on when it gets warm.

#include <DHT.h>
#include <MFRC522.h>
#include <SPI.h>
#include <SoftwareSerial.h>

#include "cards.h"
#include "fingerprint.h"

const uint8_t FINGER_RX_PIN = 2;
const uint8_t FINGER_TX_PIN = 3;
const uint8_t OFFICE_1_PIN = 4;
const uint8_t OFFICE_2_PIN = 5;
const uint8_t FINGER_LOCK_PIN = 6;
const uint8_t BUZZER_PIN = 7;
const uint8_t COOLING_PIN = 8;
const uint8_t CARD_RESET_PIN = 9;
const uint8_t CARD_SELECT_PIN = 10;
const uint8_t DHT_PIN = A0;

const float WARM = 26.0;
const unsigned long CARD_OPEN_MS = 3000;
const unsigned long FINGER_OPEN_MS = 2000;
const unsigned long CHECK_TEMPERATURE_MS = 2000;

// A lock that closes by itself, so nothing else has to wait for it.
struct Lock {
  uint8_t pin;
  unsigned long openFor;
  bool isOpen;
  unsigned long openedAt;
};

Lock office1 = { OFFICE_1_PIN, CARD_OPEN_MS, false, 0 };
Lock office2 = { OFFICE_2_PIN, CARD_OPEN_MS, false, 0 };
Lock fingerLock = { FINGER_LOCK_PIN, FINGER_OPEN_MS, false, 0 };

SoftwareSerial fingerSerial(FINGER_RX_PIN, FINGER_TX_PIN);
Adafruit_Fingerprint fingerprint(&fingerSerial);
MFRC522 cardReader(CARD_SELECT_PIN, CARD_RESET_PIN);
DHT dht(DHT_PIN, DHT11);

bool fingerprintFound = false;
unsigned long lastTemperatureCheck = 0;

void setup() {
  pinMode(OFFICE_1_PIN, OUTPUT);
  pinMode(OFFICE_2_PIN, OUTPUT);
  pinMode(FINGER_LOCK_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(COOLING_PIN, OUTPUT);

  Serial.begin(9600);
  SPI.begin();
  cardReader.PCD_Init();
  dht.begin();

  fingerprint.begin(57600);
  fingerprintFound = fingerprint.verifyPassword();
  Serial.println(fingerprintFound ? F("Fingerprint sensor: OK") : F("Fingerprint sensor: not found"));
  Serial.println(F("Ready. Type R to register a finger."));
}

void loop() {
  checkCard();
  if (fingerprintFound) checkFingerprint();
  checkTemperature();

  closeWhenDone(office1);
  closeWhenDone(office2);
  closeWhenDone(fingerLock);

  if (Serial.available() && toupper(Serial.read()) == 'R') registerFinger();
}

void checkCard() {
  if (!cardReader.PICC_IsNewCardPresent() || !cardReader.PICC_ReadCardSerial()) return;

  Serial.print(F("Card:"));
  for (byte i = 0; i < cardReader.uid.size; i++) {
    Serial.print(cardReader.uid.uidByte[i] < 0x10 ? F(" 0x0") : F(" 0x"));
    Serial.print(cardReader.uid.uidByte[i], HEX);
  }
  Serial.println();

  if (isCard(OFFICE_1_CARD)) {
    welcome(office1, F("Office 1 is open"));
  } else if (isCard(OFFICE_2_CARD)) {
    welcome(office2, F("Office 2 is open"));
  } else {
    refuse();
  }
  cardReader.PICC_HaltA();
}

bool isCard(const byte *card) {
  return cardReader.uid.size == 4 && memcmp(cardReader.uid.uidByte, card, 4) == 0;
}

void checkFingerprint() {
  switch (checkFinger(fingerprint)) {
    case Finger::KNOWN:
      Serial.print(F("Finger ID "));
      Serial.println(fingerprint.fingerID);
      welcome(fingerLock, F("The fingerprint lock is open"));
      break;
    case Finger::UNKNOWN:
      refuse();
      break;
    default:
      break;
  }
}

void checkTemperature() {
  if (millis() - lastTemperatureCheck < CHECK_TEMPERATURE_MS) return;
  lastTemperatureCheck = millis();

  // A failed reading is "not a number", which is never warm, so the cooling stops.
  const float temperature = dht.readTemperature();
  digitalWrite(COOLING_PIN, temperature >= WARM ? HIGH : LOW);
}

void registerFinger() {
  if (!fingerprintFound) {
    Serial.println(F("There is no fingerprint sensor"));
    return;
  }
  closeNow(office1);
  closeNow(office2);
  closeNow(fingerLock);

  const uint8_t id = askForId();
  if (id == 0) return;
  Serial.println(saveFinger(fingerprint, id) ? F("Saved") : F("Not saved. Type R to try again."));
}

void welcome(Lock &lock, const __FlashStringHelper *message) {
  Serial.println(message);
  digitalWrite(lock.pin, HIGH);
  lock.isOpen = true;
  lock.openedAt = millis();
  beep(1);
}

void refuse() {
  Serial.println(F("Access denied"));
  beep(3);
}

void closeWhenDone(Lock &lock) {
  if (lock.isOpen && millis() - lock.openedAt >= lock.openFor) closeNow(lock);
}

void closeNow(Lock &lock) {
  digitalWrite(lock.pin, LOW);
  lock.isOpen = false;
}

void beep(uint8_t times) {
  for (uint8_t i = 0; i < times; i++) {
    if (i > 0) delay(200);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
  }
}
