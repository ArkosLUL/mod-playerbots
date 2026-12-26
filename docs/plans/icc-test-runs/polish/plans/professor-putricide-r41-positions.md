# Professor Putricide 25H, round 41: where ranged and healers stand

Read: window 220's 30 pulls of build `7a4835dc6`. A bot-second is one bot walking for one second; about 20 of them cost one
second of kill time. Marks: `measured`, `sourced`, `guess`; replay figures
are named as such.

## 1. Answer

- **Do not spend a night on this.** No layout wins more than about 2 s of a 7:05 kill safely (`guess`, from measured parts).
- One change is sound but small: let ranged keep their place up to 36 yd from him (hunters 41) instead of 30 (35).
- It cuts their walking by a median 9%, in phases 2 and 3 by 17%, there in all 27 pulls that got so far (replay). Healers gain
  nothing.
- Its cost: they stand farther out, where they dealt 8% less in phase 2 (`measured`). Let it ride along with another build.
- The ooze stack and the transition home stay as they are. No round 39 change needs to go back out.

## 2. Round 39, judged

All `measured` by the boss reader's `--window` over the 30 pulls. 25 of 30 are clean (aim 14).

| Change | Aim | Now | Verdict |
|---|---|---|---|
| 1 no crossing with an add | 2 of 60 | 2 of 57 | holds |
| 2 transition home | 60% there; ranged/healers 82/86, 95/89 yd a minute | 72, 71%; 153/133, 151/118 | holds, walking aim missed; 4.6 healers near his tank (aim 3.4) |
| 3 twelve to an eruption | 9 or fewer hit: 24, 36%; under 20% of the called miss | 30, 29%; 11% | holds, 80% short of its aim (back-out 34%) |
| 4 place where a dodge ends | 3 new places a minute | 3.0; 9 Unbound Plague deaths in 30 pulls | holds |
| 5 melee nearest behind him | 180 yd a minute; 50% by the ooze | 184 in phase 2, 132 in 3; 97%; 1.0 s a minute in slime | holds |
| 6 he moves when forced | 90 yd a minute | 73 in phase 2, 105 in 3; no slime deaths | holds, phase 3 short |
| 7 bites within 13 yd | 90%, slime 9 yd | 96%, 6 yd | holds |

## 3. The three questions

**Why does the place move when nothing threatens it?** Walking behind each cause of a new place, ranged, bot-seconds a pull
(`measured`):

| Cause | Seconds | Needed? |
|---|---|---|
| Over 14 yd from home in a transition | 126 | Yes, for the ooze: see below |
| Out of reach of him | 102 | 54 not: he was up to 9 yd past our limit, still in casting range |
| Thrown or standing past the room's edge | 54 | Yes |
| Out of reach of a live ooze | 45 | By ruling (362 c); dropping it saves 0 to 14 replayed |
| A slime | 28 | Yes |
| Hunter too close to him | 19 | Yes, he can't shoot |
| Spacing by a plague carrier | 18 | By ruling (422) |

Our limit ignores his size. The server adds his combat reach of 7.8 yd and the bot's 1.5 to every spell's range, so a 30 yd
spell reaches 39.3 yd (`sourced`: boss doc line 31, core `Spell.cpp:7542`). Shadow Bolt was cast at him from up to 39 yd
(`measured`).

**What does the stack's walk cost, and what does it save?** The walks reader does not know that the eruption is shared, so its
"88 to 92% not needed" is too high: counting sharers it is 64% (12 wanted) to 78% (10 wanted).

- Cost: 175 bot-seconds a pull, ranged and healers, at most about 8 s of kill time (`guess`).
- 50 had no eruption after them: the ooze died or picked again. 38 were needed to make 10 sharers, 62 to make 12
  (`measured`).
- Without the walkers 302 of 428 eruptions would have hit 9 or fewer, not 114, and 106 would have hit 5 or fewer, not 37.
- Deaths by eruption: 22 in the 37 on 5 or fewer, 8 in the 77 on 6 to 9, none in the 314 on 10 or more (`measured`).
- So the stack stays: the spare walkers can't be told apart beforehand, and calling fewer won under 1 s (C below).

**Which places let them stand longest?**

| Phase | Role | Place | Who walks, when |
|---|---|---|---|
| 1, 2, 3 | ranged | where the last dodge or throw left them, within 36 yd of him (hunters 41) or 30 (35) of a live ooze | only when he settles farther out: to the nearest clear point 33 (38) yd from him |
| 1, 2, 3 | healers | as today, within 34.5 yd of the tank | as today |
| Both transitions | both | home (4364.6, 3225.6), as today | back to 9 yd once over 14 yd off, as today |

**Places that need navprobe:** none: no new absolute place, and derived points stay inside today's floor check.

## 4. Replay

