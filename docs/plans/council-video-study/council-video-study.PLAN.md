# Blood Prince Council 25 heroic: how real raids beat it

The user's ask (2026-12-25): "Let's do the same research but for blood council", the same being [the Putricide study](../putricide-video-study/putricide-video-study.PLAN.md).
Research only: no code changes, the user picks what gets built.

**Four questions, in this order:** where does everybody stand and move in each part of the fight; what do our bots do differently that costs time, deaths or kills;
how do real raids get through each part; which of our walks could go ("currently bots move too much"). Every proposal also says what it does to walking.

**What differs from Putricide:** our bots win this one. 25H kills 28 of 30, 27 without a mass death, on `9aed8c1b4` (window 199). So the levers are order, walking,
fight length and the deaths that remain, not "why do we wipe".

## Results (2026-12-25): fifteen kills and eighteen guides against our 30 pulls

**Status: all six picked** (2026-12-25, the user: "Pass all six to the raid polish loop"), 2 as the version without a stack (not 2b) and 4 with Bloodlust at the
pull, as asked in the question they answered. The loop builds and tests them on the user's order there; its plan and log hold what came of each. The order
below was recommended to the user with the proposals.

**The answer.** Only one of the fifteen raids does more damage than ours (185k a second against 171k), so damage is no lack. What separates us is walking and
Keleseth's phase. Real raids take one place and keep it all fight; ours goes to a shared node at every change of prince, off it for each floor vortex, and
back to a spread. Their Keleseth has a holder with twice the threat, and nobody has to stop hitting him.

| Part | Real raids | Ours |
|---|---|---|
| Pull | in their places before it or 7 to 9 s after | ranged are dealt a median 4 nodes in the first 15 s |
| Bloodlust | 14 of 15; within 13 s of the pull or 1 to 9 s into the first Taldaram phase in 12 | none in 28 of 30 pulls: two of our rules exclude each other |
| Valanar | spread because they always are; at the cast only those too close move | nodes dealt anew 4.5 times a minute; first cast of his second phase: 15 shared hits, 13 of 14 vortex deaths |
| Change of prince | turn and shoot, a median 7 to 10 yd; still 7.8 to 9.3 s of damage lost | ranged and healers walk 21 to 35 yd first; the same 7.4 to 9.3 s |
| Keleseth | a death knight, 5 to 6k threat a second, nobody stops; 79 to 94% of Taldaram's pace | DK dealer, 2.9k; half the dealers held back after 45 s; 60 to 66% |
| Taldaram | own places, the ball flies through the spread and empties | one stack; empties too, Flames hit 12 |
| Bombs | 0 or 1 landing seen a kill | 2.3 a kill; 16 of 39 deaths within 12 s after one |
| Floor vortex | only the one it is on moves | the whole stack, about 14 bots, 4 times a pull; 12 to 14.25 yd off, where it cannot hit, 2.9 of those times |
| Ranged's own yards a minute, V / K / T | 23 to 78 / 15 to 37 / 7 to 66 (Classic, one player each) | 83 / 76 / 79 |

**The caveat.** Raids that stand still lose as much at a change as we do. People need time to react and bots don't, so ours may gain more, but proposal 2's
seconds are the unsure part. Its walking, Shadow Prison and vortex hits come out of the replay and are not in doubt the same way.

### Proposals

