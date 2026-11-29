# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window pulls each pool
`toc1`-`toc30` once; a trace's instance id is not its pool, map them through
the report's pulls table. Names end in a role slot: tanks `aa` (DC's main tank
flag and its aggro start target: paladin A and C, warrior B), `ab` (bear, B
and C; A's holy paladin) or `am` (blood DK, A), `az` (prot warrior A, prot
paladin B, blood DK C). Heroic jobs by class (r5): on him A `az` (warrior), B
and C `ab` (bear); side tanks A `aa` + `am`, B `aa` + `az`, C `aa` + `az`; side
1 is A `am`, B `aa`, C `az`. Healers by guid: A `ab` holy paladin, disc, resto
shaman, resto druid; B `ac` holy paladin, disc, resto shaman, holy priest; C
`ac` disc, `ad` resto shaman, holy priest, resto druid. All Alliance. The
user's raid (all bots but Deathsong, a human DK DPS; Horde; bear Ecoterrorist
on him, side tanks Bulwark (paladin) and Felesta (DK); healers Holylight
(holy paladin), Prayer, Tree, Elemena: C's tanks with A's healer set) killed
25H on the old core: CT `649_1_anub-arak_1794829976`, CU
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
25.9 / 27.1 (window 70 medians), the kills' 27.3-31.4 / 25.0-26.1. Window 80's
P1c ran 28.6-70.4 s of its 74.5 (toc28 75.1, into the third submerge).

**What kills raids.** Phase 3 tank collapse under its second wave after
`Swarm`: three tanks with one set of long defensives each must outlast about
two minutes of Leeching Swarm. His health at the 7:07.5 wave matches the
kills' (pools 2-19%, CT 9.4, CU 15.4, CV 10.9): damage is not the gap. First
phase 3 side tank deaths by wave after `Swarm` (before / first / second /
later): window 80 4 / 9 / 34 / 8, window 78's 69 pulls 8 / 26 / 63 / 17. It
splits by roster (window 80, r27): healer bot heals in phase 3's first 50 s
a median 177k per 5 s in C (no holy paladin), 222k A, 211k B (tanks 109k /
135k / 145k); the tank on him spends its long defensives 5:20-6:00 and dies a
median 6:33 C, 6:52 B (bear), 7:29 A (warrior), first of the tanks in 7 of
C's 10; B's warrior side tank first in 6 of 10.

**Compositions on 314ce38e2 (window 80, r26's code, 30 valid pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 1 / 1 of 10 (toc13 0) | 8 phase 3 wipes, 5 with him under 2.5% (toc7 0.1); toc28 third submerge |
| B | 0 / 0 | 10 phase 3 wipes, him at 0.9-16.9% |
| C | 0 / 0 | 10 phase 3 wipes, him at 4.8-25.1% |

Last four builds (clean/kills/pulls): A 1/1/10, 2/3/10, 5/9/21, 3/4/10; B
0/0/10, 1/2/10, 0/0/23, 0/1/10; C 0/0/10, 0/0/10, 0/1/25, 1/2/10. Kills A
17 of 51, B 3 of 53, C 3 of 55; A 1-4, B 0-1, C 0-2 per 10 for ten builds.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13); Q15 and Q17 moved
   casts, not deaths. Q18 asks the larger plan change.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept): window 80 12 side tank deaths before
   phase 3 (A 6, B 1, C 5): early wave 4, late 3, submerge 5.
3. Side merge: window 78 toc14, toc15 wiped with both sides' burrowers within
   12 yd; toc15's side 0 tank took its pair off a healer 30 yd from its spot
   and its walk back waited behind `reach melee` moves. Unproven past that.
4. Waves outliving into the next: window 78 toc2 P1b, toc6 P1b. Window 70 had
   73 of 162 Submerge casts go under (r19: no stun in reach).
5. Penetrating Cold and the swarm on non-tanks in phase 3 (Cold 93 deaths in
   30, 3.1 a pull, windows 75-78 2.3-2.6).
