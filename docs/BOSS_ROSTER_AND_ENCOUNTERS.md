# ECLIPSE Boss Roster and Encounter Framework

## Runtime boss framework
AEclipseBossBase extends AEclipseEnemyBase and adds:
- A named boss identity and a Boss tag.
- A separate boss health bar and title on the mobile HUD.
- Three health-threshold phases (default thresholds: 65% and 30%).
- Phase changes increase attack damage, attack tempo and movement speed.
- A Blueprint event, OnBossPhaseChanged, for phase VFX, audio, animation and arena changes.
- Boss rewards on defeat: 500 XP and 900 Echoes; final boss: 2,500 XP and 5,000 Echoes, in addition to the base enemy XP award.

## Optional boss roster

| Boss | Archetype | Combat identity |
|---|---|---|
| The Hollow Marshal | DreadKnight | Armored duelist; chained strikes; gains a follow-up strike in phase two. |
| The Mire-Crowned Matriarch | AshenBeast | Fast beast; closes distance with a lunge and punishes nearby players. |
| The Bell-Tower Colossus | GraveColossus | Slow heavy hitter; high health and poise; long recovery between attacks. |
| The Veiled Star-Seer | RiftOracle | Mid-range caster profile; attacks from a larger engagement distance. |
| The Tempest Wyrm | StormWyvern | Mobile frontal assault profile with a long engagement range. |

## Final boss
**The Eclipse Sovereign** uses the EclipseSovereign archetype and is automatically marked as the final boss.
- Phase I: paired melee pressure.
- Phase II: stronger area-range attack profile.
- Phase III: highest damage phase with an additional forward pressure attack.
- Three phase thresholds are shared with the other boss framework and can be tuned per Blueprint.

## Unreal setup still required
The C++ archetypes are reusable foundations, not finished placed encounters. For each roster entry:
1. Compile the Unreal project.
2. Create a Blueprint child of AEclipseBossBase.
3. Select the matching BossArchetype and set its skeletal mesh, animation Blueprint, capsule, movement tuning, sounds, materials and effects.
4. Configure inherited loot fields (LootPickupClass, LootItem and LootDropChance).
5. Place the Blueprint in its arena map and build the arena, fog, lighting, gates, checkpoints and encounter triggers.
6. Implement OnBossPhaseChanged in the Blueprint for phase-specific animation, audio, VFX and arena events.

The final boss uses BossArchetype = EclipseSovereign. Its final-boss flag and title are assigned by C++ at runtime.

## Current limitations
- No boss skeletal meshes, animation montages, AI Behavior Trees, navigation setup, projectiles, arena maps, fog, gates, music or VFX are included yet.
- Boss attack profiles are gameplay prototypes built from direct damage calls and simple movement; they do not yet have telegraph windows or animation-synchronized hitboxes.
- The HUD displays the first living boss it finds. Multi-boss encounters and encounter activation/deactivation are not implemented.
- Boss placement, optional-boss rewards and final-boss progression gates still need to be authored in the Unreal maps.
- No Unreal compilation or Android gameplay test has been run.
