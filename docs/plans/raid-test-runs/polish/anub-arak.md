# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--healers`, `--dps`, `--p1budget`, `--phases`, `--swarm`, `--p3open`,
`--p3waves`, `--threat`, `--pull`; its `--summary` is the banner, `--p3open`
and `--p3waves`), tests in `tools/botobs/tests/test_anub_arak.py`. Older
rounds: `history/anub-arak.md`.

## State

**Core sync (2026-11-28, core `36aa5ea3b`; every window below ran on the
core before it).** These State facts no longer hold: he submerges 80 s
after the engage but 74.5 s after each emerge, for 66.3 s; waves come 11 s
and 56 s into the first phase 1, 5 s and 50 s into later ones, so the late
wave (Q10) lands 24-24.5 s before the submerge; a burrower off Permafrost
under 80% submerges from 1.6 s after its spawn or emerge, not 30 s, so the
strategy dropped the 25 s free time; Shadow Strike is one burrower at a
time, 30 s after the pull and every 30.5 s, from him; Penetrating Cold
runs through phase 2; the sphere homes moved (heroic's east pair is now
homes 0 and 5); a bot-only raid must send his chamber areatrigger 5475
itself before he can be pulled. See the boss doc.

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
healer). `aa` is every roster's lowest guid. The pools are all Alliance. The
user's raid (all bots but Deathsong, a human DK DPS; Horde) killed 25H: kills CT
`649_1_anub-arak_1794829976` and CU `649_2_anub-arak_1794938939`, wipe CV
`649_1_anub-arak_1795027085`; bear Ecoterrorist on him, side tanks Bulwark
(paladin) and Felesta (DK), A's healers. A re-pull (r2) matches a first pull
but for healer mana (82-98% mean).

**Fight model.** He submerges 80 s after the engage and after each emerge, for
62 s; phase 3 starts at 30%, which needs about 23% off him per phase 1 to come
with two submerges, and the raid must then kill him before the 10 min Berserk.
From a P1c start over 55% the push never latched and a third submerge came;
52-55% went either way (r12). The push's latch estimate matches the real time
to 30% (r14). Heroic burrower waves (4, level 83, 753k each, 2 per side tank)
come 5 s and 50 s into each phase 1, then every 45 s in phase 3 on the same
timer, from the west exits. A burrower's combat reach is 3: it chases to 5.0 yd
of a player and swings from up to 5.83 (2.66 more while both run) (r11). A side
tank holding two reaches 9 Expose Weakness stacks (+225% physical, 10 s); at 9
stacks a landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k on a warrior,
9-13k on a paladin. Off Permafrost, after 30 s, a burrower under 80% submerges
back to full. Heroic Shadow Strike (8 s cast, 40k) needs an interrupter per
cast. Phase 3: Leeching Swarm takes 30% of current health about once a second
from everyone (7-13k a tick on a healed side tank), so tanks live on heals plus
a chained defensive. The push's wave lands at 5:36 on its side tanks into phase
3; the next lands 45 s after it, so the later phase 3 starts the less time that
wave gets (r8). Each phase 3 wave must die inside the 45 s: the kills' first
one lived 39-42 s (r10). The second phase 3 wave lands with him at a median 19%
(13.0-22.4, two-submerge pulls; CT, CU, CV 9.4-15.4%) on side tanks whose long
defensives all went in the 120 s before, as the kills' did (r13). Max health
matches the kills' (r6).

