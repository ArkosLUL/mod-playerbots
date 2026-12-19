# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground phase, then an air phase 50 s in and every 110 s
while above 35%; at 35% the last phase (Mystic Buffet, last-phase beacons
every 18-22 s), no more air phases. Air phase: she rises where she stands,
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
hangs at the far station for all four bombs (blast 5.5 s after each marker,
sight-blocked by tombs), and lands at L 5.5 s after the 4th. Air damage only
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces; they
land about 17 s before the 3rd blast, the 4th marker drops about 0.5 s after
the 3rd blast, the release comes about 6 s after it, and Asphyxiation (8% max
health per s) starts about 1.4 s before the release. At touchdown she faces
her holder on the drag spot and stops at x 4426-4431 within about 1 s; the
x 4426 tomb column and the H tomb then lie in her back half, the x 4439
column 45-59° off her facing, its middle tomb on her breath line. Blistering
Cold: Icy Grip (33.5 s after the pull, 32-37 s after she touches down) pulls
everyone onto her, then a 5 s cast, 25 yd. Tail Smash 20 s after the pull,
16-20 s after she touches down, then every 22-27 s: 1 s cast, 20 yd round a
point 20 yd behind her; one due during the Cold cast fires as it lands. A
holder within 5 yd of her makes her facing noise (0°/180° flips at 0 yd),
swinging a Tail Smash's zone. Cleave chains 10 yd off her victim through her
front half. What kills raids: Frost Aura once the holder or healers fall,
her melee, Asphyxiation in air tombs still standing after touchdown, Cleave
and Frost Breath on the raid, Frost Aura on Mystic Buffet stacks in the last
phase; 25H Backlash and Frost Bomb (150-200k a hit at 25H, also on a
prisoner still in its tomb). 25H runs under the 30% zone buff (decision 205)
from 72e8bfe59.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`). A new holder far off pulls her 16-31 yd across.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17,
r16 F 45°/18 (293; the ground's free tank, at H (4438.73, 2497.30), on the
navmesh, 0.4 yd off the x 4439 column's west beacon spot), S 270°/30, Tout
0°/27, escapes 270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28 (245; at H A
(4443.36, 2463.89), B (4409.94, 2461.63)); r11 heal-range escape on the
probed Unchained grid, S's side only (29.5-36 yd off her, 25-32 off Tout, 45°
off her breath line); r12 heroic healer carriers' nodes under the same rule,
at x 4374-4429, y 2430-2458, 40-60 yd off the nearest air tomb. Air: stage
(4453.0, 2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57,
2497.57 (10-man (4432.5, 2478.07), (4432.5, 2491.07)); r15 stage detours x
4453.0, y 2454.57-2472.57 and 2496.57-2514.57, r16 checked by the bot's
navmesh path. Floor z 203.4 (a lower step at (4437.1, 2445.2) z 199.5), the
ground below the balcony about −115; her snapshot z reads up to 3.4 yd over
the floor. `ValidateStaticFloorPoint` raycasts from the bot, so a spot it
can't reach straight (across the lower step) reads off the floor.

**Status on 2d065a8dd** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 16%, 26%; 25H 25%, 39%.
- B: 25N 19%, 26%; 25H 25%, 54%.
- C: 25N 11%, 21%; 25H 27%, 44%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r16
reader):

1. `asphyxiation` 60/60, `spare tombs` 50: raid damage on tombs, not the
   break order, is the limit.
2. `293 free flank` 60/60, `front hits` 58: 25H ground Frost Breath 104
   and Cleave 52 hits on non-tanks, the free tank at M (r16 fix); 25N
   last-phase Cleave 121, the last phase's free tank at M (r16 question).
3. Last phase: `292 free hide` 31/33 (r16 fix), `buffet peak` 28/39, `last
   covers` 15, `healer hide` 13, `chilled last` 10, `245 tomb spots` 10,
   `tomb pace` 8, `swap stacks` 8, `244 unchained last` 7, `245 B healers`
   5.
4. Colds: `cold healers` 26 (25H 17), `cold drift` 18, `cold hits` 13,
   `cold aura` 13, `cold step` 9, `cold cover` 3.
5. `131 tail smash` 24/60 (waived, 276): last-phase casts after a holder
   change.
6. 25H Frost Bomb 20 deaths in 14 pulls: 19 healers waiting on far S-side
   nodes, 1 in its tomb (r16 fix).
7. `melee flank` 22, 25H `grip hots` 15 (mostly the last grip before a
   wipe, healers dead), `tank heal` 14, 25H `backlash` 10, `249 cloak` 8,
   `tomb victim` 8, `air covers` 6, `244 purge` and `248 melee wear` 5,
   `heroism` 4.
8. `balcony floor`, `rear tombs`, `opening`, `first swing` pass every pull.

**Fixes in place** (verdicts on 2d065a8dd)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) holds.
- r2 holder (wait, T 18, latch while still, drag spot); pets off a floored
  held tomb hold; reader lines: `air damage` passes.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` 1 fail.
