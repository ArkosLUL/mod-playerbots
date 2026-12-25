# Walks outside the dream: which ones our bots do not need, and what could replace them

## TLDR

1. **The user is right: melee walk 72% of their time outside the dream (308 yd a minute), ranged 43% (170), tanks 53% (227).** The raid walks 30,500 yd a pull
   and **68% of it is not needed**: melee 67%, ranged 74%, tanks 65%, raid healer 80%, portal healers 29%.
2. **Melee run because the target choice puts the kind of add before the half it is on.** They change target 102 times a pull each, 53% of their yards go to
   targets 45 yd or more away, and in 74% of the changes the target is never in reach or for under 1.5 s.
3. **Build, both together: 12,400 of 20,550 yd saved in the replay (60%).** (a) Melee wait at the column of their half and take only what comes within 15 yd.
   (b) Ranged shoot what is in reach first, skeletons always first, and lose the door stand.
4. **What that costs:** archmages live 16.5 s, not 13; 81% of the suppressers channel at some time, not 51%, but the seconds channelled stay (93 against 91).
   What it wins: abominations die in 32 s, not 50, and two at once on one half falls from 45 s a pull to 3.
5. **Walking does not make our fight longer.** Damage is limited by the adds there are (36.0M dealt, 36.1M add health), and we have about twice the damage
   we need (Estimate). So the gain is free hands: melee would stand free 47% of the time. Hybrids healing her is the use I would look at.
6. **Three small ones:** a melee "spray dodge" is mostly a forced run to a far target (2,050 yd a pull not needed), everybody runs from bursts that are kicked
   93% of the time (about 800 yd), and kites start with the zombie still 27 yd away (350 to 520 yd).

## How judged

- The 30 pulls of 25H `631_1257` to `631_1286` (29 kills, median 6:16) from the parsed cache, 80,352 walks with the recorded pull `631_196`, which is kept
  apart. A walk is a run of steps (over 0.25 yd between two snapshots) under one order and one target, 0.7 yd or more. Offsets are from her; +y west, -y east.
- **Walk to a target** is needed if the target would have stayed out of reach from the start for longer than the walk took, and the bot then had it in reach for
  1 s or more. Reach, middle to middle: melee 5.2 yd (abomination 5.7), ranged 31.5 plus the add's own size, hunters 5 more.
- **Dodge or kite** is needed if a bot standing still at the start would within 8 s (Gut Spray 13 s, its interval) have been hit by a Column of Frost (3.3 yd),
  an unkicked Acid Burst (15.2 yd), a Gut Spray (9.6 yd and 52° to each side), a Mana Void (6 yd, mana users) or its own zombie.
- **Stand walk** (door stand) is needed if it was the last one before a wave on that half and the wave came in reach later from the start than from the stand,
  by more than the walk took. **Tank stand:** needed while he holds an abomination. **Raid healer:** needed if a tank was over 40 yd off or she over 36.
  **Portal, Frost Nova, Frost Trap:** needed if the bot then went in or cast.
- **Extra** is what a needed walk ran beyond the shortest way to the same end. "Not needed" below is extra + not. Early walks (council sheet) are inside "not".
- **Hand check:** 16 walks of different kinds in 1260, 1264, 1266, 1273, 1277 and 1281 against the raw rows. 14 agreed, 2 are matters of a tenth of a second:
  1277 4:00.6 (door stand, the wave was in reach 3.2 s later from the start, the walk took 3.3 s) and 1277 3:43.2 (melee had the archmage 0.9 s, limit 1 s).
- One fault found and fixed while building it: melee "spray dodges" that are runs to a far target are now judged as walks to a target.

## Needed against not needed

By what the fight is doing. S: a suppresser wave is on (26% of the time). A: abomination or worms up, no suppresser (58%). Z: only a zombie or archmage up (8%).
N: no add that may be hit within 50 yd of her (8%). A lone skeleton (0.3%) is in "all" only. Yards a minute per bot.

