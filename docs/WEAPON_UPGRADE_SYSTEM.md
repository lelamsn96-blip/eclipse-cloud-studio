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

## Unreal setup still required

1. Compile the Unreal project in an Unreal Engine 5.7 environment.
2. Create a Blueprint child of `AEclipseMerchant` for the blacksmith and place it in a test map.
3. Add a separate `ember_shard` item to enemy loot or a world pickup. Its category should be a non-equipment material category such as `Material`.
4. Configure the blacksmith's upgrade values in the Blueprint defaults.
5. Call `UpgradeWeapon(Buyer, WeaponItemId)` from the future blacksmith UI, and use `GetUpgradeCostDescription(Buyer, WeaponItemId)` to display the next cost.
6. Test successful upgrades, insufficient Echoes, missing materials, wrong item category, max level, save/load and mobile interaction.

## Limitations

- The blacksmith has no in-world mesh, animation, dialogue, proximity prompt or finished shop screen yet.
- No Ember Shard drop table is configured by default; a level designer must assign the item to enemy loot or place pickups.
- The system has not been compiled or run in Unreal in this environment. No Android APK or gameplay test has been produced.
- Existing saves should retain their inventory data; older item records naturally begin with the new field's default value of zero.
