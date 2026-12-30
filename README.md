# ECLIPSE CLOUD STUDIO

An independent, phone-first control plane for planning and coordinating Unreal Engine game-development work through cloud services.

> This repository is separate from every older ECLIPSE game project. It does not import or modify their files.

## Approved project target

- Engine: Unreal Engine 5 (Android-compatible project workflow).
- Game platform: Android phones.
- Budget: free-only.
- Control: Android browser.
- Desired autonomy: autonomous execution for bounded, reversible tasks.
- Current status: repository automation works; background coding agent and Unreal GPU runner are not connected.

See `docs/ANDROID_TARGET.md` and `config/android-target.json` for the approved mobile target and implementation rules.

## Current status

**Mobile dashboard deployed; task orchestration, deterministic planning, and repository validation are working. Background autonomous AI coding and Unreal builds are not connected.**

Dashboard: https://lelamsn96-blip.github.io/eclipse-cloud-studio/

The repository currently provides:
- A mobile-first dashboard for viewing the task queue.
- A JSON-backed task manager with dependencies, state transitions, logs, bounded retries, and approval flags.
- A GitHub issue intake workflow that creates a deterministic task plan.
- Automated validation through GitHub Actions.

The planner uses keyword rules. It does **not** call an AI model, edit game code, execute arbitrary commands, or run Unreal Engine. No qualifying always-on free Unreal GPU runner has been verified.

## Current way to execute work

ChatGPT can act as a **chat-driven coding operator** when the user asks for a task in this conversation and the GitHub connection is available. It can inspect repository files, make scoped commits, and check GitHub Actions results. This is real repository work, but it is not a background service: it does not keep working after the conversation ends or autonomously watch the queue.

See `docs/AGENT_RUNTIME.md` for the exact current boundary and the future requirements for a background agent.

## Design goals

- Control and review from an Android browser.
- Keep the Unreal game project in a separate repository.
- Plan work as small, traceable tasks.
- Validate changes before accepting them.
- Preserve logs and recoverable checkpoints.
- Never silently incur paid usage or publish builds without approval.

## Repository layout

- `docs/ARCHITECTURE.md` — system boundaries and service roles.
- `docs/ROADMAP.md` — staged implementation plan.
- `docs/ANDROID_TARGET.md` — Android game target, rendering policy, and production sequence.
- `docs/AGENT_PLANNER.md` — current planner behavior and limitations.
- `docs/AGENT_RUNTIME.md` — current chat-driven operation and future agent requirements.
- `docs/AGENT_CONTRACT.md` — structured task contract and deny-by-default rules.
- `config/studio.json` — machine-readable studio configuration.
- `config/android-target.json` — Android platform and performance target.
- `tasks/queue.json` — initial task queue.
- `scripts/task_manager.py` — task queue CLI.
- `scripts/agent_planner.py` — deterministic plan generator, not an AI agent.
- `scripts/task_contract.py` — strict task-contract validator; validation only, no execution.
- `.github/workflows/` — validation, dashboard deployment, and task intake automation.

## Task intake

Open a GitHub issue whose title contains `[TASK]`. The intake workflow runs the rule-based planner and posts a proposed plan as an issue comment. Review that plan manually. It does not implement the task.

## Task queue CLI

A dependency-free task manager is available in `scripts/task_manager.py`. It reads and writes `tasks/queue.json` and records timestamped logs.

```bash
python scripts/task_manager.py list
python scripts/task_manager.py add STUDIO-010 "Create Android gameplay prototype" --priority high
python scripts/task_manager.py update STUDIO-010 --status ready
python -m unittest discover -s tests -v
python scripts/task_contract.py tasks/examples/task-contract.example.json
```

The manager enforces valid state transitions, completed dependencies, a two-retry default limit, and explicit approval flags for tasks marked as requiring approval. GitHub Actions runs the tests on pushes and pull requests.

## Security and cost boundaries

1. Keep this studio repository private where possible; keep the actual game project in a separate private repository.
2. Never commit API keys, tokens, passwords, signing keys, or other credentials.
3. Do not execute arbitrary shell commands taken from issue text.
4. Keep model use, paid infrastructure, destructive changes, and public releases disabled until explicitly reviewed and approved.
5. Give any future agent access only to the specific repository and branch it needs; prefer pull requests over direct writes to the default branch.
6. A normal GitHub-hosted runner is not a substitute for an Unreal Editor workstation with a suitable GPU.

## First setup and future integrations

Create a separate private Unreal game repository when ready. Only configure a model provider or runner after verifying its current eligibility, terms, free-tier limits, permissions, and compatibility. Never paste credentials into chat or source files.

## Evidence rule

A stage is complete only when its automated checks pass and evidence is recorded. A written plan or generated files alone do not count as a successful Unreal build.

## Mobile task contract builder

The dashboard includes a phone-friendly JSON contract generator. It creates a review-only contract with bounded paths, acceptance checks, and fixed free-only safety constraints. Copy the JSON into the GitHub task issue form's Desired result field. This does not execute tasks or connect an Unreal project.
