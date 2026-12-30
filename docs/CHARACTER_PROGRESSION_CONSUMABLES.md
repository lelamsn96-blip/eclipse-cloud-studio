# ECLIPSE character progression and consumables

## Implemented in source
- Added an Ashen Flask consumable to the starting inventory (3 uses, restores 45 vitality per use).
- Added a dedicated FLASK touch button connected to the character inventory item.
- Consumables are removed from the inventory when their quantity reaches zero.
- Defeating an enemy grants 35 experience and 35 Echoes.
- Experience advances character level. Each level increases maximum vitality by 12 and maximum endurance by 4, then restores both resources.
- Character Status menu now displays level, current/required experience, Echoes, vitality, endurance, attack and defense.

## Current limitations
- Echoes are currently a simple earned currency counter; death loss, recovery markers, purchasing and saving are not implemented.
- Level-up stat growth is automatic; attribute allocation and respec are not implemented.
- Flask currently restores vitality only; animation, use sound, refill at checkpoint and upgrade tiers are not implemented.
- Progression and inventory are runtime-only and reset when the game session restarts. Persistent save data is still required.
- The source has not been compiled in Unreal Engine or tested on an Android device.
