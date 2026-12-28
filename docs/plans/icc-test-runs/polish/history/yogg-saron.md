# Polish history: Yogg-Saron

Older rounds of [the polish log](../yogg-saron.md), oldest first. The 70 rounds of the loop before it:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/yogg-saron.md`.

## Round 1 (HEAD `9b29c1e7d`, judged on the 60 pulls above, changed)

**Task.** `g-predict.PLAN.md` part 2: the shared predictive tank healing at Yogg-Saron, phase 3.

**Read.** The 60 newest traces (`--ahead --window <traces>`) and a replay of heals ahead and instants on them.

**The failure.** 38 times a tank went from 60% or more to dead within 4 s with 70% of the raid up: a median 5 hits in 2.8
s for 83k, 36 times off two Guardians or more. Tanks have 48-61k, a full Guardian hits for up to 29k every ~2.45 s. A
cast heal was under way at 37% of the Guardians' hits, and at the first hit of 13 of the 38 deaths. Healers had 53% mana
two minutes in.

**The fix.** `Jobs/YoggSaronPredict.cpp`, rows at `ACTION_CRITICAL_HEAL + 14` (spike) and `+ 13` (ahead).

- Guardians at 50% health or more count, on every tank on the platform.
- Two healers ahead (paladin, shaman, druid, priest), one with two or three healers; the rest answer spikes.
- An Insane raider takes no place and gets no heal (review).
- Floor 40%, only each Guardian's next swing: a second never comes within a heal's cast.
- Replay: 35 of 38 deaths outlived (18 on spikes alone), 29 casts a minute, 16 of them off the raid; hits with a cast
  heal under way 54%.

**Next window should show** (30 pulls, `yogg_saron.py --ahead --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Pulls with a tank dead in 4 s in phase 3 | 28 (13 of 30, then 15) | 8 of 30 at most | 14 or more |
| Kills | 46 (23, 23) | 25 of 30 at least | under 20 |
| Guardian hits of 8k or more with a cast heal under way | 37% | 50% at least | - |
| Healer mana at +60 / +120 s of phase 3 | 63 / 53% | the same | under 50 / 38% |
| Raid deaths a minute to the first tank death | 0.44 | the same | over 0.60 |

If mana or raid deaths meet their line, the second healer goes back to the raid first; the spikes stay either way.

## Round 2 (HEAD `7e04dab67`, judged on the 60 pulls above, changed)

**Task.** Proposals 1 to 4 of `docs/plans/yogg-zero-light/yogg-zero-light.PLAN.md`, for any number of Keepers.

**Read.** Its four facts sheets, the core's spline, taunt and immunity code, the 60 newest traces (`--survival --window`),
and replays of each proposal on 50 of them (the 30 of `9aed8c1b4`, 20 of the older ones).

**Verdict on round 1.** None: no pull has played it.

**The failures.** 142 of 183 skull hits a pull landed on a walking bot, since a walk faces its path. Lunatic Gaze hits a
ranged raider 1.18 times a gaze: from the ranged spot no Guardian is ever 65° off Yogg, so they turned away and stopped
(`away`), and that claimed the tick above the rule that would have given them another target. The first tank died at a
median +181 s in 33 pulls, under a pile no button covers.

**The fix**

1. `YoggSaronGazeTurn.h`: dealers under 17 Sanity, no well up, turn from 13 s after the last gaze began. Dealers take a
   Guardian 65° off for a gaze, and keep the angled heading between gazes when they have one.
2. `YoggSaronSkullWalk.h`: a walk in the brain room is relaunched facing the way with the fewest skulls in front, at full
   speed, ending on the target.
3. `YoggSaronAreaTaunt.cpp`, `YoggSaronShoutTurn.h`: Hand of Protection on a warrior or druid, then his shout, on a tank
   under 25% with 500 pile weight or, under 13% of Yogg, 600 with 4 s of cover or less left. No tank button, save or heal
   ahead goes to a tank meanwhile. Both casts wait while a beacon's mark is up or dragged; in replay that loses no shout.
