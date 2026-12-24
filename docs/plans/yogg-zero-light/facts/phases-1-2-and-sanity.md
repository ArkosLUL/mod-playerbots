# Yogg-Saron 25 without Keepers on film: phase 1, phase 2 and Sanity

Research only. Times like `4:56` are time in the saved video file; `+15 s` counts from the start of phase 3. **Inference** marks what a frame doesn't
show directly, **Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/yogg-saron/` in the server repo. `ellev 0236` is `yogg0-ellev-0236.jpg`; `nota-hpal` and `starkadal`
  files have no prefix. Figures "from the table" were read off the raid's on-screen Sanity list in the video, second by second; only some of those frames are kept.
- **Ours:** 60 Freya pulls, measured in [ours.md](ours.md) and [skulls-gaze-portals.md](skulls-gaze-portals.md). Phase times, gear and damage of the same films:
  [December's study](../../ulduar-speedrun-study/facts/yogg-saron.md).
- **Code** is under `src/Ai/Raid/Uld/YoggSaron/`; "boss doc" is `docs/raids/ulduar/yogg-saron.md`; "core" is `boss_yoggsaron.cpp`.
- All films are Classic except `eternity` (a private 3.3.5 server, later gear), used for tactics only. Phase 3's tanks, healers and damage are in the other film sheet, `phase-3.md`.

## TLDR

1. **No raid has a trick that saves Sanity. They spend nearly all of it and win because phase 3 is short.** They start phase 3 at 61-79 Sanity on average and end at
   19-42, after 4 to 8 gazes. Ours has 11 gazes. Five of eight raids had someone insane, always in the last half minute.
2. **Turning away before the gaze works, down to almost no Sanity.** A rogue with 6 Sanity lived through six gazes without one hit (`fryberg`). Only players who
   are low, and one careful caster, were seen doing it. Most others are hit at the first instant, as our bots are.
3. **Everybody, casters included, stands in one group right against Yogg.** So a player can turn to the Guardians, have Yogg behind him, and keep attacking.
   Our ranged stand 39 yd away with the Guardians between them and Yogg.
4. **Our bots already take fewer gaze hits than any filmed raid**, about 0.8 per player per gaze against 1.1-2.6. More discipline by everybody is not what's missing;
   fewer gazes and early turning by the low ones is.
5. **Skulls cost the films' brain team less:** 62-106 Sanity a wave for the ten (one wave only 4), ours 116. The best one fights from the side where the skulls are behind him.
6. **No raid keeps a low player out of the brain room.** Players go in at 22-42 Sanity and come back.
7. **Nothing drains while the tentacles are stunned**, on film and on our server. Every second faster through the illusion saves Sanity.
8. **Phase 1 and the platform hold nothing to copy.** Healers are nearly idle in the second half of phase 2 and refill mana. In the four raids where
   it can be read, nearly every raid save is ready at the start of phase 3.

## Sanity over time

### `kamikaze`, all 25 players from the table

| Time | What happens | Lowest / median / average | At 40 or less |
|---|---|---|---|
| 2:10 (`0210`) | phase 2 starts | 98 / 100 / 100 | 0 |
| 3:12 (`0312`) | portals are up, before wave 1 | 50 / 88 / 85 | 0 |
| 3:32 (`0332`) | the illusion's tentacles are dead; nothing drains until ~4:20 | 50 / 76 / 76 | 0 |
| 4:41 (`0441`) | before wave 2 | 38 / 76 / 73 | 2 |
| 5:02 (`0502`) | the illusion's tentacles are dead; nothing drains until the first gaze | 26 / 70 / 65 | 4 |
| 5:44 (`0544`) | phase 3 starts | 26 / 70 / 65 | 4 |
| 6:08 (`0608`) | after gaze 1, which began at 6:02.7 | 26 / 64 / 60 | 5 |
| 6:25 (`0625`) | after gaze 2 | 22 / 56 / 55 | 7 |
| 6:45 (`0645`) | after gaze 3 | 10 / 48 / 50 | 9 |
| 7:03 (`0703`) | after gaze 4 | 10 / 44 / 46 | 11 |
| 7:19 (`0719`) | after gaze 5, last seconds | 2 / 40 / 42 | 13 |

- The raid lost 872 Sanity in phase 2 and 568 in phase 3. Nobody went insane.
- **The first minute of phase 2 is the most expensive:** 376 Sanity before the first portals, all from Psychosis, Malady and Brain Link. `ellev` lost 374 there, `nota-hpal` 328.
- The lowest is a mage who never went below: 98, 50, 38, 10, 2. Psychosis picked him four times in the first minute (**Inference**: steps of 12).
- The brain team's average falls 100, 87, 76, 72, 62 and ends at 36; the platform players' 100, 84, 77, 73, 67 and ends at 46.

### All raids, phase 3

| Kill | Gazes | Start: lowest / median / average | End: lowest / median / average | Sanity lost | Hits per player per gaze | Insane |
|---|---|---|---|---|---|---|
| `kamikaze` | 5 in 107 s | 26 / 70 / 65 | 2 / 40 / 42 | 568 | 1.14 | 0 |
| `ellev` (one wave) | 5 in 98 s | 24 / 80 / 78 | 0 / 22 / 28 | 1236 | 2.47 | 1 (~5:17) |
| `nota-hpal` (one wave) | 4 in 74 s | 38 / 84 / 79 | 6 / 32 / 38 | 1032 | 2.58 | 0 |
| `fryberg` | 7 in 123 s | 14 / 62 / 61 | 2 / 28 / 29 | 800 | 1.14 | 0 |
| `celyss` | 7 in 133 s | 28 / 70 / 65 | 0 / 34 / 35 | 748 | 1.07 | 1 (~7:43) |
| `horizon` | 8 in 146 s | 22 / 70 / 66 | 0 / 16 / 27 | 980 | 1.23 | 4, all in the last gaze |
| `starkadal` | 8 in 129 s | 28 / 64 / 63 | 0 / 12 / 19 | 1090 | 1.36 | 2 (~49:14-49:19) |
| `skimmynz` (item level 218) | 7 in 130 s | 22 / - / - | eight at 12 or less by 7:49 | - | - | 1 or more by 7:56 |
| **ours, Freya, with wells** | **11 in 195 s** | - | - | **907** | **~0.8** (Estimate) | - |
| **ours, wells taken out** (replay) | **11** | melee 53, ranged, tanks and healers 76 (medians) | melee 16, ranged 26, tanks 46, healers 70 | | | **2.9** |

- Frames: `horizon 0610`, `0815`, `0817`, `0825`; `celyss 0603`, `0742`, `0744`, `0807`; `starkadal 4727`, `4911`, `4932`; `fryberg 0534`, `0735`; `ellev 0401`, `0520`;
  `nota-hpal 4428`, `4535`; `skimmynz 0615`, `0749`, `0803`.
- **How careful a raid is follows from what it has left.** The one-wave raids start higher and hit through the gaze (`ellev`'s rogue: 96, 88, 76, 56, 36, 16, 8).
  The two-wave raids start lower and turn.
- **None of them could last our 11 gazes** (Estimate): a filmed melee loses a median 7.2 a gaze, 79 over eleven. Ours loses 3.4, about 38 over eleven.

### What takes the Sanity, films against ours

- **Unavoidable hits are harder on film.** Psychosis and Malady both take 12, one hit every ~2.1 s before wave 1. Ours takes 12 every 3.5 s and 3 every 20 s, about 60% of that rate (Estimate).
- On film they still hit a player at 40, once at 34 (`fryberg`, 34 to 22). Our core skips anyone at 40 or less (l.2975), so on our server only gazes and Brain Link
  can push a bot below 29.
- **Stunned tentacles mean no drain.** In every readable table the numbers stand still from the death of the illusion's last tentacle to the end of the stun. Our core delays
  all of Sara's casts by the length of the stun too (l.748). So a faster illusion saves one Psychosis per 3.5 s, and holding the Brain above 30% costs no Sanity.

## Who goes into the brain room

| Kill | Team | Healer in it | Second wave |
|---|---|---|---|
| `kamikaze` | 10 | discipline priest | same ten |
| `fryberg` | 10 | discipline priest | same ten |
| `skimmynz` | 10 | none | same ten |
| `starkadal` | 10 | none | nine; one rogue died on arrival at ~46:42 |
| `horizon` | 10 | not clear in wave 1, a priest in wave 2 | same nine, one swap |
| `celyss` | 10 | a priest | same nine, one swap |
| `ellev`, `nota-hpal` | 10 | none | no second wave |

- **Sanity never decides who goes.** The two swaps took out players with 76 and 82 Sanity. No raid note, chat line or addon alert I read names a Sanity limit.
- **Low players go in and come back** (from the tables): in at 22 and out at 14 (`fryberg`), 28 and 22 (`horizon`), 38 and 24 (`ellev`), 40 and 26 (`kamikaze`), 40 and 32 (`celyss`).
- Without a healer below it gets close: `starkadal`'s ten sat at 3-12K of ~30K health at 45:27 and stayed low for half a minute
  (`4527`, `4539`). Nobody died in that wave.
- **Skull hits, Sanity lost by the ten per wave** (from the tables; wave 1 / wave 2): `kamikaze` 106 / 82, `horizon` ~100 / ~68, `skimmynz` ~94 / not read, `ellev` ~80,
  `fryberg` ~62 / ~66, `celyss` 4 / ~80. Ours: ~116 in each of three waves.
- In `kamikaze`'s wave 1 none of the ten lost a 12 while below, and the platform players lost eight or so. So the brain room seems to protect from Psychosis there.

## Gazes

### Yogg's Lunatic Gaze in phase 3

- **It works as on our server:** five hits at 0, 1, 2, 3 and 4 s. The first 4 Sanity go in the same instant the cast appears, within 0.1-0.2 s
  (`kamikaze` 6:02.7, 6:38.7, 7:12.4; `0602`, `0603`).
- **Timing:** first gaze 10 to 19 s into phase 3, then one every 11 to 21 s, median 17 s. Ours: 7 s in, then every 13 to 22 s.
- **Most players don't turn early.** The first instant hit 17, 15, 14, 10 and 12 of 25 in `kamikaze`'s five gazes, 22 in the first gaze of
  `nota-hpal` and `fryberg`. The first hit is 48% of all hits in `kamikaze`, 83% in ours: our bots turn faster once the gaze is up.
- **Low players do turn early, and it works every time I could follow it:**

| Player | Sanity | Gazes | Hits taken |
|---|---|---|---|
| `fryberg`, rogue, alive and at full health (5:50-7:35) | 6 | last 6 | 0 |
| `fryberg`, warlock | 2 | last 2 | 0 |
| `kamikaze`, warlock | 32 | 5 | 0 |
| `kamikaze`, death knight | 26 | first 4 | 0 |

- **How the best one does it** (`skimmynz`, shadow priest, 2 hits in 7 gazes): an alert counts the 4 s of the gaze, then 8 s of "SAFE". In the safe time he
  casts on Yogg. After it he targets a Guardian on the other side of him, 2.5-3.5 s before the next gaze, and **keeps casting** (`0628`, `0640`, `0717`,
  `0721`, `0731`). He is back on Yogg 1 s after the gaze ends (`0734`).
- `kamikaze`'s recorder reacts to the alert instead ("Face Away!"), is 1.2-1.5 s late and takes 3, 4, 2, 1 and 1 hits. Before gaze 4 he was already on the Guardians and missed the first hit (`0653`).
- **Cost of one gaze in Sanity, seven raids** (average / median):

| Melee | Ranged | Druids, shamans, retribution (role unclear) | Tanks | Healers |
|---|---|---|---|---|
| 8.8 / 7.2 | 6.6 / 6.3 | 6.3 / 4.6 | 3.0 / 2.4 | 0.7 / 0 |

  Ours: melee 3.4, ranged 4.6, tanks 3.0, healers 0.5.
- **Tanks:** a paladin tank took nothing in the first gazes, then all five hits of one gaze: `kamikaze` 76 to 56 in the last one, `celyss` 76 to 56 at 7:42 (`0742`, `0744`).

### Where the raid stands during it

- **One group against Yogg's body, in all eight raids.** On the minimap the players sit inside the pool he rises from: `kamikaze` (`0620`, `0640`,
  `0700`), `skimmynz` (`0640`, `0700`, `0731`), `horizon` (`0650`, `0720`), `celyss` (`0635`, `0710`), `ellev` (`0430`, `0450`), `nota-hpal` (`4500`,
  `4520`), `starkadal` (`4805`, `4835`), `fryberg` (`0620`, `0655`).
  Some of these maps may draw only the recorder's own party.
- That is what makes "turn to a Guardian and keep casting" possible: the Guardians run in from outside, so Yogg is on one side and they are on the other (`skimmynz 0717`, `0721`).
- Our ranged stand 39 yd east of him with the Guardian piles in between, so facing a Guardian means facing Yogg. 71.6 of our first hits a pull come from that
  ([skulls-gaze-portals.md](skulls-gaze-portals.md)). The films support that sheet's idea of a ranged place beside Yogg.

### Skulls in the brain room

- One hit of 2 Sanity a second while a skull is in view, as on ours.
- `kamikaze`'s recorder never turns: 100 to 90 at 3:20-3:24, hitting the tentacle with the beam on him (`0320`, `0321`, `0324`).
- `fryberg`'s recorder loses 4 in wave 1 (3:14-3:15), then fights from the side of the tentacles that has the skulls behind him and loses nothing more (`0315`, `0317`, `0320`).
- About 40% of `kamikaze`'s wave 1 loss (44 of 106) falls in the first 6 s, 3:14 to 3:20, while they spread out to the tentacles. The worst single player lost 22 (a druid).
- **Nobody is seen running sideways past a skull**, the fix our own data points to. I followed only two recorders into the room, so this says nothing about the others.

## Phase 1

- **Deaths:** none before the last seconds in any film with readable raid frames. `kamikaze` lost a mage at the switch (2:12-2:15, `0215`) and brought him back.
- **Every Shadow Nova hits the melee for 17-20K** and nobody runs out: `ellev` −19.3K at 0:37, −19.8K at 1:09 (`0037`, `0109`). Lowest seen: ~15%
  health (`celyss` 1:27, `0127`), ~20% (`kamikaze` 1:54, `0154`), 10.5K of 29K (`starkadal` 43:13, `4313`).
- **Sara:** `ellev`'s eight novas left her at 717 health, because she regains a little between them. It took a ninth Guardian (1:30-1:46, `0138`).
  `eternity` needed eleven, one of them "killed not near Sara!" (`0220`).

| Kill | Raid saves used on the novas |
|---|---|
| `nota-hpal`, raid note (`4105`) | novas 1-2 nothing, 3 and 4 Divine Sacrifice, 5 Aura Mastery, 6 personal saves and healthstones |
| `kamikaze` | two Divine Sacrifices (0:46, 1:19), rogues' Tricks on the tank (`0054`) |
| `ellev` | Pain Suppression ~0:50, one Divine Hymn 1:38 |
| `celyss` | the tank's Divine Sacrifice at 2:08 only (`0210`) |
| `horizon` | none: all ready at 2:15 (**Inference**) |
| `starkadal` | Divine Guardian, ended 44:00 (`4400`) |

- Nothing here is shorter or safer than ours. Ours claims a save for each Guardian and takes as long per Guardian.

## Phase 2 on the platform

- **Kill order:** Constrictor first, always, dead in seconds. Then `ellev` takes the Corruptor before the Crusher (`0236`, `0307`); `celyss` and `skimmynz` take the Crusher before the
  Corruptor (`celyss 0238`, `0314`, `0420`; `skimmynz 0517`, `0542`), as ours.
- **Place:** loosely together in front of Yogg, then all against him for the last 10-20 s (`celyss 0549`, `horizon 0550`, `starkadal 4720`, `eternity 0529`).
  `ellev` numbers the ten portal places on the minimap (`0236`). `nota-hpal` calls speed drums 7 s before the portals (`4315`).
- **Brain Link:** an addon marks the pair with a star and a circle and they walk together. Five links in `kamikaze` cost 12, 16, 8, 0 and 0 Sanity.
  **Malady:** the player gets a blue square and says a countdown in chat (`nota-hpal 4334`).
- **Healing for the whole raid falls to almost nothing.** `ellev`'s three healers: 16K/s in the first 27 s, 2.1K/s until 2:41, 0.7K/s in the last
  81 s. The averages of `kamikaze`, `horizon`, `skimmynz` and `starkadal` are 2.9 to 5.4K/s. The healers refill: `ellev` 15 / 39 / 33% mana at 2:36 to
  74 / 92 / 81% at 3:50 (`0236`, `0346`), `celyss` 97 / 92 / 49% to 100 / 100 / 67%.
- **Deaths:** one or two a raid before phase 3, below or squeezed on the platform, mostly brought back by a battle resurrection. None seen in `fryberg`.
- **Tentacles alive when phase 3 starts: none** in the six raids filmed from the platform. The last one died 10 s or more before (`ellev` ~19 s,
  `skimmynz` ~10 s; `ellev 0336`, `celyss 0544`, `horizon 0550`, `starkadal 4720`).

## The switch to phase 3

- **Nobody waits at 30%.** The Brain falls through it at an even pace: `celyss` 38, 35, 30% at 5:44, 5:49, 5:54 (`0544`, `0549`, `0554`); `fryberg` 37.7, 34.0, 29.4% at 5:26, 5:30, 5:34 (`0530`, `0534`);
  `horizon` 34, 30.6% (`0600`); the same in `starkadal`, `skimmynz`, `eternity`, `kamikaze`, `ellev`. They have no reason to wait: the platform is clear.
- **It is close:** Induce Madness had 2 to 6.5 s left (`ellev` ~2, `celyss` ~3, `horizon` ~4, `fryberg` ~6.5).
- **Saved for phase 3:** Divine Sacrifice, Aura Mastery, Lay on Hands, Hand of Sacrifice and Pain Suppression all ready in `ellev` (`0346`) and
  `celyss` (`0554`); all but one Lay on Hands in `horizon`; the ones shown in `kamikaze` too (`0544`). Mana cooldowns go in the quiet end of phase 2:
  Hymn of Hope and Mana Tide at ~3:28 in `ellev`, Innervate at 5:19 in `kamikaze` (`0522`).
- **Bloodlust:** 14 to 29 s into phase 3 in all seven raids where I could read it, in four of them (`ellev`, `nota-hpal`, `kamikaze`, `starkadal`) within 4 s of the
  first gaze's end (`nota-hpal 4444`, `ellev 0414`, `skimmynz 0628`, `celyss 0624`, `fryberg 0600`).

## Video against ours, ranked by what it would give a raid without Keepers

| # | Topic | Films | Ours | What it means |
|---|---|---|---|---|
| 1 | Low players turn before the gaze | 6 Sanity lasts six gazes; 2.5-3.5 s early with a timer | everyone but healers turns only once the gaze is up, `Classes/YoggSaronTriggers.cpp:761` | **build it.** The replayed rule takes insane bots from 2.9 to 0.1 a pull ([ours.md](ours.md)). Ours can turn at 13 s after the last gaze began; the core never gazes sooner |
| 2 | Ranged place in phase 3 | against Yogg, Guardians on the other side | 39 yd east, Guardians in between, `ULDUAR_YOGG_SARON_PHASE_3_RANGED_SPOT` | **worth testing**, films back it. Our bots already swap to a Guardian 65° or more off Yogg during a gaze, `Jobs/YoggSaronTargets.cpp:199`, but from that spot the Guardians they shoot are closer to him than that |
| 3 | Number of gazes | 4-8 | 11 | every 17 s off phase 3 is a gaze less. A question of damage, see `phase-3.md` |
| 4 | Sanity lost to skulls per wave | 62-106, once 4 | ~116 | turn while walking in (`Classes/YoggSaronActions.cpp:1316` gives up on a moving bot). Standing on the right side is built, `Classes/YoggSaronActions.cpp:420` |
| 5 | Sanity limit for the brain team | none; in at 22-42 | 60, on the last trip 50, `Jobs/YoggSaronCommon.h:135-136` | keep it while ranged can fill the gaps. If a fourth wave leaves portals empty, a lower limit is an option: a trip costs 9-12 Sanity on average, 36-40 in the worst 1% (boss doc) |
| 6 | Speed through the illusion | nothing drains once it's done | same rule in the core, l.748 | each 3.5 s faster saves 12 Sanity and lengthens the time on the Brain |
| 7 | Healers in phase 2 | almost idle, refill mana | not compared | phase 2 is no argument against 3 healers (December's proposal 1) |
| 8 | Bloodlust | +14 to +29 s | under 12% of Yogg, `Jobs/YoggSaronPhase3.cpp:373` | the user's choice; December's model finds the moment neutral |
| 9 | Phase 1 novas | 0-5 saves | a save per Guardian, `Jobs/YoggSaronNova.cpp:426` | none |
| 10 | Brain at 30% | no wait, platform clear | waits only while a tentacle lives, `Jobs/YoggSaronBrain.cpp:357` | none; waiting costs no Sanity |
| 11 | Saves at the switch | all ready | kept for the last 13% of Yogg, `Jobs/YoggSaronTankSaves.cpp:99` | see `phase-3.md` |
| 12 | Tentacle order | Constrictor first | held player, Crusher, free Constrictor, Corruptor, `Jobs/YoggSaronTargets.cpp:112` | none |

**A rule to change with the first one:** at 15 Sanity or less a bot without a well stops fighting for good and stands behind Yogg (`Classes/YoggSaronTriggers.cpp:907`). The rogue at 6 Sanity shows
that turning for each gaze is enough to stay sane. Whether he kept hitting in between can't be seen.

**No film shows a fourth wave.** Our raid needs one without Freya's damage ([skulls-gaze-portals.md](skulls-gaze-portals.md)). The films' longest phase 2 has two.

## What the footage could not settle

- Which way other players face. "Turned early" is read from their Sanity not moving, so standing out of sight or being dead could look the same; only the `fryberg` rogue was checked to be alive.
- Whether the rogue at 6 Sanity did damage all along. Whether players run sideways past the skulls. Why `celyss`'s first wave lost only 4.
- Whether Psychosis can hit players in the brain room on our server (our core's filter doesn't check height, l.2975).
- Tentacles alive at the switch, and the platform's kill order, in `kamikaze` and `fryberg`: both were filmed from below.
- Army of the Dead and most potions. The saves used on each nova in `fryberg`, `skimmynz` and `horizon`.
- Where Classic differs from 3.3.5: the drain rate does (above), the health does (December), the rest is assumed equal.
- Four more 0 light views are listed but not downloaded: `Z1DR-qSKGCA`, `jGKWyIp7zcQ`, `CztZCq-Ruyg`, `0bkrFjkoKQw`. A melee one with a Sanity table would answer the first three points.
