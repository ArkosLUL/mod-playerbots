# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-28: [history/mimiron.md](history/mimiron.md).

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

- `9dcd80ed2` (window 59, r28's code, 30 pools): A 8, B 6, C 6 clean of 10; wipes A uld25 (Berserk
  after 8 P2 deaths), C uld9 (13 P2 deaths, then P3 Assault Bots); B's four misses are kills with 7-9
  deaths, mostly P4. Hard mode real in every pull.
- `42db19dba` (window 57, r27's code): A 5, B 6, C 3 (8 wipes, 6 at Berserk).
- `6d49b57ea` (window 56, r26's code): A 7, B 4, C 9 (B's five wipes the P4 mana race).
- `82c682723` (window 55d, rounds 24-25's code): A 7, B 7, C 6; `90d00fe28` (window 54): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).
- Round 29 has no pulls yet.

**Open failures, ranked** (window 59, 30 pulls, 165 deaths before Berserk; 22 more at Berserk in uld25):

1. P2 storm 45 (Rapid Burst 22, melee 15; Heat Wave 13; Flames 4; Frost Bomb 4; A 16, B 9, C 20): 26 in
   three cascades 57-67 s into P2 (uld9 13, uld25 8, uld28 5), after the first barrage and the second
   Frost Bomb. r28's cause is gone; no single cause found (round 29). Melee Rapid Burst deaths 2 (window
   56, one arc), 13, 15 since the clumps.
2. Mines 27 (P4 22, P1 3, H4 2): P4 killing blows by mover barrage dodge 8, Shock Blast escape 3, reach
   melee 3, the rest one or two each.
3. P4 Hand Pulse 26 (B 14, C 9, A 3; window 57 41): Q15 holds; what is left follows healer deaths (uld27
   two healers out 24 s into P4).
4. P3 Assault and Junk Bots 13 (uld9 12), Water Spray 10, Bomb Bots 9.
5. Rocket Strike 8 (windows 56 7, 57 3): fixed in r29.
6. P4 Flames 7, Shock Blast 7, Plasma Ball 6. Clock: P2 84 s, P3 127 s, P4 125 s medians; no rendezvous
   failure in window 59.
7. P1 openers 6. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800,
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
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); both clumps hit 76% → 25-30% of melee-carried
  casts, but P2 deaths 22 → 43 → 45: kept (Q14).
- r28: P2 flames dodges take the bomb flee's sector screen; held (dodges on the wedge's half 55% → 25%,
  cross ticks halved), P2 deaths flat. Q15 (priests hold Hymn of Hope and Shadowfiend for P4): held, B's
  Hand Pulse deaths 27 → 14 and wipes 4 → 0.
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens on the flee fan, slot approaches and the main tank's
  anchor walk; pending.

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

