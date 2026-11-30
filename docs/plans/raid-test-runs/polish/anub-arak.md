# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side; `--healmana` the mana before it), tests in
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
B resto druid, C holy paladin. All Alliance. The user's raid (all bots but
Deathsong, a human DK DPS; Horde; bear on him, side tanks Bulwark (paladin) and
Felesta (DK); holy paladin, Prayer, Tree, Elemena) killed 25H on the old core:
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

**Phase 1 budget (r14-r19).** He loses P1 30.7 / 29.2 / 30.5% and P1b 25.4 / 25.9
/ 27.1% (window 70 medians, four healers), the kills CT, CU, CV 27.3-31.4 /
25.0-26.1. P1c runs a median 57-66 s with five healers (window 81), 43-55 with
four.

**What kills raids (194 pulls of windows 91-93, 27 kills; the boss doc's first Known gaps).** Tank survival under phase
3's second and third wave, behind it the healers' mana; not damage.

- Damage: kills and wipes deal the same; waves take 67k/s, the swarm gives him back 52k/s (tanks 21.5, Cold carriers
  7, the rest of the raid 24), so a kill takes 157-236 s of phase 3.
- Tanks: the first dies a median +112, +116, +109 s (windows 91, 92, 93); with all three alive at its landing the
  first wave loses one within 45 s in 22, 8, 8%, the second in 42, 43, 43%, the third in 59, 65, 86%. First dead in 92
  and 93: side 1's 40 and 38, the main tank 18 and 10, the paladin 6 and 13. A side tank dies under two burrowers at 9
  Expose Weakness, 57-65% health in its last 10 s, burrowers 7k/s and the swarm 4.5k/s against 9k/s of heals; the main
  tank by attrition (46-51%).
- **A held pair swings 4 times as much as one** (Spider Frenzy), so the seconds with two on a tank decide its damage:
  58% of a side tank's phase 3 time. Pick to first death 16-21 s; the pick comes 11 s (side 1) and 13 s (side 0) in.
- Mana: 62% at phase 3's start in every composition (the class `save mana` rule starts at 60%), 35% +60 s, 17% +120.
  Before it 58-69% of all healing is overheal and half of the mana goes on members who need none (r35). Healers are
  never idle (2-7%). Pulls entering with the most mana killed 11 of 40, with the least 4 of 40.
- B (1 of 63): no cat druid; side 1 a warrior, first dead in 45 of 61, on 1.9 long defensives a death (DKs 5.7-7.2).

**Compositions on 59d5574f9 (window 93, r34's code, 62 pulls).** A, B, C 1/3, 0/0, 0/1 (clean / kills) of 22, 20, 20.
Last four builds (clean/kills/pulls): A 1/3/22, 4/6/23, 3/5/20, 0/0/10; B 0/0/20, 0/0/23, 0/1/20, 0/0/10; C 0/1/20,
3/4/25, 3/7/21, 0/0/10. Need 8 of 10 each.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck, left by Q9 (picked r7-r13); r32's and r35's mana and Q21 (r34, Q22 asked) work on
   it. Burrower melee 22.2 deaths a pull (19.3).
2. Healers at 62% as phase 3 starts, 35% at +60 s, 17% at +120 (picked r32, r35).
3. The bear main tank, 47k health against 53-56k, dies first in 19 of B's and C's 86 in windows 92-93 on his melee
   under the swarm, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
5. Side merge (window 78 toc14, toc15). 6. Waves outliving into the next: the paladin's two, under Q21.
7. Penetrating Cold and the swarm on non-tanks (Cold 2.7 a pull).
8. Shadow Strike 0.42 a pull; the landed ones left are 2 s and shorter (0.45), from pile-ups.
9. A side 1 DK marked in the first submerge dies to the spike (window 87 toc16, toc18). Watch. 10. Freezing Slash 22,
   Impale 19, Mandibles 18 in 62. Watch (r35 heals less before phase 3).
11. Older: r11's DPS pulls off side tanks (r12); Q14's stand within 3.5 yd of a patch centre; reader
   `BURROWER_PERMAFROST_REACH` assumes reach 0.389; paladins' class Hand of Freedom on side tanks on their patches,
   2 casts a minute each.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up facing its burrowers on Permafrost. Half works.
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
- r32: melee on him at the Berserk pace as a cause (a second wave kills a tank 67%
  under 5% of it, 72% at 30%+); the paladin judging Light in phase 3 (its
  judgements on burrowers a minute as before); letting phase 3 burrowers submerge
  under 80% (two waves' returns meet: 4 on a tank, 8 times a pair's swings);
  Hymn of Hope (feeds DPS casters before phase 3, 8 s of a healer in it).
- r34: B's threat (above); r32's shout as what won A and C (C has no warrior tank, and gained most).
- r35: blocking the ranged's area spells in phase 3 (9-11k/s over the pair and him against 6-9k/s on one: the pair
  would shrink sooner, he would lose his share); Judgement of Light and HoTs on the raid as swarm food (user calls;
  a non-tank needs 0.2-0.3k/s); healers' idle time.
- r33: "unstopped" as the late stop's cost (of 145 in window 89, 60 burrowers died mid cast, 44 were ended by Spell
  Lock or Silencing Shot, 21 landed); the burrower guard blocking a due kick (no veto in 108 pulls); two stops racing.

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
other side's; melee stay; this replaces the DPS split by side for ranged in heroic phase 3 only.

