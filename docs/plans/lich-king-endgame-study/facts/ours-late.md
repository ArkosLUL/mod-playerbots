# The Lich King 25 heroic after 40%: what stops our raid

Windows 260 and 261 (rounds 62 and 63): 28 pulls past 40%, 29 trips into Frostmourne entered with 12 or more. Scripts and their outputs:
`D:/OBSRecordings/lich-king-study/replay3/late/`. "Replayed" = a rule run over the recorded pulls, the rest is counted; Estimate and Inference are marked. T =
the cast of Harvest Souls, R = the return (T+48.5 s), C = the middle of the platform.

## TLDR

1. **Dead members inside the sword decide the pull.** Each gives him +500% damage for 15 s after the return. 0 dead: 21 come back and 21 still live 25 s
   later. 1 dead: 20 and 3. 2 dead: 15 and 2. Only 10 of 29 trips end with 0.
2. **They die to bombs because the group is cornered**: it may walk only within 20 yd of the room's middle. 28 yd: blasts on the whole group from 0.79 to 0.07
   a trip and 14 yd less walking (replayed). Where the floor ends must be seen in the client or on a recording first.
3. **Healing inside is half of phase one** (50.7k against 104k a second), as the walk row takes every tick. Clear bombs, full health at the cast, 1k more
   healing a second a member: 20 of 29 trips with 0 dead, up to 28 with one Rebirth held back for each trip (replayed).
4. **44% of the damage between trips goes into leftover spirits.** With nobody shooting them he loses 138 to 155k a second instead of 84k (Estimate).
5. **The second Quake costs 1.7 dead a pull**: the tanks walk in ahead of their spirits and turn the shriek cone onto the raid. Leaving 1.5 s later: 15
   raiders hit instead of 181 (replayed, only the ratio counts).
6. **Dealers walk 34 to 48% of the window**, 8 to 17% in phase one. That is most of the rest of the gap to phase one.

## Fixes by worth

| # | Change | Now | After | Kind | Walking | Starts in (`src/Ai/Raid/ICC/LichKing/`) |
|---|---|---|---|---|---|---|
| 1 | Bomb ring 20 to 28 yd | 3.9 dead inside a trip, 10 of 29 trips clean | 1.2, 14 of 29 | replayed | 14 yd less a trip | `Jobs/LichKingFrostmourne.cpp:32` |
| 2 | Instants on the walk inside, one raid heal a trip | 50.7k healed a second | 65 to 70k | Estimate | same | `Classes/LichKingLateActions.cpp:58` |
| 3 | Every ready druid, bear too, raises inside; one Rebirth held a trip | 10 of 29 clean | 13, with the hold 15 | replayed | same | `LichKingDefinition.cpp` |
| | 1 to 3 together, all full at the cast | 10 of 29 | up to 28 of 29 (26 without the hold) | replayed | less | |
| 4 | Nobody shoots a leftover spirit between trips | 84k a second on him | 138 to 155k | Estimate | less | `Jobs/LichKingTargets.cpp`, `LatePhasePick` |
| 5 | Tanks leave 1.5 s into the Quake's cast | 1.7 dead a pull | about 0.2 | replayed ratio | same | `Jobs/LichKingWalks.cpp:226`, `:632` |
| 6 | Dealers walk a third less; first the second crossing | 48% melee, 34% ranged | 15% more damage | Estimate | less | `icc lich king stack` |

1 to 3 come first: without them there is no second window. 4 is the largest gain in damage. **All of it is still no kill:** 4 and 6 give a dealer about 9 to
10.5k a second on him, and the plan's clock then ends near 24% at the Berserk (31% now), about 19% with few deaths (Estimate from the plan's table).

## Harvested Soul

`boss_the_lich_king.cpp`, l. 2984 to 3010 (74320): at the end of a trip each member who entered and is dead at that moment gives him +500% damage, stacking,
15 s. When they died does not matter, and one raised before the end gives none. Those who die in the 6 s of the cast never enter: no soul.

