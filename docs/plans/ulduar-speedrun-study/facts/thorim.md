# Thorim, hard mode: what nine recorded 25-man kills do differently

`2:42` is time in the saved video, `+168 s` counts from phase 2's start, gauntlet times from the sixth start-pack death. **Estimate** marks a derived figure.

- **Frames:** `build-toc-wt/_guides-uld/img/video/thorim/<id>-MMSS.jpg` in the server repo. `harmony-dk` is a private 3.3.5 server (stock mob health, first
  Ulduar night); the other eight are Classic.
- **Ours:** 63 pulls of head `9aed8c1b4` (`bin` 1797763002000 and 1797766558000, windows 197-198, 2026-12-20, 90-120 raids at once), traces `603_31` to
  `603_413` `_thorim_17977649xx-17977668xx`. "Dec 5": 166 pulls of six 2026-12-05 builds, used only to check that a figure repeats.
- **Rosters:** A tanks with paladin + death knight, B warrior + bear, C paladin + bear. **Code** is under `src/Ai/Raid/Uld/Thorim/Jobs/`; "boss doc" is
  `docs/raids/ulduar/thorim.md`.

## TLDR

1. **We lose the hard mode by seconds, and nobody uses Nitro Boosts.** 13 of 61 pulls reached him after Sif had left, 7 of them by 4 s or less. The run from the
   last giant to Thorim takes us 20.4 s and `harmony-dk` ~10 s: its squad fires the boot enchant together (seen in one raid). The bot that gets there first wore
   it in 61 of 61 pulls and never used it. Worth ~6 s, for one small change.
2. **We also lose ~13 s walking between the corridor's fights.** `harmony-dk` shows it can be saved without leaving a live mob behind.
3. **We wipe with him nearly dead.** Of 15 hard mode wipes, 4 ended at 1.8% or less and 8 at 6.2% or less. The first tank falls at +160-190 s, at 9 or more
   Lightning Charge stacks.
4. **Unbalancing Strike itself kills the tank in 9 of our 37 first tank deaths**, for 40-54k, after the holder's cooldowns have run out. Three of the nine raids
   plan a defensive per strike, two of them with Divine Guardian (raid takes 20% less for 6 s). Our paladins have it and spend it at random: 6 of 129 late
   strikes landed under it.
5. **Raid damage in phase 2 isn't the main gap.** Health-adjusted we match `harmony-dk` and `unlucky` and beat three more. Four late-phase raids are 34-53 s
   faster. His 1.3 times health adds ~45 s (+152 to +198 s), the stretch our tanks die in; only `bsm` and `notions` ever fight all the way through it.

## How our pulls end

| Roster | Pulls | Hard mode kept | Hard kills | Hard wipes | Killed without Sif | Never reached him |
|---|---|---|---|---|---|---|
| A | 22 | 21 | 18 | 3 | 1 | 0 |
| B | 20 | 16 | 8 | 8 | 3 | 1 |
| C | 21 | 11 | 7 | 4 | 9 | 1 |
| **all** | **63** | **48** | **33** | **15** | **13** | **2** (`603_397`, `603_401`) |

- **Missed hard modes**, Touch of Dominion to phase 2 (the cut is at ~150.5 s): 151.8, 152.2, 152.8, 153.2, 153.5, 153.9, 154.3, 156.6, 159.4, 160.6, 162.3,
  179.9, 271.5 s. Dec 5: 54 misses, 13 within 4 s, 27 within 8 s.
- **Hard wipes**, his health at the end: 0.14, 1.04, 1.26, 1.75, 5.3, 5.4, 5.8, 6.1, 7.5, 10.2, 10.9, 12.0, 15.6, 16.2, 23.7%. In 14 of 15 the first tank fell
  with him at 13% or more. Nearly all 19 damage dealers were alive at +120 s.
- **First tank to die** (37 pulls): bear 19, death knight 9, warrior 6, paladin 3. Five fell before +136 s, four of them bears.
- **Other deaths before that:** Chain Lightning 60, Frostbolt Volley 17, Lightning Charge 16, Blizzard 10, others 15. Phase 1 is safe: 7 deaths in 61 pulls.

