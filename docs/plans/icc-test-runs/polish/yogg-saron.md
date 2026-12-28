# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges rounds 2 to 6, `--ahead
--window <report>` round 1; `--help` for the rest), tests in `tools/botobs/tests/test_yogg_saron.py` and
`test_botobs.py`. Mechanics and decisions: `docs/raids/ulduar/yogg-saron.md`. Older rounds:
[history](history/yogg-saron.md). The 70 rounds of the loop before this one:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/yogg-saron.md` and `.../polish/history/yogg-saron.md`; "r68" below
is one of those, "round 1" this loop's.

## State

**Goal** (the user, decisions 419 and 428): 8 kills of 10 per design with no Keeper, and the same with Freya alone.
Deaths don't count against him.

**Fight model.** Phase 1 (~2 min): Guardians die beside Sara, each death a Shadow Nova. Phase 2 (~5 min): three trips
of ten bots to the brain room, tentacles on the platform; a trip takes 19-26% off the Brain, which has to reach 30%.
Phase 3: one Immortal Guardian more every 10 s, none of which dies without Thorim. A Guardian hits by its health (x17.2
full, x6.4 at 30%). Two tanks hold two piles, the ranged bring Guardians to 30%, the melee stay on Yogg, and from 12%
everyone burns him. Shadow Beacon marks at about +45, 92, 137, 182 and 227 s, its heals land 10.6 s later; marks are
dragged away first. The kill is a race: without a kill the first tank dies around +180-200 s, and with him the
raid: Guardians kill 0.05 raiders per 6 s before it, 1.4-2.9 after. Without Freya there is no Sanity Well, and Sanity
only falls.

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin + bear. Healers: A paladin, disc priest,
shaman, druid; B paladin, disc and holy priest, shaman; C disc and holy priest, shaman, druid.

**Status**

| | Pulls | Kills | A | B | C |
|---|---|---|---|---|---|
| No Keeper, `3fdde6d96`, 2026-12-27 | 30 | 28 | 9 | 9 | 10 |
| No Keeper, `b41aa01fd`, pulls that count | 30 | 22 | 9 | 8 | 5 |
| Freya, `177bcd0c2`, 2026-12-27 | 30 | 28 | 9 | 9 | 10 |
| Freya, `b41aa01fd` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `476b865af`, with the 27 a server freeze voided | 57 | 40 | 13 of 18 | 11 of 19 | 16 of 20 |
| Freya, `476b865af` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `9e5afc2f4` | 30 | 13 | 6 | 4 | 3 |
| Freya, `7a4835dc6` | 30 | 24 | 7 | 8 | 9 |

Every design is over the bar with both. The kill takes 10:01, 10:07 and 9:58 (A, B, C, no Keeper), 12-14% of the damage
lost to walking. Only 25-man ran.

**Open failures, ranked** (no Keeper)

1. **The enhancement shaman reaches the Brain dry**, 1 of the 7 third trips that wanted his Heroism (`3fdde6d96`, 246:
   4% mana, a fourth trip, 11:51). Round 5's answer to that is his totems waiting for Heroism, a `fix` not built yet.
2. The first tank dies before Yogg: 6 pulls (A 2, B 3, C 1), was 14. The two failed pulls left him 0.9 and 2.9%.
3. Raiders killed by a Guardian before that: 0.97 a pull, was 1.73. The rest arrives as both tanks' taunts go to
   returning marks: three marks and a spawn against three taunts, unsolved.
4. Beacon draggers (`b41aa01fd`): 22 of 365 drags end in death (A 3, B 8, C 11). All had 3-4 healers within 40 yd; those
   that died were under 80% health 46% of the drag, the others 16%. Nobody heals ahead for them. A lead, and a question
   (below).
5. Shadow Nova in phase 1: at most 0.4 deaths a pull, mostly the enhancement shaman's (pool 19-24k, median killing hit
   23.6k). All were up again by phase 3. Stepping out was measured and rejected.
