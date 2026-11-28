# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--phases`, `--swarm`, `--p3open`, `--p3waves`,
`--threat`, `--pull`; its `--summary` is the banner, `--p3open` and
`--p3waves`), tests in `tools/botobs/tests/test_anub_arak.py`. Older rounds:
`history/anub-arak.md`.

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
C `ac` disc, `ad` resto shaman, holy priest, resto druid (one class `tank`
healer). `aa` is every roster's lowest guid. The user's raid (all bots but
Deathsong, a DK DPS) killed 25H: kills CT `649_1_anub-arak_1794829976` and CU
`649_2_anub-arak_1794938939`, wipe CV `649_1_anub-arak_1795027085`; bear
Ecoterrorist on him, side tanks Bulwark (paladin) and Felesta (DK), A's healers.
A re-pull (r2) matches a first pull but for healer mana (82-98% mean).

**Fight model.** He submerges 80 s after the engage and after each emerge, for
62 s; phase 3 starts at 30%, which needs about 23% off him per phase 1 to come
with two submerges, and the raid must then kill him before the 10 min Berserk.
From a P1c start over 55% the push never latched and a third submerge came;
52-55% went either way (r12). Heroic burrower waves (4, level 83,
753k each, 2 per side tank) come 5 s and 50 s into each phase 1, then every 45 s
in phase 3 on the same timer, from the west exits. A burrower's combat reach is
3: it chases to 5.0 yd of a player and swings from up to 5.83 (2.66 more while
both run) (r11). A side tank holding two reaches 9 Expose Weakness stacks
(+225% physical, 10 s); at 9 stacks a landed hit is 15-19k on a bear, 13-15k on
a DK, 11-14k on a warrior, 9-13k on a paladin. Off Permafrost, after 30 s, a
burrower under 80% submerges back to full. Heroic Shadow Strike (8 s cast, 40k)
needs an interrupter per cast. Phase 3: Leeching Swarm takes 30% of current
health about once a second from everyone (7-13k a tick on a healed side tank),
so tanks live on heals plus a chained defensive. The push's wave lands at 5:36
on its side tanks into phase 3; the next lands 45 s after it, so the later phase
3 starts the less time that wave gets (r8). Each phase 3 wave must die inside
the 45 s: the kills' first one lived 39-42 s (r10). The user's raid took 27-31%
and 25-26% off him in the first two phase 1s (bots 21-29% and 17-24%) and so
reached phase 3 at 5:36-5:47 with 35-45 s on him before wave 7 (bots 5:50-6:01,
20-31 s) (r12). The second phase 3 wave lands with him at a median 19% (13.0-22.4,
two-submerge pulls; CT, CU, CV 9.4-15.4%) on side tanks whose long defensives
all went in the 120 s before, as the kills' did (r13). Max health matches the
kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a tank dies, then the burrower
cascade, the swarm on top. Since r11 the first phase 3 wave mostly dies like the
kills' (34-42 s); the tanks die under the second, which outlives the pull: its
first tank death a side tank's in 34 of 52 (main 11, none 7), a median 12-20 s
after the landing (r13). Its empty focus is a consequence, not the cause (r13).
His health there is not the cause either: side tanks alive at its landing die
under it A 18 of 36, B 28 of 30, C 29 of 30, CT's and CU's none (CU's through
its 41.6 s at 15.4%), and 35 of 41 in three-submerge pulls at a median 15-16%
(r13 review).
Avoidance and hit size match the user's tanks (r3); a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 0241babb6 (window 62, r11's code, 30 valid pulls, 5 kills).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 3 / 5 of 10 | kills toc16 (2 deaths), toc19 (0), toc28 (2), toc1 (8), toc25 (7); P3 wipes 3.3-24.5%, median 5.7 |
| B | 0 / 0 of 10 | P3 in 10 (six after three submerges); 6.5-17.7%, median 9.8 |
| C | 0 / 0 of 10 | toc18 P1d 41.0% (side tanks dead 1:20, 1:48); P3 in 9 (three after three submerges); 4.1-23.9%, median 18.1 |