## Where the time goes

| Kill | Pack dead (yell) to phase 2 | Left on the timer | Phase 2 | × 1.3 | Raid damage | Tanks on him |
|---|---|---|---|---|---|---|
| `nota-hpal` | 1:18 | ~96 s | 1:51 | 2:25 | 188k/s | warrior, bear |
| `starkadal` | 2:06 | 49 s | 1:51 | 2:25 | 188k/s | one, paladin |
| `fati-enh` | ~1:41 | ~73 s | ~2:06 | 2:44 | 166k/s | two paladins |
| `insanity` | 1:58 | 55 s | 2:03 | 2:40 | 170k/s | one, paladin |
| `unlucky` | 2:04 | 49 s | 2:33 | 3:19 | 137k/s | paladin, warrior |
| `celyss` | 1:40-1:56 | 58 s | 2:48 | 3:38 | 125k/s | one, paladin |
| `bsm` | 2:20 | 34 s | 3:12 | 4:10 | 109k/s | paladin, warrior |
| `harmony-dk` | 2:01 | 53 s | 2:32 | 3:18 | 138k/s | two paladins |
| `notions` | 2:43 | 10 s | 3:17 | 4:16 | 106k/s | death knight, paladin |
| **ours**, hard kills | **2:40** | **~10 s** | **3:18** (best 2:59) | - | **137k/s** | |

His health is 27.19M here, 20.92M in the videos (`thorim-insanity-0014`, `harmony-dk-3316`). Our corridor mobs have ~1.35 times stock. Phase 2 starts:
`nota-hpal-2059`, `starkadal-2506`, `harmony-dk-3121`; `fati-enh`'s is read off his landing (`-2644`), ±1 s.

**The gauntlet, step by step.** Two are recorded. Medians of 61 pulls for ours.

| Step | Ours | `harmony-dk` | `notions` | Gap in seconds, ours / `harmony-dk` / `notions` |
|---|---|---|---|---|
| gate open | 10.4 | ~11 | ~10 | same 10 s lever cast |
| first pack engaged | 23.6 | 19 | ~17 | **13.2 / 8 / 7** |
| first pack dead | 38.8 | 28.5 | ~37 | |
| second pack engaged | 45.4 | 31 | ~36 | **6.6 / 2.5 / none**, pulled before the first is dead |
| second pack dead | 60.5 | 41 | ~52 | |
| Runic Colossus engaged | 71.2 | 48 | ~53 | **10.7 / 7 / 1-2** |
| Runic Colossus dead | 91.7 | 59.5 | ~86 | |
| Ancient Rune Giant engaged | 115.8 | 94 | ~113 | 24 / 34 / 27, the ramp's guards included |
| Ancient Rune Giant dead | 142.9 | 111.5 | ~146 | |
| phase 2 | 163.0 | 121 | ~164 | **20.4 / 10 / 18** |

- `harmony-dk` ends 42 s ahead: ~23 s in the four bold gaps, the rest in fights, with 14 players against mobs with a quarter less health.
- **Why our walks are longer:** the leader moves 0.7 s after a pack's last death, but the packs die 12-14 yd before their own spots, since they come to us
  (**Inference**). He then walks 35 yd to the second pack and 61 yd to the Colossus.
- Missed pulls are slower at every step, most of all before the second pack (9.1 s against 5.4 s) and the Colossus (13.2 against 10.1).

## What the raids do

**Phase 1, the split.** Seven raids are readable, by note, range list or raid frames. In six the melee stay up and ranged go down (`fati-enh` adds one rogue):
`thorim-unlucky-0022`, `thorim-bsm-0138`, `thorim-notions-0106`, `nota-hpal-2024`, `starkadal-2420`, `fati-enh-2620`. `harmony-dk` mixes them.

- **Gauntlet:** 11 to 14 players with one tank. `harmony-dk` 14: tank, 2 healers, 6 ranged, 4 melee and a druid of unknown form (`-2942`).
- **Arena:** main tank, 7-9 melee, the other healers, all stacked on the centre rune in the tank's Consecration. Adds die to area damage there; no crowd control
  was seen in the frames read (`thorim-unlucky-0118`, `starkadal-2420`, `nota-hpal-2024`).
