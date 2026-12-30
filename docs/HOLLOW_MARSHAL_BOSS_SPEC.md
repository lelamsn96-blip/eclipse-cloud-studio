# ECLIPSE — The Hollow Marshal: boss encounter specification

Status: authored design and implementation contract. The current C++ boss base does not yet implement this full moveset. Do not treat this document as a playable boss.

## Identity

**Name:** The Hollow Marshal  
**Home:** Cinderwatch Keep, Oath Hall  
**Role:** First major main-route legacy-dungeon boss  
**Combat identity:** A disciplined, heavy-armoured commander who controls space with deliberate weapon forms, measured advances, and punishable recovery windows. The fight tests observation and stamina discipline, not inflated health.

The Marshal should feel like a former battlefield authority whose movements remain controlled even after the keep has fallen. Avoid copying any named boss, animation, weapon silhouette, arena layout, or attack sequence from another game.

## Arena contract

The arena is a long rectangular oath hall with:
- A clear central lane for readable weapon spacing.
- Four damaged pillars placed off the centre line. They can interrupt sightlines but must not create permanent safe hiding spots.
- Broad side bays that allow lateral movement and recovery.
- A rear dais as a visual focal point, not a raised position that traps the boss.
- A clear entrance threshold and a quiet pre-fight space outside the arena.

The boss must remain navigable around the pillars. Heavy attacks may disturb designated breakable props only after those props have explicit gameplay collision and destruction rules. Do not let attacks pass through solid pillars or walls.

## Encounter state flow

1. **Dormant:** boss actor exists in its authored level but does not engage.
2. **Approach:** player crosses the Oath Hall threshold; doors/arena state transition is driven by a dedicated encounter controller.
3. **Intro:** short authored presentation; gameplay control is restored promptly.
4. **Active:** boss AI selects attacks based on distance, facing, recent player behavior, phase, and cooldowns.
5. **Phase transition:** at 65% health and 30% health. Each transition has a distinct animation/audio/arena cue and a short, fair recovery window.
6. **Defeated:** stop attacks, play defeat presentation, award the existing boss reward once, save Boss_HollowMarshal, and unlock the intended Cinderwatch route.
7. **Return:** the boss remains defeated after reload and checkpoint rest; the route shortcut stays open.

The existing save code already records defeated boss keys, but the placed boss must be configured with PersistentBossKey = Boss_HollowMarshal. The arena gate and route unlock still require actual level actors and progression wiring.

## Phase design

### Phase I — The Oath (100% to 65%)

Purpose: establish a readable duel and teach the boss's core rhythm.

- **Measured Cut:** one deliberate horizontal sword strike. Short-to-medium reach, clear shoulder/weapon preparation, moderate recovery.
- **Marshal's Advance:** a guarded step forward followed by a single close-range strike. The advance closes space but should not track the player indefinitely.
- **Pommel Check:** a short-range interrupt attempt when the player stays too close for too long. It has a clear close-quarters tell and modest damage.
- **Heavy Verdict:** a slower overhead impact with a distinct sound and a longer recovery. It should be avoidable by spacing or a well-timed dodge; blocking costs meaningful stamina.

Phase I should not chain every move into another attack. The player needs reliable opportunities to learn and respond.

### Phase II — The Broken Standard (65% to 30%)

The Marshal changes stance and begins using the off-hand shield more actively. Increase pressure through new decisions, not just raw damage.

- **Shield Feint:** a visible shield commitment that pauses briefly, then transitions into either a quick cut or a delayed heavy. The two outcomes must have distinguishable follow-throughs; do not make the player guess from an identical animation.
- **Crossing Step:** a short diagonal reposition followed by a lateral cut. It is designed to challenge stationary circling, not to teleport or turn instantly.
- **Standard Breaker:** a slower two-part sequence: first a committed shield/weapon pressure action, then a follow-up only if the player remains in the threatened lane. The follow-up must have its own readable timing.
- **Rallying Stance:** a brief defensive posture that reduces frontal pressure. The player can reposition, wait, or attack from a valid flank. It is not an invulnerable healing phase.

Phase transition cue: the Marshal plants the weapon, changes stance, and the arena audio shifts. No unavoidable damage during the transition.

### Phase III — No Banner Remains (30% to defeat)

The Marshal abandons some defensive discipline and commits to shorter, more forceful sequences. Keep the core rules readable.

- **Ruinous Lunge:** a committed forward thrust with a limited correction window. A miss should create a meaningful recovery opportunity.
- **Falling Standard:** a heavy overhead impact followed by a delayed short-range shock effect. The ground cue must clearly show the affected area; the effect must not extend through walls or pillars.
- **Threefold Oath:** a three-action sequence with varied timing: measured cut, delayed cut, then a committed finisher. Do not make every hit track perfectly; lateral movement should matter.
- **Last Command:** used sparingly at low health, a broad arena-control move that leaves a clear safe lane or safe side bay. It should be a memorable climax, not a screen-filling unavoidable attack.