Every ranged and healer bot was moved by a copy of today's rules through all 30 pulls. Slimes and goo aimed at a bot land where
the replay puts it. He, tanks and melee stay as recorded. Six runs a pull. Scripts: `sim.py`, `grid.py`,
`g2.py`, `fin.py`, `need.py` in the scratch folder `professor-putricide-r41`.

**How close it comes:** distance from him matches within 1.5 yd at every quartile, eruptions on 9 or fewer within 4 points from 80%
on (phase 1: 25% against 15). But ranged walk 78% of the recorded yards (phase 1: 75%, phase 2: 68%, the rest 84 to 86%), healers
75%. **That misses the one-fifth rule**, and I could not close it: too little walking to the stack, for the plague and after him.
It also takes too many blasts (7.4 a pull, recorded 1.7) and goo hits (2.0, 0.7). Trust the change between two replays, not totals.

| Layout | Ranged / healers walking, bot-s a pull | Phase 2, 3 ranged yd a minute | 9 or fewer hit: phase 1 / 80% / 2 / 35% | Kill time won (`guess`) |
|---|---|---|---|---|
| Recorded | 744 / 336 | 53, 72 | 15 / 29 / 22 / 29% | |
| Today, replayed | 547 / 227 | 36, 62 | 25 / 33 / 24 / 26% | |
| **A: 36 (41) yd of him** | 492 / 224 | 30, 51 | 23 / 32 / 26 / 27% | **1 to 2 s** |
| B: A, and home kept to 20 yd, back to 14 | 440 / 208 | 30, 50 | 23 / **39** / 27 / **34**% | 3 s more at best |
| C: 8 sharers in phases 1 and 2 | 532 / 223 | 35, 61 | 30 / 33 / 28 / 27% | under 1 s |
| No stack | 425 / 205 | 28, 63 | 44 / 58 / 39 / 59% | more small hits |
| No home | 439 / 177 | 37, 65 | 23 / 54 / 26 / 54% | more small hits |

- **Price** (`measured`): a walked second costs a ranged bot 0.9 s of its damage in phases 2 and 3. Ranged deal 53% of the raid's
  216k a second in phase 2, so one bot-second is about 0.05 s of kill.
- **The ceiling:** ranged walk 360 recorded bot-seconds in phases 2 and 3, kites aside: about 18 s of kill if every one went, 12 s
  for the 251 the reader calls not needed.
- **Why B loses:** its extra saving falls in the transitions, whose length he sets himself. It takes hits on 9 or fewer at 80% past
  round 39's back-out of 34%.
- Tried, no gain: 38 (43) yd, picks farther from slimes, healers to 37.5 yd, 10 sharers, none called from over 10 or 15 yd.

**Where A does worse than today:** over a whole pull the worst one walks 4% more. Ranged stand 30 to 39 yd from him for 226
bot-seconds of phase 2 instead of 32. Bots settled at 30 to 36 yd there dealt 92% of their own rate at 9 to 27 yd (42 bots, wide
spread); in phase 3 no loss showed. That eats about a third of the gain. Phase 2 eruptions on 9 or fewer rise by 2 points.

**What the replay cannot show:** healing, deaths, his answer to slimes that land elsewhere, kill time itself.

## 5. What to change in the code

1. `Jobs/PutricideStands.cpp:696`: `aim.reach` for him becomes 36 (hunters 41), two new constants beside
   `Jobs/PutricideCommon.h:85`. In the `if (ooze)` block at `:700` set it back to `PpRangedReach(bot)`.
2. Leave `PpRangedReach` and `Jobs/PutricideTargets.cpp:174` alone: they pick adds, whose combat reach is only 2.
3. Tool only, worth doing now: `tools/botobs/bosses/professor_putricide.py` has no `WALK_JOBS`. Adding
   `{"icc putricide stack": "shares the eruption"}` stops the scoreboard from sending the next round after the stack. Home walks are
   misread too.

## 6. How the test decides

Kill time will not show A: the designs alone differ by 17 s. If it rides along, read `--window`:

| Figure | Now | Aim | Back out |
|---|---|---|---|
| 422.4 yards a bot-minute in the phases, ranged and healers | 55 | 50 | 55 or more |
| Eruptions on 9 or fewer in phases 1 and 2 | 45 of 196 (23%) | same | over 30% |

## 7. For the user

- **Rulings in the way:** none. Walking into reach of a live ooze (362 c) costs 0 to 14 replayed bot-seconds a pull, under 1 s of kill.
- **Where more time may lie, not studied here:** melee walk 855 bot-seconds a pull in phases 2 and 3, 250 not needed by
  the reader, about 10 s of kill (`guess`). The holds before 80 and 35% last 52 s a pull (`measured`);
  what they cost was not worked out.