**Open questions.** Q22 (round 35): Q21's focus keep, back out, or the side with more burrowers.

## Round 35 (build 59d5574f9, window 93, changed)

**Data.** The four reports of windows 92 (71 pulls, r33) and 93 (62, r33 and r34), window 91's 61 (r32) as the
baseline. Over all 194: `race_rows`, `p3_side_rows`, `p3_wave_rows`, `strike_stops`, tank deaths with their last 10 s,
burrowers on each tank per snapshot, swarm damage by victim, heals by spell and target, healers' casts, mana drops and
state per sample, burrower health curves per side, ranged damage per spell.

**Deaths (window 93, 62 pulls).** Burrower melee 1,379, his melee 220, Penetrating Cold 166, Leeching Swarm 61, Shadow
Strike 26, Freezing Slash 22, Impale 19, Mandibles 18.

**Stop rules.** Not polished. Failure 1 stuck under Q9, Q19 keeps the loop; the prompt set the verdicts.

**Kills by build (Fisher).** 91 > 92 (r33 in): 13/61, 10/71, p 0.36 (A 5/20, 6/23; C 7/21, 4/25). 92 > 93 (r34 in): 4/62,
p 0.17. 91+92 > 93: 23/132, 4/62, p 0.046; A and C 22/89, 4/42, p 0.059; B 1/43, 0/20. First tank death, log rank: 91 v
92 p 0.75, 91+92 v 93 p 0.105.

**r33 (late stops by reach): works, kept.** Landed 4 and 8 s strikes 0.41 > 0.13 > 0.03 a pull (0.2 hoped), all landed
0.74 > 0.46 > 0.48, killed 0.64 > 0.41 > 0.42; 4 s casts landed or run out 2.0 > 0.4 > 0.3%. Not behind the fall: it
saves deaths, and the first tank dies no earlier (+112 > +116 s).

**r34's Cleave: works, kept; B doesn't gain.** B's warrior in phase 3, a minute: Cleave 176 > 29, Shield Slam 1.6 > 5.5,
Revenge 1.0 > 3.8, global cooldowns about 17 > 25 (28 hoped), dealt 2.0 and 2.2 > 2.4k/s (3 hoped). Its first death
+112, +99 > +108 s, kills 1/43 > 0/20. It can't touch A and C, where the kills fell.

**r34's focus (Q21 a): does what it says, costs more than it gives.** Waves no tank died in, window 92 > 93:

- Side 1: its two dead 31 and 39 > 27 and 34 s after the landing (20-25, 30-35 hoped); burrowers 3.6 > 2.8k/s on its
  tank, two on it 58 > 49% of its time.
