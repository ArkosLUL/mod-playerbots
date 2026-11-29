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
on him, side tanks Bulwark (paladin) and Felesta (DK)) killed 25H on the old
core: CT `649_1_anub-arak_1794829976`, CU `649_2_anub-arak_1794938939`, CV
`649_1_anub-arak_1795027085` (the reader calls CV a kill, 25 dead).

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
25.9 / 27.1 (window 70 medians), the kills' 27.3-31.4 / 25.0-26.1.

**What kills raids.** Window 78: 23 of 27 phase 3s wiped, 11 of them with him
under 6.5% (5 under 3%); 3 wipes before it (toc2 P2b, toc6 P1c, toc14 P2c).
His health at the 7:07.5 wave matched the kills' (pools 2-19%, CT 9.4, CU
15.4, CV 10.9): phase 3 damage is not the gap, tank survival is. The kills'
first phase 3 side tank death came 107-139 s in or never, 20 of 23 wipes'
under 95 s, and the cascade follows. First phase 3 side tank
deaths by wave after `Swarm` (before / first / second / later): window 78 1 /
7 / 32 / 10, window 75 7 / 17 / 21 / 7. By wave count, not clock: window
78's second is 6:22.5 in the 17 pulls in phase 3 before 5:37.5 (20 of 31),
7:07.5 in the 10 after (12 of 19). The main tank died first in 9 of 26.

