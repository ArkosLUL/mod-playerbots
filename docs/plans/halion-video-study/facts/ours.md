# Our heroic Halion pulls, measured

25H, test window 225 (2026-12-25), build `5f85eeacb`: 34 pulls, 22 of them counted (the rest froze as the raids loaded), **no kill**, best 15%, 18% and 26%
left. Causes below use all 34 unless it says "counted". Heal figures are without overhealing. **Estimate** = worked out, not read. Scripts: `replay/README`.

## TLDR

1. **A bug ended 9 of the 22 counted pulls at 0:35 to 0:48:** the Ember tank's area taunt also turned Halion on the raid. The running round (Halion r3)
   already fixes it, so everything below looks at what comes after it.
2. **After that, a tank's death ends the pull.** In all 19 pulls that brought 20 or more players to phase three a tank died 7 to 167 s into it. A median 2
   players were dead before him, 19 more followed within 40 s. Eleven times it was the inside tank, six times the outside one, twice the Ember tank. The
   adds then kill the ranged, because the Ember tank leaves them to take the dragon.
3. **The inside tank falls from 80% to dead in 3.2 s** (39 falls): 79k of damage against 14k healed. Averages are fine (he takes 8.7k a second and is healed
   for 8.9k), so more healing on the raid's level does not help. He must be full when the hit comes, and in the videos he is: their next big hit finds the
   tank under 80% in 5% and 8% of cases (phase two, three), ours in 20% and 16% ([inside](kills-inside.md)).
