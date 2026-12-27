# Mobile dashboard

The dashboard source is `dashboard/index.html`. It is a responsive, static status page designed for Android browsers.

## Task intake

The dashboard links to the GitHub Development Task issue form. Submitting a task creates a GitHub issue. The `Studio task intake` workflow posts an acknowledgement for tasks whose titles begin with `[TASK]`.

This is tracking automation only. It does not run an AI coding agent, provision a cloud computer, or build Unreal projects.

## Hosting

The repository is private. Do not change it to public merely to host this dashboard. GitHub Pages availability for private repositories depends on the account plan and repository settings. If Pages is unavailable on the free plan, use the repository's file preview or choose another verified free static host without exposing private project data.

## Next integration requirements

- A secure backend for authenticated task state and logs.
- An agent runtime with narrowly scoped repository permissions.
- Encrypted secrets configured outside source control.
- A real Unreal-capable runner, with free-tier availability and GPU capability verified.
