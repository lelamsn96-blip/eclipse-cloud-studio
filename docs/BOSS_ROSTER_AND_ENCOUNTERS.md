# ECLIPSE Boss Roster and Encounter Framework

## Runtime boss framework

`AEclipseBossBase` extends `AEclipseEnemyBase` and provides:
- Named boss identity and a `Boss` tag.
- Boss title and health bar in the mobile HUD.
- Three health-threshold phases (default: 65% and 30%).
- Phase changes tune damage, attack tempo and movement speed.
- `OnBossPhaseChanged` Blueprint event for phase animation, audio, effects and arena changes.
- Boss rewards on defeat: 500 XP and 900 Echoes; final boss: 2,500 XP and 5,000 Echoes, in addition to the base enemy XP award.

## Telegraph and timing framework

Boss attacks now use a readable warning window instead of applying their gameplay effect immediately:
1. The boss selects its current archetype/phase pattern.
2. `OnBossAttackTelegraphStarted(AttackPattern, WarningSeconds, Phase)` fires for Blueprint presentation.
3. The mobile HUD displays the warning label, current phase and remaining seconds.
4. When the timer completes, the target is checked again. If the target is no longer valid, is defeated, has moved beyond the pattern's range, or is outside the required facing direction, the attack does not connect.
5. `OnBossAttackResolved(AttackPattern, bHitTarget)` fires after resolution.

The timer is managed with Unreal's world timer manager and is cleared if the boss is defeated or leaves play. See Epic's [Gameplay Timers documentation](https://dev.epicgames.com/documentation/unreal-engine/gameplay-timers-in-unreal-engine).

| Archetype | Telegraph label | Base warning |
|---|---|---:|
| DreadKnight | Quick Strike / Heavy Impact | 0.44 s |
| AshenBeast | Quick Strike / Lunge | 0.38 s |
| GraveColossus | Heavy Impact | 0.72 s |
| RiftOracle | Arcane Burst / Eclipse Wave | 0.55 s |
| StormWyvern | Wing Sweep / Lunge | 0.62 s |
| EclipseSovereign | Quick Strike / Eclipse Wave / Heavy Impact | 0.58 s |

Phase III slightly shortens the internal wind-up. The player receives no numeric countdown or attack-name prompt. The wind-up must be communicated through authored animation and sound; timing values are prototype targets.

Blueprint hooks:
- `OnBossAttackTelegraphStarted`: start a tell animation, warning sound, material cue or ground indicator.
- `OnBossAttackResolved`: play the impact/recovery presentation and branch on whether the target was hit.
- `OnBossAttackTelegraphCancelled`: clear warning presentation if the boss is defeated or removed.
- `OnBossPhaseChanged`: switch phase-specific animation, audio, effects and arena state.

## Optional boss roster

| Boss | Archetype | Encounter identity |
|---|---|---|
| The Hollow Marshal | DreadKnight | Armored duelist with a quicker warning window. |
| The Mire-Crowned Matriarch | AshenBeast | Fast beast with a short warning and a lunge pattern in later phases. |
| The Bell-Tower Colossus | GraveColossus | Slow, high-health encounter with the longest warning window. |
| The Veiled Star-Seer | RiftOracle | Ranged magical pattern with a distinct warning label. |
| The Tempest Wyrm | StormWyvern | Mobile encounter with a wing-sweep warning. |

## Final boss

**The Eclipse Sovereign** uses the `EclipseSovereign` archetype and is automatically marked as the final boss.
- Phase I: Quick Strike warning.
- Phase II: Eclipse Wave warning.
- Phase III: Heavy Impact warning and a shorter warning window.
- Phase transitions use the same default health thresholds and can be tuned per Blueprint.

## Unreal setup still required

The C++ archetypes are reusable foundations, not finished placed encounters. For each roster entry:
1. Compile the Unreal project.
2. Create a Blueprint child of `AEclipseBossBase`.
3. Select the matching `BossArchetype` and set its skeletal mesh, animation Blueprint, capsule, movement tuning, sounds, materials and effects.
4. Configure inherited loot fields (`LootPickupClass`, `LootItem` and `LootDropChance`).
5. Place the Blueprint in its arena map and build the arena, fog, lighting, gates, checkpoints and encounter triggers.
6. Implement the Blueprint events above to connect warnings and phase changes to actual animation, audio and effects.

The final boss uses `BossArchetype = EclipseSovereign`. Its final-boss flag and title are assigned by C++ at runtime.

## Current limitations

- These are source-level gameplay prototypes; no Unreal Editor compile or Android package has been produced.
- No boss skeletal meshes, animation montages, AI Behavior Trees, navigation setup, actual projectile actors, arena maps, fog, gates, music or VFX are included.
- The current attack resolution is a delayed single-target range/facing check, not animation-notify-synchronized hitboxes, projectile simulation or a full area-effect system.
- The HUD displays the first living boss it finds. Multi-boss encounters and encounter activation/deactivation are not implemented.
- Boss placement, optional-boss rewards and final-boss progression gates still need to be authored in Unreal maps.
- The GitHub Actions workflow validates the studio repository and its Python/JavaScript tooling; it does not compile Unreal C++ or package Android builds.
