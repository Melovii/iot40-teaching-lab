"""Detector 2: isolation forest on window features (runs on the laptop).

Windows of volts, amps and watts are summarised as mean, spread, peak-to-peak and
slope. The forest is fitted on NORMAL training windows only. A window is flagged when
its score falls below a threshold taken from the training scores.
"""

import numpy as np
from sklearn.ensemble import IsolationForest

WINDOW = 10   # samples per window
STRIDE = 5    # samples between window starts


def window_features(run):
    """Return (features, end_index) for every window of a run."""
    feats, ends = [], []
    for start in range(0, len(run["t"]) - WINDOW + 1, STRIDE):
        row = []
        for key in ("volts", "amps", "watts"):
            w = run[key][start:start + WINDOW]
            row += [w.mean(), w.std(), w.max() - w.min(), (w[-1] - w[0]) / WINDOW]
        feats.append(row)
        ends.append(start + WINDOW - 1)
    return np.array(feats), np.array(ends)


def fit(train_runs, quantile=0.001, seed=42):
    """Fit on normal runs. Returns (model, threshold)."""
    x = np.vstack([window_features(r)[0] for r in train_runs])
    model = IsolationForest(n_estimators=100, random_state=seed).fit(x)
    threshold = float(np.quantile(model.decision_function(x), quantile))
    return model, threshold


def alerts(run, model, threshold):
    """Return a boolean array per sample: True inside windows scored as abnormal."""
    x, ends = window_features(run)
    flagged = model.decision_function(x) < threshold
    flags = np.zeros(len(run["t"]), dtype=bool)
    for end, bad in zip(ends, flagged):
        if bad:
            flags[end - STRIDE + 1:end + 1] = True
    return flags
