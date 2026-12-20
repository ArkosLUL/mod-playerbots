# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38)
on the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00),
24.2 yd off L, which flies her in; the tank walks to T and her landing
about 4 s later pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/sindragosa.py` (`--guide` for the
guide's and the plan's tactics, `--air`, `--cold`, `--last`, `--unchained`,
`--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%,
then the last phase (Mystic Buffet every 6 s on all in her sight, 8 s,
stacking; a beacon every 18-22 s, its tomb about 7 s later). Air: she
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
bombs four times from the far station (blast 5.5 s after each marker,
tombs block sight) and lands at L 5.5 s after the 4th; air damage only as
she rises, beacons and lands. Ice Tombs (652,626 at 25, 301) land about
17 s before the 3rd blast; the 4th marker drops 0.5 s after it, the
release about 6 s later. Ice Tomb 70157 skips a unit already carrying it,
so a beacon pair takes 2 x 16k but one tomb each. Asphyxiation (8% a s;
last phase 22.5 s after landing) strips 69700 (99% frost cut,
untargetable): the prisoner is healable, in sight only within about 2 yd
of its block's centre. Blistering Cold: Icy Grip 33.5 s after the pull
(32-37 s after touchdown), skipping holders of her Tank Marker 71038 (her
melee in the last 30 s), then a 5 s cast, 25 yd. Tail Smash 20 s after
the pull (16-20 s after touchdown), then every 22-27 s, 1 s cast, 20 yd
round a point 20 yd behind her; one due in the Cold cast fires as it
lands; a holder within 5 yd of her makes her facing noise. Cleave chains
10 yd off her victim through her front; Frost Breath is a 24° cone (10N
75°), 60 yd, plus anyone within 2 yd of her centre. 25H Frost Bomb hits
150-200k, prisoners too; 25H runs under the 30% zone buff (205).

**Her chase.** She stops 20.75 yd off a still victim; one moving as she
chases, or 20.75-21.6 yd off as she re-paths, pulls her to contact (the
holder waits, `sg.stand` `hold`); a far new holder pulls her 16-31 yd.

**Layout (decisions 334-340, built r24, untested).** She is held at L
(4419.19, 2484.57) facing east, her side to the balcony: the holder waits
at T before every landing (the pull and each air release, the free tank
at F), so she lands facing it. The Cold run drifts her about 6 yd east a
Cold. Stands polar from her latched spot (θ from +x north toward +y west;
latched while she stands still, 2 yd drift; round L through the fly-in
and air phases), the old ones mirrored θ to 270 − θ: T 270°/18, M 13°/17,
F 225°/18 (the free tank between swaps, 293 and 298), S 0°/30, Tout
270°/27, free out 225°/27 turned 15° then 30° toward her tail, escapes
0°/30, 20°/30, 40°/31, A 320°/27, B 35°/28 (245); the Tail Smash point
90°/20. Last-phase beacons alternate, A first; the free tank's beacon wait
(326) 13 yd behind the beacon's spot from her, else turned up to 120°.
Air: stage (4453.0, 2484.57); beacon pairs P1 (4426.0, 2479.57 and
2482.57) nearest her, P2 (4438.0, 2487.57 and 2490.57) and P3 (4438.0,
2471.57 and 2474.57) behind it; 10-man P1. At L every air spot is on S's
side, 53° or more off her breath line, P2 in her back half. Warlock bots
keep a Demonic Circle on S and teleport when gripped (338). Floor z 203.4,
checked within 1.5 yd of L's height (the lower step at (4437.1, 2445.2) z
199.5 fails); her snapshot z up to 3.4 yd over it.

**Grid model at L** (`SindragosaUnchained.cpp`'s probed grid, sight
unchecked): heal-range Cold nodes (4444.19, 2459.57) and (4444.19,
2464.57), three at 6 yd east, none at 18; heroic healer carriers get one
node within 38 yd of T on the ground (4449.19, 2459.57), none in the last
phase, the others 58-64 yd off T (question 2).

**Status on 6bfeb8f2b** (60 pulls, one per pool, far side; 0 clean),
closest and median:

- A: 25N 16%, 20%; 25H 21%, 26%.
- B: 25N 13%, 22%; 25H 20%, 28%.
- C: 25N 17%, 20%; 25H 19%, 27%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. `asphyxiation` 60/60, `299 air wear` 60, `spare tombs` 53;
   Asphyxiation deaths 0.9 a 25N pull, 1.7 25H.
2. Last phase: `buffet peak` 36, `healer hide` 32, `swap stacks` 27/52,
   `swap rhythm` 24/50, `328 tomb arrival` 23/47, `last covers` 23,
   `buffet cover` 16/32, `tomb pace` 12; 25N last-phase Asphyxiation
   340 ticks (72).
