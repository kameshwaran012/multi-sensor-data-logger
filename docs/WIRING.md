# Wiring Guide

Disconnect the Arduino from USB while wiring. Check every connection before
powering the board again.

## LM35 temperature sensor

Hold the LM35 with its flat side facing you and pins pointing down:

| LM35 pin | Connection |
|---|---|
| Left pin, VCC | Arduino 5V |
| Middle pin, output | Arduino A0 |
| Right pin, GND | Arduino GND |

## LDR light sensor

Create a voltage divider:

```text
Arduino 5V ---- LDR ----+---- 10 kΩ resistor ---- Arduino GND
                        |
                        +---- Arduino A1
```

When light increases, LDR resistance decreases and the voltage at A1 rises.

## HC-SR04 ultrasonic sensor

| HC-SR04 pin | Connection |
|---|---|
| VCC | Arduino 5V |
| Trig | Arduino D9 |
| Echo | Arduino D10 |
| GND | Arduino GND |

Point the two circular transducers towards the object being measured. Keep the
front of the sensor unobstructed.

## Buzzer

| Buzzer pin | Connection |
|---|---|
| Positive / long pin | Arduino D8 |
| Negative / short pin | Arduino GND |

Use a small active buzzer suitable for direct Arduino-pin drive. For a larger
buzzer, use a transistor driver instead of powering it from the digital pin.

## Status LED, optional

```text
Arduino D13 ---- 220 Ω resistor ---- LED anode (+)
LED cathode (-) ------------------- Arduino GND
```

Many Arduino Uno boards already have a built-in LED on D13.

## Optional DHT11 instead of LM35

| DHT11 pin | Connection |
|---|---|
| VCC | Arduino 5V |
| DATA | Arduino D2, with a 10 kΩ pull-up resistor to 5V |
| GND | Arduino GND |

Then set `USE_LM35` to `0` in `config.h` and install the DHT sensor library
by Adafruit.

## Common ground

Every sensor and the buzzer must share the Arduino GND. Most incorrect or
unstable readings in beginner circuits are caused by a missing common ground
or a loose breadboard connection.
