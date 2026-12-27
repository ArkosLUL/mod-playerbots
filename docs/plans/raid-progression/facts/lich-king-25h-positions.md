# The Lich King, 25 heroic, phase one: where ranged and healers stand

28 pulls of window 217, one build (`9bf26f496`), no freeze over 0.6 s. Phase one: the pull to his 70%, median 182 s. Scripts are in `lich-king-25h-positions-replay/`; `extract.py` parses the pulls into `p1.pkl` (130 MB, not kept).

## 1. Answer

- **Keep one shared camp and the ring walk, but start it at the third stop (M3).** The camp stands there for the first three rows of the walk, then goes M4 to M9 as today. A trap on the camp no longer slides the whole camp; only bots within 5 yd of it step off.
- **Saves**, in the replay: ranged 23.3 to 14.6 s of walking a pull, healers 24.6 to 15.8 s. That is about 4 to 5 s of casting a bot, better in 28 of 28 pulls (`measured`).
- **Costs:** the camp stays nearer to armed traps, so one careless step can hit all 15 instead of about 9.
- **Smaller camps gain nothing.** Two camps from M3 walk as much as one (14.5 and 15.4 s) and put more bots in Shockwaves. Most of the walking is the length of the ring, not the traps.
- **It needs the user's yes:** decision 386 says everyone steps at each trap; here the camp sits out the first two steps.

It is a small gain in a phase that already works: 8 deaths in 28 pulls, median 0 (`measured`, `base.py`).

## 2. The layout

| Role | Place | Who walks, when | How far | Why |
|---|---|---|---|---|
| Ranged, healers | M3 (114°, 22 yd), from the intro to the third step (about 0:49) | only bots within 5 yd of a trap, then back to their seat | a few yards | M3 is 16, 11 and 18 yd from his first three places, and 12, 12 and 17 yd from the pile's |
| Ranged, healers | then M4, M5, M6, M6, M7, M8, M9, seats as today | all, at the same steps as today | 10 to 16 yd | keeps them between him and the pile, and ends beside the winter groups |
| Him, both tanks, melee, Shamblings | unchanged | as today | as today | the replay cannot move them |

**First winter:** the camp ends at M9 at the same step as today, so it is no worse placed.

**For navprobe:** no new stop. Three new sight lines from M3: to O1 (139°, 33), to I1 (147°, 16) and to the opening spot (180°, 30). `Sight unchecked`.

### Where today's walking comes from (`measured`, `decomp.py`)

Seconds a ranged bot spends on stand, trap and plague walks a pull, 26.6 in all:

| Cause | s |
|---|---|
| Step, trap at the camp | 12.2 |
| Step, trap only at him or the pile | 6.9 |
| Walk from M2 back to M1 at 0:00 | 2.8 |
| Camp slides off a trap | 1.8 |
| Everything else | 3.0 |

- The camp waits for the pull at M2, walks 18 yd back to M1 as he engages, and returns to M2 at the first trap, about 0:19. Nothing needs that trip.
- M2 to M9 along the stops is 102 yd, about 16 s at their speed. Any layout that follows him round the ring pays for most of that.
- "60% is out of Shadow Traps" overstates it. The walks tool counts a trap's 10 yd blast as dangerous ground, but a trap only goes off when a player comes within 3 yd. Of the camp's walking time judged needed for a trap, 22% began within 3 yd of one and 45% within 5 yd (`checks.py`).
- Traps rarely go off: 1 of 313 did. It hit four, none died of it, and 282 had a member within 10 yd while armed (`petsnear.py`).

### What the ring walk buys

- **Clear ground for the melee** (`measured`, `still.py`). Today no melee or tank sample is within 5 yd of an armed trap. Had he stood still, 30% would be (median; 0 to 57%).
- **Against the squares before it** (`sourced`, raid doc lines 1222-1241; 30 pulls each, other changes came with it): trap hits 81 to 3, members in a held Shambling's cone 26% to 9% of samples, plague on the first two Shamblings 31 and 41% to 68 and 49% of their lives.
- **Its price:** he walks a median 182 yd, and the winter came 33 s later in that comparison.

## 3. Replay

`sim.py`, `score.py`, `drafts.py`, `drafts2.py`, `final.py`, `last.py`, `twocamps.py`: all 28 pulls, all three roster designs. A trap aimed at a camp member lands where the draft puts that member. Him, tanks, melee, Shamblings, step times and other traps stay as recorded.

**How close:** today's replay walks 7% less than recorded for ranged (-16 to -2%) and 9% less for healers (-22 to +2%).

Seconds walking a bot a pull, median (range):

