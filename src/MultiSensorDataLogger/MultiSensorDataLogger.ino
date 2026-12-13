/*
  Week 2 Mini Project - Multi-Sensor Data Logger
  ------------------------------------------------
  Board: Arduino Uno / Nano

  Sensors:
    - Temperature: LM35 (default) or DHT11
    - Distance: HC-SR04 ultrasonic sensor
    - Light: LDR voltage divider

  Output:
    - UART / USB Serial at 9600 baud
    - CSV or human-readable log lines with uptime timestamps
    - Buzzer + LED threshold alerts

  Serial commands (send one character):
    h = help
    p = pause logging
    r = resume logging
    c = toggle CSV / human-readable format
    s = print status immediately
*/

#include "config.h"

#if !USE_LM35 && !SIMULATION_MODE
#include <DHT.h>
DHT dht(DHT11_PIN, DHT11);
#endif

struct SensorReading {
  float temperatureC;
  float humidityPercent;  // NAN when LM35 is used
  float distanceCm;       // NAN when no echo is received
  float lightPercent;
  bool temperatureAlert;
  bool distanceAlert;
  bool lowLightAlert;
};

bool loggingPaused = false;
bool csvMode = true;
unsigned long lastSampleAt = 0;
unsigned long sampleNumber = 0;

// Non-blocking buzzer state
bool buzzerActive = false;
unsigned long buzzerStartedAt = 0;
unsigned long buzzerDurationMs = 0;

float readAveragedAdc(uint8_t pin) {
  long total = 0;
  for (uint8_t i = 0; i < ADC_AVERAGE_SAMPLES; i++) {
    total += analogRead(pin);
    delay(2);
  }
  return static_cast<float>(total) / ADC_AVERAGE_SAMPLES;
}

float readTemperatureC(float &humidityPercent) {
  humidityPercent = NAN;

#if SIMULATION_MODE
  // Smooth, repeatable simulated values for demonstration without hardware.
  const float t = millis() / 1000.0f;
  humidityPercent = 55.0f + 8.0f * sin(t / 9.0f);
  return 29.0f + 7.0f * sin(t / 7.0f);
#elif USE_LM35
  const float adc = readAveragedAdc(LM35_PIN);
  const float voltage = adc * ADC_REFERENCE_VOLTAGE / ADC_MAX_VALUE;
  // LM35 output increases by 10 mV for every 1 degree Celsius.
  return voltage * 100.0f;
#else
  humidityPercent = dht.readHumidity();
  return dht.readTemperature();
#endif
}

float readLightPercent() {
#if SIMULATION_MODE
  const float t = millis() / 1000.0f;
  return constrain(55.0f + 45.0f * sin(t / 11.0f), 0.0f, 100.0f);
#else
  // LDR circuit: 5V -> LDR -> A1 -> 10k resistor -> GND.
  // More light lowers LDR resistance, so the A1 voltage increases.
  const float adc = readAveragedAdc(LDR_PIN);
  return constrain(adc * 100.0f / ADC_MAX_VALUE, 0.0f, 100.0f);
#endif
}

float readDistanceCm() {
#if SIMULATION_MODE
  const float t = millis() / 1000.0f;
  return 55.0f + 42.0f * sin(t / 5.0f);
#else
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  const unsigned long durationUs =
      pulseIn(ULTRASONIC_ECHO_PIN, HIGH, ULTRASONIC_TIMEOUT_US);

  if (durationUs == 0) {
    return NAN;  // No object detected within range.
  }

  // Speed of sound is approximately 0.0343 cm/us.
  // Divide by 2 because the pulse travels to the object and back.
  return durationUs * 0.0343f / 2.0f;
#endif
}

SensorReading readSensors() {
  SensorReading reading;
  reading.temperatureC = readTemperatureC(reading.humidityPercent);
  reading.distanceCm = readDistanceCm();
  reading.lightPercent = readLightPercent();

  reading.temperatureAlert =
      !isnan(reading.temperatureC) && reading.temperatureC >= TEMPERATURE_ALERT_C;
  reading.distanceAlert =
      !isnan(reading.distanceCm) && reading.distanceCm <= DISTANCE_ALERT_CM;
  reading.lowLightAlert = reading.lightPercent <= LOW_LIGHT_ALERT_PERCENT;
  return reading;
}

void printTimestamp(unsigned long nowMs) {
  const unsigned long totalSeconds = nowMs / 1000;
  const unsigned long hours = totalSeconds / 3600;
  const unsigned long minutes = (totalSeconds % 3600) / 60;
  const unsigned long seconds = totalSeconds % 60;

  if (hours < 10) Serial.print('0');
  Serial.print(hours);
  Serial.print(':');
  if (minutes < 10) Serial.print('0');
  Serial.print(minutes);
  Serial.print(':');
  if (seconds < 10) Serial.print('0');
  Serial.print(seconds);
}

