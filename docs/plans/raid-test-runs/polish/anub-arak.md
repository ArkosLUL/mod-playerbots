# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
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
`aa` + `az`, C `aa` + `az`; side 1 is A `am`, B `aa`, C `az` (the DK in A and
C). Healers by guid: A `ab` holy paladin, disc, resto shaman, resto druid; B
`ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad` resto
shaman, holy priest, resto druid (one class `tank` healer). `aa` is every
roster's lowest guid. The pools are all Alliance. The user's raid (all bots but
Deathsong, a human DK DPS; Horde) killed 25H on the old core: kills CT
`649_1_anub-arak_1794829976` and CU `649_2_anub-arak_1794938939`, wipe CV
`649_1_anub-arak_1795027085`; bear Ecoterrorist on him, side tanks Bulwark
(paladin) and Felesta (DK).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min. Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 11 s
and 56 s into the first phase 1, 5 s and 50 s into later ones, then every 45 s
in phase 3 on the same timer (5:37.5, 6:22.5, 7:07.5 ...), so the late wave (2,
4, 6) lands 24-24.5 s before the submerge. A phase 1 takes no scarabs; a
submerge 11-12 (212k each, 20000 threat on a random player, a hit every 2 s
inside 7.7 yd, each adding a minute of Mandibles at 1,800 a stack per 3 s). A
burrower off Permafrost under 80% casts Submerge (67322, 2 s) and heals to full
2 s later, back 31 s on where it went down. A stun stops the cast, a kick can't
(PreventionType 0, r18); a stopped one tries again 16 s after its cast began.
Shadow Strike (40k, an interrupter per cast) is every burrower at once, 30 s
after the pull and every 30.5 s; Spider Frenzy halves its 8 s cast per other
burrower within 12 yd, a held pair's 4 s (r21). Penetrating Cold runs through
phase 2. A burrower chases to 5.0 yd and swings from up to 5.83 (r11); a side
tank holding two reaches 9 Expose Weakness stacks, a landed hit then 15-19k on
a bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on a paladin (r3, matching
the user's tanks). **Spider Frenzy doubles a burrower's attack speed per other
burrower within 12 yd (r17)**: landed-hit gaps on a tank 2.42 / 1.27 / 0.65 /
0.32 s with 0 / 1 / 2 / 3 near, so three on one tank take 3 times a held pair's
swings, four 8 times. Phase 3: Leeching Swarm takes 30% of current health about
once a second, tanks live on heals plus a chained defensive; each phase 3 wave
must die inside its 45 s (r10). In the submerge ranged dealt ~50k/s, 80% on
burrowers, melee ~20k/s, nearly all on scarabs before r22.

**Phase 1 budget (r14-r19).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 70: he loses P1 30.7 / 29.2 / 30.5% (A / B / C medians) and P1b 25.4 /
25.9 / 27.1 (window 68 alike). Old core: raid
12.8-13.0M a P1b against CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M).

