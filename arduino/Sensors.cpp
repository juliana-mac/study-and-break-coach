#include "Sensors.h"

#include <Arduino.h>
#include <DHT.h>

namespace {
constexpr uint8_t ULTRASONIC_TRIGGER_PIN = 10;
constexpr uint8_t ULTRASONIC_ECHO_PIN = 11;

/**
 * Request a measurement from the HC-SR04 with a 10 us HIGH pulse on TRIG,
 * as shown in the datasheet's timing diagram:
 * https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf
 */
void triggerUltrasonicMeasurement() {
  constexpr unsigned int TRIGGER_SETTLE_US = 2;
  constexpr unsigned int TRIGGER_PULSE_US = 10;

  // Start LOW so the sensor sees a clean rising edge.
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);
  delayMicroseconds(TRIGGER_SETTLE_US);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);
}

/** Measure the distance in centimetres, or return NAN if no echo arrives. */
float measureDistanceCm() {
  constexpr unsigned long ECHO_TIMEOUT_US = 12000;
  constexpr float SOUND_SPEED_CM_PER_US = 0.0343F;
  constexpr float SOUND_ROUND_TRIP_FACTOR = 2.0F;

  triggerUltrasonicMeasurement();
  // The ECHO pulse measures the sound's round trip. Cap how long we wait.
  const unsigned long roundTripTimeUs = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (roundTripTimeUs == 0) {
    return NAN;
  }

  return roundTripTimeUs * SOUND_SPEED_CM_PER_US / SOUND_ROUND_TRIP_FACTOR;
}

constexpr uint8_t DHT_DATA_PIN = 9;
DHT temperatureSensor(DHT_DATA_PIN, DHT11);

/**
 * Read the DHT11 in degrees Celsius, or return NAN if the read fails.
 * Reuse the last result for two seconds because the sensor is slow to update.
 */
float readTemperatureCelsius() {
  constexpr unsigned long DHT_SAMPLE_INTERVAL_MS = 2000;
  static unsigned long lastSampleAtMs = 0;
  static float lastTemperatureCelsius = NAN;
  const unsigned long nowMs = millis();

  if (lastSampleAtMs == 0 || nowMs - lastSampleAtMs >= DHT_SAMPLE_INTERVAL_MS) {
    lastSampleAtMs = nowMs;
    lastTemperatureCelsius = temperatureSensor.readTemperature();
  }

  return lastTemperatureCelsius;
}

/**
 * Round a raw light reading to a percentage from 0 to 100 (not lux).
 * Treat the lowest and highest counts as missing. Use long arithmetic to
 * prevent overflow on the Uno, where int is only 16 bits.
 */
int calculateLightPercent(int adcCounts) {
  constexpr int LIGHT_ADC_MIN_COUNTS = 0;
  constexpr int LIGHT_ADC_MAX_COUNTS = 1023;
  constexpr long PERCENT_MULTIPLIER = 100L;

  if (adcCounts == LIGHT_ADC_MIN_COUNTS || adcCounts == LIGHT_ADC_MAX_COUNTS) {
    return MISSING_LIGHT_PERCENT;
  }

  return (adcCounts * PERCENT_MULTIPLIER + LIGHT_ADC_MAX_COUNTS / 2) / LIGHT_ADC_MAX_COUNTS;
}
}

void initializeSensors() {
  pinMode(ULTRASONIC_TRIGGER_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  temperatureSensor.begin();
}

SensorReadings readSensorMeasurements() {
  const float distanceCm = measureDistanceCm();
  const float temperatureCelsius = readTemperatureCelsius();

  constexpr uint8_t LIGHT_SENSOR_PIN = A1;
  const int lightAdcCounts = analogRead(LIGHT_SENSOR_PIN);
  return {distanceCm, temperatureCelsius, lightAdcCounts, calculateLightPercent(lightAdcCounts)};
}
