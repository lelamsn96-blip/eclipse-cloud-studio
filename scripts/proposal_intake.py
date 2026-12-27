#!/usr/bin/env python3
"""Validate an agent-proposed change manifest for review; never apply patches."""
from __future__ import annotations
import argparse
import fnmatch
import json
import re
from pathlib import Path, PurePosixPath
from typing import Any

EXPECTED_REPOSITORY = "lelamsn96-blip/eclipse-cloud-studio"
MAX_FILES = 100
MAX_DIFF_BYTES = 131072
MAX_EVIDENCE = 30
PROTECTED_PREFIXES = (".git/", ".github/workflows/")
PROTECTED_EXACT = {"config/agent-provider.json", "tasks/execution-status.json"}
SECRET_PATTERNS = (
    re.compile(r"(?i)(api[_-]?key|access[_-]?token|client[_-]?secret|password)\s*[:=]\s*[^\s]{8,}"),
    re.compile(r"-----BEGIN (?:RSA |EC |OPENSSH )?PRIVATE KEY-----"),
)

def _safe_path(value: object) -> bool:
    if not isinstance(value, str) or not value or len(value) > 240:
        return False
    path = value.replace("\\", "/")
    parts = path.split("/")
    return not (path.startswith("/") or PurePosixPath(path).is_absolute()
                or any(part in {"", ".", ".."} for part in parts)
                or "\x00" in path)

def _matches(path: str, patterns: list[str]) -> bool:
    return any(fnmatch.fnmatchcase(path, pattern) or
               (pattern.endswith("/**") and path.startswith(pattern[:-2]))
               for pattern in patterns)

def validate_proposal(contract: object, proposal: object, diff_text: str = "") -> dict[str, Any]:
    errors: list[str] = []
    warnings: list[str] = []
    if not isinstance(contract, dict) or not isinstance(proposal, dict):
        errors.append("Contract and proposal roots must be JSON objects.")
        return _result(errors, warnings, [])
    required = {"proposal_version", "task_id", "repository", "base_branch", "working_branch", "files", "validation_evidence"}
    if set(proposal) != required:
        errors.append("Proposal must contain exactly: " + ", ".join(sorted(required)) + ".")
    if proposal.get("proposal_version") != "1.0":
        errors.append("proposal_version must be '1.0'.")
    if proposal.get("task_id") != contract.get("task_id"):
        errors.append("Proposal task_id does not match the validated task contract.")
    target = contract.get("target", {})
    if not isinstance(target, dict):
        target = {}
    if proposal.get("repository") != EXPECTED_REPOSITORY or proposal.get("repository") != target.get("repository"):
        errors.append("Proposal repository must exactly match the studio repository and contract.")
    if proposal.get("base_branch") != "main" or proposal.get("base_branch") != target.get("base_branch"):
        errors.append("Proposal base_branch must match main and the task contract.")
    if proposal.get("working_branch") != target.get("working_branch") or not str(proposal.get("working_branch", "")).startswith("agent/"):
        errors.append("Proposal working_branch must match the contract's agent/ branch.")
    files = proposal.get("files")
    if not isinstance(files, list) or not 1 <= len(files) <= MAX_FILES:
        errors.append(f"files must contain 1 to {MAX_FILES} entries.")
        files = []
    scope = contract.get("scope", {})
    if not isinstance(scope, dict):
        scope = {}
    allowed = scope.get("allowed_paths", [])
    excluded = scope.get("excluded_paths", [])
    if not isinstance(allowed, list) or not all(isinstance(x, str) for x in allowed):
        allowed = []
        errors.append("Contract allowed_paths is malformed.")
    if not isinstance(excluded, list) or not all(isinstance(x, str) for x in excluded):
        excluded = []
        errors.append("Contract excluded_paths is malformed.")
    seen: set[str] = set()
    normalized: list[dict[str, str]] = []
    for index, item in enumerate(files):
        if not isinstance(item, dict) or set(item) != {"path", "change"}:
            errors.append(f"files[{index}] must contain exactly path and change.")
            continue
        path, change = item.get("path"), item.get("change")
        if not _safe_path(path):
            errors.append(f"files[{index}] has an unsafe path.")
            continue
        path = path.replace("\\", "/")
        if path in seen:
            errors.append("Duplicate proposed path: " + path)
        seen.add(path)
        if change not in {"added", "modified", "removed", "renamed"}:
            errors.append("Unsupported change type for " + path + ".")
        if path.startswith(PROTECTED_PREFIXES) or path in PROTECTED_EXACT:
            errors.append("Protected path is not eligible for proposal intake: " + path)
        if _matches(path, excluded):
            errors.append("Proposed path is explicitly excluded by the task contract: " + path)
        if not _matches(path, allowed):
            errors.append("Proposed path is outside the task's allowed scope: " + path)
        normalized.append({"path": path, "change": str(change)})
    evidence = proposal.get("validation_evidence")
    if not isinstance(evidence, list) or len(evidence) > MAX_EVIDENCE:
        errors.append(f"validation_evidence must be a list with at most {MAX_EVIDENCE} entries.")
    else:
        for index, item in enumerate(evidence):
            if not isinstance(item, dict) or set(item) != {"command", "result"}:
                errors.append(f"validation_evidence[{index}] must contain exactly command and result.")
            elif not all(isinstance(item.get(k), str) and 0 < len(item[k].strip()) <= 1000 for k in ("command", "result")):
                errors.append(f"validation_evidence[{index}] fields must be non-empty strings up to 1000 characters.")
    if not isinstance(diff_text, str) or len(diff_text.encode("utf-8")) > MAX_DIFF_BYTES:
        errors.append("Diff exceeds the 128 KB review intake limit or is not text.")
        diff_text = ""
    if any(pattern.search(diff_text) for pattern in SECRET_PATTERNS):
        warnings.append("Diff may contain a credential or private key; do not publish it and inspect securely.")
    if not evidence:
        warnings.append("No validation evidence was supplied; tests and builds remain unverified.")
    if any(item.get("change") == "removed" for item in normalized):
        warnings.append("One or more files are marked for removal; require explicit human review.")
    return _result(errors, warnings, normalized)

def _result(errors: list[str], warnings: list[str], files: list[dict[str, str]]) -> dict[str, Any]:
    return {
        "schema_version": 1,
        "mode": "proposal_rejected" if errors else "review_only",
        "status": "blocked" if errors else "review_required",
        "proposal_valid": not errors,
        "dispatch_allowed": False,
        "patch_applied": False,
        "automatic_merge": False,
        "files": files,
        "validation_errors": errors,
        "warnings": warnings,
        "human_review_required": True,
        "note": "Metadata and supplied diff were inspected only. No patch was applied, no tests were executed, and evidence claims were not independently verified.",
    }

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("contract", type=Path)
    parser.add_argument("proposal", type=Path)
    parser.add_argument("--diff", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        contract = json.loads(args.contract.read_text(encoding="utf-8"))
        proposal = json.loads(args.proposal.read_text(encoding="utf-8"))
        diff = args.diff.read_text(encoding="utf-8", errors="replace") if args.diff else ""
    except (OSError, json.JSONDecodeError) as exc:
        parser.error(f"cannot read input: {exc}")
    result = validate_proposal(contract, proposal, diff)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(json.dumps(result, indent=2, ensure_ascii=False))
    return 0 if result["proposal_valid"] else 1

if __name__ == "__main__":
    raise SystemExit(main())
