# ECLIPSE — Ashen March Coordinate & Blockout Specification

Status: coordinate-level blockout specification for the Ashen March vertical slice. Coordinates are design coordinates in Unreal centimetres, not measured from an existing level. They must be validated and adjusted in the editor after terrain and traversal testing.

## 1. Coordinate convention

Use a local region origin named `AshenMarchOrigin` at world coordinate (0, 0, 0). For the blockout:
- +X points east toward Cinderwatch.
- +Y points north toward the Watcher's Ridge.
- +Z is vertical.
- All coordinates below are relative to AshenMarchOrigin.
- Treat the region footprint as approximately 24,000 cm east-west by 18,000 cm north-south. This is a blockout envelope, not a final world-size promise.

The player starts in the south-west portion of the region and travels generally east/north-east. The main road should curve; do not make the route a straight corridor.

## 2. Primary landmark anchors

| ID | Landmark | X | Y | Z | Initial blockout note |
|---|---|---:|---:|---:|---|
| AM-START | Ashfall Verge start overlook | -8,800 | -5,800 | 250 | Spawn facing the distant keep |
| AM-CP01 | First checkpoint | -7,400 | -4,900 | 180 | Safe pocket off the road |
| AM-CAUSEWAY | Scorched Causeway centre | -4,500 | -3,200 | 120 | Broken riverbed and first combat |
| AM-HAMLET | Hollow Hamlet centre | -5,200 | 1,200 | 260 | Optional cluster of 5–7 structures |
| AM-CROSS | March Crossroads | 0 | 0 | 320 | Central navigation landmark |
| AM-AQUEDUCT | Broken Aqueduct entry | 1,800 | 3,800 | 650 | Elevated traversal route |
| AM-TUNNEL | Old Toll Tunnel far-side door | -1,900 | -1,800 | 100 | Shortcut returns toward causeway |
| AM-RIDGE | Watcher's Ridge signal tower | 3,200 | 6,200 | 1,450 | High silhouette visible from start |
| AM-APPROACH | Cinderwatch Approach | 7,000 | 1,000 | 420 | Main route combat approach |
| AM-CP02 | Second checkpoint | 8,200 | 1,900 | 500 | Before the keep transition |
| AM-FEN | Fenward Trail transition | -1,800 | 5,400 | 80 | Optional route to Drowned Fen |
| AM-KEEP | Cinderwatch Keep transition | 10,200 | 2,600 | 650 | Region boundary; boss is deeper inside keep |

## 3. Route and traversal blockout

### Main road
Create a winding road spline through:
(-8,800, -5,800) -> (-4,500, -3,200) -> (-1,800, -1,000) -> (0, 0) -> (3,600, -500) -> (7,000, 1,000) -> (10,200, 2,600).

Keep the road width variable:
- 900–1,300 cm in open travel spaces.
- 500–750 cm in controlled combat lanes.
- Wider pockets at checkpoints and crossroads.

### Hamlet loop
Connect the causeway to Hollow Hamlet, then reconnect the hamlet to March Crossroads. Give the loop at least two entrances so it does not become a dead-end corridor. Put the optional cache in a side interior, not directly on the obvious road.

### Aqueduct and tunnel shortcut
The aqueduct route rises from March Crossroads to the ridge-side traversal path. The Old Toll Tunnel links its far side back toward the Scorched Causeway. The tunnel door starts locked from the causeway side and opens through a physical interaction on the aqueduct side. Persist the unlocked state through save/load.

### Ridge alternative
The Watcher's Ridge route should be more exposed than the main road, with staggered cover and a longer climb. It reconnects to Cinderwatch Approach before the second checkpoint. Do not allow it to bypass the Cinderwatch progression boundary.

### Fenward optional branch
The Fenward Trail leaves the north-west edge of March Crossroads and travels away from the main route. It ends in a transition volume to Drowned Fen. Do not place the Mire-Crowned Matriarch in this region.