**Phase 1 budget (r14).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`; the rest a median
0.03M a P1b). Per P1b the pools' burrowers (4.4-4.8M) and scarabs (0.8-0.9M)
match CT, CU, CV's (4.5-5.0M, 0.8-1.2M); the raid's damage doesn't: pools
12.8-13.0M, kills 14.8-15.0M, of which Deathsong 1.1-1.3M nearly all on him,
plus Horde racials (Blood Fury 10-11 a phase 1). The late wave (waves 2, 4, 6,
landing 30 s before the submerge) takes a median 1.6M while he is up; each
million of it costs him 2.8-3.2%, and the submerge kills what is left
(0.5-3.0M seen) with no fewer scarabs taken and nothing carried on.

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a tank dies, then the burrower
cascade, the swarm on top. Since r11 the first phase 3 wave mostly dies like the
kills' (34-42 s); the tanks die under the second, which outlives the pull: its
first tank death a side tank's in 34 of 52 (main 11, none 7), a median 12-20 s
after the landing (r13). His health there is not the cause: side tanks alive at
its landing die under it A 18 of 36, B 28 of 30, C 29 of 30, CT's and CU's none
(r13 review). A third submerge (19 of 30 in window 63) leaves phase 3 too
little time: A's five closest wipes died to the Berserk at 0.9-3.0% (r14).
Avoidance and hit size match the user's tanks (r3); a burrower behind lands
0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on e976e0bd8 (window 63, r11's code, 30 valid pulls, 0 kills).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 0 / 0 of 10 | three submerges 8 (Berserk wipes toc10 0.9%, toc4 2.0, toc1 2.2, toc25 2.7, toc13 3.0); P3 wipes 0.9-29.9%, median 4.6 |
| B | 0 / 0 of 10 | three submerges 8; 6.7-40.8%, median 14.0 |
| C | 0 / 0 of 10 | toc18 P1 71.8% at 2:18 (tank dead 0:34, 1:02); three submerges 3; P3 2.5-28.0%, median 10.0 |

Window 62 (the same code): A 3/5 clean/kills, B 0/0, C 0/0, three submerges
15; window 61: A 1/2, B 0/0, C 0/1, 14.

**Open failures, ranked.**

1. Phase 1 damage (Q9: picked r14): three submerges 19 of 30 (window 62 15,
   61 14; 7 on r9's build), ending P1c at a median 36-37%. Not a bug (r14): the
   budget matches the kills' but for raw damage. Q10.
2. Phase 3 side tank deaths: stuck (picked r7 strike walks, r8 the push's wave,
   r9 Q6, r11 Q7, r13 Q8, the last three on one-round waivers; still present).
   The 4 s hold is not why the second wave lives (r13). Also open: side tanks'
   120 s+ defensives spent under 50% in P1c and still cooling.
3. Main tank first in phase 3: 11 of 28 in window 61 (C's bear 6 of 10). C's
   bear, one class `tank` healer, healed 11.7k/s and absorbed 1.2k/s over phase
   3's first 40 s against CT, CU, CV's 13.4k and 2.2k (r12).
4. P1 collapses: toc18 (C) in windows 62 (P1d 41%, DK side tank dead 1:20) and
   63 (P1 at 2:18, a tank dead 0:34 and 1:02 to burrowers); toc22 (A, window
   61) in P1c.
5. Opener: a DPS dead to his melee at 0:10-0:16 (window 63 six in toc22,
   toc27, toc3 two, toc4, toc10); he leaves the main tank at 0:11-0:13 for a
   melee bot. Not looked at.
6. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on a
   tank 18 to 35; picks the reader flags `before its tank` 186 to 432, 233 at
   5.8-8.5 yd (the core's run leeway) (r12); 0.3M more of wave 4 taken before
   the submerge (r14).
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
  15, was 0 of 23); r13: A 5 of 5, B 3 of 4, C 0 of 6; r14 (window 63): A 1 of
  2, B 1 of 2, C 4 of 6; costs in failures 1 and 6.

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
  first pick a median 4.0-4.2 s in A and B, as under the first wave.
- r13: side tank defensives saved for the second phase 3 wave: CT, CU and CV's
  side tanks also met it with every long defensive cast in the 120 s before.
- r14: the push's 0.75 margin as too timid: latched pushes' seconds needed
  matched the real time to 30% (10 to 11, 14 to 11-16, 20 to 18, 23 to 17, 25
  to 23, 26 to 22, 27 to 28; both at 28 s failed).
- r14: phase 1 throughput as a strategy bug: P1b's burrower and scarab budgets
  match the kills', DPS idle 1-4% and melee moving 18-23% (kills 18%); the
  pools' per-class damage sits 5-15% under the kills' bots in P1b.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per
composition on one build, whatever the deaths. The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class, Heroism waits
for phase 3). r1's defensive keep from the pull (kept 2026-11-25). Q1: polish
with 4 healers, no fifth. Q2 (2026-11-25): built r5; one code path with or
without a real player, a human tank keeps the flag's job. Q3 (2026-11-25): no
re-issued hold walk. Q4 and Q5 (2026-11-26): dropped as overtaken by the
refactor. Q6 (2026-11-26): yes, built r9. Q7 (2026-11-27): yes, built r11. Q8
(2026-11-28): answered r13, not a bug; its waiver has ended. Q9 (2026-11-28):
yes, leave phase 3 and work phase 1's damage on him; a new failure needs no
stuck waiver.

**Open questions.** Q10 (r14): leave each phase 1's late wave to its side tanks
until he submerges? Recommended yes.

## Round 14 (build e976e0bd8, window 63, question only)

**Data.** `window63-anub-arak.md` (30 valid pulls, r11's code a third time),
`window62-anub-arak.md` and `window61` (the same code), `window57` (r9's
build) and CT, CU, CV: 123 traces. The new `--p1budget` on all; `--dps`,
`--phases`, `--burrowers` on samples, `--p3waves` on windows 62 and 63.
Scratch scans: damage dealt per role, class and phase; burrower and scarab
health taken per phase and wave; burst auras per phase; the push's estimate
against the real time to 30%.

**Shared change.** `e976e0bd8` switched `BossStateGateOpen` to fight-only; ToC
runs on `ToCGate` (`ToCEncounterGate.h:56`, no between-pulls member) and no ToC
definition has a `BetweenPulls` item or `OnFightEnd`, so `ItemOpen` is
`gate.open` and `NoteFightEnd` never runs for Anub'arak. Untouched; the drop is
more three-submerge pulls (A 8, was 5).

**Deaths.** 969 in 30 (818): burrower melee 660, his melee 112, Leeching
Swarm 74 (toc10 20 at the Berserk), Penetrating Cold 56, Mandibles 33, Impale
17, Freezing Slash 13, Shadow Strike 3, scarab 1. No kills; toc18 C wiped in
P1 at 2:18; three submerges in 19, five of A's dead to the Berserk at 0.9-3.0%.

**Stop rules.** Not polished (0 clean). Failure 1 is new (Q9), so not stuck.

**Previous fix.** r13 changed no strategy code. `--p3waves`' first contact to
first pick, two-submerge pulls, wave 1 and 2 of phase 3: A 0.1 / 3.0 s (n 4
each), B 5.8 / 7.8, C 4.0 / 4.3; near 4 s where samples allow. r11 on its
third build: first phase 3 wave dead inside 45 s A 1 of 2, B 1 of 2, C 4 of 6.

**Failure: phase 1 damage (Q9).**

- His loss, medians per design, P1 / P1b: window 63 A 24.2 / 19.1, B 24.9 /
  19.4, C 27.4 / 22.5; window 62 25.6-26.7 / 20.0-20.1; window 57 (r9) 24.8-27.1
  / 21.6-21.9; CT, CU, CV 27.3-31.4 / 25.0-26.1.
- `--p1budget`, P1b medians, windows 57, 61, 62, 63: raid 13.03, 12.91, 12.75,
  12.87M; burrowers 4.44, 4.74, 4.83, 4.73M; scarabs 0.80-0.86M; him 7.69,
  7.28, 7.10, 6.99M; rest -0.02 to 0.09M (median 0.03). CT, CU, CV: raid
  14.76, 14.98, 14.91M (Deathsong 1.25, 1.23, 1.14M, 95-96% on him), burrowers
  4.46-5.04M, scarabs 0.82-1.22M.
- Same throughput, more late wave (scratch scan, deaths' last health left
  out): wave 4 taken in P1b 1.39M (r9) against 1.65-1.73M on r11; P1b's loss
  falls 2.76% per M of it (119 pulls, r -0.50;
  wave 2 in P1 3.22%, r -0.52). Per M taken while he is up the submerge takes
  1.02 (wave 2) and 0.92 (wave 4) M less of it (r -0.81, -0.82), scarabs in the
  submerge +0.08 / -0.04 and in the next phase 1 -0.06 / +0.03 M, nothing of
  the wave carried on, the next phase 1's loss rate unchanged. Seen range while
  up 0.5-2.5M, in the submerge up to 3.0M.
- Raw damage: P1 per DPS slot (median of 20 pulls per design) totals 163-167k/s
  for 18 bots, the kills' 17 bots 164k/s; P1b 150-157 against 160, the pools'
  rogues, enhancement, hunters and casters 5-15% under. Melee moving P1b 18-23%
  (kills 18%), ranged 3-6% (4%), idle 1-4%. No Blood Fury or Berserking in
  the pools (kills 10-11 and 3 a phase 1).
- The three-submerge pulls end P1c at 31.5-44.1% (median 36-37): 6-7% short,
  Deathsong's two phase 1s' worth.
- Classification: not a bug. The strategy plays phase 1's adds like the kills;
  the gap is the pools' raw damage. The one lever is when the late wave dies, a
  kill-order change: Q10.

**Change.** Reader: `--p1budget` (not in `--summary`), tests. Boss doc: DPS
row 4's reason, Known gaps (third submerges), What a trace answers. No
strategy code, no shared code.

**Q10.** In every phase 1 the wave landing 30 s before he submerges (waves 2,
4, 6) is killed while he is up as soon as it settles. Its burrowers soak a
median 1.6M of the raid's damage then, which would have gone on him: 2.8-3.2%
of his health per million. Whatever is left of that wave when he goes down dies
in the submerge, which already takes 0.5-3.0M of it with no scarabs left over
and nothing carried into the next phase 1. Should the DPS leave that wave to its
side tanks while he is up (no focus, `left` or other-side pick; still killed if
its side loses its side tank) and kill it once he submerges? Every difficulty;
in P1c it only changes pulls where the push doesn't latch, since the push
already leaves that wave. Recommended yes: up to about 4.5% more off him in each
of P1 and P1b, against the 6-7% the three-submerge pulls miss by, and A lost
five to the Berserk at 0.9-3.0%. The cost: each side tank holds two untouched
burrowers about 30 s longer and into the submerge, with 9 Expose Weakness stacks
and Shadow Strikes from 30 s on; and the submerge may not absorb a whole wave
plus scarabs every time. The alternative is to accept the pools' raw damage gap
and go back to phase 3, which needs a stuck waiver.

**Next window should show.** Same code. Three submerges stay at 14-19 of 30 and
`--p1budget` keeps the late wave at about 1.6M while he is up.
