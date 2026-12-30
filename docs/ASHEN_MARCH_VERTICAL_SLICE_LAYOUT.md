# ECLIPSE — Ashen March Vertical Slice World Layout

Status: authored layout specification for the first world slice. This is not an Unreal level asset and does not claim that terrain, meshes, navigation, lighting, or gameplay actors have been placed in-engine.

## 1. Purpose and scope

Ashen March is the first playable region and the production testbed for ECLIPSE's world design. It must prove that exploration, combat spaces, shortcuts, checkpoints, landmarks, map discovery, and mobile readability work together before the team expands to the other regions.

The region should feel like a connected piece of a much larger ruined kingdom. It is not a corridor and it is not a collection of disconnected combat arenas.

## 2. Spatial structure

Build the region as a broad, irregular basin with three elevation bands and a looped road network:

- Low ground: the Scorched Causeway, a dry riverbed, and the abandoned hamlet.
- Middle ground: the March Crossroads, a broken aqueduct, and the outer approach to Cinderwatch.
- High ground: the Watcher's Ridge, a ruined signal tower, and the visible Cinderwatch silhouette.

The player should be able to see at least two meaningful landmarks from the starting overlook, but not every route entrance.

### Named sub-areas

| ID | Area | Purpose | First-visit discovery |
|---|---|---|---|
| AM-01 | Ashfall Verge | Safe-ish opening space; teaches movement and camera | Starting overlook and first checkpoint visible |
| AM-02 | Scorched Causeway | First combat lane with cover and elevation changes | Main route clue points toward the distant keep |
| AM-03 | Hollow Hamlet | Optional exploration pocket with interiors and loot | Side paths, environmental story, one hidden cache |
| AM-04 | March Crossroads | Central navigation landmark and route choice | Player can identify three outgoing paths |
| AM-05 | Broken Aqueduct | Traversal challenge and shortcut loop | Lower passage reconnects to the crossroads |
| AM-06 | Watcher's Ridge | High-ground route and ranged-enemy sightline test | Signal tower visible from low ground |
| AM-07 | Cinderwatch Approach | Main-path combat gauntlet and gate threshold | Keep exterior dominates the skyline |
| AM-08 | Fenward Trail | Optional branch toward the Drowned Fen | Environmental clues, no forced boss encounter |
| AM-09 | Old Toll Tunnel | Locked-from-one-side shortcut back to AM-02 | Opened from the far side after exploration |

## 3. Route graph

The critical path is:

AM-01 -> AM-02 -> AM-04 -> AM-07 -> Cinderwatch boundary

The first optional loop is:

AM-02 -> AM-03 -> AM-04

The traversal/shortcut loop is:

AM-04 -> AM-05 -> AM-09 -> AM-02

The high-ground alternative is:

AM-04 -> AM-06 -> AM-07

The optional region branch is:

AM-04 -> AM-08 -> Drowned Fen transition

Do not make the high-ground route a simple free bypass. It should trade a more exposed traversal and a different enemy composition for a shorter approach. Both routes should reconnect before the Cinderwatch boundary.

The Old Toll Tunnel is initially barred from the AM-02 side. Reaching its far side from the aqueduct opens the return shortcut. The shortcut must remain open after checkpoint rest and save/load.

## 4. Landmark and checkpoint plan

Use stable actor IDs in the level data and map discovery system:

| Actor ID | Tag | Placement intent | Map behavior |
|---|---|---|---|
| CP-Ashen-01 | MapCheckpoint | Ashfall Verge, before first serious combat | Appears after the player reaches/activates it |
| LM-Crossroads-01 | MapLandmark | March Crossroads central stone marker | Revealed when seen or reached |
| LM-SignalTower-01 | MapLandmark | Watcher's Ridge signal tower | Revealed by line-of-sight discovery |
| BG-Cinderwatch-01 | MapBossGate | Cinderwatch entrance threshold | Hidden until the keep is discovered |
| LM-Aqueduct-01 | MapLandmark | Broken Aqueduct | Revealed after entering the aqueduct |
| CP-Ashen-02 | MapCheckpoint | Near Cinderwatch approach, before the keep's final approach | Activated by player interaction |

A tag alone is not a checkpoint or discovery implementation. Each actor needs an explicit interaction, persistent state, and a tested map-discovery event.

## 5. Encounter pacing

### AM-01: opening
- No unavoidable elite encounter.
- Establish the distant keep silhouette, wind direction, ashfall, and one safe route.
- Give the player room to test movement and camera without UI popups explaining every action.

### AM-02: first combat lane
- Use small enemy groups with readable spacing and retreat options.
- Add broken walls and large stones as line-of-sight blockers.
- Provide at least one flank path so the player can avoid a direct approach.
- Do not place a boss here.

### AM-03: optional hamlet
- Use environmental storytelling and a compact interior loop.
- Reward exploration with a useful but non-mandatory item or upgrade material.
- Avoid making every building enterable; prioritize a few authored spaces.