## 4. Vertical profile

Use broad height changes rather than abrupt invisible walls:
- Ashfall Verge: Z 150–350 cm.
- Scorched Causeway: Z 50–250 cm.
- Hollow Hamlet: Z 180–500 cm.
- March Crossroads: Z 250–450 cm.
- Broken Aqueduct deck: Z 600–900 cm.
- Watcher's Ridge: Z 1,200–1,650 cm.
- Cinderwatch Approach: Z 350–650 cm.
- Cinderwatch transition: Z 600–800 cm.

All Z values are approximate ground elevations. Build ramps, stairs, switchbacks, and believable cliff faces between bands. Never use a single vertical step that exceeds the player's tested movement capability.

## 5. First-pass blockout geometry

Use simple greybox geometry first:
- Landscape or large modular ground pieces for the basin and slopes.
- Box/cylinder primitives for walls, towers, bridge supports, and buildings.
- Spline meshes or modular segments for roads and aqueduct spans.
- Physical doors/gates for the shortcut and region thresholds.
- Temporary landmark meshes with clear silhouettes.

Do not spend time on final materials, foliage density, decals, or decorative clutter until the route graph is traversable and camera-safe.

## 6. Navigation and encounter placement constraints

- Place NavMeshBoundsVolume coverage only over walkable ground.
- Ensure the aqueduct route has continuous navigation where enemies are intended to follow.
- Keep enemy spawn volumes away from checkpoint interaction zones.
- Block enemy sightlines with actual collision geometry, not visual-only meshes.
- Validate that enemies cannot fall from the aqueduct or ridge during combat.
- Use encounter volumes with explicit activation/deactivation boundaries; do not spawn enemies around the player without authored encounter rules.
- Keep the first encounter small and avoid a forced elite fight before the player reaches the first checkpoint.

## 7. Map coordinate projection

For the initial world map panel, map local region coordinates into a normalized 2D map rectangle:
- World X range: -12,000 to +12,000 cm.
- World Y range: -9,000 to +9,000 cm.
- Map U increases eastward with +X.
- Map V increases northward with +Y; invert V only at the UI rendering boundary if screen Y increases downward.

For an actor at (X, Y):
- U = (X + 12,000) / 24,000
- V = (Y + 9,000) / 18,000

Clamp only for rendering actors outside the map bounds; do not clamp gameplay coordinates. This projection is a temporary blockout mapping and must later be calibrated against the actual authored map artwork/geometry.

## 8. Blockout validation sequence

1. Create the region origin and greybox footprint.
2. Place the primary landmark anchors from the table.
3. Connect the critical path and walk it with the player capsule.
4. Add the hamlet loop, aqueduct route, ridge route, and Fenward branch.
5. Add the tunnel shortcut door and test one-way opening.
6. Add checkpoint placeholders and test interaction distances.
7. Add NavMesh and inspect coverage in every route.
8. Test camera clearance and player movement on ramps, stairs, bridges, and narrow turns.
9. Only then add enemy encounters and map-discovery triggers.
10. Profile on the actual Android target before choosing final region density or visual settings.

## 9. Acceptance criteria

- Every landmark anchor is reachable by a continuous authored route, except the keep interior beyond its transition.
- The main road, hamlet loop, aqueduct/tunnel loop, ridge route, and Fenward branch are spatially distinct.
- The aqueduct/tunnel shortcut genuinely reconnects two earlier spaces.
- The ridge route rejoins before the keep progression boundary.
- The optional Fenward route does not block main-story progress.
- Map markers match the actor anchors within the tested projection.
- The player camera can see intended landings and route exits.
- No performance claim is made before device profiling.

## 10. Implementation boundary

This document provides concrete blockout coordinates and route constraints. It is not an Unreal map, Landscape, Blueprint, NavMesh, or packaged game. Actual editor placement, collision, traversal, and mobile performance remain to be implemented and tested in an Unreal-capable environment.
