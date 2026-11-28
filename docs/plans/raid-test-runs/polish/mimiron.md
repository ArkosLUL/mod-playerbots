# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-32: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections; scratch
scripts live in the lane scratchpad, never carried forward). Scenario `uld-mimiron`: the tank presses the
Big Red Button as the pull's start. Hard mode is real when Summon Flames (Initial) 64563 casts at ~7.1 s,
Flames 64566 ticks from the opening and VX-001 casts Emergency Mode 64582 at phase 2; a kill counts only
then. Berserk 64238 at 10:00 is the clock. 10n hard mode runs from window 46.

**Spawn and code shape.** Window 46 on the stock spawn changed nothing (the core summons VX-001 and the
ACU at fixed points), so older windows compare directly. From `2676bc65a` (window 55d) the boss folder is
split per `docs/raids/README.md` § "Boss folder shape"; only `MimironTick` writes shared state, and state
no tick refreshed for 1 s reads as missing. From `e976e0bd8` (window 63) the default gate opens at the
button, so the tick's first notes land at 0:00; no phase changed.

**Rosters.** From window 34 every pool has all eleven professions at 450 with their perks and profession
enchants: compare deaths with window 33 and older only by mechanic and target, never by total. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man takes
the first six DPS, the same classes in every design: rogue, DK, enh shaman, ret paladin, mage, hunter; a
warlock joins Mimiron's 10-man group (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (the raid holds a band 40 yd out, walks in 12.75 s
before P2); P2 VX-001 68-103 s; H2 24 s; P3 ACU 103-171 s at 25, set by Magnetic Core landings ~54 s apart
(9-48 points each; airborne it loses ~0.05-0.15%/s); H3 32 s (fire bots culled); P4 the three parts at
50%, 100-180 s at 25. A clean 25n pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock.
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`), but
B's priests still open P4 near 10%. **P4's bombs split the raid:** the MK II walks with its target's
escape (over 20 yd in a quarter of P4 bombs) while everyone else fled straight away, leaving melee and
healers out of each other's reach under Hand Pulse (`--bomb` phase 4 line). P4 ends only if all three
parts die inside one Self Repair window. **P2's killer is the second Frost Bomb** (48 s into P2): when it
lands on the melee they flee 34 yd off it, and a Rapid Burst on a melee where both clumps' escapes meet
hits 8-10 (`--bomb`); the 16 s from it held 24-42 deaths a window. A slow P3 snowballs: fewer cores, more
adds and fire bots. Other body losses: a burst a melee carries into the wedge; P3 Water Spray where fire
bots crowd the melee; P4 mines. Deafening Siren (25-man fire bots, 13 yd as area auras count it)
silences Growl and Dark Command.

**Compositions (25n).**

- Window 64 (r32 on core `36aa5ea3b`, head `75bd5a0f4`, 30 pools): A 7, B 8, C 5 clean of 10; wipes A
  uld19 (P4 180 s, Berserk), B uld14 (P4 Hand Pulse, 3 healers) and uld23 (P2 18, P3 12), C uld3 (P2 30);
  kills A uld10 6, uld16 6, C uld12 15, uld6 10, uld21 9, uld18 6. Hard mode real in all 30.
- `e976e0bd8` (63, r30): A 6, B 8, C 5; `0241babb6` (62, r30): A 6, B 7, C 7; `26ff1522a` (61, r29): A 9,
  B 7, C 7; `9dcd80ed2` (59, r28): A 8, B 6, C 6.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 64, 30 pulls, 197 deaths before Berserk; 27 at Berserk):

1. P2 storm 79 (Rapid Burst 47, Heat Wave 19, Flames 10, Frost Bomb 3; A 19, B 22, C 38; 57 → 55 → 51 →
   79 over windows 59-64, two P2 wipes in 64). **Stuck** (r26, r28, r30, r32 under Q16): left alone.
2. P4 78 (A 10, B 34, C 34): Hand Pulse 51 (A 6, B 23, C 22), 29 of them in the 20 s from a P4 bomb's
   cast; mines 12, five of them healers. r33's pick.
3. P3 34 (B 20, uld23 12 after its P2). B's 300 s P3s of windows 61-63 did not recur (106-164 s).
4. P4 Laser Barrage legs carry most P4 mine hits (156 of 432, 6 of 12 kills); P1 5.
5. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800, y 2535-2560) before a
   detour bound.

**Fixes in place** (round: what; verdict).

- r1: hazard read without a sight test, standing bots leave fire at any health in a handover; held.
- r2-3: handover hold band and walk-in, one code path with or without a player; held.
- r4: core fetch at any ACU health; held.
- r5: spray escape crosses to the far side, lanes 18 yd, no siren screen on it; held.
- r6: melee walk back into sight after Shock Blast; held.
- r7: holder screen (60.1 yd) and unreachable step; held.
- r8: stranded walk-in least-burn leg; Rapid Burst read via the Burst Target; both held.
- r9: Bomb Bot step-out off the blast line, a few yards; held.
- r10: spray dodge never defers to the barrage; held.
- r11: short barrage arcs over P4 mines; held for ranged.
- r12: fire bot cull in H3 (Q4); ACU off-tank in P4 (Q5); cast cut in fire; least-burn flames fallback;
  all held.
- r13: bomb leg test for the formation and the main tank's anchor; charge guard; held.
- r14: Revive Pet hold all fight; held.
- r16: P2 settle off fire (Q6); P4 healers on the 18 yd front row (Q7); held.
- r17: mine trigger and step at 3 yd ground distance; held.
- r19: settle turns at most 90° (Q9); held.
- r20: a spray step starts the 2.5 s fire hold; held.
- r21: the flee fan refuses a destination off the floor (Z 803.11); held.
- r22: the off-tank takes every P3 Bomb Bot (Q10 a), `p3bomb` slot, class taunt, holds the spot; held.
- r23: a bear bomb tank shifts to Dire Bear Form in P3 and the hold zeroes `caster form`; held (100%).
- r24: fire bots alive when P4 starts stay cull targets (Q13); held.
- r25: spray escape ladder 8 and 12 yd; Frost Bomb fan stops at 90°; held.
- r26: the bomb tank takes the casters' siren screen and dodge; held.
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (stuck).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges. Q15: held (Hymn and the
  second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1 → 2 → 0).
- r30: bomb flee resweeps its sector screens allowing fire short of a burn and an outlasted burst cone
  (`frostbomb fire`); sorting held, deaths did not.
- r32: each melee clump's P2 bomb escape held in its band 30-90° off VX-001's back, else the spot farthest
  from the other clump (`frostbomb far`, Q16); band legs 44% → 63%, B's clumps apart (gap under 60° 1 of
  10, no burst on both), A partly, C not (6 of 8, median 24°); deaths in the 16 s 25 → 41 (ranged and
  healers in uld3, uld19, uld23). Kept; stuck.
- r33: every P4 bomb escape but the MK II target's own centres its fan on the bearing from the bomb to
  him (`frostbomb lean`); pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A main-tank `Kill()` on adds under cheats: removed.
- A room-radius bound on detour waypoints: the floor is no circle round the room centre, so it needs
  navprobe.
- The first barrage's settle turn as the P2 cascade's cause: window 61 has the same deaths a pull either
  side of 70° (21 in 11, 36 in 19).
- A melee-only or 45°-gated P4 bomb lean (model on window 64): melee and tanks out of reach 52 → 32 or
  28, against 13 for every role; the 45° gate only trims the cone cost (+10% against +29%).

**User answers in force.**

- One code path: a strategy runs the same with or without a real player; a player only changes who does
  a job he does himself.
- Q1: every Firefighter raid holds a band ~40 yd out through the 1→2 handover and walks in over its last
  ~13 s.
- Q3: no 15% fire bot sweep. Q4: fire bots kept through P3, culled in H3 so P4 starts without them. Q5:
  the off-tank tanks the ACU in P4.
- Q6 (a) with Q9 (a): once the beams stop, the P2 wedge takes the fewest-fire 120° arc within 90° of the
  re-aim.
- Q7 (a): P4 healers on the wedge's front row; Q8: that row stays at 18 yd.
- Q10 (a) (2026-11-24): the off-tank stands 10-12 yd off the ACU's ground spot, taunts every phase 3 Bomb
  Bot and takes the blast.
- Q12 (2026-11-25): only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`,
  DC `d8859c6`); every other boss's 10-man group unchanged.
