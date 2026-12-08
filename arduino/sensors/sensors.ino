#include <DHT.h>

const int ULTRASONIC_SENSOR_TRIGGER_PIN = 10;
const int ULTRASONIC_SENSOR_ECHO_PIN = 11;
const int TEMPERATURE_PIN = 9;
const int LIGHT_PIN = A1;

const unsigned long SERIAL_BAUD_RATE = 9600;
const unsigned long LOOP_DELAY_MS = 30;
const unsigned long DHT_MIN_INTERVAL_MS = 2000;
const unsigned long ECHO_TIMEOUT_US = 12000;
const unsigned int TRIGGER_SETTLE_US = 2;
const unsigned int TRIGGER_PULSE_US = 10;

const float SOUND_SPEED_CM_PER_US = 0.0343;
const float ROUND_TRIP_FACTOR = 2.0;
const int NO_LIGHT_READING = -1;
const int ADC_LEVELS = 1024;
const int ADC_MAX_READING = ADC_LEVELS - 1;

DHT dht(TEMPERATURE_PIN, DHT11);

/**
 * @brief Configure sensor pins and start serial communication.
 *
 * Called once when the Arduino starts or resets.
 */
void setup() {
  pinMode(ULTRASONIC_SENSOR_TRIGGER_PIN, OUTPUT);
  pinMode(ULTRASONIC_SENSOR_ECHO_PIN, INPUT);
  Serial.begin(SERIAL_BAUD_RATE);
  dht.begin();
}

/**
 * @brief Read sensor measurements and print them as one JSON line.
 *
 * Called repeatedly after setup(). Sensors that are not connected are
 * reported as null.
 */
void loop() {
  float distance = readDistance();
  float temperature = readTemperature();
  int lightAnalogValue = analogRead(LIGHT_PIN);
  int lightRelativePercent = lightRelativePercentFromAdc(lightAnalogValue);

  printReadings(distance, temperature, lightAnalogValue, lightRelativePercent);

  delay(LOOP_DELAY_MS);
}

/**
 * @brief Measure the ultrasonic distance.
 *
 * @return Distance in centimetres, or NAN when no echo is received.
 */
float readDistance() {
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, LOW);
  delayMicroseconds(TRIGGER_SETTLE_US);
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, LOW);

  unsigned long travelTime = pulseIn(
    ULTRASONIC_SENSOR_ECHO_PIN, HIGH, ECHO_TIMEOUT_US
  );

  if (travelTime == 0) {
    return NAN;
  }

  // Sound travels to the object and back.
  return travelTime * SOUND_SPEED_CM_PER_US / ROUND_TRIP_FACTOR;
}

/**
 * @brief Read the DHT11's temperature.
 *
 * The sensor is sampled at most once per DHT_MIN_INTERVAL_MS; the last value
 * is returned in between so the main loop can stay fast.
 * @return Temperature in degrees Celsius, or NAN when the read fails.
 */
float readTemperature() {
  static unsigned long lastReadMs = 0;
  static float lastTemperature = NAN;
  unsigned long now = millis();

  // The DHT11 can only be sampled about once per second.
  if (lastReadMs == 0 || now - lastReadMs >= DHT_MIN_INTERVAL_MS) {
    lastReadMs = now;
    lastTemperature = dht.readTemperature();
  }

  return lastTemperature;
}

/**
 * @brief Convert the light sensor reading to a relative percentage.
 *
 * The Arduino reads a value from 0 to 1023. Divide by 1023 and multiply by
 * 100 to get a percentage, rounded to the nearest whole number. The 100L
 * prevents overflow. Values of 0 and 1023 are treated as missing, though
 * they can also occur in extreme light. The result is not a lux measurement.
 * @param adcCounts Raw light sensor reading.
 * @return Relative brightness from 0 to 100, or NO_LIGHT_READING.
 */
int lightRelativePercentFromAdc(int adcCounts) {
  if (adcCounts == 0 || adcCounts == ADC_MAX_READING) {
    return NO_LIGHT_READING;
  }

  return (adcCounts * 100L + ADC_MAX_READING / 2) / ADC_MAX_READING;
}

/**
 * @brief Print all readings as a single-line JSON object.
 *
 * Values are numbers without unit labels; formatting is done in Node-RED.
 * Missing readings are printed as null.
 * @param distance Distance in centimetres, or NAN.
 * @param temperature Temperature in degrees Celsius, or NAN.
 * @param lightAnalogValue Raw ADC count from 0 to 1023.
 * @param lightRelativePercent Relative brightness percentage, or NO_LIGHT_READING.
 */
void printReadings(float distance, float temperature, int lightAnalogValue, int lightRelativePercent) {
  Serial.print("{\"distance\":");
  printFloatOrNull(distance);
  Serial.print(",\"temperature\":");
  printFloatOrNull(temperature);
  Serial.print(",\"lightAnalogValue\":");
  Serial.print(lightAnalogValue);
  Serial.print(",\"lightRelativePercent\":");
  if (lightRelativePercent == NO_LIGHT_READING) {
    Serial.print("null");
  } else {
    Serial.print(lightRelativePercent);
  }
  Serial.println("}");
}

/**
 * @brief Print a float as a JSON number, or null if it is NAN.
 * @param value Value to print.
 */
void printFloatOrNull(float value) {
  if (isnan(value)) {
    Serial.print("null");
  } else {
    Serial.print(value);
  }
}
