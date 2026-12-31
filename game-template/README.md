# ECLIPSE Unreal Engine starter

This is a **source scaffold**, not a compiled or editor-verified Unreal project.

## Pinned baseline
- Unreal Engine: 5.7 (verify the exact installed Epic release before generation/build)
- Target: Android / ARM64
- Initial rendering intent: Mobile Forward, scalable settings
- Input: Enhanced Input plugin enabled; mapping contexts and touch UI still need to be authored in the editor.
- Project module: `EclipseGame`

## Open in Unreal
1. Obtain Unreal Engine 5.7 from Epic Games Launcher on a supported workstation.
2. Copy this folder into a clean workspace.
3. Generate project files if using a source build / IDE workflow.
4. Open `EclipseGame.uproject` in Unreal Editor.
5. Allow Unreal to compile the `EclipseGame` module.
6. Create the first playable map and Blueprint assets in the editor.
7. Configure the exact Android SDK/NDK versions required by this UE installation.
8. Package an APK and test it on a physical Android device.

## Current limitations
- A temporary runtime greybox arena is spawned in C++ at game start (floor, perimeter walls, pillars, directional light). It is not a saved `.umap` asset.
- No character mesh, animation, authored input mapping assets, enemy meshes, boss assets, or world art are included yet.
- Android SDK/NDK signing and packaging have not been run.
- This scaffold has not been compiled by Unreal and is not evidence of engine compatibility.
- Do not store signing keys, credentials, or private tokens in this repository.

## Next implementation milestone
Replace the temporary runtime greybox with a saved Unreal level, then add a visible third-person character mesh, touch movement/camera controls, and one test enemy in small independently testable steps.
