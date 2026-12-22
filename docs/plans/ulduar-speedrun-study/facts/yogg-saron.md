# Yogg-Saron 25-man, hard mode: fourteen recorded kills against ours

Research only. Times like `4:56` are time in the saved video file; `+100 s` counts from the start of phase 3. **Inference** marks
what a frame or trace doesn't show directly, **Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/yogg-saron/` in the server repo; `ellev 0456` is `yogg0-ellev-0456.jpg`, the
  `insane`, `indounite` and `veridis` files start with `yogg1-`, the last four videos have no prefix. **Voice:** `text/video/guide-yogg0.srt`.
- **Ours:** the 30 pulls of the newest build with enough of them, `bin` 1797763002000 (2026-12-20), traces `603_1` to `603_30`
  `_yogg-saron_1797763186-243`. Freya only, median item level 226, 2 tanks, 4 healers, 19 damage dealers.
- **Code** is under `src/Ai/Raid/Uld/YoggSaron/`; "boss doc" is `docs/raids/ulduar/yogg-saron.md`; "core" is `boss_yoggsaron.cpp`.
- **Keepers:** "0 light" is no Keeper up. No kill with Thorim up is used for phase 3.

## TLDR

1. **All 7 wipes in 30 pulls are tank deaths in phase 3, and all in slow pulls.** The 16 pulls with Yogg under 12% by +150 s all
   won; of the 14 later ones 7 did. Three wipes ended about 3, 8 and 11 s short of the kill (Estimate).
2. **The 0 light raids win by finishing early, not by holding the Guardians better.** Their casters are on Yogg in every
   sampled frame, he dies at +74 to +146 s, and their tanks die too: at +115 and +125 s in both kills filmed by a tank.
3. **Copying that would lose us kills.** We need 188 s because 47% of our damage goes on Guardians, and that damage is what keeps
   our tanks alive. All on Yogg, our model gives a kill at about +145 s but first tank deaths near +100 s: 6-28% won, not 52-86%.
4. **Worth testing: 3 healers and a 20th damage dealer**, as five kills and the guide do. Estimate: phase 3 about 9 s shorter,
   1 to 5 more kills in 30 pulls. The model doesn't price the lost healer.
5. **We can't save a portal wave.** The one-wave kills send 10 damage dealers into a Brain with 22% less health. Our bots need 39 s
   on the Brain per wave for two waves and can get at most about 29 s.
6. No sampled frame shows Guardians kited, slowed or parked as a plan. It can't work: they run 12 yd/s, immune to slows and stuns.

## Where the time goes

Health, ours / Classic: Yogg 57.2M / 54.9M, Immortal Guardian 572K / 488K, Brain 8.91M / 6.92M (`fryberg 0330`), Sara 260K / 200K.
On private 3.3.5 servers Yogg has 44.0M. "Rate" is damage on Yogg only, over his 28.5% of phase 3 (30% to 1.5%, where he dies).

| Kill | Keepers | Phase 1 | Phase 2 | Waves | Phase 3 | Rate on Yogg | Yogg at our health |
|---|---|---|---|---|---|---|---|
| `nota-hpal` (end-of-phase gear) | none | ~1:28 | 1:58 | 1 | 74 s | 211K/s | 77 s |
| `ellev` | none | 1:45 | 2:07 | 1 | 99 s | 158K/s | 103 s |
| `kamikaze` | none | 1:58 | 3:34 | 2 | 107 s | 146K/s | 112 s |
| `fati-enh` | none | - | - | - | ~114 s | ~137K/s | ~119 s |
| `fryberg` | none | 1:52 | 3:30 | 2 | 123 s | 127K/s | 128 s |
| `starkadal` | none | - | - | - | ~129 s | ~121K/s | ~135 s |
| `skimmynz` (item level 218) | none | 2:05 | 3:36 | 2 | 130 s | ~122K/s | ~134 s |
| `celyss` | none | 2:05 | 3:39 | 2 | 133 s | 117K/s | 139 s |
| `horizon` | none | 2:17 | 3:36 | 2 | 146 s | 107K/s | 152 s |
| `insane` (3.3.5, later gear) | Freya | 2:02 | 4:46 | 3 | 169 s | 74K/s | 220 s |
| `indounite` (3.3.5, later gear) | Freya | 3:00 | 7:09 | 5 | 186 s | 67K/s | 243 s |
| `veridis` (3.3.5, later gear) | Freya | 2:53 | 5:35 | 4 | 224 s | 56K/s | 291 s |
| **ours, median of 23 kills** | **Freya** | **2:25** | **4:33** | **3** | **188 s** (168-221) | **87K/s** | **188 s** |