| State | Role | Moving | Yards | Needed | Extra | Not | **Not needed** |
|---|---|---|---|---|---|---|---|
| S | melee | 80% | 353 | 70 | 38 | 244 | **80%** |
| | ranged | 38% | 158 | 53 | 14 | 91 | **66%** |
| | tanks | 44% | 187 | 68 | 13 | 107 | **64%** |
| A | melee | 70% | 294 | 108 | 33 | 153 | **63%** |
| | ranged | 41% | 158 | 39 | 11 | 108 | **76%** |
| | tanks | 49% | 214 | 72 | 14 | 128 | **66%** |
| Z | melee | 64% | 290 | 152 | 33 | 105 | **48%** |
| | ranged | 49% | 196 | 48 | 14 | 134 | **75%** |
| | tanks | 70% | 321 | 158 | 27 | 137 | **51%** |
| N | melee | 63% | 279 | 94 | 19 | 166 | **66%** |
| | ranged | 69% | 270 | 43 | 13 | 214 | **84%** |
| | tanks | 88% | 365 | 96 | 7 | 262 | **74%** |
| **All** | **melee** | 72% | 308 | 101 | 33 | 174 | **67%** |
| | **ranged** | 43% | 170 | 43 | 12 | 114 | **74%** |
| | **tanks** | 53% | 227 | 79 | 14 | 133 | **65%** |
| | **raid healer** | 14% | 51 | 10 | 2 | 39 | **80%** |
| | **portal healers** | 18% | 68 | 49 | 5 | 15 | **29%** |

- Raid healer, S / A / Z / N: 29 / 45 / 163 / 61 yd a minute, 68 / 82 / 94 / 52% not needed. Portal healers: 59 / 62 / 94 / 124, 31 / 31 / 30 / 13%.
- Ranged without hunters 165 yd a minute, hunters 190 (kites 1,060 and Frost Trap 375 yd a pull between the two).
- The recorded pull 196 is a normal one: melee 299 yd a minute, 67% not needed; ranged 168, 72%; tanks 204, 63%; raid healer 56, 86%; portal healers 76, 37%.

## By the rule that ordered it

A pull, all bots together, ranked by yards not needed. Files under `src/Ai/Raid/ICC/Valithria/` (`Targets` = `Jobs/ValithriaTargets.cpp` and so on, `Actions` =
`Classes/ValithriaActions.cpp`), shared ones under `src/Ai/Base/`.

| # | Walk | Walks | Yards | Needed | **Not needed** | Seconds | Decided at |
|---|---|---|---|---|---|---|---|
| 1 | Melee to their target | 829 | 11,119 | 40% | **6,690** | 1,588 | choice `Targets:183-188`, legs `Actions/MovementActions.cpp:756` |
| 2 | Ranged to the door stand and back to it | 203 | 3,008 | 5% | **2,850** | 460 | `Targets:119`, `:243`; `Actions:544` |
| 3 | Ranged to their target | 398 | 3,604 | 41% | **2,130** | 566 | choice `Targets:183-188`, heroic zombies first `:57` |
| 4 | Melee "spray dodge" that is a run to a far target | 76 | 2,366 | 13% | **2,050** | 317 | rings laid round the target, `Hazards:210-214` |
| 5 | Tanks to a target other than by leap | 152 | 1,414 | 39% | **860** | 212 | `Targets:139`, no pick limit by place |
| 6 | Ranged kiting a zombie | 38 | 1,299 | 36% | **830** | 187 | starts at 45 yd: `Kite:31`, `:84-88` |
| 7 | Leaps (charge, blink, Disengage): ranged / melee / tanks | 68 | 1,208 | 42% | **700** | 42 | class spells |
| 8 | Ranged dodges | 128 | 726 | 5% | **690** | 125 | burst from 15% health `Hazards:32`, `:268`; spray `:136` |
| 9 | Tanks to their stand | 65 | 865 | 26% | **640** | 128 | "idle" half: `Tanks:161-175` |
| 10 | Melee dodges | 86 | 690 | 7% | **640** | 105 | as 8 |
| 11 | Melee casters' `reach spell` | 59 | 597 | 14% | **510** | 84 | as 1, `Actions/ReachTargetActions.cpp:13` |
| 12 | Melee stepping behind a target | 149 | 404 | 5% | **390** | 83 | `Actions/MovementActions.cpp:2690` |
| 13 | Sight walk to a hidden suppresser, other target legs | 54 | 358 | 6% | **336** | 52 | `Actions:347` |
| 14 | Ranged `flee` from an add close by | 33 | 194 | 0% | **194** | 48 | `Strategy/RangedCombatStrategy.cpp:14` |
| 15 | Frost Trap / Frost Nova posts | 39 | 646 | 64% | **236** | 95 | `Actions:455` / `:426` |
| 16 | Raid healer back to the stand | 14 | 179 | 21% | **142** | 28 | 5 yd slack, `Healers:65`, `:525` |
| 17 | Healers' dodges | 20 | 154 | 8% | **141** | 26 | as 8 |
| 18 | Healers walking to **hit an add** | 35 | 204 | 55% | **92** | 34 | generic `reach spell` |
| 19 | Portal healers to a portal / to her | 43 | 688 | 90% | **66** | 105 | `Actions:305` / `:635` |
| | The rest: other roles' kites and dodges, voids, tank face, tanks' `reach spell` | 105 | 747 | 17% | **618** | 119 | |

