# ECLIPSE combat foundation

## Implemented in source

- Player health starts at 150 and decreases through Unreal damage events.
- Player stamina starts at 100, regenerates at 18 per second, and is spent by dodge and melee attacks.
- A basic melee attack costs 18 stamina, deals 28 damage, and has a 0.55 second cooldown.
- The melee query checks nearby Pawn actors in front of the player and damages the nearest actor tagged `Enemy`.
- `AEclipseEnemyBase` is a reusable enemy Character base with 90 health, 1100-unit detection range, simple pursuit, and a 12-damage attack every 1.5 seconds while close.
- Defeated enemy actors stop moving, disable collision, and are removed after 2.5 seconds.
- The mobile HUD displays player health and stamina and its ATTACK button now calls the melee attack function.

## How to use checkpoints

1. Place an `AEclipseCheckpoint` actor in the level where the player should be able to save progress.
2. The player activates it by entering its overlap radius.
3. On death, the player respawns at the most recently activated checkpoint after a short delay.

The checkpoint actor currently has no custom 3D model, lighting, audio, save-game persistence, or visual activation feedback. Checkpoint state is runtime-only and resets when the level is restarted.

## How to use the enemy base

1. Create a Blueprint subclass of `AEclipseEnemyBase` in the Unreal Editor.
2. Assign a skeletal mesh and animation assets to that Blueprint.
3. Place an instance in a test level. The base class adds the `Enemy` tag and enables AI auto-possession.
4. Ensure the enemy capsule uses Pawn collision so the player's melee overlap query can find it.
5. Set the level's GameMode to the ECLIPSE game mode and place a player start.

## Not implemented / not verified

- No weapon meshes, attack animations, hit reactions, combo chains, blocking, parrying, poise, stagger, boss phases, loot, or death/respawn flow yet.
- Enemy movement is a basic direct pursuit, not navigation-mesh pathfinding; it can get stuck on obstacles.
- The source has not been compiled in Unreal Engine and no Android APK has been built or run. GitHub source commits are not proof of an Unreal build.
- A real level, character skeletal meshes, animation blueprints, materials, VFX, SFX, and environment assets still need to be authored/imported.