6. Death Ray 7, Squeeze 4, Crush 2 deaths (`b41aa01fd`): not looked at.
7. Walks nobody needed: round 6. What is left is the phase 1 station (68 s of ranged casting a pull), three quarters of
   it the run in from the door.

Leads, not picked: the boss doc's "Open leads".

**Fixes in place.** The old loop's are in its log.

- Round 1, heals timed to the Guardians' hits: works with Freya (tanks dead in 4 s from 60%+ in 5 of 30 pulls, 28 of 60
  before), less with no Keeper (12 of 30, B 7).
- Round 2: early turns off the gaze under 17 Sanity without a well (works), sideways walks past the skulls (works, 63-67
  hits against an aim of 45), ranged beside Yogg (gaze hits work; its deaths over the back-out line, round 3), area
  taunts under Hand of Protection (never fired: a bug, round 3).
- Round 3: that bug, the tank's build-up and the threat margin, Army of the Dead at the end. All work; verdict in round
  4.
- Round 4: Heroism on a Brain that is behind, no `set behind` out of the phase 1 pile, area taunts no longer held back
  by Last Stand and the druid's buttons. All work; verdict in round 5.
- Round 5: the raid's saves beside a button that only adds health (440 a), Righteous Defense only in time, no reach
  walks off the phase 1 spot, totems only when they can be paid. All work; verdict in round 6.
- Round 6: Malady of the Mind dodged only in its last 3 s, both fears, and Death Rays only when near or coming, in one
  node. Not yet played.

**Tried and rejected**

- The old loop's list is in its log. Its r68, the threat margin alone, is back in round 3 in another form (there).
- In replays (60 pulls, round 1), of heals ahead: one healer (31 of 38 outlived, against 35 with two), a floor of 20 or
  30% (31), 50% (33, 21 casts a minute off the raid against 16), every Guardian counted (33, 20 casts), only those at
  75% or more (32, 12 casts).
- In replays (50 pulls, round 2): ranged on the rings 17, 19 and 21 yd round Yogg (77, 56 and 38% of targets 65° off
  him, against 82-88% at 15.5), or at 45° and more (69%); hunters there (they can't shoot him under ~23 yd); the shout
  from where the warriors stand (65% of the pile in reach, 82% from the new spot).
- In replays (57 pulls, round 4): area taunts before 13% on a bare tank at 600, 700 or 800 pile weight. 12 of 24 first
  tank deaths with a shout just ahead at 700, against 9 without the rule, for 18 more moments with no shout left; of 22
  such moments one ended in a death within 8 s.
- In replays (60 pulls, round 6): Death Rays cleared by 10 and 7.5 yd instead of 11 and 8: 16 s less walking, but 40
  hits against 18 once bots react in 0.5 s. Leaving 3 s later for the portals: half a cast a melee and trip.
- Left alone (round 6): the illusion rooms' walks, as farthest first opens the door 3-4 s sooner; the phase 1 station's
  way back after a cloud dodge, under 5 yd.
- Not built (round 5): a reach veto only while the target is far. The station pulls the bot back at any distance.
- Not built: tanks walking 30-40 yd off during a shout, which would add 3-5 s of walk-in to its 6.
- Gone: the bench behind Yogg under 15 Sanity. It took a bot out of the fight for good without wells.
- Not built: leaving the brain room later than 4.4 s before Induce Madness ends. The user's 1.0× of the walk, and a
  second is only 1% of the Brain.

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
   tanks. A dragger holds one Guardian that hits for 13-25k every 2.5 s, and often waits 2-4 s at 55-75% health with
   four healers in range; the next hit kills him. The cost is some healing taken off the tanks as they need it most.
   **Recommended: yes, only while a dragger holds a mark and is under 80%, with the healers that don't heal the tanks
   ahead**, after a replay.

## Round 6 (HEAD `cc967baf5`, judged on 30 pulls with no Keeper of `3fdde6d96` and 30 with Freya of `177bcd0c2`, changed)

Step `positions`, built from [its plan](plans/yogg-saron-r6-positions.md). Both builds hold round 5 and the same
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
