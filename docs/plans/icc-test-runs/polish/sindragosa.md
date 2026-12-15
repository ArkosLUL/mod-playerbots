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
4429 and 4439-4443 the one node lies 4-5 yd off A). Air: stage (4453.0,
2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57, 2497.57
(10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on bb27ea40b** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 21%, 24%; 25H 31%, 51%.
- B: 25N 21%, 29%; 25H 23%, 38%.
- C: 25N 17%, 23%; 25H 26%, 37%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls,
r11 reader):

1. `asphyxiation` 60/60, `spare tombs` 53/60 (25N A9 B9 C8): raid damage on
   tombs (about 90k/s), not the break order, is the limit.
2. `front hits` 56/60 (new): Cleave 3.1 and Frost Breath 3.2 deaths a pull;
   melee at M when she turns onto the free tank there, healers crossing her
   front (r11 fix for heal-range runs; healer carriers: open question).
3. `131 tail smash` 43/60: 25H 28 (92 hits, about half as a Cold lands, r11
   fix), 25N 15 (41 hits, last-phase melee near M and buffet hides).
4. Last phase: `buffet peak` 29/39, `246 breath buttons` 15/27, `last
   covers` 14/37, `245 tomb spots` 12/36, `tomb pace` 11/31, `swap stacks`,
   `healer hide` and `245 B healers` 9.
5. 25H `cold healers` 22/30 (healer carriers whose Unchained Magic drops
   just before the landing: 15 of 36 running on, r11 fix; 20 at their far
   node); `cold drift` 18/60.
6. `tank heal` and `melee flank` 14, `backlash` 13 (25H 11, about 33 hits),
   `tomb victim` 11, `grip hots` 9, `cold hits` and `chilled last` 8, `249
   cloak` 7, `248 melee wear`, `244 unchained last` and `cover deals` 5,
   `cold cover` 4 (25H), `air covers` 4, `rear tombs`, `cold step` and `cold
   aura` 2; `cold button` passes.

**Fixes in place** (verdicts on bb27ea40b)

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
  tombs` fails 2 of 60.
- r9 healers stop their stand walk for a falling tank (197); walks take over
  at once.
- r10 decisions 219 and 209, the re-pick and wait fix, the tombed-holder
  taunt: hold. Healers within 38 yd of the holder at 99% (25N) and 87% (25H)
  of Cold landings (7%), the aura on the holder at 99% (25%), no 25H tank
  dead before 2:00 (8 pulls), `grip hots` 9 fails (28), 25H Backlash about
  33 hits (81), `tomb victim` 11 (15).
- animated (244-246, 248, 249, Tail Smash wait 131): `244 purge` passes,
  `249 cloak` 53/60, `244 unchained last` 34/39, `248 melee wear` 30/35,
  `245 tomb spots` 24/36 at 27-28 yd; the wait cut 25H Tail Smash from 8.2
  hits a pull (50b75b0cb) to 3.1, 25N 1.4 (1.0).
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; a healer carrier's
  Cold run re-picks once Unchained Magic drops; Tail Smash dodge; tail wait
  on Cold and buffet walks; reader `cold button`, `cold cover`, `front
  hits`, `--hits`. Not yet judged.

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
141, 171, 197 and 209 numbers lane-tunable (250). Done call: not done;
baseline f6aff54e5, bb27ea40b 0 clean of 60.

**Open questions**

- Heroic healer carriers' side (r11): a healer carrying Unchained Magic gets
  a node within 38 yd of T, sometimes west of her or ahead of her. When the
  debuff ends it walks straight back to S, east of her, across her front,
  and her Cleave kills it (6 of 30 25H pulls on bb27ea40b). Should healer
  carriers only get nodes on S's side of her breath line, or keep a
  tank-side node until the next Cold or air phase? Recommended: S's side
  only, since the walk back then never crosses her front; the cost is that
  a third healer carrier may stand further from T.

## Round 11 (build bb27ea40b, first window)

**Read:** window reports 25N job 5 and 25H job 6; `--guide` on all 60
pulls; scans of every Tail Smash, Cleave and Frost Breath hit on a non-tank
bot (now `--hits`), the Cold button and cover windows against `sg.defensive`
and `sg.cover`, every heal-range run's side, tank deaths; tracks in
`631_153` (icch13), `631_162` (icch10), icch1.

**Deaths a pull** (25N; 25H): Frost Aura 11.7; 11.7, her melee 4.8; 6.7,
Asphyxiation 4.6; 5.3, Frost Breath 3.9; 2.5, Cleave 3.2; 3.0, Chilled 1.4;
0.8, Ice Tomb 0.8; -, Frost Bomb -; 0.5, Tail Smash -; 0.4, Backlash 0.4;
0.3. 25H healers dead before 2:30: Cleave 11, Frost Aura 11 (mostly tomb
prisoners), Frost Bomb 5, Frost Breath 4, Asphyxiation 3.

**Picked, with root causes**

1. Healers killed by Cleave at 0:41-0:42 (icch13, icch10, icch23, icch26,
   icch6, icch17 two, iccn10 three). Icy Grip drops a healer on her center
   and it takes the nearest heal-range node. With her latched 1.8 yd east of
   the grid's axis, 456 lay 28.7 yd off her, inside 29.5, so 466 west of her
   won: 180 of 837 healer runs went west. After the Cold the walk back to S
   crossed her front 8-13 yd off her, in Cleave's chain off T: Ichnab left
   466 (4444.2, 2509.6) at 0:39.6 and died 11.8 yd off her at 0:42.8
   (`631_153`); `631_162`'s Ichkac made the same walk from its carrier node
   466 (open question). Fix: S's side only; `COLD_HEAL_OUT` 34 to 36 (209
   numbers, 250), so 455 (32.9 yd off her, 30.0 off Tout) and 480/505 back
   the one S node up.
2. 25H Tail Smash, 92 hits, about 45 at 2:13-2:17, 4:03-4:05 and
   5:52-5:55: the smash due during the Cold fires as it lands, when damage
   dealer carriers on their Cold run to nodes behind her (158-164,
   183-189) stand 19-20 yd off the point (icch1 Ichbao 2:14.38). `TailWaitDue` stops
   neither a bot already inside the zone nor a Cold walk. 25N hits: melee at
   or under her in the last phase, buffet hides behind tombs inside the zone
   (iccn28 7:32 five bots, iccn3 6:51 five healers). Fix: `TailDodgeDue`.
3. 25H `cold healers`: 35 of 36 misses are healer carriers latched to their
   Cold run to their own node (375 or 350, about 55 yd east) whose Unchained
   Magic dropped under 4 s before the landing (27 under 2 s). 15 were within
   38 yd of the holder at the drop and kept running (icch1 Ichbae 28 yd then,
   38 at 2:13.1); 20 dropped it at or near their node, 43-63 yd off, which no
   re-pick reaches in time (the third healer carrier's node, open question).
   Fix: `UpdateCold` drops that latch.
4. `cold button` (25H 43 of 101) and `cold cover` (25H 93 of 131, 25N 130
   of 149) were the reader's rule. Every button miss had the ladder noting
   `none` (Divine Protection's 2 min from Cold 1 to Cold 2, Last Stand and
   Shield Wall spent under 40% at 0:02-0:33) or `covered`; most cover misses
   had every external spent at Cold 1 or the first landing, and three
   first-landing misses read the holder before the roles flipped.

**Code** (`Jobs/SindragosaWalks.cpp`; `tailDodge` in
`State/SindragosaState.h`, `IsSgTailDodge` in `Jobs/SindragosaWalks.h`, the
stand action cutting casts for it in `Classes/SindragosaActions.cpp`):

- `HolderSideEscape`: a node's bearing off the breath line shares S's sign.
- `UpdateCold`: a heal-range runner on an `unchained N` run that no longer
  carries unlatches and picks again.
- `TailDodgeDue`: inside 23 yd of the point while the smash is due before it
  could step out plus 1 s (to 6 s past due), a walk to 24 yd off it, straight
  away unless that lies ahead of her center, else sideways at x ≤ 0 in her
  frame, own side first; floor-checked, 12 yd off beacons, from and to
  outside 29.5 yd while she casts the Cold. It ranks after splash, bomb hide
  and beacon walks, before buffet, Unchained and stand walks, and over a
  Cold walk or hold once outside 29.5 yd; `sg.stand` `dodge`.
- `TailWaitDue` now also on a Cold walk outside 29.5 yd and on buffet walks,
  never for a beaconed bot (review: a last-phase beacon Cold run must not
  wait); `TailDodgeDue` skips its floor checks while no exit could be due.

**Reader** (tests): `cold button` grades only where a button was cast or the
ladder offered one, `covered` counting; `cold cover` counts an external held
by any holder in the window and skips windows where every healing priest
and paladin bot had its own on cooldown; new `front hits` line and `--hits`
section. Re-read on bb27ea40b: `cold button` 0/60, `cold cover` 4/60 (25H:
icch15's dealer held by Unchained Magic, icch1's Pain Suppression on the
priest itself, icch30, icch27), `front hits` 56/60.

**Retune and back-out:** `COLD_HEAL_OUT` 34 to 36: back it out if 25N `cold
healers` falls under 95% of healer landings (359 of 361) or a heal-range
runner takes a Cold hit (0 now).

**Not built:** the healer carriers' side (question above); melee at M under
her breath and Cleave when she turns onto the free tank (`front hits`).

**Shared code:** none. **Dead code removed:** none.

**Next window should show:** no healer killed by Cleave at 0:40-0:43 and no
heal-range run west of her (180 of 837); 25H `cold healers` at about 92%
of landings (87%; 263 of 284 with the 15 fixed), 25N no worse; 25H `131
tail smash` under 1.5 hits a pull (3.1) with `sg.stand` `dodge` spans before
the smashes, 25N under 1.4;
`cold button` and `cold cover` passing; `front hits` against 56/60; Cold
hits no worse (8 pulls).

**Verdicts:** r10 holds (State). Animated: `244 purge`, `249 cloak`, `244
unchained last`, `248 melee wear` mostly pass; the Tail Smash wait halved
25H hits but left the Cold-landing smash, picked again here (second round).
