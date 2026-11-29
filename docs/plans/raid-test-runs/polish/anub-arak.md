# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window pulls each pool
`toc1`-`toc30` once; a trace's instance id is not its pool, map them through
the report's pulls table. Names end in a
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
0.32 s with 0 / 1 / 2 / 3 near. Phase 3: Leeching Swarm takes 30% of current
health about once a second, tanks live on heals plus a chained defensive; each
phase 3 wave must die inside its 45 s (r10). Class nodes spend long defensives
on their own (DK Icebound Fortitude, warrior Shield Wall under 45%, a bear's
Frenzied Regeneration under 65%; r24).

**Phase 1 budget (r14-r19).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 70: he loses P1 30.7 / 29.2 / 30.5% (A / B / C medians) and P1b 25.4 /
25.9 / 27.1. Old core: raid 12.8-13.0M a P1b against CT, CU, CV's 14.8-15.0M
(Deathsong 1.1-1.3M).

**What kills raids.** Window 75: 23 wipes, 22 in phase 3, toc25 (A) in P2d
(never reached 30%, four side tank deaths from P2). The first phase 3 side tank
death came a median 46 / 66 / 71 s into phase 3 (A / B / C; window 73 108 / 79
/ 62, window 72 85 / 66 / 71) and the cascade follows; 13 non-tanks died in
phase 3 before its first tank death (window 73 41). Before phase 3 window 75
had 16 side tank deaths (window 73 19): 11 in a submerge, 2 under a late wave,
3 under an early one (failure 2). Phase 3 started at a median 5:32.8 / 5:38.2
/ 5:30.5.

**Compositions on c05038f7a (window 75, r22's code second build, 30 valid
pulls, kills A 4, B 1, C 2).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 3 / 4 of 10 (toc28 0, toc1 1, toc4 2, toc19 28 deaths) | 5 phase 3 wipes, toc25 P2d; holder deaths in submerges 9 |
| B | 0 / 1 (toc11 31) | 9 phase 3 wipes |
| C | 1 / 2 (toc12 5, toc27 20) | 8 phase 3 wipes; C's DK `az` dead before P3 in toc18, toc30 (twice) |

Window 73 (r22's first build) A 1/3, B 0/1, C 0/0 clean/kills; window 72 A 2/4,
B 0/0, C 0/1.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7, r8, r9, r11, r13); the
   four-in-one frenzy cascade (r17). Q15's waiver built r22, kept.
