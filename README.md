# ECLIPSE CLOUD STUDIO

An independent, phone-first control plane for planning and coordinating Unreal Engine game-development work through cloud services.

> This repository is separate from every older ECLIPSE game project. It does not import or modify their files.

## Current status

**Dashboard deployed and task orchestration validated — not yet an autonomous Unreal build service.**

The repository includes a live mobile dashboard, persistent task queue and manager, approval/retry controls, and passing GitHub Actions validation. The dashboard is published at https://lelamsn96-blip.github.io/eclipse-cloud-studio/. A real autonomous agent still needs an approved model/runtime connection and a cloud runner with Unreal Engine installed. A free, always-on GPU runner is not assumed to exist.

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
- `config/studio.json` — machine-readable studio configuration.
- `tasks/queue.json` — initial task queue.
- `.github/workflows/validate.yml` — validates the configuration and queue.

## First setup

1. Keep this studio repository private.
2. Create a separate private repository for the Unreal game project when ready.
3. Add a cloud runner only after checking its free-tier limits and Unreal compatibility.
4. Add model credentials only as encrypted repository or environment secrets. Never commit API keys.
5. Require manual approval for paid services, destructive actions, and release publishing.

## Important limitation

GitHub Actions is useful for lightweight automation and validation, but a normal hosted runner is not a substitute for a dedicated Unreal Editor workstation with a suitable GPU. Pixel Streaming and full editor interaction require additional infrastructure.

## Task queue CLI

A dependency-free local task manager is available in `scripts/task_manager.py`. It reads and writes `tasks/queue.json` and records timestamped logs.

```bash
python scripts/task_manager.py list
python scripts/task_manager.py add STUDIO-010 "Create combat prototype" --priority high
python scripts/task_manager.py update STUDIO-010 --status ready
python -m unittest discover -s tests -v
```

The manager enforces valid state transitions, completed dependencies, a two-retry default limit, and explicit approval flags for tasks marked as requiring approval. It is a repository-backed workflow tool, not an always-on AI agent or a cloud Unreal runner. GitHub Actions runs the unit tests on pushes and pull requests.