String alertText(const SensorReading &reading) {
  String alerts = "";
  if (reading.temperatureAlert) alerts += "HIGH_TEMP";
  if (reading.distanceAlert) {
    if (alerts.length()) alerts += "|";
    alerts += "OBJECT_CLOSE";
  }
  if (reading.lowLightAlert) {
    if (alerts.length()) alerts += "|";
    alerts += "LOW_LIGHT";
  }
  return alerts.length() ? alerts : "NONE";
}

void printCsvHeader() {
  Serial.println(
      "sample,timestamp_uptime,timestamp_ms,temperature_c,humidity_percent,"
      "distance_cm,light_percent,alerts");
}

void printReading(const SensorReading &reading, unsigned long nowMs) {
  if (csvMode) {
    Serial.print(sampleNumber);
    Serial.print(',');
    printTimestamp(nowMs);
    Serial.print(',');
    Serial.print(nowMs);
    Serial.print(',');
    if (isnan(reading.temperatureC)) Serial.print("NA");
    else Serial.print(reading.temperatureC, 2);
    Serial.print(',');
    if (isnan(reading.humidityPercent)) Serial.print("NA");
    else Serial.print(reading.humidityPercent, 1);
    Serial.print(',');
    if (isnan(reading.distanceCm)) Serial.print("NA");
    else Serial.print(reading.distanceCm, 1);
    Serial.print(',');
    Serial.print(reading.lightPercent, 1);
    Serial.print(',');
    Serial.println(alertText(reading));
  } else {
    Serial.print('[');
    printTimestamp(nowMs);
    Serial.print("] Temp: ");
    if (isnan(reading.temperatureC)) Serial.print("NA");
    else Serial.print(reading.temperatureC, 2);
    Serial.print(" C | Humidity: ");
    if (isnan(reading.humidityPercent)) Serial.print("NA");
    else Serial.print(reading.humidityPercent, 1);
    Serial.print(" % | Distance: ");
    if (isnan(reading.distanceCm)) Serial.print("out of range");
    else {
      Serial.print(reading.distanceCm, 1);
      Serial.print(" cm");
    }
    Serial.print(" | Light: ");
    Serial.print(reading.lightPercent, 1);
    Serial.print(" % | Alerts: ");
    Serial.println(alertText(reading));
  }
}

void startBuzzer(unsigned long durationMs) {
  buzzerActive = true;
  buzzerStartedAt = millis();
  buzzerDurationMs = durationMs;
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(STATUS_LED_PIN, HIGH);
}

void updateBuzzer() {
  if (buzzerActive && millis() - buzzerStartedAt >= buzzerDurationMs) {
    buzzerActive = false;
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(STATUS_LED_PIN, LOW);
  }
}

void updateAlerts(const SensorReading &reading) {
  const bool anyAlert = reading.temperatureAlert || reading.distanceAlert ||
                        reading.lowLightAlert;

  if (!anyAlert) {
    if (!buzzerActive) digitalWrite(STATUS_LED_PIN, LOW);
    return;
  }

  // Different beep lengths make the alert type easier to identify.
  if (!buzzerActive) {
    if (reading.temperatureAlert) startBuzzer(600);
    else if (reading.distanceAlert) startBuzzer(300);
    else startBuzzer(150);
  }
}

void printHelp() {
  Serial.println(F("Commands: h=help, p=pause, r=resume, c=toggle CSV/human, s=status"));
}

void handleSerialCommands() {
  while (Serial.available() > 0) {
    const char command = static_cast<char>(Serial.read());
    switch (command) {
      case 'h':
      case 'H':
        printHelp();
        break;
      case 'p':
      case 'P':
        loggingPaused = true;
        Serial.println(F("# Logging paused"));
        break;
      case 'r':
      case 'R':
        loggingPaused = false;
        Serial.println(F("# Logging resumed"));
        break;
      case 'c':
      case 'C':
        csvMode = !csvMode;
        Serial.print(F("# Format: "));
        Serial.println(csvMode ? F("CSV") : F("human-readable"));
        if (csvMode) printCsvHeader();
        break;
      case 's':
      case 'S': {
        sampleNumber++;
        const SensorReading reading = readSensors();
        printReading(reading, millis());
        updateAlerts(reading);
        break;
      }
      default:
        break;
    }
  }
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

#if !USE_LM35 && !SIMULATION_MODE
  dht.begin();
#endif

  Serial.begin(SERIAL_BAUD_RATE);
  delay(500);

  Serial.println(F("# Week 2 Multi-Sensor Data Logger"));
  Serial.print(F("# Mode: "));
  Serial.println(SIMULATION_MODE ? F("SIMULATION") : F("HARDWARE"));
  Serial.print(F("# Temperature sensor: "));
  Serial.println(USE_LM35 ? F("LM35") : F("DHT11"));
  printHelp();
  if (csvMode) printCsvHeader();
}

void loop() {
  handleSerialCommands();
  updateBuzzer();

  const unsigned long now = millis();
  if (!loggingPaused && now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;
    sampleNumber++;
    const SensorReading reading = readSensors();
    printReading(reading, now);
    updateAlerts(reading);
  }
}
