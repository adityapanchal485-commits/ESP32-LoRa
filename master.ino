/*
 * LoRa Wireless Switch Control — MASTER (Transmitter)
 * =====================================================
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
 * Switch:
 *   Leg 1 → GPIO 27
 *   Leg 2 → GND   (INPUT_PULLUP used — no resistor needed)
 */

#include <RadioLib.h>

// SX1262(CS, DIO1, RESET, BUSY)
SX1262 lora = new Module(5, 26, 14, 25);

#define SWITCH_PIN 27

bool lastState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(SWITCH_PIN, INPUT_PULLUP);

  // Change to 868.0 (Europe) or 915.0 (US/Australia) based on your region
  int state = lora.begin(433.0);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("[MASTER] LoRa init failed, code: ");
    Serial.println(state);
    while (1);
  }

  Serial.println("[MASTER] READY");
}

void loop() {
  bool currentState = digitalRead(SWITCH_PIN);

  if (currentState != lastState) {
    if (currentState == LOW) {
      lora.transmit("LED_ON");
      Serial.println("[MASTER] Sent: LED_ON");
    } else {
      lora.transmit("LED_OFF");
      Serial.println("[MASTER] Sent: LED_OFF");
    }
    lastState = currentState;
    delay(200); // debounce
  }
}