- r4 bomb hide spread (142); hide spots raycast from the tomb; heroic
  crowded cast cut: hold.
- r5 heroic carriers keep their node into the air while unstable (149);
  held-tomb wear line (floor plus 25 points).
- r6 spare air tombs from the 3rd blast (171); fly-in HoTs and shields (172)
  pass.
- r7 DPS bots get no target through the ICC opener: `first swing` passes;
  heroic stage walk waits clear of Instability.
- r8 melee DPS break air tombs in her back half after touchdown (196): `rear
  tombs` passes.
- r9 healers stop their stand walk for a falling tank (197); walks take over
  at once.
- r10 decisions 219 and 209, the re-pick and wait fix, the tombed-holder
  taunt: hold.
- animated (244-246, 248, 249, Tail Smash wait 131): `244 purge`, `249
  cloak`, `244 unchained last`, `248 melee wear` mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36: hold.
- r12 latch drop outside 29.5 yd; healer carriers' nodes on S's side (254);
  swap taunt within 5 yd of T; splash spots out of the Tail Smash zone.
- r14 floor height check, edge spots: hold, no death below z 150.
- r15 stage detour: works near the stage (4338 detour moves), never for the
  far healers (r16 fix); heroic blast hold `BLAST_HOLD_MS` 4000: holds in A,
  B and C, no prisoner freed under 4 s before a blast died (7), 25H
  Asphyxiation 5.2 (back-out 5.5).
- r16 path-checked stage detour; ground free tank at F, held off her (293),
  heroic carrier nodes 24 yd off F; last-phase free tank hides behind B's
  tombs only (292): to judge.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): every bot
  reads the same health, so all pile onto one tomb.
- Back to one hide tomb per bomb: against 142; the raid needs more damage on
  tombs, not less spread.
- A Frost Resistance Totem by the holder (r10): party-only, and no shaman bot
  dropped one in 60 pulls; the aura paladin's Cold run moves instead.
- Skipping nodes whose walk crosses the Tail Smash zone (animated): every
  damage dealer node's walk from S crosses it, so walks wait instead.
- A west heal-range node as fallback when S's side is fouled (r11): its walk
  back to S is what Cleave killed.
- Backing `COLD_HEAL_OUT` out to 34 (r12): the misses trace to the latch drop
  and tomb A, not the 36 yd nodes.
- A 2 yd floor height check (r14): her snapshot z sits 3.4 yd over the
  floor at H, so it would reject every stand there.
- The blast hold at normal (r15): the hold costs Asphyxiation, and one 25N
  prisoner died freed under 4 s before a blast in 60 pulls.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); air tombs (117);
