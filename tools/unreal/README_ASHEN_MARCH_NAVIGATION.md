# Ashen March navigation setup

Run `SetupAshenMarchNavigation.py` after `BuildAshenMarchGreybox.py` in the Unreal Editor Python environment.

It adds:
- A broad `NavMeshBoundsVolume` placeholder for the region.
- Two `TargetPoint` checkpoint anchors tagged `MapCheckpoint`.
- A Cinderwatch boundary anchor tagged `MapBossGate`.
- Three landmark anchors tagged `MapLandmark`.

## Required editor validation

1. Inspect the NavMeshBoundsVolume brush bounds. The scale in this script is an initial estimate, not a verified coverage guarantee.
2. Ensure the level has a compatible Recast navigation system and that navigation generation is enabled.
3. Build navigation and enable the editor's navigation visualization. Confirm the walkable surface covers each intended route and does not bridge cliffs, gaps, or inaccessible spaces.
4. Inspect slopes and height transitions manually. A bounds volume does not make terrain walkable.
5. Confirm the tagged TargetPoints are detected by the existing map marker query, then verify that markers are not shown as discovered to the player until the discovery system is implemented.

## Not implemented by this script

TargetPoints are not bonfires or functioning checkpoints. There is no rest interaction, respawn, enemy reset, healing, fast travel, boss-door lock, region streaming, discovery persistence, or save-game integration. Those require gameplay classes and in-editor tests.


## Functional checkpoint pass

The gameplay module now includes AEclipseCheckpoint. After the C++ module compiles, run ConvertAshenMarchCheckpoints.py to replace the two AM CP01 / AM CP02 TargetPoint anchors with checkpoint actors.

When the player enters a checkpoint's activation sphere, it:
- Stores the checkpoint actor transform as the respawn transform.
- Restores player health and stamina.
- Clears several active combat states and saves progress to EclipseSaveSlot.
- Resets living AEclipseEnemyBase actors to their original transforms and restores their health and poise.

This first pass activates automatically on entering the sphere and can be used again after the player leaves and re-enters; it is not yet a deliberate interact-to-rest bonfire. Defeated enemies are not recreated, because that requires a persistent enemy spawn/encounter manager. The checkpoint actor also has a simple cylinder placeholder, not final art or VFX.

## Validation still required

Compile the Unreal module, run both setup scripts in the editor, confirm overlap events fire, verify checkpoint save/load after restarting the game, test death and respawn, and check enemy reset behavior. No Unreal compile or runtime test has been performed by this repository update.


## Defeated enemy respawn pass

Each functional checkpoint captures a local roster of enemy classes and their original transforms during BeginPlay. On checkpoint rest or player respawn, the checkpoint:
- Resets living enemies in its captured roster.
- Recreates defeated or expired enemies from their original class and transform.
- Leaves enemies outside its capture radius alone.

The default capture radius is 4,200 Unreal units and can be adjusted per checkpoint in the editor. This is an initial local-region solution for enemies already present when the checkpoint begins play. Enemies spawned later by encounter scripts, bosses, one-time NPCs, loot persistence, and save/load persistence of enemy defeat state still need dedicated encounter-state handling. Test overlapping checkpoint radii and actor spawn collision in the actual level.

Boss subclasses are captured as encounter actors so living bosses can reset after player death/rest, but their per-class respawn policy is false after defeat: a defeated boss is not recreated by this local checkpoint roster. Persistent boss-defeat state across a full game restart still needs to be stored in the save game / world-state system.