Returns with 12 or more back, windows 257, 260 and 261:

| Dead inside at the return | Returns | Alive at R, +15, +25, +50 s | Tank deaths a return | He loses in the window |
|---|---|---|---|---|
| 0 | 10 | 21, 21, 21, 20 | 0.2 | 4.1M |
| 1 | 3 | 20, 13, 3, 1 | 3.0 | 0.6M |
| 2 | 5 | 15, 10, 2, 2 | 2.4 | 0.6M |
| 3 or more | 5 | 13, 1, 1, 1 | 2.4 | 0.1M |

A swing on a tank: 20 to 60k raw, 160 to 390k with one soul, 415 to 645k with two. Tanks have 78 to 94k health. The 15 s hold 6 or 7 swings and a Soul Reaper.
**The return itself is fine:** clean returns come back at 88 to 96% health and lose nobody in 25 s, so no tank save or raid cooldown is missing there.

## Who dies inside: 159 deaths

| Cause | Dead | Median health before | Note |
|---|---|---|---|
| One bomb blast, 16 to 23k | 78 | 50% | healed only 4k in the 6 s before |
| Two blasts | 31 | 84% | 10 of them over 8 yd off the group |
| The 6 s cast | 27 | 39% | came out of the Quake low; no soul |
| The drain, 1.9k a second | 12 | 26% | |
| On arrival, T+6.5 to 11 s | 11 | 25% | |

- The cast takes 24k from everybody while all are stunned. Median health: T 100%, +6 s 68, +10 s 63, +16 s 81, +26 s 74, +34 s 86, +42 s 73.
- **First deaths** are of three kinds. A blast on the whole group with many weak: 24/260 T+18.5, 20/261 T+45.5, 16/261 trip 3, 1/261. One straggler 8 to 23 yd
  off the group: 3 and 28/260, 10 and 13/260 trip 2, 5, 23, 26 and 2/261. Entered at 40 to 59% health after the Quake: 17/260, 12 and 19/261.
- A blast on the whole group above 60% health kills nobody (13 and 10/260, 2 and 28/261).

### Fix 1: the bomb ring

30 blasts hit the whole group in 29 trips. At least 28 come 0.6 to 5.9 s after the leader's note `lk.bombdodge` = `stuck`: no clear spot within
`FM_SPOT_RANGE` = 20 yd of the middle. The group stands at 16 yd (median), 18.9 yd (90%), so at the rim. Bombs fall within 25 yd of the middle, 62% aimed at
the group.

| Ring | Group blasts a trip | Trips with none, of 29 | Yards walked | Trips ever stuck |
|---|---|---|---|---|
| 20 yd, today | 0.79 | 12 | 111 | 23 |
| 24 yd | 0.52 | 21 | 109 | 19 |
| **28 yd** | **0.07** | **28** | **97** | **9** |
| 32 yd | 0.07 | 27 | 92 | 4 |
| 36 yd | 0.07 | 27 | 86 | 3 |
| 20 yd, keeping 10.8 instead of 12 yd off | 0.45 | 19 | 93 | 22 |

Check of the replay: today's rule 0.79, the recorded paths 1.31, really 1.0.

**Before the build: see where the floor ends.** The server has no floor data for this room, not even in its middle, so `navprobe` cannot tell, and no bot of
ours ever stood past 20 yd. The core's own limit is 40 yd (as `FM_ROOM` in `State/LichKingTick.cpp:69`). Look in the client or on a recording: real raids walk
out of the ring and round it there (Inference from the videos). If the floor ends sooner, 24 yd still brings 0.52.

### Fix 2: healing on the walk