spare Aura Mastery (118); damage-dealer carriers on the free node nearest the
raid (119, narrowed by 219: healer carriers pick first); far side (120, 124:
kept, judged on air damage); every mechanic in every pull (131); heroic grip
stop (141); bomb hides over every held tomb (142); a heroic carrier keeps its
ground node into the air until Instability drops (149); two or three held
tombs kept for the 4th bomb, the rest broken (171, kept by 247); HoTs and
shields on both tanks through her fly-in (172); the stuck rule waived for
`backlash` until it passes (187), for `asphyxiation` (188) and `131 tail
smash` (276) while each round's fix holds for its own cause; melee DPS keep
breaking air tombs after she lands (196); a healer in heal reach of a tank
under 50% stops its stand walk (197); the holder survives the first Cold:
heal-range Cold runs, HoTs before the grip, externals through the Cold and
the first landing, its button saved for the Cold (209; r11 retuned its 34 yd
to 36); five healers at 25H (220, over 210, restated by 244); healer
carriers heal to 5 stacks once 209 is measured (211, waiting); last phase:
normal carriers cast to 2 Instability (lane may tune 2-3), heroic ones stay
silent, a holy paladin's Divine Shield or a mage's Ice Block once, every
carrier free under her 8% (244); last-phase tomb spots 27 yd (lane may tune
26-31), raid healers hide behind B's tombs too (245); tank buttons from 3
Buffet stacks (lane may tune 3-5), externals at 5, no taunt from a tomb
(246); last-phase melee chilled or hiding wear the newest tomb to its floor
(248); a rogue at its Chilled stop casts Cloak of Shadows when ready and
keeps attacking (249); 83, 211, 117, 141, 171, 197 and 209 numbers
lane-tunable (250); heal-range Cold nodes and healer carriers' nodes on S's
side only, no tank-side node (254); 25H Tail Smash hits are a botched
mechanic to fix without asking (265); the last phase's free tank hides
behind B's tombs only (292); the ground's free tank waits on her front flank
with auto attack off (293). Done call: not done; baseline f6aff54e5, 0 clean
of 60 on 2d065a8dd.