- **Packs, `harmony-dk`:** the squad waits in the gate's arch while it opens (`-2929`) and moves as one group. It never leaves a live mob and never has two
  packs up: a pack's last guard dies, the squad runs, and a ranged hit opens the next 2.5 s later (`-2948`, `-2951`, `-3000`, `-3008`).
- **Packs, `notions`:** the tank pulls the second while the first's last mob is dying (`thorim-notions-0043`), and runs on through the second's last seconds to
  the Colossus (`-0059`, `-0101`).
- **The last run, `harmony-dk`:** at 31:13, 2 s after the Giant's death, at least five players trail fire from their boots, and the recorder's own bar shows a 3
  minute cooldown just started (`-3111`, `-3116`). He is hit at 31:21 (`-3121`).

**Phase 2, positions.**

- `unlucky` writes them down: five groups of 2-3 ranged and healers, all on the arena floor ("Platform" is the floor beside his balcony), melee left, right and
  middle in threes, the same spots from +20 s to the kill (`thorim-unlucky-0428`, `-0242`, `-0254`, `-0352`).
- Six more stand one or two to a spot, 10+ yd apart, all round the floor (`thorim-bsm-0519`, `thorim-celyss-0105`, `thorim-insanity-0152`, `starkadal-2642`,
  `nota-hpal-2202`, `fati-enh-2800`). Warlocks stand on their Demonic Circle.

**Phase 2, tanks.**

- **Two tanks** swap on every strike: `unlucky`, `bsm` (swap timer on screen, `thorim-bsm-0441`), `harmony-dk`, `nota-hpal`, `fati-enh` (`fati-enh-2800`).
- **One tank** (`celyss`, `insanity`, `starkadal`): a paladin takes every strike. `celyss` has an "Unbalancing Strike - defensive" call before each one and
  stands at 60% health at 8 stacks (`thorim-celyss-0225`).
- **`starkadal` covers each late strike**, announced on screen: +71 s Divine Protection (its Divine Guardian ended 1.5 s too early), +88 s Hand of Sacrifice,
  Divine Guardian and Pain Suppression, +103 s the tank's own Divine Guardian (`starkadal-2611`, `-2635`, `-2651`).
- **Cooldowns by plan.** `unlucky`: one per stack from the fifth: Last Stand, two "Bubble Sac" (Divine Shield with a sacrifice), two Shield Walls. `notions`: a
  list headed "Unbalancing CDs", one per strike from +22 s, six of nine entries Divine Guardian, by four paladins (`thorim-notions-0106`, `-0242`). `bsm`:
  Divine Protection at +82 s, Divine Sacrifice at +90 s, around the fifth charge (`thorim-bsm-0441`).
- **No plan seen** in `nota-hpal` (one Pain Suppression, one early Divine Sacrifice), `harmony-dk` and `fati-enh`. All end by +152 s with their tanks alive.
- **They die late too:** `bsm`'s warrior at +146 s and again by +182 s, the paladin ending alone at 10 stacks (`thorim-bsm-0556`); `notions` loses tanks too.
- **Bloodlust** goes out 1-7 s after he lands (`unlucky` 2:35, `bsm` 3:16-3:20, `harmony-dk` ~31:32).

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| **Run to Thorim** | Nitro Boosts, ~10 s (`harmony-dk`) | 8 yd/s, a rogue's Sprint only halfway, 20.4 s; no Nitro Boosts call in `Thorim/` | **~6 s** |
| Next pack | opened at range, 2.5 s after the last death | leader walks 35 yd to it (`ThorimGauntlet.cpp:430`) | ~4 s |
| Colossus pull | on arrival | waits for no trash within 50 yd and all damage dealers within 20 yd (`ThorimGauntlet.cpp:453-455`) | ~4 s |
| Leaving the gate | together, from the arch | followers start once he is 25 yd ahead (`ThorimGauntlet.cpp:274`, `:611`); all stood +13 to +16.5 s in `603_329` | ~3 s |
| Who goes down | ranged in 6 of 7 | roster order, ~5 melee and ~4 ranged (`ThorimSquads.cpp:112-124`) | 2-4 s (**Estimate**) |
| **Defensive on the strike** | planned in 3 of 9 raids | opened at the hold's start, gone when the strike lands 20 s later | **9 first tank deaths** |
| **Divine Guardian** | saved for strikes (`notions`, `starkadal`) | class trigger on raid health (`HealPaladinStrategy.cpp:49`, `TankPaladinStrategy.cpp:167`) | **see 3** |
| Bloodlust | landing +1-7 s | waits for the corridor's ranged, +18 s (`ThorimOpening.cpp:229`) | ~0.8% of him |

