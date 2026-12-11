#include "LcdDisplay.h"
#include "NodeRedSerial.h"
#include "Sensors.h"

/** Start the display, USB serial connection and sensors once at power-up. */
void setup() {
  initializeLcdDisplay();
  initializeNodeRedSerial();
  initializeSensors();
}

/** Read the sensors, refresh the LCD and report the measurements to Node-RED. */
void loop() {
  constexpr unsigned long LOOP_PAUSE_MS = 30;

  const SensorReadings readings = readSensorMeasurements();
  const char *timerText = readLatestTimerTextFromSerial();
  updateLcdDisplay(readings, timerText);
  sendSensorReadingsToNodeRed(readings);

  delay(LOOP_PAUSE_MS);
}
