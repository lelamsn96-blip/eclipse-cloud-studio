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
