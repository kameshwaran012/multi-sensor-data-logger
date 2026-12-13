#!/usr/bin/env python3
"""Generate a demonstration CSV log without physical hardware.

This mirrors the Arduino firmware thresholds and CSV format so the project can
be demonstrated and tested before the circuit is connected.
"""

import argparse
import csv
import math
import sys


TEMP_ALERT_C = 35.0
DISTANCE_ALERT_CM = 20.0
LOW_LIGHT_ALERT_PERCENT = 20.0


def simulated_reading(second: int) -> dict:
    temperature = 29.0 + 7.0 * math.sin(second / 7.0)
    humidity = 55.0 + 8.0 * math.sin(second / 9.0)
    distance = 55.0 + 42.0 * math.sin(second / 5.0)
    light = max(0.0, min(100.0, 55.0 + 45.0 * math.sin(second / 11.0)))

    alerts = []
    if temperature >= TEMP_ALERT_C:
        alerts.append("HIGH_TEMP")
    if distance <= DISTANCE_ALERT_CM:
        alerts.append("OBJECT_CLOSE")
    if light <= LOW_LIGHT_ALERT_PERCENT:
        alerts.append("LOW_LIGHT")

    hours, remainder = divmod(second, 3600)
    minutes, seconds = divmod(remainder, 60)

    return {
        "sample": second + 1,
        "timestamp_uptime": f"{hours:02d}:{minutes:02d}:{seconds:02d}",
        "timestamp_ms": second * 1000,
        "temperature_c": round(temperature, 2),
        "humidity_percent": round(humidity, 1),
        "distance_cm": round(distance, 1),
        "light_percent": round(light, 1),
        "alerts": "|".join(alerts) if alerts else "NONE",
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seconds", type=int, default=30,
                        help="number of one-second samples to generate")
    parser.add_argument("--output", default="-",
                        help="CSV output path, or - for standard output")
    args = parser.parse_args()

    if args.seconds <= 0:
        parser.error("--seconds must be greater than zero")

    rows = [simulated_reading(second) for second in range(args.seconds)]
    fieldnames = list(rows[0].keys())

    if args.output == "-":
        writer = csv.DictWriter(sys.stdout, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)
    else:
        with open(args.output, "w", newline="", encoding="utf-8") as file:
            writer = csv.DictWriter(file, fieldnames=fieldnames)
            writer.writeheader()
            writer.writerows(rows)
        print(f"Wrote {len(rows)} samples to {args.output}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
