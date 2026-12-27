# Implementation roadmap

## Stage 0 — Repository foundation
- [x] Create independent studio repository.
- [x] Define architecture and project boundaries.
- [x] Add task queue schema and lightweight validation.
- [x] Add responsive mobile dashboard.
- [x] Deploy dashboard to GitHub Pages (workflow run 52142847024).

## Current mode — Manual-assisted execution
- [x] Document the free-only task submission and review workflow.
- [x] Execute the first studio foundation validation and record CI evidence (workflow run 52142847042).

## Stage 1 — Task orchestration
- [x] Task creation and dependency tracking.
- [x] Persistent task status and execution logs.
- [x] Bounded retries and failure reporting.
- [x] Human approval gates for sensitive or costly operations.

## Stage 2 — Agent integration
- [ ] Select an agent runtime compatible with the available free tier.
- [ ] Use scoped repository permissions.
- [ ] Add structured task input/output contracts.
- [ ] Add automated review and test summaries.
- [ ] Keep model usage disabled until explicitly configured.

## Stage 3 — Unreal runner
- [ ] Identify a legally usable cloud machine with Unreal-compatible OS, RAM, storage, and GPU. **Blocked: no qualifying ongoing free GPU host verified; see `docs/RUNNER_ASSESSMENT.md`.**
- [ ] Verify actual free-tier availability before relying on it.
- [ ] Install and pin a supported Unreal Engine version.
- [ ] Add headless validation/build steps where supported.
- [ ] Report build evidence, logs, and artifact checksums.

## Stage 4 — Game-project workflow
- [ ] Create a separate private Unreal game repository.
- [ ] Add a clean Unreal project template.
- [ ] Add asset licensing and provenance tracking.
- [ ] Add gameplay, level, UI, and performance test plans.
- [ ] Add private packaged-build delivery.

## Stage 5 — Remote preview
- [ ] Evaluate Pixel Streaming infrastructure and bandwidth.
- [ ] Add secure, temporary preview sessions.
- [ ] Test latency and usability on Android.
- [ ] Keep streaming disabled unless a suitable host is available.

## Acceptance rule

A stage is complete only when its checks pass and the repository contains evidence. A written plan or generated files alone do not count as a successful Unreal build.
