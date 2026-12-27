# Manual-assisted execution workflow

## Current operating mode

The studio currently uses a **manual-assisted, free-only workflow**. The GitHub repository stores the project plan, task requests, source files, and validation evidence. ChatGPT can help inspect and edit repository files in bounded work sessions when the user asks.

This is not a continuously running autonomous agent. Creating an issue does not start an AI model, run Unreal Engine, or produce a game build.

## How to submit work

1. Open the repository's [new task issue form](https://github.com/lelamsn96-blip/eclipse-cloud-studio/issues/new?template=development-task.yml).
2. Describe one concrete task and its acceptance checks.
3. Submit the issue.
4. In the ChatGPT conversation, share the issue URL and ask to execute it.
5. Work is handled in small, reviewable batches. Changes are written to the repository only after the task scope is clear.
6. Validation results and any limitations are reported honestly. A source-code change is not described as a successful Unreal build unless an Unreal-capable runner actually completes it.

## Operating rules

- **Free only:** do not enable paid services, paid APIs, or paid runners.
- **Separate project:** only work in `lelamsn96-blip/eclipse-cloud-studio` unless the user explicitly authorizes a different repository. Do not import files from older ECLIPSE projects.
- **No secrets in chat:** never ask the user to paste access tokens, passwords, or private keys. Use GitHub's authorized connection and its permission prompts.
- **Least privilege:** grant only the repository permissions needed for a specific operation.
- **Approval required:** ask before enabling paid resources, publishing a public release, deleting project data, or performing other destructive actions.
- **Evidence first:** report exact files changed, checks run, and results. Distinguish static checks from Unreal Editor validation, packaging, and playable builds.
- **Mobile-first:** instructions and review steps must be usable from an Android phone.

## Current limitations

- No autonomous AI agent is connected to this repository.
- No Unreal Engine 5 cloud runner or GPU host is configured.
- GitHub Actions validation can check repository files, but a standard lightweight runner is not a substitute for a suitable Unreal workstation.
- The dashboard is deployed through GitHub Pages at https://lelamsn96-blip.github.io/eclipse-cloud-studio/.

## Task completion report

For each completed task, report:
- Issue or task reference.
- Files created or changed.
- Validation performed and its actual result.
- Remaining blockers.
- Whether an Unreal build or playable artifact was genuinely produced.
