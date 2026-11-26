# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-26: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections; scratch
scripts live in the lane scratchpad, never carried forward). Scenario `uld-mimiron`: the tank presses the
Big Red Button as the pull's start. Hard mode is real when Summon Flames (Initial) 64563 casts at ~7.1 s,
Flames 64566 ticks from the opening and VX-001 casts Emergency Mode 64582 at phase 2; a kill counts only
then. Berserk 64238 at 10:00 is the clock. 10n hard mode runs from window 46.

**Spawn.** Rounds 1-22 ran on a hand-placed 25-man Mimiron; window 46 on the stock one. It changes
nothing (the core summons VX-001 and the ACU at fixed points, no bot code reads his position); older
windows compare directly.

**Code shape.** From `2676bc65a` (first pulled on `82c682723`, window 55d) the boss folder is split into
State/Classes/Jobs files per `docs/raids/README.md` § "Boss folder shape"; only `MimironTick` writes
shared state, and state no tick refreshed for 1 s reads as missing.

**Rosters.** From window 34 every pool has all eleven professions at 450 with their perks and profession
enchants: compare deaths with window 33 and older only by mechanic and target, never by total. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man takes
the first six DPS, the same classes in every design: rogue, DK, enh shaman, ret paladin, mage, hunter; a
warlock joins Mimiron's 10-man group (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (the raid holds a band 40 yd out, walks in 12.75 s
before P2); P2 VX-001 68-103 s; H2 24 s; P3 ACU 113-171 s at 25, set by Magnetic Core landings ~54 s apart
(9-48 points each; airborne it loses ~0.05-0.15%/s); H3 32 s (fire bots culled); P4 the three parts at
50%, 100-178 s at 25. A clean 25n pull reaches P4 by 6:30-7:15; every body lost before P4 costs the clock.
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check (both ranged alive or Berserk). At 25n P4 is a mana race: once
two of four healers are out Hand Pulse kills (`--pulse`); priests spend Hymn of Hope at ~3:40-4:10 and
their second Shadowfiend at ~6:00-6:40, before P4 opens. What loses bodies: the P2 storm after a barrage
(Heat Wave, Rapid Burst, the Frost Bomb), a burst a melee carries across the melee; P3 Water Spray where
fire bots crowd the melee; P4 Hand Pulse and mines. Deafening Siren (25-man fire bots, 13 yd as area
auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- `6d49b57ea` (window 56, r26's code, 30 pools): A 7, B 4, C 9 clean of 10; wipes uld5, uld11, uld17,
  uld20, uld23 (all B: P4 mana race, four at Berserk). Hard mode real in every pull.
- `82c682723` (window 55d, rounds 24-25's code): A 7, B 7, C 6; `90d00fe28` (window 54): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).
- Round 27 has no pulls yet.

**Open failures, ranked** (window 56, 30 pulls, deaths before 9:58; 63 more at Berserk in 4 wipes):

1. P4 Hand Pulse 69 (B 53, A 10, C 6): B had two healers out in 7 of 10 pulls (uld5 7 s into P4), its
   holy priest entering P4 at 11-37% mana in 6 of 10. Plan change: Q15.
2. P2 storm 25 (Heat Wave 8, Frost Bomb 8, Rapid Burst 6, Flames 3): a melee-carried burst hit a median 6
   of 11 melee and tanks, both halves of the arc in 184 of 243 casts. Q14 built in r27.
3. P4 mines 21 (A 16).
4. Plasma Ball 14 (P4 9, B 8; P3 5).
5. P3 Water Spray 10 (C 6: uld30 3 in one lane), Bomb Bots 5, Junk Bots 3.
6. P1 openers 5. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800,
   y 2535-2560) before a detour bound.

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
- r24: fire bots alive when P4 starts stay cull targets (Q13); held (uld21 opened P4 with 6, closed 0).
- r25: spray escape ladder 8 and 12 yd; Frost Bomb fan stops at 90°; held (60 pulls: no escape refused
  on every rung, no leg past 90°).
- r26: the bomb tank takes the casters' siren screen and dodge; held (window 56: 1 taunt failed under
  the siren against 63, P3 Bomb Bot deaths 5 against 20).
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); pending.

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
- Q11 (2026-11-24 yes, dropped 2026-11-25 because Mimiron met the done rule): the phase 4 healer mana
  change is not built. Asked again as Q15.
