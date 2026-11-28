# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-29: [history/mimiron.md](history/mimiron.md).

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
50%, 100-178 s at 25. A clean 25n pull reaches P4 by 6:30-7:15; every body lost before P4 costs the clock
(uld5 window 61: 7 dead by P3, P3 339 s, Berserk). In P4 the ACU hovers 15 yd above the chassis, out of
every melee swing, so its pace is the ranged's (`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a
mana race: once two of four healers are out Hand Pulse kills (`--pulse`); priests hold Hymn of Hope and
the second Shadowfiend for P4 (Q15, `--mana`), but a long P2 or P3 still opens P4 with B's priests near
10%. P4 ends only if all three parts die inside one Self Repair window. **P2's killer is the second Frost
Bomb** (~51 s in, right after the first barrage's Heat Wave and Rocket Strike): it catches every melee,
and the 16 s after it held 38 of window 61's 57 P2 deaths (59: 33, 57: 14, 56: 16). Other body losses:
a burst a melee carries across the melee or into the wedge; P3 Water Spray where fire bots crowd the
melee; P4 Hand Pulse and mines. Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences
Growl and Dark Command.

**Compositions (25n).**

- `26ff1522a` (window 61, r29's code, 30 pools): A 9, B 7, C 7 clean of 10; wipes A uld4 (19 P2 deaths,
  then P3 adds), B uld5 (P3 339 s) and uld20 (P3 212 s, Berserk), C uld12 (P4 Hand Pulse 14) and uld27
  (P4 176 s, Berserk); kills B uld29 14, C uld3 9. Hard mode real in all 30.
- `9dcd80ed2` (window 59, r28): A 8, B 6, C 6; `42db19dba` (57, r27): A 5, B 6, C 3.
- `6d49b57ea` (56, r26): A 7, B 4, C 9; `82c682723` (55d): A 7, B 7, C 6; `90d00fe28` (54): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).
- Round 30 has no pulls yet.

**Open failures, ranked** (window 61, 30 pulls, 156 deaths before Berserk; 71 at Berserk in five pulls):

1. P2 storm 57 (Rapid Burst 35, Heat Wave 17, Flames 3, Frost Bomb 2; A 26, B 19, C 12; 22 → 43 → 45 →
   57 over windows 56-61), 38 in the 16 s after the second bomb: r30's pick (melee bomb escapes merging
   the clumps or crossing onto the wedge).
