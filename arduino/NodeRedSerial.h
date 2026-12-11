#ifndef NODE_RED_SERIAL_H
#define NODE_RED_SERIAL_H

#include "Sensors.h"

/** Open the USB serial connection. Call once from setup(). */
void initializeNodeRedSerial();

/**
 * Read available serial bytes without waiting for a full line.
 * Return the last timer text (initially "--:--"). The text stays valid but
 * may change on the next call. Node-RED owns the countdown.
 */
const char *readLatestTimerTextFromSerial();

/** Format the readings as one JSON line, then send it over USB serial. */
void sendSensorReadingsToNodeRed(const SensorReadings &readings);

#endif
