# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges rounds 2 to 7, `--ahead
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
| No Keeper, `3877c84c9`, 2026-12-28, window 271 | 30 | 26 | 10 | 8 | 8 |
| Freya, `3877c84c9` | 30 | 30 | 10 | 10 | 10 |
| No Keeper, `2ec4d1f28`, 2026-12-28 | 30 | 25 | 9 | 8 | 8 |
| Freya, `2ec4d1f28`, two kills filed as `reset` counted | 30 | 28 | 10 | 8 | 10 |
| No Keeper, `3fdde6d96`, 2026-12-27 | 30 | 28 | 9 | 9 | 10 |
| No Keeper, `b41aa01fd`, pulls that count | 30 | 22 | 9 | 8 | 5 |
| Freya, `177bcd0c2`, 2026-12-27 | 30 | 28 | 9 | 9 | 10 |
| Freya, `b41aa01fd` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `476b865af`, with the 27 a server freeze voided | 57 | 40 | 13 of 18 | 11 of 19 | 16 of 20 |
| Freya, `476b865af` | 30 | 29 | 10 | 9 | 10 |
| No Keeper, `9e5afc2f4` | 30 | 13 | 6 | 4 | 3 |
| Freya, `7a4835dc6` | 30 | 24 | 7 | 8 | 9 |

Every design is at the bar with both. The kill takes 9:56, 10:06 and 9:53 (A, B, C, no Keeper), 9:40 to 9:47 with Freya.
The four pulls lost in window 271 ended with Yogg at 3.9 to 5.9%. Only 25-man ran.

**Open failures, ranked** (no Keeper)

1. **A fourth Brain trip**, 4 of 30 pulls, 3 of them lost, against 2 of 26 on three trips. What makes the third trip short
   differs: its healer 9-13 s late in two (dealers under 40% wait for him), two weak trips in one. Round 7 mends the
   fourth trip itself and one cause of late entries.
2. The first tank dies before Yogg: 5 of 30 pulls in window 271 (B 3, C 2); before that 8, 6 and 14.
3. Raiders killed by a Guardian before that: 0.97 a pull, was 1.73. The rest arrives as both tanks' taunts go to
   returning marks: three marks and a spawn against three taunts, unsolved.
4. Beacon draggers (`b41aa01fd`): 22 of 365 drags end in death (A 3, B 8, C 11). All had 3-4 healers within 40 yd; those
   that died were under 80% health 46% of the drag, the others 16%. Nobody heals ahead for them. A lead, and a question
   (below).
5. Shadow Nova in phase 1: at most 0.4 deaths a pull, mostly the enhancement shaman's (pool 19-24k, median killing hit
   23.6k). All were up again by phase 3. Stepping out was measured and rejected.
6. Death Rays: 38 hits and 14 deaths in the 60 pulls of `2ec4d1f28`; no lost pull turned on one. 14 were held by a
   Constrictor, 10 on a Brain Link walk (round 7), 2 on the way to a portal. Squeeze 4, Crush 2 deaths (`b41aa01fd`): not
   looked at.
7. Walks nobody needed: round 6. What is left is the phase 1 station (68 s of ranged casting a pull), three quarters of
   it the run in from the door.

8. **Thorim's mercenaries join** in 8 of 60 pulls, always after the first trip's priest. Why they do is unknown. Round 7
   stops the raid from going up to them.

The enhancement shaman dry at the third trip, first here before: 0 of 10 on `2ec4d1f28` (18-96% mana, Heroism 23-38 s
in), 1 of 7 before. His totems waiting for Heroism stays unbuilt until it comes back.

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
  node. Works, but the shorter dodge let the Brain Link walk pull bots back into the ray; verdict in round 7.
- Round 7: no targets above the platform, no Brain Link walk into a ray, no early end of the Brain hold, no portal walk
  given up after the bot had been there. All work; verdict below its table.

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

## Round 7 (HEAD `cf01d8348`, judged on 30 pulls with no Keeper and 30 with Freya of `2ec4d1f28`, changed)

**Read.** An analyst's report on the 60 pulls, its counts run again; the mercenaries, the late healers, the Brain hold and
the Brain Link walks traced one by one.

**Verdict on round 6: it stays**, no line crossed (no Keeper / Freya):

| | Was | Aim; out | Now |
|---|---|---|---|
| Dodges on the platform, median | 417 / 361 s | 300 / 270; 370 / 330 | 283 / 229 s |
| Malady's jumps a pull | 3.8 / 3.8 | 2.8; 4.5 | 2.6 / 2.7 (Freya C 3.5) |
| Raiders hit by a Death Ray, all pulls | 11 / 13 | the same; 22 | 17 / 21 |
| Bots into a portal over 2 s late | 4.7 / 3.9 | the same; 7 | 4.4 / 4.0 |

