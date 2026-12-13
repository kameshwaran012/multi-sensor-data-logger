#pragma once

// ===================== User configuration =====================
// Set to 1 to test the logger logic without physical sensors.
// Set to 0 for the real Arduino Uno/Nano circuit.
#define SIMULATION_MODE 0

// Temperature sensor choice:
// 1 = LM35 on A0 (default, no external library needed)
// 0 = DHT11 on D2 (requires the DHT sensor library by Adafruit)
#define USE_LM35 1

// Pin map (Arduino Uno/Nano)
constexpr uint8_t LM35_PIN = A0;
constexpr uint8_t LDR_PIN = A1;
constexpr uint8_t DHT11_PIN = 2;
constexpr uint8_t BUZZER_PIN = 8;
constexpr uint8_t ULTRASONIC_TRIG_PIN = 9;
constexpr uint8_t ULTRASONIC_ECHO_PIN = 10;
constexpr uint8_t STATUS_LED_PIN = 13;

// Sampling and communication
constexpr unsigned long SERIAL_BAUD_RATE = 9600;
constexpr unsigned long SAMPLE_INTERVAL_MS = 1000;
constexpr uint8_t ADC_AVERAGE_SAMPLES = 10;
constexpr float ADC_REFERENCE_VOLTAGE = 5.0f;
constexpr float ADC_MAX_VALUE = 1023.0f;

// Alert thresholds
constexpr float TEMPERATURE_ALERT_C = 35.0f;
constexpr float DISTANCE_ALERT_CM = 20.0f;
constexpr float LOW_LIGHT_ALERT_PERCENT = 20.0f;

// HC-SR04 timing: about 30 ms allows roughly 5 m maximum range.
constexpr unsigned long ULTRASONIC_TIMEOUT_US = 30000UL;
