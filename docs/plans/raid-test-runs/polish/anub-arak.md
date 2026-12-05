# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--p3sends` the waves sent under (Q23); `--p3leads` each phase 3 pick-up's walk; `--healmana` the mana before it;
`--submerges` his health, the patches and the spare time per submerge; `--spheres` and `--spike` a tank patch spent in phase 2
(`gone` rows; the spike's yards to each tank patch at every mark);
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
7.6%; 22% falls at +47, kills at +133. **A side tank dies under one burrower never, two 0.4% a second, three 5.6%** (window 97).
A sent one is back 35.1 s after its Submerge cast began, where it went under, on its tank again if that held it 10 s and lives.
Class nodes spend long defensives on their own (r24); Icebound Fortitude, Shield Wall and Divine Protection come back 120 s
later, 2.7 waves. Phase 3 starts 5:47 / 5:44 / 5:41 (A / B / C), the third submerge would come at 6:02.

**What kills raids: the first tank death in phase 3 (window 108, r40, 59 pulls, 10 wipes, 7 kills over 5 deaths).**

- A side's tank patch lost in phase 2 (r41, Q26): 7 pulls, 5 wipes, 173 deaths; for good in 3 (toc15, toc28, toc30: no sphere
  left), its side bare, its burrowers never a focus, its tank dead 26-61 s into phase 3. Window 107: 3 pulls, 3 wipes.
- On the hold under a pair after 22%: 8 pulls, 145 deaths, 3 wipes; 7 of the 8 side 1, 6 with him under 6% (4 past the sends'
  4.5% stop) and the healers dry (mana 64 / 38 / 20% at +0 / +60 / +120 s).
- The opener (r8): phase 3 starts on the push's wave with phase 1's leftovers alive, a side tank holding two taunts a third off a
  healer, dead +6 s (toc19, toc22; window 107 6 of its 19 wipes). Wave 7 on leftovers near 22%: toc9, toc14.
- The main tank first: 2 kills (B toc17, A toc22). Budget to the first tank death (window 104): the raid 171-176k/s, the swarm
  gives back 54-57, burrowers 51-55, he keeps 67-77; from 22% 82-92.
- The swarm: tanks 21-23, Cold carriers 7, the rest 23-24. Expose Weakness falls off only with none on it for 10 s.
- The ranged lose 2 s a burrower death they shot; B: no cat druid, side 1 a warrior, 2 to 3 long defensives a death less.

**Compositions on f33624de4 (window 108, r40, 2 pulls a pool).** Clean / kills / pulls A 11/14/19, B 16/18/20, C 15/17/20: **B (90%)
and C (85%) meet the done rule (kills), A not (74%).** Before: window 107 (r39 after the upstream merge) A 12/13/20, B 11/15/20,
C 8/13/20; 104 10/15/21, 15/16/20, 10/19/22. Third submerges 2 of 59. toc5, toc10, toc14, toc18 were
re-geared after window 95: leave them out of any comparison with windows up to 95.

**Open failures, ranked.**

1. A tank patch lost in phase 2 (r41): all 12 losses in windows 107-108 began with the spike within 12.5 yd of it (toc22's before
   any mark, he went under 10 yd off it; at the mark 6 of 6 under 11 yd: re-marks after a death or immunity, a side tank marked in
   its patch; 5 of 85 at 11-14 yd, ring runs past the east patches; 0 of 572 farther). The bare side's recovery is Q26; the kite
   planner's misses are untried.
2. On the hold under a pair (DK 0.9% a second, paladin 0.35). Untried: the tank keeping its patch between itself and its burrowers
   (a crossing takes them 11 s); sends from 30% instead of 22%; the top-off line by what a tank holds (90% with two, 70% with one or
   none). The healers' mana: r32, r35.
3. The opener and wave 7 on phase 1's leftovers (r8: the plan; Q6 built r9).
4. The main tank on his melee under the swarm with the healers dry, its long ones spent by +30 s (r12 rejected the order; keeping
   them to 50% untried).
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of him a phase 1.
   Most planned `patch+hand`, no Hand went.
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24). 7. Side merge (window 78).
8. Penetrating Cold 1.1 a pull. 9. Shadow Strike 0.15 a pull, 2 s pile-ups. 10. Older: r11's DPS pulls.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up. Works (r40: off Permafrost too once sending).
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
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Works, kept.
- r37 (Q22 c): heroic phase 3's ranged on the side whose tank holds more. Tanks live longer, the raid deals less; kept, Q24 bounds it.
- r38: warlocks Life Tap in the swarm; `death pact`, idle `deterrence`, the elemental's `water shield` and Hand of Freedom
  on a tank standing still held there. Works, kept.