3. `front hits` 40.
4. `300 prisoner heals` 38; `245 tomb spots` 19, `248 melee wear` 19.
5. `131 tail smash` 31 (waived, 276); `melee flank` 23.
6. Colds: `cold drift` 17, `cold healers` 13, `cold hits` 13 (5 a free
   tank at `free out`); `backlash` 13 (12 at 25H).

**Fixes in place** (verdicts on 6bfeb8f2b)

- r1-r10 hold or pass (user answers below): 85, 114, 118, 83, 84; the r2
  holder (wait, T 18, latch), pets off a floored tomb; r3 tank stance,
  141 and its cast cut; r4 142, raycast hide spots, heroic crowded cast
  cut; r5 149; r6 171, 172; r7 no opener target for DPS, heroic stage
  walk clear of Instability; r8 196; r9 197; r10 219, 209, re-pick and
  wait fix, tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T; r14 floor height check (r24: within 1.5 yd of L's
  height), edge spots; r15/r16 stage detour, path-checked: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner.
- r16 ground free tank at F (293); r18 last-phase free tank at F between
  swaps (298): pass.
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; back-out over
  13 25H `backlash` (12).
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299). Back-outs: floor up toward 20%
  (25%) on over 2 held tombs broken before the 3rd blast in a window;
  margin up toward 25 if DoTs overshoot.
- r18 asphyxiating prisoner heals first (300); r20 block heals (313). Off
  if 25H healer Frost Bomb deaths pass 0.3 a pull.
- r19 kept tombs, r20 `KEPT_TOMB_MARGIN_PCT` 5 (15%, 10-man 20%).
  Back-out: margin toward 10 on a 25H bomb death behind a worn kept tomb
  or 25H Frost Bomb past about 1.0 a pull.
- r21 last-phase beacons alternate: works.
- r22 ground blocks on every side: back-out triggered (about ten block
  healers killed, most walking back to S), not applied: at L every air
  pair lies on S's side, so S's side only would close none. r22 melee on
  tombs under her body: moot, no air spot lies within 7 yd of L. r22
  `free out`: back-out triggered (five free tanks hit there, tank Cold
  hits in 8 pulls), kept on the new spot pending question 1.
- r23 326 free hide and beacon wait (`FREE_WAIT_OFF` 13): holds, 0 of 39
  graded fail, no free tank tombed on 84 waits. 327 `SWAP_BUFFET_MAX` 2:
  `swap stacks` met, `swap rhythm` improved short of its target. Tomb
  cover: `buffet cover` met, but its back-out fired and is applied in r24
  (10 points, 8 s). 328's wait move not due (23 of 47).
- r24 (to judge): the rework 334-340; tomb cover 10 points for 8 s.
  Back-outs: cover off if `buffet cover` fails over 20 again with 25N
  last-phase Asphyxiation still over 150 ticks; `CIRCLE_USE` toward 40 if
  parked warlocks read `sg.circle` `0` after a Cold drift; `free out` per
  question 1.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor
  at the old hold spot. Holding her on the balcony (x 4450): S lands on
  its edge. Re-dragging her south in the last phase: the holder's walk
  round her sweeps breath and tail over the raid.
- A `sg.tombhp` probe: snapshots carry tomb health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all
  pile onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. Skipping nodes whose walk
  crosses the Tail Smash zone: every one from S does. A heal-range node
  across her breath line (r11): Cleave killed its walk back.
  `COLD_HEAL_OUT` 34 (r12). A 2 yd floor height check off her snapshot z
  (r14): it sits 3.4 yd over the floor; r24 checks against L's height.
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved;
  backing it out at 25H (r17): longer pulls, not more per prisoner.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- Backing every air tomb out to 20% (r19): only kept tombs broke, and the
  10% floor halved Asphyxiation deaths.
- Kept margin straight to 0 (r20): at 10 the lowest was 6%, 0 broke.
- Ground block heals air-only (r20) or S's side only (r21): prisoners past
  her died 84 times in 60 pulls (33).
- A higher floor for every last-phase tomb (r21, r23): only covered ones
  need it.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); spare Aura Mastery
