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
point 20 yd behind her; one due during the Cold cast fires as it lands.
Cleave chains 10 yd off her victim through her front half. What kills
raids: Frost Aura once the holder or healers fall, her melee, Asphyxiation
in air tombs still standing after touchdown, Cleave and Frost Breath on the
raid, Frost Aura on Mystic Buffet stacks in the last phase; 25H Backlash.
25H runs under the 30% zone buff (decision 205) from 72e8bfe59.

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
carriers' nodes under the same S's-side rule (`OnRangedSide`). Air: stage
(4453.0, 2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57,
2497.57 (10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on fffd5c2d1** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 16%, 23%; 25H 25%, 33%.
- B: 25N 13%, 26%; 25H 26%, 44%.
- C: 25N 17%, 23%; 25H 26%, 35%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls,
r12 reader):

1. `asphyxiation` 60/60, `spare tombs` 48/60: raid damage on tombs, not the
   break order, is the limit.
2. `front hits` 56/60: Frost Breath 4.4 (25N) and 3.4 (25H) deaths a pull,
   Cleave 2.7 and 2.4. Swap taunts from M (r12 fix); once a holder dies the
   free tank at M takes her and her breath sweeps M and S.
3. Last phase: `buffet peak` 31/43, `tomb pace` and `245 tomb spots` 16,
   `healer hide` 14, `swap stacks` 13, `245 B healers` 12, `last covers` 11.
4. Colds: `cold hits` 23/60 (25H 17: r12 fix), `cold healers` 21/60 (25N
   11, all last phase: tomb A on or blocking the one S-side heal-range
   node, the healers on escapes 40-52 yd off the holder; candidate
   `COLD_HEAL_FAR` 32 to 36 in the last phase, a 209 number), `cold drift`
   13.
5. `131 tail smash` 22/60: 25N 34 hits (1.13 a pull), 25H 17 (0.57);
   about 22 after a splash dodge (r12 fix).
6. `tank heal` 20/56, `melee flank` 17, `cold aura` and `249 cloak` 12,
   `grip hots` 11, `backlash` 8 (25H), `tomb victim` 8, `air covers` 7,
   `248 melee wear` 6, `chilled last` and `244 unchained last` 5, `cold
   step` 4, `cold cover`, `cover deals` and `heroism` 3; `cold button` and
   `246 breath buttons` pass.

**Fixes in place** (verdicts on fffd5c2d1)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) `unchained hold` passes.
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
- animated (244-246, 248, 249, Tail Smash wait 131): `244 purge` passes,
  `249 cloak` 48/60, `244 unchained last` 38/43, `248 melee wear` 30/36,
  `245 tomb spots` 22/38 at 27-28 yd.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36: no heal-range run
  west of her; Cleave still killed 25H healers at 0:41-0:48, all from
  tank-side carrier nodes (r12). 25H `cold healers` 87% to 94%, 25N 99% to
  94% (tomb A, item 4). Its latch drop re-picked 25H healer carriers inside
  29.5 yd: 18 of 33 Cold hits (r12). Tail Smash dodge: 25H 3.1 to 0.57
  hits a pull, 25N 1.4 to 1.13. Reader `cold button` 0/59, `cold cover`
  3/60 fails.
- r12 latch drop only outside 29.5 yd; healer carriers' nodes on S's side
  (254); swap taunt within 5 yd of T; splash spots out of the Tail Smash
  zone from 7 s before it; the far-side tail exit only if reached first;
  reader `246 breath buttons` excused like `cold button`. Not yet judged.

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
not done; baseline f6aff54e5, fffd5c2d1 0 clean of 60.

**Open questions:** none.

## Round 12 (build fffd5c2d1, first window)

**Read:** window reports 25N job 5 and 25H job 6; `--guide` on all 60
pulls (r11 and r12 readers); `--cold` and `--hits` on all 60; scans of
every Cold hit against `sg.cold` notes and tracks, healer and tank deaths,
swap taunts against her breaths, Tail Smash hits against `sg.splash` and
`sg.stand` `dodge`; tracks in icch4, icch1, icch25, iccn13, iccn3.

**Deaths a pull** (25N; 25H): Frost Aura 11.1; 11.1, her melee 5.4; 5.0,
Asphyxiation 4.2; 5.6, Frost Breath 4.4; 3.4, Cleave 2.7; 2.4, Chilled
1.6; 1.6, Ice Tomb 0.8; 0.4, Backlash 0.7; 0.5, Blistering Cold 0.3; 0.8,
Frost Bomb -; 0.6, Tail Smash 0.2; -.

**Picked, with root causes**