**Watch.** A clump is one fire target: melee and tank P2 Flames 3.2M (window 56), 4.5M, 5.1M (59).
r28's screened dodges can land 13-16 yd out, past melee reach. The first barrage's settle turn matched
window 59's cascades (≥70°: 29 dead in 14 pulls, else 6 in 16) but not window 57's (≥70°: 2 in 6): one
more build before it is a question. Q15's cost: B's priests open P4 at a median 14% mana and spend the
held cooldowns in its first ~40 s (uld2: two healers under 10% for 6 s at P4 open). A rocket fan at the
floor's edge with every bearing off the floor stands still (uld29, `rocket fallback`, `move22`). r26's cost: the bomb tank
sat within 2 yd of his 12 yd spot a median 29% of P3 (55d 50%), and taunted bombs' blasts hit 17
bystanders, 3 dead (55d 8, 1). `--bombbots` reads a siren whose lift the trace shows without its landing
as on from P3's start (uld23 100% silenced, yet 5 of 5 taunts landed). P3 ran a median 127 s in window 59
(57 142, 56 134, 55d 141): no trend. The main tank reaches `p3tank` late (his
approach has no fire-free leg) and the ACU drifts toward him at its 30 yd chase. `combat formation move`
(generic disperse 4.0, shared code) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid
25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack.
The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no
ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee leg at all.
`mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. Shared code, not raised:
Reincarnation into the killing lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried
over a logout, Boomer XP-500 trash west of the room.

## Round 29 (build 9dcd80ed2, r28 built)

**Data:** window 59 (`window59-mimiron.md`, 30 valid pulls, one per pool, no freeze; Summon Flames
(Initial) and Emergency Mode cast in all 30). Traces `603_61`-`603_90_mimiron_*` from its pulls table.
Scratch `mim29/` (deaths by phase and mechanic, P2 deaths by time into P2, P2 intake by source, rocket
deaths with marker reads and flee notes); the reader's `--fire`, `--burst`, `--mana`, `--pulse`,
`--mines`, `--wedge`, `--spin`, `--heal`, `--flips` on all 30, `--mines`, `--wedge`, `--flips` on
window 57's 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld4 A | kill 9 | P2 Rapid Burst 2; P4 mines 3, Hand Pulse 3, Flames |
| uld25 A | wipe 33 | P2 8 (3:23-3:57, 4 melee in 0.4 s); P4 mines 2, Shock Blast; Berserk 22 |
| uld2 B | kill 7 | P1 Plasma Blast; P4 Rocket Strike 3, Hand Pulse 2, Laser Barrage |
| uld14 B | kill 7 | P1 MK II melee; P4 mines 3, Hand Pulse, Flames; H4 mine |
| uld17 B | kill 8 | P2 Flames; P4 Hand Pulse 2, Flames 2, Shock Blast; P3b Hand Pulse; H4 mine |
| uld26 B | kill 9 | P2 Rapid Burst; H2 Rocket Strike; P4 Hand Pulse 4, Plasma Ball, Flames, mine |
| uld3 C | kill 6 | P1 mines 2; P3 Bomb Bots 2; P4 mine, Flames |
| uld6 C | kill 6 | P2 Frost Bomb, Heat Wave; P3 Water Spray; P4 mines 2, Shock Blast |
| uld9 C | wipe 31 | P2 13 (3:12-3:19); P3 Assault Bots 11, Water Spray 3, Bomb Bots 2, 2 more |
| uld27 C | kill 11 | P2 Heat Wave; P4 Hand Pulse 5, mines 3, Shock Blast 2 |

The other 20 were clean (1-5).

**Stop rules:** not polished (A 8, B 6, C 6). Not stuck: the P2 storm was picked in r26 and r28 (r27
built Q14) and is not picked now; Rocket Strike was never picked.

**Verdict on r28: held by its checks, P2 deaths flat; Q15 held.**

- `--fire`: P2 melee and tank dodges ending on the wedge's half 322 of 1,299 (57: 693 of 1,249); A 55/307,
  B 124/479, C 143/513.
- `--burst`: melee-carried casts from the wedge's half 25 (57: 43; A 4, B 7, C 14), their ranged ticks
  468 (1,078); cross ticks 596 and 619 each way (1,264, 1,205); both clumps hit in 75 of 254 (30%).
- P2 deaths 45 (43): A 13 → 16, B 26 → 9, C 4 → 20; melee Rapid Burst 15 (13). 26 of them in uld9,
  uld25 and uld28.
- `--mana`: Hymn of Hope 39 of 43 casts in P4 (one P3b), the second Shadowfiend 46 of 47. B's priests open
  P4 at a median 14% (the r28 forecast of "above 33%" was wrong: the held cooldowns land after the open),
  B's P4 Hand Pulse deaths 27 → 14, two healers out in 6 of 10 B pulls, from 8:08 on except uld2 (two
  priests under 10% mana at the open, back after Shadowfiend and Hymn at 6:52-6:54). B wipes 4 → 0.

**Not picked: the P2 storm (45).** Every cascade is 57-67 s into P2: the first barrage, its settle walk,
Heat Wave and Rocket Strike, then the second Frost Bomb lands among 13-23 bots and healers flee (`--heal`
uld9: healers moving 75-100% 3:00-3:08, raid 88% → 47%). Melee P2 intake by source against window 56:
Rapid Burst 13.5M (13.8M), Heat Wave 17.5M (16.5M), Flames 5.1M (3.2M). The settle turn (`--wedge`) fits
window 59 (≥70°: 29 dead in 14 pulls, else 6 in 16) but not window 57 (≥70°: 2 dead in 6, keep: 10 in
11), so no question on one build. Mines (27): mixed movers; the barrage dodge's 8 come from a ring step that
already prefers a mine-clear spot and crosses mines only when none is left. Hand Pulse (26): Q15's first window.

**Failure picked: Rocket Strike dodges that never ran or stood still (8 deaths, bug).** The trace has no
marker position (34047 appears only as the damage source), so each death is read off the victim's notes
and legs (`--rockets`, new):

- uld26 H2 3:55.0, uld22 P3b 8:23.1, uld12 H4 8:56.9: no rocket note at all. `IsMimironRocketDodgeDue`
  (`Jobs/MimironDodges.cpp`) returned false unless VX-001 was alive in `possible targets no los`
  (`GetUldUnitByEntry`, `Shared/UldTargets.cpp:15`): not in the handover, not during Self Repair.
- uld2 P4 8:16.7 Uldyap: `rocket unsafe (fire14 rocket8)` at 8:12.657 (a second marker near), stood 4 s.
- uld2 P4 8:39.18 Uldyaw and Uldyan: `MimironShockBlastAction::Execute` returned `IsMelee` for melee
  already clear (OK 8:38.51, 8:38.67) while arc spread legs (`detour +35`, `+50`) carried both across
  the marker; Uldyaw had fled it at 8:37.793 (`rocket ok`) and was walked back 0.6 s later.
- uld7 P4 7:11.97: a Frost Bomb escape leg (7:11.308) ran into a marker; `rocket locked` behind it.
- uld29 P4 7:29.62: `rocket fallback (move22)` at the east edge (2796, 2571), stood 5 s: not covered.

**Fix** (Mimiron only; every phase, 10 and 25, normal and hard; no player branch):

- `IsMimironRocketDodgeDue` reads the marker alone, in the room.
- The Shock Blast action's melee hold returns false when a rocket dodge is due.
- `MimironRocketStrikeAction` sweeps without fire, then with fire allowed (`rocket fire`) before the
  fallback.
- `IsMimironLegRocketSafe` (`Jobs/MimironHazards.cpp`, run radius 5 yd, markers the bot starts inside
  skipped): the flee fan counts a crossing leg as `rocket`; the slot approach's direct leg, detours,
  cross and stranded legs refuse it, `approach none rocket` when nothing passes; the main tank's anchor
  walk (`IsMimironSpreadWalkDue`, the drag that moves the P4 stack) holds on it as on a bomb leg
  (review).
- Reader `--rockets` (per-phase rocket flee outcomes; each Rocket Strike death with its last rocket note
  and leg) and its test; findings doc paragraph, `flee` and `approach` rows, reader line.

**Next window should show** (`--rockets`): Rocket Strike deaths at most 2 (59: 8, 57: 3, 56: 7), none in
H2, P3b or H4, none after `rocket unsafe`, `rocket fire` notes where P2 ran `rocket fallback` (59: 66).
Costs: more `approach none rocket` and detours in P4, Shock Blast melee walking back during a rocket.

**Questions for the user.** None.

**Shared code:** none (Mimiron's dodges, flee fan and approach, reader and its test, findings doc, this
log).