2. P4 Hand Pulse 28 (C 21, B 7) plus 41 at Berserk: uld12's 14 came with healers still in; uld20, uld27,
   uld29 after two healers were out (B's priests 9-12% at P4 open).
3. P3 adds 26 (Bomb Bots 10, Junk 9, Assault 7; uld4 11 after 18 lost), Water Spray 7 (+2 in H3).
4. Mines 16 (P4 12, P1 4), Plasma Ball 10, Laser Barrage 3, Shock Blast 3, Rocket Strike 1.
5. Long P3s: uld5 339 s and uld20 212 s (first landing 90-104 s in), both B; one build.
6. P1 7 (mines 4, in item 4; Shock Blast 2, two B melee to the MK II at 0:38; Flames). uld1's stranded
   healer (window 55d) needs navprobe of the east edge (x 2785-2800,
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
- r24: fire bots alive when P4 starts stay cull targets (Q13); held.
- r25: spray escape ladder 8 and 12 yd; Frost Bomb fan stops at 90°; held.
- r26: the bomb tank takes the casters' siren screen and dodge; held.
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (r30's pick).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges (wedge-half landings
  55% → 25%); the bomb flee's own screen did not hold (wedge-half escape legs after the second bomb 22%
  → 11% → 20%, windows 57-61). Q15: held (Hymn and the second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1, none in H2/P3b/H4).
- r30: bomb flee resweeps each sector screen allowing fire short of a burn and an outlasted Rapid Burst
  cone (`frostbomb fire`), unscreened sweep from the bot's own side; pending.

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

**Stuck watch.** The P2 storm was picked in r26, r28 and r30: if window 62 still has it first, r31
reports stuck with what was tried (Q14's clumps, r28's dodge and flee screens, r30's flee ladder).

**Watch.** A clump is one fire target: melee and tank P2 Flames 3.2M (window 56), 4.5M, 5.1M (59). A bomb
between a clump and VX-001 leaves the ±90° fan no own-side spot 34 yd off the bomb, so a merge stays
forced there: the offline model still lands 24 of window 61's 185 escape notes on the wedge's half and
29 in the other clump under r30. Q15's cost: B's priests open P4 at ~10% after a
long P3 (uld20, uld29). A rocket fan at the floor's edge with every bearing off the floor stands still
(uld29 window 59). r26's cost: the bomb tank sat within 2 yd of his 12 yd spot a median 29% of P3, and
taunted bombs' blasts hit bystanders. `--bombbots` reads a siren whose lift the trace shows without its
landing as on from P3's start. The main tank reaches `p3tank` late (his approach has no fire-free leg)
and the ACU drifts toward him at its 30 yd chase. `combat formation move` (generic disperse 4.0, shared
code) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid 25-39 yd every ~30 s under
Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack. The H3 cull loses to
leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no ring step is clean.
Siren legs across a spray lane. A bot off the navmesh has no flee leg at all. `mimiron.phase` flickers
(H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. `--burst` drops casts whose Burst Target has no
sample (uld4: 3 rows over the cascade's 20 s). Shared code, not raised: Reincarnation into the killing
lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried over a logout, Boomer XP-500
trash west of the room.

## Round 30 (build 26ff1522a, r29 built)

**Data:** window 61 (`window61-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30). Traces `603_91`-`603_120_mimiron_*` from its pulls table; windows 56, 57, 59 (builds 11-26 17:13,
19:52, 23:19) for the bomb baseline. Scratch `mim30/` (deaths by phase and mechanic with Berserk split,
P2 deaths with 8 s intake, burst timelines and positions, P2 bomb windows: deaths, cone population and
Rapid Burst intake, an offline rebuild of the bomb flee fan per escape note); the reader's `--phases`,
`--rockets`, `--spin`, `--burst`, `--wedge`, `--p3`, `--bomb`, `--pulse`, `--mana` on all 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld4 A | wipe 31 | P1 mine; P2 19 (10 in the 16 s after the 3:07 bomb); P3 Assault 6, Junk 5 |
| uld5 B | wipe 31 | P1 Shock Blast; P2 5, H2 1; P3 7 over 339 s; Berserk 16 |
| uld20 B | wipe 30 | P2 Heat Wave; P3 3 over 212 s; P4 Laser Barrage 2; Berserk 24 |
| uld29 B | kill 14 | P2 4; P4 Hand Pulse 7, mines 3 (two healers out from 7:21) |
| uld3 C | kill 9 | P2 4 melee (one 12-melee pile after the bomb); P3 2; P4 Shock Blast; Berserk 2 |
| uld12 C | wipe 31 | P3 Bomb Bot; P4 Hand Pulse 14 (8:59-9:17), Plasma Ball 3, Rocket Strike; Berserk 12 |
| uld27 C | wipe 31 | P2 4 melee (a pile); P3 2; P4 176 s: Hand Pulse 3, mines 3, Plasma Ball 2; Berserk 16 |

The other 23 were clean (0-5).

**Stop rules:** not polished (A 9, B 7, C 7). Not stuck: the P2 storm was picked in r26 and r28; this is
its third pick (Stuck watch).

**Verdict on r29 (Rocket Strike): held in A, B and C.** `--rockets`: Rocket Strike deaths 1 (59: 8, 57:
3, 56: 7), uld12 P4 8:55 after `rocket fire fallback`, during its Hand Pulse collapse; none in H2, P3b or
H4; no `rocket unsafe`; `rocket fire` sweeps where P2 ran out (`rocket fire fallback` 2-14 a pull). Cost:
392 `approach none rocket` notes over 30 pulls.

**Failure picked: melee bomb escapes merge the clumps or cross onto the wedge (bug against Q14).**
Each of the 16 pulls with P2 deaths lost bots 52-72 s into P2, the fuse and blast of the bomb summoned
~51 s in (spawn 3:07-3:22). That bomb lands on a burning node near VX-001 and catches 10-12 melee.
uld4: bomb 13.6 yd off VX-001 on clump a (`frostbomb ok +0`, no refusal counted: the note is the last
pass's), the melee fled through the boss to 23-36 yd at 0-15° off the wedge's centre (positions at
3:16), and 10 died 3:20-3:23 with 15-31k of Rapid Burst each in 8 s. uld27 and uld3: both clumps'
escapes ended in one 12-melee pile 26-29 yd out (uld3: clump a `-68`, clump b `-90`, destinations 5 yd
apart; 11 melee in one burst at 3:19.3).

- `FleeFan` (`Classes/MimironActions.cpp`) sweeps clump+wedge screened, then wedge only, then
  unscreened; each pass keeps the 5 yd fire screen and the live Rapid Burst cone. The fuse outlives a
  fire tick and the 3 s cone, yet those refusals dropped the sector screens first.
- New reader sorting (`--bomb`): melee and tank escape legs after the second bomb on the wedge's half 53
  of 261 (20%), in the other clump's 45° 39 (15%); window 59 29 of 265 and 49, 57 55 of 249 and 16, 56
  (one arc) 19 of 315.
- Offline rebuild of the fan per escape note (fire nodes, the live cone, floor at 44 yd): of 74 escapes
  landing in the other clump or the wedge, 15 lost the own side only to the live cone, 11 only to fire,
  40 had no own-side bearing at all; the unscreened pass took the bearing nearest straight away, the
  wedge's centre, where a bearing 86-178° off it was open in most.
- Effect: Rapid Burst intake in the 16 s after the second bomb a median 1.29× the rest of P2 (59 1.11, 57
  1.27, 56 1.14); bombs at ≥1.6× killed 2.1 a bomb against 0.93.

**Fix** (Mimiron only; hard-mode P2, where the sectors are valid, 10 and 25; P4 and normal mode keep
every path; no player branch):

- Before the bomb flee drops a sector screen it resweeps with the same screens, refusing only a burning
  spot (3.5 yd) and skipping the live cone on a leg of 3 s or more (`ULDUAR_MIMIRON_RAPID_BURST_SECONDS`),
  noted `frostbomb fire ok`.
- The unscreened pass starts from the bot's own side (`toward` = the other group's sector centre + 180°).
- Reader: `BOMB_FLEE` reads `frostbomb fire`; `--bomb` sorts P2 melee and tank escape legs (own side,
  other clump, wedge) and counts fire sweeps; test. Findings doc: "A bomb escape gives up fire before a
  sector", the `flee` row and the `--bomb` line.

The model forecasts wedge landings 44 → 24 of 185 escape notes (59: 23 → 1, 57: 38 → 4).

**Next window should show** (`--bomb`, second bomb on): melee escape legs on the wedge's half under 10%
(61: 20%), other clump at most ~18% (61: 15%), `frostbomb fire` sweeps in most pulls; P2 deaths in the
16 s after that bomb well under 38, P2 deaths under 45, melee P2 Rapid Burst deaths under 22. Costs: melee
P2 Flames intake (59: 5.1M) and fire ticks right after an escape.

**Not picked.** P4 Hand Pulse 28: Q15 holds; uld12's collapse came with healers in, the rest after long
P3s drained B's priests. P3 adds 26: uld4's 11 followed 18 P2 deaths. Long P3s (uld5, uld20): one build.
Mines 16: mixed movers.

**Questions for the user.** None.

**Shared code:** none (Mimiron's flee fan and a constant, reader and its test, findings doc, this log).
