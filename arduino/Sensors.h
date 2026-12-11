#ifndef SENSORS_H
#define SENSORS_H

constexpr int MISSING_LIGHT_PERCENT = -1;

/** One measurement from each sensor. Missing distance and temperature use NAN. */
struct SensorReadings {
  float distanceCm;
  float temperatureCelsius;
  int lightAdcCounts;
  int lightPercent;
};

/** Set up the sensor pins and start the DHT11. Call once from setup(). */
void initializeSensors();

/** Read the distance, temperature and light sensors. Light percent is not lux. */
SensorReadings readSensorMeasurements();

#endif
