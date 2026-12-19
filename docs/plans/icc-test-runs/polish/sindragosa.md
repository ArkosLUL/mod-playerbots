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
Cold: Icy Grip (33.5 s after the pull, 32-37 s after she touches down)
pulls everyone onto her (a forced Icy Grip jump 70122 cast on her), then a
5 s cast, 25 yd. Tail Smash 20 s after the pull, 16-20 s after she touches
down, then every 22-27 s: 1 s cast, 20 yd round a point 20 yd behind her;
one due during the Cold cast fires as it lands. A holder within 5 yd of her
makes her facing noise (0°/180° flips at 0 yd), swinging a Tail Smash's
zone. Cleave chains 10 yd off her victim through her front half; Frost
Breath is a 24° cone (10N 75°), 60 yd. What kills raids: Frost Aura once the
holder or healers fall, her melee, Asphyxiation in air tombs still standing
after touchdown, Cleave and Frost Breath on the raid, Frost Aura on Mystic
Buffet stacks in the last phase; 25H Backlash and Frost Bomb (150-200k a hit
at 25H, also on a prisoner still in its tomb). 25H runs under the 30% zone
buff (205).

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

**Status on 6fb397d49** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 13%, 21%; 25H 24%, 32%.
- B: 25N 17%, 22%; 25H 19%, 41%.
- C: 25N 16%, 22%; 25H 19%, 29%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r20
reader):

1. `asphyxiation` 60/60, `299 air wear` 60 (the raid's damage short of
   the floors), `spare tombs` 53; Asphyxiation killing blows per air-phase
   prisoner 0.29 at 25H, 0.20 at 25N (r20 retunes the kept margin).
2. Last phase: `buffet peak` 42/49, `last covers` 26/47, `245 tomb spots`
   21/46, `healer hide` 21/46, `tomb pace` 13/41, `swap stacks` 10,
   `chilled last` 7, `248 melee wear` 7, `244 unchained last` 5, `244
   purge` 5, `245 B healers` 4. Not root-caused.
3. `300 prisoner heals` 40/42 graded; `313 block heals` (new, r20 builds
   it) 60/60, 47 of 292 raid healer windows met by chance.
4. `front hits` 31 (25N 13, 25H 18): on 2d1369fdf mostly within 6 s of a
   holder death; the x 4439 middle prisoner (302, deferred).
5. `131 tail smash` 25 (waived, 276).
6. `tank heal` 20/56.
7. Colds: `cold hits` 19, `cold drift` 13, `cold healers` 12, `cold aura` 8.
8. 25H `backlash` 12, `melee flank` 7, `249 cloak` 7, `grip hots` 6,
   `tomb victim` 6, `heroism` 3.

**Fixes in place** (verdicts on 6fb397d49)

- r1-r10 hold or pass: far side (120), air tombs (117), heal split (85),
  Nitro (114), spare AM (118), Instability hold (83, 84); the r2 holder
  (wait, T 18, latch, drag spot), pets off a floored tomb; r3 tank stance
  (`opening`), heroic grip stop (141) and its cast cut (`unchained grip`
  1); r4 bomb hide spread (142), raycast hide spots, heroic crowded cast
  cut; r5 carriers' node into the air (149); r6 spare tombs (171), fly-in
  HoTs (172); r7 no opener target for DPS, heroic stage walk clear of
  Instability; r8 rear tombs (196); r9 healers stop for a falling tank
  (197); r10 219, 209, re-pick and wait fix, tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T; r14 floor height check, edge spots: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner (0.29). r15/r16
  stage detour, path-checked: works.
- r16 ground free tank held off her at F (293): works; last-phase free
  tank behind B's tombs only (292): passes, few B tombs.
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; 25H `backlash`
  12, back-out over 13.
