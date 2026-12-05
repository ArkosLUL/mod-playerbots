# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--p3sends` the waves sent under (Q23); `--p3leads` each phase 3 pick-up's walk; `--healmana` the mana before it;
`--submerges` his health, the patches and the spare time per submerge; `--spheres` and `--spike` a tank patch spent in phase 2
(`gone` rows; the spike's yards to each tank patch at every mark); `--kitesim` the kite planner replayed on each kite;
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

**What kills raids: the first tank death in phase 3 (windows 109-110, r40 on two more builds, 60 pulls, 17 wipes, 10 kills
over 5 deaths).** The 17 wipes by their first tank death (`--summary`):

- The main tank first, 6 (109 toc2, toc16, toc21, toc22; 110 toc12, toc29): on his melee under the swarm 17-41 s after wave 7, 8
  or 9 landed. Window 108: 2 kills. Budget to the first tank death (window 104): the raid 171-176k/s, the swarm
  gives back 54-57, burrowers 51-55, he keeps 67-77; from 22% 82-92.
- A side tank on the hold under a pair, 4 (109 toc12, toc14, toc23; 110 toc25), 10-28 s after a landing. Window 108: 8 pulls (3
  wipes), 7 side 1; healers' mana 64 / 38 / 20% at +0 / +60 / +120 s.
- A third submerge, 4, all A (toc4 in both, 110 toc13, toc28): phase 3 from 7:15-8:07. Window 108: 2 of 59.
- The opener (r8), 3 (109 toc19, 110 toc17, toc18): a side tank dead +0.7-18 s, phase 1's leftovers alive as wave 7 lands.
- A tank patch lost in phase 2: 109 toc17 (a kill), 110 none; window 108 7 pulls, 5 wipes (3 for good, no sphere left).
- The swarm: tanks 21-23, Cold carriers 7, the rest 23-24. Expose Weakness falls off only with none on it for 10 s. The ranged
  lose 2 s a burrower death they shot; B: no cat druid, side 1 a warrior, 2 to 3 long defensives a death less.

**Compositions (clean / kills / pulls), r40's code.** Window 110 (`925622771`, newest): A 4/6/10, B 7/8/10, C 6/8/10: **B and C
meet the done rule (kills), A not.** 109 (`8098ec469`) A 4/6/10, B 5/7/10, C 7/8/10; 108 (`f33624de4`, 2 a pool) A 11/14/19, B
16/18/20, C 15/17/20; 107 (r39) A 12/13/20, B 11/15/20, C 8/13/20. toc5, toc10, toc14, toc18 were re-geared after window 95:
leave them out of any comparison with windows up to 95.

**Open failures, ranked.**

1. The main tank on his melee under the swarm with the healers dry, its long ones spent by +30 s (r12 rejected the order;
   keeping them to 50% untried).
2. A side tank on the hold under a pair (DK 0.9% a second, paladin 0.35). Untried: the tank keeping its patch between itself
   and its burrowers (a crossing takes them 11 s); sends from 30% instead of 22%; the top-off line by what a tank holds (90% with
   two, 70% with one or none). The healers' mana: r32, r35.
3. A's third submerge: phase 3 at 7:15+ in 4 of A's 20 pulls, all wiped; the user wants phase 3 after 2 submerges. Not looked into.
4. The opener and wave 7 on phase 1's leftovers (r8: the plan; Q6 built r9).
5. A tank patch lost in phase 2 (r41, r42): every loss began with the spike within 12.5 yd of it; r42's kite never uses one.
   Left: 6 of 1,008 kites marked inside one's reach (a top-speed re-mark after a death or Vanish; a side tank with no immunity
   marked in its patch).
6. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of him a phase
   1. Most planned `patch+hand`, no Hand went.
7. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24). 8. Side merge (window 78).
9. Penetrating Cold 1.3 a pull. 10. Shadow Strike 0.2 a pull, 2 s pile-ups. 11. Older: r11's DPS pulls.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull, through `Swarm`; r24 (Q16 a): at 35%+ through a
  phase 1's early wave. Work.
