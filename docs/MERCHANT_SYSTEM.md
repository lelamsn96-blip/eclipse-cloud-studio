# ECLIPSE — Merchant System Foundation

## Implemented source

- `AEclipseMerchant` is a placeable Unreal actor with configurable offers.
- Each offer contains an item definition, Echoes price, and stock count. Stock value `-1` means unlimited.
- `PurchaseItem` checks buyer validity, merchant range, item identity, price and stock; it deducts Echoes, grants the item, refunds the price if delivery fails, and reduces finite stock after success.
- `SellItem` checks seller validity, range, quantity and non-negative unit price. It prevents selling currently equipped items through the character inventory API, removes the requested quantity, and pays Echoes.
- `GetOfferList` exposes a simple text representation for a future merchant interface.
- Default sample offers are a restorative flask and an uncommon field blade. They are starter data, not final balance.

## Required editor setup

1. Create a Blueprint child of `AEclipseMerchant`.
2. Add a visible merchant mesh, animation, collision and interaction prompt.
3. Tune `Offers`, prices, stock, item stats and interaction range in the Blueprint defaults.
4. Place the actor in a test map.
5. Connect the future shop UI to `GetOfferList`, `PurchaseItem` and `SellItem`.

## Important limitations

- The actor has no merchant skeletal mesh, dialogue, animation, interaction prompt, or shop UI yet.
- Sales currently accept a unit price from the caller. The final shop must calculate resale prices from trusted merchant rules, not trust a user-editable UI value.
- Stock is currently runtime actor state and is not saved across sessions.
- Purchases and sales save the player's inventory and Echoes through the existing local SaveGame, but do not persist merchant stock.
- There is no atomic cross-save transaction or multiplayer authority implementation.
- No Unreal compilation, editor runtime test, or Android package test has been run.

This is the C++ transaction foundation, not a finished in-game merchant.