4. **Four things make his hits bigger, faster or unanswered, and each has a cheap answer:** nobody weakens the inside dragon unless a paladin tanks it
   (hits 15% bigger; the raid's own retribution paladins lack the talent for it), melee stand in its front half (hits come 14% faster, often in pairs),
   Earth Shield stays on the tank outside, and the holy paladin stands outside with nobody to heal.
5. **Replayed on the real deaths:** all four together survive 90% of the killing blows inside, 100% outside. **Predictive healing alone** (heals started
   before the hit) with the paladin inside: 96% in phase two, 92% in phase three, 82% outside.
6. **The race is lost by seconds even with nobody dead:** about 8:05 against the Berserk at 8:00. The third meteor of phase one comes with Halion at 78.5%.

## 1. What ends a pull

| Counted pulls (22) | |
|---|---|
| Area taunt in phase one: turned on the raid for 6 s | cast in 22, turned in 20, three or more dead in 9, 86 dead |
| Pull itself: someone other than the tank dies in the first 13 s | 3 (healer dead at 0:01 in two) |
| First tank inside dead in phase two | 5 |
| Reached phase three with 20 or more | 11 |

First tank to die in phase three, all pulls with 20 or more alive at its start: 7, 11, 27, 30, 32, 42, 44, 46, 51, 56, 61, 68, 69, 77, 78, 107, 108, 138 and
167 s in. Corporeality is not the cause: even or one step off for 85% of the time, and even in 7 of those 19 deaths. Not started by a tank: 134 (seven dead in
a Consumption patch on the way out, being fixed), 22 and 3 (Embers and the Inferno on the ranged), 12.

## 2. Why the tank inside dies

**Hits** (median and one in ten, thousands, no cooldown running): swing 38 / 45, Cleave 26 / 31, breath 27 / 33. Tank health 57 to 65, a bear about 50. So
two swings and anything else kill him from full. In phase three a swing grows to 42 / 49 at step 6 and 46 / 57 at step 7.

**a. Nobody weakens the inside dragon.** Demoralizing Shout, Demoralizing Roar or Vindication cut attack power, and attack power is a quarter of a boss's
hit in our core (`Creature::CalculateMinMaxDamage`, `creature_classlevelstats` 805 / 14 against a base of 177).

| Swing, phases one and two | without | with | |
|---|---|---|---|
| Paladin tank, Vindication, outside | 38.8 | 32.6 | -16% |
| Warrior tank, his shout, outside | 37.0 | 31.7 | -14% |
| Paladin tank, inside | 38.5 | 32.8 | -15% |

| Share of the time it is on him | paladin tanks | warrior tanks | death knight tanks |
|---|---|---|---|
| Outside, phase one | 71% | 66% | |
| Inside, phase two | 53% | **0%** (11 pulls) | **0%** (8 pulls) |
| Outside, phase three | 57% | 24% | |
| Inside, phase three | 67% | **0%** | **0%** |

The warrior's shout sits below Devastate and Revenge in `TankWarriorStrategy::getDefaultActions`, so against one target he hardly ever gets to it. A death
knight has no such spell. **All 34 raids bring a retribution paladin, inside in every phase two and in 16 of 23 phase threes, and not one of the 36 has a
point in Vindication** (`character_talent`; template `Playerbots.PremadeSpecLink.2.2.80`, retribution tree digit 6). They hold Improved Blessing of Might 2/2
and Pursuit of Justice 2/2 instead; the protection template has Vindication 2/2. A warlock (Curse of Weakness), a fury warrior or a druid tank could do it
too. **This is shared, so other bosses have the same gap:** Marrowgar, the Lich King and Mimiron are weakened 31 to 71% of the time (`apall.py`).

**b. Melee stand in his front half.** The group stands 90° off his mouth with 12° of columns each way, so half of the melee are in front of his shoulder. A
boss parries attacks from the front half (14% less expertise), and in our core each parried white hit shortens his next swing by up to 40%
(`Unit::DealMeleeDamage`; Halion has no `NO_PARRY_HASTEN` flag, 12 of 19 other raid bosses checked do).

| | Outside, phase one | Inside, phase two | Inside, phase three |
|---|---|---|---|
| Melee's angle off his mouth, median | 114° | 86° | 85° |
| Melee time in his front half | 3% | **60%** | **63%** |

| Melee in front as he swings, phase two | 1 to 2 | 3 to 4 | 5 to 6 | 7 or more |
|---|---|---|---|---|
| Swings that came early (under 1.7 s) | 15% | 44% | 59% | **74%** |
| Mean time from hit to hit, ms | 1771 | 1560 | 1492 | **1394** |

Outside with no melee in front: 16% early, 1781 ms. (109 pairs of hits inside, few but in order.) It also costs those melee about 7% of their damage.

**Why 90°.** Tank and group stand in neighbouring gaps of a cross of beams. The tank rests with the approaching beam 30° behind him, the group with 34.5°,
and that difference sets the angle. In a simple model (`gapsim.py`, Estimate) a tank who rests at 45 to 50° puts the group 98 to 105° off the mouth: melee in
front 20% to 3% of the time, **no extra walking for either**, since each volley forces the same 58° of steps wherever they rest.

**c. Earth Shield stays outside.** 83% on the outside tank in phase one, **1% on the inside tank in phase two**, 0% in phase three. The class node aims at the
*main tank* (`EarthShieldOnMainTankTrigger`), who is outside, while the shaman is inside. It heals 6.5k at a hit, at most every 3.5 s.
Beacon of Light has the same fault waiting: `PaladinTankToBeaconValue` compares distance and sight, not the realm (`phaseMask`), and moves only to a tank 75
points lower, so a paladin who goes inside would keep it on the tank outside.

**d. The holy paladin has nobody to heal for two minutes.** He stays outside through phase two: 7 casts a minute, 160 healed a second, in all 30 pulls. His
Holy Light heals for 23k and takes him 1.2 to 1.5 s. No other healer has anything like it: the druid's Nourish 12k, the priest's Greater Heal 16k, the
shaman's Chain Heal 14k. Little needs him outside: the last add is dead a median 7.5 s and at most 19 s into phase two, and the tanks there stay at 94% and
up.

**e. Our heals do not fill him.** The first heal after a big hit comes as soon as in the videos, but theirs has him back at 90% in 0.7 to 1.3 s, ours in
2.0 s and one time in ten in 4.9 s. While he stands at 80% or more, 9 to 19% of the inside healers' casts are for him; under 50% it is 34% (Discipline) to
61%. They cast 80 to 86% of the time, on the raid, which stands at 75 to 91%. A big direct heal lands on him about every 1.6 s if Chain Heal counts, every 5 s
without it. The fork's *predictive tank healing* (`RaidPredictiveHealing.h`) starts such heals before the hit and is not wired up for Halion.

**f. Cooldowns cover a third to a half of the time:** inside in phase two 49% (death knight, warrior), 33% (paladin); in phase three 35, 10 and 27%.

**Replay of the deaths** (`save.py`): the last 15 s of each tank whom a dragon killed with 15 or more alive, with one thing changed. An upper limit: it only
asks whether he lives through that blow.

| Change | Inside (23) | Outside (11) |
|---|---|---|
| Hits 14.5% smaller whenever nothing weakened him | 43% live | 9% |
| No hits brought forward by a parry | 9% | 14% |
| Earth Shield on him | 39% | 18% |
| These three | 63% | 45% |
| One paladin casting Holy Light on him without a break | 83% | 98% |
| All four | **90%** | **100%** |

**Replay of predictive healing** (`ahead.py`, same deaths by place): the healers in reach start their real heals so that they land just after the forecast
hits, with their real sizes and cast times; share of the killing bursts he lives through.

| | Inside, phase two (8) | Inside, phase three (15) | Outside (10) |
|---|---|---|---|
| As it was | 12% | 0% | 10% |
| Forecast sees the next swings | 62% | 78% | 67% |
| and the breath while he casts it (2 s) | 62% | 87% | 72% |
| and a Cleave that is due (8 to 10 s after the last) | 61% | 84% | **82%** |
| No forecast, paladin inside with Beacon on the tank | **92%** | 71% | 10% |
| Paladin inside and all three forecasts | **96%** | **92%** | 82% |
| The same with weaker hits, melee behind him and Earth Shield | 100% | 93% | 81% |

- Swings are worth it for both dragons and for the Inferno on Halion's tank. Meteor Strike and the beams are walked out of, not healed.
- A lane's own count reaches less, from all 114 tank deaths: 50% saved at most, 34% by a single heal; in 46 no healer lived in reach any more. Of the first
  deaths of a pull 7 of 11.
- The forecast also names the hits no heal can stop (`afterSpikes`), the moment for a cooldown or an external. Not replayed: in 12 of 19 falls inside the
  tank had no button left.

**Who heals where in phase three** (`split3.py`, all three forecasts on)

| | Inside | Outside |
|---|---|---|
| Paladin and Discipline outside, as now | 93% | **77%** |
| Paladin inside to the end, shaman outside | 93% | 72% |
| Paladin inside to the end, holy priest outside | 93% | 60% |

So the paladin belongs inside for phase two only.

**He can't leave before 50%, so somebody else has to be outside then** (`swap.py`). The way out opens with the split at 50%
(`spell_halion_twilight_division`), and at that moment Halion outside wakes: his first hit comes 0.2 s later (median), 47k in the first 5 s on a tank of 57 to
65k. The first healer to walk out heals 2 to 21 s after 50% (median 8), because he waits for the beams.

| In phase two | Inside tank lives through the killing burst | Outside tank lives through the first 25 s after 50% (19 pulls) |
|---|---|---|
| Paladin outside, Discipline inside, as now | 62% | 94% |
| **They change places** | **96%** | 88% |
| Both inside | 96% | **51%** |

All with the forecast on. Priest shields are not in the replay, so Discipline is worth a little more than shown wherever he stands.

## 3. The race

Pace with 23 or more alive, damage a second: phase one 229k (71k of it into adds), phase two 180k, phase three 202k (38k into adds). Halion has 76.1M here,
1.3 times the original.

| | Seconds |
|---|---|
| Phase one, 100 to 75% | 123 |
| Wait at the portal for the adds | 8 |
| Phase two, 75 to 50% | 113 |
| Phase three at the pace seen (the dragons' shared health at 156k a second) | about 244 |
| **Sum** | **about 8:05**, Berserk 8:00 |

**The third meteor.** It is marked at 1:38 to 1:47 with Halion at 78.5% [76.7 to 82] and lands with him at 77.1%. It brings an Inferno and six Embers, 2.66M
of health, 12 s of the raid's damage, and the wait at the portal. **Once it is marked its adds come whatever his health** (`boss_halion.cpp:240-250`).
Heroism early in phase one would add 3.5 points: under 75% before the mark in 10 of 21 pulls, about 20 s saved in those, so 10 s on average (Estimate).
Heroism is worth the same damage wherever it falls.

**Compared with the videos** ([outside](kills-outside.md)): our raid does as much damage as theirs or more (158k a second on him against 145 to 174k in phase
one, 168k against 122 to 159k in two, 156k against 105 to 135k in three). Seven of nine kills of 2010 took 7:29 to 7:58 at 58.6M. At that health ours would
take about 6:15.

## 4. Healers by place

| | Phase one | Phase two | Phase three |
|---|---|---|---|
| Holy paladin | out | **out, idle** | out |
| Discipline priest | out | in | out |
| Holy priest, restoration druid, restoration shaman | out | in | in |

Healed a second in phase three: druid 10.6k, shaman 8.9k, holy priest 8.9k, paladin 7.4k, Discipline 3.3k plus shields.

## 5. Walking

Healers and damage dealers walk 13 to 16% of the time. `rs halion stand` is the biggest cost: 90 walks a pull by ranged, 99% not needed, 75 s of casting time
a pull for all of them together, 0.4% of the raid's time. No lever for a kill, a later round's work.
