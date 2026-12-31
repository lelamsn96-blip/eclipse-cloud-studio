# Unreal Engine test environment — current setup

## What is configured now

The `Unreal project preflight` GitHub Actions workflow runs on pushes to
`experiment/unreal-5.8`, relevant pull requests, and manual dispatch. It checks:

- `game-template/EclipseGame.uproject` JSON and its Unreal Engine 5.8 association.
- The `EclipseGame` runtime module declaration.
- Required module source and build-rule files.
- Declared core, UMG, AI, and Enhanced Input dependencies.
- The Enhanced Input plugin declaration.
- The repository's Python unit tests.

The workflow uses a standard GitHub-hosted Ubuntu runner. It is a structural
preflight only; it is not an Unreal Engine build.

## What is still required for a real engine test

A real compile and Editor test needs a runner with all of the following:

1. Unreal Engine **5.8** installed and licensed for the operator's use.
2. A supported Windows build environment with the matching Visual Studio C++
   toolchain, Windows SDK, and Unreal prerequisites (or a separately validated
   Linux toolchain).
3. UnrealBuildTool and the project's generated project files available.
4. Android SDK, NDK, JDK, and Unreal Android platform components for Android
   packaging; versions must match the UE 5.8 requirements.
5. A persistent runner with enough disk space for engine files, intermediate
   data, and build outputs.

A normal GitHub-hosted runner does not include Unreal Engine. Installing the
engine is not part of this workflow, and a self-hosted runner is not assumed to
exist. No free, always-available Unreal 5.8 cloud runner has been verified.

## Required stages after a suitable runner is connected

1. Generate project files and compile the Development Editor target.
2. Launch the Editor in commandlet mode and validate project startup.
3. Open the Ashen March test map and run map/navigation checks.
4. Cook a Development Android build.
5. Package and install it on a supported Android device or emulator.
6. Archive build logs, test reports, and package artifacts.

Do not mark any of these stages as passed until their actual logs and outputs
are available. Never store signing keys, engine credentials, or provider tokens
in the repository.

## Candidate cloud validation route: SimplyStream / Strata

A documented alternative is SimplyStream's Strata service:

- It accepts Unreal Engine 5.8 projects and performs the browser build on its
  own infrastructure, without requiring Unreal Editor on the Android device.
- A Strata run builds the browser version, publishes it, and checks it on a
  cloud GPU. Its project pages expose build history and quality captures,
  including desktop-class and mobile-class graphics checks.
- The Free plan is listed as $0/month and includes two Strata runs per day
  (shared queue, one concurrent run), ten GameTS script tests per day, and
  $10 in trial credits. Extra runs can consume credits; cloud-streaming
  sessions also consume credits.
- This is a browser/WebGPU validation path, not a native Android APK build.
  It may help us validate project startup, visuals, and gameplay in a browser,
  but it does not replace the Android SDK/NDK packaging and device-test stages.

Official references:
- https://simplystream.com/docs/getting-started
- https://simplystream.com/pricing
- https://simplystream.com/docs/strata

### Activation boundary

This route is not connected to this repository yet. The project owner must
create/sign in to a SimplyStream account, create or select a Strata project,
and approve the first project connection. Only after that can we safely
configure a repository workflow using a user-created Strata token stored as
a GitHub Actions secret. Never commit the token to source control.

Until the account connection and a successful Strata run are confirmed, this
remains a documented candidate—not a completed engine test.

## Owner setup checklist for the first Strata connection

The repository is prepared, but the owner must authorize the external service:

1. Open https://app.simplystream.com/ and create/sign in to a Free account.
2. Create a project for this game and select Unreal Engine 5.8.
3. Open that project's Agents and integrations page and create an agent token.
4. Add the token to this GitHub repository as an Actions secret named
   `STRATA_TOKEN` (Settings → Secrets and variables → Actions → New repository
   secret). Do not paste it into chat, an issue, a commit, or a source file.
5. Share only the Strata project name/slug in chat so the workflow can be
   configured without exposing credentials.

The Free plan currently lists two Strata runs per rolling 24 hours, one at a
time, with a shared queue. The $10 trial credits are for cloud streaming and
extra runs; ordinary in-browser play is listed at $0 per minute. Keep cloud
streaming disabled unless the owner deliberately chooses it.

### Phone compatibility note

A successful Strata GPU check proves the build starts on its test GPUs; it does
not prove that every Android phone supports WebGPU. After the first build,
open the play URL in an up-to-date Chrome browser on the target phone. If it
does not launch, inspect Chrome's WebGPU availability (for example
`chrome://gpu`) and use the build's mobile-class quality captures to diagnose
graphics issues. Do not treat the desktop-class pass as proof of Android
compatibility.
