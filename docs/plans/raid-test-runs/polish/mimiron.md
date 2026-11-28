# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-33: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections).
Scenario `uld-mimiron`: the tank presses the Big Red Button as the pull's start. Hard mode is real when
Summon Flames (Initial) 64563 casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts
Emergency Mode 64582 at phase 2; a kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard
mode runs from window 46.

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
before P2); P2 VX-001 68-103 s; H2 24 s; P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart
(9-54 points each); H3 32 s (fire bots culled); P4 the three parts at 50%, 100-180 s at 25. A clean 25n
pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock, P2's melee most (window 65: P3
164-210 s on 4-6 melee, three Berserks).
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`).
**P4's bombs split the raid** unless the escapes lean toward the MK II's tank (r33), and a lean leg must
skirt the MK II's 18 yd Shock Blast reach (r34). P4 ends only if all three parts die inside one Self
Repair window. **P2's killer is the second Frost Bomb** (48 s into P2): when it lands on the melee they
flee 34 yd off it, and a Rapid Burst on a melee where both clumps' escapes meet hits 8-10 (`--bomb`); the
16 s from it held 24-42 deaths a window. Other body losses: a burst a melee carries into the wedge; P3
Water Spray where fire bots crowd the melee; P4 mines. Deafening Siren (25-man fire bots, 13 yd as area
auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- Window 65 (r33 on core `36aa5ea3b`, head `3309198bf`, 30 pools): A 5, B 4, C 5 clean of 10; wipes A
  uld10 and B uld2, uld17 (Berserk after P3s of 167-210 s on 4-5 melee), C uld12 (Berserk, P3 171 s on
  5-6 ranged), A uld28 (Berserk: the ACU down at 7:59 with the pair at 16-17%, Self Repair rounds), B
  uld29 (P4 with two healers out from its start, lost in P1 with the tank), C uld15 (P2 10, P3 adds);
  nine kills with 6-11 deaths. Hard mode real in all 30.
- `75bd5a0f4` (64, r32): A 7, B 8, C 5; `e976e0bd8` (63, r30): A 6, B 8, C 5; `0241babb6` (62, r30): A 6,
  B 7, C 7; `26ff1522a` (61, r29): A 9, B 7, C 7. Berserk wipes over 61-65: 4, 3, 2, 2, 6.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 65, 30 pulls, 209 deaths before Berserk; 115 at Berserk):

1. P2 storm 67 (Rapid Burst 38, Heat Wave 20, Flames 6; A 25, B 26, C 16; about 36 melee). **Stuck**
   (r26, r28, r30, r32 under Q16): left alone; its melee losses set the clock (Q17).
2. P4 75 (A 20, B 36, C 19): Hand Pulse 32 (uld29 14), mines 20 (Laser Barrage legs 8 of 18 killing
   blows), Shock Blast 7 (r34's pick), Plasma Ball 6, Laser Barrage 5 (uld3 4 melee at 8:22).
3. P3 48 (uld15 20 after its P2; Bomb Bots 15, Water Spray 9).
4. P4 Self Repair desync, the ACU dying first (uld28; earlier windows in history): ranged should hold
   off it under `GetMimironPhase4Focus`'s converge rule; read `mimiron.dpsrule` when it recurs.
5. P1 10, Plasma Blast on the main tank 3 (uld9, uld20, uld29).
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
  him (`frostbomb lean`); held (out of reach at the blast 52/54 → 7/22, P4 Hand Pulse 52 → 32), cost 7
  Shock Blast deaths on lean legs (r34).
- r34: a P4 bomb escape from 18 yd or more off the MK II refuses a leg passing within it (`shock`);
  pending.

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
- Backing r33 out for window 65's drop: that came from Berserks after P2 melee losses, uld28 and uld29;
  r33's one cost, the Shock Blast legs, r34 screens.

**User answers in force.**

- 2026-11-28, replacing the clean-kill done rule: polished at 8 of 10 hard-mode kills per composition on
  one build, whatever the deaths (window 64 on r32 met it, 9/8/9; window 65 on r33 missed by one in B, 8/7/8).
- Q17 (r34): the stuck rule is waived for one round on phase 2's melee deaths after the second bomb.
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

**Open questions.** Q17 (round 34): one more waived P2 round on the melee losses.

**Stuck watch.** The P2 storm is stuck (r26, r28, r30, r32): no P2 code without a user waiver. P4 Hand
Pulse picked r21 (off-floor legs) and r33 (bomb split), Q15 built against its mana race in r28: one more
pick with it still first calls stuck.

**Watch.** `--bomb` prints the blast figures only for a bomb the snapshots carried: 28 of window 65's 84
P4 casts had none though bots fled them (the shock-leg count runs off the cast). C's far sweeps land
inside the other clump's screen. A clump is one fire target: melee and tank P2 Flames 3.2-5.1M (windows
56-59). A bomb between a clump and VX-001 leaves the ±90° fan no own-side spot 34 yd off it. A rocket fan
at the floor's edge with every bearing off the floor stands still. r26's cost: the bomb tank sat within 2
yd of his 12 yd spot a median 29% of P3, and taunted bombs' blasts hit bystanders. `--bombbots` reads a
siren whose lift the trace shows without its landing as on from P3's start. The main tank reaches
`p3tank` late and the ACU drifts toward him at its 30 yd chase. `combat formation move` (generic
disperse 4.0, shared code) runs unscreened off-slot in P4, and into live P4 bombs. The P4 tank-spot drag
moves the raid 25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between
slot and stack. The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live
P4 bomb when no ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee
leg. `mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. `--burst` drops casts
whose Burst Target has no sample. Shared code, not raised: Reincarnation into the killing lane, Ice Block
ending inside a Frost Bomb fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of the
room.

