"""Generate SYNTHETIC sensor runs for the anomaly-detection exercises.

This is NOT measured data. It is a seeded simulation of a 12 V DC load (about 0.4 A)
sampled at 1 Hz, with three kinds of injected fault. It exists so the detectors and
the metrics can be run and understood before real bench data is recorded.

Run:  python generate_synthetic_data.py
"""

import csv

import numpy as np

from common import DATA_FILE

SEED = 42
RUN_LENGTH_S = 1800
FAULT_LENGTH_S = 60
FAULT_STARTS_S = (400, 900, 1400)
FAULT_TYPES = ("parallel_resistor", "load_removed", "noise_burst")
# (run_id, split, with_faults)
RUNS = [(1, "train", False), (2, "train", False), (3, "train", False), (4, "train", False),
        (5, "test", True), (6, "test", True), (7, "test", True), (8, "test", True),
        (9, "test", False)]


def simulate(rng, with_faults):
    t = np.arange(RUN_LENGTH_S, dtype=float)
    wander = 0.01 * np.sin(2 * np.pi * t / 600.0 + rng.uniform(0, 2 * np.pi))
    amps = 0.40 + wander + rng.normal(0, 0.008, t.size)
    label = np.zeros(t.size, dtype=int)
    fault_type = np.array([""] * t.size, dtype=object)
    if with_faults:
        order = rng.permutation(len(FAULT_TYPES))
        for start, k in zip(FAULT_STARTS_S, order):
            s = start + int(rng.integers(-30, 31))
            sl = slice(s, s + FAULT_LENGTH_S)
            kind = FAULT_TYPES[k]
            if kind == "parallel_resistor":
                amps[sl] += 0.35  # a 34 ohm resistor added in parallel at 12 V
            elif kind == "load_removed":
                amps[sl] *= 0.05
            else:
                amps[sl] += rng.normal(0, 0.05, FAULT_LENGTH_S)
            label[sl] = 1
            fault_type[sl] = kind
    volts = 12.0 - 0.1 * (amps - 0.40) + rng.normal(0, 0.03, t.size)
    return t, volts, amps, volts * amps, label, fault_type


def main():
    rng = np.random.default_rng(SEED)
    DATA_FILE.parent.mkdir(parents=True, exist_ok=True)
    with open(DATA_FILE, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["run_id", "split", "t", "volts", "amps", "watts", "label", "fault_type"])
        for run_id, split, with_faults in RUNS:
            t, v, a, p, label, kind = simulate(rng, with_faults)
            for i in range(t.size):
                w.writerow([run_id, split, int(t[i]), f"{v[i]:.3f}", f"{a[i]:.4f}",
                            f"{p[i]:.3f}", label[i], kind[i]])
    print(f"wrote {DATA_FILE}")


if __name__ == "__main__":
    main()
