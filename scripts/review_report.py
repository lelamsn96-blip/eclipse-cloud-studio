#!/usr/bin/env python3
"""Review-only report generator for proposed pull-request changes."""
import argparse
import json
import re
from pathlib import Path

PROTECTED_PREFIXES = (".git/", ".github/workflows/")
PROTECTED_EXACT = {"config/agent-provider.json", "tasks/execution-status.json"}
SECRET_PATTERNS = [
    re.compile(r"(?i)(api[_-]?key|access[_-]?token|client[_-]?secret|password)\\s*[:=]\\s*[^\\s]{8,}"),
    re.compile(r"-----BEGIN (?:RSA |EC |OPENSSH )?PRIVATE KEY-----"),
]

def assess(changed_files, diff_text=""):
    paths = sorted(set(p.replace("\\\\", "/") for p in changed_files if p))
    protected = []
    findings = []
    for path in paths:
        if path.startswith("/") or ".." in path.split("/"):
            protected.append(path)
            findings.append("Unsafe path detected: " + path)
        elif path.startswith(PROTECTED_PREFIXES) or path in PROTECTED_EXACT:
            protected.append(path)
            findings.append("Protected path requires maintainer review: " + path)
    if any(pattern.search(diff_text) for pattern in SECRET_PATTERNS):
        findings.append("Diff may contain a credential or private key; inspect carefully.")
    if not paths:
        findings.append("No changed file paths were supplied; verify the pull request diff.")
    if len(paths) > 200:
        findings.append("Change set exceeds 200 files; split it for review.")
    return {
        "schema_version": 1,
        "decision": "review_required",
        "automatic_merge": False,
        "changed_files": paths,
        "protected_files": protected,
        "findings": findings,
        "checks": {
            "path_policy": "attention_required" if protected else "passed",
            "secret_pattern_scan": "attention_required" if any(p.search(diff_text) for p in SECRET_PATTERNS) else "passed",
            "human_review": "required",
        },
        "note": "Static review aid only. It does not execute, apply, approve, or merge changes.",
    }

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--files", type=Path, required=True)
    parser.add_argument("--diff", type=Path)
    parser.add_argument("--json", type=Path, default=Path("review-report.json"))
    parser.add_argument("--markdown", type=Path, default=Path("review-report.md"))
    args = parser.parse_args()
    paths = args.files.read_text(encoding="utf-8").splitlines()
    diff = args.diff.read_text(encoding="utf-8", errors="replace") if args.diff else ""
    report = assess(paths, diff)
    args.json.write_text(json.dumps(report, indent=2) + "\\n", encoding="utf-8")
    lines = ["# Pull request review report", "", "**Decision: REVIEW REQUIRED**", "",
             "Automatic merge: **disabled**", "", "## Changed files"]
    lines += ["- " + p for p in report["changed_files"]] or ["- None detected"]
    lines += ["", "## Findings"] + (["- WARNING: " + x for x in report["findings"]] or ["- No static policy warnings detected."])
    lines += ["", "## Required human checks", "- Review the complete diff and test evidence.",
              "- Confirm no secrets or unrelated files were introduced.", "- Approve and merge manually only after review.", "", report["note"]]
    args.markdown.write_text("\\n".join(lines) + "\\n", encoding="utf-8")
    print("Review report written; decision=review_required")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
