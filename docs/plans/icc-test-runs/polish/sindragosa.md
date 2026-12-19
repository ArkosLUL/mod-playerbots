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
then the last phase (Mystic Buffet every 6 s on all in her sight, 8 s,
stacking; a beacon every 18-22 s, its tomb about 7 s later). Air: she flies to the beacon point (4476.0, 2484.4, 247.9), casts
2/5/2/6 beacons, bombs four times from the far station (blast 5.5 s after
each marker, tombs block sight) and lands at L 5.5 s after the 4th; air
damage only as she rises, beacons and lands. Ice Tombs (652,626 at 25,
301) land about 17 s before the 3rd blast; the 4th marker drops 0.5 s
after it, the release about 6 s later. Asphyxiation (8% a s; last phase
22.5 s after landing) strips 69700 (99% frost cut, untargetable): the
prisoner is healable, in sight only within about 2 yd of its block's
centre. At touchdown she faces the holder on the drag spot and stops at x
4426-4431: the x 4426 column and the H tomb lie behind her, the x 4439
column 45-59° off, its middle (4439.0, 2484.57) on her breath line.
Blistering Cold: Icy Grip 33.5 s after the pull (32-37 s after
touchdown), skipping holders of her Tank Marker 71038 (her melee in the
last 30 s), then a 5 s cast, 25 yd. Tail Smash 20 s after the pull (16-20
s after touchdown), then every 22-27 s, 1 s cast, 20 yd round a point 20
yd behind her; one due in the Cold cast fires as it lands; a holder within
5 yd of her makes her facing noise. Cleave chains 10 yd off her victim
through her front; Frost Breath is a 24° cone (10N 75°), 60 yd, plus
anyone within 2 yd of her centre. 25H Frost Bomb hits 150-200k, prisoners
too; 25H runs under the 30% zone buff (205).

**Her chase.** She stops 20.75 yd off a still victim; one moving as she
chases, or 20.75-21.6 yd off as she re-paths, pulls her to contact (the
holder waits, `sg.stand` `hold`); a far new holder pulls her 16-31 yd.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17, F
45°/18 (the free tank between swaps, 293 and 298; at H (4438.73, 2497.30),
13.8 yd off T), S 270°/30, Tout 0°/27, free out 45°/27 (r22, 60° or 75°
for the floor), escapes 270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28
(245; at H A (4443.36, 2463.89), B (4409.94, 2461.63)); last-phase beacons
alternate, A first. The free tank's beacon wait (326) lies 13 yd behind
the beacon's spot from her, else turned up to 120° (r23 navprobe); its
walk to A crosses her front and T.
Heal-range escape on the probed Unchained grid, S's side only (29.5-36 yd
off her, 25-32 off Tout, 45° off her breath line), heroic healer carriers'
nodes too. Air: stage (4453.0, 2484.57), tomb columns x 4426 and 4439 at
y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07), (4432.5,
2491.07)); stage detours path-checked. Floor z 203.4 (a lower step at
(4437.1, 2445.2) z 199.5); her snapshot z up to 3.4 yd over it.

**Status on 7a2e2c5b5** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 14%, 20%; 25H 16%, 27%.
- B: 25N 19%, 22%; 25H 18%, 25%.
- C: 25N 8.8%, 19%; 25H 17%, 24%.

**Open failures**, ranked by `--guide` fails of 60 pulls (r21 reader; r23
lines read on the same pulls):

1. `asphyxiation` 60/60, `299 air wear` 60, `spare tombs` 47;
   Asphyxiation killing blows per air-phase prisoner 0.12 at 25H, 0.07 at
   25N (r21 back-outs, r22).
2. Last phase, its swaps stalled (326-328, r23): `326 free hide` 54/54,
   `328 tomb arrival` 41/41, `buffet peak` 51/55, `swap stacks` 44/55 (worst a median
   8-10 stacks 25N, 4.5-8 25H), `buffet cover` 39/54, `swap rhythm`
   36/53, `healer hide` 34/55, `last covers` 32, `245 tomb spots` 28,
   `245 B healers` 8/51, `244 unchained last` 8, `chilled last` 6, `246
   breath buttons` 6/49; three more at 5.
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
- r16 ground free tank at F (293); r18 last-phase free tank at F between
  swaps (298): pass; r16's B-only hide (292) left it no reset (326).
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
  `kept tombs` 58/60; 25H Frost Bomb 0.53. Back-out: margin toward 10 on
  a 25H bomb death behind a worn kept tomb or 25H Frost Bomb past about
  1.0 a pull.