## Round 34 (build after 3309198bf, r33's code on core 36aa5ea3b)

**Data:** window 65 (`window65-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), windows 61-64 for the before side; traces `603_152`-`603_181`. Scratch `mim34/`: deaths by phase
and mechanic before Berserk, P3 landings by melee alive, P4 bomb lines per composition, P4 mine kills by
mover, P4 Shock Blast deaths' legs. Reader `--bomb`, `--pulse`, `--mines`, `--p4pace`, `--p3`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 6 | P2 1; P3 2 Bomb Bots; P4 3 mines (ranged) |
| uld7 A | kill 8 | P2 5; P4 Hand Pulse 2, mine |
| uld10 A | wipe 31 | P2 8 (7 melee 3:19-3:31); P3 167 s on 5 melee; P4 from 7:43; Berserk 22 |
| uld19 A | kill 9 | P2 2; P3 2; P4 Hand Pulse 3, mine, Rocket Strike |
| uld28 A | wipe 32 | P2 2, P3 1; P4 fast, but the ACU died 7:59 with MK II 15.9, VX 17.0: Self Repair rounds; Berserk 28 |
| uld2 B | wipe 29 | P1 mine; P2 7 (6 melee 3:23-3:27), H2 4; P3 178 s on 4 melee; P4 from 7:50; Berserk 16 |
| uld8 B | kill 11 | P2 5, P3 3, H3 1; 2 at Berserk (kill 10:18) |
| uld11 B | kill 6 | P2 4 melee; P4 mine, Hand Pulse |
| uld17 B | wipe 30 | P1 Shock Blast; P2 5 melee; P3 3, 210 s on 4-5 melee; P4 from 8:19; Berserk 21 |
| uld20 B | kill 7 | P1 tank Plasma Blast; P4 2 healers to mines 6:55, Plasma Ball, Hand Pulse 3 |
| uld29 B | wipe 31 | P1 3 (tank Plasma Blast 1:17, two healers); P2 4; P4 two healers out from its start: Hand Pulse 14, mines 3 |
| uld3 C | kill 9 | P3 3 Bomb Bots; P4 Laser Barrage 4 melee 8:22, Hand Pulse, mine |
| uld9 C | kill 8 | P1 tank Plasma Blast; P2 2, H2 1, P3 1; P4 Flames 2, Plasma Ball |
| uld12 C | wipe 32 | P1 Shock Blast; P2 4 (a healer, 2 ranged, a melee); P3 2, 171 s on 5-6 ranged; P4 from 7:50; Berserk 22 |
| uld15 C | wipe 31 | P2 10 (ranged and healers 3:10-3:53), H2 1; P3 20 (adds 12) |
| uld27 C | kill 6 | P1 Napalm Shell; P4 Shock Blast 2 (ranged on lean legs), mines 2, Hand Pulse |

The other 14 were clean (1-5). Before Berserk: P4 75 (A 20, B 36, C 19), P2 67 (A 25, B 26, C 16), P3
48 (C 30), P1 10, H2 6, H3 3; Berserk 115 in six wipes.

**Stop rules:** not polished (A 5, B 4, C 5). P2 stuck, left alone.

**Verdict on r33: held on its mechanic, not the drop's cause; kept.** At a P4 bomb's blast (bombs with a
sample, 56 of 84; window 64: 67 of 81) melee and tanks out of every healer's reach 52 → 7, the rest 54
→ 22 (model 13, 22); Hand Pulse hits a cast over the fuse 6.48 → 6.25; P4 Hand Pulse before Berserk 52 →
32 (A 6 → 8, B 24 → 22, C 22 → 2), 14 of B's in uld29 with two healers out from P4's start. Mine hits
flat (437 → 421, bomb legs 13 → 14), kills 12 → 18 (Laser Barrage legs 8). P4 kill pace unchanged
(median 140 s both windows). The drop is Berserk wipes 2 → 6: four after P3s of 167-210 s (window medians
133-138) on 4-6 melee or 5 ranged left by P2, uld28's desync, uld29's P1 losses; r33 touches only P4 bomb
escapes. Its one cost is below.

**Failure picked: P4 bomb escapes walk ranged and healers through the MK II's Shock Blast (bug, r33's
cost).** All 7 P4 Shock Blast deaths were ranged bots on a `frostbomb lean ok` leg (window 64: 3, both
non-melee on bomb legs; 62: 4 non-melee, all on bomb legs).

- The lean aims at the MK II's target, who stands at the chassis, so a ranged bot 24-31 yd off the MK II
  with the bomb beside it runs ~30 yd across the chassis: uld22 Uldqap 7:19 lean +90 to (2733,2583),
  6.5 yd off the MK II at 7:23, dead 7:24; uld4 Ulduas 7:55 lean -72 to (2750,2577), 2.8 yd at 7:59.9;
  uld13 Uldhas and Uldhaq 7:49-7:50 +85/+86, 6.3 and 2.8 yd; uld27 Ulecak and Ulecal 7:32 +29/-83, 1.8
  and 4.3 yd; uld14 Ulegas 7:40.9 -80, 1.9 yd.
- The cast-only screen (`IsMimironSpotShockSafe`, `Jobs/MimironHazards.cpp:365`) passed each leg: it was
  picked before the 4 s cast, and from the cast the shock escape logged `shock locked` (move1) behind the
  forced bomb leg (`FleeFan`, `Classes/MimironActions.cpp:114-118`).
- P4 bomb legs from 18 yd or more off the MK II that pass within it: 158, 154 of them leans (64: 60, 63:
  44); Shock Blast hits on them in 6 s 7, all deaths (64: 2, 63: 0); legs that stayed out took none.

**Fix.** `GetMimironPhase4MkII` (`Jobs/MimironDodges.cpp`): the MK II in P4, alive and not repairing;
r33's lean reuses it and adds its root test. `IsMimironLegShockSafe` (`Jobs/MimironHazards.cpp`): a leg
from outside 18 yd of the MK II that passes within it fails, as the mine and rocket leg screens measure.
`FleeFan` refuses such a bearing on the Frost Bomb flee, counted as `shock`; a bot starting inside (melee,
the tank) flees as before, and the fallbacks are unchanged. P2 has no MK II, so nothing changes there. The
code is the same with a player in the raid; 10 and 25 alike; normal mode has no P4 bomb.

**Reader:** the `--bomb` phase 4 line adds the escape legs into the MK II's Shock Blast reach and the
Shock Blast hits in the 6 s after each, keyed off the cast so a bomb with no snapshot counts too (printed
under its "no bomb sampled" line); two tests. Findings doc: Shock Blast's "Nothing may walk into the
circle", the lean paragraph, the `flee` row and the `--bomb` paragraph.

**Next window:** `--bomb` legs into the reach near 0 (158) with 0 hits (7); P4 Shock Blast deaths of
ranged and healers 0-1. The lean still holds: out of reach at the blast near 7 and 22, `frostbomb lean
ok` ~2,000 notes, `lean fallback` 54 and `lean unsafe` 41 not far up. Costs: P4 mine kills (18-20) and
bomb-leg mine hits (14) not up.

**Questions for the user.**

- **Q17 (one more P2 round?).** Phase 2 is under the stuck rule (picked in r26, r28, r30 and r32 and
  still the top killer), so no P2 code changes without your waiver. Its melee deaths now also cost the
  clock: four of the six window 65 pulls that left P2 with 4-6 of their 9-10 melee ran P3 for 164-210 s
  (98-147 s with the melee whole), reached P4 at 7:25-8:19, and three hit Berserk, half of the window's
  six Berserk wipes. Choice: (a) waive the stuck rule for one round aimed only at the melee clumps'
  Rapid Burst and Heat Wave deaths after the second Frost Bomb (36 of P2's 67 deaths were melee), or
  (b) keep P2 frozen. Recommendation: (a), since no other open failure costs as many clean pulls.

**Not picked.** P4 mines 20 (Laser Barrage legs 8 of 18 kills): next. uld28's desync: one pull. P1
Plasma Blast on the main tank 3.

**Shared code:** none (Mimiron's dodges and hazards jobs, its flee fan, reader and its test, findings
doc, this log).
