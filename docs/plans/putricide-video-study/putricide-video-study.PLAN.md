# Professor Putricide 25 heroic: how real raids beat him

The user's ask (2026-12-25): study videos of 25 heroic kills. "My current strategy is messy so I want to research positioning, what our strategy does wrong, how
real people beat this boss." Research only: no code changes, the user picks what gets built.

**Three questions, in this order:** where does everybody stand and move in each part of the fight; what do our bots do differently that costs kills; how do real
raids get through each part.

**A fourth, from the user on 2026-12-25** ("I still want to cut the unnecessary walks, I think currently bots move too much"): which walks could go. Every
proposal also says what it does to walking.

## Results (2026-12-25): thirteen kills and four guides against our 53 pulls

**Status: all seven proposals picked** (2026-12-25, the user: "Pass all seven to the raid polish loop"). The loop builds and tests them; its plan and log hold what
came of each. The order below (1 and 7, then 2 and 3 together, then 4 to 6) was recommended to the user with the proposals.

**The answer.** Eight of the thirteen kills run at our pace (0.19 to 0.24% of his health a second, ours 0.21 to 0.22), so we lack order, not damage. 30 of our
34 wipes start in a transition or within 15 s after it. There nobody has a place: the raid follows the green ooze's victims round the room and deals 60% of
its damage.

| Part | Real raids | Ours |
|---|---|---|
| Pull | loose on the disc, no wall stack; slimes eaten where they land | wall stack 25°,47: clean, costs one walk |
| Ooze in P1, P2 | the victim already stands among 7 to 17; 0 to 2 hits | 11 called each time, 4 to 5 come after the hit; 2.1 to 2.6 hits |
| Way to 80 and 35% | hold near 82 and 36%, cross with nothing alive or an add seconds from death | pushed within 1% though an experiment comes: 8 of 44 with an add up |
| Transitions | one group on the disc's table side or its middle, from the first second; adds dead in 16 to 42 s | no place; ooze 40 s, cloud 47 to 60 s, alive in 93 of 100 returns |
| P2, he | mostly the green side, 15 to 40 yd out; from parked (23 yd a minute) to 143 | same place, 105 to 124 yd a minute, 44% of the moves early or for nothing |
| His return at 35% | raid within healing range of the table | healers a median 49 yd from the tank: 5 wipes |
| P3 | one way round, never back; 49 to 118 yd a minute, one 157; 62 to 108 s | one lap counterclockwise, 125 to 147 yd a minute, 101 s |

### The transition place, tested on our traces

`walks.md`'s replay again, now with slimes and goo landing where the replayed bots stand, 12 sharers called, 4.5 yd spacing only as a place is picked. "Home"
is a group place taken as he crosses; a bot thrown past 14 yd from its middle walks back to 9 yd. Melee, tanks and adds stay as recorded, so victims among
them stay where they were: the real gain should be larger (Inference).

| Yards a minute, ranged / healers | 80% | 35% | Hits on 9 or fewer, 80 / 35% | Healers within 40 yd of the tank, first 10 s after 35% |
|---|---|---|---|---|
| As played | 168 / 112 | 158 / 106 | 34 / 43% | 2.6 of 3.9 alive |
| Stand still, no home | 61 / 34 | 56 / 41 | 45 / 51% | 2.3 |
| **Home 60°,16** | **82 / 86** | **95 / 89** | **24 / 36%** | **3.4** |
| Home 45°,14 | 79 / 82 | 86 / 80 | 23 / 33% | 3.3 |
| Home 80°,22 | 91 / 89 | 114 / 103 | 26 / 43% | 3.6 |
| Home 90°,28 | 106 / 94 | 132 / 107 | 36 / 51% | 3.7 |
| Home, disc centre | 91 / 99 | 77 / 80 | 26 / 33% | 2.8 |

- **60°,16 = (4364.6, 3225.6)**: 38 yd from his table, 25 from the ooze's spawn, 35 from the cloud's, 26 from him at 0°,30, 41 from the tank at his table.
  Bots have stood on every 2 yd cell within 9 yd of it. **Navprobe it before a merge.**
- In P1 and P2 a home makes them walk more than standing still (P2 ranged 53 against 27, as played 83), so it is for transitions only.
- P1 and P2 with 12 sharers, standing still: own walking 84 to 31 and 83 to 27 (ranged), 69 to 29 and 74 to 30 (healers). Hits on 9 or fewer: P1 9 to 18%, P2
  17 to 15%.

### Proposals

