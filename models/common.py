"""Shared helpers: data loading, alert intervals and the metrics from module 04."""

import csv
from pathlib import Path

import numpy as np

DATA_FILE = Path(__file__).parent / "data" / "synthetic-runs.csv"
RESULTS_FILE = Path(__file__).parent / "results" / "synthetic-results.md"
TOLERANCE_S = 10  # an alert up to this long after a fault ends still counts for it


def load_runs(path=DATA_FILE):
    """Return {run_id: {"split": str, "t", "volts", "amps", "watts", "label": arrays}}."""
    runs = {}
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            run = runs.setdefault(
                int(row["run_id"]),
                {"split": row["split"], "t": [], "volts": [], "amps": [], "watts": [], "label": []},
            )
            run["t"].append(float(row["t"]))
            for key in ("volts", "amps", "watts"):
                run[key].append(float(row[key]))
            run["label"].append(int(row["label"]))
    for run in runs.values():
        for key in ("t", "volts", "amps", "watts", "label"):
            run[key] = np.array(run[key])
    return runs


def intervals(flags, t):
    """Turn a boolean array into a list of (start_time, end_time) of True stretches."""
    out, start = [], None
    for i, flag in enumerate(flags):
        if flag and start is None:
            start = i
        if not flag and start is not None:
            out.append((t[start], t[i - 1]))
            start = None
    if start is not None:
        out.append((t[start], t[-1]))
    return out


def score(faults, alerts, hours):
    """Recall, precision, false alarms per hour and mean detection delay.

    A fault is caught if an alert overlaps it (or starts up to TOLERANCE_S after it
    ends). An alert is real if it overlaps a fault in the same way, otherwise it is a
    false alarm. Delay is the time from fault start to the first alert on it.
    """

    def overlaps(alert, fault):
        return alert[0] <= fault[1] + TOLERANCE_S and alert[1] >= fault[0]

    caught, delays = 0, []
    for fault in faults:
        hits = [a for a in alerts if overlaps(a, fault)]
        if hits:
            caught += 1
            delays.append(max(0.0, min(a[0] for a in hits) - fault[0]))
    real = sum(1 for a in alerts if any(overlaps(a, f) for f in faults))
    false_alarms = len(alerts) - real
    return {
        "faults": len(faults),
        "caught": caught,
        "alerts": len(alerts),
        "false_alarms": false_alarms,
        "recall": caught / len(faults) if faults else float("nan"),
        "precision": real / len(alerts) if alerts else float("nan"),
        "false_alarms_per_hour": false_alarms / hours,
        "mean_delay_s": float(np.mean(delays)) if delays else float("nan"),
    }
