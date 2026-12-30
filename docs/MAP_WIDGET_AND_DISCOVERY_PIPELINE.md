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

## Unreal Editor UMG setup

1. Compile the ECLIPSEGame C++ module.
2. Create a Widget Blueprint with parent class `EclipseMapWidgetBase`.
3. Add a map background image inside a Canvas Panel. The background art must match the Ashen March coordinate bounds; no map image is supplied by this code change.
4. Implement `OnMapDataUpdated`. Clear or reuse the marker layer, then create a marker widget for each record.
5. Place each marker using `NormalizedPosition.X` and `NormalizedPosition.Y` multiplied by the map background's displayed width and height. Use the marker type to choose its icon/colour.
6. Draw the player marker from the event's `PlayerPosition` when `bHasPlayerPosition` is true.
7. Call `RefreshMapData` when the map opens so the player marker and discovered data are current.

## Still outstanding

- No actual UMG Widget Blueprint or map background texture has been authored.
- No terrain silhouette, contour drawing, fog-of-war mask, zoom/pan, compass, legend, or map-open input has been authored.
- This query scans actors currently loaded in the active UWorld. Re-query after level/World Partition streaming events are added.
- Map marker placement, save/load, discovery ordering, and UI rendering require Unreal Editor/gameplay testing.
- Boss discovery currently happens on its first attack telegraph, not when the player sees it from a distance. A dedicated boss discovery volume can move this event earlier later.

This document and native class provide the data/UMG contract; they do not claim that a finished in-game map screen already exists.


## Existing mobile HUD integration

The discovered-marker data is consumed by the existing `UEclipseMobileHUD::RefreshWorldMapMarkers` implementation. The in-game World Map menu now requests the unified marker list and displays discovered regions, landmarks, activated rest points, discovered bosses, unlocked gates, and shortcuts, sorted by distance from the player. Marker positions use the Ashen March world bounds already configured on the HUD. The player marker and coordinate readout continue to update while the map is open.

The separate experimental `UEclipseMapWidgetBase` scaffold is not required; the existing native mobile HUD is the map surface. The map remains a stylized placeholder canvas until proper terrain artwork, roads, fog-of-war rendering, zoom/pan, and touch-tested layout are authored.