Window 61 (the same code): A 1/2, B 0/0, C 0/1; medians A 8, B 17, C 12%.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck (picked r7 strike walks, r8 the push's wave,
   r9 Q6, r11 Q7, r13 Q8, the last three on one-round waivers; still present).
   r13: the 4 s hold is not why the second wave lives (first contact to first
   pick 4.0-4.2 s in A and B, as under the first wave); its tanks die first.
   Window 62's C lost the first phase 3 wave too: dead inside 45 s 0 of 6
   two-submerge pulls (A 5 of 5, B 3 of 4), its side tank (the DK 4 times)
   dead first +8.8 to +20.9 s. Q9. Also open: side tanks' 120 s+ defensives
   spent under 50% in P1c and still cooling.
2. Three submerges, 15 of 30 (window 61 14, window 57 on r9's build 7): two
   builds of r11's code, so likely r11's earlier focus; P1b took 17-24% off him
   against the kills' 25-26%. Decides his health at the second phase 3 wave.
3. Main tank first in phase 3: 11 of 28 in window 61 (C's bear 6 of 10). C's
   bear, one class `tank` healer, healed 11.7k/s and absorbed 1.2k/s over phase
   3's first 40 s against CT, CU, CV's 13.4k and 2.2k (r12).
4. P1 collapses: toc18 (C, window 62) P1d at 41% after its DK side tank died
   at 1:20 under burrowers and the paladin to Impale at 1:48; toc22 (A, window
   61) in P1c.
5. Opener: a DPS dead to his melee at 0:10-0:16 (window 61 three, window 62
   toc27); he leaves the main tank at 0:11-0:13 for a melee bot. Not looked at.
6. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on a
   tank 18 to 35; picks the reader flags `before its tank` 186 to 432, 233 at
   5.8-8.5 yd (the core's run leeway) (r12).
7. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks`: 13 of 39
   in window 54, cast by the class node at relevance 91; likely a dip under 50%
   between logged rows, unproven.
8. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
9. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of
   0.389, not 3 (its on-frost share and `--p3waves` `unfrosted` likely
   undercount). Unfixed (r11).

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
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C, no
  change in A; kept.
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call, while
  in the core's melee range of its tank (`IsWithinMeleeRange`), not 2D 5 yd.
  Verdict r12: works in A, B and C (first phase 3 wave dead inside 45 s 12 of
  15, was 0 of 23; 3 kills); r13 (second build): A 5 of 5, B 3 of 4, C 0 of 6;
  costs in failures 2 and 6.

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
- r12: the bear main tank's phase 3 defensive order as its gap: CT and CU's
  bear also spent Survival Instincts and Frenzied Regeneration in phase 3's
  first 25 s and lived 104-142 s.
- r12: spent tank patches under the second phase 3 wave: every side kept a
  latched patch, `unfrosted` 0-1%.
- r13: the 4 s settle hold as the second phase 3 wave's gap: first contact to
  first pick a median 4.0-4.2 s in A and B, as under the first wave; its empty
  share is the walk-in inside an 8-25 s pre-death window and picks dropped at
  side tank deaths.
- r13: side tank defensives saved for the second phase 3 wave: CT, CU and CV's
  side tanks also met it with every long defensive cast in the 120 s before.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor. Q6 (2026-11-26): yes, built
r9. Q7 (2026-11-27): yes, built r11. Q8 (2026-11-28): yes, the stuck rule
waived for r13 only; answered r13, not a bug; the waiver has ended.

**Open questions.** Q9 (r13): leave phase 3 and take failure 2, phase 1's
damage on him? Recommended yes.

## Round 13 (build 0241babb6, window 62, stuck, Q8 answered)

**Data.** `window62-anub-arak.md` (30 valid pulls, r11's code again) and
`window61-anub-arak.md` (30, the same code), CT, CU, CV. `--p3waves` on all 63
(with this round's new line). Scratch scans over the 60 pools and the 3 kills:
per side first contact to first pick, the empty focus split by what began it
(before the first pick, a pick dropped from a living burrower, after its kill),
each drop's cause, the first tank death per phase 3 wave, side tank long
defensives round the second phase 3 wave, `anub.dps` by role per wave up to its
first tank death.

**Deaths.** 818 in 30 (887): burrower melee 576, his melee 95, Penetrating
Cold 75, Mandibles 24, Freezing Slash 17, Leeching Swarm 16, Impale 10, Shadow
Strike 4. 5 kills, all A: toc16 (2), toc19 (0), toc28 (2) clean, toc1 (8),
toc25 (7). 24 wipes in phase 3, toc18 C in P1d. Three submerges in 15 (14).

**Stop rules.** Not polished (A 3, B 0, C 0 clean of 10). Failure 1 stuck;
Q8's waiver covered this round's root cause and a fix if a bug.

**Previous fix.** r12 changed nothing. r11's (the first phase 3 wave) on its
second build, two-submerge pulls: dead inside 45 s A 5 of 5, B 3 of 4, C 0 of 6
(12 of 15 in window 61); C's side tank dead first under it +8.8 to +20.9 s in 4
(Toczaz, Tocgaz, Tockaz, Tcrdaz: the DK `az`), Tcrgaa (paladin) +11.5, main
toc6 +25.5. One build, no regression call.

**Q8: why the second phase 3 wave's focus sits empty.**

- The hold itself, first contact (a burrower of the wave in its tank's melee
  reach, the run leeway counted) to the focus first taking one, medians:
  window 62 wave 7 A 4.1, B 4.0, C 3.9 s, wave 8 A 4.2, B 4.1, C 0.5 (n 12);
  window 61 wave 7 4.0-4.1, wave 8 A 4.0, B 4.0, C 6.6. CT, CU, CV 8.2, 10.1
  (the 5 yd rule). The hold does not run long.
- Up to the wave's first tank death each side held a median 24.9 and 13.8 s
  (A, windows 62 and 61), 9.0 and 8.2 (B), 11.5 and 9.8 (C), its focus empty
  34-43%, 48-79%, 53-82%: segments before the first pick run a median
  5.9-6.6 s, the walk-in plus the hold, as under wave 7 (5.4-6.3).
- After the first tank death picks drop with each side tank's death: focus
  dropped from a living burrower within 1.5 s of its side tank dying A 26, B
  38, C 26 times (both windows); the rest (A 24, B 26, C 19) spread over
  non-tank victims, in-reach blips between snapshots, hold walks and ownership
  moves, none over 7 in a design. Before the death those drops fill 5-10% of
  the held time.
- DPS up to the first tank death match wave 7: ranged on burrowers A 65% (71),
  B 45% (66), C 60% (63), CT, CU, CV 40% (67).
- Classification: not a bug; the hold does what the doc says, as long as
  under the first wave.

**What kills the second wave's tanks.** First tank death a side tank's in 34
of 52 (main 11, none 7), a median 12-20 s after the landing. Every side tank
alive at the landing had cast each long defensive it used in the 120 s before
(A 34 of 36, B 28 of 30, C 30 of 30; CT, CU, CV 6 of 6); one cast under it A
14, B 2, C 5 (CT, CU, CV 3 of 6). His health at the landing, window 62
two-submerge pulls: 13.0-22.4%, median 19.0 (window 61 18.8; CT, CU, CV
9.4-15.4%). Review: that does not keep the tanks alive. Side tanks alive at
the landing died under it A 18 of 36, B 28 of 30, C 29 of 30 (both windows);
CT's and CU's none, CU's through the wave's whole 41.6 s at 15.4% (him dead
64 s after it landed), CV's both +23-26 s at 10.9%; three-submerge pulls met
it at a median 15.0-16.4% and lost 35 of 41 (two-submerge 40 of 55). His
health sets how long the tanks must last, not whether they die 12-20 s in.

**Change.** Reader: `--p3waves` adds per wave the empty share up to its first
tank death and per side the first contact to first pick (in `--summary`);
tests. Boss doc: Known gaps (the second phase 3 wave), What a trace answers.
No strategy code, no shared code.

**Q9 (stuck).** Q8 is answered: the hold isn't why the second phase 3 wave
lives. Its side tanks die 12-20 s after it lands with their long defensives
cooling, as the kills' were. The kills had him at 9.4-15.4% there against our
19%, set by phase 1: the bots take 17-24% off him in P1b against the kills'
25-26%, and a third submerge came in 15 of 30 (7 before r11). That gap does
not keep tanks alive, though: CU's side tanks lived through the whole wave at
15.4%, ours die under it at lower health too. Leave phase 3 and take failure 2
next round, the damage on him in phase 1? Recommended yes: it needs no stuck
waiver, closes a measured gap against the kills, shortens how long the tanks
must last under that wave and cuts the third submerges. The alternative,
another waiver to find why our side tanks die under that wave where CU's
lived, has a gap to aim at but no candidate cause yet: their long defensives
were as spent as the kills'.

**Next window should show.** Same code. `--p3waves`' new line in each summary:
first contact to first pick near 4 s under both waves.
