# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges rounds 2 to 4, `--ahead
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
| No Keeper, `476b865af`, 2026-12-25, pulls that count | 30 | 21 | 7 | 4 | 10 |
| The same with the 27 a server freeze voided | 57 | 40 | 13 of 18 | 11 of 19 | 16 of 20 |
| Freya, `476b865af` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `9e5afc2f4` | 30 | 13 | 6 | 4 | 3 |
| Freya, `7a4835dc6` | 30 | 24 | 7 | 8 | 9 |

Freya is over the bar. With no Keeper C is, A and B are short. Only 25-man ran.

**Open failures, ranked** (no Keeper, 57 pulls)

1. A fourth trip to the Brain: 25 pulls, 10 kills, against 30 of 32 with three. B 10 of 19 pulls, 3 kills. Round 4.
2. The first tank dies before Yogg: 24 pulls (A 6, B 13, C 5), all 17 wipes. In B the warrior first in 10. Round 4.
3. Shadow Nova in phase 1: 34 deaths, 16 the enhancement shaman's (pool 19-24k, median killing hit 23.6k, mostly from
   full). He is dead at some point of phase 1 in 12 pulls, 6 of them kills, against 34 of 45. A lead; stepping out was
   measured and rejected.
4. Death Ray 15, Crush 14 deaths: not looked at.

Leads, not picked: the boss doc's "Open leads".

**Fixes in place.** The old loop's are in its log.

- Round 1, heals timed to the Guardians' hits: works with Freya (tanks dead in 4 s from 60%+ in 5 of 30 pulls, 28 of 60
  before), less with no Keeper (12 of 30, B 7).
- Round 2: early turns off the gaze under 17 Sanity without a well (works), sideways walks past the skulls (works, 63-67
  hits against an aim of 45), ranged beside Yogg (gaze hits work; its deaths over the back-out line, round 3), area
  taunts under Hand of Protection (never fired: a bug, round 3).
- Round 3: that bug, the tank's build-up and the threat margin, Army of the Dead at the end. All work; verdict in round 4.
- Round 4: Heroism on a Brain that is behind, no `set behind` out of the phase 1 pile, area taunts no longer held back
  by Last Stand and the druid's buttons. Not yet played.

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
- Not built: tanks walking 30-40 yd off during a shout, which would add 3-5 s of walk-in to its 6.
- Gone: the bench behind Yogg under 15 Sanity. It took a bot out of the fight for good without wells.
- Not built: leaving the brain room later than 4.4 s before Induce Madness ends. The user's 1.0× of the walk, and a second
  is only 1% of the Brain.

**User answers in force**

- Decision 419 (2026-12-24): proposals 1 to 4 of `docs/plans/yogg-zero-light`, with any number of Keepers; proposal 5
  (Army of the Dead) only if the third isn't enough. Round 3 found it isn't and built it.
- Decision 436 (2026-12-25): with no Keeper, Heroism on the Brain in the third trip when it is over 53% as the portals
  open, else under 12% of Yogg. Built in round 4.
- Decision 415 (2026-12-24): heals ahead in phase 3, "maybe only for those Immortal Guardian hits that are on full HP".
- Thorim stays caged, and his kills are no model for phase 3.
- Every tactic answer of the old loop, listed in its log and written into the boss doc. Among them: three brain room
  trips; ranged take Guardians to 30%, the heavier pile first; under 12% everyone on Yogg, Heroism there (but 436); the
  tanks' long buttons and the raid's saves wait until 13%.
- The speedrun study's tactic for him (burn Yogg, leave the Guardians) is not copied: the user's stands.

**Done call.** Done with Freya since 2026-12-06 ("good enough"); reopened by decision 419.

**Open questions**

1. **Under 13% of Yogg, may the raid's saves run beside a tank button that only adds health?** Today a tank has one
   button or save running at a time. Last Stand, Survival Instincts and Frenzied Regeneration count as one, so Pain
   Suppression, Guardian Spirit and Hand of Sacrifice wait for them to end. But they only add health. In 4 of 12
   moments with a heavy pile on a tank and one of them running he was dead within 8 s, against 11 of 93 with nothing
   running, 2 of 22 under Guardian Spirit or Hand of Sacrifice and none of 26 under Shield Wall, Icebound Fortitude,
   Divine Protection or Pain Suppression. Yes means the raid's save comes at once and the saves run out earlier; it
   helps B most, whose warrior and bear have four such buttons. **Recommended:
   yes**, after the window that judges round 4.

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