- r21 last-phase beacons alternate (bug): works, `last beacons` 55/55
  (37), yet `swap stacks` unchanged (326-328).
- r22 (to judge, 0a51a109f): ground blocks on every side again, over
  `BODY_KEEP` 4.5 yd and 40° off her line; melee rear tombs under her
  body again (both r21 back-outs); a free tank over 4.5 yd off her runs
  the Cold to `free out` (bug). Back-outs: blocks S's side only on over 3 block
  healer Cleave or Frost Breath deaths in 60 pulls; rear 4.5 yd back on
  over 10 ground hits on melee within 2.5 yd of her centre unless H
  prisoner deaths after touchdown fall under 25 (35); `free out` off on a
  Cold or Frost Breath hit on a free tank there, or tank Cold hits in 6
  or more pulls (11).
- r23 (to judge): 326 free tank hide at A or B with its beacon wait
  (`FREE_WAIT_OFF` 13); 327 `SWAP_BUFFET_MAX` 2; tomb cover
  (`TOMB_COVER_MARGIN_PCT` 20, `TOMB_COVER_MS` 14000). Back-outs: cover
  margin toward 10 and 8 s if last-phase Asphyxiation passes 150 25N
  ticks (72) or 8 deaths in 55 last phases (4), or `tomb pace` fails
  over 10 (5); wait to 15 yd if a waiting free tank is tombed; 328's
  move once `328 tomb arrival` fails most graded pulls.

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
- A higher floor for every last-phase tomb (r21, r23): only covered
  ones need it.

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
asking (265); the ground's free tank on her front flank, auto attack off
(293); the last phase's free tank waits at F between swaps, walks to T
for each (298); air tombs worn below 20%, DoTs and area damage closer than
25 points over the floor (both lane may tune), DPS personal burst saved
for air tombs (299); asphyxiating prisoners healed where healers reach
them (300); Ice Tomb health as the server has it (301); ranged breaking
the x 4439 middle tomb first after touchdown deferred (302); one raid
healer bot inside each asphyxiating prisoner's block, about 1.5 yd from
the centre, watching healer Frost Bomb deaths (313); the last phase's
free tank hides from 1 Buffet stack behind the newest tomb at A or B,
waiting 12 yd off its beacon (326, replacing 292), takes her back at ≤ 2
stacks (327), waits at F otherwise, at about 325°/18 once a window shows
it at its tomb over 5 s after landing (328). Done call: not done; baseline f6aff54e5, 0 clean of
60 on 7a2e2c5b5.

**Open questions**: none.

## Round 23 (no window; r22's 0a51a109f untested, 7a2e2c5b5 re-read)

**Read:** decisions 326-328 and the video study's lane items a1 and a2
(`facts/sindragosa-video.md`); round 21's 60 pulls on 7a2e2c5b5 again:
every last-phase tomb's life, time to its floor, prisoner and the hiders
behind it as it died, each free tank hide's start, arrival and reset, and
the r23 reader's `--last` and new `--guide` lines.

**Verdict on r22:** none, no window since its merge.

**Deaths a pull** (7a2e2c5b5, from r22): 25N Frost Aura 10.1, her melee
6.5, Cleave 4.3, Frost Breath 3.6, Chilled 2.7; 25H Frost Aura 13.2, her
melee 7.7, Cleave 3.4, Frost Breath 2.2, Asphyxiation 2.0.

**Why A's tombs die early (a1).** Life from landing, by tomb:

| Tomb | Tombs | Median life | To its floor | Floor to gone |
|---|---|---|---|---|
| 25N first (A) | 30 | 11.8 s (9.5-17.5) | 7.9 s | 4.4 s |
| 25N later A | 24 | 21.7 s | 13.5 s | 5.5 s |
| 25N B | 43 | 20.3 s | 13.0 s | 6.2 s |
| 25H first (A) | 25 | 13.0 s | 7.3 s | 5.5 s |
| 25H B | 18 | 21.2 s | | 6.3 s |

