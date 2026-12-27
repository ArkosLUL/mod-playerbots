# Halion 25 heroic, ours: where the time goes and what ends a raid

Measured 2026-12-27 for the [study](../halion-breakthrough-study.PLAN.md) on 150 pulls: **A** = 90 pulls of the builds of rounds 9 and 10 (19 kills), **B** =
60 pulls of round 11, window 255 (3 kills). Scripts in `D:/OBSRecordings/halion-study/replay2/`, named in brackets; `PK=pk11` picks B. "Points" are percent of
his 76.1M health. A raid "breaks" at the first death of a run that takes six in 45 s. **Estimate** and **replay** mark what is worked out.

## TLDR

1. **While a wave lives nobody hits Halion.** Melee have an Ember as target 80 to 85% of that time, ranged the Inferno 63%, then an Ember 24%. Half of the
   raid's pace on him is gone. In all seven raids filmed by a melee player that player stays on him, and he loses a fifth of his rate.
2. **75% comes 14 s after the third meteor's mark** (118 s against 104), 33 s after it in B. All 18 filmed raids are before it.
3. **The burn from 7:20 is none:** he loses the same 131 to 146k a second as before. Area spells still go into Embers.
4. **Raids break in phase three, 10 to 24% of them per half minute from 5:00 on.** A dead tank decides most: 86 first tank deaths with 18 or more up, 3 wins.
5. **Speed alone is worth about eight points of kill rate:** 19 s sooner turns 21% kills into 29% (A). His health decides the rest (section 6).
6. **Round 11 is a step back:** 3 kills in 60, its waves live longer, 75% comes 16 s later.

## 1. Who turns away (`turn.py`, `cost.py`)

Phase one, a wave alive (from 6 s after its first add), A:

| | Target Halion | Inferno | Ember | Keeps of his pace on Halion |
|---|---|---|---|---|
| Rogues | 11 to 12% | 0 | 80% | 33 and 44% |
| Death knight dealers | 7% | 0 | 84% | 40 and 64% |
| Enhancement shaman | 9% | 0 | 82% | 34% |
| Retribution paladin | 7% | 0 | 83% | 52% |
| Cat | 5% | 0 | 85% | 50% |
| Ranged | 2 to 13% | 61 to 72% | 14 to 26% | 34 to 72% |
| **All** | | | | **50%** (B 46%), 4.0 points a pull (B 6.5) |

- Damage on Halion falls from about 190k a second to 66 to 83k at a wave's worst (seconds 40 to 45 and 80 to 85). A filmed raid of the same total damage
  (370k a second with the area spells) keeps about 130k on him ([video](videos-start.md)).
- **Ember damage:** ranged 44%, melee by area spells 31%, melee by swings and single attacks 24%. Without that last part an Ember would live about 1.3 times
  as long, some 20 s in phase one instead of 15.5 (Estimate).
