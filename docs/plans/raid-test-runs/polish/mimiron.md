# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-25: [history/mimiron.md](history/mimiron.md).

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
A blood DK off-tank, B and C a bear. 10-man takes the first six DPS, the same classes in every design:
rogue, DK, enh shaman, ret paladin, mage, hunter; a warlock joins Mimiron's 10-man group (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (the raid holds a band 40 yd out, walks in 12.75 s
before P2); P2 VX-001 68-103 s; H2 24 s; P3 ACU 113-171 s at 25, set by Magnetic Core landings ~54 s apart
(9-48 points each; airborne it loses ~0.05-0.15%/s); H3 32 s (fire bots culled); P4 the three parts at
50%, 100-165 s at 25. A clean 25n pull reaches P4 by 6:30-7:15; every body lost before P4 costs the clock.
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check (both ranged alive or Berserk). At 25n P4 is a mana race: once
two of four healers are out Hand Pulse kills (`--pulse`). What loses bodies: the P2 storm after a barrage
(Heat Wave, Rapid Burst, the Frost Bomb), above all a burst a melee carries into the melee arc; P3 Bomb
Bots whose taunt the siren blocked, Water Spray where fire bots crowd the melee; P4 mines and Hand Pulse.
Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- `82c682723` (window 55d, refactor retest, 30 pools, rounds 24-25's code): A 7, B 7, C 6 clean of 10;
  wipes uld21, uld24, uld27 (C) and uld26 (B), all to the clock. Hard mode real in every pull.
- `90d00fe28` (window 54, re-check, rounds 24-25's code): A 7, B 8, C 8.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).
- Round 26 has no pulls yet.

**Open failures, ranked** (window 55d, 30 pulls, deaths before 9:58; 91 more at Berserk in 4 wipes):

1. P2 storm 39 (Rapid Burst 29, Heat Wave 5, Flames 5): 19 are melee or tanks under a burst a melee
   carried, which hits a median 7 of ~12 melee and tanks (58-64%, both windows).
   Positions change: Q14. It set up two of the four wipes (uld24 and uld26 lost 7 each, P3 then 210 and
   244 s).
2. P3 Bomb Bots 20 (A 6, B 6, C 8): 17 from bombs left untaunted after the bomb tank's taunt failed under
   the siren (r26).
3. P3 Water Spray 16 (uld27's 342 s meltdown 6, uld9 3 at once, uld4 3); no escape refused on every rung.
4. P4 Hand Pulse 22 and mines 14 before Berserk (mana race; Q11 dropped).
5. P1 openers: uld21 four mine kills (35 hits), uld27 four (mine, Shock Blast 2, Flames), both wiped.
6. A's P4 Frost Bomb healer (window 50) did not recur; uld1's stranded healer needs navprobe of the east
   edge (x 2785-2800, y 2535-2560) before a detour bound.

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
- r26: the bomb tank takes the casters' siren screen and dodge; pending.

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
- Q11 (2026-11-24 yes, dropped 2026-11-25): the phase 4 healer mana change is not built.
- Q12 (2026-11-25): only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`,
  DC `d8859c6`); every other boss's 10-man group unchanged.
- Q13 (2026-11-25): fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.

**Open questions.** Q14 (round 26): split the P2 melee arc into two clumps.

**Watch.** The refactor retest's P3 ran a median 141 s against 126 in window 54: the first core landing
was worth 31.8 points against 37.9, ranged dealt 75k/s in it against 91k, 27% of ranged sat over 30 yd
from the ACU against 11%, and the ACU parked a median 7.5 yd off the room centre against 2.5. One build,
not called a regression. Its likely root, in both windows: the main tank reaches `p3tank` late (median
21 s of P3's first minute off it in window 54, 30 s in 55d), since his approach has no fire-free leg, and
the ACU drifts toward him at its 30 yd chase and stays. `combat formation move` (generic disperse 4.0,
shared code) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid 25-39 yd every ~30 s
under Hand Pulse. Melee sent to the unreachable P4 ACU walk between slot and stack. The H3 cull loses to
leftover Junk and Assault Bots. The P2 Frost Bomb fuse: melee and tanks flee to one clump. The barrage
dodge walks onto a live P4 bomb when no ring step is clean. Siren legs across a spray lane. A bot off the
navmesh has no flee leg at all. `mimiron.phase` flickers (H3 0.3 s, P2b 0.25 s), splitting reader spans.
Shared code, not raised: healer mana (priests overheal P3), Reincarnation into the killing lane, Ice
Block ending inside a Frost Bomb fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of
the room.

## Round 26 (build 82c682723, refactor retest, rounds 24-25's code)

**Data:** window 55d (`window55d-mimiron.md`, 30 valid pulls, uld2 and uld4 also ran a frozen pull each)
and window 54 (`window54-mimiron.md`, `90d00fe28`, 30 valid plus 7 frozen). Traces `603_<inst>_mimiron_*`
from both reports; window 50's six for the before-r25 baseline. Scratch `mim26/` (phase spans, deaths by
phase and mechanic, landing DPS, ACU position, P2 burst carriers, taunt verdicts against the siren).

| Pool (55d) | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 10 | P2 Heat Wave and Rapid Burst 4 (3:20); P4 6 |
| uld4 A | kill 6 | P3 Water Spray 4, Bomb Bot; P4 Plasma Ball |
| uld19 A | kill 8 | P2 Rapid Burst 5 melee (3:21); P3 Bomb Bot 3 |
| uld11 B | kill 18 | P4 Hand Pulse and Flames (P3 158 s, P4 164 s) |
| uld26 B | wipe 31 | P1 mine; P2 7 (3:35-4:13); P3 244 s, P4 at 9:17 |
| uld29 B | kill 22 | P2 6 (3:31); P4 13 |
| uld3 C | kill 8 | P4 Hand Pulse and mines |
| uld21 C | wipe 32 | P1 mines 4; P2 2; P3 Bomb Bot 2, Junk Bot; P4 at 7:43, Berserk |
| uld24 C | wipe 32 | P2 Rapid Burst 7 (3:19-3:29); P3 210 s, P4 at 8:28 |
| uld27 C | wipe 32 | P1 4; P3 342 s, 18 fire bots, 17 Bomb Bots, adds 16 |

The other 20 pulls were clean (0-5). Before Berserk: P2 storm 39, P3 Bomb Bot 20, P3 Water Spray 16,
P3 adds 16 (uld27), P4 Hand Pulse 22, P4 mines 14, P1 16.

**Stop rules:** not polished (A 7, B 7, C 6 of 10). Not stuck: Bomb Bots were picked in r9, r21 and r23,
each for another cause (step length, the bomb tank plan, bear form; both later fixes held); the siren
never. The P2 melee arc was never picked.

**Verdicts.** r25 held in A, B and C: no escape refused on every rung in 60 pulls (window 50: 133 and
20), 95 and 24 ladder legs at +8 and +12 in 55d; Water Spray P3 deaths 0.3 a pull in 54 (A 2, B 4, C 3),
0.5 in 55d (A 4, B 3, C 9, uld27 6) against 1.0 in window 50; no Frost Bomb leg past 90° and no hit after
one, 4 blast hits a window. r24 held on its one case (uld21: 6 fire bots into P4, 0 at its end, 322 bot-s
aimed). Refactor retest: by mechanic the same as window 54 except the P2 melee deaths (below) and P3's
pace (State, Watch); cooldown timing, Rapid Burst exposure (cone 4.5 ticks a bot-cast) and the storm's
intake (480-750k in the 15 s after barrage 1) match window 54.

**Failure picked: the P2 storm, melee killed by bursts a melee carries (plan change, Q14).** Rapid Burst
aims at a random player and hits the 60° cone off VX-001 (findings § "Rapid Burst and Hand Pulse are 60°
cones"). `p2melee` holds every melee and tank on one arc, ±45° off VX-001's back on the 9 yd ring, 5 yd
(~32°) slot tolerance (`ULDUAR_MIMIRON_PHASE2_MELEE_HALF_ANGLE`), so a burst on one melee hits a median
7 of them (58% of the living melee and tanks in 54, 64% in 55d; a ranged carrier hits a median 0). Of
55d's 40 P2 deaths, 19 were melee or tanks under a melee-carried burst (uld19 5 at 3:21-3:25, uld26 3,
uld1 3, uld8 2, uld29 2, uld24 2); window 54 had 7 of 16. Bots do what the plan says; only a new layout
cuts it.

**Second, independent and small: Deafening Siren silences the bomb tank's taunt (bug).** Over 60 pulls
every failed `mimiron bomb bot taunt action` (49 and 63) came while the bomb tank carried 64616, and none
of 211 that landed: Growl and Dark Command fail silenced. The screen in `IsMimironSpotFireBotSafe`
(`Jobs/MimironHazards.cpp`) kept only casters and healers out of the siren, so the bomb tank, standing
12 yd off the ACU's ground point where fire bots pass, was silenced a median ~38% of P3 (16-87%; uld20
87%: 0 of 4 bombs taunted, 3 dead). In 55d 43 bombs went untaunted after such a failure: 36 blast
victims besides a tank and 17 of the 20 Bomb Bot deaths (A 6, B 5, C 6), against 8 victims and 1 dead
for the 116 taunted bombs. Window 54: 36 such bombs, 6 dead.

**Fix** (Mimiron only, 25-man hard mode; 10-man has no siren and keeps every path):

- `IsMimironSirenScreened` adds the bomb tank (`IsMimironBombTank`, the first living assist tank in P3)
  to the casters and healers: his own spot is judged at 13 yd, his slot and every destination clear 17,
  and `mimiron fire bot action` hops him to 19. A player in that job is never moved; the same code runs
  with or without one.
- Reader: `--bombbots` adds the bomb tank's share of P3 under any fire bot's siren (overlapping sirens
  held until the last lifts), the taunts that failed under it, and the bombs no bomb tank taunted after
  one with their kills and victims besides a tank. Tests for both. Findings doc: the siren paragraph,
  the screen's roles, the reader line.

**Next window should show** (`--bombbots`): taunts failed under the siren near 0 (55d: 63), the bomb
tank silenced well under the 55d median ~38%, bombs left untaunted after one near 0 and P3 Bomb Bot
deaths 5 or fewer over 30 pulls (55d 20). Cost to watch: his "within 2 yd of 12" share (55d median 50%,
13-83%) and victims of taunted bombs (55d 8, 1 dead) must not rise; a siren hop toward the melee pile
would put his blast on them.

**Not picked.**

- P3 pace after the refactor (State, Watch): one build, and the main tank's late `p3tank` arrival is
  there in window 54 too; its approach waits for a fire-free leg by design.
- Water Spray 16: uld27's meltdown 6; uld9's 3 melee in one lane at 5:53.
- P4 Hand Pulse (mana race, Q11 dropped) and mines (mixed movers).
- P1: uld21's 35 mine hits (`set behind` 11, target approach 8) and uld27's Shock Blast, one pull each.

**Questions for the user.**

- **Q14 (P2 melee layout).** In phase 2 every melee and tank stands on one arc behind VX-001. Rapid
  Burst picks a random player and hits everyone in a 60° cone toward them, so when it picks a melee it
  hits about 7 of the 12 melee and tanks. That killed 19 of the 40 bots lost in phase 2 in the newest
  window, and two of its four wipes started there. Choice: (a) split melee and tanks into two clumps 90°
  apart behind VX-001 (its back ±45°), half each, slots held within ±15° so a burst on one clump never
  reaches the other or the ranged: about half the melee a burst instead of ~60%; (b) three clumps (back
  and ±60°), a third each, but the outer clumps sit 30° from the ranged cones, so slots within ±10°
  (~1.5 yd) and more walking under the barrage; (c) keep one arc. Recommendation: (a), the only split
  that keeps a 30° margin on every side.

**Shared code:** none (Mimiron hazard screen, reader and its test, findings doc, this log).
