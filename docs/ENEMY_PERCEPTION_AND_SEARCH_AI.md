# Enemy perception and search AI

Enemies now use Unreal AI Perception Sight and Hearing rather than relying on the old single detection-distance check. Sight uses configurable radius, peripheral vision, and a Visibility-channel line trace, so solid environment blockers can hide the player. Attack resolution also checks line of sight.

Common enemies use a broad baseline. Elites gain more sight and hearing reach. Hunters have the strongest long-range awareness and widest peripheral vision; guardians have narrower awareness; flankers and ranged enemies have wider peripheral vision.

When an enemy sees the player, it remembers the last known position. Losing sight causes investigation of that location for a limited time, not live tracking of the hidden player's current location. Hearing stimuli can update the remembered location and trigger investigation. Hearing alone does not permit attacks: enemies need visual contact to commit an attack.

Blueprint event OnPlayerPerceptionChanged exposes sight, hearing, and last known location for future animation, sound, and authored search behavior.

Integration still needed: the player/world must emit Unreal noise stimuli for footsteps, sprinting, dodging, weapon impacts, and loud abilities. Configure collision visibility and NavMesh Bounds Volumes in the level. This is source-level work and has not been compiled by Unreal or tested in an Android package; GitHub checks are not an Unreal build.


## Reactive combat evasion

Enemies can now attempt a reactive sidestep/backstep when the player begins an attack or holds a heavy charge:
- The enemy must have visual contact, be within 460 Unreal units, and be inside the player's forward attack-facing arc.
- Common enemies have a lower evasion chance and longer recovery; elites react more often and recover sooner.
- Hunter, Skirmisher and Ranged profiles are more evasive; Guardian profiles are less evasive.
- Evasion uses a short lateral/backward movement impulse and a cooldown, so enemies cannot dodge every frame or become permanently untouchable.
- The same base behavior is inherited by boss classes unless a boss-specific override is added.

This is a first-pass reaction system driven by the player's attack state. It is not yet a hitbox prediction system: attack animation notifies, weapon traces, collision timing, stamina costs for enemy evasion, and authored dodge animations still need integration and in-engine testing.


## Attack-aware enemy defense

Enemy evasion now reacts during the player attack startup window rather than throughout the entire attack recovery. The player exposes the current attack class and facing direction to AI-facing Blueprint logic. Enemies use a more retreat-heavy response to heavy attacks and a more lateral response to quick attacks. This reduces late or recovery-phase false dodges. It remains a coarse startup-state response: the current melee overlap is still a single sphere query, not an animation-driven weapon trace, and no enemy dodge animation or navmesh collision validation has been authored yet.

Guardian enemies also brace when they see a player attack startup and are facing the player. Their existing frontal damage mitigation becomes stronger during that brief response; attacks from the side or rear do not receive the brace benefit. This is a code-level defensive state, not a shield animation or a separate block/parry hitbox.


## Patrol, ambush and low-health retreat

- Unalerted enemies select random patrol destinations around their spawn/home point and request navigation through their AI controller. A NavMesh is required for path-following.
- Hunter, Skirmisher and Elite enemies can prepare a one-time ambush when they first acquire a nearby player who is facing away. Their first committed attack becomes a lunge with a damage bonus; it is not a guaranteed hit.
- Hunter, Skirmisher and Ranged profiles can make one short retreat when health falls below a configurable threshold. They move away and offset sideways, then do not repeatedly trigger the retreat in the same encounter.
- These are first-pass state rules. They need authored patrol bounds, NavMesh coverage, animations and playtesting. There is no cover system, squad command tree or stealth visibility meter yet.


## World map foundation (mobile HUD)

- The existing native world-map overlay opens from MENU → WORLD MAP.
- The live player marker and X/Y coordinate readout use configurable map bounds on `UEclipseMobileHUD`.
- The map requests persistent discovered markers from `UEclipseWorldStateLibrary::GetDiscoveredMapMarkers`: regions, landmarks, activated checkpoints, discovered bosses, unlocked gates and shortcuts.
- Discovered regions reveal translucent rectangular footprints based on their activation extents. Undiscovered regions remain hidden from the marker layer.
- This is still a placeholder map canvas, not finished cartography or a true terrain fog-of-war system.
- The native C++ map/UI source has not been compiled in Unreal Editor here; verify UMG sizing, marker placement, save/load and Android touch behavior in an Unreal build.


## World map / field atlas

The existing mobile pause menu's World Map panel now renders persistent discovered-marker data. It uses stable keys and actor world positions rather than exposing every placed actor. Region and landmark entries require discovery; rest points require activation; boss markers require first encounter telegraph; shortcuts and gates require their saved unlock state. The HUD sorts entries by distance and draws up to 24 labels, plus the live player marker.

The map background is still a placeholder canvas. Authored terrain artwork, roads, paths, region borders, true fog-of-war, zoom/pan, custom icon assets and fast-travel integration remain outstanding.

## Patrol pause correction

Patrol AI now stops at a reached destination, waits for its configured pause duration, and only then chooses a new random patrol point. This replaces the previous behavior where a new destination could be issued immediately on arrival. Navigation still requires a placed NavMesh and a valid AI Controller.


## Group decision budget and readable enemy windups

Group-attack role selection previously scanned every nearby enemy on every active enemy Tick. It now caches each enemy's direct-attacker/flanker role briefly and staggers refresh intervals across actors, reducing repeated world scans on mobile while allowing roles to adapt as the player moves. The short cache can cause a brief role handoff delay; validate group behavior with several enemies in PIE.

Enemy attack windups now vary by attack family: quick attacks keep the shortest warning, heavy attacks are slower, lunges have a distinct intermediate warning, and ranged bursts have the longest initial warning. These are tuning values, not animation-authored timings; hook the Blueprint telegraph event to matching animation cues and adjust after testing.


## Nearby ally alert sharing

When one enemy gains direct sight of the player or receives a hearing stimulus, it now shares the last-known player location with living allies inside its configurable `AlertShareRadius` (default 1,250 Unreal units). Allies receive an investigation/heard state and the perception Blueprint event, but are not granted visual contact. They must still acquire their own line of sight before committing attacks. This gives groups a basic alarm-and-search response without making every enemy omniscient. It is a local proximity broadcast; walls, doors, and sound propagation are not yet modelled for the ally-to-ally alert.


## Coordinated group pressure roles

The nearby group no longer treats every non-leader as an identical circling ally. It assigns a short-lived local tactical slot based on distance to the player, with a stable actor-ID tie-break:

- Slot 0: nearest active enemy takes the direct pressure lane.
- Slot 1: nearest support fighter tries to take one flank.
- Slot 2: next support fighter takes the opposite flank.
- Slot 3+: reserve/support enemies hold a wider ring; ranged profiles preserve their preferred firing distance.

A flanker can commit an attack when the player is no longer facing it, while reserve enemies can punish only during a low-stamina opening. Role selection is cached and staggered to limit repeated world scans. This is a local proximity squad heuristic, not a full squad blackboard/cover system; it needs multi-enemy NavMesh and animation playtests to tune spacing, collision, and fairness.
