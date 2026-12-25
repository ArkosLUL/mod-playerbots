# Valithria Dreamwalker 25 heroic: how real raids beat it

The user's ask (2026-12-25): "Let's do the same research for Valithria Dreamwalker 25 heroic. Looking at the recording - everyone outside the dream just constantly
walks instead of doing something useful. Also the abomination should be tanked so that it faces the column and is very close to the column itself". The same research
as [Blood Prince Council](../council-video-study/council-video-study.PLAN.md) and [Putricide](../putricide-video-study/putricide-video-study.PLAN.md).
Research only: no code changes, the user picks what gets built.

**Status:** research finished 2026-12-25, all four sheets done. **All picked** (the user, 2026-12-25), 2 with the tank's back at the
column, as far out as the floor goes, 4 as its mild version 4b first ("Let's try mild version first"), 5 with the door stand kept for the 10 s before a wave, 9 and
10 as later tests. Sent to the raid polish loop, which builds and tests them on the user's order there; its plan and log hold what came of each.

**Questions, in this order**
1. Outside the dream, which of our walks are needed, which are not, and which rule orders them?
2. Where do real raids stand between and during waves, how much do they walk, and what do their free hands do (damage, healing her, slows, nothing)?
3. **Decided by the user: each abomination is held right at its side's column, facing it.** So not whether, but the exact spot for tank and abomination, how it gets
   there, where melee then stand, and what else moves with it (halves, stands, healer reach, worms, suppressers).
4. What sets the length of the kill, and what kills people.

Every proposal says what it does to walking.

**Our bots win this one:** 25H 30 of 30 kills on `50b75b0cb`, a median 6:11 and 2 deaths. The levers are walking, length and the deaths that remain.

## Results (2026-12-25): eighteen kills on video and five guides against our 30 pulls

**The answer.** The user is right about the walking: melee move 72% of their time outside the dream, and 68% of the raid's 30,500 yd a pull is not needed. Two of
our rules make most of it. Melee pick a target by its kind first and only then by the half it is on, so they cross the room for adds that die before they
arrive. Ranged walk to a stand near the doors after every wave and leave it again. Real melee walk as much as ours, so the cure comes from replays of our own
pulls, not from the videos. The column spot is confirmed: four of five tanks outside Warmane hold every abomination there, and three Warmane raids some of them.
Less walking does not shorten the kill, because damage is about twice what is needed (Estimate). Healing sets the length, and a bug costs about 37 s of it.

| Part | Real raids | Ours |
|---|---|---|
| Length | Warmane 4:00 (median of 11), others 2:42 to 6:38, mostly with 6 or more healers | 6:16 (median of 29) with 5 healers |
| Melee | move 68 to 75% of the time; 3 of 4 keep one side | 76% by the same measure; 41% of the yards go to the other half |
| Ranged | one home 10 to 30 yd from her, nobody waits at a door; 35 to 49% moving | a stand 30 to 35 yd out toward the doors, which costs 3,008 yd a pull; 46% |
| Tank without an abomination | the calmest one takes only what comes to the column: 71 yd a minute | hunts within 50 yd of her: 180 by the same measure, 78% of his yards |
| Abomination | at the side column, a median 6 yd from it, looking away from the raid, 30° off | 13 to 14 yd short of it, 60° off |
| Zombie | a tank in 3 of 4 raids outside Warmane, one hunter alone on Warmane | hunters and ranged kite; 28 of 75 deaths |
| Suppressers | some reach her in nearly every wave, no push stops for it | the same; they cost about 5 s a kill |
| Last fifth of her health | 18 to 50 s (Warmane) | 99 s |

### Proposals