1. 25H Cold hits (17 pulls, 8 on bb27ea40b): 18 of 33 hits fell on healer
   carriers noting `unchained N` then the heal-range run. r11's latch drop
   fired while they stood inside 29.5 yd, and `HolderSideEscape` checks no
   segment from inside, so they re-picked and walked across her (icch4
   Icheac 26.6 yd at the drop, 20.5 at the landing, dead; icch1 Ichbac and
   Ichbae re-picked 13-18 yd off her at 2:10.5, crossed her front, dead at
   2:12.5; icch25 Icibae 28.1 to 24.7 yd at 0:39.8). About 11 healers died
   at 2:10-2:14 in 9 25H pulls, ahead of the early 25H tank deaths
   (2:01-2:25, 6 pulls). Fix: the drop only outside 29.5 yd.
2. 25H healers killed by Cleave at 0:41-0:48 (icch26 Icicaf from node 565,
   icch24 Ichzae 350, icch4 Ichead 531, icch18 Ichsba 565/350): carriers on
   tank-side nodes walking back to S across her front. Fix: decision 254,
   healer carriers' nodes 45° or more off her breath line on S's side, in
   `PickUnchainedNode` and kept nodes in `AssignUnchained`.
3. Swap taunts from M: `GetSgTauntTarget` taunts once 16 s pass since her
   last breath, so a swapper elected at the last phase's start or late
   taunts on its walk's first tick (iccn3 Growl at 5:40.632 from -103°/17
   yd, breath at 5:41.2 hit 21 non-tanks; iccn18 6:00.0, 18; iccn17 5:41.6,
   13; iccn21 7:09.9, 11; iccn28 and iccn7 7). About 77 breath hits. Fix:
   taunt only within 5 yd of T; a swap not reached by the next breath goes
   stale as before.
4. Tail Smash (decision 265): about 22 of 51 hits followed a beacon's splash
   dodge into the zone (iccn13 three, iccn14 three, iccn29 three, icch9
   six, icch16 three); iccn13 Icnnah splashed in at 6:55.685, then the
   dodge took the far lateral exit across her back and was hit at 6:59.1.
   Fix: `TailSplashDue` (7 s before due to 6 s past, ground only) adds the
   zone to the splash search and rejects a splash spot or destination in it,
   falling back to the plain search; the far exit only if the walk ends
   before the smash. Rest: carriers on nodes after tank deaths, buffet hides
   as she turns.
5. `246 breath buttons` 20/28 was the reader: 19 of 24 misses had the ladder
   noting only `none`/`idle` (buttons spent on Colds, 209), 5 `covered`.

**Code** (`Jobs/SindragosaWalks.cpp`, `Jobs/SindragosaUnchained.cpp`,
`Jobs/SindragosaTanks.cpp`, `OnRangedSide` in `Jobs/SindragosaCommon.*`):
`UpdateCold` latch drop gated on `out`; `HolderSideEscape` and the healer
carrier node picks share `OnRangedSide`; `SWAP_TAUNT_NEAR` 5;
`TAIL_SPLASH_LEAD_MS` 7000 and `UpdateSplash`'s tail circles; the
`TailDodgeDue` exits carry an `across` flag.

**Reader** (tests): `246 breath buttons` skips breaths with no cast where
the ladder noted only `none`/`idle` and, from 5 stacks, no healer bot had
an external ready; `covered` counts. Re-read on fffd5c2d1: 0 of 23 graded
pulls fail, 5 pulls all excused.

**Retunes:** none of the user's numbers. New lane numbers: `SWAP_TAUNT_NEAR`
5 yd (back out by removing the check if over 10% of `sg.swap` walks end
stale or `missed`, unflipped: 2 of 101 25N, 1 of 22 25H on fffd5c2d1);
`TAIL_SPLASH_LEAD_MS` 7 s (back out to 0 if a last-phase Ice Tomb lands on
a bot without a beacon: none of 96 25N and 16 25H on fffd5c2d1; `blocked`
can't show it, the sweep drops the zone before blocking).

**Not built:** last-phase heal-range node blocked by tomb A (State item 4);
the free tank at M taking her after a holder death.

**Shared code:** none. **Dead code removed:** none.

**Next window should show:** no Cold hit on a 25H healer carrier
re-picking inside 29.5 yd and no healer death at 2:05-2:14; no healer
killed by Cleave at 0:40-0:48 from a tank-side node; every swap taunt
within 5 yd of T and last-phase breath hits on non-tanks well under 77;
no Tail Smash hit after a splash dodge, 25H at most 0.57 hits a pull, 25N
under 1.13; 25H `cold healers` at 94% or better.

**Verdicts:** r11 in State; the 25H Tail Smash pick holds at 0.57 hits a
pull, its splash remainder picked here, the third round picking it: hits
left next window meet the stuck rule.
