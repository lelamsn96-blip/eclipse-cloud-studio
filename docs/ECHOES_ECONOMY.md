# ECLIPSE — Echoes Economy Foundation

## Implemented in C++

- `GetEchoes()` exposes the current currency amount to gameplay code and Blueprints.
- `AddEchoes(int32)` adds positive amounts and persists the result.
- `TrySpendEchoes(int32)` rejects negative prices and insufficient balances; successful purchases deduct and persist the amount.
- Enemy experience rewards currently also grant the same number of Echoes through the progression path.
- Echoes are already included in the local SaveGame record.

## Merchant integration contract

A merchant or shop widget should:
1. Read the balance through `GetEchoes()`.
2. Display an item's price and stock.
3. Call `TrySpendEchoes(Price)` before granting the item.
4. Grant the item only when the spend call returns true.
5. If item delivery fails, refund with `AddEchoes(Price)`.

The transaction must be executed on the game thread and should validate stock, item identity, and price on the authoritative merchant actor. A UI-only price check is not sufficient.

## Not yet implemented

- Merchant NPC actor and interaction range.
- Shop inventory, prices, stock limits, buy/sell screens.
- Refund-safe atomic purchase transaction and transaction tests.
- World vendors, upgrade materials, and weapon reinforcement.
- Cloud save or cross-device synchronization.

## Validation status

Source changes are committed, but no Unreal Engine build, editor run, Android package, or in-game merchant test has been performed. Do not treat this foundation as a playable shop.
