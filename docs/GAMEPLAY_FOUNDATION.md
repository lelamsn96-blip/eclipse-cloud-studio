# ECLIPSE gameplay foundation

This milestone adds the first C++ gameplay systems to the Unreal project scaffold.

## Included

- Third-person follow camera and character movement.
- Stamina pool (100 default) with passive regeneration.
- Dodge action: costs 25 stamina, uses the current movement direction, and has a short cooldown.
- Target lock toggle: searches for actors tagged `Enemy` within the configured range and smoothly turns the controller toward the target.

## Current input bindings

These are temporary keyboard/editor test bindings:
- Move: WASD or arrow keys.
- Camera: mouse.
- Dodge: Space.
- Lock-on toggle: Q.

## Important setup for lock-on

Any enemy actor intended to be lockable must have the actor tag `Enemy` in its Details panel. This is only target selection and camera tracking; it is not an enemy AI or combat system.

## Not implemented yet

- Android touch HUD / virtual joystick and on-screen action buttons.
- Stamina bar and lock-on reticle UI.
- Attack combos, hit detection, damage, enemy AI, animation montages, sound, VFX.
- A playable level, final character mesh, rig, or animation assets.
- Unreal compilation, editor validation, device testing, and APK packaging.

This is source-code progress only. GitHub file commits do not prove that Unreal can compile or that an Android build runs. The next milestone should add mobile input/UI and a minimal test arena, then validate in a real Unreal 5.7 environment.
