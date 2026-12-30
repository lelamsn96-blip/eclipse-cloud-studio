# ECLIPSE — World Map and Exploration System

## Current implementation status

The mobile HUD's WORLD MAP menu currently reads the player world position and heading, then scans nearby placed actors tagged MapCheckpoint, MapBossGate, or MapLandmark. It lists up to 12 nearby tagged locations by distance and relative direction. This is a live location directory, not yet a drawn top-down terrain map, minimap, fog-of-war system, or persistent discovery system. Add the documented tags to actual level actors for them to appear.

## World layout direction

The intended world is a connected, explorable landmass with meaningful shortcuts and loops rather than a sequence of isolated boss rooms. Initial planning regions:
1. Cinderheart Vale — opening hubland and first route network.
2. Drowned Fen — lowland marsh, hidden paths and ambush territory.
3. Veilwood — dense woodland with flanking routes and concealed landmarks.
4. Frostfall Ridge — high-altitude region with exposed traversal routes.
5. The Sunken Road — underground/ruined connector and shortcut network.
6. Eclipse Citadel — late-game stronghold and final-boss approach.

These are design placeholders. Final boundaries, scale, traversal links, landmarks, and level streaming cells must be authored against actual Unreal levels.

## Map behavior to implement against placed world actors

- Player marker follows the player's world transform and rotates with facing direction.
- Map north remains fixed; a separate compass/heading indicator communicates player facing.
- Fog of war reveals only explored map cells. Never reveal hidden landmarks before discovery.
- Checkpoint markers appear only after the corresponding checkpoint has been activated.
- Boss-gate markers are hidden until discovered; defeated bosses receive a distinct completed state.
- Merchant, upgrade, NPC, dungeon entrance, shortcut, lift, and important item markers use distinct icons.
- Optional markers can be filtered to avoid clutter on a phone screen.
- A legend explains every icon; discovered locations can be selected for a name and brief description.
- Fast travel is available only between activated checkpoints and only when game rules permit it.
- Map input must support touch pinch/drag/zoom and safe-area layout on Android.
- The world map pauses gameplay only while its full-screen menu is open; a small minimap must not pause combat.

## AI and exploration integration

The patrol/ambush/retreat AI changes are separate from map discovery. Patrol routes should use authored patrol points or NavMesh-valid destinations. Ambush zones may be represented as optional hidden map annotations only after the player discovers them; enemy positions must not be globally exposed. Retreating or searching enemies must never appear as live map markers, preserving uncertainty and exploration.

## Required Unreal implementation stages

1. Create a world-map subsystem or equivalent world-map data owner with region, landmark, discovery, and checkpoint records.
2. Add a world-map marker component to placed checkpoint, boss-gate, merchant, and landmark actors.
3. Define a per-level map transform that maps world XY bounds to normalized map UV coordinates. Validate scale and rotation in each level.
4. Author a top-down map texture or layered vector map per region; do not rely on a hand-written schematic for production.
5. Add exploration reveal data, save/load persistence, and marker discovery events.
6. Build a responsive full-screen UMG map with zoom, pan, legend, filters, and selected-marker details.
7. Add an optional compact minimap with player heading and nearby discovered markers.
8. Test map coordinates against actual level geometry, save/load, streaming boundaries, and Android touch input.

## Acceptance criteria

- Player marker stays aligned with the player across the entire playable level.
- Map does not reveal undiscovered landmarks or hidden enemy positions.
- Activated checkpoints persist after save/load.
- Boss and shortcut states update when discovered or completed.
- Touch gestures do not trigger combat actions beneath the map.
- The map remains legible at common Android aspect ratios and respects display cutouts.
- No marker or route is presented as real until backed by a placed actor or authored map data.