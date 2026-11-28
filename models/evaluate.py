"""Run both detectors on the SYNTHETIC test runs and print the metrics table.

Run:  python evaluate.py
Writes results/synthetic-results.md. The numbers describe the simulation only.
"""

import numpy as np

import isolation_forest as iforest
from common import RESULTS_FILE, intervals, load_runs, score
from zscore import rolling_zscore_alerts


def main():
    runs = load_runs()
    train = [r for r in runs.values() if r["split"] == "train"]
    test = [r for r in runs.values() if r["split"] == "test"]
    model, threshold = iforest.fit(train)
    hours = sum(len(r["t"]) for r in test) / 3600.0

    rows = {}
    for name in ("Rolling z-score", "Isolation forest"):
        totals = {"faults": 0, "caught": 0, "alerts": 0, "false_alarms": 0, "delays": []}
        for run in test:
            faults = intervals(run["label"] == 1, run["t"])
            if name == "Rolling z-score":
                flags = rolling_zscore_alerts(run["watts"])
            else:
                flags = iforest.alerts(run, model, threshold)
            alerts = intervals(flags, run["t"])
            s = score(faults, alerts, hours=1.0)
            totals["faults"] += s["faults"]
            totals["caught"] += s["caught"]
            totals["alerts"] += s["alerts"]
            totals["false_alarms"] += s["false_alarms"]
            if not np.isnan(s["mean_delay_s"]):
                totals["delays"] += [s["mean_delay_s"]] * s["caught"]
        rows[name] = totals

    lines = [
        "# Results on SYNTHETIC data",
        "",
        "These numbers come from `generate_synthetic_data.py` (seed 42), a simulation.",
        "They are not measurements of real equipment. They show how the metrics work.",
        "",
        f"Test data: {len(test)} runs, {hours:.1f} hours, "
        f"{rows['Rolling z-score']['faults']} injected faults.",
        "",
        "| Detector | Recall | Precision | False alarms / hour | Mean delay (s) |",
        "| -------- | ------ | --------- | ------------------- | -------------- |",
    ]
    for name, t in rows.items():
        recall = t["caught"] / t["faults"]
        real = t["alerts"] - t["false_alarms"]
        precision = real / t["alerts"] if t["alerts"] else float("nan")
        delay = float(np.mean(t["delays"])) if t["delays"] else float("nan")
        lines.append(f"| {name} | {recall:.0%} ({t['caught']}/{t['faults']}) | "
                     f"{precision:.0%} ({real}/{t['alerts']}) | "
                     f"{t['false_alarms'] / hours:.2f} | {delay:.1f} |")
    text = "\n".join(lines) + "\n"
    RESULTS_FILE.parent.mkdir(parents=True, exist_ok=True)
    RESULTS_FILE.write_text(text)
    print(text)


if __name__ == "__main__":
    main()
