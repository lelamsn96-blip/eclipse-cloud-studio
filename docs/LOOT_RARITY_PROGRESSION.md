# ECLIPSE loot and equipment progression foundation

## Added source systems
- Item rarity tiers: Common, Uncommon, Rare, Epic, Legendary and Mythic.
- Item carry weight and total inventory weight calculation.
- Equipped armor defense bonus now reduces incoming damage, with a minimum of one damage for positive hits.
- A proximity pickup actor accepts an item payload, detects the player and transfers the item into the inventory.
- Enemy base exposes configurable loot pickup class, item payload and drop chance. On defeat it spawns the configured pickup when the chance succeeds.
- Starter equipment has rarity and weight metadata.

## Required Unreal Editor setup
To make enemy drops appear in a level, create a Blueprint child of AEclipseItemPickup, then set each enemy Blueprint's LootPickupClass, LootItem and LootDropChance. The enemy base cannot spawn a pickup unless a pickup class is assigned. The pickup currently has a glow light and overlap sphere; a mesh, rotating animation, rarity-specific material and world pickup prompt remain art/UI tasks.

## Not yet complete
- No full rarity-colored inventory interface, item icon assets, equipment comparison, weapon-specific movesets, upgrades, upgrade materials, merchant purchases, item selling, consumables, status effects, save/load, loot tables per enemy family, or boss guaranteed drops.
- Weight is tracked but does not yet alter movement or dodge behavior.
- The drop system is configurable but is not populated with per-enemy loot by default.
- No Unreal compile, in-editor test, Android test, or APK build has been performed.
