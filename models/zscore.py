"""Detector 1: rolling z-score (light enough to run on the ESP32-S3).

Keep the last N readings, score the new one as z = (x - mean) / spread, and alert
when |z| stays above the limit for `persistence` readings in a row.
"""

import numpy as np


def rolling_zscore_alerts(x, window=60, threshold=3.0, persistence=3, min_std=1e-3):
    """Return a boolean array: True where the detector is in the alert state."""
    x = np.asarray(x, dtype=float)
    flags = np.zeros(x.size, dtype=bool)
    streak = 0
    for i in range(window, x.size):
        recent = x[i - window:i]
        z = (x[i] - recent.mean()) / max(recent.std(), min_std)
        streak = streak + 1 if abs(z) > threshold else 0
        flags[i] = streak >= persistence
    return flags
