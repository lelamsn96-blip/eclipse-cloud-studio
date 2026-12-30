# ECLIPSE inventory and equipment foundation

## Implemented in source
- A typed item record stores a stable ID, display name, description, category, attack bonus, defense bonus, and quantity.
- Character inventory accepts items and stacks quantities when the same item ID is added.
- Weapon, armor, and relic equipment slots are tracked independently.
- Equipping validates that the item exists and belongs to a supported category.
- Equipped weapon and relic attack bonuses are applied to light and heavy attack damage.
- The mobile menu's Inventory and Equipment entries now display the character's actual runtime item/equipment data.
- Three starter items are seeded at BeginPlay to exercise the foundation: Ashen Straightblade, Wanderer's Mail, and Ember Sigil.

## Not implemented yet
- Item pickup actors, enemy loot tables, randomized drops, item icons/art, item rarity, weight/load thresholds, weapon movesets, upgrade materials, armor damage mitigation, relic passive effects, item comparison, discard/use actions, persistence/save-load, and a full grid/list UI.
- Armor currently records a defense bonus but does not yet reduce incoming damage.
- Inventory and equipment descriptions are functional data views, not the finished Souls-style inventory screen.

## Validation
These are source changes only. Unreal compilation, runtime interaction, and Android packaging have not been performed or verified.
