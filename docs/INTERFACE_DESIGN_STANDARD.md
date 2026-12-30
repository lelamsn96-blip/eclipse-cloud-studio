# ECLIPSE interface design standard

## Direction

The interface uses an original dark-fantasy visual identity: restrained charcoal surfaces, aged-metal framing, muted parchment text, deep crimson for health, and warm brass for stamina or selected accents. It must communicate clearly on a phone and must not reproduce another game's exact layout, icons, artwork, typography, or screen composition.

## Screen families

1. **In-game HUD** — vitality and endurance bars, quick item/weapon slots, interaction prompts, target lock feedback, boss health display, and contextual notifications.
2. **Pause / system menu** — resume, inventory, character status, equipment, map, settings, and return-to-title confirmation.
3. **Inventory** — item categories, item details, comparison, equip/unequip, discard confirmation, and capacity information.
4. **Equipment** — weapon hand slots, armor slots, rings/relics, defensive values, requirements, and upgrade state.
5. **Character status** — level, attributes, derived combat statistics, resistances, and progression currency.
6. **Map** — discovered regions, landmarks, checkpoints, gates, and player position; undiscovered areas remain obscured.
7. **Dialogue / merchants** — readable dialogue, trade, purchase confirmation, and unavailable-item feedback.
8. **Boss encounter** — boss identity and health, phase transitions, and clear victory/defeat feedback.
9. **Death / checkpoint** — death state, respawn feedback, lost-currency recovery indicator, and checkpoint activation.
10. **Title / loading / settings** — new game, continue, accessibility, graphics, audio, controls, language, and loading hints.

## Mobile interaction requirements

- Touch targets must be comfortably sized and spaced.
- Critical combat controls stay reachable without covering the player or enemy.
- Menus support touch scrolling and clear back/close behavior.
- Important actions require confirmation when they can permanently discard or overwrite progress.
- UI scale and safe-area layout must adapt to different Android aspect ratios and screen cutouts.
- Text contrast and icon meaning must remain clear at phone size.
- The game must pause or correctly manage input focus when full-screen menus open.

## Production sequence

1. [x] Add a runtime mobile HUD with vitality/endurance bars and core combat buttons.
2. [x] Add a pause/menu shell with Inventory, Equipment, Character Status, World Map, and Settings navigation entries.
3. [ ] Replace menu placeholder descriptions with real inventory, equipment, status, map, and settings pages.
4. [ ] Add interaction prompts, quick slots, target feedback, and boss health widget.
5. [ ] Add dialogue, merchant, save/load, and connect every screen to real game data.
6. [ ] Test touch layout and performance on physical Android devices.

## Current implementation evidence

The runtime HUD source creates vitality and endurance bars, Dodge, Lock, Light, and Heavy action buttons, plus a MENU button. The menu shell opens a paused overlay and provides navigation entries for Inventory, Equipment, Character Status, World Map, and Settings. Those entries currently show honest placeholder descriptions; they are not yet connected to real game data. This is a source-level change only: it has not been compiled or visually tested in Unreal, and it is not evidence that the full screen family is implemented.