2. Side tanks under the late wave (picked r17, r18, r22; stuck r23): Q16 (a)'s
   one-build waiver built r24. Window 75: 13 side tank deaths under the late
   wave or in the submerge, 9 with the last long defensive spent on the early
   wave (window 73 8 of 12; a tank's first death only, 5 of 8 in each); early
   wave long casts 92, 73 at 35%+ (window 73 93, 71).
3. Penetrating Cold and the swarm on non-tanks in phase 3 before its first tank
   death: windows 72 / 73 / 75 29 / 41 / 13; unread, inside Q9.
4. Mandibles (picked r19, r20; r20 works): deaths 13 / 11 / 8 (windows 70 / 73
   / 75).
5. Burrowers submerging back to full: window 70 73 of 162 casts went under,
   30.5 lives, 22.8 in phase 3; r19: the rest had no stun ready in reach.
6. Main tank first in phase 3 (window 68 12 of 28), its chain spent in the
   swarm's first seconds, as CT's bear's.
7. Impale: 5 / 10 / 13 / 11 deaths (windows 70 / 72 / 73 / 75). Watch.
8. Opener: deaths in the first 35 s (window 75 toc22 a melee, toc8 a healer).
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
  `Swarm`. Verdict r2: works. r22 (Q15): through `Swarm` too. Verdict r23-r24:
  works on its mechanic (phase 3 casts at 50%+ 7 of 52, 9 of 56), first phase 3
  side tank death mixed; kept.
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
  C, B's P1b flat; costs 5+ stack time, side tanks in the submerge, (r19)
  scarabs the ranged leave. Kept.
- r17: side holds turn apart until the two holds stand 14 yd apart, for patches
  under 28 yd apart, toward R's side. Verdict r18: works in every composition.
- r18 (Q11): heroic, while he is down and exactly one side tank is dead or
  marked, the main tank holds that side (`anub.standin`). Verdict r19: works.
- r18 (Q12): a burrower casting Submerge gets a stun duty on the Shadow Strike
  list, victim first, only a stun in reach (`anub.stunner`). Verdict r19:
  works (gone under 137 of 147, then 69 of 152).
- r20 (Q13 a; `anub.scarabkite` `stand`/`gather`, `anub.gather`
  `reach`/`scarab`). Verdict r21: works: Mandibles deaths 29, then 13.
- r22 (Q14; `anub.sidemelee`, `anub.dps` `side`). Verdict r23-r24: works on its
  mechanic (on a side burrower 39-58% of the held span, last side burrower
  31-36 s), not on holder deaths (10, 13); kept.
- r24 (Q16 a): heroic side tanks keep 120 s+ defensives at 35%+ in a phase 1
  until its late wave lands (`anub.defensive` `kept early`), their class nodes
  blocked alike (`anubarak side tank defensive keep`). Verdict due r25.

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
  the side tanks die in the submerge, not while he is up.
- r18: backing r17 out (P1c's new deaths: a third burrower, Mandibles).
- r18: the stand-in in normal (its main tank takes the submerge's scarabs) or
  with both side tanks unusable (all four; r21: the main tank marked, toc5).
- r19: more Submerge stuns: Kidney Shot and Maim need combo points on the
  burrower; the main tank's phase 3 chain as a bug (CT's bear opened it alike).
- r19: the gathered melee's out-of-reach scarab time (49-52% before r16 too).
- r21: Shadow Strike: 7 of 370 landed before phase 3; phase 3's come from the
  cascade's clusters (0.25-2 s casts).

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
keep their 120 s+ defensives at 50%+ through phase 3 too. Q16 (a) (2026-11-29,
built r24, a stuck waiver for failure 2 for one build): heroic side tanks keep
their 120 s+ defensives through each phase 1's early wave unless under an
emergency line (start at 35%), so they are ready for the late wave.

**Open questions.** None.

## Round 24 (build c05038f7a, window 75, changed)

**Data.** `window75-anub-arak.md` (30 valid pulls, r22's second build; r23
changed reads only), `window73-anub-arak-25h-job2.md` (30, r22's first build)
as the baseline. On all 60 the side melee rows (`side_melee_rows`), `--tanks`'
defensive rows, slots and tank deaths, `p3_opener`, the wipe phase. Scratch
scans only; no single pull dug further.

**Deaths.** 827 in 30: burrower melee 507, his melee 159, Penetrating Cold 70,
Leeching Swarm 39, Shadow Strike 21, Freezing Slash 12, Impale 11, Mandibles 8.
Kills toc28, toc1, toc4, toc19 (A, 0, 1, 2, 28), toc11 (B, 31), toc12, toc27
(C, 5, 20). Wipes: 22 in phase 3, toc25 (A) in P2d (side tanks dead in P2, P2c,
P1d, P2d; 26 deaths in P1d-P2d). Early deaths: toc8 a healer to Shadow Strike
at 0:33 and its side tank at 1:16, toc22 a melee to his melee at 0:35.

**Stop rules.** Not polished (clean A 3, B 0, C 1 of 10). Failure 2 is stuck
(r17, r18, r22), its waiver Q16 (a) answered yes for one build: built here.
Failure 1 stays under Q9.

**Previous fixes (r22, second build; window 73 in brackets).**

- Q14, side melee A / B / C (43 / 40 / 40 held rows): on a side burrower a
  median 58 / 42 / 57% of the held span (42 / 51 / 39), at the gather 14 / 30 /
  22% (44 / 35 / 40), burrowers 88 / 77 / 95% of their damage (69 / 93 / 65);
  the last side burrower dead a median 32.2 / 34.3 / 31.5 s into the submerge
  (33.0 / 33.9 / 36.2); sides carrying burrowers into phase 1 5 / 2 / 1 (2 / 0
  / 3); holder deaths in submerges 9 / 2 / 2 (2 / 2 / 6). Verdict: holds on its
  mechanic, holder deaths 13 (10) not down; kept.
- Q15, phase 3 side tank long defensives at 50%+: 9 of 56 (7 of 52). First
  phase 3 side tank death a median 46 / 66 / 71 s in (108 / 79 / 62; window 72
  85 / 66 / 71): A earlier on one build, B and C within the trend; non-tanks
  dead in phase 3 before its first tank death 13 (41). Verdict: works on its
  mechanic, no regression called; kept.

**Failure 2 (Q16 a).**

- Side tank long defensives before phase 3 by where they fell: early 92, late
  28, submerge 24 (window 73 93 / 27 / 28). The early ones by health at the
  cast: 72 at 35-50%, 1 at 50%+, 19 under 35% (window 73 70 / 1 / 22).
- Who cast the early ones (the OK act row at the cast): the encounter's
  `anubarak side tank defensive` 78 (64 at 35-50%: under r1's 50% line it is
  not kept), the class nodes 11 (Icebound Fortitude 9, `GenericDKStrategy.cpp:68`
  "low health"; Last Stand, Divine Protection 1 each), 3 unattributed. So the
  keep needs both the encounter's line (`AnubarakSideTankDefensiveKept`,
  `AnubarakSideTanks.cpp`) and a block on the class nodes, which fire under 45%
  (`TankWarriorStrategy.cpp:235` Shield Wall too), inside the new 35-50% band.
- Side tank deaths before phase 3: 16 (window 73 19); by where: submerge 11,
  late 2, early 3 (9 / 3 / 7); by where the last long one fell: early 11, late
  3, submerge 2 (13 / 6 / 0). Of the 13 under the late wave or in the submerge,
  9 had spent the last on the early wave (window 73 8 of 12). Counting each
  tank's first death only (the rest follow a soulstone or battle res, toc20
  Tocpaa's 0.3 s after): 5 of 8 in both windows (review). C's DK `az` 3 of
  the 16 (toc18, toc30 twice), A's DK `am` 4 (toc19, toc25 twice each).

**Change (Q16 a).** Heroic, a side tank's 120 s+ defensive is kept at 35%+ in
`Surface` until that phase 1's late wave lands, 50%+ elsewhere as before:
`AnubarakSideTankKeepsLongDefensives` (`AnubarakSideTanks.cpp`) feeds
`AnubarakSideTankDefensiveKept` (note `kept early` at 35-50%) and the new block
`anubarak side tank defensive keep` on the six long buttons' class nodes
(`AnubarakDefinition.cpp`). The late wave is the phase's last wave first seen
with 35 s or less left (`AnubarakLateWaveLanded`, `AnubarakCommon.cpp`;
`ANUBARAK_LATE_WAVE_LEFT_MS` moved from `AnubarakTick.cpp` to
`AnubarakCommon.h`). A bear side tank's Frenzied Regeneration class node (under
65%) is now blocked at 50%+ too, as the main tank's is; no test roster has one.
Normal and a human side tank unchanged. Reader: `--tanks` prints the early ones
at 35%+ and side tank deaths before phase 3 by where they fell, and the new
block's vetoes (`early_kept_rows`, `side_death_slots`; test). Boss doc:
RAID+6.5's keep, the `defensive` key, the last-phase-1 gap, `--tanks`. No
shared code.

**Next window should show.** `--tanks`: early ones at 35%+ (73) near 0, early
long casts (92) down to the emergencies (about 20), `anubarak side tank
defensive keep` vetoes on Icebound Fortitude and Shield Wall, `kept early`
rows; side tank deaths under the late wave or in the submerge (13) down, those
with the last spent on the early wave (9; 5 of 8 tanks) near 0; early wave
side tank deaths (3, window 73 7) not up, none with `kept early` as the last
verdict.
