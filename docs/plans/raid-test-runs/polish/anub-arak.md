# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--p3sends` the waves sent under (Q23); `--healmana` the mana before it;
`--submerges` his health, the patches and the spare time per submerge;
`--p3budget` phase 3's budget and what a kill fell short by), tests in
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
each phase 3 wave must die inside its 45 s (r10). Waves land +38, +83, +128 and +173 s into it, him at 29 / 19.7 / 13.7 /
7.6%; 22% falls at +54. **A side tank dies under one burrower never, two 0.4% a second (paladin 0.14, death knight and
warrior 0.73), three 5.6%** (window 97 to the first tank death: 6,591, 9,249 and 198 s). A sent one is back 35.1 s after its
Submerge cast began, where it went under, on its tank again if that held it 10 s (33 of 37; 4 of 12 under it). Class nodes spend long
defensives on their own (r24); Icebound Fortitude, Shield Wall and Divine
Protection come back 120 s later, 2.7 waves.

**Phase 1 budget (windows 91-93, 188 phase 3s, A / B / C).** He loses P1 27.7 / 27.7 / 28.3%, P1b 23.6 / 23.7 / 24.6%; phase 3
from 5:48.6 / 5:48.8 / 5:44, the third submerge at 6:02 (spare: median 15 s, p10 7). Kills by phase 3's start: before 5:42 12 of
43, to 5:50 11 of 78, later 4 of 56, three submerges 0 of 11 (r36: 20 of 261 pulls, 5 of 140 since; led off the anchor, or two DPS
lost by 2:33 or 4:05).

**What kills raids: phase 3's race (budget: the boss doc's Known gaps; windows 96-97, 139 pulls; window 100 the same but the ranged).**

- Per design A / B / C, k/s up to the first tank death (median +117 / +130 / +145 s in window 100): the raid 161 / 162 / 167, him
  94 / 98 / 101, burrowers 66 (3.0M a wave, 45 s apart), the swarm gives back 53 / 54 / 50, he keeps 43 / 44 / 49; from 22% on 47 to
  a first tank death 64 s later at 12.7%, a side tank under two 84 of those side seconds, three 1.2.
- Swarm: tanks 21-23, Cold carriers 7, the rest 23-24. Tanks: the main tank by attrition (32%), side ones under pairs (above);
  Expose Weakness falls off only with none on it for 10 s. Kills against wipes under 6%: the raid's damage (+2%), burrower melee on
  tanks (5.1 to 5.9k/s), the first tank death (+177 to +153 s), not healers' mana. Paladin, shaman and druid run dry at +150 s.
- The ranged fall from 8.6k/s each (phase 1) to 7.3 after +60 s (6.9 before r38): 2 s lost a ranged per burrower death it shot
  (Q22 and Q21 put all 8-10 on one; Q24), 6 on a side's last burrower against 8 on him and 8-10 on a pair.
- B: no cat druid, side 1 a warrior, 2 to 3 long defensives a death less.

