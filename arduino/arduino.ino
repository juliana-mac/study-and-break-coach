#include "LcdDisplay.h"
#include "NodeRedSerial.h"
#include "Remote.h"
#include "Sensors.h"

/** Start the display, USB serial connection, sensors and IR remote once at power-up. */
void setup() {
  initializeLcdDisplay();
  initializeNodeRedSerial();
  initializeSensors();
  initializeRemote();
}

/**
 * Read the timer from Node-RED, forward remote commands, read the sensors,
 * refresh the LCD and report the measurements to Node-RED.
 */
void loop() {
  constexpr unsigned long LOOP_PAUSE_MS = 30;

  const TimerStatus timer = readLatestTimerFromSerial();
  sendRemoteCommandToNodeRed(readRemoteCommand(timer.state == TimerState::Paused));

  const SensorReadings readings = readSensorMeasurements();
  updateLcdDisplay(readings, timer);
  sendSensorReadingsToNodeRed(readings);

  delay(LOOP_PAUSE_MS);
}