| # | Now | Change | Why | Walking | Touches |
|---|---|---|---|---|---|
| 1 | Within 1% of a crossing the raid pushes though an experiment is coming (`GATE_HOLD_MIN_PCT`, `PutricideTargets.cpp:41`, `:242`) | Never cross from an experiment's cast until its add is dead; start that hold about 2% before the line, since it leaks 1% in 5 s | 7 of today's 14 wipes; 31 of 31 crossings within 8 s of a cast got a third add, 1 of 18 such at 80% killed | none | round 38's 1% rule, 341, 360 |
| 2 | No place in the heroic transitions | Ranged and healers go to 60°,16 as he crosses, fight from there and come back after a throw | table above; tank deaths on his return (5 wipes); the kills fight there as one loose group | ranged -40 to -50%, healers -15 to -25% there | 365, 377 (no waiting spot): it is no wait, they fight from it |
| 3 | Every ranged, healer and free tank walks to the ooze's victim (`StackDuty`, `PutricideStack.cpp:130`) | Count who stands there, call only the nearest up to 12 who can arrive in time | 4 to 5 of 11 arrive after the hit; each eruption costs 410 to 515 yd | the largest cut, about 3,000 yd a kill | 38; only with 2, else small-group hits rise |
| 4 | P1 to P3 places re-picked 5 to 8 times a minute: 4.5 yd spacing, way back, reach measured to the hold point (`PutricideStands.cpp:596`, `:633`, `:673`, `:769`) | Keep standing where a dodge or throw ended; space only when a plague carrier is near; measure reach to him | 54 to 77% of the old places were still good | about 3,800 yd a kill | 361, 362 |
| 5 | Melee aim at one point opposite the tank (`:387`, `:446`), and run after him to his table | Any clear point behind him in reach; as he crosses, straight to where the ooze appears (348°,24) | 47 of 71 yd a minute are ways back from an add; half a dozen wait at the ooze's spawn in one kill | P2 -25%, P3 -25% | 342 |
| 6 | He goes back to the point by the saved slime whenever it is better by 4 yd (`UpdateHold`, `:341`) | He stays until a slime, bomb or goo forces a move | 44% of P2 and 53% of P3 moves; damage on him -19 to -23% while he walks; four kills park him | his own -40% (Estimate) | 376 ("not strictly"), 306 |
| 7 | The driver parks at the saved slime's edge and only bites with room for energy (`PutricideAbomination.cpp:500`) | Bite from within 13 yd of its middle, also at full energy once it is over 7.5 yd | Eat Ooze reaches 15 yd: 57% of P2's bites shrink nothing, the slime fills the green corner | removes 32% of his P2 moves | bug under 375 |

Worth of 3 to 6 together (Estimate, [walks.md](facts/walks.md)): about 40 s of a 7:40 kill, 21 to 23% more damage in the transitions. Order: 1 and 7 stand
alone; 2 and 3 go together; 4, 5 and 6 after them, so a window can tell them apart.

**Back-outs to set:** 1: over 2 of 60 crossings with a third add. 2 and 3: hits on 9 or fewer in transitions over 34 / 43%. 4: Unbound Plague deaths over 23
in 53 pulls. 5: melee slime time up. 6: tank or melee slime deaths in P3 up.

**Later, once the transitions are clean:** Bloodlust as he swings again after 35% instead of 5 s after the crossing (Immersion does it; 3 wipes ended at 0.2
to 2.3%). Now it would slow the adds.

**Looked at and not proposed:** crossing during a cast (a third add here); slowing the ooze as well as the cloud (in P2 a slowed ooze lands 2.05 hits, an
unslowed one 2.78, and an unslowed cloud kills the raid); walking him to each add's spawn (143 yd a minute); standing at his table all fight (needs 0.5% a
second); clockwise in P3 (both ways kill); handing him to a second tank at the entrance (2 brings the healers to the table instead); melee leaving clouds
alone (the user rejected it, 363).

**Confirmed by the kills, keep:** him by the ooze's spawn, the runner alone round the outside, one slow per cloud chase, P3 counterclockwise without a stack,
slimes eaten as they land.

**To correct with the build:** the boss doc's Mutated Plague row (his walk doesn't delay the stack, his swings add none); the reader's rows 375 and 342 (slime
size counts bites that reach nothing) and 376 (measures to the vessel, not to 348°,24); `ICC_PP_OOZE_SPAWN` is the vessel too.

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/professor-putricide.md) (mechanics, duties, every decision with its reason), round log
  [polish](../icc-test-runs/polish/professor-putricide.md), code `src/Ai/Raid/ICC/Putricide/`.