**Compositions on 1bab554cb (window 78, r24's code, 30 valid pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 2 / 3 of 10 (toc7 0, toc13 2, toc16 15) | 7 phase 3 wipes, 3 at 2-5.4% |
| B | 0 / 0 | 8 phase 3 wipes; toc2, toc14 before it (side merge) |
| C | 0 / 1 (toc21 10) | 8 phase 3 wipes; toc6 before it (carried wave) |

Window 75 (r22's second build) A 3/4, B 0/1, C 1/2 clean/kills; kills A 2-4,
B 0-1, C 0-2 for eight builds.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13). Now under its
   second wave after `Swarm`, the long defensives spent on its first (32 of 50
   first deaths; 36 of 47 long casts before the second landing at 35-50%,
   `--tanks`). CT and CU, in phase 3 after 5:37.5, spent Bulwark's Divine
   Protection under their first (6:22.5) at 51% and 72%. Q17.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept): 10 (window 75 13), none with the last
   spent on the early wave (9). Cost: a 120 s button spent on the late wave
   is cooling at the next early wave (toc9 C's DK).
3. Side merge (new): toc14, toc15 wiped with both sides' burrowers within 12
   yd (P1b 101 of 241, P1c 71 of 109 samples). toc15: side 0's tank took its
   pair off a healer 30 yd from its spot, beside side 1's, and its walk back
   waited behind `reach melee` moves (`r` `wait`) 299.0-303.9 s; both side
   tanks dead at 305.7, 306.7. Unproven past that.
4. Waves outliving into the next: toc2 P1b's early wave (2 of 4) under the
   late wave; toc6 P1b's late wave back to full in P2b (3 of 4) into P1c's
   early wave, 7 up. Window 70 had 73 of 162 Submerge casts go under (r19:
   no stun in reach).
5. Penetrating Cold and the swarm on non-tanks in phase 3 (Cold 75 deaths).
6. Mandibles (r20 works): 13 / 11 / 8 / 11 deaths (windows 70 / 73 / 75 / 78).
7. Main tank first in phase 3 (9 of 26), its chain spent in the swarm's first
   seconds, as CT's bear's.
8. Impale 7, opener deaths (toc22 two melee at 0:14-0:17, toc9 0:33). Watch.
9. Older: r11's DPS pulls off side tanks (r12); a running defensive blocks a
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
each phase 1's early wave unless under 35%; kept r25.

Q17 (a) (2026-11-29, yes, a stuck waiver inside Q9's span, one build): in phase 3 heroic side tanks keep
their 120 s+ defensives at 35%+ health from Leeching Swarm until its second burrower wave lands.

**Open questions.** None.

## Round 25 (build 1bab554cb, window 78, question only)

**Data.** `window78-anub-arak-25h-job2.md` (30 valid pulls, r24's build),
`window75-anub-arak.md` (30, baseline). `--tanks`, `--burrowers`, `--frenzy`,
`--p3open`, `--p3waves`, `--swarm` on all 30; `--tanks` on window 75's; CT,
CU, CV. Scratch: keep rows and vetoes before each tank death, his phase 3
target, toc15 P1c positions.

**Deaths.** 859 in 30: burrower melee 572, his melee 133, Penetrating Cold 75,
Leeching Swarm 31, Shadow Strike 21, Mandibles 11, Freezing Slash 8, Impale 7,
scarab 1. Kills toc7, toc13, toc16 (A, 0, 2, 15), toc21 (C, 10). Wipes: 23 in
phase 3 (his health at the end 1.6-17.5%: toc30 1.6, toc20 1.9, toc28 2.0,
toc1 2.1, toc8 2.6, toc3 4.2, five at 5.9-6.3); toc2 (B) P2b 4:20, toc6 (C)
P1c 5:29, toc14 (B) P2c 6:20. Early deaths: toc22 two melee to his melee at
0:14-0:17, toc9 a melee to Shadow Strike at 0:33.

**Stop rules.** Not polished (clean A 2, B 0, C 0). Failure 1 stays stuck
under Q9; failure 2 under Q16's waiver, now judged.

**Previous fix (Q16 a, r24), window 75 in brackets.**

- Side tank long defensives on a phase 1's early wave A / B / C 4 / 14 / 9
  (36 / 29 / 27), at 35%+ 0 / 0 / 0 (26 / 22 / 25); late wave 61 (28),
  submerge 30 (24). `anubarak side tank defensive keep` vetoed Icebound
  Fortitude and Shield Wall in every pull.
- Side tank deaths before phase 3 A 2 / B 9 / C 9 (8 / 4 / 4); under the late
  wave or in the submerge 2 / 7 / 1 (7 / 3 / 3), none with the last spent on
  the early wave (6 / 2 / 3).
- Early wave side tank deaths 10 (3): toc6 5, toc15 2, toc14 2, toc9 1. None
  had a long one ready or `kept early` in its last 12 s (scratch over keep
  notes, vetoes and act verdicts: Divine Protection, Icebound Fortitude and
  Shield Wall IMPOSSIBLE, cooling). toc6, toc14, toc15 had 5+ burrowers on
  the tank; toc9 Tocdaz (C's DK) died at 2:42 with Icebound Fortitude spent at
  P2's start 83 s before: a late wave cast leaves the next early wave without
  one, the cost of the 120 s cycle.
- Phase 3: first side tank deaths by wave after `Swarm` (before / first /
  second / later) 1 / 7 / 32 / 10 (7 / 17 / 21 / 7); first one a median 79 /
  82 / 78 s in where one died (46 / 66 / 70).
- Kills A 3, B 0, C 1 (4 / 1 / 2), inside the eight-build band.
- Verdict: works on its mechanic in all three, and moved phase 3's first side
  tank deaths a wave later; B's and C's pre-phase 3 rise sits in collapse
  pulls with 5+ burrowers on a tank. Kept.

**Failure: phase 3 tank deaths (stuck, Q9).**

- Kills against wipes: the first phase 3 side tank death 107-139 s in or none
  (toc7) against 7-95 s in 20 of 23 wipes (toc29, toc25, toc5 107-138 s, him
  6-14% at the end).
- Damage is not the gap: his health at the 7:07.5 wave pools 2.3-19.4%, CT
  9.4, CU 15.4, CV 10.9; the swarm 5.5-7.8M in the kills, 3.9-6.9M in the
  pools' phase 3s over 100 s; per 5 s heals onto tanks about 60-270k in both
  (`--swarm`).
- Side tank long defensives in phase 3 by wave after `Swarm` (new `--tanks`
  line), all / at 35-50%: before 25 / 16, first 22 / 20, second 7 / 2, later
  3 / 2. Most first phase 3 side tank deaths had their long ones cooling,
  cast 50-100 s before (34 of 50; toc28 Tcream Icebound Fortitude 5:47 at
  41%, dead 6:44; toc30 Tcrgaa Divine Protection 5:52 at 41%, dead 6:50.7).
  The second wave goes by count, not clock: 20 of 31 under 6:22.5 in the 17
  pulls in phase 3 before 5:37.5, 12 of 19 under 7:07.5 in the 10 after.
- CT and CU, in phase 3 from 5:43.3 and 5:47.7: Bulwark's Divine Protection
  6:51.2 at 51% and 6:39.8 at 72%, under their first wave (6:22.5), with 90 s
  between casts (the pools' paladins about 120 s); CT's side tanks lived,
  CU's DK died 6:43 and the raid held.
- The main tank died first in 9 of 26 phase 3s; Anub'arak then took a side
  tank holding burrowers (toc8 Toccaz +78 s, toc12 Tocgaa +79 s).
- Classification: plan change (defensive timing, r1's and Q15's user calls)
  inside a stuck failure: Q17.

**Side merge and carried waves (read, not fixed).** toc15 P1c: spots (792.0,
143.6) and (764.5, 130.0), 30.7 yd apart; the early wave went to healers,
Tockaa (side 0) walked 30 yd and held its pair at (762, 127-134) beside side
1's spot, its `anubarak assist tank hold burrower` moves home waiting (`r`
`wait`, 1.3-4.4 s) behind `reach melee` moves 299.0-303.9 s; both side tanks
dead at 305.7 and 306.7. toc14 merged from P2 (50 of 85). toc6: P1b's late
wave, 3 of 4 back to full in P2b, met P1c's early wave. One build: no bug or
regression called.

**Change.** Reader only: `--tanks` prints a side tank's phase 3 long
defensives by the wave after `Swarm` they fell under, all and at 35-50%, and
each side tank's first phase 3 death by that wave (`swarm_slot`,
`swarm_defensive_slots`; test). Boss doc: RAID+6.5's Q16 result, Known gaps
(phase 3's second wave), `--tanks`. No strategy code, no shared code.

**Q17 (stuck waiver inside Q9's span, failure 1).** Kills stay at A 2-4, B
0-1, C 0-2 and no bug fix moves them: phase 3 damage matches the kills, and a
raid lives or dies on its side tanks lasting the second phase 3 wave. 32 of 50
first phase 3 side tank deaths fall there, most with the long defensives
spent on the first wave at 35-50% (36 of 47 casts before the second landing),
since Q15 keeps them only at 50%+. Options: (a) heroic side tanks keep their
120 s+ defensives at 35%+ in `Swarm` until its second wave lands, Q16 (a)'s
line one wave on, so they're ready there; (b) leave phase 3 as Q9 says and
accept the plateau. The kills don't back (a): in phase 3 after 5:37.5, their
Bulwark spent his under their first wave at 51% and 72%, which Q15 already
keeps. Recommended (a) for one build: it costs him nothing, and Q16 (a) did
the same in phase 1 and moved these deaths a wave later. Risk: first-wave
deaths (7, window 75 17) back up. Heroic only, 10 and 25; a human side
tank's buttons stay its own.

**Next window should show.** Same strategy code (an extra job on 1bab554cb
may run): `--tanks`' new line near 1 / 7 / 32 / 10 first deaths. With Q17 (a)
built: phase 3 long casts at 35-50% before the second landing (36) near the
emergencies, first phase 3 side tank deaths under the second wave (32) down,
under the first (7) not above window 75's 17, the first one later than 79 /
82 / 78 s.