(118); damage-dealer carriers on the free node nearest the raid (119,
narrowed by 219: healer carriers pick first); every mechanic in every pull
(131); heroic grip stop (141); bomb hides over every held tomb (142); a
heroic carrier keeps its ground node into the air until Instability drops
(149); two or three held tombs kept for the 4th bomb, the rest broken
(171, kept by 247); HoTs and shields on both tanks through her fly-in
(172); the stuck rule waived for `backlash` until it passes (187), for
`asphyxiation` (188) and `131 tail smash` (276) while each round's fix
holds for its own cause; melee DPS keep breaking air tombs after she lands
(196); a healer in heal reach of a tank under 50% stops its stand walk
(197); the holder survives the first Cold: heal-range Cold runs, HoTs
before the grip, externals through the Cold and the first landing, its
button saved for the Cold (209); five healers at 25H (220, 244); healer
carriers heal to 5 stacks once 209 is measured (211, waiting); last phase:
normal carriers cast to 2 Instability (lane may tune 2-3), heroic ones
stay silent, a holy paladin's Divine Shield or a mage's Ice Block once,
every carrier free under her 8% (244); last-phase tomb spots 27 yd (lane
may tune 26-31), raid healers hide behind B's tombs too (245); tank
buttons from 3 Buffet stacks (lane may tune 3-5), externals at 5, no taunt
from a tomb (246); last-phase melee chilled or hiding wear the newest tomb
to its floor (248); a rogue at its Chilled stop casts Cloak of Shadows
when ready and keeps attacking (249); 83, 211, 141, 171, 197 and 209
numbers lane-tunable (250); heal-range Cold nodes and healer carriers'
nodes on S's side only (254); 25H Tail Smash hits fixed without asking
(265); the ground's free tank on her front flank, auto attack off (293);
the last phase's free tank waits at F between swaps, walks to T for each
(298); air tombs worn below 20%, DoTs and area damage closer than 25
points over the floor (both lane may tune), DPS personal burst saved for
air tombs (299); asphyxiating prisoners healed where healers reach them
(300); Ice Tomb health as the server has it (301); one raid healer bot
inside each asphyxiating prisoner's block, about 1.5 yd from the centre,
watching healer Frost Bomb deaths (313); the last phase's free tank hides
from 1 Buffet stack behind the newest tomb at A or B, waiting 12 yd off
its beacon (326), takes her back at ≤ 2 stacks (327), waits at F
otherwise, at about 305°/18 once most graded pulls show it at its tomb
over 5 s after landing (328); she is held at L facing east with the raid
on the balcony at her north flank, every stand mirrored (334, replacing
120 and 124); the test starts on the balcony (335); air tombs as a
triangle of pairs (336, replacing 117); the Cold run kept (337); warlocks
leave Icy Grip by Demonic Circle (338); heroic Unchained nodes re-picked
for the new stands (339); last-phase spots mirrored (340); after one
Sindragosa window the loop stops again (340). Done call: not done;
baseline f6aff54e5, 0 clean of 60 on 6bfeb8f2b.

**Open questions**: 1 (r22 `free out` back-out) and 2 (heroic healer
carrier nodes), Round 24.

## Round 24 (the rework 334-340; w194 on 6bfeb8f2b, w198 on 9aed8c1b4)

**Read:** decisions 334-340; w194 25N job 1 and 25H job 2 (6bfeb8f2b, 30
pulls each, 60 raids at once) with every pull's `--guide`, `--cold`
(`free out` runs), `--hits` (ground Cleave and Frost Breath on block
healers) and `sg.hide` `wait` spans; w198 25N job 13 and 25H job 14
(9aed8c1b4, an upstream merge check beside 90-120 raids at once, 27 valid
25H pulls) for deaths only, not judged against w194.

**Deaths a pull** (6bfeb8f2b): 25N Frost Aura 10.8, her melee 6.7, Cleave
4.7, Asphyxiation 0.9; 25H Frost Aura 11.8, her melee 8.4, Cleave 3.9,
Asphyxiation 1.7, Frost Breath 2.4. 9aed8c1b4: 25N 8.9, 7.9, 5.0; 25H
11.6, 8.3, 3.5.

**Verdict on r23** (by mechanic): 326 holds (`326 free hide` 0 fails of
39 graded, 54 of 54 before; no free tank tombed on 84 waits). 327 `swap
stacks` 27 of 52 (44, target under 44) met; `swap rhythm` 24 of 50 (36 of
53, target under 15) better, short. Tomb cover: `buffet cover` 16 of 32
(39 of 54, target under 20) met, but 25N last-phase Asphyxiation 340
ticks (72; trigger 150) and `tomb pace` 12 (5; trigger 10): back-out
applied. 328: 23 of 47 fail, not most: the wait stays at F.

**Verdict on r22** (first window since 0a51a109f): `free out` failed by
its own back-out: five last-phase free tanks hit there (631_17, 19, 28,
35, 48), tank Cold hits in 8 pulls (trigger 6). Root cause: the spot,
45°/27 off her as she stood 12-21 yd north of L, lay off the floor and
fell back to the balcony edge 19-24 yd off her (e.g. at (4450.3, 2499.0)
with her at (4431.2, 2484.6)). The rework moves it to 225°/27 on the
interior floor, so it is kept (question 1). Blocks: about ten block
healers killed by Cleave or Frost Breath, most on the walk back to S:
back-out triggered, but at L every air pair lies on S's side. Rear tombs
under her body: moot, H is gone.

