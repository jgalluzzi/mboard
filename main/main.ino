/*
  Single-button random soundboard
  Board: Arduino Nano ESP32 (ESP32-S3)
  Audio: DFPlayer Mini

  WIRING
  DFPlayer Mini:
    VCC  -> 5V (VBUS)              ; powers the onboard amplifier
    GND  -> GND
    TX   -> D10                    ; ESP32 RX  (DFPlayer -> ESP32)
    RX   -> D9 via 1k resistor     ; ESP32 TX  (ESP32 -> DFPlayer)
    SPK1 -> speaker +
    SPK2 -> speaker -

  Button:
    D2 -> button -> GND            ; internal pull-up, so pressed = LOW

  SD card:
    Tracks live in a folder named  /mp3  as  0001.mp3 ... 0015.mp3
*/

#include <DFRobotDFPlayerMini.h>

// ---- Config ----------------------------------------------------------------
const int BUTTON_PIN  = D2;
const int DF_RX_PIN   = D10;   // ESP32 receives on this pin
const int DF_TX_PIN   = D9;    // ESP32 transmits on this pin
const int VOLUME      = 25;    // DFPlayer range is 0-30
const int TRACK_COUNT = 15;    // how many 000N.mp3 files are in /mp3
const unsigned long DEBOUNCE_MS = 250;

// ESP32 has real hardware UARTs - use one instead of SoftwareSerial.
HardwareSerial dfSerial(1);    // UART1
DFRobotDFPlayerMini player;

bool lastButton = HIGH;        // INPUT_PULLUP idles HIGH
unsigned long lastPressMs = 0;

void halt(const char* msg) {
  Serial.println(msg);
  while (true) { delay(1000); }  // delay() yields so the watchdog stays happy
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Starting soundboard...");

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dfSerial.begin(9600, SERIAL_8N1, DF_RX_PIN, DF_TX_PIN);

  Serial.println("Initializing DFPlayer...");
  if (!player.begin(dfSerial)) {
    halt("DFPlayer init FAILED - check wiring, SD card, power, TX/RX.");
  }
  Serial.println("DFPlayer init OK");

  player.volume(VOLUME);
  Serial.print("Volume set to ");
  Serial.println(VOLUME);

  randomSeed(esp_random());    // hardware RNG seed -> different order each boot
}

void loop() {
  bool current = digitalRead(BUTTON_PIN);

  // Fresh press (HIGH -> LOW) with debounce.
  if (lastButton == HIGH && current == LOW &&
      millis() - lastPressMs > DEBOUNCE_MS) {
    lastPressMs = millis();

    int track = random(1, TRACK_COUNT + 1);  // 1 .. TRACK_COUNT inclusive
    Serial.print("Button pressed -> playing track ");
    Serial.println(track);

    player.stop();
    delay(50);
    player.playMp3Folder(track);
  }

  lastButton = current;
}