The last phase's first tomb always lands at A, with the raid at 3 stacks:
everyone hides behind it and wears it to 20% in about 7.5 s, and DoTs and
procs already on it carry it through the floor at 3-4% a second (after
the floor only Wandering Plague procs show as casts; periodic ticks are
untraced). No prisoner died first. Hiders left stacked as it died: 25H
82 of 465, 25N 2 of 625; on later tombs 25N 98 (A) and 75 (B) plus 14 of
59 free tank hides, 25H 46 (B) plus 3 of 16. A hide lasts a median 7.9 s to
its reset (the free tank 13.0 s, walking from F); the free tank's hide
began 0.3-0.9 s after landing but reached the tomb a median 9.3-10.1 s
after it (36 25N, 11 25H hides, none within 5 s).

**Swaps (a2).** 59 25N and 36 25H last-phase hand-overs: outgoing
stacks a median 1 (worst 13, 7), incoming 1 and 0 (worst 7, 4; 92 of 95
at 2 or less); the outgoing tank reset in 28 of 59 and 6 of 36, a median
39 s and 35 s after. `swap rhythm` fails 26 of 30 25N and 10 of 23
graded 25H.

**Built.**

- 326: a free tank at 1+ stacks hides behind the newest tomb, A or B
  (`NewestOnSpotB` gone); its tries renew only once it holds or swaps.
  While a member is beaconed it waits 13 yd off the spot of the beacon
  with the most time left, straight behind it from her, else turned
  ±20° up to 120°, nearer side first: on the floor, 23 yd off the Tail
  Smash point, 12 yd off every beacon's spot (`sg.hide` `wait`), kept
  1.5 s past the last beacon; the Tail Smash wait applies to it.
- 327: `SWAP_BUFFET_MAX` 1 to 2.
- a1: a tomb a living, stacked hider took in the last 14 s is covered
  (`sg.tombcover`): floor 20 points higher (40%, 10-man 60%), not
  breakable unless its prisoner is in danger. A player hider counts from
  reaching within 3.5 yd of the tomb's hide spot (review).

**Navprobe** (her at H; the spot moves with her and the beacon): A wait
(4451.71, 2453.93), turned +20..+120° (4454.61, 2457.39), (4456.16,
2461.63), (4456.16, 2466.14), (4454.61, 2470.39), (4451.71, 2473.85),
(4447.80, 2476.10); -20..-120° (4447.80, 2451.67), (4443.36, 2450.89),
(4438.91, 2451.67), (4435.00, 2453.93), (4432.10, 2457.39), (4430.55,
2461.63). B wait (4402.48, 2450.98); +20..+120° (4406.58, 2449.08),
(4411.07, 2448.68), (4415.43, 2449.85), (4419.13, 2452.44), (4421.72,
2456.14), (4422.89, 2460.50); -20..-120° (4399.29, 2454.18), (4397.38,
2458.27), (4396.99, 2462.77), (4398.16, 2467.13), (4400.75, 2470.83),
(4404.45, 2473.42).

**Reader.** `--last`: tombs' covered time, swaps (both tanks' stacks, the
outgoing reset), free tank hides (begun, at the tomb, reset). `--guide`:
`326 free hide` (replaces 292), `328 tomb arrival`, `buffet cover`, `swap
rhythm` (the video: holds after the first swap at most 31 s, out at most
5, in at most 2); `tomb pace` allows 30 points over the floor while
covered; `298 last flank` skips the wait. Tests.

**Code, shared code:** Sindragosa `Walks`, `Targets`, `Tanks`, `Tick`,
`State`; none shared.

**Next window should show:** the free tank behind each tomb within 5 s
of its landing (`328 tomb arrival`) and `326 free hide` passing; most
outgoing tanks resetting (`--last` swaps), `swap rhythm` failing under
15 of 53 (36), `swap stacks` under 44; `buffet cover` under 20 (39);
last-phase Asphyxiation no worse (72 25N and 19 25H ticks, 4 deaths);
no free tank tombed off its wait; r22's items (no last-phase free tank
Cold hit, Asphyxiation per air-phase prisoner about 0.03 and 0.10, no
ground block healer hit).
