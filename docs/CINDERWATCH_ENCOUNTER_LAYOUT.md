# ECLIPSE — Cinderwatch Keep encounter layout

Status: encounter-design and editor-anchor specification. This is not a playable encounter implementation.

## Design goals

Cinderwatch should test observation, spacing, stamina management, target priority, and route choice before the Hollow Marshal. Avoid stacking every enemy into one unavoidable group. Each pocket should have readable sightlines, a retreat route, and a reason to explore side spaces.

## Encounter sequence

| Anchor | Area | Composition concept | Purpose |
|---|---|---|---|
| CW01 | Lower approach | Two common Pursuers | First warning that the keep is occupied; separated enough to avoid an instant crowd |
| CW02 | Raised approach | One Ranged enemy | Teaches the player to use cover and choose an approach |
| CW03 | Gatehouse centre | One Guardian | Holds the central lane |
| CW04 | Gatehouse flank | One Flanker | Pressures players who tunnel on the Guardian |
| CW05 | Courtyard west | Small Pursuer patrol | Main route encounter with room to reposition |
| CW06 | Cistern | One Guardian | Uses the central obstacle to create a distinct fight |
| CW07 | Courtyard east | One Ranged enemy | Optional pressure that can be approached from cover |
| CW08 | South side chamber | One Skirmisher | Optional side-room encounter and exploration reward |
| CW09 | North side chamber | One Hunter | Optional side-room encounter; different behavior from the south room |
| CW10 | Inner hall front | One Pursuer | Starts the inner keep sequence |
| CW11 | Inner hall rear | One Guardian | Staggered second threat; do not activate too early |
| CW12 | Oath hall threshold | One Elite Guardian | Final pre-boss sentinel; keep a quiet threshold between it and the boss arena |

The table is a composition plan, not a requirement to place all enemies at once. Encounter activation should be local to the relevant room or route. Do not let an enemy in a side chamber alert every enemy in the keep.

## Placement and behavior rules

- Use the existing enemy behavior profiles: Pursuer, Flanker, Guardian, Hunter, Skirmisher, and Ranged.
- Use Common enemies for most encounters. CW12 is the only planned Elite in this first pass.
- Keep ranged enemies behind real collision cover with a navigable route for the player to close distance.
- Give flankers side paths that are actually walkable and do not require teleporting through walls.
- Guardians hold a lane but should not seal every exit.
- Patrol routes must remain inside the room/yard they belong to. Do not route patrols through locked doors or the boss arena.
- Each encounter should have an explicit activation boundary and a reset/defeat policy. Avoid spawning enemies around the player.
- Side chambers are optional and should provide a distinct reward or lore item; the main route must not depend on entering them.
- Do not place normal enemies inside the Hollow Marshal arena. The boss encounter is its own encounter state.

## Editor anchor pass

Run `BuildCinderwatchEncounterAnchors.py` after `BuildCinderwatchKeepGreybox.py`. It places 12 TargetPoint planning markers tagged `ECLIPSE_CW_EncounterAnchor`. Labels identify intended behavior. These are not enemy actors and do not have AI, health, collision, loot, or activation logic.

In the editor, replace or use each marker as a reference when assigning the appropriate enemy Blueprint class. Add patrol paths and local encounter triggers only after the greybox is inspected and NavMesh is rebuilt.

## Validation checklist

1. Every anchor sits on a walkable surface and has safe capsule clearance.
2. No anchor blocks a doorway, stair landing, checkpoint, or the boss entrance.
3. Each ranged firing position has a valid line of sight and at least one player approach using cover.
4. Flanker and patrol routes are connected on NavMesh and stay inside their intended pocket.
5. Encounters activate only when the player enters the correct local area.
6. Defeated enemies follow the intended checkpoint and save rules.
7. Side-room encounters remain optional.
8. The final sentinel does not activate the boss before the player crosses the intended boss threshold.
9. Mobile performance is measured in Unreal on target hardware; no performance claim is made from source review.

## Current limitations

The existing C++ enemy base provides behavior profiles, perception, patrol, evasion, and telegraph callbacks, but these anchors do not instantiate enemies or create encounter managers. The current enemy attack implementation still needs animation-timed hitboxes/projectiles and in-engine tuning. The boss arena has no placed Hollow Marshal actor or encounter trigger yet. No Unreal compile, editor execution, NavMesh build, or gameplay test has been performed by this update.
