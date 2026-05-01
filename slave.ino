/*
 * LoRa Wireless Switch Control — SLAVE (Receiver)
 * =================================================
 * Board  : ESP32
 * Module : SX1262 LoRa
 * Library: RadioLib (by Jan Gromes)
 *
 * Pin Connections (SX1262 → ESP32):
 *   NSS  → GPIO 5
 *   DIO1 → GPIO 26
 *   RST  → GPIO 14
 *   BUSY → GPIO 25
 *   MOSI → GPIO 23  (default SPI)
 *   MISO → GPIO 19  (default SPI)
 *   SCK  → GPIO 18  (default SPI)
 *   VCC  → 3.3V
 *   GND  → GND
 *
 * LED:
 *   Anode (+) → GPIO 2 (via 220Ω resistor)
 *   Cathode(−) → GND
 *   Note: GPIO 2 is also the built-in LED on most ESP32 boards
 */

#include <RadioLib.h>

// SX1262(CS, DIO1, RESET, BUSY)
SX1262 lora = new Module(5, 26, 14, 25);

#define LED_PIN 2

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Must match the Master frequency exactly
  int state = lora.begin(433.0);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("[SLAVE] LoRa init failed, code: ");
    Serial.println(state);
    while (1);
  }

  Serial.println("[SLAVE] READY");
}

void loop() {
  String data;
  int state = lora.receive(data);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.print("[SLAVE] Received: ");
    Serial.println(data);

    if (data == "LED_ON") {
      digitalWrite(LED_PIN, HIGH);
    } else if (data == "LED_OFF") {
      digitalWrite(LED_PIN, LOW);
    }
  }
}
