# ECLIPSE — Persistent World Map and Discovery

## Current implementation

The experiment branch uses the existing `UEclipseMobileHUD` World Map panel. `RefreshWorldMapMarkers` requests the unified marker list from `UEclipseWorldStateLibrary::GetDiscoveredMapMarkers` and draws the markers on the existing canvas. The map also keeps the player marker and world-coordinate readout live while open.

The marker data type is `FEclipseWorldMapMarkerData` and includes:

- Stable persistent key and display name.
- Marker type: Region, Landmark, Checkpoint, Boss, Gate, or Shortcut.
- World-space location.
- Normalized 0–1 map position.
- Normalized half-extent for region discovery footprints.

## Discovery and visibility rules

| Marker | Visibility condition |
|---|---|
| Region | Player enters its discovery volume; its footprint is then shown |
| Landmark | Player discovers the landmark |
| Rest point | Player activates the checkpoint |
| Boss | Boss begins its first telegraphed attack |
| Shortcut | Shortcut is unlocked |
| Gate | Its persistent key is recorded as unlocked/defeated |

Undiscovered region and landmark actors are not returned to the map renderer. Boss markers are not returned before the boss discovery event. The HUD sorts markers by distance from the player and limits the displayed labels to 24.

## Ashen March projection

- Map minimum XY: `(-12000, -9000)`
- Map size XY: `(24000, 18000)`
- Normalized X: `(WorldX - MinX) / Width`
- Normalized Y: `1 - ((WorldY - MinY) / Height)`

The region discovery footprint uses each region actor's configured `ActivationExtent`, normalized against map width and height. This is a simple rectangular reveal patch, not a true terrain-following fog-of-war mask.

## What remains

- The map background is still a placeholder canvas. It needs authored terrain silhouettes, roads, paths, elevation contours, and region borders.
- No true fog-of-war texture or progressive terrain reveal exists yet; discovered regions currently appear as translucent rectangular footprints.
- Zoom, pan, compass, custom icon artwork, fast travel, and Android touch testing remain outstanding.
- Marker queries scan actors currently loaded in the active UWorld. Refresh after level/World Partition streaming events are added.
- Boss discovery currently triggers at the first attack telegraph, not at long-range visual discovery.
- None of these changes have been compiled or tested in Unreal Editor yet.

This is the native data-to-existing-HUD integration, not a claim that the final Souls-style cartographic map is finished.
