# Eye of Eternity — Malygos (map 616)

Strategy key `wotlk-eoe`. `Definition/EoEDefinition_Malygos.cpp` has every row and rule; the
functions they name are in `Util/`: `EoEEncounter_Malygos` for P1 and what each bot sees,
`EoEEncounter_Adds` for P2, `EoEEncounter_Drakes` for P3, `EoEEncounter_SpeedKill` and
`EoESpeedKillSparks` for the speed kill, `EoEData.h` for ids and tuning constants. Cross-raid
conventions are in [README.md](README.md). **User call** marks a choice only the user changes.

## Settled — do not re-audit

Verified against `boss_malygos.cpp`:

- **No "Deep Breath" spell exists in this core.** `SAY_DEEP_BREATH` is only the P2 Surge windup
  yell, and `56430` is Arcane Overload. A Deep Breath dodge built on it was deleted: the bubbles are
  shelter, not a hazard (see P2).
- **The P2 floor is not gone**: the platform is destroyed only at P3 start. P2 anti-fall is a
  recenter: a bot past 30 yd from centre is walked back to 3 yd inside it. The real P2 hazards are
  Arcane Overload and the Surge of Power beam.
- Ids: Static Field `57430` → `NPC_STATIC_FIELD 30592`, 9,425 a tick in 30 yd; Arcane Storm `61693`
  (random target, heal through); Surge P2 `56505` → `NPC_SURGE_OF_POWER 30334`; Surge P3 `57407`
  (10) / `60936` (25); Arcane Pulse `57432` (every 3 s, **30 yd** around the boss, ~28k: a
  positioning hazard); Vortex `56105` (server-driven). Centre anchor `{754.395, 1301.27, 266.1}`.
- **Vortex cannot be broken by immunity.** The core makes the **player** cast 55853 on a Vortex
  trigger with `TRIGGERED_FULL_MASK`, and the aura sits on the **trigger**, so there is no
  player-side aura to purge. Breaking it needs a core change.