Already alike: arena stack, ranged spots, melee slots, tank swap, late cooldowns (`ThorimLateHolds.cpp:44-73`).

## Proposals

### 1. Nitro Boosts for the run to Thorim (new)

- **What the bots would do:** when the Ancient Rune Giant dies, every corridor bot wearing Nitro Boosts fires them as its run starts; a rogue adds Sprint, a
  feral druid Dash, when they end. One bot's hit is enough to start phase 2.
- **Evidence:** `harmony-dk`. In our 61 pulls 10 of 12 squad members wore them and no trace has a use. First to the balcony: rogue 39, feral druid 17, paladin
  5, all wearing them, 17.3 s after the Giant's death. The core lets any player above the arena start it (`boss_thorim.cpp:517`).
- **Gain (Estimate):** 5 s at 17.5 yd/s instead of 8 saves ~6 s. That keeps the hard mode in 7 of 13 missed pulls (21 of 54 on Dec 5): **~4 more hard kills in
  63**.
- **Risk:** at 17.5 yd/s a bot may cut a corner into a Paralytic Field. The boots need 3 minutes, and nothing else in this fight uses them. **Code:**
  `ThorimBalconyAdvanceAction` (`ThorimActions.cpp:392`), `EncounterHelpers::UseNitroBoosts` (refuses mid-cast).
- **The user's condition (2026-12-23, see the PLAN):** whoever arrives first waits at the trigger for the gauntlet tank. Today the first bot on the balcony
  starts phase 2 at once (`ThorimBalconyHitAllowed`), with the tank typically still halfway up the upper hallway (y ≈ −340): in 61 pulls he landed
  in the arena 8.7 s later (median; p90 9.9, longest 14.3), and until then the arena tank has Thorim and the adds alone.
- **Paralytic Field:** two of them on the upper hallway's centreline, 15 s stun, 12 yd (hits seen out to 13.6). The bots' waypoint chain passes at
  15.8 yd, so on boots they must keep to it.
- **Window must show:** the tank in the arena within ~2 s of phase 2's start wherever the timer allows it, hard mode kept in no fewer pulls than now
  (76%), Giant dead to the tank at the jump shorter than today. **Back out** if squad members get caught in a Paralytic Field on the run.

### 2. Shorten the corridor's three walks (was 1)

- **What the bots would do:** (a) the squad stands at the gate and runs with the leader when it opens; (b) the tank fights a pack at its own spot instead of
  letting it come to him, and ranged open the next one from range once the last mob is dead; (c) he pulls the Colossus on arrival, without waiting for all
  damage dealers within 20 yd.
- **Evidence:** both recorded gauntlets. `harmony-dk` spends 17.5 s in these gaps against our 30.5 and never leaves a live mob, so the earlier idea of walking
  on while one is dying is dropped. Our fastest tenth already do each walk in 10.0, 3.0 and 9.0 s.
- **Gain (Estimate):** 3 + 2 + 3 = 8 of those 13 s. With 1, 11 of 13 missed pulls (36 of 54 on Dec 5) keep the hard mode: **~7 more hard kills in 63 for both**.
- **Risk:** low for (a). In (b) and (c) a ranged pull can reach the tank late. The boss doc's "one pack at a time" stays. **Code:** `ThorimGauntletLeadStep`,
  `ThorimGauntletLeadColossus`, `IsThorimGauntletFollowDue`.
- **Window must show:** gate to first pack ≤ 10.5 s, first pack dead to second engaged ≤ 4.5 s, second dead to Colossus ≤ 7.5 s; with 1, hard mode kept in 90%
  of pulls (76% now). **Back out** (b) and (c) if phase 1 deaths pass 0.3 a pull (0.11 now).