- Taken 36k a second, healed 50.7k (66k raw); phase one 104k (177k raw). Healers and ranged walk 44 to 50% of a trip.
- Walking healers cast 5 a minute, standing ones 35 to 49. Druids heal 14.7k raw a second inside, 37.3k in phase one, though Rejuvenation and Wild Growth need
  no stop. Cause: `IccLichKingFrostmourneAction` takes every tick and all healer duties return early on `InFrostmourne`. `HealsWithInstantsOnly`
  (`Jobs/LichKingPredict.cpp:151`) is a start.
- Raid heals a trip: Divine Hymn 0.31, Tranquility 0.07, Aura Mastery 0.31, Divine Sacrifice 0.62. Best moments: T+9 and T+24 s.
- 45% of the holy paladin's raw healing goes over the Beacon to a tank who seldom needs it there. Healers' mana at R: 35% (median).
- Instants bring 15 to 20k a second, 0.75 to 1k a member (Estimate).

| Replayed over 29 trips | Dead inside a trip | Trips with 0 dead | With every spare Rebirth too |
|---|---|---|---|
| As recorded | 3.9 | 10 | 13 |
| Everybody full at the cast | 4.0 | 11 | 13 |
| 8k absorb each before the cast | 3.8 | 12 | 14 |
| Two 20k group heals, T+9 and T+24 s | 2.4 | 11 | 14 |
| +1k healing a second a member | 1.4 | 12 | 17 |
| No blast on the whole group | 1.2 | 14 | 18 |
| The same, everybody full | 1.0 | 16 | 20 |
| **The same, full, +1k a second** | **0.4** | **20** | **26** |

Check of the replay: 3.9 dead and 10 clean trips against about 4.7 and 10 recorded.

### Fix 3: raising inside

- 114 members stay dead inside: 62 with over 10 s left, 17 with 5 to 10 s, 35 in the last 5 s, too late. 20 are raised and live to the return, 19 are raised
  and die again.
- Rebirths ready: 2.2 a pull at 40% (three in 16 of 28 pulls), 0.97 at a trip's start (none in 16 of 38 trips). They went to phase two 27, first winter 19,
  second winter 15, phase three 13, the sword 10. Soulstones go in phase two (20).
- **The bear never casts Rebirth:** `GenericDruidStrategy.cpp:60` leaves it out for bears, `LeavesFormForRebirth` (`DruidActions.cpp:34`) for tanks. Inside he
  has nothing to tank: 1,011 s with a ready Rebirth beside a dead member. `CastRebirthAction::CastOn` exists; put the row in the boss's strategy.
- Every spare one used: 17/260, 19/261 and 2/261 trip 1 end with 0 souls, 23/261 trip 2 with 1 instead of 2.
- Rule: raise at once with more than about 6 s left, bear first, and heal the raised one first.

Hold one Rebirth from the second winter on. Replayed, trips with 0 dead, of 29:

| | Only those ready by chance | One held for each trip | Two held |
|---|---|---|---|
| As recorded | 13 | 15 | 15 |
| +1k healing a second a member | 17 | 19 | 21 |
| No blast on the whole group | 18 | 21 | 22 |
| The same, full, +0.5k a second | 25 | 27 | 27 |
| The same, full, +1k a second | 26 | 28 | 28 |

This counts everyone raised with 5 s or more left as saved. Today 19 of 39 raised die again, so it is the upper end.

### Living through the 15 s with a soul: no

28/261 trip 1 (2 souls, all 15 lived): nothing landed until a Reaper killed one tank, then one 523k swing was absorbed whole (Ardent Defender, Inference).
2/261 trip 1 (1 soul, 22 to 18): one absorb, then both tanks dead. Luck twice. A chain of taunts must cover 6 or 7 deadly swings, he outruns a kiting tank and
leaves an immune one. Hunters with Distracting Shot and Deterrence in turn is the one idea left, unchecked.

## Second winter and second Quake

15 or more alive: 98 dead in the winter, 24 in the Quake phase. Ranged 57, melee 32, healers 29, tanks 4.

