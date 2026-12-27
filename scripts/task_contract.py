#!/usr/bin/env python3
"""Validate a bounded, review-first task contract. This module never executes tasks."""
from __future__ import annotations

import argparse
import json
from pathlib import Path, PurePosixPath

REQUIRED_KEYS = {
    "contract_version", "task_id", "title", "objective", "target",
    "scope", "acceptance_criteria", "constraints",
}
TARGET_KEYS = {"repository", "base_branch", "working_branch"}
SCOPE_KEYS = {"allowed_paths", "excluded_paths"}
CONSTRAINT_KEYS = {
    "budget_mode", "network_access", "secrets_access", "shell_commands",
    "paid_services", "destructive_actions", "public_release",
}
PROTECTED_PREFIXES = (".git/", ".github/workflows/",)
MAX_TEXT = 4000
MAX_ITEMS = 30


def _is_text(value: object, limit: int = MAX_TEXT) -> bool:
    return isinstance(value, str) and 0 < len(value.strip()) <= limit


def _valid_path_pattern(value: object, allow_protected: bool = False) -> bool:
    if not _is_text(value, 240):
        return False
    path = str(value).replace("\\", "/")
    parsed = PurePosixPath(path)
    if parsed.is_absolute() or path.startswith("/") or any(part in {"", ".", ".."} for part in path.split("/")):
        return False
    if not allow_protected and any(path.startswith(prefix) for prefix in PROTECTED_PREFIXES):
        return False
    return True


def validate_contract(data: object) -> list[str]:
    errors: list[str] = []
    if not isinstance(data, dict):
        return ["Contract root must be a JSON object."]
    extra = set(data) - REQUIRED_KEYS
    missing = REQUIRED_KEYS - set(data)
    if missing:
        errors.append("Missing keys: " + ", ".join(sorted(missing)))
    if extra:
        errors.append("Unexpected keys: " + ", ".join(sorted(extra)))

    if data.get("contract_version") != "1.0":
        errors.append("contract_version must be '1.0'.")
    for key in ("task_id", "title", "objective"):
        if not _is_text(data.get(key)):
            errors.append(f"{key} must be a non-empty string (max {MAX_TEXT} characters).")

    target = data.get("target")
    if not isinstance(target, dict) or set(target) != TARGET_KEYS:
        errors.append("target must contain exactly repository, base_branch, and working_branch.")
    else:
        for key in TARGET_KEYS:
            if not _is_text(target.get(key), 200):
                errors.append(f"target.{key} must be a non-empty string.")
        base = target.get("base_branch", "")
        work = target.get("working_branch", "")
        if isinstance(base, str) and isinstance(work, str) and base == work:
            errors.append("working_branch must differ from base_branch.")

    scope = data.get("scope")
    if not isinstance(scope, dict) or set(scope) != SCOPE_KEYS:
        errors.append("scope must contain exactly allowed_paths and excluded_paths.")
    else:
        for key in SCOPE_KEYS:
            values = scope.get(key)
            if not isinstance(values, list) or len(values) > MAX_ITEMS:
                errors.append(f"scope.{key} must be a list with at most {MAX_ITEMS} entries.")
                continue
            if any(not _valid_path_pattern(item, allow_protected=(key == "excluded_paths")) for item in values):
                errors.append(f"scope.{key} contains an invalid or protected path pattern.")
        allowed = scope.get("allowed_paths", [])
        excluded = scope.get("excluded_paths", [])
        if isinstance(allowed, list) and not allowed:
            errors.append("scope.allowed_paths must not be empty.")
        if isinstance(allowed, list) and isinstance(excluded, list):
            overlap = set(allowed) & set(excluded)
            if overlap:
                errors.append("A path cannot be both allowed and excluded: " + ", ".join(sorted(overlap)))

    criteria = data.get("acceptance_criteria")
    if not isinstance(criteria, list) or not 1 <= len(criteria) <= MAX_ITEMS:
        errors.append(f"acceptance_criteria must contain 1 to {MAX_ITEMS} entries.")
    elif any(not _is_text(item, 500) for item in criteria):
        errors.append("Every acceptance criterion must be a non-empty string of at most 500 characters.")

    constraints = data.get("constraints")
    if not isinstance(constraints, dict) or set(constraints) != CONSTRAINT_KEYS:
        errors.append("constraints must contain exactly the required safety keys.")
    else:
        if constraints.get("budget_mode") != "free_only":
            errors.append("budget_mode must be 'free_only'.")
        for key in CONSTRAINT_KEYS - {"budget_mode"}:
            if constraints.get(key) is not False:
                errors.append(f"constraints.{key} must be false; approval gates remain outside the task contract.")

    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("contract", type=Path, help="Path to a task contract JSON file")
    args = parser.parse_args()
    try:
        data = json.loads(args.contract.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        parser.error(f"cannot read valid JSON: {exc}")
    errors = validate_contract(data)
    if errors:
        for error in errors:
            print(f"ERROR: {error}")
        return 1
    print("Task contract is valid. Validation only; no task was executed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
