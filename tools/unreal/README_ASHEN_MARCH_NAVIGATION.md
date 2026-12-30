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