What was wrong with rows 1 to 4:

| Row | Dead before it got there | Switched before it got there | Target gone, walked on | In reach already, or came by itself | Extra yards of needed walks | Other |
|---|---|---|---|---|---|---|
| 1 Melee | **3,701 (265 walks)** | 1,354 | 396 | 302 | 907 | |
| 2 Door stand | | | | wave as soon where it stood: 393 | 17 | **left it again before a wave: 2,216 (148)**, no wave after it: 225 |
| 3 Ranged | 782 | 341 | 116 | 337 | 514 | |
| 4 "Dodge" | 1,164 | 232 | | 50 | 580 | |

Examples:

- 1281 3:40.2: a melee bot crosses 36 yd for the other half's archmage, which dies before he is there; then a spray "dodge" sends him to (-18, -40).
- 1273 3:39.2: a ranged bot leaves an abomination it can hit at 33 yd for the other half's archmage 67 yd away, walks 24 yd and has it 2.5 s.
- 1281 2:01.2: 28 yd to the door stand, left again 4 s later.
- 1277 2:22.5: a kite of 105 yd with the zombie 22 to 29 yd behind all the way. 1273 5:28.6: a run from a burst that was kicked.
- 1277 2:39.4: the raid healer walks 6 yd back to the stand with everybody in reach.
- And a needed one, 1266 4:27.6: melee to an archmage on the own half that lived on well after the arrival.

### Why the melee runs are long

818 target changes a pull (102 per bot), 15,400 yd with leaps and "dodges".

| Cut | Share of melee yards |
|---|---|
| **Distance to the new target when it is picked** | 45 yd or more: **53%** (215 changes); 30 to 45: 21%; 20 to 30: 11%; under 20: 15% |
| **Kind** | archmage 31% (167 changes), suppresser 24% (198), abomination 21% (130), skeleton 14% (62), worm 8% (234), zombie 2% |
| **How long it was then in reach** | never, it died: **25%** (185); never, switched: 11% (108); under 1.5 s: **28%** (313); 1.5 to 4 s: 28% (170); over 4 s: 8% (43) |
| **Other half's target** | **41%** (6,250 yd: archmages 2,085, abominations 1,458, skeletons 1,175, suppressers 785, worms 557, zombies 190) |
| **Old target alive, new one of higher rank** | **36%** (144 changes, 5,519 yd), the new one a median 54 yd away |
| **There and back to the same target within 30 s** | 22% (60 times), the target between in reach a median 1.2 s |

- Old and new target are a median 21 yd apart. On the same half 9 yd, across the halves 54 yd; a third of the changes go across and make half of the yards.
- The rule: `group` compares (rank of the kind, other half), so a skeleton or archmage on the far half beats the abomination in front of the bot. In 69% of
  melee's time their own half has an add they may hit, in 21% only the other half.
- Adds live 11 to 14 s (median; abomination 44, worm 5.5), a run of 50 yd takes 7 s, and the ranged have shot at it all the while.
- Ranged have the same fault at lower cost: 842 changes, 57% of their yards to targets picked at 45 yd or more.

