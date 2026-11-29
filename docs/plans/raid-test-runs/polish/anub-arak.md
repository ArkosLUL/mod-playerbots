# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 5 healers at 25 since DC `e97abe2` (Q18), 2 at 10). A
window pulls each pool `toc1`-`toc30` once; a trace's instance id is not its
pool, map them through the report's pulls table. Names end in a role slot:
tanks `aa` (DC's main tank flag and its aggro start target: paladin A and C,
warrior B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK, A), `az`
(prot warrior A, prot paladin B, blood DK C). Heroic jobs by class (r5): on
him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` + `am`, B `aa` +
`az`, C `aa` + `az`; side 1 is A `am`, B `aa`, C `az`. Healers by guid: A `ab`
holy paladin, disc, resto shaman, resto druid; B `ac` holy paladin, disc,
resto shaman, holy priest; C `ac` disc, `ad` resto shaman, holy priest, resto
druid; the fifth `ba` in each: A holy priest, B resto druid, C holy paladin.
All Alliance. The user's raid (all bots but Deathsong, a human DK DPS; Horde;
bear Ecoterrorist on him, side tanks Bulwark (paladin) and Felesta (DK);
healers Holylight (holy paladin), Prayer, Tree, Elemena: C's tanks with A's
healer set) killed 25H on the old core: CT `649_1_anub-arak_1794829976`, CU
`649_2_anub-arak_1794938939`, CV `649_1_anub-arak_1795027085` (the reader
calls CV a kill, 25 dead).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min; heroic boss health ×1.3 (server override, 35.35M). Heroic burrower waves
(4, level 83, 753k each, 2 per side tank) come 11 s and 56 s into the first
phase 1, 5 s and 50 s into later ones, then every 45 s in phase 3 on the same
timer (5:37.5, 6:22.5, 7:07.5 ...), so the late wave lands 24-24.5 s before
the submerge. A submerge brings 11-12 scarabs (212k, 20000 threat on a random
player, a hit every 2 s inside 7.7 yd, each adding a minute of Mandibles at
1,800 a stack per 3 s). A burrower off Permafrost under 80% casts Submerge
(67322, 2 s), heals to full 2 s later, back 31 s on; a stun stops it, a kick
can't (r18); a stopped one retries 16 s after its cast began. Shadow Strike
(40k) is every burrower at once, 30 s after the pull and every 30.5 s, its 8
s cast halved per other burrower within 12 yd. A burrower chases to 5.0 yd and
swings from up to 5.83 (r11); a side tank holding two reaches 9 Expose
Weakness, a landed hit then 15-19k on a bear, 13-15k a DK, 11-14k a warrior,
9-13k a paladin (r3). **Spider Frenzy doubles a burrower's attack speed per
other burrower within 12 yd (r17)**: gaps 2.42 / 1.27 / 0.65 / 0.32 s with 0 /
1 / 2 / 3 near. Phase 3: Leeching Swarm takes 30% of current health (250 min)
every second from everyone and heals him by what lands (kills 5.5-7.8M, the
pools' phase 3s over 100 s 3.9-6.9M, non-tanks 2.5-4.3M); each phase 3 wave
must die inside its 45 s (r10). Class nodes spend long defensives on their
own (DK Icebound Fortitude, warrior Shield Wall under 45%, bear Frenzied
Regeneration under 65%; r24). Long cooldowns: Icebound Fortitude 120 s, the
pools' Divine Protection about 120 s (Bulwark's 90 s), against a 140.8 s phase
1 + submerge.

**Phase 1 budget (r14-r19).** He loses P1 30.7 / 29.2 / 30.5% and P1b 25.4 /
25.9 / 27.1 (window 70 medians), the kills' 27.3-31.4 / 25.0-26.1. P1c ran a
median 43-55 s with four healers (window 80), 57-66 s with five (window 81,
4 pulls at 70-75 s, toc25 into a third submerge).

**What kills raids.** Phase 3 tank collapse under the waves after `Swarm`:
three tanks with one set of long defensives each must outlast Leeching Swarm
until he dies. With four healers his health at the 7:07.5 wave matched the
kills' (pools 2-19%, CT 9.4, CU 15.4, CV 10.9) and the tanks died under the
second wave after `Swarm`, C's bear on him first (7 of 10, window 80). Five
healers (window 81, r28) put heals in phase 3's first 50 s at 234k per 5 s in
all three (C 177k before), the tank on him lives a median 99 / 112 / 138 s
into phase 3 in A / B / C (119 / 78 / 65), and the side tank now dies first
(B's warrior 8 of 10, C's DK 7); but he stands near 20% at the 7:07.5 wave
(9-13% before), so the tanks must last a wave longer.

**Compositions on 67df0b13c (window 81, r27's code, five healers, 30 valid
pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 1 / 2 of 10 (toc13 5, toc1 9) | 8 phase 3 wipes: toc25 after a third submerge, toc28 15.6 s in after a 73.7 s P1c |
| B | 0 / 1 (toc23 6) | 9 phase 3 wipes |
| C | 1 / 3 (toc21 3; toc24 6, toc6 11) | 7 phase 3 wipes |

Last four builds (clean/kills/pulls): A 1/2/10, 1/1/10, 2/3/10, 5/9/21; B
0/1/10, 0/0/10, 1/2/10, 0/0/23; C 1/3/10, 0/0/10, 0/0/10, 0/1/25. Four-healer
builds before: A 1-4, B 0-2, C 0-2 kills per 10.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13); Q15 and Q17 moved
   casts, not deaths; Q18 (a) moved survival in B and C, kills A 2, B 1, C 3.
   Q19 asks keep five and accept the plateau.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept): side tank deaths before phase 3
   window 80 12, window 81 6 (A 3, B 1, C 2).
3. Side merge: window 78 toc14, toc15 wiped with both sides' burrowers within
   12 yd; toc15's side 0 tank took its pair off a healer 30 yd from its spot
   and its walk back waited behind `reach melee` moves. Unproven past that.
4. Waves outliving into the next: window 78 toc2 P1b, toc6 P1b; window 81
   toc11 #323 (P1b's late wave) submerged once and lived to the wipe. Window
   70 had 73 of 162 Submerge casts go under (r19: no stun in reach).
5. Penetrating Cold and the swarm on non-tanks in phase 3 (Cold 73 deaths in
   30, 2.4 a pull; windows 75-80 2.3-3.1).
6. Mandibles (r20 works): 13 / 11 / 8 / 11 / 8 / 5 deaths (windows 70-81).
7. Shadow Strike 21 (window 80 13, earlier 13-25), Impale 10. Watch.
8. Older: r11's DPS pulls off side tanks (r12); a running defensive blocks a
   ready long one (shared `RaidTankDefensive.cpp`); Q14's stand within 3.5 yd
   of a patch centre; reader `BURROWER_PERMAFROST_REACH` assumes reach 0.389.

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`; r22 (Q15) through `Swarm` too. Verdict: works on its mechanic.
- r3: the hold walk backs up facing its burrowers on Permafrost
  (`anub.backup`). Half works.