| # | Now | Change | Why | Walking | Touches |
|---|---|---|---|---|---|
| 1 | The walk to a Dark Nucleus aims at the walker's own height (`GetBpcNucleusWalk`, `BloodPrincesNuclei.cpp:215`) | Take the floor's height at the goal, as every other walk here does (`BloodPrincesStands.cpp:232`) | Under the raised stage the bot falls through the floor: 4 of 30 pulls, 3 holders dead, first cause of a wipe | none | bug |
| 2 | One shared node in K, another in T, a new spread in V (`StackNode` `BloodPrincesStands.cpp:115`, deal `:562`, `HoldStand` `:399`, `UpdateScatter` `:601`) | Ranged and healers keep the place they stand on, all fight. They leave it for a vortex within 12.75 yd, a ball, a bomb, 1 s out of reach, or a cast they would share; then they stay where that ended, after a throw too. At the cast the sharers' places are dealt together, nearest free first | Replay C: shared vortex hits a cast 4.3 to 1.0, Flames 50 to 14 a pull, out of Keleseth's reach 26 to 7%, about 24 s (Estimate); 27 of our 33 new bombs that land fall in the two stack phases | **-2,910 of 4,470 yd a pull (65%)**, raid -40%; Shadow Prison on them -2/3 | **77**; 162 and 185 go with the nodes |
| 2b | as 2, if the stacks stay | One stack at node 13 for K and T (`BloodPrincesCommon.h:69`), V as in 2 but spread as he is empowered | about 21 s (Estimate), hits 1.5 a cast | -1,380 yd | keeps 77 |
| 3 | The DK dealer holds Keleseth in Blood Presence, threat -20% (`UnholyDKStrategy.cpp:27`, `FrostDKStrategy.cpp:28`); dealers stop at 90% of his threat (`BRAKE_CAP`, `BloodPrincesTargets.cpp:36`) | First: Frost Presence for the stand-in, its rotation's Blood Presence held back; the opener's Misdirection on it, not on Valanar's tank. Once a window shows the threat: brake at 110% for dealers outside his melee reach | 1.58 times the threat; brake 8 s a kill, lances 18 of 39 deaths and 6 of 7 wipes. The core turns him at 110% in melee reach, 130% beyond | none; costs the holder 13% of its own damage | 79, 161 stay |
| 4 | Lust only while Keleseth is empowered (`BloodPrincesCommon.cpp:144`), and only on a boss a real tank holds (`TankHasHeldBoss`, `EncounterHelpers.cpp`) | Allow it while Valanar or Taldaram is empowered, so it falls about 5 to 10 s after the pull | about 8 s (Estimate): his first phase runs at 90% of steady with all cooldowns up, Taldaram's at 70, Keleseth's at 46 | none | the sheet's lust in K |
| 5 | A bomb's shooter waits for the last 5 s, and 3 s after each hit (`ShotFor` `BloodPrincesBombs.cpp:240`); picked by class when nobody is in reach (`AssignBombs` `:222`) | Shoot from 7 s before the landing whether it still rises or not, under a height limit, no second cast while a shot flies; out of reach, pick who arrives first, and try a second spot when a vortex covers the first | about 30 of 65 landings (Estimate); a landing costs 4.5 s and often lives | bomb walks 12 to 9 yd, fewer throws and ways back | the "only when low" rule, softened |
| 6 | Beacon and Sacred Shield look for a tank spec ("tank to beacon"), so the DK dealer gets neither | Give them to whoever holds Keleseth while he is empowered | 5 of 39 deaths are his holder | none | none |

**Order:** 1, 3's first half, 4 and 6 stand alone and can share a window. 2 after or with 3: once ranged stand in Keleseth's reach they reach the brake
sooner. 5 after 2, since own places put a shooter nearer to most bombs. 3's second half last.

**Don't add the seconds up.** 2's reach in K, 3 and 4 partly pay for the same time.

**Back-outs, over 30 pulls:** 1: any fall under the floor. 2: more than 1 Inferno ball in 10 going off with stacks (4 of 108 today), shared hits on ranged and
healers over 2.5 a cast, ranged out of reach over 12% in any phase, a prince's owner without two healers in reach over 10% of his own phase, over 2,500 yd a
pull. 3: Keleseth on a member that doesn't hold him in more than 19 of 28 kills. 4: a dealer killed by Valanar in the first phase. 5: over 3.0 landings a
pull, or a bomb over 25 yd up.

**Looked at and not proposed**
- **Keleseth nearer the others**, as both fastest Classic raids do: replayed at three places, he is 18 to 25 yd from both only 2 to 11% of the pull, because
  his holder leaves for nuclei and he follows. No walking saved.