Phase III should feel more urgent while preserving reaction time and punish windows. Do not shorten every telegraph globally.

## Decision logic

The boss should not read hidden player inputs or react to private state such as the exact dodge button press. It can react to visible behavior:
- If the player repeatedly holds guard, favour a slower stamina-pressure option after a cooldown.
- If the player stays at long range, use the committed advance or lunge, with bounded tracking.
- If the player circles continuously, use the crossing step, but keep turn speed and reposition distance fair.
- If the player stays close, use the pommel check only with a distinct tell and cooldown.
- If the player repeatedly attacks during a defensive stance, keep the stance brief and punishable from the side/rear.
- Avoid selecting the same high-pressure move twice in a row unless a deliberate combo is authored.

Use weighted choices and cooldowns. Do not make the boss randomly choose an attack that cannot connect from its current distance or orientation.

## Telegraph and recovery contract

Every attack needs:
- A unique start pose and readable animation/audio cue.
- A clear attack lane or affected area.
- A defined resolution time driven by animation notifies or an equivalent synchronized event.
- A real hitbox/trace/projectile active only during the intended attack frames.
- A recovery interval in which the boss can be punished.
- Cancellation on boss defeat, interruption, phase transition, or encounter shutdown.

The current AEclipseBossBase telegraph timer resolves all attacks through a distance/facing/line-of-sight check and applies direct damage. It does not create weapon hitboxes, a true lunge movement, a shockwave, or animation-synchronised damage. The Blueprint events are hooks only. These mechanics must be implemented before this design can be called playable.

## Fairness and difficulty rules

- The player must be able to read the attack before its active frames.
- Do not use unavoidable damage, instant 180-degree tracking, attacks through solid geometry, or hidden input-reading.
- Heavy attacks should be threatening but have clear counterplay through spacing, dodge timing, guard stamina management, or a safe lane.
- The boss should not endlessly chain attacks. Respect recovery and player punish windows.
- Difficulty should come from timing, spacing, sequence recognition, and stamina decisions, not merely increasing health or damage.
- Tune on the actual Android target after animation, collision, and performance tests.

## Rewards and world change

On first defeat only:
- Existing reward target: 500 XP and 900 Echoes.
- Persist Boss_HollowMarshal.
- Unlock Gate_Cinderwatch_OuterSeal and the planned return shortcut only when their world-state actors are placed and configured.
- Add a unique Marshal remembrance/relic reward through the loot system in a later implementation pass; do not invent an item asset before it exists.

The current boss base awards the XP/Echoes and saves a boss key. The gate/shortcut actor still needs a configured RequiredBossKey and an actual placed actor. Verify rewards are not duplicated after save/load.

## Blueprint and implementation checklist

1. Create a dedicated Hollow Marshal Blueprint child of AEclipseBossBase.
2. Set archetype to DreadKnight, title to The Hollow Marshal, and persistent key to Boss_HollowMarshal.
3. Create and assign the final skeletal mesh, animations, weapon/shield meshes, materials, audio, and animation montage assets.
4. Implement each move as a named attack state with phase eligibility, selection weight, cooldown, range, facing, tell, active window, and recovery.
5. Add animation notifies for hitbox activation/deactivation and phase transition timing.
6. Use weapon traces or collision volumes during active frames; use a separate authored ground-area check for Falling Standard.
7. Add bounded movement for Marshal's Advance and Ruinous Lunge; validate collision and navigation around pillars.
8. Add a boss encounter controller for threshold entry, arena transition, HUD activation, defeat, and exit.
9. Place the boss at the rear dais in the Cinderwatch sublevel. Do not spawn it near the player.
10. Wire Boss_HollowMarshal to the persistent outer-seal gate and return shortcut.
11. Test all three phases, line-of-sight, collision, animation timing, save/load, checkpoint rest, camera readability, and Android performance.

## Current code gap

The existing boss base has generic archetypes, three health phases, telegraph callbacks, and direct damage checks. It does not yet implement the attack catalogue, distinct per-phase state machine, animation-timed hitboxes, authored lunge movement, shockwave area logic, boss encounter controller, or actual Blueprint assets. This document specifies the intended boss; it is not evidence of a completed implementation.

## First C++ combat implementation pass

The DreadKnight branch now has phase-specific attack selection:
- Phase I: QuickStrike, HeavyImpact, Lunge, PommelCheck.
- Phase II: ShieldFeint, CrossingStep, StandardBreaker, HeavyImpact.
- Phase III: FallingStandard, ThreefoldOath, LastCommand, Lunge.

