#include "SevSeg.h"

SevSeg sevseg;

const int btnStartStop = A0;
const int btnReset     = A1;
const int btnLap       = A2;

unsigned long startTime = 0;
unsigned long elapsedTime = 0;
unsigned long pausedTime = 0;
bool isRunning = false;

unsigned long laps[5];
int lapCount = 0;
int viewLapIndex = -1;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;

void setup() {
  byte numDigits = 4;
  byte digitPins[] = {10, 11, 12, 13};
  byte segmentPins[] = {2, 3, 4, 5, 6, 7, 8, 9};
  bool resistorsOnSegments = false;
  byte hardwareConfig = N_TRANSISTORS;

  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments);
  sevseg.setBrightness(5);

  pinMode(btnStartStop, INPUT_PULLUP);
  pinMode(btnReset, INPUT_PULLUP);
  pinMode(btnLap, INPUT_PULLUP);
}

void loop() {
  unsigned long currentMillis = millis();

  if (digitalRead(btnStartStop) == LOW && (currentMillis - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = currentMillis;
    viewLapIndex = -1;

    if (!isRunning) {
      startTime = currentMillis - pausedTime;
      isRunning = true;
    } else {
      pausedTime = elapsedTime;
      isRunning = false;
    }
  }

  if (digitalRead(btnReset) == LOW && (currentMillis - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = currentMillis;
    isRunning = false;
    elapsedTime = 0;
    pausedTime = 0;
    lapCount = 0;
    viewLapIndex = -1;
  }

  if (digitalRead(btnLap) == LOW && (currentMillis - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = currentMillis;

    if (isRunning) {
      if (lapCount < 5) {
        laps[lapCount] = elapsedTime;
        lapCount++;
      }
    } else if (lapCount > 0) {
      viewLapIndex++;
      if (viewLapIndex >= lapCount) {
        viewLapIndex = -1;
      }
    }
  }

  if (isRunning) {
    elapsedTime = currentMillis - startTime;
  }

  unsigned long timeToDisplay = (viewLapIndex != -1) ? laps[viewLapIndex] : elapsedTime;

  int displayValue = (timeToDisplay / 10) % 10000;

  sevseg.setNumber(displayValue, 2);

  sevseg.refreshDisplay();
}