- [December's study of two kills](../icc-test-runs/facts/professor-putricide-video.md) (A `CF_a0W-VUO8`, B `jv93ko3WeK8`). It compares with build `55efd424b`;
  the
  "Ours" side is out of date, since decisions 341-380 and 414 (l) rebuilt the spots, the kite and phase 3. Its positions are rough estimates.
- Guides already read: `build-icc-wt/_guides/text/professor-putricide.*.md`.
- 25H today: 10 of 30 pulls killed on `18506d3c4` (window 205), 9 of 23 on `24171ceaa` (window 218). 25N 26 of 30.

## The room

Polar from the centre (4356.64, 3211.78): degrees counterclockwise from east, then yards. North is his table.

| Place | World | Polar |
|---|---|---|
| His table | (4356.2, 3262.9) | 90°, 51 |
| The green vessel | (4388, 3213) | 2°, 31 |
| Where the green ooze appears and stands 4 s | (4380.4, 3206.6) | 348°, 24 |
| The orange vessel | (4324, 3215) | 174°, 33 |
| Where the orange cloud appears and stands 4 s | (4335.0, 3206.8) | 193°, 22 |
| Our wall stack for the pull, `W` | (4399.0, 3231.5) | 25°, 47 |
| Entrance side, where the raid is dropped | (4356.6, 3185) | 270°, 27 |

The central disc on the floor is a landmark in videos. The room is flat and round to about 42 yd.

## The moments every sheet covers

Same list for our pulls and for each video, so they can be laid side by side. For each moment: **where** he, his tank, melee, ranged, healers, the abomination
and
the slimes are (polar, with how sure); **who moves**, how far and why; **times** and health.

1. The pull and the first pair of slimes.
2. Phase 1: the first green ooze, spawn to death: who it roots, where the raid gathers, how many share each hit, number of hits, seconds alive.
3. Phase 1: the first orange cloud: who runs, along which way, where the raid is meanwhile, seconds alive.
4. The way to 80%: when they stop, when they push, what is alive as he crosses.
5. The 80% transition: where each half stands, order of the two adds, slows, seconds alive of each, what he and the raid do as he comes back.
6. Phase 2 in its steady state: his place and how often he is moved, goo, gas bombs, slimes, who eats.
7. The way to 35% and the 35% transition, as 4 and 5.
8. Phase 3: his place and path, the raid's shape, tank order and stacks, slimes, cooldowns, seconds to the kill.
9. Unbound Plague in each phase.

## Rules for every sheet

- Evidence first: a frame name or a trace name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (a position or
  figure read
  off a camera or derived). Say what a video can't show.
- **Compare like with like.** Note each video's boss and add health, zone buff, server and gear level. Ours: him 65.26M, each add 2.64M, 30% buff at 25H.
- Judge a tactic by what it does to the fight, not by fame of the guild. A tactic that relies on server behaviour we don't have is worthless to us: check it
  against
  the boss doc's Mechanics table and the guide text's "On our server".
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads.** If a video would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- Before reading traces in bulk, check that no raid is fighting: the newest file in `env/dist/logs/botobs/` is over 10 minutes old. Check again before each
  bulk read;
  if one started, wait. Read them in few parallel processes (8 at most).

## Files

- Videos: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/video-raw/pp-kill-<id>/`; frames:
  `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/professor-putricide-kill/<name>-MMSS.jpg` (video time).
- New videos (2026-12-25, the user's go; on D: at their word, not G: or A:): `D:/OBSRecordings/putricide-study/<id>/<id>.mp4`.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`. Transcripts of guides: `A:/Whisper/transcripts/`.
- Traces: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs/631_*_professor-putricide_*.ndjson`; reader
  `tools/botobs/bosses/professor_putricide.py`.
- Our overhead recordings: `D:/OBSRecordings/raid-pov/professor-putricide-25h-*/`.

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [facts/ours.md](facts/ours.md) | our 25H pulls, moment by moment, kills against wipes | done |
| [facts/walks.md](facts/walks.md) | our walks, needed against not needed, with the rule behind each | done |
| [facts/kills-on-disk.md](facts/kills-on-disk.md) | the three kills already downloaded | done |
| [facts/guides.md](facts/guides.md) | positioning, tanking, boss and abomination guides, and which of their tactics work on our server | done |
| [facts/kills-lordaeron.md](facts/kills-lordaeron.md) | four kills on Warmane's Lordaeron, no zone buff: `QnzBLAJ9IgQ`, `MP5vohOf_0o`, `8AXjUgMzs5Q`, `H-ZflBrYZDw` | done |
| [facts/kills-classic.md](facts/kills-classic.md) | two 2010 kills at our damage, one Classic kill without zone buff, three fast ones: `hrnKfSdaI6Y`, `q5E1fa3noHY`, `RgqM63rGC-Y`, `sWtAV374Wpk`, `3tS5xdtGLcE`, `YtUDfX00xXM` | done |