- r5 (Q2): heroic tank jobs by class, the main tank taunts him off a bot side
  tank. Works.
- r6: heroic main tank keeps 120 s+ defensives at 50%+ until `Swarm`, and in
  `Swarm` while one of its own runs; job tanks never snare-taunt. Works A, B.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover (`left`).
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call,
  while in the core's melee range of its tank. Works; since mixed.
- r15: the druid main tank stays in bear form but for its own battle res.
- r16 (Q10): each phase 1's late wave is left to its side tanks
  (`anub.lateleft`) and dies in the submerge. Kept; costs side tank deaths.
- r17: side holds turn apart to 14 yd for patches under 28 yd apart. Works.
- r18 (Q11): the main tank stands in for one dead or marked side tank while
  he is down (`anub.standin`); (Q12) Submerge stun duty (`anub.stunner`).
- r20 (Q13 a; `anub.scarabkite`, `anub.gather`): Mandibles deaths 29 to 13.
- r22 (Q14; `anub.sidemelee`): works on its mechanic, not on holder deaths.
- r24 (Q16 a): heroic side tanks keep 120 s+ defensives at 35%+ in a phase 1
  until its late wave lands (`kept early`), class nodes blocked alike.
  Verdict r25: works; early casts 92 to 27, none at 35%+; kept.
- r26 (review): `GetAnubarakColdSelfSave` skips a long one a side tank keep
  holds. Verdict r27: works, phase 3 side tank long casts at 50%+ 19 of 124
  (window 78) to 0 of 57.
- r27: Q17 (a) backed out. Verdict r28: as meant, no `kept swarm` rows,
  phase 3 side tank long casts before the second landing 46 of 52 at 35-50%
  (window 78 73 of 99), 3 of 78 at 50%+.

