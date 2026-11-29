# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 5 healers at 25 since DC `e97abe2` (Q18), 2 at 10). A
window pulls each pool `toc1`-`toc30` once; a trace's instance id is not its
pool, map them through the report's pulls table. Names end in a role slot:
tanks `aa` (DC's main tank flag and its aggro start target: paladin A and C,
warrior B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK, A), `az`
(prot warrior A, prot paladin B, blood DK C). Heroic jobs by class (r5): on
him A `az` (warrior), B and C `ab` (bear); side 0 A `aa` (paladin), B `az`
(paladin), C `aa` (paladin); side 1 A `am` (DK), B `aa` (warrior), C `az`
(DK). Healers by guid: A `ab` holy paladin, disc, resto shaman, resto druid;
B `ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad` resto
shaman, holy priest, resto druid; the fifth `ba` in each: A holy priest, B
resto druid, C holy paladin. All Alliance. The user's raid (all bots but
Deathsong, a human DK DPS; Horde; bear Ecoterrorist on him, side tanks
Bulwark (paladin) and Felesta (DK); healers Holylight (holy paladin), Prayer,
Tree, Elemena: C's tanks with A's healer set) killed 25H on the old core: CT
`649_1_anub-arak_1794829976`, CU `649_2_anub-arak_1794938939`, CV
`649_1_anub-arak_1795027085` (the reader calls CV a kill, 25 dead).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min; heroic boss health ×1.3 (server override, 35.35M). Heroic burrower waves
(4, level 83, 753k each, 2 per side tank) come 11 s and 56 s into the first
phase 1, 5 s and 50 s into later ones, then every 45 s in phase 3 on the same
timer (5:37.5, 6:22.5, 7:07.5 ...), so the late wave lands 24-24.5 s before
the submerge. A submerge brings 11-12 scarabs (212k, 20000 threat on a random
player, a hit every 2 s inside 7.7 yd, each adding a minute of Mandibles at
1,800 a stack per 3 s). A burrower off Permafrost under 80% casts Submerge
(67322, 2 s), heals to full 2 s later, back 31 s on; a stun stops it, a kick
can't (r18); a stopped one retries 16 s after its cast began. Shadow Strike
(40k) is every burrower at once, 30 s after the pull and every 30.5 s, its 8
s cast halved per other burrower within 12 yd; a kick lets its burrower swing
again at once, a stun 3-5 s later (r29). A burrower chases to 5.0 yd and
swings from up to 5.83 (r11); a side tank holding two reaches 9 Expose
Weakness, a landed hit then 15-19k on a bear, 13-15k a DK, 11-14k a warrior,
9-13k a paladin (r3). **Spider Frenzy doubles a burrower's attack speed per
other burrower within 12 yd (r17)**: gaps 2.42 / 1.27 / 0.65 / 0.32 s with 0 /
1 / 2 / 3 near. Phase 3: Leeching Swarm takes 30% of current health (250 min)
every second from everyone and heals him by what lands (kills 5.5-7.8M, the
pools' phase 3s over 100 s 3.9-6.9M, non-tanks 2.5-4.3M); each phase 3 wave
must die inside its 45 s (r10). Class nodes spend long defensives on their
own (DK Icebound Fortitude, warrior Shield Wall under 45%, bear Frenzied
Regeneration under 65%; r24). Long cooldowns: Icebound Fortitude 120 s, the
pools' Divine Protection about 120 s (Bulwark's 90 s), against a 140.8 s phase
1 + submerge.

**Phase 1 budget (r14-r19).** He loses P1 30.7 / 29.2 / 30.5% and P1b 25.4 /
25.9 / 27.1 (window 70 medians), the kills' 27.3-31.4 / 25.0-26.1. P1c ran a
median 43-55 s with four healers (window 80), 57-66 s with five (window 81,
4 pulls at 70-75 s, toc25 into a third submerge).

