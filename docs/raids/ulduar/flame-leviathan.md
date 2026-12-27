# Flame Leviathan

The whole fight is from vehicles; the engine-level vehicle rules are in
[raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#vehicles-and-flight). Code:
`src/Ai/Raid/Uld/FlameLeviathan/`, one file per job under `Jobs/`, constants `ULDUAR_FL_*`, prefix `fl.`. Core:
`boss_flame_leviathan.cpp`. How a rule works is in its code; here is what it is for, what was tried and what must not
change.

**Spellbooks** are `creature_template_spell`, not guesswork, and **every spell but Throw Passenger is instant**, so
driving and casting compose freely: there is no kite-or-DPS choice.

| Vehicle | Entry | Spells (energy cost) |
|---|---|---|
| Salvaged Siege Engine | 33060 | Ram 62345 (40) · Electroshock 62522 (20, 10s) · Steam Rush 62346 (40, 15s) |
| Salvaged Siege Turret | 33067 | Fire Cannon 62358 (20) · Anti-Air Rocket 62359 (10) · Shield Generator 64677 (0, 60s) |
| Salvaged Chopper | 33062 | Sonic Horn 62974 (20) · Tar 62286 (0, 15s) · Speed Boost 62299 (50) · First Aid Kit 64660 (0, 60s) |
| Salvaged Demolisher | 33109 | Hurl Boulder 62306 (0) · Hurl Pyrite Barrel 62490 (5) · Ram 62308 (0) · Throw Passenger 62324 (0, 1 s cast) |
| Demolisher Mechanic Seat | 33167 | Mortar 62634 (0) · Anti-Air Rocket 64979 (0) · Grab Crate 62479 (0) · Increased Speed 62471 (25) · Load into Catapult 64414 (0, 30s) |

**Hull survival is the fight.** A crewed bot is invisible to boss AoE and a dismounted one absorbs all of it
([pitfalls](../../engine/pitfalls.md#role-and-index-traps)). A hull is worth ~1.8 M on a siege engine, 1.0 M on a
demolisher, 766-826 k on a chopper.

## Gunners can steer, which is why nothing gates on `IsInVehicle(true)`

- Seat 0 of **both** the turret (33067) and the mechanic seat (33167) carries `CAN_CONTROL`, so `MoveTo` passes for a
  *gunner* and moves the turret bolted into the hull. **Gate movement on `vehicleBase->GetEntry()`.** A gunner's
  `GetVehicleBase` is that turret, without the hull's size: size tests go through `HullOf`.
- No fleet seat has `CAN_ATTACK`, so class spells are already blocked: no targeting multiplier needed.
- **2 of each vehicle in 10-man, 5 in 25-man: exactly 10 / 25 usable slots**, chopper rear seats not counted.
- Boarding uses `HandleSpellClick`, not `Unit::EnterVehicle`, so the Ulduar vehicle scripts run. Called directly it
  skips the spell-click check, which the base-camp set has withheld until Brann's intro, so the code tests for it.
  Clicking a driven hull seats the clicker at its gun.
- **Boarding needs no leader**: a real player boards whatever he likes and the counts include him.

**The seat plan** (`SeatPlan`): demolisher guns go to ranged DPS, hunters last, as the riders come from
there; siege engines to tanks, then melee, which keeps the ranged free for the catapult; demolishers and choppers to
healers, as every spell there is a vehicle spell. Roles are read by spec, since `IsTank` flickers.

**At 25 two spare gunners ride instead of driving two choppers** ([the
cycle](#the-catapult-cycle-his-turrets-and-systems-shutdown)): ranged DPS, no hunters, after the five guns are dealt.
Each spare found closes one chopper, so a raid short of them drives more; a human driver is one of the three, and only a
bot's chopper takes a spare. While he fights nobody walks to a hull outside the arena, where the two empty choppers
stay.

## The demolisher runs on pyrite, not energy

**Blue Pyrite is the raid's boss damage**: he lost 32% a minute on 33 fleet stacks and 12% on 3.

- **The demolisher and its mechanic seat never regenerate energy** and hold 50, where the others hold 100 and gain 20
  per 2 s: read `GetMaxPower(POWER_ENERGY)`, never a constant. A full bar is **10 barrels**, then free Hurl Boulder
  unless crates arrive.
- **Crates**: a `Mechanolift 304-A` (33214) shot down drops Liquid Pyrite 33189 straight below it, and the gunner's Grab
  Crate brings **+25** to the seat and to the demolisher. The seat pays for Increased Speed, and each barrel drains it
  by 5 too.
- **Only demolisher gunners shoot lifts**: their rocket is free, a siege gunner's costs 10 of the energy his Fire Cannon
  needs.
- **Aim ahead of a lift and wait for the rocket**, which
  [lobs](../../engine/raid-mechanics-lessons.md#vehicles-and-flight) for 3.2 s at 80 yd while the lift flies on: shot
  where it was, 0-47% hit at 60-80 yd and none beyond.
- **Shoot a lift at its closest pass to the arena's centre**: a crate within 20 yd of it is in some demolisher's grab
  reach 86-96% of the time, one 80-100 yd out 14-37%. Holding costs no crates, as lifts respawn in 30 s. Only one loop
  of 10 spawns crosses the middle.
- **A crate is taken by the first grab only.** The core credits every hit until the crate despawns 1300 ms later, which
  no real raid gets, so repeats are a cheat (75 of one pull's 146 grabs).
- **Crates go where they fit**: a gunner grabs only while the whole +25 fits, and for 2 s leaves a crate to a gunner,
  human or bot, who ranks ahead: the next riders first, then the emptiest demolisher. A ceiling above the bar spilled
  40%.
- **No drive to a crate out of barrel reach of him**: unleashed, starved demolishers sat past 70 yd for 22-47% of a
  pull. The [stand rule](#one-action-owns-all-movement) picks only among places in reach of him.

**Hurl Pyrite Barrel** costs 5 energy at 10-70 yd and applies **Blue Pyrite 68605**: 10 s, 10 stacks. Every landing
resets the duration, at 10 stacks too, and loses no tick. Each demolisher carries its **own** aura instance: use the
caster-scoped overload.

- **Burst to 10 above a reserve, then refresh just before expiry.** A refresh at 10 stacks buys ~90 stack-seconds, burst
  barrel #2 81, #6 45, #10 9, so short of energy the refresh comes first. The reserve is larger while its gunner is away
  and nobody grabs crates for it.
- **The refresh leads by the last timed flight + 2 s**: late loses the whole stack, early only a second of it. Count the
  barrels in flight (they lob 1-3 s): blind to them it threw 15-20 a minute against ~7. `TrackBarrels`
  must run before any early return.
- **A driver that kites or dodges throws that refresh in passing**, since the drive takes the tick from
  `FireDemolisher`: never at the price of a speed boost it needs. Both actions share one count of barrels in flight, or
  each throws its own refresh.
- **At 25 a chased one turns to him for it when he is behind**, throws and drives on: it stands 1.3 s, a player's time,
  and the barrel leaves halfway. No barrel sideways or backwards: the core allows it, a player can't, so it is a cheat.
  Only when the stack would run out before the chase ends, once per refresh, up to 70 yd, clear of beams and fire, and
  only while he can't get into Ram's cast range (40 yd from his centre) during the stop: from 40 yd on without that, a
  replay spends 2.3 s more a pull in his reach, for 0.8 s of kill time.
- **Read stacks off `fl.pyrite`, never tick damage**: ticks arrive partially reduced and invent one-stack drops the aura
  cannot produce. It refreshes whole or falls off whole.

## Tar cannot slow him, and Blaze cannot hurt us

`Pool of Tar` 33090 is **the same faction as the boss** (1965; our vehicles are 2105), and both its effects hit allies
only, so only *his* side:

| Spell | Effect | Hits |
|---|---|---|
| `62287` Tar snare, 50 yd | −75% speed | His adds; **blocked on the boss**, whose `creature_immunities` row `-362` masks SNARE |
| `62290` Burning Tar, 15 yd | 5400 fire per second, 45s | Him and his adds. **Never our vehicles.** |

Tar drops 9 yd **behind** the chopper, so it only lands in his path while he is behind us. The pool cannot be aimed at:
only **Mortar** and **Blue Pyrite** ignite it, incidentally. **Fire Cannon is physical, despite the name.**

## Boss mechanics

- **Flame Vents 62396 is a 10 s channel** every 20 s, 15000 a tick in a 500 yd radius, so it is not dodgeable.
  **Electroshock really interrupts it**, by a script hook, although he is `MECHANIC_INTERRUPT`-immune.
- **Ram, Electroshock and Sonic Horn are cones with two limits.** Reach: Electroshock 25 yd, Sonic Horn 35, **Ram 15**
  (its real range entry, not its 18 yd radius). Width, from the **live** `world.spell_cone` (the base SQL has no row and
  reads as "engine default"): both Rams 100°, Electroshock 60°, Sonic Horn 50°. All are narrower than
  `CastVehicleSpell`'s turn arc ([facing](../../engine/pitfalls.md#arc-and-geometry-defaults)), so **gate on both limits
  and turn the vehicle yourself**: ungated, 71 Electroshocks landed **one** and interrupted **0 of 40** channels.
- **Measure the cone the way the core does** (`InConeRange`): it adds only the target's size, while
  `IsWithinCombatRange` adds both reaches ([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)) and with his
  23.1 answers 25 yd out to 55.8.
- **One Electroshock per channel**: the first shot claims it, as ranking by energy alone re-elected every tick and four
  engines emptied 80 energy into one. A miss retries after 3 s: charging the 10 s cooldown left every engine out of step
  with the 20 s cycle. Ram keeps energy back for Electroshock and for the Steam Rush of a Pursued engine or the vent
  reserve. Only bot drivers are ranked: a player, driving or in a spare seat, could outrank them, and nobody shocked.
- **Pursued 62374** picks a random crewed siege engine or demolisher, never a chopper, every 31 s, and re-fires at once
  when he kills his victim. The aura lands on the ridden vehicle or its parent: check both.
- **Battering Ram 62376** is a **25 yd sphere centred on the pursued vehicle**; his facing is irrelevant. **Distance to
  the vehicle carrying the aura is the whole rule**: predicting the 31 s switch was where the false alarms came from.
  Each blast adds **+50% damage taken for 20 s** to everything within 20 yd, so only the first is cheap: 8 in 22 s ran
  27k up to 149k and took the hull.
- **With nobody holding the aura he rams his threat victim** (16 of one pull's 46 blasts), so that hull kites like a
  Pursued one (`fl.ramtarget`).
- **A Pursued siege engine outruns him if it starts at once**: Steam Rush makes ~9.3 yd/s against his 5.1-7.5. The kite
  goes `MOVEMENT_FORCED`, or the station walk in flight drives the hull at him for 3-7 s ([movement
  lock](../../engine/pitfalls.md#movement-that-silently-no-ops)). It is out of the vent election, or it turns to face
  him mid-escape. A Pursued demolisher runs 14 yd/s on its gunner's Increased Speed; read that off the aura, as a
  refused cast reads as success.
- **He accelerates all fight**, +5% every 15 s, from 5.0 to **10.0** yd/s against a flat 7.0 on a siege engine or
  demolisher and 14.0 on a chopper: he out-runs a siege engine after roughly two minutes.
- **His gate is live on `SPECIAL`**, which his engage sets and a wipe keeps, and the definition also runs between pulls
  anywhere in Ulduar: the raid boards and fights from vehicles before he engages. He never sets `IN_PROGRESS`, so only
  the encounter tick's `MarkPull` opens a RaidObs trace.
- **Resolve him through the instance script** (`Boss`): posts sit 98-188 yd away, past the sight-capped
  scan ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). That finds him anywhere in Ulduar, so **weapons
  take him only once he is in combat**, or every seat on the approach aims at him and shoots no trash.
- **`"attackers"` usually does not contain him, and may miss the trash**: a rider's threat goes to its vehicle. Weapons
  fall back to the nearest hostile **already in combat**, so a 70 yd gun never opens on a pack nobody pulled.
- **Missile Barrage 62400** (every 4 s) is the hull-loss floor, 18-46% of hull damage: nothing positional answers it.
- **Steam Rush** dashes ~35 yd along our own facing, so it only escapes when he is already behind us. It shares a 2 s
  GCD with Electroshock and Ram.
- **Shield Generator** absorbs 15 for 5 s: wired because it is free, not because it matters.

## The catapult cycle: his turrets and Systems Shutdown

- **Load into Catapult 64414** moves the gunner to demolisher seat 3. **Passenger Loaded 62340 then blocks Hurl Boulder
  and Hurl Pyrite Barrel**, so a gunner loads only when the throw can follow.
- **Throw Passenger 62324** breaks on movement and has no range limit; bots throw from 70 yd at most by choice. A
  landing within 20 yd of a free seat 33114 gives Hookshot Aura 62336: 5 s of immunity and a pull onto it. Aim at his
  centre, led by one cast time.
- **His seat** makes the rider immune to everything of his and the towers', and activates its own **Leviathan Defense
  Turret 33142** and its partner's: in 25-man a pair is one **side**, 10-man has one pair. A turret takes damage only
  from players on his seats, and is `NOT_SELECTABLE` until activated.
- **The 4th dead turret (10-man 2nd) casts Systems Shutdown 62475**: stunned 20 s, +50% damage taken, Gathering Speed
  removed, no Vents, Ram or Pursued (Missile Barrage still fires). 3 s in he ejects every rider; on expiry the turrets
  come back. The Overload Control Device 33143 is `NOT_SELECTABLE`, so nobody can click it instead.
- **A rider kills every activated turret from any seat, but a bot keeps a turn only through its seat offset**
  ([vehicles](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)). Without it riders dealt ~350/s at a turret
  beside or behind them against 3.3k/s ahead, and the fight stalled 3-14 min whenever only such turrets were left.
- **Hunters never ride**: a shot's minimum range is 5 yd and the rider's own pair of turrets sits inside it.

**User call**: riders kill all his turrets, are ranged DPS but no hunters, 2 at 25 and 1 at 10, thrown from up to 70 yd,
rotate by demolisher and load on about a full bar, or at once when a spare waits for the gun; ranged gunners are
ferried first; siege gunners help kill the adds, which the cannon takes before him.

What the bots do, each seat's job done by whoever sits there, human or bot:

- **A gunner loads** only as ranged DPS and under the **rider cap** (`ULDUAR_FL_RIDER_CAP_25` 2, `_10` 1, humans
  counted); the others stay on their guns for lifts and crates. **Riders rotate by demolisher**; 6 s out of turn a
  gunner loads anyway, so one that never loads cannot stall the wave.
- **It loads on a full bar**: without a spare its demolisher gets no crates while it is away (median 46 s) and sat dry
  for 93% of that after a load under 5 energy, 25% after one at 40 or more. So the next riders also take a crate that
  spills. Once a seat has waited 10 s, the turn alone decides. **At 25 it loads on any bar once a spare, bot or human,
  is in hopping range (10 yd) for that very gun**: the spare fetches the crates.
- **At 25 a spare takes the gun the moment its gunner is in the catapult.** Its chopper waits beside the next demolisher to
  throw, or goes to any gun that is free. No fixed pairs: whoever comes back from him is the next spare, so a death
  costs one spare. A human spare keeps his gun reserved for 5 s, then a bot may take it too.
- **A load must not race the gunner's own crate grab**: the landing crate then ejects the mechanic seat, and that
  demolisher has no gun for the rest of the pull (26 of 26 loads within 1 s of the grab, 0 of 27 after 1.5 s).
- **No load with another live demolisher within 4.5 yd**: the spell takes the nearest 33109, not its own, and 16 of 62
  went into the other one.
- **The driver throws any loaded passenger**, human too, never while Pursued, the ram target or he is shut down. A
  passenger caught by one of those clicks back onto its gun: held through the chase, the hull lacks Increased Speed.
  With a spare on that gun it stays in the catapult through a chase, or it would stand on foot in his way, and gets off
  for a shutdown, as a loaded catapult blocks the barrels; a chopper then fetches it.
- **A rider stays seated until he shuts down**, its Frost Nova, Blink, Disengage and charges blocked, as a mage Blinked
  off within 2-6 s of every landing. It leaves early only when **stranded** (its side's turrets dead, the other side's
  unactivated, the cap full), so the next throw can reach the other side. **Never while its Hookshot Aura 62336 lasts**:
  a fresh landing reads as stranded until then, and a bot that jumped was hooked back again and again.
- **Pickup and ferry**: a raider on foot gets the nearest chopper with a **bot** driver (a human isn't told to ferry:
  one bot sat 206 s in his rear seat), then a gunnerless demolisher, riders first, then hunters (pickups at 25 only). **A rider left
  without takes the gun of a non-ranged bot**, which steps off: such a gunner never loads and its demolisher's throws
  stop.
- **Making room**: a passenger dealt nothing gets off for a raider on foot, never for one of a lower tier, then comes
  last for pickups and never boards a gun held for someone else, **so a swap cannot chain or undo itself**. Only bots
  are told.
- **Shut down he can neither move nor ram**, so nothing kites, siege engines Ram without reserves and demolishers burst
  to 10. With one turret left and a rider aboard, siege turrets hold Fire Cannon at him below 100 energy, so the stun
  opens on a full bar.

## Vehicle spells that must be self-cast

`CanCastVehicleSpell` cannot vet Tar, Steam Rush, Speed Boost, Increased Speed and Shield Generator
([vehicles](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)): gate them on cooldown and power directly, and
**pass the vehicle base as their target**. `CastVehicleSpell` turns the vehicle to face any *other* target first, which
would aim Steam Rush straight at him and drop the tar on the wrong side.

## One action owns all movement

**`DriveVehicle` is the only thing that steers a vehicle**, hazard clearance included, since two owners of
one vehicle bounce. Precedence: kite when Pursued → clear a hard-mode hazard → back out of Battering Ram → hold for a
throw → ferry → pick up → corner post → hold station.

- **A branch with nothing left to do falls through; the action must not fail**, which would hand the tick to the on-foot
  rotation. `DriveTo` returns true only while travelling, so a failed move shows as a standing vehicle.
- **`DriveTo` re-issues only once the goal drifts 6 yd or the hull has stopped** ([spline
  restart](../../engine/raid-mechanics-lessons.md#vehicles-and-flight)), and re-faces only past ~6°: a `SetFacingTo` a
  tick jitters the hull and reads as moving. The 8 yd arrival deadband is loose on purpose: a tight one leaves a hull
  sliding; only a demolisher's stand stops within 3 yd, as it then stays put. So backing out of Battering Ram overshoots
  the sphere by twice that deadband.
- **The drive never waits out its own leg** ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). Equal
  legs replace each other, so anything that must commit latches it itself, in `FlameLeviathanMine`: the kite its node,
  `Dodge` its goal.

**Stations.** Siege engines and choppers hold his rear arc; the vent reserve's place is led along his heading, as the
hull arrives late, and swings toward the arena centre. One chopper runs *ahead* of him so its tar lands in his path.
Stand distances count from his combat reach (23.1).

**Demolishers stand still** (`TickStands`): following a point behind him cost 4.6 yd/s and 12% of their
time out of barrel reach. One leaves its place only when he, 2 s ahead of where he is, is past 58 or under 28 yd from
its centre, the place is a hazard, another standing one is within 8 yd, or it wants a crate and none lies in its
gunner's reach. It wants one at 25 energy or less, or to fill up before it throws its gunner.

- **It takes the nearest grid point** (8 yd steps, x 180-370, y -120-40, all on the floor) with him 34-50 yd off, clear
  of hazards and 11 yd from the others' goals; with a crate within 45 yd if it wants one, then with a clear way there,
  where such a point exists. The gap between leaving and taking limits is the hysteresis: without it the hull shuttles.
- **All five are dealt in one place, emptiest first**, or two take one spot, off the arena's own creature list: one
  bot's sight misses the fire at a far hull. A human's hull and a loaded one keep their place, and the others give way.
- **A burning patch counts 1 yd past its reach, the reticle that drops them 8 yd and where it will be for 2 s**: it runs
  8 yd/s against the hull's 7 and drove over every hull that saw it as one more patch. So a demolisher's hazard dodge
  leaves the Inferno alone until the hull burns; at 8 yd around every patch the dodge kept pushing it off good places.

**The `flame leviathan vehicle movement` rule** zeroes every other `MovementAction` on a vehicle but boarding and `leave
vehicle` (without them a hull-less bot never boards again and nobody gets out after the kill), and stays **inert until
he is engaged**, or the raid could never drive into the arena. **"Engaged" is his combat, not the rider's**
([pitfalls](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)): threat sits on the vehicle, so a bot far
enough out drops combat mid-pull and `follow` would take the wheel.

## The kite is a wall loop, not a corner run

`Ring()` in `FlameLeviathanKite.cpp`: eight nodes from the four `NPC_FREYA_WARD_TARGET` spawns, inset 15 yd off the
walls, corners chamfered.

- **A kite runs away from him**: it starts at the node whose leg turns furthest from his bearing. From the nearest node
  23-25% of kites ran toward him, at a median 3 blasts a kite against 0.
- **The direction is never reversed mid-kite but by a reroute**: a pull-wide latch sent a demolisher 134 yd up the wall
  into him.
- **The vehicle advances on approach at 30 yd, never on arrival**: that buried it in the corner while he cut the
  diagonal.

**The kite steers round the Inferno trail itself** (`Detour`), because it outranks the hazard dodge. It
detours under fire too, since a patch tick (median 113-127k) outweighs a blast (34-48k), but **inside his Ram cast range
only round fire the leg enters**: an 8 yd margin there took 62% of a pull's Ram hull damage. **Rejected**: holding
detours back for Ram's 20 s debuff, which left hulls burning with him out of range. Station, ferry and pickup legs
detour too, or they bounce off the hazard dodge.

- **A detour keeps its side of the trail.** Fanned afresh every tick, both sides clear at near-equal turns and trade
  places as the hull moves a yard: 40% of all drive legs turned back within 1 s. The side last taken ranks first, the
  other only when clearly tighter, and it lapses after 3 s or once the goal shifts.
- **A kite detour turns at most 90° off the leg**: the trail is a wall, and 45% of walled ticks found a clear detour
  only behind the hull, which then shuttled at tick rate. A leg walled ahead **reroutes** instead, to a node 90°+ off
  his bearing whose first 60 yd are clear, on its own 60 yd fire scan (the hazard scan stops at 45).

## Hard mode

At pull, and only then, `ActivateTowers()` adds one empower aura per surviving tower and schedules its ground event, so
a tower downed mid-fight changes nothing.

| Tower | Boss aura | Ground NPC | Hazard |
|---|---|---|---|
| Storm | 65076 | 33364 (8 spawn) | 8 marks at once in a 200x200 box, each firing 5-20 s later |
| Flame | 65075 | 33369 | Escort-path **moving** fire trail, drops fire every 2s |
| Frost | 65077 | 33108 (2 spawn) | Chases a random target, commits once it stops, strikes ~6 s later |
| Life | 64482 | 33367 (4 spawn) | Adds that live until killed: contain, not dodge |

Each aura is **+40% max health**, so four towers put him at **3.84x** his template pool: 268.9 M since
`DungeonScale.DisabledHealthID` exempted him from `mod-dungeon-scale`. **A pull carrying a one-frame health step is not
a damage baseline** ([the rescale](../../engine/pitfalls.md#configuration)).

**Mimiron's Inferno is a trail, not a circle.** 33369 drops a **33370** every 2 s, each burning **30 s**. Scan both
entries: with the trail unseen, standing in it took **61%** of every hull point the fleet lost, 51-54% of a hull per 5
s.

- **It reaches further than 9 yd**, by the hull's size ([persistent area
  auras](../../engine/raid-mechanics-lessons.md#range-and-reach)): a siege engine (7.7) burns out to **16.7 yd**, a
  chopper to 10.0.
- **`Dodge` steps to a point clear of *every* patch**, since straight out from the nearest lands in the next as
  often as it escapes, **and latches it while it stays clear**, or the dodge flips sides
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). The goal stays inside the kite ring's bounds:
  past them the wall stops the hull in the fire.

**The wards fire all pull, and the adds stay until killed.** One ward per arena corner from 30 s, then a wave every 32.4
s: **five Writhing Lashers**, plus a Ward of Life in one wave in six.

| Add | Entry | Health | AI |
|---|---|---|---|
| Writhing Lasher | 33387 | 190,260 (10-man 64,260) | melee + `Lash 65062` on its victim every 2 s |
| Ward of Life | 34275 | 504,000 (10-man 302,400) | same |

- Each add enters combat with every player within 250 yd **and their vehicle bases** at zero threat, so **the first hull
  to hit a fresh add holds it**, until 110% melee / 130% ranged.
- **They live only with world DB update `2026_09_10_03.sql` and core `4d4ae4f95`**
  ([pitfalls](../../engine/pitfalls.md#upstream-merges)): without them they vanish at full health within 3-10 s.
  `--adds` prints that diagnosis.
- **An add in a weapon's band outranks the boss**: their pools are a rounding error against his.

| Weapon | Damage | Range | Cost / cadence |
|---|---|---|---|
| Fire Cannon 62358 → 62357 | **76,000**, 20 yd sphere | 10-70 | 20 energy |
| Hurl Boulder 62306 → 62307 | **27,000**, 20 yd splash | 10-70 | free |
| Ram 62345 / 62308 | **22,500** / **19,000**, knocks back | 15 yd cone | 40 energy / free, 4 s cd |
| Mortar 62634 → 62635 | **11,100** + Flames 20,000, 11 yd | 0-50 | free, 1 s cd |
| Sonic Horn 62974 | **6,300** | 35 yd cone | 20 energy |

- **`BestAdd` ranks by neighbours inside the weapon's own splash and skips an add a posted engine holds**,
  unless the shooter rides that hull: a 76k hit from elsewhere passes the 130% switch and drags the add out of the
  corner. The claim lapses where the holder has no shot, inside Fire Cannon's floor and outside Ram's cone.

**Corner containment: one siege engine per corner, never all of them.** Each parks 12 yd in from its corner, takes
threat, Rams the adds back in and cannons them there, as an add meleeing the hull is inside Fire Cannon's 10 yd minimum.
A wave takes 13 single-target shots, 20 with a Ward of Life, against ~16 a turret sustains per wave plus its bank; one
splash on a clump of five clears them in 3.

- **Slots are latched by guid once per pull**: ranking the live ones renumbered everyone below a loss. A dead hull
  leaves its corner unmanned; a replacement engine gets a slot behind the originals.
- **Posting starts at engage**, gated on aura 64482: gated on the first add seen, engines stood 12-27 s of driving away.
  The corner drive stays below the `MOVEMENT_FORCED` Fury dodge.
- **No reachability gate**: he came within 40 yd of any post for 0-1.7% of a pull.
- **A post turns onto an add inside Ram's reach** and faces the corner only while it has nothing to shoot. Locked to the
  corner, 71.7% of held frames had neither gun bearing. `HoldStation` too faces what the cast node is about to shoot,
  but **never for the tar lead or the vent reserve**, which keeps facing him. Each cast node picks one shot a tick:
  falling back to him mid-turn leaves the hull facing neither.

**The vent reserve never posts** (`fl.reserve`), as Electroshock is a 25 yd cone and posting every engine leaves Flame
Vents running. It is the usable, non-Pursued engine nearest him, **kept until it freezes, dies or is Pursued**:
re-electing each scan would drag a posted engine in and out.

- **It Steam Rushes only 2-5 s before a channel or into a running one**: he drives 38-93 yd per channel, so the station
  does not keep it in reach, but the rush is its only escape once Pursued. Never into the Ram sphere or across fire.
- **Between channels it waits outside Battering Ram's reach** (53.8 yd from his centre; Ram 45.8, Electroshock 48.1) and
  closes 2 s before one: at the siege station it lost a median ~50 pts in 8 Pursued spans. It stops before turning:
  driving past him it never fired.
- **It is also the only interrupter.** Inside the vent window it dodges a Hammer mark on the strict circle, to a point
  that keeps him in cone range, and holds the rush while a dodge is due. Eight marks live 24 s, so with the 8 yd warning
  a hull near him is almost always inside one. **Hammer marks only**, never the Inferno ([warning
  bands](../../engine/pitfalls.md#movement-that-silently-no-ops)).

**Hodir's Fury commits only on a stopped target.** The reticle follows a random target at **12 yd/s** and chases a
moving one indefinitely. On commit it stuns itself; `62297` lands ~6 s later in 10 yd: a **60 s stun** no dispel,
trinket or mechanic-clear touches.

- **So only a stunned reticle is dangerous** (`fl.fury`, armed 6.5 s): 88-89% of the time hulls spent near one, it could
  not strike. One first seen already stunned counts as fresh: dodging a spent one costs a short drive, standing under a
  live one a minute.
- **Stations fan out along an arc, 12 yd apart**, so one strike costs one vehicle: one point per class put six bots
  under one strike. A frozen vehicle keeps its slot, as renumbering would swing the whole fan, but hands back the
  tar-lead and vent-interrupt roles.
- **Fire frees a frozen vehicle, and the demolisher already carries it**: Hurl Boulder's and Mortar's Flames remove
  62297 by `spell_linked_spell` ([why the DBC hides it](../../engine/pitfalls.md#arc-and-geometry-defaults)). **Aim
  either one at the frozen ally**: both are free, their damage is enemy-only, and freeing outranks damage. Boulder has a
  10 yd minimum, so the gunner's Mortar covers its own frozen demolisher.
- **Never ask a rider whether it can move**: `IsCrewUsable` tests `UNIT_STATE_STUNNED` on the rider and the
  full `UNIT_STATE_NOT_MOVE` only on the hull ([why](../../engine/pitfalls.md#role-and-index-traps)).

**Each hazard has its own reach**: Fury (10 yd) and Hammer (7) are flat from the hull's centre, Inferno adds both sizes.
The scan warns 8 yd outside it and `Dodge` steps to reach + 16: **keep the margin under that step**, so a hull
handed over always has ground to make up.

**Thorim's Hammer** deals full damage inside 7 yd and `base / max(dist - 6, 1)` outside, so every strike hits every hull
on the map: a median 4.1k tail, near 150k direct. The circle is worth dodging; the tail is a floor, not a missed dodge.

## The trace

`tools/botobs/bosses/flame_leviathan.py --help` lists the views.

| Topic | `fl.` keys |
|---|---|
| Drive | `drive` (**the only one that says what a hull did**; `kite:turn` the stop to throw), `station` and `corner` (an assignment), `rush`, `speed`, `frozen`, `stand` (why a demolisher left its place: `far`, `near`, `hazard`, `crowd`, `crate`, else `hold`), `fury`, `pursued` (up to ~4 s after the aura), `ramtarget` |
| Vents | `reserve`, `interrupter`, `vent` (`hit` / `miss`) |
| Pyrite | `pyrite` (stacks), `barrel` (`burst`, `refresh`, `hold`, `dry` no energy, `fail` the core refused, `not boss`), `pass` (`<stacks> <ms left> <yd>`, then `turn` if it turned for it), `crate`, `lift` (`<guid> <x> <y>`) |
| Catapult | `seat` (4 gunner, 5 catapult, 6 his seat, 8 chopper passenger, 9 on foot, 0 dead; humans too), `load`, `claim`, `slots`, `origin`, `throw`, `unload`, `turrets` (bitmask), `shutdown`, `jump` (a rider leaving on its own; 6 → 9 without it is his eject) |
| Rides | `pickup`, `ferry`, `drop`, `yield`, `regun`, `heal`, `gunseat` (`0` nobody on the gun, up to `7bb049ffc` the gunner while he sits in the catapult; the demolisher's own guid when it lost the seat) |

- A rider is not at its hull's coordinates, so the reader matches crews by proximity. No vehicle spell shows in the
  snapshot cast column.
- **`fl.pyrite` writes nothing while the driver kites or dodges**: count a stack off the barrels that landed (`dmg`
  62489), as `--passing` does. Fire Cannon lands as 62357, Blue Pyrite ticks as 68605.
- **A full Flame Vents channel is 11 `63847` ticks**; fewer is an interrupt.
- `--stands` scores a pull on stacks, places, driving, empty guns, loads and stuns; its stacks count all five demolishers for
  the whole pull, so they read lower than `--energy`'s.
- `--hulls` attributes hull loss by position, so its figures are shares.

## Known gaps

- **The riders' cost is open**: whether the stun pays for the lost Mortar, crate grabs and Increased Speed. Pursued with
  its gunner on his seat, a 25-man demolisher lost a median 35 health points a span, against 8 with it on its gun.
- **Nothing picks the landing seat**: the hookshot takes the free one nearest the passenger in flight. Two riders on one
  side activate only its pair, so one must leave stranded first.
- **A crewless bot walks to its pickup** under Missile Barrage and Flame Vents. With every rear seat full it gets none.
- **Most stacks still run out**: 10.3 of 5 or more a pull at 25, 6.0 of them neither kiting nor dodging, cause unread.
- No chopper pyrite ferry, the retail supply line `spell_vehicle_grab_pyrite` supports.
- More `late` stack losses in `--pyrite` mean `ULDUAR_FL_PYRITE_REFRESH_SLACK_MS` (2 s) runs short.
- **A demolisher driven by a human gets no advice where to stand**, and a human gunner is never the next to throw, so no
  spare waits beside him: one comes only once he has loaded himself.
- **A Pursued demolisher kites past barrel range**, 88-112 yd, and drops its 10 stacks; in one wipe that drained the
  fleet before 1:30. Spending the speed only to open the gap would keep it under 70.
- **Caught on speed late**: by 2:50 a Pursued siege engine took a blast every 2 s, and Steam Rush buys ~5 s of 15.
- **A siege engine at station starts every Pursued span inside Ram's cast range** (58-81 pts lost); only the reserve
  holds outside it. **On its corner post it starts boxed in**: every exit crosses his front, and the gap once went 62 →
  2 yd in 9 s. If a working rush does not clear it, the kite needs its own way out of a corner.
- **Unverified in the field**: the Flames thaw; trash on the approach (check that the fleet shoots the Defenders and
  Colossi); `Engaged`'s fallback to the rider's combat while he is attackable but not fighting; what the
  tar lead is worth; the mechanic seat's own +25 a crate (read off the DBC); the latched hazard dodge, whose goal must
  drop as the trail slides. Tar is never ignited deliberately.
- **One engine per corner is unproven against five lashers**, which Lash the hull together. If most manned waves in
  `--corners` outlive the next, change the containment rule.
- **Watch**: parked vehicles let a reticle commit more often (`--fury` must keep catching no hull); siege engines boxed
  out by the Inferno may drop the interrupt; the kite ring passes ~28 yd from each post, inside Ram's sphere; an add
  against the wall may land inside Fire Cannon's minimum; two adds on opposite sides could leave a post facing neither;
  adds leaving manned posts mean the claim lapses too easily; a detour's held side may take the long way round a trail
  end; a reserve on the strict Hammer circle can take a direct hit; centre-side demolishers may meet more Inferno, adds
  and Ram.

## Test runs

Scenario `uld-leviathan` ([raid test runs](../../systems/raid-test-runs.md)): every pull is a repeat pull. DC sets him
`SPECIAL`, so he is attackable with no intro. The raid boards from (108.0, −37.0, 409.8), in sight of all ten driver
slots: from the drop only choppers were, and no bot takes a chopper until every siege engine and demolisher has a
driver. DC then moves the vehicles inside the Shield Wall at x 148.2 and pulls. No trash, and the pick needs no class.
**User call**: test-run bots follow no master (`follow` does nothing on a crewed bot anyway).

**Done** with hard mode as all four towers, read off his max health (268.9M at 25, 88.4M at 10; the report's hard-mode
column stays empty), and again after the user's manual-raid notes: riders rotated by demolisher, detours keeping their
side, pickups only by a bot's chopper.

| Build | Result |
|---|---|
| `9aed8c1b4`, 25-man | the pyrite baseline: 30 of 30, mean 5:34, 1.27 hulls lost, `dry` 36%, 4.7 stacks, 16 crates a minute, first shutdown 0:49 |
| `9c5770c57`, 25-man | crates where they fit, full bar before a load, burst to 10: 30 of 30, mean 4:33, 0.73 hulls lost |
| `f43c5bc90`, 25-man | refresh in passing: 30 of 30, mean 4:33, 0.77 hulls lost |
| `f43c5bc90`, 10-man | 29 of 38, clean 7/8/6 of 10 |
| `7bb049ffc`, 25-man | the baseline before the stands and the spares: 30 of 30, mean 4:33, `--stands` 5.4 stacks, 1.7 guns empty, 0.87 vehicles lost |
| `b2819878e`, 25-man | stands and spares: 30 of 30, median 3:29, 6.9 stacks, 0.26 guns empty, 0.27 vehicles lost |
| `38b8f5668`, 25-man | the same play: 30 of 30, median 3:29, 7.0 stacks, 0.23 guns empty, 0.23 vehicles lost |

**Open:**

- **Unmeasured**: the stands at 10 (4:54 to 4:38 in a replay of 38 pulls of `f43c5bc90`), and at 25 the turn in a chase
  (3 s in a replay of the 30 pulls of `38b8f5668`) and loading beside a spare (under 1 s: a spare is seldom there
  before the bar is full). The turn is off at 10.
- **The fuel rules are short of their marks**: `dry` 20% (under 15), 5.8 stacks (6.5), 11.4 crates a minute (15), 47
  cannon hits a minute on him (60). A first shutdown much past 0:49 means loads wait too long: shorten
  `ULDUAR_FL_CATAPULT_FUEL_WAIT_MS`.
- **Barrels thrown in passing gain nothing yet**: 2.7 a pull land, but 6.7 stacks are lost kiting or dodging (5.6
  before, wanted under 4.7). Take it out if hulls lost pass 1.27.
- Siege gunners off the lifts is unmeasured. Too few crates: they shoot again, only while no crate lies in the arena.
- The same demolisher loads again the next wave in 32% of waves (aimed at near 0), cause unread.
- **A 10-man pull is a race** that a demolisher out of the cycle (dead early, starved, without a gun) loses; every wipe
  lost all six hulls. **Lash on foot kills most**, bots whose hull died once the choppers are gone or full, then the
  Inferno. 63 vent channels ran full in 27 pulls with the reserve 50-180 yd out.
- Throw misses: 41 of 162 at 10, 49 of 292 at 25, 9 of 12 at a standing boss.

## What it costs

- `"nearest npcs"` (~36 µs, the fight's dearest) and `"possible targets"` (~19 µs) are recomputed on every read, so
  **read them through `NearestNpcs` and `PossibleTargets`**: one list per bot and world tick, dropped as the tick
  starts. They keep guids, so `Listed` looks up each unit again, only where the guid's entry fits.
