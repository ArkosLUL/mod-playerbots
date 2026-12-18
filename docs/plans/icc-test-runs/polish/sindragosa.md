# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`, `--stands`, `--hits`), tests in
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
stacks in the last phase; 25H Backlash and Frost Bomb. 25H runs under the
30% zone buff (decision 205) from 72e8bfe59.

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
A 310°/27, B 235°/28 (245; at H A (4443.36, 2463.89), B (4409.94, 2461.63),
to navprobe); r11 heal-range escape on the probed Unchained grid, S's side
only (29.5-36 yd off her, 25-32 off Tout, 45° off her breath line: 431 or
456 near L and H, 455/480/505 backing them up, none 18 yd north of H; at x
4429 and 4439-4443 the one node lies 4-5 yd off A); r12 heroic healer
carriers' nodes under the same S's-side rule (`OnRangedSide`), at x
4374-4429, y 2430-2458, 40-60 yd off the nearest air tomb. Air: stage (4453.0,
2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57, 2497.57
(10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on 7f46b4b07** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 19%, 23%; 25H 23%, 39%.
- B: 25N 18%, 23%; 25H 26%, 44%.
- C: 25N 16%, 23%; 25H 21%, 31%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls,
r12 reader):

1. `asphyxiation` 60/60, `spare tombs` 48/60: raid damage on tombs, not the
   break order, is the limit.
2. `front hits` 55/60: Cleave 3.8 (25N, 100 of 106 hits in the last phase)
   and 2.5 (25H, 51 of 65 on the ground) deaths a pull, Frost Breath 3.1 and
   3.2; once a holder dies the free tank at M takes her and her breath
   sweeps M and S.
3. Last phase: `buffet peak` 36/41, `245 tomb spots` 18, `healer hide` 17,
   `last covers` 12, `chilled last` and `244 unchained last` 9, `tomb pace`
   and `245 B healers` 7, `swap stacks` 6.
4. Colds: `cold aura` 27/60, `cold healers` 25/60 (25H 20, 74% of healers in
   reach: a healer carrier whose Unchained Magic drops 0-4 s before the
   landing keeps its own node 25-31 yd off her, 38-60 yd off the holder,
   since r12's latch drop waits for 29.5 yd), `cold hits` 8, `cold drift` 7,
   `cold step` and `cold cover` 4.
5. `131 tail smash` 23/60, stuck: 35 25N hits, 37 25H, 61 of 72 in the
   last phase; 58 of the 66 last-phase hits on bots (tanks too) came at
   the 13 of 133 casts with her holder within 5 yd of her, where her
   facing is noise; the other 120 hit 8 (round 13 Review).
6. 25H Frost Bomb 36 deaths (18 on fffd5c2d1), 33 healers, 29 of them
   waiting on S-side nodes into the air phase, 40-60 yd off the nearest
   tomb at the marker; `grip hots` 20/60 (25H 17) follows: no healer left
   on the tank duty.
7. `melee flank` 18, `tank heal` and 25H `backlash` 12, `tomb victim` 11,
   `249 cloak` 8, `248 melee wear` 7, `air covers` and `244 purge` 4,
   `unchained hold` 3, `far side` and `cover deals` 2; `cold button`
   passes.

**Fixes in place** (verdicts on 7f46b4b07)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) `unchained hold` 57/60.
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
- animated (244-246, 248, 249, Tail Smash wait 131): `244 purge` 30/34,
  `249 cloak` 52/60, `244 unchained last` 32/41, `248 melee wear` 32/39,
  `245 tomb spots` 22/40.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36: hold; Tail Smash
  dodge: hits 1.17 a pull 25N, 1.23 25H (1.13, 0.57).
- r12 latch drop only outside 29.5 yd: 25H Cold hits 33 to 7, no healer
  death at 2:05-2:14 (about 11); cost 25H `cold healers` 94% to 74%.
  Healer carriers' nodes on S's side (254): no healer Cleave death at
  0:38-0:50; 25H Frost Bomb deaths doubled (item 6). Swap taunt within 5 yd
  of T: last-phase breath hits on non-tanks 31 25N, 22 25H; back-out line
  met at 25N (9 of 77 walks stale and unflipped, 11.7%), not backed out
  (stuck). Splash spots out of the Tail Smash zone: misses its aim; its
  back-out line met once, not by the rule (round 13). `246 breath buttons`
  excuse: 21/22.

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
`backlash` until it passes (187) and for `asphyxiation` while each round's
fix holds for its own cause (188); melee DPS keep breaking air tombs after
she lands (196); a healer in heal reach of a tank under 50% stops its stand
walk (197); the holder survives the first Cold: heal-range Cold runs, HoTs
before the grip, externals through the Cold and the first landing, its
button saved for the Cold (209; r11 retuned its 34 yd to 36); five healers at
25H (220, over 210, restated by 244); healer carriers heal to 5 stacks once
209 is measured (211, waiting); last phase: normal carriers cast to 2
Instability (lane may tune 2-3), heroic ones stay silent, a holy paladin's
Divine Shield or a mage's Ice Block once, every carrier free under her 8%
(244); last-phase tomb spots 27 yd (lane may tune 26-31), raid healers hide
behind B's tombs too (245); tank buttons from 3 Buffet stacks (lane may tune
3-5), externals at 5, no taunt from a tomb (246); last-phase melee chilled or
hiding wear the newest tomb to its floor (248); a rogue at its Chilled stop
casts Cloak of Shadows when ready and keeps attacking (249); 83, 211, 117,
141, 171, 197 and 209 numbers lane-tunable (250); heal-range Cold nodes and
healer carriers' nodes on S's side only, no tank-side node (254); 25H Tail
Smash hits are a botched mechanic to fix without asking (265). Done call:
not done; baseline f6aff54e5, 7f46b4b07 0 clean of 60.

