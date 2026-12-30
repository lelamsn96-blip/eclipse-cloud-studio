# Ashen March navigation setup

## Editor script order

Run these scripts in the Unreal Editor Python environment, in this order:

1. `BuildAshenMarchGreybox.py` — creates the first route and landmark greybox.
2. `BuildAshenMarchTerrainPass.py` — adds height-separated terrain shelves, sloped connectors, cliff/berm silhouettes, and rock masses. Run after the first greybox; inspect seams and route alignment.
3. `BuildAshenMarchStructures.py` — adds the Hamlet house shells, Old Toll Tunnel passage and alcove, Fenward side cave, and collapsed Causeway crossing with a lower bypass.
4. `SetupAshenMarchNavigation.py` — creates the initial NavMesh bounds volume and temporary route-anchor TargetPoints.
5. `BuildAshenMarchGameplayActors.py` — after the ECLIPSEGame C++ module compiles, replaces the checkpoint/landmark TargetPoint placeholders with native checkpoint and world-state actors, then places the Old Toll Tunnel shortcut actor.

Enable the **Python Editor Script Plugin** before running these scripts. Save the level manually after inspecting the generated actors. `ConvertAshenMarchCheckpoints.py` is an older checkpoint-only conversion path; do not run it after `BuildAshenMarchGameplayActors.py`.

It adds:
- A broad `NavMeshBoundsVolume` placeholder for the region.
- Two `TargetPoint` checkpoint anchors tagged `MapCheckpoint`.
- A Cinderwatch boundary anchor tagged `MapBossGate`.
- Three landmark anchors tagged `MapLandmark`.

## Required editor validation

1. Inspect the NavMeshBoundsVolume brush bounds. The scale in this script is an initial estimate, not a verified coverage guarantee.
2. Ensure the level has a compatible Recast navigation system and that navigation generation is enabled.
3. Build navigation and enable the editor's navigation visualization. Confirm the walkable surface covers each intended route and does not bridge cliffs, gaps, or inaccessible spaces.
4. Inspect slopes and height transitions manually. A bounds volume does not make terrain walkable.
5. Confirm the tagged TargetPoints are detected by the existing map marker query, then verify that markers are not shown as discovered to the player until the discovery system is implemented.

## Not implemented by this script

TargetPoints are not bonfires or functioning checkpoints. There is no rest interaction, respawn, enemy reset, healing, fast travel, boss-door lock, region streaming, discovery persistence, or save-game integration. Those require gameplay classes and in-editor tests.


## Functional checkpoint pass

The gameplay module now includes AEclipseCheckpoint. After the C++ module compiles, run ConvertAshenMarchCheckpoints.py to replace the two AM CP01 / AM CP02 TargetPoint anchors with checkpoint actors.

When the player enters a checkpoint's activation sphere, it:
- Stores the checkpoint actor transform as the respawn transform.
- Restores player health and stamina.
- Clears several active combat states and saves progress to EclipseSaveSlot.
- Resets living AEclipseEnemyBase actors to their original transforms and restores their health and poise.

This first pass activates automatically on entering the sphere and can be used again after the player leaves and re-enters; it is not yet a deliberate interact-to-rest bonfire. Defeated enemies are not recreated, because that requires a persistent enemy spawn/encounter manager. The checkpoint actor also has a simple cylinder placeholder, not final art or VFX.

## Validation still required

Compile the Unreal module, run both setup scripts in the editor, confirm overlap events fire, verify checkpoint save/load after restarting the game, test death and respawn, and check enemy reset behavior. No Unreal compile or runtime test has been performed by this repository update.


## Defeated enemy respawn pass

Each functional checkpoint captures a local roster of enemy classes and their original transforms during BeginPlay. On checkpoint rest or player respawn, the checkpoint:
- Resets living enemies in its captured roster.
- Recreates defeated or expired enemies from their original class and transform.
- Leaves enemies outside its capture radius alone.

The default capture radius is 4,200 Unreal units and can be adjusted per checkpoint in the editor. This is an initial local-region solution for enemies already present when the checkpoint begins play. Enemies spawned later by encounter scripts, bosses, one-time NPCs, loot persistence, and save/load persistence of enemy defeat state still need dedicated encounter-state handling. Test overlapping checkpoint radii and actor spawn collision in the actual level.

Boss subclasses are captured as encounter actors so living bosses can reset after player death/rest, but their per-class respawn policy is false after defeat: a defeated boss is not recreated by this local checkpoint roster. Persistent boss-defeat state across a full game restart still needs to be stored in the save game / world-state system.


## Gameplay actor placement pass

`BuildAshenMarchGameplayActors.py` places:
- Two native `AEclipseCheckpoint` actors at AM_CP01 and AM_CP02.
- Five native `AEclipseWorldStateActor` landmarks with persistent keys for Ashfall Verge, Hollow Hamlet, March Crossroads, Broken Aqueduct, and Watcher's Ridge.
- One native Old Toll Tunnel shortcut blocker with persistent key `Shortcut_OldTollTunnel`.

The script removes only its own generated actors and the exact temporary TargetPoint labels produced by the navigation setup script. It does not remove unrelated level content.

The shortcut actor currently activates by player overlap from either side. It is not yet a directional one-way interaction. The Cinderwatch boss gate is intentionally not placed in this first-region script because the Hollow Marshal's actual boss arena belongs deeper inside Cinderwatch Keep, not at the region boundary. No boss actor or arena is spawned by this pass.

