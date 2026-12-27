#!/usr/bin/env python3
"""Dependency-free, file-backed task queue manager for ECLIPSE CLOUD STUDIO."""
from __future__ import annotations

import argparse
import json
import os
import tempfile
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_QUEUE = ROOT / "tasks" / "queue.json"
STATES = {"planned", "blocked", "ready", "running", "validating", "review_required", "completed", "failed"}
TRANSITIONS = {
    "planned": {"blocked", "ready", "failed"},
    "blocked": {"planned", "ready", "failed"},
    "ready": {"running", "blocked", "failed"},
    "running": {"validating", "failed"},
    "validating": {"review_required", "completed", "failed"},
    "review_required": {"completed", "ready", "failed"},
    "failed": {"ready"},
    "completed": set(),
}


def now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds")


def load_queue(path: Path = DEFAULT_QUEUE) -> dict:
    data = json.loads(path.read_text(encoding="utf-8"))
    if data.get("schema_version") != 1 or not isinstance(data.get("tasks"), list):
        raise ValueError("Unsupported or invalid task queue schema")
    ids = [task.get("id") for task in data["tasks"]]
    if len(ids) != len(set(ids)) or any(not item for item in ids):
        raise ValueError("Task IDs must be present and unique")
    return data


def save_queue(data: dict, path: Path = DEFAULT_QUEUE) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fd, temp_name = tempfile.mkstemp(prefix=path.name + ".", suffix=".tmp", dir=str(path.parent))
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as handle:
            json.dump(data, handle, indent=2, ensure_ascii=False)
            handle.write("\n")
        os.replace(temp_name, path)
    finally:
        if os.path.exists(temp_name):
            os.unlink(temp_name)


def find_task(data: dict, task_id: str) -> dict:
    for task in data["tasks"]:
        if task["id"] == task_id:
            return task
    raise ValueError(f"Unknown task ID: {task_id}")


def add_log(task: dict, message: str, level: str = "info") -> None:
    task.setdefault("logs", []).append({"at": now(), "level": level, "message": message})


def add_task(data: dict, task_id: str, title: str, priority: str = "normal") -> dict:
    if any(task["id"] == task_id for task in data["tasks"]):
        raise ValueError(f"Task already exists: {task_id}")
    task = {
        "id": task_id,
        "title": title,
        "status": "planned",
        "priority": priority,
        "depends_on": [],
        "retry_count": 0,
        "max_retries": 2,
        "approval_required": False,
        "approval_granted": False,
        "logs": [{"at": now(), "level": "info", "message": "Task created"}],
    }
    data["tasks"].append(task)
    return task


def update_task(data: dict, task_id: str, status: str | None = None,
                retry: bool = False, approve: bool = False, note: str | None = None) -> dict:
    task = find_task(data, task_id)
    if status:
        if status not in STATES:
            raise ValueError(f"Invalid status: {status}")
        old = task["status"]
        if status != old and status not in TRANSITIONS[old]:
            raise ValueError(f"Invalid transition: {old} -> {status}")
        if status == "ready":
            known = {item["id"]: item for item in data["tasks"]}
            missing = [dep for dep in task.get("depends_on", []) if dep not in known]
            unfinished = [dep for dep in task.get("depends_on", []) if dep in known and known[dep]["status"] != "completed"]
            if missing or unfinished:
                raise ValueError("Dependencies are not complete: " + ", ".join(missing + unfinished))
            if task.get("approval_required") and not task.get("approval_granted"):
                raise ValueError("Explicit approval is required before this task can become ready")
        task["status"] = status
        add_log(task, f"Status changed: {old} -> {status}")
    if retry:
        if task["status"] != "failed":
            raise ValueError("Only failed tasks can be retried")
        count = int(task.get("retry_count", 0))
        limit = int(task.get("max_retries", 2))
        if count >= limit:
            raise ValueError(f"Retry limit reached ({limit})")
        task["retry_count"] = count + 1
        task["status"] = "ready"
        add_log(task, f"Retry {count + 1} of {limit} requested")
    if approve:
        task["approval_granted"] = True
        add_log(task, "Approval recorded by repository operator", "approval")
    if note:
        add_log(task, note)
    return task


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--queue", type=Path, default=DEFAULT_QUEUE)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("list")
    add = sub.add_parser("add")
    add.add_argument("id")
    add.add_argument("title")
    add.add_argument("--priority", choices=["low", "normal", "high"], default="normal")
    update = sub.add_parser("update")
    update.add_argument("id")
    update.add_argument("--status", choices=sorted(STATES))
    update.add_argument("--retry", action="store_true")
    update.add_argument("--approve", action="store_true")
    update.add_argument("--note")
    args = parser.parse_args()
    data = load_queue(args.queue)
    if args.command == "list":
        for task in data["tasks"]:
            print(f'{task["id"]} | {task["status"]} | {task["title"]}')
        return 0
    if args.command == "add":
        task = add_task(data, args.id, args.title, args.priority)
    else:
        task = update_task(data, args.id, args.status, args.retry, args.approve, args.note)
    save_queue(data, args.queue)
    print(json.dumps(task, ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