**Row 4.** An abomination sprays 24 times a pull, 23 of them on a tank. A melee bot who is within a spray cone, on the way to somewhere else, gets a spot on a
ring round **its target**, wherever that is. That is a walk to a target under another name. Sprays hit melee 126 times in 30 pulls, tanks 553, ranged 48,
portal healers 31.

## What it costs, and what they do when they stand

| Share of time outside the dream | Melee | Ranged |
|---|---|---|
| In reach of an add it may hit: standing and casting | 19% | 50% |
| ... standing idle | 3% | 2% |
| ... walking and casting / walking idle | 17% together | 14% / 18% |
| An add is up but out of reach: walking / standing | **49%** / 3% | 7% / 1% |
| No add it may hit: walking / standing | 5% / 4% | 8% together |
| Casting or in cooldown, all in all | 48% | 69% |

- **Damage lost:** a second walked costs melee 0.84 s of their damage and ranged 0.83 (10 s windows of the same bot, standard error 0.01). All walking costs
  melee 61% and ranged 35% of what they could do.
- **It does not cost time.** A pull deals 36.0M (melee 15.9M, ranged 17.8M, tanks 2.2M) and the adds lost 36.1M health. Standing in reach the dealers would do
  about 196k a second, they use 96k: **about half of the raid's damage is surplus (Estimate).** Healing sets the length: 18M net on her in 376 s, 48k a second.
- **Healing lost** by healers' walks is small: the raid healer walks 52 s a pull, the portal healers 164 s together, mostly to portals. `tanks.md` agrees that
  length comes from the portal waves, and finds a bug that costs the holy paladin's heals.
- **Damage wasted on dying adds: next to none as overkill, a lot as casts.** Of 1,995 ranged casts a pull 163 (8%, 110 s of casting) were at a target that died
  during the cast, 780 at one in its last 3 s. 66% of the ranged's damage over time spells and 84% of the melee's ran for under a third of their time.
- **Nothing to do at all:** 8% of the time for ranged, 9% for melee. Another 18% and 21% they have only adds on the other half.

**Hybrids healing her (Estimate).** Ranged shaman, druid and priest, and two or three of the melee (paladin, shaman, druid). By spell coefficients about 5k a
second each while their mana lasts, against 48k a second that reach her today. Replays below have what the adds do without them.

## Replays: what could replace today's rules

`vd-walks/sim.py`: every damage dealer outside the dream in steps of 0.25 s at 7.2 yd a second, with target choice, stands, column and burst dodges by rule.
Adds walk as recorded, but live and die by the damage in the replay. Kites, Frost Nova and Frost Trap walks, dreams and tanks as recorded.

**How close today's rules come to play:** melee 251 yd a minute (308 in play), ranged 125 (170), lifetimes within 1 s for skeletons, suppressers, archmages and
zombies (abomination 50 s against 44), suppressers channel 91 s (99). About 30 of the missing 57 yd of melee are leaps and steps behind, which the
replay has not. So it walks 20 to 25% less than play: **read the rows against the control, not against play.**

Melee rows have the abomination 25 yd from her, but for the first (`tanks.md` puts it at 27.7 west and 26.7 east, the replay has 25 and 28). "Channel" is the
seconds a pull that suppressers channel on her, all added up, and the share of suppressers that do so at all. "Slow skeletons" live over 15 s. Lifetimes are
medians in the order suppresser / archmage / zombie / abomination.

### Melee

