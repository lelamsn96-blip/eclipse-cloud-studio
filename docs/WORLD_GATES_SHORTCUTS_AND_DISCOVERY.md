# World gates, shortcuts and discovery — UE 5.8 experiment

## Runtime actor
Use `AEclipseWorldStateActor` for simple persistent world interactions. Configure it in a Blueprint child or placed actor:

### Gate
- Set Actor Type = Gate.
- Set Persistent Key to a stable key such as `Gate_Cinderwatch_InnerDoor`.
- Set Required Boss Key to the boss that must be defeated, such as `Boss_HollowMarshal`.
- On player overlap, the gate checks the saved boss-defeat state. If the requirement is met, it saves the gate key and disables blocking collision.
- Optional: enable Hide Visual When Open, or implement `OnWorldStateChanged` in a Blueprint to animate a door, bridge, lift or barrier.

### Shortcut
- Set Actor Type = Shortcut.
- Give it a stable Persistent Key, e.g. `Shortcut_AqueductToHamlet`.
- Optionally set Required Boss Key.
- Player overlap unlocks it once the requirement is met. The unlocked state is saved and collision is disabled on later loads.
- A Blueprint can use `OnWorldStateChanged` to play a one-time lever, gate or bridge animation. The C++ actor currently changes collision/visibility, not a bespoke animation.

### Landmark
- Set Actor Type = Landmark.
- Give it a stable Persistent Key, e.g. `Landmark_BrokenAqueduct`.
- Player overlap records discovery.
- The HUD world map filters undiscovered `AEclipseWorldStateActor` landmarks. Once discovered, the marker can appear on the map.
- The landmark itself is non-blocking.

## Save library
`UEclipseWorldStateLibrary` exposes Blueprint-callable/pure operations:
- `IsBossDefeated` / `SetBossDefeated`
- `IsShortcutUnlocked` / `SetShortcutUnlocked`
- `IsLandmarkDiscovered` / `SetLandmarkDiscovered`

The library loads and updates the existing `EclipseSaveSlot`, preserving the character save and other world-state arrays.

## Ashen March recommended keys
- Boss: `Boss_HollowMarshal`
- Gate: `Gate_Cinderwatch_OuterSeal` (requires Hollow Marshal)
- Shortcut: `Shortcut_AqueductToHamlet`
- Shortcut: `Shortcut_OldTollTunnel`
- Landmark: `Landmark_AshfallVerge`
- Landmark: `Landmark_HollowHamlet`
- Landmark: `Landmark_BrokenAqueduct`
- Landmark: `Landmark_WatchersRidge`

## Important design and implementation boundaries
- These are reusable C++ actor mechanics; they do not create or place the actual Ashen March level geometry.
- Each actor must be placed in a real Unreal level and assigned a unique Persistent Key. Duplicate keys intentionally share state and should be avoided unless they represent the same linked mechanism.
- The generic actor uses overlap activation, not a contextual interact button. A Blueprint child can provide the intended animation/audio/interaction prompt.
- Gate and shortcut collision changes are basic; one-way doors, rotating bridges, elevators, physics chains and multi-part mechanisms need tailored Blueprint/C++ implementations.
- Boss-gated world changes only work when the Required Boss Key exactly matches that boss actor's PersistentBossKey.
- Map markers depend on actual placed actors and map tags. The map remains a prototype projection, not a finished surveyed terrain map.

## Verification
Static source inspection only. No Unreal Header Tool, C++ compile, PIE test, save/reload test, collision test, animation test, Android package or device test has been run. All work is confined to `experiment/unreal-5.8`; default UE 5.7 remains untouched.


## Region discovery extension

The native world-state actor now supports Actor Type = Region. Configure a stable key (for example `Region_HollowHamlet`), a Discovery Display Name, and an Activation Extent that covers the entry boundary. Region volumes are hidden and non-blocking. Entering a volume persists its key in `DiscoveredRegionKeys` and fires `OnRegionDiscovered(RegionKey, DisplayName)` for a newly discovered region. Use the event in a Blueprint for the region title, audio sting, journal/map-fragment cue, or UI animation.

Blueprint library additions:
- `IsRegionDiscovered`
- `SetRegionDiscovered`

The Ashen March placement script now includes nine broad region discovery volumes. These are rough blockout volumes aligned to the current coordinate plan, not surveyed boundaries. They do not automatically create terrain fog-of-war, reveal map artwork, or stream levels.


## Region trigger transform and traversal validation

The world-state actor now has an independent scene root. Its decorative cube mesh can be scaled for a gate/marker without scaling the attached activation box. This matters especially for hidden region volumes: their configured `ActivationExtent` now represents the intended box dimensions in world units rather than inheriting the marker mesh's non-uniform scale. Re-run the Ashen March gameplay actor placement script after compiling, then inspect each region box in Unreal and adjust overlaps at junctions.


