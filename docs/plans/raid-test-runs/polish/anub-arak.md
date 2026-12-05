# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side and the ranged's share on the side Q22
gives; `--p3sends` the waves sent under (Q23); `--p3leads` each phase 3 pick-up's walk; `--healmana` the mana before it;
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
7.6%; 22% falls at +47, kills at +133. **A side tank dies under one burrower never, two 0.4% a second, three 5.6%** (window 97).
A sent one is back 35.1 s after its Submerge cast began, where it went under, on its tank again if that held it 10 s and lives.
Class nodes spend long defensives on their own (r24); Icebound Fortitude, Shield Wall and Divine Protection come back 120 s
later, 2.7 waves. Phase 3 starts 5:47 / 5:44 / 5:41 (A / B / C), the third submerge would come at 6:02 (window 104: none).

**What kills raids: the first tank death in phase 3 (window 104, r39, 63 pulls; budget before it: the boss doc's Known gaps).**

- To the first tank death, A / B / C: the raid 171 / 171 / 176k/s, the swarm gives back 54 / 57 / 55, burrowers 55 / 51 / 51 (66
  before r39), he keeps 67 / 73 / 77; from 22% 82 / 84 / 92 (47).
- 40 of the 60 phase 3s past 22% lost a tank after it: side 1's DK 21 (A 13, C 8), B's warrior 8, the main tank 9 (A's warrior 4, bears
  5), side 0's paladin 2. **17 of the 40 on a sent wave's lead** (r40): 2 of B's 3 wipes past 22%, 1 of A's 5, 0 of C's 2.
- At phase 3's pick-ups the tank ran out to the burrower (16-17 yd, median of 300, kill and send waves alike), then walked back with
  both behind it: landed hits a second a burrower 0.23 standing in front, 0.4-0.7 walking with its back to it (pal, war, DK); deaths a second
  under two: DK 3.4% walking, 0.9 standing, warrior 1.5 and 0.6, paladin 0 and 0.35.
- The other 23: pairs held standing (DK 10), the main tank as healers run dry (mana 64 / 38 / 20% at +0 / +60 / +120 s; A toc13, toc22: no
  heal on him for 4-5 s).
- The swarm: tanks 21-23, Cold carriers 7, the rest 23-24. Expose Weakness falls off only with none on it for 10 s.
- The ranged lose 2 s a burrower death they shot; B: no cat druid, side 1 a warrior, 2 to 3 long defensives a death less.

**Compositions on da72b9f32 (window 104, r39, 63 pulls, two jobs).** Clean / kills / pulls A 10/15/21, B 15/16/20, C 10/19/22;
job 1 kills 8, 7, 9 of 10, job 3 7 of 11, 9 of 10, 10 of 12. Done rule (8 of 10 on one build): **C meets it (86%), B just (80%), A not
(71%).** Before: window 100 A 4/5/21, B 2/3/24, C 3/7/21; 97 1/4/22, 0/1/26, 0/3/24. Third submerges 0 of 63 (the user's 2). toc5, toc10, toc14, toc18 were re-geared after window 95: **leave them out of any comparison with windows up
to 95**; without them window 104 A 14 of 19, B 12 of 16, C 17 of 20.

**Open failures, ranked.**

1. Side 1's tank on its lead (17 of 40 first deaths): r40.
2. It standing under a pair (DK 0.9% a second, paladin 0.35). Untried: the tank keeping its patch between itself and its
   burrowers (a crossing takes them 11 s); sends from 30% instead of 22% (estimated even: 13 s less, 20 s more under a pair).
   The healers' mana: r32, r35. Untried: the top-off line by what a tank holds (90% with two, 70% with one or none).
3. The main tank first (9 of 40; A's warrior 4 of its 17, 3 of A's 6 wipes) on his melee under the swarm with the healers
   dry, its long ones spent by +30 s (r12 rejected the order; keeping them to 50% untried).
4. Pulls lost before phase 3: 2 of 63 in window 104 (toc10 1:20, toc30 5:10: three and four burrowers on a side tank), 4 more to
   a side tank in its first wave (toc8, toc25, toc21, toc29).
5. Kiters dead to the spike before phase 3: 67 in 188 pulls (shaman 18, druid 15, warlock 14), each lost DPS 1.9% of
   him a phase 1. Most planned `patch+hand`, no Hand went.
6. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23; Q16 (a) built r24).
7. Side merge (window 78 toc14, toc15). 8. Penetrating Cold 1.2 a pull. 9. Shadow Strike 0.1 a pull, 2 s pile-ups.
10. Older: r11's DPS pulls.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up. Half works (r40: off Permafrost too once sending).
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
- r40: a side tank no longer runs or charges out to a burrower still running in phase 3 (leash, Intercept, Feral Charge), it waits on its
  stand; a sent wave is met 9 yd off its patch with a straight way to the hold and led there backing up (`--p3leads`); a human side tank's
  wave is sent too, only told where (`anub.sendfrost`, `anub.sendtold`). Judge next window.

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
and Vampiric Embrace stay**; don't touch passive healing, don't ask again. **No bot-only branch** (a standing rule): a human tank
only changes who walks the wave. No open questions.

## Round 40 (build da72b9f32, window 104, changed)

**Data.** Window 104's two reports (63 pulls, r39), window 100's (66, r38) as the baseline, 129 traces: each pull's `--p3sends`,
every phase 3 pick-up second by second (tank and burrower positions, facing, landed hits), tank deaths by what the tank was doing.
toc5, toc10, toc14, toc18 are in (both windows are after the re-gear). Deaths: burrower melee 457 (7.3 a pull, 17.8 before), Penetrating
Cold 77, his melee 66, Impale 19, Mandibles 14, swarm 12, Shadow Strike 8, Freezing Slash 6.

**Stop rules.** Not polished: A 15 of 21 (needs 8 of 10), B 16 of 20, C 19 of 22. Kills rose 23% to 79% (A 24 to 71, B 12 to 80, C 33 to 86).

**r39's verdict, A / B / C (window 100's value): works, kept.**