Each pattern has its own warning duration and a distinct forward box or ground-area overlap volume. At resolution, the code queries the Pawn collision channel, confirms the player is inside the attack volume, checks visibility, and applies damage once. The mobile boss HUD can display the pattern label through the existing telegraph interface.

**This remains an intermediate collision-based prototype, not the final animation-driven combat system.** A reusable native AnimNotify class now calls the boss impact hook when placed on a montage, while the timer fallback remains available when notify mode is disabled. Lunge uses a bounded forward CharacterMovement launch; Crossing Step uses a bounded diagonal launch before its overlap check. Threefold Oath has an initial hit and two timed follow-up checks. Falling Standard and Last Command still use simple spherical ground-area checks, and Shield Feint still has no authored branching animation follow-up. Weapon socket traces, montage assets, and in-engine collision tuning remain outstanding.


## Animation impact integration and current code status

The boss base exposes `NotifyBossAttackImpact()` and the module now includes `UEclipseBossAttackImpactNotify`, a reusable native AnimNotify. To use animation-timed impacts, enable `bUseAnimationNotifiesForAttacks` on the boss Blueprint and add the **ECLIPSE Boss Attack Impact** notify to the attack montage at its actual impact frame. The notify calls the boss impact hook through the owning skeletal mesh. With the option disabled, the existing warning timer remains the fallback. This source class does not create or assign montage assets automatically.

The Dread Knight's Lunge applies a short forward character launch at impact. Crossing Step now applies a bounded diagonal launch across the player's current relative direction before resolving its cut. Threefold Oath has an initial impact followed by two timed follow-up checks, with the follow-ups cancelled if the encounter is deactivated or the boss ends play.

These are still capsule/box overlap checks at the impact moment, not continuous weapon-socket traces. The animation hook is a timing bridge; no boss montage assets or AnimNotify Blueprint assets have been authored or tested in Unreal. Lunge collision response, navmesh interaction, multi-hit spacing, and player dodge fairness still require in-engine tuning.


## Attack recovery implementation pass

The boss base now assigns a distinct post-impact recovery window to each attack pattern. While recovery is active, `PerformEnemyAttack` refuses to begin another telegraph, preventing the generic enemy attack loop from immediately chaining a new move. Recovery is longer for committed attacks such as Standard Breaker, Falling Standard, Threefold Oath, and Last Command, and shorter for Quick Strike and Pommel Check. Threefold Oath starts its recovery only after the final follow-up hit; encounter shutdown and EndPlay clear both follow-up and recovery timers.

These are code-level timing gates, not authored recovery animations or guaranteed player punish windows. Actual animation playback, stagger interactions, movement lock, and tuning still require Blueprint montage setup and Unreal runtime testing.


## Readable-behaviour selection and anti-repeat pass

Attack selection now builds a phase- and archetype-specific candidate pool, then removes the immediately previous pattern whenever another valid option exists. The boss can favour a heavy pressure option while the player is visibly guarding, and selected archetypes can favour a lunge when the player is beyond the normal attack distance. The former direct reaction to the player's dodge-invulnerability flag was removed; the boss does not inspect private dodge timing to choose an attack.

This is a first-step adaptation system, not a learned combat model. It currently observes guard state and distance only; it does not yet measure repeated circling, attack frequency, stamina habits, or maintain per-move cooldown history. Candidate weighting and range/facing validation still need tuning in Unreal.


## Behaviour observation and response pass

The player combat class now exposes two limited, visible-behaviour signals to boss logic: continuous guard-hold duration and a monotonically increasing count of committed weapon attacks, with a short five-second observation window for repeated attacks. The boss base samples the player's relative direction around the boss to estimate sustained circling. The Dread Knight and selected heavy archetypes can favour a heavy pressure pattern after sustained guarding, subject to a four-second response cooldown; the Dread Knight and final boss can favour Crossing Step after a sustained orbit. Orbit observation is bounded by distance and decays when the player leaves useful combat range. This is deterministic telemetry, not machine learning, and it does not read private dodge invulnerability or button inputs. Crossing Step still resolves through the existing overlap prototype: no authored diagonal movement or animation exists yet. These changes have only received source-level review; Unreal compilation and gameplay tuning remain outstanding.


## Native animation notify setup

1. Compile the project in a supported Unreal Engine environment.
2. Open the boss attack montage and add a notify track at the intended impact frame.
3. Add **ECLIPSE Boss Attack Impact** at that frame.
4. Enable `bUseAnimationNotifiesForAttacks` on the placed boss Blueprint only after its montage and notify are assigned.
5. Keep the flag disabled for any attack that still relies on the fallback timer; do not enable it on a boss whose montage has no impact notify or its attack will remain telegraphed without resolving.
6. Test each montage against player dodge, guard, walls, pillars, and uneven ground. The current impact is still a volume overlap, not a continuous weapon socket trace.

