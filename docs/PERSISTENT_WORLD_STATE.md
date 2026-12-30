# Persistent World State — UE 5.8 experiment

## Implemented in source
- The existing `EclipseSaveSlot` now carries world-state collections:
  - `DefeatedBossKeys`
  - `UnlockedShortcutKeys`
  - `DiscoveredLandmarkKeys`
- Player progression saves load the existing save object before updating character fields. This prevents ordinary inventory, currency, health or checkpoint saves from erasing world-state arrays.
- Boss actors have an editable `PersistentBossKey`. On defeat, the boss key is added uniquely to the save slot. On a later world load, the boss checks the key and destroys itself if already defeated.
- For reliable persistence, every placed boss must be assigned a deliberate unique key, for example:
  - `Boss_HollowMarshal`
  - `Boss_MireCrownedMatriarch`
  - `Boss_BellTowerColossus`
  - `Boss_VeiledStarSeer`
  - `Boss_TempestWyrm`
  - `Boss_EclipseSovereign`

## Not yet wired
- Shortcut actors do not yet read/write `UnlockedShortcutKeys`.
- Landmark discovery actors do not yet read/write `DiscoveredLandmarkKeys`.
- Gates, doors, lifts, bridges and region streaming are not yet driven by saved world state.
- Boss defeat persistence has not been tested in Unreal Editor or a packaged build.

## Integration rules for upcoming actors
- Each shortcut/gate/landmark must have an explicit stable FName key; do not rely on transient runtime object names.
- A shortcut's state must be applied during actor initialization before player interaction.
- Discovery should be saved only after the player genuinely reaches or activates the landmark.
- Boss keys must be unique across all streamed levels and must remain unchanged when actors are renamed.
- Save writes should preserve all other save fields by loading the existing `UEclipseSaveGame` object first.

## Verification status
Static source inspection only. No Unreal Header Tool, C++ compile, editor launch, save/load runtime test, Android package, or device test has been run. The default UE 5.7 branch is untouched; these changes belong only to `experiment/unreal-5.8`.
