# Enemy perception and search AI

Enemies now use Unreal AI Perception Sight and Hearing rather than relying on the old single detection-distance check. Sight uses configurable radius, peripheral vision, and a Visibility-channel line trace, so solid environment blockers can hide the player. Attack resolution also checks line of sight.

Common enemies use a broad baseline. Elites gain more sight and hearing reach. Hunters have the strongest long-range awareness and widest peripheral vision; guardians have narrower awareness; flankers and ranged enemies have wider peripheral vision.

When an enemy sees the player, it remembers the last known position. Losing sight causes investigation of that location for a limited time, not live tracking of the hidden player's current location. Hearing stimuli can update the remembered location and trigger investigation. Hearing alone does not permit attacks: enemies need visual contact to commit an attack.

Blueprint event OnPlayerPerceptionChanged exposes sight, hearing, and last known location for future animation, sound, and authored search behavior.

Integration still needed: the player/world must emit Unreal noise stimuli for footsteps, sprinting, dodging, weapon impacts, and loud abilities. Configure collision visibility and NavMesh Bounds Volumes in the level. This is source-level work and has not been compiled by Unreal or tested in an Android package; GitHub checks are not an Unreal build.
