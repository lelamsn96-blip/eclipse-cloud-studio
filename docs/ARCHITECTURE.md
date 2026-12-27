# Architecture

## Separation of concerns

1. **Mobile control surface** — a responsive web dashboard for submitting tasks and viewing status.
2. **Orchestrator** — validates requests, breaks work into tasks, tracks dependencies, and records results.
3. **Agent runtime** — an AI coding agent that can work only inside explicitly granted repositories and workspaces.
4. **Unreal runner** — a separately provisioned machine with a compatible Unreal Engine installation; required for editor automation and full builds.
5. **Artifact storage** — stores logs, packaged builds, screenshots, and reports.
6. **GitHub** — source control, review history, issues, and lightweight CI.

## Execution lifecycle

`REQUESTED -> PLANNED -> READY -> RUNNING -> VALIDATING -> REVIEW_REQUIRED -> COMPLETED`

A failed task moves to `FAILED` with logs and a bounded retry count. Tasks must not retry indefinitely.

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
