# Cinderwatch — Hollow Marshal encounter controller setup

Status: C++ controller and setup contract. This is not a completed in-editor Blueprint encounter.

## Native controller behavior

`AEclipseBossEncounterController` provides three states:
- `Dormant`: the boss combat brain is held inactive.
- `Active`: the player crosses the entrance trigger and the boss brain is enabled.
- `Defeated`: the controller detects the boss reaching zero health, disables its brain, opens the configured persistent route key, and disables its entrance trigger.

The controller checks the saved boss key on BeginPlay. If `Boss_HollowMarshal` is already defeated, it restores the Defeated state and unlocks `Gate_Cinderwatch_OuterSeal` even if the defeated boss actor removed itself during loading.

The mobile HUD now displays a boss health bar only when `IsBossEncounterActive` is true, and still requires visual contact or an active telegraph.

## Required Unreal Editor setup

1. Compile the C++ module in a supported Unreal Engine environment.
2. Create a Blueprint child of `AEclipseBossBase` for The Hollow Marshal.
3. Set its archetype to DreadKnight, title to The Hollow Marshal, and persistent key to `Boss_HollowMarshal`.
4. Place the boss actor at the rear dais of the Cinderwatch Oath Hall. Do not spawn it at the player.
5. Create a Blueprint child of `AEclipseBossEncounterController` and place one instance at the Oath Hall entrance.
6. Assign the placed Hollow Marshal actor to the controller's `Boss` property.
7. Keep `BossPersistentKey` set to `Boss_HollowMarshal` and `DefeatUnlockKey` set to `Gate_Cinderwatch_OuterSeal`.
8. Size and position the entrance trigger so it activates only after the player intentionally enters the boss threshold.
9. Implement `OnArenaSealChanged` in the controller Blueprint:
   - When true, animate the authored entrance/exit doors or barriers into their sealed state and enable their blocking collision.
   - When false, open the route and disable the relevant blocking collision.
   - Do not seal the entrance before the player crosses the threshold.
10. Implement `OnEncounterStateChanged` for optional intro, audio, music, camera, and UI presentation. Keep gameplay control responsive.
11. Configure the actual world-state gate actor with persistent key `Gate_Cinderwatch_OuterSeal`. Its saved shortcut state is what makes the route remain open after reload.
12. Rebuild NavMesh and test the player capsule, boss pathing, pillars, doors, and camera from both sides of the threshold.

## Important behavior and limitations

- The native controller does not create door meshes, barriers, animations, music, boss intro cinematics, or a bespoke boss HUD. Blueprint events are hooks that must be implemented.
- The entrance trigger only detects the player and starts the encounter. It is not itself a physical door or arena seal.
- The controller currently supports one assigned boss actor. Do not reuse one controller for multiple bosses.
- The boss still uses the existing generic timed direct-damage attack system. Animation-timed weapon hitboxes, the Hollow Marshal's authored attack state machine, and phase-specific animations remain separate work.
- No Unreal compilation, editor execution, navigation build, save/load test, or gameplay test has been run from this update. Treat all code as source-level implementation pending engine validation.
