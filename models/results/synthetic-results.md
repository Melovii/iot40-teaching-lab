# Results on SYNTHETIC data

These numbers come from `generate_synthetic_data.py` (seed 42), a simulation.
They are not measurements of real equipment. They show how the metrics work.

Test data: 5 runs, 2.5 hours, 12 injected faults.

| Detector | Recall | Precision | False alarms / hour | Mean delay (s) |
| -------- | ------ | --------- | ------------------- | -------------- |
| Rolling z-score | 67% (8/12) | 100% (16/16) | 0.00 | 2.0 |
| Isolation forest | 100% (12/12) | 93% (28/30) | 0.80 | 0.8 |
