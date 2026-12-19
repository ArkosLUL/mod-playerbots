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

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%,
then the last phase (Mystic Buffet, beacons every 18-22 s). Air: she flies
to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons, bombs
four times from the far station (blast 5.5 s after each marker, tombs block
sight) and lands at L 5.5 s after the 4th; air damage only as she rises,
beacons and lands. Ice Tombs (652,626 at 25, 301) land about 17 s before
the 3rd blast; the 4th marker drops 0.5 s after it, the release about 6 s
later. Asphyxiation (8% a s) starts 1.4 s before the release and strips
69700 (99% frost cut, untargetable): the prisoner is healable, in sight
only within about 2 yd of its block's centre. At touchdown she faces the
holder on the drag spot and stops at x 4426-4431: the x 4426 column and
the H tomb lie behind her, the x 4439 column 45-59° off, its middle
(4439.0, 2484.57) on her breath line. Blistering Cold: Icy Grip 33.5 s
after the pull (32-37 s after touchdown), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull (16-20 s after touchdown), then every 22-27 s, 1
s cast, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands; a holder within 5 yd of her makes her facing noise.
Cleave chains 10 yd off her victim through her front; Frost Breath is a
24° cone (10N 75°), 60 yd, plus anyone within 2 yd of her centre.
What kills: Frost Aura once the holder or healers fall, her melee,
Asphyxiation, Cleave and Frost Breath on the raid, Frost Aura on Buffet
stacks; 25H Backlash and Frost Bomb (150-200k, prisoners too). 25H runs
under the 30% zone buff (205).

**Her chase.** She stops 20.75 yd off a still victim; one moving while she
chase-moves, or 20.75-21.6 yd off as she re-paths, pulls her to contact
(the holder waits, `sg.stand` `hold`); a far new holder pulls her 16-31 yd.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17, F
45°/18 (the free tank between swaps, 293 and 298; at H (4438.73, 2497.30),
13.8 yd off T; its walk to B passes 2 yd from her), S 270°/30,
Tout 0°/27, escapes 270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28 (245; at
H A (4443.36, 2463.89), B (4409.94, 2461.63)); last-phase beacons alternate,
A first (r21). Heal-range escape on the probed Unchained grid, S's side
only (29.5-36 yd off her, 25-32 off Tout, 45° off her breath line), heroic
healer carriers' nodes too. Air: stage (4453.0, 2484.57), tomb columns x
4426 and 4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07),
(4432.5, 2491.07)); stage detours path-checked. Floor z 203.4 (a lower
step at (4437.1, 2445.2) z 199.5); her snapshot z up to 3.4 yd over it.

**Status on abed8d895** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 12%, 22%; 25H 15%, 25%.
- B: 25N 12%, 20%; 25H 20%, 25%.
- C: 25N 13%, 18%; 25H 20%, 21%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r21
reader):

1. `asphyxiation` 60/60, `299 air wear` 60, `spare tombs` 53;
   Asphyxiation killing blows per air-phase prisoner about 0.10 at 25H,
   0.03 at 25N.
2. Last phase, its swaps stalled (r21, question 1): `buffet peak` 50/55,
   `swap stacks` 44/55 (worst a median 9 stacks 25N, 6 25H), `last
   beacons` 37/55, `healer hide` 36/53, `last covers` 25/53, `245 tomb
   spots` 24/53, `245 B healers` 10/44, `tomb pace` 9/52, `244 purge`
   8/51, `chilled last` 6, `244 unchained last` 6, `248 melee wear` 5.
3. `front hits` 45 (31): 296 of 380 hits in the last phase; on the ground
   18 within 2.5 yd of her centre (r21) and the x 4439 middle prisoner
   (302, deferred).
4. `300 prisoner heals` 25/60; `313 block heals` 4/59.
5. `melee flank` 23 (7; not root-caused); `131 tail smash` 21 (waived,
   276).
6. `tank heal` 15/56.
7. Colds: `cold hits` 12, `cold healers` 12, `cold drift` 11, `cold aura` 7.
8. 25H `backlash` 12, `249 cloak` 9, `tomb victim` 6, `grip hots` 5,
   `heroism` 3.

**Fixes in place** (verdicts on abed8d895)

- r1-r10 hold or pass: far side (120), air tombs (117), heal split (85),
  Nitro (114), spare AM (118), Instability hold (83, 84); the r2 holder
  (wait, T 18, latch, drag spot), pets off a floored tomb; r3 tank stance,
  heroic grip stop (141) and its cast cut; r4 bomb hide spread (142),
  raycast hide spots, heroic crowded cast cut; r5 carriers' node into the
  air (149); r6 spare tombs (171), fly-in HoTs (172); r7 no opener target
  for DPS, heroic stage walk clear of Instability; r8 rear tombs (196); r9
  healers stop for a falling tank (197); r10 219, 209, re-pick and wait
  fix, tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T; r14 floor height check, edge spots; r15/r16 stage
  detour, path-checked: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner (about 0.10).
