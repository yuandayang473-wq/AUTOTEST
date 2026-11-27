"""Export power_read measurements from a log file to an Excel workbook."""

from __future__ import annotations

import argparse
import re
from pathlib import Path
from typing import Any

from openpyxl import Workbook
from openpyxl.styles import Alignment, Border, Font, Side


HEADERS = [
    "temp",
    "VDD(V)",
    "VDDA(V)",
    "VDDA125(V)",
    "VDD18(V)",
    "VDDA18(V)",
    "IDD(A)",
    "IDDA(A)",
    "IDDA125(A)",
    "IDD18(A)",
    "IDDA18(A)",
    "Power(W)",
]
REQUIRED_FIELDS = frozenset(
    {
        "temp",
        "vdd",
        "vdda",
        "vdda125",
        "vdd18",
        "vdda18",
        "idd",
        "idda",
        "idda125",
        "idd18",
        "idda18",
        "power",
    }
)
NUMBER = r"[-+]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?"
TEMP_PATTERN = re.compile(rf"\bMax\s+TS\s+({NUMBER})", re.IGNORECASE)
POWER_READ_PATTERN = re.compile(r"\bpower_read\b", re.IGNORECASE)
LOOP_A_PATTERN = re.compile(
    rf"\bLOOP\s+A\s+voltage\s*=\s*({NUMBER})\s*V,\s*current\s*=\s*({NUMBER})\s*A",
    re.IGNORECASE,
)
LOOP_B_PATTERN = re.compile(
    rf"\bLOOP\s+B\s+voltage\s*=\s*({NUMBER})\s*V,\s*current\s*=\s*({NUMBER})\s*A",
    re.IGNORECASE,
)
CHANNEL_PATTERN = re.compile(
    rf"\bina3221\s+CH([123])\s+voltage\s*=\s*({NUMBER})\s*V,\s*current\s*=\s*({NUMBER})\s*A",
    re.IGNORECASE,
)
TOTAL_POWER_PATTERN = re.compile(rf"\btotal_power\s*=\s*({NUMBER})\s*W", re.IGNORECASE)


def _new_measurement(temp: float | None, line_number: int) -> dict[str, Any]:
    return {"temp": temp, "_start_line": line_number}


def parse_power_readings(log_text: str) -> list[dict[str, float]]:
    """Parse complete power_read blocks and return them sorted by total power."""
    latest_temp: float | None = None
    current: dict[str, Any] | None = None
    rows: list[dict[str, float]] = []

    for line_number, line in enumerate(log_text.splitlines(), start=1):
        temp_match = TEMP_PATTERN.search(line)
        if temp_match:
            latest_temp = float(temp_match.group(1))

        if POWER_READ_PATTERN.search(line):
            current = _new_measurement(latest_temp, line_number)
            continue

        if current is None:
            continue

        loop_a_match = LOOP_A_PATTERN.search(line)
        if loop_a_match:
            current.update(vdda=float(loop_a_match.group(1)), idda=float(loop_a_match.group(2)))
            continue

        loop_b_match = LOOP_B_PATTERN.search(line)
        if loop_b_match:
            current.update(vdd=float(loop_b_match.group(1)), idd=float(loop_b_match.group(2)))
            continue

        channel_match = CHANNEL_PATTERN.search(line)
        if channel_match:
            channel, voltage, current_value = channel_match.groups()
            field_names = {
                "1": ("vdd18", "idd18"),
                "2": ("vdda18", "idda18"),
                "3": ("vdda125", "idda125"),
            }
            voltage_field, current_field = field_names[channel]
            current.update(**{voltage_field: float(voltage), current_field: float(current_value)})
            continue

        total_power_match = TOTAL_POWER_PATTERN.search(line)
        if total_power_match:
            current["power"] = float(total_power_match.group(1))
            missing_fields = REQUIRED_FIELDS.difference(current)
            if missing_fields:
                missing = ", ".join(sorted(missing_fields))
                raise ValueError(
                    f"power_read block starting at line {current['_start_line']} is incomplete: {missing}"
                )
            rows.append({field: current[field] for field in REQUIRED_FIELDS})
            current = None

    if not rows:
        raise ValueError("No complete power_read blocks were found in the log file.")

    return sorted(rows, key=lambda row: row["power"])


def write_excel(rows: list[dict[str, float]], output_path: Path) -> None:
    """Write parsed readings to an Excel file using the requested column order."""
    workbook = Workbook()
    worksheet = workbook.active
    worksheet.title = "Power Readings"
    worksheet.append(HEADERS)

    for row in rows:
        worksheet.append(
            [
                row["temp"],
                row["vdd"],
                row["vdda"],
                row["vdda125"],
                row["vdd18"],
                row["vdda18"],
                row["idd"],
                row["idda"],
                row["idda125"],
                row["idd18"],
                row["idda18"],
                row["power"],
            ]
        )

    border = Border(
        left=Side(style="thin"),
        right=Side(style="thin"),
        top=Side(style="thin"),
        bottom=Side(style="thin"),
    )
    for column in worksheet.iter_cols():
        worksheet.column_dimensions[column[0].column_letter].width = 14
        for cell in column:
            cell.border = border
            cell.alignment = Alignment(horizontal="center")
            if cell.row == 1:
                cell.font = Font(bold=True)

    workbook.save(output_path)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Extract power_read blocks from a .log file into a sorted Excel file."
    )
    parser.add_argument("input_log", type=Path, help="Path to the input .log file")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="Path to the output .xlsx file (default: input file name with .xlsx extension)",
    )
    args = parser.parse_args()

    output_path = args.output or args.input_log.with_suffix(".xlsx")
    rows = parse_power_readings(args.input_log.read_text(encoding="utf-8", errors="replace"))
    write_excel(rows, output_path)
    print(f"Exported {len(rows)} row(s) to {output_path}")


if __name__ == "__main__":
    main()
