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
s cast halved per other burrower within 12 yd; a casting burrower never
swings (r30), a kick lets it swing again at once, a stun 3-5 s later (r29).
A burrower chases to 5.0 yd and swings from up to 5.83 (r11); a side tank
holding two reaches 9 Expose Weakness, a landed hit then 15-19k on a bear,
13-15k a DK, 11-14k a warrior, 9-13k a paladin (r3). **Spider Frenzy
doubles a burrower's attack speed per other burrower within 12 yd (r17)**:
gaps 2.42 / 1.27 / 0.65 / 0.32 s with 0 / 1 / 2 / 3 near. Phase 3: Leeching
Swarm takes 30% of current health (250 min) every second from everyone and
heals him by what lands (kills 5.5-7.8M, the pools' phase 3s over 100 s
3.9-6.9M, non-tanks 2.5-4.3M); each phase 3 wave must die inside its 45 s
(r10). Class nodes spend long defensives on their own (DK Icebound
Fortitude, warrior Shield Wall under 45%, bear Frenzied Regeneration under
65%; r24). Long cooldowns: Icebound Fortitude 120 s, the pools' Divine
Protection about 120 s (Bulwark's 90 s), against a 140.8 s phase 1 + submerge.

**Phase 1 budget (r14-r19).** He loses P1 30.7 / 29.2 / 30.5% and P1b 25.4 /
25.9 / 27.1 (window 70 medians), the kills' 27.3-31.4 / 25.0-26.1. P1c ran a
median 43-55 s with four healers (window 80), 57-66 s with five (window 81).

**What kills raids.** Phase 3 tank collapse under the waves after `Swarm`:
three tanks with one set of long defensives each must outlast Leeching Swarm
until he dies. With five healers the first side tank death comes a median
113 / 100 / 112 s into phase 3 in A / B / C (window 85; window 81 98 / 81 /
127); he stands near 20% at the 7:07.5 wave and 12-14% at 7:52.5, so the
tanks must last a wave longer.

**Compositions after 4af23a6d6 (window 87, r30's code, 30 valid pulls).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 0 / 0 of 10 | 9 phase 3 wipes; toc16 in the first submerge (side 1 DK kiter to the spike 2:17) |
| B | 0 / 0 | 10 phase 3 wipes |
| C | 1 / 3 (toc3 5, toc12 27, toc30 32) | 6 phase 3 wipes; toc18 in the first submerge (side 1 DK kiter 2:18) |

Last four builds (clean/kills/pulls): A 0/0/10, 0/0/23, 1/2/10, 1/1/10; B
0/0/10, 1/2/24, 0/1/10, 0/0/10; C 1/3/10, 1/1/21, 1/3/10, 0/0/10.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7-r13); Q15 and Q17 moved
   casts, not deaths; Q18 (a) moved survival in B and C. Burrower melee 623
   deaths in window 87 (20.8 a pull; 21.2 window 85), nearly all after the
   first tank death.
2. Side tanks under the late wave or in the submerge (picked r17, r18, r22;
   stuck r23; Q16 (a) built r24, kept).
3. Side merge: window 78 toc14, toc15 wiped with both sides' burrowers within
   12 yd. Unproven past that.
4. Waves outliving into the next (window 78 toc2, toc6 P1b; window 81 toc11).
5. Penetrating Cold and the swarm on non-tanks in phase 3 (Cold 89 in window
   87, 3.0 a pull; windows 75-85 2.3-3.1).
6. Shadow Strike: 21 of 684 casts landed, 17 deaths (window 87; window 85 21
   of 752, 17). Q20 (a) built r31.
7. A side 1 DK marked in the first submerge dies to the spike and the raid
   wipes: window 87 toc16, toc18 (`--spike`). Watch.
8. Mandibles 13, Impale 13, Freezing Slash 7 (window 87). Watch.
9. Older: r11's DPS pulls off side tanks (r12); a running defensive blocks a
   ready long one (shared `RaidTankDefensive.cpp`); Q14's stand within 3.5 yd
   of a patch centre; reader `BURROWER_PERMAFROST_REACH` assumes reach 0.389.

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`; r22 (Q15) through `Swarm` too. Works on its mechanic.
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
  until its late wave lands (`kept early`). Verdict r25: works; kept.
- r26: `GetAnubarakColdSelfSave` skips a long one a side tank keep holds.
  Works (phase 3 side tank long casts at 50%+ 19 of 124 to 0 of 57).
- r29 (guide): a victim's Shadow Strike casters go to one area stun (Holy
  Wrath, Shockwave, Shadowfury) reaching them all, the victim's first
  (`anub.areastun`). Verdict r30: works on its mechanic (area stops 44 to
  305, the burrower's landed melee on a tank after a stop 0.90 to 0.70,
  landed 26 to 21, deaths 21 to 16). Heroic side tanks keep Shockwave for it
  (kept: B's warrior 39 of 41 on a strike, its burrowers 0.38 hits a contact
  second as before).
- r30: r29's Holy Wrath keep backed out: paladin side tanks spend it on
  cooldown again. Verdict r31: works as built (8.5 a pull, strikes landed 21
  held); the paladins' contact hit rate moved with the DKs', kept.
- r31 (Q20 a): a Shadow Strike is stopped in its last 2 s (at once at 2 s or
  less); other bots' kicks and stuns at it wait for that too; the duty passes
  over a member still casting then. Judge next window.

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
- r25: Q16 as the early wave deaths' cause. r27: Q17 (a), backed out.
- r29 (guides): the guide's add tanks (reverses Q2; a warrior takes 5.1k a
  contact second to a DK's 4.5k); the guide's party layout; ignoring waves
  once he is low (r10).
- r30: r29's Holy Wrath keep: it went out 2.8 times a pull against 8.7 on
  cooldown, and each off-strike one halves the burrowers' melee on the
  paladin for 3 s, so the paladin sides' landed hits a contact second rose
  (0.335-0.371 to 0.374-0.392). Not a threat loss (`--loose`).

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

Q20 (a) (2026-11-29, built r31): a burrower's Shadow Strike is stopped when
about 2 s of its 4 s cast are left, not as soon as it starts, since a casting
burrower does not swing.

**Open questions.** None.

## Round 31 (build after 4af23a6d6, window 87, changed)

**Data.** `window87-anub-arak-25h-job1.md` (30 valid pulls, r30's code) and
`window85-anub-arak-25h-job2.md` (r29's code) as the baseline. Over all 60,
`strike_stops` with the stopper's last OK act, `tank_area_stuns`,
`side_tank_contact` and `loose_side_rows`; per window 87 duty stop, the
holder's own casts and GCD at the cast's 2 s mark; `--spike` on toc16, toc18.

**Deaths (window 87).** Burrower melee 623, his melee 135, Penetrating Cold
89, Leeching Swarm 26, Shadow Strike 17, Impale 13, Mandibles 13, Freezing
Slash 7. Clean/kills A 0/0, B 0/0, C 1/3. Two wipes in the first submerge:
toc16 and toc18, the side 1 DK marked (2:01, 1:54) and dead to the spike
(2:17, 2:18), the raid under the burrowers after.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q19 keeps the loop;
this round builds Q20 (a).

**Verdict on r30 (window 85 > 87).** Paladin side tanks' Holy Wrath while he
is up 2.8 > 8.5 a pull (A 3.3 > 8.2, B 2.4 > 9.0, C 2.7 > 8.4), on a strike
75 > 19. Their burrowers' landed hits a contact second before phase 3: A
0.382 > 0.395, B 0.392 > 0.354, C 0.374 > 0.387, but the DKs, unchanged,
went 0.345 > 0.362 and 0.338 > 0.359 and B's warrior 0.382 > 0.345, so no
paladin effect shows. Strikes landed 21 > 21, killed 17 > 17 (A 7 > 3, B 2 >
8, C 8 > 6); area stops 305 > 254, stuns 24 > 54, kicks 376 > 340,
unstopped 47 > 36. `--loose`: 365 > 358 s, hits on non-tanks 44 > 33, killed
6 > 1. Works as built; kept.

**Failure: Q20, stops at the cast's start.** `npc_nerubian_burrower::UpdateAI`
returns while `UNIT_STATE_CASTING` (`boss_anubarak_trial.cpp:597`). In window
87 the 488 stopped 4 s casts were stopped a median 0.11 s in, 480 of them over
2 s before the end, the 99 stopped 8 s casts 0.14 s in. Of the 4 s stops 400
(reader `--strikes` duty) came from `anubarak interrupt shadow strike`, which
casts in the tick it is assigned
(median 0 ms after its `interrupter` note, that note 0.12 s into the cast),
and 88 from class actions (Mind Freeze, Wind Shear, Kick, Shadowfury over all
cast times 56, 38, 19, 7) that `anubarak burrower guard` lets through on a
casting burrower (`AnubarakMultipliers.cpp`, and a tank returns before that
check). Holding each stop to the cast's last 2 s gives back about 46 s of
casting a pull (P1 27, P3 19).

**The late stop risk.** A bot runs no AI while its own cast is preparing
(`PlayerbotAI.cpp:416`), and `CanCastSpell` checks strict, so a member on its
GCD reads not ready (`Spell.cpp:5958`) and the per-tick duty moves on. At the
2 s mark the window 87 holders would have been busy in their own cast or GCD a
median 0.27 s (p90 1.36, max 1.77 s): kicks, off the GCD, 0 (p90 0.66 s
casting), area stuns and stuns 0.84-1.05 s.

**Change.** `AnubarakStrikeStopInMs` (`Jobs/AnubarakBurrowers.cpp`): a
burrower's Shadow Strike cast left less 2 s, 0 at 2 s or less. `anubarak
interrupt shadow strike` casts only at 0; its trigger fires then, or earlier
to walk a kick or stun into reach. `ComputeStrikeDuties` passes over a member
whose preparing cast runs past that moment (a Submerge's stop is due at once,
so any running cast). `anubarak burrower guard` zeroes every bot's interrupt
or stun at a burrower whose strike stop isn't due, tanks included. No shared
code. Reader `--strikes`: per cast time the duty's stops and the others' (the
stopper's last OK act within 0.4 s) with medians, early (over 2 s before the
end) and close (under 0.5 s).

**Next window should show.** 4 s stops a median 2.0-2.4 s in, early near 0
(480 now; an area stun aimed at another unit is not held), duty and others
alike; 8 s ones near 6 s; close few; landed strikes not
over about 28 (21), killed near 17; the side tanks' burrower hits a contact
second before phase 3 below 0.345-0.395; burrower melee under 20.8 a pull;
`--subcasts` Submerge stops unchanged.
