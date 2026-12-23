# Flame Leviathan (25, four towers): recorded kills against our bots

Frames: `<server root>/build-toc-wt/_guides-uld/img/video/flame-leviathan/<id>-MMSS.jpg`, cited as
`id-MMSS`. Traces: the 30 pulls of build `bin 1797766558000` (2026-12-20),
`603_622..655_flame-leviathan_17977696xx-97xx`, plus their Chronicle combat logs. Code:
`src/Ai/Raid/Uld/FlameLeviathan/` (below `Actions.cpp` = `Classes/FlameLeviathanActions.cpp`,
`Common.h` = `Jobs/FlameLeviathanCommon.h`). Core: `boss_flame_leviathan.cpp`.

## 1. TLDR, by the time it costs us

30 of 30 pulls won, all with four towers. No wipes, so this is about time only.

1. **A demolisher holds 50 energy on our core; the strategy assumes 100.** Gunners grab crates onto
   full bars, about 45% of the crate energy is lost (Estimate), and drivers have no barrel left 36% of
   the time. Costs about 80 s of our 323 (Estimate).
2. **Siege gunners spend as much energy on missed rockets as on their cannon:** 526 anti-air rockets a
   pull, 63 of them hit a lift. Costs about 20 s (Estimate).
3. **The raids start with a stock of pyrite on the ground (7 of the 8 pulls seen, the eighth starts too
   late to tell); ours starts with none.** Worth 20-30 s after the first fix (Estimate).
4. Our first shutdown comes at 42 s, theirs at 19-33 s. Small.

Gear is not the reason: `hpal-wk1` ticks for 210k at 10 stacks, ours for 243-249k, and it still does 1.6
times our damage.

## 2. Where the time goes

His health differs per server: `t@ours` is the time that raid's damage would need for our 268.9M.

| Kill | Health | Time | Damage/s | t@ours |
|---|---|---|---|---|
| **Ours**, median of 30 | 268.9M | 323 s first to last hit | 0.82M | 323 s |
| Ours, fastest 8 | 268.9M | 283 s | 0.95M | 283 s |
| `hpal-wk1` (Classic, first weeks) | 331M | 4:18 | 1.28M | 210 s |
| `konyg-fl` (Classic, first weeks) | 331M | 4:19 | 1.28M | 210 s |
| `fusion-a` (Classic, first month) | 331M | 3:44 | 1.48M | 182 s |
| `lmao-fl` (private 3.3.5) | 389.9M | 6:27 | 1.01M | 267 s |
| `starkadal`, `fati-enh` (later gear) | 331M | 3:10, 2:41 | 1.74M, 2.05M | 154, 131 s |

**Why 268.9M:** each tower gives him an aura (64482, 65075, 65076, 65077) of +40% health in our DBC,
multiplied: 70.0M x 1.4^4 (`ActivateTowers`, `boss_flame_leviathan.cpp:526-558`). He is exempt from the
server's 1.3 health scale (`AC_DUNGEON_SCALE_DISABLED_HEALTH_ID=33113,...`). Classic is 70.0M x 4.73 and
Warmane Frostmourne x 5.57: their towers give more, or their base differs (not established which).

**Who does the damage.** Five demolishers carry every kill:

| Per demolisher | Ours | `hpal-wk1-0415` | `starkadal-0100` (38 s in) | `fati-enh-0238` |
|---|---|---|---|---|
| Damage/s | ~142k each | 301, 249, 248, 196, 155k | 318, 302, 299, 226, 190k | 401-369k |
| Next five on the meter | cannon 61k/s for the whole fleet | 46, 38, 29, 27, 26k | 70, 69, 69, 36, 22k | 74, 31, 25, 16, 14k |

Ours by source (818k/s): Blue Pyrite ticks 60.0%, Hurl Boulder 16.2%, barrel impacts 10.7%, Fire Cannon
7.5%, Mortar 2.4%, Sonic Horn 1.4%, Ram 0.4%. Mean 4.66 stacks of 10 per demolisher; at 10 stacks 29% of
the time, at 0 for 38%. Our fastest 8 pulls tick for 596k/s of pyrite, the slowest 8 (376 s) for 400k/s.

**Vehicles not hitting him** (10 logs, any gap over 3 s): a demolisher lands no boulder or barrel for
25% of the pull (8-87%), a siege cannon for 74%. The videos show one vehicle each, so no comparison.