6. Mandibles (r20 works): 13 / 11 / 8 / 11 / 8 deaths (windows 70-80).
7. Impale 9, opener deaths (toc1 Shadow Strike 0:33). Watch.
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
keep from the pull. Q1: polish with 4 healers. Q2: one code path with or
without a real player, a human tank keeps the flag's job. Q3: no re-issued hold
walk. Q4, Q5: dropped. Q6, Q7, Q10, Q11 built. Q8: answered r13. Q9
(2026-11-28): leave phase 3 and work phase 1's damage on him; a new failure
needs no stuck waiver. Q12 (2026-11-29): Submerge stuns, kicks can't stop it.
Q13 (a) (2026-11-29, built r20): in the heroic submerge a scarab's victim
within 10 yd of the gather stands, one outside walks to it, and gathered
melee may step into reach of a scarab within 10 yd of it; phase 1 and normal
keep "the victim walks away". Q14 (2026-11-29, built r22): in the heroic
submerge the first two melee of each side's `anub.dside` group take their
side's focus while their side has a burrower held, then walk back. Q15
(2026-11-29, built r22, a stuck waiver inside Q9's span): heroic side tanks
keep 120 s+ defensives at 50%+ through phase 3 too. Q16 (a) (2026-11-29, built
r24, one build, keep only if it helps): heroic side tanks keep them through
each phase 1's early wave unless under 35%; kept r25. Q17 (a) (2026-11-29, one
build): built r26, did not help, backed out r27.

Q18 (a) (2026-11-29, yes, one build; reverses the 2026-11-25 four-healer Q1):
the heroic 25 roster takes a fifth healer in place of a damage dealer for this
boss (DC row `totc-anubarak`, DC `e97abe2`); if kills do not move, (b) accept
the plateau comes next.

**Open questions.** None.

## Round 27 (build 314ce38e2, window 80, changed)

