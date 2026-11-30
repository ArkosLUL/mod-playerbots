# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side; `--healmana` the mana before it;
`--submerges` his health, the patches and the spare time per submerge), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds:
`history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 5 healers at 25 since DC `e97abe2` (Q18), 2 at 10). A
window pulls each pool `toc1`-`toc30`; a trace's instance id is not its pool,
map them through the report's pulls table. Names end in a role slot: tanks
`aa` (DC's main tank flag and its aggro start target: paladin A and C, warrior
B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK, A), `az` (prot
warrior A, prot paladin B, blood DK C). Heroic jobs by class (r5): on him A
`az` (warrior), B and C `ab` (bear); side 0 A `aa`, B `az`, C `aa` (all
paladins); side 1 A `am` (DK), B `aa` (warrior), C `az` (DK). Cat druids: A
`ar`, C `as`. Healers by guid: A `ab` holy paladin, disc, resto shaman, resto
druid; B `ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad`
resto shaman, holy priest, resto druid; the fifth `ba` in each: A holy priest,
B resto druid, C holy paladin. All Alliance. The user's raid (one human, a DK
DPS; Horde; bear on him, paladin and DK sides) killed 25H on the old core:
CT `649_1_anub-arak_1794829976`, CU `649_2_anub-arak_1794938939`, CV
`649_1_anub-arak_1795027085`.

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min; 35.35M health (server override). Heroic burrower waves (4, 753k each, 2
per side tank) come 11 s and 56 s into the first phase 1, 5 s and 50 s into
later ones, then every 45 s in phase 3 on the same timer (5:37.5, 6:22.5,
7:07.5 ...), so the late wave lands 24-24.5 s before the submerge. A submerge
brings 11-12 scarabs (212k, 20000 threat on a random player; Mandibles 1,800 a
stack per 3 s). A burrower off Permafrost under 80% casts Submerge (2 s), heals
to full 2 s later, back 31 s on; a stun stops it (a kick can't, r18), and it
retries 16 s after its cast began. Shadow Strike (40k) is every
burrower at once, 30 s after the pull and every 30.5 s, its 8 s cast halved per
other burrower within 12 yd; a casting burrower never swings. A burrower chases
to 5.0 yd and swings from up to 5.83; a side tank holding two reaches 9 Expose
Weakness, a landed hit then 15-19k on a bear, 13-15k a DK, 11-14k a warrior,
9-13k a paladin (r3). **Spider Frenzy doubles a burrower's attack speed per other burrower
within 12 yd (r17)**: gaps 2.42 / 1.27 / 0.65 / 0.32 s with 0 / 1 / 2 / 3 near.
Phase 3: Leeching Swarm takes 30% of current health (250 min) every second,
about 20% of it resisted under Aspect of the Wild, and heals him by what lands;
each phase 3 wave must die inside its 45 s (r10). Class nodes spend long
defensives on their own (r24); Icebound Fortitude, Shield Wall and Divine
Protection come back 120 s later, 2.7 waves.

**Phase 1 budget (windows 91-93, 188 phase 3s, A / B / C).** He loses P1 27.7 / 27.7 / 28.3%, P1b 23.6 / 23.7 / 24.6%,
stands at 47.8 / 48.3 / 46.8% at 3:41; phase 3 from 5:48.6 / 5:48.8 / 5:44, the third submerge at 6:02 (spare: median
15 s, p10 7, 5% of him). Raid 165 / 159 / 153k/s in P1 / P1b / P1c, 74-67% of it on him. Kills by phase 3's start:
before 5:42 12 of 43, to 5:50 11 of 78, later 4 of 56, three submerges 0 of 11.

**Third submerges (r36).** 11 of 188: he was led off the anchor he stood on (8, fixed r36), else two DPS lost to the
spike and scarabs by 2:33 (toc16, toc22) or 4:05 (toc23). Not patches: one a side stays (both up at phase 3 in
181 of 188), kites spend 1 or 2 a submerge, leaving 0 / 1 / 2 at phase 3 in 43 / 93 / 41 of 177 pulls, at a third
submerge in 2 / 6 / 3. It is lost on the clock: phase 3 from 7:08-7:37, 143-172 s to Berserk, a kill takes
157-236.

**What kills raids (194 pulls of windows 91-93, 27 kills; the boss doc's first Known gaps).** Tank survival under phase
3's second and third wave, behind it the healers' mana.

- Damage: kills and wipes deal the same; waves take 67k/s, the swarm gives him back 52k/s, so a kill takes 157-236 s of phase 3.
- Tanks: the first dies a median +112, +116, +109 s (windows 91, 92, 93); with all three alive at its landing the
  first wave loses one within 45 s in 22, 8, 8%, the second in 42, 43, 43%, the third in 59, 65, 86%. A side tank dies under two burrowers at 9
  Expose Weakness, 57-65% health in its last 10 s, burrowers 7k/s and the swarm 4.5k/s against 9k/s of heals; the main
  tank by attrition.
- **A held pair swings 4 times as much as one** (Spider Frenzy), so the seconds with two on a tank decide its damage:
  58% of a side tank's phase 3 time.
- Mana: 62% at phase 3's start, 35% +60 s, 17% +120; before it 58-69% of all healing is overheal, half of the mana goes
  on members who need none (r35). Pulls entering with the most killed 11 of 40, with the least 4 of 40.
- B (1 of 63): no cat druid; side 1 a warrior, first dead in 45 of 61, on 1.9 long defensives a death (DKs 5.7-7.2).

**Compositions on 59d5574f9 (window 93, r34's code, 62 pulls).** A, B, C 1/3, 0/0, 0/1 (clean / kills) of 22, 20, 20.
Last four builds (clean/kills/pulls): A 1/3/22, 4/6/23, 3/5/20, 0/0/10; B 0/0/20, 0/0/23, 0/1/20, 0/0/10; C 0/1/20,
3/4/25, 3/7/21, 0/0/10. Need 8 of 10 each. Third submerges 6, 4, 1 of 62, 61, 65.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck, left by Q9 (picked r7-r13); r32's and r35's mana and Q21 (r34, Q22 asked) work on
   it. Burrower melee 22.2 deaths a pull (19.3).
2. The healers' mana (above; picked r32, r35).
3. The bear main tank, 47k health against 53-56k, dies first in 19 of B's and C's 86 in windows 92-93 on his melee
   under the swarm, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. **Four pool death knights wear the other role's gear** (health and damage, every pull; not boss code, the
   orchestrator's): DPS toc10 Toceah, toc14 Tocjai, toc5 Tocvam 38-40k health (slot 30k) and 5.4-6.0k damage a second
   (8.6-9.7k), 0.6% of him a phase 1 each; side tank toc18 Tocnaz 39k (56k). None of the 4 pools has a kill.
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of
   him a phase 1. Most planned `patch+hand`, no Hand went; first Impale at +11.5-12 s (12), +14 s (15) or +20-24 s (44).
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
7. Side merge (window 78 toc14, toc15). 8. Phase 3 waves outliving into the next: the paladin's two, under Q21.
9. Penetrating Cold and the swarm on non-tanks (Cold 2.7 a pull). 10. Shadow Strike 0.42 a pull, the rest 2 s pile-ups.
11. Older: r11's DPS pulls off side tanks (r12); Q14's stand within 3.5 yd of a patch centre; reader
   `BURROWER_PERMAFROST_REACH` assumes reach 0.389; paladins' class Hand of Freedom on side tanks.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up facing its burrowers. Half works.
- r5 (Q2): heroic tank jobs by class. r6: main tank keeps 120 s+ defensives at
  50%+ until `Swarm`, in it while one of its own runs; no snare taunts. Work.
- r7: open Shadow Strike duty skips job tanks. r9 (Q6): phase 3 melee take the
  phase 1 leftover (`left`). r11 (Q7): held means melee range. Work; r11 mixed.
- r15: the druid main tank stays in bear form. r16 (Q10): the late wave is left
  to its side tanks. r17: side holds turn 14 yd apart. Work; kept.
- r18 (Q11, Q12): submerge stand-in, Submerge stun duty. r20 (Q13 a): scarab
  victims stand at the gather. r22 (Q14): side melee in the submerge. Work.
- r26: the Cold self save skips a kept long one. Works.
- r29 (guide): area stuns on a victim's Shadow Strike casters; warriors keep
  Shockwave for it. Works. r30: Holy Wrath back on cooldown. Works.
- r31: Shadow Strike stopped in its last 2 s (Q20 a); kept by the user. r33: its stoppers chosen by reach, cost
  and own cast, handed on 0.5 s overdue; Holy Wrath from 8 yd; Silencing Shot waits too. Works.
- r32: cat druids' Innervate outranks Cat Form; Innervate, Shadowfiend and Mana Tide from 70% mana; warrior tanks
  shout burrowers and him. Works, kept: 4 of 108 > 13 of 61 kills, Innervate most of it.
- r34 (Q21 a): heroic phase 3's ranged on the weaker side tank's burrowers first. Built as asked, worse for the paladin
  (Q22). A queued Cleave isn't picked again: works, kept.
- r35: `anubarak mana hold`, heroic before `Swarm`; carriers' direct heals from 70%, one at a time. Judge next window.
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Judge next window.

**Ideas rejected.**

- r2: a bear side tank held in form between waves. r1/r3/r6: bigger hits on the
  test tanks. r3, r4: backing up to the centre; the rim crawl.
- r6: phase 3 healer throughput; blocking every tank button in the swarm chain.
  r7: the phase 3 DPS split. r8: a taunt cap; re-asking Q4, Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the side
  tanks before his last 10 s. r12: the bear's phase 3 defensive order.
- r13: the 4 s settle. r14: the push's 0.75; phase 1 throughput.
- r17: ending the late wave's leave early. r18: backing r17 out; the stand-in in
  normal. r19: more Submerge stuns; the gathered melee's scarab time.
- r21: Shadow Strike as a death source alone. r25: Q16 as the early wave's cause.
  r27: Q17 (a), backed out. r30: r29's Holy Wrath keep.
- r29 (guides): add tanks by guide class; party layout; ignoring waves once low.
- r32: melee on him at the Berserk pace as a cause; the paladin judging Light in phase 3; letting phase 3 burrowers
  submerge under 80% (two waves' returns meet: 4 on a tank, 8 times a pair's swings); Hymn of Hope.
- r34: B's threat (above); r32's shout as what won A and C (C has no warrior tank, and gained most).
- r35: blocking the ranged's area spells in phase 3 (9-11k/s over the pair and him against 6-9k/s on one); Judgement
  of Light and HoTs on the raid as swarm food (user calls); healers' idle time.
- r36: patches as a third submerge's cause; the burst hold (released at P1c +8-25 s where behind); ranged damage dipping
  94 > 64k/s as a phase 1's last burrower dies (cast flight, DoT ramp); a plan change for the margin (a late phase 3
  kills 4 of 56).
- r33: "unstopped" as the late stop's cost; the burrower guard blocking a due kick; two stops racing.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per
composition on one build, whatever the deaths. The boss doc's user calls (east
tank pair, DPS split by side, the push, keep killing phase 3 waves, battle res
as is, focus at 6+ stacks, tank jobs by class, Heroism waits for phase 3, scarabs
spread, the victim walks away, the raid stays low with no stamina-buff cancel).
r1's keep. Q2: one code path with or without a real player, a human tank keeps
the flag's job. Q3: no re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11
built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work phase 1's damage
on him; a new failure needs no stuck waiver. Q12-Q16 (2026-11-29) built r18-r24
(above); Q17 (a) built r26, backed out r27. Q18 (a): five healers at 25H. Q19
(2026-11-29): five healers stay; Anub'arak stays in the loop under its done rule,
checked against the web guides (`tools/guides/sources/toc.json` slug `anub-arak`,
text in `build-toc-wt/_guides/text/`); built r29. Q20 (a) (2026-11-29): built
r31; r32 backed it out and the user had it put back (2026-11-30): **the late stop
stays, later rounds don't back it out**. Q21 (a) (2026-11-30): yes, built r34: in heroic phase 3 all ranged DPS
shoot the burrowers of the weaker side tank first (paladin strongest, then death knight, warrior, druid), then the
other side's; melee stay; this replaces the DPS split by side for ranged in heroic phase 3 only. **2026-11-30: the raid
should reach phase 3 after 2 submerges**; a third most likely means too few frost patches are left for the kite.

**Open questions.** Q22 (text in history, round 35): heroic phase 3's ranged (a) keep Q21's focus, (b) back to the split
by side, (c) the side whose tank holds more burrowers, the weaker tank's when equal (recommended).

## Round 36 (build 59d5574f9, no new pulls, changed)

**Data.** The six reports of windows 91-93 (194 pulls, 188 to phase 3: 177 with two submerges, 11 with three). Over all:
`phase_spans`, `budget_rows`, `dps_rows`, `push_reads`, `mark_windows`, `spent_patches`, `threat_rows`, melee seconds in
reach of their target, per bot damage against its slot's median, `anub.burst`, deaths before phase 3. r35 is merged and
not pulled: not judged.

**Stop rules.** Not polished. The user set this round's goal (State).

**Two submerges against three (means).**

| | two (177) | three (11) |
|---|---|---|
| at 1:20 / 2:26 / 3:41 / 4:47 (medians) | 72.0 / 71.3 / 47.5 / 47.0% | 74.0 / 73.4 / 53.0 / 52.6% |
| raid (on him) P1, P1b, P1c k/s | 165 (123), 159 (113), 153 (102) | 154 (112), 144 (99), 140 (95) |
| off the anchor before the submerge drag P1, P1b, P1c | 4, 11, 11 s | 24, 28, 24 s |
| idle drag legs in the three phase 1s | 0.8, 3+ in 15 | 6.1, 3+ in 8 |
| DPS dead by 3:41, kiters dead P2 / P2b | 0.25, 0.17 / 0.16 | 0.73, 0.55 / 0.18 |
| kite patches spent P2 / P2b (tank patches) | 1.4 / 1.5 (0.02 / 0.05) | 1.3 / 1.5 (0) |
| a wave carried into P1b / P1c | 5 / 8 pulls | 0 / 0 |
| at 6:02 | phase 3 since a median 15 s | 30.1, 30.4, 30.7, 30.9, 31.6, 32.4, 33.2, 34.1, 34.6, 34.8, 35.9% |

Phase 1 is 80.0 and 74.5 s in every pull. No pull under 50.8% at 3:41 came to a third submerge (11 of the 32 at or over
it). Ten two-submerge pulls had under 5 s to spare (0.7-4.8 s, 0.3-2.1% of him), four of them toc10. Patches, all three
designs alike: 2 flying, 2 kite, 2 tank as he goes down first, 0-1 flying, 2 kite, 2 tank second; left at phase 3 A 0 / 1
/ 2 in 18 / 26 / 12, B 13 / 32 / 12, C 12 / 35 / 17. Spent by the kites as planned (a median 23 s into theirs, 1 in 20
under 12 s); tank patches went in 10 of 376 submerges: 11 patches, 7 to a running kite's spike, 1 to a marked side
tank's patch walk, 3 with no kite on. No tank popped one before its window, no burrower spends any. A third submerge met 0 / 1 / 2 kite spheres or patches in 2 / 6 / 3 and cost a kiter in 5.

**Failure picked: idle drag legs.** In P1 A's raid damage follows the melee's (r 0.92), the melee's his own walking
(-0.69; B -0.50, C -0.28). `GetAnubarakDragPoints` offered the hold its alternates (4 and 7.5 yd off the anchor, then
`DragDetours`' points 12 yd either side of a patch within 11.5 yd of his line to the anchor) although he stood on the
anchor: `GetAnubarakDragLeg` gives the anchor no leg within 8 yd, so the action went on to the first detour over 8 yd
off. A pair under 23 yd apart, or him 1+ yd toward a patch, is enough: the tank walks 14-26 yd off, he follows, the
anchor leg brings him back, and again. `649_83_..._1796033258` (toc19): patches 21.6 yd apart, 0:04.9 at (774.8,135.3), 2.6
yd off the anchor, leg to (774,163); 14 legs, 196 yd, 41 s off the anchor, melee 44k/s (65), him 21.5% (28). 206 legs
(P1 91, P1b 53, P1c 62) in 66 of 188 pulls. P1 with none: 0.9 s off the anchor. Pulls with six or more: 8 of 15
three submerges; with two or fewer 3 of 165. Phase 3 too: 31 pulls, 2 kills, against 25 of 157 without.

**Change (Anub'arak files only).** `GetAnubarakDragPoints`: within `ANUBARAK_DRAG_START` of the anchor, only the anchor.
Same for every difficulty, with or without a player. Reader: `--submerges`; `--threat` the idle legs and the seconds off
the anchor. No shared code. A leg in flight, the detours from over 8 yd off and the submerge drag are as before.

**Not a bug left in the 2-submerge margin.** Gear (failure 4), two DPS dead by 4:05 (failure 5); off-anchor seconds at
0.05-0.1% of him each put the 11 at 22.7-27.7% (6), 30.2-30.8% (4) and 32.1% (toc22) at 6:02. No plan question: a late
phase 3 is rarely a kill.

**Next window should show (30 pulls).** `--submerges`: no drag leg on the anchor in any phase 1, off the anchor P1 2 s or
less, P1b and P1c 13 or less; third submerges 1 or none (11 of 188); P1 a median 28%+ in A and B with the 10th percentile
25.5%+ (window 93's melee-dip pulls gone), phase 3 from 5:46 or sooner, 1 of 10 with under 7 s to spare. `--threat` P3:
no leg on the anchor. No more side tank deaths before phase 3, no more time in Permafrost for the melee. r35's marks (history).
