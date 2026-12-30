# ECLIPSE — Weapon Upgrade System

## Implemented foundation

- Weapon items carry a persistent `UpgradeLevel` field.
- Maximum upgrade level is +10.
- Each successful upgrade adds the configured attack increase to the weapon's `AttackBonus`.
- The character upgrade transaction validates the weapon, material, material quantity, Echoes balance and upgrade cap before changing resources.
- The inventory array is already included in the save object, so weapon upgrade level and upgraded attack bonus persist with the existing local save slot.
- The merchant actor exposes a blacksmith upgrade operation and a cost-description function.

## Default blacksmith costs

The merchant defaults are configurable in the actor:

- Base cost: 60 Echoes.
- Additional Echoes per existing upgrade level: 45.
- Material: `ember_shard`.
- Base material cost: 1 shard.
- Material cost increases by 1 for each three completed upgrade levels.
- Attack increase: +3 per successful upgrade.
- Maximum: +10.

Examples:
- +0 to +1: 60 Echoes and 1 Ember Shard.
- +1 to +2: 105 Echoes and 1 Ember Shard.
- +3 to +4: 195 Echoes and 2 Ember Shards.

## Weapon paths added

The blacksmith now accepts a path choice. A weapon locks to the first path selected; later upgrades must use that same path.

- **Standard:** +3 physical attack per upgrade.
- **Heavy:** +5 physical attack per upgrade, with an increasing stamina-cost multiplier (8% per completed level).
- **Keen:** +4 physical attack per upgrade.
- **Fire:** +2 physical attack and +4 stored fire damage per upgrade.
- **Arcane:** +2 physical attack and +4 stored arcane damage per upgrade.
- **Lightning:** +2 physical attack and +4 stored lightning damage per upgrade.

The elemental values are currently stored on the weapon but are not yet applied through separate enemy resistance/damage channels. They must not be presented as fully functioning elemental combat until that combat pipeline is implemented. Weapon paths are also not yet restricted by per-weapon compatibility data.

## Weapon class combat profiles (prototype tuning)

Weapon items now carry a persistent `WeaponClass` field. The current runtime melee profile applies different damage, stamina, cooldown and reach multipliers:

| Weapon class | Damage | Stamina | Cooldown | Reach |
|---|---:|---:|---:|---:|
| Straight sword | 1.00x | 1.00x | 1.00x | 1.00x |
| Dagger | 0.72x | 0.55x | 0.62x | 0.72x |
| Greatsword | 1.55x | 1.65x | 1.45x | 1.25x |
| Spear | 0.90x | 1.10x | 1.10x | 1.65x |
| Axe | 1.25x | 1.35x | 1.20x | 1.00x |
| Hammer | 1.45x | 1.60x | 1.35x | 0.95x |
| Curved sword | 0.90x | 0.80x | 0.75x | 0.95x |

These are initial tuning values, not final balance. All classes still use one generic melee overlap and select the nearest enemy. Weapon-specific animation montages, hit frames, charged attacks, thrust traces, backstabs, and impact reactions are not implemented yet. A prototype poise/stagger system is now implemented as described below. Ranged weapons are not part of this melee profile.

## Timed attacks and buffered light combos

The generic instant hit has been replaced by a timed attack sequence: stamina is paid on startup, a hit query resolves after the weapon-specific startup delay, and recovery blocks immediate repeat attacks. Light attacks can buffer the next input during a combo window, with up to three chained hits. Combo follow-ups receive modest damage and timing changes. Heavy attacks are single committed attacks and cannot chain into the light combo.

Weapon class profiles now also define distinct startup and recovery timing: daggers are very quick, greatswords and hammers are slow commitments, and spears trade speed for reach. The hit check still uses a sphere overlap rather than a weapon-socket sweep, and there are no actual animation montages or animation-notify windows yet. Those require authored/imported animation assets and Blueprint/AnimBP setup; timing values here are gameplay placeholders.

## Unreal setup still required

1. Compile the Unreal project in an Unreal Engine 5.7 environment.
2. Create a Blueprint child of `AEclipseMerchant` for the blacksmith and place it in a test map.
3. Set each weapon item's `WeaponClass` to its intended class (for example `Dagger`, `Greatsword`, or `Spear`). Add a separate `ember_shard` item to enemy loot or a world pickup. Its category should be a non-equipment material category such as `Material`.
4. Configure the blacksmith's upgrade values in the Blueprint defaults.
5. Call `UpgradeWeapon(Buyer, WeaponItemId, Path)` from the future blacksmith UI, and use `GetUpgradeCostDescription(Buyer, WeaponItemId)` to display the next cost.
6. Test successful upgrades, insufficient Echoes, missing materials, wrong item category, max level, save/load and mobile interaction.

## Limitations

- The blacksmith has no in-world mesh, animation, dialogue, proximity prompt or finished shop screen yet.
- No Ember Shard drop table is configured by default; a level designer must assign the item to enemy loot or place pickups.
- The system has not been compiled or run in Unreal in this environment. No Android APK or gameplay test has been produced.
- Existing saves should retain their inventory data; older item records naturally begin with the new field's default value of zero.


## Enemy poise, stagger and player parry prototype

Enemies now have a poise meter separate from health. Player attacks apply poise pressure in addition to health damage; heavy attacks, hammers and greatswords apply more pressure, while daggers apply less. Poise begins recovering after a short delay. Breaking poise staggers the enemy briefly, interrupts its movement/attack loop, then restores its poise when it recovers.

A dedicated mobile PARRY button opens a short 0.22-second timing window with a cooldown. If an enemy hit lands during that window, the player takes no damage and the attacker receives a large poise hit. This is a timing prototype, not a finished animation-based parry: enemy attacks are still immediate and there are no parry sparks, sound, camera effects, guard animations, or bespoke boss rules. The button is tap-based and is not a held block.

These mechanics are source-level additions only. They still require Unreal compilation, gameplay tuning, animation/VFX/audio integration and Android device testing.