**Open questions:** round 13's: waive the stuck rule for `131 tail smash`?

## Round 13 (build 7f46b4b07, first window)

**Read:** window 159 reports 25N job 7 and 25H job 8; `--guide` and `--hits`
on all 60 pulls; scans of healer reach at Cold landings, Frost Bomb deaths,
`sg.swap` walks, Tail Smash casts against her facing and holder changes,
unloaded grips; tracks in icch28, icch26, iccn9, iccn25, icch6.

**Deaths a pull** (25N; 25H): Frost Aura 12.1; 11.0, her melee 5.3; 6.9,
Asphyxiation 3.9; 4.9, Cleave 3.8; 2.5, Frost Breath 3.1; 3.2, Chilled 1.6;
0.9, Backlash 0.7; 0.4, Ice Tomb 0.6; 0.3, Frost Bomb -; 1.2, Blistering
Cold 0.1; 0.2, Tail Smash 0.1; 0.2.

**Stuck, nothing changed.** `131 tail smash`, picked in rounds animated (the
wait), 11 (the dodge) and 12 (splash spots out of the zone), still fails 23
of 60 pulls (25N A 4, B 1, C 6; 25H 4 each): 35 25N hits, 1.17 a pull
(1.13), and 37 25H, 1.23 (0.57); 61 of 72 in the last phase, in clusters of
4-10. No waiver covers it. What is left, by hits on bots (77, tanks too):

- She turns over 30° within 2 s of the cast: 37 hits in 12 casts, a bare
  180° flip in iccn24 6:43.3, iccn10 7:07.2, iccn30 7:09.5. In iccn25 7:38.9
  she stepped 13 yd and turned from 335° to 151°: the victims stood 3-7 yd
  off the tail point of her facing 0.25 s before the cast, 34-38 yd off the
  one at the cast. `TailWaitDue` and `TailDodgeDue` read `TailSmashPoint`
  and her live orientation, so a last-second swing leaves no time to step
  out; `--hits` misstates such victims' tail range (it reads her facing
  0.3 s before the hit).
