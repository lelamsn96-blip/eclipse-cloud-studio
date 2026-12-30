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