- Q12 (2026-11-25): only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`,
  DC `d8859c6`); every other boss's 10-man group unchanged.
- Q13 (2026-11-25): fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.
- Q14 (2026-11-26 yes): in P2 the melee and tanks stand in two clumps 90° apart behind VX-001 (r27).

**Open questions.** Q15 (round 27): build Q11 (a), priests hold Hymn of Hope and the second Shadowfiend
for P4.

**Watch.** r26's cost: the bomb tank sat within 2 yd of his 12 yd spot a median 29% of P3 (55d 50%), and
taunted bombs' blasts hit 17 bystanders, 3 dead (55d 8, 1). `--bombbots` reads a siren whose lift the
trace shows without its landing as on from P3's start (uld23 100% silenced, yet 5 of 5 taunts landed).
P3 ran a median 134 s in window 56 (55d 141, 54 126): no trend. The main tank reaches `p3tank` late (his
approach has no fire-free leg) and the ACU drifts toward him at its 30 yd chase. `combat formation move`
(generic disperse 4.0, shared code) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid
25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack.
The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no
ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee leg at all.
`mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. Shared code, not raised:
Reincarnation into the killing lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried
over a logout, Boomer XP-500 trash west of the room.

## Round 27 (build 6d49b57ea, r26 built)

**Data:** window 56 (`window56-mimiron.md`, 30 valid pulls, one per pool, no freeze). Traces
`603_150`-`603_180_mimiron_*` from its pulls table. Scratch `mim27/` (deaths by phase and mechanic,
healer mana at the P3 and P4 opens, priest mana cooldown casts); the reader's `--bombbots`, `--burst`,
`--pulse` and `--walk` on all 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 8 | P1 Flames; P4 Hand Pulse 4, mines 3 |
| uld13 A | kill 11 | P2 Heat Wave 4, Rapid Burst 3 (3:15-3:44); P4 mines 2 |
| uld22 A | kill 7 | P2 3 (3:16-3:27); P3 Bomb Bot; P4 mines 2 |
| uld5 B | wipe 31 | P4 Hand Pulse 22, Plasma Ball 5 (two healers out 7 s into P4) |
| uld11 B | wipe 30 | P2 5 (3:28-3:33); P4 3, then Berserk 22 |
| uld17 B | wipe 31 | P3 3; P4 Hand Pulse 12 (8:22-8:41), then Berserk 12 |
| uld20 B | wipe 30 | P2 2; P4 Hand Pulse 7, mines 3, then Berserk 15 |
| uld23 B | wipe 30 | P2b Frost Bomb 3; P3b Hand Pulse 5; P4 4, then Berserk 14 |
| uld14 B | kill 6 | P2 Frost Bomb; P4 Hand Pulse 2 |
| uld18 C | kill 8 | P1 mine; P3 Junk Bot; P4 Hand Pulse 4 |

The other 20 pulls were clean (0-5). Before Berserk: P4 Hand Pulse 69 (B 53), P2 25, P4 mines 21 (A 16),
Plasma Ball 14 (B 10), P3 Water Spray 10, P4 Flames 6, P3 Bomb Bots 5, P1 5.

**Stop rules:** not polished (A 7, B 4, C 9 of 10). Not stuck: the P2 melee arc was picked once (r26, a
question); Hand Pulse was last asked in r21 (Q11), never built.

**Verdict on r26 (bomb tank siren screen): held in A, B and C.** `--bombbots` over 30 pulls: taunts
failed under the siren 1 (55d 63), the bomb tank silenced a median 2% of P3 (55d ~38%), bombs left
untaunted after a failure 1 with no victim (55d 43, 36 victims), 130 of 140 bombs taunted, P3 Bomb Bot
deaths 5 (A 3, C 2, B 0; 55d 20). Cost: his "within 2 yd of 12" share fell to a median 29% (55d 50%) and
taunted bombs hit 17 bystanders, 3 dead (55d 8, 1): watch, not worth undoing at 15 fewer deaths.

