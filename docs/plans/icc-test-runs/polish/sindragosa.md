# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`, `--stands`), tests in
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
everyone onto her, then a 5 s cast, 25 yd. What kills raids: the holder at
the first landing (1:25-1:50) or a Cold, then Frost Aura, Frost Breath and
Cleave on the raid; Asphyxiation in air tombs still standing after
touchdown; Frost Aura on Mystic Buffet stacks in the last phase; 25H
Backlash. 25H runs under the 30% zone buff (decision 205) from 72e8bfe59.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`).

**Layout (decision 120)**, unprobed: hold spot H (4426.0, 2484.57), her
facing north; drag spot (4446.75) while she lies over 2 yd south of H and for
every tank after the air release. Stands polar from her latched spot (latched
while she stands still, 2 yd drift; round L through the fly-in): T 0°/18,
M 257°/17, S 270°/30, Tout 0°/27, escapes 270°/30, 250°/30, 230°/31,
A 310°/31, B 235°/31; r10 heal-range escape on the probed Unchained grid
(29.5-34 yd off her, 25-32 off Tout, 45° off her breath line: nodes 456 and
466 at H, 431 and 441 at L, none 18 yd north of H). Air: stage (4453.0,
2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57, 2497.57
(10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on 72e8bfe59** (30 pulls per difficulty, one per pool; 0 clean;
25H not like-for-like with earlier builds), closest and median:

- A: 25N 25%, 32%; 25H 24%, 40%.
- B: 25N 24%, 27%; 25H 26%, 59%.
- C: 25N 21%, 31%; 25H 30%, 45%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 60/60, `spare tombs` 50/60 (25N A9 B10 C8, 25H A6 B7
   C10): raid damage on tombs (about 90k/s), not the break order, is the
   limit.
2. The holder at the Cold and the first landing (r10 lines, baseline on
   72e8bfe59): `cold healers` 60/60 (38 of 562 healers in 38 yd), `cold
   aura` 60/60 (62 of 246 Colds), `cold cover` 60/60 (4 of 281 windows),
   `cold button` 59/60, `grip hots` 28/60, `tomb victim` 15/60 (29 swings).
   25H holders died at 1:25-1:50 in 8 pulls (healer carriers 51-74 yd
   off, a tombed holder still her victim, two 39-40k swings unbuttoned).
3. 25N `buffet peak` 22/33, `tomb pace` 13/15, `last covers` 15/28.
4. `backlash` 14/30 (25H A5 B5 C4): 81 non-carrier hits, about 70 from
   re-picked walks (r10); 25H Frost Bomb 39 deaths, 32 on healer carriers.
5. `tank heal` 22/56 on the r10 reader (279/300 25H, 171/187 25N healers);
   `cold hits` 12/60, `melee flank` 10/60 (25H 8), `air covers` 9, `cold
   drift` 9, `healer hide`, `heroism` and `swap stacks` 6, `cover deals` and
   `far side` 5, `cold step` 4, `rear tombs` 3, `chilled last` 2, `first
   swing` 1.

**Fixes in place** (verdicts on 72e8bfe59)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) `unchained hold` passes.
- r2 holder (wait, T 18, latch while still, drag spot); pets off a floored
  held tomb hold; reader lines: `air damage` passes.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` passes; last-phase cast cut with the r4
  reader grace: `unchained last` passes.
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
- r5 heroic carriers keep their node into the air while unstable (149);
  held-tomb wear line (floor plus 25 points).
- r6 spare air tombs from the 3rd blast (171); fly-in HoTs and shields (172)
  pass.
- r7 DPS bots get no target through the ICC opener: `first swing` 59/60;
  heroic stage walk waits clear of Instability.
- r8 melee DPS break air tombs in her back half after touchdown (196): `rear
  tombs` fails 3 of 60.
- r9 healers stop their stand walk for a falling tank (197): on aim, about
  92% stop; a carrier unstable after its pick re-picks and a waiting one holds
  casts: re-picks then splashed (r10 fix); walks take over at once: the gate
  lines are empty.
- r10 decisions 219 and 209, the re-pick and wait fix, the tombed-holder
  taunt; the opening tank button (172) gave way to the Cold button. Not yet
  judged.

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

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119, narrowed by
219: healer carriers pick first); far side (120, 124: kept, judged on air
damage); every mechanic in every pull (131); heroic grip stop (141); bomb
hides over every held tomb (142); a heroic carrier keeps its ground node into
the air until Instability drops (149); two or three held tombs kept for the
4th bomb, the rest broken (171); HoTs and shields on both tanks through her
fly-in (172); the stuck rule waived for `backlash` until it passes (187) and
for `asphyxiation` while each round's fix holds for its own cause (188);
melee DPS keep breaking air tombs after she lands (196); a healer in heal
reach of a tank under 50% stops its stand walk (197); the holder survives the
first Cold: heal-range Cold runs, HoTs before the grip, externals through the
Cold and the first landing, its button saved for the Cold (209, built r10);
five healers at 25H for now (220, over 210); healer carriers heal to 5 stacks
once 209 is measured (211, waiting). Done call: not done; baseline
f6aff54e5, 72e8bfe59 0 clean of 60.

**Open questions:** none.

## Round 10 (build 72e8bfe59, first window)

