"""Checks for the detectors and the metrics. Run:  python -m unittest -v"""

import unittest

import numpy as np

from common import intervals, score
from zscore import rolling_zscore_alerts


class TestZScore(unittest.TestCase):
    def test_quiet_signal_raises_no_alert(self):
        x = np.random.default_rng(0).normal(5.0, 0.1, 500)
        self.assertFalse(rolling_zscore_alerts(x).any())

    def test_step_is_caught(self):
        x = np.random.default_rng(1).normal(5.0, 0.1, 500)
        x[300:340] += 3.0
        flags = rolling_zscore_alerts(x)
        self.assertTrue(flags[300:340].any())

    def test_single_spike_needs_persistence(self):
        x = np.random.default_rng(2).normal(5.0, 0.1, 500)
        x[300] += 3.0
        self.assertFalse(rolling_zscore_alerts(x, persistence=3).any())


class TestMetrics(unittest.TestCase):
    def test_intervals(self):
        t = np.arange(8.0)
        flags = np.array([0, 1, 1, 0, 0, 1, 0, 1], dtype=bool)
        self.assertEqual(intervals(flags, t), [(1.0, 2.0), (5.0, 5.0), (7.0, 7.0)])

    def test_worked_example_from_slides(self):
        # Module 04: 20 faults, 17 caught, 5 false alarms in 10 hours.
        faults = [(i * 1000.0, i * 1000.0 + 60) for i in range(20)]
        alerts = [(f[0] + 5, f[0] + 20) for f in faults[:17]]
        alerts += [(i * 1000.0 + 500, i * 1000.0 + 510) for i in range(5)]
        s = score(faults, alerts, hours=10)
        self.assertAlmostEqual(s["recall"], 0.85)
        self.assertAlmostEqual(s["precision"], 17 / 22)
        self.assertAlmostEqual(s["false_alarms_per_hour"], 0.5)


if __name__ == "__main__":
    unittest.main()
