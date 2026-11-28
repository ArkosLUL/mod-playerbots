# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-31: [history/mimiron.md](history/mimiron.md).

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
shared state, and state no tick refreshed for 1 s reads as missing. From `e976e0bd8` (window 63) the
default gate opens at the button (in progress), so the tick's first notes land at 0:00; no phase changed.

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
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`), but
a long P2 or P3 still opens P4 with B's priests near 10%. P4 ends only if all three parts die inside one
Self Repair window. **P2's killer is the second Frost Bomb** (cast 48 s into P2, right after the first
barrage's Heat Wave and Rocket Strike): when it lands on the melee (28 of 30 pulls in window 62, 20 of
30 in 63) they flee 34 yd off it, and a Rapid Burst on a melee where both clumps' escapes meet hits 8-10
(`--bomb`: escape sides, own band, clump bearings, bursts reaching both clumps). The 16 s from it held 42
of window 62's 55 P2 deaths, 24 of 63's 51. A slow P3 snowballs: fewer cores, more adds and fire bots.
Other body losses: a burst a melee
carries across the melee or into the wedge; P3 Water Spray where fire bots crowd the melee; P4 Hand Pulse
and mines. Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl and Dark
Command.

**Compositions (25n).**

- After `e976e0bd8` (window 63, r30's code again, 30 pools): A 6, B 8, C 5 clean of 10; wipes A uld25 (P4
  parts never died in one Self Repair window, Berserk), B uld5 (P3 330 s) and uld2 (P3 301 s), C uld12 (P2
  7, Berserk); kills A uld1 8, uld10 8, uld4 7, C uld15 10, uld3 9, uld18 8, uld6 7. Hard mode real in all
  30.
- `0241babb6` (62, r30): A 6, B 7, C 7; `26ff1522a` (61, r29): A 9, B 7, C 7; `9dcd80ed2` (59, r28): A 8,
  B 6, C 6; `42db19dba` (57, r27): A 5, B 6, C 3; `6d49b57ea` (56, r26): A 7, B 4, C 9.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 63, 30 pulls, 171 deaths before Berserk; 47 at Berserk in three pulls):

1. P2 storm 51 (Rapid Burst 21, Heat Wave 13, Flames 12, Frost Bomb 4; A 12, B 19, C 20; 57 → 55 → 51
   over windows 59-63), 24 in the 16 s from the second bomb; where the clumps' escapes sat under 60°
   apart (13 of 20 bombs) melee Rapid Burst deaths ran 0.85 a pull against 0.29 (62: 0.90, 0.43). r32's
   band under Q16.
2. Long B P3s 42 (uld5 330 s, uld2 301 s, both wipes): Assault Bots alive a median 68-74 s (clean uld11:
   31 s), 2 cores looted each, 23-27 Junk Bots, up to 18-21 fire bots silencing 1072-1549 raid-s. B has
   one or two such P3s in every window since 61.
3. P4 Hand Pulse 48 with Berserk (C 29: uld12 13, uld15 8; A 17, uld25 14; B 2, 27 in window 62).
4. P4 mines 14, P1 mines 7; P4 Flames 4, Rocket Strike 2.
5. P1 13 in window 63 (62: 1): see Watch.
6. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800, y 2535-2560) before a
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
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (stuck in r31).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges (wedge-half landings
  55% → 25%). Q15: held (Hymn and the second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1 → 2).
- r30: bomb flee resweeps its sector screens allowing fire short of a burn and an outlasted burst cone
  (`frostbomb fire`), unscreened sweep from its own side; sorting held on two builds (wedge-half legs 2%,
  11%), deaths did not: the clumps meet on the back half.
- r32: the P2 bomb flee holds each melee clump in its band, 30-90° off VX-001's back on its own side,
  through the fire resweep; with no band spot it takes the spot farthest from the other clump's slot
  (`frostbomb far`) instead of dropping the clump screen (Q16); pending.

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
- Q16 (2026-11-28 yes): the stuck rule is waived for r32 only, to hold each melee clump's phase 2 Frost
  Bomb escape 30-90° off VX-001's back on its own side, at least 60° from the other clump's, through the
  fire resweep, else on the spot farthest in bearing from the other clump, instead of dropping the clump
  screen.

**Open questions.** None.

**Stuck watch.** The P2 storm was stuck (r26, r28, r30); Q16 waived the rule for r32 only. If window 64
still has it first, r33 picks the next failure (B's long P3s or C's P4 Hand Pulse) and changes no P2 code.

**Watch.** P1 13 deaths in window 63 (62: 1; same slots and plasma defensives): uld1 4 melee on mines
under `set behind`, three tanks to Plasma Blast, two Shock Blasts; one build. A clump is one fire
target: melee and tank P2 Flames 3.2M (window 56), 4.5M, 5.1M (59). A bomb between a clump and VX-001
leaves the ±90° fan no own-side spot 34 yd off it (r32 takes the farthest spot). A rocket fan at the
floor's edge with every bearing off the floor stands still (uld29 window 59). r26's cost: the bomb tank
sat within 2 yd of his 12 yd spot a median 29% of P3, and taunted bombs' blasts hit bystanders.
`--bombbots` reads a siren whose lift the trace shows without its landing as on from P3's start. The
main tank reaches `p3tank` late (his approach has no fire-free leg) and the ACU drifts toward him at its
30 yd chase. `combat formation move` (generic disperse 4.0, shared code) runs unscreened off-slot in P4,
and into live P4 bombs (uld9 window 62: 17 walk-ins). The P4 tank-spot drag moves the raid 25-39 yd
every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack. The H3
cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no ring
step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee leg at all.
`mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. `--burst` drops casts
whose Burst Target has no sample (uld4: 3 rows over the cascade's 20 s). Shared code, not raised:
Reincarnation into the killing lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried
over a logout, Boomer XP-500 trash west of the room.

## Round 32 (build after e976e0bd8, r30's code again)

**Data:** window 63 (`window63-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), window 62 (`window62-mimiron.md`) for the before side. Traces `603_182`-`603_211_mimiron_*` from its
pulls table (62: `603_61`-`603_90`). Scratch `mim32/`: deaths by phase and killer for both windows, each
second bomb's clump gap, legs and 16 s deaths, P1 mine hits, the first plasma defensives per pull.
Reader `--phases`, `--bomb`, `--mines` on all 60; `--p3`, `--firebots` on uld5, uld2, uld11; postmortem
`--bot`, `--notes` on uld2's tank.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 8 | P1 5 (4 melee on mines at 0:49, tank Plasma Blast 0:53); P3 2; P4 mine |
| uld4 A | kill 7 | P2 3 (bursts 2 at 3:21-3:23, Heat Wave); P3 Bomb Bot; P4 3 (mine, Flames, Hand Pulse) |
| uld10 A | kill 8 | P1 Shock Blast; P2 3 (bursts 2, Heat Wave); P3 Bomb Bot; P4 3 (Flames 2, Hand Pulse) |
| uld25 A | wipe 31 | P4 119 s, then P3b, P1b, P2b, P4b: the parts never died in one Self Repair window |
| uld2 B | wipe 29 | P1 3 (tank Plasma Blast 0:30, ranged 0:51, mine); P2 8 ranged (bursts 3, Flames 5); P3 301 s, 18 |
| uld5 B | wipe 30 | P2 6 (4 melee to Flames 3:28-3:30, 2 bursts); P3 330 s, 24 (Junk and Assault Bots) |
| uld3 C | kill 9 | P2 5 (a healer's burst 3:28, Flames, Heat Wave); P4 4 (Hand Pulse 3, Frost Bomb) |
| uld6 C | kill 7 | P1 2 melee on mines 1:16; P2 3 Frost Bomb blast; P4 2 Laser Barrage |
| uld12 C | wipe 31 | P2 7 melee 3:17-3:22 (clumps 2° apart); P4 186 s, Berserk |
| uld15 C | kill 10 | P2 Laser Barrage; P4 9 (Hand Pulse 7 at 7:59-9:14, mine) |
| uld18 C | kill 8 | P2 tank to the Frost Bomb 3:21; P3 2 sprays; P4 5 (mines 2, Hand Pulse 3) |

The other 19 were clean (0-5). By phase before Berserk: P3 55 (B 47), P2 51 (A 12, B 19, C 20), P4 49
(C 32), P1 13, other 3.

**Stop rules:** not polished (A 6, B 8, C 5). Stuck: waived for this round (Q16 yes).

**Shared gate (`e976e0bd8`).** `BossStateGateOpen` now calls `FightLive`: the default rows run only while
the boss is in progress. The button's `AttackStart` sets that through `JustEngagedWith`
(`boss_mimiron.cpp:396-397`, `2244-2251`), so the whole fight runs as before; the tick's `mimiron.phase`,
`core`, `carrier` notes now appear at 0:00.005, and P1's slots (`p1tank` 15.4 s) and plasma defensives
(23.0-23.4 s) match window 62 pull for pull. It did not touch Mimiron's fight.

**Verdict on r30, second build: sorting held, deaths not, in A, B and C.** Second-bomb melee and tank legs
on the wedge's half 26 of 241 (11%; 62: 5 of 316), other clump 57 (24%; 18%), own band 106 (44%; 43%);
the bomb caught the melee in 20 of 30 pulls (62: 28). Clump gap under 60° in 13 of 20 (21 of 28), median
40° (33°); melee-carried bursts reaching both clumps 24 of 41 (28 of 49). Deaths in the 16 s: 24, A 6, B
4, C 14 (62: 42, 18, 13, 11). Melee Rapid Burst deaths there 11 in the 13 near-merged bombs, 2 in the
other 7 (62: 19 in 21, 3 in 7); all deaths 21 in 13, 3 in 7 (62: 32 in 21, 10 in 7, barely apart).

**Failure: both clumps' bomb escapes land on one bearing** (round 31's root cause, confirmed on a second
build). The clump screen (`GetMimironOtherClumpSector`, `Jobs/MimironWedge.cpp:620-637`) covers only the
other clump's slot ±45°, leaving each clump the quarter from its flank to the back centreline, which both
reach from either side; an empty fan then dropped it (`Classes/MimironActions.cpp:319-321` before this
round). uld12 3:08: clumps −24°, −26°, 4 melee-carried bursts all reaching both, 7 dead.

**Fix (Q16).** `GetMimironClumpBandSector` (`Jobs/MimironWedge.cpp`) screens all of a P2 melee's back
half but its band, 30-90° off VX-001's back on its own side (inner edge one cone half-width, outer the
wedge screen's), for the Frost Bomb flee only; the fire resweep keeps it. When both find nothing,
`FleeFan` runs a farthest pass, strict then fire-relaxed, wedge screen kept: it gathers every passing
spot and takes the one farthest in bearing from the other clump's slot, noted `frostbomb far`, then the
unscreened own-side sweep as before. Every phase 2 bomb takes it (the first rarely reaches the melee); the
flames dodge keeps the slot screen. Same code at 10 and 25 and with a player (clumps need two melee; a
player melee counts in the split).

**Reader:** `--bomb` adds `own band` to the escape legs line and `far sweeps` (`frostbomb far ok`); two
tests. Findings doc: § "Each clump escapes into its own band" replaces the open note; `flee` and `--bomb`
rows updated.

**Next window:** second bomb, melee and tank legs in their own band well above 44% (model ~70%), `far
sweeps` a minority, clump gap under 60° in far fewer than 13 of 20, bursts reaching both clumps under a
third; melee Rapid Burst deaths in the 16 s from the second bomb down (62: 22, 63: 13), and with them
that window's deaths and P2's per composition (63: 24 and 51). No rise in P2 Frost Bomb blast deaths
(62: 3, 63: 4) or wedge-half legs.

**Questions for the user.** None.

**Not picked.** B's long P3s (42, both B wipes) and C's P4 Hand Pulse: r33's candidates if the storm
falls or stays. P1 13: one build.

**Shared code:** none (Mimiron's flee fan and wedge sectors, reader and its test, findings doc, this log).
