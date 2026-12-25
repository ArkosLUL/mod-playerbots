# Mimiron 25 Firefighter: how real raids beat him

The user's ask (2026-12-25): "Let's do the same research for Mimiron 25 hard mode (firefighter)", the same being [Lord
Marrowgar](../marrowgar-video-study/marrowgar-video-study.PLAN.md) and [Lady
Deathwhisper](../deathwhisper-video-study/deathwhisper-video-study.PLAN.md). Research only: no code changes, the user picks what gets built.

**Status:** finished 2026-12-25: 27 kills on video, our 29 kills measured. Four proposals wait for the user.

An earlier, shorter look at eight kills is [the speedrun study's sheet](../ulduar-speedrun-study/facts/mimiron.md). It holds phase times, health pools and
three proposals. Proposal 11 (Divine Sacrifice by the clock) is built for phase 2 and was backed out in phase 4. 20 (phase 3 targets) and 21 (phase 4 area
spells) were put off by the user "for a later round". This study is about **where people stand, what makes them walk, and phases 3 and 4**.

**Questions, in this order**
1. Phase 4: where is the pile of three parts tanked, does it move, who walks when it does? How far do players run from Shock Blast and the Frost Bomb?
2. Phase 3: who shoots the Aerial Command Unit while it flies, who kills the Assault Bots, how soon after looting is each Magnetic Core used?
3. The three handovers: where does the raid stand and how far does it walk?
4. Phases 1 and 2: layout, dodging, how much the recording player walks.
5. Which of our walks are not needed? ("I still want to cut the unnecessary walks, I think currently bots move too much", the user on Putricide.)

**Our bots win this one nearly every time:** 25-man, window 214 (2026-12-23), 29 of 30 kills, median 9:06, 2.8 deaths a kill, **27,400 yd walked a pull by
all 25**, 1,100 yd a bot. So the levers are length and walking; safety only has to stay.

## Results

1. **Phase 3 is where we lose time, and we lose it before the first landing.** Everybody else shoots the flying unit from its first second while tank and
   melee kill the Assault Bot (Classic 6 of 6 readable raids, private har and enm). It has lost 20 to 29% before it lands in five weaker private raids and 17
   to 44% in six Classic ones, ours 12%.
2. **They use the Magnetic Core at once:** unit down a median 6 s after the loot in 16 private uses, 4 to 6 s in 9 of 12 Classic ones. Ours holds it, 17 s
   and 24 s from loot to landing, until the next Assault Bot is up. The core script lets us use it 9 s sooner at no cost, once that bot's yellow beam is up.
3. **Their melee start phase 3 near the lift, ours at the wall.** Within 25 yd of the first bot's pad in 9 of the 10 raids that show it, ours 73 to 80 yd away
   in 19 of 29 kills.
4. **Phase 4: private raids bring the pile home, Classic raids walk with it.** After a Shock Blast it is back at the lift or its rim in 6 of 6 private raids.
   In all 11 Classic raids everybody follows, as ours do. Our own pulls say standing still is safe for us: no more fire damage, and Flames are 9% of phase
   4's.
5. **Melee give up 6 s a Shock Blast,** because they leave 0.5 s into a 4 s cast, run to 20 yd from a blast that reaches 15.2, and the pile then walks away
   from them.
6. **Nothing to copy in handovers, phase 1 and phase 2:** real players walk as much as our bots there or more.

## Proposals

Ranked by worth. Baseline: 25-man Firefighter, window 214, 29 of 30 kills, median 9:06, 2.8 deaths a kill, 27,400 yd a pull. Seconds and yards are
**Estimates**. All four together: about 30 to 35 s and 3,500 to 4,000 yd a pull.

| | Now | Change | Worth | Walking | Decisions |
|---|---|---|---|---|---|
| 1 | Phase 3 opens with ranged on the Assault Bot, melee still in the wall pocket, the core held until the next bot is up, and melee running to that bot as the unit lands | **a** Ranged on the flying unit until its first landing, Bomb Bots first. **b** Melee leave the pocket with the raid and stand on the pad with the yellow beam. **c** Core used once the next yellow beam is up, or at once with the unit at 40% or less. **d** From the core's use on, melee go under the unit | **25 s** (mean 128 to 99, slower in none of 29) | about 1,500 yd less, as the phase is shorter | Brings back proposal 20 of the Ulduar study, which the user put off |
| 2 | In phase 4 the pile stays where the tank fled to, 11 yd further each Shock Blast, and he moves it again for 4 fires within 14 yd. All places follow it | **a** After a Shock Blast the tank walks back to the lift at once. **b** He leaves the lift for fire only when it burns under the melee's feet. **c** Raid places are measured from the lift, not from the pile | none measured | **about 1,700 yd less** | Off-tank on the unit and 18 yd healer row stay |
| 3 | Melee and tank run at once from a Shock Blast and stop at 20 yd | Stop at 17 yd. Then, as a second step, melee start with 2.7 s of the cast left | 4 to 5 s | about 300 yd less | none |
| 4 | A fire bot's spray lane counts as dangerous all the time | It counts from 3 s after that bot's last spray | helps 1d | about 450 yd less | Fire bots stay alive |

**Build after the rewrite.** Mimiron is being rewritten with less code right now (lane `rr/mimiron` of [the rebuild](../raid-rebuild/raid-rebuild.PLAN.md)).
The rewrite must play the same, so these picks come after its merge and test, or neither can be judged.

**Not proposed:** Heroism on the landed unit (saves 7 s in phase 3, loses about 10 in phase 4) or at the start of phase 2 (6 of 11 Classic raids, about 2 s);
nearer handover places (the user's calls, and real raids walk more there); more ranged on the unit in phase 4 (all of them are on it); dropping `set behind`
in phases 1 and 3 (386 yd, but attacks from the front can be parried); a rule for healers' walking in phases 2 and 3 (two real players only, and 4 takes
part of it); a wider tolerance before the raid follows the pile (saves little while it drifts one way).

**Details for the builder**
- **1, only together:** the replay (`sim4.py`, model 3 s off) gives a median of 119 s today, less than 5 s gained by any part alone, 107 s with a, b and the
  beam rule of c, 94 s (mean 99) with all. b makes a possible: from the pocket, melee alone would kill bot 1 after 41 s in 13 of 29 pulls; from its pad in
  about 18 s.
- **1a:** `BuildPriorityList` in `Jobs/MimironTargets.cpp`. Fallback: Assault Bot 1 still alive at 40 s, then ranged help. After the first landing as now.
- **1b:** the beam is npc 33856 on the pad, casting 63292 (yellow, Assault Bot), 63295 (green, Junk Bot) or 63294 (blue, fire bots). It stands 8 s, then the
  bot appears on it. Our code reads none of them. The three Assault Bot pads are 29 yd west and 40 yd north-east and south-east of the centre. The first beam
  comes 1 s into the phase, so melee must leave the pocket at the walk-in cue (Mimiron boarding the unit), not when phase 3 opens.
- **1c:** `MimironMagneticCoreAction` in `Classes/MimironActions.cpp`: release `hold-bot-up` on the beam as well, and `ULDUAR_MIMIRON_CORE_HOLD_RELEASE_PCT`
  25 to 40. Why free: a landing delays the unit's own timers by 23 s, but the beam npc runs its own 8 s timer.
- **1d:** the landing takes 4.9 s from the use, time for 30 yd. The unit falls where it stands. Each second the average melee is late costs 1.4 points.
- **2a:** he stops 17 yd out (proposal 3) and walks back through the pile as the blast goes off, to `ULDUAR_MIMIRON_PHASE4_TANK_SPOT` (1.4 yd from the room
  centre). The next escape goes the other way if both are free of fire and mines.
- **2b:** `UpdateMimironPhase4TankSpot` in `Jobs/MimironSpread.cpp`. 69 such moves in 29 kills: fires near him 5 to 0, the raid's Flames damage unchanged at
  1.7k a second. Keep the rule for fires within about 6 yd of the pile.
- **2c:** places are laid from `ClampMimironAnchorToRoom(focus position)`. Use the lift while the pile is within about 8 yd of it, otherwise the pile as now.
  Turns for the Laser Barrage stay on VX-001's real position: its cone starts there. `home4.py`: melee places 1,197 to 563 yd a pull, ranged 1,816 to 1,055,
  healers 677 to 384.
- **3:** `ULDUAR_MIMIRON_SHOCK_BLAST_SAFE_DIST` 18 plus `..._FLEE_MARGIN` 2; the blast reaches 15.2 yd centre to centre. From the first step melee are 16 yd
  out in 1.2 s at the median and 2.2 s in 98% of 688 cases, so 2.7 s leaves half a second. The blast kills, so a melee bot with a mine, fire or the barrage in
  its way leaves at once, as now.
- **4:** `Jobs/MimironHazards.cpp`, both lanes of each fire bot. All 67 hits in 30 pulls came in the instant of the cast, and no bot sprayed twice within 5.08
  s. Needs the time of each bot's last 64619. A bot that has not sprayed yet counts as dangerous.

**What each must show** (25-man Firefighter, 30 pulls, against window 214)

| | Works if | Today | Back out if |
|---|---|---|---|
| 1 | Phase 3 median 105 s or less, a third landing in at most 5 kills, unit at 80% or less as it first lands | 119 s, 10 kills, 88% | Not shorter by 8 s, or phase 3 deaths rise. If only the first bot dies late, take out a and keep the rest |
| 2 | Pile's path 70 yd or less, places' travel 2,500 yd or less | 110 and 3,690 yd | Flames damage in phase 4 over 2.5k a second, or fewer than 27 kills. Take out b first |
| 3 | Melee out of reach 4.5 s a blast or less | 6 s | More than 8 Shock Blast hits in 30 pulls. Take out the later start, keep 17 yd |
| 4 | A quarter fewer sidestep yards in phase 3 | 1,440 yd | Water Spray hits over 1.3 a pull |

1 and 4 change phase 3, 2 and 3 phase 4 (3 also phase 1), so one build can hold all four and each still has its own figure.

**What no video shows:** a private tank's own view of a long phase 4, and anybody who walks to a pad because of its beam (they simply stand near). Both rest
on our own replays, so the test decides.

## First look (2026-12-25, our 29 kills of window 214)

| | Pull | P1 Leviathan | Handover 1 | P2 VX-001 | Handover 2 | P3 Aerial Unit | Handover 3 | P4 all three |
|---|---|---|---|---|---|---|---|---|
| Length, s | 13 | 81 | 48 | 82 | 24 | **119 [109 to 172]** | 32 | 132 |
| Raid damage a second | | 139k | | 136k | | 101k | 47k | 115k |
| Raid walks, yd | 1,090 | 3,160 | 2,150 | 2,940 | 2,110 | **6,340** | 1,740 | **8,300** |
| Melee / ranged / healers moving | 47% | 26 / 22 / 17% | 22 / 31 / 30% | 23 / 19 / 19% | 36 / 63 / 55% | 36 / 30 / 37% | 44 / 25 / 23% | 44 / 35 / 36% |
| Ranged neither walking nor casting | | 10% | | 12% | | 19% | | 17% |

- **Phase 4 walks because the pile walks.** The Leviathan drags all three parts 110 yd a pull in 7.6 moves of 12 yd each: it follows its tank out of Shock
  Blast (38 yd), to a tank spot with less fire (37 yd, 2.7 new spots a pull) and out of a Frost Bomb (15 yd). Every place is measured from the pile, so the
  raid follows: 2,900 of the 4,200 yd of formation walking fall within 6 s of the pile moving.
- **Phase 3 comes in two lengths:** 114 s with two core landings (19 kills), 147 s with a third (10 kills). The first landing starts at 45 s with the unit at
  88% and takes 39 points [28 to 48], the second at 99 s. While the unit flies ranged do 7k a second to it, 21k to Assault Bots, 9k to Junk Bots, 5k to Bomb
  Bots; melee 15k to Assault Bots and 9k to Junk Bots, although a landed unit takes 84k from melee and 93k from ranged.
- **The core waits in the bag:** the first Assault Bot dies at about 26 s and the core is used at 41 s, the second dies at 74 s and is used at 95 s. Our rule
  holds it until the next Assault Bot has spawned, since a landing delays every spawn by 23 s.
- **Handovers are 6,000 yd:** 40 yd out from the centre and back in handover 1, a pocket at the wall 60 yd out and back in handovers 2 and 3.

## The room

World coordinates, +x is east. The room is round. The lift in the middle has a **ring of white lights**. Three rows of three **round pads** run from the lift:
robots come out of them. They are the ruler for every distance.

| Place | Where | From the centre |
|---|---|---|
| Centre (lift) | (2744.6, 2569.5) | 0 |
| West row, pads for fire, Assault and Junk Bots | x 2726.9, 2715.5, 2704.1, all y 2569.3 | 18, 29, 41 yd |
| North-east row | (2753.7, 2584.3), (2759.4, 2594.2), (2765.1, 2604.1) | 17, 29, 40 yd |
| South-east row | (2753.9, 2554.2), (2759.6, 2544.4), (2765.3, 2534.5) | 18, 29, 41 yd |
| Big Red Button | (2790.3, 2569.5), east wall | 46 yd |
| Our phase 1 tank spot | (2691.6, 2568.5), west | 53 yd |
| Our wall pockets | (2776.2, 2620.5) north, (2776.2, 2518.4) south | 60 yd |

**Sheets name places by these pads** ("the south-east row's middle pad"), or "opposite the button". Which row is which is told from the button's wall.

## The moments every sheet covers

For each: **where** tank, melee, ranged and healers are (how sure), **who moves**, how far and why, **times**, **what each group hits**.

1. The pull and phase 1: where the raid waits, where the Leviathan is held, how far out ranged stand, whether tank and raid shift when fire comes, how melee
   and tank leave Shock Blast (how far, when back), where the raid is when the phase ends.
2. Handover 1 (Leviathan to VX-001): where everybody goes, when they walk to the centre, how far.
3. Phase 2: ring, one side or groups; how each group gets out of the Laser Barrage (which way, how far, when it starts to run); Frost Bomb; melee under
   VX-001.
4. Handover 2: where, how far, when back; drinking, healing.
5. **Phase 3:** who shoots the unit in the air, who kills Assault, Junk and Bomb Bots, where melee are while it flies, where the Assault Bot is tanked. **For
   each Magnetic Core: when the Assault Bot dies, when the core is used, the unit's health as it lands and as it rises.** How far the raid walks.
6. Handover 3: what is killed, where the raid waits.
7. **Phase 4:** where the pile is held, **every time it moves: when, how far, why**; whether ranged and healers follow or stay; Shock Blast (does the tank
   run, does the pile follow, when is he back), Laser Barrage, Frost Bomb; who hits which part; the parts' health over time and at the end.
8. **Health at each phase's start and end with times** (target or boss frames), so the loss a second can be compared.
9. Bloodlust, raid cooldowns, healers in the raid, deaths and their cause.
10. The recording player's own walking: share of time moving in each phase.

## Rules for every sheet

- Evidence first: a frame name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say
  what a video can't show.
- **Compare like with like.** Note each video's server, gear (item level or tier if readable), tanks, healers, the parts' health and the length. Ours:
  Leviathan and VX-001 11.33M each, the unit 7.55M (Emergency Mode's 25% included), two tanks, four healers, item level 226.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against
  the boss doc and the core script (Files).
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted
  before the pull. **Already decided by the user, so no proposal against them:** fire bots stay alive in phase 3, no core is saved for phase 4, no raid icons,
  the off-tank takes the unit in phase 4.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section, a thumbnail or a transcript: the lead does those. If a video would settle something, name it in your report.
  Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- **Never read `env/dist/logs/botobs/` directly**: test raids are fighting on this PC. Start `ffmpeg` with `nice -n 10`, at most two at once.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in
  files (`python -I <file>`), never inline.

## Files

- Our strategy: [boss doc](../../raids/ulduar/mimiron.md) (mechanics, layout, user calls), round log [polish](../icc-test-runs/polish/mimiron.md), code
  `src/Ai/Raid/Uld/Mimiron/`, core script `boss_mimiron.cpp` under `src/server/scripts/Northrend/Ulduar/` in the server repo.
- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/mm/`: `tr/` copies of window 214's 30 pulls (`603_218` to `603_248`), `pk/` the
  parsed pulls, `extract.py` (fields at its end), `first.py` (phases, walking, targets), `p3.py` (core landings), `sim4.py` (phase 3 replay), `home4.py`,
  `fire4.py`, `shockm.py` (phase 4 places, fire, Shock Blast), `p4.py`, `walk4.py`, `p4one.py` (the pile in phase 4), `misc.py` (distances, health pools).
- Kept for good: `D:/OBSRecordings/mimiron-study/replay/`.
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`. `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`.
- Videos: `D:/OBSRecordings/mimiron-study/<id>/<id>.mp4`, what YouTube says about each in `<id>.info.json` beside it. The earlier study's videos:
  `build-toc-wt/_guides-uld/video-raw/<name>.mp4` in the server repo.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides-uld/img/video/mimiron/<id>-MMSS.jpg` (video time).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [ours](facts/ours.md) | our time, damage and walks, the rule behind each, replays of the proposals | done |
| [private](facts/kills-private.md) | Private 3.3.5 servers, whose bosses are closest to ours, and every tank's view: 16 kills | done |
| [classic](facts/kills-classic.md) | WotLK Classic kills by recording player: 11 kills | done |