`eternity` (0 light, Icecrown gear, 87 s) shows tactics only. `harmony-dk` probably has all four Keepers up (Inference: its
achievement popups lack every "Lights in the Darkness" one), so its phase 3 is not used.

**We beat every Freya kill on film in phase 3 rate**, in lower gear. Against `kamikaze` and `fryberg`, close to us in gear:

| Part | Ours slower by | Why | Kind |
|---|---|---|---|
| Phase 1 | 27-33 s | 11 Guardian deaths near Sara instead of 8, about 11.5 s each in both | setting (Sara's health) |
| Phase 2 | 59-63 s | one more 80 s wave: Brain has 1.29x the health, and Induce Madness starts with the portals (core l.1550), not ~6 s later | setting |
| Phase 3 | 5 s | Yogg's extra health | setting |
| Phase 3 | 60-76 s | 47% of our damage goes on Guardians | tactic, needed for our tanks (below) |

**Our phase 3 damage** is 171K/s in all: 16.4M on Yogg, 14.75M on Guardians (ranged 8.07M, melee 4.81M, the rest tanks and pets).
`ellev` does 216K/s with 73% on Yogg. All of our damage on Yogg would finish him in 96 s.

### The wipes

| Trace | First tank dead | Yogg under 12% | Lowest Yogg |
|---|---|---|---|
| 603_11 | +114 s | never | 17.5% (4 dead before phase 3, 2.0M of tentacles left) |
| 603_25 | +135 s | +170 s | 10.7% |
| 603_10 | +158 s | +190 s | 10.7% |
| 603_20 | +160 s | +152 s | 7.8% |
| 603_17 | +176 s | +154 s | 3.3% |
| 603_27 | +181 s | +159 s | 2.15% |
| 603_19 | +198 s | +168 s | 3.85% |

The kills cross 12% at +128 to +177 s, median +144 s. In 9 of the 23 a tank died too, eight of them at +173 s or later. So the wall
stands at about +160 to +200 s, and the median kill at +188 s lands on it. Kills by tank pair: warrior and druid 7 of 10, paladin
and death knight 7 of 10, paladin and druid 9 of 10. Older builds: 51 of 70, 45 of 60, 49 of 60, 45 of 60.

### Guardians alive in our phase 3 (median of 30 pulls, up to the first tank death)

"Weight" is each tank's pile in the boss doc's terms: a full Guardian counts 17.2, one at 30% counts 6.4. Over 80 is deadly.

| At | +45 | +60 | +75 | +90 | +105 | +120 | +135 | +150 | +165 | +180 |
|---|---|---|---|---|---|---|---|---|---|---|
| Alive | 5 | 6 | 7 | 9 | 10 | 12 | 13 | 14 | 16 | 17 |
| Weight, heavier / lighter tank | 17/0 | 20/11 | 37/17 | 24/13 | 25/10 | 37/22 | 26/15 | 31/20 | 67/38 | 69/46 |
| Yogg | 24.9% | 22.9% | 21.3% | 19.3% | 17.2% | 15.8% | 13.4% | 11.2% | 6.8% | 3.8% |

The weight stays low until our ranged drop the Guardians at 12% of Yogg (+144 s median), then doubles. A Guardian at 90% health or
more hits our tanks for 20.0K a swing (median), one at 30-40% for 7.2K, one under 10% for 1.2K, and anyone else at 90% for 40.6K.

## What the raids do

### Phase 1

- Eight Guardian deaths on Sara against our eleven; no trick seen. The pace per death is the same as ours.
- `nota-hpal` shows a raid note that assigns Divine Sacrifice and Aura Mastery to Shadow Novas 3 to 5. Ours claims a cover per
  Guardian already (boss doc, Shadow Nova).

### Phase 2: the brain room

| | Who goes in | First wave on the Brain | Brain per wave |
|---|---|---|---|
| `ellev` | 10 damage dealers, no healer (`0310`, `0330`) | 3:06-3:53, ~47 s | 100 to 30% |
| `nota-hpal` | 10 damage dealers, no healer (`4328`, `4414`) | 30% at 58 s after the portals (`4422`) | 100 to 30% |
| `fryberg` | 9 and a discipline priest | 3:32-4:09, 37 s (`0405`, `0410`) | 38%, then 31% (`0531`) |
| `kamikaze` | 9 and a healer | 3:38-4:17, 39 s (`0338`, `0415`) | 40%, then 27% (`0541`) |
| **ours** | 9 and a healer | **~27 s** | **29%, 24%, 17%** (mean 24%) |

- **Why one wave is enough for two raids:** no healer in the room, the longest stay, and damage. `ellev`'s ten do about 10.3K/s
  each on the Brain (Estimate), 4.85M in one visit. On our Brain the same visit would remove 54%, so also two waves.
- **Our bots are quick:** through the door 18.7 s after the portals and on the Brain at +29 s, the same as `fryberg`. They do 8.9K/s
  each there against his team's ~7.7K. They leave with 4.5 s left (median); `fryberg` leaves with 1.3-3 s.
- **Saving a wave needs 35% per wave.** 100 damage-dealer seconds remove 9.97%, so 351 are needed: 39 s for nine bots. The cast ends
  60 s after the portals and our bots arrive at +29 s. A tenth damage dealer in place of the healer gives about 29% at the most.
- **Back on Yogg:** `fryberg` hits him 5 s after phase 3 starts (`0540`, `0544`), `kamikaze` within 6 s (`0547`, `0549`). Our team's
  first hit is at +13.4 s, but his first Lunatic Gaze falls into that walk (+7 to +11 s), so a faster walk gains almost nothing.

### Phase 3

**Who hits what.** Casters stay on Yogg in every sampled frame of `ellev`, `skimmynz` and `insane`. Melee differ: on Guardians in
`starkadal` (`4849`, 48:31-49:07), on both in `fati-enh` (`5136`, `5257`), on Yogg in `kamikaze` (`0656`) and `fryberg` (`0648`). The guide:
melee "mostly work on the ads while your casters blast yog" (2:29). No raid is seen waiting for a health line before going to Yogg.

**How many Guardians, how healthy.** They let them stay nearly full:

| Kill | Time in phase 3 | Guardians on screen | Yogg |
|---|---|---|---|
| `ellev` `0456` | ~+64 s | 6-7 at 78-100% | 10.5% |
| `fryberg` `0648` | ~+73 s | 7: six at 86-95%, one at 39% | 11.3% |
| `nota-hpal` `4536` | ~+74 s | 7 at 82-100% | 1.6% |
| `celyss` `0704` to `0740` | up to ~+105 s | 8 at 0-93%, then 8 or more at 98-100% after the second beacon | - |
| `horizon` `0740` | ~+100 s | 9: 86, 58, 43, 19, 8 and four at 0% | - |
| **ours** | +75 s / +105 s | 7 / 10, on average near or under 30% (from the weights) | 21% / 17% |

**Who holds them.** One tank in the two fastest: a paladin in `ellev`, a warrior in `nota-hpal`. Two in `celyss`, `horizon` and the
guide, each with a pile of his own, as ours. No kill shows a third.

**How the tanks live, and die.**
- `ellev`: outside cooldowns chained on one tank from the first beacon to the kill (`0501`, `0513`, `0525`): Pain Suppression, Hand of
  Sacrifice. The guide has tanks use their own cooldowns after each beacon (3:29).
- `celyss` (paladin tank): Lay on Hands is gone by 7:40, he runs along the wall with his pile at 7:52-7:58 (`0758`) and dies at +125 s
  (`0804`). Yogg is at 4% and dies about 7 s later.
- `horizon` (paladin tank): dies at +115 s, takes his Soulstone and dies again 6 s later. The second tank lives to the kill (`0805`, `0820`).
- The guide: tanks live if all Guardians are low, "but 8 ish High HP ads will kill them otherwise" (4:59).

**Shadow Beacon.** Draggers named in advance taunt the marked Guardians out in separate directions (guide 2:47; `horizon` `0740`, `ellev`
`0525`, `fryberg` `0728`). Classic marks 3, then 5. Our core always marks 3 (l.1354-1357). The two fastest kills see one heal, the slower
ones two; ours see three or four, at about +55, +101, +147 and +193 s.

**Lunatic Gaze and Deafening Roar.** Look away from Yogg during the gaze (guide 0:52), Aura Mastery on each roar (guide 3:41, raid note in `nota-hpal`).

**Position.** The guide stacks the whole raid behind or beside Yogg so he can't parry (2:14), as in `fryberg` `0648` and `skimmynz` `0700`.
**Cooldowns.** Bloodlust: `ellev` at 4:13, 21 s into phase 3. Ours waits for 12% by the user's choice. In our model the moment is neutral.
Warlocks summon Infernals in `ellev` (five, from ~4:07), `skimmynz` (four or five, `0700`) and `horizon`.

**Sanity Wells in the Freya kills.** Single players step in between jobs (`insane` 9:45-10:30). In `insane` `1015` and `indounite` `1134` the
raid fights beside a well with Guardians around it. No raid-wide use seen in the sampled frames.

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| Ranged target in phase 3 | Yogg (3 kills, guide) | Guardians above 30%, `Jobs/YoggSaronTargets.cpp:229`; Yogg only under 12%, `Jobs/YoggSaronPhase3.cpp:311` | on purpose, keep |
| Melee target | Yogg or Guardians | Yogg; healed Guardians or gazes only, `Jobs/YoggSaronTargets.cpp:224` | none worth closing |
| Healers | 3 (5 kills, guide) | 4, `mod-dungeon-clear/src/TestRun/DcTestDungeonRegistry.cpp:639` | **proposal 1** |
| Infernals | 3 kills | none, `docs/classes/warlock.md:176` | proposal 2 |
| Brain team | 9 and a healer, or 10 | 9 and a healer, `Jobs/YoggSaronPortals.cpp:222` | doesn't save a wave |
| Leaving the brain room | 1.3-3 s left | 4.5 s left, `Jobs/YoggSaronBrain.cpp:90` | user's choice, worth ~1% of the Brain |
| Beacon drags | named taunters | same, `Jobs/YoggSaronBeacon.cpp:193` | none |
| Roar | Aura Mastery | same, `Jobs/YoggSaronRoar.cpp:95` | none |
| Drain Life | kicked (`kamikaze`) | kicked, `Jobs/YoggSaronInterrupts.cpp:103` | none |
| Outside cooldowns on tanks | from the first beacon | raid saves from 13% of Yogg, `Jobs/YoggSaronTankSaves.cpp:99` | tried earlier, kept no tank |
| Tank piles | one or two | two, `Jobs/YoggSaronTanks.cpp:260` | none |

## Proposals, ranked

### 1. Test 3 healers and 20 damage dealers

- **Change:** `Sized(25, 2, 4)` to `Sized(25, 2, 3)` in the `uld-yogg` row (`DcTestDungeonRegistry.cpp:639`). No boss code.
- **Evidence:** three healers in `ellev`, `kamikaze`, `skimmynz`, `horizon`, `nota-hpal` and the guide (0:25). Our four heal 15.1K/s and
  waste 54% of it.
- **Gain (Estimate):** 20 / 19 = +5% damage. The race model then kills 9-11 s sooner and wins, in its optimistic / middle /
  pessimistic fit, 89/85/68% instead of 86/73/52% (real today: 77%). Reaching 12% about 7 s sooner would also have brought 6 of
  our 14 late pulls to +152 s or earlier, and 3 of those 6 were wipes (603_17, 603_20, 603_27).
- **Risk:** the model only adds damage, it doesn't take the healing away. Tanks die to several 20K swings at once, so wasted healing
  doesn't prove that three are enough (Inference). One healer goes to the brain room, which leaves two on the platform. The raids that
  do it have shorter fights. The roster must still hold the priest or shaman wanted against fear.
- **Window must show:** phase 3 of 178 s or less over 30 pulls. Kills alone can't prove a step from 77% to 85% in one window.
- **Back out if:** the first tank dies more than 10 s earlier, deaths before phase 3 rise by 2 a pull (now a median of 1), or kills drop.
- **Confidence:** medium.

### 2. Warlocks summon an Infernal once near the end

- **Change:** `Inferno` on the tanks' pile at about 16% of Yogg, once per warlock, 60 s each. New action in the warlock or boss code.
- **Gain (Estimate):** 1-3% raid damage for 60 s, so 1-2 s. Real Infernal damage on our server isn't measured.
- **Risk:** low. Its landing could pull a Guardian that is still in its 4 s spawn sleep.
- **Window must show:** Infernal damage in the logs. **Back out if** more Guardians leave the tanks. **Confidence:** low. Not worth a window
  of its own; do it only when somebody works on warlocks anyway.

## Not worth copying, and why

- **Casters on Yogg from the start, or a higher line than 12%.** The user was offered about 18% on 2026-11-29 and kept 12%. The model
  agrees (won, optimistic / middle / pessimistic): today 86/73/52, line at 15% 78/63/33, at 18% 65/39/17, no line at all 28/8/2.
- **The videos' whole tactic with early Bloodlust:** kill at about +145 s, 6-28% won. It needs tanks who die a fifth as often as ours.
- **One tank for all Guardians:** works for 74-99 s only.
- **Kiting or slowing Guardians:** speed 12 yd/s against a player's 7, immune to slow, root and stun (`creature_template` 33988: `speed_run` 1.71429, `CreatureImmunitiesId` -286). Not seen in any kill.
- **Guardians parked in a well:** the well's -50% damage applies to players only (spell 64169).
- **Ten damage dealers in the brain room:** no wave saved, and the user set exactly one healer there.
- **Bloodlust earlier:** neutral in the model at 15% and 20%. **Potions kept for the end:** under 1 s.
- **Target Dummies** (`horizon`): no effect seen on the Guardians.
- **Soulstone on a tank:** `horizon`'s dies again 6 s later; the boss doc records the same for ours.

## Questions for the user

1. **Should one test window run Yogg-Saron with 3 healers and 20 damage dealers instead of 4 and 19?** The extra damage dealer should
   shorten phase 3 by about 9 s. All our wipes are tanks dying there, and three were 3 to 11 s short of the kill. The danger is that
   three healers can't keep the tanks up, or the raid in phase 1. Recommendation: yes, one window of 30 pulls, and back to 4 if the tanks die earlier.

Not asked again: the 12% line, Thorim, the single brain room healer and Bloodlust at 12% are decided, and this study supports them.

## Not established

- **Whether the raids' tanks are tougher than ours.** Health, armour and avoidance aren't readable. Theirs died earlier, under heavier piles.
- **A Freya-only kill in Ulduar gear.** All three on film wear later gear on 3.3.5 servers.
- **Who heals and what each raid's total damage is**, apart from `ellev`. The rates above count damage on Yogg only.
- **A third tank instead of a damage dealer.** Not in any kill. The model says 83/77/60 against 86/73/52, so no clear gain.
- **The race model** is fitted to our 30 pulls (middle fit: kill at +183 s, 73% won; real: +188 s, 77%). It ranks ideas; it isn't a forecast.
- **Positions** are read from the camera and not checked with `navprobe`.
