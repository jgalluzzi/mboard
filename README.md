# ESP32 Button Soundboard

A minimal one-button soundboard. Press the button, it plays a random track from a DFPlayer Mini through a speaker. Built on an Arduino Nano ESP32 on a breadboard.

## Hardware

- Arduino Nano ESP32 (ESP32-S3)
- DFPlayer Mini MP3 module
- microSD card (FAT32)
- Speaker (3 W, 4–8 Ω works well with the DFPlayer's onboard amp)
- 1 momentary push button
- 1× 1 kΩ resistor
- Breadboard + jumper wires

## Wiring

DFPlayer Mini:

| DFPlayer pin | Connects to | Notes |
|---|---|---|
| VCC | 5V (VBUS) | Powers the onboard amplifier |
| GND | GND | |
| TX | D10 | ESP32 RX (DFPlayer → ESP32) |
| RX | D9 | ESP32 TX, **through a 1 kΩ resistor** |
| SPK1 | Speaker + | |
| SPK2 | Speaker − | |

Button:

| Button | Connects to | Notes |
|---|---|---|
| One leg | D2 | Internal pull-up enabled |
| Other leg | GND | Pressed = LOW |

> **3.3 V logic:** ESP32 GPIO are not 5 V-tolerant. The DFPlayer's UART runs at 3.3 V levels even when VCC is 5 V, so a direct connection is fine. The 1 kΩ resistor on the ESP32 → DFPlayer line is good practice for noise suppression.

## SD card

Format the card as **FAT32**, then create a folder named `mp3` in the root and add your audio files named `0001.mp3` through `000N.mp3`:

```
SD root/
└── mp3/
    ├── 0001.mp3
    ├── 0002.mp3
    └── ...
```

The leading zeros and the `/mp3` folder name are required by `playMp3Folder()`.

## Software setup

1. **Install the board package.** In Arduino IDE: Tools → Board → Boards Manager, search for **"Arduino ESP32 Boards"** and install it.
2. **Install the library.** Tools → Manage Libraries, search for **"DFRobotDFPlayerMini"** and install it.
3. **Select the board.** Tools → Board → **Arduino Nano ESP32**, then pick the correct port.
4. **Upload.** Open `main.ino` and click Upload. If the upload won't start, double-tap the reset button to force the bootloader.
5. **Monitor.** Open the Serial Monitor at **115200 baud** to see init and playback logs.

## Configuration

Edit the constants at the top of `main.ino`:

| Constant | Default | Purpose |
|---|---|---|
| `BUTTON_PIN` | `D2` | Button input pin |
| `DF_RX_PIN` | `D10` | ESP32 RX (from DFPlayer TX) |
| `DF_TX_PIN` | `D9` | ESP32 TX (to DFPlayer RX) |
| `VOLUME` | `25` | DFPlayer volume, range 0–30 |
| `TRACK_COUNT` | `15` | Number of files in `/mp3` — set to your actual count |
| `DEBOUNCE_MS` | `250` | Button debounce window |

## How it works

On each loop the sketch reads the button and detects a HIGH→LOW transition (a fresh press), debounced with `millis()`. On a valid press it picks a random track in `1..TRACK_COUNT` and plays it. The RNG is seeded from the ESP32's hardware random source (`esp_random()`), so the sequence differs on every boot. Communication with the DFPlayer uses hardware UART1 rather than `SoftwareSerial`, which is unnecessary on the ESP32.

## Troubleshooting

- **`DFPlayer init FAILED`** — Check TX/RX aren't swapped (DFPlayer TX → D10, RX → D9), confirm the SD card is FAT32 with a `/mp3` folder, and verify VCC/GND power.
- **No sound but init OK** — Check speaker wiring to SPK1/SPK2, raise `VOLUME`, and confirm files are named `000N.mp3` inside `/mp3`.
- **Same track repeats / nothing on certain numbers** — Make sure `TRACK_COUNT` matches the number of files present.
- **Button does nothing** — Confirm one leg is on D2 and the other on GND; the internal pull-up means a press reads LOW.
