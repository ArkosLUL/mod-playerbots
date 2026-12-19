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
after the pull (32-37 s after touchdown), skipping holders of her Tank
Marker 71038 (her melee in the last 30 s), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull (16-20 s after touchdown), then every 22-27 s, 1
s cast, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands; a holder within 5 yd of her makes her facing noise.
Cleave chains 10 yd off her victim through her front; Frost Breath is a
24° cone (10N 75°), 60 yd, plus anyone within 2 yd of her centre.
25H Frost Bomb hits 150-200k, prisoners too; 25H runs under the 30% zone
buff (205).

**Her chase.** She stops 20.75 yd off a still victim; one moving as she
chases, or 20.75-21.6 yd off as she re-paths, pulls her to contact (the
holder waits, `sg.stand` `hold`); a far new holder pulls her 16-31 yd.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17, F
45°/18 (the free tank between swaps, 293 and 298; at H (4438.73, 2497.30),
13.8 yd off T; its walk to B passes 2 yd from her), S 270°/30,
Tout 0°/27, free out 45°/27 (r22, 60° or 75° for the floor), escapes
270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28 (245; at H A (4443.36,
2463.89), B (4409.94, 2461.63)); last-phase beacons alternate, A first.
Heal-range escape on the probed Unchained grid, S's side only (29.5-36 yd
off her, 25-32 off Tout, 45° off her breath line), heroic healer carriers'
nodes too. Air: stage (4453.0, 2484.57), tomb columns x
4426 and 4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07),
(4432.5, 2491.07)); stage detours path-checked. Floor z 203.4 (a lower
step at (4437.1, 2445.2) z 199.5); her snapshot z up to 3.4 yd over it.

**Status on 7a2e2c5b5** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 14%, 20%; 25H 16%, 27%.
- B: 25N 19%, 22%; 25H 18%, 25%.
- C: 25N 8.8%, 19%; 25H 17%, 24%.

**Open failures**, ranked by `--guide` fails of 60 pulls (r21 reader):

1. `asphyxiation` 60/60, `299 air wear` 60, `spare tombs` 47;
   Asphyxiation killing blows per air-phase prisoner 0.12 at 25H, 0.07 at
   25N (r21 back-outs, r22).
2. Last phase, its swaps stalled (question 1): `buffet peak` 51/55, `swap
   stacks` 44/55 (worst a median 8-10 stacks 25N, 4.5-8 25H), `healer
   hide` 34/55, `last covers` 32, `245 tomb spots` 28, `245 B healers`
   8/51, `244 unchained last` 8, `chilled last` 6, `246 breath buttons`
   6/49; three more at 5.
3. `front hits` 42 (45): on the ground the H prisoner (8 of 9 hits within
   2.5 yd of her centre) and the x 4439 middle one (302, deferred).
4. `300 prisoner heals` 41 (25), most missing 1-2 in reach; `313 block
   heals` 3/60.
5. `131 tail smash` 21 (waived, 276); `melee flank` 11 (23).
6. Colds: `cold hits` 19 (12; 11 the last-phase free tank, r22), `cold
   aura` 7, `cold drift` 6, `cold healers` 4, `cold cover` 3.
7. `tank heal` 13; 25H `249 cloak` 15 (9), `backlash` 10, `grip hots` 6,
   `tomb victim` 5.

**Fixes in place** (verdicts on 7a2e2c5b5)

- r1-r10 hold or pass (user answers below): 120, 117, 85, 114, 118, 83,
  84; the r2 holder (wait, T 18, latch, drag spot), pets off a floored
  tomb; r3 tank stance, 141 and its cast cut; r4 142, raycast hide spots,
  heroic crowded cast cut; r5 149; r6 171, 172; r7 no opener target for
  DPS, heroic stage walk clear of Instability; r8 196; r9 197; r10 219,
  209, re-pick and wait fix, tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T; r14 floor height check, edge spots; r15/r16 stage
  detour, path-checked: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner (0.12).
