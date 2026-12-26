# Sartharion (Obsidian Sanctum, map 615)

The raid's one boss, with every drake still alive at his pull joining as an add. Raid index, naming
contract, spell ids by size and the drake abilities: [README.md](README.md); drakes killed alone
first: [drakes.md](drakes.md). Verified against
`src/server/scripts/Northrend/ChamberOfAspects/ObsidianSanctum/`, `acore_world` and the DBC reference
CSVs in `modules/mod-spell-tweaks/data/dbc-reference/`.

The strategy targets the 3-drake kill and degrades to 0/1/2-drake without special-casing. Every node
sits in `Sartharion/SartharionDefinition.cpp`, behind his encounter gate, which is open only while
his boss state is `IN_PROGRESS`: nothing of his runs before the pull. The opener and the burst window
are raid-wide ([README.md](README.md#code-layout)).

## Mechanics

The same at 10 and 25 but for damage and the remapped ids. A timer is first cast, then repeat.

| Ability | Id | Timer | Reach | Guide | Bot |
|---|---|---|---|---|---|
| Flame Breath | 56908 / 58956 | 6 s, 10 s | front 82°, 60 yd | only the main tank in front | [south drag](#only-the-main-tank-ever-touches-sartharion), raid line east of him |
| Tail Lash | 56910 / 58957 | 11 s, 18 s | rear 82°, 30 yd, stun | never behind | melee on his north flank |
| Cleave | 56909 | 7 s, 10 s | his victim and the 9 nearest within 10 yd of it, his front half | stand beside him | only the main tank in front |
| Pyrobuffet | 56916, pulsing 57557 | engage, 8 s | map-wide outside a Range Marker | stay on the platform | [every destination inside a marker](#pyrobuffet--the-raid-is-only-ever-safe-inside-a-range-marker) |
| Flame Tsunami | 57491, aura 57492, npc 30616 | 20 s, 25 s | 8.5 yd band, −50% speed 10 s | stand between waves | [two corridors, Y-only dodge](#flame-tsunami--the-two-patterns-are-anti-phased) |
| Molten Fury | 60430 | each tsunami tick | Lava Blazes in 6 yd | keep blazes out, Tranquilizing Shot | [hunters dispel, spread](#molten-fury--why-hunters-matter-here) |
| Lava Blaze | npc 30643 via 57572 | 15 s, 25 s; 1.4-2 s under 10% | random player | off-tank picks up, DPS kill | off-tank taunts at range, [ranged kill the loose ones once no drake lives](#once-no-drake-lives) |
| Berserk | 61632 | 30% health, once | +500% damage | the guide says 35% with a drake alive; the script casts it at 30% always | burst backstop |
| Will of Sartharion | 61254 | engage, a drake alive | +25% health, boss and drakes | — | — |
| Twilight Revenge | 60639 | each drake death | +25% physical damage and attack speed, stacks | save cooldowns for after the last drake | main tank cooldowns under 25% only |
| Power of Tenebron / Shadron / Vesperon | 61248 / 58105 / 61251 | engage, until that drake dies | +100% shadow taken / +100% fire taken / −25% health | kill order | kill order |
| Drake calls | Tenebron, Shadron, Vesperon | 20 s, 60 s, 120 s | land on the platform | off-tank, faced away | [Drakes](#drakes) |
| Gift of Twilight | 58766, Acolyte of Shadron | 15 s after Shadron lands, again 30 s after the acolyte dies | Sartharion immune to all schools, +50% fire | kill Shadron | [finish him under it, at 10 the realm squad](#twilight-realm), [burst only into a landed drake](#burst-gating), main tank cooldown at each wave, never his held one |
| Twilight Torment | 58835, Acolyte of Vesperon | 30 s after Vesperon lands, same re-arm | map-wide +75% shadow and fire taken, 1712 per damaging hit | kill the acolyte in the portal | finish a low Vesperon, else realm squad, main tank cooldown at each wave |
| Twilight Eggs | npc 30882, whelps 30890 (Fade Armor 60708) | 15 s after Tenebron lands, then 60 s; hatch 25 s later | whelps come out in phase 1 | ignore the portal, kill the whelps | eggs skipped, off-tank takes the whelps |

The 15-minute berserk never fires ([Pyrobuffet](#pyrobuffet--the-raid-is-only-ever-safe-inside-a-range-marker)).

## Geometry

Sartharion home `(3246.57, 551.263, 58.62)`. The raid enters from the **south**, teleporting in at
`(3228.58, 385.86)` (`areatrigger_teleport` 5243) and walking north onto the platform. Every slot in
the line is measured east of that X; the main tank drags Sartharion south onto it. Safe to drag: `Creature::_IsTargetAcceptable` returns early on
`GetMap()->IsDungeon()` before any home-distance check and Sartharion sets no boundary, so there is
no leash.

Landing spots: Tenebron `(3249.75, 566.95)`, Shadron `(3230.50, 533.00)`, Vesperon
`(3269.71, 532.79)`. **All three sit inside a lethal tsunami band under both wave patterns**, so no
one may camp one while a wave is airborne.

**The walkable floor is smaller than the room and its east edge moves with Y.** Read off the map 615
Detour navmesh (`dtPoly.areaAndtype & 0x3f` is 1 ground, 2 magma; recast `(x,y,z)` is wow `(y,z,x)`):
floor **X 3219.5–3274.5, Y 486–574**, z 58.0–59.6 over a magma surface at 57.08. East edge by Y:
3267.5 at 511.5, 3274.5 at 528.5, 3273 at 535.5, 3272 at 552.5. Re-probe with navprobe
([../../engine/pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)).

Two boxes, different jobs. **Destinations** clamp to the floor first, then inside a Range Marker
(`Clamped`). The floor clamp is **banded**, because one rectangle either admits lava or
gives away the east end; each band was swept at 0.5 yd and is 100% ground:

| Y | X |
|---|---|
| 487–492 | 3220–3231 |
| 492–496 | 3220–3242 |
| 496–504 | 3220–3250, the main tank's drag lane |
| 504–520 | 3220–3266, the main tank's left hold |
| 520–566 | 3227–**3268**: corridors, drake spots, off-tank |
| 566–569 | 3227–3266 |

The west edge runs out to 3219.75 from Y 490 north, so the southern bands start at 3220: the tank's
right hold needs that yard. The floor clamp doubles as the freeze guard: with movement suppression
live, an off-navmesh `MoveTo` strands a bot for the fight. **Targets** use the looser `InsideRoom` box
`X 3208–3286, Y 474–591, Z ≤ 65`, so a Lava Blaze on the rim still counts while the drake perches do
not.

**The two boxes leave an 18 yd band of lava that reads as "inside the room"** (`ROOM_MAX_X` 3286
against a platform ending at 3268), so clamping every destination never caught a bot standing out
there. `OffThePlatform` (`OFF_PLATFORM_MARGIN` 1.0, opened by a yard so arrival tolerances do not
trip it) sits beside the room test, with the main tank exempt until the drag latches: his drag corner
is a hand-measured point 1.74 yd south of `PLATFORM_MIN_Y`.

## Pyrobuffet — the raid is only ever safe inside a Range Marker

Sartharion self-casts 56916 at engage, pulsing 57557 map-wide every 8 s: ~4000 fire plus a stacking
60 s +1000 fire-taken debuff. The **only** exemption is `ExcludeTargetAuraSpell = 56911` ("Range
Marker"), a 40 yd friendly area aura on two Safe Area triggers (NPC 30494) at `(3244.14, 512.60)` and
`(3242.84, 553.98)`. Anything outside both circles bleeds all fight.

The 15-minute despawn that would remove the triggers is scheduled into `extraEvents` but handled in
the `events` switch, so it is silently swallowed and the circles persist. The same swallow kills the
15-minute berserk — **there is no hard enrage to race**, which is what makes holding cooldowns safe.

The marker clamp pulls along **X only**, onto the chord the circle cuts at the current Y, to
`RANGE_MARKER_SAFE_RADIUS` (36 yd) of the marker whose chord is wider there (on the corridor holds
always the northern one). Y is the axis a tsunami kills on and must survive the clamp. Radial
fallback only when no X on that line is covered.

## Flame Tsunami — the two patterns are anti-phased

Creature 30616, side randomised per wave. Left spawns X 3211 travelling +X, right X 3286 travelling
−X. Lethal half-width **8.5 yd** (spell 57491 radius 7.0 + the player's 1.5 combat reach; the caster's
reach is not added).

| Wave | Spawn Y offsets | Danger bands | Gaps |
|---|---|---|---|
| Left | 476,484,492 \| 524,532,540 \| 572,580,588 | 467.5–500.5, 515.5–548.5, 563.5–596.5 | **500.5–515.5**, **548.5–563.5** |
| Right | 500,508,516 \| 548,556,564 | 491.5–524.5, 539.5–572.5 | 480–491.5, **524.5–539.5**, 572.5–588 |

**Each wave's gap centres are the other wave's band centres — no position survives both.** Bots react
per wave, and dodging is Y-only: a band sweeps the whole X range at up to 15 yd/s, outrunning a bot's 7.

The raid holds **two** corridors (see below). The tank pair carries its own X as well as a Y:

| Group | Left wave | Right wave |
|---|---|---|
| **Tank** | **`(3221.3743, 513.0)`** (gap 500.5–515.5, on the southern Safe Area trigger) | **`(3220.0706, 490.0)`** (gap 480–491.5) |
| **Melee** | tank's, 513.0 | **raid's, 535.5** — they give this one up, see below |
| **Raid** | **551** (gap 548.5–563.5) | **535.5** (gap 524.5–539.5) |

The whole arrival disc must clear 8.5 yd, not just the hold, so neither tank hold is its in-game
reading. The right one read 490.581, 0.92 yd of headroom in a 5 yd band (floor 486.5, threshold
491.5); 490.0 buys the yard back. The left one read 511.089 and moved north into heal range between
waves, capped at 513.5 by melee sharing it on the raid's 2.0 yd tolerance (514.5 is all his own would ask
for). Clearance to the nearest line, hold / worst case over the arrival disc: tank left 513.0 is 11.00
/ 10.00 off 524, tank right 490.0 is 10.00 / 9.00 off 500, raid home 535.5 is 12.50 / 10.50 off 548,
raid left 551.0 is 11.00 / 9.00 off 540. The raid's right hold can't move south, because every yard
south costs a yard of the 1.2 yd it clears Tail Lash by; the left one is capped by the wave. `TANK_ARRIVAL_TOLERANCE`
is **1.0** against 2.0 for the raid line — anything looser lets a bot "arrive" inside a band.

Corridors are **home-and-away, not sticky**: each group idles on the hold that is safe under one
pattern and moves only for the other. Waves cover ~11 s of every 25. A bot already clear of the live
pattern stays put, so the holds are the fallback, not the only safe ground: the off-tank's drake
spots and melee behind a drake clear some lines outright, and a 28 yd walk to a lane no safer costs
the trip twice.

Timing: first summon at +20 s, then every 25 s. Damage aura up at +3.6 s, down at +11 s, despawn
+13.5 s. Reaction window is 3.6 s plus travel — worst case 4.69 s at the east end of the line.

- **Detect on the creature spawning, never on the damage aura**, which appears at +3.6 s and spends
  the whole window.
- Spell 57491 effect 3 is `MOD_DECREASE_SPEED −50%` for 10 s, so a bot that grazes one wave **cannot
  clear the next**. Failure compounds; the first dodge has to be reliable.
- Wave side is read off the tsunami's Y. The two offset sets are disjoint whole numbers and Y never
  changes in flight, so the truncating integer compare is exact for the wave's whole life.
- Suppression lifts per bot once a wave has swept past its X, **or** once the wave is spent. A spent
  wave is scale 0.1 against 1.0 live (`EVENT_SARTHARION_FINISH_LAVA` shrinks it), so
  `GetObjectScale() < 0.5` is the second release test. It is needed because a right wave stops at
  X 3211 while the tank stands at 3220.07, clearing "swept past" by only 0.57 yd. Releasing on either
  test rather than on the 13.5 s despawn saves 2.85 s per wave for the tank and 5.5 s for the raid.
  Across the 16 yd raid band bots release up to ~1.5 s apart, which is safe: the release means the
  wave has passed that bot, and the walk home only changes Y.

## Molten Fury — why hunters matter here

The tsunami damage aura 57492 has a second periodic effect pulsing **60430 Molten Fury** every 800 ms
in **6 yd**: `DispelType 9 = DISPEL_ENRAGE`, +200% health, +100% damage, 30 s. It targets through
`TARGET_UNIT_SRC_AREA_ENTRY`, and a `conditions` row (13/7/60430) pins it to living Lava Blazes
(30643), so a wave sweeping a drake or Sartharion never enrages them.

Tranquilizing Shot 19801: two `SPELL_EFFECT_DISPEL` effects (MiscValue 9 enrage, 1 magic), 8 s
cooldown, 35 yd. Targets are assigned by hunter index modulo the enraged list so several hunters
spread instead of stacking dispels (the list is sorted so every hunter builds the same one). The
trigger is encounter-gated ahead of its 35 yd sweep: ungated, every hunter swept every tick anywhere
on map 615, trash and pre-pull included.

## Drakes

| Drake | Entry N/H | Called at | Held at |
|---|---|---|---|
| Tenebron | 30452 / 31534 | 20 s | `(3266.0, 561.0)` |
| Shadron | 30451 / 31520 | 60 s | `(3228.9385, 534.65955)`, with one off-tank `(3266.0, 556.0)` |
| Vesperon | 30449 / 31535 | 120 s | `(3266.0, 556.0)` |

**Each drake is held on its own measured spot** — no shared pile. Assignment walks
the drakes **newest first**, because reverse call order is landing recency and the drake that just
touched down is the one with nobody on it. Vesperon is held **north of his landing**, so his breath
stops pointing down the raid line: level with his touchdown is only west of it, straight down the
line, whose east end is 9.5 yd away. From the north he settles around (3267, 549) facing up the empty
rim, 17 yd from the raid's home hold (outside the 15 yd breath), its left-wave hold 71° off his
facing. **Tenebron is held 17 yd east of his landing**, 9 yd past the raid line's east end: a spot on
the line's X (the old `(3249.85, 563.38)`) cleared neither pattern, so every wave parked the
off-tank and Tenebron among the ranged and healers, and his first breath hit the raid nearly every
pull.

Each spot's Y against the lines (8.5 yd kill half-width plus the 2 yd off-tank tolerance), to the
left line / the right one: Tenebron 561.000 is 11.00 / 3.00 off 572 / 564, Shadron 534.660 is
2.66 / 13.34 off 532 / 548, Vesperon 556.000 is 16.00 / 8.00 off 572 / 564. No spot is safe under
**both** wave patterns, so a live wave takes the raid corridor Y and keeps X: Shadron's spot clears
every right line, Tenebron's and Vesperon's every left one. Under a right wave both east spots walk
to `(3266, 535.5)`, Tenebron's 21.5 yd out of the band, and the wave reaches X 3266 4.7 s after its
summon; with Tenebron following from the north, his breath points south, away from the line.

The drakes are **boss-flagged**: `instance_encounters` credit rows for 30452/30451/30449 make
`ObjectMgr` OR in `CREATURE_FLAG_EXTRA_DUNGEON_BOSS`, and the heroic entries carry `type_flags 108`
(`CREATURE_TYPE_FLAG_BOSS_MOB`) instead. So the shared burst gate applies to them, which is why it
had to learn about off-tanks — see
[../../systems/consumables-and-burst.md](../../systems/consumables-and-burst.md).

Kill order is landing order. Drakes are `UNIT_FLAG_NOT_SELECTABLE` while airborne, so
`"possible targets"` never sees them and the 100 yd sight cap is too short anyway: each drake is read
from the instance's object data (`GetGuidData`), within 200 yd and in the bot's phase.

**Shadron is "gone" when his own slot holds no living creature**, read without a phase test. A bot in
the realm sees neither him nor Power of Shadron 58105 (its area aura picks targets with a
phase-filtered search), so a test on either made a shifted bot read him as dead and latch a window
minutes early. The burst latch is also only updated from bots on the platform.

**A perched drake is selectable.** `Reset()` clears the flag; only `EVENT_DRAGON_START_PATROL` sets
it, 500 ms after Sartharion's `JustEngagedWith` fires `ACTION_START_PATROL`. For that half second all
three are alive and targetable on spawns **off the arena** — Tenebron `(3239.07, 657.24, 86.88)`,
Vesperon `(3145.68, 520.71, 89.70)`, Shadron `(3363.06, 525.28, 98.36)` — which sent every DPS bot
and the off-tank running at a perch, out of combat and into `MoveRandomAction`. Hence `InsideRoom` on
every target search.

**Inbound is read off the drake's spline, not off distance or speed.** Called, a drake stops its patrol,
glides 4 s later at 15 yd/s to 1 yd over its landing (`POINT_LANDING_APPROACH`) and drops onto it, so
it lands about 10 s after the call. An airborne drake whose spline ends within 2.5 yd of its landing is
coming down, and the spline's time left is its ETA; no patrol point is within 39 yd of its landing.
Distance alone reports a 3 s ETA minutes early, every time a patrol waypoint passes near a landing spot,
and the glide sets no `MOVE_FLIGHT` rate: the old test on it never passed once the core's new flight
came in.

**A drake that ends up in Sartharion's front goes back** (`sartharion.haul`): one on the off-tank within 41°
of his resting facing sends the off-tank to Shadron's pickup spot (3259, 551.5) until it is past 49°. Shadron
in his place stands about 48° off, 42° at the least. Meanwhile melee never follow a drake in there
(`sartharion drake front hold`, `DrakeRear`): no reach or charge at one whose near side is within 43° of
his facing, and whoever stands there walks out.

## The encounter clock starts with his boss state

`OsBossNear` resolves him from zone-in, since the entrance sits 166 yd from his spawn, inside its
200 yd reach ([../../engine/pitfalls.md](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)).
A clock stamped on first sight started then: the drag always timed out, the redirect pull window was
already expired, and the portal squad was picked over whoever was on the map. So the state is written
only by the tick, which runs while his boss state is `IN_PROGRESS`: the first tick stamps the clock and
elects the portal squad, and the fight-end reset clears it at a wipe or kill. A reader gets no state
outside that window or once no tick has refreshed it for 1 s.

## The raid splits across two corridors

Effective config: **`HealDistance` 38.5, `SpellDistance` 28.5** (`playerbots.conf.dist`, no `AC_`
override).

`FindCorridor` knows **three** groups:

- healers and ranged → `Raid`, always. Walking to Sartharion is a 41 yd trip that ends in his Flame
  Breath, cast every 10 s — so they never do it, and `VetoBossReach` zeroes every
  generic mover whose target is the boss for them and the off-tank (the pull leaves the boss as his
  current target before the strategy is live).
- everyone shifted → `Raid`: the other splits are about his cones, and none exist in phase 16.
- main tank → `Tank`, all fight.
- melee whose victim is Sartharion, and every melee damage dealer [once no drake
  lives](#once-no-drake-lives) → `Melee`, their own profile.
- everyone else, the off-tank included → `Raid`. He is locked off the boss all fight, so he never
  qualifies for `Melee`.

**`Melee` keeps the tank's lane except under a right wave, where it takes the raid's.** Below Y 492
the platform is 11 yd wide, so the clamp would put them 39.5° off his facing — inside a 98° Flame
Breath — with the healers 46 yd away. The 524.5–539.5 band is no better, since everything in it
inside his 20.83 yd melee range is also inside a 30 yd Tail Lash. So melee give the right wave up: it
costs them the ~10 s from its summon until it has passed them and they are back in reach.

With no wave in the air the tank idles left and the raid idles right.

**There is no convergence latch.** The main tank keeps his own pair all fight. Walking the boss up to
the raid line would turn him and put that line inside his 60 yd frontal cone, which costs more than
the range it buys.

**The main tank is healable between waves** — 35.3 yd against `HealDistance` 38.5 — and a wave
splits him from the raid (46.7 yd left, 53.7 yd right); his deaths cluster there, and the raid dies
once he does.

**Under a left wave two healers take his gap instead** (`TankGapStand`, corridor note `gap`): bot
healers on the platform, those outside the portal squad first, then by guid, always leaving one
healer with the raid and the off-tank. A player's healer counts as that one, or fills a slot while
standing in the gap. Each takes the first of X 3245 / 3240 / 3250 by Y 508 / 512 / 504 outside
both his cones (`InSartharionCone`; he does not always settle facing his left hold), 19-29 yd from
it; one already standing in that box stays. From the home hold that is 20 yd out of the band, against
about 6 s before the wave reaches X 3240-3250. Nobody walks back through the band: only a healer
still on the home hold (Y ≤ 537.5) turns south, and one past its middle line (Y < 532) keeps going
even unassigned or with every spot in a cone. No spot that reaches his right hold clears both his
cones by their margin, so **right waves stay split** ([open gap](#known-open-gaps)); he spends a
button only on a wave under Gift of Twilight or Twilight Torment
([below](#only-the-main-tank-ever-touches-sartharion)).

**The holy paladin keeps Beacon of Light on the main tank** (`sartharion beacon`): it copies every
heal he lands within 60 yd of its holder, and the raid line is 54 yd from the right hold. The first
living holy paladin bot by guid holds it, recasting under 15 s left (`BEACON_REFRESH_MS`); the
generic choice (`PaladinTankToBeaconValue`, the lowest tank inside `HealDistance`, so the off-tank)
is blocked for him, in the realm too, while the main tank lives. Sacred Shield stays on that choice.
Phase 16 hides his heals from its holder, so he [stays out of the realm](#twilight-realm).

**The other healer bots put their HoTs on him before each wave** (`sartharion wave hot`). A right wave
takes him out of their 40 yd from 1.8 s after its summon to 10.9 s, and the summon is the first sign of
its side, so they start before every wave, on the tick's clock (`UpdateWaveClock`: 20 s after the
pull, then 25 s after the last summon seen). Each HoT goes up as late as still carries it through:
Regrowth 7 s ahead, Rejuvenation and Earth Shield 6, Renew and Riptide 4, Lifebloom 1.5, Prayer of
Mending 1 (the next hit spends it), Wild Growth only under a right wave. A right summon keeps the window
open while he is in reach, a left one shuts it. A healer recasts its own HoT only if it would end within
6 s of the summon (Lifebloom and Wild Growth 4; Earth Shield under 4 charges), none under 35% mana
(`WAVE_HOT_MIN_MANA_PCT`), and after its dispels, group heals and heals on anyone low: the row sits just
under those.

**One healer heals the main tank ahead, and every healer answers a hit that would kill a tank**
([predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh), `SartharionHealing.cpp`), for
raids in lower gear. Counted are his swings and, from its cast's start, a Flame Breath at its top roll through the
tank's auras and resistance. Ahead goes the beacon's paladin, on the lowest raider in his reach, else the first shaman,
druid or priest who reaches the tank, a dodging one skipped; nobody with one healer on the platform. The floor is 25%:
40%, or two or three healers ahead, saved the same tanks for up to 2.2 times the casts.

Replayed on 60 pulls (`e6b08333b`, `f77e72c6e`) with the main tank's health and armor scaled down (0.9% of the health
at item level 213 a level, armor by the items'), he died without and with it in:

| Item level | Health, armor | Without | With |
|---|---|---|---|
| 213 | as recorded | 2 | 1 |
| 200 | 88%, 97% | 6 | 4 |
| 183 | 73%, 92% | 19 | 16 |

Five of the six he survived were swings after a breath, so counting only the breath saved one. What stays is mostly a
single breath of 24-31k under Shadron's power and the Gift, at 1:29-1:42, more than his whole health at 183: no heal
stops it, only a button.

Ranged stay outside `SpellDistance` 28.5 of Sartharion all fight (36.8 yd and 50.5 yd from the two
raid holds), yet his 18 yd combat reach keeps him inside their spell range from the home hold, so
**they damage him too** and need the [threat brake](#only-the-main-tank-ever-touches-sartharion).

The raid pair brackets the drake touchdowns at Y 533 and 567. Separation does **not** protect it:
Flame Breath reaches 60 yd, further than any distance on the platform. Only the angle does, which is
what the pull drag buys.

Accepted degradation: a Lava Blaze spawning on a player in the far corridor is outside the off-tank's
30 yd taunt range until the next wave lines the groups up.

## Shadow Breath is what fixes the layout

Every landed drake breathes a 60°, 15 yd frontal cone at its victim every 17.5 s
([README.md](README.md#drake-mechanics)). A corridor is 15 yd wide with 4 yd margins, so each group is effectively collinear along X and
ordering is the only tool. **West to east, offsets from X 3228.58: Sartharion +
main tank (+0, the boss +7) → ranged/healers (+20)**, with the off-tank on each drake's own spot
([Drakes](#drakes)). The boss faces the main tank, so his cones point west into the empty strip.
Ranged and healers hold an 8 yd band along X (`RAID_LINE_TOLERANCE`), not a point, so a dozen
bots don't pile onto one coordinate and fight the collision mover; Y keeps the tight corridor
tolerance, opened to 3.5 yd while no wave can reach them (`DRY_CORRIDOR_RELEASE`: a step to heal somebody
ended 2.3 yd off and was walked back). Never wider under a wave: the left hold is 11.0 yd from the 540 line, so
3.5 yd off it is inside the 8.5 yd kill half-width. Two rules enforce "only the off-tank eats it":

1. **Nobody crosses west of a drake.** Everyone meets a landing 4 yd **east** of its coord, so the
   drake faces east into empty platform on touchdown, and the ranged line clears Shadron's
   (X 3230.50) by 18 yd. Vesperon is the exception: he touches down at X 3269.71, 2.3 yd short of the
   floor's east edge, so the off-tank waits just west of him and lets him walk the rest. Costs
   nothing — the ranged line is 21 yd from that touchdown, outside the cone for the whole transient.
2. **Melee take a flank, and which flank depends on the target.**

**Against Sartharion, melee take his north side**, southern only as a fallback. Both flanks are
equally safe from the cones; picking the one that survived the platform clamp followed his facing and
handed melee the south flank whenever a right wave swapped the tank over. The trigger fires on
standing in a cone **or** on being south of him: a dodge can leave melee south, safe from both
cones, and without the second test nothing would bring them back north. He is parked, so his own Y
holds and there is 14 yd between it and the northern flank — no room for the test to chatter. The
floor clamp can swing the chosen point into a cone, so it is re-tested after clamping. Gated on the
bot **actually standing in a cone**, not on being off the flank: he sits 10–12 yd from the tank, so a
corridor swap turns him ~99°, and tracking that every tick would walk melee a long arc every wave.

**Against a drake, melee take its rear outright** — gate 140°, draw ±30°. A drake has a frontal cone
and nothing off its tail, so the shared `RearFlankAction` 90°–120° *side* wedge is the wrong tool:
right for a mob with a tail attack, wrong for one without. `RearFlankAction` is therefore zeroed for
the boss **and** the drakes (`VetoRearFlank`) rather than out-prioritised, because
the actions replacing it release the tick once the bot is in position. The draw's mirror is the
fallback: Vesperon is held 2 yd from the east rim, so one side of his tail can clamp back out of the
arc. `set behind` is zeroed on a drake too.

**A rear spot in Flame Breath is given up for the drake's side** (60° or 90° off its tail, outside
its breath plus 15° a side): Shadron, held at (3229, 540) facing south, puts his rear at (3227, 545),
40 yd up the cone, where breaths on the main tank killed 41 melee in 128 pulls. `InFlameBreath` tests
his facing now and the one toward the main tank's left hold, or each right wave would walk melee back
in for the next breath. With Shadron pushed west of X 3227 no side clears it, and they stay.

Under a live wave the flank and drake-rear points keep X and take the wave-clear Y. His northern flank
lands around Y 518.7, 5.3 yd off the left line at 524; without this the corridor dodge and these
actions alternated for the whole ~11 s a wave was up.

**Melee on a drake stay in its reach under a wave** (`MeleeWaveStand`, `sartharion.wavestand`): the
nearest point round it the wave misses, its rear before its flank, outside Flame Breath, every drake's
breath and fissures, never ahead of its flank, where it parries and each parry hastens its swing on the
off-tank; a bot standing there walks too. The dodge takes one up to 12 yd off, the rear node walks a bot out
of reach to it. With no such point they keep to the corridor. The dodge's corridor hold is up to 13 yd from
the drake, and `reach melee` is held while a wave lives: at 10 they stood out of reach 56% of the waves, 31%
otherwise; at 25 on `d8e1b007f` melee were out of a landed drake's reach 7% of its time under a wave, 3% with
the drake in that wave's safe lane.

The off-tank's anchor (`OffTankAnchor`) is the newest landed drake's spot, the idle spot while none
is down, never a Lava Blaze or a whelp: he picks those up from where he stands.

## Only the main tank ever touches Sartharion

**His combat reach is 18 yd** (`creature_model_info`, display 27035), so `GetMeleeRange` against a
player is 20.83, and he stops chasing the instant the tank is inside it: a tank walking to a fixed
anchor never gets him there.

| Spell | Direction | Arc | Radius | Cadence |
|---|---|---|---|---|
| Flame Breath 56908 | front | 82° | **60 yd** | 10 s |
| **Tail Lash 56910** | **rear** | 82° | 30 yd | 18 s |
| Cleave 56909 | his victim, then the 9 nearest to it | front 180° | 10 yd of the victim | 7 s |

Arcs come from `spell_cone` and are **full** angles, matching `InArc`. 56910 is rear-facing
because its `SpellVisual` is 3879, which `SpellMgr` turns into `SPELL_ATTR0_CU_CONE_BACK`. That
leaves two 98° side wedges; `InSartharionCone` tests a point against both with the engine's own
formula (`OSGeometry.h`, held by `tools/nativetest/os_geometry_test.cpp`), each cone widened by 8° a side
(`SARTHARION_CONE_MARGIN_DEGREES` 16) before anyone is called unsafe.

**One-time south drag.** At the pull the tank walks to `(3220.9905, 485.262)`, waits **5 s**, then
resumes his normal flow; Sartharion follows and settles at ≈`(3228.5, 504.7)`, inside his reach of
both tank holds, so he never walks again. No waves come in the first 20 s, so nothing interrupts the
dwell. Latched one-way.

The drag destination **deliberately bypasses `Clamped`**: it is a hand-measured point south
of the platform minimum and already inside a Range Marker, so both clamps could only damage it. The
corner is `NAV_MAGMA`, which bots path onto
([../../engine/pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)). If the tank takes
damage there or never arrives, `Y 487.0` is the fallback; it costs under 1.5 yd of boss placement. The corner is 35.8 yd from the southern Safe Area
trigger, inside its 40 yd Range Marker, and 1.3 yd off the left-wave line at 484, which never matters:
the first wave is summoned at 20 s and the whole drag is done inside 10.

The drag ends when the tank has dwelt with the boss **stopped** in melee range, or
`DRAG_TIMEOUT_MS` 45000 elapses — **measured from the drag, not from the pull**. Melee range
is 20.8 yd and his chase stops at 20: a tank leaving as he crosses that last yard keeps the chase
running, and he can end at (3222, 497) facing 93°, up the raid line. That was 6 of 22 latches struck
while he moved, 0 of 179 struck after he stopped, and the 0:18 breath killed 11-14.
The tank reaches the corner in ~3 s and the boss needs 7-9 s to cross the room, so arrival alone
proves nothing; the dwell lets him settle facing the tank, not mid-turn. Arrival is cleared if the
tank is pushed off, so a tsunami mid-wait restarts the dwell. The drag takes ~10 s and a wave can add
~11, so past the timeout the boss isn't following (a player holds threat), and the corner is lethal
under a left wave. The give-up path logs one `LOG_WARN` per pull with the tank's position, the only
way to tell "the boss never followed" from "`MoveTo` silently refused the off-mesh corner".

**He follows a walking main tank to contact, a still one only to about 20 yd**
(`ChaseMovementGenerator::DoUpdate` ends a running chase in range only once its target stands). So after
the latch the main tank stands still in his lane (within 3 yd of X 3221.4, up to Y 514) while Sartharion,
inside the 30 yd taunt, is on a raider who is no tank, or on him but walking or out of melee range, since a
breath stops the walk back for 2 s (`MainTankAwaitsBoss`); only the dodges move him then. On another tank he
does not wait: he may not taunt off one (`HasAggroValue`). On `18506d3c4` a death knight took Sartharion as the
drag latched, the main tank walked on to his left hold, and the boss came back to (3223, 511) instead of
(3230, 504): every walk between the holds passed through him, and from the left hold his breaths went up the
raid line, 10 dead to the first.

**`sartharion main tank cooldown` owns the main tank's defensives.** Each drake's aura covers the raid from
the pull until that drake dies: Power of Shadron 58105 +100% fire taken, Vesperon's 61251 −25% health,
Tenebron's 61248 double shadow. The first two are what kill the main tank. The class nodes' bare
health trigger spends a 5-minute Shield Wall on the first Flame Breath, so a rule blocks them for him
and the node casts `NextTankDefensive` only inside a window (`DueWindow`): a wave that can still
reach him (either side) while Gift of Twilight is on Sartharion (+50% fire,
the ~1:35 wave) or Twilight Torment on him (+75% fire and shadow taken, the ~2:50 wave), or him
below 25% (`MAIN_TANK_PANIC_PCT`). Nothing latches: each window buys a button as it opens,
the next only once that one runs out. Buttons spent on every split from 0:20 left none for those two
waves, where his deaths cluster; a wave with neither aura, after the last drake included, gets none.
The node outranks every hold, so one that keeps returning true can't starve it, and sits under
every dodge.

**His last button waits for the first Torment wave** (`LastTankDefensiveHeld`): while Vesperon lives
and no wave has reached him under Torment (`sartharion.tormentwave`), a Gift wave or the 25% window
gets a button only if another is ready, so a paladin, who has Divine Protection alone, skips the
Gift. He lived through all 31 first Torment waves that met a button and died in 8 of 23 that met
none. Nothing else may lock it:

- **No Avenging Wrath, all fight**: its marker 61987 locks Divine Protection for 30 s, and the class
  burst cast it as the burst window opened, over the Gift wave.
- **No Lay on Hands on himself while the button is held** (`sartharion main tank forbearance`): its
  Forbearance locks Divine Protection for 2 min. It goes through `lay on hands on party`, whose
  target may be himself, so the veto tests the target, and he may still cast it on others.
- **No Divine Shield, all fight**: Sartharion leaves an immune tank within 4 s, and 7 casts cost 42
  deaths in the 15 s after.

**A warrior main tank keeps Demoralizing Shout on him** (`sartharion demoralize`), cast when nothing
lowers his attack power. The class shout, then only the last default action, never won a global cooldown
(none in 131 minutes), so he hit a warrior, with no Vindication on him, about 17% harder than a
paladin. -410 takes 10.5% off a hit (70 x (177 x 1.25 + 805 / 14) before mitigation); neither his
immunities (-361) nor his distance (10 yd plus his 18 yd reach) stops it.

**`sartharion offtank cooldown`** does the same for the off-tank, with his class nodes held the same
way: `NextTankDefensive` once he is under 40% (`OFF_TANK_COOLDOWN_PCT`) while a landed drake is on
him. Shadow Breath is instant, so no cast bar announces the hit. A human in either seat gets the
button called instead, through `CallHumanTankDefensive` from the tracker bot's tick, on the same
windows.

Two tanks trading aggro spin the boss through the raid, so the off-tank is locked off him for the
**whole** encounter, not merely off the taunts: `VetoOffTankTaunts` zeroes the
TankAssist, AggressiveTarget, AttackAnything and Taunt families whenever an assist tank's target is
the boss. Never the `Attack` family — the shared `AttackAction` base also catches
`RaidTankAction`, whose `GetTarget()` reports the bot's *current* target, and would strand the
off-tank on the boss with nothing left able to switch it away. `VetoMainTankTarget`
keeps the main tank's taunts and tank assist on Sartharion alone.

**An area taunt never names him, so the same multiplier tests its reach.** Challenging Shout 1161
and Challenging Roar 5209 hit every enemy within 10 yd plus the caster's 2.66 yd leeway
(`GetLeewayBonusRadius` tests run speed, not motion, so a standing bot gets it too) plus that
enemy's combat reach: 30.66 yd for Sartharion, and Shadron's spot is 30.5 yd off him. An assist
tank on the platform (the realm's phase hides him) within that (+2 yd) of him has them zeroed;
Righteous Defense is zeroed when its ally is his victim. One shout from the off-tank on Shadron
turned him north mid-breath and killed 13 on the raid line.

**A threat brake keeps every damage dealer and off-tank under the main tank.** A ranged bot takes Sartharion
at 130% of the tank's threat, a melee one at 110%, and Flame Breath faces whoever he holds when its
2 s cast lands: a hunter's Chimera Shot crossing 130% at 0:17.8 turned the 0:16.1 breath onto the
raid line for 15 deaths, though he swung back 0.3 s later. Each bot's tick holds it
(`sartharion.brake`) from 90% of the main tank's threat on him (`THREAT_CAP`) until under
80% (`THREAT_RELEASE`); held, `sartharion threat brake` zeroes its spells and melee aimed
at him and its area damage within 30 yd of him, and the tick interrupts its Auto Shot or wand on him.
Auto-attack, pets and running DoTs go on. With Auto Shot running on, hunters braked from 0:08.5 still
crossed 130% about 1.7 s later in 4 of 30 pulls on `9aed8c1b4`: he left the main tank for 3-5 s at
0:10-0:15 and stayed at (3239, 518), 10 yd off his place.

**The brake holds on a landed drake too, until it first drops under 80%** (user's call,
`sartharion.drakebrake`): the same 90/80% shares of the off-tank's threat, or of a human assist tank's who holds
it. Until he has 8,000 (`DRAKE_THREAT_FLOOR`) every damage dealer waits: on `f77e72c6e` 13 of the 16 raiders a
drake killed within 12 s of landing fell in the first 2 s, before he had any. Swings and shots stop as well, area
damage within 15 yd of it, and big cooldowns for a bot on it. A braked bot keeps the drake as its pick, so nothing
moves onto Sartharion; with two drakes over its share, the one it is on is the one held. Free of it: a bot with a
redirect running, everybody while no off-tank lives on the platform (a drake on the main tank would never see
8,000 from him), and pets, which held a landing drake 0.2-0.6 s with nobody dead of it.

**When the pull's redirects fail**, for the first 20 s (`PULL_FALLBACK_MS`), a human tank who holds him counting as
the main tank:

- Off him, the main tank taunts at once. With no taunt ready, from 3 s in he drops the drag and stands in taunt
  reach, or walks into it (`MainTankMustRegain`, before `MainTankAwaitsBoss`). On him, the taunt is kept.
- Damage dealers without a redirect running stop spells, shots and swings on him (`sartharion.pullhold`), redirects
  spent or not, until the main tank has him and 20,000 threat (`pullThreatFloor`). Redirects put that much damage
  on him by 2.5-5.3 s in 27 kills on `f77e72c6e`; his own is 0-1k at 8 s and 5-17k at 16 s, so a taunt alone lost
  him again after 3 s. With one off-tank 10,000: one hunter and one rogue redirect there,
  not two of each, and he was never off the main tank for 2 s in 30 pulls on `4bb675a19`.
- From 5 s on whoever stands in a 98° front leaves it (`sartharion pull front`), main tank and victim aside: the
  front he has and, off the main tank, the one he gets by turning to him. The raid hold waits while its stand is
  in there. In a clean pull only an idle third tank steps.

Blocking re-acquisition cannot drop a target already picked up, so `sartharion offtank hold` clears the target
outright when it has nothing to hold and is still swinging at the boss (`AttackStop()` alone is not
enough: [../../engine/pitfalls.md](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)). That
trigger is active for the **whole encounter**, not only while adds are up.

**The off-tank idles at `(3249.85, 563.38)` while no drake is down**, 60 yd from Sartharion, where a
Lava Blaze anywhere on the raid's home hold is inside his 30 yd taunt. The landing node walks him the
16 yd to Tenebron's spot, and Tenebron touches down 17 yd west of him, inside taunt range. Nothing
parks him there before the pull: the encounter gate is shut until then, and the spot is 12.6 yd from
Sartharion's home.

**`TauntForOffTank` runs first in his hold**: a landed drake not on him, inside taunt range. He
attacks only the newest drake, so the tick one is in range is the tick he sets off: a handover walks
him 35.5 yd, and by the time the old drake peels it is outside the 30 yd taunt. The taunt is his class
taunt, skipped once the drake's taunt diminishing return reaches level 3.

**In a raid without a second off-tank his taunt also takes adds off healers**, then off [the damage
dealer kept out of the realm](#a-raid-with-one-off-tank-10) (`AddBesideDrakes`): a Lava Blaze or
whelp on one in taunt range, while every landed drake is on him and none is inbound (its 9 s flight is
the taunt's cooldown). His class node cannot: the hold swaps him back to the drake before it casts, 1.6
taunts on an add per 10-man pull, one on a healer 40 of 121 s.

**A taunt on a drake already on him, or immune to taunts, is zeroed** (`TauntWasted`). His class
node fires for a Lava Blaze he lacks aggro on, and the hold swaps his target back to the drake before
it casts. Four in five of his taunts on a drake were such, and each spends diminishing return: the
fifth inside 15 s lands on an immune drake. A warrior off-tank, whose Vigilance resets Taunt, met one
with 49 of 119 needed taunts and got it back with 9 of them, against 67 of the other 70.

**The second off-tank leaves the drakes to him** while he lives on the platform
(`LeavesDrakesToOffTank`): his tank target excludes landed drakes and Sartharion, and picking or
taunting a drake is zeroed, an area taunt reaching one or a Righteous Defense on its victim too. His
taunts share the diminishing return, and a drake on him walks down the raid line and breathes on
it (a blood death knight held one 8 s a pull over 21 pulls: 18 dead). Lava Blazes and whelps are his.

**A taunt that fails sends him to the drake** (`sartharion.chase`, struck by his tick): the newest
landed drake off him for 1 s (`LOOSE_DRAKE_MS`) until it has been back on him for 4 s
(`REGAINED_DRAKE_MS`). `OffTankAnchor` then gives a stand in melee reach on the spot's side of the
drake, so it turns away from the raid; already in reach, he stays put. The stand keeps the wave's
corridor Y and the platform clamp, and one in Sartharion's cones falls back to the spot. So does one
while another landed drake is on him, which it would turn onto the raid line (Tenebron, 17 hit, 7
dead), and it waits out a landing: within 3 s of one (`LANDING_WALK_SECONDS`) the anchor is the inbound
drake's spot, or a chase of the old drake walks him back off it. Without it
each walk off Tenebron's spot and back for a right wave (0:45) took his hits off the drake; it went
for the ranged, his taunts diminished, and he stood on the spot 25 yd away for 8-12 s: 8 of B's 13
such pulls, 20 dead.

**Targeting is direct.** `SartharionTarget` is the resolver: a player's skull on a unit of his fight
first, else `PriorityTarget` (drakes, Lava Blazes, him, until [no drake lives](#once-no-drake-lives)), for
damage-dealer bots only. `sartharion target` fires while the bot or
its pet is off the pick, and `sartharion targeting` holds `dps assist` while the resolver picks.
No bot writes a raid icon. Accepted consequence: two bots can pick different units inside one
priority tier, since `NearestTarget` is nearest-first per bot.

**Attack gates read `bot->GetVictim()`, never the `current target` AI value.** That value can never
hold a friendly — `AttackAction::Attack` bails on `IsFriendlyTo` long before it writes it — but every
friendly-target cast overwrites the client-side *selection*, and a tank buffing raid members does that
constantly. Gating on the AI value means the boss is never re-selected afterwards, so the hold actions
also restore `SetSelection` when the victim is right but the selection has drifted. Acquiring a
target never costs the tick, the hold falls through to its move: when the off-tank's hold returned
there, he chased a drake to wherever it stood, its perch included, instead of taunting it from his
spot.

**No redirect is cast on his platform outside a live fight** (`os redirects kept for the pull`), and one still
waiting there is dropped (`os stale redirect`). As he dies the encounter's own block opens, and the class node
cast one: a login keeps the aura, not its target, and its 30 s cooldown starts only as it ends, so the next came
at 0:27. That was all 9 Misdirections and 4 Tricks that failed at the pull on `f77e72c6e`; the three lost pulls
had no Misdirection at all.

`sartharion redirect threat` owns Tricks and Misdirection end to end: main tank in the first 20 s, then, while a
drake lives, off-tank with a drake landed, or a Lava Blaze or whelp up and no drake inbound, else nobody. One put on
the main tank between drakes goes off on the next: on `f77e72c6e` in 18 of 30 pulls, and in `os6` two Tricks
gave him Shadron at 1:13, the off-tank's taunt just spent; Flame Breaths killed the 8 melee who followed.
Once no drake lives, a hunter's Misdirection goes only onto the off-tank holding the Lava Blaze it shoots (no
off-tank on it: the nearest), only while it shoots one, and its threat-dump shot only at that blaze, never the
main tank, who has built his threat by then (user's call): on `9aed8c1b4`, after the drakes, 66 went onto
him, and 133 onto the off-tank, cast whenever a blaze was up, put 103 shots on Sartharion against 259 on
blazes. The generic class nodes
only ever know the main tank, so `tricks of the trade on main tank` and `misdirection on main tank`
are zeroed all fight, by name, and the raid-wide `os opener redirect` too: it names whoever holds him that
instant, at the pull B's and C's bear second off-tank, 0.2-0.3 s in, before the main tank's taunt. On
`d8e1b007f` both rogues' Tricks went onto the bear in 20 of 30 pulls, the threat it lent him took Sartharion
back for 2.8-5.3 s at 0:06-0:15 in 8, and Flame Breaths from 0:18 on killed 22 in 3 of them. The rogue's
own `tricks of the trade` is held in the pull window and while a drake lives (`TricksKeptForTanks`): once the main
tank has twice the rogue's threat it goes onto the melee with the most attack power. On `18506d3c4` both rogues'
went onto a death knight in 2 of the 10 pulls with a warrior main tank: he took Sartharion at 0:02-0:13, and the
breaths cost 5 dead and a wipe. After the drakes it is a 15% damage buff on a melee. The pull's goes onto the
main tank only within its 20 yd, so in the first 2 s. Past the window a rogue redirects
off his own target: Tricks moves everything for 6 s, so it goes to the tank of what he hits (the
off-tank on a drake, the main tank on the boss before 0:20 or with no drake left, else nobody), never on a
Lava Blaze, which dies to one Fan of Knives and takes the 30 s cooldown with it. Hunters keep the raid-wide
target: Misdirection is three shots, and the off-tank pulling a whelp off a healer is worth one.

## Once no drake lives

From the last drake's death (struck by the tick, `sartharion.drakesgone`; from the pull
with none called, never while one circles) **every damage dealer stays on Sartharion, under 10% too; a ranged
takes only the nearest Lava Blaze in its spell range that has been on a healer or a ranged for 2 s** (user's
choice; `LooseBlazeFor`, `LOOSE_BLAZE_MS`, stamped by the tracker bot's `UpdateLooseBlazes`, not from the realm, where it sees none), at both sizes. He
is at 70% then at 25.

- **Why not blazes first for all**: a blaze was nearly always up, so melee were on him and in reach 13-17%
  of the 4-5 minutes this took at 25, against 76-78% of the 108-117 s it takes now. A cyclone spawns about 5
  every 25 s; under 10% they come 1.6 a second with 91k health each, the whole raid's damage, and he lost
  7-11k a second there for 2-3 minutes. A blaze hits for 600; Lava Strike, 16k a second on the raid, is what
  those minutes cost.
- **Why ranged leave a held blaze**: taking the nearest one, they were on him 49% of their time, 27% under 10%
  (`910f38ce5`), and 39% and 58% on blazes no healer or ranged had for 2 s, which the off-tanks and the melee's
  area attacks have at the pile.
- **The 2 s leave the off-tanks the first go**: there a blaze on a healer or ranged reached a tank in a median
  0.5 s, 9 of 10 in 1.9 s (3.1 s under 10%, where 4 in 10 died first). One was loose 2% of the time, 22% under
  10%.
- **Nearest, not lowest**: ten ranged on one 91k blaze are one volley.
- **Melee are `Melee` in the corridors whatever their victim is**, and under a left wave take the nearer
  of 513 and 551. A pick that changed mid-wave sent them from one to the other through the band: 47 of
  the 51 times a wave hit a melee.
- **A right wave turns his tail over their stand** near (3246, 513) and the way back to it, until the main
  tank is back from his right hold. For 14 s from its summon (`RIGHT_WAVE_TURN_MS`) `InFlankCone` tests the
  tail at his rest facing only: a lash is 4.3k and a 2 s stun, while walking round it, 20 yd west and back,
  kept their damage down until 16 s after the summon. Dodging the wave 3 s later would win 2 s in 25, but a
  lash's stun in that window costs them the dodge.
- **No Charge, Feral Charge or Killing Spree** from 3 s before a wave until it is over (`sartharion wave leap
  hold`, `LeapHeldByWave`): a charge runs into the back of the wave that just passed, a spree's teleports
  cancel the dodge's walk while its lock refuses the next for 4.7 s.
- **Both off-tanks bring the Lava Blazes to the melee pile** (user's call: "they join the melee and bring the
  adds to the melee pile so that they are cleaved down but off-tanks don't try to taunt or aggro the boss").
  Every assist tank on the platform (`OffTankAtPile`, the second one at 25 included) runs `sartharion
  offtank hold` under the off-tank movement rule: it stands on the melee flank bearing 1 yd past the melee's
  stand (`OffTankPileStand`, `OFFTANK_PILE_BACK`), 19.8 yd from his centre, inside his 20.83 yd melee range
  (user's choice), so turning him takes 110% of the main tank's threat, under the threat brake. A wave's
  corridor Y (the melee's) that would bring it closer pushes it east along the corridor
  (left wave (3247.7, 513)). It picks and class-taunts (below taunt immunity) the nearest blaze or whelp
  within 30 yd not on the other off-tank, loose ones first (`PileAdd`), and its tank target leaves out the
  other off-tank's adds. Before this the off-tank idled a median 47 yd from the pile and the second off-tank
  chased its blazes 26 yd from it; the blazes spent 30% of their time on ranged. The off-tanks are within 8 yd
  of the pile a median 96% of the time, 55% at 4.5 yd past, and he never turned on one; a blaze has 3 or more
  melee within 8 yd 38% of its life.

## Twilight Realm

Phases and the two shift ids: [README.md](README.md#drake-mechanics). During the Sartharion fight
**all three drakes route to the same shared portal** at `(3247.29, 529.80)` —
`instance->DoAction(ACTION_ADD_PORTAL)`, hardcoded in `instance_obsidian_sanctum.cpp`. A **shifted bot
cannot resolve Sartharion or the drakes**, so in-realm logic must not depend on the boss.

The walk to the portal is not clamped: it sits 17 yd from the southern Safe Area trigger, well inside
its Range Marker. It also sits 2.2 yd off the left wave line at 532, so entering and leaving both wait
while a wave can still reach its Y, 7-9 s a left wave ([at 10 a bot leaves under one it outruns](#a-raid-with-one-off-tank-10)). A
shifted bot can't see the tsunamis (phase 1), so `WavesFor` reads them through `PlatformEyes`: the main tank or the first off-tank, the two
bots never in the realm, else anyone still outside. The reach test still runs against the shifted
bot's own X.

**Both portal walks end on the portal itself.** A walk to its use range stopped on the edge of its
use box ([pitfall](../../engine/pitfalls.md#movement-that-silently-no-ops)): squad bots stood
shifted at the exit for up to 83 s, or never got in. **The use waits for the server's range**
(`RaidPortalAction`, a 7.78 yd sphere), not the box, which reaches 9.97 yd north and south of
the entry and, turned 83°, roughly east and west of the exit: melee that killed the acolyte 10 yd
west of the exit called it, never walked, and died shifted. A shifted bot takes Twilight Shift 57874's 1018
shadow a second, doubled while Tenebron lives, and deals 25% less, none of it to the platform.

**Sartharion evades once nobody living stands on the platform**, however many bots are shifted: the
squad's platform deaths end the pull as a `reset`.

**A damage dealer out of the realm re-engages at once** (`sartharion realm reengage`, note
`sartharion.reengage`): for 10 s after its own shift ends (`LeftRealmRecently`, the tick's per-bot shift time),
on the platform, out of its combat engine or with its target invalid, it selects its resolver pick without
attacking (`EncounterHelpers::SelectTarget`). The acolyte it leaves is an invalid target, so `drop target`
(99) put it in the non-combat engine, ticking every 1-3 s instead of 0.5 s, while the dodges' `… first` rules
held its attack: on `d8e1b007f` 196 out-of-combat episodes within 10 s of an exit in 30 pulls, and melee out
of a landed drake's reach 9% of its time for it. The node outranks `drop target`, so the target is replaced
before it is dropped, and is a plain action, which no movement rule holds.

### Realm identity cannot be read off the portal

One refcounted GO serves all three drakes, and grid searches are phase-filtered —
`CreatureListSearcher` carries the searcher's phase mask even though its checker is purely geometric —
so a phase-1 bot cannot see which acolytes are inside. The only platform-visible signals are **Gift of
Twilight 58766 on the boss** (Shadron's realm) and **Twilight Torment 58835 / 57935 on the bot
itself** (Vesperon's). Both are cast at `EVENT_MINIBOSS_SPAWN_HELPERS`, 2 s after the portal opens, so
the squad necessarily enters ~2 s later than a bare "is the GO there" check would.

### The portal is one refcounted object

`ACTION_ADD_PORTAL` spawns the GO only if none exists and **resets `portalCount = 0`** when it does.
`ACTION_CLEAR_PORTAL` decrements and, at zero, deletes the GO **and force-removes Twilight Shift from
the entire raid**. Consequences:

- Bots get unshifted at a moment no bot chooses. An exit condition is advisory; the exit trigger
  exists only as a fast path.
- `portalCount` is `uint8` and **underflows**: Shadron's `SummonedCreatureDies` clears on every summon
  death while no Acolyte of Shadron is up, disciples included. The GO's presence proves nothing in
  either direction.
- Therefore: **enter whenever the GO exists, this bot is in the squad, and it is not already
  shifted.** Re-entry is normal and expected, not an error path.

**The squad skips Tenebron's realm** — it holds nothing worth the trip.

**With two off-tanks it finishes a drake rather than enter for his acolyte** (user's choice;
[with one](#a-raid-with-one-off-tank-10) it goes in). On `910f38ce5`, which entered for each:

- **Shadron's: never** (`EntersForShadron`), so Gift stays up until he dies. A trip cut it to 6.7 s but
  found him at a median 52% (37-72%), about 15 s from death, and cost 0.9M damage, 10 s.
- **Vesperon's: only if he is above 35% as Torment comes** or another drake lives (`UpdateVesperonTrip`,
  `VESPERON_FINISH_PCT`, `sartharion.finishvesperon`). His death strips Torment and clears the portal. He was
  at a median 19% (7-34%), 2-12 s from death; a trip cost 12-37 s and left Torment up 10 s all the same.

Only Torment sends anyone in then, so nobody enters for a dead drake's acolyte, and a squad inside for
Vesperon's leaves Shadron's, whose Gift died with him.

Squad is fixed at the pull by stable GUID sort and never reshuffled: **every DPS, melee included, plus
up to two healers and the second off-tank**, from bots only, since the acolyte dies to whatever the raid brings
and damage left on the platform only lengthens its aura ([at 10 the mage stays out](#a-raid-with-one-off-tank-10)). Two bot healers stay out
(`PLATFORM_HEALERS`), one in a raid with two; the beacon's paladin (`BeaconDutyBot`) is picked last, so
he is one of them (user's choice). With two of a 10-man's three inside, the third died to Lava Blazes,
whelps and Lava Strike or lost a tank: 55 of 73 first deaths came with the squad in the realm. **The
last living healer on the platform never enters** (`LastPlatformHealer`; a player's counts as one
left), since no death re-elects the squad. The main tank and the first off-tank always stay out. `OnThePlatform` is false for a shifted bot, so realm melee are not dragged back at a
landing drake.

### In-realm kill order

The add nearest death (`NearestDeathInRealm`), of Vesperon's acolyte (31219/31543) and disciples
(30858/31546) and, [at 10](#a-raid-with-one-off-tank-10), Shadron's (31218/31541, 30688/31544).

**Twilight Eggs (30882/31539) are excluded outright** — from `RealmAddsAlive` and from
`PriorityTarget`. They carry their own 25 s fuse and hatch into **phase-1** whelps the off-tank
already picks up, mid-platform around `(3247, 528)`. Trading a raid-wide debuff for a few seconds of
off-tank threat is a bad deal every time.

**Gift of Twilight 58766 makes Sartharion immune, not merely tougher** — `SPELL_AURA_DAMAGE_IMMUNITY`
with school mask 127 (every school) plus +50% fire done. Granted by the Acolyte of Shadron, stripped
only when it or Shadron dies. Every point of raid damage on the boss is discarded while it is up, which is
why [burst never goes into him](#burst-gating).

The two clocks overlap constantly in 3-drake: Tenebron's `EVENT_MINIBOSS_OPEN_PORTAL` **repeats every
60 s** all fight, while Shadron's and Vesperon's acolytes stand until killed and re-arm 30 s after they
die.

**Vesperon's portal is a blocker, not a nicety.** Its acolyte applies Twilight Torment (58835; a solo Vesperon's 57935 is shadow only):
map-wide, infinite, `AuraInterruptFlags = 0`, +75% shadow *and* fire taken, plus a 100%-chance proc
dealing 1712 to any player who deals damage (2 s internal cooldown). **Positioning cannot avoid it** —
no movement logic should try. It stays on the raid until the acolyte or Vesperon dies, stacked on
Pyrobuffet's fire amplification; a strategy gating both enter and exit on the Acolyte of *Shadron* never
went in.

## Other mechanics

- **Twilight Fissure**: 5.5 yd, 5.1 s fuse, never selectable
  ([README.md](README.md#drake-mechanics)), hence no `Targetable` test
  here and nowhere else.
- **The main tank dodges a fissure differently from everyone else**: along **Y** between waves, and
  **not at all** while a wave is up. A 10 yd step on X swings his 60 yd frontal cone from 138° to 66° —
  straight down the raid line at 57° — and his safe band (15 yd left, 5 yd right) has no room for it.
  One Void Blast on the tank beats a frontal breath on the whole ranged line. South comes first: it
  keeps both cones off the line and puts him back on his hold X. North is no better than east, since
  `PlatformMinX` steps from 3220 to 3227 at Y 520 and turns a north step into a 5.6 yd move east. X
  steps stay as the tail, for a fissure pinning him against the southern rim.
- **The off-tank steps along Y first too**: he sets the drake's facing. Held from the west on
  Shadron's spot, a 10 yd step east turns its breath onto the raid line, whose west end is 10.2 yd off
  on the same Y. X steps are his tail.
- **Everyone else takes the nearest step on its own side** (user's choice): X ±10 at the Y it stands on,
  not the corridor's (melee on a drake stand up to 28 yd off it) unless a live wave needs that, or Y ±10 at
  its X; only a step whose walk leads away from the fissure's centre, so none crosses it, and outside his
  Flame Breath, his tail and every landed drake's breath, the nearest that clears it, else the clearest;
  with none such, any step the wave allows. Replayed on `d8e1b007f`'s dodges, own side alone put 36 of 628
  steps under his breath or tail and 69 under a drake's, against 2 and 42 for X first; with the check, 2
  in all. X first sent every non-tank to the fissure's X + 10: on `d8e1b007f` 27 of
  90 fissures landed on a raid hold, a fissure moved about 15 bots and 28% of the dodges crossed it; in a
  recorded pull the melee leaving the realm at (3240, 533.5) walked through one on the hold (3248.6, 535.5).
- **`sartharion fissure first` lets attacks through**: `melee` and `sartharion attack target` take no step,
  and holding them kept a dodging bot off its target for the whole dodge.
- **A fissure stops counting once spent** (at most 4.5 s of its 10 left; it blasts at 5.1), and never
  counts for a squad bot whose run to the portal ends 1.5 s before the blast. At 10 one on the portal was
  in 163 of 287 late entries, 12-19 s each, while the rest of the squad spent its health inside; counted
  whole at 25, a stacked line stepping east off each one drifted past `RAID_LINE_TOLERANCE` and out of
  the main tank's range between waves.
- **Hold actions refuse a fissure-covered destination** (`FissureBlocks`), `sartharion raid hold`'s walk
  back to its corridor Y included, or it fights a Y step: the dodge steps `FISSURE_CLEAR_RADIUS` 8 +
  2 = 10 yd (the 2 keep it off the trigger
  boundary, where the dodge would fire again), past `RAID_LINE_TOLERANCE` 8
  ([../../engine/raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)).
  Deliberately **unguarded**: the tsunami dodge (a wave beats a fissure), the fissure dodge itself,
  and the drake landing.
- **The dodge keeps its four axis steps** rather than `FindNearestPositionClearOfHazards`, which
  takes the nearest clear point on any bearing: the tanks' axis order and the corridor Y are its point.
- **Lava Blaze** 30643, summoned by 57572 at a random player's position, 240 s, no AI.
  Taunted at range, never chased.
- **Sartharion enrage**: 61632 at 30% HP (+500% damage), applied from the `DamageTaken` hook rather
  than a timer — check the aura with a health-percent fallback. It does not show in his damage: his hits,
  breath, cleave and lash are the same under 30% as above it. At 10% every Fire Cyclone gains Lava
  Strike and the cycle drops to 1.4–2 s, so blaze spawns accelerate hard.

## Burst gating

Default is suppressed. The raid's `os burst window` (`RaidBurstWindowMultiplier`, the last
multiplier) asks `SartharionBurstWindow` while his fight is live, on top of `BurstWindowStrategy`'s own
hold. Big cooldowns and Heroism open apart, each a **one-way latch** with his enrage (61632, or ≤ 30%) as a
backstop:

- **Big cooldowns on Tenebron** (user's choice), on the off-tank and at 95% or less, about 0:35, so a 3 min one is
  back for Sartharion at 3:35; at the latest once Shadron is on the ground or gone.
- **Heroism at 25 at Shadron's landing**, with one off-tank together with the big cooldowns.
- **Gift of Twilight 58766 holds both only while no drake is down**: with one down nobody hits Sartharion. At 25
  Heroism waits out every Gift.

Superseded: a latch on Tenebron at 70%, and "two drakes landed at
once", which never opened first on a good run (Tenebron lands at 30 s, the second at 75 s).

**The opener** is the raid's `RaidOpener` (`os opener …`, note `os.opener`): damage-dealer bots hold
their damage on Sartharion until a tank has held him for 2 s, at most 5 s from the pull, while pets
keep attacking; the [pull hold](#only-the-main-tank-ever-touches-sartharion) goes on after it. It runs during
the south drag and leaves the drag's dwell alone. A shifted bot skips it ([README.md](README.md#code-layout)).

## A raid with one off-tank (10)

`loneOffTank` (no second assist tank at the pull, `sartharion.loneofftank`) gates what follows, numbers
through `SartharionTacticsOf`, so
25 keeps its own play, which changes only on the user's order; the [inbound-drake read](#drakes), the
[melee wave stand](#shadow-breath-is-what-fixes-the-layout) and [spent fissures](#other-mechanics) are later
changes made for both. The [add taunts](#only-the-main-tank-ever-touches-sartharion) are gated alike.

Health at 10 (25): each drake 1.59M (3.63M), Sartharion 4.08M (12.5M), an acolyte 272k (453k), a Lava
Blaze 36k (91k), a whelp 91k; tanks about 30k, damage dealers 22k. Tenebron dies at 1:11-1:35, Shadron at
3:10-3:47, at 20-27% when Vesperon's first acolyte comes. Both auras run from 2:40 until that acolyte dies
(a median 23-26 s) or Shadron does, over breaths at 2:40, 2:50, 3:00-3:01 and often 3:10-3:11: 32-41k
through on an unbuttoned main tank, against 11-12k with neither aura and 20-24k under Gift alone.

- **Shadron is held at Vesperon's spot** (user's choice): the off-tank keeps the east rim from Tenebron's
  landing on, and drags no drake 45 yd down the raid line. He lands 42 yd from it, so for his landing and
  until he is on the off-tank the anchor is (3259, 551.5), under a right wave (3263.5, 535.5): 34 and 33 yd
  from his touchdown, inside the 36 yd a taunt reaches (30 and both combat reaches, 1.5 and the drakes'
  4.5). `InTauntRange` tests that reach here, the 30 yd centre distance with two off-tanks.
- **The first portal waits for a Tenebron at 15% or less** (user's choice; `UpdateTenebronWait`,
  `sartharion.tenebronwait`): from Gift until he dies, for 15 s at most, never once a raider is shifted. The
  damage dealer kept out stays on him too.
- **The squad enters for Shadron's first acolyte only**, and for each of Vesperon's but as below (user's choice;
  `UpdateShadronTrip`, `sartharion.shadrontrip`). The first is over once Gift falls off Sartharion (its death or
  Shadron's); up to then a Vesperon's beside it changes nothing. For a later one the squad stays on
  Shadron, the mage too; in the realm for Vesperon's it leaves his alone (0.1k a second on them) and walks
  out, since its portal stays. Entering for each put the squad inside 70% of the time from 2:20 to his death,
  4:24 at best: a trip takes 19-25 s (272k on four damage dealers), and the drakes lose 4k a second in it,
  17-20k with the squad out. The price: both auras are up while it kills Vesperon's, 22 s or two breaths a trip
  (entering for each, 5 s a pull), which rests on the main tank's button for both.
- **Vesperon's later acolyte waits for a Shadron at 25% or less** (user's choice; `UpdateVesperonTrip`): his first is
  over once Torment leaves the main tank (`sartharion.vesperontrip`); a later one that comes up with Shadron landed at
  25% or less keeps the squad and the mage on the platform until he dies (`sartharion.finishshadron`), and anyone
  shifted walks out. Entering left Shadron to the mage, and both auras outlasted a paladin main tank's 25 s
  ([gaps](#known-open-gaps)); with the squad out he dies in 14-19 s, against 19-31 s for a trip. The first
  acolyte gets no such wait: Divine Protection covers that overlap.
- **Melee meet a landing only while no drake is down**: the landing node walked them off the drake they
  were killing.
- **Heroism opens on Tenebron with the [big cooldowns](#burst-gating)**: opened at Shadron's
  landing, 17 s before his acolyte, a third of it ran in the realm. **Army of the Dead waits for the whelps**
  (`ArmyHeldForWhelps`): its ghouls hold two in five of them.
- **In the realm the add nearest death comes first**, so a fresh acolyte takes nobody off a half-dead
  one; Vesperon's counts 10% lower, so of two fresh ones it dies first (user's choice: Torment triples
  what the squad takes). **An acolyte whose drake is dead is worth no trip and no stay**: it outlives
  Shadron, its Gift does not, and a squad that killed it first under Torment died.
- **The mage stays out of the realm** (user's choice; `PlatformDealer`, `sartharion.platformdealer`):
  struck with the squad, the lowest-guid mage bot, else another caster bot but no hunter, else nobody;
  his death picks no other. While an acolyte the squad enters for is up he takes the adds within 30 yd, Lava
  Blazes before whelps and the lowest health first, then the drake: they are a quarter of what kills the
  off-tank then, a twentieth with the squad out, when blazes cost him 0.1k a second whoever is on them.
- **Ranged damage dealers hold their area damage near a loose whelp** (`VetoWhelpSplash`, 12 yd, on nobody
  or no tank) while Tenebron lives or an acolyte is up: three in four of the mage's casts at 1:15-1:55 were
  Blizzard and Flamestrike, which took all six whelps off the off-tank and the ghouls; it was dead by 2:10 in
  30 of 76 pulls, and Shadron at 60% instead of 47% at 2:43.
- **A shifted bot leaves under 30% plus 1.5% a yard of walk** past the exit's use range, and keeps leaving
  until 80% (user's choice; `UpdateRealmRetreat`, `sartharion.realmretreat`), unless its focus is at 6% or
  less: Torment's Twilight Shift (1.8k a second), procs (2.4k every 2 s) and the acolytes' swings take 30%
  in 1-3 s, and the acolyte fights within 10 yd of the exit. At a flat 30% with a 15% stay, 37 died inside
  in 30 pulls, 16 of them staying for an acolyte at 1-15%. **Under a left wave it steps out if it outruns
  it** (`OutrunsLeftWave`): the walk to 1 yd inside the use range plus the run north to Y 551, at 7 yd a
  second with 0.6 s spare, ends before the front reaches that point. The front is 8.5 yd ahead of a centre
  leaving X 3211 at 3.4 s at 14.5 yd a second, the earliest of 482 left waves: the wave speeds up to about
  15, so 3.6 s at 10.5 ran 0.3 s late at the median and 0.9 s at worst. 10 of the 19 who died with a left
  wave holding the exit had such a moment. A damage dealer enters at 60% or more, a healer at 30% so it
  does not walk straight back in. Under 80% there a damage dealer presses `NextMagicDefensive`: the death knight's class nodes never pressed Anti-Magic Shell.
- **A squad short a member skips Vesperon's acolyte once Shadron is dead** (user's choice; `sartharion.squadshort`):
  once a squad damage dealer or all its healers are dead, nobody enters for it, and those inside give up unless
  it is at 20% or less, leaving Torment up until it dies or a revive fills the squad again. While Shadron lives it
  still enters and stays: a give-up under Gift left both auras 31-42 s and two paladin main tanks dead. Shadron's
  first acolyte is entered short too. A short squad lost 1.3-1.4 members a trip and killed it in 9 of 21; four
  damage dealers and a healer kill Vesperon's within 40 s 71 times in 99, three damage dealers 1 in 9, no healer
  2 in 7.
- **The main tank gets a button whenever Gift and Torment are both up**, wave or not, his held one
  included: Flame Breath is 42-45k before resist and absorb then, against 30k health. Under 25% none is held
  but a paladin's below. **A warrior's is Shield Wall, and nothing while it runs** (`MainTankButton`, a
  human called alike): the shared order offers Last Stand first, which cuts nothing, and it blocks the next
  while it runs; under it B's warrior died to the second or third breath (32-41k through) in 15 of 31 pulls,
  Shield Wall unused. No healer's external covers him there: Pain Suppression is in the realm, Hand of
  Sacrifice out of reach.
- **The main tank keeps Sartharion targeted under Gift** (`MainTankKeepsTarget` blocks `drop target`): the
  invalid-target drop left him idle, and Sartharion's swings landed 0.17-0.21 times a second, 0.13-0.14 off Gift.
- **Healers deal no damage under Torment** (`VetoTormentedHealer`): each damaging hit cost them
  about 2.5k, most of it a disc priest's wand.
- **Gift alone gets no button while Vesperon lives, and a button goes up in the last 1.3 s of a Flame
  Breath's cast** (`FlameBreathLeftMs`; at once under 25%). With Shadron up an unbuttoned breath killed him 3%
  of the time under Gift, 11% under Torment, 56% under both, a buttoned one 1%; a warrior's Last Stand went
  at the first Gift wave of every pull and was missing at the 3:40 overlap. Breaths land 10.2-11.1 s apart and
  the press trails the window by up to 0.3 s, so a 12 s button covers two only if it goes up close to the first:
  pressed as the window opened 4-5 s ahead it mostly covered one, and at 1.7 s 18 of 114 presses made over 1.5 s
  ahead missed the second. 1.3 s covers two up to 10.6 s apart.
- **A paladin main tank keeps Divine Protection under 25% for Torment** (user's choice;
  `DivineProtectionKeptForTorment`, `low held`): until Torment first reaches him or Vesperon's first acolyte is
  over, while Ardent Defender is unspent, and `sartharion main tank forbearance` bars any paladin's Lay on Hands
  on him meanwhile. A Gift breath taking him under 25% at 1:39-1:40 spent it, so 2:40 found it under
  Forbearance and the overlap one save short.
- **A holy priest keeps Guardian Spirit for the main tank** (user's choice; `GuardianSpiritKept`, `sartharion
  guardian spirit`): his class node is held while Shadron and Vesperon live, and the node casts it while a Flame
  Breath is cast on the main tank under both auras with nothing else to save him: no button of his up past the
  landing or ready, no unspent Ardent Defender save (its 120 s lockout 66233 marks it spent), him within 40 yd and
  in sight. It lasts 10 s and saves one killing blow, so the whole 2 s cast serves; next to a ready save one of
  the two goes unused, since the core orders neither absorb. A casting bot runs no node, so any bot's tick
  (`InterruptForGuardianSpirit`) cuts his heal or channel that would still run 0.5 s before the landing: a Prayer
  of Healing across the 3:11 breath let it kill the tank with Guardian Spirit ready; in 60 test pulls the cut
  never fired. Left to his class node it
  went to whoever fell under 15% first, before 2:40 in 7 of 10 C pulls. The hold lets it go to the off-tank
  (user's choice) while he is the priest's heal target, under 25% by his own health, and the main tank has a
  button running or ready and Ardent Defender unspent: held, it watched a lone off-tank die with two saves left
  on the main tank. The node, fired by another raider under 25%, still cast it on him at 62-78% once he was the
  heal target: the spirit ran out unused, and its 3 min cooldown left the main tank's 3:10 breath without it.
- **The off-tank's window is 60% with two drakes on him**, not 40%.
- **Healers hold X 3244 ±3.5**, at most 35 yd off the main tank's left hold; the raid line reaches 42.
- **The holy paladin runs Fire Resistance Aura** (`SARTHARION_RESIST_AURA`), **and a paladin main tank
  while no other's reaches him** (`MainTankFireAuraDuty`, from 1:00, off the pull's global cooldowns, until
  Shadron dies): in every right wave, where he resisted nothing, and throughout with no holy paladin. 20.6% of a breath resisted, 13% with only Mark of the
  Wild; the core lets two paladins' copies of one aura coexist. It beats Devotion Aura's armour and 6%
  healing: his deaths are single breaths.

## Nodes

| Trigger | Action | Priority |
|---|---|---|
| `sartharion realm reengage` | same name | `ACTION_EMERGENCY + 9.5` |
| `sartharion off platform` | `sartharion return to platform` | `ACTION_EMERGENCY + 2` |
| `sartharion twilight fissure` | `sartharion avoid twilight fissure` | `ACTION_EMERGENCY + 1` |
| `sartharion tsunami corridor` | `sartharion tsunami corridor` | `ACTION_EMERGENCY` |
| `sartharion pull front` | same name | `ACTION_RAID + 8` |
| `sartharion main tank cooldown`, `sartharion offtank cooldown`, `sartharion realm defensive` | same names | `ACTION_RAID + 7` |
| `sartharion guardian spirit due` | `sartharion guardian spirit` | `ACTION_RAID + 7` |
| `sartharion tank shapeshift` | `sartharion tank shapeshift` | `ACTION_RAID + 6` |
| `sartharion drake landing` | `sartharion drake landing position` | `ACTION_RAID + 5` |
| `sartharion offtank hold` | `sartharion offtank hold` | `ACTION_RAID + 4` |
| `sartharion tranquilize` | `sartharion tranquilize enrage` | `ACTION_RAID + 3` |
| `os opener swing` (raid-wide) | `os opener stop swing` | `ACTION_RAID + 2.5` |
| `sartharion redirect threat` | `sartharion redirect threat` | `ACTION_RAID + 2` |
| `sartharion beacon` | `sartharion beacon on main tank` | `ACTION_RAID + 2` |
| `sartharion demoralize due` | `sartharion demoralize` | `ACTION_RAID + 2` |
| `sartharion main tank aura` | same name | `ACTION_RAID + 2` |
| `sartharion resistance aura` | `sartharion raise resistance aura` | `ACTION_RAID + 2` |
| `sartharion main tank hold` / `sartharion raid hold` / `sartharion portal enter` / `sartharion realm exit` | matching action | `ACTION_RAID + 1` |
| `sartharion spike heal` | same name | `ACTION_RAID + 0.6` |
| `os opener redirect` (raid-wide, zeroed here) | `os opener redirect` | `ACTION_RAID + 0.5` |
| `os stale redirect` (raid-wide, before the pull) | `os drop redirect` | `ACTION_RAID + 0.5` |
| `sartharion heal ahead` | same name | `ACTION_RAID + 0.5` |
| `sartharion target` | `sartharion attack target` | `ACTION_RAID` |
| `sartharion drake rear` | `sartharion drake rear` | `ACTION_MOVE + 6` |
| `sartharion flank` | `sartharion flank` | `ACTION_MOVE + 5` |
| `sartharion melee positioning` | `rear flank` | `ACTION_MOVE + 4` |
| `sartharion wave hot due` | `sartharion wave hot` | `ACTION_MEDIUM_HEAL + 0.9` |

`sartharion off platform` outranks both dodges: off the arena nothing can hit the bot and the bot can do
nothing, so no mechanic is left worth reacting to. It moves to this bot's own hold at zero tolerance;
the off-tank takes both of his anchor's axes, since his hold is a drake spot and the corridor Y only
bought a second walk. Bounded by the 200 yd Sartharion search: enough, because it catches the first
step off, not a bot already halfway across the zone.

`sartharion tank shapeshift` puts a druid tank back in bear form: the class strategy does that only from the
combat engine, and the off-tank is out of combat between drakes. Only a druid who knows a bear form
counts: one with neither spell is a healer or moonkin standing in.

The corridor dodge outranks every hold, so the off-tank and melee **abandon their spots and dodge**;
it is Y-only and keeps X, so the west-to-east order re-forms on the new corridor. `"rear flank"` sits
below both deliberately — eating one Shadow Breath is survivable, standing in a tsunami is not.
Drakes lag behind while the off-tank crosses; that is expected, they are immune to the encounter's own
tsunami and re-path once the wave passes.

**A hold action that returns `false` on arrival hands the tick to the next action**, and
`ReachTargetAction` / `CombatFormationMoveAction` then nudge the bot out of its tolerance so the hold
drags it back — the tank oscillation. So the definition's rules also zero (a generic mover is a
formation mover, heal reach, charge or rear flank, plus `reach melee` and `reach spell` by name, so
the other reaches stay open):

- every generic mover, for everyone, **only while a dodge is live**: held permanently it is the freeze
  bug, a silently failing `MoveTo` with nothing left to move the bot.
- every movement but the definition's movers and attacks for the main tank **while he is on the
  boss** or [waits for him](#only-the-main-tank-ever-touches-sartharion) (`OwnMovement`), gated on melee
  range, the drag and that wait rather than the encounter, so the pull still closes the gap.
- the formation movers (`CombatFormationMove`, `TankFace`, `SetBehind`, `Follow`) for ranged and
  healers, plus every generic mover whose target is **Sartharion**. Reach stays live otherwise:
  `sartharion raid hold` owns the line, but a drake parked at the east end still has to be closed on.
- **every movement but the definition's movers and attacks for the off-tank** (`OwnMovement`), against
  every target. He taunts drakes, blazes and whelps
  from wherever he stands, and his two clamped movers give every position he needs; left open against
  a drake, `ReachTargetAction` walks him onto Vesperon's landing coord past the east edge.
- **the chase movers for a damage dealer walking to his own stand** (`sartharion stand walk hold`:
  raid line, drake landing, drake rear, flank): `MoveTo` refuses the same order twice, which gave
  the tick to `reach melee` and turned him back, 8 yd in 4 s instead of 28. Only while he moves, so a
  stand he can't walk to leaves reach open.
- `MoveRandomAction`, `RunAwayAction` and `FleeAction` for everyone: `move random` carries a bot that
  drifted off the arena across the zone, and the other two move on the axis that kills.
- `RearFlankAction` whenever its target is Sartharion **or a drake**, and `SetBehind` on a drake: see
  the layout section.
- **`CastBlinkBackAction` and `CastDisengageAction`, for everyone**: unclamped 20 yd displacements
  with no idea the platform ends.
- **Charge for a tank held in place** (`sartharion tank charge hold`): `OwnMovement` stops only
  movement actions, and a bear's Feral Charge or a warrior's Charge is a spell. Left open, the
  off-tank charged Vesperon onto his rim landing and the main tank charged back at the boss
  mid-drag.
- `AvoidAoeAction`, `MoveOutOfCollisionAction` and `MoveOutOfEnemyContactAction`, which clamp nothing.
  `avoid aoe` outranks every hold and flees what this strategy already dodges with clamped,
  corridor-aware destinations; the collision step takes a random bearing whenever a parked bot is
  stacked, which here is the whole raid by design, and walked the off-tank off his anchor between
  drakes.
- `CastCasterFormAction` **for tanks only** (a cat-spec druid needs caster form for Rebirth) and `CheckMountStateAction` for everyone
  ([../../engine/pitfalls.md](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)).
- In the Twilight Realm, where the boss cannot be resolved and every other rule is off, a bot waiting
  out a wave keeps the generic, wander, collision and enemy-contact movers off, or they walk it back
  into a lane before the shift is stripped.

**Pets follow the resolver**: `sartharion attack target` sends the pet through
`RaidDirectAttackAction::AttackDirect` **before** its already-on-target early return, or a pet whose
owner is already correct never gets the order. In the realm too: `Unit::SetPhaseMask` takes the
owner's controlled creatures into phase 16 with him.

**The resolver may return a unit out of combat**: the acolytes and disciples spawn with no AI that
puts them in combat, so an in-combat test would leave them alive forever. Every unit it can return is
an encounter unit inside the room box or the realm, so `Attack()` pulls nothing else.

**Humans hold no duties.** The portal squad and the Tranquilizing Shot slots are drawn from bots only
(`IsDutyBot`; a selfbot counts as human), so a player changes who does a job only by doing it. The
platform eyes may be a human: reading the waves from where he stands is no duty.

Two tanks are a hard requirement ([README.md](README.md)). With no assist tank the tick logs once
per pull and every off-tank behaviour stays inert — no pseudo-promotion, no MT-takes-everything
fallback.

## Movement priority

Why `MovementPriority` is a second ladder beside `ACTION_*` relevance, and why a same-priority hold
lock silently refused the tsunami dodge here, is in
[../../engine/pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops). OS's assignment:

- The three emergency-band movers — `sartharion return to platform`, `sartharion avoid twilight fissure`,
  `sartharion tsunami corridor` — and `sartharion pull front` issue at **`MOVEMENT_FORCED`**. Holds, drake
  landing, flank and drake rear stay at `MOVEMENT_COMBAT`.
- Both portal actions pass `MOVEMENT_COMBAT` explicitly: the `MoveTo(WorldObject*, distance,
  priority)` overload defaults to `MOVEMENT_NORMAL`, below every hold, which left the walk to the
  portal perpetually preempted.
- Every stand moves with `lessDelay = true` (`RaidWalker`), subtracting the react delay from the
  stamped lock.
- A `FORCED` move interrupts the bot's cast first (`InterruptNonMeleeSpells(true)` when
  `IsMovementPreventedByCasting`): a bot mid-cast cannot move at all
  ([../../engine/pitfalls.md](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)).
- The three `FORCED` dodges cannot preempt each other, so the `sartharion … first` rules rank them
  **off-platform > tsunami > fissure** — off the platform is unrecoverable, a tsunami is lethal, a
  Void Blast is survivable. Each is an `Exclusive` passing its own action (the fissure's the
  [attacks](#other-mechanics) too) while its mechanic is live and nothing above it is. The rules read the
  same three predicates as the triggers (`MechanicOf`, kept for the bot's tick): a rule claiming a
  mechanic its trigger won't fire on leaves the bot with every mover off and nothing to replace them.

**Destination Z is derived at runtime, never surveyed.** `ResolveStand` resolves the destination's own
ground level with an `INVALID_HEIGHT` fallback to the bot's Z, then validates with
`CheckCollisionAndGetValidCoords` — rejecting on failure for the dodges, where a blocked path means
try elsewhere, and accepting the clamped coordinates for routine holds, which just walk. The floor
runs 58.6→59.6, so a surveyed constant would not survive the slope. `ValidateFloorPoint` is not
used: it cannot reject a point, and the dodges must.

## Known-open gaps

- **The main tank's hold and the raid line's X start and end a walk at one distance**, so a bot at the
  edge can go back and forth. Traced, neither does: 0.1 small steps a pull for the tank, 3.5 for all ranged. A wider
  start is unsafe for both: 2 yd off his right hold he is 8 yd from the 500 line, and 12 yd of X reaches
  Tail Lash and leaves the healers out of his range.
- **The raid walks home after every left wave**, though his next is a right one only half the time:
  102 s of walking a pull over all ranged, 50 s over all healers. Ranged damage dealers could wait in the left lane; healers
  must be home for the main tank. Unstudied: at Y 551 they stand beside Shadron's and Vesperon's spots.
- **The off-tank's cooldowns key on his health only.** Shadow Breath is instant and the drake's
  17.5 s cadence is not modelled, so nothing spends a button ahead of a breath.
- **The raid's south-west corner clears Tail Lash by 1.24 yd** while the tank is on his right hold —
  roughly 7 s of every right wave, at most one cast at its 18 s cadence. Moving the raid south makes it
  worse. The mitigation, if it bites: `RAID_RIGHT_Y` 535.5 → 537.
- **Newest-drake-wins leaves the older drake trailing the off-tank.** He stays top of its threat
  table, so it follows him onto the newer drake's spot. Not unsafe — both stay off the raid line with
  their cones pointed away — but the measured spots only ever described a drake held alone. The fix,
  if it bites: a second assist tank.
- Whether phase-16 bots are truly immune to tsunamis is **assumed, not confirmed** — the tsunami
  creatures are phase 1, so they should not interact, but verify before relying on it.
- **A right wave leaves the main tank out of every healer's range** for ~9 of its 11 s (54 yd), and a
  left wave too when no healer can take his gap (`--wavecover`). His buttons cover only the Gift and
  Torment waves; any other split, after the last drake included, rides on his health, the beacon,
  the HoTs put up before it and the 25% button, and before the first Torment wave his last button
  skips that one too. He first died between a right wave and the next wave in 35 of 932, a left one in
  5 of 894. A paladin lives on Ardent Defender (67 procs in 84 pulls): 13 of 668 right waves against a
  warrior's 22 of 264. (3227, 526) would reach his right hold: 36.7 yd, 1.5 yd clear of the band, and
  over a right wave's 3-11 s in the real Tail Lash cone 2% of the time (3.2k median, 6.9k at most, a 2 s stun), though in
  its margin 44%; Shadron's breath cone covers it 23% of the time he is up. He walks off 0.7 s after a right
  summon and is safe by 2.9 s, but the wave reaches him at about 9 s: leaving 3 s later would cut a third of
  the gap (not built, dropped with the 25-man work). At 25 the last two wipes in 75 pulls were B's warrior main
  tank to Sartharion's melee in a right wave. At 10 the first Torment wave going
  right also takes the holy paladin's Fire Resistance Aura (40 yd) off him for the 3:01 breath: on a warrior, Shield
  Wall spent and Last Stand up, it is 37-44k through against 17-24k under the aura, about his whole health. The
  user's call (2026-12-05): keep as is, no healer moves for his aura.
- **At 10 a whelp on the main tank stays there**: it is out of the off-tank's taunt and of the kept-out damage
  dealer's 30 yd, and nobody else has whelps as a target. Up to six sat on him until a breath killed him.
- **At 10 a paladin main tank lives through about 25 s of Gift and Torment together**: Divine Protection takes
  two breaths and locks for 2 min, Ardent Defender saves one, and every further breath is 26-34k through on about
  31k. A holy priest's Guardian Spirit saves one more, unless it was cast in the 3 min before (no glyph);
  Vesperon's later acolyte meeting Shadron over 25% still runs the overlap long. He dies at 3:11-3:21, past
  every save, where early or realm deaths let Vesperon's first acolyte live 38-43 s: that trip is the next
  lever.
- **Shadron's leftover acolyte melees the squad's healer**: at the portal or on her raid hold, 2-4 yd from it,
  its 2.5-4.8k swings on top of Twilight Shift drop her through the leave line between two health samples, and her
  death makes the squad short.

## Test runs

Scenario `os-sartharion` ([raid test runs](../../systems/raid-test-runs.md)): the raid drops on the
platform's south floor at (3236, 500), 52 yd from him and on a bot path to the drag corner, and DC engages
him on the main tank with all three drakes up. Every trash entry is despawned first, since his engage calls
in every creature within 500 yd. A wipe despawns the drakes, alive or killed in the pull, and respawns them
20 s later. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and
`Vesperon` spot anchor each; `landing` is only inbound).

The roster designs (main / off / second off-tank): at 25 A prot paladin / prot warrior / blood DK, B prot
warrior / prot paladin / bear, C prot paladin / blood DK / bear, with five healers (one holy paladin) and a
hunter or two. At 10 A prot paladin / blood DK, B prot warrior / bear, C prot paladin / bear; healers disc
priest, holy paladin and resto shaman, C disc priest, resto shaman and holy priest (no beacon), the first
named going into the realm; damage dealers a rogue, mage, frost DK, hunter and enhancement shaman. No
warlock, so no soulstone.

**Done** (the user's call, 2026-12-05): at 25 by the rule, 8 of 10 clean kills per design on one build,
and at 10 short of it. 25: clean A/B/C 20/18/20 of 20 on `da72b9f32` (58 of 60 with three landings;
Tenebron dead at 1:22, Shadron 2:15, Vesperon 3:08, an acolyte in 7-10 s over two trips, him at
4:52-5:03, the last 16-17 s under 10%), 15 of 15 again on `f33624de4`. 10: the best build, `f33624de4`,
made 8/10/5 with 23 kills of 30; four builds after it made 14-18, and the user took the stop at clean
5/5/5, 16 kills, on `4bb675a19`. The 10-man work on the main tank under both auras ran with the loop's
stuck rule waived (the user's call, 2026-12-05).

**25 on `e6b08333b`** (pools `os1`-`os30`, ilvl 213): 30 of 30 clean, median 0 deaths, killed at a median 4:00
(3:46-4:14), 72 s from the last drake's death; 4:33 on `910f38ce5`, before the squad
[finished the drakes](#twilight-realm) and the ranged [stayed on him](#once-no-drake-lives). Two drakes lived together
over 2 s in one pull, 4.0 s (13 of 30 on `18506d3c4`, before the big cooldowns went on Tenebron). The user's aim is a
faster kill with never two drakes alive for long.

[The pull and drake rules](#only-the-main-tank-ever-touches-sartharion) took it there from clean 10/9/7 and 3:58 on
`f77e72c6e`, where 16 died to a drake within 12 s of its touchdown in 13 pulls, and 50 to a Flame Breath on the raid in
4: three with no Misdirection on the main tank at the pull, all lost, one behind Shadron. The drake brake's price is
about 1 s: landing to 80% 11.6 / 10.0 / 12.2 s (Tenebron, Shadron, Vesperon; 10.5 / 9.5 / 11.2 without it), to death
34.5 / 33.1 / 39.0 s (33.5 / 32.4 / 38.2).

**Since the rewrite to one function per row** (`494a75ef1`, then `5f85eeacb`): 25 in 60 of 60, median 3:53 and 3:58;
10 in 56 of 60, median 6:29 and 6:38. The gain at 10 is not proof for the rewrite: the same builds stopped his adds
from taking his level in mod-dungeon-scale, 3-10% off their health. `5f85eeacb` stopped melee pacing between their drake
stand, a landing and the flank (14 stretches a pull at 25, now under one): in a landed drake's reach 86%, up from 77%
(`--reach`).

**What still wipes it at 10**, by what started each of the 16 misses on `0209cdfb1` (both of `5f85eeacb` were
2 and 4):

1. Deaths before 2:00 (9 pulls, 7 wiped): whelps on the kept-out mage or a healer first in 6, Lava
   Strike 3, Lava Blaze 2, Shadow Breath 1. The mage's area damage no longer tells these from kills (1-3
   Flamestrike or Blizzard casts in both).
2. The main tank to a breath (5): B's warrior at 3:00 ([Known-open gaps](#known-open-gaps)); C's
   paladin at 3:10 with Guardian Spirit spent on the off-tank; C's at 4:22-4:42 after Shadron's death, under 12k Torment breaths while a right
   wave held all three healers 51 yd off for 10 s, or with no direct heal on him for 10 s.
3. A or C's paladin main tank past every save at 3:11-3:21 ([Known-open gaps](#known-open-gaps)).
4. The off-tank before the main tank, mostly C's bear (3:05-4:21).
5. Realm deaths on the first trip.

**Also open:**

- **The Guardian Spirit yield's 25% limit was never read**: it ran only in the last 10-man build.
- **Where the 2:40 breath falls against Torment's arrival shifts between builds** (the core's map
  tick, not ours): within 0.11 s in 26 of 28 pulls of one build, 0.3-0.73 s after it on another.
  Compare 10-man builds on the overlap with that in mind.

## What a trace answers

Each pull writes `<LogsDir>/botobs/615_<inst>_sartharion_<epoch>.ndjson`. Reader:
`tools/botobs/bosses/sartharion.py <trace>` with `--waves`, `--corridor`, `--drag` (its steps,
whether Sartharion had stopped at the latch, where he stood 6 s later, how long he then stood over 3.5 yd off his
place, who got the pull's Tricks and Misdirections), `--overlap` (each drake's first damage and last snapshot alive, how
long two of them were alive together), `--offtank`, `--drakes`
(stretches a landed drake spent off every tank, with the off-tank's distance, the dead and his
chases; stretches on the second off-tank; the off-tank's taunts on a drake and how many found it on
him already), `--realm` (the squad, its healers), `--targets`, `--windows` (the burst and Heroism latches, each main tank window with the button that
went up in it or was already running, or the lock that left none, and the first Torment wave),
`--defensives` (button tallies, each main-tank button aura with the wave live, what locked his Divine
Protection, a warrior's Demoralizing Shout uptime), `--beacon` (until the main tank's first death: whose beacon sat on him for how long,
what it copied onto him, in right waves too, its paladin's time in the realm), `--platform` (each realm trip with the
healers it left out and the platform deaths meanwhile, the share of the fight the damage dealers were shifted, the acolytes
and, of two fresh ones, which died first, what the damage dealer kept out hit, adds on the healers, who was left at the
end), `--stretch` (from the last drake's death: his health and pace over and under 10%, what melee and ranged
were on, melee in reach at and away from a right wave, the threat brake, the Lava Blazes and their
victims, what hit the raid, the dead), `--finishes` (the kill and its composition; each Gift and Torment while
its drake lived: his health, the trip taken or skipped, the seconds to his death, the main tank's lowest health
and his death under it; realm entries for nobody; after the drakes the ranged on him, on a loose blaze and on
another, who held the blazes, the dead), `--pile` (from the last drake's death: each off-tank's median distance
to the melee pile and to him, his share within 8 yd of the pile and on a blaze, who held the blazes, their
time with 1 or more and 3 or more melee within 8 yd, the off-tanks' brake holds, the Misdirections by recipient
and the shots they moved), `--reach` (melee with a drake landed: in a drake's reach, else why out of it,
walking to its drake, within 10 s of a realm exit, in a fissure dodge, under a wave with its drake in a safe
lane or in it, on him, an add or nobody; the fissure dodges and how many crossed their fissure; the damage
dealers' realm exits and re-engages), `--pace`
(each drake's health and death, Tenebron's at the first acolyte, what the drakes lose a second with the damage dealers out and in, melee out of reach and under a wave, late entries, the dead and the retreats in
the realm, Flame Breaths on the main tank under both auras), `--portal` (realm visits as each bot's own 57620 span, time shifted from the first
`OK` exit call with each bot that never walked and its distance off the portal, walks that never
got in), `--mtbreath` (Flame Breaths on the main tank by the auras up: before resist and absorb, through,
under a button, Fire Resistance Aura or Guardian Spirit, killing; how many each button covered; the Guardian Spirit
calls and keep: class node held, let go to the off-tank, cast on him at what health, its save fired),
`--bothbreaths` (each breath on him under both auras: the wave, the nearest platform healer, what covered him,
what came through, the cast a Guardian Spirit priest was in), `--acolytes` (Shadron's first acolyte and later ones:
his health, the seconds of Gift, Torment and both until he or the main tank died, the squad
shifted for a later one alone, what the drakes lose meanwhile), `--trips` (each acolyte of Vesperon's up to the main
tank's death: its health left, under 8% killed; the squad alive, who entered when, the visits, the dead in the realm with
the acolyte's health and a left wave in the 8 s before; what hit the squad there a second by role; Torment procs on the
healers' own damage), `--exits` (each death in the realm: when the bot fell under the leave line and was called out, the
acolyte's health, a live left wave and whether it could outrun it, the squad short; the bots kept out or giving up for a
short squad; the stretches it held out to finish Shadron), `--pull` (the first 20 s: the Misdirections on the main tank,
the time he was off him, the damage dealers' holds and the last one's end, who stepped out of his front), `--landings`
(each drake's touchdown: its first victim, when the off-tank held it, hits on others, the time to 80% and to its death, the
dead to it in 12 s, who was braked on it for how long, its time on the main tank; the hauls; the redirects on the main tank
with a drake still alive; the squad's wait for Tenebron), `--whelps` (whom they were on, what they dealt, the dead), `--tankheal` (each main tank
death, the wave live at it, the nearest unshifted healer), `--wavecover` (per wave side, whether an
unshifted healer stayed in range of the main tank from 3.6 to 11 s or one of his buttons was up, and
the waves with neither), `--wavehots` (per right wave: the HoT and shield kinds that healed the main
tank, their casters, healing against damage taken, the node's casts, the healers' lowest mana),
`--ahead` (heals ahead and how they ended, answers to a hit that would kill, the health each Flame Breath left a tank,
how much of its forecast it took; `--ahead --window <reports or traces>` the same over a set of pulls, beside the
figures before it),
`--drakebreath` (Shadow Breaths that hit anyone but the off-tank, with his anchor), `--flamebreath`
(Flame Breaths that hit anyone but the main tank while he lived, with Sartharion's snapshot target just before each landed, the dead standing on a drake, and the threat
brake's holds), `--loose`
(stretches Sartharion's snapshot target was not the main tank, the off-tank included, with the tank
death before each), `--deaths`, or `--summary` (banner, windows, pull, realm trips, tank
deaths, wave cover, loose drakes, drake and flame breaths, loose stretches, deaths); `--across <trace>...` gives many
pulls' `--finishes`, `--overlap`, `--pull` and `--landings` as medians per composition; `postmortem.py <file> --notes sartharion.` replays every note. The main tank is the first `tank` corridor holder, the
off-tank the `sartharion.offtank` holder. Schema and probe rules: [../../systems/observability.md](../../systems/observability.md).

| key | answers |
|---|---|
| `sartharion.wave` | the pattern that can still reach this bot - `none`/`left`/`right` |
| `sartharion.corridor` | the profile it was sorted into and the hold that follows - `tank 513.0`, `gap 508.0` for a healer on the main tank's gap |
| `sartharion.offtank` | which drake set his anchor, then `spot`, `corridor` when a wave took the spot's own Y, `chase`, `haul`, `pickup` for a landed Shadron not yet on a lone off-tank, or `landing` for one still inbound; once no drake lives, each off-tank's `pile`, or `pile hold` with no flank clear |
| `sartharion.target` | where a bot was *sent*, `skull <guid>` when a player's skull decided; `GetVictim()` only says where it ended up |
| `sartharion.defensive`, `sartharion.otdefensive` | which of the nine buttons the main tank's or off-tank's cooldown node picked, or `covered`/`none` |
| `sartharion.humancall` | a button called to a human tank |
| `sartharion.drag` | `walking` / `onpoint` / `settled` / `timeout` |
| `sartharion.realm` | `enter` / `notworth` / `ignored` (Shadron's acolyte, at 10 a later one) / `noportal` / `tenebron` (waiting for him) / `lasthealer` / `hurt` (under the entry health) / `short` (a short squad skips Vesperon's acolyte) / `shadron`, `vesperon` (finishing him first) / `retreat` (leaving shifted) / `giveup` (leaving it for a short squad) |
| `sartharion.squadshort` | a squad damage dealer or all its healers dead or offline, `1`/`0`; who heals is settled at the election |
| `sartharion.vesperontrip` | Vesperon's first acolyte is over, `1`/`0`, restated every tick |
| `sartharion.finishshadron` | a later acolyte of Vesperon's met Shadron at 25% or less: the squad stays out until he dies, `1`/`0`, restated every tick |
| `sartharion.finishvesperon` | at 25, Torment came with only Vesperon alive at 35% or less: the squad stays out until he dies, `1`/`0`, restated every tick |
| `sartharion.guardianspirit` | a holy priest's call on a Flame Breath under both auras - `due`, `up`, `button`, `ardent` (his save unspent), `reach`, `unable`, `interrupt` (his cast cut for it) |
| `sartharion.spiritkeep` | his class node on a dying party member - `keep` (held) or `offtank` (let go); its own key, since on the call's it would flip with the call every tick of a breath |
| `sartharion.realmretreat` | a shifted bot called out, `1`/`0`; its `sartharion.realm` says `retreat` or `giveup` |
| `sartharion.tenebronwait` | the squad waits for a low Tenebron before the first portal, `1`/`0`, restated every tick |
| `sartharion.gift` | Gift of Twilight on Sartharion, `1`/`0`, restated every tick; an acolyte's own rows only exist while a bot is shifted |
| `sartharion.shadrontrip` | Shadron's first acolyte is over and the squad enters for no later one, `1`/`0`, restated every tick |
| `sartharion.loneofftank` | the raid has one off-tank, `1`/`0`, restated every tick |
| `sartharion.realmdefensive` | the button a damage dealer pressed shifted under Torment |
| `sartharion.aura` | a paladin's resistance aura duty |
| `sartharion.mtwindow` | the main tank's cooldown window - `gift`/`torment` (a wave under that aura), `both`, `low`, `none`; `gift held` / `low held` while a button waits (at 10, `low held` is a paladin's kept Divine Protection) |
| `sartharion.beacon` | the holy paladin's beacon - `held`, `due`, `unable` (no cast possible), `realm` (due while shifted), `free` (no living main tank) |
| `sartharion.wavehot` | a healer's HoT window before a wave - `open`, `shut`, `mana`, `reach`, `realm`, `free` (no other main tank) |
| `sartharion.ahead`, `sartharion.spike` | a healer's heal ahead (`cast`, `through`, `let go`, `broken`) and its answer to a hit that would kill a tank |
| `sartharion.breathhit` | the Flame Breath under way as forecast on a tank, `none` without one |
| `.dragdone`, `.burstwindow`, `.lustwindow` (Heroism), `.tormentwave` | the one-way latches, restated every tick so each trace opens on its value |
| `sartharion.drakesgone` | no drake of his fight lives, `1`/`0`, restated every tick |
| `sartharion.chase` | the off-tank closing on a loose drake, `1`/`0`, restated every tick of his |
| `sartharion.portalsquad` | the squad, struck once at the pull |
| `sartharion.platformdealer` | the damage dealer kept out of the realm, struck with it |
| `sartharion.wavestand` | a melee bot's stand on a drake under a wave - `held`, `walk`, `none` |
| `sartharion.brake` | a damage dealer holding its damage on him near the main tank's threat, `1`/`0` |
| `sartharion.pullhold` | a damage dealer waiting in the first 20 s until the main tank has him, `1`/`0` |
| `sartharion.drakebrake` | the landed drake a damage dealer holds its damage on, its guid, `0` as it lets go |
| `sartharion.haul` | the off-tank taking a drake out of Sartharion's front, `1`/`0`, restated every tick of his |
| `sartharion.reengage` | a damage dealer out of the realm selecting its pick, the pick |
| `os.opener` | each damage dealer's opener hold or release |

`wave` and `corridor` are derived per bot against that bot's own X, so bots legitimately disagree -
two of one group on different holds at the same `t` is the half-and-half split that wipes the raid.

Read as designed, not defects:

- `wave`, `corridor` and a healer's `wavehot` flip none, side, none with every wave.
- At 25 the main tank drops his target while Gift is up and keeps the aggro.
- The banner lists a key absent where nothing could set it: `brake` with no damage dealer near his
  threat, `haul` with no off-tank on the platform, `beacon` with no holy paladin (10-man C), `platformdealer` at 25, `realmretreat` at 25 or with
  nobody inside under the leave line, `guardianspirit` with no holy priest or no breath under both
  auras, `spiritkeep` with no such priest or no heal his class node weighed.
- `guardianspirit` `unable` right after a cast is its cooldown; a breath 0k through is Ardent
  Defender's or Guardian Spirit's save.
- After the main tank's death the stripped squad steps in and out of an empty realm until the evade.
- `--drakes` counts a dead Tenebron's stale last row as loose.
- A test run's second pull of a pool opens with Heroism and the long cooldowns spent.

**Waves reach the trace only as `haz` rows**, written once each by `NoteWaveHazards` from the
definition's tick, on one mechanic-tracker bot per instance. Nothing else records them: a wave never enters combat so
the watch list skips it, its damage is an aura on the creature rather than a dynamic object so there
is no swept-hazard row, and the 40-slot snapshot sweep is spent on Onyx Sanctum trash and 52 cosmetic
Twilight Eggs before it reaches one.