| Variant, ranged as today | Yards a minute | Yards a pull | Free time | Channel | Slow skeletons | Lifetimes | Archmage seconds | Two abominations on a half |
|---|---|---|---|---|---|---|---|---|
| Today, abomination at 18 yd | 251 | 13,090 | 7% | 91 s, 51% | 11% | 11 / 13 / 14 / 50 | 391 | 45 s |
| Today, at the column | 255 | 13,300 | 6% | 89 s, 51% | 11% | 11 / 14 / 15 / 51 | 394 | 52 s |
| **Own half before rank** (one line in `group`) | 204 | 10,630 | 12% | 73 s, 47% | 11% | 11 / 14 / 15 / 40 | 368 | 11 s |
| Own half only, wait at (0, ±20) | 164 | 8,550 | 24% | 57 s, 39% | 10% | 10 / 13 / 14 / 42 | 371 | 12 s |
| ... and only within 30 yd of (0, ±21) | 133 | 6,930 | 31% | 73 s, 51% | 9% | 12 / 14 / 14 / 40 | 386 | 8 s |
| ... within 25 yd | 122 | 6,340 | 33% | 77 s, 53% | 10% | 12 / 15 / 15 / 39 | 407 | 6 s |
| ... within 20 yd | 103 | 5,370 | 38% | 72 s, 57% | 11% | 12 / 16 / 15 / 38 | 431 | 4 s |
| **... within 15 yd** | **81** | **4,230** | 45% | 79 s, 70% | 11% | 12 / 18 / 15 / 36 | 475 | 3 s |
| ... within 12 yd | 68 | 3,550 | 49% | 98 s, 79% | 12% | 13 / 19 / 15 / 33 | 527 | 2 s |
| Within 20 yd, what is in reach first | 84 | 4,360 | 43% | 109 s, 68% | 11% | 13 / 17 / 15 / 28 | 454 | 1 s |

- Melee damage does not fall: 18.2M at 15 yd against 15.8M. They stand at an abomination, not run.
- **Why a home at the column works:** the adds come to it. Within 15 yd of (0, ±20) come 98% of the abominations, 81% of the suppressers, 64% of the archmages
  and 39% of the skeletons, 7 to 8.5 s after first sight. Skeletons and far archmages are left to the ranged.
- Leaving out a target that is about to die changes nothing: the choice by half and distance has done it already.

### Ranged

| Variant | Yards a minute | Yards a pull | Channel | Slow skeletons | Lifetimes |
|---|---|---|---|---|---|
| Today (melee as today) | 125 | 7,460 | 91 s, 51% | 11% | 11 / 13 / 14 / 50 |
| **No door stand**, stay where the last walk ended | 92 | 5,510 | 87 s, 52% | 10% | 12 / 13 / 14 / 47 |
| **No door stand, in reach first, skeletons always first** | **68** | **4,050** | 96 s, 58% | 9% | 12 / 13 / 16 / 45 |
| *From here melee within 15 yd* | | | | | |
| Ranged as today | 123 | 7,370 | 79 s, 70% | 11% | 12 / 18 / 15 / 36 |
| No door stand | 92 | 5,480 | 81 s, 73% | 11% | 13 / 17 / 15 / 35 |
| ... own half before rank | 76 | 4,520 | 85 s, 70% | 18% | 12 / 16 / 17 / 32 |
| ... in reach first | 58 | 3,450 | 89 s, 81% | 26% | 13 / 16 / 16 / 31 |
| **... in reach first, skeletons always first** | **68** | **4,050** | 93 s, 81% | 11% | 13 / 17 / 16 / 32 |
| ... the same, suppressers always first too | 78 | 4,660 | 86 s, 73% | 11% | 12 / 17 / 17 / 33 |
| ... the same, door stand only in the 10 s before a wave | 83 | 4,950 | 90 s, 77% | 12% | 13 / 17 / 17 / 32 |
| One home at (0, ±24), any target | 126 | 7,550 | 96 s, 79% | 12% | 13 / 18 / 15 / 36 |
| Home (0, ±24) / (0, ±16) / (0, ±8), only what is within 34 yd of it, kill order | 70 | 4,190 | 99 / 107 / 102 s | 16 / 16 / 19% | 13 / 17 / 16 / 32 |
| Own half only, in reach first, skeletons first, no burst dodge | 45 | 2,680 | 87 s, 73% | 23% | 13 / 16 / 17 / 31 |

- **One home spot is no better than none.** It walks as much as "stay where you are" and skeletons live longer. No spot sees both doors of a half: the column
  widens outward to about 20 yd each side at 60 yd from her (from where bots stood, all 30 pulls).
- Walking back to a home only when idle costs 5 to 11 yd a minute and wins nothing.
- What is left of the 4,050 yd: recorded kites 960, Frost Nova and Trap 620, dodges 365, targets 2,100.

### The user's pick: the mild melee rule with the ranged build

