#include "NodeRedSerial.h"

#include <Arduino.h>
#include <ArduinoJson.h>

namespace {
/**
 * Update the timer from a JSON line such as {"status":"paused","minutes":25,"seconds":0}.
 * Lines that are not valid timer JSON leave the timer unchanged.
 */
void parseTimerLine(const char *line, TimerStatus &timer) {
  JsonDocument document;
  if (deserializeJson(document, line) != DeserializationError::Ok) {
    return;
  }

  if (!document.is<JsonObject>()) {
    return;
  }

  const char *status = document["status"];
  const bool knownStatus = status != nullptr &&
    (strcmp(status, "running") == 0 || strcmp(status, "paused") == 0 ||
     strcmp(status, "idle") == 0 || strcmp(status, "finished") == 0);
  if (!knownStatus) {
    return;
  }

  const JsonVariantConst minutesValue = document["minutes"];
  const JsonVariantConst secondsValue = document["seconds"];
  if (!minutesValue.is<unsigned int>() || !secondsValue.is<unsigned int>()) {
    return;
  }

  const unsigned int minutes = minutesValue.as<unsigned int>();
  const unsigned int seconds = secondsValue.as<unsigned int>();
  if (minutes > 180 || seconds > 59) {
    return;
  }

  if (strcmp(status, "running") == 0) {
    timer.state = TimerState::Ongoing;
  } else if (strcmp(status, "paused") == 0) {
    timer.state = TimerState::Paused;
  } else if (strcmp(status, "idle") == 0 || strcmp(status, "finished") == 0) {
    timer.state = TimerState::NoSession;
  } else {
    return;
  }
  timer.minutes = minutes;
  timer.seconds = seconds;
}

void sendJsonLineToNodeRed(JsonDocument &document) {
  serializeJson(document, Serial);
  Serial.println();
}
}

void initializeNodeRedSerial() {
  constexpr unsigned long SERIAL_BAUD_RATE = 9600;
  Serial.begin(SERIAL_BAUD_RATE);
}

TimerStatus readLatestTimerFromSerial() {
  // Fits {"status":"finished","minutes":180,"seconds":59} with room to spare.
  constexpr size_t TIMER_LINE_CAPACITY = 64;

  static TimerStatus timer = {TimerState::NoSession, 0, 0};
  // Keep partial lines between calls until their newline arrives.
  static char line[TIMER_LINE_CAPACITY];
  static size_t lineLength = 0;
  static bool lineTooLong = false;

  while (Serial.available() > 0) {
    const char incoming = static_cast<char>(Serial.read());

    if (incoming == '\r') {
      continue;
    }

    if (incoming == '\n') {
      line[lineLength] = '\0';
      if (!lineTooLong) {
        parseTimerLine(line, timer);
      }
      lineLength = 0;
      lineTooLong = false;
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = incoming;
    } else {
      lineTooLong = true;
    }
  }
  return timer;
}

void sendSensorReadingsToNodeRed(const SensorReadings &readings) {
  JsonDocument document;
  // ArduinoJson writes NAN, used for a missing distance or temperature, as null.
  document["distance"] = readings.distanceCm;
  document["temperature"] = readings.temperatureCelsius;
  document["lightAnalogValue"] = readings.lightAdcCounts;
  if (readings.lightPercent == MISSING_LIGHT_PERCENT) {
    document["lightRelativePercent"] = nullptr;
  } else {
    document["lightRelativePercent"] = readings.lightPercent;
  }

  sendJsonLineToNodeRed(document);
}

void sendRemoteCommandToNodeRed(RemoteCommand command) {
  JsonDocument document;
  switch (command) {
    case RemoteCommand::Pause:
      document["action"] = "pause";
      break;
    case RemoteCommand::Resume:
      document["action"] = "resume";
      break;
    case RemoteCommand::Stop:
      document["action"] = "stop";
      break;
    case RemoteCommand::None:
      return;
  }

  sendJsonLineToNodeRed(document);
}
