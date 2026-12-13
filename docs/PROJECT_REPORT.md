# Project Report: Multi-Sensor Data Logger

## Aim

To design and implement an Arduino-based data logger that periodically reads
temperature, distance and light sensors, sends timestamped readings through
UART, and generates buzzer alerts when measured values cross predefined
thresholds.

## Components

- Arduino Uno/Nano
- LM35 temperature sensor, with optional DHT11 support
- HC-SR04 ultrasonic distance sensor
- LDR and 10 kΩ resistor
- Active buzzer
- Status LED
- Breadboard and jumper wires

## Working principle

### Temperature

The LM35 produces an analogue voltage that increases by 10 mV per degree
Celsius. The Arduino ADC converts this voltage into a value from 0 to 1023.
The firmware averages ten ADC samples to reduce noise and calculates:

```text
voltage = ADC value × 5.0 / 1023
temperature (°C) = voltage × 100
```

### Distance

The Arduino sends a 10-microsecond trigger pulse to the HC-SR04. The sensor
returns an echo pulse whose width is proportional to the time taken for sound
to travel to an object and back:

```text
distance (cm) = echo time (µs) × 0.0343 / 2
```

### Light

The LDR and a fixed 10 kΩ resistor form a voltage divider. The ADC voltage at
the divider midpoint changes with light intensity and is reported as a
percentage.

### Logging and alerts

The firmware samples all sensors once per second without blocking the main
loop. Each UART log line contains the sample number, uptime timestamp,
temperature, humidity when available, distance, light percentage and alert
status. CSV format allows the log to be opened in a spreadsheet.

Alerts are generated when:

- temperature is at least 35 °C;
- an object is within 20 cm;
- light is at or below 20%.

Different buzzer durations identify the alert type.

## Software design

The program is divided into small functions for sensor reading, timestamp
printing, log formatting, buzzer control and serial commands. Configuration
values such as pins, sampling interval and thresholds are stored in
`config.h`, making the project easy to modify.

Serial commands allow the user to pause or resume logging, switch between CSV
and human-readable output, request an immediate status reading and display
help.

## Expected result

The Serial Monitor displays a new timestamped sensor record every second.
Moving an object close to the HC-SR04, covering the LDR, or warming the LM35
crosses a threshold, adds an alert to the log and activates the buzzer and
status LED.

## Limitations and future improvements

- The timestamp is uptime since reset; an RTC module such as DS3231 can add
  real date and time.
- Logs are sent over UART; an SD-card module can store data independently.
- The LDR percentage is relative rather than calibrated lux.
- A display, Wi-Fi module or cloud dashboard can be added for remote access.
- Sensor calibration can improve temperature and light accuracy.

## Conclusion

The project demonstrates ADC interfacing, digital pulse measurement, UART
communication, non-blocking timing, threshold detection and structured data
logging in one embedded system.
