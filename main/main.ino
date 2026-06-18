#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"



// D0->TX
// D1->RX


/*
WIRING

DFPlayer Mini:
----------------
VCC  -> Arduino 5V
GND  -> Arduino GND
TX   -> Arduino D0
RX   -> Arduino D1 through 1k resistor

Speaker:
----------------
SPK1 -> Speaker +
SPK2 -> Speaker -

Buttons:
----------------
One side of each button -> Arduino pin
Other side of ALL buttons -> GND

D2 -> Button 1 -> plays 0001.mp3
D3 -> Button 2 -> plays 0002.mp3
D4 -> Button 3 -> plays 0003.mp3
D5 -> Button 4 -> plays 0004.mp3

MicroSD:
----------------
/MP3/0001.mp3
/MP3/0002.mp3
/MP3/0003.mp3
/MP3/0004.mp3
*/

SoftwareSerial mySerial(10, 11);
DFRobotDFPlayerMini player;

const int buttonPins[] = {2, 3, 4, 5};
const int trackNumbers[] = {1, 2, 3, 4};

const int buttonCount = 4;

bool lastStates[buttonCount];

void setup() {
  mySerial.begin(9600);

  if (!player.begin(mySerial)) {
    while(true);
  }

  player.volume(25);

  for (int i = 0; i < buttonCount; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastStates[i] = HIGH;
  }
}

void loop() {
  for (int i = 0; i < buttonCount; i++) {

    bool currentState = digitalRead(buttonPins[i]);

    if (lastStates[i] == HIGH && currentState == LOW) {
      player.playMp3Folder(trackNumbers[i]);
      delay(200);
    }

    lastStates[i] = currentState;
  }
}