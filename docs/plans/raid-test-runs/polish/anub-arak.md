# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--healmana` the mana before it; `--submerges` his health, the patches and
the spare time per submerge; `--p3budget` phase 3's budget and what a kill fell
short by), tests in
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

**Third submerges (r36).** 20 of 261 in windows 91-95, 5 of 140 since: led off the anchor he stood on, else two DPS lost to
the spike and scarabs by 2:33 or 4:05. Not patches. Lost on the clock: a kill takes 157-249 s of phase 3.

**What kills raids: phase 3's race (budget: the boss doc's Known gaps; windows 96-97, 139 pulls, 16 kills).**

- Per design A / B / C, k/s up to the first tank death (median +135 / +131 / +131 s): the raid 161 / 162 / 167, him 94 / 98 / 101,
  burrowers 66 (3.0M a wave, 45 s apart), the swarm gives back 51 / 54 / 53, he keeps 43 / 44 / 49. Half the pulls fall 14 / 24 /
  16k/s short of a kill before half the raid is dead, 8 of 10 37 / 33 / 29.
- Swarm: tanks 21-23, Cold carriers 7, the rest 23-24 (HoTs 4.3, their health at its start 3.6, Judgement of Light 3.5, Healing
  Stream 2.1, Vampiric Embrace 1.4, Leader of the Pack 1.3, Glyph of Holy Light 1.1, Ancestral Awakening 1.0).
- Tanks: side ones die under two or more burrowers (90 of 91; three or four in a third), the main tank by attrition (32%). A
  held pair swings 4 times as much as one (Spider Frenzy); Expose Weakness falls off only with none on it for 10 s.
- Kills against wipes under 6%: the raid's damage (+2%), burrower melee on tanks (5.1 to 5.9k/s) and the first tank death (+177
  to +153 s); not healers' mana at phase 3 (322 to 323%), deaths before it or the swarm. Paladin, shaman and druid run dry at
  +150 s, priests don't (13-35%): they are short of global cooldowns, not mana.
- The ranged fall from 8.6k/s each (phase 1) to 6.9 after +60 s on any target: warlocks dry (r38), 2 s lost a ranged per
  burrower death it shot (Q22 and Q21 put all 8-10 on one), 6 on a side's last burrower against 8 on him and 8-10 on a pair.
- B: no cat druid, side 1 a warrior, 2 to 3 long defensives a death less.

