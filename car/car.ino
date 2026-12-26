// Arduino Uno or Leonardo: a car you drive over Bluetooth with an HC-05.
// F = forward, B = back, L = left, R = right, T = stop

const uint8_t LEFT_FORWARD_PIN = 8;
const uint8_t LEFT_BACK_PIN = 9;
const uint8_t RIGHT_FORWARD_PIN = 10;
const uint8_t RIGHT_BACK_PIN = 11;

// Pins 0 and 1 have a different name on the Leonardo.
#ifdef __AVR_ATmega32U4__
#define bluetooth Serial1
#else
#define bluetooth Serial
#endif

void setup() {
  pinMode(LEFT_FORWARD_PIN, OUTPUT);
  pinMode(LEFT_BACK_PIN, OUTPUT);
  pinMode(RIGHT_FORWARD_PIN, OUTPUT);
  pinMode(RIGHT_BACK_PIN, OUTPUT);
  bluetooth.begin(9600);
}

void loop() {
  if (!bluetooth.available()) return;

  // To turn, only the wheels on the other side move.
  switch (bluetooth.read()) {
    case 'F': drive(1, 1); break;
    case 'B': drive(-1, -1); break;
    case 'L': drive(0, 1); break;
    case 'R': drive(1, 0); break;
    case 'T': drive(0, 0); break;
  }
}

// 1 is forward, -1 is back and 0 is stop.
void drive(int left, int right) {
  digitalWrite(LEFT_FORWARD_PIN, left > 0 ? HIGH : LOW);
  digitalWrite(LEFT_BACK_PIN, left < 0 ? HIGH : LOW);
  digitalWrite(RIGHT_FORWARD_PIN, right > 0 ? HIGH : LOW);
  digitalWrite(RIGHT_BACK_PIN, right < 0 ? HIGH : LOW);
}