## Remaining in-editor validation

Compile the C++ module first, then run the scripts and save the level. Verify the reflected enum/property names work in the installed UE 5.8 build, actor overlaps fire, checkpoint rest/respawn and enemy roster behavior, landmark discovery persists and filters map markers, and shortcut collision opens correctly. Build and inspect NavMesh coverage; the broad bounds volume is not a guarantee of walkable navigation. These scripts have not been executed in Unreal in this environment.


## Terrain shaping pass

`BuildAshenMarchTerrainPass.py` adds modular collision-bearing ground shelves for Ashfall Verge, Scorched Causeway, Hollow Hamlet, March Crossroads, Broken Aqueduct, Watcher's Ridge, Cinderwatch Approach, and Fenward Trail. It also adds sloped connectors, low cliff/berm silhouettes, and clustered rock masses. The pieces use Engine BasicShapes and are intended only to establish broad elevation and traversal shape.

This is not a sculpted Landscape, erosion pass, cave system, final cliff mesh set, or finished terrain. The generated shelves may overlap and require manual seam cleanup. Rebuild NavMesh after geometry edits and test every route with the actual player capsule. Do not infer that a route is traversable just because a visual ramp exists.


## Structures and traversal greybox

`BuildAshenMarchStructures.py` adds a first-pass modular blockout:
- Five ruined house shells in Hollow Hamlet, with doorway gaps and simple roof slabs.
- An open-ended Old Toll Tunnel passage with support ribs and a side cache alcove.
- A small Fenward side cave chamber with an intended rear exit and entrance rock silhouettes.
- A broken Causeway bridge with separated deck fragments, support piers, and a lower bypass shelf with two ramp placeholders.

All pieces use Engine BasicShapes and carry the `ECLIPSE_AshenMarch_Structures` tag. Rerunning the script deletes only actors with that tag. It does not remove terrain, roads, gameplay actors, or unrelated level content.

This is collision-bearing primitive greybox only. The cave is not carved into a continuous rock mesh; house interiors are empty shells; roof and wall intersections may need adjustment; the bridge bypass is not proven to connect to adjacent ground. The script does not create loot, doors, lighting, enemy encounters, one-way shortcut logic, or final materials. Inspect and adjust geometry in Unreal, rebuild NavMesh, then test the routes with the actual player capsule before treating any path as playable.

## Cinderwatch Keep architectural greybox

`BuildCinderwatchKeepGreybox.py` is a separate architectural pass for the first major legacy dungeon. Prefer running it in a dedicated Cinderwatch sublevel rather than treating the keep as ordinary Ashen March terrain. It creates:
- A stepped exterior approach and defensive pylons.
- Outer ramparts, four corner towers, and a west-facing gatehouse.
- A courtyard with broken cover and a clear route into the inner keep.
- Inner oath-hall walls and two optional side chambers.
- A long, rectangular Hollow Marshal arena with offset pillars and a rear dais.

The script uses Engine BasicShapes and tags all generated actors with `ECLIPSE_Cinderwatch_Keep_Greybox`; rerunning removes only actors carrying that tag. Its design coordinates extend beyond the Ashen March 24,000 cm-wide map envelope because the keep is a deeper location beyond the AM-KEEP transition. Treat the positions as a first blockout, not measured or validated geometry.

Run `BuildCinderwatchKeepGreybox.py` after the Ashen March passes when preparing the Cinderwatch sublevel. It does not place The Hollow Marshal, create a boss trigger, implement a locked gate, add final stairs/doors, or connect a persistent progression state. Inspect all openings and floor heights, rebuild NavMesh, and test the full route and arena with the actual player capsule and camera. No Unreal execution or traversal test has been performed here.

## Cinderwatch encounter planning anchors

After the Cinderwatch architectural greybox is in place, run `BuildCinderwatchEncounterAnchors.py` to create 12 editor-visible TargetPoint markers across the approach, gatehouse, courtyard, optional side chambers, inner hall, and oath-hall threshold. Each marker is tagged `ECLIPSE_CW_EncounterAnchor`; the label records the intended enemy behavior profile.

These are planning markers only. They do not spawn enemies or implement AI/encounter activation. Use them to position the actual enemy Blueprint actors and author local patrol/activation logic after checking NavMesh. Follow the composition and validation guidance in `docs/CINDERWATCH_ENCOUNTER_LAYOUT.md`. No Unreal execution or gameplay test has been performed.


## Region discovery volumes

The current `BuildAshenMarchGameplayActors.py` pass also places nine native region discovery volumes: Ashfall Verge, Scorched Causeway, Hollow Hamlet, March Crossroads, Broken Aqueduct, Watcher's Ridge, Cinderwatch Approach, Fenward Trail, and Old Toll Tunnel. Each uses Actor Type = Region, a stable `Region_...` key, a display name, and a broad configurable box extent. Region actors are hidden/non-blocking; entering one saves the region key and fires `OnRegionDiscovered` for Blueprint presentation.

These extents are approximate discovery boundaries, not precise biome borders. They may overlap at route junctions and must be inspected/tuned in Unreal. The region event can drive a title card or sound cue, but this pass does not yet reveal terrain pixels, draw fog-of-war, or create a completed map. The script has not been executed in Unreal here.