- r16 ground free tank at F (293), last-phase free tank behind B's tombs
  only (292); r18 last-phase free tank at F between swaps (298): pass, but
  together they leave the free tank no reset (question 1).
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; 25H `backlash`
  12, back-out over 13.
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299): holds, `299 cooldowns` 60/60.
  Back-outs: floor up toward 20% (25%) on over 2 held air tombs broken
  before the 3rd blast in a window; margin up toward 25 if DoTs overshoot.
- r18 asphyxiating prisoner heals first (300); r20 block heals (313):
  work, 279 of 283 windows met, Asphyxiation 0.29 to 0.10 (25H) and 0.20
  to 0.03 (25N). Off if 25H healer Frost Bomb deaths pass 0.3 a pull
  (0.07).
- r19 kept tombs, r20 `KEPT_TOMB_MARGIN_PCT` 5 (15%, 10-man 20%): hold,
  `kept tombs` 60/60, the lowest 2-5%; 25H Frost Bomb 0.57 a pull.
  Back-out: margin back toward 10 if a kept tomb breaks before the 4th
  blast or 25H Frost Bomb deaths pass about 1.0 a pull.
- r21 (to judge): last-phase beacons alternate, A first (bug); ground block
  heals only on S's side over `BODY_KEEP` 4.5 yd from her centre (313's
  ground back-out fired, narrowed); melee rear tombs over 4.5 yd from her
  centre (196). Back-outs: ground blocks back to every side, keeping 4.5
  yd, if Asphyxiation passes about 0.15 (25H) or 0.06 (25N) killing blows
  per air-phase prisoner; rear tombs' 4.5 yd off if `rear tombs` fails
  more than 2 of 58 graded pulls or post-landing Asphyxiation deaths rise.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony (x 4450): S lands on its edge.
- Re-dragging her south in the last phase: the holder's walk round her
  sweeps breath and tail over the raid.
