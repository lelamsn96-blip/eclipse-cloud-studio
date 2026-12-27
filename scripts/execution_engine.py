#!/usr/bin/env python3
"""Build a review-only execution manifest. Never runs commands or edits project files."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any

EXPECTED_REPOSITORY = "lelamsn96-blip/eclipse-cloud-studio"
EXPECTED_BASE_BRANCH = "main"


def assess_execution(
    contract: object,
    *,
    approval_granted: bool = False,
    agent_enabled: bool = False,
    background_execution: bool = False,
    runner_enabled: bool = False,
) -> dict[str, Any]:
    """Return a deterministic dry-run assessment; dispatch is deliberately impossible."""
    findings: list[str] = []
    if not isinstance(contract, dict):
        findings.append("A task contract object is required.")
        contract = {}

    target = contract.get("target")
    if not isinstance(target, dict):
        findings.append("Contract target is missing or invalid.")
        target = {}

    if target.get("repository") != EXPECTED_REPOSITORY:
        findings.append("Target repository is not the ECLIPSE CLOUD STUDIO repository.")
    if target.get("base_branch") != EXPECTED_BASE_BRANCH:
        findings.append("Base branch must be main.")
    working_branch = target.get("working_branch")
    if not isinstance(working_branch, str) or not working_branch.startswith("agent/"):
        findings.append("A dedicated agent/ working branch is required.")

    constraints = contract.get("constraints")
    if not isinstance(constraints, dict):
        findings.append("Contract constraints are missing or invalid.")
        constraints = {}
    if constraints.get("budget_mode") != "free_only":
        findings.append("Only free_only budget mode is permitted.")
    for key in ("network_access", "secrets_access", "shell_commands",
                "paid_services", "destructive_actions", "public_release"):
        if constraints.get(key) is not False:
            findings.append(f"Constraint {key} must remain false.")

    scope = contract.get("scope")
    if not isinstance(scope, dict) or not isinstance(scope.get("allowed_paths"), list) or not scope["allowed_paths"]:
        findings.append("A non-empty allowed_paths scope is required.")

    if not approval_granted:
        findings.append("Explicit human approval has not been granted.")
    if not agent_enabled:
        findings.append("No compliant background coding agent is configured.")
    if not background_execution:
        findings.append("Background execution is disabled.")
    if not runner_enabled:
        findings.append("No approved cloud runner is configured.")

    return {
        "manifest_version": "1.0",
        "task_id": contract.get("task_id", "UNKNOWN"),
        "mode": "dry_run_only",
        "target_repository": EXPECTED_REPOSITORY,
        "base_branch": EXPECTED_BASE_BRANCH,
        "working_branch": working_branch if isinstance(working_branch, str) else None,
        "allowed_paths": scope.get("allowed_paths", []) if isinstance(scope, dict) else [],
        "status": "blocked" if findings else "eligible_for_manual_review",
        "dispatch_allowed": False,
        "actions_performed": [],
        "findings": findings,
        "safety_note": "Assessment only. No branch was created, no files were changed, no commands were run, and no Unreal build was started."
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("contract", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    contract = json.loads(args.contract.read_text(encoding="utf-8"))
    manifest = assess_execution(contract)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\\n", encoding="utf-8")
    print(json.dumps(manifest, indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
