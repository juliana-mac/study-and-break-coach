#include "LcdDisplay.h"

#include <Arduino.h>
#include <LiquidCrystal.h>

namespace {
constexpr uint8_t LCD_RS_PIN = 7;
constexpr uint8_t LCD_ENABLE_PIN = 6;
constexpr uint8_t LCD_DATA_4_PIN = 5;
constexpr uint8_t LCD_DATA_5_PIN = 4;
constexpr uint8_t LCD_DATA_6_PIN = 3;
constexpr uint8_t LCD_DATA_7_PIN = 2;

LiquidCrystal lcd(LCD_RS_PIN, LCD_ENABLE_PIN, LCD_DATA_4_PIN, LCD_DATA_5_PIN,
                  LCD_DATA_6_PIN, LCD_DATA_7_PIN);

constexpr uint8_t LCD_COLUMN_COUNT = 16;
constexpr uint8_t LCD_ROW_COUNT = 2;
constexpr size_t LCD_TEMPERATURE_TEXT_CAPACITY = 8;
constexpr size_t LCD_LIGHT_TEXT_CAPACITY = 6;
constexpr size_t LCD_DISTANCE_TEXT_CAPACITY = 8;
constexpr size_t LCD_SENSOR_TEXT_CAPACITY =
  LCD_TEMPERATURE_TEXT_CAPACITY + LCD_LIGHT_TEXT_CAPACITY + LCD_DISTANCE_TEXT_CAPACITY;

// Last valid readings and the time each was received.
struct LcdSensorCache {
  float temperatureCelsius = NAN;
  unsigned long temperatureUpdatedAtMs = 0;
  int lightPercent = MISSING_LIGHT_PERCENT;
  unsigned long lightUpdatedAtMs = 0;
  float distanceCm = NAN;
  unsigned long distanceUpdatedAtMs = 0;
};

/**
 * @brief Remember valid measurements without erasing the last good readings.
 * @param cache LCD readings to update.
 * @param readings Current sensor measurements.
 * @param nowMs Time from millis() when these measurements were collected.
 */
void cacheValidLcdReadings(LcdSensorCache &cache, const SensorReadings &readings, unsigned long nowMs) {
  if (isfinite(readings.distanceCm)) {
    cache.distanceCm = readings.distanceCm;
    cache.distanceUpdatedAtMs = nowMs;
  }

  if (isfinite(readings.temperatureCelsius)) {
    cache.temperatureCelsius = readings.temperatureCelsius;
    cache.temperatureUpdatedAtMs = nowMs;
  }

  if (readings.lightPercent != MISSING_LIGHT_PERCENT) {
    cache.lightPercent = readings.lightPercent;
    cache.lightUpdatedAtMs = nowMs;
  }
}

/**
 * @brief Check whether an LCD reading is still recent enough to display.
 * @param updatedAtMs Time the last valid measurement was received.
 * @param nowMs Current time from millis().
 * @return True if the reading is less than ten seconds old.
 */
bool isLcdReadingFresh(unsigned long updatedAtMs, unsigned long nowMs) {
  constexpr unsigned long LCD_READING_STALE_AFTER_MS = 10000;
  return nowMs - updatedAtMs < LCD_READING_STALE_AFTER_MS;
}

/**
 * @brief Build the LCD's sensor row, for example "21.2C 38% 16cm".
 *
 * Missing readings, or readings at least ten seconds old, become dashes.
 * @param cache Last valid LCD readings and their timestamps.
 * @param nowMs Current time from millis().
 * @param text Destination buffer for the combined sensor text.
 * @param capacity Size of that buffer, including the string terminator.
 */
void buildLcdSensorText(const LcdSensorCache &cache, unsigned long nowMs, char *text, size_t capacity) {
  constexpr int TEMPERATURE_TENTHS_PER_DEGREE = 10;
  char temperatureText[LCD_TEMPERATURE_TEXT_CAPACITY] = "--.-C";
  char lightText[LCD_LIGHT_TEXT_CAPACITY] = "--%";
  char distanceText[LCD_DISTANCE_TEXT_CAPACITY] = "--cm";

  if (isfinite(cache.temperatureCelsius) && isLcdReadingFresh(cache.temperatureUpdatedAtMs, nowMs)) {
    const int tenths = static_cast<int>(roundf(cache.temperatureCelsius * TEMPERATURE_TENTHS_PER_DEGREE));
    snprintf(temperatureText, sizeof(temperatureText), "%s%d.%dC",
             tenths < 0 ? "-" : "", abs(tenths) / TEMPERATURE_TENTHS_PER_DEGREE,
             abs(tenths) % TEMPERATURE_TENTHS_PER_DEGREE);
  }

  if (cache.lightPercent != MISSING_LIGHT_PERCENT && isLcdReadingFresh(cache.lightUpdatedAtMs, nowMs)) {
    snprintf(lightText, sizeof(lightText), "%d%%", cache.lightPercent);
  }

  if (isfinite(cache.distanceCm) && isLcdReadingFresh(cache.distanceUpdatedAtMs, nowMs)) {
    snprintf(distanceText, sizeof(distanceText), "%dcm", static_cast<int>(roundf(cache.distanceCm)));
  }

  snprintf(text, capacity, "%s %s %s", temperatureText, lightText, distanceText);
}

/**
 * @brief Build the LCD's timer row, for example "Ongoing: 25:00".
 * @param timer Latest timer state and clock from Node-RED.
 * @param text Destination buffer, at least one LCD row plus the terminator.
 * @param capacity Size of that buffer, including the string terminator.
 */
void buildLcdTimerText(const TimerStatus &timer, char *text, size_t capacity) {
  switch (timer.state) {
    case TimerState::Ongoing:
      snprintf(text, capacity, "Ongoing: %02u:%02u", timer.minutes, timer.seconds);
      break;
    case TimerState::Paused:
      snprintf(text, capacity, "Paused: %02u:%02u", timer.minutes, timer.seconds);
      break;
    case TimerState::NoSession:
      snprintf(text, capacity, "No session");
      break;
  }
}

/**
 * @brief Write one LCD row only when its visible text has changed.
 *
 * Short text is padded with spaces to erase old characters. Long text is cut
 * to the row width. Remembering the previous text avoids unnecessary writes.
 * @param row Row index, starting at zero.
 * @param text Text to show.
 */
void writeLcdRowIfChanged(uint8_t row, const char *text) {
  static char displayedRows[LCD_ROW_COUNT][LCD_COLUMN_COUNT + 1] = {};
  char line[LCD_COLUMN_COUNT + 1];

  snprintf(line, sizeof(line), "%s", text);
  for (size_t column = strlen(line); column < LCD_COLUMN_COUNT; column++) {
    line[column] = ' ';
  }
  line[LCD_COLUMN_COUNT] = '\0';

  if (strcmp(line, displayedRows[row]) != 0) {
    strcpy(displayedRows[row], line);
    lcd.setCursor(0, row);
    lcd.print(line);
  }
}
}

void initializeLcdDisplay() {
  lcd.begin(LCD_COLUMN_COUNT, LCD_ROW_COUNT);
}

void updateLcdDisplay(const SensorReadings &readings, const TimerStatus &timer) {
  constexpr uint8_t LCD_TIMER_ROW = 0;
  constexpr uint8_t LCD_SENSOR_ROW = 1;
  // Static keeps the last readings between calls without exposing global state.
  static LcdSensorCache cache;
  const unsigned long nowMs = millis();
  char timerText[LCD_COLUMN_COUNT + 1];
  char sensorText[LCD_SENSOR_TEXT_CAPACITY];

  cacheValidLcdReadings(cache, readings, nowMs);
  buildLcdTimerText(timer, timerText, sizeof(timerText));
  buildLcdSensorText(cache, nowMs, sensorText, sizeof(sensorText));
  writeLcdRowIfChanged(LCD_TIMER_ROW, timerText);
  writeLcdRowIfChanged(LCD_SENSOR_ROW, sensorText);
}
