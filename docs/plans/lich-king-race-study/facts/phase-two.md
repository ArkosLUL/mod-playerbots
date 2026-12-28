# Phase two at 25 heroic, 70 to 40%: where the seconds go

Data: 115 pulls of windows 265, 267, 268, 271 that reached a Val'kyr wave, 83 of them through the second winter's cast.
Window 271 is the newest build in the data (`8e31f5fac`): 29 pulls, 22 finished. Round 71 (places apart) is not in it.
New source: Chronicle's per-hit combat logs of all 115 pulls, read only. They match his health bar (pull 71: 40.19M hits, 40.20M health).
"Finished" = reached the second winter. "On foot" = living damage dealers not carried. "Called-for" = a Val'kyr that has to be freed,
"left alone" = her passenger comes back by its own spell. k/s = thousand damage a second. 1% of him = 1.341M.

## TLDR

1. **In the calm, area spells leak onto the siphoners.** Mages, hunters, shadow and balance spend 174 caster seconds a pull on them while he is
   their target. Single target there: **6.9 s sooner a pull** (271; 6.8 s on all 83, better in 82), no walking, one existing hold to widen.
2. **Ignore the last wave a little earlier.** A wave grabbed at 40.4 to 41.0% costs 7.6 s and 0.07 dead, one at 41.1 to 42.5% costs 32 s and 1.2.
   Ignoring a wave when he is 20 s from 40% or less: **2.8 s a pull sooner, 0.29 to 0.11 dead** (83 pulls); 13 s in each pull that uses it.
3. **Together about 9 s of 293.** Nothing else I replayed gives more than 2 s without more damage, more walking or a rejected tactic.
4. **Fast or slow is luck first, deaths second.** One more called-for Val'kyr in waves 1 to 5 costs 12 s in all, one drop death there 12 s,
   no Bloodlust 29 s. The fastest quarter had 8.5 called-for and 1.4 dead in five waves, the slowest 10.6 and 3.7.
5. **The calm is not slow.** Its plateau is 222k/s, 13.2k a dealer; phase one averages 221 to 233k, 12.3k a dealer. 280k is only its opener.
6. **Drop deaths are worth 18 s a pull at most** (nobody ever dies of a drop, replayed). They come from waves with two or three to free.

## Changes, ranked

Replayed on recorded pulls, always against the same replay with nothing changed (that one is off by 0.6 s a pull).

| # | change | before to after | seconds a pull | lives a pull | walking | risk | starts in |
|---|---|---|---|---|---|---|---|
| 1 | no area spells while nobody called-for is carried or coming | 1.09M more off him | 6.9 (271), 6.8 (83) | 0.17 | none | low | `IsLkChannelHeld` |
| 1b | same, running channels not cut (first 3 s after a let-go stay) | | 5.4 (271), 5.5 (83) | 0.1 (**Estimate**) | none | low | same |
| 2 | ignore a wave when he is 20 s or less from 40% | 13 s less in a pull that uses it | 2.2 (271), 2.8 (83) | 0.18 | less | medium | `PUSH_PCT` |
| 2b | same at 24 s | | 2.8 (271), 4.2 (83) | 0.12 | less | medium | same |
| 2c | same, but a flat 42% instead of 41% | | 0.3 (271), 2.4 (83) | 0.14 | less | low | same |

- **Lives** in row 1 are drop deaths of waves that no longer come. Rows 1 and 2 add up almost fully (**Inference**: they touch different seconds).
- **Code for 1.** `src/Ai/Raid/ICC/LichKing/Jobs/LichKingTargets.cpp`, `IsLkChannelHeld`, is true in phase one only. Make it true in phase two too
while no called-for Val'kyr is carried or coming (left-alone ones do not count). The spell list is in `LichKingDefinition.cpp`,
"icc lich king channel hold": blizzard, hurricane, volley, mind sear, rain of fire. Add flamestrike, fan of knives and swipe (cat).
A hold only stops new casts. Running channels are cut by the class checks through `HasEnoughAoeTargets` (`src/Ai/Base/Value/TargetValue.cpp`),
which honours a strategy's `AppendTargetExclusions` of type `Aoe` (the ICC strategy has none): the way to 6.9 instead of 5.4 s.
**Trap:** siphoners also make up the count of three in a carry. Left out there too, area spells stop with one near (**Inference**): 3.6 s lost, see below.
- **Code for 2.** `Jobs/LichKingValkyrs.cpp`, `UpdateValkyrs`: `st.push` uses `PUSH_PCT` (41, `LichKingValkyrs.h`). Seconds to 40% =
(his health minus 40%) / (dealers on foot x 10.8k), taken here at the first grab. `push` starts only with nobody carried, so test it while she is
coming and allow for those 2.9 s. `LichKingCooldowns.cpp` reads `PUSH_PCT` too and should follow the same test.