- A `sg.tombhp` probe: snapshots carry tomb health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all pile
  onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. Skipping nodes whose walk
  crosses the Tail Smash zone: every one from S does. A west heal-range
  node (r11): Cleave killed its walk back. `COLD_HEAL_OUT` 34 (r12). A 2 yd
  floor height check (r14): her z sits 3.4 yd over H's floor.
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
- Ground block heals air-only (r20's back-out, r21): every hit healer
  stood on her far side or walked through her body; S's side keeps them.
- A higher last-phase tomb floor so B hides last (r21): the free tank
  still arrives 14-15 s after landing; tomb damage is untraced.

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
the first landing, its button saved for the Cold (209); five healers at 25H
(220, 244); healer carriers heal to 5 stacks once 209 is measured (211,
waiting); last phase: normal carriers cast to 2 Instability (lane may tune
2-3), heroic ones stay silent, a holy paladin's Divine Shield or a mage's
Ice Block once, every carrier free under her 8% (244); last-phase tomb
spots 27 yd (lane may tune 26-31), raid healers hide behind B's tombs too
(245); tank buttons from 3 Buffet stacks (lane may tune 3-5), externals at
5, no taunt from a tomb (246); last-phase melee chilled or hiding wear the
newest tomb to its floor (248); a rogue at its Chilled stop casts Cloak of
Shadows when ready and keeps attacking (249); 83, 211, 117, 141, 171, 197
and 209 numbers lane-tunable (250); heal-range Cold nodes and healer
carriers' nodes on S's side only (254); 25H Tail Smash hits fixed without
asking (265); the last phase's free tank hides behind B's tombs only (292);
the ground's free tank on her front flank, auto attack off (293); the last
phase's free tank waits at F between swaps, walks to T for each (298); air
tombs worn below 20%, DoTs and area damage closer than 25 points over the
floor (both lane may tune), DPS personal burst saved for air tombs (299);
asphyxiating prisoners healed where healers reach them (300); Ice Tomb
health as the server has it (301); ranged breaking the x 4439 middle tomb
first after touchdown deferred (302); one raid healer bot inside each
asphyxiating prisoner's block, about 1.5 yd from the centre, watching
healer Frost Bomb deaths (313). Done call: not done; baseline f6aff54e5, 0
clean of 60 on abed8d895.

**Open questions**

1. The last phase's free tank has no Buffet reset: at F (298) it stacks
   in her sight, and it may hide only behind B's tombs (292), reaching
   one 14-15 s after it lands, as the tomb dies. So after the first swap
   the holder keeps her about 50 s (25N) and dies. Options: (a) on a B
   beacon the free tank walks toward B's hide, waits 12 yd off the beacon
   and steps in as the tomb lands, back to F after its reset; (b) it may
   hide behind A's tombs too (undoes 292); (c) it swaps at up to 3 stacks
   once the holder passes 5 (the video's every 3-5). Recommend (a).

## Round 21 (build abed8d895, first window)

**Read:** the 25N job 1 and 25H job 2 window reports (round 20's first
pulls); `--guide` on all 60 pulls on the r20 and r21 readers; `--air`
prisoner ticks and deaths per composition; `--last`, `--tanks` and
`--hits` on all 60; last-phase tomb landings, lifetimes, holds and deaths
per pull; ground front hits by range from her centre; the ground block
healers hit (icch16, iccn26, iccn11, iccn5).

**Deaths a pull** (25N; 25H): Frost Aura 10.8; 12.9, her melee 6.9; 8.7,
Frost Breath 4.7; 2.2, Cleave 4.0; 3.4, Chilled 2.2; 1.3, Backlash 1.2;
0.23, Ice Tomb 0.57; 0.37, Asphyxiation 0.5; 1.6, 25H Frost Bomb 0.57.

**Verdict on r20.** Block heals (313) work in A, B and C: 279 of 283
windows met (47 of 292), `313 block heals` 55/59. Asphyxiation killing
blows per air-phase prisoner fell from 0.29 to about 0.10 at 25H (48/490)
and from 0.20 to 0.03 at 25N (15/455), ticks per prisoner 7.7 to 7.0 (25H)
and 7.7 to 7.9 (25N, healed through). Air prisoners dead of anything: 25H
A 0.15, B 0.26, C 0.15; 25N A 0.08, B 0.07, C 0.05. Kept margin 5: `kept
tombs` 60/60, the lowest 2-5% in a few pulls; 25H Frost Bomb 0.33 to 0.57
a pull, healer bomb deaths 2 in 30 25H pulls, both under their back-outs.
25H kept-tomb prisoners without a block healer took 5.0 ticks (under 7.5).
Medians fell to 25H 21-25% (29-41%) and 25N 18-22% (21-22%). The ground
back-out fired, 4 hits and 3 deaths: icch16 Ichqba Cleave 1:43 walking
back to S from a far-side block at (4440, 2498) across her front; iccn26
Icobae Cleave 3:33 after a block; iccn11 Icnlaf Frost Breath 5:16 walking
between blocks through her centre (0.8 yd); iccn5 Icnfaf breath 1:38
after a block. All on her far side or through her body: narrowed, not
air-only.

**Why the last phase wipes.** After the opening swap (about +5 s) the new
holder keeps her a median of about 50 s at 25N, peaking at 7-12 Buffet
stacks, and dies 45-80 s in, the first tank death in most 25N pulls; at
25H the holder dies at 3-4 stacks 22-30 s in, to Frost Breath 73064. The
free tank stacks as fast at F and resets only behind a B tomb (292).
Beacons took B only while a tomb sat within 6 yd of A; A's tomb dies
14-18 s after landing and her drift moves A, so 68 of 176 later beacons
repeated a spot (iccn17 AAAAA; icch18, 22, 26, 28 AAAA). Where beacons
alternated (iccn28 ABABABA) the holder still held 53 s: the free tank
walks about 45 yd from F to B's hide past her centre, waits out Tail
Smash, and arrives 14-15 s after the B tomb lands, as it dies (15-18 s;
under its 20% floor after 6-12 s, untraced damage, so the overshoot is
unproven). Question 1.

**Why ground front hits rose (45 pulls, from 31).** 296 of 380 hits fell
in the last phase, after holder deaths. Of 84 ground hits, 18 in 10 pulls
fell within 2.5 yd of her centre, where the core's cone check passes any
bearing (`IsWithinBoundaryRadius`, 2 yd): melee on the H rear tomb under
her (iccn13 5:19, five melee at 0 yd; iccn19 3:27, the H prisoner and
melee). Most others hit the x 4439 middle prisoner (302).

**Built.**

- Bug: last-phase beacons alternate (`lastBeaconSpot`): the first to A,
  each later one to the spot the last did not take unless a tomb within 6
  yd fouls it and not the other. 292's free tank and 245's raid healers
  get a B tomb every other beacon.
- Retune (313, distance): a ground block opens only on S's side
  (`OnRangedSide`, 45° off T) and over `BODY_KEEP` 4.5 yd from her centre,
  besides 40° off her line; the air unchanged.
- Retune (196, distance): a melee rear tomb lies over 4.5 yd from her
  centre.

**Other failures read, not fixed.** `melee flank` 7 to 23 not
root-caused; `healer hide` 36 and `last covers` 25 follow the swap stall.

**Reader.** `swap stacks` grades every last-phase hold: no holder over 5
stacks while another tank lives (it read stacks at each handover, which a
stall never reaches); baseline 44/55. `last beacons` grades alternation
too, A first (37/55). `313 block heals` counts ground prisoners only where
a block opens; `rear tombs` only tombs over 4.5 yd from her. `--last`
adds tombs by spot with how long each stood, and holds with peak stacks.
Tests.

**Code, shared code:** Sindragosa `State`, `Beacons`, `Common`, `Walks`,
`Tick`; none shared.

**Next window should show:** `last beacons` alternating in every last
phase; more `292 free hide` and `245 B healers` graded; `swap stacks`
worst under a median 9 (25N) and 6 (25H); no ground block healer hit by
Cleave or Frost Breath; no ground front hit within 2.5 yd of her centre;
`313 block heals` still passing; Asphyxiation at most about 0.10 (25H)
and 0.03 (25N) killing blows per air-phase prisoner.