- r16 ground free tank at F (293), last-phase free tank behind B's tombs
  only (292); r18 last-phase free tank at F between swaps (298): pass, but
  together they leave the free tank no reset (question 1).
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; 25H `backlash`
  10, back-out over 13.
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299): holds, 1 held tomb broken before
  the 3rd blast, `299 cooldowns` 59/60. Back-outs: floor up toward 20%
  (25%) on over 2 such breaks in a window; margin up toward 25 if DoTs
  overshoot.
- r18 asphyxiating prisoner heals first (300); r20 block heals (313):
  work, `313 block heals` 57/60. Off if 25H healer Frost Bomb deaths pass
  0.3 a pull (0.17).
- r19 kept tombs, r20 `KEPT_TOMB_MARGIN_PCT` 5 (15%, 10-man 20%): hold,
  `kept tombs` 58/60 (iccn24's, at its floor, broke before the blast, no
  25N death; icch19's prisoner died to the blast); 25H Frost Bomb 0.53.
  Back-out: margin toward 10 on a 25H bomb death behind a worn kept tomb
  or 25H Frost Bomb past about 1.0 a pull.
- r21 last-phase beacons alternate (bug): works, `last beacons` 55/55
  (37), yet `swap stacks` unchanged (question 1).
- r22 (to judge): ground blocks on every side again, over `BODY_KEEP` 4.5
  yd and 40° off her line; melee rear tombs under her body again (both
  r21 back-outs); a free tank over 4.5 yd off her (Tank Marker, or a
  grip jump its stand action cut short) runs the Cold to `free out`
  (bug). Back-outs: blocks S's side only on over 3 block healer Cleave
  or Frost Breath deaths in 60 pulls; rear 4.5 yd back on
  over 10 ground hits on melee within 2.5 yd of her centre unless H
  prisoner deaths after touchdown fall under 25 (35); `free out` off on a
  Cold or Frost Breath hit on a free tank there, or tank Cold hits in 6
  or more pulls (11).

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
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved;
  backing it out at 25H (r17): longer pulls, not more per prisoner.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- Backing every air tomb out to 20% (r19): only kept tombs broke, and the
  10% floor halved Asphyxiation deaths.
- Kept margin straight to 0 (r20): at 10 the lowest was 6%, 0 broke.
- Ground block heals air-only (r20) or S's side only (r21): far-side
  north row prisoners died 84 times in 60 pulls (33).
- Melee off tombs within 4.5 yd of her centre (r21): the H prisoner died
  after touchdown 35 times (16).
- The H spot moved west off her body (r22): the 25N beacon pick drops it.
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
clean of 60 on 7a2e2c5b5.

**Open questions**

1. The last phase's free tank has no Buffet reset: at F (298) it stacks
   in her sight, and it may hide only behind B's tombs (292), reaching
   one 14-15 s after it lands, as the tomb dies. So after the first swap
   the holder keeps her about 50 s (25N) and dies, beacons alternating
   or not (r21). Options: (a) on a B beacon the free tank walks toward
   B's hide, waits 12 yd off the beacon and steps in as the tomb lands,
   back to F after its reset; (b) it may hide behind A's tombs too
   (undoes 292); (c) it swaps at up to 3 stacks once the holder passes 5
   (the video's every 3-5). Recommend (a).

## Round 22 (build 7a2e2c5b5, first window)

**Read:** the 25N job 1 and 25H job 2 window reports (round 21's first
pulls); `--guide --last --tanks --air` and `--hits --tail --cold` on all
60 pulls; abed8d895's 60 `--air --hits` for comparison; air prisoners'
deaths by spot, ground front hits by range from her centre, tank Cold
hits and the free tank's runs (iccn5, iccn20 tracks); kept tomb breaks
(iccn24, icch19); the core's `spell_sindragosa_icy_grip`.

**Deaths a pull** (25N; 25H): Frost Aura 10.1; 13.2, her melee 6.5; 7.7,
Cleave 4.3; 3.4, Frost Breath 3.6; 2.2, Chilled 2.7; 1.1, Backlash 1.2;
0.3, Asphyxiation 1.0; 2.0, Tail Smash 0.57; 0.03, Ice Tomb 0.4; 0.37,
Blistering Cold 0.4; 0.2, 25H Frost Bomb 0.53.

**Verdict on r21.** Beacons alternate in every last phase (`last
beacons` 55/55, 37), but `swap stacks` still fails 44/55: worst medians
25N A 10, B 8, C 9, 25H A 7, B 4.5, C 8 (9 and 6); iccn21 ABABABA still
held 49, 38 and 41 s, peaks 10, 8, 8. Question 1 stands. The ground
block back-out fired: Asphyxiation killing blows per air-phase prisoner
0.068 at 25N (31/455; 0.033, back-out 0.06) and 0.117 at 25H (59/504;
0.098, under 0.15). The north row (spots 2, 4, y 2497.57, the far side)
lost 84 prisoners in 60 pulls (33), 25N spot 4 alone 17 (3); 25N A lost
33 prisoners, B and C 11 each. No ground block healer was hit (4 hits, 3
deaths). Backed out to every side. The rear tomb 4.5 yd keep cleared the
melee clusters (front hits within 2.5 yd of her centre 9 in 8 pulls, 18
in 10; one on melee, icch14 Ichoaw at M), but the H prisoner under her
body, left to ranged, died after touchdown 35 times (16), and 8 of those
9 hits were it, after 12-14 Asphyxiation ticks: back-out fired, removed.

**Why free tanks die to the last phase's first Cold.** Icy Grip skips a
holder of her Tank Marker 71038 (her melee in the last 30 s). The free
tank, holder until the opening swap, keeps it at the first Cold (35-42 s
in), so it stays at F (45°/18) and runs to the nearest escape (270°/30)
across her front: iccn5 Icnfaa left (4450.2, 2497.3) at 6:41.75, passed
8.6 yd from her and stood 20.5 yd out as the Cold landed, dead at 6:46.
Tank Cold hits in 11 pulls (iccn6, 1, 5, 14, 20, 7, 9, 4, 13, 22,
icch24); iccn20 Icnuab 6:21 the pull's first death. Only 6 had the
marker at the grip. The other 5 (Icnhaa, Icnuab, Ichzaa, Icngab, Icnjaa)
cast the grip's jump 70122, then `icc sindragosa stand` fired 50-210 ms
later and stopped it 1-4 yd in: all 11 stood 14-18 yd off her on F's
bearing as the Cold began (review).

**Built.**

- Bug: a free tank over `BODY_KEEP` 4.5 yd off her as the Cold starts
  (a gripped one has landed on her by then) runs it straight out on
  F's bearing to 27 yd (`free out`), turning 15° then 30° off her breath
  line for the floor (`FREE_OUT_TURNS`). Navprobe with her at H:
  (4445.09, 2503.66), (4439.50, 2507.95), (4432.99, 2510.65); the spot
  moves with her (x 4426-4437).
- Back-out (313): ground blocks open on every side again, over
  `BODY_KEEP` 4.5 yd and 40° off her line.
- Back-out (196): a melee rear tomb may lie under her body again.

**Other failures read, not fixed.** `300 prisoner heals` 41 (25): one or
two prisoners in reach missed, with more asphyxiating; `245 tomb spots`
28: last-phase tombs landing after she ran in a collapse; 25H tanks dead
2:18-2:30 after the 2nd Cold (icch8's warrior holder at 12-16 Chilled
stacks, buttons spent), not root-caused; `299 air wear` stays out of the
raid's damage (Known gaps).

**Reader.** `313 block heals` grades ground blocks on every side again
(over 4.5 yd, 40° off her facing); `rear tombs` grades every back-half
tomb; `sg.cold` `free out`. Tests.

**Code, shared code:** Sindragosa `Common`, `Walks`, `Tick`; none shared.

**Next window should show:** no last-phase free tank Cold hit (11
pulls), `--cold` `free out` runs at its spot; Asphyxiation back to about
0.03 (25N) and 0.10 (25H) killing blows per air-phase prisoner, north row
and H prisoners dying less (84, 35); no ground block healer hit; melee
within 2.5 yd of her centre under 10 ground hits; `last beacons`, `rear
tombs` and `313 block heals` still passing.