- Q13 (2026-11-25): fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.
- Q14 (2026-11-26 yes): in P2 the melee and tanks stand in two clumps 90° apart behind VX-001 (r27); if
  they underperform, fix how they are done rather than drop them.
- Q15 (2026-11-26 yes): under Firefighter healer priests hold Hymn of Hope and their second Shadowfiend
  for P4 (r28; a shadow priest's 3 min Shadowfiend is damage).
- Q16 (2026-11-28 yes) waived the stuck rule for r32 only; it has ended.

**Open questions.** None.

**Stuck watch.** The P2 storm is stuck (r26, r28, r30, r32): no P2 code without a user waiver. P4 Hand
Pulse picked r21 (off-floor legs) and r33 (bomb split), Q15 built against its mana race in r28: one more
pick with it still first calls stuck.

**Watch.** C's far sweeps land inside the other clump's screen (C's second-bomb gap median 24° in window
64). A clump is one fire target: melee and tank P2 Flames 3.2-5.1M (windows 56-59). A bomb between a clump
and VX-001 leaves the ±90° fan no own-side spot 34 yd off it. A rocket fan at the floor's edge with every
bearing off the floor stands still. r26's cost: the bomb tank sat within 2 yd of his 12 yd spot a median
29% of P3, and taunted bombs' blasts hit bystanders. `--bombbots` reads a siren whose lift the trace shows
without its landing as on from P3's start. The main tank reaches `p3tank` late (his approach has no
fire-free leg) and the ACU drifts toward him at its 30 yd chase. `combat formation move` (generic
disperse 4.0, shared code) runs unscreened off-slot in P4, and into live P4 bombs. The P4 tank-spot drag
moves the raid 25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between
slot and stack. The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live
P4 bomb when no ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee
leg at all. `mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. `--burst` drops
casts whose Burst Target has no sample. Shared code, not raised: Reincarnation into the killing lane, Ice
Block ending inside a Frost Bomb fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of
the room.

## Round 33 (build after 75bd5a0f4, r32's code on core 36aa5ea3b)

**Data:** window 64 (`window64-mimiron.md`, 30 valid pulls, one per pool; 64563, 64582 and opening
Flames in all 30), windows 63 and 62 for the before side; traces `603_230`, `603_292`-`603_330` from its
pulls table. Scratch `mim33/`: deaths by phase and mechanic, second-bomb escapes per composition, P4
healers and Hand Pulse deaths, P4 mine kills by mover, each P4 bomb's split, a flee model of the lean
variants. Reader `--bomb`, `--pulse`, `--mana`, `--p4pace`, `--mines`; postmortem `--bot`, `--track` on
uld26 Ulebar, uld12 Uldgaa and Uldgaf.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld10 A | kill 6 | P2 burst; P3 2 sprays; P4 3 Hand Pulse 7:51-7:53, melee 45-52 yd off the chassis, no healer in reach |
| uld16 A | kill 6 | P3 Flames; P4 mine, Shock Blast, 3 Hand Pulse 8:57 at 58-62 yd after the 8:43 bomb |
| uld19 A | wipe 33 | P1 Shock Blast; P2 7 bursts 3:18-3:25; P4 180 s, mine; Berserk 24 |
| uld14 B | wipe 31 | P2 3 (two healers Heat Wave 3:45); P3 4; P4 on 3 healers, two out 8:29, Hand Pulse 15 from 9:18 |
| uld23 B | wipe 30 | P2 18 (a healer Flames 3:08, bursts 11, Heat Wave 4); P3 12 adds |
| uld3 C | wipe 30 | P2 30 in 177 s: melee bursts and Flames 2:46-3:23, then healers and ranged 3:56-4:43 |
| uld6 C | kill 10 | P2 healer burst; P3 3 Bomb Bots; P4 3 Hand Pulse melee, Shock Blast, Flames; P3b Flames |
| uld12 C | kill 15 | P2 2; P4 13: a healer to a mine 8:03 (two out), the 8:43 bomb took the chassis 30 yd, 7 melee 9:00-9:04 with no healer in reach |
| uld18 C | kill 6 | P1 Shock Blast; P4 bomb blast, 4 Hand Pulse melee 8:56-8:59 |
| uld21 C | kill 9 | P1 Shock Blast; P2 2; P3 Junk Bot; P4 3 Hand Pulse melee 35-57 yd off the chassis, 2 Flames |

The other 20 were clean (0-5). By phase before Berserk: P2 79 (A 19, B 22, C 38), P4 78 (A 10, B 34, C
34), P3 34 (B 20), P1 5, H4 1.

**Stop rules:** not polished (A 7, B 8, C 5). The P2 storm is stuck (r26, r28, r30, r32 under Q16, still
first): left alone, no P2 code. Hand Pulse is not stuck (r21, here).

**Verdict on r32: sorting held in B, partly in A, not in C; deaths did not fall.** Second bomb, melee
and tank legs in their own band 63% (63: 41%; A 52 → 64%, B 27 → 70%, C 42 → 54%), `far` sweeps 98 of
312. Clump gap under 60° in 11 of 26 bombs on the melee (13 of 20), median 70° (40°): A 4 of 8, B 1 of
10, C 6 of 8 (median 24°: its far sweeps land inside the other clump's screen, 25 legs). Melee-carried
bursts reaching both clumps 16 of 49 (29 of 48; B 0 of 14). Melee Rapid Burst deaths in the 16 s 11 (63:
13, 62: 22; A 4, B 2, C 5), all deaths there 41 (25; A 15, B 12, C 14), the rise ranged and healers in
uld3, uld19, uld23. P2 79 (51) with two P2 wipes: one build, no regression called.

**Failure picked: a P4 Frost Bomb splits the raid from the walking chassis (bug).** P4 Hand Pulse 51
before Berserk (63: 24); 29 came in the 20 s from a P4 bomb's cast (63: 14, 62: 26).

- The MK II chases its target; VX-001 and the ACU ride it. A bomb within ~12 yd of the chassis catches
  the tank, melee and front row; each flees straight away (`MimironFrostBombAction`,
  `Classes/MimironActions.cpp:1332-1343`, no `toward`), so a bomb under the chassis sends them three
  ways, and the chassis walks with the tank. The frost bomb guard and `none bomb` then hold the rest
  where their escape left them until the blast (r13's design).
- uld10 7:39 (bomb 9.3 yd off the chassis): tank north, chassis 47 yd north by 7:50; melee 40-56 yd off
  it to the south-east; two healers with the chassis, two 46-49 yd off at −150°; 3 melee died 7:51-7:53
  to Hand Pulse with no healer in reach. uld12 8:43: the tank's bomb leg (2774,2565) and Shock Blast leg
  (2786,2571) took the chassis 30 yd east; healer Uldgaf's escape went west, then `frost bomb guard
  killed reach spell` until 8:58; 7 melee died 9:00-9:04 with healers 41-49 yd away. uld26 7:56: Ulebar's
  escape to (2727,2569) left him 46 yd off the chassis for 4 s, dead 8:02.
- Per P4 bomb at the blast (`--bomb`, 67 bombs): 52 melee or tanks and 54 others out of every healer's
  reach (63: 31 and 60; 62: 39 and 47); chassis over 20 yd in 17. Hand Pulse over the fuses 6.48 hit a
  cast (63: 6.41).

**Fix.** `GetMimironPhase4BombLean` (`Jobs/MimironDodges.cpp`): in P4, with the MK II alive, not
repairing (`UNIT_FLAG_NON_ATTACKABLE`) and not rooted (the barrage), every bot but the MK II's target
centres its bomb flee fan on the bearing from the bomb to that target; noted `frostbomb lean`. Same
screens, the 90° cut and the fallbacks; P2 untouched. The MK II's target is whoever tanks it, a player
included, so the code is the same with one; 10 and 25 alike; normal mode has no P4 bomb. Model (window
64 positions, floor a 44 yd disc, no screens): out of reach at the blast 52 → 13 and 54 → 22, against
6.4 → 8.3 bots inside a random Hand Pulse cone at the blast.

**Reader:** `--bomb` adds a phase 4 line per P4 bomb: `frostbomb lean` escapes, out of every healer's
reach at the blast (melee and tanks, the rest), Hand Pulse casts over the fuse and hits a cast, Hand
Pulse deaths in the 20 s from the cast; four tests. Findings doc: "So a phase 4 bomb escape leans the
way the chassis goes", the `flee` row and the `--bomb` paragraph.

**Next window:** `frostbomb lean` notes on P4 bombs that catch the raid; at the blast melee and tanks out
of reach well under 31-52 (model 13) and the rest under 47-60 (model 22); Hand Pulse deaths in the 20 s
from a P4 bomb under 14-29, and P4 Hand Pulse before Berserk under 51 (63: 24), A's and C's kills with
6-15 deaths clean. Costs to watch: hits a Hand Pulse cast over the fuse up from 6.4-6.5 (model ~8 at the
blast), P4 mines (12) and Frost Bomb blasts (1) not up.

**Questions for the user.** None.

**Not picked.** P2: stuck. P4 mines 12 (Laser Barrage legs 6 of 12 kills): next if Hand Pulse falls.

**Shared code:** none (Mimiron's dodges job, its frost bomb action and flee overload, reader and its
test, findings doc, this log).
