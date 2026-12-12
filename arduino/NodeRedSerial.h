#ifndef NODE_RED_SERIAL_H
#define NODE_RED_SERIAL_H

#include "Remote.h"
#include "Sensors.h"

/** Open the USB serial connection. Call once from setup(). */
void initializeNodeRedSerial();

/** Study timer state reported by Node-RED. */
enum class TimerState {
  NoSession,
  Ongoing,
  Paused,
};

/**
 * Latest timer from Node-RED, sent as one JSON line such as
 * {"status":"running","minutes":25,"seconds":0}. "running" is Ongoing,
 * "paused" is Paused and any other status (idle, finished) is NoSession.
 */
struct TimerStatus {
  TimerState state;
  unsigned int minutes;
  unsigned int seconds;
};

/**
 * Read available serial bytes without waiting for a full line.
 * Return the last timer status (initially no session). Node-RED owns the countdown.
 */
TimerStatus readLatestTimerFromSerial();

/** Format the readings as one JSON line, then send it over USB serial. */
void sendSensorReadingsToNodeRed(const SensorReadings &readings);

/** Send a remote command as one JSON line. None sends nothing. */
void sendRemoteCommandToNodeRed(RemoteCommand command);

#endif
