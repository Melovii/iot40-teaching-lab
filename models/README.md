# Models

Anomaly detection on the load's voltage, current and power. Two detectors are compared on the same runs. Used in [module 04](../modules/04-end-to-end-iot/README.md).

## Status

All results here come from **synthetic data**: a seeded simulation, not measurements of real equipment. It lets you run the detectors and learn the metrics now. Real bench runs replace it later.

## Quick start

Python 3.10 or newer.

```bash
cd models
python -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
python generate_synthetic_data.py   # writes data/synthetic-runs.csv
python evaluate.py                  # prints the table, writes results/synthetic-results.md
python -m unittest -v               # 5 tests
```

## Workflow

collect, label, train, validate, deploy, monitor.

1. Collect: runs of the load under normal operation, and runs with injected faults.
2. Label: write down which stretches were normal and which had a fault. Labels come from the run notes, not from the model.
3. Train: fit on normal data only.
4. Validate: test on runs that were not used to fit.
5. Deploy: the rule on the board, the model on the laptop.
6. Monitor: normal drifts with temperature, ageing and supply.

## Detectors

**Rolling z-score** ([zscore.py](zscore.py)): keeps the last 60 readings of power, scores each new one as z = (x - mean) / spread and alerts when |z| is above 3 for 3 readings in a row. Light enough for the ESP32-S3.

**Isolation forest** ([isolation_forest.py](isolation_forest.py)): windows of 10 readings are summarised as mean, spread, peak-to-peak and slope of volts, amps and watts. The forest is fitted on normal training windows only. A window is flagged when its score is below the 0.1 % quantile of the training scores. It looks at all three signals together, and it cannot say why something is abnormal.

## Data

[data/synthetic-runs.csv](data/synthetic-runs.csv) (seed 42): 9 runs of 1800 s at 1 Hz. Runs 1 to 4 are normal and used for fitting. Runs 5 to 8 each hold three injected faults of 60 s (a resistor added in parallel, the load removed, a noise burst). Run 9 is normal. Columns: `run_id, split, t, volts, amps, watts, label, fault_type`.

## Results (synthetic)

[results/synthetic-results.md](results/synthetic-results.md), 12 injected faults over 2.5 hours of test data:

| Detector | Recall | Precision | False alarms / hour | Mean delay (s) |
| -------- | ------ | --------- | ------------------- | -------------- |
| Rolling z-score | 67% (8/12) | 100% (16/16) | 0.00 | 2.0 |
| Isolation forest | 100% (12/12) | 93% (28/30) | 0.80 | 0.8 |

How the metrics are counted: a fault is caught if an alert overlaps it, or starts up to 10 s after it ends. An alert that overlaps no fault is a false alarm. Delay is the time from fault start to the first alert. These numbers describe the simulation, and the detectors were tuned by hand, not optimised.

## Limits

- Synthetic data: results do not carry over to real equipment.
- Real faults will be injected on a bench, not collected from real machines.
- Low-voltage DC readings say little about mains behaviour.