| Layout | Ranged | Healers | Against it |
|---|---|---|---|
| Recorded | 25.8 (21.8-30.9) | 27.9 (23.4-33.1) | |
| Today, replayed | 23.3 (21.1-28.6) | 24.6 (22.1-30.6) | |
| Today, no camp slides | 22.1 | 23.2 | |
| M3 start, slides kept | 17.8 (13.7-24.8) | 18.9 (15.2-26.4) | |
| **M3 start, no slides** | **14.6 (13.3-17.3)** | **15.8 (14.1-19.5)** | see below |
| Two camps from M3, taking turns to step | 14.5 | 15.4 | 11 members in 8 Shockwaves |
| Fewer places from M3: M3, M4, M6, M9 | 14.8 | 15.9 | healers off the free tank 8.3% of the time, 2.7% today |
| Camp near the centre | 13.4-14.3 | 14.7-15.5 | 33 to 40 members in 10 to 14 Shockwaves |
| Camp stays at M2 to the last step | 9.2 | 8.7 | out of his reach 62% of the time |

By design, the winner takes ranged from 23.1-23.9 to 14.5-14.7 s and healers from 23.9-25.7 to 15.3-17.0 s.

**The winner against today's replay:**

| | Today | Winner |
|---|---|---|
| Ranged out of his reach | 0.8% | 0.2% |
| Healers out of reach of his tank / the free tank | 0.4 / 2.7% | 0.2 / 2.3% |
| Healers walking in the 5 s after an Infest | 11.7% | 10.6% |
| Run to a Shambling with the plague, median / 90th percentile | 3 / 12 yd | 3 / 10 yd |
| Camp members in a Shockwave | 0 | 2, in 2 of 248 casts |
| Camp time within 10 yd of an armed trap, member-seconds a pull | 280 | 796 |
| Most members there at once | 9 | 15 |

- The two Shockwave hits, both single ranged bots, are too few to call: two camp members were hit in the recorded pulls, where the replay of today shows none.
- Wider seats (1.5 instead of 1.1) save only another 0.3 to 0.5 s and put 6 members in Shockwaves. Keep today's seats.

**What it cannot show:** deaths; whom a loose Shambling or ghoul would chase with the camp 16 yd from him in the first 20 s; the hunter who leaves his seat to cover a Shambling; plague walks; how much sooner he would reach 70%.

## 4. What to change in the code

All in `src/Ai/Raid/ICC/LichKing/Jobs/LichKingRound.cpp`, unchanged since the tested build:

1. `:46` `ROWS`: the middle column becomes 3, 3, 3, 4, 5, 6, 6, 7, 8, 9.
2. `:419-424` `CampSpot`: the engage branch is never reached with M3 as the first place, 35 yd from his intro stop. Remove it, `ENGAGE_STOP` (`:49`), `ENGAGE_SPOT` and `ENGAGE_CLEAR` (`:84-85`). Keep `IsEngaging`, which the melee opening uses.
3. `:180-187` `UpdatePlaces`: skip `SlidePlace` for the middle line. `UpdateStand` (`LichKingStands.cpp:753`) already moves a seat within 6 yd of a trap to a clear spot.
4. The Layout and ring steps tables in the raid doc.

Changes 1 and 2 work without 3 and carry about two thirds of the gain. If a lane wants one risk at a time, build them first.

## 5. How the test decides

30 pulls at 25 heroic, phase one only:

| Figure | Now | Must reach | Goes back out |
|---|---|---|---|
| Stand and trap walks, s a bot: ranged / healers | 25.8 / 27.9 | 18 / 20 | over 22 / 24 |
| Traps that go off | 1 in 28 pulls | no more than 2 | 3 or more, or one that kills: undo change 3 |
| Camp members dead in phase one | 4 in 28 pulls | no more than 4 | over 8: undo all |

The lines in the last two columns are a `guess`, set from the replay and today's counts.

## 6. For the user

1. **May the camp sit out the first two steps?** Decision 386 has everyone move one stop per trap. Keeping that to the letter costs about 9 s of walking a bot; only dropping the slides, 1.4 s, fits inside it.
2. **Should the ring itself be shorter?** Its length is most of what is left. In kill video A the trap's target steps out and the rest stay (`sourced`, video sheet, `jd-0251`). A camp that never followed him would walk about 9 s, but only if he stayed too, and then old traps cover the melee's ground. The traces cannot settle this; it needs its own test.
3. **Two corrections for a lane:**
   - The raid doc (lines 41 and 1017) says pets and totems set traps off. In 58 traps a pet stood within 3 yd after arming and none went off. The core skips totems (`Spell.cpp:9555`).
   - The walks tool counted a trap as 10 yd; since corrected to the 3 yd that set it off, 5 s after it lands.

The new video study had no phase one sheet yet.