## Where 293 s go (271, 22 finished pulls, mean)

| part | s | off him k/s | cost against 222k/s, s |
|---|---|---|---|
| before the first grab | 17.5 | 40 | 14 |
| somebody called | 116 | 81 | 74 |
| somebody carried, nobody called | 19 | 110 | 10 |
| nobody carried | 141 | 198 | 15, of it 10 in the first 8 s after a let-go |
| all | 293 | 39.8M | 113, the other 180 s are 39.8M at 222k/s |

Damage dealt a pull, 95M: him 39.8M, **siphoners 28.9M**, called one 16.4M, other carried ones 4.9M, left-alone ones 1.7M, before the grab 1.3M,
leftover spirits 1.7M. Best and worst: pull 71 (201 s) called 61 s, calm 239k/s; pull 81 (421 s) called 205 s, calm 128k/s.

### What a wave costs, by luck and by dealers alive

His loss from one grab to the next (45 s), all windows. "14 to 15" = dealers on foot at the grab.

| to free | 16+ on foot: M, dead (cycles) | 14 to 15 | 12 to 13 | 9 to 11 |
|---|---|---|---|---|
| 0 | 8.4, 0 (6) | 9.0, 0 (10) | 7.8, 0 (4) | 4.2, 0.5 (4) |
| 1 | 8.8, 0 (30) | 8.0, 0.02 (64) | 5.9, 0.21 (14) | 4.2, 0.44 (16) |
| 2 | 7.0, 0.19 (83) | 6.2, 0.45 (120) | 4.6, 1.02 (52) | 3.3, 1.46 (28) |
| 3 | 6.5, 0.93 (72) | 5.5, 1.30 (84) | 4.3, 2.43 (23) | 3.1, 2.69 (13) |

- **Luck:** how many of the three are warlocks, hunters or mages. Two to free instead of one costs 1.8M, about 8 s of calm damage.
- **Snowball:** each dead dealer slows the next carry. One dealer more alive from wave 1 on is worth 13 s, from wave 3 on 9 s, from wave 5 on 4 s.
- Regression on 83 finished pulls (R2 0.52): a called-for one in waves 1 to 5 +7.8 s (+-2.1), a drop death there +12.3 s (+-2.5),
  no Bloodlust (268) +29 s (+-8). Without the deaths in it, a called-for one is +12.3 s (+-2.1).
- What more damage would do: 10% more on the called one 7.4 s and 0.45 lives (271), 5.8 s and 0.34 (83). No free source of it found.

## Why the calm loses 200k and not 280k

- **280k is phase one's opener:** 283k/s from 100 to 90%, about 240k to 80%, 187k to 75%. Its average is 221 to 233k with 18 dealers;
  the calm has 16.7 on foot, that is 16k/s.
- **The calm by seconds after the last let-go** (14+ dealers, 271): 114k (0 to 2 s), 147, 187, 207 (6 to 8 s), then 218 to 227k.
- **The ramp** is 0.46M a wave (133 waves; 0.48M on 384 others). At the let-go melee are already 6.6 yd from him. They walk because he walks
  back to the camp from 19 yd out: 45 to 65% of them move for 4 s. 0.2 to 0.4M where he stood 8 to 24 yd out, 0.7M past 24.
- **Area spells on siphoners**, the part a rule can change. Share of casting time spent on them while he is the target (all but warlocks):

| Val'kyrs that let go so far | 0 to 3 | 4 to 6 | 7 to 9 | 10 to 13 | 14+ |
|---|---|---|---|---|---|
| time in area spells, % | 9 | 17 | 22 | 36 | 25 |

