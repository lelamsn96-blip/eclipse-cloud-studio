#!/usr/bin/env python3
"""Validate a task contract embedded in a GitHub issue body; never executes it."""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from typing import Any

from scripts.task_contract import validate_contract

EXPECTED_REPOSITORY = "lelamsn96-blip/eclipse-cloud-studio"


def extract_contract(body: str) -> tuple[dict[str, Any] | None, str | None]:
    decoder = json.JSONDecoder()
    matches: list[dict[str, Any]] = []
    for match in re.finditer(r"\{", body):
        try:
            value, _end = decoder.raw_decode(body[match.start():])
        except json.JSONDecodeError:
            continue
        if isinstance(value, dict) and "contract_version" in value:
            matches.append(value)
    if not matches:
        return None, "No task contract JSON was found. Generate one in the mobile dashboard and paste it into the Desired result field."
    if len(matches) > 1:
        return None, "More than one task contract was found. Keep exactly one contract JSON object in the issue."
    return matches[0], None


def build_report(body: str) -> tuple[str, bool]:
    contract, extraction_error = extract_contract(body)
    lines = ["## Task contract intake", ""]
    if extraction_error:
        lines += ["**Result:** No contract accepted.", "", extraction_error,
                  "", "The ordinary issue plan is informational only. No code was changed or executed."]
        return "\n".join(lines) + "\n", False

    errors = validate_contract(contract)
    target = contract.get("target")
    if not isinstance(target, dict):
        target = {}
    if target.get("repository") != EXPECTED_REPOSITORY:
        errors.append("target.repository must exactly match " + EXPECTED_REPOSITORY + ".")
    if target.get("base_branch") != "main":
        errors.append("target.base_branch must be main.")
    work_branch = target.get("working_branch", "")
    if isinstance(work_branch, str) and not work_branch.startswith("agent/"):
        errors.append("target.working_branch must start with agent/.")

    if errors:
        lines += ["**Result:** Contract rejected.", "", "Validation findings:"]
        lines.extend("- " + error for error in errors)
        lines += ["", "Edit the contract in the dashboard and submit a corrected issue. No code was changed or executed."]
        return "\n".join(lines) + "\n", False

    scope = contract["scope"]
    lines += [
        "**Result:** Contract structure accepted for review.",
        "",
        "- Task ID: " + str(contract["task_id"]),
        "- Target: " + EXPECTED_REPOSITORY + " (main)",
        "- Working branch suggestion: " + str(work_branch),
        "- Allowed paths: " + ", ".join(scope["allowed_paths"]),
        "- Excluded paths: " + (", ".join(scope["excluded_paths"]) or "None declared"),
        "- Acceptance checks: " + str(len(contract["acceptance_criteria"])),
        "- Budget: free only",
        "",
        "**Execution state:** Review only. This validation does not create a branch, modify files, authorize a coding agent, or run Unreal Engine.",
    ]
    return "\n".join(lines) + "\n", True


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--body-file", required=True, type=Path)
    parser.add_argument("--report", required=True, type=Path)
    args = parser.parse_args()
    body = args.body_file.read_text(encoding="utf-8")
    report, accepted = build_report(body)
    args.report.write_text(report, encoding="utf-8")
    print("Contract accepted for review." if accepted else "Contract not accepted.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
