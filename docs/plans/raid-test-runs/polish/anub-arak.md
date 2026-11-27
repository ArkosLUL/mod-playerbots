# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--phases`, `--swarm`, `--p3open`, `--threat`, `--pull`;
its `--summary` is the banner and `--p3open`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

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
50 s into each phase 1, then every 45 s in phase 3 on the same timer, from the
west exits. A burrower's combat reach is 3: it chases to 5.0 yd of a player
and swings from up to 5.83 (2.66 more while both run) (r11). A side tank
holding two reaches 9 Expose Weakness stacks (+225% physical); at 9 stacks a
landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on a
paladin. Off Permafrost, after 30 s, a burrower under 80% submerges back to
full. Heroic Shadow Strike (8 s cast, 40k) needs an interrupter per cast. Phase
3: Leeching Swarm takes 30% of current health about once a second from everyone
(7-13k a tick on a healed side tank), so tanks live on heals plus a chained
defensive. The push (latched about 30 s before the last submerge) leaves the
wave landing at 5:36 on its side tanks into phase 3; the next lands 45 s after
it, so the later phase 3 starts the less time that wave gets (r8). Each phase 3
wave must die inside the 45 s: the kills' first one lived 39-42 s (r10). Max
health matches the kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a side tank dies (28 of 29
phase 3s in window 57), then the burrower cascade, the swarm on top. Since r9
the push's wave mostly dies in the opener; the side tanks now die under the
first phase 3 wave (13 of 23) or just after the next lands (8): that wave lives
49-69 s because its side's focus sits empty and the DPS fall to him (r10).
Avoidance and hit size match the user's tanks (r3); a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 42db19dba (window 57, 30 valid pulls, 30 wipes).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 0 / 0 of 10 | P3 in 10 (toc10, toc13, toc16 after three submerges); 4.3-29.4%, median 9.6 |
| B | 0 / 0 of 10 | P3 in 9 (toc2, toc29 after three submerges); toc14 P2c 41.7%; 6.4-28.5%, median 15.7 |
| C | 0 / 0 of 10 | P3 in 10 (toc30 after three submerges); 6.7-26.4%, median 16.0 |

Window 55 (r7): A 1 kill (toc1, 3 deaths), medians A 5.9, B 11.7, C 19.6%.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck (picked r7 strike walks, r8 the push's wave,
   r9 Q6 built; still present). Under it phase 3 waves outlive the 45 s timer
   because the focus sits empty, partly while held burrowers parked 5.0-5.5 yd
   from their tank, past the 5 yd settle reach (r10); r11 built Q7 on a
   one-round waiver. Also open: side tanks' 120 s+ defensives spent under 50%
   in P1c and still cooling.
2. Three submerges, 7 of 30 (5 in window 55).
3. P1c collapses: a side tank dead at the phase 3 edge with four alive, toc18,
   toc29 (5 in window 55): wave 5 of one side lives into wave 6 because that
   side's melee have no stand on a focus 2.2-3.2 yd from its patch centre and
   stay on him (r8). Not looked at deeper.
4. Main tank first in phase 3 (window 55: A's warrior toc7, toc13, toc28, B's
   bear toc5). Not re-read in window 57.
5. Opener: a DPS dead to his melee at 0:15-0:22 in toc1, toc16 (2) (4 pulls in
   window 55); he leaves the main tank at 0:11-0:13 for a melee bot. Not
   looked at.
6. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks`: 13 of 39
   in window 54, cast by the class node at relevance 91; likely a dip under 50%
   between logged rows, unproven.
7. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
8. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of
   0.389, not 3 (its on-frost share likely undercounts). Unfixed (r11).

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
  Verdict r8: works in B; A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C (the
  push's wave dead at the landing 12 of 29, was 6 of 28; first phase 3 side
  tank death B +51 to +68 s, C +33 to +53), no change in A; kept.
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call, while
  in the core's melee range of its tank (`IsWithinMeleeRange`), not 2D 5 yd.
  Verdict pending.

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
  ranged 65-68% on burrowers, in toc8 and in CT alike (whole phase 3; r10
  finds the first wave's life is where they differ).
- r8: the refactor as a regression: deaths, focus pick delays, burrower lives
  and DPS shares per phase match window 54.
- r8: capping a side tank's class taunt at two: the third is on a healer (36 of
  51), and the plan keeps burrowers off healers.
- r8: re-asking Q4 (tank heals in phase 3, 30.5-33.4k/s) and Q5 (healer strike
  walks, not seen in a death).
- r9: melee onto a leftover no focus would take: unsettled ones are still
  walking in to their tank, and one off Permafrost past its free time burrows
  back to full under 80%.
- r10: leaving phase 3 waves to the side tanks earlier than his last 10 s:
  BH's left wave killed both side tanks 8-12 s in, and his time to die read
  38 s or more (median 73) at wave 8's landing.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor. Q6 (2026-11-26): yes, built
r9. Q7 (2026-11-27): yes, the stuck rule waived for r11 only, built r11.

**Open questions.** None.

## Round 11 (build 42db19dba, window 57, no new pulls, Q7 built)

**Data.** No pulls since r10: window 57 (`window57-anub-arak.md`, 30 valid,
30 wipes on r9's build) is still the newest; the last traces are its
2026-11-26 20:32 ones. Scratch scan on window 57's `649_57_anub-arak_1795717925`
and CT: each burrower's 2D yards to its tank target, both unmoved between
samples.

**Deaths.** As r10: 890 in 30, burrower melee 616, his melee 116, Penetrating
Cold 61, Leeching Swarm 55; 29 wipes in phase 3, a side tank dead in 28 of them.

**Stop rules.** Not polished (0 of 10 each). Stuck on phase 3 side tank
deaths, waived for this round by the user's Q7 answer.

**Previous fix (r9).** No new data; r10's verdict stands (works in B and C, no
change in A).

**Failure: held burrowers outside the settle reach (r10's read).**

- The burrower display 29325 has combat reach 3 in the core's
  `creature_model_info` (`data/sql/updates/db_world/2026_11_06_01.sql:2287`).
  `ChaseMovementGenerator` aims at `CONTACT_DISTANCE` plus both reaches, 5.0 yd
  3D from a 1.5 player (`TargetedMovementGenerator.cpp:256`), and re-plans only
  once the target moves (:323), so a burrower parks where its shortened path
  ends. `GetMeleeRange` is 3 + 1.5 + 4/3 = 5.83 yd (`Unit.cpp:807-811`), plus
  `LEEWAY_BONUS_RANGE` 2.66 while both run (`Object.cpp:1765-1775`).
- Still pairs: 649_57 2,496 samples, 89.8% within 5.0 yd, 9.3% at 5.0-5.83,
  0.9% past; CT 1,575, 78.5 / 19.7 / 1.8%. A hard edge at the melee range; a
  0.389 reach would park them at 2.4 yd. So 9-20% of parked burrowers were
  swinging at their tank and never settled.
- `HeldByTank` (`AnubarakBurrowers.cpp:119-128`) took a 2D 5 yd cut
  (`ANUBARAK_FOCUS_SETTLE`). Bug, inside the stuck failure; Q7 approved it.

**Change.**

- `HeldByTank`: held is `burrower->IsWithinMeleeRange(holder)`, the core's own
  swing test (3D, 5.83 yd standing, 8.49 while both run). It feeds
  `TrackSettles`' 4 s watch, the 6+ stack call, and through `BurrowerSettled`
  the side focus, `AnubarakBurrowerNear` and `AnubarakLooseBurrowerReaches`.
  `ANUBARAK_FOCUS_SETTLE` removed from `AnubarakCommon.h`. Every phase and
  difficulty, 10 and 25, one path with or without a real player.
- Reader: `MELEE_YD` and `FOCUS_SETTLE` = 3 + 1.5 + 4/3 (2D, no leeway), so
  the settle reads, melee on unheld burrowers, healer reach and the phase 3
  ring (5.58, as the code's) agree; printouts at 5.8 yd, tests updated.
- Boss doc: the burrower's reach under Adds, the settled rule, the phase 3
  ring at 5.58 yd, the reader caveat, Known gaps.
- No shared code.

**Next window should show.** Phase 3 focus empty while its side tank holds a
wave burrower under r10's 41-66%, toward phase 1's 32-38%; wave 7 dead inside
45 s in more than 0 of the two-submerge pulls (the kills 39-42 s); melee and
ranged on him over wave 7's life under 74% and 47%; the first phase 3 side tank
death later than A +81, B +51, C +33 s (medians from phase 3). Costs to check:
no rise in `--burrowers` picks flagged `before its tank` (now 5.8 yd) or in
burrowers pulled off a side tank by a non-tank within 15 s; phase 1 burrower
deaths and push timing as window 57.
