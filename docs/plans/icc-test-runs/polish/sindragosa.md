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
prisoner still in its tomb; no 25N bomb death on ba5375e96). 25H runs under
the 30% zone buff (decision 205) from 72e8bfe59.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`). A new holder far off pulls her 16-31 yd across.

**Layout (decision 120)**, unprobed: hold spot H (4426.0, 2484.57), her
facing north; drag spot (4446.75) while she lies over 2 yd south of H and for
every tank after the air release. Stands polar from her latched spot (latched
while she stands still, 2 yd drift; round L through the fly-in): T 0°/18,
M 257°/17, S 270°/30, Tout 0°/27, escapes 270°/30, 250°/30, 230°/31,
A 310°/27, B 235°/28 (245; at H A (4443.36, 2463.89), B (4409.94, 2461.63),
to navprobe); r11 heal-range escape on the probed Unchained grid, S's side
only (29.5-36 yd off her, 25-32 off Tout, 45° off her breath line: 431 or
456 near L and H, 455/480/505 backing them up, none 18 yd north of H; at x
4429 and 4439-4443 the one node lies 4-5 yd off A); r12 heroic healer
carriers' nodes under the same S's-side rule (`OnRangedSide`), at x
4374-4429, y 2430-2458, 40-60 yd off the nearest air tomb. Air: stage (4453.0,
2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57, 2497.57
(10-man (4432.5, 2478.07), (4432.5, 2491.07)); r15 stage detours x 4453.0,
y 2454.57-2472.57 and 2496.57-2514.57, floor-checked live. Floor z 203.4 (a
lower step at (4437.1, 2445.2) z 199.5), the ground below the balcony about
−115; her snapshot z reads up to 3.4 yd over the floor (206.76 at H). r14:
floor checks take height too, and T and every stand with no floor spot take
one 2 yd short of the floor's edge.

**Status on ba5375e96** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 15%, 28%; 25H 23%, 31%.
- B: 25N 19%, 25%; 25H 29%, 46%.
- C: 25N 6.9%, 19%; 25H 20%, 30%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls,
r14 reader, 60 pulls):

1. `asphyxiation` 60/60, `spare tombs` 52: raid damage on tombs, not the
   break order, is the limit.
2. `front hits` 58: 25H ground Frost Breath 68 hits, mostly at M and S once
   the free tank at M takes her on a holder death (round 15 question); 25N
   last-phase Cleave 116, a holder change onto a free tank hiding by a tomb
   (round 14 question).
3. Last phase: `buffet peak` 33/45, `healer hide` 21/42, `245 tomb spots`
   20/42, `last covers` 19/41, `tomb pace` 10/34, `swap stacks` 9/45, `245 B
   healers` 7/26, `244 unchained last` 7/29.
4. Colds: `cold healers` 26 (25H 20/30: a healer carrier whose Unchained
   Magic drops 0-4 s before the landing keeps its own node 38-60 yd off the
   holder), `cold aura` 22 (13 of them a reader miss, fixed r15), `cold
   drift` 12, `cold hits` 10, `cover deals` 8.
5. `131 tail smash` 20/60 (waived, 276; 45/117 before r14): last-phase
   casts after a holder change (round 14 question).
6. 25H Frost Bomb 32 deaths in 23 pulls: 22 stage walkers waiting out the
   beacon window, 7 prisoners freed 0.2-1.6 s before the 4th blast, 2 in
   their tombs, 1 on the stage. r15 fixes.
7. `melee flank` 16 (25H 12), `tank heal` 16/57, 25H `backlash` 13, `grip
   hots` 12 (25H 11), `249 cloak` 11, `tomb victim` 9.
8. `balcony floor` 1/60, passing all 60 on the r15 reader (z 150).

**Fixes in place** (verdicts on ba5375e96)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) holds.
- r2 holder (wait, T 18, latch while still, drag spot); pets off a floored
  held tomb hold; reader lines: `air damage` passes.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` passes.
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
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
  cloak`, `244 unchained last`, `248 melee wear` mostly pass; `245 tomb
  spots` half.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36: hold; Tail Smash
  dodge: ground casts hit 20 times in 1063.
- r12 latch drop only outside 29.5 yd: 25H `cold hits` 4 of 30, cost 25H
  `cold healers`. Healer carriers' nodes on S's side (254): no healer Cleave
  death at 0:38-0:50, cost 25H Frost Bomb (item 6). Swap taunt within 5 yd
  of T: 25N `swap stacks` 8/29. Splash spots out of the Tail Smash zone:
  misses its aim.
- r14 floor height check, edge spots, splash sweep floor check: hold, no
  death below z 150 (329 over 117 pulls before).
- r15 stage detour round beacon splash, heroic air tombs held through each
  blast's last 4 s (round 15): to judge.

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
- Back to one hide tomb per bomb: against 142, and on f12edcb70 it left the
  last tomb untouched; the raid needs more damage on tombs, not less spread.
- A Frost Resistance Totem by the holder (r10): party-only, and no shaman bot
  dropped one in 60 pulls; the aura paladin's Cold run moves instead.
- Skipping nodes whose walk crosses the Tail Smash zone (animated): every
  damage dealer node's walk from S crosses it, so walks wait instead.
- A west heal-range node as fallback when S's side is fouled (r11): its walk
  back to S is what Cleave killed.
- Backing `COLD_HEAL_OUT` out to 34 (r12): its back-out line was met, but
  the misses and hits trace to the latch drop and tomb A, not the 36 yd
  nodes.
- A 2 yd floor height check (r14): her snapshot z sits 3.4 yd over the
  floor at H, so it would reject every stand there.
- The blast hold at normal (r15): no 25N bomb death, none of 12 prisoners
  freed within 3 s of the 4th blast died, and the hold costs Asphyxiation.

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
mechanic to fix without asking (265). Done call: not done; baseline
f6aff54e5, 0 clean of 60 on ba5375e96.

**Open questions:** round 14's: where the free tank hides in the last phase
(recommended: behind B's tombs only). Round 15's: where the free tank waits
in ground phases (recommended: her front flank away from the raid).

## Round 15 (build ba5375e96, first window)

**Read:** window 163 reports 25N job 3 and 25H job 4; `--guide`, `--tail`,
`--last`, `--hits`, `--tanks`, `--cold`, `--air`, `--unchained` on all 60
pulls; scans of deaths below the floor, Frost Bomb deaths against tomb stays
and `sg.stand`, the height of 65,741 Sindragosa walk targets, Frost
Resistance Aura rows; tracks icch10 (631_61), icch13 (631_100), icch5,
icch17, iccn17; a replay of the stage walk on icch10 and icch13 positions.

**Deaths a pull** (25N; 25H): Frost Aura 9.5; 9.5, her melee 5.3; 8.0,
Asphyxiation 4.3; 5.1, Cleave 4.0; 3.2, Frost Breath 2.9; 3.1, Chilled 1.9;
0.7, Blistering Cold 1.3; 0.4, Backlash 0.9; 0.4, Ice Tomb 0.6; 0.4, Frost
Bomb -; 1.1.

**Verdict on r14** (floor height check): holds in A, B and C at 25N and
25H. `balcony floor` fails 1 of 60 (59 of 117): iccn17's four 25N deaths at
(4437.1, 2445.2, z 199.5) stood alive 6-20 s on a lower step and died to her
at the wipe, so the line now reads z 150 and passes all 60. No Sindragosa
walk target lies under z 199. 25N Frost Aura 12.4 to 9.5 a pull, Cleave 2.0
to 4.0. Back-outs not met: no fall, so `EDGE_KEEP` stays 2; no walk target
off the balcony, so `FLOOR_Z_SLACK` stays (`--stands` carries no positions
to show a stand moved off its spot).

**Picked: 25H Frost Bomb** (32 deaths, 23 pulls; 25N none). `--air` bomb
deaths (new): 22 bots on `sg.stand` `wait` as the marker dropped, all at an
air phase's first blast (1:07, 2:57, 4:47); 7 prisoners freed 0.2-1.6 s
before the 4th blast; 2 killed in their tombs; 1 on the stage.

The waits: heroic healer carriers held on their node into the air (149)
start for the stage about 2 s in. The straight walk from S's side crosses
the beacon columns, so `UpdateWalks` yields the stand (`beaconYields`,
`SindragosaWalks.cpp`) through the 7 s beacon window; the tombs land, the
marker drops 0.3 s later and the hide lies 40+ yd off. icch10 (631_61)
Ichkae waited 50.3-62.0 s, died at 67.2 s at (4425.2, 2464.7); icch13
(631_100) waits match beacons at 164.4 and 274.4 s. The frees: spares and
asphyxiating tombs break at any time (`AirBreakable`,
`SindragosaTargets.cpp`); icch5 Ichfaa was freed 1.6 s before the blast and
died short of its hide at (4441.1, 2486.3). At 25N 12 prisoners freed within
3 s of the 4th blast all lived. The tomb shields its prisoner: 174 of 176 25H
prisoners tombed through a blast lived, 1 of 8 freed under 2 s before one.

**Fix 1** (bug, every mode, `StageDetour`): a stage walk a beacon blocks
heads for a point 12-30 yd east or west of the stage (every 3 yd), on the
floor, 12 yd clear of every beaconed player and spot with a clear leg to it,
shortest walk via it first; with none it waits as before. The replay: from
about 3 s after the beacons a detour via (4453.0, 2463.57) clears both
walkers whose direct walk is blocked; earlier a beaconed player crossing
their path leaves none. To navprobe: x 4453.0, y 2454.57-2472.57 and
2496.57-2514.57, mainly (4453.0, 2463.57).

**Fix 2** (retune of 171's timing, heroic): no air tomb breaks within 4 s
of a due blast (`BLAST_HOLD_MS`, `st.blastHold`); it is held to its floor
and breaks once the blast passes. Back-out: `BLAST_HOLD_MS` to 0 if 25H
Asphyxiation rises past 5.5 a pull (5.1) or a prisoner still dies freed
under 4 s before its blast.

**Reader:** `--air` bomb deaths (the stand before the marker, `in tomb`, or
freed how long before the blast); `balcony floor` at z 150; an aura held
from before the trace opened counts from its first row: `cold aura` passes
13 of the 22 failing pulls on rerun. Tests.

**Not built:** front hits (question below); round 14's question stays open.

**Question for the user.** In ground phases the free tank waits at M with
the melee (decision 120). When the holder dies, she takes the free tank,
turns onto M, and her Frost Breath and Cleave sweep M and S: most of the 68
25H ground breath hits on non-tanks. The options: (a) the free tank waits on
her front flank away from the raid, 45°/18 (at H (4438.73, 2497.30), to
navprobe): 13.8 yd off T, outside Cleave's 10 yd from the holder and her 24°
breath cone (75° on 10N), so a holder death turns her 45° toward the west,
away from M and S; auto attack off there, since she parries hits from her
front and parries haste her swings; (b) it waits at T beside the holder,
taking every breath and Cleave too; (c) keep M. Recommended: (a); its cost
is the free tank's damage, and a leftover tomb on the x 4439 column (0.4 yd
off) can block it after a landing.

**Code, shared code:** `SindragosaWalks.cpp`/`.h`, `SindragosaTargets.cpp`,
`SindragosaState.h`, `SindragosaTick.cpp`; shared none.

**Next window should show:** 25H Frost Bomb deaths well under 32, none on a
`wait` stand or freed under 4 s before its blast, `in tomb` near 2 (`--air`
bomb deaths); 25H Asphyxiation at most 5.5 a pull; `balcony floor` passing;
`cold aura` near its 9 real misses.
