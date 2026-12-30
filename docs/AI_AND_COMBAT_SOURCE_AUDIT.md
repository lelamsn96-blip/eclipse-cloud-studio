# ECLIPSE 5.8 — AI and combat source audit

Branch: `experiment/unreal-5.8`

This is a source-level audit only. It is not an Unreal Editor compile, gameplay test, Android package, or device test.

## Changes made during this audit

- Enemy sight configuration now uses the authored `DetectionRange` value instead of a separate hard-coded sight radius. The default is aligned to the previous 3,600-unit base sight range; Hunter's existing 1.20 multiplier and Elite perception multiplier remain applied.
- Player dodge and weapon-attack actions now report hearing stimuli through Unreal AI Hearing, so enemies with hearing configured can investigate those actions.
- Cancelling an enemy attack telegraph clears pending ambush damage, preventing a later unrelated attack from inheriting the ambush multiplier.
- Boss attack telegraphs now use the base enemy telegraph-cancellation hook. A poise stagger, death, or end-play cancellation can therefore stop the boss timer too, instead of only cancelling normal enemy attacks.
- Patrol and retreat navigation requests are tracked so accepted MoveTo requests are not restarted every Tick.
- The map overlay is now opened from the WORLD MAP menu entry, updates the player marker from world coordinates, and renders up to 12 nearby tagged checkpoints, boss gates, and landmarks (`MapCheckpoint`, `MapBossGate`, `MapLandmark`).

## Current behavior coverage

- Sight: configured through AI Perception with behavior/rank modifiers and a visibility line trace before combat.
- Hearing: configured through AI Perception; player dodge and weapon attacks now emit noise events. Footsteps, sprinting, environmental distractions, and weapon impacts are not yet wired to noise events.
- Search: last-known location and a short investigation-memory window.
- Group pressure: one nearest alerted enemy commits to direct attack; nearby allies try to pressure from side angles. This is lightweight coordination, not a full squad blackboard/formation system.
- Patrol: random points around each enemy's spawn location; requires a NavMesh and a working AIController.
- Ambush: Hunter, Skirmisher, and Elite profiles can prepare one first lunge when they acquire a player who is not facing them.
- Retreat: selected agile/ranged profiles can make one low-health retreat attempt per encounter.
- Evasion: chance-based lateral/backward response during player attack startup; not animation- or hitbox-predicted.
- Combat: timed startup/recovery, limited light combo buffering, weapon class modifiers, poise and stagger, dodge invulnerability, guard, parry, and charged heavy attack.
- Bosses: six archetypes, three health phases, telegraphed attack patterns, and boss-specific reward values.

## Remaining gaps and risks

1. No Unreal 5.8 compile has been run. Header/API compatibility remains unverified.
2. No authored Unreal level, NavMesh, enemy Blueprint placements, meshes, skeletons, animation blueprints, montages, hitbox traces, projectile actors, VFX, or audio assets are included in this source-only test.
3. Ranged enemy and several boss patterns currently resolve as timed direct-damage checks rather than real projectiles, cones, or animated hit volumes.
4. The map now has live tagged-location markers and a coordinate-based player marker, but its region artwork/labels are still illustrative. Roads, explored-area fog, discovery state, terrain contours, and true world-map geometry are not implemented.
5. Group coordination scans active enemies and is not yet a scalable squad manager. Large enemy counts need profiling.
6. Mobile controls use legacy axis/action bindings plus UMG touch buttons. Enhanced Input is enabled in the project, but mapping contexts and touch-specific Enhanced Input assets have not been authored.
7. Hearing does not yet include footsteps, sprint, environmental sounds, or world-object noise sources.
8. Boss and enemy attack geometry is simplified; final combat feel needs animation-timed hit windows and authored collision traces.
9. No automated test currently verifies AI navigation, perception, damage, stagger, or boss phase transitions inside Unreal.

## Required engine-side verification

1. Open the branch in Unreal Engine 5.8 and compile the `EclipseGame` module.
2. Create a test map with a NavMeshBoundsVolume, a player start, one enemy of each behavior, and one boss.
3. Verify sight occlusion, hearing stimuli, investigation, patrol arrival/pause, retreat, evasion, and group pressure.
4. Verify player dodge, guard, parry, charged heavy, poise stagger, and boss telegraph cancellation.
5. Verify touch controls at multiple Android aspect ratios.
6. Only after those pass, add real map landmarks and authored attack assets, then package and test on a physical Android device.


## Follow-up source correction — boss line of sight

- Boss attack resolution now performs a visibility-channel trace from the boss toward the player's upper body before applying damage.
- Solid level geometry can therefore block boss melee and ranged-pattern damage instead of allowing hits through walls.
- This is still a source-level correction only. It requires Unreal 5.8 compilation and in-level collision testing; it does not create real projectile actors or animation-timed attack hitboxes.


## Follow-up HUD correction — active boss encounter

- The boss health bar no longer selects the first living boss in the world.
- It now selects the nearest living boss that has visual contact with the player or has an active attack telegraph.
- This prevents a distant, inactive boss from occupying the boss HUD before the encounter begins.
- Requires in-engine validation; no Unreal compile or gameplay test has been run.