**Compositions on a0e2d1def (window 97, r37's code, 72 pulls).** Clean / kills / pulls A 1/4/22, B 0/1/26, C 0/3/24. Last four
builds: A 1/4/22, 2/2/24, 2/5/23, 1/3/22; B 0/1/26, 1/2/20, 0/2/25, 0/0/20; C 0/3/24, 1/4/23, 2/5/25, 0/1/20. toc5, toc10,
toc14, toc18 were re-geared after window 95 (death knights wore the wrong role's gear): **leave them out of any comparison
with windows up to 95.**

**Open failures, ranked.**

1. Phase 3 is 30-37k/s short (above): stuck as plain tuning since r7; Q23-Q25 asked. Burrower melee 19.7 deaths a pull.
2. The healers' mana: r32, r35; more at phase 3's start no longer separates kills. Untried: the top-off line by what a tank
   holds (90% with two, 70% with one or none: 11% of tank heals).
3. The bear main tank, 47k health against 53-56k, dies first in 19 of B's and C's 86 in windows 92-93 on his melee
   under the swarm, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. Pulls lost before phase 3: 5 of 61 in window 95, 2 of 137 in 96-97. Watch.
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of
   him a phase 1. Most planned `patch+hand`, no Hand went.
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
7. Side merge (window 78 toc14, toc15). 8. Penetrating Cold 3.4 a pull (1.6 non-tanks before the first tank).
9. Shadow Strike 0.4 a pull, 2 s pile-ups. 10. Older: r11's DPS pulls off side tanks (r12); Q14's stand within 3.5 yd of a patch centre; reader
   `BURROWER_PERMAFROST_REACH` assumes reach 0.389.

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
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Works, kept: third submerges 9 of 114 to
  3 of 121.
- r37 (Q22 c): heroic phase 3's ranged on the side whose tank holds more burrowers. Does what it says (92% on the rule's side);
  tanks live longer, the raid deals less; kills no different. Kept by the user's answer, Q24 asks.
- r38: warlocks Life Tap in the swarm; `death pact`, idle `deterrence`, the elemental's `water shield` and Hand of Freedom
  on a tank standing still held there. Judge next window.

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
- r32: melee on him at the Berserk pace as a cause; Hymn of Hope. (Its phase 3 Submerges and Light: now Q23, Q25.)
- r34: B's threat; r32's shout as what won A and C. r35: healers' idle time.
- r37: the bear's Enrage as why he dies; the mana hold as why a side tank dies before phase 3; a latch on the rule's side.
- r38: no HoTs on the raid (replayed, 6-7 die a pull; its line at 900 health saves 0.7k/s); holding area spells (better than
  single targets on a pair); the last wave at 9-13% left alone (+0-1 of 10); priests' mana before phase 3; more attack speed
  slows (0.2k/s); the ranged's walk to their stands moved into phase 1 (costs the same there).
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

**Answered (2026-11-30).** Q23 (a) yes: from his 22% a phase 3 wave is held off Permafrost, shot to 79% and left to burrow. Q24 (a)
yes: ranged shoot a side only while its tank holds two or more, its last burrower is for that side's melee. Both to build in round
39. Q25 no: Light and Vampiric Embrace stay ("will likely just lead to healers getting overwhelmed and raid dying due to the
absence of passive healing"). No open questions.

## Round 38 (build a0e2d1def, windows 96 and 97, changed)

**Data.** The four reports (window 96 68 pulls, r36; window 97 72, r37), windows 91, 92, 93, 95 as the baseline, 404 pulls in
all. Over them: each swarm tick charged to what had healed its victim (`--p3budget`), damage by role, target and 3 s of a
wave, healers' mana by spell and target, tank deaths, burrower Submerges, every replay below. toc5, toc10, toc14 and toc18
left out of anything against windows up to 95. Deaths, windows 96 / 97: burrower melee 1,313 / 1,419, his melee 263 / 298,
Penetrating Cold 225 / 257, swarm 86 / 79, Shadow Strike 33 / 20.

**Stop rules.** Not polished. The prompt set the round: step back.

**r36 (the anchor drag): works, kept.** `--submerges`: idle legs 150 (114 pulls) to 0 (121), third submerges 9 to 3; A 2 of 41,
B 0 of 38, C 1 of 42. P1 27.8 / 27.7 / 28.2% (p10 26.3), phase 3 from 5:49 / 5:44 / 5:42, under 7 s to spare in 4 of 120
(hoped 5:46, 1 of 10).

**r37 (Q22 c): built right, no better; kept as the user's answer, Q24 asks.**

| | split (91-92) | Q21 (93-96) | Q22 (97) | hoped |
|---|---|---|---|---|
| ranged on the rule's side | 64% | 75% | 92% | 88+ |
| side 0 / side 1 first dead, s | 33 / 31 | 43 / 27 | 37 / 27 | 34 / 28 |
| second alive at next landing, side 0 / 1 | 38 / 30% | 72 / 8 | 69 / 51 | 60 / - |
| two on the tank, side 0 / 1 | 57 / 58% | 74 / 46 | 67 / 47 | 60 / 50 |
| burrowers on the tank, k/s | 2.7 / 3.3 | 3.6 / 2.6 | 3.4 / 2.8 | 3.0 / 3.0 |
| raid, 10-60 s of phase 3, A / B / C | 192 / 185 / 194 | 185 / 181 / 186 | 186 / 180 / 188 | |
| first tank dead, mean, A / B / C | 132 / 91 / 125 | 132 / 116 / 133 | 146 / 124 / 133 | |
| third wave kills a tank, A / B / C | 53 / 100 / 50% | 64 / 78 / 55 | 38 / 89 / 92 | 50 |
| kills, A / B / C | 11/38, 1/34, 11/41 | 10/60, 3/51, 10/60 | 4/20, 0/22, 3/22 | |

Kills: split against both p 0.08; no design alone under 0.2. It costs 3% of the raid's damage (each death idles the 8 ranged on
it 2 s) and buys tanks 8-14 s (B 33, with r33-r36 in it).

**The budget and the levers** (budget in State; replay: his health per second less x k/s, a kill if he is dead before half the
raid is; kills of 10 A / B / C, windows 96-97, now 1.3 / 0.7 / 1.5): +5 2.1 / 1.0 / 1.9, +8 2.8 / 1.9 / 2.7, +10 4.1 / 1.9 /
3.1, +15 5.2 / 2.6 / 4.6, +20 5.6 / 3.9 / 5.7, +30 7.3 / 7.3 / 8.0.

1. Late waves sent under instead of killed (Q23): 3.4 / 1.2 / 3.1 more kills of 10, alone.
2. The swarm's food on the raid: 18 of 23k/s is more than it needs; reachable 4.5 (Q25), HoTs 0.7.
3. Ranged damage: warlocks' mana 4 (built), target changes 4-5 (Q24), wasted global cooldowns 2.5 (built).
4. Healers' mana, tanks' top-off, potions, Heroism's second, resistance: under 1k/s each.

**8 of 10 can't be reached at this gear by tuning:** it needs 37 / 33 / 29k/s more on him (his health is 1.3 times the DB's by the
server's setting, 16 of it), tuning found 6-7: 2-3 kills of 10. With Q23, Q24 and Q25 yes 6.5 / 5.4 / 7.4; 8 in each only if the
tanks also live 15 s longer, which Q23 should buy (a tank's burrower damage a wave 153k to about 40k, stacks gone each time)
and nothing has shown yet.

**Change (Anub'arak files only, every difficulty, same with or without a player).** `GetAnubarakManaTopUp` in `Swarm`: a warlock
bot under 60% mana with no Penetrating Cold Life Taps when 1.2k health (the `hot` line) is left; the class tap needs 45%.
Blocks in `Swarm`: `death pact` (joins the self save hold), `deterrence` with no burrower on the hunter, a DPS shaman's
`water shield` from 30% mana, `hand of freedom on party` for a tank standing still. Reader: `--p3budget`. No shared code.

**Next window should show.** `--p3budget`: wands a warlock 2 or less a phase 3 (7.4), 2+ Life Taps a warlock-minute, its mana at
+90 s 35%+ (17); ranged 60-120 s 7.6k/s+ (7.0); raid 60-120 s 165+ (159 / 159 / 162). Per phase 3: DPS Death Pacts 0.3 (2.1),
Hands of Freedom 7 (17), Deterrences 0.3 (1.8); elemental Water Shields 1 a minute (4.3). Warlock deaths before the first tank's
no more than 0.18 a pull. Kills about 2.4 / 1.3 / 2.2 of 10.

**Q23. Phase 3's late waves: send them under instead of killing them?** A burrower off Permafrost under 80% health burrows (2 s),
is away 34-37 s (45 seen) and comes back full. Killing a wave costs 3.0M, 41% of the raid's damage; sending it under 0.6-0.9M
every 40 s. From a given health of his, the side tanks would hold a landing wave off Permafrost, the ranged take each burrower
to 79% and stop, nobody stuns the burrowing, all else on him. (a) from his 22%, normally the 7:07 wave: recommended; 4.7 / 1.9 /
4.6 kills of 10 at 0.9M a wave (5.4 / 3.0 / 5.5 at 0.75M, 1.9 / 0.7 / 1.7 at 1.2M); with r38 5.8 / 3.7 / 6.1. (b) from 17%, the last
wave: 4.3 / 1.9 / 3.6. (c) every phase 3 wave: 2.3 / 0.7 / 2.5. (d) no.

**Q24. The ranged in phase 3 (Q22)?** (a) They shoot a side only while its tank holds two or more; its last one is for that side's
melee and they go to him: recommended, about +4-5k/s, with r38 4.1 / 1.9 / 3.1 kills of 10. (b) Back to the split by side: +5k/s,
tanks die 8-14 s sooner (B 33), about even. (c) Leave Q22.

**Q25. Less swarm food in phase 3?** Paladins judge Wisdom for Light (3.5k/s to non-tanks, 0.4 to tanks; every melee keeps 0.5-1.4k/s of
other healing against the 0.2 it needs) and the shadow priest drops Vampiric Embrace (1.4): (a) both, recommended: +4.5k/s, with r38
4.1 / 1.9 / 3.1 kills of 10; (b) only Light, +3k/s; (c) leave both (your calls of 2026-11-04 and -05).