| Cause | Winter | Quake phase | What lets it happen |
|---|---|---|---|
| Soul Shriek | 53 | 7 | tanks walk in ahead of the spirits |
| Ice Burst | 19 | 10 | spheres reach the raid 2 to 9 s after the Quake, 3 to 16 hit at once |
| Remorseless Winter | 14 | 0 | the way out, first 4 to 8 s |
| Spirit swings | 2 | 7 | its tank is dead |
| Defile 3, falls 2, Infest 2, Pain and Suffering 2 | 9 | 0 | |

| Shrieks, 24 pulls | Casts | Raiders hit | Dead |
|---|---|---|---|
| Before the Quake's cast | 10 | 0 | 0 |
| In its 5 s cast | 35 | 105 | 45 |
| 12 to 14.5 s after it began, mostly with the tank dead | 18 | 58 | 26 |

Tanks still standing at 61 yd hit nobody. Walking in ahead, they turn the cone onto the raid at 38 to 53 yd. Replayed: today 181 raiders hit (really 97),
**tanks leaving 1.5 s into the cast 15**, 2.2 s into it 4, the raid waiting at 28 instead of 38 yd 177. The tanks need 2.3 s for the 16 yd and the floor past
46 yd drops at 5 s, so 1.5 s leaves over 1 s spare and 2.2 s only 0.5 s.

## Leftover Raging Spirits

- 4.15M health each, born at +21, +36 and +51 s of the second winter. The Quake casts at +62.5 s. The first dies at +47 to 60 s; at the Quake the second is at
  0 to 88% (often 50%), the third at 72 to 98%.
- In the winter melee aim at spirits 88 to 98% of the time from +30 s, ranged 56 to 75% (spheres 20 to 33%), together 125 to 146k a second. **Better aim is
  not enough:** three need 12.45M, about 6.5M is dealt by the Quake, and ranged's time on spheres is worth 0.9M (Estimate).
- **The winter's first spirit comes 168 s late or never.** He casts Raging Spirit at +4 to 6, +20, +35 and +50 s. In 78 of the 79 later casts the spirit
  stands 1 s later. The first cast brought none in time in 26 of 26 pulls: 168.2 s later in the 5 pulls where its target still lived, never in the 4 where he
  had died, the other 17 ended first.
- So a full spirit appears beside that target about 46 s after the first return. In 16/261 it ate 4.7M of the second window. The free tank can wait for it:
  time and target are known from the first cast on.
- All these targets stood 8 to 47 yd from C, all prompt ones 48 yd or more. The first winter's first cast, also at +6 s, is prompt, with its targets at 48 to
  62 yd. Place and the floor broken since the first Quake cannot be told apart here. **Cause open.** Perhaps the summon finds no floor and drops to the ground
  990 yd below, a flight that long (Inference; targets at 8 and 25 yd speak against a simple edge). A fix in the core brings a fourth spirit into the winter,
  worse for us: ask first.

Between trips, nine clean windows with 15 or more back:

| | All nine | The six with 20 or more back |
|---|---|---|
| Dealers dealt | 63.2M | 52.4M in 338 s, 155k a second |
| Of it on spirits | 27.9M, 44% | 24.4M, 47% |
| He lost | 36M, 71k a second | 28.3M, 84k a second, 4.7M a window |
| All on him: at the same rate, or at ranged's lower rate on him (Estimate) | | 155k or 138k a second, 7.7 to 8.7M a window |

- **If nobody shoots them:** a spirit hits its tank for only 5.3k a second and nearly never leaves him (115 of 119 swings), so the free tank can hold two or
  three. The danger is the shriek, one per 15 s, 15 yd reach. Today the spirits stand among the raid: median 9 yd off, 10 raiders within 16 yd. With the raid
  nearer than 25 yd 28 shrieks at a tank hit 60 raiders and killed 7, further off 3 shrieks hit nobody. So hold them 20 yd or more off the raid and facing
  away.
