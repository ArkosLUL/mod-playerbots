# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges rounds 2 to 5, `--ahead
--window <report>` round 1; `--help` for the rest), tests in `tools/botobs/tests/test_yogg_saron.py` and
`test_botobs.py`. Mechanics and decisions: `docs/raids/ulduar/yogg-saron.md`. Older rounds:
[history](history/yogg-saron.md). The 70 rounds of the loop before this one:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/yogg-saron.md` and `.../polish/history/yogg-saron.md`; "r68" below
is one of those, "round 1" this loop's.

## State

**Goal** (the user, decisions 419 and 428): 8 kills of 10 per design with no Keeper, and the same with Freya alone. Deaths
don't count against him.

**Fight model.** Phase 1 (~2 min): Guardians die beside Sara, each death a Shadow Nova. Phase 2 (~5 min): three trips
of ten bots to the brain room, tentacles on the platform; a trip takes 19-26% off the Brain, which has to reach 30%.
Phase 3: one Immortal Guardian more every 10 s, none of which dies without Thorim. A Guardian hits by its health (x17.2
full, x6.4 at 30%). Two tanks hold two piles, the ranged bring Guardians to 30%, the melee stay on Yogg, and from 12%
everyone burns him. Shadow Beacon marks at about +45, 92, 137, 182 and 227 s, its heals land 10.6 s later; marks are
dragged away first. The kill is a race: without a kill the first tank dies around +180-200 s, and with him the
raid: Guardians kill 0.05 raiders per 6 s before it, 1.4-2.9 after. Without Freya there is no Sanity Well, and Sanity
only falls.

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin + bear. Healers: A paladin, disc priest, shaman,
druid; B paladin, disc and holy priest, shaman; C disc and holy priest, shaman, druid.

**Status**

| | Pulls | Kills | A | B | C |
|---|---|---|---|---|---|
| No Keeper, `b41aa01fd`, 2026-12-25, pulls that count | 30 | 22 | 9 | 8 | 5 |
| Freya, `177bcd0c2`, 2026-12-27 | 30 | 28 | 9 | 9 | 10 |
| Freya, `b41aa01fd` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `476b865af`, with the 27 a server freeze voided | 57 | 40 | 13 of 18 | 11 of 19 | 16 of 20 |
| Freya, `476b865af` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `9e5afc2f4` | 30 | 13 | 6 | 4 | 3 |
| Freya, `7a4835dc6` | 30 | 24 | 7 | 8 | 9 |

Freya is over the bar. With no Keeper A and B are, C is not: 5 of 10 here, 10 of 10 on the build before with the same
rosters, so its true rate may be near the others'. Only 25-man ran.

**Open failures, ranked** (no Keeper, 30 pulls)

1. The first tank dies before Yogg: 14 pulls (A 2, B 6, C 6), all 8 wipes, with the raid's saves spent or on cooldown
   ("nobody") at 8 of them. Decision 440 a in round 5.
2. Raiders killed by a Guardian before that: 1.73 a pull (A 1.9, B 1.2, C 2.1), 46 of them by its melee and 28 of those
   by one under 20 s old. Round 5 takes the part a paladin's early Righteous Defense causes. The rest arrives as both
   tanks' taunts go to returning marks: three marks and a spawn against three taunts, unsolved.
3. Beacon draggers: 22 of 365 drags end in death (A 3, B 8, C 11). All had 3-4 healers within 40 yd; those that died were
   under 80% health 46% of the drag, the others 16%. Nobody heals ahead for them. A lead, and a question (below).
4. Shadow Nova in phase 1: 0.5 deaths a pull, mostly the enhancement shaman's (pool 19-24k, median killing hit 23.6k). All
   were up again by phase 3. Stepping out was measured and rejected.
5. Death Ray 7, Squeeze 4, Crush 2 deaths: not looked at.
6. Walks nobody needed in phase 2 (ranged spacing 69 s of casting a pull, Malady 59): for the `positions` step.

Leads, not picked: the boss doc's "Open leads".

**Fixes in place.** The old loop's are in its log.

- Round 1, heals timed to the Guardians' hits: works with Freya (tanks dead in 4 s from 60%+ in 5 of 30 pulls, 28 of 60
  before), less with no Keeper (12 of 30, B 7).