**Compositions on 6b58fc1e0 (window 100, r38's code, 66 pulls).** Clean / kills / pulls A 4/5/21, B 2/3/24, C 3/7/21. Last four
builds: A 4/5/21, 1/4/22, 2/2/24, 2/5/23; B 2/3/24, 0/1/26, 1/2/20, 0/2/25; C 3/7/21, 0/3/24, 1/4/23, 2/5/25. toc5, toc10,
toc14, toc18 were re-geared after window 95 (death knights wore the wrong role's gear): **leave them out of any comparison
with windows up to 95.**

**Open failures, ranked.**

1. Phase 3 is 30-37k/s short (above): stuck as plain tuning since r7; Q23 and Q24 built r39. Burrower melee 17.8 deaths a pull.
   Untried: a side tank keeping its patch between itself and its burrowers (a crossing takes them 11 s, it walks round in 7), no
   swings, no damage on them; a plan change.
2. The healers' mana: r32, r35; more at phase 3's start no longer separates kills. Untried: the top-off line by what a tank
   holds (90% with two, 70% with one or none: 11% of tank heals).
3. The bear main tank, 47k health against 53-56k, dies first in 19 of B's and C's 86 in windows 92-93 on his melee
   under the swarm, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. Pulls lost before phase 3: 2 of 137 in windows 96-97, 3 of 66 in 100.
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of
   him a phase 1. Most planned `patch+hand`, no Hand went.
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
7. Side merge (window 78 toc14, toc15). 8. Penetrating Cold 3.4 a pull (1.6 non-tanks before the first tank).
9. Shadow Strike 0.3 a pull, 2 s pile-ups. 10. Older: r11's DPS pulls off side tanks (r12); Q14's stand within 3.5 yd of a patch centre.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up. Half works.
- r5 (Q2): heroic tank jobs by class. r6: main tank keeps 120 s+ defensives at
  50%+ until `Swarm`, in it while one of its own runs; no snare taunts. Work.
- r7: open Shadow Strike duty skips job tanks. r9 (Q6): phase 3 melee take the
  phase 1 leftover (`left`). r11 (Q7): held means melee range. Work; r11 mixed.
- r15: the druid main tank stays in bear form. r16 (Q10): the late wave is left
  to its side tanks. r17: side holds turn 14 yd apart. Work; kept.
- r18 (Q11, Q12): submerge stand-in, Submerge stun duty. r20 (Q13 a): scarab
  victims stand at the gather. r22 (Q14): side melee in the submerge. Work.
- r26: the Cold self save skips a kept long one. Works.
- r29: area stuns on a victim's Shadow Strike casters; warriors keep
  Shockwave for it. Works. r30: Holy Wrath back on cooldown. Works.
- r31: Shadow Strike stopped in its last 2 s (Q20 a); kept by the user. r33: its stoppers by reach, cost and own cast. Works.
- r32: cat druids' Innervate outranks Cat Form; mana cooldowns from 70%; warrior tanks shout burrowers and him. Works, kept.
- r34: a queued Cleave isn't picked again: works, kept. Its focus (Q21 a, all ranged on the weaker side): worse for the
  paladin, replaced by r37.
- r35: `anubarak mana hold` before `Swarm`; carriers' direct heals from 70%, one at a time. Gains little; kept.
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Works, kept: third submerges 9 of 114 to
  3 of 121.
- r37 (Q22 c): heroic phase 3's ranged on the side whose tank holds more. Tanks live longer, the raid deals less; kept, Q24 bounds it.
- r38: warlocks Life Tap in the swarm; `death pact`, idle `deterrence`, the elemental's `water shield` and Hand of Freedom
  on a tank standing still held there. Works, kept: wands 0, kills 8 of 72 > 15 of 66.
- r39 (Q23 a, Q24 a): from 22% waves sent under (`AnubarakSends`); a side's last burrower is its melee's. Judge next window; back
  Q23 out if a send costs 300k or more (1.2M a wave), or tanks die sooner after 22% than +64 s.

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
- r29: add tanks by guide class; party layout; ignoring waves once low.
- r32: melee on him at the Berserk pace as a cause; Hymn of Hope. (Its phase 3 Submerges and Light: now Q23, Q25.)
- r34: B's threat; r32's shout as what won A and C. r35: healers' idle time.
- r37: the bear's Enrage as why he dies; the mana hold as why a side tank dies before phase 3; a latch on the rule's side.
- r38: no HoTs on the raid (6-7 die a pull); holding area spells (better on a pair); the last wave at 9-13% left alone (+0-1 of
  10); priests' mana before phase 3; more attack speed slows; the ranged's walk to their stands moved into phase 1.
- r39 (replayed): sending a wave at once (four on a tank 45 s on: 7 kills of 100 against 57-67), one of each pair early, a hold
  behind the patch for the landing itself (a taunt past 32 yd is lost at 3 s in 30%), Heroism moved (one a pull, its damage counts alike).
- r36: patches as a third submerge's cause; the burst hold; ranged damage dipping as a phase 1's last burrower dies; a
  plan change for the margin (a late phase 3 kills 4 of 56).
- r33: "unstopped" as the late stop's cost; the burrower guard blocking a due kick; two stops racing.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever the deaths.
Every "user call" in the boss doc (east tank pair, the push, focus at 6+ stacks, Heroism in phase 3, the raid stays low and cancels
no stamina buff ...). r1's keep. Q2: one code path with or without a real player, a human tank keeps the flag's job. Q3: no
re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11 built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work phase 1's
damage on him; a new failure needs no stuck waiver. Q12-Q16 built r18-r24 (above); Q17 (a) backed out r27. Q18 (a), Q19: five
healers at 25H stay; Anub'arak stays in the loop, checked against the web guides (`tools/guides/sources/toc.json` slug
`anub-arak`). Q20 (a): **the late Shadow Strike stop stays, later rounds don't back it out**. Q21 replaced by Q22 (c): in heroic
phase 3 all ranged DPS shoot the side whose tank holds more burrowers, the weaker tank's on a tie (paladin strongest, then death
knight, warrior, druid); melee keep their split. **2026-11-30: the raid should reach phase 3 after 2 submerges.**