**Open questions:** round 16's: where the last phase's free tank waits
between swaps (recommended: F, held off her like the ground's).

## Round 16 (build 2d065a8dd, first window)

**Read:** window 167 reports 25N job 1 and 25H job 2; `--guide`, `--air`,
`--hits`, `--tanks`, `--stands` on all 60 pulls; `--air` bomb deaths per
composition; tracks of the 25H bomb victims (icch8 631_42 Ichiaf and the
other wait deaths); a replay of `StageDetour` on their positions and the
beacon spots at each beacon; `ValidateStaticFloorPoint` and `FloorSpot`.

**Deaths a pull** (25N; 25H): Frost Aura 8.9; 9.9, her melee 6.3; 7.9,
Asphyxiation 4.5; 5.2, Cleave 4.1; 3.0, Frost Breath 2.3; 3.9, Blistering
Cold 1.5; 0.5, Chilled 1.4; 0.67, Frost Bomb 0.07; 0.67.

**Verdict on r15.** Fix 2 (heroic blast hold) holds in A, B and C: no
prisoner freed under 4 s before its blast died (7 on ba5375e96), 25H
Asphyxiation 5.2 a pull (back-out 5.5 not met). Fix 1 (stage detour) fails
for the walkers it was for, in A, B and C at 25H: Frost Bomb fell from 32
deaths to 20 (A 8, B 4, C 8), but 19 of them stood on `wait`, 1 in its tomb.
It works near the stage: 4338 detour moves over 60 pulls. 25N: 2 bomb
deaths (A one freed 0.1 s before its blast, C one on the stage).

**Picked 1: 25H Frost Bomb waits** (19 deaths, 14 pulls). Every victim was
a heroic healer carrier held on a far S-side node (x 4399-4429, y
2429-2440) into the air. icch8 (631_42) Ichiaf at (4429.2, 2429.6): held at
50.18 s on Ichiad's Instability until 54.39, started for the stage at 54.69,
waited on the beacons 54.91-61.93, took a bomb hide at 62.39 37.8 yd off and
died 5.6 yd short at 67.08. The replay finds 3-6 clear east detours (x 4453,
y 2454-2472) from 1-2 s after the beacons in every case; the C++ found none,
because `StageDetour`'s `FloorSpot(bot, way)` runs
`ValidateStaticFloorPoint`, a navmesh raycast from the bot, which fails
across the lower step south of S. Fix (bug, every mode,
`DetourWalkClear`): a detour needs a normal `PathGenerator` path from the
bot ending within 1.5 yd of it, each leg 12 yd clear of beacons and their
spots; the straight-line hazard check stays as a prefilter.

**Picked 2: 293, the ground's free tank** (`front hits` 58; 25H ground
breath 104 and Cleave 52 hits on non-tanks, 25N ground 34 and 2). Built as
decided: on the ground a free tank's stand is F 45°/18 (`StandKind::Flank`,
`sg.stand` `F`, floor-checked and turned toward her tail like the others),
and it is restrained like the brake (`OnFlank` in `ResolveTarget`,
`IsSgRestrained`, `GetSgHoldDue`): no target on her, auto attack stopped,
its actions on her and area damage within 30 yd zeroed, `sg.target`
`flank`. A holder death makes it the holder (`AssignTanks`), which lifts the
restraint before its taunt. Its threat stays low, so she takes the top
damage dealer until that taunt lands. Its Cold run is unchanged (Tout or the
escapes). Baseline: `293 free flank` fails 60 of 60 (100% of samples on the
raid's side, 128-263 casts on her a pull).

**Picked 3: 292, the last phase's free-tank hide.** A free tank's Mystic
Buffet hide takes only the newest last-phase tomb nearer B than A
(`NewestOnSpotB`); with none it stays at M. Baseline: `292 free hide` fails
31 of 33 graded (25N 24/25, 25H 7/8).

**Reader:** `293 free flank` (free tank samples within 25 yd of her on the
raid's side, y below hers, at most 10%, and no cast on her; not graded in a
ground phase's first 10 s nor 16 s from each Icy Grip) and `292 free hide`
(every free-tank `buffet` on a B tomb); docstring keys `F`, `flank`. Tests.

**Review fix:** F joins the raid spots a heroic carrier's node keeps 24 yd
off on the ground (`UnchainedRaidSpots`): with her at H the third
damage-dealer node, (4439.19, 2509.57), lay 12.3 yd off F, so the free tank
stood in its Backlash and held its spells (23 yd). Untested: the free tank's
walk back to F from a Cold escape on S's side crosses her front about 9 yd
off T, and its walk to M at 35% passes 5.5 yd ahead of her (Cleave, breath).

**Not built:** 25H `grip hots` (mostly the last grip of a wipe with healers
dead); 25N last-phase Cleave (question below).

**Question for the user.** In the last phase the free tank still waits at M
with the melee between swaps (decision 120): a holder death turns her onto M
and S, 121 25N last-phase Cleave hits on non-tanks. The options: (a) it
waits at F, held off her like on the ground, walking to T for each swap
(13.8 yd, about half M's walk); (b) keep M, attacking. Recommended: (a); its
cost is the free tank's damage in the last phase, and the swap walk gets
shorter. A stand moved over 5 yd, so not built.

**Code, shared code:** `SindragosaCommon.h`, `SindragosaState.h`/`.cpp`,
`SindragosaWalks.cpp`, `SindragosaTargets.cpp`, `SindragosaUnchained.cpp`;
shared none.

**Next window should show:** 25H Frost Bomb deaths near none on a `wait`
stand, far healers taking detours (`--air` bomb deaths); `293 free flank`
and `292 free hide` passing; 25H ground Frost Breath and Cleave hits on
non-tanks well under 104 and 52 (`--hits`); 25H Asphyxiation at most 5.5 a
pull (5.2); no rise in deaths to her melee at a holder death (the flank
tank's low threat); 25H no Backlash on the free tank at F (`--unchained`)
and no free tank death to Cleave or breath on its walk back from a Cold.
