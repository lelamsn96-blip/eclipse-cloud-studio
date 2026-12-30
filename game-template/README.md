# ECLIPSE Unreal Engine starter — UE 5.8 experiment

This branch is an isolated compatibility experiment. The default project branch remains on Unreal Engine 5.7.

## Experiment baseline
- Unreal Engine association: 5.8
- Target platform: Android / ARM64
- Project module: `EclipseGame`
- Enhanced Input plugin: enabled
- Rendering configuration: mobile-oriented settings in `Config/DefaultEngine.ini`

## Important status
Changing `EngineAssociation` to 5.8 does not prove that the C++ project compiles or that gameplay runs. No Unreal Editor build, cook, package, or device test has been completed by this repository change.

The repository contains C++ gameplay systems and supporting documentation, but still requires engine-side verification and authored Unreal assets/maps, including meshes, animation blueprints, input mapping assets, and final UI presentation.

## Test sequence
1. Open this branch in an environment that actually has Unreal Engine 5.8 installed.
2. Allow the project to regenerate project files and compile the `EclipseGame` module.
3. Record and fix compiler errors before attempting gameplay.
4. Open or create a minimal test map and verify character spawning, input, camera, and one enemy.
5. Verify Android toolchain compatibility, then package and test on a physical Android device.

## Rollback
If the 5.8 experiment fails, return to the default branch. Do not merge this branch into the 5.7 baseline until a real Unreal 5.8 build and smoke test succeed.

Never commit signing keys, credentials, or private tokens.
