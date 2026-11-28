# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-30: [history/mimiron.md](history/mimiron.md).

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
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`), but
a long P2 or P3 still opens P4 with B's priests near 10%. P4 ends only if all three parts die inside one
Self Repair window. **P2's killer is the second Frost Bomb** (cast 48 s into P2, right after the first
barrage's Heat Wave and Rocket Strike): it catches every melee, they flee 34 yd off it, and a Rapid Burst
on a melee where both clumps' escapes meet hits 8-10 of them (`--bomb`: clump escape bearings, bursts
reaching both clumps). The 16 s from it held 43 of window 62's 55 P2 deaths (61: 36). Other body losses:
a burst a melee carries across the melee or into the wedge; P3 Water Spray where fire bots crowd the
melee; P4 Hand Pulse and mines. Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences
Growl and Dark Command.

**Compositions (25n).**

- After `0241babb6` (window 62, r30's code, 30 pools): A 6, B 7, C 7 clean of 10; wipes B uld2 (P4 16
  with two healers out from P4's open), B uld23 (P2 7, P3 169 s, Berserk), C uld12 (P4 Hand Pulse 9 with
  healers in, Berserk); kills A uld10 11, uld28 9, uld13 7, uld1 6, B uld20 12, C uld30 7, uld24 6. Hard
  mode real in all 30.
- `26ff1522a` (61, r29): A 9, B 7, C 7; `9dcd80ed2` (59, r28): A 8, B 6, C 6; `42db19dba` (57, r27): A 5,
  B 6, C 3.
- `6d49b57ea` (56, r26): A 7, B 4, C 9; `82c682723` (55d): A 7, B 7, C 6; `90d00fe28` (54): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 62, 30 pulls, 157 deaths before Berserk; 47 at Berserk in three pulls):

1. P2 storm 55 (Rapid Burst 30, Heat Wave 15, Flames 7, Frost Bomb 3; A 23, B 17, C 15; 22 → 43 → 45 →
   57 → 55 over windows 56-62), 43 in the 16 s from the second bomb. **Stuck** (r26, r28, r30): the two
   clumps' bomb escapes land on one bearing (round 31); Q16 asks to waive.
2. P4 Hand Pulse 48 (B 27, C 12, A 9; 61: 28): B uld2 and uld20 with two healers out from P4's open
   (priests 3-18% mana), uld12's 9 with healers in.
3. P3 adds 19 (Bomb Bots 6, Water Spray 5 plus 3 in H3, Plasma Ball 3, Flames 2).
4. P4 Shock Blast 9, mines 9 (P4 7, P3b 2), Flames 4, Laser Barrage 3, Plasma Ball 3.
5. Long P3s: B uld23 169 s (61: uld5 339 s, uld20 212 s, both B).
6. P1 1 (Flames). uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800,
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
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (stuck in r31).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges (wedge-half landings
  55% → 25%). Q15: held (Hymn and the second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1 → 2).
- r30: bomb flee resweeps each sector screen allowing fire short of a burn and an outlasted Rapid Burst
  cone (`frostbomb fire`), unscreened sweep from the bot's own side; its sorting held (second-bomb melee
  legs on the wedge's half 20% → 2%), its deaths did not (16 s from the bomb 36 → 43): the clumps now
  meet on the back half.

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

**Open questions.** Q16 (round 31): waive the stuck rule on the P2 storm for one round to hold each
clump's bomb escape on its own quarter (recommended), or move to P4 Hand Pulse.

**Stuck watch.** The P2 storm is stuck (r26, r28, r30 picked, still first in window 62); r31 changed only
the reader and docs. Without Q16 (a), r32 picks the next failure.

**Watch.** A clump is one fire target: melee and tank P2 Flames 3.2M (window 56), 4.5M, 5.1M (59). A bomb
between a clump and VX-001 leaves the ±90° fan no own-side spot 34 yd off the bomb, so a merge stays
forced there. Q15's cost: B's priests open P4 at 3-18% after a long P2 or P3 (uld2, uld20 window 62; uld20,
uld29 window 61). A rocket fan at the floor's edge with every bearing off the floor stands still (uld29
window 59). r26's cost: the bomb tank sat within 2 yd of his 12 yd spot a median 29% of P3, and taunted
bombs' blasts hit bystanders. `--bombbots` reads a siren whose lift the trace shows without its landing
as on from P3's start. The main tank reaches `p3tank` late (his approach has no fire-free leg) and the ACU
drifts toward him at its 30 yd chase. `combat formation move` (generic disperse 4.0, shared code) runs
unscreened off-slot in P4, and into live P4 bombs (uld9 window 62: 17 walk-ins). The P4 tank-spot drag
moves the raid 25-39 yd every ~30 s under Hand Pulse. Melee sent to the unreachable P4 ACU walk between
slot and stack. The H3 cull loses to leftover Junk and Assault Bots. The barrage dodge walks onto a live P4
bomb when no ring step is clean. Siren legs across a spray lane. A bot off the navmesh has no flee leg at
all. `mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s, P3b), splitting reader spans. `--burst` drops casts
whose Burst Target has no sample (uld4: 3 rows over the cascade's 20 s). Shared code, not raised:
Reincarnation into the killing lane, Ice Block ending inside a Frost Bomb fuse. DC side: auras carried
over a logout, Boomer XP-500 trash west of the room.

## Round 31 (build after 0241babb6, r30 built)

**Data:** window 62 (`window62-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), window 61 (`window61-mimiron.md`) for the before side. Traces `603_61`-`603_90_mimiron_*` from its
pulls table (61: `603_91`-`603_120`). Scratch `mim31/`: deaths by phase and spell with Berserk split, the
16 s from the second bomb by role and spell, each Rapid Burst there with carrier and victims' range off
VX-001, the clumps' escape bearings, an own-quarter escape model. Reader `--bomb` (this round's lines)
and `--burst` on all 60; `--pulse`, `--mana` on uld2, uld20, uld12, uld23.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 6 | P2 2 (healer burst 3:39, Heat Wave); H2 burst; H3 spray; P4 mine, Hand Pulse |
| uld10 A | kill 11 | P2 4 (3:21-3:47); P3 Bomb Bot, fire bot; P4 3 + P3b 2 Hand Pulse |
| uld13 A | kill 7 | P2 5 at 3:21-3:25 (Heat Wave 3, bursts 2); P4 Shock Blast 2 |
| uld28 A | kill 9 | P2 7 at 3:18-3:20 (6 melee under one burst); P3 Plasma Ball; P4 Hand Pulse |
| uld2 B | wipe 29 | P2 6 (3 melee after the bomb, 3 ranged Flames 3:52); H2 2; P3 1; P4 16; Berserk 4 |
| uld20 B | kill 12 | P1 Flames; P4 9 Hand Pulse, two healers out from 6:43; P3b 2 |
| uld23 B | wipe 30 | P2 7 (5 melee 3:17-3:21); P3 169 s; Berserk 23 |
| uld12 C | wipe 31 | P2 2 ranged; P4 9 Hand Pulse 8:00-8:05, healers in; Berserk 20 |
| uld24 C | kill 6 | P2 3 (first bomb's blast 2 melee at 2:31, Heat Wave); H2 Rocket Strike; P3 2 |
| uld30 C | kill 7 | P2 2 Heat Wave; P3 Bomb Bot; P4 3; P3b Rocket Strike |

The other 20 were clean (1-5).

**Stop rules:** not polished (A 6, B 7, C 7). **Stuck:** the P2 storm was picked in r26, r28 and r30 and
is still first (55 before Berserk, Hand Pulse 48 next). No strategy change; Q16 below.

**Verdict on r30 (bomb flee resweep): sorting held, deaths not, in A, B and C.** `--bomb`, second bomb:
melee and tank escape legs on the wedge's half 5 of 316 (61: 53 of 261, 20%), other clump 56 (18%; 61
15%), `frostbomb fire` sweeps 27 in 8 pulls. Deaths in the 16 s from it 43 (61: 36): A 18 (15), B 14
(11), C 11 (10); P2 deaths 55 (57): A 23 (26), B 17 (19), C 15 (12); melee and tank P2 Rapid Burst deaths
24 (A 10, B 11, C 3), target was under 22.

**Failure (stuck): both clumps' bomb escapes land on one bearing.** The new `--bomb` line gives each
clump's circular mean escape bearing off VX-001's back. After the second bomb the two sat under 60° apart
(inside one Rapid Burst cone) in 21 of 28 pulls (61: 11 of 21), median gap 33° (61: 47°; A 66 → 29, B
56 → 33, C 33 → 59). A melee-carried burst in the 16 s reached both clumps in 28 of 49 casts (61: 20 of
41) and then hit a median 8 melee, one clump's 5 (61: 9, 5). Melee Rapid Burst deaths in the 16 s ran 20
in those 21 pulls, 3 in the other 7 (61: 15 in 11, 5 in 10); all deaths there barely separate (33 in 21,
10 in 7; 61: 24 in 11, 12 in 10). Of the 25 killed by a burst there, 22 died to one a melee carried,
none on the 9 yd ring (all 14-40 yd off VX-001, at or walking to their escape spot): uld28 3:17.1 a
carrier 25 yd out and 34 yd off the bomb hit 9 melee, 6 died at 23-25 yd (clumps −8°, +18°); uld23 3:16.3
8 hit, 4 dead (−10°, +16°); uld8 3:21.9 9 hit, 4 dead at 29-32 yd (+8°, +22°).

- `GetMimironOtherClumpSector` (`Jobs/MimironWedge.cpp:620-637`) screens the other clump's slot bearing
  ±45° (15 + 30), and with the wedge's ±90° that leaves each clump the quarter between its flank and the
  back centreline. Both clumps flee at once, so both can land at the centreline from either side (uld23).
- When that screened pass and the fire resweep find nothing, `FleeFan` (`Classes/MimironActions.cpp:319-
  330`) drops the clump screen, so a clump can cross onto the other (uld9: a −79°, b −80°, b's slot +45°).
- Model (no fire, floor as a 40-44 yd disc): an escape spot 34 yd off the bomb 30-90° off VX-001's back
  on the clump's own side exists for 225 of 316 second-bomb melee escapes (71%; window 61 66%).

**Reader:** `--bomb` prints per phase 2 bomb the clumps' mean escape bearings and gap, and the
melee-carried bursts in the 16 s from it with those reaching both clumps (`clump_spread`, `BOMB_STORM_MS`);
two tests. Findings doc: "Open: both clumps' bomb escapes land on one bearing" and the `--bomb` line.

**Next window:** r30's strategy code again (this round changed the reader and docs only): a second
build for the P2 trend and B's Hand Pulse.

**Questions for the user.** Q16: the P2 storm is stuck after three rounds (r26 Q14's clumps; r28 the
dodge and flee sector screens; r30 the fire resweep). Its remaining cause is new and measurable: the two
clumps' bomb escapes meet on one bearing, where one Rapid Burst on a melee hits 8-10. Choice: (a) waive
the stuck rule for one round: r32 holds each clump's bomb escape 30-90° off VX-001's back on its own side
(a 60° gap, one cone), keeps that through the fire resweep, and where no such spot exists takes the
spot farthest in bearing from the other clump instead of dropping the screen; (b) leave P2 and pick P4
Hand Pulse next (48 deaths, B 27, after B's priests open P4 at 3-18% mana). Recommended (a): the merged
clumps' bursts cost A two clean pulls (uld28 6 melee, uld13 2; both clean without them), which would take
A to 8 of 10, Q14 asks to fix the clumps rather than drop them, and the reader now measures the gap
directly. A's uld1 and C's uld24 and uld30 lost theirs to Heat Wave, the first bomb's blast and a
healer's burst, which (a) leaves alone. B's misses are Hand Pulse, so (b) stays the next pick either way.

**Not picked.** P4 Hand Pulse 48: stuck rule, and Q15's priest drain is a plan question once P2 settles.
P3 adds 19, mines 9, Shock Blast 9: spread over many pulls.

**Shared code:** none (Mimiron's reader and its test, findings doc, this log).
