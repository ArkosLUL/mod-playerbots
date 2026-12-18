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
swinging a Tail Smash's zone. Cleave chains 10 yd off her victim
through her front half. What kills raids: Frost Aura once the holder or
healers fall, her melee, Asphyxiation in air tombs still standing after
touchdown, Cleave and Frost Breath on the raid, Frost Aura on Mystic Buffet
stacks in the last phase, bots walking off the balcony; 25H Backlash and
Frost Bomb. 25H runs under the 30% zone buff (decision 205) from 72e8bfe59.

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
(10-man (4432.5, 2478.07), (4432.5, 2491.07)). Floor z 203.4, the ground
below the balcony about −115; her snapshot z reads up to 3.4 yd over the
floor (206.76 at H). r14: floor checks take height too, and T and every
stand with no floor spot take one 2 yd short of the floor's edge.

**Status on 7f46b4b07 | 251390026** (same Sindragosa code; 60 and 57
pulls, one per pool; 0 clean), closest and median:

- A: 25N 19%, 23% | 7.6%, 23%; 25H 23%, 39% | 27%, 51%.
- B: 25N 18%, 23% | 19%, 23%; 25H 26%, 44% | 29%, 53%.
- C: 25N 16%, 23% | 17%, 22%; 25H 21%, 31% | 27%, 46%.

25H reached the last phase in 13 of 30 and 8 of 30.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls,
r14 reader, both builds, 117 pulls):

1. `asphyxiation` 117/117, `spare tombs` 97: raid damage on tombs, not the
   break order, is the limit.
2. `front hits` 105: once a holder dies the free tank takes her and her
   breath and Cleave sweep M and S.
3. Last phase: `buffet peak` 64/75, `245 tomb spots` 33/70, `healer hide`
   28, `last covers` 24, `swap stacks` 18 (25N 11 of 26 on 251390026),
   `tomb pace` 16, `chilled last` and `244 unchained last` 15, `245 B
   healers` 13.
4. `balcony floor` 59/117 (25N 40/57, 25H 19/60): 329 bot deaths below the
   floor, 4.6 a 25N pull, booked as Frost Aura, melee and the rest; last
   walk stand 187, splash 45, buffet hide 42, frost beacon 37, cold 16. r14
   fix (round 14).
5. Colds: `cold aura` 52, `cold healers` 51 (25H 37/60: a healer carrier
   whose Unchained Magic drops 0-4 s before the landing keeps its own node
   38-60 yd off the holder), `cold hits` 19, `cold drift` 18, `cold cover`
   9.
6. `131 tail smash` 45/117 (waived, 276): last-phase casts with her holder
   within 5 yd hit bots 97 times in 18 casts, the other 233 hit 50 (25N on
   251390026: 21 of the 22 at a farther holder came with a holder change
   within 4 s); ground 1063 casts hit 20.
   Cause: the holder dies, the free tank hiding behind A's tomb near the
   east edge takes her, she runs onto it at the north-east corner, where
   T lay off the floor until r14 (round 14, question).
7. 25H Frost Bomb 78 deaths (42 on 251390026), healers on S-side nodes into
   the air phase; `grip hots` 33 (25H 30/60): no healer left on the tank
   duty.
8. `melee flank` 37, `tank heal` 27, 25H `backlash` 24, `tomb victim` 21,
   `249 cloak` 17, `248 melee wear` 10, `far side` 7; `cold button` passes,
   `246 breath buttons` fails 1.

**Fixes in place** (verdicts on 7f46b4b07 and 251390026)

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
- r12 latch drop only outside 29.5 yd: 25H `cold hits` 9 of 60 (33 hits on
  fffd5c2d1), cost 25H `cold healers`. Healer carriers' nodes on S's side
  (254): no healer Cleave death at 0:38-0:50, cost 25H Frost Bomb (item 7).
  Swap taunt within 5 yd of T: back-out line met at 25N on 7f46b4b07, not
  backed out. Splash spots out of the Tail Smash zone: misses its aim.
- r14 floor height check, edge spots, splash sweep floor check (round 14):
  to judge.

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
f6aff54e5, 0 clean of 117 on 7f46b4b07 and 251390026.

**Open questions:** round 14's: where the free tank hides in the last phase.

## Round 14 (builds 7f46b4b07 and 251390026, same Sindragosa code)

**Read:** window 160 reports 25N job 3 and 25H job 4 and window 159's;
`--guide` (r14 reader) on all 117 pulls; scans of Tail Smash casts against
her holder's range and holder changes, tank deaths, deaths below the floor
with each bot's last walk, her height; tracks iccn10 (631_264), iccn17,
iccn29.

**Deaths a pull** on 251390026 (25N 27 pulls; 25H 30): Frost Aura 12.4;
9.3, her melee 5.3; 7.2, Asphyxiation 4.7; 5.5, Frost Breath 2.8; 3.7,
Cleave 2.0; 3.2, Chilled 1.7; 0.6, Backlash 1.0; 0.5, Ice Tomb 1.0; 0.4,
Frost Bomb -; 1.4, Blistering Cold 0.4; 0.2, Tail Smash 0.3; 0.1. Inside
those, deaths below the floor 4.4; 0.6.