- r3: the hold walk backs up. Works (r40: off Permafrost too once sending).
- r5 (Q2): heroic tank jobs by class. r6: main tank keeps 120 s+ defensives at 50%+ until `Swarm`, in it while one of its own
  runs; no snare taunts. Work.
- r7: open Shadow Strike duty skips job tanks. r9 (Q6): phase 3 melee take the phase 1 leftover (`left`). r11 (Q7): held means
  melee range. Work; r11 mixed.
- r15: the druid main tank stays in bear form. r16 (Q10): the late wave is left to its side tanks. r17: side holds turn 14 yd
  apart. Work; kept.
- r18 (Q11, Q12): submerge stand-in, Submerge stun duty. r20 (Q13 a): scarab victims stand at the gather. r22 (Q14): side melee
  in the submerge. Work.
- r26: the Cold self save skips a kept long one. r29: area stuns on a victim's Shadow Strike casters; warriors keep Shockwave for
  it. r30: Holy Wrath back on cooldown. Work.
- r31: Shadow Strike stopped in its last 2 s (Q20 a); kept by the user. r33: its stoppers by reach, cost and own cast. Works.
- r32: cat druids' Innervate outranks Cat Form; mana cooldowns from 70%; warrior tanks shout burrowers and him. Works, kept.
- r34: a queued Cleave isn't picked again. Works, kept; its focus (Q21 a) replaced by r37.
- r35: `anubarak mana hold` before `Swarm`; carriers' direct heals from 70%, one at a time. Gains little; kept.
- r36: on the anchor the drag is offered only the anchor (`GetAnubarakDragPoints`). Works, kept.
- r37 (Q22 c): heroic phase 3's ranged on the side whose tank holds more. Tanks live longer, the raid deals less; kept, Q24 bounds it.
- r38: warlocks Life Tap in the swarm; `death pact`, idle `deterrence`, the elemental's `water shield` and Hand of Freedom on a
  tank standing still held there. Works, kept.
- r39 (Q23 a, Q24 a): from 22% waves sent under (`AnubarakSends`); a side's last burrower is its melee's. **Works, kept**: kills 15
  of 66 to 50 of 63.
- r40: in phase 3 a side tank waits on its stand for a burrower still running (leash, no charges); a sent wave is met 9 yd off
  its patch and led backing up to the hold (`PickMeet`); a human side tank is told where. **Works, kept** (107 → 108 tanks
  dead before the hold 21 → 5; held on 109, 110).
- r42 (Q26): no kite ends on a tank patch, normal included; the kite planner ranks a spike pass within 1.5 yd past a tank
  patch's reach under a raid pass; the unplanned Demonic Circle needs the spike's lane clear of the tank patches. Untested.

**Ideas rejected.**

- r1/r3/r6: bigger hits on the test tanks. r2: a bear side tank held in form between waves. r3, r4: backing up to the centre; the
  rim crawl. r6: phase 3 healer throughput; blocking every tank button in the swarm chain. r7: the phase 3 DPS split. r8: a taunt
  cap; re-asking Q4, Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the side tanks before his last 10 s. r12: the bear's
  phase 3 defensive order. r13: the 4 s settle. r14: the push's 0.75; phase 1 throughput.
- r17: ending the late wave's leave early. r18: backing r17 out; the stand-in in normal. r19: more Submerge stuns; the gathered
  melee's scarab time.
- r21: Shadow Strike as a death source alone. r25: Q16 as the early wave's cause. r27: Q17 (a), backed out.
- r29: add tanks by guide class; party layout; ignoring waves once low.
- r32: melee on him at the Berserk pace as a cause; Hymn of Hope. r34: B's threat; r32's shout as what won A and C. r35:
  healers' idle time.
- r37: the bear's Enrage as why he dies; the mana hold as why a side tank dies before phase 3; a latch on the rule's side.
- r38: no HoTs on the raid (6-7 die a pull); holding area spells (better on a pair); the last wave at 9-13% left alone (+0-1 of
  10); priests' mana before phase 3; more attack speed slows; the ranged's walk to their stands moved into phase 1.
