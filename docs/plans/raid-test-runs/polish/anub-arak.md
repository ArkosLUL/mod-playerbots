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
20-31 s) (r12). Max health matches the kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a tank dies, then the burrower
cascade, the swarm on top. Since r11 the first phase 3 wave dies like the kills'
(34-42 s); the side tanks die under the second (wave 8 in two-submerge pulls),
which outlives the pull in 12 of 15, its focus empty half its life, mostly with
held burrowers in reach short of the 4 s hold (`settling`); the main tank dies
first in 11 of 28 phase 3s (C's bear 6 of 10) (r12). Avoidance and hit size
match the user's tanks (r3); a burrower behind lands 0.6-0.7 hits a second
against 0.28 in front (r4).

**Compositions on 26ff1522a (window 61, 30 valid pulls, 3 kills).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 1 / 2 of 10 | kills toc4 (4 deaths), toc7 (12), both after three submerges; toc22 P1c 47.1%; P3 wipes 4.3-11.8%, median 8 |
| B | 0 / 0 of 10 | P3 in 10 (five after three submerges); 2.8-27.4%, median 17 |
| C | 0 / 1 of 10 | kill toc30 (9 deaths); P3 in 10 (four after three submerges); 4.6-30.3%, median 12 |

Window 57 (r9's build): 0 kills, medians A 9.6, B 15.7, C 16.0%.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck (picked r7 strike walks, r8 the push's wave,
   r9 Q6, r11 Q7 on a one-round waiver; still present: a side tank first of the
   tanks in 17 of 28 phase 3s). The second phase 3 wave outlives the pull, its
   focus empty 46-55% (`settling` 23-38, `walking` 13-19; the kill CU's 28-35%,
   dead in 42 s), cause of the long `settling` unproven (r12). Q8. Also open:
   side tanks' 120 s+ defensives spent under 50% in P1c and still cooling.
2. Three submerges, 14 of 30 (7 in window 57): no P1c push from a 53-59% start;
   P1b medians 20.2-20.9% off him (21.6-21.9 in window 57), likely r11's earlier
   focus; one build (r12). Two of the three kills came after three submerges.
3. Main tank first in phase 3: 11 of 28 (A 3, B 2, C 6; window 57 8 of 29). C's
   bear, one class `tank` healer, healed 11.7k/s and absorbed 1.2k/s over phase
   3's first 40 s against CT, CU, CV's 13.4k and 2.2k (r12).
4. P1c collapses: toc22 (A) wiped in P1c (its DK side tank dead to the spike in
   P2b); window 55's side tank dead at the phase 3 edge with four alive (r8).
5. Opener: a DPS dead to his melee at 0:12-0:16 in toc4, toc25, toc28 (window
   61); he leaves the main tank at 0:11-0:13 for a melee bot. Not looked at.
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
  15, was 0 of 23; 3 kills); costs in failures 2 and 6.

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

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor. Q6 (2026-11-26): yes, built
r9. Q7 (2026-11-27): yes, the stuck rule waived for r11 only, built r11; the
waiver has ended.

**Open questions.** Q8 (r12): waive the stuck rule for r13 to root-cause the
second phase 3 wave's empty focus and fix it if it is a bug? Recommended yes.

## Round 12 (build 26ff1522a, window 61, stuck)

