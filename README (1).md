# 📡 LoRa Wireless Switch Control

Control an LED wirelessly over LoRa using **two ESP32 boards** and **SX1262 modules**.  
Press a physical switch on the **Master** → LED on the **Slave** toggles. No Wi-Fi. No Bluetooth.

---

## 📁 Folder Structure

```
LoRa-Switch-Control/
├── master/
│   └── master.ino      ← Upload this to the Transmitter ESP32
├── slave/
│   └── slave.ino       ← Upload this to the Receiver ESP32
├── .gitignore
└── README.md
```

---

## 🛒 Hardware Required

| Component | Qty |
|---|---|
| ESP32 Dev Board | 2 |
| SX1262 LoRa Module | 2 |
| Toggle / Tactile Switch | 1 |
| LED | 1 |
| 220Ω Resistor | 1 |
| Jumper Wires + Breadboard | — |

---

## 🔌 Wiring

### Both Boards — ESP32 ↔ SX1262

| ESP32 | SX1262 |
|---|---|
| GPIO 5 | NSS (CS) |
| GPIO 26 | DIO1 |
| GPIO 14 | RST |
| GPIO 25 | BUSY |
| GPIO 23 | MOSI |
| GPIO 19 | MISO |
| GPIO 18 | SCK |
| 3.3V | VCC |
| GND | GND |

### Master Only — Switch

| ESP32 | Switch |
|---|---|
| GPIO 27 | Leg 1 |
| GND | Leg 2 |

> Uses `INPUT_PULLUP` — no external resistor needed.

### Slave Only — LED

| ESP32 | LED |
|---|---|
| GPIO 2 | Anode (+) via 220Ω |
| GND | Cathode (−) |

> GPIO 2 = built-in LED on most ESP32 boards (works without external LED).

---

## 📦 Library Installation

1. Open **Arduino IDE**
2. Go to **Sketch → Include Library → Manage Libraries**
3. Search for **`RadioLib`**
4. Install by **Jan Gromeš**

---

## 🚀 How to Flash

### Master
1. Open `master/master.ino` in Arduino IDE
2. Select your ESP32 board + COM port
3. Click **Upload**
4. Open Serial Monitor @ **115200 baud** → should show `[MASTER] READY`

### Slave
1. Open `slave/slave.ino` in Arduino IDE
2. Select your second ESP32 board + COM port
3. Click **Upload**
4. Open Serial Monitor @ **115200 baud** → should show `[SLAVE] READY`

---

## ⚙️ Configuration

| Setting | Default | Change To |
|---|---|---|
| Frequency | `433.0` MHz | `868.0` (EU) or `915.0` (US/AU) |
| Switch Pin | `27` | Any GPIO on Master |
| LED Pin | `2` | Any GPIO on Slave |

> ⚠️ Master and Slave **must use the same frequency**.

---

## 📡 How It Works

```
Switch Pressed
     │
     ▼
Master ESP32 reads GPIO 27
     │
     ▼
SX1262 transmits "LED_ON" or "LED_OFF"
     │
     │  ~433 MHz LoRa RF
     ▼
SX1262 receives packet
     │
     ▼
Slave ESP32 parses command
     │
     ▼
GPIO 2 → HIGH / LOW → LED ON / OFF
```

---

## 🐛 Troubleshooting

| Problem | Fix |
|---|---|
| `LoRa init failed` | Check SPI wiring (CS, MOSI, MISO, SCK) |
| Slave receives nothing | Confirm both use **same frequency** |
| Garbled Serial output | Set baud rate to **115200** |
| LED always on/off | Check LED polarity and resistor |
| Switch not working | Confirm wired to GPIO 27 and GND |

---

## 📄 License

MIT — free to use, modify, and share.

---

## 🙌 Built With

[RadioLib](https://github.com/jgromes/RadioLib) by Jan Gromeš