**What kills raids.** Window 73: 26 wipes, 24 in phase 3, toc24 in P1b and
toc12 in P1c (both C, from C's DK side tank dead in the first submerge). The
first phase 3 side tank death came a median 108 / 79 / 62 s into phase 3 (A /
B / C; window 72 85 / 66 / 71) and the cascade follows; 41 non-tanks died in
phase 3 before its first tank death (window 72 29). Before phase 3 windows
72-73 lost a side tank in 8 pulls each (failure 2). Phase 3 started at a median
5:32.9 / 5:35.6 / 5:31.6 (window 72 5:34.7 / 5:39.6 / 5:35.9).

**Compositions on 253ef11e8 (window 73, r22's code, 30 valid pulls, kills A 3,
B 1, C 0).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 1 / 3 of 10 (toc16 1, toc1 7, toc28 6 deaths) | 7 phase 3 wipes; side tank deaths before P3 toc10 (P2c), toc13 (P2b), toc22 (P1c 3) |
| B | 0 / 1 (toc26 8) | 9 phase 3 wipes; toc8 (P2b, Impale), toc26 (P2b) |
| C | 0 / 0 | toc24 P1b and toc12 P1c wipes, 8 phase 3 wipes; the DK `az` dead before P3 in toc12, toc18, toc24 |

Window 72 (r20's third build) A 2/4, B 0/0, C 0/1 clean/kills; window 70 A 2/2,
B 1/1, C 0/1; window 69 A 1/3, B 0/1, C 0/1.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7, r8, r9, r11, r13); the
   four-in-one frenzy cascade (r17). Q15's waiver built r22 (verdict r23 below).
2. Side tanks under the late wave (picked r17, r18, r22): stuck since r23, Q16
   asks a waiver. Holder deaths in submerges 9 / 11 / 10 (windows 70 / 72 /
   73); windows 72-73 16 side tanks to burrowers (8 more deaths after a
   soulstone or battle res), 9 of them C's DK `az`, 9 with their last long
   defensive spent on the early wave (r23).
3. Penetrating Cold and the swarm on non-tanks in phase 3 before its first tank
   death: window 73 41, window 72 29; unread, inside Q9.
4. Mandibles (picked r19, r20; r20 works): deaths 13 / 9 / 11 (windows 70-73).
5. Burrowers submerging back to full: window 70 73 of 162 casts went under,
   30.5 lives, 22.8 in phase 3; r19: the rest had no stun ready in reach.
6. Main tank first in phase 3 (window 68 12 of 28), its chain spent in the
   swarm's first seconds, as CT's bear's.
7. Impale: 5 / 10 / 13 deaths (windows 70 / 72 / 73, 72 on 70's code), 2 of
   73's melee. Watch.
8. Opener: DPS dead in the first 35 s (window 70 toc2, toc6; window 73 toc4).
9. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, `before its tank` picks 186 to 432 (r12).
10. Main tank 120 s+ defensives outside phase 3 at 50%+ (window 73 8 of 47),
    likely a dip under 50% between rows, unproven.
11. A running defensive blocks a ready long one (shared
    `RaidTankDefensive.cpp`).
12. Q14's stand: a focus within 3.5 yd of its patch's centre has none, so the
    side's two stay at R (window 73 7 of 120 rows under 5% on).
13. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
    not 3 (`--p3waves` `unfrosted` likely undercounts).

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`. Verdict r2: works. r22 (Q15): through `Swarm` too. Verdict r23:
  works (phase 3 casts at 50%+ 25 of 55, 39 of 56 → 7 of 52), the first
  phase 3 side tank death later in A and B, earlier in C, kills flat; kept.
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
  usable (`anub.lateleft`) and dies in the submerge. Verdict r17: works in A and
  C, B's P1b flat; costs 5+ stack time, side tanks in the submerge and (r19)
  scarabs: the ranged leave them. Kept.
- r17: side holds turn apart until the two holds stand 14 yd apart, for patches
  under 28 yd apart, toward R's side. Verdict r18: works in every composition.
- r18 (Q11): heroic, while he is down and exactly one side tank is dead or
  marked, the main tank holds that side (`anub.standin`). Verdict r19: works
  (16 spans, main tank alive through all, 3+ on one side tank 8 runs to 1).
- r18 (Q12): a burrower casting Submerge gets a stun duty on the Shadow Strike
  list, victim first, only a stun in reach (`anub.stunner`). Verdict r19:
  works (gone under 137 of 147 → 69 of 152).
- r20 (Q13 a; `anub.scarabkite` `stand`/`gather`, `anub.gather`
  `reach`/`scarab`). Verdict r21: works in every composition: Mandibles deaths
  29 → 13.
- r22 (Q14; `anub.sidemelee`, `anub.dps` `side`). Verdict r23: works on its
  mechanic (on a side burrower 0-3 → 39-51% of the held span, last late
  burrower 39-44 → 33-36 s), not on holder deaths; kept.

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
- r13: the 4 s settle hold as the second wave's gap; defensives saved for it
  (the kills' side tanks had theirs cooling too; Q15 reopens it on health).
- r14: the push's 0.75 margin; phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low (r16's lever):
  the side tanks die in the submerge, not while he is up.
- r18: backing r17 out (P1c's new deaths came from a third burrower and
  Mandibles, not spacing).
- r18: the stand-in in normal (its main tank takes the submerge's scarabs) or
  with both side tanks unusable (all four; r21: the main tank marked, toc5).
- r19: more Submerge stuns: Kidney Shot and Maim need combo points on the
  burrower; the main tank's phase 3 chain as a bug (CT's bear opened it alike).
- r19: the gathered melee's out-of-reach scarab time alone (49-52% before r16,
  so not what rose).
- r21: Shadow Strike before phase 3: 7 of 370 casts landed; phase 3's come
  from the cascade's clusters casting in 0.25-2 s.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3, scarabs: spread the stacks, the victim
walks away). r1's defensive keep from the pull. Q1: polish with 4 healers. Q2:
built r5; one code path with or without a real player, a human tank keeps the
flag's job. Q3: no re-issued hold walk. Q4, Q5: dropped. Q6: built r9. Q7:
built r11. Q8: answered r13, its waiver ended. Q9 (2026-11-28): leave phase 3
and work phase 1's damage on him; a new failure needs no stuck waiver. Q10
(2026-11-28): built r16. Q11 (2026-11-29): built r18. Q12 (2026-11-29): built
r18 as stuns, since kicks can't stop Submerge. Q13 (a) (2026-11-29, built r20):
in the heroic submerge a scarab's victim within 10 yd of the gather stands, one
outside walks to it, and gathered melee may step into reach of a scarab within
10 yd of it; phase 1 and normal keep "the victim walks away". Q14 (2026-11-29,
built r22): in the heroic submerge the first two melee of each side's
`anub.dside` group take their side's focus while their side has a burrower
held, until it has none, then walk back; the rest keep the scarabs. Q15
(2026-11-29, built r22, a stuck waiver inside Q9's span): heroic side tanks
keep their 120 s+ defensives at 50%+ through phase 3 too.

Q16 (a) (2026-11-29, yes, a stuck waiver for one build): heroic side tanks keep their 120 s+ defensives
through each phase 1's early wave unless under an emergency line (start at 35%), so they are ready for
the late wave.

**Open questions.** None.

## Round 23 (build 253ef11e8, window 73, stuck)

**Data.** `window73-anub-arak-25h-job2.md` (30 valid pulls, r22's code),
`window72-anub-arak.md` (30, r20's third build) as the baseline. `--sidemelee`,
`--tanks`, `--phases`, `--p3open` on all 60; `--frenzy`, `--healers` toc26.
Scratch scans: the duty melee's `anub.dps` picks against the side focus latch
and the focus's yards from its patch centre over held spans (6 pulls), tank
max health per slot (window 73). The extra job on this build (instances
100-119) was still writing; left out.

**Deaths.** 853 in 30: burrower melee 548, his melee 114, Penetrating Cold 101,
Leeching Swarm 35, Shadow Strike 16, Freezing Slash 15, Impale 13, Mandibles 11.
Kills toc16, toc1, toc28 (A, 1, 7, 6), toc26 (B, 8). Wipes toc24 in P1b, toc12
in P1c (C), 24 in phase 3.

**Stop rules.** Not polished (kills A 3, B 1, C 0 of 10). Stuck: failure 2 was
picked r17, r18, r22 and is still present (holder deaths in submerges 9 / 11 /
10, windows 70 / 72 / 73); failure 1 stuck since r10. No strategy change; Q16.

**Previous fixes (r22).**

- Q14, `--sidemelee` A / B / C (42 / 40 / 38 rows; window 72 in brackets): the
  duty melee within 6 yd of a side burrower a median 42 / 51 / 39% of the held
  span (0 / 0 / 0), at R 44 / 35 / 40% (93 / 91 / 86), 70 / 93 / 66% of their
  damage on burrowers (0); the last side burrower dead a median 33.0 / 33.9 /
  36.2 s into the submerge (38.7 / 38.6 / 44.4); carried 4 / 0 / 4 (2 / 1 /
  9); holder deaths in submerges 2 / 2 / 6 (1 / 0 / 10); 4 walks a row.
  Costs: Mandibles 11 deaths (9), Impale 13 (10, 2 of them melee), Shadow
  Strike 16 (17). Verdict: works on its mechanic, not on the deaths; kept.
- 7 rows under 5% on (toc11 twice, toc13, toc17, toc19, toc20, toc22): the
  side focus latched, the duty bots picked `none` or a scarab at R. The focus
  stood a median 1.3-3.3 yd from its patch centre, under 3.5 yd 86-100% of the
  span (rows over 50% on: 4.2 yd), where no stand 4.5 yd off it clears the 8
  yd patch clearance (`MeleeBurrowerStand`, `AnubarakTargets.cpp:164`;
  `ANUBARAK_MELEE_PATCH_CLEARANCE`, `AnubarakCommon.h:67`). Failure 12.
- Q15, `--tanks`: side tank long defensives in phase 3 at 50%+ 7 of 52 (39 of
  56; window 70 25 of 55): A 4 of 18, B 1 of 23, C 2 of 11, five at 0-2
  stacks. First phase 3 side tank death a median 108 / 79 / 62 s into phase 3
  (85 / 66 / 71); two phase 3 side tank deaths with `kept` last (toc7, toc13).
  Verdict: works, kills flat; kept.

**Failure 2 read (stuck).**

- Windows 72-73: 24 side tanks died to burrowers under the late wave, 16 in the
  submerge (+3.5 to +25 s), 8 while he was up (the wave's +14 to +24 s): C's DK
  `az` 15, A's DK `am` 2, paladins 6, B's warrior 1. Max health matches (C's DK
  55-58k, A's 54-58k); C's healers have no holy paladin.
- Each took 83-194k from burrowers in 12 s against 50-140k healed, healers in
  range (toc26 `--healers`), a held pair at 9 stacks (toc26 `--frenzy` most 1
  near, load 4.0).
- The new `--tanks` lines: side tank long defensives before phase 3 fell on
  phase 1's early wave 93, its late wave 27, a submerge 28 (window 72 73 / 32 /
  37), most under 50%. 23 of the 24 had theirs cooling, the last spent on
  that phase 1's early wave in 14, the late wave in 6, a submerge in 3; window
  72 toc10 Toceam fell from 100% in under 6 s with Icebound Fortitude kept.
- 8 of the 24 are a tank dying again in the same submerge after a soulstone
  or battle res (review): per tank, 16 died, 9 C's DK, 15 cooling, the last
  spent on the early wave in 9, the late wave in 4, a submerge in 2.
- So r1's keep at 50%+ lets the early wave, which the focus kills while he is
  up, spend them, and the late pair each side tank holds 40-60 s meets them
  cooling. Plan (defensive timing, r1's user call) under a stuck failure: Q16.
- Cost side: side tanks died under an early wave 13 times in 6 pulls over the
  two windows, most inside collapses (toc24, toc22).

**Change.** None to the strategy. Reader: `--tanks` prints the side tanks'
long defensives before phase 3 by where they fell and each side tank death then
by where its last fell (`defensive_slot`, `side_defensive_slots`; test). Boss
doc: Side melee result and stand gap, RAID+6.5's Q15 result, Known gaps (late
wave deaths), `--tanks`. No shared code.

**Q16 (stuck waiver, failure 2).** Heroic side tanks hold phase 1's late wave
from its landing into the submerge (Q10), a 9-stack pair for 40-60 s. r17
(holds apart), r18 (stand-in, Submerge stuns) and r22 (side melee) left their
deaths there at 9-11 a window. In windows 72-73, 16 side tanks died to
burrowers under it (8 more deaths after a soulstone or battle res), 9 of them
C's blood DK; 15 had their 120 s+ defensives cooling, the last spent on that
phase 1's early wave in 9, since r1 keeps them only at 50%+ and the early wave
takes the tank under that. Options:
(a) heroic side tanks keep their 120 s+ defensives through each phase 1's early
wave unless under an emergency line (start at 35%), so they are ready for the
late wave; (b) end Q10's leave once the late wave's side tank drops under 50%
(r17 set it aside while the deaths sat in the submerge; 8 of the 16 now come
while he is up), which costs part of Q10's phase 1 damage on him; (c) accept
failure 2 as Q10's price; (d) leave failure 2 and work failure 3 (non-tanks
dying in phase 3 before its first tank death, 29-41 a window), which needs a go
since Q9 left phase 3. Recommended (a) for one build: it costs him nothing and
targets the gap in 9 of 16 side tanks. Risk: a side tank dying under an early
wave (13 in two windows). Heroic only, 10 and 25; a human side tank's buttons stay
its own.

**Next window should show.** Same strategy (stuck): a second build of r22, its
`--sidemelee` and `--tanks` near window 73's. With Q16 (a) built: early wave
long defensives (93) down to emergencies, late wave deaths with the last spent
on the early wave (14 in two windows) near 0, late wave deaths (24) down;
early wave side tank deaths (13 in 6 pulls) not up.
