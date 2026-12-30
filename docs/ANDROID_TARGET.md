# Android game target and implementation plan

## Approved target

- Game platform: Android phones.
- Engine: Unreal Engine 5.
- Budget: free-only; no paid GPU, credits, or automatic billing.
- Control surface: Android browser.
- Desired automation: autonomous execution for bounded, reversible tasks.
- Current reality: GitHub-backed planning and repository automation only. No model-backed background agent or Unreal GPU runner is connected.

## Engine and Android compatibility

Use Unreal Engine 5.7 or newer as the minimum candidate because Epic documents Android target SDK 35 support in UE 5.7+ for current Google Play submission requirements. Before pinning an exact engine release, verify that release's Android SDK/NDK/JDK matrix and supported device requirements.

Start the game project with:
- Games > Third Person template.
- Target Platform: Mobile.
- Quality Preset: Scalable.
- Touch-first controls and landscape layout.
- Android device profiles with Low, Medium, and High scalability tiers.

Do not assume desktop-only rendering features are available or performant on Android. Start with Mobile Forward; evaluate Mobile Deferred only on the intended device tier. Nanite and Lumen are not requirements for the Android build. Prefer baked lighting for broad compatibility, and add dynamic effects selectively after physical-device profiling.

## Game-production sequence

1. **Playable foundation:** Android project settings, touch camera, movement, camera collision, input zones, pause/settings UI, save/load.
2. **Core action-RPG loop:** stamina, dodge, lock-on, enemy detection, hit reactions, checkpoints, healing/resource loop, boss encounter framework.
3. **World structure:** one compact connected test region, landmarks, shortcuts, gates, checkpoints, interiors, and streaming boundaries. Expand only after traversal and memory tests pass.
4. **Enemy and boss pipeline:** reusable AI state framework, animation state machines, telegraphs, stagger/recovery, phase transitions, and encounter testing.
5. **Art pipeline:** modular environment kits, consistent scale, LODs, collision proxies, texture budgets, mobile material variants, and asset provenance.
6. **Audio and atmosphere:** spatial audio within mobile budgets, adaptive ambience, limited particle effects, and accessibility controls.
7. **Optimization:** profile CPU, GPU, memory, thermal behavior, loading, and battery impact on real Android devices; tune quality tiers from measured results.
8. **Packaging:** produce an APK for internal testing; produce a signed AAB only after signing and release checks are configured and explicitly approved.

## Cloud architecture

- GitHub Actions: free repository validation, Python tests, JSON/schema checks, task orchestration, and documentation checks.
- Coding agent: remain disabled until an eligible provider, lawful account access, sustainable free quota, and secure scoped permissions are verified.
- Unreal runner: remain disabled until a genuinely free, compatible host with sufficient OS, RAM, storage, and GPU is verified.
- Checkpoints: commit source changes to scoped branches, preserve logs and manifests, and resume from the latest verified checkpoint after any runner expires.
- Preview: use local Android APK installation for device testing; do not promise Pixel Streaming until a compatible host and bandwidth are verified.

## Autonomy and safety boundaries

The desired autonomous mode may implement and test reversible tasks inside an approved branch and allowed file scope. It must not silently create paid resources, access or expose secrets, change permissions, delete important data, merge unreviewed changes, or publish a store release. Those actions remain approval-gated.

## Evidence required to mark work complete

A task is complete only when its acceptance checks pass and evidence is recorded. Distinguish clearly between:
- repository tests passed;
- Android package generated;
- APK installed and launched on a physical device;
- gameplay tested on a physical device;
- performance profiled on a physical device.

A green GitHub Actions run alone is not proof that Unreal compiled, an APK was generated, or the game runs on Android.
