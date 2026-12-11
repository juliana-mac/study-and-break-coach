#include "NodeRedSerial.h"

#include <Arduino.h>

namespace {
constexpr uint8_t JSON_DECIMAL_PLACES = 2;
// Even the largest finite float fits in 48 characters at this precision.
constexpr size_t JSON_FLOAT_TEXT_CAPACITY = 48;
constexpr size_t JSON_INTEGER_TEXT_CAPACITY = 12;

/**
 * @brief Format a finite float as a JSON number, or use null if it is missing.
 *
 * Uno's snprintf does not support float formatting, so use dtostrf instead.
 * @param value Measurement to format.
 * @param text Buffer large enough for any float at JSON_DECIMAL_PLACES precision.
 */
void formatJsonFloat(float value, char (&text)[JSON_FLOAT_TEXT_CAPACITY]) {
  if (!isfinite(value)) {
    strcpy(text, "null");
    return;
  }

  dtostrf(value, 1, JSON_DECIMAL_PLACES, text);
}

/**
 * Build a JSON object without writing to serial. Missing readings become null.
 * Return false if the object does not fit in the destination buffer.
 */
bool buildSensorReadingsJsonLine(const SensorReadings &readings, char *jsonLine, size_t capacity) {
  char distanceText[JSON_FLOAT_TEXT_CAPACITY];
  char temperatureText[JSON_FLOAT_TEXT_CAPACITY];
  char lightPercentText[JSON_INTEGER_TEXT_CAPACITY] = "null";

  formatJsonFloat(readings.distanceCm, distanceText);
  formatJsonFloat(readings.temperatureCelsius, temperatureText);
  if (readings.lightPercent != MISSING_LIGHT_PERCENT) {
    snprintf(lightPercentText, sizeof(lightPercentText), "%d", readings.lightPercent);
  }

  const int written = snprintf(
    jsonLine, capacity,
    "{\"distance\":%s,\"temperature\":%s,\"lightAnalogValue\":%d,\"lightRelativePercent\":%s}",
    distanceText, temperatureText, readings.lightAdcCounts, lightPercentText
  );

  if (written < 0 || static_cast<size_t>(written) >= capacity) {
    if (capacity > 0) {
      jsonLine[0] = '\0';
    }
    return false;
  }

  return true;
}
}

void initializeNodeRedSerial() {
  constexpr unsigned long SERIAL_BAUD_RATE = 9600;
  Serial.begin(SERIAL_BAUD_RATE);
}

const char *readLatestTimerTextFromSerial() {
  constexpr char TIMER_COMMAND_PREFIX[] = "T:";
  constexpr size_t TIMER_COMMAND_PREFIX_LENGTH = sizeof(TIMER_COMMAND_PREFIX) - 1;
  constexpr size_t TIMER_TEXT_CAPACITY = sizeof("180:00"); // Node-RED allows up to 180 minutes.
  constexpr size_t TIMER_COMMAND_CAPACITY = TIMER_COMMAND_PREFIX_LENGTH + TIMER_TEXT_CAPACITY;

  static char timerText[TIMER_TEXT_CAPACITY] = "--:--";
  // Keep partial commands between calls until their newline arrives.
  static char command[TIMER_COMMAND_CAPACITY];
  static size_t commandLength = 0;
  static bool commandTooLong = false;

  while (Serial.available() > 0) {
    const char incoming = static_cast<char>(Serial.read());

    if (incoming == '\r') {
      continue;
    }

    if (incoming == '\n') {
      command[commandLength] = '\0';
      if (!commandTooLong && strncmp(command, TIMER_COMMAND_PREFIX, TIMER_COMMAND_PREFIX_LENGTH) == 0) {
        strcpy(timerText, command + TIMER_COMMAND_PREFIX_LENGTH);
      }
      commandLength = 0;
      commandTooLong = false;
    } else if (commandLength < sizeof(command) - 1) {
      command[commandLength++] = incoming;
    } else {
      commandTooLong = true;
    }
  }
  return timerText;
}

void sendSensorReadingsToNodeRed(const SensorReadings &readings) {
  // Room for the field names, values and ending '\0'.
  constexpr size_t SENSOR_JSON_LINE_CAPACITY = 192;
  char jsonLine[SENSOR_JSON_LINE_CAPACITY];

  if (!buildSensorReadingsJsonLine(readings, jsonLine, sizeof(jsonLine))) {
    Serial.println(F("ERROR: Could not build sensor JSON line."));
    return;
  }

  Serial.println(jsonLine);
}