Melee only compare the half before the kind; ranged take what is in reach first, skeletons always first. All 30 pulls, abomination at the column.

| Variant | Melee / ranged, yards a minute | Yards a pull, both | Channel | Slow skeletons | Lifetimes | Archmage seconds | Melee free |
|---|---|---|---|---|---|---|---|
| Today | 251 / 125 | 20,550 | 91 s, 51% | 11% | 11 / 13 / 14 / 50 | 391 | 7% |
| **Mild, ranged with the door stand 10 s before a wave** | **203 / 86** | **15,730 (-23%)** | 72 s, 50% | 10% | 11 / 13 / 16 / 37 | 345 | 15% |
| Mild, ranged without a door stand | 203 / 70 | 14,740 (-28%) | 80 s, 53% | 10% | 12 / 13 / 15 / 37 | 347 | 15% |
| Melee within 15 yd, ranged with the 10 s stand | 80 / 83 | 9,120 (-56%) | 90 s, 77% | 12% | 13 / 17 / 17 / 32 | 429 | 47% |

Only zombies live longer than today (16 s, not 14), the rest as long or shorter. In play expect melee near 250 yd a minute (308 today), ranged near 120 (170).

### The build, and how much it hangs on what I assumed

Build = melee within 15 yd + ranged in reach first, skeletons first, no door stand. **20,550 yd to 8,170 a pull; melee 251 to 79 yd a minute, ranged 125 to 68;
moving 21% and 17% of the time, not 63% and 30%.** Out of reach of a target they should be on: melee 13% of the time, not 61%, ranged 10%, not 17%.

| Test | Melee / ranged, yards a minute | Channel | Slow skeletons | Abomination lives | Archmage seconds |
|---|---|---|---|---|---|
| Today | 251 / 125 | 91 s, 51% | 11% | 50 s | 391 |
| **Build** | **79 / 68** | 93 s, 81% | 11% | 32 s | 423 |
| Damage x 0.8: today / build | 250 / 120, 80 / 63 | 128 / 126 s | 13 / 13% | 60 / 41 s | 453 / 490 |
| Damage x 1.25: today / build | 246 / 131, 76 / 72 | 65 / 71 s | 9 / 10% | 44 / 26 s | 350 / 366 |
| Skeletons and archmages 1.3 times as far out: today / build | 272 / 133, 78 / 75 | 96 / 89 s | 19 / **24%** | 56 / 32 s | 434 / **502** |
| ... 0.7 times: today / build | 228 / 119, 82 / 64 | 79 / 95 s | 8 / 10% | 45 / 34 s | 360 / 371 |
| Build, no running from bursts | 70 / 62 | 94 s, 82% | 11% | 32 s | 414 |
| ... abomination 18 / 22 / 28 yd from her | 72, 70, 74 / 62, 61, 62 | 100 / 98 / 92 s | 11% each | 36 / 32 / 33 s | 415 / 414 / 415 |
| Build, 3 ranged hybrids heal her instead | 82 / 72 | **114 s**, 90% | 16% | 36 s | 496 |
| Build, melee hybrids too | 80 / 66 | **176 s**, 95% | 19% | 49 s | 613 |

- **The spot at the column hardly matters** for walking: 18 to 28 yd from her changes melee by 4 yd a minute.
- **No running from bursts:** 4.8 dealers within 15 yd of each burst, not 0.9. With 7% unkicked that is about 4 hits a pull (9k to 20k and a DoT), not under 1.
- **Hybrids:** the ranged three cost 21 channel seconds a pull (one suppresser takes 10% of the healing), about 2 s of healing, for up to 15k a second more on
  her. The melee ones as well cost too much: two abominations on a half for 26 s, and 176 s of channelling.

## What I would change, ranked

Yards from the replay, a pull. Rows 1 and 2 together are the build. Decisions are the numbers in the boss doc.

