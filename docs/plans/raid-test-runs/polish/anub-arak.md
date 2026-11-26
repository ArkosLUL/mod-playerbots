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
west exits. A side tank holding two reaches 9 Expose Weakness stacks (+225%
physical); at 9 stacks a landed hit is 15-19k on a bear, 13-15k on a DK, 11-14k
on a warrior, 9-13k on a paladin. Off Permafrost, after 30 s, a burrower under
80% submerges back to full. Heroic Shadow Strike (8 s cast, 40k) needs an
interrupter per cast. Phase 3: Leeching Swarm takes 30% of current health about
once a second from everyone (7-13k a tick on a healed side tank), so tanks live
on heals plus a chained defensive. The push (latched about 30 s before the last
submerge) leaves the wave landing at 5:36 on its side tanks into phase 3; the
next lands 45 s after it, so the later phase 3 starts the less time that wave
gets (r8). Max health matches the kills' (r6).

**What kills raids.** Up to window 50: side tanks under burrowers in phase 1.
Since r5 the raid reaches phase 3 and dies there: a side tank first in most
(25 of 29 wipes in window 55), under 2-4 burrowers, then the swarm cascade.
Since r8's read: the next phase 3 wave lands +15-36 s on 0-6 of the push's
wave, the side tank holding two taunts a third off a healer and dies within
20 s (45 of 51 such taunts). Avoidance and hit size match the user's tanks (r3);
a burrower behind lands 0.6-0.7 hits a second against 0.28 in front (r4).

**Compositions on 2676bc65a (window 55, 30 valid pulls).**

| Design | Clean / kills | Outcome (his lowest in wipes) |
|---|---|---|
| A | 1 / 1 of 10 | toc1 kill 3 deaths; P3 in 10 (toc4, toc10 after three submerges); 3.3-24.9% |
| B | 0 / 0 of 10 | P3 in 10 (toc2, toc5, toc14 after three submerges; toc29 lost both side tanks in P1c); 5.5-26.4% |
| C | 0 / 0 of 10 | P3 in 10 (toc18, toc21, toc24, toc27 lost the DK side tank in P1c); 2.8-26.5% |

**Open failures, ranked.**

