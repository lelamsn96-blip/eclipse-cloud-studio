# Implementation roadmap

## Stage 0 — Repository foundation
- [x] Create independent studio repository.
- [x] Define architecture and project boundaries.
- [x] Add task queue schema and lightweight validation.
- [x] Add responsive mobile dashboard.
- [x] Deploy dashboard to GitHub Pages.

## Stage 1 — Task orchestration
- [x] Task creation and dependency tracking.
- [x] Persistent task status and execution logs.
- [x] Bounded retries and failure reporting.
- [x] Human approval gates for sensitive or costly operations.

## Stage 2 — Planning and current operator workflow
- [x] Add deterministic task classification and plan generation.
- [x] Trigger plan generation from GitHub task issues.
- [x] Test planner behavior and include it in CI validation.
- [x] Document planner limits and future security model.
- [x] Define ChatGPT-assisted repository operation through the connected GitHub integration.
- [x] Add a strict task-contract format with fixed deny-by-default constraints.
- [x] Add path-scope validation and tests for traversal/protected workflow paths.
- [ ] Select a background model/runtime only if it is eligible, policy-compatible, and genuinely free.
- [ ] Define structured agent input/output contracts and scoped permissions.
- [ ] Add isolated branch-based code changes and pull-request review for a background agent.
- [ ] Add automated review and test summaries.
- [ ] Keep background model execution disabled until explicitly configured and approved.

## Stage 3 — Unreal runner and Android build pipeline
- [ ] Identify a legally usable, genuinely free Unreal-capable host with compatible OS, RAM, storage, and GPU. **Blocked: no qualifying ongoing free GPU host verified.**
- [ ] Verify exact Unreal Engine and Android SDK/NDK/JDK compatibility before pinning versions.
- [ ] Configure the Android Mobile / Scalable project profile and touch-first controls.
- [ ] Add headless validation/build steps only where supported by the selected runner.
- [ ] Produce an internal-test APK and record build evidence.
- [ ] Test installation, launch, controls, memory, thermals, and performance on physical Android devices.
- [ ] Report build evidence, logs, and artifact checksums.

## Stage 4 — Game-project workflow
- [ ] Create a separate private Unreal game repository.
- [ ] Add a clean Unreal Engine 5 Third Person mobile project template.
- [ ] Add asset licensing and provenance tracking.
- [ ] Build a compact connected test region before expanding the world.
- [ ] Add gameplay, enemy, boss, level, UI, save/load, and performance test plans.
- [ ] Add private packaged-build delivery.

## Stage 5 — Remote preview
- [ ] Evaluate Pixel Streaming infrastructure and bandwidth.
- [ ] Add secure, temporary preview sessions only if a suitable free host is verified.
- [ ] Test latency and usability on Android.
- [ ] Keep streaming disabled unless a suitable host is available.

## Acceptance rule

A stage is complete only when its checks pass and the repository contains evidence. A written plan or generated files alone do not count as a successful Unreal build. Free-only policy takes precedence over convenience: do not silently switch to paid services when a free dependency is unavailable.