| # | Change | Yards saved | What gets worse | Decision it replaces |
|---|---|---|---|---|
| 1 | **Melee wait at (0, ±20) and take only adds of their half within 15 yd of (0, ±21)**: `Targets:139-199`, new stand for melee | **9,070** (68%) | Archmages live 18 s, not 14, 21% more archmage seconds. 70% of suppressers channel, not 51%, for fewer seconds. Half of melee's time is free. With 25 yd: 6,960 saved, archmage seconds +3% | 144 / 158 for melee (suppressers from 80 yd out; at 50, 92% channelled), and the kill order across halves |
| 2 | **Ranged: what is in reach first, skeletons always first, no door stand**: `Targets:183-199`, `:243` | **3,420** (46%); 1,950 of it by the stand alone | Zombies live 16 s, not 14; 5 more channel seconds | 201 (failed `suppressers on her` 16 to 3 of 30), 207 (zombies before archmages), kill order below skeletons |
| 3 | Tanks take only what comes near their stand while they hold nothing: `Targets:139`, `Tanks:161` | about 1,500 of 2,900 (**Estimate**, not replayed); `tanks.md` says up to 2,000 | Part of their 2.2M damage, 6% of the raid's | none; same as proposal 2 of `tanks.md`, which has it for the deaths |
| 4 | No run from a burst that has a ready kicker in reach: `Hazards:268` | 810 | about 4 burst hits a pull, not under 1 | rests on 267 (kicks, now 93%) |
| 5 | Kite from 20 yd, not 45: `Kite:31` | 350; from 15 yd 520 | Less room for a slow or stuck hunter (**Estimate**, not replayed) | a kite rule of the boss doc |
| 6 | Spray dodge rings round the target only if it is in reach, else step out round itself: `Hazards:210` | up to 2,050 in play, mostly in row 1 already | none seen | none; goes with proposals 3 and 4 of `tanks.md` |
| 7 | Healers do not walk to hit adds; raid healer's slack 5 to 12 yd: `Healers:65` | about 350 | nothing the traces show | none |

- **The small first step, if the build is too much:** melee compare the half before the rank. One line, 2,670 yd, and nothing in the table gets worse. Ranged
  without the stand: 1,950 yd, nothing worse.
- **Decision 201 is the one to be careful with.** It was measured in play, my reason to drop it is a replay in which adds do not react. The safe form is the
  door stand only in the 10 s before a wave (waves come on a timer): 900 yd more than without, 3 channel seconds fewer. That suppressers matter little for the
  length is also what `tanks.md` finds: with none at all a kill would end 4.6 s sooner.
- **Free time has to be filled**, or bots stand instead of walk: at 15 yd melee are free 45 to 47% of the time, at 25 yd 33 to 38%. Hybrids healing her is one
  use.

It failed if, over 30 pulls:

| Look at | Today | Failed if |
|---|---|---|
| Melee / ranged yards a minute outside the dream | 308 / 170 | over 170 / 120 |
| Pulls with over 0.5 suppressers channelling on average (`suppressers on her`) | 1 of 30, the wipe | over 3 |
| Seconds suppressers channel, a pull | 99 | over 125 |
| Skeletons that live over 15 s | 8% | over 15% |
| Archmage lifetime, median | 12.8 s | over 19 s |
| Kill, median | 6:16 | over 6:30 |

The limits are my choice, a little above what the replay shows.

## Not settled

- Adds in the replay keep their recorded way although players stand elsewhere. Archmages stop to cast at whom they target, so with everybody near the column
  they may stop farther out. The "1.3 times" row shows the price: 24% slow skeletons and a fifth more archmage seconds.
- One run a variant, no chance in it: 5 channel seconds or 2 points of slow skeletons between two rows mean nothing.
- Snares, Frost Nova and Frost Trap hold suppressers as recorded; ranged standing elsewhere might snare less.
- What 47% free melee do is not in any replay, nor what hybrids really heal, nor how long their mana lasts. The 5k a second is not measured. Seen in the 29
  kills: Flash of Light by a damage paladin 5.8k (163 casts), Chain Heal 8.7k by the ranged shaman and 6.8k by the melee one. Shadow priest and balance druid
  have to leave their form to heal (from the game's rules, not checked in the DBC), so paladins and shamans are the ones to try.
- Whether melee waiting at the column stand in Gut Spray more often: the spot and cone are in `tanks.md`. The replay has no sprays.
- Damage taken by archmages living longer is not priced.
