# Testing Checklist

## Before powering

- [ ] Arduino was disconnected while wiring.
- [ ] LM35 orientation and pin order are correct.
- [ ] LDR divider midpoint connects to A1.
- [ ] HC-SR04 Trig connects to D9 and Echo to D10.
- [ ] Buzzer positive connects to D8.
- [ ] Every component shares Arduino GND.
- [ ] No 5V wire is shorted directly to GND.

## Upload and serial log

- [ ] Correct board and COM port are selected.
- [ ] Sketch uploads without errors.
- [ ] Serial Monitor is set to 9600 baud.
- [ ] Startup banner and CSV header appear.
- [ ] A new reading appears approximately every second.
- [ ] Timestamp increases correctly.

## Sensor tests

- [ ] Touching/warming the LM35 slowly increases temperature.
- [ ] Moving a hand or book towards the HC-SR04 decreases distance.
- [ ] Covering the LDR decreases the light percentage.
- [ ] Shining a torch on the LDR increases the light percentage.
- [ ] Removing the object from HC-SR04 range eventually reports `NA` or a
      large distance.

## Alert tests

- [ ] Object within 20 cm produces `OBJECT_CLOSE` and a buzzer beep.
- [ ] Covering the LDR to 20% or below produces `LOW_LIGHT`.
- [ ] Temperature at or above 35 °C produces `HIGH_TEMP`.
- [ ] Status LED turns on during an alert.

## Serial command tests

- [ ] `h` displays help.
- [ ] `p` pauses logging.
- [ ] `r` resumes logging.
- [ ] `c` switches between CSV and human-readable output.
- [ ] `s` prints one immediate status reading.

## Simulation test

Set `SIMULATION_MODE` to `1` in `config.h`, upload again, and confirm that
changing values and alerts appear without sensors connected. Return it to `0`
for the final hardware demonstration.

Python checks:

```bash
python3 simulation/simulate_logger.py --seconds 30
python3 -m unittest discover -s tests -v
```