**Read:** `w154-sindragosa-25n-job7.md`, `w154-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; `--unchained --stands
--cold` per pull; every tank death in the first 60 s and every holder death
at 1:25-1:50 with the healers' distance and casts; each 25H Backlash with its
carrier's pick and walk; her melee on tombed players; Frost Resistance Aura
windows on the holder against each Cold; the grid picks simulated with
healers first; the probed nodes in heal range of Tout (all scratch). The new
r10 reader lines run over all 60 for their baseline.

**Deaths** (25N / 25H): Frost Aura 342/300, Asphyxiation 179/178, her melee
161/190; 25H Frost Breath 93, Cleave 70, Frost Bomb 39 (17 on eb505e4c1),
Backlash 9. A pull: 25N Frost Aura 11.4, Asphyxiation 6.0, her melee 5.4;
25H Frost Aura 10.0, her melee 6.3, Asphyxiation 5.9.

**Picked:** decisions 219 and 209 (the holder); 25H Backlash from re-picked
walks (187); her melee on a tombed holder (a bug); the user's polish: a
frost aura by the holder, the tank deaths at 0:03-0:25.

**Causes**

- 0:03-0:25: no tank died there in any of the 60 pulls (one at 0:49,
  `icch14`); on 25H the zone buff confounds it.
- Holder deaths at the first landing: a tombed holder still her victim, hit
  in its tomb (`iccn29`, `iccn17`, `iccn4` 1:31-1:33, `icch27`, `icch10`),
  since `GetSgTauntTarget` never taunted off a tank victim, tombed or not
  (`tomb victim` 15/60, at later landings too); two or three healer carriers
  sent to nodes 51-74 yd off (`icch12`, `icch26`, `icch11`, `icch23`,
  `icch29` 1:41-1:50); two unbuttoned 39-40k swings 1.24 s apart (`icch8`).
- At each Cold healers ran to the escapes 40+ yd off Tout (38 of 562 in
  reach), and the aura paladin (retribution, Aura Mastery) to escape 2, 43-46
  yd off, so the holder lost Frost Resistance Aura for about 2 s each Cold
  (62 of 246 held).
- Backlash, about 70 of 81 hits: a carrier that cast at its node, or whose
  node her drift fouled, took the nearest clear node at any distance (154 at
  76 yd, `icch11`; 375 at 37 yd, `icch13`), its walk across S; the wait ended
  as the returning raid came within 23 yd, so it walked through them (splashes
  of 16, 18, 9, 9, 6, 5, 4).
- Frost Bomb: 32 of 39 deaths healer carriers kept on a far node into the air,
  their bomb hide 40+ yd off 5.5 s before the blast; nearer healer nodes
  (219) shorten it.
- `tank heal` misses: 49 healers had just parked at S and 39 drops were on a
  tombed tank (the code skips those); the reader now counts both as the code
  does, leaving about 8% real misses.

**Fix**

- `SindragosaUnchained.cpp` `AssignUnchained`: healer carriers pick first
  (219). `PickUnchainedNode`: an unstable carrier ranks nodes whose straight
  walk stays 23 yd off the raid's spots and every non-carrier first.
  `ProbedNodesWithin` exposes the grid. `SegmentClear` moved to
  `SindragosaCommon`.
- `SindragosaWalks.cpp` `UnchainedWalkSplashes`: once waiting, a carrier
  keeps waiting when someone walks within 23 yd. `UpdateCold`,
  `HolderSideEscape`: healers and a paladin under its own Frost Resistance
  Aura run to the heal-range escape (fallback the escapes, `sg.cold` `heal
  range`); one already out of the Cold but over 32 yd off Tout runs too.
- `SindragosaSupport.cpp` `GetSgFlyInShieldTarget`: on the ground during
  `sg.gripstop` tank-side healers load the holder. `AssignCover`: externals
  from 1.5 s before each ground Cold lands to 4 s after and 8 s from the first
  landing (`ColdLanding`, `FirstLanding` in `SindragosaState.cpp`;
  `coldEndMs`, `landMs`, `landings` set in `SindragosaTick.cpp`).
- `SindragosaTanks.cpp`: the holder's button window moves from her first 10 s
  to the Cold (`FacesCold`); `GetSgTauntTarget` taunts off a tombed tank.
- Reader: `cold button` replaces `opening button`; new `cold healers`, `cold
  aura`, `cold cover`, `grip hots`, `tomb victim`; `tank heal` skips tombed
  tanks and counts a healer that stood still; tests.

**Shared code:** none.

**Review.** A heal-range runner already out of the Cold and over 32 yd off
Tout no longer falls back to the far escapes: it takes a heal-range node only
on a straight walk 26 yd clear of her, else holds, and a carrier holds. The
frost aura paladin in a last-phase buffet hide behind tomb B (out of Icy
Grip's sight, 55 yd off Tout) would otherwise have crossed her mid-cast to
node 466 whenever tomb A fouled 456.

**Next window should show:** `cold healers`, `cold aura`, `cold cover` and
`cold button` passing most Colds; `tomb victim` near 0; no 25H holder dead at
1:25-1:50; healer carriers within 38 yd of T; 25H Backlash on non-carriers
under 26 and fewer Frost Bomb deaths on healer carriers; `cold hits` no worse
(the heal-range nodes sit 29.5 yd or more off her).

**Verdict on r9:** 197 on aim: walking healers stop for about 92% of falling
tanks (`tank heal` 279/300 25H, 171/187 25N on the r10 reader), and no tank
died in the first 25 s (25H confounded by the zone buff). The re-pick of a
carrier unstable after its pick worked as built, but re-picks by nearest node
then carried 70 Backlash hits (fixed r10; not a trend call, one build). Walk
takeover: no move-gate holds left in 60 pulls; `far side` 3 to 5, `cold step`
5 to 4, `healer hide` 5 to 6, no worse beyond noise.
