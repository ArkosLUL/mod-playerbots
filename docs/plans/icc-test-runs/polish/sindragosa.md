# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`), tests in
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
as she rises, beacons and lands. Ice Tombs 113k/453k/113k/453k; Asphyxiation
(8% max health per s) starts 22.5 s after the tomb, about as the 4th bomb
lands. Blistering Cold: Icy Grip (33.5 s after the pull, 35-40 s after her
landing descent starts, so 32-37 s after she touches down) pulls everyone
onto her, then a 5 s cast, 25 yd. What kills raids: a tank lost to her melee
(25H: at the opening or after the first Cold), then Frost Aura, Frost Breath
and Cleave on the raid; Asphyxiation in unworn air tombs; Frost Aura on
Mystic Buffet stacks in the last phase; 25H Backlash.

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
A 310°/31, B 235°/31. Air: stage (4453.0, 2484.57), tomb columns x 4426 and
4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07),
(4432.5, 2491.07)).

**Status on f12edcb70** (30 pulls per difficulty, one per pool; 0 clean;
25N in the last phase in 27 of 30):

- A: 25N 22-44%, median 32%; 25H 73-86%, median 82%.
- B: 25N 25-35%, median 27% (98% on f6aff54e5); 25H 80-97%, median 89%,
  two wipes by 0:42.
- C: 25N 21-33%, median 24.5%; 25H 74-93%, median 80.5%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 58/58: the r3 health band sent every hider to one tomb per
   bomb, so the raid wore one tomb at a time (about 14% of a 25-man tomb a
   second) and the last reached the release untouched. r4 spreads hides
   (142).
2. 25H `backlash` 27/30: 575 non-carrier hits (2554 on f6aff54e5), none in a
   grip window; 365 in the air (question 1), 210 on the ground: 107 from a
   cast in flight as Unchained Magic landed (r4 cut), the rest from walks
   across her to the third damage-dealer node or a node re-picked as her
   spot drifts (open: needs a walk round her).
3. 25N `buffet peak` 25/27: ranged and healers at S never hid behind A
   tombs; the floor check raycast from the bot fails along the floor's south
   edge. r4 checks from the tomb.
4. `melee flank` 24/60 (25H A 8, B 10, C 5; 25N A 1): 25H tanks die to her
   melee, B's within 7 s in 5 of 10 (two 41k hits in 1.5 s), A's and C's
   mostly at 0:40-0:50, after the first Cold; Chilled 0-2 at death. Cause
   open: block and crush are in the combat logs, not the traces.
5. 25N `tomb pace` 14/15: last-phase tombs live 25-35 s near full health;
   2-5 deaths to Asphyxiation and Frost Aura after each. Not looked at.
6. `cold hits` 12/58, `cold drift` 11/58, `far side` 8/60 (7 at 25H),
   `swap stacks` 6/27, `air covers` 6/56, `last covers` 5/24, `cold step`
   5/57, `unchained hold` 4/60, `healer hide` 3/17, `heroism` 2/27, `cover
   deals` 2/56, `chilled last` 1/26.

**Fixes in place**

- r1 far side (120): verdict r4 52/60, fails 25H and one 25N A.
- r1 air tombs (117): `air tombs` 58/58.
- r1 Instability (83, 84): `unchained hold` 56/60.
- r1 heal split (85) 60/60, Nitro (114) 50/50, spare AM (118) 11/11.
- r2 holder (wait, T 18, latch while still, drag spot, fly-in stands round
  L): verdict r4 25N `melee flank` 29/30, B included.
- r2 pets off a floored held tomb: open (failure 1).
- r2 reader (`air damage`, `air covers`, `heal split`, `cold drift`,
  `asphyxiation`): `air damage` 58/58.
- r3 tank stance from her fly-in (`icc sindragosa tank stance`): verdict r4
  `opening` 60/60, 25N B median 98% to 27%.
- r3 heroic grip stop (141, `sg.gripstop`) and its cast cut: verdict r4
  `unchained grip` 28/28, non-carrier Backlash hits down 77%.
- r3 last-phase cast cut: verdict r4 holds; every `unchained last` fail left
  was a cast landing 11-434 ms after the phase or Unchained Magic began.
- r3 bomb hides by tomb health (142): verdict r4 failed (failure 1);
  replaced in r4.
- r3 reader: `opening`, `unchained grip`.
- r4 bomb hide spread (142): most health above the floor per latched bot
  plus one, last tomb kept at 75% of the best.
- r4 hide spots raycast from the tomb, 1 yd in up to twice (bomb and buffet
  hides); healer reach measured to the spot.
- r4 heroic carrier cast cut while a non-carrier stands within 23 yd.
- r4 reader `unchained last`: 0.5 s grace for a cast in flight (27/27 on
  f12edcb70).

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Holding non-tanks off her first swing: her first victim comes from the
  zone pull either way; the fix is a tank ready to taunt.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): every bot
  reads the same health, so all pile onto one tomb.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131);
heroic grip stop (141); bomb hides over every held tomb (142). Done call:
not done; baseline f6aff54e5, f12edcb70 0 clean of 60.

**Open questions**

