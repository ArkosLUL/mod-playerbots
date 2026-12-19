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
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces (left so,
301); they land about 17 s before the 3rd blast, the 4th marker drops about
0.5 s after the 3rd blast, the release comes about 6 s after it, and
Asphyxiation (8% max health per s) starts about 1.4 s before the release and
strips the tomb's 99% frost cut and untargetability (69700): the prisoner is
healable from then, but its ice block (GO 201722) blocks sight, so only from
within about 2 yd of its centre. At touchdown she faces her holder on the
drag spot and stops at x 4426-4431 within about 1 s; the x 4426 tomb column
and the H tomb then lie in her back half, the x 4439 column 45-59° off her
facing, its middle tomb (4439.0, 2484.57) on her breath line. Blistering
Cold: Icy Grip
(33.5 s after the pull, 32-37 s after she touches down) pulls everyone onto
her (a forced Icy Grip jump 70122 cast on her), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull, 16-20 s after she touches down, then every 22-27
s: 1 s cast, 20 yd round a point 20 yd behind her; one due during the Cold
cast fires as it lands. A holder within 5 yd of her makes her facing noise
(0°/180° flips at 0 yd), swinging a Tail Smash's zone. Cleave chains 10 yd
off her victim through her front half. What kills raids: Frost Aura once the
holder or healers fall, her melee, Asphyxiation in air tombs still standing
after touchdown, Cleave and Frost Breath on the raid, Frost Aura on Mystic
Buffet stacks in the last phase; 25H Backlash and Frost Bomb (150-200k a hit
at 25H, also on a prisoner still in its tomb). 25H runs under the 30% zone
buff (decision 205) from 72e8bfe59.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`). A new holder far off pulls her 16-31 yd across.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17, F
45°/18 (the free tank between swaps, 293 and 298; at H (4438.73, 2497.30),
13.8 yd off T; its walk to B passes 2 yd from her), S 270°/30,
Tout 0°/27, escapes 270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28 (245; at
H A (4443.36, 2463.89), B (4409.94, 2461.63)); a last-phase beacon takes B
only while a tomb sits within 6 yd of A. Heal-range escape on the probed
Unchained grid, S's side only (29.5-36 yd off her, 25-32 off Tout, 45° off
her breath line); heroic healer carriers' nodes under the same rule, at x
4374-4429, y 2430-2458. Air: stage (4453.0, 2484.57), tomb columns x 4426 and
4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07), (4432.5,
2491.07)); stage detours x 4453.0, y 2454.57-2472.57 and 2496.57-2514.57,
checked by the bot's navmesh path. Floor z 203.4 (a lower step at (4437.1,
2445.2) z 199.5); her snapshot z reads up to 3.4 yd over the floor.

**Status on 2d1369fdf** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 11%, 18%; 25H 22%, 37%.
- B: 25N 17%, 22%; 25H 22%, 26%.
- C: 25N 12%, 21%; 25H 18%, 24%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r19
reader):

1. `asphyxiation` 59/60, `299 air wear` 59 (the raid's damage short of
   the floors), `spare tombs` 55.
2. 25H `kept tombs` 5/30 (new): a kept tomb broke before the 4th blast,
   53 Frost Bomb deaths (r19 builds the kept floor and the cast cut).
3. Last phase: `buffet peak` 47/53, `healer hide` 31, `245 tomb spots`
   25, `swap stacks` 21, `last covers` 19, `245 B healers` 17/42, `tomb
   pace` 10, `244 purge` 7, `244 unchained last` 6, `248 melee wear` 6,
   `chilled last` 3. Not root-caused.
4. `front hits` 28 (25N 13, 25H 15): mostly within 6 s of a holder death
   (icch19: both tanks died to her melee and soulstoned, her breath on M
   and S hit 17), the x 4439 middle prisoner (302, deferred).
5. `131 tail smash` 20 (waived, 276).
6. Colds: `cold hits` 15 (25N 13), `cold healers` 14, `cold drift` 12,
   `cold aura` 10.
7. `melee flank` 13, `tank heal` 13/56, 25H `backlash` 11, `249 cloak` 7,
   `grip hots` 5, `unchained grip` 5, `tomb victim` 3.
8. `300 prisoner heals` 28/32 graded (waits on the r18 question).

**Fixes in place** (verdicts on 2d1369fdf)

- r1-r10 hold or pass: far side (120), air tombs (117), heal split (85),
  Nitro (114), spare AM (118), Instability hold (83, 84); the r2 holder
  (wait, T 18, latch, drag spot), pets off a floored tomb; r3 tank stance
  (`opening`), heroic grip stop (141) and its cast cut (`unchained grip`
  5); r4 bomb hide spread (142), raycast hide spots, heroic crowded cast
  cut; r5 carriers' node into the air (149); r6 spare tombs (171), fly-in
  HoTs (172); r7 no opener target for DPS, heroic stage walk clear of
  Instability; r8 rear tombs (196); r9 healers stop for a falling tank
  (197); r10 219, 209, re-pick and wait fix, tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T: hold.
- r14 floor height check, edge spots: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner (0.21). r15/r16
  stage detour, path-checked: works.
- r16 ground free tank at F, held off her (293): works (25H ground Cleave
  on non-tanks 17 to 2); carrier nodes 24 yd off F. Last-phase free tank
  hides behind B's tombs only (292): passes, few B tombs.
- r17 heal-range Cold run for a healer carrier whose Unchained Magic ends by
  1 s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; 25H
  `backlash` 11, back-out over 13.
- r18 the last phase's free tank at F between swaps (298): works, `298
  last flank` 51/53 (36/36 failed), `front hits` 42 to 28 pulls.
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299): works for Asphyxiation, 0.33 to
  0.21 25H deaths per air-phase prisoner, 0.27 to 0.15 25N; `299
  cooldowns` 59/60. Kept tombs broke (r19 retunes). Back-outs: floor up
  toward 20% (25%) on over 2 held air tombs broken before the 3rd blast in
  a window (0); margin up toward 25 if DoTs overshoot.
- r18 an asphyxiating prisoner in sight heals first (300): no change (the
  question).
- r19 kept tombs hold 10 points over the air floor (20%, 10-man 25%), wear
  line likewise; one at that floor ranks last for keeping; the duty pass
  cuts a cast or channel on a held tomb at its floor: to judge. Back-outs:
  margin up toward 20 if a kept tomb breaks before the 4th blast; down
  toward 0 if 25H Asphyxiation passes 0.27 deaths per air-phase prisoner
  with none broken.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots carry tomb health (no damage rows).
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all pile
  onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem by the holder (r10): party-only, never dropped.
- Skipping nodes whose walk crosses the Tail Smash zone: every one from S
  does, so walks wait.
- A west heal-range node as fallback (r11): its walk back to S is what
  Cleave killed.
- Backing `COLD_HEAL_OUT` out to 34 (r12): misses traced elsewhere.
- A 2 yd floor height check (r14): her z sits 3.4 yd over the floor at H.
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved.
- Backing the blast hold out on 25H Asphyxiation 6.3 a pull (r17): per
  prisoner unchanged, the rise is longer pulls.
- Letting the F free tank cast for threat (r17): holder deaths showed no
  cost from its low threat.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor; burst goes to unheld or still-high air tombs.
- Backing every air tomb out to 20% (r19): only kept tombs broke, and the
  10% floor halved Asphyxiation deaths.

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
with auto attack off (293); the last phase's free tank waits at F between
swaps and walks to T for each (298); air tombs worn below 20% (lane may
tune), DoTs and area damage closer to the floor than 25 points above it
(lane may tune), DPS personal burst saved for air tombs (299); asphyxiating
prisoners healed where healers reach them (300); Ice Tomb health left as the
server has it (301); ranged breaking the x 4439 middle tomb first after
touchdown deferred (302). Done call: not done; baseline f6aff54e5, 0 clean
of 60 on 2d1369fdf.

**Open questions:** round 18's (history): a raid healer bot hides inside
the ice block, about 1.5 yd from the tomb centre, to heal its asphyxiating
prisoner, since bomb hides 3.5 yd out see none (recommended: yes, one raid
healer per tomb, watching healer bomb deaths).

## Round 19 (build 2d1369fdf, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r19
reader) and `--air` on all 60 pulls and `--guide` on the 60 of 1a2673e0e;
kept tombs' health from the 3rd marker to the 4th blast and the prisoner
releases; casts on a kept tomb as it broke (icch5); icch19's 2:22 breath
(`--tanks`, `--hits`, her snapshot victim); Asphyxiation per air-phase
prisoner on both builds; DPS `sg.target` rules in the hold.

**Deaths a pull** (25N; 25H): Frost Aura 10.3; 12.3, her melee 7.7; 7.1,
Cleave 4.2; 1.8, Frost Breath 2.7; 2.9, Asphyxiation 2.3; 3.4, Frost Bomb
0; 2.2, Chilled 1.5; 1.0, Backlash 1.2; 0.2.

**Verdict on r18.** 298 works in A, B and C: `298 last flank` 51/53 (two
pulls, one cast and 0.5 s at M), `front hits` 42 to 28 pulls. 299 works for
Asphyxiation: killing blows per air-phase prisoner 0.33 to 0.21 at 25H
(102 over 492), 0.27 to 0.15 at 25N (69 over 460); ticks per prisoner 8.3
to 6.3 and 8.6 to 7.0; first tick to release 8.0 to 5.5 s (25H). `299
cooldowns` 59/60 (iccn19: Army of the Dead at 1:38 on the ground,
braked). No held air tomb broke before the 3rd blast. 300: `300 prisoner
heals` 28/32 graded, no change (the question).

**Regression, 25H Frost Bomb 0.1 to 2.2 a pull.** Kept tombs: 5 of 237 at
25H broke 0.06-1.3 s before the 4th blast (icch5, icch9, icch22, icch25,
icch28; 0 of 245 on 1a2673e0e), and 53 of the 58 4th-blast deaths stood
behind them (icch28's 19 wiped it at 2:33). Kept tombs' lowest before the
blast: 25H median 26% (37%), 23 under 5% (0), the lowest per pull 0-3% (8%
at the 20% floor); 25N none broke, lowest 1%. Cause: hiders target their
kept tomb (`AirTombPick`, rule `hide`) down to the 10% floor in the 5.5 s
after the 4th marker, and damage lands past it: icch5 tomb 797 fell 42% at
the 4th marker to 9.6% at 84.2 s, 6.7% at 84.7 (a Shadow Bolt cast at 82.8
s, 23%, landing), 2.3% at 84.9 and broke at 85.0, 0.6 s before the blast,
9 dead behind it. The hold node stops auto attack, target and pet
(`IccSindragosaHoldAction`) but not a cast in progress, and a bot mid-cast
runs no triggers. icch28 also kept tomb 868 at 9% at the 4th marker: the
keep ranks a DPS prisoner's tomb over health. 25H tombs drop 652k at 10%
by 65k, under a dozen hiders' 1 s.

**Built (retune, decisions 171/299, lane-tunable).**
`HeldTombFloorPct` (`SindragosaTargets.cpp`): a kept air tomb's floor is
the air floor plus `KEPT_TOMB_MARGIN_PCT` 10 (20%, 10-man 25%), its wear
line 15 over that; hide shares (`UpdateBombHide`) use it.
`UpdateKeptTombs` ranks a tomb at or under that floor after the rest. Bug
fix: `CutFlooredTombCasts`, from the duty pass every 250 ms, asks a duty bot
casting or channelling at a held tomb at its floor to interrupt
(`RequestSpellInterrupt`, as `CutStoppedCasts`). Back-outs in State.
Rejected backing the whole floor out (State).

**Other failures read, not fixed.** `299 air wear` high tombs are the
raid's damage: DPS bots spend the hold 58-73% on `hide`, 22-29% tombed,
3-5% idle; spare tombs at the release median 27-37%. icch19 2:22: her holder
died to her melee at 2:14.9 and soulstoned, the free tank took her and
died at 2:19.6; she took a melee DPS at M (4433.6, 2468.0) and her Frost
Breath, cast at 2:21.2 on it, hit 17 at M and S before the holder's taunt.
Last phase not root-caused.

**Reader.** New `kept tombs` (a tomb hidden behind from the 4th bomb
stands until its blast, by its prisoner's release); `299 air wear` grades a
kept tomb at floor + 20; tests.

**Code, shared code:** Sindragosa `Targets`, `Walks`, `Tick`; none shared.

**Next window should show:** `kept tombs` passing in every pull, the
lowest kept tomb at 8% or more; 25H 4th-blast Frost Bomb deaths near 0;
Asphyxiation killing blows per air-phase prisoner at most 0.27 (25H) and
0.18 (25N); `299 cooldowns` passing.
