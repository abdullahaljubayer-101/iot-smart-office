# 🏢 IoT Smart Office

<p>
  <img alt="Arduino" src="https://img.shields.io/badge/Arduino-00878F?style=for-the-badge&logo=arduino&logoColor=white">
  <img alt="ESP32" src="https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white">
  <img alt="C++" src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white">
  <img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-3FB950?style=for-the-badge">
</p>

A small smart office built with Arduino and ESP32. Doors open with a card or a finger, the cooling starts by itself, and the garage door opens from your phone.

### 🔗 [Try the live demo](https://abdullahaljubayer-101.github.io/iot-smart-office/)

The demo office is simulated in your browser, so you can try the cards, the doors and the car without any hardware.

![Floor plan of the simulated office with its controls below](screenshots/demo.png)

## 🧰 The parts

| Part | Board | What it does |
| --- | --- | --- |
| 🔐 **[access-control](access-control)** | Arduino Uno | Each office opens with its own card. A fingerprint opens a third lock. Unknown cards and fingers get three beeps. The cooling runs from 26 °C |
| 🖐️ **[fingerprint-manager](fingerprint-manager)** | ESP32 | Adds, tests and deletes fingerprints |
| 🚪 **[door-relay](door-relay)** | ESP32 | Opens and closes a door lock from the computer |
| 🚗 **[garage-door](garage-door)** | ESP32 | A web page with Open and Close buttons |
| 📷 **[security-camera](security-camera)** | ESP32-CAM | Live video in the browser, with a light for the dark |
| 🏎️ **[car](car)** | Arduino Uno or Leonardo | Drives with commands sent over Bluetooth |
| 🧪 **[experiments](experiments)** | ESP32 | Our small tests with a servo, an LED and Wi-Fi |

## 🚀 Build your own

**Only the demo:** download the code and open `demo/index.html` in your browser.

**With the hardware:**

1. In the [Arduino IDE](https://www.arduino.cc/en/software), add ESP32 board support and install these libraries: `DHT sensor library`, `MFRC522`, `Adafruit Fingerprint Sensor Library`, `ESP32Servo`.
2. If the folder has a `wifi_settings.example.h`, copy it to `wifi_settings.h` and write your Wi-Fi name and password in it.
3. For `access-control`, copy `cards.example.h` to `cards.h`. The Serial Monitor shows the number of every card you hold to the reader, so you can write your own in it.
4. Open the `.ino` file, choose your board and upload.

> [!NOTE]
> Anyone on the same Wi-Fi can open the garage and camera pages. This is a learning project, so don't use it to protect a real building.

<details>
<summary>🔌 Wiring</summary>

**Access control (Arduino Uno)**

| Part | Pins |
| --- | --- |
| RFID reader (MFRC522, 3.3 V) | SDA 10, SCK 13, MOSI 11, MISO 12, RST 9 |
| Fingerprint sensor | TX to 2, RX to 3 |
| Office 1 lock, Office 2 lock | 4, 5 |
| Fingerprint lock | 6 |
| Buzzer | 7 |
| Cooling | 8 |
| DHT11 | A0 |

**Fingerprint manager (ESP32):** sensor TX to 16, RX to 17. **Door relay (ESP32):** 15.

**Garage door**

<img src="garage-door/wiring.png" width="560" alt="Servo connected to pin 15 of the ESP32 and to a battery">

**Car**

<img src="car/wiring.png" width="560" alt="Four motors, a motor driver, an HC-05 Bluetooth module and an Arduino Leonardo">

</details>

## 👥 Team

- **Abdullah Al Jubayer** (team leader)
- **Tansim Zannat Ridita**
- **Manzil Mahim**
- **Fahad Bin Romel**

## 📄 License

[MIT](LICENSE). You are free to use, change and share this code.

---

Made by **Abdullah Al Jubayer** and team · [GitHub](https://github.com/abdullahaljubayer-101) · [Portfolio](https://abdullahaljubayer.com)
