# ECLIPSE — Boss World Placement & Encounter Geography

Status: design specification only. This document does not claim that the six arenas, routes, gates, or levels have been authored in Unreal Engine.

## Core rule

Bosses are inhabitants and landmarks of the world, not a roster spawned near the player. Every named boss has one canonical home, a distinct approach route, a readable environmental identity, a bespoke arena, and a progression role. The player discovers the encounter by exploring the world.

ECLIPSE combines two compatible world-design principles:
- An interconnected Souls-style world: regions connect through gates, lifts, stairs, bridges, tunnels, and shortcuts. Opening a shortcut should make a meaningful return route shorter.
- An Elden Ring-style field-and-dungeon mix: major legacy locations contain authored multi-route spaces and major bosses; field bosses can be found in the landscape, sometimes through exploration or world conditions rather than a permanent map marker.

Do not copy the geography, names, art, boss movesets, or exact encounter layouts of either reference game. Use the principles to create original spaces.

## Canonical boss locations

| Existing boss | Canonical home | Encounter class | Progression role |
|---|---|---|---|
| The Hollow Marshal | Cinderwatch Keep — the outer ramparts, inner gatehouse, and oath hall | Legacy-dungeon boss | Main-path gatekeeper; guards the first major route deeper into the realm |
| The Mire-Crowned Matriarch | The Drowned Fen — a submerged shrine beneath the drowned canopy | Hidden/optional dungeon boss | Optional; discovered through a side route and environmental clues |
| The Bell-Tower Colossus | Bellgrave — the ruined cathedral quarter and the bell-foundry nave | Legacy-dungeon boss | Main-path regional climax; defeating it changes access to the central crossings |
| The Veiled Star-Seer | The Veiled Observatory — an isolated astronomical complex above the cloudline | Secret/optional dungeon boss | Optional; tied to a hidden quest and a unique world/lore reward |
| The Tempest Wyrm | Stormscar Heights — exposed ridgelines and a ruined sky-bridge | Field/world boss | Optional roaming or lair encounter; discovered through landmarks and weather |
| The Eclipse Sovereign | The Eclipse Citadel — throne approach, broken court, and final sanctum | Final legacy-dungeon boss | Final encounter; accessible only after the main-route seals and citadel route are opened |

## World progression

1. The player begins in the Ashen March, with distant views of Cinderwatch and Bellgrave to establish geography.
2. The main route leads through Cinderwatch Keep to The Hollow Marshal. A side route branches toward the Drowned Fen and its optional boss.
3. The opened Cinderwatch route reconnects to the wider world through a lift/bridge shortcut. The player can now approach Bellgrave from more than one direction.
4. Bellgrave is a dense multi-level legacy area. The Bell-Tower Colossus is its regional climax. Defeating it changes a major world connection, such as lowering the bell-bridge or opening the sealed central causeway.
5. Stormscar Heights and the Veiled Observatory remain optional branches. They must be discoverable without forcing the player to defeat their bosses to finish the main story.
6. The main route reveals the Eclipse Citadel. The final approach is gated by story progression, not by silently spawning the final boss in the open world.
7. The Eclipse Sovereign is fought only in the final sanctum. No ordinary enemy spawn, map marker, or proximity trigger may substitute for the authored entrance and encounter sequence.

## Encounter geography requirements

Every major boss location must contain:
- A distinct exterior silhouette visible from at least one meaningful world vantage point.
- A discoverable approach route with enemies, environmental storytelling, and at least one optional branch or reward.
- A nearby checkpoint placed to respect the intended run-back length; shortcuts should be earned by exploration, not automatically opened.
- A threshold/entrance that communicates the transition into a boss encounter.
- A bespoke arena sized and shaped for that boss's movement and attack patterns; avoid reusing one generic circular room.
- Collision and navigation that prevent the boss from becoming trapped or attacking through solid architecture.
- A clear post-victory state: reward, world-state change, opened route, or quest consequence.
- A return route that reconnects to the wider region.

## Field boss rules

The Tempest Wyrm is not placed behind a conventional dungeon fog entrance by default. It occupies a recognizable outdoor territory with landmarks that help the player infer its lair. Its appearance can be influenced by weather/time, but the encounter must remain discoverable and fair. The map may reveal the broad region after its map fragment is found, while withholding an exact boss icon until the player discovers the lair.

Other future field bosses must follow the same rule: one authored territory and encounter anchor each, not random spawning around the player.

