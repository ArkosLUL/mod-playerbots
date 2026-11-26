# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-27: [history/mimiron.md](history/mimiron.md).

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
two of four healers are out Hand Pulse kills (`--pulse`); until r28 priests spent Hymn of Hope at
~3:40-4:10 and their second Shadowfiend at ~6:00-6:40, before P4 opens (`--mana`). P4 ends only if
all three parts die inside one Self Repair window. What loses bodies: the P2 storm after a barrage
(Heat Wave, Rapid Burst, the Frost Bomb), a burst a melee carries across the melee or into the wedge;
P3 Water Spray where fire bots crowd the melee; P4 Hand Pulse and mines. Deafening Siren (25-man fire
bots, 13 yd as area auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- `42db19dba` (window 57, r27's code, 30 pools): A 5, B 6, C 3 clean of 10; wipes A uld22, uld25, B
  uld8, uld11, uld23, uld29, C uld18, uld27 (6 at Berserk), uld28 A reset. Hard mode real in every pull.
- `6d49b57ea` (window 56, r26's code): A 7, B 4, C 9 (B's five wipes the P4 mana race).
- `82c682723` (window 55d, rounds 24-25's code): A 7, B 7, C 6; `90d00fe28` (window 54): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).
- Round 28 has no pulls yet.

**Open failures, ranked** (window 57, 30 pulls, deaths before 9:58; 146 more at Berserk in 6 wipes):

1. P2 storm 43 (Rapid Burst 21, melee and tanks 13; Heat Wave 15; Flames 4): window 56 had 22 + P2b 5.
   r27's clumps send melee onto the wedge's half (round 28). Fixed in r28.
2. P4 Hand Pulse 41 (B 27): priests spend Hymn of Hope and the second Shadowfiend before P4 (43 of 46,
   35 of 44). Q15 built in r28.
3. Clock: P4 ran a median 134 s (window 56 126). Two rendezvous failures a window (57 uld18: melee took
   the pair to 0.2/1.3% with the ACU at 6.4%, MK II Self Repair; uld23: the ACU first); long P3s (uld22
   201 s, uld11 207, uld29 324 after 11 P2 deaths).
4. Mines 27 (P4 19, P3b 4, P1 4; C 10, A 10).
5. P3 Water Spray 25 (C 13), Bomb Bots 10, Junk and Assault Bots 15 (uld29 11), Plasma Ball 12.
6. P1 openers 6. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800,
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
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); both clumps hit 76% → 25% of melee-carried
  casts, but P2 deaths 22 → 43 (melee left the clumps for the wedge's half): kept, fixed in r28.
- r28: P2 flames dodges take the bomb flee's sector screen; both fans sweep clump+wedge, wedge, then
  unscreened; healer priests hold Hymn of Hope to P4 and Shadowfiend from H2 to P4 (Q15); pending.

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
- Q15 (2026-11-26 yes, Q11 (a) asked again): under Firefighter priests hold Hymn of Hope and their second
  Shadowfiend for P4 (r28, healer priests only: a shadow priest's 3 min Shadowfiend is damage).
- Q12 (2026-11-25): only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`,
  DC `d8859c6`); every other boss's 10-man group unchanged.
- Q13 (2026-11-25): fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.
- Q14 (2026-11-26 yes): in P2 the melee and tanks stand in two clumps 90° apart behind VX-001 (r27); if
  they underperform, fix how they are done rather than drop them.

**Open questions.** None.

**Watch.** A clump is one fire target: P2 Flames on melee and tanks +39%, their dodges +37% (window 57
against 56). r28's screened dodges can land 13-16 yd out, past melee reach. r26's cost: the bomb tank
sat within 2 yd of his 12 yd spot a median 29% of P3 (55d 50%), and taunted bombs' blasts hit 17
bystanders, 3 dead (55d 8, 1). `--bombbots` reads a siren whose lift the trace shows without its landing
as on from P3's start (uld23 100% silenced, yet 5 of 5 taunts landed). P3 ran a median 142 s in window 57
(56 134, 55d 141, 54 126): no trend yet. The main tank reaches `p3tank` late (his
approach has no fire-free leg) and the ACU drifts toward him at its 30 yd chase. `combat formation move`
(generic disperse 4.0, shared code) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid
25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack.
The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no
ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee leg at all.
`mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. Shared code, not raised:
Reincarnation into the killing lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried
over a logout, Boomer XP-500 trash west of the room.

## Round 28 (build 42db19dba, r27 built)

**Data:** window 57 (`window57-mimiron.md`, 30 valid pulls, one per pool, no freeze, hard mode real in
all 30), against window 56 (r26). Traces `603_125`-`603_161_mimiron_*` from its pulls table. Scratch
`mim28/` (deaths by phase and mechanic, P2 deaths located, Rapid Burst cross ticks by carrier spot, P2
leg landings, P2 intake by source); the reader's `--burst`, `--walk`, `--fire`, `--bomb`, `--p4pace`,
`--phases` and the new `--mana` on all 60.

| Pool | Out | Deaths |
|---|---|---|
| uld7 A | kill 11 | P2 Heat Wave 2; P4 mines 2, Hand Pulse 2, Flames, Frost Bomb; P3b 3 |
| uld19 A | kill 6 | P4 mines 3, Hand Pulse, Rocket Strike; P3b mine |
| uld22 A | wipe 33 | P2 3; P3 5 (Bomb Bots 3) over 201 s, P4 from 8:07; Berserk 25 |
| uld25 A | wipe 33 | P2 melee 4 (Rapid Burst 3, 3:21-3:27); P4 169 s, done 9:55; Berserk 26 |
| uld28 A | reset 1 | P2 Rapid Burst |
| uld8 B | wipe 30 | P2 2; P4 Hand Pulse 16 from 7:52; Berserk 11 |
| uld11 B | wipe 31 | P2 8 (Heat Wave 4, Rapid Burst 3); P3 7 over 207 s; P4 from 8:25 |
| uld23 B | wipe 30 | P2 2; ACU down first at 8:43, Self Repair; Berserk 27 |
| uld29 B | wipe 30 | P2 11 (Rapid Burst 6, Heat Wave 4); P3 17 (adds 15) over 324 s, no P4 |
| uld3, 6, 9, 15, 30 C | kill 6-9 | P3 Water Spray 8; P4 mines 7, Plasma Ball 2; P2 4; Berserk 4 |
| uld18 C | wipe 32 | P4 Flames 5; MK II Self Repair 9:34 with the ACU at 6.4%; Berserk 25 |
| uld27 C | wipe 32 | P4 from 7:41, done 10:02; Berserk 27 |

The other 14 were clean (0-5). Before Berserk: P2 43 (window 56 22 + P2b 5), P4 Hand Pulse 41 (B 27),
mines 27, P3 Water Spray 25, P3 adds 25, Plasma Ball 12, P4 Flames 10.

**Stop rules:** not polished (A 5, B 6, C 3). Not stuck: the P2 storm was picked in r27 (a question
built) and now; Hand Pulse was never fixed in code.

**Verdict on r27 (two clumps): not held; kept and fixed.** Its own checks: bursts reaching both clumps
59 of 235 melee-carried casts (56: 184 of 243; A 20/78, B 19/74, C 20/83); melee and tanks hit a median
6 of 11 a cast (as expected); melee P2 walking 19.6% (19.4), arc spread 8% (8.5); P2 a median 83 s (81).
But the deaths it targeted rose: P2 Rapid Burst on melee and tanks 2 → 13 (A 1 → 4, B 1 → 7, C 0 → 2),
all P2 deaths A 11 → 13, B 9 + 5 → 26 (uld29 11, uld11 8), C 2 → 4.

**Root cause: melee leave the clumps for the wedge's half.** Melee-to-melee burst ticks fell 7,085 →
5,729, but cross ticks doubled (melee>ranged 589 → 1,264, ranged>melee 601 → 1,205), ranged Rapid Burst
intake +1.8M, melee flat. Melee-carried casts from the wedge's half of VX-001 rose 18 → 43, their ticks
on ranged 405 → 1,078; 30 of those carriers stood within 13 yd of VX-001 (56: 13), 8 still under it.

- Flames dodge (`Classes/MimironActions.cpp` `MimironDodgeFlamesAction::Execute`): a bot on its slot
  aims the fan at its current target, VX-001 for melee, with an 8-12 yd hop from the 9 yd ring, and
  `FleeFan` gets no sector screen: 518 of 920 P2 melee dodges ended on the wedge's half (56), 693 of
  1,249 (57). A clump is one fire target: melee and tank P2 Flames 3.2M → 4.5M (+39%), dodges +37%.
- Frost Bomb flee: the clump screen leaves each clump 90° of the fan, an empty fan swept unscreened next,
  and melee escapes ending on the wedge's half went 6% → 26%.

**Fix** (Mimiron only; hard-mode P2 only, where `GetMimironOtherGroupSector` is valid; 10 and 25):

- `FleeFan` sweeps clump+wedge screened, then wedge only (`clumpScreen` false), then unscreened, then the
  fallback; ranged have no clump sector, so theirs is unchanged.
- The flames dodge passes `sectorScreen` through the position overload of `MoveAwayClearOfMines`, so
  every rung runs the three sweeps.
- Q15 (`MimironDefinition.cpp`): `mimiron hymn of hope hold` zeroes `hymn of hope` for healer priests
  while Firefighter is live and P4 has not opened; `mimiron shadowfiend hold` zeroes `shadowfiend` in P3
  and the handovers whose staging unit is the ACU or a riding VX-001. Bots only by nature, so a real
  priest is untouched.
- Reader: `--burst` adds melee-carried casts from the wedge's half and their ranged ticks; `--fire` the
  P2 melee and tank dodges ending there; new `--mana` (healer mana at P2/P3/P4 open, Hymn of Hope and
  Shadowfiend casts by phase); tests. Findings doc: the bomb flee screen, the flames dodge, the clump
  paragraph, the P4 mana paragraph, the reader lines.

**Next window should show:** `--fire` P2 melee dodges on the wedge's half well under half (57: 693 of
1,249); `--burst` melee-carried casts from that half under 18 (57: 43) and cross ticks back near 600
each way, both clumps still ~25%; P2 deaths near 22 and melee Rapid Burst deaths 2-4. Q15 in `--mana`:
healer priests' Hymn of Hope and second Shadowfiend in P4 (57: 43 of 46 and 35 of 44 before), B's
priests at P4 open above a median 33%, two healers out later in `--pulse`, B's P4 Hand Pulse deaths
under 27. Costs: melee P2 uptime (screened dodges land 13-16 yd out), P2 length, flames `none` notes;
Q15 gives up a late second Hymn inside P4 (57: 6 of 47 priests, 8:16-9:47, after a first by 3:47).

**Not picked.** The P4 rendezvous (two a window in 56 and 57; uld18's melee took the pair to 0.2/1.3%
with the ACU at 6.4%): next candidate. Mines 27 and Water Spray 25: mixed movers. Long P3s: one build.

**Questions for the user.** None.

**Shared code:** none (Mimiron's own flee fan and blocks, reader and its test, findings doc, this log).