**B's five wipes.** Not r26: B's bomb tank lost no bombs (0 Bomb Bot deaths) and its P3 ran 117-157 s.
They are Q11's mana race: two of four healers out in P4 in 7 of 10 B pulls (uld5 6:38, uld17 7:55, uld20
7:50, uld11 8:41, uld23 9:18), A 3 and C 4, all late. B's holy priest entered P4 at 11-37% mana in 6 of
10 (C's priests 21-84%). B's two healing priests cast Hymn of Hope at 3:37-5:58 in 17 of 18 (uld2's
holy priest held his to 7:59: no healer out there) and their second Shadowfiend before P4 opened in 11
of 18, every one in the three B pulls that wiped at Berserk with healers out (uld11, uld17, uld20). One
build, so no regression called on B; Q11 was dropped only because Mimiron met the done rule, so it goes
back to the user as Q15.

**Built: Q14, the user's answer (2026-11-26).** Rapid Burst hits the 60° cone off VX-001 toward a random
player; `p2melee` spread every melee and tank over ±45° of VX-001's back, so a burst on a melee hit a
median 6 of 11 (`--burst`, per pull 36-82%) and both halves of the arc in 184 of 243 melee-carried casts.

**Fix** (Mimiron only; hard-mode P2, 10 and 25; P4's `p4melee` arc and normal mode unchanged):

- `MimironMeleeArcIndex` (`Jobs/MimironWedge.cpp`) counts the arc as before; `MimironPhase2ClumpOffset`
  puts the first half in group order at back −45°, the rest at +45°, each on one point of the 9 yd ring
  (`Jobs/MimironSpread.cpp`). A death moves at most the boundary bot across.
- `GetMimironSpreadSlot` gains a tolerance out: 2 yd for `p2melee` (`ULDUAR_MIMIRON_PHASE2_CLUMP_TOLERANCE`,
  13° on the ring, inside `_CLUMP_HALF_ANGLE` 15°), 5 elsewhere; the arc spread walk, the formation guard
  (`MimironDefinition.cpp`) and the fire dodge's "toward the slot" read it.
- `GetMimironOtherClumpSector`: melee P2 slot substitutes (`Jobs/MimironApproach.cpp`) and the Frost Bomb
  fan (`Classes/MimironActions.cpp`) also refuse the other clump ±45°; ranged refuse the back ±90° (was
  ±75°). An emptied fan still sweeps unscreened.
- A real player in the melee keeps his index, so the bots' clumps are the same with or without one.
- Reader: `--burst` adds the melee-carried casts, the melee and tanks hit (median and share) and how many
  hit both clumps by the `p2melee` slot index; test. Findings doc: the P2 melee paragraph, the Frost
  Bomb screen, the formation guard, the reader lines.

**Next window should show** (`--burst`): melee-carried casts hitting both clumps near 0 (56: 184 of
243), the melee and tanks hit at most the carrier's clump, 6 of 11-12 (56: median 6 of 11, a pull's
median up to 9, so the median itself barely moves), P2 Rapid Burst deaths of melee and tanks down. Costs
to watch: melee P2 walking (`--walk`, 56 median 19.3%, arc spread 8%), P2 length (56 median 81 s), melee
Frost Bomb flee `none`/`fallback` notes.

**Not picked.** P4 mines 21 (A 16) and Plasma Ball 14: both mixed movers, one composition each. P3
Water Spray 10 (uld30 3 in one lane at 5:31). P1 5.

**Questions for the user.**

- **Q15 (P4 healer mana, Q11 asked again).** B lost five of ten pulls in phase 4: Hand Pulse hits the
  whole raid, and once two of four healers are dead or out of mana it kills. That happened in 7 of 10 B
  pulls, once 7 s into phase 4. B's holy priest started phase 4 with 11-37% mana in 6 of 10, because
  both priests spend Hymn of Hope near the end of phase 2 and their second Shadowfiend near the end of
  phase 3. Choice: (a) under Firefighter, bot priests hold Hymn of Hope and the second Shadowfiend until
  phase 4 opens (Q11 (a), no DPS lost); (b) a fifth healer at 25 (one DPS fewer, ~6% of phase 4's
  output); (c) keep. Recommendation: (a), then (b) if B still loses two healers before ~9:00.

**Shared code:** none (Mimiron slots, screens and tolerance, reader and its test, findings doc, this
log).
