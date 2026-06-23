from __future__ import annotations

import csv
from pathlib import Path


def write_sample(path: Path, sensor1: str, sensor2: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["sensor1", "sensor2"])
        writer.writerow([sensor1, sensor2])


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    source = root / "data" / "edge-impulse-tabular-demo.csv"
    output_root = root / "data" / "edge-impulse-upload-samples"

    if output_root.exists():
        for path in sorted(output_root.rglob("*"), reverse=True):
            if path.is_file():
                path.unlink()
            elif path.is_dir():
                path.rmdir()

    rows_by_label: dict[str, list[tuple[str, str]]] = {}

    with source.open("r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            label = row["label"].strip()
            rows_by_label.setdefault(label, []).append(
                (row["sensor1"].strip(), row["sensor2"].strip())
            )

    for label, rows in rows_by_label.items():
        train_cutoff = max(1, int(len(rows) * 0.8))
        for index, (sensor1, sensor2) in enumerate(rows[:train_cutoff], start=1):
            write_sample(
                output_root / "training" / f"{label}.{index:03d}.csv",
                sensor1,
                sensor2,
            )
        for index, (sensor1, sensor2) in enumerate(rows[train_cutoff:], start=1):
            write_sample(
                output_root / "testing" / f"{label}.{index:03d}.csv",
                sensor1,
                sensor2,
            )

    print(f"Wrote split sample files to: {output_root}")


if __name__ == "__main__":
    main()
