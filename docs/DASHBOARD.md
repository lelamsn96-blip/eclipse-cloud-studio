# Mobile dashboard

The dashboard source is dashboard/index.html. It is a responsive, static status page designed for Android browsers.

## Task contract builder

The dashboard can generate a version 1.0 JSON task contract from a phone. The form captures a title, work category, objective, permitted repository paths, and acceptance checks. It creates a unique draft task ID and working-branch suggestion, and fixes the safety constraints to free-only with network, secrets, shell commands, paid services, destructive actions, and public release disabled.

Use Generate contract, then Copy JSON. Open the GitHub Development Task issue form and paste the JSON into Desired result. The contract is a review artifact only: it does not create a queue entry, authorize code changes, run an agent, or start a build. The issue intake workflow still posts the deterministic planning response.

The current contract target is this studio repository only. Its connected Unreal game project is not configured, so the builder must not imply that game source or assets can already be edited. Keep allowed paths narrow; protected GitHub workflow paths are excluded.

## Task intake

The dashboard links to the GitHub Development Task issue form. Submitting a task creates a GitHub issue. The Studio task intake workflow posts a plan for tasks whose titles begin with [TASK].

This is tracking and planning automation only. It does not run an AI coding agent, provision a cloud computer, or build Unreal projects.

## Hosting

The dashboard is deployed through GitHub Pages from GitHub Actions. Its public page reads the task queue JSON from the repository's raw-content endpoint. Do not place secrets or private project data in the public queue or dashboard.

## Remaining integration requirements

- A secure backend for authenticated task state and logs.
- An eligible AI coding runtime with narrowly scoped repository permissions.
- Encrypted secrets configured outside source control, only if an approved integration requires them.
- A real Unreal-capable runner, with free-tier availability and GPU capability verified.

## Execution readiness panel

The dashboard reads `tasks/execution-status.json` and displays the latest committed dry-run assessment, target repository and branch proposal, allowed paths, blockers, and dispatch state. The snapshot is a status report, not a live executor. It must keep `mode: dry_run_only` and `dispatch_allowed: false` until a separately reviewed and safe runtime is genuinely available. The task contract builder is presented directly in the mobile dashboard.

## Pull request review gate

The dashboard links to the read-only pull request review workflow. Each proposed change gets a static report listing changed files, protected-path warnings, and common credential-pattern warnings. Every report remains review_required; no automatic approval or merge is possible. See docs/PULL_REQUEST_REVIEW.md for limitations.