- r39 (Q23 a, Q24 a): from 22% waves sent under (`AnubarakSends`); a side's last burrower is its melee's. **Works, kept**: kills 15
  of 66 to 50 of 63.
- r40: in phase 3 a side tank waits on its stand for a burrower still running (leash, no charges); a sent wave is met 9 yd off
  its patch and led backing up to the hold (`PickMeet`); a human side tank is told where. **Works, kept** (window 107 → 108):
  tanks dead before the hold 21 → 5, sends with a tank death after 22% 44 of 60 → 20 of 59.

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
- r32: melee on him at the Berserk pace as a cause; Hymn of Hope.
- r34: B's threat; r32's shout as what won A and C. r35: healers' idle time.
- r37: the bear's Enrage as why he dies; the mana hold as why a side tank dies before phase 3; a latch on the rule's side.
- r38: no HoTs on the raid (6-7 die a pull); holding area spells (better on a pair); the last wave at 9-13% left alone (+0-1 of
  10); priests' mana before phase 3; more attack speed slows; the ranged's walk to their stands moved into phase 1.
- r39 (replayed): sending a wave at once (four on a tank 45 s on: 7 kills of 100 against 57-67), one of each pair early, a hold
  behind the patch for the landing itself (a taunt past 32 yd is lost at 3 s in 30%), Heroism moved.
- r36: patches as a third submerge's cause; the burst hold; ranged damage dipping as a phase 1's last burrower dies; a
  plan change for the margin (a late phase 3 kills 4 of 56).
- r33: "unstopped" as the late stop's cost; the burrower guard blocking a due kick; two stops racing.
- r41: sending a bare side's burrowers under (Q26 b): they never die, two more a wave, too many to keep off one tank.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever the deaths.
Every "user call" in the boss doc (east tank pair, the push, focus at 6+ stacks, Heroism in phase 3, the raid stays low and cancels
no stamina buff ...). r1's keep. Q2: one code path with or without a real player, a human tank keeps the flag's job. Q3: no
re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11 built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work phase 1's
damage on him; a new failure needs no stuck waiver. Q12-Q16 built r18-r24 (above); Q17 (a) backed out r27. Q18 (a), Q19: five
healers at 25H stay; Anub'arak stays in the loop, checked against the web guides (`tools/guides/sources/toc.json` slug
`anub-arak`). Q20 (a): **the late Shadow Strike stop stays, later rounds don't back it out**. Q21 replaced by Q22 (c): in heroic
phase 3 all ranged DPS shoot the side whose tank holds more burrowers, the weaker tank's on a tie (paladin strongest, then death
knight, warrior, druid); melee keep their split. **2026-11-30: the raid should reach phase 3 after 2 submerges.** Q23 (a), Q24 (a)
built r39. **Q25 no: Light and Vampiric Embrace stay**; don't touch passive healing, don't ask again. **No bot-only branch** (a
standing rule): a human tank only changes who walks the wave.

**Open questions.** Q26 (r41): a side whose tank patch is gone with no sphere left; recommended (a), latch the nearest unspent
patch at any distance.

## Round 41 (build f33624de4, window 108, question only)

**Data.** Window 108's report (59 valid of 60, r40, 2 a pool), window 107's (60, r39 after the upstream merge) as the baseline;
`--p3leads`, `--p3sends`, `--p3budget`, `--loose`, `--p3open`, `--p3waves`, `--spheres`, `--spike` on all 119, `--submerges` on
window 108's. Deaths: burrower melee 329 (5.6 a pull, 9.3 in window 107), Penetrating Cold 66, his melee 41, Impale 16, Mandibles
12, Shadow Strike 9, swarm 8, Freezing Slash 3.