- A holder change within 4 s, steady facing: 20 hits in 5 casts (icch24
  6:47.3 10 hits, iccn18 7:15.9 7).
- Buffet hides behind a short tomb in her back half: icch29 6:49.4, 6 bots
  behind tomb 1156 at -175°, 10 yd off her.

**Review.** The turns and holder changes share one cause: her holder within
5 yd of her. At 0 yd her facing flips 0°/180° on a 0.2 yd step (iccn24
Icnyab from 6:40.8 to the cast, iccn10, iccn30, icch29); in iccn25 the
335° to 151° turn came as she reached Icnzam (0.05 yd); in icch24 and
iccn18 she ran 18-29 yd onto the new holder (2.3, 0.0 yd) just before the
cast. The 13 of 133 last-phase casts with her holder within 5 yd from 2 s
before the cast to the hit, 10 at x 4452-4472, hit bots 12 times, 58 of
the 66 last-phase hits (46 at the 10 within 1 yd); the other 120 hit 8.
A zone latched at the cast's start reads the same noise.

**r12 verdicts** (pulls passing per composition A, B, C)

1. Latch drop outside 29.5 yd: holds. 25H `cold hits` 8, 9, 8 (7 hits, 33
   on fffd5c2d1), 25N 9, 8, 10; no healer death at 2:05-2:14 (about 11).
   Cost: 25H `cold healers` 5, 2, 3 (74%, 94%); 53 of 68 misses are healer
   carriers whose Unchained Magic dropped 0-4 s before the landing, held on
   their own node 25-31 yd off her (icch26 2:11.6 Icicac, Icicaf, Icicba at
   40-56 yd off the holder). 25N 10, 6, 9 (98%).
2. Healer carriers' nodes on S's side (254): no healer Cleave hit or death
   at 0:38-0:50. One-build cost, not a trend: 25H Frost Bomb deaths 18 to
   36, 33 of them healers, 29 on `sg.stand` `wait` at x 4374-4429, y
   2430-2458 when the marker dropped: 9 carriers at the first air phase's
   first blast (icch28 1:07.2 Icieba from (4407, 2437), Iciead from (4382,
   2432), hide tomb 732 not reached), 18 non-carriers waiting out others'
   Instability at the second's (2:57). 25H `grip hots` 17/30 fail (11/60):
   at 15 of 22 unloaded grips no healer held the tank duty.
3. Swap taunt within 5 yd of T: last-phase Frost Breath hits on non-tanks
   31 25N, 22 25H (about 77 from M taunts); `swap stacks` 23/28 25N, 12/13
   25H. Back-out line met at 25N, 9 of 77 walks stale and unflipped (11.7%;
   25H 2 of 31): 8 of the 9 stayed 6.6 yd or more off T until the next
   breath, where the old code taunted from M. Not backed out: stuck.
4. Splash spots out of the zone: 15 hits still within 6 s of a splash dodge
   (icch6 5:55.4 6, her turning 150°). Back-out line met once: iccn9 Icnjac
   tombed at 6:46.7 without a beacon after four restarted dodges from 6:39.9;
   the rule was off from the smash at 6:42.3, so not its doing.
5. `246 breath buttons` excuse: 21 of 22 graded pulls pass.

**Next round, if waived** (window 159's traces stand): why her holder ends
up within 5 yd of her, and keeping it out (Review); no buffet hide in a due
zone; 25H S-side healers leave for the stage before the first marker; a
healer carrier whose Unchained Magic drops before a Cold reaches the holder
without crossing her; a call on the `SWAP_TAUNT_NEAR` back-out; `--hits`
tail range from her facing at the cast's start.

**Question for the user.** Waive the stuck rule for `131 tail smash`, as
for Backlash (187) and Asphyxiation (188)? It matters because a stuck lane
changes nothing, so the 25H healer bomb deaths and Cold reach above wait
too, and none of the three rounds touched the cause the Review found.
Recommended: yes, while each round's fix holds for its own cause.

**Code, shared code:** none.

**Next window should show:** nothing new; the build is unchanged.