4. Ranged except hunters stand 15.5 yd from Yogg at 0, 15 and 30° north of east. In replay the place costs no damage:
   Guardians in reach 99% (97% before), Yogg always. A loose Guardian goes for one of them 5.5 times a pull, a median 0.3 s.

New coordinates, z 324.889: (1995.78, -25.587), (1995.252, -21.575) and (1993.703, -17.837) are on the ring navprobe
cleared, and so is the taunter's (1996.3, -23.6) between them.

**Next window should show** (30 pulls with Freya, `yogg_saron.py --survival --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Kills | 46 (23, 23) | 25 of 30 at least | under 20 |
| Skull hits walking / standing, a pull | 142 / 41 | 45 / 45 at most | the walks: over 100, or phase 3 opening after +450 s (418) |
| Gaze hits a raider and gaze, ranged but hunters | 1.18 | 0.4 at most | the places: over 0.9 |
| Those ranged dead before the first tank, a pull | 0.50 | 0.5 | the places: over 1.0 |
| Yogg at 12% | +148 s | +148 s or sooner | the places: after +165 s |
| Area taunts a pull, hits each kept off | 0 | 1.5, 15 at least | - |
| Guardians back on a tank 2 s after one | - | 80% at least | the taunts: under 50%, or a raider dead to one in 1 of 4 |
| First tank death | +181 s, in 33 | later, in 12 of 30 at most | - |
| Insane, drained | 0.03 | 0 | - |

With no Keeper (the window after), beside those: 0.5 insane a pull at most and early turns under 6% of the dealers' time.
Over 1.5 insane, raise `SHORT_SANITY` (17) to 21 first. Judge the tanks with round 1's table too:
both rounds act on them, and a kill count alone can't say which helped.

## Round 3 (HEAD `3d49bc45e`, judged on 30 pulls with no Keeper and 30 with Freya, changed)

**Read.** Both window reports, the analyst's tables, all 60 traces (phases 2 and 3), 50 older Freya pulls for the
same counts, the core's taunt, threat and immunity code, r68's log.

**Deaths** (no Keeper | Freya): Guardian melee 619 | 279, nearly all after the first tank's; Shadow Nova 17 | 15; Drain Life
9 | 4; Death Ray 9 | 4; Lunatic Gaze 8 | 5; Crush 6 | 3; Deafening Roar 6 | 0.

**Verdict on round 2**, no Keeper | Freya (was)

- Skull hits walking 67 | 63 (142), standing 39 | 40 (41): works. Phase 3 at 493 s crosses the walks' line of 450 only by
  the fourth trips (422 s with three).
- Gaze hits on the ranged 0.43 | 0.59 (1.18): works. Early turns 3.7% of the dealers' time, insane 0.30 a pull | none.
- Ranged dead before the first tank 2.03 | 1.70 (0.50): **past the places' back-out line of 1.0**. Kept all the same: the
  root is below, the places only add to it, and with no wells they carry the Sanity.
- Area taunts 0 of 2.27 asked | 0 of 1.93. First tank +201 s in 22 | +193 s in 10 (+181 in 33 of 60).

**Root causes**

1. **The shout never went out.** The pair is picked, the protection lands, then `CanCastSpell(shout, self)` refuses each
   time: a player is immune to taunts and the shout is aimed at its caster.
2. **A taunt leaves the tank next to no threat, and nobody builds it.** Guardians turn off a tank onto the ranged 7.0 |
   7.3 times a pull (3.6 before round 2), and 1.23 | 1.10 die within 4 s (0.26). 416 of 430 such Guardians were under 20 s
   old, held a median 3.0 s, a taunt's length. The tank had hit it with nothing direct in 263 of 404: his target rule
   leaves the current Guardian only past a 1.5 lead. The gate asks 0.8 of the tank's threat, so nearly zero passes
   everyone, and one ranged landing (90% under 14-17k) is over 110%. The new places are inside melee reach, which lowers
   the line from 130% and takes the walk away.
3. **Tank life.** Seconds the wipes were short of, at their own pace: no Keeper 4, 9, 13, 18, 22, 27, 33, 34, 40, 45, 45,
   46, 56, 61, 78, 102, 106; Freya 17, 25, 32, 34, 122, 208. Two area taunts give ~12 s, 2 or 3 of 17. **So not enough:
   proposal 5 is built**; two armies add 3-6 s each.
4. The fourth trip: question 1.

**The fix**

1. `YoggSaronAreaTaunt.cpp`: the shout skips that check; the warrior too has his rage before the protection; a cast the core
   turns down notes `yogg.arearefused`.
2. `YoggSaronActions.cpp`, `YoggSaronThreatGate.h`: a tank attacks the Guardian on him nearest to a takeover until its
   margin is 20k. Nobody else starts on one while a 15k hit would take it.
   **r68 was that margin alone** (20k): such kills 23 → 4, but Guardians fuller and kills 45 → 41 → 36 with r67 beside it,
   both backed out. Different now: the tank builds first, a smaller margin, and the deaths are four times what they were.
3. `YoggSaronArmy.cpp`, `YoggSaronArmyTurn.h`: Army of the Dead under 10% of Yogg on a pile deadly by the area taunts' rule,
   one knight at a time. Held all fight otherwise, its Empower Rune Weapon through phase 3; tanks leave Guardians on ghouls.
   Its old use in the first brain trip bought no damage.
4. Probes `yogg.flip` (threat at each turn), `army`, `armyturn`; the reader's `--survival` reads them, with both baselines.

No new coordinates on map 603. Shared code: none (one paragraph in `docs/engine/pitfalls.md`). The same refused shout is in
`FreyaTanks.cpp`, `AlgalonActions.cpp`, `AnubarakActions.cpp`, `HalionAdds.cpp` and `RSMiniboss.cpp`: theirs to fix.

**Next window should show** (30 pulls each, `--survival --window <report>`)

| No Keeper / Freya | Was | Aim | Back out |
|---|---|---|---|
| Kills | 13 / 24 | 24 each, 8 a design | fix 2 first: under 13 / 20 |
| Area taunts a pull | 0 of 2.27 / 0 of 1.93 | 1.5, no run lost to `arearefused` | - |
| Guardians back on a tank 2 s after one | - | 80% | the taunts: under 50%, or a raider dead to one in 1 of 4 |
| Turns onto the ranged, dead in 4 s | 7.0, 1.23 / 7.3, 1.10 | 3.6, 0.3 | - |
| Ranged dead before the first tank | 2.03 / 1.70 | 0.5 | the places, for good: over 1.0 |
| Guardians at 90%+ before the first tank death | 20 / 19% | the same | the margin: 24% |
| Yogg at 12% | +158 / +143 s | the same | the margin: after +165 / +150 s |
| First tank death | +201 / +193 s | +210 s | - |
| Armies; Guardian-seconds on each one's ghouls | 0 | 1 where Yogg got under 10% on a deadly pile; 20 | the Army: under 10 |
| Brain lost in the first trip | 25 / 26% | the same | the Army's hold there: under 23 / 24% |

**The next build's summons have 3-10% less health** (their own level again). The lines on the Guardians' health, Yogg at 12%
and the Brain's trip are 2 points, 5 s and 1 point tighter for it, and some of a rise in kills is the build's. Turns, deaths
to them, area taunts and armies hang on threat and time, not health: untouched.

## Round 4 (HEAD `5f85eeacb`, judged on 57 pulls with no Keeper and 30 with Freya of `476b865af`, changed)

**Read.** Both window reports, the survival reader over all 87 traces, the analyst's tables, replays of the area taunt's
rule over the 57 pulls (calibrated: 99 shouts against 97 real ones).

**Verdict on round 3**

| | Aim, out | No Keeper: A / B / C | Freya | |
|---|---|---|---|---|
| Kills that count | 8 | 7 / 4 / 10 | 10 / 9 / 10 | A, B short |
| Area taunts | 1.5 | 1.9 / 1.6 / 1.6 | 0.97 | works |
| Back on a tank 2 s after | 80%, 50% | 81 / 82 / 88 | 91 | works |
| Turns onto the ranged, dead in 4 s | 3.6, 0.3 | 2.3, .17 / 2.6, .26 / 1.7, .10 | 1.9, .07 | works |
| Ranged dead before the first tank | 0.5, 1.0 | .83 / .58 / .55 | .28 | the places stay |
| Yogg at 12% | +165 / +150 s out | 146 / 169 / 143 | 130 | B past it |
| Guardians at 90%+ | 24% out | 23 / 22 / 25 | 25 | says nothing |
| Pulls losing a tank | - | 6 of 18, 13 of 19, 5 of 20 (22 of 30) | none (10) | works |

- **The margin stays**, though B crosses 12% late: over all 57 pulls it is +147 s (was +158), and B's warrior build-up is
  the same code as C's bear.
- **The 90% line is dropped.** Freya stands past it at 25% with 29 of 30 kills, and kills and wipes with no Keeper read 22
  and 28%, so it follows a lost pull and does not warn of one.
- "Raiders killed in the 6 s after a taunt" (94: A 33, B 59, C 2) is no fault of the taunt: with both tanks alive, 72
  shouts were followed by 6 deaths. In A 31 of 33 came with a tank dead by then.

**Picked, and why**

1. **B loses by its fourth trips and by its warrior.** With three trips it kills 8 of 9, with four 3 of 10. Decision 436
   is the fix. The Brain was over 53% as the third portals opened in **25 of 57 pulls (A 8, B 10, C 7)**, 20 of which
   needed a fourth, against 5 of the other 32; with Freya 1 of 29. A shaman of the brain team had the Brain as his target
   in all 25, 23-42 s after the portals, with 8-10 raiders on it. The class's own Heroism is zeroed there
   (`ulduar burst window`), so it is a row of its own.
2. **A tank under Last Stand counted as covered.** 24 first tank deaths: at 4 of them, all B's and all under 13%, a button
   that only adds health was running (Last Stand 3, Survival Instincts 1), and the area taunt waits until 4 s before a
   button ends. Under 13% with 600 pile weight, dead within 8 s: Last Stand 3 of 6 moments, druid buttons 1 of 6, nothing
   11 of 93, Guardian Spirit or Sacrifice 2 of 22, real cuts 0 of 26.
3. **Melee walk back and forth in phase 1.** `set behind` sends them past the pile's leash and the leash fetches them: 234
   walks back a pull (Freya 214), 23,163 reversals within 2 s over the 57. Phase 1 waits for spawns, so little kill time;
   they stand and swing now.

Not picked: the five warrior deaths before 13% (66-168 s into phase 3). He drops from 80-100% in 1-2 s, Shield Wall was
unused in 2 and Last Stand in 3, but keeping them until 13% is the user's rule, and the opposite was tried.

**The fix**

1. `YoggSaronPortals.cpp`, `YoggSaronPhase3.cpp`, `YoggSaronBrainPace.h`: `brainLust` is judged as each wave opens (trip 3,
   no Keeper, over 53%). The new trigger `yogg-saron brain lust` casts once the shaman stands in the brain room with the
   Brain as his target and 15 s are left before he has to walk out; else Heroism stays for 12%.
   Trips are counted per pull (`pullWaves`): `waveOrdinal` runs on after a wipe in the same instance, which no test pull
   shows, as each has its own.
2. `YoggSaronTankSaves.cpp`: the area taunt (and the Army, which reads the same line) counts only what cuts damage or saves
   from death. The chain of saves itself is as it was; open question 1.
3. `YoggSaronMultipliers.cpp`: no `set behind` for a melee dealer in phase 1 if the nearer of the two spots, the
   one it takes, is past the pile's leash. Judging both would also stop 601 of the 1,539 walks that end inside it (15
   pulls).
4. Reader `--survival`: Heroism in the third trip, walks back in phase 1; its baselines are now this window's.

No new places on map 603. Shared code: none.

**Next window should show** (30 pulls each, `--survival --window <report>`)

| No Keeper / Freya | Was | Aim | Back out |
|---|---|---|---|
| Kills | A 7, B 4, C 10 / 29 | 8 a design / 27+ | 2 and 3: Freya under 27 |
| Heroism in trip 3, of the pulls over 53% | 0 of 25 / 0 of 1 | 9 of 10 / none | a bug if less |
| The Brain's loss in that trip with it | 23% | 27% | 436 back to the user: under 25% |
| Those that need a fourth trip | 20 of 25 | half | - |
| Yogg from 12% to the kill in those pulls | 46 s all pulls | 55 s | 436 back to the user: over 65 s |
| Area taunts | 1.70 / 0.97 | 1.9 / 1.1 | - |
| First tank deaths under 13% with Last Stand or a druid button up | 4 of 24 | 1 | 2: pulls losing a tank over 45% (42% now) |
| Walks back to Sara in phase 1 | 234 / 214 | under 100 | - |
| Phase 1's length; Shadow Nova deaths | 145 s; 0.6 | the same | 3: over 155 s, or over 0.9 |

## Round 5 (HEAD `360f5758b`, judged on 30 pulls with no Keeper and 30 with Freya of `b41aa01fd`, changed)

**Read.** The analyst's report and tables, `--survival` over the 60 pulls that count (the report also names 30 a server
freeze voided), a timeline of each of the 46 raiders a Guardian killed before the first tank death.

**Verdict on round 4**

| | Aim, out | No Keeper: A / B / C | Freya | |
|---|---|---|---|---|
| Kills | 8 | 9 / 8 / 5 | 10 / 9 / 10 | C short |
| Heroism in trip 3, pulls over 53% | 9 in 10 | 6 of 7, 2 of 5, 5 of 6 | 0 of 1 | 2 of 5 misses a bug (below) |
| The Brain's loss with it | 27%, 25% | 25 / 24 / 25% | - | the user keeps it (440 b) |
| A fourth trip, with it / without | half | 7 of 13 / 5 of 5 | - | works |
| Yogg from 12%, all kills | 55 s, 65 | 52 / 53 / 57 | 41 | works |
| Area taunts | 1.9 | 2.1 / 2.3 / 2.3 | 1.20 | works |
| Pulls losing a tank | 45% out | 2, 6, 6: 47% | 1 | past it by one pull |
| Walks back in phase 1; its length | 100; 155 s out | 7; 142 s | 4 | works |

**The area taunt's new line stays though its back-out was met** (14 pulls of 30, 13 would not have): it was 24 of 57
before, the first tank now dies at +204 s and not +177, and decision 440 a is the same rule for the raid's saves.

**Picked, and why**

1. **Righteous Defense goes out too early.** It is sent through the victim, so it works at any range: the paladin tank
   took fresh Guardians 45-75 yd off, 3.0 a pull. A taunt lasts 3 s and a Guardian runs ~12 yd/s, so it ends ~25 yd short,
   and the raider with the most threat gets it. Next onto a raider within 4 s: **41 of 90 from over 45 yd, 49 of 217
   nearer**; with Freya 20 of 64 and 10 of 119. Of fresh ones taken from over 45 yd 11 of 88 killed a raider within 9 s, 2%
   from nearer. The other tank spends his taunt chaining it, and it is on cooldown as the Guardian arrives. B has no
   paladin tank and 4 of the 28 deaths to fresh Guardians, A 15, C 9. It explains C against B, not C against A.
2. **Decision 440 a.** 0.3 of 2.5 saves a pull went on beside a health button.
3. **The enhancement shaman out of mana** (337, 340: Heroism failed on the Brain). Call of the Elements is free and the
   core skips each totem that can't be paid. He got the two cheap ones, still missed two, and pressed it again every 1.2 s,
   108 and 103 times: under 5% mana for 43 and 38% of the pull. With Freya it was in 2 pulls too. The calls keep him dry
   but don't get him there: in 340 he fell from 88% to 4% by 4:50 on normal casts, Tremor swaps and three calls.
4. **The back line steps off its phase 1 spot and back.** `reach spell` starts on the spot (median 0 yd off it) for a
   Guardian 46 yd away that walks to Sara anyway; the station fetches the bot 0.3 s later: 129 and 227 walks a pull.

**The fix**

1. `YoggSaronDefenseInTime` (`YoggSaronTanks.cpp`): only on a Guardian within 35 yd of the paladin, or within 15 of its
   victim. Until then he does not count as ready either, not even with Hand of Reckoning (30 yd) up, so the other tank
   may take it.
2. `YoggSaronSaveTurn.h`, `YoggSaronTankSaves.cpp`: under 13% only cuts count as cover for the three saves, and they go at
   once: his own next button waits for the health button to end. That order of his own buttons is unchanged.
3. `YoggSaronTotemBarManaMultiplier`: Call of the Elements needs the mana for the whole totem bar. Else the single totem
   nodes set them one by one. Window 230's build still has it in the shared `ShamanTriggers.cpp`; moved here since, as
   what one boss needs stays out of the class code.
4. `YoggSaronMultipliers.cpp`: no `reach spell` for ranged and healers in phase 1. The reason to walk stays with the
   station, the cloud and nova dodges.
5. Reader `--survival`: Righteous Defense by distance, raiders killed before the first tank, saves beside a health button,
   the back line's walks, repeated totem calls; baselines are this window's.

No new places on map 603.

**Next window should show** (30 pulls each, `--survival --window <report>`)

| No Keeper / Freya | Was | Aim | Back out |
|---|---|---|---|
| Kills | A 9, B 8, C 5 / 29 | 8 a design / 27+ | 1 first: Freya under 27 |
| Guardians taken by Righteous Defense over 45 yd off | 3.0 / 2.1 | under 0.5 | a bug if over 1 |
| Raiders killed by a Guardian before the first tank | 1.73 / 0.63 | 1.3 / 0.5 | 1: over 2.2 / 1.0 |
| Saves beside a health button; first tank death | B 0.8 of 3.1; +204 s | B 1.5; the same | 440 a back to the user: before +185 s |
| Pulls with over 10 repeated totem calls | 2 / 2 | 0 | 3: a shaman without totems half a pull |
| Heroism in trip 3, shaman alive and not benched | 13 of 15 | all | if he is dry again: his totems wait for Heroism |
| Back line's walks to a target; to their place | 129, 227 / 136, 208 | under 5; under 120 | - |
| Phase 1's length; Shadow Nova deaths | 142 s; 0.5 | the same | 4: over 155 s, or over 0.9 |

## Round 6 (HEAD `cc967baf5`, judged on 30 pulls with no Keeper of `3fdde6d96` and 30 with Freya of `177bcd0c2`, changed)

Step `positions`, built from [its plan](../plans/yogg-saron-r6-positions.md). Both builds hold round 5 and the same
Yogg-Saron code.

**Read.** `--survival` and `walks.py` over the 60 pulls; the plan's replays run again, with the same figures; the
shaman's third trip in 221 and 246.

**Verdict on round 5: works, stays, one line met**

| | Aim, out | No Keeper: A / B / C | Freya | |
|---|---|---|---|---|
| Kills | 8 | 9 / 9 / 10 | 9 / 9 / 10 | works |
| Guardians taken by Righteous Defense over 45 yd off | under 0.5; 1 | 0.1 / none / 0.1 | 0.1 | works |
| Raiders killed by a Guardian before the first tank | 1.3, 0.5; 2.2, 1.0 | 1.3 / 0.8 / 0.8 | 0.60 | works |
| Saves beside a health button, B | 1.5 | 2.3 of 4.1 | 1.7 of 2.6 | works |
| First tank death | +204; +185 s | +194 s, in 6 | +196 s, in 2 | in 6 pulls, was 14 |
| Pulls with over 10 repeated totem calls | 0 | 0 | 0 | works |
| Heroism in trip 3, shaman alive and not benched | all; dry again | 2 of 2, 2 of 3, 2 of 2 | - | **dry in 246** |
| Back line's walks to a target; to their place | 5; 120 | 0; 75 / 99 / 84 | 0; 89 | works |
| Phase 1's length; its deaths of any cause | 142 s, 0.5; 155 s, 0.9 | 143 s; 0.40 | 141 s; 0.63 | works |

- **246 (B):** the shaman reached the Brain with 4% mana and sat under 4% until 44 s into the trip, `lustready` all
  along. In the 60 s before the portals to 45 s after them he cast 8 Tremor, 5 Healing Stream and 4 Windfury Totems. The
  pull needed a fourth trip and killed at 11:51. In 221 (A) he was benched. The line says his totems wait for Heroism:
  not built, as a `positions` round builds only its plan.

**Picked, and why.** Two dodges make the bots run when standing would do; seconds of walking a pull, all bots:

1. **Malady of the Mind, 180 (Freya 158).** The jump picks somebody within 10 yd of the holder **as the fear ends**.
   Bots ran a full 18 yd as it began: 7 stood within 15 yd then, 2 would have been in reach at the end. The rule read
   63830 only, so nobody dodged a fear that had jumped (63881), and 48% of those jumped on. The phase 2 dodge and the
   body detour did not know of it and gave the last walk of 76 of the 149 bots in reach as a first fear ended.
2. **Death Rays, 153 (129).** `FindNearestCreature(9)` adds both sizes: the dodge began 11-12 yd off, also from a ray
   moving away, and ended 14 off.

Left alone: the walk to the portals, the illusion rooms and the phase 1 station (State, "Tried and rejected").

**The fix.** Bots stand and cast until the fear is about to end or a ray comes.

1. `YoggSaronPhase2SpacingAction`, its trigger: Malady joins this node. In the last 3 s of either fear, from within 14
   yd of the holder to the nearest spot 15 yd off; kept in the retry that gives up rays; cuts into a walk in flight. The
   Malady node is gone.
2. Rays: from within 9 yd centre to centre, or within 6 of its present leg, to 11 and 8. `YoggSaronDeathRayComing`
   answers trigger, cast cut and `yogg.deathray`; the test is `YoggSaronRayLeg.h` with a native test. The route tests
   keep 9 and 14.
3. Reader: `WALK_JOBS` for the portal, exit, illusion room and brain spot walks, so the melee's needless walks read 16 s
   a bot, not 31: a correction, not a gain. The scoreboard skips a reader without a hook function, so it has an empty
   `walk_areas`. `--survival` has a line for the table below.

No new places on map 603: every spot comes from the same sweep, outside the body's ring and within 55 yd. Shared code:
none; `MoveAwayFromPlayerWithDebuffAction` and `TooCloseToPlayerWithDebuffTrigger` have no user left.

**Next window should show** (30 pulls each, `--survival --window <report>`)

| No Keeper / Freya | Was | Aim | Back out |
|---|---|---|---|
| Dodges on the platform, median | 417 / 361 s | under 300 / 270 | both: over 370 / 330 |
| Malady's jumps a pull | 3.8 / 3.8 | under 2.8 | 1: over 4.5 |
| Raiders hit by a Death Ray, all pulls | 11 / 13 | the same | 2: over 22 |
| Bots into a portal over 2 s late, a pull (`--portals`) | 4.7 / 3.9 | the same | over 7: 1 off for a bot's last run to an open portal |
| Kills | 28 / 28 | 8 a design | a design under 8 with a line above crossed |

Replayed: Malady 197 to 94 s (177 to 87) and 2.7 to 1.7 jumps (2.9 to 1.3); rays 147 to 74 s (130 to 66), hits 18 to 16
(19 to 16), with bots half a second late 18 to 19 (24 to 21). It plays each dodge alone. The kill should come under 5 s
sooner (a guess), as phase 2 runs on the portal clock. Not in the plan: a bot on its last run to an open portal now dodges
a fear too. In these traces about 0.6 such bots a pull stood within 14 yd of its holder.