**What kills raids.** Phase 3 tank collapse under the waves after `Swarm`:
three tanks with one set of long defensives each must outlast Leeching Swarm
until he dies. Five healers (window 81, r28) put heals in phase 3's first 50 s
at 234k per 5 s in all three (C 177k with four), the tank on him lives a
median 99 / 112 / 138 s into phase 3 in A / B / C, and the side tank dies
first (B's warrior 8 of 10, C's DK 7, A's DK 5); he stands near 20% at the
7:07.5 wave (9-13% with four), so the tanks must last a wave longer.

**Compositions on 67df0b13c (window 81, r27's code, five healers, 30 valid
pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 1 / 2 of 10 (toc13 5, toc1 9) | 8 phase 3 wipes: toc25 after a third submerge, toc28 15.6 s in after a 73.7 s P1c |
| B | 0 / 1 (toc23 6) | 9 phase 3 wipes |
| C | 1 / 3 (toc21 3; toc24 6, toc6 11) | 7 phase 3 wipes |

Last four builds (clean/kills/pulls): A 1/2/10, 1/1/10, 2/3/10, 5/9/21; B
0/1/10, 0/0/10, 1/2/10, 0/0/23; C 1/3/10, 0/0/10, 0/0/10, 0/1/25. Four-healer
builds before: A 1-4, B 0-2, C 0-2 kills per 10.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13); Q15 and Q17 moved
   casts, not deaths; Q18 (a) moved survival in B and C, kills A 2, B 1, C 3.
   r29 (Q19's guide pass) cuts burrower swings after Shadow Strike stops.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept): side tank deaths before phase 3
   window 80 12, window 81 6 (A 3, B 1, C 2).
3. Side merge: window 78 toc14, toc15 wiped with both sides' burrowers within
   12 yd; toc15's side 0 tank took its pair off a healer 30 yd from its spot
   and its walk back waited behind `reach melee` moves. Unproven past that.
4. Waves outliving into the next: window 78 toc2 P1b, toc6 P1b; window 81
   toc11 #323 (P1b's late wave) submerged once and lived to the wipe. Window
   70 had 73 of 162 Submerge casts go under (r19: no stun in reach).
5. Penetrating Cold and the swarm on non-tanks in phase 3 (Cold 73 deaths in
   30, 2.4 a pull; windows 75-80 2.3-3.1); before the first phase 3 tank
   death Cold 24 (8 healers), swarm 7 (window 81).
6. Shadow Strike 21 deaths (window 81; 26 of 695 casts landed, 13 of the 21
   at 2 s casts or shorter); r29's target with the swings after a stop.
7. Mandibles (r20 works): 13 / 11 / 8 / 11 / 8 / 5 deaths (windows 70-81).
   Impale 10. Watch.
8. Older: r11's DPS pulls off side tanks (r12); a running defensive blocks a
   ready long one (shared `RaidTankDefensive.cpp`); Q14's stand within 3.5 yd
   of a patch centre; reader `BURROWER_PERMAFROST_REACH` assumes reach 0.389.

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`; r22 (Q15) through `Swarm` too. Verdict: works on its mechanic.
- r3: the hold walk backs up facing its burrowers on Permafrost
  (`anub.backup`). Half works.
- r5 (Q2): heroic tank jobs by class, the main tank taunts him off a bot side
  tank. Works.
- r6: heroic main tank keeps 120 s+ defensives at 50%+ until `Swarm`, and in
  `Swarm` while one of its own runs; job tanks never snare-taunt. Works A, B.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover (`left`).
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call,
  while in the core's melee range of its tank. Works; since mixed.
- r15: the druid main tank stays in bear form but for its own battle res.
- r16 (Q10): each phase 1's late wave is left to its side tanks
  (`anub.lateleft`) and dies in the submerge. Kept; costs side tank deaths.
- r17: side holds turn apart to 14 yd for patches under 28 yd apart. Works.
- r18 (Q11): the main tank stands in for one dead or marked side tank while
  he is down (`anub.standin`); (Q12) Submerge stun duty (`anub.stunner`).
- r20 (Q13 a; `anub.scarabkite`, `anub.gather`): Mandibles deaths 29 to 13.
- r22 (Q14; `anub.sidemelee`): works on its mechanic, not on holder deaths.
- r24 (Q16 a): heroic side tanks keep 120 s+ defensives at 35%+ in a phase 1
  until its late wave lands (`kept early`), class nodes blocked alike.
  Verdict r25: works; early casts 92 to 27, none at 35%+; kept.
- r26 (review): `GetAnubarakColdSelfSave` skips a long one a side tank keep
  holds. Verdict r27: works, phase 3 side tank long casts at 50%+ 19 of 124
  (window 78) to 0 of 57.
- r27: Q17 (a) backed out. Verdict r28: as meant.
- r29 (guide): a victim's Shadow Strike casters go to one area stun (Holy
  Wrath, Shockwave, Shadowfury) reaching them all, the victim's first;
  heroic side tanks keep Holy Wrath and Shockwave for it while he is up
  (`anub.areastun`, `--strikes`). Judge next window.

**Ideas rejected.**

- r2: a bear side tank held in Dire Bear Form between waves.
- r1/r3/r6: bigger hits on the test side tanks: sizes and max health match.
- r3, r4: backing up on the walk to the centre; the rim crawl.
- r6: phase 3 healer throughput (matches the kills); blocking every tank
  button in the swarm chain. r7: the phase 3 DPS split (matches CT's).
- r8: capping a side tank's class taunt at two; re-asking Q4 and Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the
  side tanks before his last 10 s.
- r12: the bear main tank's phase 3 defensive order; spent tank patches.
- r13: the 4 s settle as the second wave's gap. r14: the push's 0.75 margin;
  phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low. r18:
  backing r17 out; the stand-in in normal or with both side tanks unusable.
- r19: more Submerge stuns (Kidney Shot and Maim need combo points); the
  gathered melee's scarab time. r21: Shadow Strike as a death source alone.
- r25: Q16 as the early wave deaths' cause: none had a long one ready, none
  `kept early` in its last 12 s.
- r27: Q17 (a), the 35% `Swarm` keep until its second wave (backed out): the
  tanks cast under 35% moments later, still before that wave.
- r29 (guides): the guide's add tanks (paladin and warrior, the DK on him in
  A): reverses Q2, and a warrior takes 5.1k a burrower contact second to a
  DK's 4.5k, more than the stuns save; mages, moonkins and healers in a
  shaman's or shadow priest's party: DC's layout, 7 swarm deaths before the
  first phase 3 tank death in 30 pulls; ignoring waves once he is low: r10.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3, scarabs: spread the stacks, the victim
walks away, the raid stays low in phase 3 with no stamina-buff cancel). r1's
keep from the pull. Q1: polish with 4 healers (reversed by Q18). Q2: one code
path with or without a real player, a human tank keeps the flag's job. Q3: no
re-issued hold walk. Q4, Q5: dropped. Q6, Q7, Q10, Q11 built. Q8: answered
r13. Q9 (2026-11-28): leave phase 3 and work phase 1's damage on him; a new
failure needs no stuck waiver. Q12 (2026-11-29): Submerge stuns, kicks can't
stop it. Q13 (a) (2026-11-29, built r20): in the heroic submerge a scarab's
victim within 10 yd of the gather stands, one outside walks to it, and
gathered melee may step into reach of a scarab within 10 yd of it; phase 1
and normal keep "the victim walks away". Q14 (2026-11-29, built r22): in the
heroic submerge the first two melee of each side's `anub.dside` group take
their side's focus while their side has a burrower held, then walk back. Q15
(2026-11-29, built r22, a stuck waiver inside Q9's span): heroic side tanks
keep 120 s+ defensives at 50%+ through phase 3 too. Q16 (a) (2026-11-29,
built r24, kept r25): through each phase 1's early wave unless under 35%.
Q17 (a) (2026-11-29): built r26, backed out r27. Q18 (a) (2026-11-29): five
healers at 25H (DC `e97abe2`), judged r28. Q19 (2026-11-29): five healers
stay at 25; Anub'arak stays in the loop under its done rule, and the strategy
is checked against the web guides (`tools/guides/sources/toc.json` slug
`anub-arak`, text in `build-toc-wt/_guides/text/`) for what can be improved;
built r29.

**Open questions.** None.

## Round 29 (build 67df0b13c, window 81, changed)

**Data.** `window81-anub-arak.md` (30 valid pulls, r27's code, five healers;
judged in r28, no build since). Guides: `anub-arak.wt25.md` (Warcraft Tavern
25 with its Heroic Mode section), `anub-arak.tth.md`, `anub-arak.rcheck.md`;
no Wowhead page needed. Scratch scans over all 30, folded into the new
`--strikes`: Shadow Strike casts, landings and kills by cast time, each
cast's first stop by caster role and kind, the burrower's landed melee on a
tank in the 4 s after it, tank Holy Wrath and Shockwave on a strike or not;
phase 3 Cold and swarm deaths before the first tank death by class.

**Deaths (30).** Burrower melee 559, his melee 110, Penetrating Cold 73,
Leeching Swarm 27, Shadow Strike 21, Impale 10, Freezing Slash 7, Mandibles
5, Divine Sacrifice 1. Clean/kills A 1/2, B 0/1, C 1/3.

**Stop rules.** Not polished (2 / 1 / 3 kills against 8). Failure 1 stuck
under Q9; Q19 keeps the boss in the loop for guide-backed changes.

**Previous change (r28): none** (question only); window 81 stands as r28
judged it.

**Guides against ours, heroic 25, cost from window 81.**

| Guide | Ours | Cost |
|---|---|---|
| Side tanks AoE-stun their adds' Shadow Strike (Shockwave, Holy Wrath); others call external stuns | one kick per caster, the victim's first; tanks spend Holy Wrath and Shockwave as threat | 26 of 695 casts landed, 21 dead (13 at casts of 2 s or less); a burrower lands 1.05 hits (11.1k) on a tank in the 4 s after a kick, 0.38-0.44 (3.7-4.6k) after a stun; 493 kicks, 88 stuns, 57 area stuns; tanks cast 262 Holy Wraths and 61 Shockwaves, 45 on a strike; healers stopped 138 casts. **Built** |
| 6 spheres never respawn: two at the pull left and right of him, the rest for kites | east pair, four for kites, refills follow the spheres left | none seen |
| Adds safely inside the frost patch | held on the rim, burrowers 3.5-5.7 yd in | none seen |
| AoE paced so a wave dies just before the next; ignore adds once he is low | per-side focus; phase 3 waves die +38-48 s of 45; left only within his last 10 s (r10) | none to recover |
| Defensive or Healthstone on Penetrating Cold; Aura Mastery per round; 1-3 healers on Cold | carriers' own saves and items, one Frost Aura paladin's Aura Mastery, priests and druids `cold` | Cold 24 deaths before the first phase 3 tank death (8 healers) |
| Mages, moonkins, healers with a shaman or shadow priest | DC's party layout | swarm 7 before the first tank death; rejected |
| Raid low in phase 3, cancel stamina buffs | low, no cancel (user call) | stays |
| Main tank: a defensive per Freezing Slash, all for phase 3 | 120 s+ kept until `Swarm` (r6) | Freezing Slash 7, phase 3 only |
| Add tanks paladin or warrior, any class on him | Q2's class rank, A's DK on adds | A's DK first phase 3 tank death 5 of 10; rejected |
| Healers stand on the main tank against healing aggro, move with side tanks | R, phase 3 behind the patches (user call), the burrower lead | stays |
| Back-right kite, Hand of Protection | the kite planner and Hands (user calls) | Impale 10 |

**Change (guide: "Use AoE stuns such as Shockwave or Holy Wrath to interrupt
Shadow Strike").** `ComputeStrikeDuties` (`AnubarakBurrowers.cpp`) groups the
casters by victim; each group goes to one ready Holy Wrath (10 yd round the
caster), Shockwave (10 yd, front 50°) or Shadowfury (8 yd round the first
caster, in range) reaching all of them in place and no other burrower but
the victim's: the victim's first, else the lowest-guid member within 30 yd but
a side or pickup tank. The duty carries the spell (`StrikeDuty::areaStun`),
cast by the Shadow Strike and Submerge actions; `anub.areastun` probes it.
`anubarak side tank area stun reserve` blocks a heroic side tank's class
`holy wrath`, `shockwave` and `shockwave on snare target` while he is up,
and its area threat skips holy wrath, so Holy Wrath (30 s) is ready each
30.5 s round. Every side 0 holds a paladin, B's side 1 a warrior; A's and
C's DK side gets a ret's Holy Wrath or a destro's Shadowfury when one
reaches. Every difficulty; normal has no Shadow Strike, and the reserve is
heroic. No shared code.

**Next window should show.** `--strikes`: side tanks' Holy Wrath and
Shockwave while he is up nearly all on a strike (45 of 323); area stops well
over window 81's 57, kicks under 493; the burrower's landed melee after a stop
falling toward 0.4 a stop; Shadow Strike landed under 26 and deaths under 21;
side 0 paladins and B's warrior lasting longer into phase 3.