**Built r39 (2026-11-30).** Q23 (a) yes: from his 22% a phase 3 wave is held off Permafrost, shot to 79% and left to burrow. Q24
(a) yes: ranged shoot a side only while its tank holds two or more, its last burrower is for that side's melee. **Q25 no: Light
and Vampiric Embrace stay** ("will likely just lead to healers getting overwhelmed and raid dying due to the absence of passive
healing"); don't touch passive healing, don't ask again. No open questions.

## Round 39 (build 6b58fc1e0, window 100, changed)

**Data.** Window 100's two reports (66 pulls, r38), window 97's (72, r37) as the baseline, 138 traces; over them each phase 3
burrower's life second by second, side tank deaths by the burrowers on it, every Submerge cast and what broke it, taunts and what
they kept, the layouts at 141 landings. No pull before window 96 compared (toc5, toc10, toc14, toc18). Deaths, window 100: burrower
melee 1,173, his melee 201, Penetrating Cold 163, swarm 99, Mandibles 28, Shadow Strike 23, Freezing Slash 21, Impale 16.

**Stop rules.** Not polished. The prompt set the round: the user's answers.

**r38 (Life Tap, wasted global cooldowns): works, kept.**

| | window 97 | window 100 | hoped |
|---|---|---|---|
| wands a warlock, Life Taps a warlock-minute, mana at +90 s | 7.6, 2.4, 17% | 0.0, 7.1, 62% | 2, 2+, 35% |
| warlock / non-tank deaths before the first tank's, a pull | 0.15 / 1.53 | 0.19 / 1.44 | 0.18 |
| ranged 60-120 s A / B / C, k/s | 6.9 / 7.1 / 6.9 | 7.4 / 7.0 / 7.7 | 7.6 |
| raid 60-120 s A / B / C | 158 / 160 / 161 | 162 / 156 / 166 | 165 |
| Death Pacts, Freedoms, Deterrences a phase 3, Water Shields a minute | 2.1, 17, 1.8, 4.3 | 0.5, 8.2, 0.1, 0.7 | 0.3, 7, 0.3, 1 |
| first tank dead, mean, A / B / C | 142 / 129 / 134 | 125 / 127 / 129 | |
| kills of 10 A / B / C | 1.8 / 0.4 / 1.3 | 2.4 / 1.3 / 3.3 | 2.4 / 1.3 / 2.2 |

B's ranged did not gain. Kills 8 of 72 to 15 of 66 (p 0.11).

**Q23's details, from the traces.**

- *How often he does it.* A wave lands each 45 s, a sent one is back after 35.1 (2 s cast, 33 under): sent as it arrives it is back
  (+50) on the next landing's contact (+51), four on each tank, and after under 10 s on its tank it comes back on a healer. At his
  19.7% and about 85k/s kept he lives some 80 s past the 7:07 landing: that wave goes once, at most twice, the 7:52 one once.
- *So when.* A pair costs a death knight 0.7% a second, three 5-9%, one nothing: the tank may hold two, the third makes the ranged
  send one first (up + back within 8 s + landing within 12 s). Replayed over window 100's health at that landing, its rates and the
  death rates, a kill if he dies within 12 s of the first tank death, kills of 10 A / B / C: killing waves 1.4 / 0.5 / 1.9 (real
  2.4 / 1.3 / 3.3), this 4.5 / 3.3 / 5.6 with a tenth of the casts broken, 5.2 / 3.7 / 6.0 with none, 3.0 / 2.1 / 4.3 with a
  quarter. Flat in the leads (8, 12 s) and the 4.5% stop; one of each pair early, or the weaker side's, loses 0-1.
- *Where.* Landing waves are still met on the patch's rim (taunts over 32 yd are lost at 3 s in 30%, 4% under it), then led 16+ yd
  off every patch, 16-24 yd from the rim, 19 off him, 34 from healers (its tank stays there for those coming back, and for a landing
  while it holds an older one). They crawl off the patch while it is out of reach.
- *A wave on Permafrost at 22%* is killed there; if a sent wave's pick-up takes its tank off the patch first, its rest go under free.
- *The tank under 9 stacks:* it holds at most two either way; nothing else. *Main tank:* stays on him. *Healers, paladins:* stands
  unchanged (holds within their reach), Holy Wrath and other stuns wait while one goes under. *Cooldowns:* none moved; Heroism is
  one a pull (+15 s), its damage counts alike at 22%; potions go at the pull, one a combat.
- *Area damage:* only DPS bots' within 10 yd of one not due; a burrower already under 80% can't be hurt out of its cast (152 of the
  190 not stunned or killed went under), stuns and knock backs can: Shadowfury, Holy Wrath, Kidney Shot, Shockwave broke them.

**Change (Anubarak files only; heroic phase 3, same with or without a player, a human side tank's side is killed as before).** New
`AnubarakSends`, `AnubarakSendPlanner.h` (nativetest). Side tank hold, pick and Holy Wrath, strike duties, burrower guard, owners of
those under, `GetAnubarakRangedSide` (Q24: a side under two is `last`), `last` and `send` picks. Reader: `--p3sends`; `--p3sides`
counts Q24's rule and no bot dead before the wave; a burrower's Permafrost reach 9.4 yd. No shared code.

**Next window should show** (`--p3sends`, against window 100 from 22% on): he keeps 65k/s+ to the first tank death (47), that death
85 s+ after 22% (64), him at 6% or less (12.7); 85% of Submerge casts under, 85% of those back on the same tank, 230k or less a
send; three or more on a side tank 8 s or less a pull (1.2, shorter lives), no four; `unpicked` sends a fifth or less. Before 22%:
`last` and `boss` in `--p3sides`, raid 10-60 s no lower than 184. Non-tanks dead to burrowers before the first tank death no more.
Kills of 10 A / B / C 4.5 / 3 / 5.5. **Back Q23 out** at 300k+ a send, under half the casts under, or he keeps under 47k/s from 22%;
re-time it, not out, if tanks die as a wave comes back with three on one.