- Round 2: early turns off the gaze under 17 Sanity without a well (works), sideways walks past the skulls (works, 63-67
  hits against an aim of 45), ranged beside Yogg (gaze hits work; its deaths over the back-out line, round 3), area
  taunts under Hand of Protection (never fired: a bug, round 3).
- Round 3: that bug, the tank's build-up and the threat margin, Army of the Dead at the end. All work; verdict in round 4.
- Round 4: Heroism on a Brain that is behind, no `set behind` out of the phase 1 pile, area taunts no longer held back
  by Last Stand and the druid's buttons. All work; verdict in round 5.
- Round 5: the raid's saves beside a button that only adds health (440 a), Righteous Defense only in time, no reach walks
  off the phase 1 spot, totems only when they can be paid. Not yet played.

**Tried and rejected**

- The old loop's list is in its log. Its r68, the threat margin alone, is back in round 3 in another form (there).
- In replays (60 pulls, round 1), of heals ahead: one healer (31 of 38 outlived, against 35 with two), a floor of 20 or
  30% (31), 50% (33, 21 casts a minute off the raid against 16), every Guardian counted (33, 20 casts), only those at
  75% or more (32, 12 casts).
- In replays (50 pulls, round 2): ranged on the rings 17, 19 and 21 yd round Yogg (77, 56 and 38% of targets 65° off him,
  against 82-88% at 15.5), or at 45° and more (69%); hunters there (they can't shoot him under ~23 yd); the shout from
  where the warriors stand (65% of the pile in reach, 82% from the new spot).
- In replays (57 pulls, round 4): area taunts before 13% on a bare tank at 600, 700 or 800 pile weight. 12 of 24 first
  tank deaths with a shout just ahead at 700, against 9 without the rule, for 18 more moments with no shout left; of 22
  such moments one ended in a death within 8 s.
- Not built (round 5): a reach veto only while the target is far. The station pulls the bot back at any distance.
- Not built: tanks walking 30-40 yd off during a shout, which would add 3-5 s of walk-in to its 6.
- Gone: the bench behind Yogg under 15 Sanity. It took a bot out of the fight for good without wells.
- Not built: leaving the brain room later than 4.4 s before Induce Madness ends. The user's 1.0× of the walk, and a second
  is only 1% of the Brain.

**User answers in force**

- Decision 419 (2026-12-24): proposals 1 to 4 of `docs/plans/yogg-zero-light`, with any number of Keepers; proposal 5
  (Army of the Dead) only if the third isn't enough. Round 3 found it isn't and built it.
- Decision 436 (2026-12-25): with no Keeper, Heroism on the Brain in the third trip when it is over 53% as the portals
  open, else under 12% of Yogg. Built in round 4.
- Decision 440 (2026-12-26): a) under 13% Pain Suppression, Guardian Spirit and Hand of Sacrifice may go on a tank under
  Last Stand, Survival Instincts or Frenzied Regeneration, built in round 5; b) Heroism stays in the third trip.
- Decision 415 (2026-12-24): heals ahead in phase 3, "maybe only for those Immortal Guardian hits that are on full HP".
- Thorim stays caged, and his kills are no model for phase 3.
- Every tactic answer of the old loop, listed in its log and written into the boss doc. Among them: three brain room
  trips; ranged take Guardians to 30%, the heavier pile first; under 12% everyone on Yogg, Heroism there (but 436); the
  tanks' long buttons and the raid's saves wait until 13%.
- The speedrun study's tactic for him (burn Yogg, leave the Guardians) is not copied: the user's stands.

**Done call.** Done with Freya since 2026-12-06 ("good enough"); reopened by decision 419.

**Open questions**

1. **May the healers heal ahead for beacon draggers too?** Today a cast heal is started before the hit only for the two
   tanks. A dragger holds one Guardian that hits for 13-25k every 2.5 s, and often waits 2-4 s at 55-75% health with four
   healers in range; the next hit kills him. The cost is some healing taken off the tanks as they need it most.
   **Recommended: yes, only while a dragger holds a mark and is under 80%, with the healers that don't heal the tanks
   ahead**, after a replay, and after the window that judges round 5.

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