## Map and discovery rules

- The world map represents actual authored geography: roads, cliffs, rivers, bridges, ruins, elevation cues, and region boundaries.
- Boss locations are not all revealed at the start.
- Main-route guidance should be subtle and directional, never a checklist of every boss.
- Optional locations should be suggested through silhouettes, NPC hints, environmental clues, unusual structures, and paths that visibly invite investigation.
- Field bosses can remain unmarked until discovered.
- Legacy dungeons should be navigable through spatial understanding, loops, landmarks, and shortcuts; do not reduce them to a flat list of boss markers.
- Each boss gate/landmark actor must be placed in its actual level and tagged deliberately. The current HUD marker code only reads tags; it does not create the level, roads, arena, or boss placement.

## Unreal implementation contract

For each boss, create a dedicated level or sublevel/streaming region and a dedicated encounter anchor. Place the boss actor in that authored level; never spawn all bosses at the player or at a shared generic location. Use level actors/tags for:
- `MapBossGate`: entrance/threshold to the boss encounter.
- `MapLandmark`: important named landmark visible on the world map after discovery.
- `MapCheckpoint`: checkpoint/bonfire-equivalent location.

Add an encounter-state component or manager with explicit states such as Dormant, Discovered, Approaching, Active, Defeated. The HUD boss bar should bind to the active encounter state, not merely to whichever boss actor exists in the world. Defeat should persist and should not reset when the player leaves and returns.

Build the map from the same world-coordinate/region data as the level layout. Do not use arbitrary coordinate clamps as a substitute for a real map projection. Add roads and elevation/region art only when their corresponding world geometry exists.

## Acceptance checks before calling this implemented

- Each of the six existing bosses has one unique authored home and one placed actor.
- No two major bosses share the same arena or spawn anchor.
- The player can reach each optional boss without defeating it being required for the final boss.
- Main-path bosses unlock the intended route and the change is visible in the world.
- A defeated boss remains defeated after travel, reload, and checkpoint rest.
- The map reveals discoveries progressively and does not expose every optional boss from the start.
- Boss UI appears only for the current active encounter.
- The final boss entrance remains locked until the main progression conditions are met.
- Each arena is tested for navigation, collision, camera, mobile performance, and boss-specific movement.

## Research basis

- Bandai Namco's official Elden Ring gameplay overview describes legacy dungeons/main bosses, field or world bosses, hidden discoveries, and directional guidance: https://www.bandainamcoent.com/news/elden-ring-introduction-part-3-gameplay-overview
- Bandai Namco's official Dark Souls page describes a fully explorable, vertically interconnected world and bonfire checkpoints: https://en.bandainamcoent.eu/dark-souls/dark-souls
- Game Developer's Dark Souls level-design analysis explains progression gates and staged access to areas: https://www.gamedeveloper.com/design/deep-dungeon-exploring-the-design-of-i-dark-souls-i-
- The Dark Souls design analysis/interview discusses Firelink Shrine as a hub connecting multiple directions and hidden routes: https://www.barnardtranslations.com/post/dark-souls-design-works

## Current project limitation

The current code branch contains boss archetypes and a HUD/map marker prototype, but it does not yet contain the authored world levels, boss arenas, placed boss actors, checkpoint network, world-state gates, or discovery persistence described above. This specification is a design contract for the next implementation stage, not evidence those assets already exist.


## Archetype combat identity extension

The native boss selector now has phase-specific move families for the non-Marshal archetypes. This is a gameplay-pattern layer only. Each boss Blueprint still needs its own silhouette, locomotion, attack montages, telegraph language, hit reactions, death sequence, materials, audio, and arena response.

New pattern families include:
- Matriarch: Burrow Rush, Bog Slam, Root Snare.
- Colossus: Chain Drag, Bell Quake.
- Star-Seer: Rift Step, Starfall.
- Wyrm: Storm Dive, Tempest Breath.
- Sovereign: Sovereign Rend, Eclipse Nova.

The patterns have separate warning labels, damage/range/area tuning, and recovery durations. Some have CharacterMovement bursts during the warning. These are not finished bespoke attacks: Root Snare does not apply a root status; Starfall, Bell Quake and Eclipse Nova are current ground-area collision checks, not authored projectiles/VFX; Tempest Breath is a forward volume, not a projectile system. Unique animations, sound, Niagara effects, hit reactions, and boss-specific AI still require implementation and in-engine tuning.