| # | Now | Change | Why | Walking | Touches |
|---|---|---|---|---|---|
| 1 | A holy paladin heals a hunter's pet parked beside her, for Beacon of Light to copy it onto her. The pet is at full health, so `PlayerbotAI.cpp:418` cuts the cast: 38 of 8,048 finished | `MarkHealAhead()` after the cast (`Classes/ValithriaActions.cpp:135`), as `RaidPredictiveHealing.cpp:900` does | about 37 s a kill [17 to 63] (Estimate) | none | bug; 82 stays |
| 2 | Abomination held 18 yd from her, turned sideways by the generic `tank face`; everybody dodges its spray all the time | **The user's spot:** tank with his back at the column, (0, +32.3) west, (0, -31.3) east, where the floor ends; abomination 4.6 yd inward, looking at the column. Tank waits at 18 yd, taunts at 30, walks out once it is within 8 yd. `tank face` blocked. Dodge only from 8.5 s after its spawn or last spray | dodges 221 to 23 a kill, hits on others 6 to about 2 (Estimate); 4 to 11 of 75 deaths | dodges -930 yd, melee +335 without 4 | the 18 yd stand |
| 3 | A tank without an abomination runs after any add within 50 yd of her (`ValithriaTargets.cpp:139`) | He stays at his 18 yd stand and takes only what comes near it | 16 of 22 abomination deaths had it on a tank and lost it again; up to 20 saved, many of them portal healers, who set the length | about -1,500 yd, up to -2,000 (Estimate) | part of the tanks' 6% of the damage; 2 needs it |
| 4, **not now** | Melee: kind of add before half (`group`, `ValithriaTargets.cpp:183`), 102 target changes a pull each | Melee live at their column, (0, ±20), and take only adds of their half within 15 yd of (0, ±21) | the adds come there: 98% of the abominations, 81% of the suppressers, 64% of the archmages | **-9,070 yd (68%)** | 144, 158 for melee |
| **4b, picked** | as 4 | Only compare the half before the kind, one line | nothing gets worse in the replay | -2,670 yd | none |
| 5 | Ranged: stand toward the doors between waves; kind of add first, zombies before archmages | No door stand, or only in the 10 s before a wave; what is in reach first, skeletons always first | suppressers channel 93 s a pull, now 91; skeletons live as long | **-3,420 yd (46%)**; with the 10 s stand -2,500 | **201**, 207 |
| 6 | Everybody runs from a dying zombie though 93% of its bursts are kicked; kites start at 45 yd; healers walk to hit adds | No run with a ready kicker in reach; kite from 20 yd; healers stay; a spray dodge goes round the target only if that is in reach | about 4 burst hits a pull, now under 1 | up to -1,500 yd, part of it already in 4 and 5 | rests on 267 |
| 7 | Worms are last in the kill order, their rot stacks without end | Worms that bite a tank for over 10 s move up | both tank deaths of `1286`, the turn of the only wipe | almost none | kill order |
| 8 | Portal healers take every portal | They skip one that opens with her at 97% or more | 14 to 27 s in 8 of 29 kills (Estimate); a fast private server kill does it at 94% | saves the way in | none |
| 9 | Hunters take zombies, tanks never | **Test:** a tank without an abomination takes the zombie of his half, 20 yd or more north of the column, away from melee | zombies are the first cause of death, 28 of 75; some tank is free for 90% of them; it hits a tank for 18k, a ranged for 42k | kites 1,060 yd a pull, most of it | the boss doc's "so no tank wears one" |
| 10 | Free damage dealers do nothing | **Test:** damage paladins and shamans with no target in reach heal her | 4 leaves melee free 45% of the time. Flash of Light 5.8k, Chain Heal 7 to 9k; up to 30 s, less if mana runs out (Estimate) | none | one guide text, no video |

**What it adds up to.** 4 and 5 together in one replay: 20,550 yd a pull to 8,170 (-60%), melee 251 yd a minute to 79, ranged 125 to 68. The rest is small beside it.
**As picked,** 4b and 5 with the 10 s stand: 15,730 yd (-23%), melee 203, ranged 86, suppressers channel 72 s a pull instead of 91, and only zombies live longer
than today, 16 s instead of 14 ([walks](facts/walks.md)). Melee are then free 15% of the time, not 45%, so 10 gives little before 4 in full.

**Order.** 1, 7 and 8 stand alone and can share a window. 2 and 3 belong together: a tank who hunts is 15 yd from his stand when the next abomination comes. Then
4 and 5, with 6. 9 after 2 and 3, 10 after 1 and 4, each in a window of its own.

**Don't add the seconds up.** Length comes in steps of one portal wave, 46.5 s. 1, 8 and 10 can win the same wave.

**The two decisions to weigh.**
- **201, the door stand.** It took `suppressers on her` from 16 failures to 3 in real pulls. That it can go rests on a replay in which adds keep their way. The
  stand in the 10 s before a wave is the safe start.
- **4 against 4b.** With 4 archmages live 18 s, not 14, and 70% of the suppressers channel at some time, not 51%, though for fewer seconds in all. A middle way,
  25 yd, saves 6,960 yd with archmages at 15 s.

**Back-outs, over 30 pulls**