| | A | B | C | hoped |
|---|---|---|---|---|
| he keeps from 22% to the first tank death, k/s (47) | 82 | 84 | 92 | 65 |
| first tank death after 22%, median, survivors counted (64) | 68 | 85 | 82 | 85 |
| him at it (12.7%) | 9.9 | 7.9 | 4.9 | 6 |
| Submerge casts that went under | 56 of 57 | 41 of 41 | 55 of 57 | 85% |
| back on the same tank, it alive till then (all) | 4 of 4 (6 of 18) | 1 of 1 (1 of 5) | 1 of 1 (1 of 7) | 85% |
| a send | 179k | 207k | 170k | 230k |
| three or more on a side tank, s a pull; four | 0.5; 0 | 0; 0 | 0.1; 0 | 8; 0 |
| `unpicked` sends | 32% | 22% | 13% | 20% |
| non-tanks dead before the first tank, to burrowers loose in phase 3, a pull (0.03) | 0.19 all | | | no more |
| kills of 10 (2.4 / 1.3 / 3.3) | 7.1 | 8.0 | 8.6 | 4.5 / 3 / 5.5 |

Only the tank death in A and C fell short. Most returns come after it and land on the raid. Unpicked ones had been held 12 s, picked 24.

**Failure picked: the side tank dies leading a sent wave to its hold.** `--p3leads` over 63 pulls (170 sent pick-ups): the tank
leaves its stand 17 yd, median; it walks 3.9 s with one in contact, 2.4 with its back to it, takes 3.0 hits (DK 3.9), stands on the
hold at +16.7 s; 26 tanks died before that (DK 17 of 61). Cause, three parts:

- *It runs out.* `reach melee` passes the swarm leash for a burrower under 40 yd from the hold and not yet on the tank, and books a 15 yd
  walk (toc22 7:10.74, `hms` 4794). The taunt lands 0.6 s later at 32 yd, the walk runs on: 13 yd out on the far side. (toc8 5:42: Charge
  and Intercept, 42 yd out, dead at 5:49.8, but 0.6 s before phase 3: the leash is phase 3's.)
- *It goes back the wrong way.* From beyond or inside its own patch the hold is on the other side (rim and hold 87 degrees apart seen from
  the patch, median, 167 at p90), and `DetourWaypoint` from inside goes out radially (toc19 7:11-7:19: (761, 119) to (756, 124), away from
  (783, 117)); or the burrower off Permafrost calls it to the patch centre first.
- *With its back to them.* `AnubarakSideTankBacksUp` refuses once one is off Permafrost, here always.

**Fix (Anubarak files only).** `AnubarakSideTankSwarmLeash` also holds for a burrower still running (victim out of its melee reach); charging
closers wait for the same; with none held the tank walks to its stand. `PickMeet` (nativetest): 9 yd off the patch, the rim's bearing turned
towards the hold until the straight way clears every patch (r39 rejected meeting them at the hold: taunts too far);
`GetAnubarakSendStand` gives meet, hold or none; a clipped walk goes by the meet; the lead backs up off Permafrost. The leash in every
phase 3, the rest heroic from 22%, 10 and 25.

**The reviewer's flag (human side tank).** `AnubarakSendsSide` no longer asks who the tank is. `anub.sendfrost`: a sent burrower on
Permafrost within 8 yd of its tank, the tank due at the hold and no 3 yd nearer it for 12 s, is killed as before until it is off it
(review: was "within 3 yd of one place", which a human moving about on his patch never met, leaving his pair at 79% for good).
The fight used no call, so a raid line plus a minimap ping (`SayToRaid`, `Ping`, both existing) to a human tank over 8 yd from the hold,
every 10 s (review: healers also keeping a human's patch in reach was backed out, a player-only branch). A bot raid: none
(1,021 stands in window 104 read, longest 10.5 s; the next window must show no `anub.sendfrost` row).

**Next window should show** (`--p3leads`, `--p3sends`): sent waves 8 yd or less off the stand (17), 1 s or less with its back to one (2.4), 2
hits or less a lead (3.0), on the hold by +13 s (16.7); tanks dead before the hold 5 or less in 60 pulls (26); first tank deaths after 22%
median +90 s or later (68 / 85 / 82), 5 or fewer of them on a lead (17); seconds loose on non-tanks in phase 3 no more than 4.9 a
pull, non-tanks they kill 0.19; r39's numbers no worse; kills of 10 A 8, B 9, C 9. **Back the leash out** (keep the meet) if loose time
doubles or the first burrower is taken 2 s later than +4.3 s.