**The pulls that were no kill.** Seven, not nine: the run log has Freya A 112 and B 128 as kills. Their traces end in
`reset` at 7:38 and 8:00, probably as any boss turning `NOT_STARTED` ends one (`RaidObsLifecycle.cpp`, shared).

| Pull | What decided it |
|---|---|
| No Keeper A 18, Freya B 129 | mercenaries: up in the hall Auriaya joined, 14 raiders climbed in A 18, a tank in B 129 |
| No Keeper C 14, B 12 | a fourth trip: the third's healer 9.1 and 13.5 s late, door +27 s; then the hold ended early |
| No Keeper C 40 | a fourth trip after two weak ones, the third short by 0.24%; Crusher 45% into phase 3 |
| No Keeper B 28 | two melee dead in phase 1 never raised: once, left alone |
| Freya B 115 | first tank dead 143 s into phase 3, Yogg at 17.7%: once, left alone |

**Root causes and changes**, one commit each:

1. **Mercenaries.** They hang at z 380-420, out of reach. With nothing else to hit, `set dps priority` took them from the
   `dps target` fallback: 595 of 707 picks, tanks and healers too, and reach walked the raid up. Now nothing above z 340 is
   taken or kept.
2. **Brain Link into a ray.** The walk to the partner had no ray test. The dodge ends, the link walks back: 10 of the 24
   hits on bots no Constrictor held, 4 deaths. Round 6's shorter dodge made it likelier. It now asks
   `YoggSaronWalkMeetsDeathRay`. Replayed: 541 of 3366 walks held, among them the last walk of 9 of the 10. Review: a
   refused walk left the one under way running, and rays move: 73 walks that began clear met one before the bot's next
   order. A held link now stops that walk too, as the portal and detour walks do.
3. **The Brain hold ended early.** In both fourth trips from 33% the first dealers took 0.3% in about 4 s, the pace read as
   0.05% a second, and `finish` came some 20 s early, before most had arrived. The Crusher went into phase 3 at 69 and 66%. A
   pace now needs 2% lost, else the default stands.
4. **Portal walks given up.** A bot that had reached its spot and dodged away was measured against that arrival, so 6 s
   later its way back counted as stuck, for 4 s: 57 of 262 late entries, 49 after an arrival. Such a bot now starts over.
   B 12's healer lost ~3 s to it after a fear. C 14's was held by a Constrictor for 6.7 s, not by this. All his walks
   share this latch (phase 1 station, wells, exit, beacons), so they start over the same way.

**Not built.** The shaman's totems (State): 0 of 10 dry. Dealers under 40% fighting on while their healer is late: two
pulls, and a reflected hit kills.

**Next pulls should show** (30 each, `--survival --window <report>`; no Keeper / Freya)

| | Was | Aim | Back out |
|---|---|---|---|
| Pulls with 20+ dealer-seconds on a target above the platform; raiders up there | 3 / 5; 1 / 1 | 0; 0 | 1: 2 pulls lost to mercenaries on the platform |
| Ray hits on a Brain Link walk | 2 / 8 | 1 / 1 | - |
| Raiders hit by a Death Ray | 17 / 21 | 15 / 14 | round 6's rays: over 22 |
| Lowest Sanity, median; drained a pull | 8, 0.20 / 32, 0 | the same | 2: under 5, or over 0.4, no Keeper |
| Trips that let the held Brain go over 20 s early | 2 / 0 | 0 | 3: a fourth trip that ends over 30% |
| Late into a portal; with the walk given up | 4.4, 1.13 / 4.0, 0.77 | 3.8, 0.4 / 3.5, 0.3 | 4: over 5.5 late |
| Kills | 9, 8, 8 / 10, 8, 10 | 8 a design | a design under 8 with a line above crossed |

**Verdict: it stays**, every aim met (window 271, 30 pulls each of `3877c84c9`; no Keeper / Freya): dealer-seconds above the
platform 0 / 0; ray hits on a link walk 0 / 0; raiders hit by a ray 15 / 3; lowest Sanity 10 / 36, 0.03 / 0 drained; Brain let
go early 0 / 0; late into a portal 3.6 / 3.1, with the walk given up 0.43 / 0.27; kills 10, 8, 8 / 10, 10, 10. The first
tank dies before Yogg in 5 of 30 pulls with no Keeper (8).

No new places on map 603. New probe: `yogg.raylink` (`clear` / `held`). Shared code: none. For others: Auriaya's
`BelowFloor` teleports anyone under z 410 once she fights, the raid in Yogg's room too.
