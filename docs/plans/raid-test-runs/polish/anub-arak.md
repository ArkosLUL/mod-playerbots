# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--frenzy`, `--healers`, `--dps`, `--p1budget`, `--phases`, `--swarm`,
`--p3open`, `--p3waves`, `--threat`, `--spike`, `--pull`; its `--summary` is the
banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window pulls each pool
`toc1`-`toc30` once (design by (n-1) mod 3, ten per design); a trace's instance
id is not its pool, map them through the report's pulls table. Names end in a
role slot: tanks `aa` (DC's main tank flag and its aggro start target: paladin
A and C, warrior B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK,
A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by class
(r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` + `am`, B
`aa` + `az`, C `aa` + `az`. Healers by guid: A `ab` holy paladin, disc, resto
shaman, resto druid; B `ac` holy paladin, disc, resto shaman, holy priest; C
`ac` disc, `ad` resto shaman, holy priest, resto druid (one class `tank`
healer). `aa` is every roster's lowest guid. The pools are all Alliance. The
user's raid (all bots but Deathsong, a human DK DPS; Horde) killed 25H on the
old core: kills CT `649_1_anub-arak_1794829976` and CU
`649_2_anub-arak_1794938939`, wipe CV `649_1_anub-arak_1795027085`; bear
Ecoterrorist on him, side tanks Bulwark (paladin) and Felesta (DK).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min. Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 11 s
and 56 s into the first phase 1, 5 s and 50 s into later ones, then every 45 s
in phase 3 on the same timer (5:37.5, 6:22.5, 7:07.5 ...), so the late wave (2,
4, 6) lands 24-24.5 s before the submerge. A phase 1 takes no scarabs; a
submerge 1.1-3.6M of them. A burrower off Permafrost under 80% casts Submerge
(67322, 2 s, interruptible) and heals to full; an interrupted one waits 16 s.
Shadow Strike (8 s cast, 40k, an interrupter per cast) is one burrower at a
time, 30 s after the pull and every 30.5 s. Penetrating Cold runs through phase
2. A burrower chases to 5.0 yd and swings from up to 5.83 (r11); a side tank
holding two reaches 9 Expose Weakness stacks, a landed hit then 15-19k on a
bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on a paladin (r3, matching the
user's tanks). **Spider Frenzy doubles a burrower's attack speed per other
burrower within 12 yd (r17)**: landed-hit gaps on a tank 2.42 / 1.27 / 0.65 /
0.32 s with 0 / 1 / 2 / 3 near (windows 65 and 66 alike), so three on one tank
take 3 times a held pair's swings, four 8 times. Phase 3: Leeching Swarm takes
30% of current health about once a second, tanks live on heals plus a chained
defensive; each phase 3 wave must die inside its 45 s (r10). In the submerge
melee deal ~20k/s, nearly all on scarabs, ranged ~50k/s (toc5 P1 66k and 91k).
Old core figures below are marked so.

**Phase 1 budget (r14-r17).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 66 (r16's leave): he loses P1 30.4 / 29.4 / 31.6% (A / B / C medians;
window 65 27.2-27.6) and P1b 25.1 / 22.0 / 25.7 (22.1-23.2); the late wave takes
0.10-0.72M while he is up (0.49-1.68). Old core: raid 12.8-13.0M a P1b against
CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M).

**What kills raids.** Window 66: 26 wipes, 4 before phase 3 (toc5, toc26,
toc23 B, side tanks dead in P2b; toc10 A, three submerges), 22 in phase 3,
where a side tank dies under wave 7 or 8 and the rest follow within 1-6 s: the
other side tank takes the dead one's pair, four in one frenzy (P3 tank deaths
with an attacker carrying 2+ burrowers near in the 10 s before: 66 of 135). 16
of the 26 wipes lost no side tank before phase 3. Phase 3 started at a
two-submerge median 5:39 (window 65 5:48); the 4 kills at 5:34.6-5:37.8, and of
the 12 pulls starting by 5:37.8 4 killed, of the 14 later none (raid damage
confounds it).

**Compositions on 8b01793b7 (window 66, r16's code, 30 valid pulls, kills A 2,
B 1, C 1).**

| Design | Clean / kills | Outcome (his health at the wipe) |
|---|---|---|
| A | 2 / 2 of 10 (toc19 4 deaths, toc22 5) | three submerges toc10 38.7%; P3 wipes 1.3-16.7%, median 9.0 |
| B | 0 / 1 (toc11 22) | pre-P3 toc5 44.5%, toc26 41.4%, toc23 35.8%; P3 3.8-27.9%, median 9.1 |
| C | 0 / 1 (toc15 7) | P3 wipes 4.0-27.4%, median 14.7 |

Window 65 A 2/3, B 0/0, C 0/0 clean/kills; window 64 A 1/2, B 1/1, C 0/0.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck and left by Q9 (picked r7, r8, r9, r11,
   r13). Its cascade is the four-in-one frenzy (r17).
2. Side tanks lost before phase 3 (picked r17): window 66 11 of 30 (window 65
   10), 7 first in a submerge (3), all under the late wave: four-in-one after
   a mark or a death (toc7, toc26, toc5), holds 8 yd apart (toc24), a 9-stack
   pair on a dodge (toc18, toc19), three on one (toc27); 3 in P1b beside a w2
   leftover. Q11 asks about the four-in-one; r17 fixes the holds.
3. Burrowers submerging back to full off Permafrost (r17): window 66 81 in
   phase 3 (26.3M given back), 27 in P2b (10.4M), 24 in P1c (9.0M); late wave
   w4 39 (window 65 26). Q12.
4. Opener: DPS dead to his melee in the first 35 s (window 64 toc10 three,
   window 63 six; windows 65-66 none). Not looked at.
5. Main tank first in phase 3 (old core 11 of 28; C's bear 6 of 10); C's one
   class `tank` healer healed 11.7k/s against CT, CU, CV's 13.4k (r12).
6. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, `before its tank` picks 186 to 432 (r12).
7. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks` (13 of 39,
   window 54), likely a dip under 50% between rows, unproven.
8. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
9. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
   not 3 (`--p3waves` `unfrosted` likely undercounts). Unfixed (r11).

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`. Verdict r2: works.
- r3: the hold walk backs up facing its burrowers while all are on Permafrost
  (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works.
- r6: heroic main tank keeps its 120 s+ defensives at 50%+ until `Swarm`, and in
  `Swarm` while one of its own runs; tanks with a job never snare-taunt.
  Verdict r7: works in A and B, partly in C.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
  Verdict r8: works in B; A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C; kept.
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call, while
  in the core's melee range of its tank. Verdict r12: works; since mixed.
- r15: the druid main tank stays in bear form all fight but for its own battle
  res. Verdict r16: works.
- r16 (Q10): each phase 1's late wave is left to its side tanks while both are
  usable (`anub.lateleft`) and dies in the submerge. Verdict r17: works as
  predicted in A and C (P1 +3%, P1b +2.5%, three submerges 1 of 30, phase 3
  9 s earlier), B's P1b flat; costs 11 s more at 5+ stacks per late wave and 7
  side tanks first dead in a submerge (3). Kept.
- r17: side holds turn apart until the two holds stand 14 yd apart (was the
  burrowers 4 yd in), for patches under 28 yd apart, toward R's side (was his,
  which flipped as he crossed the patch line). Verdict due window 67.

**Ideas rejected.**

- r2: a bear side tank held in Dire Bear Form between waves (shifts back late).
- r1/r3/r6: bigger hits on the test side tanks: hit sizes and max health match
  the kills'.
- r3: backing up on the walk to the centre; r4: the rim crawl.
- r6: phase 3 healer throughput (first 40 s match the kills); blocking every
  tank button in the swarm chain.
- r7: phase 3 DPS split (matches CT's); r8: the refactor as a regression.
- r8: capping a side tank's class taunt at two; re-asking Q4 and Q5.
- r9: melee onto a leftover no focus takes.
- r10: leaving phase 3 waves to the side tanks before his last 10 s.
- r12: the bear main tank's phase 3 defensive order; spent tank patches under
  the second phase 3 wave.
- r13: the 4 s settle hold as the second wave's gap; defensives saved for it.
- r14: the push's 0.75 margin; phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low (r16's lever):
  the side tanks die in the submerge, not while he is up (toc5 Tocvaa 100% 6 s
  before its death).

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3). r1's defensive keep from the pull.
Q1: polish with 4 healers. Q2: built r5; one code path with or without a real
player, a human tank keeps the flag's job. Q3: no re-issued hold walk. Q4, Q5:
dropped. Q6: built r9. Q7: built r11. Q8: answered r13, its waiver ended. Q9
(2026-11-28): leave phase 3 and work phase 1's damage on him; a new failure
needs no stuck waiver. Q10 (2026-11-28): built r16.

**Open questions.** Q11 (the four-in-one in the submerge) and Q12 (interrupt a
burrower's Submerge), round 17.

## Round 17 (build 8b01793b7, window 66, changed)

**Data.** `window66-anub-arak.md` (30 valid pulls, r16's code). `--phases`,
`--p1budget`, `--tanks`, `--burrowers`, `--spike`, `--spheres`, `--threat`,
`--dps`, `--p3waves`, `--p3open` and the new `--frenzy` on all 30;
`--burrowers`, `--tanks`, `--phases`, `--spike` on window 65's 30;
`postmortem.py` on all 30.
Scratch scans, folded into `--frenzy`: hit gaps by burrowers near, side tank
spacing against cross-side frenzy, frenzy per tank death.

**Deaths.** 875 in 30: burrower melee 574, his melee 131, Penetrating Cold 75,
Leeching Swarm 36, Shadow Strike 25, Mandibles 14, Impale 10, Freezing Slash
10. Kills toc19, toc22 (A, 4 and 5), toc11 (B, 22), toc15 (C, 7). Wipes before
phase 3: toc5, toc26, toc23 (B), toc10 (A, three submerges); 22 in phase 3.

**Stop rules.** Not polished (kills A 2, B 1, C 1). Not stuck: side tanks lost
before phase 3 is a new pick.

**Previous fix (r16, Q10).** The leave held: `left` 23.9-24.9 s and focus 0.0 s
in 59 of 60 late waves (toc23 w4 14.8 s, its side tank dead). Taken while he
was up: w2 0.10-0.61M (0.49-1.68), w4 0.06-0.72 (0.58-1.47). His loss, medians A
/ B / C: P1 30.4 / 29.4 / 31.6% (27.2-27.6), P1b 25.1 / 22.0 / 25.7
(22.1-23.2); B's P1b sits low in its pulls with a dead side tank or a w2
leftover (toc14 18.4, toc23 19.3). Three submerges 1 (toc10; 3). Phase 3 at a
two-submerge median 5:39.2 / 5:36.2 / 5:38.5 (5:48), 9 s, not the predicted
15-20. Costs: Expose Weakness 5+ seconds per late wave on a side tank w2 51.7 s
(40.3), w4 46.5 (35.8); late burrowers into the next phase 1, w2 7 of 30 (3),
w4 13 (11); late wave self-submerges w2 15 (9), w4 39 (26); side tanks first
dead in a submerge 7 (3), pulls losing one before phase 3 11 (10). Verdict:
works, kept; B paid for it in P2b.

**Failure: side tanks lost in the submerge under the late wave.**

- First deaths: P2b toc5 3:53.6, toc26 3:53.1, toc7 3:53.2, toc19 3:55.3, toc18
  3:53.0; P2 toc27 1:51.3, toc24 1:36.5. The second submerge's first mark lands
  at +6.6 s (3:47.6).
- `--frenzy` per death, the most burrowers near one on it over the 10 s before:
  3 in toc5, toc26, toc7, toc24, toc23 (one side tank left), 2 in toc27, 1 in
  toc18, toc19 (a 9-stack pair, 129-154k in 10 s, on `anubarak avoid spike` or
  `reach melee`). All submerge tank deaths: 15 of 20 with 2+ near.
- Four-in-one: a side tank marked at 3:47.6 (toc7 Tocbaa, toc26 Tcrcaz) hands
  its pair to the other (`anub.bside`, a marked side tank's go to the other),
  which taunts one at once (toc7 Dark Command, toc26 Taunt, `--burrowers` 3+ on
  one side tank) and dies 5.6 and 5.1 s after the mark; toc5 Tocvaz took four
  by two Righteous Defense when Tocvaa died and lasted 3.1 s. In window 65,
  the late wave partly down, the other side tank outlived 4 of 5 such marks.
- Holds: `GetAnubarakSideTankHold` (`AnubarakSideTanks.cpp:321`) faces both
  rims at the anchor, the spots' midpoint, and `SideHoldDirs`
  (`AnubarakPursuit.h:598`) turned them only while the burrowers 4 yd in on the
  rim line stood under 14 yd apart, patches under 22 yd. Burrowers stand 3 yd
  off their tank on any side (own offset toward the other tank median -2.9 yd,
  p90 -0.1). `--frenzy` over window 66, a burrower within 7 yd of each side
  tank: one of each side's within 12 yd of the other's 72 of 88 samples under
  8 yd apart, 154 of 1,353 at 8-10, 36 of 1,452 at 10-12, 8 of 1,164 at 12-14,
  5 of 20,663 past 14 (window 65 8%, 4%, 0.2%). toc24 (patches 22.4 yd apart):
  holds 8.4 yd apart all of P2, 106 of 116 samples, Toctaz dead at 1:36.
- Classification: the holds are a bug (the rule exists to keep the sides past
  Spider Frenzy's 12 and its model lets them in); the hand-off is a plan
  (Q11); the self-submerges a new tactic (Q12).

**Fix.** `GetAnubarakSideTankHold` passes the rim (7 yd) as `SideHoldDirs`'
inset, so the two holds themselves stand 14 yd apart: patches under 28 yd
apart turn (24 yd 45°, 22.4 yd 60°), 28+ unchanged. Window 66 pulls that change:
toc2, toc3, toc4, toc5, toc8, toc12, toc15, toc23, toc24 (22-28 yd, unturned
before) and toc10, toc18, toc29 (under 22, turned less before). Normal's ±12
spots (24 yd) now turn 45° every pull. Every difficulty and size; a human side
tank's hold is never walked by a bot. Native test `CloseHoldsTurnApart` checks
the rim: 30 yd unturned, 24 yd 45°, toc24's pair 60°. Reader `--frenzy` (not in
`--summary`), tests. Boss doc: Spider Frenzy's stacking, the hold rule, Known
gaps (self-submerges, four-in-one), `--frenzy`. No shared code. Review: the
turn takes R's side; held on the patch line, his side swapped the holds 61
times in window 66's phase 1s under 28 yd (toc18's side 0 walked between its
two at 3:08 and 3:16); every phase 2 he sat on R's side. Phase 3 turns alike.

**Next window should show.** In pulls whose patches latch under 28 yd apart,
`--frenzy` samples at 8-14 yd near zero and cross-side close samples under 1%
(window 66 at 8-12 yd 190 of 2,805); side tank deaths with 2+ near outside a
hand-off down; no side tank walking across its patch between mirrored holds
while he is up; no change where patches sit 28+ apart. Q10's numbers hold (P1
near 30%, three submerges 0-1).

**Q11.** While he is down, a side tank marked by the spike or dead hands its
two burrowers to the other side tank, which then holds four in one Spider
Frenzy cluster, 8 times a held pair's swings at 9 Expose Weakness stacks: in
window 66 toc7 and toc26 lost that tank 5.6 and 5.1 s after the second
submerge's first mark, toc5 3.1 s after its first side tank died, and B's
three pre-phase 3 wipes came out of it. Should the main tank, which only holds
its own scarabs while he is down, take that pair instead, held on the empty
side's patch 14+ yd from the other pair, and hand it back once its side tank is
usable or at the emerge? Recommended yes, every difficulty: it costs the main
tank Expose Weakness stacks that fall off 10 s after the pair leaves it, and
it must be back for the emerge. Phase 3 has no free tank, so its four-in-one
cascade (66 of 135 phase 3 tank deaths with 2+ near) stays.

**Q12.** A burrower off Permafrost under 80% casts Submerge (67322, 2 s,
interruptible; interrupted, it waits 16 s) and comes back at full health 31 s
later. Window 66 had 81 such in phase 3 giving back 26.3M, 27 in P2b (10.4M)
and 24 in P1c (9.0M), most 9-26 yd off their patch after a side tank's spike
dodge, rescue walk or a kite, and the late wave's rose (w4 39, was 26).
Should the Shadow Strike interrupter rota (one interrupter per casting
burrower) also take a burrower's Submerge, the side tank holding it first?
Recommended yes, every difficulty: each one caught keeps 0.2-0.6M of the raid's
damage. It acts in phase 3 too, which Q9 left: say if it should stay out of the
swarm.