- **The area spells would stop with only the target changed** (`trig.py`). `AoeTrigger` counts enemies within 8 yards of the middle of the bot's target, and
  the Embers stand 11.8 yards from Halion's (15.1 in phase three). "medium aoe" would fire 25 to 52% of a wave's life in phase one, 3 to 11% in phase three
  (the range is an Ember's own reach, taken as 0 to 3 yards). Each melee has 3 or more Embers within 8 yards **of himself** 65 to 80% of phase one.
- Phase three, outside: the same, 48% kept, 4.0 points a pull. One or two melee stand there, the rest is ranged on the Inferno.

**Replay, phase one** (`melee.py`): 70% of what the melee lose is given back; their area spells go on.

| | 75%, median (A) | Sooner | Before the third mark | B |
|---|---|---|---|---|
| Today | 1:58.7 | | 0% | 2:15.9 |
| Melee stay on him | 1:50.5 | 8 s | 10% | 1:57, 16 s sooner |
| and the pre-pull countdown (0.9 points) | 1:47 | 12 s | 24% | 1:54 |
| and nobody hits the second wave's Embers before 75% | 1:45 | 14 s | 40% | 1:52 |
| Melee stay, pre-pull, Heroism at the pull (2 points) | 1:39.5 | 19 s | **88%** | 1:45, 45% |

## 2. Embers (`emb.py`, `awake.py`, core)

- Six a wave, 263k health each, five or six waves in phase three. One swing on a tank 1.7k every 2.4 s, about half of them avoided: **0.35k a second each.**
  Measured on one tank: 6 cost 2k, 10 cost 3.6k, 18 cost 6.5k a second.
- **Awaken Flames (within 15 yards of an Inferno) never made a swing bigger:** 1.61 to 1.69k at 0 to 9 stacks. It makes them tougher: 263k, 341k, 413k, 447k,
  483k damage to kill at 0 to 4 stacks. It never runs out. In phase one an Ember ends with 2.8 stacks (median).
- **They go Berserk 120 s after they appear.** Those of the waves at 6:42 and 7:22 never do before 8:00.
- **Replay** (`clock.py`, `clock_cut.py`; 28 raids of A whole at 8:00, 15 of them dead by then in the replay's clock; 70% of the gap given back):

| Embers left alone if they appear after | Waves | Kill sooner | Dead before 8:00 |
|---|---|---|---|
| never (today) | | | 15 of 28 |
| 7:16 | 1 | 1 s | 16 |
| **6:36** | 2 | 7 s | **23** |
| 5:56 | 3 | 10 s | 23 |

- **Sides** (`split.py`): 6 dealers inside do 70k a second on him, 11 outside could do 109k and do 68k, because the rest goes into adds. That is what keeps
  the dragons balanced. Without Embers one more melee fits inside. Melee deal more there: cat 13.0k against 8.6k, others 11 to 12k against 9 to 10k.

## 3. The opening (`opener.py`)

The pre-pull countdown (32 pulls of round 10 against 28 beside them without it): 215k instead of 150k a second at second 8, 78.2% instead of 78.9 to 79.3% at
100 s, 75% 3 to 6 s sooner. Kills 5 of 32 against 6 of 28, no verdict.

## 4. How raids break (`haz.py`, `chain.py`, `crit.py`, `relief.py`, `raised.py`, `tankdie.py`)

- Share that break per half minute, A: under 5% until 4:00, 7 to 13% until 6:00, 15 to 24% until 7:30. B: 17 to 35% from 5:00 on.
- First deaths of a break: ranged outside 29 of 115, the inside tank 23, healers inside 17, melee inside 12, the outside tank 10. In B half of the raid's
  deaths outside before the sixth are the Inferno's (67 of 135).
- **A dead tank:** 43 inside and 43 outside in 150 pulls with 18 or more up, 3 kills. Inside he goes from 86% to dead in 3 s by two swings, or a swing and a
  Cleave (88k). All his buttons and the healers' externals were used up in nearly every case.
- **His soulstone raises him in 0.3 s, but outside:** dying ends the Twilight Realm aura (26 of 26). The next tank has the inside dragon after 8.7 s (A), 6.4
  s (B).
- Healers' mana inside falls to 10 to 20% late, but raids that break have no less of it than others at that minute (rank 0.47 and 0.54, 0.5 = no link).
- Consumption, B: healers that die carrying it 7 of 99 (15 of 166 in A).

## 5. Judgement of Light (`jol.py`)

In phase two it heals 700 a second on a death knight or rogue, 230 to 500 on other melee, 140 to 200 (useful) on the tank. In phase three it is on the outside
dragon: the holy paladin judges it, the retribution paladins inside judge Wisdom. On the inside dragon it would heal about 3.0k a second, beside 29k healed
there now: a tenth more (replay). Three filmed raids prove it inside, Wisdom is inside in 6 of 6 ([video](videos-end.md)).

## 6. What speed and health are worth (`worth.py`, replay)

A pull counts as a kill if he is dead before the raid breaks or 8:00.

| Kill sooner by | His health x1.3 (now) | x1.25 | x1.2 | x1.15 | x1.1 | x1.0 (original) |
|---|---|---|---|---|---|---|
| 0 s | 21% | 29% | 36% | 40% | 44% | 59% |
| 12 s | 29% | 32% | 40% | 42% | 48% | 64% |
| 19 s | 29% | 34% | 40% | 42% | 53% | 64% |
| 28 s | 31% | 38% | 41% | 47% | 56% | 70% |

B: 5% now, 10% with 19 s, 15% at x1.2, 47% at x1.0.

## 7. Tried in a replay and turned down

| Idea | Result |
|---|---|
| Save the tank's buttons until a hit leaves him where the next one could kill (`policy.py`) | **Worse.** Inside 41 to 51 tank deaths instead of 30, outside 37 to 42 instead of 25 (the replay of today's play gives 30 and 25, recorded 26 and 24) |
| A retribution paladin bridges the time without a tank: Divine Shield, then a taunt (`bubble.py`, `gap.py`) | The core allows it (`ThreatManager.cpp:125`), and it cuts the time without a tank by a third. But a new tank within 6 s won 1 of 11: he dies himself after 23 to 29 s |
| Taunts or a drill after 8:00 (`bers.py`) | The Berserk's second spell 64112 makes him immune to taunts |
| Mana for the healers inside | No link with breaking (section 4) |
| Hold the Embers of both early waves until 75% | 2 to 3 s more than leaving them to area damage, and no filmed raid does it |
| Leave all Embers in phase three alone | They go Berserk after 120 s |