- Not replayed: the free tank also soaks the Vile Spirits 20 to 25 yd ahead of the stack and swaps on Soul Reaper, all beside spirits that now live on.

## The window between two trips

Nine clean windows, damage a second of one dealer:

| | Melee | Phase one | Ranged | Phase one |
|---|---|---|---|---|
| All in | 9.9k | 20.2k | 9.4k | 15.5k |
| Walking | 48% | 17% | 34% | 8% |
| Standing on him, on a spirit | 14.8k, about 15k | 21.7k | 9.8k, 13.3k | 16.0k |
| Aim at a spirit, at nothing | 10%, 5% | | 59%, 6% | |

| Seconds after R | 0 | 10 | 20 | 30 | 40 | 50 |
|---|---|---|---|---|---|---|
| Melee, k a second (walking) | 8.8 (30%) | 9.7 (63%) | 9.7 (43%) | 12.0 (32%) | 8.1 (69%) | 11.8 (52%) |
| Ranged | 6.2 (13%) | 9.9 (49%) | 12.2 (20%) | 11.3 (27%) | 8.3 (59%) | 8.5 (44%) |

- **Two crossings a window**, each behind a Vile Spirits cast, 27 to 55 yd, 8 to 10 s long. Casts at R+10 and R+40 in the first window, R+20.5 and R+50.5 in
  later ones. Dealers do 12 to 14k a second standing, 5 to 7k crossing. **The first costs 0.8M a window, the second 0.5M.**
- **Is skipping the second safe?** From the first cast's spirits yes in the first window: their last burst falls at R+40 to 45, and the raid crosses mostly at
  R+44 to 50 (6 of 6). In later windows they still burst at R+52 to 56, so no. The second cast's own spirits wake at about R+55 to 60, the next Harvest Souls
  (R+54 to 61) puts them to sleep again, and they wake for good 6.5 s after the next return, right over a raid that did not cross.
- So do not skip it but move it to the first 6 s after that return: dealers deal only 3 to 5k a second then, no more than while crossing, and he swings first
  at R+3.5. Gain about 0.5M a window (Estimate, not replayed). Risk: his Defile at R+1 to 3 meets a moving raid, and 40 yd take all of the 6 s.
- 23% of the dealers aim at nothing in the first 10 s. Nearly all the walking is `icc lich king stack`.
- Furthest behind phase one: retribution 10.4 of 26.7k, unholy 11.8 of 23.9, feral cat 9.4 of 22.0, arcane 7.8 of 16.6. Least: warlocks 10 of 13 to 14. All:
  `o_holder.txt`.
- Damage cooldowns in nine windows: Avenging Wrath 6, Rapid Fire 8, Arcane Power 3, Icy Veins 5, Metamorphosis 5, Bloodlust 1. Most went to the Val'kyrs.
- Mana at R is no limit: warlocks 93%, arcane 74, balance 65, hunters 45 to 48, shadow 43, fire 36, elemental 35.
- Best rate for 17 dealers (Estimate): 84k today, 138 to 155k off the spirits, 160 to 178k with a third less walking. 225k, what three windows need, stays out
  of reach without Bloodlust and held cooldowns, whose worth is not measured. Real raids: 114 to 186k in the first window, 207 to 234k in the second with
  Bloodlust.

## Ruled out

- Walking from bombs earlier inside 20 yd (any bomb at once, or 8 s ahead): 1.66 and 1.34 group blasts instead of 0.79, 150 to 200 yd walked.
- Full health or shields before the cast alone: 1 or 2 more clean trips. Saving the tanks after a lost soul: see above.
- The raid waiting further in at the second Quake: 177 of 181 hits stay. The third spirit dead at the Quake: about 6M missing.

## Open

- Where the floor of the sword's room ends past 20 yd, and why the winter's first spirit comes late.
- Deaths with spirits alive for the whole window. What cooldowns and Bloodlust held for it bring.
- A rule against the Ice Bursts right after the second Quake (29 dead in the two phases).