- **All princes at the left wall** (leo, 3:20): 0 to 5 s, not proven, needs every place measured anew.
- **A healer or ranged pulling nuclei for the holder:** no guide shows it, ours holds enough nuclei; one kill has it twice.
- **At most 12 yd to a nucleus in Keleseth's phase:** saves 345 yd, costs nuclei when the lances fall. Look again after 3.
- **A guard who never leaves the stage:** 2 brings most of its reach.
- **One tank on two princes:** killed ours in 14 of 30 pulls. **Pets on bombs all fight:** the bombs climb. **Tricks or Misdirection on the holder after
  0:20:** hands a ball's mark on.

**Confirmed by the kills, keep:** a DK dealer on Keleseth (a death knight in 14 of 15), Valanar and Taldaram on the stage side by side, rest at 6 Prison
stacks, melee running out for the cast and back.

**To correct with the build:** the list at the end of [ours](facts/ours.md) (boss doc's "likely Sated", the reader's `heroism`, `--climb`, `idle princes` and
`vortex spread` rows, Keleseth's place), and the boss doc's reasons for the stacks and for bombs "only when low".

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/blood-prince-council.md) (mechanics, layout, duties, every decision with its reason, known gaps), round log
  [polish](../icc-test-runs/polish/blood-prince-council.md) and its `history/`, measured timers and spells [facts](../icc-test-runs/facts/blood-prince-council.md),
  code `src/Ai/Raid/ICC/BloodPrinces/`.
- Guides already read: `build-icc-wt/_guides/text/blood-prince-council.*.md` (the `video` one ends with "On our server"), pictures of a guild's assignment sheet in
  `build-icc-wt/_guides/img/sheet/blood-prince-council/`.
- Pulls: the 30 25H traces of 2026-12-20 16:00 to 17:00 (window 199, `9aed8c1b4`, 60 raids at once). The 30 of 14:00 to 15:00 (windows 197 and 198, same build) ran
  at 120 raids at once and lost 5: load, not tactics. Since that build only a healthstone for the Inferno victim changed (`f43c5bc90`, 2026-12-23).

## The room

Two ways to name a place: world coordinates, and polar from the floor's centre **(4638.71, 2769.37)**: degrees counterclockwise from +x, then yards. **0° points at
the dais**, 180° at the entrance, 90° is +y (left hand for someone who enters). x grows toward the dais; its stairs climb from x 4662 to 4678 (3 yd high).

| Place | World | Polar |
|---|---|---|
| Valanar's tank spot, top of the stairs | (4678.38, 2762.50) | 350°, 40 |
| Taldaram's tank spot, top of the stairs | (4678.38, 2749.00) | 333°, 45 |
| Keleseth's tank spot, foot of the stairs (at 25H he is really fought near the centre, 38°,11) | (4655.00, 2789.50) | 51°, 26 |
| Our stack while Keleseth is empowered | (4666.69, 2782.75) | 26°, 31 |
| Our stack while Taldaram is empowered | (4655.00, 2762.50) | 337°, 18 |
| Spread grid, 49 nodes 13.5 yd apart | `ICC_BPC_NODES` in `Jobs/BloodPrincesCommon.h` | |

The round ornament on the floor and the stairs are the landmarks in videos. The ornament's middle is not our origin: about (4655, 2769) = 0°,16, radius about 26 yd,
the stairs cut into it. Stairs on the midline: foot 1°,20, top 0°,36 (Estimate, ±2, [guides](facts/guides.md)).

## The moments every sheet covers

Same list for our pulls and each video, so they can be laid side by side. For each: **where** the three princes, their tanks, melee, ranged and healers are (with how
sure), **who moves**, how far and why, **times** and health.

1. The pull: places taken before or after it, who picks up which prince, when Bloodlust falls, the first 20 s.
2. Valanar empowered: the spread, each Empowered Shock Vortex cast (one in the first phase, about 0:18; the one near 0:48 is a normal one; then per phase): who moves, when, how far, how many share one, seconds
   until melee hit him again.