**Data.** `window61-anub-arak.md` (30 valid pulls on r11's build) against
window 57 (`window57-anub-arak.md`, r9's build) and CT, CU, CV. `--phases`,
`--p3open`, `--burrowers`, `--dps`, `--tanks` on all 63; the new `--p3waves`
on the 60. Scratch scans: each phase 3 wave's DPS split and empty focus by
cause (now `--p3waves`), first phase 3 tank death by slot, tank damage, heals
and absorbs over phase 3's first 40 s.

**Deaths.** 887 in 30 (890): burrower melee 601 (616), his melee 105,
Penetrating Cold 67, Leeching Swarm 47, Mandibles 27, Impale 17, Freezing
Slash 16, Shadow Strike 6. 3 kills: toc4 A (4 deaths, clean), toc7 A (12),
toc30 C (9). 26 wipes in phase 3, toc22 A in P1c (DK side tank dead to the
spike in P2b, then wave 5). Three submerges in 14 (7). First phase 3 tank
death: a side tank in 17 of 28, the main tank in 11 (8 of 29).

**Stop rules.** Not polished (A 1, B 0, C 0 clean of 10). Stuck: phase 3 side
tank deaths picked r7, r8, r9 and r11 and still present; Q7's waiver covered
r11 only. No strategy change; Q8.

**Previous fix (r11), by its mechanic** (the first phase 3 wave; wave 7 in
two-submerge pulls).

- Its side's focus empty while the side tank held a burrower, median A 60 to
  36%, B 57 to 29%, C 58 to 38%; with a burrower the reader reads due while
  empty 14-28 to 0 points.
- Wave 7 dead inside 45 s in 12 of 15 (0 of 23), lives 34-42 s (49-69; CT, CU,
  CV 39-42); not in toc2 (B), toc3, toc27 (C).
- Over its life melee on him a median 58-65%, ranged 28-37% (74%, 47%).
- First phase 3 side tank death, median from phase 3: A +80 to +88, B +68 to
  +50, C +53 to +85 s; two-submerge pulls A +80 to +92, B +79 to +83, C +50 to
  +88. B's fall is its five three-submerge pulls (+14 to +77).
- Verdict: works in A, B and C; kept. Costs, one build (no regression call):
  three submerges 7 to 14, none with a P1c push, P1c starting at 53-59% (P1b
  median 20.2-20.9% off him, was 21.6-21.9); DPS pulls off a side tank within
  15 s 64 to 120 (healer pulls 355 to 421), never back on a tank 18 to 35;
  picks flagged `before its tank` 186 to 432 of about 1,900, 233 at 5.8-8.5 yd
  (inside the core's run leeway), 110 at 8.5-15.

**Failure: the second phase 3 wave (read under the stuck one).**

- In two-submerge pulls wave 8 outlived the pull in 12 of 15 (the rest died
  41-61 s in); the first side tank death came 10-31 s after its landing, him
  at 14-21% then (CT 9.4, CU 15.4, CV 10.9).
- `--p3waves`, second phase 3 wave, medians A, B, C: focus empty 50, 46, 55%
  (`settling` 26, 23, 38; `walking` 13, 19, 18; `unfrosted` and `due` 0); melee
  on him 80, 62, 70%, ranged 42, 48, 45% (first wave 74, 72, 65 and 28, 30,
  35). The kill CU's wave 8 sat empty 28-35% (settling 10-15), melee 45% and
  ranged 33% on him, and died in 42 s; the wipe CV's read like the pools
  (53-63%, settling 38-39), its main tank dead +15 s.
- Why `settling` lasts: unproven. Candidates: Expose Weakness (10 s) gone
  between waves, so the 6-stack call waits on fresh stacks; healer pulls and
  taunt swaps restarting the 4 s hold; a moving side tank.
- toc19 (A): the warrior died at wave 7 +39.7 s and rose on its Soulstone, on
  him again 0.5 s later (side 0's paladin held him 0.2 s, twice); side 1's DK
  never took him. In wave 8 its second burrower sat on a healer 7:07.5-7:21.0
  before the DK took it; side 1 empty 78% (walking 35, settling 43), the DK
  dead +26.1 s.
- Main tank over phase 3's first 40 s, medians A, B, C: taken 11.0, 12.6,
  12.3k/s, healed 10.8, 12.0, 11.7k/s, absorbed 0.8, 1.2, 1.2k/s (CT, CU, CV
  13.9, 13.4, 2.2). C's bear died first of the tanks in 6 of 10.
- Not classified: under the stuck failure, cause unproven.

**Change.** None to the strategy. Reader: new `--p3waves` (in `--summary`):
per heroic phase 3 wave its landing, his health then, its life and first
`leave`; DPS bot samples on him and on it by role over its life; per side the
empty focus share while its side tank held a burrower, by `left`, `walking`,
`settling`, `unfrosted`, `due` (a `leave` verdict, the core's melee range with
the run leeway, the 4 s hold, 6 stacks, the 25 s free time); tank deaths to
the next landing, main or side; tests. Boss doc: Known gaps (the second phase
3 wave, the phase 3 main tank), What a trace answers. No shared code.

**Q8 (stuck waiver).** The stuck rule bars more changes on phase 3 side tank
deaths. r11's waiver made the first phase 3 wave die like the kills' and
brought 3 kills; the side tanks now die under the second wave, which outlives
the pull in 12 of 15 two-submerge pulls while its side's focus sits empty half
its life, mostly with burrowers held in the tank's reach but short of the 4 s
hold (the kill CU's: under a third, dead in 42 s). Waive the stuck rule for
r13 to find why the hold runs long there and fix it if it is a bug (every
phase and difficulty, burrower files only, the same
with or without a real player)? Recommended yes: same mechanic as r11, one
wave later, and `--p3waves` now reads it per pull. The alternative is to leave
phase 3 and take failure 2 (three submerges, 14 of 30).

**Next window should show.** Same code, same failure; `--p3waves` in each
pull's summary. Three submerges back toward 7 of 30 or held at 14 tells
whether r11's phase 1 cost is real.
