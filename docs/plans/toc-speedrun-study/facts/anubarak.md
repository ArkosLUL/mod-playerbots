# Anub'arak: what eight recorded 25H kills do differently

We kill him in 22 of 30 pulls, slowly. This is about speed and the eight wipes. Research only. Times like `14:38` are
time in the saved video file; "fight" times count from the pull. **Inference** marks what the footage or trace doesn't
show directly, **Estimate** a figure derived from others or read off the camera.

- **Frames:** `build-toc-wt/_guides/img/video/anubarak/<id>-MMSS*.jpg` in the server repo. **Voice:**
  `build-toc-wt/_guides/text/video/<id>.srt`, quoted only where a frame agrees.
- **Ours:** 30 pulls on the newest build with this boss (`bin` 1797763002, 2026-12-20, module `2b308c666`), traces
  `649_91` to `649_123` `_anub-arak_17977636xx-838`. His code has not changed since 2026-12-06 (`023f3fe9a`).
  **Hit counts:** the Chronicle combat logs of six of those kills (log ids `dc434155`, `47dedbb6`, `8622a9b4`,
  `3b71e167`, `d1a5b26a`, `11d70ca6`).
- **Code** is under `src/Ai/Raid/ToC/Anubarak/`; "boss doc" is `docs/raids/trial-of-the-crusader/anubarak.md`.

## Health, read off the traces

| | Ours | Videos | Why |
|---|---|---|---|
| Anub'arak | 35.35M | 27.19M | 1.3 setting |
| Burrower | 753,030, a wave of four 3.01M | 727,974 (nameplates) | **no 1.3**: 13,945 × 54 fits exactly, level 83 instead of 82. **Inference**: a burrow summons them, not he |
| Scarab | 212,104 | 147K (**Estimate**, from the template) | 1.3 and level 83. Costs no time: they die while he is under the ground |
| Frost Sphere | 12,949 | about 9K (**Estimate**) | 1.3 and level. One or two shots either way |

## TLDR

1. **Against raids geared like ours, 65-80% of the gap is his 1.3x health, because it forces a second submerge.** With
   `navion`'s damage (our composition, item level about 245) he would live about 7:10 on our server. Ours is **7:44**.
2. **Skipping every submerge is out of reach.** It needs 309k/s on him for 80 s; ours do 130k/s. None of the four raids
   that skip it would skip it on our health. One submerge instead of two is not realistic either: he is at 45% when it
   counts and must be at 30%.
3. **The one real tactical difference: their area damage hits all four burrowers and him, ours hits one pair and him.**
   During a wave their total damage rises 65-117%, ours 12%. Worth about **25-30 s** a kill (**Estimate**).
4. **They use Army of the Dead as a last-seconds tank.** At 5% all four burrowers hit ghouls (`joardee-rsham-1825-army`).
   Our bots may not cast it. Two of our eight wipes ended with him at 5.3% and 6.6%.
5. Bloodlust in phase 3, leaving the late wave to the side tanks, the kites and "heal only tanks and Penetrating Cold
   carriers" are the same as ours. The footage supports the calls already made.

## Where the time goes

Medians of our 30 pulls (phase 3 of the 22 kills), in seconds:

| Part | Ours | `navion` 4:54 | `ash-tank` 4:31 | `staedt` 2:20 |
|---|---|---|---|---|
| Phase 1, to the first submerge | 80 | 80 | 80 | 76, straight into phase 3 |
| First submerge | 66 | 66 | 65 | none |
| Phase 1 again | 75, to the second submerge | 52, into phase 3 | 51, into phase 3 | none |
| Second submerge | 66 | none | none | none |
| Phase 1 a third time | 53 | none | none | none |
| Phase 3 | 124 | 96 | 75 | 64 |
| **Kill** | **464** (429-493) | 294 | 271 | 140 |
| Damage on him, phase 1 | 130k/s | 144k/s | 150k/s | 267k/s |
| Net loss, phase 3 | 85k/s | 85k/s | 109k/s | 118-125k/s |
| **Their damage on our 35.35M** (**Estimate**) | - | **430, two submerges** | **400, two** | **247, one** |

