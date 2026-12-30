# ECLIPSE — gradual world-map discovery API

Branch: `experiment/unreal-5.8`

## What this pass adds

- `UEclipseMapLibrary::GetDiscoveredMapMarkers` returns only placed Region and Landmark actors whose persistent keys have already been discovered in the save slot.
- Each result contains the stable key, display name, marker type, world position, and normalized 0..1 map position.
- `WorldToNormalizedMapPosition` converts world XY to a normalized map coordinate, clamped to the supplied bounds.
- The query reads the existing world-state save through `UEclipseWorldStateLibrary`; undiscovered regions and landmarks are not returned.

## Ashen March map projection

For the current blockout envelope:
- Map origin (lower-left XY): `(-12000, -9000)`
- Map size: `(24000, 18000)` cm
- Call `GetDiscoveredMapMarkers` with those values.
- Place each returned marker at `NormalizedMapPosition` on the map image/widget. X increases east/right and Y increases north/up; invert Y only if the chosen UI image uses a top-left origin.

## Blueprint/UI integration

1. On opening the world map, call `GetDiscoveredMapMarkers` with the player/world context.
2. Clear the widget's previous marker children.
3. For each returned marker, create the correct Region or Landmark marker widget.
4. Set its normalized position on the map canvas; use PersistentKey as the stable identity.
5. Keep undiscovered terrain obscured in the map artwork. This API reveals marker data only; it does not generate fog-of-war texture, terrain drawing, player heading, zoom, pan, or map menu input.

The map remains a greybox projection until a surveyed terrain image/texture and a real UMG map widget are authored. Boss icons, checkpoints, quest markers, and map legend are not included in this API pass.

## Verification boundary

Static source review only. The new C++ files have not been compiled with Unreal Header Tool or a UE 5.8 editor, and the Blueprint widget integration has not been run.

## Discovery progress

`GetRegionDiscoveryProgress` returns a 0..1 completion fraction and outputs the discovered/total region counts. The total is based on Region actors actually placed in the loaded world, so it reports zero until the nine region actors are placed in the level. This can drive a simple map header such as “4 / 9 regions discovered”.
