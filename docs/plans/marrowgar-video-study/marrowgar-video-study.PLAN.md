# Lord Marrowgar 25 heroic: how real raids beat him

The user's ask (2026-12-25): "Let's do the same for Lord Marrowgar 25 heroic", the same being [Lady
Deathwhisper](../deathwhisper-video-study/deathwhisper-video-study.PLAN.md) and [the Lich King](../lich-king-video-study/lich-king-video-study.PLAN.md).
Research only: no code changes, the user picks what gets built.

**Status:** research finished 2026-12-25: our 30 pulls, 17 Warmane kills, 7 Classic and 2010 kills, 2 guides. **Picked by the user the same day ("Pass all
five to the loop and make them in one round"): 1 to 5, built and tested together.** Sent to the raid progression loop.

**Questions, in this order**
1. Where does our time go, and which of it do real raids not lose?
2. Bone Storm: where does the raid stand, how far out are the soaks, do melee keep hitting him, how much slower does his health fall than outside a storm?
3. How many stand outside him between storms, which classes, and how much do they walk?
4. Which of our walks are not needed? ("I still want to cut the unnecessary walks, I think currently bots move too much", the user on Putricide.)

Every proposal says what it does to walking.

**Our bots win this one every time:** 25H 30 of 30 kills in window 199 (2026-12-20), median 3:12 [3:02 to 3:54], 14 deaths in all 30 pulls together, 5,600 yd
walked a pull by all 25. So the levers are length and walking; safety only has to stay.

## Results

1. **A storm costs us 29% of our damage. The Warmane raids lose 14% (median of 14 heroic kills), and the nearer their soaks, the less:** soaks 18 to 24 yd
   from the raid lose 7%, 25 to 33 yd lose 24%, ours stand 34 yd out ([Warmane](facts/kills-warmane.md)). The Classic and 2010 raids, soaks at 23 to 51 yd,
   lose more than we do ([Classic](facts/kills-classic.md)). Our storm model says why: his melee reach is 23 yd, so a soak at 21 yd keeps everybody in reach
   and one at 24 yd about half ([ours](facts/ours.md)).
2. **In 19 of 21 readable raids the raid stays one pile near him, and nobody but the soaks walks at the cast.** On Warmane the pile then shifts 10 to 22 yd
   once a storm. We walk 17 yd to a stack during the cast and back after it; with the dodging in between, the storms are half of all our walking.
3. **They pay with health, not with deaths:** the raid's mean at 82 to 89% in a storm, the lowest player at 55 to 66%, with three or four healers and a layout
   that sends him through the raid on every charge. The model gives that layout 7.5k a hit and ours below 4.9k.
4. **One or two hunters stand outside** in all 13 Warmane raids that can be counted, 2 to 7 people in Classic, 8 of ours.
5. **Bots sink through the floor** in 18 of 30 pulls, the cause of 5, likely 6, of 14 deaths.
6. **Between storms our inside bots are as still as real players:** 24 yd each a pull from 20 s after a storm on, theirs 0 to 30. The rest is the tail of the
   storms and the pull.

## Proposals

Ranked by worth. Baseline: 25H, window 199, median 3:12, 14 deaths in 30 pulls, 5,600 yd a pull. Seconds and yards are **Estimates**.

| | Now | Change | Worth | Walking | Decisions |
|---|---|---|---|---|---|
| 1 | At the storm's cast everybody walks to a stack 17 yd off his spot, soaks at 34 yd. Melee reach him 33% of a storm | The raid stays on its inside places. **Soaks 20 yd round his spot at 180 (both tanks), 70 and 290 degrees (a hunter each).** The other baits come inside for the storm. A soak dodges Coldflame along the ring, never inward | 10 to 15 s | 1,500 to 2,000 yd less | Keeps 63 (healers inside him, soaks a triangle) |
| 2 | The first hit lands as the cast ends, before any raid cooldown; our rotation starts at the second | Healers fill everybody up in the 3 s cast (with 1 they no longer walk in it), **a Divine Sacrifice is up as the storm lands**, later windows as now | none, makes 1 safe | none | Keeps 145 |
| 3 | Outside places are laid 31 yd round where he stands at that moment, so after a storm or a pull toward the door they lie off the floor | Lay them round his fixed spot, and refuse a place whose floor is more than a few yards off | about 1 s, 5 or 6 of 14 deaths | less | none |
| 4 | 8 bots outside | **2 hunters at 31 yd, on the bearings of their soak places (70 and 290)**; casters stand inside. Without a hunter the next ranged takes the place | 2 to 3 s | about 1,000 yd less, 400 of it between storms | Changes the count of 8, taken from the guides (62) |
| 5 | The general "stand behind" rule moves inside melee 40 times a pull, the fight's own rule moves them back | Hold it for inside melee: their places are behind him already | none | about 100 yd less | none |

**Not proposed:** Heroism at 5 s (under 1 s, nothing once 1 is built, and ours waits for the main tank on purpose); splitting the ranged between a healer's
spike and the others (decision 28; no death on solid ground came from it); two opposite soaks and melee running after him, as on Warmane (he crosses the raid
on every charge, 42 to 78 yd of running a storm); changing sides after each storm; three or four healers (roster).

**Details for the builder**
- **1, distance:** `final.py`, bots on their real inside places: melee reach 100% at 20 and 21 yd, 72% at 22, 55% at 23. Take 20: a parked soak has a yard of
  play. Navprobe: 18, 20, 21 and 22 yd are solid and see his spot on all 24 headings. Cross clearance 9.4 yd at 70 degrees, bots dodge at 5. Below 65 degrees
  it falls under 8.
- **1, who gets charged:** one of the two farthest from him. With him on one soak the other two are 32 yd or more away, so nobody else may be more than about
  11 yd from his spot.
- **1, why a soak leaves:** the cross drops at its feet. 93 of our 121 charges off an anchor followed such a dodge; they end up to 11 yd nearer to the raid
  and bring twice the hits over 9k.
- **1, spikes:** with soaks at 20 yd every spike is within the ranged reach of 28 yd, so the known gap "a spike on an anchor waits for the storm's end"
  closes.
- **1 and 2, survival:** `survive2.py` replays our 60 storms with the new hits. If the healers never react 0.85 deaths a storm, if wasted heals go to the
  lowest bot 0.03, today 0.02. The lowest points are the first hit on bots that enter the storm at about 63% health. Divine Sacrifice has 2 min and storms
  come every 90 s, so every storm needs its own paladin.
- **3:** `BaitSlot` in `Jobs/MarrowgarCommon.cpp`, called from `StandBoss` in `Jobs/MarrowgarStands.cpp`. The ring of 31 yd round his fixed spot is solid
  except from 140 to 240 degrees.
- **4, risk:** one cast can spike both hunters (about 1% of casts). The next line then goes to a random player: it starts 10 yd from him, misses the raid
  inside, may cross the tanks.
- **5:** `Family::SetBehind`, as other ICC bosses do.

**One round, by the user's word:** all five go into one build and one test, so each needs its own figure, and a bad one comes out alone. Compare with window
199.

| | Works if | Today | Back out if |
|---|---|---|---|
| 1 | Melee reach him in at least 80% of a storm, the median kill is at least 6 s shorter | 33%, 3:12 | Not reached, or more than 0.2 deaths a storm. First try 21 yd, or 75 degrees if the cross hits the raid |
| 2 | A Divine Sacrifice runs as every storm lands, few bots under 35% at the first hit | Covers start at the second hit; the first does 6.5k on average, 12.2k with 1 | It leaves later windows bare and bots die there |
| 3 | No bot under the floor (`fall.py`), no Impaled death on one | 28 falls in 18 of 30 pulls | |
| 4 | Two outside, less walking between storms | 8 | Coldflame ticks on tanks rise |
| 5 | `set behind` no longer moves inside melee | 40 times a pull | |

If 1 comes out, 2 goes with it; 3, 4 and 5 stand on their own.

**No video shows three soaks at 20 yd.** The distance is proven by the Warmane raids, the triangle only by the model, so the test decides.

## First look (2026-12-25, our 30 pulls of window 199)

Median pull: storm 1 lands at 0:51 at 68% health, ends 1:21 at 56%; storm 2 lands at 2:23 at 21%, ends at 10%; dead at 3:12.

| | Normal 1 | Storm 1 | Normal 2 | Storm 2 | Normal 3 |
|---|---|---|---|---|---|
| Length, s | 48 | 30 | 59 | 30 | 20 |
| Raid damage a second | 275k (Heroism) | 176k | 242k | 173k | 218k |
| Melee | 138k | 71k | 125k | 70k | 106k |
| Ranged | 126k | 100k | 106k | 98k | 103k |
| Melee bots in his reach | 94% | 33% | 95% | 35% | 87% |

- **A storm costs us 28% of our damage, nearly all of it melee's:** they stand on the stack point 34 yd from every anchor and reach him only as he passes. Two
  storms: about 3.3M of his 40.8M, 14 s.
- **There is room to stand closer.** In a storm 87% of all health samples are at 90% or more, the lowest point of a bot is 81% at the median, and healers
  waste 66k healing a second (they heal 36k that counts). Bone Storm does 35k a second to the raid.
- **Every storm starts and ends with a walk:** the stack point is 17 yd from where he is fought, and he ends a storm 45 yd off his spot (median), back within
  8 yd after 5 s.
- 121 of 352 charges land more than 8 yd from an anchor: 81 on an anchor's holder who had stepped away, 40 on somebody who holds none.
- 8 stand outside as Coldflame baits (2 hunters, 3 warlocks, 3 others); they move 17 to 25% of the time between storms. A spike outside lives 5.3 s, one
  inside him 1.7 s; 113 bot seconds a pull are spent on spikes.
- The first 10 s bring 39k and 110k a second from melee, 24k and 78k from ranged, against 150k each later. Heroism falls at 8.7 to 22 s.
- Threat stops cost 58 bot seconds a pull, about nothing. The 14 deaths: 8 to Bone Slice in 4 pulls (3 tanks, 5 ranged), 6 ranged to Impaled (`dth.py`).
- **A bug behind the Impaled deaths:** 28 times in 18 of 30 pulls a hunter or warlock sinks through the floor, mostly right after a storm, because the outside
  places are measured from where he stands at that moment. Details, and everything else about our side, in [ours](facts/ours.md).

**Storm model** (`storm.py`, from the core's rules, checked on our 60 storms: melee reach 25% against 33% measured, hit on the stack 2.9k against 2.8k): every
5 s he charges one of the two players farthest from him; he hits all every 2 s for 12.2k / sqrt(distance - 9). With the raid staying inside his spot and the
anchors about 20 yd round it, melee reach him 100% of a storm, the mean hit goes from 2.9k to 4.9k and the raid takes about 60k a second. At 24 yd reach is
already down to 48%. The Coldflame cross he drops runs along the world diagonals, so an anchor straight west, north, east or south of the raid sends it past
the raid at 0.7 times the distance, one at 60 degrees at 0.26 times.

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/lord-marrowgar.md) (mechanics, layout, targeting, defensives, reader sections), round log
  [polish](../icc-test-runs/polish/lord-marrowgar.md) with the user's answers in force, code `src/Ai/Raid/ICC/Marrowgar/`, core script
  `src/server/scripts/Northrend/IcecrownCitadel/boss_lord_marrowgar.cpp` in the server repo.
- Guides already read: `build-icc-wt/_guides/text/lord-marrowgar.*.md`, a guild's maps `build-icc-wt/_guides/img/sheet/lord-marrowgar/`.
- Our overhead recording: `D:/OBSRecordings/raid-pov/lord-marrowgar-25h-20261224-1937-overhead/pull1.mp4` (kill in 3:32, 2 deaths; video time = pull time + 10
  s). Its trace is `631_182`, a newer build than the 30 pulls.

## The room

World coordinates; the entrance is on +x, the far wall behind him on -x. A round raised platform is in the middle.

| Place | Where |
|---|---|
| His spawn, where our tank holds him | (-401.4, 2211.1) |
| Main tank | (-415.4, 2211.1), 14 yd behind him; the floor ends near x -427.5 |
| Melee, healers, inner casters | inside him, 2 yd from his centre on the side away from the tank |
| Coldflame baits | 31 yd from him, 20 degrees apart, on the entrance side |
| Storm stack | (-384, 2211) |
| Storm anchors | (-418, 2211) both tanks, (-367, 2240.4) and (-367, 2181.6) a hunter each |

His melee reach on a player is about 23 yd from his centre: his model's ring is far larger than any other boss's.

## The moments every sheet covers

For each: **where** tanks, melee, ranged and healers are (how sure), **who moves**, how far and why, **times**, **what each group hits**.

1. The pull: seconds from the pull until he stands still, where that is, when Bloodlust comes.
2. Between storms: how many stand outside him, which classes, how far; who dodges Coldflame and how far; where healers stand.
3. Bone Storm: where the raid stands against where he was tanked; who soaks, how many, how far out; whether he crosses the raid; whether melee hit him, follow
   him or wait.
4. **His health at each storm's start and end and at both ends of each normal phase, with times** (read it off the target frame), so the loss a second can be
   compared.
5. After a storm: seconds until he is held and hit again, where; whether the tank brings him back or the raid goes to him.
6. Bone Spikes: who kills them, how long they live, spikes on people outside and during a storm.
7. Raid cooldowns and healers in the storm; the raid's health; deaths and their cause.
8. The recording player's own walking: share of time moving, between storms and in them.

## Rules for every sheet

- Evidence first: a frame name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say
  what a video can't show.
- **Compare like with like.** Note each video's server, zone buff, tanks, healers, his health pool and the length. Ours: 30% buff, 40.8M health, 2 tanks, 5
  healers.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against
  the boss doc's Mechanics table and the core script.
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted
  before the pull.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section, a thumbnail or a transcript: YouTube is refusing us and more requests make that last longer. If a video would
  settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- **Never read `env/dist/logs/botobs/` directly.** Work from the copies (Files). Keep 4 GB of memory free.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in
  files (`python -I <file>`), never inline.

## Files

- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/lm/`.
- **Our pulls:** 25H, window 199, 30 pulls from `631_1041` to `631_1075`, same Marrowgar code as today. Copies in `lm/tr/`, parsed in `lm/pk/*.pkl` by
  `lm/extract.py` (fields there).
- Kept for good: `D:/OBSRecordings/marrowgar-study/replay/`, all scripts and the parsed pulls, with a `README.md`.
- Scripts there: `first.py` (phases, walking, targets), `curve.py` (damage by second, reach, brake), `storm.py` (the storm model), `heal.py` (healing room,
  walks by stand), `bait.py` (outside group, spikes), `land.py` (where charges land, engage, after a storm).
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`. `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`.
- Videos: `D:/OBSRecordings/marrowgar-study/<id>/<id>.mp4`; what YouTube says about each in `lm/meta/<id>.json`.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/lord-marrowgar-kill/<name>-MMSS.jpg` (video time).
- Floor and sight: `navprobe` as in [pitfalls](../../engine/pitfalls.md) (a throwaway container, map 631).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [ours](facts/ours.md) | our time, damage, walks and storms, the rule behind each, storm layouts replayed | done |
| [Warmane](facts/kills-warmane.md) | Warmane 25H, by recording player. Without the zone buff and with a buffed boss (Lordaeron): `2at4qSsQGt0` paladin tank, `0IoUr2qYHvc` combat rogue, `NmVwq2A2ky4` restoration shaman and `xC8C_V5LCLI` fire mage (one guild, 2026), `AFYeGC7fXdU` fury warrior, `IzDYo4QdpSc` hunter, `uUT5_X0edjA` balance druid, `o_m60eqm5N0` demonology warlock, `ljUhLwH1Zak` feral druid, `wifjnYNSgCU` retribution paladin, `7o901aG9uGc` restoration shaman with three healers, `QOIGoxz0Bls` discipline priest, `OdT7-LNsfbQ`. With it (Icecrown): `_yWBTfyu-Ys` paladin tank (25 normal), `f5zO3JRv8y8` two healers and one tank, `OAqSHrH0L-o` speed kill in 1:32, `P6AqkR5IKHY` demonology warlock, fastest kill | done |
| [Classic](facts/kills-classic.md) | Classic: tanks `57XobmBczPY` (paladin) and `Yy9dBTeVq-M` (warrior), one guild; `wymWT9WVGoI` holy priest, `rX9MfjMFjRQ` and `WKQQzlxrCqY` retribution paladins. 2010: `VLo15J0AX6I` tank, `WpN0rtZZjx8` bear tank, four soaks in the corners. Guides: TankSpot `YUlvH8n_Zwg`, animated `acXiLuL_ReU` | done |

`WFR2NQeaNoE` (a 10-man kill) and `bMGy74pdqm0` (Lady Deathwhisper) are downloaded too and useless here.
