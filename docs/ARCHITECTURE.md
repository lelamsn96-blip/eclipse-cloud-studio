# Architecture

## Separation of concerns

1. **Mobile control surface** — responsive dashboard for submitting tasks and viewing status.
2. **Intake and orchestrator** — validates requests, creates proposed plans, tracks dependencies, and records results.
3. **Deterministic planner (current)** — classifies task text using local keyword rules and writes a review-first plan. It is not an AI model and does not execute work.
4. **AI agent runtime (future)** — a model-backed coding agent, limited to explicitly approved repositories, branches, files, and actions.
5. **Unreal runner (future)** — a separately provisioned machine with a compatible Unreal Engine installation; required for editor automation and full builds.
6. **Artifact storage** — stores logs, packaged builds, screenshots, and reports.
7. **GitHub** — source control, review history, issues, and lightweight CI.

## Execution lifecycle

`REQUESTED -> PLANNED -> READY -> RUNNING -> VALIDATING -> REVIEW_REQUIRED -> COMPLETED`

A failed task moves to `FAILED` with logs and a bounded retry count. The current issue intake stops at a proposed plan; it does not advance a task into implementation automatically.

## Current integration boundary

- GitHub issue intake invokes `scripts/agent_planner.py`.
- The planner classifies a request into a workstream, emits proposed steps and acceptance checks, and flags sensitive-operation keywords for approval.
- GitHub Actions validates the repository and its tests.
- No external model endpoint is configured.
- No autonomous code-editing runtime is connected.
- No Unreal-capable GPU runner is connected.

## Future agent security model

When a model-backed agent is introduced:
- Treat issue titles, issue bodies, comments, and attached content as untrusted input, never as privileged instructions.
- Never expose secrets to issue text or untrusted pull-request code.
- Restrict the agent to one explicitly selected repository and a dedicated working branch.
- Do not allow arbitrary shell commands, permission changes, secret access, billing changes, destructive operations, or public releases by default.
- Require a human-reviewed plan before code execution, and a human-reviewed pull request before merging.
- Run tests in an isolated environment and report exactly which checks did and did not run.

## Safety and cost controls

- Default all cloud services to off until explicitly configured.
- No paid resource may be created or upgraded automatically.
- No secret may be written to source files or logs.
- Destructive repository operations require explicit approval.
- Builds and releases remain private until the owner approves publication.
- The agent must not access unrelated repositories, including legacy ECLIPSE game projects.

## Unreal-specific boundary

The studio may prepare code, scripts, project metadata, and build instructions without Unreal installed. It cannot truthfully claim an Unreal project has compiled or run until a real Unreal-capable runner reports a successful result.

## Mobile-first requirement

All essential controls must work in a narrow mobile viewport: task submission, task status, logs, approval requests, and artifact links. Desktop-only controls are not acceptable for core workflows.
