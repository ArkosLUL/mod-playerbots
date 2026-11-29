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
7 / 32 / 10 (all 69 pulls on its build 8 / 26 / 63 / 17), window 75 7 / 17 /
21 / 7. By wave count, not clock: window
78's second is 6:22.5 in the 17 pulls in phase 3 before 5:37.5 (20 of 31),
7:07.5 in the 10 after (12 of 19). The main tank died first in 9 of 26.

**Compositions on 1bab554cb (window 78, r24's code, 30 valid pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 2 / 3 of 10 (toc7 0, toc13 2, toc16 15) | 7 phase 3 wipes, 3 at 2-5.4% |
| B | 0 / 0 | 8 phase 3 wipes; toc2, toc14 before it (side merge) |
| C | 0 / 1 (toc21 10) | 8 phase 3 wipes; toc6 before it (carried wave) |

All 69 pulls on 1bab554cb (job2 + job4 reports): clean/kills/pulls A 5/9/21,
B 0/0/23, C 0/1/25. Window 75 (r22's second build) A 3/4, B 0/1, C 1/2
clean/kills; kills A 2-4, B 0-1, C 0-2 for eight builds.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13). Now under its
   second wave after `Swarm`, the long defensives spent on its first (32 of 50
   first deaths; 36 of 47 long casts before the second landing at 35-50%,
   `--tanks`). CT and CU, in phase 3 after 5:37.5, spent Bulwark's Divine
   Protection under their first (6:22.5) at 51% and 72%. Q17 (a) built r26.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept): 10 (window 75 13), none with the last
   spent on the early wave (9). Cost: a 120 s button spent on the late wave
   is cooling at the next early wave (toc9 C's DK). Watch C (69 pulls): 37
   side tank deaths before phase 3 in 25 pulls (A 4 in 21, B 11 in 23), 19
   under an early wave, 21 with the last long one spent on a late wave; 5 of
   7 pre-phase 3 wipes. One build: no regression called.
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
- r26 (Q17 a, one build): the same 35% line in `Swarm` until its second wave
  lands (`swarmWave`, `kept swarm`); the Cold self save skips kept ones
  too (review). Verdict due.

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

Q17 (a) (2026-11-29, built r26, a stuck waiver inside Q9's span, one build):
in phase 3 heroic side tanks keep their 120 s+ defensives at 35%+ health from
Leeching Swarm until its second burrower wave lands.

**Open questions.** None.

## Round 26 (build 1bab554cb, window 78, changed)

**Data.** `window78-anub-arak-25h-job2.md` (30 pulls, r24's build) and
`window78-anub-arak-25h-job4.md` (39 more on it): 69 pulls, same strategy
code. `--tanks` on all 69 (scratch sum of its phase 1 and phase 3 slot
lines), `--summary` on all 69 for phase 3 reached, `--tanks` death rows on
toc9 (C, `649_74`).

**Deaths (69).** Burrower melee 1309, his melee 285, Penetrating Cold 178,
Leeching Swarm 75, Shadow Strike 52, Freezing Slash 36, Mandibles 30, Impale
17, scarab 4. Clean/kills A 5/9 of 21, B 0/0 of 23, C 0/1 of 25. Wipes
before phase 3: B toc2, toc14; C toc6, toc15, toc3, toc18, toc27 (job4's
two-pull pools). The rest wiped in phase 3.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q17's waiver lets
this round build (a).

**Previous fix.** r25 changed the reader only. Q16 (a) (r24) over all 69:
side tank long casts on a phase 1's early wave 75 (A 11 / B 35 / C 29), none
at 35%+; late wave 122, submerge 72. Side tank deaths before phase 3 by where
they fell: early 23, late 9, submerge 20; by where the last long one fell:
early 10, late 30, submerge 9, none 3. Verdict unchanged: works on its
mechanic. C carries 37 of the 52 (19 under an early wave, 21 with the last
spent on a late wave) and 5 of the 7 pre-phase 3 wipes, against window 75's
4 in 10 pulls: Q16's cost (a late wave cast still cooling at the next early
wave) or collapse pulls; one build, so watched, not called.

**Failure: side tanks die under phase 3's second wave (failure 1, Q17 a).**
Over 69 pulls, side tank long casts in phase 3 by wave after `Swarm`
(before / first / second / later) 54 / 45 / 18 / 7, at 35-50% 34 / 39 / 10 /
4; first phase 3 side tank deaths 8 / 26 / 63 / 17. job4's 39 alone 7 / 19 /
31 / 7: the first wave's share (30%) above job2's (14%), near window 75's
(33%). Cause (r25): Q15 keeps them only at 50%+, so 73 of the 99 cast before
the second landing went at 35-50% and are cooling under it (r25: 34 of 50
first deaths had theirs cast 50-100 s before; job4's toc9 Tocdaz cast
Icebound Fortitude at 41% at 5:49.0, before the first landing at 6:23.1, and
died under it at 6:47.2 with it cooling). Plan change, answered (a).

**Change.**

- `AnubarakSideTanks.cpp` `SideTankKeepsToLowLine`: in `Swarm` the 35% line
  holds while `anub.wave` is under `swarmWave` +
  `ANUBARAK_SIDE_SWARM_KEEP_WAVES` (2), then Q15's 50%. `swarmWave` is
  `anub.wave` at the swarm flip (`AnubarakTick.cpp`), read before that tick's
  `TrackWaves`, so a wave landing in that tick counts after `Swarm`, as the
  reader's `swarm_slot` does.
- `AnubarakSideTankDefensiveKept` notes `kept swarm` for a hold under 50% in
  `Swarm`. `anubarak side tank defensive keep` blocks the class nodes on the
  same line.
- Review: `GetAnubarakColdSelfSave` (`AnubarakHealing.cpp`) skips a save
  the keep holds (`AnubarakSideTankKeepsDefensive`). The EMERGENCY+2 Cold
  save cast 16 of window 78's 19 phase 3 side tank long casts at 50%+, all
  Divine Protection (13 of the 99 before the second landing), past Q15's
  keep too; toc9 Tocdaa's at 100% at 5:41.5 was cooling at its 6:54.8
  death. Of the 99, RAID+6.5 cast 66 and class nodes 12 (both gated by
  the keep), 8 have no act row within 300 ms.
- Heroic only, 10 and 25; it blocks bot actions, so a human side tank's
  buttons stay its own. No shared code, no reader change.
- Boss doc: RAID+6.5, its Known gap, the `defensive` key, EMERGENCY+2.

**Next window should show.** `kept swarm` rows in phase 3; `--tanks`' phase
3 casts at 35-50% before the second landing (before + first: 73 of 99) near
0, casts under the second (18) up, none from `anubarak penetrating cold self
save` while kept; first phase 3 side tank deaths under the
second wave (63 of 114) down, under the first (26 of 114) not above window
75's share (17 of 52), and none with `kept swarm` as the last verdict while
a long one was ready. Kills don't judge it.