## 3. What the raids do

**Before the pull.** They shoot down Mechanolifts and leave rows of Liquid Pyrite on the floor near where
the demolishers will stand: `hpal-wk1-0002` (rows of dozens), `fati-enh-0006`, `fusion-a-0001`,
`brae-fl-0006`, `ooze-fl-0002`, `lmao-fl-0002`; a few in `konyg-fl-0022`. `starkadal` starts too late to tell.

**0:00-0:30.** Barrels at once: `hpal-wk1` ticks at 10 stacks 13 s after the pull. Passengers fly onto him
in the first seconds ("Unauthorized entity" yell by ~5 s, `hpal-wk1`; "Throw me!", `fusion-a`). First
shutdown: `fati-enh` ~19 s after the pull (`fati-enh-0030`), `hpal-wk1` ~25 s (`hpal-wk1-0037`),
`starkadal` ~33 s (`starkadal-0100`). Three of three timed.

**After that.** `hpal-wk1` has 4 shutdowns in 4:12 (`-0037`, `-0138` and two later), one every ~63 s like
ours; in `ooze-fl` the raid leader calls a throw every ~52 s (voice; ours ~64 s in `603_622`). `fati-enh`
keeps its energy bar off the bottom for 95% of the pull by taking ~25 crates (~9 a minute, ours ~4 per
demolisher), and throws spare barrels where ours throw boulders (~39 a minute, ours 9).

**Speed and chase.** Demolishers face him from the same part of the arena most of the fight; the minimap of
`fati-enh`, `starkadal`, `hpal-wk1` and `fusion-a` (sampled every 3-6 s) keeps the raid in about half of it.
Pursued in `hpal-wk1`: demolisher and siege drivers in turn, a new target every ~30 s.

**Beams.** Hodir (blue) ~0:20, Freya (green) and Mimiron (orange) at ~0:45, Thorim ~1:00 after the pull, as
in our core (20, 30, 42, 60 s, `:540-552`). Hulls step out of them and keep shooting (`hpal-wk1-0138`).

## 4. Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Energy pool | 50 (`hpal-wk1` bar 50, then 35) | 50: max = 100 x `ManaModifier` 0.5 (`Unit.cpp:6986,7002`; 33109 and 33167). Traces: a barrel drops the bar 10%, a crate raises it 50% | Doc and constants say 100 |
| Burst | 10 stacks in 13 s | 10 only when energy >= missing stacks x 5 + 20 (`Actions.cpp:379-383`), never true at 0 stacks on 50, so burst to 6 (`Common.h:154`) and 10 at ~46 s with the bar empty | Large |
| Crate grabs | Taken as the bar runs down | Grab at energy <= 75 (`Common.h:214`, `Actions.cpp:480`): always true. 243 of 1,816 grabs landed on a bar at 90%+, 490 on an empty one | Large |
| Who gets the crate | Not visible | First gunner in reach. In `603_622` one driver had 39 credits, another 8 and was dry 79% of the time | Large |
| Crates at the pull | Rows of them | 0 in 12 of 12 traces; 3-6 in the first 30 s | Large |
| Siege gunner | 26-74k/s each | 326 cannon shots, 526 rockets a pull (`Actions.cpp:573-576` puts lifts first; `Common.h:190` repeats every 250 ms) | ~140k/s for the fleet |
| Shutdowns | First at 19-33 s, then every ~63 s | First at 42 s, 5.1 a pull, every ~63 s | First one only |
| Range | Stay near him | Past 70 yd 17% of the time | Some |

**Already right:** five demolishers on pyrite, throws at the pull, the shutdown rate, stepping out of beams.

## 5. Proposals, ranked

**P1. Play the 50-energy pool.** Read `GetMaxPower(POWER_ENERGY)` instead of assuming 100. A gunner grabs only
when the crate's 25 fits (energy <= 25, or <= 30 with a barrel about to go). Of the demolishers in reach, the
emptiest takes the crate. Burst straight to 10 when the bar is full and a crate lies in reach; else keep the
last 5-10 energy for the refresh.
- *Gain:* ~94 crate credits a pull are 2,350 energy, but the bars gain only ~1,290. Holding 10 stacks costs
  ~37 energy a minute per demolisher against ~48 gained today, so the crates suffice if shared. Mean stacks
  4.66 to 7.5 lifts ticks from 491k to 790k/s, the raid to 1.12M/s: **~240 s, 80 s faster (Estimate)**.