- Side 0, the paladin: 33 and 42 > 43 and 49 s (37, 45 hoped), the second alive at the next landing in 49 > 79%;
  burrowers 3.1 > 4.2k/s on him (A 3.3 > 4.9), two on him 55 > 70%. Both tanks together 6.7 > 7.0k/s.
- First dead the paladin 11 of 118 > 13 of 61 (p 0.036; the cap was 20%), side 1 40 of 67 > 38 of 61 (under half hoped).
  With three tanks alive the second wave kills one in 43 > 43% (35 hoped), the third in 65 > 86% (50 hoped; 91+92 v 93
  32/51, 20/23, p 0.053). 3+ on a side tank no oftener (2-3%).
- Why: a held pair swings 4 times as much as one, so what counts is each side's seconds with two up. One side after the
  other: T and 3T (T: one burrower's death under all ranged); the split: 2T and 2T; one of each in turn: T and 2T.

So: r33 and the Cleave fix cleared; the focus moved the damage to the paladin and fits the third wave's losses; the
fall in kills alone is within chance.

**Q22 to the user.** I recommend (c). Where should Anub'arak's ranged DPS shoot in heroic phase 3? Since your Q21 (a) they
kill both burrowers of the weaker side tank (death knight, or B's warrior) before they shoot the paladin's two. The
weaker tank is safer: burrowers hit it for 2.8k a second, 3.6k before. But the paladin's two live about 10 s longer, and
he takes 4.2k a second, 3.1k before. He was the first tank to die in 13 of 61 pulls (11 of 118 before), and phase 3's
third wave killed a tank in 20 of the 23 pulls that reached it with all three tanks alive (32 of 51 before). Kills went
from 23 of 132 to 4 of 62; that alone can still be luck. Two burrowers side by side swing twice as fast, so a pair hits
four times as hard as one, and killing one of each pair early matters most.

- (a) Keep it. (b) Back to the split: half the ranged on each side.
- (c) All ranged shoot the side whose tank holds more burrowers, the weaker tank's when equal: one of the weaker tank's,
  one of the paladin's, the weaker tank's last, the paladin's last. Each tank's pair should break as early as under (a)
  for the weaker tank and as under (b) for the paladin.

**Failure picked: 2, the healers' mana.** Healers bring 62% to phase 3 in every composition. `--healmana` (new), windows
91-93: before phase 3 they spend 35-60% of their mana a minute, half of it on members who need no heal (a tank at 90%+,
a Cold carrier at 70%+, anyone else at 85%+): paladin 21-26, priest 29-37, shaman 20-28, druid 26-34% a minute. 58-69% of
all healing is overheal (P1 12.3k/s healed, 27.4 over). Rejuvenation and Wild Growth blankets, shields and HoTs on
healthy members, Chain Heal and Holy Light at 85%+ from the class "almost full" lines (92% here), five healers on one
carrier. The class `save mana` rule (`ConserveManaStrategy.cpp:57`) starts at 60% mana, so that is where they stop.

**Change (Anub'arak files only).** `AnubarakManaHoldMultiplier` (`anubarak mana hold`): heroic, before `Swarm`, a healer
bot's class heal on such a member is zeroed, the marked kiter never; on a tank or carrier HoTs, shields and Prayer of
Mending still go. `GetAnubarakPenetratingColdHealTarget`: in heroic the direct heal from 70% (90, as a marked carrier
still), skipping one another healer's cast is heading for; the cover as before. Reader: `--healmana`, `--p3sides` `2+ on
it`. No shared code.

**Next window should show (30 pulls).** `--healmana`: mana at the last phase 1's end 80%+ (62), overheal under 55% (58-69),
on the full paladin and shaman under 10, druid under 12, priest under 25% a minute. `--race`: 80%+ at phase 3's start (62),
50%+ at +60 s (35), 30%+ at +120 (17), heals on tanks with overheal 38k/s+ at +80-120 s (32). No more deaths before phase
3: 1.1-2.7 a pull, Cold and Impale not up. The first tank death +130 s+ (+109); kills by composition. Unmoved: strikes.