- r18 the last phase's free tank at F between swaps (298): works, `298
  last flank` 46/47 graded.
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299): holds, `299 cooldowns` 60/60.
  Back-outs: floor up toward 20% (25%) on over 2 held air tombs broken
  before the 3rd blast in a window (1); margin up toward 25 if DoTs
  overshoot.
- r18 an asphyxiating prisoner in sight heals first (300): healers in
  reach rarely heal (r20, 313).
- r19 kept tombs over the air floor, the last keep rank for one at it, the
  floored-tomb cast cut: works, `kept tombs` 60/60, 25H Frost Bomb 2.2 to
  0.33 a pull; but 25H Asphyxiation 0.20 to 0.29 a prisoner, so its
  back-out fired (r20).
- r20 `KEPT_TOMB_MARGIN_PCT` 10 to 5 (15%, 10-man 20%); block heals (313):
  to judge. Back-outs: margin back toward 10 if a kept tomb breaks before
  the 4th blast or 25H Frost Bomb deaths pass about 1.0 a pull; on toward
  0 if 25H kept-tomb prisoners without a block healer still average over
  7.5 ticks with none broken. Block heals: air only if ground block
  healers take Frost Breath or Cleave; off if 25H healer Frost Bomb deaths
  pass 0.3 a pull (0.07).

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony (x 4450): S lands on its edge.
- Re-dragging her south in the last phase: the holder's walk round her
  sweeps breath and tail over the raid.
- A `sg.tombhp` probe: snapshots carry tomb health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all pile
  onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem by the holder (r10): party-only, never dropped.
- Skipping nodes whose walk crosses the Tail Smash zone: every one from S
  does.
- A west heal-range node as fallback (r11): its walk back to S is what
  Cleave killed.
- `COLD_HEAL_OUT` back to 34 (r12): misses traced elsewhere.
- A 2 yd floor height check (r14): her z sits 3.4 yd over H's floor.
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved.
- Backing the blast hold out on 25H Asphyxiation 6.3 a pull (r17): longer
  pulls, not more per prisoner.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- Backing every air tomb out to 20% (r19): only kept tombs broke, and the
  10% floor halved Asphyxiation deaths.
- Kept margin straight to 0 (r20): at 10 the lowest was 6%, 0 broke.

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
to 36); five healers at 25H (220, 244); healer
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
touchdown deferred (302); once a prisoner asphyxiates, one raid healer bot
hides inside its block, about 1.5 yd from the centre, to heal it, watching
healer Frost Bomb deaths (313). Done call: not done; baseline f6aff54e5, 0
clean of 60 on 6fb397d49.

**Open questions:** none.

## Round 20 (build 6fb397d49, first window)

**Read:** the 25N job 1 and 25H job 2 window reports (round 19's first
pulls after the crash fix); `--guide` and `--air` on all 60 pulls and
`--air` on the 60 of 2d1369fdf; each air-phase prisoner's ticks and death
by its tomb's kind (kept, spare) on both builds; healers within 2 yd of a
prisoner and what they cast (icch5, iccn11); the new `313 block heals` on
all 60.

**Deaths a pull** (25N; 25H): Frost Aura 11.2; 11.8, her melee 6.4; 6.9,
Cleave 4.2; 2.6, Asphyxiation 3.7; 5.1, Frost Breath 2.2; 2.7, Chilled 1.5;
1.0, Backlash 0.9; 0.3, Ice Tomb 0.7; 0.2, Blistering Cold 0.5; 0.7, Frost
Bomb 0.1; 0.33.

**Verdict on r19.** Kept tombs work in A, B and C: `kept tombs` 60/60,
none broke before the 4th blast, 25H Frost Bomb 2.2 to 0.33 a pull (10
deaths, mostly bots at stand `none` at the 4th blast, some freed just
before). The lowest kept tomb was 6% in two pulls (icch11, icch15; target
8%). The floored-tomb cast cut runs without a crash on the guid lookup.
`299 cooldowns` 60/60. But Asphyxiation rose, counted alike on both
builds: killing blows per air-phase prisoner 25H 0.20 to 0.29 (97/492 to
151/524), 25N 0.14 to 0.20 (64/460 to 100/489); ticks per prisoner 6.3 to
7.7 and 7.0 to 7.7. Kept-tomb prisoners took it: 25H 6.8 to 8.8 ticks,
0.19 to 0.33 deaths (spare 5.8 to 6.7, 0.20 to 0.26); 25N 8.5 to 9.6
ticks (spare 6.0 to 6.5). Every composition rose: 25H ticks A 7.0 to 8.3,
B 6.4 to 7.3, C 5.3 to 7.4; 25N A 7.3 to 8.3, B 6.7 to 7.5, C 6.8 to 7.4.
Kept tombs at the 4th marker are often the healthiest (58% and up), so
their prisoners wait longest. The r19 back-out (toward 0 past 0.27 at 25H
with none broken) fired.

**Why `300 prisoner heals` fails (40/42 graded).** Healers in reach
rarely cast on the prisoner. icch5: tank healer Ichfac (`sg.healer` 1)
stood 1.7 yd from prisoner Ichfaw and never healed it, since a tank
healer skips a raid prisoner. iccn11: raid healer Icnlae passed 1.7 yd
from prisoner Icnlao on its stand walk to S and cast totems; the stand
walk (`ACTION_RAID` + 2) outranks the heal (`ACTION_MEDIUM_HEAL` + 7.5).

**Built.**

- Retune (171/299, lane-tunable): `KEPT_TOMB_MARGIN_PCT` 10 to 5, a kept
  floor of 15% (10-man 20%). Back-outs in State.
- Decision 313, block heals (`UpdateBlockHeal`, `WalkKind::Block`,
  `BlockPrisoner`; node `icc sindragosa block heal` at `ACTION_EMERGENCY`
  + 2, under the beacon walk): a raid healer bot in combat, untombed,
  unbeaconed, without Unchained Magic and not unchained-held takes one
  tomb whose prisoner, not itself, asphyxiates, one healer per tomb. It
  keeps that tomb while open, else takes the one DPS break last (prisoner
  other, healer, tank; healthiest; nearest). Its spot lies 1.5 yd behind
  the tomb's centre from the oldest live marker in the air, else from her
  (`HideSpot`, floor-checked). On the ground a tomb is open only 40° or
  more off her line to her victim (10N's 75° breath cone is 37.5° a side)
  or over 62 yd from her. A Cold run, a splash dodge, a bomb hide on
  another tomb and a Tail Smash dodge go first; it waits out a due Tail
  Smash it would walk into (review: the x 4426 column lies inside
  `TAIL_KEEP` after touchdown). Parked, its heal pick
  returns that prisoner first, under `AlmostFullHealth`, in reach and
  sight. The walk is `MOVEMENT_COMBAT` without an interrupt, so a holy
  priest's Hymn channel isn't cut. `TombInfo` records its prisoner's guid;
  `sg.hide` notes `block <tomb>`.

**Other failures read, not fixed.** Last phase, Colds, `tank heal` 20/56
and `front hits` not root-caused this round.

**Reader.** New `313 block heals`: in each stretch of 6 s or more with a
prisoner asphyxiating, every raid healer bot alive and free of beacon,
Unchained Magic, Instability and tomb as it starts, up to one per
asphyxiating prisoner, stands within 2 yd of one before it ends; healer
Frost Bomb deaths counted. Baseline on 6fb397d49: 25H fails 30/30, 24 of
120 raid healer windows met, 2 healer bomb deaths (0.07 a pull); 25N
fails 30/30, 23 of 172 met, none. `--air`
prisoner lines add the tomb's kind and health at the 4th marker, its
block healers and a death. `KEPT_MARGIN_PCT` 5. Tests.

**Code, shared code:** Sindragosa `State`, `Tick`, `Walks`, `Heals`,
`Targets`, `Triggers`, `Actions`, `Definition`; none shared.

**Next window should show:** `313 block heals` passing, healer Frost Bomb
deaths near 0; `300 prisoner heals` passing where graded; `kept tombs`
still 60/60; Asphyxiation under 0.29 (25H) and 0.20 (25N) killing blows
per air-phase prisoner, 25H kept-tomb prisoners under 8.8 ticks; no rise
in Frost Breath or Cleave hits on raid healers.