1. Heroic carriers in the air phase: they stage and hide with the raid (no
   grid nodes in the air), so Instability carried from the ground expires
   among it (365 of 575 25H non-carrier Backlash hits on f12edcb70). Choice:
   a carrier with Instability at takeoff keeps its ground node until
   Instability drops, then stages; or leave it. Recommended: keep the node,
   since Instability lasts at most 5 s after its last cast and beacons land
   about 10 s after takeoff.

## Round 4 (build f12edcb70, first window)

**Read:** `w148-sindragosa-25n-job7.md`, `w148-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; `--air` and per-bomb
`sg.hide` of `631_291` (25N A) and the other 25N air phases; `--last`,
`sg.hide` and positions of `631_242`, `631_252` (25N A); cast, Unchained
Magic and Instability rows of every 25N `unchained last` fail; 25H Backlash
hits against casts, walks and nodes (`631_217`, `631_196`); 25H tank deaths
(`postmortem --death`, `631_193`); `EncounterHelpers.cpp:733`
`ValidateStaticFloorPoint`.

**Deaths** (25N / 25H): Frost Aura 392/247, Asphyxiation 196/74, her melee
117/286, Frost Breath 81/127, Cleave 43/107, Chilled 55/32, Ice Tomb 38/13,
Blistering Cold 19/4, Tail Smash 7/13, Backlash 2/18, Frost Bomb 0/3. 25N:
22-28 of each pull's deaths in the last phase, mostly Frost Aura, and 2-5 to
Asphyxiation after each landing. 25H: first death median 0:45, a tank.

**Failures and causes**

- Air hides (`631_291`): bombs 1-4 sent every hider to one tomb each (804,
  805, 806, 807); tomb 808 stood at 100% at the release and its prisoner
  took 12 ticks. `UpdateBombHide` (`SindragosaWalks.cpp:327` at f12edcb70)
  took the nearest hide within 5% of the most health: every bot read the
  same health, and the healthiest tomb was the one nobody had hit yet.
- Buffet hides (`631_242`): melee hid behind tomb 1183 at (4456.2, 2457.7);
  ranged Icnzaq at S (4433.7, 2454.6) never did, healer Icnzae peaked at 12
  without a hide. `FloorSpot` uses `ValidateStaticFloorPoint`, a navmesh
  raycast from the bot (`EncounterHelpers.cpp:746`); from S on the floor's
  south edge it stops short and the hide fails the 1.5 yd tolerance.
  `631_252`: she drifted to (4439, 2471.6), tomb at (4455.3, 2454.1); no
  bot hid at all, the 4 yd hide lying by the edge (unprobed).
- 25H ground Backlash: 107 of 210 hits from a cast begun before Unchained
  Magic landed. `631_217`: Ichxav's Shadow Bolt began 0:13.541, Unchained
  Magic 0:13.777, the bolt landed 0:15.251 (Instability); its walk from S to
  node 316 passed 13 yd from her, and Instability expired at 0:20.237 on 8
  melee. `CutStoppedCasts` (`SindragosaUnchained.cpp:233`) cut only under
  the last phase or grip stop. The rest: walks across her (S to the third
  damage-dealer node, 441, passes 7 yd from her) and nodes re-picked as her
  spot drifts (`631_196` Ichnak 505 to 340, Backlash on
  her at 0:45.5). Not fixed.
- `unchained last` 14/27 (25N): every fail a cast landing 11-434 ms after
  the phase or Unchained Magic began; the duty pass runs every 250 ms and
  reads the phase late, so nothing can cut it. Reader fix.
- 25H tanks (`631_193`): the warrior took two 41.5k hits by 1.6 s. A's and
  C's tanks die 0:40-0:50, after the first Cold, Chilled at 0-2. Nothing in
  the traces points at a bot fault.

**Fix**

- `SindragosaWalks.cpp` `UpdateBombHide`: among reachable hides the best
  (health above the floor + 1) / (bots latched there on this marker + 1),
  nearest on a tie, last tomb kept while it scores 75% of the best;
  `TombFloorPct` moved out of `SindragosaTargets.cpp`'s anonymous namespace.
- `SindragosaWalks.cpp` `HideSpot` / `TombFloorSpot`: the floor raycast runs
  from the tomb, stepping 1 yd in up to twice; `UpdateBuffetHide` uses it
  and measures healer reach to the spot.
- `SindragosaUnchained.cpp` `Crowded`: a heroic carrier's cast is cut while
  a non-carrier stands within 23 yd.
- Reader `unchained last`: 0.5 s grace after the phase or Unchained Magic
  began, two tests.

**Shared code:** none changed.

**Next window should show:** `--air` hides over 4-5 tombs per bomb at 25,
held tombs at 20-35% at the release, `asphyxiation` at most 3 ticks in most
prisoners; `--last` ranged and healers hiding behind A tombs, `buffet peak`
passing in most 25N pulls with `healer hide` no worse; 25H ground Backlash
about halved; `unchained last` passing.

**Verdict on r3:** the stance fixed B (`opening` 60/60, 25N B median 98% to
27%); the grip stop holds (`unchained grip` 28/28, Backlash hits down 77%);
the last-phase cast cut holds up to casts already in flight; bomb hides by
health failed, every bot on one tomb per bomb.
