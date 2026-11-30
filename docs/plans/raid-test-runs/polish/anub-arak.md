# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--healmana` the mana before it; `--submerges` his health, the patches and
the spare time per submerge), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds:
`history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 5 healers at 25 since DC `e97abe2` (Q18), 2 at 10). A
trace's instance id is not its pool, map them by the report's pulls table. Names end in a role slot: tanks
`aa` (DC's main tank flag and its aggro start target: paladin A and C, warrior
B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK, A), `az` (prot
warrior A, prot paladin B, blood DK C). Heroic jobs by class (r5): on him A
`az` (warrior), B and C `ab` (bear); side 0 A `aa`, B `az`, C `aa` (all
paladins); side 1 A `am` (DK), B `aa` (warrior), C `az` (DK). Cat druids: A
`ar`, C `as`. Healers by guid: A `ab` holy paladin, disc, resto shaman, resto
druid; B `ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad`
resto shaman, holy priest, resto druid; the fifth `ba` in each: A holy priest,
B resto druid, C holy paladin. All Alliance. The user's raid (one human, a DK DPS;
Horde) killed 25H on the old core: CT `649_1_anub-arak_1794829976`, CU
`649_2_anub-arak_1794938939`, CV `649_1_anub-arak_1795027085`.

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
15 s, p10 7, 5% of him). Kills by phase 3's start:
before 5:42 12 of 43, to 5:50 11 of 78, later 4 of 56, three submerges 0 of 11.

**Third submerges (r36).** 11 of 188, 9 of 73 in window 95 (before r36): led off the anchor he stood on (8 of the 11,
fixed r36), else two DPS lost to the spike and scarabs by 2:33 or 4:05. Not patches: one a side stays, kites spend 1 or 2 a
submerge. Lost on the clock: phase 3 from 7:08-7:37, 143-172 s to Berserk, a kill takes 157-236.

**What kills raids (194 pulls of windows 91-93, 27 kills, and window 95's 73, 12 kills; the boss doc's first Known gaps).**
Tank survival under phase 3's second and third wave, behind it the healers' mana.

- Damage: kills and wipes deal the same; waves take 67k/s, the swarm gives him back 52k/s, so a kill takes 157-236 s of phase 3.
- Tanks: the first dies a median +112, +124, +115, +130 s (windows 91, 92, 93, 95); with all three alive at its landing
  the first wave loses one within 45 s in 16, 11, 4% (windows 91-92, 93, 95), the second in 41, 45, 34%, the third in 58,
  86, 58%. A side tank dies under two burrowers at 9 Expose Weakness, burrowers 7k/s and the swarm 4.5k/s against 9k/s of
  heals; the main tank by attrition.
- **A held pair swings 4 times as much as one** (Spider Frenzy), so the seconds with two on a tank decide its damage:
  58% of a side tank's phase 3 time.
- Mana: 62-64% at phase 3's start, 35% +60 s, 17% +120 (window 95, held: 67, 40, 18); before it 58-69% of all healing is
  overheal, half of the mana on members who need none. Pulls entering with the most killed 11 of 40, with the least 4 of 40.
- B (1 of 63, 1 of 19 in window 95): no cat druid; side 1 a warrior, 1.9 long defensives a death (DKs 5.7-7.2).

**Compositions on 6f4010b9a (window 95, r35's code, 73 pulls).** A, B, C 2/5, 0/2, 2/5 (clean / kills) of 23, 25, 25; without
the pools whose death knights wore the wrong role's gear (toc5, toc10, toc14, toc18, re-geared 2026-11-30 after window 95:
**leave them out of any per-design comparison of windows up to 95**; 0 kills in 31 pulls of windows 90-93, 1, toc14's, in
95) 5 of 20, 1 of 19, 5 of 22. Last four builds (clean/kills/pulls): A 2/5/23, 1/3/22, 4/6/22, 3/5/20; B 0/2/25, 0/0/20,
0/0/23, 0/1/20; C 2/5/25, 0/1/20, 3/4/24, 3/7/21.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck, left by Q9 (picked r7-r13); r32's and r35's mana and Q22 (r37) work on it. Burrower
   melee 19.7 deaths a pull (22.2).
2. The healers' mana (above; picked r32, r35). Untried: the hold also on lasting heals (a tank at 90%+, a carrier at
   85%+), what a priest's Renew and shields go on now (2.0-3.6 casts a minute at 90%+).
3. The bear main tank, 47k health against 53-56k, dies first in 19 of B's and C's 86 in windows 92-93 on his melee
   under the swarm, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. Pulls lost before phase 3: 5 of 61 in window 95 (toc3 1:14, toc19 1:23, toc26 3:40, toc24 3:47, toc23 5:13), 2 of 166
   before (p 0.02); a side 1 tank first each time, heals landing on it (22-185k in its last 6 s). Watch.
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of
   him a phase 1. Most planned `patch+hand`, no Hand went.
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
7. Side merge (window 78 toc14, toc15). 8. Phase 3 waves outliving into the next.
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
- r34: a queued Cleave isn't picked again: works, kept. Its focus (Q21 a, all ranged on the weaker side): worse for the
  paladin, replaced by r37.
- r35: `anubarak mana hold`, heroic before `Swarm`; carriers' direct heals from 70%, one at a time. Does what it says, gains
  little; kept.
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Judge in window 96.
- r37 (Q22 c): heroic phase 3's ranged on the side whose tank holds more burrowers. Judge next window.

**Ideas rejected.**

- r1/r3/r6: bigger hits on the test tanks. r2: a bear side tank held in form
  between waves. r3, r4: backing up to the centre; the rim crawl. r6: phase 3
  healer throughput; blocking every tank button in the swarm chain. r7: the phase
  3 DPS split. r8: a taunt cap; re-asking Q4, Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the side
  tanks before his last 10 s. r12: the bear's phase 3 defensive order.
- r13: the 4 s settle. r14: the push's 0.75; phase 1 throughput.
- r17: ending the late wave's leave early. r18: backing r17 out; the stand-in in
  normal. r19: more Submerge stuns; the gathered melee's scarab time.
- r21: Shadow Strike as a death source alone. r25: Q16 as the early wave's cause.
  r27: Q17 (a), backed out.
- r29 (guides): add tanks by guide class; party layout; ignoring waves once low.
- r32: melee on him at the Berserk pace as a cause; the paladin judging Light in phase 3; letting phase 3 burrowers
  submerge under 80%; Hymn of Hope.
- r34: B's threat (above); r32's shout as what won A and C.
- r35: blocking the ranged's area spells in phase 3; Judgement
  of Light and HoTs on the raid as swarm food (user calls); healers' idle time.
- r37: the bear's Enrage as why he dies (his hits 22k in and out of it); the mana hold as why a side tank dies before
  phase 3 (heals land on it); a latch on the rule's side (it changes 2-3 times a wave, half at a death).
- r36: patches as a third submerge's cause; the burst hold; ranged damage dipping as a phase 1's last burrower dies; a
  plan change for the margin (a late phase 3 kills 4 of 56).
- r33: "unstopped" as the late stop's cost; the burrower guard blocking a due kick; two stops racing.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per
composition on one build, whatever the deaths. Every "user call" in the boss doc
(east tank pair, the push, focus at 6+ stacks, Heroism in phase 3, the raid stays
low and cancels no stamina buff ...). r1's keep. Q2: one code path with or without a real player, a human tank keeps
the flag's job. Q3: no re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11
built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work phase 1's damage
on him; a new failure needs no stuck waiver. Q12-Q16 (2026-11-29) built r18-r24
(above); Q17 (a) built r26, backed out r27. Q18 (a), Q19 (2026-11-29): five healers
at 25H stay; Anub'arak stays in the loop under its done rule, checked against the
web guides (`tools/guides/sources/toc.json` slug `anub-arak`); built r29. Q20 (a) (2026-11-29): built
r31; r32 backed it out and the user had it put back (2026-11-30): **the late stop
stays, later rounds don't back it out**. Q21 (a) (2026-11-30): built r34, replaced
by Q22. **Q22 (c) (2026-11-30): yes, built r37: in heroic phase 3 all ranged DPS
shoot the side whose tank holds more burrowers (held by that side tank), the weaker
tank's on a tie (paladin strongest, then death knight, warrior, druid); melee keep
their split.** **2026-11-30: the raid should reach phase 3 after 2 submerges.**

**Open questions.** None.

## Round 37 (build 6f4010b9a, window 95, changed)

**Data.** `window95-anub-arak-25h-job2.md` and `-job3.md` (74 pulls, 73 count; r35 in, r36 not), windows 91-93's six reports
(194 pulls) as the baseline. Over all 268: `heal_mana_rows`, `race_rows`, `p3_side_rows`, `p3_wave_rows`, deaths before phase
3 with their last 6 s; windows 93 and 95 each healer cast by target and its health then; windows 92 and 95 the side Q22's
rule gives per snapshot. **Pools toc5, toc10, toc14, toc18 left out of every figure below but the deaths** (State): 61 pulls in
window 95.

**Deaths (74 pulls).** Burrower melee 1,455, his melee 245, Penetrating Cold 200, Leeching Swarm 81, Mandibles 49, Freezing
Slash 33, Shadow Strike 23, Impale 23.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q19 keeps the loop, the prompt set the round.

**r35 (mana hold): does what it says, gains little; kept.** Window 93 > 95:

| | 93 | 95 | A | B | C | hoped |
|---|---|---|---|---|---|---|
| mana, phase 3's start (93 > 95) | 64 | 67 | 65 > 70 | 66 > 64 | 63 > 66 | 80+ |
| +60 s | 36 | 40 | 40 > 40 | 35 > 38 | 33 > 41 | 50+ |
| +120 s | 15 | 18 | 18 > 21 | 12 > 14 | 13 > 19 | 30+ |
| overheal before it | 63 | 62 | 63 > 62 | 64 > 61 | 63 > 62 | under 55 |
| deaths before it, pulls that reach it | 0.85 | 0.98 | 1.32 > 0.53 | 0.62 > 1.82 | 0.56 > 0.70 | not up |
| first tank death (medians, +s) | 113 | 129 | 114 > 139 | 109 > 125 | 122 > 120 | 130+ |

- On the full, percent of mana a minute: paladin 23 > 14, shaman 23 > 16, druid 30 > 22, priest 33 > 37 (10, 10, 12, 25
  hoped); all spent 46 > 39, 48 > 43, 45 > 44, 54 > 60. Direct heals on a carrier 10-12 casts a minute a healer > under 0.5. The
  vetoes hold (Wild Growth, Chain Heal, Holy Light 4-6 a minute).
- The freed casts go where the hold lets them: Renew, shields, Rejuvenation, Regrowth, Riptide on carriers and tanks at 90%+
  (Renew on them 4.2 > 5.8 a minute), and direct heals on tanks at 70-90% (Holy Light 5.1 > 6.8). The priest spends more
  than before; overheal hardly moves, since a lasting heal is overheal too.
- Deaths before phase 3: the median 0 in both; the mean is up through two of B's pulls (toc11, a 4:06 spike on the bear, 21;
  toc2, 0:02, 6; it died so in window 92 too). Pulls lost before it 0 of 53 > 5 of 61 (failure 4); a tank died there in 16% of
  pulls (14% of 166), a median 2 s after 90% health (3.5 s), heals landing on it. No link to the hold found.
- Kills: 4 of 53 > 11 of 61 (p 0.16; 23 of 113 in 91-92, p 0.84). The first tank's +16 s is within the windows' spread
  (112, 124, 115, 130).

**Q22 (c): the baseline (r34's focus, windows 93+95 against 91+92's split, waves no tank died in).** Side 1's two dead at a
median 27 and 34 s (31 and 40), side 0's first 43 (33), its second alive at the next landing in 70% (38); two on the tank 46%
of a wave (58) and 74% (57), burrower damage on it 2.6 (3.3) and 3.7 (2.7)k/s. Paladin first dead 24 of 105 (9 of 104). In
window 95 76% of the ranged samples on a burrower sat on the rule's side: they shoot side 1 while its tank holds more (and
on ties), and the other 24% is r34's "both of side 1 first", with the paladin holding two.

**Change (Anub'arak files only).** `GetAnubarakRangedSide` (`Jobs/AnubarakTanks.cpp`) replaces `AnubarakWeakerSide`: each usable
side tank's living burrowers with it as their victim (what `--p3sides` counts), more wins, on a tie the class rank's weaker, no
weaker one (one tank, same class) the split. One usable tank: all ranged on its side, ahead of a scarab (before: split).
`GetAnubarakDpsTarget`: `anub.dps` `more`, `weak`, `rest` (`strong` is gone); melee, caps, the skull, spheres, the late wave
and every other difficulty and phase as before. The focus latch per side stays, so a half dead pick is kept when the side
comes back. No shared code; same with or without a player. Reader: `--p3sides` gives the ranged's samples on the rule's side
and that side's changes with no burrower death (1.3 a wave in window 92, 1.6 in 95: mostly the 2-1 to 2-2 while the wave
lands; no latch needed).

**Next window should show (30 pulls; r35, r36 and r37 in it).** `--p3sides`: on the rule's side 88%+ of the ranged's burrower
samples (76), `weak` and `more` 65%+ of their seconds; side 0's first dead a median +34 s or sooner (43), its second alive at
the next landing in 60% or less (70), side 1's first +28 s (27) and second +42 s (34); two on the paladin 60% or less of a
wave (74), on side 1's tank 50% (46); the paladin 3.0k/s or less (3.7), side 1's tank 3.0k/s or less (2.6). First dead tank the
paladin in no more than 15% (23). With three tanks alive the third wave kills one in 50% or less (58-86), the second 34% or
less (34). `--healmana`: r35's 67% at the start holds. r36's marks (`history`).

**Not picked.** B's toc2 bear died at 0:02 in windows 92 and 95: his first two hits, 30k and 33k, 2 s apart, no heal between.
