const int ULTRASONIC_SENSOR_TRIGGER_PIN = 11;
const int ULTRASONIC_SENSOR_ECHO_PIN = 10;
const int TEMPERATURE_PIN = A0;
const int LIGHT_PIN = A1;

const unsigned long SERIAL_BAUD_RATE = 9600;
const unsigned long LOOP_DELAY_MS = 500;
const unsigned long ECHO_TIMEOUT_US = 30000;
const unsigned int TRIGGER_SETTLE_US = 2;
const unsigned int TRIGGER_PULSE_US = 10;

const float SOUND_SPEED_CM_PER_US = 0.0343;
const float ROUND_TRIP_FACTOR = 2.0;
const float NO_ECHO_DISTANCE_CM = -1.0;
const float ADC_REFERENCE_VOLTS = 5.0;
const int ADC_LEVELS = 1024;
const int ADC_MAX_READING = ADC_LEVELS - 1;
const float TMP36_OFFSET_VOLTS = 0.5;
const float TMP36_DEGREES_PER_VOLT = 100.0;
const float PERCENTAGE_SCALE = 100.0;

/**
 * @brief Configure ultrasonic pins and start serial communication.
 *
 * Called once when the Arduino starts or resets.
 */
void setup() {
  pinMode(ULTRASONIC_SENSOR_TRIGGER_PIN, OUTPUT);
  pinMode(ULTRASONIC_SENSOR_ECHO_PIN, INPUT);
  Serial.begin(SERIAL_BAUD_RATE);
}

/**
 * @brief Read and print sensor measurements, then wait before the next cycle.
 *
 * Called repeatedly after setup().
 */
void loop() {
  float distanceCm = readDistanceCm();
  float temperatureC = readTemperatureC();
  int lightReading = readLight();
  float lightPercent = lightReading * PERCENTAGE_SCALE / ADC_MAX_READING;

  printDistance(distanceCm);
  printTemperature(temperatureC);
  printLight(lightReading, lightPercent);

  delay(LOOP_DELAY_MS);
}

/**
 * @brief Measure the ultrasonic distance in centimetres.
 *
 * @return Estimated distance, or NO_ECHO_DISTANCE_CM on timeout.
 */
float readDistanceCm() {
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, LOW);
  delayMicroseconds(TRIGGER_SETTLE_US);
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(ULTRASONIC_SENSOR_TRIGGER_PIN, LOW);

  unsigned long travelTime = pulseIn(
    ULTRASONIC_SENSOR_ECHO_PIN, HIGH, ECHO_TIMEOUT_US
  );

  if (travelTime == 0) {
    return NO_ECHO_DISTANCE_CM;
  }

  // Sound travels to the object and back.
  return travelTime * SOUND_SPEED_CM_PER_US / ROUND_TRIP_FACTOR;
}

/**
 * @brief Read the TMP36's estimated temperature in Celsius.
 *
 * The conversion assumes the default 5 V analog reference.
 * @return Estimated temperature in degrees Celsius.
 */
float readTemperatureC() {
  int reading = analogRead(TEMPERATURE_PIN);
  float voltage = reading * ADC_REFERENCE_VOLTS / ADC_LEVELS;
  return (voltage - TMP36_OFFSET_VOLTS) * TMP36_DEGREES_PER_VOLT;
}

/**
 * @brief Read the photoresistor's analog input.
 * @return Raw reading between zero and ADC_MAX_READING.
 */
int readLight() {
  return analogRead(LIGHT_PIN);
}

/**
 * @brief Print the ultrasonic distance or report a missing echo.
 * @param distanceCm Estimated distance, or NO_ECHO_DISTANCE_CM on timeout.
 */
void printDistance(float distanceCm) {
  if (distanceCm == NO_ECHO_DISTANCE_CM) {
    Serial.println("Distance: No echo");
  } else {
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");
  }
}

/**
 * @brief Print the temperature.
 * @param temperatureC Estimated temperature in degrees Celsius.
 */
void printTemperature(float temperatureC) {
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" C");
}

/**
 * @brief Print the light sensor's raw reading and relative percentage.
 *
 * The percentage scales the analog reading; it is not a lux measurement.
 * @param lightReading Raw analog reading from the light sensor.
 * @param lightPercent Reading scaled to a relative percentage.
 */
void printLight(int lightReading, float lightPercent) {
  Serial.print("Light: ");
  Serial.print(lightReading);
  Serial.print(" / ");
  Serial.print(ADC_MAX_READING);
  Serial.print(" (");
  Serial.print(lightPercent);
  Serial.println("%)");
}