| # | Failed if |
|---|---|
| 1 | under 80% of the heals on the pet finish |
| 2 | sprays hit more than 5 others a kill, or over a quarter of the abominations settle more than 8 yd from their place |
| 3 | more than 12 deaths to an abomination's melee |
| 4b, 5 | melee or ranged over 270 or 135 yd a minute (4 in full: 170 or 120); `suppressers on her` failed in over 3; channelling over 125 s a pull; over 15% of skeletons live over 15 s; archmages a median over 15 s (4 in full: 19); median kill over 6:30 |
| 6 | over 6 burst hits a pull, or more than 28 zombie deaths in all |
| 7 | skeletons as in 4, 5 |
| 8 | a skipped portal and she is not at 100% within 30 s in more than 1 of 5 |
| 9 | more than 3 tank deaths, or zombie deaths not halved |
| 10 | channelling over 125 s a pull, or the median kill not shorter |

**Looked at and not proposed**
- **Bloodlust earlier or later:** ours already waits for the healers to land with her at 80% or more, as all readable raids do. The other half of it falls into the next
  dream, which only 8 changes.
- **One home for ranged:** at the columns or before her head it walks more than staying where the last add took them, and wins nothing.
- **Melee at the doors ahead of a wave** (Warmane): the largest part of those players' walking, for adds that cost us 5 s a kill.
- **Abomination on the walkway, a north rug, among the raid or in a corner:** 35 yd and more from the column, or only with a 10 s kill; the corner ended in a dead raid.
- **The tank waiting at the column itself:** it then stops on the outside and faces the raid for 2 to 20 s (two tanks on video, and our replay).
- **More healers, a damage dealer in the dream, a kill in two dreams:** roster changes; the fastest two kills heal 104 to 111k a second with 6 and 8 healers, ours 48k.

**Confirmed by the kills, keep:** four healers in the portals and one outside, skeletons first, suppressers next, abomination on the tank of its own half.

**To correct with the build:** the boss doc's stand-behind distance (melee hit it from 4.9 yd) and its pet and beacon lines; the reader's `--guide` counts a pet heal
started as done, `--abominations` measures the tank against 18 yd ([tanks](facts/tanks.md)).

## First look (2026-12-25, one pull: the recorded one, `631_196`, a kill in 6:25)

| Outside the dream | Share of time moving | Yards a minute | Ordered by (share of yards) |
|---|---|---|---|
| Melee (8) | 62 to 74% | 274 to 346 | `reach melee` 66%, `icc valithria dodge` 19%, `reach spell` 10%, `set behind` 4% |
| Ranged (10) | 37 to 46% | 139 to 184 | `reach spell` 34%, `icc valithria ranged stand` 31%, `kite` 14%, `dodge` 10% |
| Tanks (2) | 42 and 59% | 181 and 226 | `reach melee` 56%, `icc valithria tank stand` 26%, `reach spell` 10% |

One pull, moving = over 0.25 yd between two snapshots. For comparison, council ranged walk 76 to 83 yd a minute, its melee 77 to 140.

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/valithria-dreamwalker.md) (mechanics, layout, duties, every decision with its reason, reader sections), round log
  [polish](../icc-test-runs/polish/valithria-dreamwalker.md) and its `history/`, measured timers [facts](../icc-test-runs/facts/valithria-dreamwalker.md), user decisions in
  [the loop's plan](../icc-test-runs/icc-test-runs.PLAN.md), code `src/Ai/Raid/ICC/Valithria/`.
- Guides already read: `build-icc-wt/_guides/text/valithria-dreamwalker.*.md` (the `video` one ends with "On our server"), a guild's map
  `build-icc-wt/_guides/img/sheet/valithria-dreamwalker/positions.png`: it has each tank at the tip of his side's column, melee next to him, ranged close to her.
- Our overhead recording: `D:/OBSRecordings/raid-pov/valithria-dreamwalker-25h-20261224-2050-overhead/pull1.mp4` (camera over her, 0:11 on; spec icons over the bots).

## The room

World coordinates, and offsets from her spawn **(4203.65, 2483.89)**, floor 364.87. The entrance is on +x. "West" is +y, "east" -y, as in the boss doc.

| Place | Offset from her |
|---|---|
| Column faces on the y axis (navprobe `los`, 2026-12-25) | +y: 33.15 yd; -y: 31.95 yd; each blocks sight over dx -4 to +4, thinner to ±6 |
| Walkable floor in front of them ends | +y 32.4 yd, -y 31.35 yd, at 364.87 to 364.88 ([tanks](facts/tanks.md)) |
| Our tank stands today | 18 yd along ±y, so 13 to 16 yd short of the columns |
| Doors the adds come from | (±37.5, ±73): bearings 63°, 117°, 243°, 297°, about 82 yd out |
| Kite ring | 25 yd; portals open 20 to 30 yd out; raid healer 5 yd toward +x |

On the overhead recording the columns are the pale beams at the left and right edge (their tips at about x 240 and 2290 of 2560); her head points up.

## The moments every sheet covers

For each: **where** tanks, abominations, melee, ranged and healers are (offset from her, with how sure), **who moves**, how far and why, **times**.

1. The pull: the four archmages, who stands where, first 45 s.
2. Abomination: who picks it up, where it is held and which way it faces, distance to the column, where melee stand, how long it lives, whether anyone else takes Gut
   Spray, where the worms go.
3. Suppressers: who meets them, where, with what (roots, slows, area damage), how many reach her, how long they channel.
4. Zombies: who has them, kited or tanked, how far, who is near when one bursts.
5. Skeletons and archmages: who turns on them, from where, how far that player walks, seconds until dead.
6. Between adds: where ranged and melee wait, what they do with free time.
7. The portals: where healers wait, who else goes in, what the healers outside do.
8. Mana Voids and Columns of Frost: who moves, how far.
9. The end: lust and healing cooldowns, her health then, length of the fight, deaths.
10. The recording player's own walking: share of time moving and yards a minute, per minute of the fight, outside the dream only.

## Rules for every sheet

- Evidence first: a frame name or a trace name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or
  derived). Say what a video can't show.