**Built** (decisions authorize the moves over 5 yd):

- 334: `ICC_SG_HOLD`, the drag spot and `sg.drag` removed; the anchor
  resets to L at takeoff; in the air the holder takes T and the free tank
  F once tombs are let go; on the ground the holder always takes T. Every
  polar constant mirrored (`SindragosaCommon.h`), `COLD_RANGE` and
  `TAIL_KEEP` moved there; `TowardTail` turns a floor-checked stand and
  the free tank's Cold run toward her tail on either side.
- 336: `ICC_SG_BEACON_SPOTS_25` (three pairs) and `_10` (P1); 25N's five
  leave one spot empty (the lane's pick).
- 338: a warlock parked on S with no circle 28.5-36 yd off her latched
  spot (`CIRCLE_KEEP` = the Cold's 29.5 less a yard of parking,
  `CIRCLE_USE` 36) summons one (48018), fly-in included; its Cold run is
  `circle` when the circle lies over 26 yd off her, within 40 yd of it and
  clear of beacons and tombs; once gripped within 29.5 yd it teleports
  (48020, `ACTION_EMERGENCY` + 6.5, cutting a cast). `sg.circle` per
  warlock.
- 339, 340: no code; the grid rules and A, B read the mirrored stands.
- Leftover: `FloorSpot` rejects a floor over 1.5 yd off L's height, so no
  stand or free tank wait lands on the z 199.5 step.
- Tomb cover back-out: `TOMB_COVER_MARGIN_PCT` 20 to 10,
  `TOMB_COVER_MS` 14000 to 8000.
- Review: a warlock summons only standing 28.5-36 yd off her latched
  spot (an edge-bent S inside 28.5 re-summoned every GCD); `338 circle`
  skips a warlock holding Unchained Magic or Instability through the
  Cold, which the code sends on an escape instead.

**Navprobe before the merge** (z 203.38; T, S and the DC tank point
already probed): Tout (4419.19, 2457.57) and its turns (4426.18,
2458.49), (4412.20, 2458.49), (4432.69, 2461.19), (4405.69, 2461.19); M
(4435.75, 2488.39); F (4406.46, 2471.84); escapes (4447.38, 2494.83),
(4442.94, 2504.50); A (4439.87, 2467.21), hide (4442.94, 2464.64); B
(4442.13, 2500.63), hide (4445.40, 2502.92); free out (4400.10,
2465.48), turned (4395.81, 2471.07), (4393.11, 2477.58); air pairs
(4426.0, 2479.57), (4426.0, 2482.57), (4438.0, 2487.57), (4438.0,
2490.57), (4438.0, 2471.57), (4438.0, 2474.57); 328's wait if moved
(4429.51, 2469.83).

**Reader.** `--guide`: `334 hold` replaces `far side` (her within 3 yd of
L facing within 45° of east, 5-15 s after the pull and each landing);
`336 tomb pairs` (pairs within 5 yd, at most one alone, groups 10 yd
apart); `338 circle` (each warlock ready at the pull, each grip ported);
`293 free flank` and `245 tomb spots` read the raid's side as x above
hers; `245 B healers` 35° against 320°; `tomb pace` covered slack 20;
air tombs rule names the pair hit. Tests.

**Code, shared code:** Sindragosa `Common`, `Walks`, `Targets`, `State`,
`Tick`, `Triggers`, `Actions`, `Definition`; none shared.

**Next window should show:** `334 hold` passing; `336 tomb pairs`
passing (one 25N beacon alone); `338 circle` passing where a warlock is
gripped; no free tank hit at `free out`; last-phase 25N Asphyxiation
under 150 ticks and `tomb pace` 10 or fewer; `245 tomb spots` on the
raid's side; `front hits` (40) and `131 tail smash` (31) no worse; no
block healer killed by Cleave or Frost Breath on the ground; no death at
z 199.5 or below the floor.

**Questions.**

1. r22's `free out` back-out fired on the far side. Keep the free tank's
   Cold run at 225°/27 on the new layout? Recommendation: keep it one
   window and back it out on any free tank hit there.
2. At L the grid gives heroic healer carriers one S-side node within 38
   yd of T (none in the last phase); the others sit 58-64 yd off it.
   Recommendation: no rule change before the window; read `--unchained`
   healer node distances against 25H holder deaths while healers carry.