- r39 (replayed): sending a wave at once (four on a tank 45 s on: 7 kills of 100 against 57-67), one of each pair early, a hold
  behind the patch for the landing itself (a taunt past 32 yd is lost at 3 s in 30%), Heroism moved.
- r36: patches as a third submerge's cause; the burst hold; ranged damage dipping as a phase 1's last burrower dies; a plan
  change for the margin (a late phase 3 kills 4 of 56).
- r33: "unstopped" as the late stop's cost; the burrower guard blocking a due kick; two stops racing.
- r41: sending a bare side's burrowers under (Q26 b): they never die, two more a wave, too many to keep off one tank.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever the deaths.
Every "user call" in the boss doc. r1's keep. Q2: one code path with or without a real player, a human tank keeps the flag's job.
Q3: no re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11 built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work
phase 1's damage on him; a new failure needs no stuck waiver. Q12-Q16 built r18-r24; Q17 (a) backed out r27. Q18 (a), Q19: five
healers at 25H stay; Anub'arak stays in the loop, checked against the web guides (`tools/guides/sources/toc.json`). Q20 (a): **the late Shadow Strike stop stays, later rounds don't back it out**. Q21 replaced by Q22 (c): in heroic
phase 3 all ranged DPS shoot the side whose tank holds more burrowers, the weaker tank's on a tie (paladin strongest, then death
knight, warrior, druid); melee keep their split. **2026-11-30: the raid should reach phase 3 after 2 submerges.** Q23 (a), Q24 (a)
built r39. **Q25 no: Light and Vampiric Embrace stay**; don't touch passive healing, don't ask again. **No bot-only branch** (a
standing rule): a human tank only changes who walks the wave. **Q26 (2026-12-05): the side patches never stop the spike's kite**
(none of r41's (a)-(c)); built r42.

**Open questions.** None.

## Round 42 (builds 8098ec469 and 925622771, windows 109 and 110, changed)

**Data.** Window 109's report (30 valid, r40 on a second build) and 110's (30, a third); windows 107-108's 120 pulls for the
tank patch tally. `--summary` on the 17 wipes; `--spike` and `--spheres` on all 180; `--kitesim`, old against new planner, on all
180; `--pursuit` on the losses. Deaths 109 / 110: burrower melee 268 / 186, his melee 52 / 39, Penetrating Cold 40 / 40, swarm
19 / 30, Impale 15 / 8, Mandibles 7 / 18, Shadow Strike 6 / 5, Freezing Slash 5 / 6.

**Stop rules.** Not polished, by kills (the user's done rule): 110 A 6, B 8, C 8 of 10 (109 6 / 7 / 8); A short. Not stuck: the
tank patch loss was picked r41 (question only) and now builds its answer.

**r40's verdict (the leash and the meet): holds, kept.** The 17 wipes by first tank death: A 8 (a third submerge 4, the main tank
2, the opener 1, a side tank on the hold 1), B 5 (main 2, side 2, opener 1), C 4 (main 2, side 1, opener 1). A side tank first on
the hold: 4 of 60 pulls (window 108: 8 of 59). The wipes moved to the main tank (6; window 108 none) and A's third submerge
(phase 3 from 7:15-8:07; window 108 2 of 59). Neither is r40's mechanic.

**Failure picked: a tank patch spent by the spike's kite (r41), with the user's answer to Q26 (2026-12-05): "The side patches
shouldn't be used to stop Anubarak kite."** Windows 107-110, 1,008 bot kites: 15 tank patches in 12 pulls, 9 of them wipes; 4 /
10 / 1 / 0 by window. Every loss began with the spike within 12.5 yd of the patch:

- At the mark, 7-8, gone at the first test: a side tank in its patch at the submerge's first mark or a P2c re-mark, mostly a DK, a
  warrior or a paladin under Forbearance (5); a top-speed re-mark after a death or Vanish (2-3: w108 toc30 Tcrgaq after Tcrgaj
  died 10 yd off it).
- Mid-kite, about 6: a planned Hand whose escort stood 38-49 yd off (`kiteplan ... unused, no Hand of Protection`: w107 toc5
  Tocvav, w108 toc11 Tocfba), or a pass the plan read clear. w109 toc17 Tocmav 3:47.681 (warlock, Forbearance, no Hand): the spike
  within 14.5 yd of side 1's patch +4.1 s, the walk flip-flopping from +7.0 s, `kitepred` `tank:0.8` at 3:57.392, the planned
  Demonic Circle at 3:57.395, the patch gone 3:59.6 while it ran.
- Before any mark, 1 (w108 toc22: he went under 10 yd off it).

Root causes in code: normal still ended a kite on a tank patch (`KitePatchRank`, cost 10 with a burrower alive, 0.5 without),
against Q26. The planner's tank row fires only on the 11.5 yd fail, so a plan grazing a tank patch at 11.6 yd ranked with one 20
yd off, while the kiter's real path drifts off the plan (`--pursuit` follows the real path within its error): real passes per
kite and side 11 under 11.5 yd, 41 at 11.5-12.5, 56 at 12.5-13.5, 57 at 13.5-14.5. The unplanned Demonic Circle had no lane check
(Blink and Feral Charge have one).

**Classification: bug** against the user's answer. **Q26's "no way to stop it", measured:** 6 of 1,008 kites in 5 of 180 pulls
(2.8%) foresaw `tank:` at the mark, the spike already inside a tank patch's reach; 5 spent it 1.1-4.4 s in. 154 kites had no kite
patch down: 143 ran the spike to the emerge, 5 kiters died (4 in P2c), 2 were Impaled, 4 ended on a patch. With none free the
kiter runs on Hands, own immunities, boosts or the teleport, as before.

**Change.**

- `AnubarakKite.cpp:357` `KitePatchUsable` (was `KitePatchRank`): a latched tank patch is never a kite ending, normal included;
  heroic still wants a kite patch 16.75 yd off both. `KitePatchAvailable` (the paladin's Hand-first pick in
  `AnubarakKiterKeepsMark`, normal's sphere `kite` duty in `AnubarakSpheres.cpp:892`) stops counting tank patches.
- `AnubarakKitePlanner.h`: `Rules::tankMargin` 1.5 yd; `Outcome::tankNearS`, the first tick the spike comes within a tank
  patch's reach plus the margin (one starting inside: 0.5 yd past its start); `Compare` (:795) ranks it after the raid row and
  before the catch, and the held plan's check (:1473) now reads rows 1-6; normal's tank patch cost and `KiteWorld::burrowers` gone.
  `kitepred` names it `near`.
- `AnubarakKite.cpp:263` `TeleportCovers`: the unplanned circle only with the spike's lane to it clear of the tank patches by the
  route clearance (14.5 yd).
- Native test `TankPatchNearPass`; reader port (`tankMargin`, `tank_near`, rows renumbered) with tests; `--kitesim` adds the
  replay's and the real kites' tank patch passes inside 13 yd. Boss doc: usable patches, Order row 4, the teleport, Known gaps.
  No shared code.

**Replayed** (`--kitesim`, the old planner against the new, all 1,008 kites): tank fails 6 → 5, catches 156 → 153, patch ends
676 → 680, raid passes 563 → 560, median end 14.7 s both. Closest planned pass to a tank patch (40 pulls, 229 kites, the 12 loss
pulls in): inside 13 yd 41 → 10, inside 12.5 31 → 8, the 4 left fails marked inside the reach.

**Next window should show.** No tank patch spent by a kite outside a mark inside its reach (window 109-110: 1 in 60 pulls, the
toc17 warlock); `--kitesim` replay passes inside 13 yd about a quarter of the real ones; Impale deaths and kiters dead to the
spike no higher (Impale 15 / 8). r40's numbers again: kills of 10 A 6+, B 8, C 8; side tanks first dead on the hold 4 or fewer
in 60 pulls.