### AM-04: crossroads
- This is the region's navigation anchor.
- Present three legible choices: keep approach, aqueduct/high ground, and Fenward trail.
- Use landmark silhouettes and road wear rather than glowing waypoint arrows.

### AM-05 / AM-09: shortcut loop
- The aqueduct should have a traversal challenge with safe intermediate platforms and clear camera sightlines.
- The tunnel shortcut opens from the far side only.
- The shortcut must save meaningful travel time without skipping the first encounter or main progression gate.

### AM-06: ridge route
- Use wind exposure, broken masonry, and staggered cover.
- Ranged enemies should have bounded, fair sightlines and a way for the player to close distance.
- Validate navigation and camera collision on narrow turns.

### AM-07: Cinderwatch approach
- Increase enemy coordination and pressure gradually.
- Place CP-Ashen-02 before the final approach, not immediately outside the boss arena.
- The Hollow Marshal belongs inside Cinderwatch Keep, not in the Ashen March open field.
- This region ends at a clear transition into the Cinderwatch level/sublevel.

### AM-08: Fenward trail
- Signal an optional destination through wet ground, reeds, old offerings, and distant architecture.
- Do not reveal the Matriarch's exact position on the map before discovery.
- Transition to the Drowned Fen region; do not place the Matriarch in the Ashen March.

## 6. World art and readability

Visual identity:
- Wind-carved black stone, pale ash deposits, dead grass, weathered timber, rusted iron, and sparse ember-like light sources.
- The keep is a dark vertical silhouette on the horizon; the signal tower is a thinner, broken landmark.
- Use color contrast sparingly to distinguish traversable paths, interactable objects, and dangerous terrain.
- Avoid copying the exact palette, silhouettes, architecture, iconography, or composition of any reference game.

Traversal readability:
- Every critical route must be identifiable through terrain shape, road surface, light, architecture, or landmark alignment.
- Optional paths may be less obvious but must be discoverable without pixel hunting.
- Never hide a mandatory jump behind a camera angle that conceals the landing.
- Avoid invisible collision walls where a physical boundary or believable cliff can communicate the limit.

## 7. Mobile performance and camera requirements

- Prefer modular environment kits and instanced repeated props.
- Use level streaming / World Partition only after validating the target Unreal version and Android device constraints; do not assume desktop settings transfer safely to mobile.
- Set conservative shadow, foliage, post-process, and effect budgets.
- Keep combat arenas and traversal bottlenecks free of excessive foliage overdraw.
- Test camera collision at narrow passages, aqueduct edges, tunnel entrances, and near large enemies.
- Provide scalable quality settings and a stable frame-time target; measure on device before setting a performance claim.

## 8. Map projection and discovery

The world map must be based on the actual region layout, not a decorative unrelated illustration.

Minimum map layers:
1. Region outline and elevation bands.
2. Roads and traversable connections.
3. Named landmarks.
4. Activated checkpoints.
5. Discovered gates and transitions.
6. Player position and facing direction.

Discovery rules:
- Start with the immediate opening area and a few distant silhouettes, not a fully revealed map.
- Reveal a landmark when the player reaches it or has a clear authored line of sight.
- Reveal the Fenward trail as a path only after its entrance is found.
- Reveal Cinderwatch's boss-gate marker only after the keep entrance is discovered.
- Do not show the optional boss icon before the encounter's location has been discovered.

## 9. Required Unreal actors and data

The first in-engine pass should create:
- One persistent Ashen March level or region root.
- Region transition volumes for Cinderwatch and Drowned Fen.
- Checkpoint actors for CP-Ashen-01 and CP-Ashen-02.
- Landmark actors for crossroads, signal tower, and aqueduct.
- A one-way locked gate/door actor for Old Toll Tunnel, with persistent open state.
- A map-discovery subsystem or save-backed component.
- Enemy spawn/encounter volumes placed only after navigation and sightlines are validated.

Keep stable IDs in data assets or a central region definition. Do not rely only on actor display names.

## 10. Acceptance checklist

The Ashen March slice is not complete until all of these pass in Unreal:

- [ ] Player can traverse the critical path without a broken jump or blocked route.
- [ ] At least two meaningful route choices reconnect to the same progression boundary.
- [ ] Hollow Hamlet is optional and rewards exploration.
- [ ] Old Toll Tunnel shortcut opens from the far side and persists after reload.
- [ ] Both checkpoints activate, save, and restore correctly.
- [ ] Map discoveries reveal progressively and match actual geometry.
- [ ] Cinderwatch and Drowned Fen transitions load the intended regions.
- [ ] Enemy sightlines are blocked by intended geometry and do not see through solid walls.
- [ ] Camera remains usable in narrow passages and near large enemies.
- [ ] Android profiling is completed on a real target device before performance is claimed.

## 11. Current implementation boundary

This document defines the first region's layout and production requirements. It does not create Unreal terrain, meshes, materials, navigation data, actors, Blueprint graphs, or a packaged Android build. Those require an Unreal-capable editor/build environment and in-engine validation. The existing GitHub workflow can validate repository content but is not an Unreal compiler or editor.
