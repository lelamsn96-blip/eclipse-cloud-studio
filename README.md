# ECLIPSE CLOUD STUDIO

An independent, phone-first control plane for planning and coordinating Unreal Engine game-development work through cloud services.

> This repository is separate from every older ECLIPSE game project. It does not import or modify their files.

## Current status

**Mobile dashboard deployed; task orchestration and deterministic planning validated. This is not yet an autonomous AI coding service or an Unreal build service.**

Dashboard: https://lelamsn96-blip.github.io/eclipse-cloud-studio/

The repository currently provides:
- A mobile-first dashboard for viewing the task queue.
- A JSON-backed task manager with dependencies, state transitions, logs, bounded retries, and approval flags.
- A GitHub issue intake workflow that creates a deterministic task plan.
- Automated validation through GitHub Actions.

The planner uses keyword rules. It does **not** call an AI model, edit game code, execute arbitrary commands, or run Unreal Engine. An actual coding agent still needs a model/runtime connection and tightly scoped credentials. Full Unreal builds require a separate compatible runner. No qualifying always-on free GPU runner has been verified.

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
- `docs/AGENT_PLANNER.md` — current planner behavior and limitations.
- `config/studio.json` — machine-readable studio configuration.
- `tasks/queue.json` — initial task queue.
- `scripts/task_manager.py` — task queue CLI.
- `scripts/agent_planner.py` — deterministic plan generator, not an AI agent.
- `.github/workflows/` — validation, dashboard deployment, and task intake automation.

## Task intake

Open a GitHub issue whose title contains `[TASK]`. The intake workflow runs the rule-based planner and posts a proposed plan as an issue comment. Review that plan manually. It does not implement the task.

## Task queue CLI

A dependency-free task manager is available in `scripts/task_manager.py`. It reads and writes `tasks/queue.json` and records timestamped logs.

```bash
python scripts/task_manager.py list
python scripts/task_manager.py add STUDIO-010 "Create combat prototype" --priority high
python scripts/task_manager.py update STUDIO-010 --status ready
python -m unittest discover -s tests -v
```

The manager enforces valid state transitions, completed dependencies, a two-retry default limit, and explicit approval flags for tasks marked as requiring approval. GitHub Actions runs the tests on pushes and pull requests.

## Security and cost boundaries

1. Keep this studio repository separate from the actual game repository.
2. Never commit API keys, tokens, passwords, or other credentials.
3. Do not execute arbitrary shell commands taken from issue text.
4. Keep model use, paid infrastructure, destructive changes, and public releases disabled until explicitly reviewed and approved.
5. Give any future agent access only to the specific repository and branch it needs; prefer pull requests over direct writes to the default branch.
6. A normal GitHub-hosted runner is not a substitute for an Unreal Editor workstation with a suitable GPU.

## First setup and future integrations

Keep this studio repository private. Create a separate private Unreal game repository when ready. Only configure a model provider or runner after verifying its current free-tier limits, permissions, and compatibility. Store any required credentials only as encrypted repository/environment secrets, never in chat or source files.

## Evidence rule

A stage is complete only when its automated checks pass and evidence is recorded. A written plan or generated files alone do not count as a successful Unreal build.