**Picked: `131 tail smash`** (waived, 276), on round 13's cause, and the
bug under it. `--tail` over 117 pulls: last-phase casts with her holder
within 5 yd, 25N 15 casts, 72 hits, 25H 3, 25; the other last-phase casts
25N 188, 40 (31 of them on 251390026: 21 at a farther holder with a holder
change within 4 s, 9 with none), 25H 45, 10; ground casts 25N 560, 2,
25H 503, 18. Near casts stood at x 4451-4473, y 2457-2475: the balcony's
north-east corner.

How she gets there: the holder dies, and the free tank, hiding from Mystic
Buffet behind A's tomb near the east edge (about (4446-4463, 2460.8)), takes
her. 25N 35 holder changes onto a free tank on A's side, 22 from over 20 yd,
15 on B's side; 25H 9 on A's side. She runs 16-31 yd onto it, her tail
swinging over M and S. Latched there, T (her spot plus 18 yd north) lay off
the balcony: iccn10 (631_264) 6:52 Icnkam took her at its A hide (4463.1,
2460.7), T at (4481.1, 2460.7); it walked to the edge and stood 0.0-0.2 yd
under her from 6:57 to the smash at 7:07.2, her facing flipping. Or the
holder walked off: 16 25N and 5 25H last-phase holder deaths below the floor
(iccn29 Icofaa and Icofab, iccn17 Icnraa twice, iccn18 Icnsaa).

**The bug.** `FloorSpot` and the tomb hide check compared x and y only:
off the balcony `ValidateStaticFloorPoint` returns the point on the ground
far below (z −115 to −119), within 1.5 yd in 2D, so it passed. T and
`FloorStand`'s last fallback used the raw polar spot unchecked. Walk targets
in the traces: iccn17 Icnram M (4467.18, 2453.22, −115.78), a buffet hide
(4463.89, 2456.05, −118.98). `balcony floor` (new) fails 59 of 117 pulls:
329 bot deaths below z 200 (25N 263, 25H 66), last walk stand 187, splash 45
(28 toward an off-floor stand, 17 to an off-floor hazard-sweep spot), buffet
hide 42, frost beacon 37 (A, B), cold 16, unchained 2.

**Fix** (bug, every mode, `SindragosaWalks.cpp`): `FloorSpot` and
`TombFloorSpot` also reject a floor more than 10 yd (`FLOOR_Z_SLACK`) off
the height asked (her latched spot, the tomb). New `EdgeSpot`: the ground
probed every 0.5 yd from her spot along the stand's bearing, the spot 2 yd
(`EDGE_KEEP`) short of where it first lies over 10 yd off her height, her
own spot when that is within 2 yd (review: a navmesh raycast, the first
draft, skips a spot over 3 yd off the mesh for a bot, `pitfalls.md`, so T
at the north-east corner stayed raw). T, `FloorStand`'s fallback (M, S, A,
B), Tout with no turn on the floor and an off-floor best escape take the
floor spot, else the edge spot, else the raw spot as before. The splash
sweep takes only spots whose ground lies within 10 yd of the bot's height
(review). Spots already on the floor are unchanged. Not touched: the holder
change that brings her to the corner (question).

**Reader:** `--tail` (each Tail Smash: phase, her spot, her turn from 2 s
before the cast to the hit, her holder's nearest range then, a new holder,
hits on bots); guide line `balcony floor` (no bot death below z 200, last
walks counted). Tests.

**Retunes:** none. New lane numbers, with back-outs: `EDGE_KEEP` 2 yd,
raised to 4 if a bot still falls from a stand, cold or hide walk
(`balcony floor` last walk); `FLOOR_Z_SLACK` 10 yd, backed out if `--stands`
shows a stand off its designed spot where that spot is on the floor.

**Verdicts on window 160** (round 13 changed nothing, so r12's fixes on
more data): latch drop outside 29.5 yd holds, 25H `cold hits` 4/30 (5),
its cost 25H `cold healers` 17/30 (20); S-side healer carrier nodes cost
25H Frost Bomb 42 deaths (36), `grip hots` 13/30 (17); swap taunt within
5 yd: 25N `swap stacks` 11 of 26 (5 of 28), watch; `246 breath buttons`
passes every graded pull.

**Question for the user.** In the last phase, the free tank hides from
Mystic Buffet behind whichever tomb is near, often A's near the east edge.
When the holder dies there, she runs onto that tank at the balcony's
north-east corner, turning as the Tail Smash comes and leaving the new
holder no room for T: most last-phase Tail Smash hits come from this. The
options: (a) the free tank hides only behind B's tombs (south-east, in the
wide room), so a holder death pulls her south, where the drag spot brings
her back to H; (b) a new holder walks her back to the drag spot; (c) keep
it. Recommended: (a); (b) walks her past the raid, as the rejected
re-drag did.

**Code, shared code:** `SindragosaWalks.cpp`; shared none
(`ValidateStaticFloorPoint` read, not changed).

**Next window should show:** `balcony floor` passing in most pulls (329
deaths over 117); no bot target below z 200 in `move` rows; 25N Frost Aura
deaths a pull down by part of the 4.4 falls; fewer last-phase Tail Smash
casts with her holder within 5 yd (25N 15, 72 hits over 117 pulls), its
hits from a holder change unchanged until the question is answered.