Crossing Step movement uses CharacterMovement launch and therefore remains subject to capsule collision and movement settings. Its actual displacement, navmesh interaction, and attack fairness must be tuned in Unreal; no editor or packaged gameplay test has yet been run.



## Phase-transition gameplay lock and presentation hooks

A phase threshold now starts a bounded transition state (default 1.6 seconds, editable per boss). On transition, any pending telegraph, multi-hit follow-up, and recovery timer are cleared; the boss stops movement and its normal enemy brain is gated until the transition timer completes. Blueprint events expose transition start and finish so the boss asset can play a stance change, audio cue, camera treatment, arena response, or UI phase indicator. The existing phase-changed event remains available for updating phase-specific visuals and logic.

This creates a protected presentation interval without forcing an animation asset into C++. The Blueprint must still provide the actual transition montage/audio/camera work. The timer and AI gate are source-level only and require in-engine checks for interruption, death during transition, multiplayer assumptions, and tuning.


## Distinct archetype attack families

The boss attack selector now gives each archetype a phase-aware candidate family rather than sharing one generic two-move list:
- Mire-Crowned Matriarch: Burrow Rush, Bog Slam, Root Snare.
- Bell-Tower Colossus: Chain Drag, Bell Quake.
- Veiled Star-Seer: Rift Step, Starfall.
- Tempest Wyrm: Tempest Breath, Storm Dive.
- Eclipse Sovereign: Sovereign Rend, Eclipse Nova.
- Hollow Marshal retains its existing three-phase commander moveset.

The new patterns have separate warning labels, damage/range/area tuning, and recovery durations. Several also have CharacterMovement bursts during the warning. These are greybox signatures, not finished bespoke attacks: Root Snare does not apply a root status; Starfall, Bell Quake and Eclipse Nova are area checks rather than authored falling projectiles/VFX; Tempest Breath is not a projectile system. Unique skeletal animations, sound, Niagara, hit reactions, and boss-specific AI remain outstanding.


## Root Snare status effect

The Mire-Crowned Matriarch's Root Snare now applies a temporary movement slow when its attack collision check hits the player: movement speed is multiplied by 0.58 for 2.4 seconds. The slow is integrated into the existing carry-weight movement calculation, so it does not get overwritten on the next player Tick. Reapplying the slow refreshes its remaining duration without stacking the multiplier indefinitely, and checkpoint respawn clears it. This is a movement debuff, not a full root/immobilize; dodge remains available. Tune the duration and multiplier in playtests.


## Distinct telegraph timing for expanded boss attacks

The expanded archetype attacks now have individual warning durations rather than inheriting only a broad archetype default. Heavy area attacks such as Bell Quake, Starfall, Tempest Breath, and Eclipse Nova receive longer warning windows; movement attacks such as Rift Step have shorter but still bounded warnings. Phase III retains its modest warning-time reduction. These timings are initial tuning values and need testing against animation length, camera readability, and player dodge timing.


The player character also exposes `IsMovementSlowed`, `GetMovementSlowRemaining`, and the Blueprint event `OnMovementSlowChanged(bool, RemainingSeconds)`. A character Blueprint can use this to display a restrained status icon, trigger a brief root/earth visual effect, or play a status sound; the native code does not force any specific UI or VFX asset.


## Mobile HUD boss-readability and status pass

The native mobile HUD now displays the active boss phase, a phase-transition label, and the current attack telegraph name with its remaining warning time. The warning is visible only while an activated boss is telegraphing an attack, and the boss phase/telegraph labels are hidden when no eligible boss is active. This uses the existing boss getters; it does not add attack animations or change their collision timing.

The player HUD also displays a temporary `SLOWED` status line with the remaining duration while the Root Snare movement debuff is active. It hides automatically when the effect expires. These are functional text indicators; custom icons, status VFX, audio and localization remain presentation tasks.


## Animation-notify watchdog and warning display

When `bUseAnimationNotifiesForAttacks` is enabled, the boss still displays the authored warning countdown while waiting for the montage's impact notify. A separate bounded fallback delay (default 1.15 seconds after the warning) resolves the attack if the notify is missing or misconfigured, preventing a permanent telegraph lock. A valid notify clears the watchdog and resolves immediately. The displayed warning timer is independent of the watchdog delay, so the HUD does not show the fallback grace as extra player reaction time. This is a safety fallback; actual montage timing and hit fairness still require in-engine testing.
