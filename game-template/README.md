# ECLIPSE Unreal Engine starter

This is a **source scaffold**, not a compiled or editor-verified Unreal project.

## Pinned baseline
- Unreal Engine association: **5.8** (as declared in `EclipseGame.uproject`; verify the exact installed Epic release before generation/build).
- Target: Android / ARM64.
- Initial rendering intent: Mobile Forward, scalable settings.
- Input: legacy axis/action bindings are configured in `Config/DefaultInput.ini`; Enhanced Input plugin is enabled but no authored Input Mapping Context assets are included.
- Project module: `EclipseGame`.

## Startup and test arena
- The project startup map is set to the engine's `/Engine/Maps/Entry` map.
- `AEclipseGameMode::BeginPlay` spawns a temporary C++ greybox arena, one prototype enemy, and a directional light.
- The arena is runtime-generated; it is **not** a saved `.umap` level asset.

## Open in Unreal
1. Use a supported workstation with Unreal Engine 5.8 installed.
2. Open `EclipseGame.uproject` in Unreal Editor.
3. Allow Unreal to generate project files and compile the `EclipseGame` module.
4. Confirm the Entry startup map loads and the runtime greybox appears.
5. Verify player movement, camera, touch HUD, enemy perception and combat in PIE.
6. Configure the Android SDK/NDK versions required by that UE 5.8 installation.
7. Package an APK and test it on a physical Android device.

## Current limitations
- No character mesh, animation, authored enemy/boss art, or world art is included; the player and test enemy use temporary engine cube meshes.
- The runtime arena is only a greybox. No production world, saved level, navmesh, boss arenas, or authored environment assets are included.
- The mobile HUD is created in C++ and its buttons are wired to gameplay functions, but touch layout and usability have not been verified on a device.
- Android SDK/NDK signing and packaging have not been run.
- GitHub Actions performs static source/configuration checks only. It does **not** compile or launch Unreal.
- This scaffold has not been compiled by Unreal and is not evidence of engine compatibility.
- Do not store signing keys, credentials, or private tokens in this repository.

## Next implementation milestone
Compile and launch this scaffold in an actual Unreal Engine 5.8 environment. Only after that succeeds should the temporary greybox be replaced with a saved level and production character, enemy, animation, and environment assets.