| spec | direct damage on him a single target second, k | an area second: him, siphoners | caster s a pull lost to area (271) |
|---|---|---|---|
| arcane mage | 14.6 | 5.8, 12.1 | 34 |
| shadow priest | 8.7 | 0.5, 34.3 | 28 |
| fire mage | 10.0 | 3.8, 7.3 | 25 |
| marksmanship / beast mastery / survival | 7.3 / 5.8 / 8.9 | 4.9 / 3.6 / 5.7 | 22 / 20 / 11 |
| balance | 12.7 | 4.7, 11.9 | 20 |
| frost mage | 10.4 | 5.1, 9.1 | 12 |

  **Cause:** the class triggers want three attackers within 8 yd of the target. A siphoner hangs 15 to 20 yd off him but has 8 yd of reach, so two of
  them and he are three. 87% of 4,150 area casts in the calm began with two or more inside those 16 yd, 14% of 16,715 single target casts.
  Damage on him falls with them, 0 to 3 let go against 14+: arcane 14.2 to 9.6k/s, fire 12.1 to 9.1, frost 12.0 to 7.9, shadow 12.4 to 9.4,
  marksmanship 10.3 to 7.9. Classes without the trigger hold: warrior 12.2 to 12.4, enhancement 14.0 to 13.5, elemental 13.8 to 12.9.
  Assassination (Fan of Knives 2.5 to 10.9 a minute, Mutilate 11.7 to 7.9) and cat (Swipe 1.8 to 8.7) lose about 1.2k; worth 0.6 s a pull.
- The rest of the 28.9M is no loss: 9.8M damage over time and 8.9M direct hits, nearly all side hits. Only 0.8M of those were aimed at a siphoner.

## In a carry area spells are right

The boss doc says so ("Area spells are not the leak") and round 48 rejected stopping them. **Both hold.** On the called one alone area spells look
bad (shadow 1.3k a second, fire 3.7k), but he is dragged along and takes 3 to 6k of the same second.
Replay: single target while only one called-for Val'kyr is near makes the carry 1.9 s a pull shorter and saves 0.1 lives, yet
phase two gets **3.6 s longer** (271; worse in 81 of 83). With two near also single: 9.6 s longer.

## The last wave

| his health at the grab | waves | s to the winter, median (range) | dead a wave |
|---|---|---|---|
| 40.4 to 41.0% (ignored today) | 14 | 7.6 (3 to 13) | 0.07 |
| 41.1 to 42.0% (fought) | 16 | 28 (12 to 40) | 1.31 |
| 42.1 to 42.5% (fought) | 16 | 35 (27 to 44) | 1.06 |
| 42.5 to 43.5% (fought) | 17 | 37 (24 to 48) | 1.00 |

- Ignored waves: 11.1k/s a dealer on foot (median of 14). The replay uses 10.8k and each Val'kyr's own recorded flight.
- Room: a called-for one is at 17 yd 7 s after the grab, 23 at 11 s, 33 at 15 s; at 15 s 5% are past 48.5 yd (849 first-called).

| ignore when he is this many s from 40% | pulls that use it, of 83 | s a pull | dead from there on |
|---|---|---|---|
| 16 | 8 | 1.3 | 0.13 to 0.04 |
| 20 | 18 | 2.8 | 0.29 to 0.11 |
| 24 | 28 | 4.2 | 0.41 to 0.29 |
| 28 | 40 | 5.8 | 0.55 to 0.59 |

- With 9k a dealer instead of 10.8k the rule fires less often (1.4 s at 22 s), it does not turn bad.
- **Risk:** with everybody on him the slows of the damage spells miss her. Ignored flights look the same up to 9 s (4 left by then), later is
  untested. So start at 20 s, stuns and slows go on as today.
- Leaving a wave halfway fires in no pull. The doc's 13 of 15 dead were waves dropped halfway.

## Drop deaths

135 in the 29 pulls of 271 (brief: 131 in 30), 571 in all 115.

- **By design, finished pulls:** A 4.2, B 2.0, C 4.2 (271); A 4.1, B 2.6, C 4.0 (83). C is not like B. All carry seven self-savers of 18, called-for
  ones differ by 7%, stun time by 10%: no reason found that a rule could use.
- **By class (271, died of grabbed):** retribution 16 of 38, death knight 15 of 40, warrior 14 of 22, rogue 12 of 39, elemental 11 of 26,
  shadow 10 of 20, enhancement 10 of 24, warlock 10 of 69, healing priest 9 of 51, balance 7 of 14, cat 6 of 17, hunter 3 of 52, mage 0 of 53.
- **How:**