1. Phase 3 side tank deaths (above). First phase 3 side tank death: A +44-108
   s, B +16-90 (warrior `aa` first in 6), C +25-56. Picked r7 (strike walks)
   and r8 (the push's wave under the next one; Q6). Still open beside it: side
   tanks' 120 s+ defensives spent under 50% in P1c and still cooling.
2. P1c collapses, 5 of 30 (4 in window 54): wave 5 of one side lives into wave
   6 because that side's melee have no stand on a focus 2.2-3.2 yd from its
   patch centre and stay on him (toc24 side 1 melee 0 s on burrowers 4:51-5:34;
   toc18 side 1, toc29 side 0 the same). Not looked at deeper.
3. Three submerges, 5 of 30 (P1b 17.7-19.9% off him).
4. Main tank first in phase 3: A's warrior toc7 +126, toc13 +93, toc28 +79; B's
   bear toc5 +48 (three submerges).
5. Opener: a DPS dead to his melee at 0:15-0:18 in toc12, toc21, toc22 (2),
   toc29; he leaves the main tank at 0:11-0:13 for a melee bot, re-taunted
   (toc12 Growl 0:11.1, back on the rogue at 0:13.1). Not looked at.
6. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks`: 13 of 39
   in window 54, cast by the class node at relevance 91; likely a dip under 50%
   between logged rows, unproven.
7. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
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
  Verdict r8: works in B (open job tank walks 72 of 78 to 1, B's first phase 3
  side tank death median +36 to +51 s); A and C unchanged.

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
- r8: the refactor as a regression: deaths, focus pick delays, burrower lives
  and DPS shares per phase match window 54.
- r8: the push's wave killed slower than in the kills: its last died +24-51 s
  against +31-57; melee spent about half the opener on him there too.
- r8: capping a side tank's class taunt at two: the third is on a healer (36 of
  51), and the plan keeps burrowers off healers.
- r8: re-asking Q4: C's tanks got about 32k/s of heals in phase 3's first 30 s
  (A 30.5k, B 33.4k; `cold` healers cover them).
- r8: re-asking Q5: healers walked for 34 phase 3 strikes in 30 pulls (median
  9 yd; window 54 26), not seen in a death.

**User answers in force.** The boss doc's user calls (east tank pair in heroic,
DPS split by side, the push, keep killing phase 3 waves, battle res as is, focus
once the side tank carries 6+ stacks, heroic tank jobs by class). r1's defensive
keep from the pull (kept 2026-11-25). Q1: polish with 4 healers, no fifth.
Q2 (2026-11-25): built r5; one code path with or without a real player, a human
tank keeps the flag's job. Q3 (2026-11-25): no re-issued hold walk. Q4 and Q5
(2026-11-26): dropped as overtaken by the refactor.

**Open questions.**

- Q6 (r8, not built): melee and the push's wave in phase 3. Phase 3 begins
  11-27 s after that wave lands, so the next lands +15-36 s with 0-6 of it alive
  (the kills: +33-45 s, 0-1), and the side tank holding two then takes a third
  off a healer and dies. Melee spend about half the opener on him (`berserk`,
  `boss`). Choice: keep, or have heroic phase 3 melee bots take their side's
  burrower left from phase 1 over the berserk pace and him while one with a
  stand lives. Recommendation: take it; it cuts that wave's life by about a
  quarter, so it is dead before the landing in about half the pulls instead of
  5 of 24, at about 0.8M (2%) more left on him at the landing.

## Round 8 (build 2676bc65a, window 55)

**Data.** `window55-anub-arak.md`: 30 valid pulls, one per pool, the first build
after the boss folder refactor. Read `--phases`, `--tanks`, `--burrowers`,
`--swarm`, `--dps`, `--healers` on all 30 and on CT, CU, CV; window 54's 30 on
`--phases`, `--dps`, `--burrowers` for the refactor check; scratch scans of
phase 3 taunts, heals onto tanks by duty, `anub.dps` in the opener, strike walks
by role, his opener targets; the new `--p3open` on all 33.

**Deaths.** 940 in 30: burrower melee 693, Anub'arak melee 121, Penetrating
Cold 56, Leeching Swarm 37, Freezing Slash 19, Mandibles 5, Shadow Strike 4,
Impale 4, Hand of Sacrifice 1. Every wipe ended in phase 3, five after three
submerges (toc2, toc4, toc5, toc10, toc14). First phase 3 side tank death: A
`am` toc4 +60, toc10 +81, toc16 +44, toc19 +86, toc25 +64, `aa` toc13 +96, toc28
+108 (A's warrior on him first in toc7, toc13, toc28); B `aa` toc2 +50, toc8 +35,
toc11 +46, toc20 +90, toc23 +53, toc26 +16, `az` toc14 +70, toc17 +56; C `az`
toc3 +54, toc9 +35, toc12 +53, toc15 +25, toc30 +32, `aa` toc6 +56. Side tank
deaths in P1c: C `az` toc18, toc21, toc24, toc27; B toc29 both.

**Stop rules.** Not polished (A 1, B 0, C 0 of 10). Not stuck: phase 3 side
tank deaths picked in r7 and r8.

**Previous fix (r7), by its mechanic.** `--burrowers` strike walks of job tanks:
`open` 1 (Toctai, a melee bot holding him after the main tank died) against 72
of 78; `own` 6 (2.6-13.8 yd, 1 burrower under after). Shadow Strike deaths 4.
First phase 3 side tank death in B median +36 to +51 s; A and C about the same.
Verdict: works in B, no change in A and C.

**Failure and cause: the next phase 3 wave lands on the push's wave.**

- `--p3open`: the push latched at 36-44%, so phase 3 began 11-27 s after the
  5:36 wave; the timer runs on, so the next landed +15-36 s (two-submerge
  pulls) with 1-6 of the old wave alive in 19 of 24 (toc8: dead +20.2, +22.2,
  +30.4, +38.2, landing +20.2). CT, CU, CV latched at 30-36%, began 0-12 s after
  it, landing +33-45 s with 0-1 alive. The wave died no slower here (last
  +24-51 s against +31-57); melee spent about half the opener on him in both
  (toc8 `berserk` 81 of 161 melee seconds, CT `boss` 150 of 259, CU 72%).
- The new burrowers open on healers. A side tank holding two then taunts a
  third off one: 51 such taunts with the other side tank alive (36 off a
  healer), the taunter dead within 20 s after 45 (CT, CV: 2, both lived). toc8
  Toccaa (warrior): its two landed 21k in 14 s to 6:30; Taunt at 6:24-6:30
  (Vigilance resets it) put three on, 19-32k a second, dead 6:36.2, 14.9 s
  after the landing. The first side tank death came 6-30 s after the landing
  in 12 pulls with leftovers alive, 22-78 s with none (toc1, the kill, none).
- Classification: plan change. The push leaving that wave, the berserk pace
  and taking a third off a healer are all the plan; a faster kill of that
  wave is a target order: Q6.
- Failure 2 read on the way: toc24 side 1's wave 5 (#291, #292) sat 2.4-3.2 yd
  from its patch centre with no melee stand, side 1 melee 0 s on burrowers
  4:51-5:34 (on him), the wave lived into wave 6 and Toctaz died under four at
  5:45.9; toc18 side 1 and toc29 side 0 the same.

**Change.** No strategy change. Reader: new `--p3open`, in `--summary`: the
next wave's landing, the push's wave's health at phase 3 and deaths, those
alive at the landing, `anub.dps` seconds until they died or the landing, side
tank taunts onto a third with the other side tank alive and the tank's death
within 20 s, the first side tank death against the landing; tests. Boss doc:
Known gaps, What a trace answers. No shared code.

**Next window should show.** Phase 3 as in window 55 (no strategy change);
`--p3open` in each pull's summary. With Q6 built: melee `burrower` seconds in
the opener up from about half, the push's wave dead before the landing in
about half the pulls, fewer taunts onto a third.