3. The change of the empowered prince: what the raid does in the 10 s after it, seconds until ranged and melee damage the new one, how far the princes stand from each
   other.
4. Keleseth empowered: who tanks him and where, Dark Nuclei held, how the raid stands, who dies.
5. Taldaram empowered: the stack, the path of each Inferno ball, who soaks, where it lands, how many it hits.
6. Kinetic Bombs all fight: who keeps them up and with what (pets, instants), from where, how many are up at once, landings and what follows one.
7. Shock Vortex on the floor: who moves, how far, whether tanks drag their prince.
8. Dark Nuclei outside Keleseth's phase: who takes them, how many are held, how far that player walks.
9. Shadow Prison: stacks people reach, what makes them move at all.
10. The end: length, order of the phases, deaths, buttons used.

## Rules for every sheet

- Evidence first: a frame name or a trace name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (a position or figure read off a
  camera or derived). Say what a video can't show.
- **Compare like with like.** Note each video's health pool, zone buff, server and gear level, and the raid's damage as % of the pool a second. Ours: read the pool off a
  trace, 30% buff at 25H.
- Judge a tactic by what it does to the fight, not by the guild's fame. A tactic that relies on server behaviour we don't have is worthless to us: check it against the
  boss doc's Mechanics table, the facts sheet and "On our server".
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section or a thumbnail. If a video would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki
  sites. The transcript wrapper of the `claude-transcribe:transcribe-media` skill is allowed.
- **Before reading traces in bulk, check that no raid is fighting**: the newest file in `env/dist/logs/botobs/` is over 10 minutes old. Check again before each bulk read; if one
  started (another session records single raids today), wait with a background until-loop and do the parts that need no traces meanwhile. **At most 2 trace-reading
  processes per agent**, one trace each: other lanes compile on the same PC. Keep 4 GB of memory free.
- Parse each trace once into a small cache in your scratch folder and work from that. A script that measures something should finish in about a minute; split longer
  ones into independent parts that run side by side. Multi-line scripts go in files (`python -I <file>`), never inline.

## Files

- Traces: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs/631_*_blood-prince-council_*.ndjson` (about 8 MB each, `"diff":3` in the first line is 25H); reader
  `tools/botobs/bosses/blood_prince_council.py` (`--help` lists its reports, `--guide` checks every tactic), format in `docs/systems/observability.md`.
- Our overhead recordings: `D:/OBSRecordings/raid-pov/blood-prince-council-25h-20261224-*/`.
- Videos (2026-12-25, the user's go for these 19 and no others): `D:/OBSRecordings/council-study/<id>/<id>.mp4`.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`. Transcripts: `A:/Whisper/transcripts/`.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/blood-prince-council-kill/<name>-MMSS.jpg` (video time).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [facts/ours.md](facts/ours.md) | our 25H pulls, moment by moment: places, time lost, deaths | done |
| [facts/walks.md](facts/walks.md) | our walks, needed against not needed, with the rule behind each; three replays | done |
| [facts/guides.md](facts/guides.md) | positioning, tanking and bomb guides, and which of their tactics work on our server | done |
| [facts/kills-warmane.md](facts/kills-warmane.md) | kills on Warmane without zone buff: `A9lUC3uyRk8`, `GbRkC2GV2gU`, `eJppzcxG2DI`, `DhAc5HArsy4`, `zKeAIffmmmc`, `9KGTxPOEv3o`, `ZfRrMQt-jv0` | done |
| [facts/kills-classic.md](facts/kills-classic.md) | kills from 2010 and Classic: `yDztTSalHyA`, `JCNY4rDrR_E`, `9Rv_Qi-HCu4`, `SZo5-SMayCQ`, `QAZJCu4Ezzs`, `QFMCOfDXFVc`, `X1cmB0Ufhl4`, `7YoTjQ1COtc` | done |