- *The user's condition (2026-12-23):* the demolisher that throws its gunner is topped up first. In our 30 pulls a gunner is
  away 50 s (median, p90 99; 310 rides with a seen return). Loaded with under 5 energy (82 rides) the demolisher is empty for 85%
  of the ride, with 5-24 (52) 50%, with 25-44 (63) 32%, with 45-50 (113) 16%. Of all 402 loads 27% went out under 5 and 46%
  under 25; the first wave leaves full, later ones at 20 (median). A full bar still runs dry in 77% of the rides, after 38 s, so
  the driver should have his burst up before the throw and spend the bar on refreshes.
- *Risk:* low. A crate left lying lasts 180 s (`:1300`). Detour threshold 30 (`Common.h:218`) is 60% of the
  real pool: lower it to 15-20 or hulls leave their place sooner than meant.
- *Code:* `Common.h:151-219`, `DemolisherAction`, `DemolisherTurretAction`, `DetourToCrate`; doc section "The
  demolisher runs on pyrite" and its gap "The crate grab ceiling was not holding", which this explains.
  `tools/botobs/bosses/flame_leviathan.py` reads the power percent as energy, so its energy and barrel
  figures are doubled: fix it first.
- *Window must show:* `dry` under 15% (36% now), mean stacks above 6.5, no grab above 30 energy. Back out if
  time does not drop 30 s or hull deaths pass 2 a pull (1.27 now).

**P2. Leave the lifts to the demolisher gunners.** Their rocket is free (64979), the siege gunner's costs 10 of
the energy his cannon needs (62359). Also wait out the rocket's flight before firing again
(not at 140 yd/s: `CastVehicleSpell` lobs it at 30 yd/s, 3.2 s to 80 yd, so the shot needs a lead too).
- *Gain:* 526 rockets are 5,260 energy, 263 cannon shots. Two in three shots reach him for 99k: 17M a pull,
  6% of his health, **~20 s now, ~14 s after P1 (Estimate)**.
- *Risk:* 63 of the 113 lift hits come from siege gunners, so fewer crates unless the demolisher gunners stop
  wasting theirs (684 rockets, 50 lift hits). Two of five are away riding him.
- *Window must show:* crates a pull still 85+, cannon hits on him over 60 a minute (37 now). Else let siege
  gunners shoot again only while no crate lies in the arena.

**P3. Stock crates before the pull.** Seated gunners shoot lifts over the demolishers' side.
- *Gain:* 20-30 s on top of P1 (Estimate): fleet stacks reach 50 in the first 20 s instead of 39 at 30-60 s,
  and 30 crates carry two minutes of refreshes.
- *Risk:* the test harness pulls at once, so it needs a wait of about a minute; crates vanish after 180 s. No
  trace shows if our guns fire before the pull. *Window must show:* 20+ crates at 0:00, `dry` near 0 to 1:30.

**P4. Four riders in the first wave.** Our first two riders need 56 s for the four turrets, later pairs 31-38 s
(`603_622`). Four at once would give a first shutdown near 25 s. *Gain:* about a third of a shutdown, ~5 s
(Estimate). *Risk:* two more gunners off their guns when crates matter most. Only after P1 to P3.

**Range (17% past 70 yd)** is already an open gap in the boss doc; the footage adds only that it can be done.

## 6. Not worth copying

- **Crates ferried by choppers** (`brae-fl-0006`): gunners reach 49 yd, and today's crates suffice (P1).
- **Siege engines ramming his nose** (`starkadal`): Ram is 0.4% of our damage. **More shutdowns:** the rate
  already matches. **Hunters as riders, lit tar:** ruled out in the boss doc; the footage adds nothing.

## 7. Question for the user

**May the bots shoot down pyrite crates before the pull?** The recorded raids lay out a stock of crates first.
Our test pulls would wait about a minute before each start, and in your own raids the bots would shoot at the
flying lifts as soon as they sit in the arena. *Recommendation:* yes, after P1 and P2, so each gain is visible.

## Not established

How the chased vehicle keeps him in one half of the arena; which gunner takes which crate in the videos;
damage by weapon in any video (meters show players only); boss health in `eidolon-fl` and `brae-fl`.