**Data.** `window80-anub-arak.md` (30 valid pulls, r26's build). `--tanks`,
`--summary`, `--phases`, `--swarm`, `--healers` on all 30 (scratch sums of
`--tanks`' phase 3 slot lines, of `--swarm`'s first ten 5 s rows, of the
summaries' wave tank deaths; `kept swarm` rows counted in the traces).

**Deaths (30).** Burrower melee 551, his melee 180 (6.0 a pull, windows 75-78
3.8-5.3), Penetrating Cold 93, Leeching Swarm 48, Freezing Slash 20, Shadow
Strike 13, Impale 9, Mandibles 8. Clean/kills A 1/1, B 0/0, C 0/0. Wipes
before phase 3: toc28 (A, third submerge, 30 burrower deaths 5:09-6:04). The
rest wiped in phase 3, the first tank death 6:04-8:13, but in toc5, toc8,
toc9, toc18 a side tank's within 10 s of phase 3.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q17's grant was one
build. Kills unmoved for ten builds: stuck, Q18.

**Previous fix (Q17 a): did not help, backed out.** It held what it targeted:
94 `kept swarm` rows; phase 3 side tank long casts at 35-50% before the second
landing 1 of 45 (window 78 73 of 99), at 50%+ 0 of 57 (19 of 124). But the
tanks cast moments later under 35%, still before that landing: 45 of 57 (79%,
window 78 99 of 124, 80%), under the second wave 8 (18 in 69 pulls). First
phase 3 side tank deaths before / first / second / later: A 0 / 2 / 8 / 6, B
2 / 6 / 10 / 2, C 2 / 1 / 16 / 0; all 4 / 9 / 34 / 8, the second's share
62% (window 78 55%), the first's 16% (23%). No death had a `kept` verdict
last. The first phase 3 side tank death a median 105 / 69 / 70 s in for A /
B / C (window 78's first 30: 79 / 82 / 78). The grant's one build is spent,
so backed out.

**Failure: phase 3 tank collapse (failure 1, stuck).** Same as r25-r26 by
wave. New, by roster (window 80, the first 50 s of phase 3 from `--swarm`):

| | A | B | C |
|---|---|---|---|
| healer bot heals per 5 s, all / tanks | 222k / 135k | 211k / 145k | 177k / 109k |
| swarm on tanks per 5 s | 109k | 109k | 101k |
| his loss in those 50 s | 9.5% | 9.6% | 11.6% |
| tank on him, median first death | 7:29 (warrior, toc13 lived) | 6:52 (bear) | 6:33 (bear) |
| on him first of the tanks | 5 of 9 | 2 of 10 | 7 of 10 |

The tank on him spends Survival Instincts, Frenzied Regeneration and
Barkskin (bear) or Last Stand and Shield Wall (warrior) 5:20-6:00 in every
pull (`--tanks` defensive rows); its deaths take 70-188k in 12 s against
39-153k healed (toc3 Toczab 163k / 99k, toc12 Tocgab 119k / 92k). B's
warrior side tank (`aa`) died first of the tanks in 6 of 10 (toc2, toc5,
toc8, toc20, toc23, toc29), B's bear on him 2. A, with the user's healer set
and a plate tank on him, kills 17 of 51 over four builds; B and C 3 each.

**Change.** Back out Q17 (a), keep r26's Cold save skip:

- `AnubarakSideTanks.cpp`: `SideTankEarlyWave` again (Surface before the late
  wave), the `Swarm` branch gone; `AnubarakSideTankDefensiveKept` notes `kept
  early` under 50%, else `kept`.
- `swarmWave` (`AnubarakState.h`, `AnubarakTick.cpp`) and
  `ANUBARAK_SIDE_SWARM_KEEP_WAVES` (`AnubarakCommon.h`) removed.
- `AnubarakSideTankKeepsDefensive` and its use in `GetAnubarakColdSelfSave`
  stay: they enforce Q15's 50% line, which the Cold save broke.
- Boss doc: RAID+6.5 (the tried line with window 80's result, the Cold
  skip's), the `defensive` key, Known gaps (the roster split). Heroic only, no
  shared code, no reader change.

**Next window should show.** r24's strategy plus the Cold skip: no `kept
swarm` rows; phase 3 side tank long casts at 35-50% before the second landing
back near window 78's share (73 of 99), at 50%+ still near 0; first phase 3
side tank deaths near window 78's 8 / 26 / 63 / 17 split; kills about r24's
(A 2-4, B 0-1, C 0-2 per 10).

**Q18 (plan change; the boss is stuck).** For ten builds kills sat at A 1-4,
B 0-1, C 0-2 of 10, and no strategy fix moves them: phase 3 damage matches
the kills, and each raid dies when its three tanks run out of long
defensives about a minute into Leeching Swarm. The fixes left in the
strategy only move when a cooldown is pressed (Q15, Q16, Q17), not how much
the tanks can survive. What moves it is the healing and tank budget, a roster
call:

- (a) A fifth healer at 25H for this boss: DC's `totc-anubarak` scenario takes
  each roster's fifth healer in for a DPS (C gets the holy paladin it lacks,
  A a holy priest, B a resto druid). C heals 20% less than A and B and its
  bear on him dies first; the user's own kills had C's tanks with A's healer
  set. Cost: one DPS of 19. Scaling window 80's phases by 18/19 puts P1c
  12-19 s longer and phase 3 that much later: toc18 (70.4 s) would join toc28
  in a third submerge, toc10, toc17, toc19, toc22, toc5 come within 2.5 s of
  it. Judge by the tank on him and the side tanks living past the second
  phase 3 wave, and third submerges.
- (b) Accept the plateau: take Anub'arak 25H off the loop with the code as it
  stands (A about a third of its pulls, B and C about one in twenty), or set
  this boss a lower done rule.
- (c) B's tank jobs: the warrior on him (A's best case), bear and paladin on
  the burrowers. Undoes Q2 for B, where before Q2 bear side tanks died first
  in 17 of 20; it does nothing for C.

Recommended (a) for one build, (b) if it doesn't move kills. Even A, with the
user's healer set and a warrior on him, kills only a third, so 8 of 10 per
composition needs more healing than four healers give; (c) trades one weak
job for another. (a) runs the same code with or without a real player; it is
a DC scenario change outside this module.