**Stop rules.** Not polished, by kills (the user's done rule): A 14 of 19, B 18 of 20, C 17 of 20. Not stuck: this failure is new.

**r40's verdict (window 107 on r39 → 108 on r40): works, kept.** No back-out: loose time fell, the first pick came sooner.

| | 107 | 108 | hoped |
|---|---|---|---|
| sent lead: yards off its stand, median | 17 | 10 | 8 |
| walked with one in contact / its back to one, s | 3.3 / 1.7 | 0.9 / 0.2 | - / 1 |
| hits a lead | 2.0 | 0.4 | 2 |
| on the hold, median | +16.1 s | +15.5 s | +13 |
| tanks dead before the hold A / B / C | 5 / 7 / 9 | 2 / 2 / 1 | 5 all |
| sends with a tank death after 22% | 14 / 13 / 17 of 20 | 10 of 19 / 4 / 6 of 20 | |
| first tank death after 22%, median, survivors counted | 75 / 64 / 60 s | 92 s / none / none | 90 |
| phase 3 seconds loose on non-tanks; non-tanks killed, a pull | 4.3; 0.10 | 3.4; 0.05 | 4.9; 0.19 |
| first pick after first contact, median | 5.7 s | 4.0 s | 6.3 |
| kills of 10 | 6.5 / 7.5 / 6.5 | 7.4 / 9.0 / 8.5 | 8 / 9 / 9 |

**Not clean, by the first tank death** (17 pulls): on the hold under a pair after 22% 8 (145 deaths, 3 wipes: toc10, toc25 after
a third submerge, toc26; 5 kills over 5 with him at 1.9-5.5%: toc4, toc6, toc13, toc18, toc20); a tank patch gone for good 3
(98, 3 wipes); the opener 2 (66, 2: toc19, toc22 +6 s); within 15 s of 22% 2 (63, 2: toc9, toc14); the main tank 2 kills (25).

**Failure picked: a side loses its tank patch in phase 2.** 7 of 59 pulls, 5 wiped (5 of the 10 wipes, 164 deaths; window 107 3 of
3), `--spheres` `gone` rows:

- *For good* in toc15, toc28, toc30 (no sphere flying since P2b): the side bare into phase 3 (`no tank patch` 127-153 s), its
  burrowers never a focus, since `IsFocusableBurrower` (`AnubarakBurrowers.cpp:484`) wants Permafrost above 10% (toc30 wave 6
  side 1 focus empty 93%, `unfrosted` 91). P1c's waves lived (toc30 #392 95%, #393 96%; toc15 #314 96%, #381 62%; toc28 #401,
  #402), its tank held 3-5 and died 26-61 s into phase 3, then the raid. Each had a P2b kite patch unspent on the floor: toc30
  #203 42 yd off the side's spot, toc28 #204 59, toc15 #205 64 (23-47 from the room centre); `ServesSide`
  (`AnubarakCommon.cpp:49`) latches one only within 30 yd (`ANUBARAK_TANK_PATCH_LATCH`).
- *Back* from a flying sphere: toc22 (a grip 15 yd off, 9 s after the emerge; 7 burrowers at phase 3, a side tank dead +6 s),
  toc9 (a far grip 41 yd off; side 0 dead 7 s after 22%), toc11, toc20 (kills).
- *How it goes* (`--spike`, 667 marks in both windows): all 12 losses began with the spike within 12.5 yd of the patch. toc22's
  came before any mark: he went under 10.0 yd off side 1's, the spike rose 10.3 yd off it at 3:44.5 and stood on it at 3:49.0,
  first mark 3:53.2. At the mark under 11 yd, 6 of 6, spent at its first test (11.5 yd): re-marks from where the last kite ended
  (toc30 after Tcrgaj died 10 yd off it, toc28 after Tcreac died, toc9 after a Vanish), the submerge's first mark on a side DK by
  the patches (toc15 Tockaz 3:47.5 in its own, window 107 toc30 Tcrgaz spent the other side's). 11-14 yd, 5 of 85: ring runs
  10-20 s in passing the east patches (Known gap). Farther, 0 of 572.

**Classification: plan change.** In 7 of 12 the patch was gone when the mark went out; what a bare side does next sets a new
position or kill order.

**Q26: a side whose tank patch is gone with no sphere left to replace it.** Heroic's six spheres are all down by phase 3 in 42 of
59 pulls, so a patch the spike spends in the second submerge stays gone; nobody may shoot that side's burrowers off Permafrost
(they burrow and come back full), so its tank holds every wave until it dies: 3 of 3 wiped. 35 of 59 pulls had an unspent kite
patch on the floor at phase 3.

- (a) The bare side latches the nearest unspent patch at any distance, as a far grip already may: its tank, melee and the far-grip
  healer split follow it, him held between the two patches, sends from 22% as usual. Window 108's were 42-64 yd off the spot (24
  yd off the other side's patch), 55-69 yd from that patch. Keeping the spot where the lost patch lay would have caught toc30's
  only (19.6 yd off it; toc28's 31.7, toc15's 61.8).
- (b) Its burrowers are sent under (r39's rule) whenever its tank would hold more than two: they never die and the side gains two a
  wave, more than 35 s under can keep off one tank.
- (c) As now.

**Recommended: (a).** It reuses the far-grip layout; the cost is that side's longer walks.

**Change.** None to code or reader. Boss doc Known gaps: a bare side with no sphere left, the spike's yards at the mark. No shared
code.

**Next window should show.** No change: r40's numbers again on a second build (kills of 10 A 7+, B 9, C 8+; tanks dead before the
hold 5 or less). With Q26 (a) built: no side bare in phase 3 while a patch lies on the floor.
