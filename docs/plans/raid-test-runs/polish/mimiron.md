# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-35: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections).
Scenario `uld-mimiron`: the tank presses the Big Red Button as the pull's start. Hard mode is real when
Summon Flames (Initial) 64563 casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts
Emergency Mode 64582 at phase 2; a kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard
mode runs from window 46.

**Spawn and code shape.** The stock spawn (window 46) changed nothing: the core summons VX-001 and the
ACU at fixed points. The folder follows `docs/raids/README.md` § "Boss folder shape"; only
`MimironTick` writes shared state, and state no tick refreshed for 1 s reads as missing.
From `e976e0bd8` (63) the gate opens at the button: the tick's notes start at 0:00, no phase changed.

**Rosters.** Every pool has all eleven professions at 450 with their perks and profession enchants. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man takes
the first six DPS, the same classes in every design: rogue, DK, enh shaman, ret paladin, mage, hunter; a
warlock joins Mimiron's 10-man group (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (Q1's hold band, walk-in 12.75 s before P2); P2
VX-001 68-103 s; H2 24 s; P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart (9-54 points
each); H3 32 s (fire bots culled); P4 the three parts at 50%, 100-180 s at 25. A clean 25n pull reaches
P4 by 6:20-7:15; every body lost before P4 costs the clock (67: uld23's P3 ran 353 s after 9 P2 deaths).
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`).
**P4's bombs split the raid** unless the escapes lean toward the MK II's tank (r33), and a lean leg must
skirt the MK II's 18 yd Shock Blast reach (r34). P4 ends only if all three parts die inside one Self
Repair window. **P2's killer is the second Frost Bomb** (48 s in, after barrage 1's storm): the melee
flee 34 yd into their bands, take a Heat Wave and a burst or two over the fuse, and heal reach decides
who lives (13% of those out of reach died, 4.5% in reach); P2's healers, 0-60° to one side of the 24 yd
row to r35, spread across the 18 yd front row from r36 (Q18). Other body losses: a burst a melee
carries into the wedge; P3 Water Spray where fire bots crowd the melee; P4 mines. Deafening Siren
(25-man fire bots, 13 yd as area auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- Window 67 (r35, head `e2c25d67a`, 30 pools): hard-mode kills A 9, B 6, C 10 (hard mode real in all
  30); wipes A uld22 and B uld2 (Self Repair desync, Berserk), B uld20 (P2 lost two healers, P4 26 dead,
  wipe 9:06), B uld5 (P3 163 s, P4 170 s, Berserk), B uld23 (P2 9, P3 353 s, Berserk).
- Kills on `8b01793b7` (66, r34) 9/7/8, `3309198bf` (65, r33) 8/7/8, `75bd5a0f4` (64, r32) 9/8/9.
  Berserk wipes over 63-67: 2, 2, 6, 5, 4.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 67, 30 pulls, 190 deaths before Berserk):

1. P4 92 (A 25, B 51, C 16; uld20 26, uld5 11): Hand Pulse 48, mines 28 (13 in 66; 20, 20 before),
   Shock Blast 3, Plasma Ball 2.
2. P2 51 (A 10, B 21, C 20): melee and tanks 31 (Rapid Burst 19, Heat Wave 7, Flames 3, Frost Bomb 2),
   healers 12 (Rapid Burst 7, Flames 3), ranged 8; 20 melee in the 16 s from the second bomb. r36's
   pick under Q18.
3. P3 32: Water Spray 13, Bomb Bots 11, Junk and Assault Bots 4; uld23's P3 never ended.
4. P4 Self Repair desync: uld2 and uld22 in 67, two in 66, uld28 in 65. Read `mimiron.dpsrule` and
   `GetMimironPhase4Focus`'s converge rule: next round's.
5. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800, y 2535-2560) before a
   detour bound.

**Fixes in place** (round: what; verdict).

- Held, r1-r14: hazard read without a sight test, bots leave fire at any health in a handover (r1);
  handover hold band and walk-in (r2-3); core fetch at any ACU health (r4); spray escape to the far
  side, 18 yd lanes, no siren screen (r5); melee walk back into sight after Shock Blast (r6); holder
  screen 60.1 yd and unreachable step (r7); stranded least-burn walk-in, Rapid Burst via the Burst
  Target (r8); Bomb Bot step-out off the blast line (r9); spray dodge never defers to the barrage (r10);
  short barrage arcs over P4 mines, ranged (r11); H3 fire bot cull (Q4), P4 ACU off-tank (Q5), cast cut
  in fire, least-burn flames fallback (r12); bomb leg test for the formation and the tank's anchor,
  charge guard (r13); Revive Pet hold (r14).
- Held, r16-r26: P2 settle off fire (Q6) and P4 healers on the 18 yd row (Q7) (r16); mine trigger and
  step at 3 yd (r17); settle turns at most 90° (Q9, r19); a spray step starts the 2.5 s fire hold (r20);
  no flee destination off the floor (r21); the off-tank takes every P3 Bomb Bot (Q10 a, `p3bomb`, r22);
  a bear bomb tank in Dire Bear Form (r23); P4's leftover fire bots culled (Q13, r24); spray ladder 8
  and 12 yd, Frost Bomb fan to 90° (r25); the bomb tank's siren screen (r26).
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (stuck).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges. Q15: held (Hymn and the
  second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1 → 2 → 0).
- r30: bomb flee resweeps its sector screens allowing fire short of a burn and an outlasted burst cone
  (`frostbomb fire`); sorting held, deaths did not.
- r32: each melee clump's P2 bomb escape held in its band 30-90° off VX-001's back, else the spot farthest
  from the other clump (`frostbomb far`, Q16); sorting held in B, partly A, not C; deaths did not fall.
  Kept; stuck.
- r33: every P4 bomb escape but the MK II target's own centres its fan on the bearing from the bomb to
  him (`frostbomb lean`); held (out of reach at the blast 52/54 → 7/22, 24/26 of 74 bombs in 66).
- r34: a P4 bomb escape from 18 yd or more off the MK II refuses a leg passing within it (`shock`); held
  (legs into the reach 158 → 27, Shock Blast hits on them 7 → 0).
- r35: a P2 melee or tank's band sweep starts from the bearing to the healers' centre (`frostbomb lean`,
  Q17); ran (139 lean escapes), no effect (out of reach 99 → 102, storm melee deaths 17 → 20); kept
  under Q18.
- r36: P2 healers spread across the 18 yd front row like P4's (Q18, `MimironHardModeWedgeIndex` for every
  `hmwedge`); pending.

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
- Backing r33 out for window 65's drop: that came from Berserks after P2 melee losses, uld28 and uld29.
- P2 lean variants (r35 model): unsnapped (band spots found 507 → 483 of 713); toward VX-001 or the
  nearest healer (34%, 32% out of reach against the centre's 31%); a reach-first far pass (52 → 19% out,
  but within 60° of the other clump's slot 161 → 189 of 249, against Q16).

**User answers in force.**

- 2026-11-28, replacing the clean-kill done rule: polished at 8 of 10 hard-mode kills per composition on
  one build, whatever the deaths (window 64 on r32 met it, 9/8/9).
- Q18 (2026-11-29 yes): in P2 the healers spread across the 18 yd front row as in P4 (Q7), not group
  order; the stuck rule is waived for r36 for it. Q17's waiver (r35) has ended.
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
- Q16 (2026-11-28 yes): each clump's second-bomb escape kept 30-90° off VX-001's back on its own side,
  60° apart (r32); its stuck waiver has ended.

**Open questions.** None.

**Stuck watch.** The P2 storm is stuck (r26, r28, r30, r32, r35 under Q17, r36 under Q18): no P2 code
without a user waiver. P4 Hand Pulse picked r21 (off-floor legs) and r33 (bomb split), Q15 built against
its mana race in r28: one more pick with it still first calls stuck.

**Watch.** `--bomb` prints blast figures only for a sampled bomb (5 of window 67's 30 second bombs had
none). C's far sweeps land inside the other clump's screen. A clump is one fire target (melee and tank
P2 Flames 3.2-5.1M). A bomb between a clump and VX-001 leaves the ±90° fan no own-side spot 34 yd off it.
uld27 (67): two far-swept melee died to the blast 31-35 yd off the bomb at the last sample, after a
flames dodge 1.5 s before it (`--bomb` counted no walk-in). A rocket fan with every bearing off the
floor stands still. The bomb tank sits within 2 yd of his 12 yd spot a median 29% of P3, and taunted
bombs hit bystanders. The main tank reaches `p3tank` late; the ACU drifts toward him at its 30 yd chase.
`combat formation move` (shared, disperse 4.0) runs unscreened off-slot in P4 and into live P4 bombs.
The P4 tank-spot drag moves the raid 25-39 yd every ~30 s. Melee sent to the unreachable P4 ACU walk
between slot and stack. The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks
onto a live P4 bomb when no ring step is clean. Siren legs cross spray lanes. A bot off the navmesh has
no flee leg. `mimiron.phase` flickers (H3, P2b, P3b), splitting reader spans. `--burst` drops casts
whose Burst Target has no sample. A P4 Shock Blast escape boxed in by fire, a live bomb and rockets
(`shock none`). Shared, not raised: Reincarnation into the killing lane, Ice Block ending inside a
fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of the room.

## Round 36 (build after e2c25d67a, r35's code)

**Data:** window 67 (`window67-mimiron.md`, 30 valid pulls; 64563 and 64582 in all 30); traces from its
pulls table. Scratch `mim36/`: deaths by phase, mechanic and role before Berserk; per pull the second
bomb's (cast 48 s into P2, sampled in 25 pulls) melee and tanks inside 30 yd, out of reach at the blast,
lean escapes, healer seats off the wedge centre, and the same melee against healers on front-row slots.
Reader `--bomb`, `--phases`, `--pulse`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld20 B | wipe 30 | P2 4 (two healers, Rapid Burst 3:34-3:42); P4 from its start on two healers, 26 |
| uld5 B | wipe 31 | P2 1 healer; P3 163 s, 1; P4 170 s, 11 (Hand Pulse, mines) |
| uld23 B | wipe 28 | P2 9 (melee bursts 3:14-3:19); P3 353 s, 7 (adds, spray, Bomb Bots) |
| uld2 B | wipe 31 | P1 1 (tank Plasma Blast); P3 2; P4 3; Self Repair rounds 8:21 on, 5 more |
| uld22 A | wipe 32 | P3 2; P4 3; Self Repair rounds 8:55 on, P4b 1 |
| uld25 A | kill 10 | P2 1; P4 9 (Hand Pulse 7) |
| uld30 C | kill 10 | P2 2 (Flames); P3 1; P4 5 (one mine, three ranged at 8:34) |
| uld1 A | kill 8 | P2 5 (melee bursts 3:25-3:27); P4 2 |
| uld8 B | kill 8 | P2 4 (melee bursts 3:18-3:19); P4 4 |

The other 21 were 0-7. Before Berserk: P4 92 (A 25, B 51, C 16), P2 51 (A 10, B 21, C 20), P3 32, P3b/P4b
10, H3 4, P1 1.

**Stop rules:** not polished (hard-mode kills A 9, B 6, C 10). P2 stuck, waived for this round (Q18).

**Verdict on r35: ran, no effect; kept under Q18.** 139 `frostbomb lean ok` escapes over 25 second bombs.
Melee and tanks out of every healer's reach at the blast 102 (A 40, B 29, C 33), against 99 in 66 (A
25, B 29, C 45), short of the ~85 modelled; inside 30 yd 244 (A 77, B 77, C 90) against 211. Melee and tank
deaths in the 16 s from it 17 → 20 (A 11 → 6, B 4 → 4, C 2 → 10; Rapid Burst 15, Heat Wave 3, Frost Bomb
2); P2 melee Rapid Burst 19 → 19. Costs: `frostbomb far` sweeps 75 → 83, other-clump legs 31 → 33, clump
gap under 60° 6/19 → 10/22, blast hits 2 (uld27, see Watch).

**Failure picked: the healers' P2 seats cap heal reach over the second bomb (plan change, Q18 yes).**
At its blast the healers stood a summed 70 of 100 healer-samples right of the wedge centre (+10° or
more), 9 left; typical seats 0, +20, +40, +60° at 24 yd (uld17, uld4, uld14). Cause:
`DeriveMimironSpreadSlot`'s `hmwedge` (`Jobs/MimironSpread.cpp:347-367`) took group order outside phase
4, and every roster lists its healers last (indices 10-13 of 14, back row slots 3-6 of 7). On the same
280 melee and tanks within 50 yd of VX-001 at the blast, healers on front-row slots at −60, −20, +20,
+60° leave 31 out of reach against the 102 that were. The same seats put four healers within one 60°
Rapid Burst cone; 40° apart a cone holds two at most (P2 healer deaths 12, Rapid Burst 7; uld20 lost
two, then P4 on two).

**Fix.** `hmwedge` takes `MimironHardModeWedgeIndex` (renamed from `MimironPhase4WedgeIndex`,
`Jobs/MimironWedge.cpp`) in P2 and its walk-in as in P4: the first k living healers in group order on
front-row slots ⌊(i + ½)·n / k⌋, ranged DPS filling the rest in group order. Slots, rows, the settle and
every screen are unchanged. A real healer gets a seat like a bot; 10 and 25 alike (10-man's one-row
wedge spreads its healers the same way); normal mode keeps its `ring`.

**Reader:** `--bomb`'s phase 2 line prints each living healer's seat at the blast, bearing off the
`hmwedge` slots' mean bearing @ yards off VX-001 (uld1: −81@15, −3@29, +23@42, +60@51); a test. Findings
doc: § "Healers take the wedge's front row, spread across it", the lean's measured result, `--bomb`.

**Next window:** second-bomb healer seats near −60, −20, +20, +60 at 18-19 yd; melee and tanks out of
every healer's reach at the blast under 102 of ~280 (model 31 with healers on their slots; expect
40-60); melee and tank deaths in the 16 s from it under 20; P2 melee Rapid Burst under 19; P2 healer
deaths under 12 (Rapid Burst 7). Costs to watch: Frost Bomb blast hits on healers (now 6 yd nearer
VX-001), P2 healer Flames deaths (3), ranged out of VX-001's reach at the blast.

**Questions for the user.** None.

**Not picked.** P4 92 (first by deaths): Hand Pulse 48 follows healers lost earlier (uld20), and mines
28 (13 in 66) is one build's rise. Self Repair desync (uld2, uld22): next. uld23's 353 s P3: one pull.

**Shared code:** none (Mimiron's wedge and spread jobs, reader and its test, findings doc, this log).