## Discovery volume tuning note

The nine region volumes use approximate coordinate extents. After running the placement script, inspect their box bounds with collision visualization and tune boundaries so that entering a new named area produces one clear discovery event rather than multiple rapid title cards at overlapping junctions. The persistent region-key list prevents duplicate save entries, but presentation cooldown/debouncing between adjacent distinct regions remains a Blueprint/UI responsibility.


## Dynamic region reveal on the mobile world map

The mobile map no longer displays five hard-coded placeholder region names. It now builds region labels from actual placed `AEclipseWorldStateActor` instances of type Region, and only includes a region after its persistent discovery key has been saved. The map summary counts discovered versus placed regions at refresh time. Landmark, checkpoint and boss-gate markers remain separate map-point types. The map projection bounds were aligned to the Ashen March coordinate plan (X: -12000 to 12000 cm; Y: -9000 to 9000 cm).

This is a first functional discovery layer, not terrain fog-of-war: undiscovered land is still represented by the prototype map surface, and there is no surveyed terrain texture, contour drawing, or region polygon rendering yet. The region marker positions are projected from their actual placed actor coordinates.


## Mobile HUD combat feedback

The mobile HUD now includes a boss phase label, a temporary phase-transition label, and an attack warning line showing the boss's current telegraph label and remaining warning time. It also shows a temporary player `SLOWED` indicator and countdown for movement debuffs. These indicators read native gameplay state; they do not substitute for animation-timed hit detection or authored audiovisual cues.


## Discovered map marker data bridge

The native map data bridge is exposed through `UEclipseWorldStateLibrary`:

- `GetDiscoveredMapMarkers(WorldContextObject, MapMinXY, MapSizeXY)` returns marker records for discovered regions, landmarks, activated checkpoints, discovered bosses, and unlocked shortcuts/gates.
- Each `FEclipseMapMarkerData` contains a stable key, display name, marker type, world location, and normalized map position.
- `ProjectWorldPositionToMap(WorldPosition, MapMinXY, MapSizeXY)` maps world X/Y into a 0–1 map panel coordinate, with map Y inverted for top-down UI layout.
- Ashen March projection bounds: minimum XY = (-12000, -9000), size XY = (24000, 18000). A UMG map can use NormalizedPosition multiplied by its image size to position marker widgets.
- A checkpoint is added to the discovered list only when the player activates it. A boss is added when it first begins a telegraphed attack; its location is not returned before that discovery event.
- Region and landmark keys remain persistent. Region/landmark markers are omitted until discovered. Bosses are omitted until discovered. Checkpoints are omitted until activated.

This is a data/API integration stage, not a finished map screen. The repository still needs a UMG map widget, map background/terrain artwork, player-position marker, legend, zoom/pan, map-open input, and actual fog-of-war/terrain reveal. The query scans actors currently loaded in the active world; when world partition/streaming is introduced, refresh the marker list after relevant sublevels load. Boss marker persistence and map data must be tested in Unreal after compilation.


## Discovered-region survey patches and editor volume sync

The world-state actor now reapplies its editable `ActivationExtent` to the attached box in `OnConstruction`, so the extents configured by the Ashen March placement script affect the actual overlap volume in the editor instead of only changing a stored property. The HUD survey map draws a translucent rectangular survey patch for each persistently discovered region using that actor's configured X/Y extents. Unvisited regions remain absent, discovered region labels are prioritised, and the player marker is placed above the revealed patches.

These patches are approximate discovery coverage rectangles derived from region trigger bounds, not surveyed terrain geometry. They do not reproduce roads, elevation, cliffs, coastlines, or dungeon interiors. Verify the box extents and map projection in Unreal after compiling and running the placement script.


## Region-first map marker ordering

The map refresh now places every discovered Ashen March region label before secondary checkpoints, landmarks, or boss-gate pins. This prevents the twelve-marker cap from hiding a discovered region simply because a checkpoint is closer to the player. Secondary markers fill the remaining display slots.


## Region reveal patches on the mobile survey map

Each discovered region now contributes a translucent survey patch to the mobile map. Patch size is derived from the placed region actor's configured activation extent, so unvisited regions remain blank while visited areas become visible. The player marker and region labels are drawn above the reveal layer.

The patch is only a rough surveyed-area footprint. It is not the final hand-drawn map and does not reveal exact road geometry, elevation, cliffs, coastlines, or dungeon interiors. It should be layered with authored cartography once the Ashen March terrain is built in Unreal.


## Map region footprint data

Discovered map-marker data now carries a normalized half-extent for region actors. The mobile HUD uses that value to draw approximate translucent region footprints before labels and pins, while undiscovered regions contribute neither a footprint nor a label. Region markers are sorted ahead of secondary map pins so the twelve/twenty-four marker display limit cannot conceal discovered regions.