- **Nobody heals ahead of Arcane Breath**, in either P1: [predictive tank
  healing](README.md#predictive-tank-healing-raidpredictivehealingh) saved nobody in a replay, in
  lower gear either ([as for
  Sartharion](obsidian-sanctum/sartharion.md#the-raid-splits-across-two-corridors)). The cast takes
  1 s, less than any heal, and the tank was at full health before 93-98% of the breaths.
- **The normal P1 suppresses no heal or buff cast.** "Disc priests never shield on Malygos" was a
  generic priest bug ([../classes/priest.md](../classes/priest.md)). P1 leaves healers targetless;
  only `KeepsHealerInCombat` ([README.md](README.md#targeting-the-whole-fight)) keeps them on the
  combat engine, where the shield lives.

## Phase model

P1 = Malygos attackable and no adds. P2 = disc adds (`NPC_NEXUS_LORD` / `NPC_SCION_OF_ETERNITY`) up.
P3 = on a Wyrmrest Skytalon (30161), or on foot once a living raider rides one, latched until the
phase changes: a raider whose drake had died played P1 at height 0. **P4 = transition**
(`MalygosPhase::Transition`): in combat, Malygos non-attackable, not mounted. P4 exists because with
no phase every override lifted and **the default raid strategy resumed on a collapsing platform**.
It also catches the **pull intro**, which wants the P1 hold spots instead; full health tells the two
apart.

`GetMalygos` falls back to `FindNearestCreature` so detection survives the non-attackable flag.

## No navmesh, no vmaps, no terrain

**Map 616 ships no `.mmtile` files, no vmaps and no height**: there is no collision geometry here,
and **navprobe cannot answer this map**. What that does is in
[../engine/pitfalls.md](../engine/pitfalls.md#movement-that-silently-no-ops) and
[../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#vehicles-and-flight).
Specific to 616: `Map::GetHeight` answers 0.0 everywhere while the platform sits near Z 266, so
`UpdateAllowedPositionZ` pins any **non-flying** unit to Z 0. A drake rider counts as non-flying, so
after the kill `move to loot` and `follow` dove the flight to Z 0. The gate therefore stays open for
Skytalon riders past the kill (`MalygosGateOpen`).

## P1 — Power Sparks

Sparks reaching Malygos stack a damage + haste buff (56152) into a soft enrage. A spark spawns at
one of four corners, 94–107 yd from centre, walks straight at Malygos at 6.0 yd/s, and hands over
its buff at 12 yd, centre to centre.

- **Reach decides who shoots it.** Nobody walks in P1, so `SparkToKill` only returns a spark the bot
  can hit standing still, of those the one nearest Malygos. Without that gate bots stood locked onto
  a spark 100 yd away. The tank never switches: dropping Malygos swings the breath cone.
- **A killed spark stays `IsAlive()` for 60 s**, unselectable and unattackable. Unfiltered, the
  corpse kept the trigger firing, masked a live spark and drew Chains of Ice, so every consumer goes
  through `LiveSparks`. **The filter stays spark-specific**: Arcane Overload, Static Field, Surge of
  Power and the hover disks are `UNIT_FLAG_NOT_SELECTABLE` from spawn, so the same test in the
  creature cache would blind the bubble seek, the surge dodge and the disk boarding.
- The corpse's aura 55852 fires 55849 once a second: **+50% damage done** within **8 yd**. **Damage
  dealers shift into a pool near him**: melee at most 5 yd and only in reach of him, casters any;
  never tanks, healers, hunters or the grip DK. A spot counts only on the platform, clear of the
  tank and flank spots and the breath cone, and in the healers' reach.
- **A pool is kept, by GUID, while its spot counts**, and left at once when it stops counting. A new
  one must fit with 0.5 yd of the 5 to spare. While he walks to the main tank it must also fit from
  11 yd short of the tank spot, the nearest he comes to rest (`NextStand`), and none is taken in a
  Vortex, on his way to anyone else or as he rises at 50%. Judged afresh every tick, 9 pools a pull
  were left again within 3 s; waiting until he stands costs more time in them.
- **The DK walks out to grip, then back.** Death Grip lands the spark *on the caster*, so where he
  stands decides who gets the corpse's buff and whether it lands inside the 12 yd handover.
  `POWER_SPARK_GRIP_OFFSET` is **+4.5 yd**; the window is 1.5 yd wide and both bounds are hard:
  below **+3.7** a spark on his bearing is out of the grip's 31.5 yd, above **+5.2** the spot is
  under 18 yd from him and duty never starts.
- **No range gate on the grip**: `CanCastSpell` passes `SPELL_FAILED_OUT_OF_RANGE` as castable
  ([../engine/action-selection.md](../engine/action-selection.md#casting)). The choice is bounded by
  `SparkNearestTo`, **anchored on the grip spot, not the bot**.
- `HoldMalygosSpot` owns all the walking and `PullPowerSpark` only casts; both read `SparkToGrip`.
  Duty is never a tank's, and it needs the grip off cooldown and a spark within 45 yd of the spot.
- **The grip is followed by Chains of Ice** on the nearest unchained spark within 15 yd, whoever
  chained it; a DK whose grip is on cooldown still chains one walking past.

## P1 — layout

**The hold spots are taken during the pull intro**, which reads as P4, whose centre gather pulled
the tank off his spot. During it only the assigned main tank counts as the tank: his victim is just
whoever pulled.

**The spots rotate onto the bearing he landed on**, one of four: **−135.95°, +46.51°, +134.45°,
−44.60°** (`MALYGOS_LANDING_ANGLES`). The layout is one set of signed offsets from centre, positive
towards him:

- `MALYGOS_MAINTANK_OFFSET` **+46 yd**: his reach of 20 parks him ~23 yd out. The floor is
  **stepped**: 266.10 out to r 29, 267.25 from 30.5 to 47.5, 268.25 to 55.5, the real edge (measured
  off the platform's `.vmo`). Ceilings: the step at **47.5**, and **49.8**, past which the stack
  clamp starts firing.
- `MALYGOS_STACK_OFFSET` **+12 yd**: melee, healers and every ranged DPS but the hunters, in heal
  range of the tank and behind where the boss stops. This spot, and only it, is **clamped**: over 15
  yd from him it slides up the line towards him, keeping the bearing
  ([../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#movement-that-oscillates)).
- `MALYGOS_HUNTER_OFFSET` **−14 yd**, **hunters only**, because his reach inflates their 5 yd
  minimum to ~28 yd ([range and reach](../engine/raid-mechanics-lessons.md#range-and-reach)).
  Casters hold the stack: from out here a spark closing from the far side was out of range.
- The **flank spot**: the stack offset, then **24 yd** to his left. The off-tank holds it, and a
  breath at it would have caught a stack member in 4% of samples.

`P1LayoutOf` resolves the set once and **latches it for the pull**. Spots are never recomputed from
his live position: a chasing spot flipped to his far side while he walked out, and the tank
ping-ponged, sweeping the cone through the raid. A bot corrects only past 5 yd.

- **Breath carriers and stray victims go to the flank**, `MOVEMENT_FORCED` at `ACTION_EMERGENCY +
  1`. The breath is a 60°, 40 yd cone on his victim, and its 5 s aura then blows up on every ally
  within 10 yd of its carrier. 5 of 6 wipes began with the cone turned onto the stack; the old rule
  sent any victim to the tank spot, through the cone.
- **Nobody but the main tank walks on its own in P1.** For everyone else an `OwnMovement` rule
  passes only the EoE position, target and kill-spark actions and `ReachHeal`; Charge, Flee,
  RunAway, Blink and Disengage are blocked. `AttackAction` is a `MovementAction`, so the EoE attack
  actions must be named. His victim's Reach and ReachHeal are blocked too: he parks just outside
  what `ReachMeleeAction` calls melee, so reach would walk the tank in every tick.
- **The main tank waits on his spot while nobody holds Malygos** (`MainTankWaits`: Reach, Charge),
  as through every Vortex, and in the speed kill also while another tank does.
- `malygos position` returns false once a bot is on its spot, or it would outrank the rotation and
  stop the tank attacking.
- **Only the assigned tank pulls him back.** The Taunt family is zeroed for anyone not `IsMainTank`,
  **only while a tank player is his victim**: with nobody on him the taunt is the rescue.
- **Threat redirects.** Misdirection reaches the tank, Tricks of the Trade (20 yd) does not from the
  stack, and its fallback handed him to a melee: `malygos tricks on main tank` zeroes any Tricks not
  aimed at the main tank in P1 and the transitions.
- **Treants, Army of the Dead and Shadowfiend wait for the Nexus Lords**, in both P1s and the
  transitions: they stand where his breath reaches them, and one that carries it blows up on the
  raid (both wipes on `d8e1b007f`). `malygos summon` then casts them, since `BurstOnBossOnly` keeps
  the first two off anything but a boss.
- **A threat brake keeps damage dealers under the main tank**: from 90% of his threat until under
  80%. It ends when Malygos drops below 50%, where he is only pacified and still takes damage for
  about 25 s.

## P1 — the speed kill

`Playerbots.MalygosSpeedKill` (default 0) swaps in another P1 at 25 and changes P2 and P3 after its
burn; 10 players always play the normal fight. **Goal: the shortest kill** (user call, decision 441);
1 health before P2 is only a means. `SetInvincibility(true)` floors him there until P3 starts, so the
burn saves P3, never the adds. **Not one bot behaves differently with it off.**

`RunningSpeedKill` is the single gate, and every normal path yields to it: setting on, 25 players, a
living Death Knight bot that isn't the main tank, two living warlock bots. Real players never count,
since only a bot can be given a duty. The server needs its Banish fix (core `cf27b0149`, upstream PR
29158, with the SQL).

**Places**, offsets from centre with the tank at 0°, 45° off the line opposite his landing corner,
so none of the four spark lines crosses the tank. All sit on the flat floor (r ≤ 29).

| Who | Offset | |
|---|---|---|
| main tank | +23 | every Vortex sets him down on the centre, and he parks 1 to 13 yd from it, so melee slide up to 14 yd his way until 55%, 4 in the burn. With 7 they were out of reach from the first Vortex to the second in 7 of 30 pulls |
| pool spot: melee, warlocks, ranged but hunters | −20 | 8 yd outside his 12, in melee reach (22.8) |
| Death Knights on duty | −21 | |
| side places, one per side | 23.5 from him at ±120° | where sparks from the tank's side are gripped first |
| healers | −8 | |
| hunters | −28 | the pool spot from 50%, their minimum range gone once he hovers |
| off-tank, breath carriers, stray victims | 0, 25 to his side | off the pool spot by 32 |

**Duties run on 50 ms pulses, not bot ticks** (`AddTimedEvent`): a spark walks 3 yd in one bot tick,
half its margin. The engine's own Death Grip, Chains, Banish, Frost Nova and Hammer of Justice are
zeroed meanwhile.

**Holding sparks.** One warlock, one spark, Banish rank 2 (30 s, 1.5 s cast, 30 yd):

- **No grip flies past him.** Death Grip pulls in a straight line, and a spark within 12 yd of him
  hands its buff over: half such grips fed him. A grip needs 14 yd of clearance or a flight that
  only moves away from him, checked at planning and at the cast. So one from the tank's side goes
  **by its side place**, is banished there, the warlock stepping into reach before it lands, and
  brought by a second grip.
- With no grip ready a warlock steps forward and banishes the spark where it walks.
- **After a Vortex a spark held away from the pool spot is brought at once**, if the grips it needs
  are ready and the next Vortex is over 10 s off: its warlock steps to 28.5 yd and ends the Banish,
  the Death Knight already in place. Left until the Banish's last 10 s, the third spark came 8 to 45
  s late, and no grip was back for the fourth. One from the tank's side over 34 yd from its side
  place is freed with the Death Knight waiting there and gripped as it walks into reach.
- **A grip spent on a spark already on the pool spot is missing for the fourth.** It takes one under
  16 yd from him or the centre, under 14 from the second landing on.
- **A pet's stun or root stops a spark in mid grip**: Felguard Intercept, ghoul Gnaw, hunter pet
  Charge (Swoop on a flying one). Bots' pets have them off autocast until the burn, with
  `toggle pet spell` blocked, which would switch them on again every 5 s.
- **A refresh lands 200 ms after the old Banish ends**, Chains of Ice (else Frost Nova or Hammer of
  Justice) holding the gap. **Landing before the end removes the hold instead.** That is also how a
  spark is **freed on demand**: for a fetch, at the release, and before a Vortex that would outlast
  its Banish.
- **Chains of Ice holds for two seconds, its aura stays for ten**: 95% slow, 10% less each second,
  and it survives a Banish. So a rule asks for a slow of 80% or more, never for the aura: with one 2
  to 10 s old, 9 of 12 sparks renewed before a Vortex walked 4 yd or more toward him, with a new one
  5 of 131. Such a renewal therefore waits up to 6 s for Chains, a Death Knight stepping up to 8 yd
  to reach a side place.
- **A warlock's Banish on one spark frees the one he held** (`SPELL_ATTR5_LIMIT_N`). With every
  warlock holding, that is how a loose spark is kept: from 55% on, the warlock whose spark on the
  pool spot lies nearest to him banishes the loose one, and the raid kills the freed one there. It
  is only done when that pool still has 25 s left at the release the grips allow, before the next
  Vortex or right after it, and never when Death Grips are ready to bring the loose spark at once.
- **A loose spark walks all through a Vortex**, so from 10 s before one every spark that can't be
  gripped in time is banished where it is, however far out.
- Death Knights keep one frost or death rune for Chains. A spark that neither a free warlock nor a
  swap can hold is killed.

**From 55% everyone but the main tank stops**, he at 52%. The **release** waits for four sparks,
counting held ones, pools with 25 s left and ones a ready Death Grip can bring (three with two
warlocks, none from five minutes on), for 12 s or more to the next Vortex, since 50% cannot trigger
in one, and for 70% of the damage dealing bots on the pool spot, never for a real player. After a
Vortex that found the raid already stopped for 30 s it takes three from 15 s before the next, or at
once when one of the three is a pool, whose 60 s run out, and no spark is on its way. The 30 s
matter: 14 of 45 pulls reached 55% in the last 5 s before the second Vortex, long before a fourth
spark comes. Sparks are freed 1.5 s apart, because two Death Knights cannot chain them all at once.
The **burn** starts when the last is dead.

**Cooldowns.** Those of 90 s or less run until 1:00; longer ones, potions and Bloodlust wait for the
release. Feral Spirit and Fire Elemental stay unused until P2: they cannot reach him in the air.

**The threat brake is tighter for the first 20 s**, 50% of the main tank's threat until under 40%: the
tank starts 54 yd from where he lands, his first Taunt only draws level, and one breath on a damage
dealer then takes the raid still walking to the pool spot in one clump, warlocks included.

**It falls back to the normal P1 for the rest of the pull** when a death leaves the raid short for 1
s or the sparks refuse Banish; one bot says so in raid chat. P2 and P3 are then the normal ones too.

### After the burn: the adds from the pools

T0 is the moment he turns untouchable and the adds appear. The pools last until about T0+32, and
four of them are worth 5 times the damage: a ranged bot does 21,000 to 40,000 a second there, 4,700
in a bubble.

- **T0+54 is a cliff.** He checks every 3 s whether the adds are dead, but his Surge of Power at
  T0+55 cancels the check, which answers again at about T0+68. From the last check it is a fixed 26
  s to the first hit on him in P3.
- **Ranged damage dealers skip the bubbles until T0+50**: they hold the burn spot while a pool is
  up, then stand while any add is in reach, else walk to the point 20 yd from the centre under the
  nearest Scion. Without that walk 10 to 14 of 30 replayed pulls missed the cliff. The Scions circle
  at 7.8° a second, 30 yd out and 20 yd up; about three of eight are in reach from the burn spot.
- **Under 50% health a ranged bot takes a bubble** and stays on that rule until 80%, or it would
  walk back and forth. While no bubble is up it keeps its place. With unsheltered hits about 4 of 10
  get there by T0+50, most from Arcane Barrage, which starts at T0+20.
- **Healers keep the bubbles**, but only one within 36 yd of the burn spot; else they hold their
  speed kill place. They are the ones an unsheltered Arcane Barrage could kill.
- **Every second ranged in group order takes a Scion first**, the rest a Lord, each the other kind
  when its own is out of reach. A druid or shadow priest whose Treants or Shadowfiend are ready
  takes a Lord until they are out, since they go only on a Lord it is targeting.
- **`HoldMalygosSpot` reads the adds' places before the phase**: P2's own branch only walks a bot
  back from the edge.

**P3:** the flight first parks at the first drake's own bearing, not at −90°, since a drake on the
ring only turns forward and one flight took the long way round. When he starts P3 at 1% or less, all
25 drakes cast only Flame Spike, healers included: Engulf in Flames deals its damage over 14 s.
Flame Shield stays.

## P2 — bubbles, adds, disks

**The Arcane Overload bubbles are shelter.** `NPC_ARCANE_OVERLOAD` (30282) grants **56438, −50%
damage taken**; the radius shrinks over its 45 s life, so bots hug the centre within 4 yd and ignore
a bubble below 35% of its size. **The model does not shrink**: the only honest size source is the
tick count of its aura 56432. It is never in `"possible targets"`: read it from the EoE creature
cache.

- `avoid surge of power` is only the fallback for a bot with no bubble to go to. It waits while
  there is one (`OwesBubble`) or a disk to board (`OwesDisk`): outranked by `malygos seek bubble`
  alone, it still turned the bot round every other tick. The bubble is **latched by GUID** and
  spread by group slot, or bots hop between bubbles as they shrink. Melee and tanks skip it while a
  Nexus Lord is near or a free disk waits: they owe the raid a dead Lord and then a ride.
- **Targets**: ranged take a Nexus Lord or Scion inside `spellDistance` by
  **`IsWithinCombatRange`**, as the Scions hover 20–30 yd up, and one further out only while neither
  kind is in reach and they hold none: a Scion just out of reach, left for a far Lord, was taken
  back at once. A held add is kept **by GUID**: matching on entry welded bots to an add they could
  never reach, and re-picking flipped two equidistant Scions forever. Lords come first for everyone,
  except for half the ranged [after a speed kill's burn](#after-the-burn-the-adds-from-the-pools).
- **A ranged bot swaps its add for one of the same kind only from out of reach to in reach**
  (`KeepsAdd`): taking the nearest while none was in reach swapped Scions back and forth. A margin
  past the reach instead leaves the target out of reach for longer.
- **A healer keeps the add it targets until that dies or is 8 yd past its reach** (`TargetsAdd`
  blocks `dps assist`): the generic pick takes one up to 5 yd past, and swapped between two Lords.
- `AimsAtScion` zeroes `tank assist` onto a Scion: that tank ends up standing under it. A `Block` on
  `Flee` keeps bots off the edge.
- **Nobody walks behind a Nexus Lord while his disk moves** (`TargetSlides`). He rides it, so his
  own `isMoving()` stays off and `set behind` ran to where he had been.
- **Nor when the spot behind the target is past 30 yd** (`BehindIsPastEdge`): `malygos position` walks
  everyone past that line back in, and the two took turns.
- **Mages steal the Nexus Lords' Haste** (57060) with `malygos spellsteal`, off the nearest Lord in
  range, never touching the bot's target: the generic trigger only looks at the current one.

**Hover disks — melee only.** Landed + selectable + free seat means the rider is dead. Melee DPS
board it (`HandleSpellClick` is required) and ride to the Scions. **Passengers are immune to both
Arcane Overload and Surge of Power**, which is why tanks, ranged and healers use bubbles instead.
Boarding needs a Scion alive and a walk that stays 12 yd off the beam (`WalksThroughBeam`), or the
disk and the dodge take turns. A rider dismounts only once the disk is back at the platform:
stepping off at Scion altitude is a 20–30 yd drop. Ending the ride is manual, as the core keeps the
disks until both add kinds are gone.

- **A bot that owes a ride (`OwesDisk`) has its Reach and `set behind` blocked**: they walked it
  back to the Lord between two steps to the disk.
- **Nothing but the EoE actions moves a disk rider** (`Exclusive`, plus `leave vehicle`): a rider's
  chase actions steer the *disk*, which dove ~25 yd each time. The two EoE actions must be named or
  riders board and sit there. **Open gap**: the dive's Z mechanism is unexplained.
- **Pets go on Nexus Lords, always**, redirected at the top of the P2 branch, before every early
  return: a pet would chase its owner's airborne target forever. With the last Lord dead they are
  stopped once (`petOnLord`) and then follow their owner's attacks: a stop every tick also reset
  their AI. A pet keeps its Lord, unless that is in the air and the nearest is not.

## P3 — the flight

**One stack point, owned by `FlyDrake` alone.** Malygos is immobile for the whole phase, so the park
spot is a fixed offset from him, 45 yd. Its height is the constant `MALYGOS_P3_BOSS_Z`, **not** his
live Z: he opens the phase 75 yd higher and sinks, and a stack anchored on him flew the flight up
and down. `DRAKE_STACK_TOLERANCE` (10 yd) is loose on purpose. Everything a drake casts targets the
boss or itself, so healers are pinned too.

With no boss to anchor on, the flight fans out behind the raid leader's drake. `MoveFollow` on the
leader and the rotation's `MoveForwards` each left drakes unable to fire
([vehicles](../engine/raid-mechanics-lessons.md#vehicles-and-flight)). P3 uses its own `malygos
drake flight` trigger: the Oculus `group flying` needs the leader mounted.

**Static Field: the stack slides round it.** It lands on a random raider every 12 s and pulses for
20 s, so it cannot be pre-dodged. **A separate `avoid static field` action steering the same vehicle
was the bounce** and is gone: `FindDrakeStack` folds the hazard into the park spot, sliding **around
the boss** on the 45 yd ring. Hopping straight off towards the most clearance often went boss-ward,
into Arcane Pulse.

- The heading is latched per instance and swept **forward only**: backwards finds ground still under
  the field just dodged, and re-sweeping from a fixed base reversed the formation around every third
  field ([oscillation](../engine/raid-mechanics-lessons.md#movement-that-oscillates)). The clearance
  is 32 yd **plus** the stack tolerance.
- **The flight walks round to a new point** in 60° hops along the ring (`NextLeg`): a chord past a
  quarter of it cuts through Arcane Pulse. A drake off the ring takes the **shortest** way instead,
  as at the phase's start.

## P3 — drakes and Surge of Power

**The healer split is a raid-size call**: 5 at 25, 2 at 10, a cap *and* a floor, filled from the
`IsHeal` bots and topped up from the DPS. With only a floor, a heal-heavy raid put seven drakes on
Revivify and ran out of phase.

**The drake spellbook.** 100 energy at a flat 10/s, and **no button has a cooldown** (an invented 30
s stamp on Flame Shield only threw shields away):

| spell | energy | GCD | effect |
|---|---|---|---|
| Flame Spike 56091 | 10 | 1 s | 943–1057 damage, +1 combo |
| Engulf in Flames 56092 | 50 | 1 s | 1500 per 3 s, stacks to 999 per caster, finisher |
| Revivify 57090 | 10 | 1 s | ally HoT 500/s for 10 s, 5 stacks per caster, +1 combo |
| Life Burst 57143 | 50 | 1 s | flat 5000 in 60 yd, self +50% healing done, finisher |
| Flame Shield 57108 | 25 | none | −80% damage taken, finisher |

Combo points scale only **duration**: Flame Shield 1 s → 6 s, Engulf 2 s → 22 s, the Life Burst buff
0 s → 25 s. Each finisher spends the **whole** bank ([combo
points](../engine/raid-mechanics-lessons.md#combo-points-finishers-and-stacking-auras)).

**Healers.** **They cast only on themselves**: combo points are held for one target, so chasing
whoever was lowest reset the bank every switch. `CastVehicleSpell` reports success on a rejected
self-cast, so `Affords` checks the power itself.

- **They bank five points and then hold them**, for the **+50% healing done** Life Burst leaves on
  the caster, not for its heal. Bursting the instant the bank hit five made the whole corps burst in
  one second into a full-health flight. At the cap, in order: a drake at 30% or less, burst; another
  burst within 1.5 s, hold; own buff under 5 s, burst; a drake at 90% or less, burst if this
  healer's rank is needed; else hold, casting Revivify only at 75 energy or more, since it costs
  exactly one global's regen.
- **Staggering needs no shared state**: who burst is read off the buff on the other drakes, true for
  a real player's cast too.

**DPS drakes bank three points, a margin choice.** Two land ~8% more damage but leave 3 s of slack;
three leaves 6, enough to survive a Static Field dodge. Opening at five buys nothing: the next
Engulf resets the duration.

**Surge of Power cannot be dodged, so Flame Shield is timed.** The damage comes 3 s after the pick:
12,000 every half second for 3 s, **72,000 against a 100,000 HP drake**, so cover t+3 s to t+6 s and
nothing before. The trigger reads the boss AI's guid slots (`EOE_DATA_FIRST_SURGE_TARGET_GUID`,
three slots), which stay set until the next pick.

- **The cast waits for the beam**: the shield lasts `1 s + 1 s per combo point`, so it goes at once
  at five points, a second before the beam at three, at the beam at two or fewer.
- **The middle state is load-bearing**: shielded with the beam still landing, both rotations **cast
  builders and never finish**, or the point for the re-shield at t+5 goes into Engulf and the
  re-shield silently drops.
- **The rotation reserves the energy**: a fixated drake finishes only while it can pay for the
  finisher and the shield (`Affords` with `keepsShield`), then rebuilds to one point and stops. Only
  while the pick is younger than the beam's end: the slots stay set for a whole cycle.
- **The reserve is one point, not two**: at two, fixated drakes reached the beam with the points and
  not the 25 energy. **Open gap**: measured before the fixate-clock fix; worth re-measuring.
- A fixated DPS drake dumps the bank at 2 rather than 3, never at one: a 6 s Engulf is shorter than
  the cycle that rebuilds it.
- **A gap rule cannot see a re-pick, so the fixate latch restamps on the 7 s cycle**: back-to-back
  picks leave no gap, and the second shield went up ~4 s early on 12-15% of picks, the full 72,000
  each.
- **The shield is safe mid-dodge** only because it is instant: any drake spell with a cast time
  would halt the vehicle.

## Cost

Per-raid cost in general is in
[../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid).

- **One creature cache for the instance**: one search for all seven kinds at most every 300 ms,
  anchored on the centre, not the refreshing bot. Guids are cached, not pointers. The Lords and
  Scions to attack come from it too: `possible targets no los` is a search for each bot and read.
- **`ViewOf` is what one bot sees in one tick**: boss, phase, aggro, P1 place, sparks, adds. The
  bot's own update drops it first. **Nothing under `RunningSpeedKill` may read it**, as building the
  view calls `RunningSpeedKill`: use `FindCreatures`, `GetMalygos` and `PlacesOf` there.
- `GetMalygosPhase` memoises per instance for 500 ms, after the per-bot Skytalon check, but looks
  again, with a new creature search, once he turns unattackable in P1: a P1 kept past T0 sent the
  speed kill's ranged 14 to 30 yd out of the pools. `GetMalygos` asks the instance script first.
  **Nothing uses `"find target" malygos`**: it costs a name conversion per threat entry and answers
  only for units the bot already threatens ([things the bot cannot
  see](../engine/pitfalls.md#things-the-bot-cannot-see)).
- The main tank and the flight's drakes are looked up once per instance and tick. The P3 healer
  roster is cached for 2 s, the rank never, as it reads live energy.
- **A pet's stun spells are listed again when its spell count changes**, not only for a new pet: the
  core loads a pet's spells some time after the pet joins its owner. Autocast is still set every
  tick. One bot runs the fight's end, so it frees the stuns of every pet in the raid.
- A veto tests what the action is before it looks up the view: it runs for every action a bot
  considers.
- All caches and latches live in `RaidInstanceState`; latches also expire after 5 min, so a re-pull
  doesn't inherit the last pull's heading. Surge fixates are keyed on the bot, not its drake.
- Triggers that start a walk the `MotionMaster` carries on with are paced at 200-300 ms; `malygos`,
  `malygos on disk` and `malygos drake flight` stay per-tick, as they gate positioning and steering.

## Test runs

Scenario `eoe-malygos` ([raid test runs](../systems/raid-test-runs.md)): with no navmesh the raid
drops at the entrance's landing point (728.06, 1329.03, 275), and the main tank uses the Focusing
Iris every pull. Two tanks and five healers at 25, two and three at 10.

**Done** by [the done rule](../systems/raid-test-runs.md#the-done-rule). **Normal P1**: 25N on
`3d49bc45e` 60 kills of 60, 57 clean, medians 6:04 to 6:21; 10N on `d0bdaba21` 26 of 30 at 8:04.

**Speed kill**, 25N on `eda8d51cc`: 30 clean kills of 30, median 4:38, average 5:05, best 4:10
(`dda78e56e`, adds not yet fought from the pools: 5:07). Four pools at 25 of 30 burns, 1 health in 17.
The 19 burns before the third Vortex kill at a median 4:19, the 11 after it at 5:44, the 5 with two or
three pools at 5:29 to 8:04. In 8 of those 11 the third spark was fetched 8 s or more after the second
landing. An early burn releases 145 to 166 s after he lands, T0 comes 30 s later, the last add dies 40
s after T0 and he 25 s after that. Bringing the third spark at once, the pet rule and the 14 yd slide
have no pull yet. The setting is server-wide, so its pulls and normal ones cannot share a window.
Judged by kill time.

**Open:**

- The off-tank's own threat from the flank is not braked.
- Every carrier of one breath walks to the one flank spot, so a breath across several bots stacks
  their explosions on the off-tank.
- Released as a Vortex sets him down, four pools gave 1 health in 2 of 6 burns, later in 11 of 13.
- At 10 only design A has a Death Knight, its off-tank, and none has a warlock.

## What a trace answers

`tools/botobs/bosses/malygos.py --help` lists the views; `--guide` checks each P1 tactic, and with
`cfg.hardmode["malygos-speed-kill"]` on in the header the speed kill's too. Phase one runs from his
first lost health point to 50%; samples above Z 270 are the Vortex.

Keys: `malygos.brake`, the bots the threat brake holds; `malygos.spot`, each bot's P1 job (`tank`,
`breath`, `aggro`, `flank`, `grip`, `hunter`, `pool`, `stack`, and `forward`, a speed kill duty off
its place). The speed kill's, all `malygos.sk.*`:

| Key | Says |
|---|---|
| `step` | landing, collect, vortex, hold, release, burn, hover, with his health |
| `grip`, `miss` | a Death Grip, on its caster, `to` spot or side; one that did not bring the spark |
| `hold` | a Banish, on its warlock: `ms` it lasts, `at` spot or walk, `late` ms since the last one ended |
| `free` | a Banish over: `why` end, vortex, fetch, swap, release, or early, which nobody meant |
| `kill`, `leak`, `lost` | the spark's end: a pool, his buff (`half=1` once past 50%), gone unseen |
| `release`, `burn`, `half`, `adds` | his health and the pools up at each; `adds` is when he turns untouchable. `release` also has `kept`, sparks left banished, and `after`, ms since he landed |
| `pets` | a bot's pets with a stun or root: `held` off autocast, `free` again |
| `spent`, `cd` | a long cooldown not ready at the release; one used in the burn |
| `out` | after the burn, where a ranged bot or healer fights the adds: `pools`, `stand`, `follow` a Scion, `low` on health so on the bubble rule, `healer` with no bubble in reach |
| `back`, `told` | the fall back and its reason; the raid chat line |
