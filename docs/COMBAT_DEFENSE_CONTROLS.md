# ECLIPSE Combat Defense Controls

## Dodge invulnerability window
- A successful dodge grants 0.32 seconds of damage immunity (I-Frames).
- Dodge stamina cost and cooldown remain separate from the immunity timer.
- Starting a dodge cancels active guard.
- The immunity is currently a simple damage gate; dodge animation timing, directional hit reactions and network authority are not implemented.

## Directional guard
- GUARD toggles a held defensive state on mobile.
- Guard only reduces damage from sources in front of the player.
- A successful block reduces incoming damage by 68%.
- Each blocked hit costs stamina equal to 55% of the incoming damage, with a minimum cost of 1.
- Guard drains 16 stamina per second while active.
- If the player cannot pay the block cost, guard breaks, the hit deals 115% damage, and guard turns off.
- Guard has no shield-specific animation, chip-damage effects, guard meter UI or directional impact VFX yet.

## Timed parry
- PARRY remains a separate tap with a 0.22-second active window and 0.85-second cooldown.
- A successful parry nullifies an enemy-caused hit and applies 65 poise damage to the attacker.
- It is still a timing prototype, not an animation-notify-driven parry.

## Charged heavy attack
- Hold HEAVY to charge; release to attack.
- Charge reaches maximum after 1.25 seconds.
- Full charge adds up to 65% damage and 75% poise pressure.
- Full charge increases stamina cost by up to 30% and startup time by up to 35%.
- The mobile HUD uses button press/release events; the old direct RequestHeavyAttack call remains available for Blueprint or keyboard integration.

## Validation status
Source files and declarations were checked in GitHub after edits. Unreal Editor compilation, Android packaging, input testing on a physical phone and balance testing have not been performed.


## Enemy difficulty ranks
- Common enemies retain the base health, poise and damage profile.
- Elite enemies use configurable defaults: 1.45x health, 1.5x poise, 1.3x base damage, slightly faster movement and a longer attack interval.
- Common attacks have a short 0.27-second internal wind-up; elite attacks have a 0.40-second wind-up. There is no HUD countdown or attack-name prompt.
- The attack resolves only after the warning. The target is rechecked for valid state, range and facing, so moving away can avoid the hit.
- The mobile HUD also displays a countdown for the nearest enemy currently preparing an attack; boss warnings take priority while a boss is active.
- Blueprint hooks `OnEnemyAttackTelegraphStarted` and `OnEnemyAttackResolved` allow enemy-specific warning animation, sound and impact presentation.
- These values are initial balance targets, not final tuning. Elite status is assigned per enemy Blueprint through `EnemyRank`.


## Enemy behavior profiles
- Pursuer: closes distance and pressures the player directly.
- Flanker: circles while approaching and attempts to attack from changing angles.
- Guardian: slower, more resistant, and reduces frontal incoming damage.
- Hunter: faster pursuit, with extra pressure when the player's stamina is low.
- Skirmisher: uses lateral movement and retreats when crowded.
- Ranged: tries to preserve distance and attacks from farther away.
- Enemy attack sequences vary between quick, heavy, lunge and ranged-burst patterns. Blueprint events expose the attack type so authored animation and sound can communicate intent without HUD prompts.
- These profiles are selectable per enemy Blueprint. They do not yet include obstacle-aware navigation or fully authored animation sets.
