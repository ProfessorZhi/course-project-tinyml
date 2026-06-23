from __future__ import annotations

import csv
import random
from pathlib import Path


def main() -> None:
    random.seed(47)

    output_dir = Path(__file__).resolve().parents[1] / "data"
    output_dir.mkdir(parents=True, exist_ok=True)
    output_path = output_dir / "edge-impulse-tabular-demo.csv"

    rows: list[list[object]] = [["sensor1", "sensor2", "label"]]

    for _ in range(120):
        sensor1 = max(0, min(1023, int(random.gauss(260, 90))))
        sensor2 = max(0, min(1023, int(random.gauss(240, 85))))
        rows.append([sensor1, sensor2, "idle"])

    for _ in range(120):
        sensor1 = max(0, min(1023, int(random.gauss(760, 80))))
        sensor2 = max(0, min(1023, int(random.gauss(800, 75))))
        rows.append([sensor1, sensor2, "trigger"])

    with output_path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerows(rows)

    print(f"Wrote demo dataset to: {output_path}")
    print("Upload this CSV through Edge Impulse CSV Wizard as tabular data.")


if __name__ == "__main__":
    main()