So the 170 s to `navion` split into about 136 s health and submerge script, and 34 s damage, all of it in the third
phase 1 (53 s against about 20). Phase 3 is equal. Of the 193 s to `ash-tank`, about 129 are health and script, 64 damage.
Against `staedt` 217 of 324 s are raid damage: twice ours on him, from 7 or more death knights, Bloodlust at the pull and
14-20k/s a player. Player for player we are close to the raids geared like us: `joardee-rsham`'s ninth best does 11.0k/s at
fight 1:23 (`joardee-rsham-1526`), `navion`'s eighth 9.8k/s at 1:33 (`navion-1818`), our eighth and ninth 9.2-9.7k/s at 1:20.

**What each skipped submerge would take**

| Aim | Needed | Ours | Best of ours |
|---|---|---|---|
| No submerge | 30% at fight 1:20 = 24.75M, 309k/s on him | 70.5%, 130k/s | 66.6% |
| One submerge | about 54% at 1:20 (at our second phase's pace), 30% at 3:41 | 70.5%, then 45.3% | 41.6% |

The no-submerge raids do 241-288k/s on him. On our health they would stand at 34.8% (`yep-solo`) to 45.5% (`yep`) at 1:20.
For one submerge ours are short 15.3% = 5.4M. Proposal 1 gives about 1.8M of it by then, Bloodlust at the pull about
1.2M (**Estimate**), and that would take Bloodlust out of phase 3.

## What the raids do, phase by phase

**Phase 1, no-submerge kills** (`yep-solo`, `staedt`, `yep`, `numen-anub`, 4 of 4). Bloodlust at the pull, second potion
later, two tanks, 1-4 healers. All four burrowers are stacked on him over one patch and cleaved. The first wave is held by
Army of the Dead ("A.o.t.D. Ghoul" on the plates, `numen-anub-0030`; `yep` 16:07 "Use your armies"), the second by one
protection paladin (`numen-anub-0110`, `-0118`: 75/70/67/68%). The price: `numen-anub` ends with about 11 dead, `yep` 8.

**Phase 1, one-submerge kills** (`navion`, `ash-tank`, `joardee-rsham`, `sntt`, 4 of 4). Three tanks, 4-5 healers. He stands
exactly between two patches, a tank with a pair of burrowers on each, the burrowers at his flanks, about 8-11 yd from his
centre (**Estimate**, `joardee-rsham-1438`, `navion-1702-w1`).

- The wave falls evenly on both sides. `joardee-rsham` 14:26 to 14:41: all four from about 640K to 25K, at 14:38 114K and
  112K left on opposite sides (`joardee-rsham-1438`). `navion` 17:08 to 17:26: 662K to 124K. Voice 17:14: "Cleave guys, we
  are cleaving right now".
- He keeps losing health meanwhile: 174k/s in `joardee-rsham`, 153k/s in `navion`, 163k/s in `ash-tank`, as much as with no
  wave up. Raid total 338 and 273k/s against 155 and 165k/s without a wave.
- The late wave (45 s after the first) is left on the side tanks until he submerges. `ash-tank` 16:18: "keep pumping the
  boss, 20 seconds before it's submerged"; `navion` 17:41: "don't worry about ads, just pump". It dies 15-37 s into the
  submerge; at 2 s in the plates read 83/86/67/40% (`ash-tank-1644`), at 13 s 64/47/44% (`navion-1818`).

**Submerge** (timed in 3 of 4: `sntt`, `navion`, `ash-tank`). Three pursuits of 10-21 s. Each marked player runs to the back,
stops in front of a patch, gets Hand of Protection, and the spike dies on the ice. The last one brings him to the ice
where he is tanked. 2 patches, 3 in `ash-tank`. Example: Soolmate, `navion` 18:12-18:30 (`navion-1818`).

**Phase 3**

- **Bloodlust** 3 s (`navion-2000-p3raid`), 5 s (`ash-tank-1825-buffP3`), about 8 s (`sntt`, from the index) and 26 s
  (`joardee-rsham`) into phase 3: all four raids that submerge keep it for here.
- **Waves.** `ash-tank` and `navion` cleave the first one down (34 and 43 s), later ones are held and ignored: in `ash-tank`
  the 19:23 wave is still at 84-88% with him at 1.85% (`ash-tank-1947-army`). `joardee-rsham` sends its first one under
  at about 26% (17:42 "let those guys submerge"). `sntt` stops on him above 30% to kill the wave first.
- **Healing.** Raid marks 1-5 on the Penetrating Cold carriers, each healer owns numbers ("Anub PC Assignments", `navion-1818`).
  Everyone else stays at 2-5k health (`navion-2000-p3raid`, `numen-anub-0120-p3raid`, `sntt-1540-p3raid`, `joardee-rsham-1825-army`).
  `joardee-rsham`'s shaman has 2.8% mana left 11 s before the kill.
- **What goes wrong there is what goes wrong for us.** In `navion` the second phase 3 wave gets loose: healer Northguard, side
  tank Mezzes and a damage dealer die in 5 s, then the main tank, with him at 8.5% (`navion-2110-army`). About 14 are dead at the kill.
- **Army of the Dead** when the tanks run out: `joardee-rsham` 18:10, `navion` 21:02-21:07, `ash-tank` 19:38-19:45 (call only,
  no ghoul in the frame). `ash-tank` calls "I'm walling" at 19:31, the side tanks' long cooldowns 53 s into phase 3.

## Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Targets hit by an area spell on a wave | four burrowers and him, 2 of 2 raids whose plates show it | a pair and him: Volley 2.9, Blizzard 2.9, Seed 3.0, Hurricane 3.0, Mind Sear 2.1, Death and Decay 2.1 (six logs, fight 22-44 s) | the main one |
| Share of damage from area spells in a wave | unknown | 34%; total 192k/s against 171 with no wave; on him 155 → 97k/s | same |
| Distance between the two pairs | about 16-20 yd (**Estimate**) | 30, 27 and 28 yd at 20 s after waves 1, 3 and 5 land. All four fit a circle of 14-16 yd radius; an 8 yd spell reaches 11, a 10 yd one 13 | 8-12 yd |
| Why ours are apart | - | heroic's first two patches are 30 yd apart (`Jobs/AnubarakCommon.cpp:157`, `.h:197`); each side tank holds 7 yd inside its patch, at least 14 yd from the other (`Jobs/AnubarakSideTanks.cpp:329-376`, `:46`); the burrowers stop about 5 yd behind it, away from him | layout |
| Who hits a wave | everybody, him as target | each side's half on its own pair, one focus a side, him only with no focus (`Jobs/AnubarakTargets.cpp:307-416`) | follows from the layout |
| Melee area damage near burrowers | free | blocked from 60% of the tank's threat and while one settles (`Classes/AnubarakMultipliers.cpp:297-309`, `Jobs/AnubarakThreat.cpp:103`) | needed today |
| Late wave of a phase 1 | left to the side tanks | the same (`Jobs/AnubarakBurrowers.cpp:658`); dies 14-38 s into the submerge | none |
| Bloodlust | phase 3, +3 to +26 s | phase 3 only, after its first wave or 15 s (`Jobs/AnubarakPhases.cpp:130-138`, `:30`), median +15 s | none |
| Submerge kite | 3 pursuits, 2-3 patches, Hand of Protection | 2 spheres kept a submerge (`Jobs/AnubarakSpheres.cpp:37`), Hand reserved | none |
| Phase 3 healing | carriers and tanks only, by assignment | the same (`Jobs/AnubarakHealing.cpp:259-290`) | none |
| Phase 3 waves | first killed or sent, later ignored | killed above 22%, sent under below (`Jobs/AnubarakCommon.h:86`, `Jobs/AnubarakSends.cpp:564`); 49k/s of 182k/s goes to burrowers | small |
| Army of the Dead | emergency tank | blocked all fight (`AnubarakDefinition.cpp:273`) | see proposal 2 |

**Our eight wipes.** Main tank first in phase 3: `649_91` (he was at 23%), `649_99` (10.5%), `649_112` (22.6%), `649_123` (9.9%).
Side tank under burrowers before or at phase 3: `649_94`, `649_109`, `649_116`. Third submerge, then scarabs: `649_96`. 17 of
the 22 kills have no tank death in phase 3, the other five only from 4.4% down.

## Two more kills at our gear (`katsa-disc`, `anub-qos`)

Seen after the proposals were written. Distances are **Estimates** off the camera.

| | `katsa-disc` 4:32 | `anub-qos` 5:15 |
|---|---|---|
| Pair centres apart | 15-16 yd | 18-19 yd |
| Patches | two, touching, he stands on them | two, touching, he stands between |
| Side tank | between him and its pair, as ours (`katsa-disc-2047`) | beside its pair (`anub-qos-0043`) |
| All four fall together | 66/64 and 48/48% at 20:55; dead 21:08 and 21:17 | 45/45 and 59/56% at 0:43 |
| Damage on him, wave against none | 158 and 159k/s | 133 and 127k/s |
| Side tank deaths | none | none |

- **Confirms** the distance and what it buys: no loss on him during a wave, where ours fall from 155 to 97k/s.
- **Speaks against how proposal 1 gets there.** Neither turns the pair to his side of the tank; patches about 19 yd
  apart, centre to centre, do it. That hold is our own idea, no raid shows it.
- **Touching patches are no drop-in here** (boss doc): a refill 17.7 yd from the other patch had the sides' burrowers within
  12 yd in 99 of 200 samples and its side tank died twice, and a spike spends each patch it passes within 11.5 yd.
- **Spider Frenzy:** at two stacks (`anub-qos-0030-frenzy-sheet`, 0:33-0:45) the side tank went from 44.4K to 22.4K in 2 s and
  spent a long cooldown; at one stack, in the next two waves, he stayed at 66-100%.
- `warmane-tank` (ICC gear) piles all four on him over one patch: three stacks on a 59K tank. Not for us.
- One submerge, Bloodlust in phase 3 and the last wave left alive in all three, as in the other one-submerge kills. No Army
  of the Dead near the end in any.

## Proposals, ranked

### 1. Bring the two pairs within reach of one area spell

- **What the bots would do:** while he is up each side tank picks its pair up on the side of its patch next to him, then backs up
  to about the patch's middle. The pair follows and stops 5 yd short, on his side of the tank instead of behind it. With
  the patches 30 yd apart as now, the pairs then stand about 17 yd apart (**Estimate**), still over 12 (Spider Frenzy) and
  still on the ice (it reaches 9.4 yd). Ground spells go on the point that covers most of the four and him, and damage
  dealers drop the split by side while all four are in reach.
- **Evidence:** for the distance, 4 of 4 raids whose nameplates show both sides, plus the cleave calls in `navion` and
  `ash-tank`. For the pair on his side of the tank, none: two kills show it beside or behind the tank (above).
- **Gain (Estimate):** the area spells above do 48k/s in our waves. Scaled from the 2-3 targets they hit now to five that is
  about 88k/s, so +40k/s for about 22 s = 0.9M a wave. Waves 1, 3 and 5: 2.7M at 152k/s = 18 s off the third phase 1. The two
  waves killed in phase 3: 1.8M at 182k/s = 10 s. **About 28 s, 7:44 to 7:15.** Confidence low to medium: the hit counts
  are measured, the new layout is not. Better aim without moving anyone is not worth it: Seed on him instead of a
  burrower adds about 0.1M a wave.
- **Risk:** high for the side tanks, our second cause of wipes. Pairs under 12 yd apart swing 2-4 times as fast. More area damage
  pulls more burrowers off tanks. The boss doc records two failures of near neighbours: burrowers held at the patch
  centre sat on the far side and melee walked through the slow ("The hold is the patch's rim toward him"), and holds 8 yd
  apart killed a side tank ("Toctaz dead at 1:36"). A pair kept on his side of the tank is not in its tried list.
- **Code:** `GetAnubarakSideTankHold`, `SideHoldDirs`, `GetAnubarakDpsTarget`, the two guards above. `navprobe` every new hold.
- **Works if**, in one 25H window: targets a tick on Volley and Blizzard go over 4, he loses 2-3% more in the first phase 1
  (`--p1budget`), and pulls losing a side tank to a burrower before phase 3 stay at 4 in 30 or fewer. **Back out** if they rise, or if
  `--frenzy` shows opposite burrowers within 12 yd in over 2.5% of samples.

### 2. Army of the Dead as the last tank

- **What the bots would do:** in phase 3 with him at 10% or less and a tank dead, one damage dealing death knight casts it, the
  second when the first ghouls are gone. Two in each of our rosters. Blocked otherwise, as today.
- **Evidence:** `joardee-rsham-1825-army` shows all four plates on ghouls with him at 5.1%; called in 3 of 4 one-submerge kills
  (not heard in `sntt`). On our core the ghouls taunt everything but bosses within 15 yd each second (43263, `spell_dk.cpp:313`).
- **Gain (Estimate):** the swarm drains a ghoul in about 10-12 s, so two casts hold the burrowers about 20 s. At 85k/s that is 1.7M
  = 5% of him. That fits `649_99` (wiped at 6.6%) and `649_123` (5.3%), not the other six: **0 to 2 wipes in 30**. Confidence low.
- **Risk:** low if gated that tightly. The block exists because ghouls pulled burrowers off tanks and patches (boss doc,
  "`anubarak no ghouls`"); at 10% nobody kills them any more. Each ghoul drained heals him, together about 0.3%. The
  cast is a 4 s channel. Ghouls cannot take him, so a living side tank must.
- **Code:** the block at `AnubarakDefinition.cpp:273` becomes conditional, plus one trigger and a claim for the second cast.
- **Works if** pulls whose first tank death comes at 11% or less end in kills more often than now (5 kills, 2 wipes). **Back
  out** if it is ever cast above the limit.

### 3. Send phase 3 waves under earlier (small, uncertain)

- **What:** `ANUBARAK_SEND_FROM_PCT` from 22 to 26. The boss doc lists 30% as untried. The wave 42 s into phase 3 lands at a
  median 23.9%, above 22 in 19 of 28 pulls and above 26 in 10, so 9 pulls would send it instead of killing it.
- **Evidence:** only `joardee-rsham` does it (about 26%). `ash-tank` and `navion` kill their first one.
- **Gain (Estimate):** killing costs 3.0M, sending 0.6M: 2.4M at 182k/s = 13 s in those 9 pulls, about 4 s on average.
- **Risk:** the wave comes back full on top of the next one, and a side tank under three or more dies 5.6% a second (boss
  doc). Test alone, never together with proposal 1. Back out if side tank deaths in phase 3 rise.

## Not worth copying

- **Bloodlust and all cooldowns at the pull.** Only the raids that skip every submerge do it, and we can't.
- **One tank on all four burrowers, or killing them "passively".** It needs a kill in 2:45 and costs up to 11 deaths.
- **Holding him above 30% until the wave is dead** (`sntt`, ICC gear). Our third phase 1 has 24 s between its second wave and a
  third submerge, too short to kill it. A third submerge costs 66 s and has caused wipes.
- **Dropping the health buffs for phase 3** (`yep`, `navion`): already declined by the user.
- **A faster opener.** We do 101k/s in the first 11 s, `navion` about 109k/s. The 2-5 s hold (`src/Ai/Raid/RaidOpener.h:27-29`) is
  worth at most 2% of him.

## Questions for the user

1. **May we spend one 25H test window on the closer burrower layout (proposal 1)?** Today the two pairs stand about 28 yd apart, so
   a Blizzard hits one pair and him. Closer, it could hit all four. It could save about 28 s a kill, but side tanks may die more.
   **Recommendation: yes, alone in its window**, and undo it if more side tanks die.
2. **May death knights cast Army of the Dead when he is at 10% or less and a tank is down?** It is blocked all fight today because the
   ghouls pull burrowers away from the tanks. That close to the kill this is what we want. **Recommendation: yes**, but it saves
   at most two pulls in thirty, so only after question 1 is settled.

## Not established

- Distances in the videos (camera estimates), and how many targets their area spells hit (read off nameplates, no log).
- The videos' main tank cooldowns in phase 3, and how long Army ghouls live under Leeching Swarm on our core.
