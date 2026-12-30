# ECLIPSE save system foundation

## Implemented
- Added `UEclipseSaveGame` data object for inventory, equipped weapon/armor/relic, level, experience, Echoes, max vitality/endurance and checkpoint transform.
- Character loads saved progress from the `EclipseSaveSlot` slot at startup when it exists.
- Inventory additions, equipment changes, consumable use, experience gains, checkpoint activation, received damage and respawn trigger a save.
- If no save exists, the starting loadout and three Ashen Flask uses are initialized as the first session state.

## Limitations and next work
- This is a local Unreal SaveGame slot, not cloud synchronization or cross-device account saving.
- Save writes are synchronous and have not been profiled on Android.
- Save versioning, migration, corruption recovery, multiple character slots and save UI are not implemented.
- Current health/stamina are restored to their maxima on load; exact resource values are not persisted.
- No Unreal compile, runtime test, or Android package test has been performed.
