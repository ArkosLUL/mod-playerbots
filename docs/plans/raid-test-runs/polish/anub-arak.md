# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--phases`, `--swarm`, `--threat`, `--pull`; its
`--summary` is the banner only), tests in `tools/botobs/tests/test_anub_arak.py`.
Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). Since window 54 a window pulls
each pool `toc1`-`toc30` once (design by (n-1) mod 3, ten per design); a trace's
instance id is not its pool, map them through the report's pulls table. Names end
in a role slot: tanks `aa` (DC's main tank flag and its aggro start target:
paladin A and C, warrior B), `ab` (bear, B and C; A's holy paladin) or `am`
(blood DK, A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by
class (r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` +
`am`, B `aa` + `az`, C `aa` + `az`. Healers by guid: A `ab` holy paladin, disc,
resto shaman, resto druid; B `ac` holy paladin, disc, resto shaman, holy priest;
C `ac` disc, `ad` resto shaman, holy priest, resto druid. `aa` is every
roster's lowest guid. The user's raid (all bots but Deathsong, a DK DPS) killed
25H: kills CT `649_1_anub-arak_1794829976` and CU `649_2_anub-arak_1794938939`,
wipe CV `649_1_anub-arak_1795027085`; bear Ecoterrorist on him, side tanks
Bulwark (paladin) and Felesta (DK), A's healers. A re-pull (r2) matches a first
pull but for healer mana (82-98% mean).

**Fight model.** He submerges 80 s after the engage and after each emerge, for
62 s; phase 3 starts at 30%, which needs about 23% off him per phase 1 to come
with two submerges, and the raid must then kill him before the 10 min Berserk.
Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 5 s and
50 s into each phase 1, then every 45 s in phase 3, from the west exits. A side
tank holding two reaches 9 Expose Weakness stacks (+225% physical); at 9 stacks
a landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on
a paladin. Off Permafrost, after 30 s, a burrower under 80% submerges back to
full. Heroic Shadow Strike (8 s cast, 40k) needs an interrupter per cast.
Phase 3: Leeching Swarm takes 30% of current health about once a second from
everyone (7-13k a tick on a healed side tank), so tanks live on heals plus a
chained defensive; phase 3 opens with the last phase 1 wave up (4-5 burrowers,
gone 21-91 s in) and the next comes 17-43 s in. Max health matches the kills'
(r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 intact (28 of 30 in window 54) and dies
there: a side tank first in 23 of 28, under 2-4 burrowers (3+ in 12) taking
15-92k from them in its last 3 s, then the swarm cascade; the main tank first in
4. Avoidance and hit size match the user's tanks (r3); a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 90d00fe28 (window 54, 30 valid pulls).**

| Design | Clean / kills | Outcome (his lowest in wipes) |
|---|---|---|
| A | 1 / 2 of 10 | toc28 kill 2 deaths, toc1 kill 16; P3 in 10; 4.4-20.8% |
| B | 0 / 0 of 10 | P3 in 9 (toc11 collapsed in P1c at 51.9%); 12.2-21.6% |
| C | 0 / 0 of 10 | P3 in 9 (toc18 collapsed in P1c at 29.8%); 2.7-21.3% |

**Open failures, ranked.**

1. Phase 3 side tank deaths (above); B's warrior `aa` first in 8 of 9 B phase
   3s at +17.6-45.4 s. Picked r7: job tanks walking off for Shadow Strike
   (below). Still open beside it: the phase 1 wave left at phase 3's start,
   side tanks' 120 s+ defensives spent under 50% in P1c and still cooling.
2. Main tank first in phase 3: 4 of 27 (C bear toc9 +28 s, toc30 +34; A
   warrior toc16 +69, toc19 +83).
3. Phase 1 collapses: toc11 (B) lost the bear on him at 2:26 and 3:29 to his
   melee; toc18 (C) its DK side tank at 3:37 (P1b) and 5:17 (P1c).
4. A's opener: toc7, toc10, toc16, toc19 lost a DPS to his melee at 0:11-0:20.
   Not looked at.
5. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks`: 13 of 39,
   cast by the class node at relevance 91 (`survival instincts` at 56-100%,
   `shield wall` 68-85%); likely a dip under 50% between logged rows, unproven.
6. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).

**Fixes in place.**

- r1: heroic side tank defensives with a 120 s+ cooldown kept at 50%+ health
  from the pull until `Swarm`. Verdict r2: works.
- r3: the hold walk backs up, facing its burrowers, while all are on
  Permafrost (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works.
- r6: heroic main tank keeps its 120 s+ class defensives at 50%+ until
  `Swarm`, and in `Swarm` holds them at 50%+ while one of its own runs; tanks
  with a job never snare-taunt. Verdict r7: works in A and B, partly in C.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
  Verdict: due next window.

**Ideas rejected.**

- Holding a bear side tank in Dire Bear Form between waves (r2): it shifts back
  0.2-1.5 s after the next wave spawns; 1 burrower hit landed out of form.
- r1's "test side tanks take bigger hits": at equal stacks hit sizes match.
- r3: a gear gap for the roster: none found (r6 max health agrees).
- r3: backing up on the walk to the centre too: a burrower off Permafrost there
  needs frost first, and backing up is 1.56 times slower.
- r4: the rim crawl question: a facing walk lands like standing.
- r6: phase 3 healer throughput as the gap: the first 40 s match the kills.
- r6: blocking every tank button (Barkskin too) in the swarm chain: the kills'
  bear stacked Barkskin on Frenzied Regeneration and lived.
- r7: phase 3 DPS split as the gap: melee 50% on him and 34-46% on burrowers,
  ranged 65-68% on burrowers, in toc8 and in CT alike.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk.

**Open questions.**

- Q4 (r6, unanswered, not built): C's phase 3 healer duties. The duty rule
  gives priests and druids `cold` and paladins and shamans `tank`, so C (disc,
  holy priest, resto druid, resto shaman) has one tank healer for three tanks;
  A, B and the kills have two. Choice: keep the class split, or balance to two
  `tank` healers at 25 (the druid over). Recommendation: balance whenever the
  split leaves one; it matches the kills' layout and costs the carriers one of
  three `cold` healers.
- Q5 (r7, not built): who takes an open Shadow Strike now that job tanks don't.
  The rule's next lowest guid is a healer in A and B (the holy paladin, Hammer
  of Justice from 10 yd) and C's resto shaman (Wind Shear from 25 yd); A's holy
  paladin already walked 8.5-24 yd for 8 phase 3 casts in window 54. Choice:
  keep lowest guid, or prefer a DPS bot (melee already on the side's burrowers,
  ranged within 30 yd), healers only when no DPS has one ready.
  Recommendation: prefer DPS; a walking healer stops healing the tanks the
  swarm is draining.

## Round 7 (build 90d00fe28, window 54)

**Data.** `window54-anub-arak.md`: 30 valid pulls, one per pool. Read
`--phases`, `--tanks`, `--burrowers`, `--swarm` on all 30, `--healers`,
`--burrowers`, `--tanks` on CT and CU; scratch scans of side tank deaths'
rewind rows, DPS branch shares in phase 3, Shadow Strike move rows, taunts on him.

**Deaths.** 922 in 30 pulls: burrower melee 649, Anub'arak melee 109,
Penetrating Cold 79, Leeching Swarm 42,
Freezing Slash 14, Mandibles 12, Impale 11, Shadow Strike 5. First phase 3 tank
death: B side `aa` (warrior) toc2 +17.6 s, toc5 +28.7, toc8 +34.7, toc17 +34.7,
toc20 +41.1, toc23 +36.2, toc26 +39.8, toc29 +45.4, toc14 `az` +32.6; C side
`az` (DK) toc3 +64.3, toc6 +39.6, toc12 +55.1, toc21 +79.7, toc24 +42.5, toc27
+61.5, `aa` toc15 +8.0, main bear toc9 +28.0, toc30 +34.2; A side toc1 `am`
+81, toc4 `am` +15.7, toc7 `aa` +34.1, toc10 `aa` +59.3, toc13 `am` +79.9,
toc22 `am` +82.9, toc25 `am` +57.9, main warrior toc16 +69.0, toc19 +82.7.

**Stop rules.** Not polished (A 1, B 0, C 0 clean of 10). Not stuck: phase 3
side tanks are a new pick.

**Previous fix (r6), by its mechanic.** Main tank first in phase 3: A 2 of 9,
at +69 and +83 s (window 52: 2 of 3 at +36-39 s); B 0 of 9; C 2 of 9 at +28 and
+34 s (window 52: 3 of 3 at +31-72 s). Long defensives outside phase 3 at 50%+:
13 of 39 per `--tanks` (failure 5), with 4-13 `main tank defensive keep` vetoes
a pull on bears. Phase 3 chain: Last Stand then Shield Wall 6-18 s later on A's
warriors; bears' Survival Instincts and Frenzied Regeneration 6-19 s apart.
Snare taunt guard vetoes in 5 A pulls; no side tank Taunt (355) on him, and the
Hands of Reckoning checked (toc9, toc11, toc12) came 0.1-3.5 s after the main
tank died. Verdict: works in A and B, partly in C.

**Failure and cause: job tanks walk off for Shadow Strike.**

- `ComputeStrikeDuties` (`ToCHelpers_Anubarak.cpp:3959`) gives a cast whose
  victim can't interrupt to the lowest-guid member within 30 yd with one ready,
  and `anubarak interrupt shadow strike` (EMERGENCY+3, `ToCActions_Anubarak.cpp:340`)
  walks it into reach. `aa`, a side tank in every design, is the lowest guid;
  the B/C bear `ab` on him the next.
- New `--burrowers` lines: job tanks walked up to 28 yd for 78 casts, 49
  holding burrowers, 31 in phase 3; 25 of those burrowers submerged to full off
  Permafrost within 20 s. toc8: Toccaa (33%, two on it) walked 22.3 yd at
  6:09.9, #302 and #303 went under at 6:14.3 at 67% and 27%, 15.8-18.2 yd off
  the patch with Toccaa 1.7-5.6 yd off them, came back full, and with wave 7's
  #674 killed it: from 38k at 6:26.45 to dead at 6:27.68, two swarm ticks
  (11.5k, 5.2k) and four burrower hits (34k). In all 11 phase 3s with such a
  submerge (B 8 of 9) the walker died 18-35 s later. B and C's bear `ab` walked
  13-21 yd in phase 3 of 7 pulls (toc8 while on him).
- Classification: bug. The side tank swarm leash and the hold mean side tanks
  to keep their burrowers on Permafrost and the main tank to hold him; the
  interrupt walk bypasses both.

**Change.**

- `ComputeStrikeDuties`: the open fallback skips the side tanks and the pickup
  tank (`PickupGuid`); as a cast's victim they still interrupt in place. A human
  tank is skipped the same way, so a bot takes the cast. Every difficulty
  (Shadow Strike is heroic only).
- Reader `--burrowers`: each Shadow Strike walk of a tank holding a side or
  him, `own` when the casting burrower nearest its point was on the walker (the
  victim path, kept) else `open`, its yards, burrowers on it, those under
  within 20 s; tests.
- Boss doc: Shadow Strike paragraph, What a trace answers.
- No shared code.

**Next window should show.** `--burrowers` strike walks: no `open` ones (72 of
78 in window 54); `own` ones stay (6, 3-16.5 yd, 5 of their burrowers under).
Phase 3 submerges with the side tank alive and within 6 yd: well under window
54's. B's `aa` first phase 3 death later than +17.6-45.4 s or gone; first phase
3 tank deaths later in B and C. Shadow Strike deaths not above 5 in 30, and its
duty now on healers and DPS (Q5 watches the holy paladin's walks).