| 271 | dead of 135 | why not at half in time |
|---|---|---|
| never called | 37 | third of three, or the raid too small: no damage left |
| called, over the edge above half | 66 | median 14 points short; within 5 points 12, within 10 points 22 |
| freed at half past the floor | 25 | r over 48 when she let go, one or two seconds late |
| left alone, spell failed | 5 | hunter 3, warlock 2 |
| freed over the floor, died after | 2 | |

- With 16 to 18 on foot the last let-go comes 10.5 s after the grab with one to free, 19 s with two, 23 s with three; the edge at 18 to 20 s.
  Freed at half: only one 89%, second of two 65%, third of three 30%.
- The second one gets a fifth less: ranged 6.3k/s against 8.4k on the first (22 yd off, he is not in the splash), melee 10.5k against 13.3k (a third walk).
- **They do shoot her:** 94.6% of dealer seconds from 1.5 s after the call are on her, 5.1% on him (she is out of reach).
- Seconds still (stunned) 6.2 to 6.7 a called one, slowed 5 to 13, at full speed under 2.
- **Hunters, mages, warlocks come back alone:** 152 of 157 left alone (271), 596 of 617 (all). Of 270 warlocks grabbed 30 were called because
  the circle was out of reach, 22 died; 12 for Metamorphosis, 6 died.

**What the figures say about round 71 (places apart, (238, 30)): for it.** The circle in reach would save about 0.2 warlocks a pull. A flight from 30 yd
out instead of 10 lasts 6 s instead of 11: 26 dealer seconds a pull, about 1.3 s (**Estimate**). Against: a warlock in Metamorphosis has 5 s less to be
freed, at most 0.05 a pull. It does not touch change 1: the triggers count around his place, not the caster's.

## AzerothCore PR #29103 (carry 6.0 yd/s, slowed 3.0)

Recorded flights stretched by 6.0/5.6, stuns, slows and damage as recorded, edge at 48.5 yd. More grabs over the edge:

| window | more over the edge | share of let-gos over the floor | a pull |
|---|---|---|---|
| 265 | 7 | 3.5% | 0.24 |
| 267 | 21 | 8.7% | 0.72 |
| 268 | 18 | 8.7% | 0.64 |
| 271 | 11 | 5.0% | 0.38 |
| all | 57 of 869 | 6.6% (3.9% of 1477 grabs to be freed) | 0.50 |

With the edge anywhere from 47.5 to 49 yd it is 51 to 57. By the value of a life above that is 2 to 6 s a pull (**Estimate**). Not priced: she is out
of shooting range sooner, siphoners return sooner. Those left alone are not affected.

## Looked at and left out

| idea | replayed or measured | why out |
|---|---|---|
| single target on the called one in a carry | 3.6 s longer (22 pulls) | he loses the splash |
| any other order of calling | best order with hindsight 0.38 lives a pull (271), 0.45 (86) | a rule gets a part; shortest flight first is worse |
| longer stuns | 2 s more flight each: 1.4 s, 0.28 lives (271); 0.6 s, 0.21 (265, 267) | she stands 6 s already, all stuns share one diminishing group |
| ranged stop a cast at the let-go | 21 s of single target casts a pull end on a freed one | 0.23M, 1 s |
| damage cooldowns sooner | 78 to 100% of the possible casts are made (65 pulls) | small; only Rapid Fire of two hunter specs is at 50% |
| cut his walk back after a let-go | ramp 2.1M a pull, 10 s | the camp must stand again before the next grab, the walk is owed |
| drag him closer to her | he is within 10 yd for 70% of called time; the rest is worth 4 s at best | more walking for tank and melee |
| ranged on him instead of the leftover spirit | 2.0M of spirit health a pull | same damage owed, only moved |

## Open

- **A leftover spirit at the ring's break costs 1.6M, about 8 s:** 17 of 115 pulls had none and took 2.1M off him before the first grab,
  the others 0.5M. Whether the first winter can kill it without giving up as much belongs to the winter's sheet.
- Row 1 swaps an area second for the spec's own direct hits a single target second, measured in the calm. Damage over time is not added, so
  shadow and balance may gain more.
- What a life at 40% is worth after phase two is not in these figures. Phase two alone gives 4 to 13 s a dealer.
- Scripts and caches: `D:/OBSRecordings/lich-king-study/replay4/h2/` (`sim.py` replay, `rates.py` rates, `push2.py` and `push4.py` last wave,
  `luck.py`, `near.py`, `ramp.py`, `speed.py` PR).
