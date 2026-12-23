# Flame Leviathan

The whole fight is from vehicles; the engine-level vehicle rules are in
[raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#vehicles-and-flight).

**Spellbooks** are `creature_template_spell`, not guesswork, and **every spell but Throw Passenger
is instant** (`CastingTimeIndex 1`). `CanCastVehicleSpell` only refuses cast-time spells while the
base is moving, so driving and casting compose freely — there is no kite-or-DPS choice.

| Vehicle | Entry | Spells (energy cost) |
|---|---|---|
| Salvaged Siege Engine | 33060 | Ram 62345 (40) · Electroshock 62522 (20, 10s) · Steam Rush 62346 (40, 15s) |
| Salvaged Siege Turret | 33067 | Fire Cannon 62358 (20) · Anti-Air Rocket 62359 (10) · Shield Generator 64677 (0, 60s) |
| Salvaged Chopper | 33062 | Sonic Horn 62974 (20) · Tar 62286 (0, 15s) · Speed Boost 62299 (50) · First Aid Kit 64660 (0, 60s) |
| Salvaged Demolisher | 33109 | Hurl Boulder 62306 (0) · Hurl Pyrite Barrel 62490 (5) · Ram 62308 (0) · Throw Passenger 62324 (0, 1 s cast) |
| Demolisher Mechanic Seat | 33167 | Mortar 62634 (0) · Anti-Air Rocket 64979 (0) · Grab Crate 62479 (0) · Increased Speed 62471 (25) · Load into Catapult 64414 (0, 30s) |

**Hull survival is the fight.** A crewed bot is invisible to boss AoE and a dismounted one absorbs
all of it ([pitfalls](../../engine/pitfalls.md#role-and-index-traps)), so every bot on foot is a
damage sink. A hull is worth roughly 1.8 M on a siege engine, 1.0 M on a demolisher and 766-826 k on
a chopper.

## Gunners can steer, which is why nothing gates on `IsInVehicle(true)`

Seat 0 of **both** the turret (33067) and the mechanic seat (33167) carries `CAN_CONTROL`, so
`MovementAction::MoveTo` passes its `seat->CanControl()` check for a *gunner* and calls
`DoMovePoint` on the turret creature bolted into seat 7. Movement is gated on
`vehicleBase->GetEntry()` instead. No seat a bot can occupy has `CAN_ATTACK` — that flag is on the
accessory seats, which hold NPCs — so `CastSpellAction::isUseful` already blocks class spells and no
targeting-suppression multiplier is needed. Siege engine seats 1 and 2 have **no flags at all**; the
chopper rear seat and demolisher seat 3 are `CAN_ENTER_OR_EXIT` only. A gunner's `GetVehicleBase` is
that turret, at the hull's position but not its size, so size tests go through
`FlameLeviathanRiddenVehicle`.

`instance_ulduar.cpp` spawns **2 of each vehicle in 10-man, 5 in 25-man** at `x = 119.8`, west of
the arena: exactly 10 / 25 usable slots, **zero slack**. Boarding uses `HandleSpellClick`, not
`Unit::EnterVehicle`, so the Ulduar vehicle scripts run, then cancels the mount a bot boarded on.
Clicking a driven hull is how a gunner boards: the siege engine's `BeforeSpellClick` and the
demolisher's `spell_demolisher_ride_vehicle` send the clicker to the free turret or mechanic seat,
and never to a siege engine's flagless seats or the catapult seat.

**The seat plan** is dealt by the tick (`DealFlameLeviathanSeats`) once a second, and at once when a
bot on foot is missing from it, the same for every bot: seated members use up their kind, bots on foot
are dealt the rest by guid, humans on foot are left out. Roles are read by spec, since `IsTank`
flickers. First by role, then whoever is left, driver kinds first:

| Kind (N each: 10-man 2, 25-man 5) | By role | Why |
|---|---|---|
| Demolisher gunner | ranged DPS, hunters last | riders come from here (below); hunters never ride |
| Siege driver | tanks, then melee DPS | any role can; it keeps the ranged free for the catapult |
| Demolisher driver | healers | vehicle spells only, and no seat a healer can take casts class spells |
| Chopper driver | healers left | First Aid Kit is a vehicle spell, so the role decides nothing |
| Siege gunner | melee DPS left | |

A gunner kind waits for its hull's driver. A bot whose planned kind is all taken (a human took one)
boards the nearest open seat of any kind, driver kinds first.

**Boarding needs no leader.** Every bot on foot boards the nearest seat its rules allow within
200 yd and in line of sight (`FlameLeviathanVehicleToBoard`), whether or not a real player masters
it; a real player boards whatever he likes, and the seat counts include him. An empty hull must
carry the spell click: the base-camp set has it withheld until Brann's intro, and
`HandleSpellClick`, called directly, does not check it. The trigger runs for every bot on foot in
Ulduar until he dies, so `nearest vehicles far` is cached for a second. Engaged, a bot on foot boards a
gunnerless demolisher within `ULDUAR_FL_REGUN_RADIUS` (15 yd), else its pickup chopper, else any open
seat; it boards nothing while hooked to his seat or in a jump or knockback.

## The demolisher runs on pyrite, not energy

Blue Pyrite is the raid's boss damage: in a clean kill his loss rate ran 32%/min on 33 fleet stacks
and 12%/min on 3.

`Creature::Regenerate` returns early without `UNIT_FLAG2_REGENERATE_POWER`. The siege engine, turret
and chopper have it (+20 per 2s); **the demolisher and its mechanic seat have `unit_flags2 = 0` and
never regenerate**, and hold 50 where the others hold 100 (`ManaModifier` 0.5): read
`GetMaxPower(POWER_ENERGY)`, never a constant.

So a full demolisher is **10 barrels**, then free Hurl Boulder forever unless crates arrive. Crates:
80 `Mechanolift 304-A` (33214) spawns each carry a `33218 Pyrite Safety Container` in seat 1; shoot
one down and the container falls, `MovementInform` summons `33189 Liquid Pyrite`, and the demolisher
gunner's Grab Crate runs `62496 → 62473 Reload Ammo` = `SPELL_EFFECT_ENERGIZE` **+25 to the
demolisher**. Anti-Air Rocket reaches 1000 yd, so the gunners choose where crates land.

**Only demolisher gunners shoot lifts.** Their rocket is free, a siege gunner's costs 10 of the
energy his Fire Cannon needs; he takes adds first, then the boss.

**Aim ahead of a lift and wait for the rocket** (`LeadLift`). It
[lobs](../../engine/raid-mechanics-lessons.md#vehicles-and-flight) for 1.3 s at 40 yd, 3.2 s at 80,
6.8 s at 110, onto a point (16 yd splash, one hit kills), while the lift flies on at 7 yd/s. Shot
where it was, a replay hit 74-98% at 40-60 yd, 0-47% at 60-80 and none beyond, and half the first
shots go out past 60. So the gunner leads by the flight time and leaves that lift alone until the
rocket has landed, shooting another meanwhile.

**Shoot a lift over the arena, at its closest pass to the centre** (`FlameLeviathanMechanolift`),
judged where the rocket lands. The container falls straight down and demolishers ride a median 30-35
yd from the centre: a crate within 20 yd of it has a live demolisher inside the 49 yd grab reach
86-96% of the time, one 80-100 yd out 14-37%. Lifts fly facing their course (within 1° p90), so the
centre falling behind one marks the pass; inside `ULDUAR_FL_LIFT_DROP_RADIUS` (20) it fires at once.
Holding costs no crates: lifts respawn in 30 s and all 47 spawns on loops crossing the box are still
shot once a pass. Only one loop (path `13682000`, 10 spawns) crosses the middle; the other 37 bottom
out 81-88 yd from the centre, so most drops gain little. `fl.lift` records each rocket.

**A crate is taken by the first grab only.** The core credits every 62482 hit —
`spell_vehicle_grab_pyrite` despawns the crate only 1300 ms later, and every traced repeat drew its
own 62496 — which no real raid gets, so repeats are a cheat: one pull ran 146 grabs on 71 crates, 75
of them repeats. The first hit seats the crate on the grabber's mechanic seat (67390), so a crate on
a vehicle, or in `fl.crate`, is taken; a gunner adds a crate there once its Grab Crate started a
global cooldown, the only receipt `CastVehicleSpell` leaves. A human's grab is invisible while its
missile (speed 40) flies. Each grab lands 62496 on the nearest 33167 (`conditions` 13/1/62496), the
gunner's own seat, which force-casts 62473: +25 to itself (`TARGET_UNIT_CASTER`) and +25 to its
vehicle (`TARGET_UNIT_VEHICLE`). The seat pays for Increased Speed, and each barrel drains it by 5
too (62490 triggers 62474).

**Crates go where they fit.** A gunner grabs only while the whole +25 fits the bar, the crate still
flying to it counted (`FlameLeviathanHasCrateRoom`), and leaves a crate to any gunner, human or bot,
with room who reaches it too and ranks ahead (`FlameLeviathanCratesOwedTo`): the next riders in
turn, a chased or driverless demolisher's skipped, then the emptiest demolisher. After
`ULDUAR_FL_CRATE_YIELD_MS` (2 s) of that it takes one anyway. Grabbing up to a ceiling of 75, above
the whole bar, spilled 40% of the crate energy while demolishers sat `dry` 36% of a pull.

A demolisher under `ULDUAR_FL_CRATE_DETOUR_ENERGY` (15), or the next rider's while a seat on him
waits, detours to a crate within `ULDUAR_FL_CRATE_DETOUR_RADIUS` (60), only to 41 yd of it (the
gunner grabs from 49), and only while that stop stays within his reach +
`FlameLeviathanDemolisherStandDist` + the deadband of his centre: unleashed, starved demolishers sat
past the barrel's 70 yd for 22–47% of a pull.

**Hurl Pyrite Barrel** needs no ammo (no `CasterAuraSpell`), only 5 energy, and shares Hurl Boulder's
10–70 yd range (RangeIndex 164). It lands `62489` (54000 in 20 yd), which applies `68605 Blue
Pyrite`: 10 s, 10 stacks, one per landing. Every landing also resets the duration, at 10 stacks too
(`Aura::ModStackAmount`), and a periodic damage refresh keeps its tick timer
(`AuraEffect::CalculatePeriodic`), so a refresh landing just before expiry loses no tick. Each
demolisher carries its **own** aura instance, read through the caster-scoped overload.

**Burst to 10 above a reserve, then refresh just before expiry.** On a ~9 s refresh cycle, a refresh
at 10 stacks buys ~90 stack-seconds, while burst barrel *k* only brings stack *k* forward by the
cycles it skips: #2 81, #6 45, #7 36, #10 9. Short of energy, the refresh comes first, so
`DemolisherAction` bursts, barrels in flight counted, down to `FlameLeviathanPyriteReserve`:
`ULDUAR_FL_PYRITE_GUNNER_RESERVE` (two refreshes), `ULDUAR_FL_PYRITE_REFRESH_RESERVE` (four) while
its gunner is away and nobody grabs crates for it, nothing in a stun or without a stack. It then
throws one refresh once the duration is down to the last timed flight +
`ULDUAR_FL_PYRITE_REFRESH_SLACK_MS` (2 s: ~1.1 s between decisions plus a boulder's 1 s GCD; late
loses the whole stack, early only a second of it), each adding a stack on the way to 10. A landing
is timed off our own aura: a stack gained, or the duration jumping back up by over 250 ms. Barrels
lob for 1-3 s, so the first refresh leads by `ULDUAR_FL_PYRITE_FLIGHT_MS` (3 s) until a landing is
timed (clamped to 0.5-5 s), and a barrel not seen landing within
`ULDUAR_FL_PYRITE_FLIGHT_TIMEOUT_MS` (5 s) counts as lost, so `DemolisherAction` reads landings
(`FlameLeviathanTrackBarrels`) before any early return, the frozen-hull thaw and the passenger throw
included. Barrels go on him only. Refreshing at a fixed time left, blind to barrels in flight, threw
2–3 per cycle at 10 stacks (~15–20 a minute against ~7).

**A driver that kites or dodges throws that refresh in passing**
(`FlameLeviathanDriveAction::ThrowInPassing`), since the drive takes the tick
from `DemolisherAction`. Only the refresh, and only with him in range and in the
hull's front 120°: the drive never turns, slows or leaves its leg for it. The
cast is instant, so the hull drives on (1,196 throws: same speed after as
before). Chased, it skips a throw that would leave the gunner short of a speed
boost he can pay for now (`FlameLeviathanBarrelCostsBoost`). Both actions share
one count of the barrels in flight, in the driver's slot (`Mine(bot).barrels`),
or each would throw its own refresh.

**Read stacks off `fl.pyrite`, never tick damage.** Ticks arrive partially reduced (a parallel series
at 0.8×), so `amount / 12120` rounds a full stack into a lower bucket and invents one-stack drops the
aura cannot produce: it refreshes whole or falls off whole. Use `amount + resisted`, or `fl.pyrite`
(`GetStackAmount`). Tick *count* needs no correction and is the number that matters: uptime, one tick
per second, measured at 20–75% per demolisher over five wipes. `fl.barrel` names each decision
(`burst`, `refresh`, `hold`, `dry`, `fail`, `not boss`), and `--pyrite` blames every stack lost on the
worst one in the 10 s before it.

`spell_vehicle_grab_pyrite`'s **chopper** branch loads a crate into the chopper's rear seat to ferry
to other vehicles. That is the retail supply line and no bot code uses it — see the gap list.

## Tar cannot slow him, and Blaze cannot hurt us

`Pool of Tar` 33090 is **faction 1965, the same faction as the boss** (our vehicles are 2105).
`SummonProperties 64` is `Category 0 / Faction 0 / Flags 0` and the pool is not a vehicle, so
`TempSummon::InitStats` never swaps in the summoner's faction. Both effects target
`TARGET_UNIT_SRC_AREA_ALLY`, so they only ever hit *his* side:

| Spell | Effect | Hits |
|---|---|---|
| `62287` Tar snare, 50 yd | `MOD_DECREASE_SPEED -75%`, `Mechanic 11` | His faction — but **blocked on the boss**: `creature_immunities` row `-362` masks SNARE. Adds are not immune. |
| `62290` Burning Tar, 15 yd | 5400 fire per second, 45s | Him and his adds. **Never our vehicles.** |

`62286 Tar` drops the pool at `TARGET_DEST_CASTER_BACK`, 9 yd **behind** the chopper, so it only
lands in his path while he is behind us. Ignition needs a fire-school spell to hit the pool, which is
`NOT_SELECTABLE` and cannot be aimed at — so it happens incidentally, from **Mortar** (school 4) and
**Blue Pyrite** (school 68 = Arcane|Fire, 20 yd enemy-area). **Fire Cannon is school 1, physical,
despite the name**, and never ignites anything.

## Boss mechanics

- **Flame Vents 62396 is a 10s channel** — `AttributesEx = 200` carries `0x40`
  (`SPELL_ATTR1_IS_SELF_CHANNELED`) — ticking 63847 for 15000 in a 500 yd radius, so it is not
  dodgeable. `EVENT_VENT` repeats every 20s; the channel is the whole reaction window, so the vents
  trigger runs unthrottled. `boss_flame_leviathan::SpellHit` maps Electroshock to
  `InterruptNonMeleeSpells`, which always cancels a channel, so **the interrupt is real**. He is
  `MECHANIC_INTERRUPT`-immune, but only Electroshock's effect 1 carries that mechanic; effect 2
  (8489 damage) lands, the spell hits, and the script hook fires.
- **Ram, Electroshock and Sonic Horn are `TARGET_UNIT_CONE_ENEMY_104`**, and a cone is two limits.
  `Spell::CheckRange` returns OK immediately for `RangeEntry->ID == 1`, which is what Electroshock
  and Sonic Horn carry, so for those two the **effect radius** is the reach: 25 and 35 yd. **Ram is
  not one of them** — its `RangeIndex` is 11, a real 0–15 entry, so `CheckRange` enforces **15 yd**
  and the 18 yd effect radius never applies. `world.spell_cone` is the **width**: Ram 100°,
  Electroshock 60°, Sonic Horn 50°, and the demolisher's Ram 62308 also 100° — check the **live**
  table, because `data/sql/base/db_world/spell_cone.sql` has no row for any of them and reads as
  "engine default" (`Spell::SelectImplicitConeTargets` falls back to 60°). `isInFront` passes no
  target radius, so his 23.1 yd reach widens the arc by nothing, and all three are narrower than
  `CastVehicleSpell`'s turn arc ([facing](../../engine/pitfalls.md#arc-and-geometry-defaults)). Gate
  on both limits and turn the vehicle yourself: ungated, five wipes fired 71 Electroshocks, landed **one**, and
  interrupted **0 of 40** channels.
- **Measure the cone the way the core does** (`FlameLeviathanInConeRange`): it adds only the target's
  `GetObjectSize`, while `IsWithinCombatRange` adds both reaches
  ([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)) and with his 23.1 answers 25 yd
  out to 55.8.
- **One Electroshock per channel.** `FlameLeviathanIsVentInterrupter` elects the usable, non-Pursued
  engine in cone range with the most energy, and its first shot claims the channel
  (`FlameLeviathanClaimVentChannel`, `fl.interrupter`) until he stops; a claimant that freezes hands
  it back. Ranking alone re-elected every tick, since each 20-energy cast promoted the next, and
  four engines emptied 80 energy into one channel 30 ms apart. The Ram gate earmarks Electroshock's
  20 for the current interrupter and Steam Rush's 40 for a Pursued engine or the vent reserve. A
  miss (the channel still running after the cast, `fl.vent miss`) retries after
  `ULDUAR_FL_ELECTROSHOCK_RETRY_MS` (3 s): charging the 10 s cooldown left every engine 10 s out of
  step with the 20 s cycle. A Ram or Steam Rush GCD (category 133) is a wait, so the interrupter
  holds its aim through it, or the drive turns the hull away. The interrupt outranks the urgent
  drive, so it never stops a hull that has a blast or hazard to leave, by the drive's own test.
- **Pursued 62374** picks a random crewed siege engine or demolisher, never a chopper
  (`FlameLeviathanPursuedTargetSelector`), every 31s and lasts 35s. The aura lands on the ridden
  vehicle or on the parent under it, so `FlameLeviathanIsPursued` checks both links and the state keys
  on the vehicle, which folds a crew into one entry. `EVENT_PURSUE` waits out his
  casts, so it never lands mid-channel, and re-fires at once when he kills his victim. He drives at
  it and casts `Battering Ram 62376` on `GetVictim()` inside `IsWithinCombatRange(victim, 15)`. Its
  target is `TARGET_DEST_TARGET_ENEMY` at radius index 20, so the blast is a **25 yd sphere centred
  on the pursued vehicle** and his facing is irrelevant
  ([pitfalls](../../engine/pitfalls.md#arc-and-geometry-defaults)). Distance to the vehicle carrying
  the aura, not `GetVictim()`, is the whole rule and needs no switch prediction: it re-aims itself
  the moment the aura moves, and predicting the 31s cadence was where the false alarms came from.
  With nobody holding the aura (the Pursued hull died, up to 31 s) he rams his threat victim — 16 of
  one pull's 46 blasts, mostly on hulls holding station — so `fl.ramtarget` names that victim's hull
  (found up the seats, since a turret or rider can hold the threat): it kites like a Pursued one and
  the rest back off it. Effect 3 is `MOD_DAMAGE_PERCENT_TAKEN` **+50% per blast, 20 stacks**, on the
  target and everything in the 20 yd splash (radius index 9), so a chain is exponential and only the
  first blast is cheap: 8 in 22 s ran 27k up to 149k and took the hull.
- **A Pursued siege engine outruns him if it starts at once.** Steam Rush (every 15 s, ~35 yd) makes
  ~9.3 yd/s against his 5.1–7.5. The kite goes `MOVEMENT_FORCED`, or the station walk already in
  flight holds the lock and the hull drives at him for 3–7 s
  ([movement lock](../../engine/pitfalls.md#movement-that-silently-no-ops)), and `ResetKite` drops the
  last-move priority when Pursued ends so the next dodge does not wait out a kite leg. A Pursued
  engine is out of the vent-interrupter election: in 4 of 12 spans it turned to face him mid-escape.
  A Pursued demolisher runs 14 yd/s on Increased Speed, cast by its gunner and noted `fl.speed`
  because no instant leaves a `cast` row; the crew of his threat victim gets it too. The aura, not the
  cast's answer, says it landed (a refusal reads as success), so the speed buffs retry on
  `ULDUAR_FL_DEMOLISHER_RAM_COOLDOWN_MS` (4 s).
- **His gate is live on `SPECIAL`** (`FlameLeviathanGate`), which his engage sets and a wipe keeps,
  and the whole definition also runs between pulls anywhere in Ulduar (`InUlduar`): the raid boards
  and fights from vehicles before he engages.
- **Nothing else opens a RaidObs trace.** He never sets `IN_PROGRESS` (only `SPECIAL` /
  `NOT_STARTED` / `DONE`) and the unit he engages is a vehicle, not a roster player, so neither obs
  opener fires. The encounter's tick (`FlameLeviathanTick`, once per instance every 200 ms, often
  enough never to miss a Pursued switch) calls `MarkPull` to cover it, latched per
  instance and released when he leaves combat so a re-pull opens a fresh one.
- **Resolve him through the instance script** (`FlameLeviathanBoss`): posts sit 98–188 yd from him,
  past the sight-capped entry scan, and `TickFlameLeviathan` resets the shared state on "no boss"
  ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). That finds him anywhere in
  Ulduar, so the weapon target takes him only once he is in combat: otherwise every seat on the
  approach aims at him, non-attackable 1000 yd off, and shoots no trash.
- **He accelerates all fight.** `Gathering Speed 62375` is `MOD_SPEED_ALWAYS +5%`, **stacks to 20**,
  600s, re-applied every 15s and cleared only on reset. Against `speed_run`: he goes 5.0 → **10.0**
  yd/s, a siege engine or demolisher is a flat 7.0, a chopper 14.0. He out-runs a siege engine after
  roughly two minutes, which is why the kite path has to be efficient and why Steam Rush, Increased
  Speed and Speed Boost carry the late fight.
- **`"attackers"` usually does not contain him, and may miss the trash.** `AttackersValue` walks the
  *bot player's* `GetThreatenedByMeList()`, and `ThreatManager::AddThreat` sends a rider's threat to
  its vehicle. He is resolved through the instance instead, and short of him the weapons fall back
  from `"attackers"` to the nearest hostile already in combat in `"possible targets"`, so a 70 yd
  gun never opens on a pack nobody pulled, and never on his mounted turrets (33139). Adds are picked
  by `FlameLeviathanBestAdd` for the same reason (below).
- **Missile Barrage 62400** (`SPELL_FL_MISSILE_BARRAGE`, every 4 s) is the hull-loss floor: nothing
  positional answers it, and it ran 18–46% of hull damage in every traced pull.
- **Steam Rush 62346** is `CHARGE_DEST` at `TARGET_DEST_CASTER_FRONT`: a forward dash along our own
  facing, so it only escapes when he is already behind us. It starts 2 s of GCD category 133, which
  Electroshock and Ram share.
- **Shield Generator 64677** is `SCHOOL_ABSORB` **15** for 5s on a 60s cooldown. Wired because it is
  free, not because it matters.

## The catapult cycle: his turrets and Systems Shutdown

The core chain, read from `boss_flame_leviathan.cpp`, the DBC and `conditions`:

- **Load into Catapult 64414** is on the mechanic seat's bar, but
  `SPELL_ATTR6_ORIGINATE_FROM_CONTROLLER` makes the gunner the caster, so the gunner, not the seat,
  moves to demolisher seat 3 (8 yd `NEARBY_ENTRY` 33109, 30 s cooldown on the player).
  `spell_load_into_catapult_aura` puts **Passenger Loaded 62340** on the demolisher, and 62340 blocks
  Hurl Boulder and Hurl Pyrite Barrel (`ExcludeCasterAuraSpell`), so a gunner loads only when the
  throw can follow.
- **Throw Passenger 62324** needs 62340, casts in 1 s and breaks on movement; its range is unlimited.
  At cast end `spell_vehicle_throw_passenger` jumps the passenger to the destination and, if a free
  33114 seat (no rider, device not channelling) is within 20 yd 2d of it, gives Hookshot Aura 62336:
  5 s of damage immunity, Hookshot 62323 every 500 ms onto the nearest free seat within 150 yd.
  The trajectory search cuts the destination at his near edge (his `type_flags` collide with
  missiles), and the seats sit within a few yards of his centre, so aim at his centre led by one
  cast time of his run speed (`FlameLeviathanThrowAim`). Bots throw from 70 yd at most, Hurl
  Boulder's range, by choice.
- **His seat 33114**, seat 0: `CAN_ATTACK` (class spells) and `CAN_ENTER_OR_EXIT`; boarding makes the
  rider immune to Flame Vents, Missile Barrage, Battering Ram, the Fury stun and the Inferno, and
  activates the seat's **Leviathan Defense Turret 33142** and its partner's (25-man seat ^ 2; 10-man
  keeps seats 2 and 3 only, seat ^ 1), which shoot the rider (Searing Flame 62402, ~500). A turret has
  70.8k health and takes damage only from players on his seats, and only once activated: until then
  it is `NOT_SELECTABLE`. Seats 0-3 are rear-left, rear-right, front-left, front-right (VehicleSeat
  3043, 3065, 3071, 3072), so a 25-man pair is one **side**, and all four take a rider on each side.
- **A rider can turn**: 33114's seat 0 (VehicleSeat 3044) has `ALLOW_TURNING`, so a rider faces
  and kills every activated turret from any seat. A seat faces his heading and a rider sits 1.2 yd
  behind its own turret: from a rear seat the turrets sit at 0°, 17° (same-side front), 45° and 79°
  (other-side rear), from a front seat at 0°, 69° (other front), 116° and 148°, against the core's
  ±90° cast facing check. A bot keeps a turn only through its seat offset
  ([vehicles](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)); without it, in window48
  riders faced a turret behind them in 10 of 3,259 samples while he moved, dealt ~3.3k/s at a
  turret ≤45°, ~370/s at 69-79° and ~340/s behind, and the fight stalled 3-14 min whenever only
  such turrets were left. With it, 96-100% faced it and riders dealt 3.0-13.6k/s at flank and behind
  turrets against 4.4-5.7k/s ahead, a 25-man stun every 46-91 s.
- **Hunters never ride.** A shot's minimum range is `max(both combat reaches + 4/3, 5)` = 5 yd
  (turret reach 2.0), and his own turret sits 1.2 yd from every seat, its partner 2.6 or 4.8 yd:
  a hunter can shoot one or two turrets of the other side, never its own pair. Seated hunters fell
  back to Raptor Strike at 0.6-1.7k/s.
- **A turret's death** makes its seat's device cast Overload Circuit 62399 on him, and the 4th (10-man
  2nd) casts **Systems Shutdown 62475**: stunned 20 s, +50% damage taken from every school, Gathering
  Speed removed. Stunned, he casts no Flame Vents, Battering Ram or Pursued (Missile Barrage is
  triggered and still fires). 3 s in he ejects every rider; on expiry Start the Engine reinstalls the
  turrets. The Overload Control Device 33143 is `NOT_SELECTABLE`, so its click (which also casts 62399)
  is out of a player's reach, and bots never use it.

What the bots do, each seat's job done by whoever sits there, human or bot:

- **Gunner loads** (`FlameLeviathanCatapultTurn`), ranged DPS only and never a hunter, while riders
  on his seats plus `fl.claim` (gunners loaded or in flight) stay under the **rider cap**
  (`ULDUAR_FL_RIDER_CAP_25` 2, `_10` 1; human riders count) and seats with a live turret and no rider
  outnumber the claims; its demolisher has a usable driver, is not Pursued or the ram target, stands
  within 78 yd of him, and he is neither shut down nor down to one turret with a rider aboard. The
  other gunners stay on their guns for the Mechanolifts and crates.
- **Riders rotate by demolisher**: of the bot gunners ready to load, those on the demolisher that
  sent the fewest riders this pull go first, then the one that sent longest ago, then by guid; a
  gunner out of turn loads anyway after `ULDUAR_FL_CATAPULT_TURN_WAIT_MS` (6 s), so a turn holder
  that never loads cannot stall the wave. A demolisher whose gunner rides grabs no crates; first
  come, first served, two gunners made 10 of 16 loads in a manual 25-man pull.
- **A gunner loads on a full bar**: a demolisher gets no crates for as long as its gunner is away
  (median 46 s), and sat dry for 93% of that time after a load under 5 energy, 25% after one at 40
  or more. So from the stun until his seats are filled, the next riders in turn also take a crate
  that spills part of its 25, and a gunner loads once the bar is within
  `ULDUAR_FL_CATAPULT_FUEL_SLACK` (10) of full; one already there goes ahead of the turn. Once a
  seat has waited `ULDUAR_FL_CATAPULT_FUEL_WAIT_MS` (10 s, `fl.slots`), the turn alone decides.
- **A load must not race the gunner's own crate grab**: Grab Crate 62482 is a 40 yd/s missile, and
  `spell_vehicle_grab_pyrite` reads the caster's vehicle base when it lands. A gunner that loaded
  meanwhile sits in seat 3, so the script takes the demolisher for the seat and ejects its passenger
  1, the mechanic seat accessory, which the core unsummons: no gun for the rest of the pull (31 of
  35 lost gun seats in window56; a load within 1 s of the grab lost it 26 of 26, after 1.5 s 0 of
  27). So a gunner due to load holds it, grabbing nothing new, for the flight plus 1 s and while the
  grabbed crate stands free (5 s at most). Load into Catapult also takes the nearest 33109 within 8 yd, not its own: with
  another demolisher within ~4 yd of the gunner, 16 of 62 loads went into the other one, dropping
  the gunner on foot and 4 times costing that demolisher its gun seat, so no load goes out with
  another live demolisher within `ULDUAR_FL_CATAPULT_STACK_YD` (4.5 yd, two hull reaches).
- **Driver throws** any loaded passenger, human too: stop, face the aim within ±15°, cast; out of
  70 yd it drives to 55 yd of the aim (`fl.drive` `catapult`), and it holds the hull through the cast.
  Never while Pursued, the ram target or he is shut down. A passenger left unthrown 10 s, or still
  loaded when he shuts down or its demolisher is Pursued or the ram target, leaves seat 3 and clicks
  back onto its gun (`fl.unload` `wait`, `shutdown` or `pursued`): held through the chase, the
  passenger left the hull without Increased Speed, and two of three such 10-man demolishers lost
  over 80% of their health.
- **Rider** (`flame leviathan seat`, an `Exclusive` rule over its movement and pickers, plus a block on
  Frost Nova, Blink, Disengage and charges: a gnome mage Blinked off within 2-6 s of every landing)
  attacks the nearest activated turret, its own first, and stays seated, immune, until he shuts
  down, then leaves (`fl.jump` `shutdown`). It leaves early only when **stranded**: its side's
  turrets are dead, the other side's wait unactivated, and the riders on him fill the cap, so no
  throw can go out; the bot aboard with the lowest guid leaves. That frees the cap, and the hookshot
  skips a seat whose turret died (its device channels Overload Circuit), so the next throw lands on
  the other side. Never while its Hookshot Aura 62336 lasts: until that aura's 500 ms tick finds the
  rider seated, Hookshot 62323 holds it at faction 1770, neutral to his turrets, so a fresh landing
  reads as stranded, and a bot that jumped then was hooked back and jumped again for the aura's
  whole 5 s. Off his back a rider is on foot under 15k Flame Vents ticks. Vehicle 341's exit
  launches and knocks back the rider; Smoke Trail's Parachute 61242 feather-falls it.
- **Pickup**: each raider on foot in the arena — not in hookshot flight, not claimed, not within 15 yd
  of a gunnerless demolisher — gets the nearest chopper with a usable bot driver and an empty rear
  seat (`fl.pickup`, kept 20 s). The driver parks 2 yd off them; they walk to it and click (65030
  seats a clicker in seat 1 once seat 0 is taken). The rear seat is `PASSENGER_NOT_SELECTABLE`, so
  boss AoE skips it. Bots whose hull died ride too; a bot that gave up its seat (below) comes last.
  A chopper on pickup or carrying someone gives up the tar lead. A human's chopper is no pickup,
  since nothing tells him to ferry: in a manual pull one bot sat 47 s in his rear seat and another
  206 s, never back on a gun.
- **First Aid Kit 64660** targets the chopper's passenger 1: 30% health a second for 4 s, 60 s; the
  driver casts it under 80%.
- **Ferry**: the tick deals each chopper passenger a demolisher (`fl.ferry`), riders (ranged DPS but
  hunters) first, then hunters, then the rest, ties by guid: the one it holds while still open, else
  the one whose catapult it left (`fl.origin`) if gunnerless (a driver, empty gun and catapult
  seats), else the nearest gunnerless one; a rider left without takes the nearest whose gun a
  non-ranged bot holds, since such a gunner never loads and its demolisher's throws stop. The driver
  takes the passenger there; within 10 yd it leaves and clicks a gunnerless one (`fl.regun`), and at
  a held gun the tick tells the gunner to step off (`fl.drop`).
- **Making room**: a passenger dealt nothing is told to get off (`fl.drop`) for a raider on foot the
  pickups left without a chopper, the lowest tier first and never for a raider of a lower tier. Who
  left on such a call (`fl.yield`, until seated again) comes last for pickups, never counts as left
  without, and never boards a gun the ferry holds for someone else, so a swap cannot chain or undo
  itself. Only bots are told, and only from a seat that permits exit.
- **Damage timing**: shut down, he can neither move nor ram, so nothing kites or backs out of
  Battering Ram, siege engines Ram without the Electroshock and Steam Rush reserves, demolishers burst
  Blue Pyrite to 10, and the vent reserve holds the siege stand. With one turret left and a rider
  aboard, siege turrets hold Fire Cannon at him below 100 energy, so the stun opens on a full bar.

## Vehicle spells that must be self-cast

Tar, Steam Rush, Speed Boost, Increased Speed and Shield Generator are aimed at the caster or its own
vehicle, so `CanCastVehicleSpell` cannot vet them
([vehicles](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)); they are gated on cooldown
and power directly. They must also be passed the vehicle base as their target: `CastVehicleSpell`
turns the vehicle to face any *other* target first, which would aim Steam Rush straight at him and
drop the tar pool on the wrong side of the chopper. `CastVehicleSelfSpell` skips a spell inside its
category GCD and stamps the cooldown only once the energy has gone (a free spell has no receipt and
stamps on the call).

## One action owns all movement

`FlameLeviathanDriveAction` is the only thing that steers a vehicle, and only from a `CAN_CONTROL` seat
(`FlameLeviathanIsDriver`: a catapult or chopper rear passenger shares its hull's entry), with
internal precedence: kite when Pursued → clear a hard-mode hazard → back out of Battering Ram → hold
for a throw → ferry a passenger → pick up a raider on foot → drive to a corner post → detour to a
crate (`FlameLeviathanWantsCrateDetour`) → hold station, the tar lead included.
`fl.drive` names the branch that owned each tick. Hazard clearance is folded in rather than given
its own action, since two owners of one vehicle bounce. The action is wired to two trigger nodes,
`drive urgent` at `ACTION_RAID + 3` (chased, or in a hazard) and the routine one at `+0.5` — the
engine caches actions by name, so both nodes drive one instance and one latched destination. A
branch with nothing left to do (a hazard already cleared) falls through to the next; failing the
action would hand the tick to the on-foot rotation, which is also why `DriveTo` returns true only
while travelling and false once parked and facing: a move that silently failed then shows as a
standing vehicle, not as this action quietly owning every tick. Backing out of Battering Ram overshoots the
sphere by twice the arrival deadband, since `DriveTo` parks anywhere inside one.

`DriveTo` re-issues only once the goal drifts `ULDUAR_FL_REPOSITION_EPSILON` (6 yd) or the hull has
stopped ([spline restart](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)), and re-faces
a parked hull only past `ULDUAR_FL_FACING_TOLERANCE` (~6°): `SetFacingTo` lays a spline, and one a
tick jitters the hull and reads as moving. The 8 yd arrival deadband is loose on purpose: it keeps
vehicles off one coordinate, where a tight one leaves a hull sliding in place.

**The drive never waits out its own leg.** `DriveToImpl` drops the stored priority one step before
re-issuing and restores it if nothing issued
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)); a strictly higher leg, a FORCED
dodge, still blocks. Equal legs replace each other, so anything that must commit to one latches it
itself: the kite its node, `ClearHazard` its goal (below).

Positioning: siege engines and non-lead choppers hold his **rear arc**; demolishers hold a 50 yd
band and never close, their points led along his heading by `ULDUAR_FL_STATION_LEAD_S` (1.5 s of his
run speed, capped at `_MAX` 10 yd, none while he stands), since a point built off where he is now is
short by the hull's drive time. The point sits behind him, so the lead moves it closer, the safe way
to be wrong, and the cap keeps the band ~44 yd from his centre, clear of Ram's 25; a chopper at 20
yd would be led into the sphere, so only demolishers and the vent reserve (below) lead. Siege
engines stand 8 and choppers 20, inside Sonic Horn's reach. One chopper (lowest guid, neither
Pursued nor frozen) runs up to `ULDUAR_FL_TAR_LEAD_DIST` 30 yd *ahead* of him, back turned, so its
tar pool lands in his path — clamped to stop short of the Battering Ram sphere, and giving the slot
up entirely when the chase leaves no room. Each class fans out by guid rank. The demolisher fan
swings from his rear toward the arena centre (`FlameLeviathanCentreTurn`, none while he is within 15
yd of the centre, where the bearing is noise), capped so its outer slot stays in his rear half: he
runs a median 55 yd from the centre, a demolisher out-drives him by only 0.7–1.5 yd/s, and unswung
they trailed on the outside of his circle in 65% of their out-of-range station frames.

**Every stand distance is measured outward from his combat reach** (23.1), so a 50 yd band would put
a demolisher 73 yd from his centre, past Hurl Pyrite Barrel's 70 before the arrival deadband.
`HoldStation` clamps the band to that range: a barrel that will not cast drops the Blue Pyrite stack
the raid does its boss damage with.

The `flame leviathan vehicle movement` rule (`Exclusive`) zeroes every other `MovementAction` while
a bot is on an FL vehicle, exempting only the drive action, boarding and `leave vehicle` (without
them a hull-less bot never boards again and nobody gets out after the kill) — and it stays **inert
until he is engaged**, or the raid could never drive into the arena. Once it is live, a silently
failing drive action means vehicles stand still all fight. The drive waits for the engage too, so
nothing here moves a seated vehicle before the pull: a fleet placed inside the arena holds there.

**"Engaged" is his combat, not the rider's** (`FlameLeviathanEngaged`, boss first, rider as the
fallback for the approach; [pitfalls](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)):
threat sits on the vehicle, so a bot that drives far enough out drops combat mid-pull, and the drive
and its veto would hand the wheel to `follow`.

## The kite is a wall loop, not a corner run

`FlameLeviathanKiteRing()` builds eight nodes from the four `NPC_FREYA_WARD_TARGET` spawn points —
`(159.4, 64.1)`, `(382.9, 74.0)`, `(374.0, -141.0)`, `(157.7, -140.3)` — inset 15 yd off the walls
with each corner chamfered into two nodes 35 yd out. **A kite runs away from him**: it starts at the
node whose leg turns furthest from his bearing (`KiteAwayNode`), then heads toward that node's
neighbour farther from him. Starting at the nearest node instead, 23-25% of kites ran toward him in
their first 4 s and 27-28% closed over 8 yd, at a median 3 blasts a kite against 0. The direction is
**never reversed** mid-kite but by a reroute (below): a pull-wide latch sent a demolisher 134 yd out
up the wall into him. Nodes within 50 yd of him are skipped so the ring never routes through him,
and the vehicle **advances on approach at 30 yd, never on arrival**: switching on arrival buried the
vehicle in the corner while he cut the diagonal, so nodes within 30 yd never start a kite.

**The kite steers round the Inferno trail itself**, because it outranks the hazard dodge. The trail
loops 33–56 yd inside the ring, and every Inferno hit in one pull (1.19 M) landed on a kiting hull
driving one straight leg across it. `DetourAroundFire` checks the next 30 yd of the leg and fans a
25 yd detour that never closes on him (`fl.drive` `kite:detour`), under fire too, since a patch tick
(median 113-127k, up to 375k under Ram's all-school debuff) outweighs a blast (34-48k). Inside his
Ram cast range it detours only round fire the leg enters (margin 0): with the 8 yd margin there,
detours once took 62% of a pull's Ram hull damage while the trail cost 0.7% of fleet health.
Holding them back for Ram's 20 s debuff instead left kiting hulls burning with him out of range, up
to 100% of a pull's kite Inferno damage; one siege engine lost 80% in 4 s 72 yd from him. Station
legs take the same detour, free to close on him (`station:detour`): without it the trail walled the
vent reserve off for 20 s while he drove 90 yd away, and a 10-tick channel went through. So do the
chopper's ferry and pickup legs (`ferry:detour`, `pickup:detour`), unless the goal itself lies in
fire's band, which no detour clears. Straight, they bounced off the hazard dodge: a bounced ride
back to a gun took a median 20-25 s against 3.3 s, a bounced walk to a pickup 5-6 s against 2-3 s.

**A detour keeps its side of the trail.** Fanned afresh every tick off the new bearing, the two
sides clear at near-equal turns and trade places as the hull moves a yard, so the pick flipped
sides at tick rate: across 30 25-man pulls 40% of all drive legs, and 61% of station and ferry
detour legs, turned back on the leg before within 1 s (about 320 a minute), and in a manual pull
one ferry stood 27 s with its passenger. The fan now ranks the side last taken first
(`_detourSide`), the other side only from a leg more than `ULDUAR_FL_DETOUR_SIDE_STEPS` (2) fan
steps tighter, and the side lapses after `ULDUAR_FL_DETOUR_SIDE_HOLD_MS` (3 s) without a detour or
once the goal shifts `ULDUAR_FL_DETOUR_GOAL_SHIFT` (15 yd). Replayed closed-loop over 889 traced
detour runs, turn-backs fell 85-98% at the same median time to the goal.

**A kite detour turns at most 90° off the leg** (`ULDUAR_FL_KITE_DETOUR_MAX_TURN`). The trail is a
wall, not a patch: 45% of walled kite ticks found a clear detour only behind the hull, which then
shuttled between it and the leg at tick rate, going nowhere (one demolisher stayed within 7 yd for
8 s while he closed from 61 to 18 yd). A leg walled ahead **reroutes** instead (`fl.drive`
`kite:reroute`, direction re-picked): to the node turning furthest from his bearing, at least 90°
off it, whose first 30 and 60 yd are both clear; about 70% of walled ticks had one. Only without
one does it take the full fan. The reroute scans fire out to 60 yd plus Inferno's reach: the 45 yd
hazard scan misses fire walling the leg's far half. From inside a patch's reach a leg counts clear
if it ends farther from the patch, so a 60 yd leg through it passes; the 30 yd check stops that
pick, which the next tick would wall again.

## Hard mode

At pull, and only then (`ACTION_LEVIATHAN_REFRESH_TOWERS` is never sent), `ActivateTowers()` adds one
empower aura per surviving tower and schedules that tower's periodic ground event, so a tower downed
mid-fight changes nothing. The towers stand 360-560 yd from the arena anyway.

| Tower | Boss aura | Ground NPC | Hazard |
|---|---|---|---|
| Storm | 65076 | 33364 (8 spawn) | 8 marks at once in a 200x200 box, each firing 5-20 s later |
| Flame | 65075 | 33369 | Escort-path **moving** fire trail, drops fire every 2s |
| Frost | 65077 | 33108 (2 spawn) | Chases a random target, commits once it stops, strikes ~6 s later |
| Life | 64482 | 33367 (4 spawn) | Adds that live until killed — contain, not dodge |

Each aura is **+40% max health** (aura 133, base points 39), so four towers put him at 1.4^4 =
**3.84x** his 70.0 M template pool: `mhp` 268.9 M since `DungeonScale.DisabledHealthID` exempted him
from `mod-dungeon-scale`, 322.7 M before. **A pull carrying a one-frame health step is not a damage
baseline** ([the rescale](../../engine/pitfalls.md#configuration)).

**Mimiron's Inferno is a trail, not a circle.** 33369 walks a waypoint path and every 2 s summons
**33370**, each burning **30 s** — about fifteen 9 yd patches in a line behind a moving head, median
14 on the ground at once. Scanning only 33369 dodges the head and leaves the trail unseen: a hull
standing in one loses **51-54% of its health per 5 s** (`--inferno`), and unseen it took **61%** of
every hull point the fleet lost out of ~6% of hull-seconds. Both entries count, and `ClearHazard`
fans off the radial to a point clear of *every* patch within 45 yd — straight out from the nearest
lands in the next as often as it escapes. A dodge re-planned off the nearest patch flips sides of
the trail ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)), so `ClearHazard`
latches its goal while it stays clear, and the leg may enter no reach the hull is not already in.
The goal never leaves the kite ring's bounds: the wall stops the spline short and the hull stays in
the fire. Boxed in, it drives straight out from the nearest patch, unlatched, since the next tick
may find a way out.

**It reaches further than 9 yd**, by the hull's size
([persistent area auras](../../engine/raid-mechanics-lessons.md#range-and-reach)): a siege engine
(7.7) burns out to **16.7 yd** and a chopper to 10.0. The hazard check adds the dynobject's 0.39 as margin. A flat 18 yd scan gave a siege engine under a
yard of warning: siege hulls lost 20–37%/5 s at 13–17.5 yd from a patch.

**The wards fire all pull, and the adds stay until killed.** `ActivateTowers` schedules `EVENT_FREYA`
**once** at 30 s, so four wards spawn one per arena corner (`ULDUAR_FL_ARENA_CORNERS`), each firing its
first wave 1.6 s after it spawns, then every 32.4 s. A wave is **five Writhing Lashers** (62947 ×5,
landing inside 8 yd of the reticle) plus a Ward of Life in one wave in six: 62907 always summons one and
`npc_freya_ward` despawns it on landing unless its per-wave 1-in-6 roll passed. `npc_freya_ward_summon`
makes each add `TEMPSUMMON_MANUAL_DESPAWN` and calls `DoZoneInCombat`: every player within 250 yd, their pets and
**their vehicle bases**, at zero threat. `ThreatManager::AddThreat` sends a rider's threat to its
vehicle (a gunner's through the turret to the hull), and the victim switches only at 110% melee /
130% ranged, so **the first hull to hit a fresh add holds it**. `CanAIAttack` skips riders on
Leviathan's seats and anything out of LOS.

**The adds live only with world DB update `2026_09_10_03.sql` and core `4d4ae4f95`.** The update binds
`npc_freya_ward_summon` to 33387 and 34275; without it they run SmartAI (49 of 58 vanished at full
health). Without `4d4ae4f95` bound adds still leave at their summon duration — Ward of Life 3 s (62907,
DurationIndex 27), Lasher 10 s (62947, DurationIndex 1); the mechanism is in
[pitfalls](../../engine/pitfalls.md#upstream-merges). `--adds` prints that diagnosis instead of
scoring add handling.

| Add | Entry | Health | AI |
|---|---|---|---|
| Writhing Lasher | 33387 | 190,260 (10-man 64,260) | `npc_freya_ward_summon`: melee + `Lash 65062` on its victim every 2 s |
| Ward of Life | 34275 | 504,000 (10-man 302,400) | same |

Against 230,498,304 boss health those pools are a rounding error, so **an add in a weapon's band
outranks the boss**. The guns that matter, all verified from `Spell.dbc`: **Fire Cannon 62358**
(siege *turret*, 10–70 yd, its missile 62357 lands **76k in a 20 yd sphere**) is the heaviest and
widest — it alone covers 60% of add-frames from station; **Mortar 62634** (demolisher gunner, 0–50,
11 yd splash) is free and has no minimum, covering what Fire Cannon's 10 yd floor cannot; both **Ram
62345** and **Ram 62308** are 15 yd cones that *knock back* (Effect 98). 82% of add-frames are inside
some band with nobody moving, so target selection does most of the work and repositioning little.

What each one is actually worth, which is what ranks them when several are in band:

| Weapon | Damage | Cost / cadence |
|---|---|---|
| Fire Cannon 62358 → 62357 | **76,000**, 20 yd sphere | 20 energy |
| Hurl Boulder 62306 → 62307 | **27,000**, 20 yd splash | free |
| Ram 62345 | **22,500** | 40 energy |
| Ram 62308 | **19,000** | free, 4 s cd |
| Mortar 62634 → 62635 | **11,100** + Flames 20,000 | free, 1 s cd |
| Sonic Horn 62974 | **6,300** | 20 energy |

**`FlameLeviathanBestAdd` ranks by neighbour count inside the weapon's own splash**, nearest
breaking ties — not by nearest alone. On the old two-add waves, adds clumped at a median of 2, p75 3
and max 9 inside one 20 yd splash, so the extra bodies are usually there to be had. It skips an add
a posted engine is holding — victim a siege hull inside `ULDUAR_FL_CORNER_HOLD_RADIUS` (30 yd, Ram's
~20 yd throw from a post 12 yd in, plus margin) of a post — unless the shooter rides that hull: a
76k Fire Cannon hit from elsewhere passes the 130% switch and drags the add out of the corner. A
skipped add still counts in other adds' clusters. **The claim lapses where the holder has no shot**
— inside Fire Cannon's floor and outside Ram's cone
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)).

**Corner containment: one siege engine per corner, never all of them.** Each wave spawns in front of
an engine parked `ULDUAR_FL_CORNER_STANDOFF` (12 yd) in from its corner, which takes threat, throws
the adds back in (Ram's knockback is away from the caster) and cannons them there: an add meleeing
the hull is inside Fire Cannon's 10 yd minimum, one thrown back is outside it. A wave is 951k (5 ×
190k), 1.46 M with a Ward of Life: 13 cannon shots one add at a time, 20 with the Ward, against ~16
a turret sustains per 32.4 s (+20 energy per 2 s, 20 a shot) plus its 100-energy bank. The lashers
land clumped, so one 20 yd splash taking all five clears them in 3, a Ward wave in 7. The posted
turret shoots adds within 30 yd of its post before anything else. `DriveTo` parks anywhere inside
`ULDUAR_FL_ARRIVE_TOLERANCE`, so the hull really sits 16-21 yd from the spawn: the gunner opens the
wave and Ram is for what reaches melee. The siege engine's cast node runs with no boss target, since
a posted engine has adds to shoot whether or not he is reachable. With the Life tower down nobody
posts and no reserve is elected: every engine holds station.

- **Slots.** Siege hulls are ranked by guid once per pull, latched by the tick
  (`OrderFlameLeviathanSiegeEngines`) once the Life tower is up and an engine could post, and ranks
  1–4 own corners 0–3. Ranking the live ones renumbered everyone below a loss, so a dead hull leaves
  its corner unmanned instead. A hull nobody drove when the order latched gets a slot behind the
  originals on the next scan, so a bot in a replacement engine still posts.
- **The vent reserve never posts** (`fl.reserve`). A post is 98–188 yd from where he roams and
  Electroshock is a 25 yd cone, so posting every engine leaves Flame Vents running. The reserve is
  the usable, non-Pursued engine nearest him, kept until it freezes, dies or is Pursued: re-electing
  each scan would drag a posted engine in and back out for one Hodir's Fury. When it is not rank 0,
  rank 0 takes its corner. Its station is led and swung toward the centre like a demolisher's: he
  speeds up to 10 yd/s against its flat 7, so an unled rear arc is a tail chase.

  Holding the siege station does not keep it in reach: he drives 38–93 yd per channel, and a reserve
  on station started 42–129 yd from his centre and, judged against an Electroshock reach of 40 (48.1
  at his real 23.1, unchecked), never got inside in any of 10 full channels. So it Steam Rushes when
  over a charge from his edge, 2–5 s before the next channel
  (`EVENT_VENT` every 20 s, so the rush's GCD is over when the shock is due) or at once into a running
  one, never landing in the ram sphere, and never outside that window: the rush is its only escape
  once Pursued, and a dash to close spent it 3-6 s before two switches. Between channels it waits
  outside Battering Ram's reach, `ULDUAR_FL_BATTERING_RAM_CAST_RANGE` + its 7.7 reach + the 8 yd
  deadband past his reach (53.8 yd from his centre against Ram's 45.8 and Electroshock's 48.1), and
  closes `ULDUAR_FL_VENT_APPROACH_LEAD_MS` (2 s) before one. Parked at the 8 yd siege station instead, it was
  the Pursued hull in 8 spans over three pulls and lost a median ~50 pts. The interrupt stops the hull
  before turning ([facing](../../engine/pitfalls.md#arc-and-geometry-defaults)): a reserve that drove past him at 22 yd,
  33–87° off, never fired.

  **It is also the only interrupter.** With four corners manned the other engines sat 51-211 yd out
  for a whole lost channel, and `FlameLeviathanIsVentInterrupter` needs cone range, so a dodge that
  walks the reserve past 40 yd drops the duty rather than a shot. Inside the vent window it therefore
  dodges a Hammer mark on the strict circle (margin 0, not the 8 yd band), steps to a point that keeps
  him in cone range rather than the nearest clear one, and holds Steam Rush back while a dodge is due:
  a `MOVEMENT_FORCED` leg cancels the charge, which cost 40 energy 0.2 s after the rush went out.
  **Hammer marks only**, never the Inferno ([warning bands](../../engine/pitfalls.md#movement-that-silently-no-ops)),
  and the rush never charges across fire.
- **Posting starts at engage**, gated on his Tower of Life aura 64482, which `ActivateTowers` applies in
  `JustEngagedWith` ~32 s before wave 1; gated on the first add seen, engines stood 12–27 s of driving
  from their posts.
- **The commute rushes**: Steam Rush when the post is over 43 yd away and within the front 45°, 7.0
  yd/s otherwise. The corner drive stays `MOVEMENT_COMBAT`, below the `MOVEMENT_FORCED` Fury dodge,
  which must never wait out a corner leg: up to `MaxWaitForMove` (5 s) of a 6.5 s fuse.
- **No reachability gate.** He came within 40 yd of any post for 0–1.7% of a pull.

**A post that will not turn cannot kill what it holds.** Taking the add is not the problem — a posted
engine out-threatened the chopper the zone-engage picked within **1.0-3.2 s**, for 8 of 8 adds — but
the add then closes inside the cannon floor and comes back at the engine from the arena side. So a
posted engine owes its facing to the corner only while it has nothing to shoot; with an add inside
Ram's 15 yd it turns onto it, and the corner drive faces the same add the cast node picked. Facing
locked to the corner, 71.7% of held frames had neither gun bearing, Wards of Life lived 24-52 s, and
Lash was 15.3% of hull damage. `--corners` scores the hold, not the first victim.

**A cone weapon and a parked facing will fight each other.** Ram and Sonic Horn need the vehicle
turned, while `DriveTo`'s park block re-faces the boss every tick. `HoldStation` therefore faces
whatever the cast node is about to shoot, using the same bands — including the exclusion, since the
tar lead never shoots adds and so never turns for one. Nor does the vent reserve: it Rams only what
is already in its cone and keeps facing him, because Electroshock is a 25 yd, 60° cone and a reserve
turned onto an add would spend a tick turning back at every channel. Each cast node picks its shot
once a tick: falling back to him mid-turn swings the hull round again and it faces neither.

**Hodir's Fury commits only on a stopped target.** `npc_hodirs_fury` picks a random target within
200 yd every 30 s and `MoveFollow`s it at **12 yd/s**, faster than any hull.
`FollowMovementGenerator` fires `MovementInform` only once its spline has finished **and** the
target is within 0.5 yd of where the path was issued, so it chases a moving vehicle indefinitely (69
s measured). On commit it stuns itself; **5.0 s** later (4.8–5.3) it summons `NPC_HODIRS_FURY` 33212
overhead casting **62533**, and `62297` lands **~1.1 s** after that (950–1164 ms). It stays stunned
5 s more, then retargets. So only a stunned reticle is dangerous: `TickFlameLeviathan` stamps each
reticle's stun and arms it for `ULDUAR_FL_FURY_ARMED_MS` (6.5 s, `fl.fury`), re-arming one still
stunned after 10 s since it retargeted and stopped between scans. A reticle first seen already
stunned counts as a fresh commit: dodging a spent one costs a short drive, standing under a live one
a minute. Unarmed, 88–89% of the time hulls spent inside the Fury scan was against a reticle that
could not strike. Once armed it is a static mark, so dodge **radially**. The strike carries `62297`:
10 yd, **60s stun**, `Mechanic 0` and no dispel type, so no dispel, trinket or mechanic-clear
touches it.

**Each hazard has its own reach** (`FlameLeviathanHazardReach`). Hodir's Fury (10 yd) and Thorim's
Hammer (7) are creature casts at a destination, and `WorldObjectSpellAreaTargetCheck` adds no target
size to those, so they are flat from the hull's centre; Inferno adds both sizes, above. The scan
counts a hazard within `ULDUAR_FL_TOWER_HAZARD_MARGIN` (8 yd) of its reach, and `ClearHazard` steps
out to reach + 16. Keep the margin under that step, so a hull handed to `ClearHazard` always has
ground to make up.

**Thorim's Hammer is not the circle it looks like.** `spell_thorims_hammer` deals full damage inside
7 yd and `base / max(dist - 6, 1)` outside, so every strike hits every hull on the map: in one pull 116
of 117 hits landed outside the circle for a median 4.1k, scaling to a direct hit near 150k. The circle
is worth dodging and the tail is a floor, not a missed dodge. Its 8 marks also arrive together and
live 24 s, so at the 8 yd warning band a hull near him is inside one almost continuously.

**Fire frees a frozen vehicle, and the demolisher already carries it.** `Hurl Boulder 62306`
triggers `Boulder 62307`, whose third effect triggers `Flames 65045`; the gunner's `Mortar 62634` →
`62635` triggers `Flames 65044`. `spell_linked_spell` maps both to `-62297`, comment *"Flames remove
ice"* ([why the DBC hides it](../../engine/pitfalls.md#arc-and-geometry-defaults)). **Aim either one
at the frozen ally.** All three vehicle spells are `TARGET_FLAG_DEST_LOCATION`, so the "target" only
supplies a destination and a friendly one passes every check, while Boulder's own damage is
`TARGET_UNIT_DEST_AREA_ENEMY` and cannot hurt it — the blast is enemy-only and the Flames are not.
Both are free. Hurl Boulder has a **10 yd minimum** (RangeIndex 164, 10–70); Mortar has no minimum
but reaches only 50, so the gunner covers what the driver's floor cannot, its own frozen demolisher
included (the seat is not stunned with the hull). Freeing outranks damage: the stun is a full minute
of nothing.

**Stations fan out by guid rank across an arc at the same radius**, so Ram, Sonic Horn and the
pyrite band keep their geometry and one strike costs one vehicle. Slots sit
`ULDUAR_FL_STATION_SPACING` (12 yd, the Fury's 10 plus deadband drift) apart on the ground, the fan
capped at 120° (`_STATION_MAX_ARC`) so its outer slots stay behind him; a tight radius gets less
spacing instead. One point per class put four or more vehicles in a single 10 yd circle for
**50–90%** of a pull, and six bots took `62297` in the same millisecond. A frozen vehicle keeps its
slot — renumbering would swing the whole fan for 60s — but hands back the tar-lead and
vent-interrupt roles, which are elected on guid order and would otherwise go with it.

**Never ask a rider whether it can move**: `FlameLeviathanCrewUsable` tests `UNIT_STATE_STUNNED` on the
rider and the full `UNIT_STATE_NOT_MOVE` only on the hull
([why](../../engine/pitfalls.md#role-and-index-traps)). `fl.vent`, `fl.reserve` and `fl.drive` exist
so the next silent election failure is visible.

## The trace

- **A rider is not at its hull's coordinates**: a turret gunner sits 0.20 yd off, so
  `bosses/flame_leviathan.py` matches crews by proximity (`CREW_YD`, 8 yd).
- **No vehicle spell shows in the snapshot cast column**, which carries only spells with a cast time.
- **`fl.corner` and `fl.station` name an assignment**, not what the hull drove; only `fl.drive` says
  that.
- **`fl.vent hit` is a plain `Note`**, not a `NoteDerived`: a run of hits repeats one value and every
  shot has to show up. `fl.pyrite` notes stacks only, since the duration changes every pass, and
  nothing while the driver kites or dodges: it keeps its last value there, so count a stack off the
  barrels that landed (`dmg` 62489), as `--passing` does.
- **Every raid hit on him and on the ward adds is a `dmg` row** (`RaidObs::LogHitsOn`), a vehicle's
  too: Fire Cannon lands 62357, Blue Pyrite ticks 68605.
- **A full Flame Vents channel is 11 `63847` ticks**, and only Electroshock ends one early, so fewer is
  an interrupt; a channel the pull ended under is not scored.
- `--hulls` attributes hull loss by position, each `snap` health delta to the first matching cause,
  so its figures are shares; `dmg` covered roster players only before v13. `--inferno` reads the
  patches (62910) from `snap.hz` and splits kiting hulls' burns by his Ram reach and the 20 s debuff
  at the hit; `--kite` lists kite legs aimed past him and scores kites against his bearing (first 4
  s), turn-backs, reroutes and stalls; `--hulls` names where a Pursued demolisher's gunner was at
  the switch. `--pyrite` reads the demolisher's v13 power column, a percent the reader scales by
  each vehicle's pool: barrels 5 energy, crate credits +25. `--energy` scores the fuel rules in one
  pull: dry time, mean stacks, energy at each crate grab and gunner load, spill, Fire Cannon hits on
  him and on adds, who opens on the lifts, how long a seat on him waited (`fl.slots`, the open seats
  a gunner may load for); its last line is a `score:` to average over pulls. `fl.barrel` `dry` is no
  energy, `fail` the core refusing the cast. Traces that flap `fl.pursued` get one hull's spans
  merged within `PURSUED_FLAP_MS` (1.5 s), and without the notes the checker falls back to the
  boss's target column.
- **`fl.pursued` lands up to ~4 s after the aura**, while the reserve election drops a Pursued
  engine at once, so `--hulls` tags a span `reserve` from the 5 s before it and its `kite`/`ready`
  columns read late. `fl.lift` (`<guid> <x> <y>`, each rocket and its aim) gives `--pyrite` its drop
  distances, and `--vents` prints the reserve's frames inside Ram reach between channels.
- **The catapult cycle**, all read by `--mechanics` (in `--summary`): `fl.seat` holds each raider's
  `FlameLeviathanSeat` (4 gunner, 5 catapult, 6 his seat, 8 chopper passenger, 9 on foot, 0 dead), so
  every load, landing, jump, pickup and return is a change there, humans included. `fl.throw` is
  `<passenger> <yd> <his yd/s>` from the driver; a throw landed if the passenger reads 6 within 3 s.
  `fl.turrets` is a bitmask of seats with a live turret, `fl.shutdown` the stun; `fl.jump` marks a
  rider leaving on its own, with why, so 6 → 9 without it is his eject; a `stranded` one inside the
  rider's 62336 window is the hookshot misread (want 0). Also `fl.load`, `fl.claim`,
  `fl.origin`, `fl.unload`, `fl.pickup`, `fl.heal`, `fl.regun` and `fl.crate`; First Aid Kit heals are
  `heal` rows of 64660. `--riders` names each stay's seat and end, and splits the rider's damage (the
  snapshot's dealt column) by its target's bearing from his heading: ahead ≤45°, flank ≤90°,
  behind; it also counts the samples where a rider faced a target behind, while he moves and while
  he stands. `--mechanics` counts catapult loads by demolisher, and how often one that loaded in a
  wave loads in the next too (want near 0).
- **`fl.pass`** (`<stacks> <ms left> <yd>`) is a barrel thrown in passing.
  `--passing` lists them with their landing and every stack of 5 or more lost
  while the driver kited or dodged, says whether he was in reach and in front of
  the hull 5 to 1 s before, and ends in a `score:`.
- `--turns` counts drive legs turning back more than 120° on the leg before within 1 s, by
  `fl.drive` branch and hull class: a hull dithering in place.
- **`fl.gunseat`**, keyed by each driven demolisher, is who the core holds in its gun seat, else its
  catapult: `0` when both are free or nobody drives it, the demolisher's own guid when it has no gun
  seat. `fl.ferry` is each passenger's dealt demolisher, `fl.drop` who the tick told to leave a seat,
  `fl.yield` who left on that call. `--rides` splits pickups and rides back to a gun by whether the
  leg bounced off the Inferno dodge; counts lost gun seats by cause (a load with the crate grab in
  flight, two loads on one demolisher, other); splits gun time by holder (rider, hunter, other);
  sums rear-seat time with no free gun while a raider on foot had no pickup; counts `fl.drop` calls
  on gunners and on passengers; lists gun seats held 30 s or more by someone not on that gun; and
  counts bots riding a chopper a human drives (want 0), left out of the leg figures.

## Known gaps

- **The riders' cost is open**: whether the stun pays for the riders' lost Mortar, crate grabs and
  Increased Speed (a Pursued demolisher whose gunner is away has none, at 10-man one of two).
  Pursued with its gunner on his seat, a demolisher lost a median 20 (10-man) and 35 (25-man)
  health points a span, against 8 with it on its gun, and 7 of the 15 10-man spans losing over 40.
  Load into Catapult's 30 s cooldown floors the cycle.
- **Nothing picks the landing seat**: the hookshot takes the free seat nearest the passenger in
  flight. In window48, throws from his front half landed 37 front, 31 rear and missed 14; from
  behind him 18 rear, 6 front and missed 27. Two riders on one side activate only its pair, so one
  of them must leave stranded before a throw can reach the other side.
- **A crewless bot walks to its pickup**, on foot under Missile Barrage and, outside a stun, Flame Vents
  (500 yd), which killed 22 of 26 bots in one wipe before pickups. With every chopper's rear seat
  full and no passenger making room it gets no pickup and walks to any open seat.
- **The tar lead runs but is unmeasured.** Its note emits only when `FlameLeviathanTarLeadDistance`'s
  clamp opens — lead capped at `dist(boss, pursued) − bossReach(23.1) − BATTERING_RAM_RADIUS(25) −
  size`, needing the pursued vehicle more than ~48 yd out. What the role is worth is unknown.
- **No chopper pyrite ferry**, so crates only reach a demolisher that drives to them itself.
- **Tar is never ignited deliberately**: `PlayerbotAI::CastVehicleSpell(uint32, float, float, float)`
  aims a ground spell, but no bot fires one at a pool.
- **The Flames thaw is unverified in the field**: no traced hull took `62297` from its first build
  through 2026-09-16.
- **What stays dry is out of reach.** Shared, the crates suffice: ~16 a minute bring 400 energy, and
  10 stacks on five demolishers cost ~185. In a replay of 30 pulls under the fuel rules a demolisher
  dry with its gunner aboard had its nearest free crate 49-80 yd off 89% of the time. Next levers:
  `ULDUAR_FL_CRATE_DETOUR_RADIUS` and where the lifts drop.
- **Most stacks still run out.** Counted off landings on `9c5770c57`, 15.8 of 5
  or more a pull: 2.9 with the driver kiting, 2.7 dodging, 10.3 neither, cause
  unread. In only 1.7 of the 5.6 was he in reach and in the hull's front 120° (2.1
  at 180°), so passing throws save no more than that: a hull fleeing straight
  away from him throws nothing. A loaded gunner locks the barrel until the throw.
- **The pyrite refresh slack is thin.** `late` lost 1–2 stacks a pull against 25 `fail` of 34, nearly
  all past 70 yd; more `late` losses mean `ULDUAR_FL_PYRITE_REFRESH_SLACK_MS` (2 s) runs short. The
  seat's +25 is read off the DBC and `conditions`, not a trace.
- **Demolishers fall past 70 yd by trailing him, not from a bad goal** (383 of 385 barrel `fail`
  frames were out there); with the station point a median 45 yd from his centre the hulls sat 51-79 yd
  from it, past range for 40-59% of a pull. The centre swing and the `ULDUAR_FL_STATION_LEAD_S` lead
  answer it. If trailing on the inside still loses range, spend Increased Speed out of range or tighten
  `ULDUAR_FL_DEMOLISHER_BAND`; a lead he turns out of is worse than a stale point, so watch `fail` and
  the refusal rate together.
- **A Pursued demolisher kites past barrel range.** On Increased Speed it opens 88-112 yd and drops
  its 10 stacks, a re-burst of the whole bar; in one wipe that drained the fleet before 1:30.
  Spending the speed only to open the gap would keep it under 70 yd.
- **Caught on speed late.** At his ~8 yd/s by 2:50 a Pursued siege engine kept a 20–36 yd gap and took
  a blast every 2 s; Steam Rush every 15 s buys ~5 s. A Pursued demolisher's gap closed 43.6 -> 24.5 yd
  over 25 s and the hull died to the chain. `fl.speed` says whether Increased Speed's 7 yd/s was there.
- **A siege engine at station starts every Pursued span inside Ram's cast range**
  (`ULDUAR_FL_SIEGE_STAND_DIST` 8 against a 7.7 hull). The reserve holds outside it; siege spans
  starting within 40 yd of his edge lost 58-81 pts, so watch the others too.
- **A siege engine Pursued on its corner post starts boxed in.** Every kite exit crosses his front: the
  gap once went 62 → 2 yd in 9 s with the rush locked. If a working rush does not clear it, the kite
  needs its own way out of a corner.
- **Unverified edges of the hazard and post work.** Parked vehicles let a reticle commit more often,
  so `--fury` must keep catching no hull. Siege engines boxed out by the Inferno at 25 yd may drop the
  vent interrupt. The kite ring's chamfer passes ~28 yd from each post, inside Ram's sphere round a
  Pursued vehicle driving it. An add thrown against the wall may land inside Fire Cannon's minimum.
  `DoZoneInCombat` gives a fresh add to the first roster entry's hull (a chopper, 11 of 15 adds), and
  the post takes it back in 1-3.2 s, so that costs the add's walk out and back, not the hold.
- **One engine per corner is unproven against five-lasher waves** (core `cbf40a4ce`). The shot budget
  fits, but five lashers run 18 yd/s into the cannon floor and Lash the hull together. `--corners`
  counts manned waves dead before the next; if most aren't, change the containment rule.
- **The post turn's edges are unchecked.** Held-add frames with no gun bearing fell from 71.7% to
  24.6-28.7%. Two adds on opposite sides could still leave a post facing neither — watch `fl.corner`
  for a facing that never settles. Adds leaving manned posts (2 of 17) mean the claim lapses too
  easily. A reserve on the strict Hammer circle can take a direct hit, which `--hulls` names at once
  (none of 301).
- **The dodge latch and the leg test are unverified in the field.** A latched goal must drop as the
  trail slides, which is why both tests re-run every tick. The side latch held live: turn-backs fell
  to 12.6% of drive legs (39.7% before), station detours to 9.8% (61%); a held side may still take
  the long way round a trail end where waiting for it to pass is quicker. The reserve keeps the full
  Inferno band but prefers an exit it can still fire from; boxed in, it takes the compromise exit
  and loses the channel anyway. Centre-side demolishers may meet more Inferno, adds and the Pursued
  hull's Ram sphere mid-arena, where he passes a p10 31 yd from the centre: watch their
  `hazard:inferno` share, Lash and `--ram`.
- **Trash on the approach is unverified in the field**, and no trace covers the approach: check that
  the fleet shoots the Defenders and Colossi.
- **`FlameLeviathanEngaged` falls back to the rider's combat** while he is attackable but not yet
  fighting (after the Colossi die), so bots on leftover trash there run the boss drive and the
  movement veto. Unverified.

## Test runs

Scenario `uld-leviathan` ([raid test runs](../../systems/raid-test-runs.md)):
every pull is a repeat pull. DC sets him `SPECIAL`, so he is attackable with
no intro and a usable vehicle set waits at x 119.8, and moves him to the home
his first engage gives him. The raid boards from (108.0, −37.0, 409.8), in
sight of all ten driver slots: from the drop only choppers were in sight, and
no bot takes a chopper until every siege engine and demolisher has a driver.
Once all are seated DC moves the vehicles, riders and all, onto a line inside
the Shield Wall at x 148.2, which shuts on the engage, and pulls. The gauntlet
and arena trash is despawned. Every member rides, so the pick needs no class.
Test-run bots follow no master, and the user kept it so: in a manual pull
`follow` reads `IMPOSSIBLE` on every crewed bot all pull, and unattended
traces turned back as often as the manual one.

**Done** with hard mode as all four towers, read off his max health (268.9M at
25, 88.4M at 10; the report's hard-mode column stays empty): clean 9/10/10 at
25 and 8/8/8 at 10 on `20de5e95b`, held after the upstream core merge
(`891b80df7`). Called done again after the user's manual-raid notes (riders
rotated by demolisher, detours keeping their side, pickups only by a bot's
chopper): clean 9/10/9 at 25 on `4d5cf030b`, the 10-man check not re-run.

**Baseline** for the pyrite work, 25-man on `9aed8c1b4`: 30 of 30 kills, mean
5:34, 1.27 hulls lost a pull, `dry` 36%, 4.7 mean stacks, 16 crates a minute,
41 of 90 grabs above 30 energy, loads at a median 27 energy, first shutdown at
0:49. `--energy` prints each per pull.

**Open:**

- The fuel rules (crates where they fit, full bar before a load, burst to 10),
  25-man on `9c5770c57`: 30 of 30 clean, mean 4:33, 0.73 hulls lost, 14 deaths
  (24), spilled energy 6% (40). Short of their marks: `dry` 20% (under 15), 5.8
  stacks (6.5), 11.4 crates a minute (15), 47 cannon hits a minute on him (60).
  A first shutdown much past 0:49 means loads wait too long: shorten
  `ULDUAR_FL_CATAPULT_FUEL_WAIT_MS`.
- Barrels thrown in passing gain nothing yet: on `f43c5bc90` 2.7 a pull land, but
  6.7 stacks are lost kiting or dodging (5.6 before, wanted under 4.7;
  `--passing`); 30 of 30 clean, mean 4:33, 0.77 hulls lost. Take it out if hulls
  lost pass 1.27.
- 10-man on `f43c5bc90`: 29 kills of 38, clean 7/8/6 of 10. Every wipe lost all
  six hulls; Lash on foot kills most (42), then Mimiron's Inferno (31).
- Siege gunners no longer shoot lifts, unmeasured. Wanted: over 60 Fire Cannon
  hits a minute on him (37 in the study) and still 15 crates a minute. Too few
  crates: siege gunners shoot again, only while no crate lies in the arena.
- Repeat loads: the same demolisher loads again the next wave in 32% of waves
  (the rotation aimed at near 0), though loads reach all five demolishers in 29
  of 30 pulls. Why the turn order still repeats is unread; a full demolisher
  now goes ahead of it.
- A 10-man pull is a race that a demolisher out of the cycle (dead early,
  starved of crates, or without a gun) loses: wipes trail kills by 7-11% of
  his health at 2:00-3:00 and lose the fleet at 5-7 min.
- 10-man Flame Vents: 22-28% of hull damage in two wipes, demolishers dead at
  3:07-4:27; 63 channels ran full in 27 pulls with the reserve 50-180 yd out.
- Lash on foot is the top 10-man death: bots whose hull died, once the
  choppers are gone or their rear seats full.
- Throw misses: 41 of 162 at 10, 49 of 292 at 25, and 9 of 12 at a standing
  boss; in the manual pull one such miss left the rider on foot to die.

## What it costs

The tower-hazard walk (`ForEachTowerHazard`), `NearestCrate`, `FlameLeviathanMechanolift` and
`FlameLeviathanBestAdd` test the guid's entry before `GetUnit`, safe for the reasons in
[XT-002](xt002.md#what-it-costs), which hold for these entries too.

`"nearest npcs"` (~36 µs a read, the fight's dearest value) and `"possible targets"` (~19 µs) are
recomputed on every read with no side effect a raid reaches, so within one call a second read only
repeats the first until something changes the world. Each action holds one `FlameLeviathanSight`:
the drive action shares `"nearest npcs"` across its tower-hazard walks and `NearestCrate`, the
vehicle action shares `"possible targets"` across `FlameLeviathanWeaponTarget`,
`FlameLeviathanMechanolift` and `FlameLeviathanBestAdd`; the `PlayerbotAI*` forms of these helpers
still read fresh. The sight is dropped at the top of `Execute` and before any call that can move or
change a unit when a read follows it: the drive action's vent Steam Rush, and in the vehicle action
every cast (`CastVehicle` drops it itself) and the ram's facing turn. The drive-urgent trigger keeps
its own read: other actions can run between a trigger check and the action it fires.