- **Compare like with like.** Note each video's server, zone buff, raid setup (healers, tanks) and her health pool. Ours: 30% buff at 25H by the scenario; check it, the
  recorded pull's header says `iccbuffs` 0.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against the boss
  doc's Mechanics table, the facts sheet and "On our server".
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section or a thumbnail. If a video would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki
  sites. The transcript wrapper of the `claude-transcribe:transcribe-media` skill is allowed.
- **Never read `env/dist/logs/botobs/` directly**: test raids fight back to back, and reading there stalls them. Work from the copies (Files). At most 2 trace-reading
  processes per agent. Keep 4 GB of memory free. Parse each trace once into a small cache in your scratch folder and work from that.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in files
  (`python -I <file>`), never inline.

## Files

- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/`. The council study's walk judge to adapt is in `bpc-walks/` (`lib.py`, `walks.py`,
  `judge.py`, `replay.py`).
- **Our pulls:** 25H, 2026-12-20, `631_1257` to `631_1286`, 29 kills (5:36 to 7:55) and one wipe (1269), same Valithria code as today. The recorded pull `631_196` is
  apart. Copies in `vd/tr/`, parsed in `vd/pk/*.pkl` by `vd/extract.py` (fields there): snapshots about every 250 ms as `P[k,i]` = x y z o hp mana moving gen casting
  dealt per bot, `T` targets, `mobs[kind][guid]` rows t x y z o hp target moving casting, moves with the ordering action (`by`), casts, dmg, heal, auras, notes, deaths.
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`.
- Reader `tools/botobs/bosses/valithria_dreamwalker.py`, format in `docs/systems/observability.md`.
- Videos (2026-12-25, the user's go for these 20 and no others): `D:/OBSRecordings/valithria-study/<id>/<id>.mp4`.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`. Transcripts: `A:/Whisper/transcripts/`.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/valithria-dreamwalker-kill/<name>-MMSS.jpg` (video time).
- Floor and sight: `navprobe` as in [pitfalls](../../engine/pitfalls.md) (a throwaway container, map 631).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| `facts/walks.md` | our walks outside the dream, needed against not needed, the rule behind each, replays of what could replace them | done |
| `facts/tanks.md` | our abominations: where held, sprays, melee, worms; the spot at the column and its replay; what sets the length, deaths | done |
| `facts/kills-warmane.md` | Warmane 25H, by recording player: tanks `wpLK8K8HJc4` (death knight), `KFp_KZ4peuw` (paladin); `_fp5_6eNJ24` hunter, `WrI45isLA6k` shadow priest, `AgFOtEktUDo` mage, `aU23Hu4NmHA` warlock, `wHJ9CVGPeCQ` fury warrior, `PRYMpquOiE0` unholy death knight, `9ulGpn_uiBY` feral druid, `NF6SIzsBSGg` rogue; `oM9Ey4MwXYs` the priest healing outside | done |
| `facts/kills-classic.md` | Tanks: Classic `O7WwEMTzYp8`, `6fKeA2Hwd5A` (test server), 2010 `GZlIxrhNW-0`, `yDBtQ8a5O7Y`, private server `sQRHl2hP_VA`; the two fastest `4sXOvMaykvc` mage, `RJ-6Pc9rp7A` shaman (private server); guides `Vhgh5V17MM8`, `nshsP0lsU7Y`, by transcript only `R52DoxP_7jE`, `YyFVZYiwPD0`, `iYJjQkkHzoM` | done |
