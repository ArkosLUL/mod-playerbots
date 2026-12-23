# Ulduar 25 hard mode speed kills against our strategies

The user's ask (2026-12-22): the study done for Trial of the Crusader
([toc-speedrun-study](../toc-speedrun-study/toc-speedrun-study.PLAN.md)), now for the Ulduar bosses. "I am interested in hard
modes, normal modes are not as useful." The research is done; nothing is built. **The user went through the
[proposals](#proposals-across-the-raid) on 2026-12-23: [what they decided](#what-the-user-decided-2026-12-23).** Each boss doc holds the
evidence, arithmetic, risks, code places, back-out rule and user questions of its proposals; read it before building one.

Footage, kill times and landmarks: [SOURCES](ulduar-speedrun-study.SOURCES.md) (full runs, ten bosses) and
[SOURCES-2](ulduar-speedrun-study.SOURCES-2.md) (Thorim, Mimiron, Yogg-Saron, Algalon).

## Result

Ours are 25-man test pulls of the 2026-12-20 builds, item level 226. Video times are scaled to our health (our `mhp` divided by that video's),
so they compare directly with ours; for Freya and Vezax the scaling is an **Estimate**.

| Boss and hard mode | Ours | Raids in similar gear | Fastest | What the gap is |
|---|---|---|---|---|
| [Flame Leviathan](facts/flame-leviathan.md), four towers | 5:23, 30 of 30 | 3:02-4:27 | 2:11 | our demolishers assume 100 energy and have 50: ~80 s |
| [Razorscale](facts/no-hard-mode.md) | 6:31, 30 of 30 | 3:54-4:14 | 3:42 | she flies up a second time; ranged walk instead of casting while she is chained |
| [Ignis](facts/no-hard-mode.md) | 2:41, 30 of 30 | 2:31-3:19 | 2:09 | none |
| [XT-002](facts/xt002.md), Heart killed | 7:22, 30 of 30 | level: 131K/s on him against 125-138K/s | - | casters and hunters on Life Sparks 30% of the time |
| [Assembly of Iron](facts/iron-assembly.md), Steelbreaker last | 4:31, 28 of 30 | 4:01 (3.3.5), 4:25-4:43 | 2:58 | Rune of Power: their whole raid stands in it, 0-7 of ours |
| [Kologarn](facts/no-hard-mode.md) | 2:23, 30 of 30 | 1:49-2:23 | 1:09 | ranged on Rubble |
| [Auriaya](facts/no-hard-mode.md) | 3:08, 29 of 30 | 2:43-2:49 | 1:43 | everybody switches to the Feral Defender; one idle Sentry can stop the raid |
| [Hodir](facts/hodir.md), under 3 minutes | 2:46, 34 of 34, cache in 29 | 2:15-2:39 | 1:58 | Storm Power on half the dealers; druids freed 10-20 s late |
| [Thorim](facts/thorim.md), Sif joins | hard mode kept in 48 of 63, 33 hard kills; phase 2 3:18 | phase 2 3:18-4:16 | phase 2 2:25 | ~40 s slower through the gauntlet; tanks die late to Unbalancing Strike |
| [Freya](facts/freya.md), three Elders | 6:17, 30 of 30 | 6:07 | ~2:26 | the last wave is killed before she is burned |
| [Mimiron](facts/mimiron.md), Firefighter | 8:47, 52 of 60; 6:49 without handovers | 6:25-7:13 without handovers, the three fastest | - | phase 4; deaths after the first Laser Barrage |
| [Vezax](facts/vezax.md), Saronite Animus | 5:09, 26 of 30 | ~5:20 (3.3.5) | 4:59, on Classic's later Animus | none in time; all four wipes in the Animus phase |
| [Yogg-Saron](facts/yogg-saron.md), Freya only | 23 of 30; phase 3 3:08 | phase 3 1:43-2:32 without Keepers, 3:40-4:51 with Freya (later gear) | phase 3 1:17 | Guardian damage, which our tanks need |
| [Algalon](facts/algalon.md) | 5:51, 23 of 30 | 6:33 (3.3.5), 5:57 | 3:50 | ~9.5 s lost at each Big Bang against ~6 |

## What the user decided (2026-12-23)

This wins over the tables below and over the boss docs. Numbers are the tables'.

**Build in round one:**

- **1, with a condition: a demolisher is topped up before it throws its gunner**, since nobody grabs crates for it while he rides
  ([measured](facts/flame-leviathan.md#5-proposals-ranked)). The gunner whose turn comes next gets crates before the emptiest demolisher does, also when
  part of the 25 is lost, and loads once the bar is about full. The study's additions, for the lane to tune: a demolisher that is already
  full goes first, and the wait has a limit so the throws don't stall.
- **2, 3, 6, 10, 12, 13, 14** as proposed. On 2 the user adds that siege gunners should help kill the adds: the cannon already takes an add before
  him (`SiegeEngineTurretAction`), so keep that order.
- **4, changed: the off-tank braces for the Sentries instead of the raid's wait getting a limit.** He has a big defensive up before they
  reach him (~12-14 s after the engage), and a bear is in Dire Bear Form before the pull with no Nature's Grasp ahead of the shift, which is what
  killed him in both bad pulls ([evidence](facts/no-hard-mode.md#proposals)). The bear part is the study's finding, not the user's
  words; better in Auriaya's own code than in the shared druid strategy. The limit on the wait is not agreed.
- **5, changed: boots yes, but whoever arrives first waits.** They stand at the trigger without hitting Thorim until the gauntlet tank is at the
  jump, and start phase 2 without him only when Sif is about to leave (~150.5 s after Touch of Dominion, less a margin the lane tunes). "I don't
  want to have a situation when non-tank bot triggers Phase 2 while the gauntlet tank is nowhere near the balcony". Today that is the
  normal case ([measured](facts/thorim.md#1-nitro-boosts-for-the-run-to-thorim-new)). Nobody may run into a Paralytic Field on boots: keep to the
  existing waypoint chain.
- **7** as proposed: the tank gets about 6 s alone on the Animus instead of 2.
- **8, changed: stop line 10%**, not 5%.
- **11, with a check:** the paladin must live through it. `FinishRaidCover` (`RaidDefensive.cpp`) already takes the damage transfer off once Divine
  Guardian is up, so cast it through that path, only with enough health, and count paladin deaths after the cast.
- **15 as a try:** out again if it wipes raids.

**Tried and out again:** 13. Four dealers need 16 s for a spark (7.5 with everybody), 57 wipes in 60 pulls (`9c5770c57`). On
`d7cf9fb65`, half of 14, the melee walk back in the void (5 dead to Dark Matters in 30 pulls, no more kills), and half of 11, the phase 4
casts (Hand Pulse 1.3 dead a kill against 0.6-0.7).

**Build in round two, once round one has passed a window:**

- **19** as proposed.
- **20, 21 and 22, each as a try.** 22 is the Algalon test with two tanks instead of three.
- **23 as a try, with two conditions.** When the user tried it, Static Disruption on everyone in the rune (+75% nature damage taken) killed the raid. So
  paladins cover the rune time with Divine Sacrifice, never the tank holding Steelbreaker. When the rune fades, healers go to their spread
  spots a few at a time, since a walking healer can only cast instants.

**Put off, only on a new word from the user:** 25 (for when Vezax still wipes after 7) and 27 (it waited for 13, which failed).

**Rejected:** 9 (icicles drop on players, so a group draws more of them and has to move more), 16 and 18 (depend too much on gear), 17 (the roster
stays), 24 (agreed at first, taken back the same day), 26 (no time spent shooting before a pull), 28 (too fragile; real raids do it with knockbacks, too hard to script).

**Energy, for 1:** 33109's `ManaModifier` is 0.5, the siege engine's (33060), its turret's (33067) and the chopper's (33062) 1. In our own pulls a
barrel (5 energy) takes 10% off a demolisher's bar (1010 times) and a crate (25) adds 50% (159 times): 50. Read `GetMaxPower(POWER_ENERGY)` and the
change is right either way. It isn't a recent change: the modifier is 0.5 in every `creature_template.sql` release checked since 2016, and
`setPowerType` has multiplied by it as long. Core `54783860e` (2026-08-31) only made demolishers spawn with a full bar.

## Proposals across the raid

Gains are estimates from the boss docs, not re-derived. "Reopens" names an earlier decision or boss doc rule the change goes against. A window may
carry two changes on a boss only where each has its own measure.

### Round one: the safest change for each boss

| # | Boss | Change | Gain | Confidence | Risk | Reopens |
|---|---|---|---|---|---|---|
| 1 | Flame Leviathan | Play the real 50-energy pool: grab a crate only when it fits, the emptiest demolisher first, burst to 10 stacks | ~80 s | high on cause, medium on size | low | - |
| 2 | Flame Leviathan | Siege gunners fire their cannon, demolisher gunners shoot the lifts | ~14 s after 1 | medium | low | - |
| 3 | Razorscale | Ranged hold still while she is chained; the landing spot corrected to the core's | 10-12 s, fewer third landings | high | low | - |
| 4 | Auriaya | One idle Sentry no longer stops the raid | the one wipe in 30, and a kill 2 minutes late | high | low | - |
| 5 | Thorim | Nitro Boosts for the run from the last giant to him | ~6 s: ~4 more hard kills in 63 | medium, one video | low | - |
| 6 | Thorim | Shorter walks between the corridor fights | ~8 s: ~3 more hard kills in 63 | medium | medium | - |
| 7 | Vezax | Tank lead on the Animus from 2 s to about 6 | up to 2 of the 4 wipes, costs ~3 s | high on cause | low | - |
| 8 | Vezax | Stop line from 15% to 5% | ~4 s, up to 20 | high | low to medium: he must not die before the Animus | the boss doc's 15% |
| 9 | Hodir | Ranged in one group ~13 yd out, so one Storm Cloud reaches all | 10-17 s | high on cause, medium on size | medium: icicles, threat | the user kept 15 yd for the pick-up |
| 10 | Hodir | Melee and area spells on the first eight ice blocks | 5-7 s | medium-high | low | the boss doc keeps melee off ice |
| 11 | Mimiron | Divine Sacrifice at a fixed moment after the first Laser Barrage of phases 2 and 4 | wins 87% to ~91%, ~3 s | medium | low | - |
| 12 | Assembly | Use the rune Brundir leaves; accept runes from 17 yd off a Rune of Death | 9-10 s | medium | low | - |
| 13 | XT-002 | Only four dealers shoot each Life Spark | 12-17 s | medium | low | - |
| 14 | Algalon | Melee walk back to him inside the void; leave for Big Bang by the star forecast | ~8 s | high, medium | low to medium | - |
| 15 | Freya | Burn her from the sixth wave's spawn when it is a Conservator | ~35 s in 4 pulls of 10 | medium-high | medium: its silence | - |
| 16 | Kologarn | Ranged ignore the second Rubble wave | ~8 s | medium | low to medium | - |
| 17 | Yogg-Saron | 3 healers and 20 damage dealers, test roster only | phase 3 ~9 s, 1-5 more kills in 30 | medium | medium: one window, then judge | - |

### Round two: after round one has passed a window

| # | Boss | Change | Gain | Confidence | Risk | Reopens |
|---|---|---|---|---|---|---|
| 18 | Razorscale | Raid on her landing spot, then Bloodlust at the first landing | 5-9 s, then up to 2:45 if she stays down | medium, about even odds | medium | - |
| 19 | Thorim | Paladins keep Divine Sacrifice from +45 to +146 s for the late strikes | 2-3 more hard kills in 63 | medium | medium | - |
| 20 | Mimiron | Phase 3: ranged stay on the Aerial Command Unit, second core at 45%. Never the 45% alone | 11-16 s | medium-high | medium | - |
| 21 | Mimiron | Phase 4: ranged cast no area spells | 8-10 s | medium, own logs only | low to medium | - |
| 22 | Algalon | Two tanks and 19 dealers | ~15 s | medium | medium: no spare tank | - |
| 23 | Assembly | Steelbreaker fought on Molgeim's last rune until it fades | 7-10 s in the phase we wipe in | medium | medium: Static Disruption | the boss doc's "never in the spread phase" |
| 24 | Auriaya | Nobody switches to the Feral Defender | 15-20 s | good | medium | the boss doc's kill order |
| 25 | Vezax | Main tank ~10 yd toward the camp | up to 2 of the 4 wipes | medium | `navprobe` first | - |
| 26 | Flame Leviathan | Shoot down pyrite before the pull | 20-30 s after 1 | medium | the harness must wait ~1 minute | - |
| 27 | XT-002 | Second tank holds Life Sparks beside the melee, south side only | 10-28 s after 13 | medium-low | medium: `navprobe` first | the boss doc's "Tanks don't take sparks" |
| 28 | Freya | Whole raid on the lasher pack, out together at ~15% | ~20 s | medium-low | medium | close to a back-line walk the user dropped |

Small or doubtful ones stay in the boss docs: four Leviathan riders at once, Kologarn's left arm as the last blow, Mimiron's earlier Heroism, Algalon's
melee opener and meteor distance, Thorim's ranged down, Hodir's far ice blocks, Vezax's single camp, Assembly's casters in Overload, Freya's Gifts, Yogg-Saron's Infernals.

**Checked against the code, the core or a frame before this was written:** 1 (`Creature` pool 100 x `ManaModifier` 0.5 for 33109 and 33167, `Unit.cpp:6986`; the bar
reads 50 in `hpal-wk1-0002`), 2 (`FlameLeviathanActions.cpp:573`), 3 (`boss_razorscale.cpp:190` against `RazorscaleCommon.h:73`; `harmony-dk-8210`), 4 (a count of
casts in `603_1084`: all 19 damage dealers together under 45 in 10 s until +80 s, and again from +120 to +210 s), 5 (`harmony-dk-3116`), 7 and 8 (`VezaxCommon.h:56-62`,
`egor-vezax-0448`), 9 (`suffer-hodir-0105`), 10 (`HodirTargets.cpp:163`, `egor-hodir-0118`), 11 (`mim-overclock-0301`), 12 and 23
(`IronAssemblyStands.cpp:389-425`, `egor-iron-0332`), 13 (`XT002Targets.cpp:191`, `egor-xt-0246`), 14 (`AlgalonUnder.cpp:621`, `insanity-0148`,
`nota-hpal-4814`), 15 (`boss_freya.cpp:614`, `fati-enh-3300`, `nota-hpal-2645`), 16 (`KologarnTargets.cpp:22`), 17 (`yogg0-ellev-0456`), 19
(`starkadal-2651`), 20 (`harmony-dk-4925`), 22 (`DcTestDungeonRegistry.cpp:624`), 24 (`AuriayaTargets.cpp:28`, `hpal-wk1-2058`).

## Yogg-Saron: the user's tactic stands

The user runs Freya as the only Keeper, so phase 3 is played as without Keepers: nobody can kill an Immortal Guardian. Kills with Thorim up were not
used for phase 3, since his Titanic Storm kills them. The raids without Keepers win by burning Yogg before their tanks die. Copying that would win 6-28% of
our pulls in the fitted model, against 52-86% now: the damage we put into Guardians is what keeps our tanks alive. The 12% line is the user's choice
(2026-11-29) and the study supports it.

## Raid doc lines to correct when a boss is next touched

- `flame-leviathan.md`: "Max pool is 100 for all of them" is wrong for the demolisher and its mechanic seat, which hold 50. That also explains its open gap "The
  crate grab ceiling was not holding". `tools/botobs/bosses/flame_leviathan.py` reads the power percent as energy, so its demolisher energy and barrel figures are
  doubled.
- `auriaya.md`: Sentinel Blast is not just "healed through": three ticks in a row kill.
- `mimiron.md`: the damage check in "Phase 3 is the DPS check" (Emergency Mode adds 25% health), the 25 s event delay (now 23 s), "the storm after barrage 1 then
  killed nobody", and "no bot tank has taken a Plasma Blast".

## Side finding

Hodir `603_453`: two melee and a tank never moved or got a target and died to Biting Cold at 0:28-0:32. It looks like a fault in the test start, not in the tactics.

## Comparing on equal terms

For whoever extends the study with new footage.

- **Our bosses have 1.3 times the server's stock health** (`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_BOSS_HEALTH`, boss damage 1.0), direct summons included, adds
  summoned by something else not. Flame Leviathan is exempt. Read every unit off `mhp`, but buffs that come after the trace's first look at it (Freya's
  Elders, Mimiron's Emergency Mode) are missing there.
- **Classic's health is not 3.3.5's**, mostly higher, XT-002 lower since 2023-01-31. Read a video's health off its frames; never divide by a flat 1.3.
- **Classic clears Sated when a boss dies**, so its raids have Bloodlust on every boss. Our test pulls start each boss alone and have it too.
- **Gear:** `harmony-dk` and `egor-*` (3.3.5) are nearest to ours, then `hpal-wk1`, `suffer-*`, `konyg-*`, `fusion-*` (Classic, first month). `nota-hpal`,
  `fati-enh` and `starkadal` are speed records in later gear.
- **Traces:** map 603, `"diff":1`. The Assembly is filed as `stormcaller-brundir`, Freya as `elder-stonebark`. Run `tools/botobs/bosses/<boss>.py` and `batch.py`
  without `-I`.
- **Media:** `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides-uld/`: `video-raw/`, frames `img/video/<boss>/<id>-MMSS.jpg`, transcripts in
  `text/video/`.
- **Proof:** a frame for each video claim, `file:line` for each claim on our code, trace names for each figure; **Inference** and **Estimate** marked. Camera
  positions need `navprobe` before anyone builds on them.
