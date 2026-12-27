#!/usr/bin/env python3
"""Validate future agent adapter configuration; never contacts a provider."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any

REQUIRED_DISABLED = {
    "enabled": False,
    "background_execution": False,
    "repository_write_access": False,
    "network_access": False,
    "shell_execution": False,
}


def inspect_adapter(config: object) -> dict[str, Any]:
    findings: list[str] = []
    if not isinstance(config, dict):
        config = {}
        findings.append("Adapter configuration must be a JSON object.")
    if config.get("schema_version") != 1:
        findings.append("Unsupported adapter configuration schema.")
    for key, required in REQUIRED_DISABLED.items():
        if config.get(key) is not required:
            findings.append(f"{key} must remain disabled in this adapter scaffold.")
    if config.get("budget_mode") != "free_only":
        findings.append("Only free_only budget mode is permitted.")
    if config.get("status") != "disconnected":
        findings.append("Provider status must remain disconnected until a verified integration exists.")
    if config.get("endpoint_configured") is not False:
        findings.append("No provider endpoint may be configured in this scaffold.")
    if config.get("credential_reference_configured") is not False:
        findings.append("No provider credential reference may be configured in this scaffold.")
    if config.get("provider_id") is not None:
        findings.append("No provider may be selected in this scaffold.")
    return {
        "adapter": "provider_neutral_agent_adapter",
        "status": "valid_disconnected_scaffold" if not findings else "invalid",
        "connected": False,
        "can_generate_code": False,
        "can_write_repository": False,
        "can_run_commands": False,
        "can_start_unreal": False,
        "findings": findings,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("config", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    config = json.loads(args.config.read_text(encoding="utf-8"))
    report = inspect_adapter(config)
    rendered = json.dumps(report, indent=2, ensure_ascii=False)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(rendered + "\n", encoding="utf-8")
    print(rendered)
    return 0 if report["status"] == "valid_disconnected_scaffold" else 1


if __name__ == "__main__":
    raise SystemExit(main())