### 3. Save Divine Guardian for the late strikes (was 2)

- **What the bots would do:** paladins with Divine Guardian may use Divine Sacrifice as today up to +45 s, then keep it. From the ~+146 s strike, one of them
  casts it 3-4 s before a strike: a healer whoever holds, the paladin tank only while the other tank holds. It lasts 6 s, so it covers the hold's bare tail and
  the strike. At a 2 minute cooldown the +167 s strike comes first, then +187 s.
- **Evidence:** `notions`' plan and now `starkadal`, whose cast ~8 s ahead ran out before its strike and whose two casts 0.5-1.5 s ahead covered theirs. In our
  48 hard pulls the strike killed a tank 16 times, 9 of them the first tank. With 20% less, 8 of the 16 survive on the trace's own health and absorbs, 5 of them
  first tanks (one, `603_332` at +47 s, too early for this rule). Another 11 first tanks died 13-17 s into a late hold, just before the strike; the cast covers
  part of that.
- **It works here:** Divine Guardian (70940) reached the holder in 56 of 58 casts, 22 players at the median. The strike's time is already predicted
  (`ThorimHealing.cpp:34`), and the shared raid cover code already drops Divine Sacrifice's own damage transfer (`RaidDefensive.cpp:518`).
- **Gain (Estimate):** wipes `603_319`, `603_408` and `603_406` (1.26-5.3% left) turn: **2-3 more hard kills in 63**. Casters: A two, B the healer, C its tank.
- **Risk:** nobody has it for raid damage from +45 to +146 s; our casts there were 26 of 120. A healer below 50% health can't cast it safely. The tank paladin
  must not cast it while he holds. **Code:** a hold row in `ThorimDefinition.cpp` like the late hold externals (`:265`), an election next to `ThorimHands.cpp`.
- **Window must show:** 40% of tank strikes from +146 s under Divine Guardian (5% now; one or two casters a raid allow no more), first tank deaths to the strike
  down from 9 in 48 to 4 or fewer. **Back out** if non-tank deaths between +45 and +146 s rise by more than 0.3 a pull.

### 4. Send ranged down first, keep melee up (was 3)

- Six of seven readable raids do it, but `harmony-dk`'s mixed squad is 42 s faster than ours, so it isn't what we lack.
- **Gain (Estimate):** 2-4 s, plus fewer sideways dodges. **Risk:** the arena loses its ranged for Evokers and gets five more melee near Champions' Whirlwind.
  Try only if 1 and 2 fall short.

## Not worth copying

- **Leaving a dying pack** (`notions`): one raid of two, up to ~9 s more, and it risks the double pull that killed our ranged before.
- **One tank for phase 2.** From 6 stacks our paladin takes 6.4k/s of his melee without the strike's debuff and 9.8k/s with it. Alone he would average ~9k/s
  against ~7.8k/s when sharing with a bear. The three raids that do it are done at 1:51, 2:03 and 2:48.
- **Roster.** Eight of nine raids tank with a paladin (`nota-hpal`: warrior and bear, but only to 5 stacks); from 9 stacks ours dies 1.7 times per 100 s held,
  death knight 3.0, bear 4.7, warrior 5.3. Rosters are the test's fixed designs.
- **A fifth healer** (`notions`): the user refused it twice, and the footage adds nothing.

## Questions for the user

1. **May paladins stop using Divine Sacrifice between second 45 and second 146 of phase 2?** They would save it for the hits that kill our tanks later (every 20
   s, 40-54k). The raid loses a 20% damage cut it now gets at random in that stretch. Recommendation: yes.

## Not established

- How `nota-hpal` finishes the gauntlet in 1:18; its video stays in the arena.
- Exact spots in yards. The camera gives groups and sides only; check any coordinate with `navprobe`.
- Whether 120 raids at once slowed our corridor. Dec 5 shows the same walks (12.9, 7.0 and 10.2 s in kept pulls) on other builds.
- Proposal 3's survivors were checked against the single hit, not against his next swing.
