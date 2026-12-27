#!/usr/bin/env python3
"""Deterministic review-first planner; not an AI model or execution agent."""
from __future__ import annotations
import argparse, os
from pathlib import Path

WORKSTREAMS = {
 "unreal": ("Unreal gameplay / systems", ("unreal", "ue5", "blueprint", "gameplay", "combat", "boss", "level"), ["Inspect the explicitly authorized Unreal project and architecture.", "Split the requested system into small reviewable implementation tasks.", "Prepare code or implementation specifications without claiming an Unreal build.", "Run available static checks and document missing engine-side validation."]),
 "assets": ("Game assets / presentation", ("asset", "texture", "material", "mesh", "model", "animation", "sprite", "sound", "ui"), ["Identify asset types, formats, dimensions, and licensing constraints.", "Check whether suitable project assets already exist.", "Prepare an asset specification or source files within the approved scope.", "Validate file formats and record missing engine-side import checks."]),
 "bugfix": ("Bug fix / diagnostics", ("bug", "error", "crash", "broken", "fix", "exception", "fails"), ["Isolate the reported issue from supplied evidence.", "Trace the smallest relevant code or configuration area.", "Propose a minimal patch and regression check.", "Run available tests and report unverified runtime behavior."]),
 "docs": ("Documentation / planning", ("readme", "documentation", "docs", "roadmap", "explain", "plan", "architecture"), ["Review existing documentation and repository conventions.", "Draft the smallest coherent documentation change.", "Check links, terminology, and consistency.", "Summarize changes and open decisions."]),
}
RISK_TERMS = ("delete", "remove all", "overwrite", "publish", "release", "deploy production", "billing", "payment", "secret", "token", "password", "credential")

def build_plan(title: str, body: str = "") -> str:
    title, body = title.strip()[:12000], body.strip()[:12000]
    if not title:
        raise ValueError("Task title is required")
    combined = (title + " " + body).lower()
    selected, best = ("docs", WORKSTREAMS["docs"]), 0
    for key, item in WORKSTREAMS.items():
        score = sum(1 for word in item[1] if word in combined)
        if score > best:
            selected, best = (key, item), score
    _, (label, _, steps) = selected
    risks = [word for word in RISK_TERMS if word in combined]
    lines = ["## ECLIPSE CLOUD STUDIO — automatic task plan", "", "**Request:** " + title, "**Workstream:** " + label, "**Planner:** deterministic rules; no external AI model was called.", "", "### Proposed steps"]
    lines.extend(f"{i}. {step}" for i, step in enumerate(steps, 1))
    lines += ["", "### Acceptance checks", "- Work only in this studio repository and explicitly approved project repositories.", "- Keep changes reviewable and include tests or validation evidence.", "- Never claim an Unreal build without a real Unreal-capable runner.", "- Never start paid services or destructive actions automatically."]
    if risks:
        lines += ["", "### Approval required", "Potentially sensitive operation keywords detected: " + ", ".join(risks) + ".", "Keep this task blocked until the repository owner approves the exact action."]
    else:
        lines += ["", "### Execution status", "Plan only. No repository files were changed and no build or paid service was started.", "A maintainer must review the plan before implementation is enabled."]
    lines += ["", "### Platform boundary", "GitHub planning and validation are connected. The AI coding runtime and Unreal GPU runner are not connected."]
    return "\n".join(lines) + "\n"

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--title", default=os.environ.get("TASK_TITLE", ""))
    parser.add_argument("--body", default=os.environ.get("TASK_BODY", ""))
    parser.add_argument("--output", type=Path, default=Path("agent-plan.md"))
    args = parser.parse_args()
    args.output.write_text(build_plan(args.title, args.body), encoding="utf-8")
    print(f"Plan written to {args.output}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