**Ideas rejected.**

- r2: a bear side tank held in Dire Bear Form between waves.
- r1/r3/r6: bigger hits on the test side tanks: sizes and max health match.
- r3, r4: backing up on the walk to the centre; the rim crawl.
- r6: phase 3 healer throughput (matches the kills); blocking every tank
  button in the swarm chain. r7: the phase 3 DPS split (matches CT's).
- r8: capping a side tank's class taunt at two; re-asking Q4 and Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the
  side tanks before his last 10 s.
- r12: the bear main tank's phase 3 defensive order; spent tank patches.
- r13: the 4 s settle as the second wave's gap. r14: the push's 0.75 margin;
  phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low. r18:
  backing r17 out; the stand-in in normal or with both side tanks unusable.
- r19: more Submerge stuns (Kidney Shot and Maim need combo points); the
  gathered melee's scarab time. r21: Shadow Strike (7 of 370 landed).
- r25: Q16 as the early wave deaths' cause: none had a long one ready, none
  `kept early` in its last 12 s.
- r27: Q17 (a), the 35% `Swarm` keep until its second wave (backed out): the
  tanks cast under 35% moments later, still before that wave.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3, scarabs: spread the stacks, the victim
walks away, the raid stays low in phase 3 with no stamina-buff cancel). r1's
keep from the pull. Q1: polish with 4 healers (reversed by Q18 for one
build). Q2: one code path with or without a real player, a human tank keeps
the flag's job. Q3: no re-issued hold walk. Q4, Q5: dropped. Q6, Q7, Q10,
Q11 built. Q8: answered r13. Q9 (2026-11-28): leave phase 3 and work phase
1's damage on him; a new failure needs no stuck waiver. Q12 (2026-11-29):
Submerge stuns, kicks can't stop it. Q13 (a) (2026-11-29, built r20): in the
heroic submerge a scarab's victim within 10 yd of the gather stands, one
outside walks to it, and gathered melee may step into reach of a scarab
within 10 yd of it; phase 1 and normal keep "the victim walks away". Q14
(2026-11-29, built r22): in the heroic submerge the first two melee of each
side's `anub.dside` group take their side's focus while their side has a
burrower held, then walk back. Q15 (2026-11-29, built r22, a stuck waiver
inside Q9's span): heroic side tanks keep 120 s+ defensives at 50%+ through
phase 3 too. Q16 (a) (2026-11-29, built r24, one build, keep only if it
helps): heroic side tanks keep them through each phase 1's early wave unless
under 35%; kept r25. Q17 (a) (2026-11-29, one build): built r26, did not
help, backed out r27. Q18 (a) (2026-11-29, one build): five healers at 25H
(DC `e97abe2`), pulled in window 81, judged r28; if kills do not move, (b)
accept the plateau comes next.

Q19 (2026-11-29): five healers stay at 25; Anub'arak stays in the loop under
its done rule, and the strategy is checked against the web guides (`tools/guides/
sources/toc.json` slug `anub-arak`, text in `build-toc-wt/_guides/text/`) for
what can be improved.

**Open questions.** None.

## Round 28 (build 67df0b13c, window 81, question only)

**Data.** `window81-anub-arak.md` (30 valid pulls, r27's code, five healers
at 25 by DC `e97abe2`). `--phases`, `--swarm`, `--tanks`, `--healers`,
`--summary` on all 30 and on window 80's 30 (scratch sums: `--swarm`'s first
ten 5 s rows, the first phase 3 tank death by slot from `--phases`, `--tanks`'
phase 3 long cast lines, the summaries' wave landings).

**Deaths (30).** Burrower melee 559, his melee 110 (3.7 a pull, window 80
6.0), Penetrating Cold 73, Leeching Swarm 27, Shadow Strike 21, Impale 10,
Freezing Slash 7, Mandibles 5, Divine Sacrifice 1. Clean/kills A 1/2, B 0/1,
C 1/3. Every wipe ended in phase 3: toc25 (A) after a third submerge (P1c
74.7 s, phase 3 at 7:22), toc28 (A) 15.6 s in after a 73.7 s P1c with its DK
side tank dead twice and 7 burrowers up.

**Stop rules.** Not polished: kills 2 / 1 / 3 of 10 against 8. Failure 1
stuck under Q9; Q18's one build spent.

**Previous change (r27, Q17 a backed out): as meant.** No `kept swarm` rows
(window 80 94); phase 3 side tank long casts before the second landing after
`Swarm` 52 of 78, 46 of those at 35-50% (window 78 73 of 99), at 50%+ 3 of 78.
First phase 3 side tank deaths before / first / second / later 2 / 11 / 21 /
20 (window 80 4 / 9 / 34 / 8): the second's share 39% (62%), the rest later.

**Q18 (a) verdict: phase 3 tank survival moved in B and C, kills a little.**
Window 80 (four healers) → window 81 (five), per composition:

| | A (+ holy priest) | B (+ resto druid) | C (+ holy paladin) |
|---|---|---|---|
| bot heals per 5 s, phase 3's first 50 s, all / tanks | 222k / 135k → 234k / 139k | 211k / 145k → 234k / 159k | 177k / 109k → 234k / 144k |
| swarm on the raid per 5 s, same span | 284k → 284k | 273k → 300k | 275k → 299k |
| tank on him, median death into phase 3 | 119 → 99 s | 78 → 112 s | 65 → 138 s |
| first phase 3 tank death by slot | `az` 5, `am` 3 → `am` 5, `aa` 3, `az` 2 | `aa` 6 → 8 (warrior), `ab` 2 → 2, `az` 2 → 0 | `ab` 7 → 3, `az` 2 → 7 (DK), `aa` 1 → 0 |
| first phase 3 side tank death, median | 7:30 → 7:32 | 6:48 → 7:13 | 6:40 → 7:52 |
| all three tanks alive past the second phase 3 wave | 2 of 9 → 3 of 9 | 1 of 8 → 1 of 9 | 0 of 9 → 4 of 10 |
| P1c median; phase 3 start | 55 → 66 s; 5:41 → 5:54 | 50 → 62 s; 5:38 → 5:49 | 43 → 57 s; 5:31 → 5:44 |
| his loss in phase 3's first 50 s | 9.5 → 5.7% | 9.6 → 6.6% | 11.6 → 5.9% |
| his health at the 7:07.5 wave | 13.0 → 21.0% | 10.9 → 19.5% | 9.1 → 19.9% |
| clean / kills of 10 | 1 / 1 → 1 / 2 | 0 / 0 → 0 / 1 | 0 / 0 → 1 / 3 |

C, which lacked a holy paladin, gained most: its bear on him lives over a
minute longer and in 4 of 10 all three tanks pass the second wave (0 before).
B's bear gained 34 s, A's warrior nothing (119 → 99 s). The first tank
to die is now a side tank. The cost is damage: one DPS of 19 and more raid
health for the swarm to drain put him near 20% at the 7:07.5 wave (CT 9.4, CU
15.4, CV 10.9), a wave longer for the tanks; P1c at 70 s+ 2 → 4 pulls, third
submerges 1 → 1; kills 8:07-9:29 against Berserk at 10:00. Kills 1 → 6 of
30: C's 3 tops its four-healer 0-2, A's 2 and B's 1 sit in their ranges.

**Failure.** Failure 1 again (stuck): no strategy bug found; no code change.

**Q19 (plan change; the boss is stuck).** Two calls:

- Keep the fifth healer at 25H (DC `totc-anubarak` at 5) or go back to four.
  Recommended keep: it moved phase 3 survival (C's tank on him 65 → 138 s,
  all three tanks past the second wave 4 of 10 against 0) and kills (1 → 6
  of 30), with no more wipes before phase 3. It costs about 8-11 points of
  his health at the 7:07.5 wave.
- Kills sit at 1-3 of 10 against the done rule's 8, so (b), accept the
  plateau, is next: (b1) take Anub'arak 25H off the loop with the code as it
  stands (about A 2, B 1, C 3 kills per 10), or (b2) set this boss a lower
  done rule (2 of 10 kills per composition held on none of the last four
  builds). Recommended (b1): the last strategy fixes (Q15-Q17) moved when
  cooldowns are pressed, not how long the tanks last, and the fifth healer
  bought survival with damage; a lower rule would wait for a lucky build,
  not measure a fix.
  (c), B's warrior on him and the bear on burrowers, stays not recommended:
  B's warrior side tank now dies first in 8 of 10, but bear side tanks died
  first in 17 of 20 before Q2.

**Next window should show.** No code change. If Anub'arak stays in the loop
with five healers, window 81 again: kills near A 2, B 1, C 3 of 10, the tank
on him dying 100-140 s into phase 3, P1c 57-66 s.
