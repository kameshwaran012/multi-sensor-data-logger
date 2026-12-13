import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "simulation"))

from simulate_logger import simulated_reading


class SimulatedLoggerTests(unittest.TestCase):
    def test_first_sample_format(self):
        row = simulated_reading(0)
        self.assertEqual(row["sample"], 1)
        self.assertEqual(row["timestamp_uptime"], "00:00:00")
        self.assertEqual(row["timestamp_ms"], 0)
        self.assertIn("alerts", row)

    def test_alerts_are_generated(self):
        rows = [simulated_reading(second) for second in range(120)]
        alerts = {row["alerts"] for row in rows}
        self.assertTrue(any("HIGH_TEMP" in alert for alert in alerts))
        self.assertTrue(any("OBJECT_CLOSE" in alert for alert in alerts))
        self.assertTrue(any("LOW_LIGHT" in alert for alert in alerts))

    def test_light_is_a_percentage(self):
        for second in range(120):
            light = simulated_reading(second)["light_percent"]
            self.assertGreaterEqual(light, 0)
            self.assertLessEqual(light, 100)


if __name__ == "__main__":
    unittest.main()
