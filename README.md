# Week 2 Multi-Sensor Data Logger

An Arduino Uno/Nano embedded-systems mini project that reads temperature,
distance and light sensors, logs timestamped readings over UART/USB Serial,
and activates a buzzer and LED when a threshold is crossed.

## Project requirement

Build a multi-sensor data logger that:

- reads temperature using an LM35 or DHT11;
- measures distance using an HC-SR04 ultrasonic sensor;
- measures light using an LDR;
- logs every reading with a timestamp via UART to a serial terminal;
- provides threshold-based buzzer alerts.

## Features

- LM35 temperature sensing through the Arduino ADC by default
- Optional DHT11 temperature and humidity mode
- HC-SR04 distance measurement in centimetres
- LDR light measurement as a percentage
- ADC averaging to reduce noisy analogue readings
- One-second non-blocking sampling using `millis()`
- CSV output that can be copied into Excel or saved as a `.csv` file
- Human-readable output mode
- Uptime timestamp in `HH:MM:SS` format plus milliseconds
- Threshold alerts:
  - temperature at or above 35 °C;
  - object at or closer than 20 cm;
  - light at or below 20%.
- Different buzzer beep lengths for different alert types
- Serial commands for help, pause, resume, format toggle and status
- Simulation mode for testing without physical sensors
- Python simulation and unit tests for demonstration

## Hardware required

| Component | Quantity |
|---|---:|
| Arduino Uno or Nano | 1 |
| LM35 temperature sensor | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| LDR | 1 |
| 10 kΩ resistor for LDR divider | 1 |
| Active buzzer | 1 |
| LED and 220 Ω resistor, optional | 1 each |
| Breadboard and jumper wires | 1 set |
| DHT11, optional alternative to LM35 | 1 |

## Pin connections

| Device | Arduino pin |
|---|---|
| LM35 output | A0 |
| LDR divider output | A1 |
| DHT11 data, optional | D2 |
| Buzzer positive | D8 |
| HC-SR04 Trig | D9 |
| HC-SR04 Echo | D10 |
| Status LED | D13 |

See [`docs/WIRING.md`](docs/WIRING.md) for the complete circuit connections
and safety notes.

## How to run on Arduino

1. Install the Arduino IDE.
2. Connect the circuit with the Arduino disconnected from USB.
3. Open `src/MultiSensorDataLogger/MultiSensorDataLogger.ino`.
4. Confirm `SIMULATION_MODE` is `0` in `config.h` for real hardware.
5. Select **Arduino Uno** or **Arduino Nano** and the correct COM port.
6. Click **Upload**.
7. Open **Tools → Serial Monitor**.
8. Set the baud rate to **9600**.
9. Observe one CSV log line every second.

Example:

```csv
sample,timestamp_uptime,timestamp_ms,temperature_c,humidity_percent,distance_cm,light_percent,alerts
1,00:00:01,1000,29.30,NA,84.2,62.5,NONE
2,00:00:02,2000,29.41,NA,18.6,61.8,OBJECT_CLOSE
3,00:00:03,3000,35.20,NA,45.0,18.4,HIGH_TEMP|LOW_LIGHT
```

`NA` humidity is expected with an LM35 because it measures temperature only.
Set `USE_LM35` to `0` in `config.h` to use a DHT11 and install the
**DHT sensor library by Adafruit** from the Arduino Library Manager.

## Serial commands

Type one character in Serial Monitor and press Enter:

| Command | Action |
|---|---|
| `h` | Show help |
| `p` | Pause logging |
| `r` | Resume logging |
| `c` | Toggle CSV/human-readable format |
| `s` | Print one status reading immediately |

## Run without hardware

Set `SIMULATION_MODE` to `1` in `config.h`, upload the sketch, and open the
Serial Monitor. The Arduino will generate changing simulated sensor values and
trigger the same alerts.

A Python version is also included:

```bash
python3 simulation/simulate_logger.py --seconds 30
python3 simulation/simulate_logger.py --seconds 60 --output sample_log.csv
python3 -m unittest discover -s tests -v
```

## Project structure

```text
week2-multi-sensor-data-logger/
├── README.md
├── assets/
│   └── circuit-diagram.svg
├── docs/
│   ├── PROJECT_REPORT.md
│   ├── TESTING.md
│   └── WIRING.md
├── simulation/
│   ├── sample_output.csv
│   └── simulate_logger.py
├── src/
│   └── MultiSensorDataLogger/
│       ├── MultiSensorDataLogger.ino
│       └── config.h
└── tests/
    └── test_simulation.py
```

## Concepts used

- ADC conversion and analogue sensor calibration
- UART serial communication
- Digital pulse timing for ultrasonic distance measurement
- Voltage-divider sensing with an LDR
- Non-blocking timing with `millis()`
- Threshold detection and alert handling
- CSV data logging

## Author

Kameshwaran M, BE Electronics and Communication Engineering
