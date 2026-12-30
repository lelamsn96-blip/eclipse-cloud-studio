# ECLIPSE — Map Widget and Discovery Pipeline

## Current native implementation

The experiment branch now contains a Blueprint-facing map data pipeline:

- `FEclipseMapMarkerData` provides key, display name, type, world location, and normalized map position.
- `UEclipseWorldStateLibrary::GetDiscoveredMapMarkers` returns only markers the player has earned/discovered in the active world.
- `ProjectWorldPositionToMap` converts world XY into normalized 0–1 coordinates, with Y inverted for a top-down map.
- `UEclipseMapWidgetBase` refreshes the marker list and current player position when constructed or when Blueprint calls `RefreshMapData`.
- `OnMapDataUpdated` is the Blueprint event for rebuilding or updating the visual marker layer.

## Discovery rules

| Marker | When it becomes visible |
|---|---|
| Region | Player enters its region discovery volume |
| Landmark | Player discovers the landmark |
| Checkpoint | Player activates/rests at the checkpoint |
| Boss | Boss begins its first telegraphed attack against the player |
| Shortcut | Shortcut has been unlocked |
| Gate | Gate key has been recorded as unlocked/defeated |

Undiscovered regions, landmarks, bosses, and checkpoints are not returned by the map query. The boss's exact location is not revealed merely because the actor exists in the level.

## Ashen March map coordinates

Use these defaults on the Ashen March map widget:

- Map minimum XY: `(-12000, -9000)`
- Map size XY: `(24000, 18000)`
- Normalized X: `(WorldX - MinX) / Width`
- Normalized Y: `1 - ((WorldY - MinY) / Height)`

The widget class defaults to these bounds. A different region/level must override them in its derived Widget Blueprint.

## Existing mobile HUD integration

The project already has `UEclipseMobileHUD` and a native World Map panel. Its `RefreshWorldMapMarkers` now calls `UEclipseWorldStateLibrary::GetDiscoveredMapMarkers` and renders the unified discovered-marker list. The existing live player marker and coordinate display remain active while the map is open.

No extra Widget Blueprint parent class is required. The existing HUD creates the map panel in C++ and is the surface for subsequent art/layout work.

## Still outstanding

- The map surface is still a stylized placeholder canvas, not a hand-authored cartographic map.
- No actual terrain silhouette, contour drawing, road/path art, fog-of-war mask, zoom/pan, compass, or touch-tested map interactions have been authored.
- The query scans actors currently loaded in the active UWorld. Re-query after level/World Partition streaming events are added.
- Map marker placement, save/load, discovery ordering, and UI rendering require Unreal Editor/gameplay testing.
- Boss discovery currently happens on its first attack telegraph, not when the player sees it from a distance. A dedicated boss discovery volume can move this event earlier later.

This stage connects persistent world discovery to the existing native mobile map. It does not claim a finished Souls-style map screen or fog-of-war system.
