# Polish history: Sindragosa

Older rounds of [the polish log](../sindragosa.md), oldest first.

## Round 1 (no window; change set fixed by the user)

**Read:** no pulls or traces; the core script (`boss_sindragosa.cpp`
positions, air movement, bomb and tomb timers), the DBC (beacon, tomb, Cold,
Frost Aura, bomb radii and sight flags) and the probed Unchained grid.

**Fix:** decisions 83, 84, 85, 114, 117, 118 and 120 as in Fixes in place;
119 kept. New `Jobs/SindragosaHeals.cpp`; stands cached per latch in
`SgState::stands`.

**Reader:** `--guide` lines `far side`, `air damage`, `air tombs`, `heal
split`, `nitro`, `spare mastery`, `unchained hold`; `unchained last` now
grades every bot carrier.

**Shared code:** none changed.

**Next window should show:** `--guide` `far side` passing (she at x 4423 or
more within 15 s of the pull and each landing), `air damage` in
every air phase, `air tombs` no more tombs than beacons, `heal split` 3 and 2
at 25, `nitro` with no `other`, `unchained hold` and `unchained last` passing
at 25H, `cold hits` 0; `--air` beacons parked on spots 1-6 and every bomb
with hides; no death to Frost Bomb, Blistering Cold or Tail Smash.

## Round 2 (build f094c7a60, first window)

**Read:** `w145-sindragosa-25n-job3.md`, `w145-sindragosa-25h-job4.md`;
traces `631_77` (25N B), `631_88` (25N A), `631_91` (25N C), `631_94` (25H A),
`631_107` (25H B), `631_108` (25H C), `--guide`, `--air`, `--cold`, snapshots,
`act` rows; core `TargetedMovementGenerator.cpp`, `boss_sindragosa.cpp`.

**Deaths** (25N / 25H): Frost Aura 25/28 (mostly after tanks or healers
fell), her melee 17/23, Frost Breath 12 (91) / 14 (107 at 0:11), Cleave
10/7 (88: six at 0:10), Ice Tomb 9/4, Asphyxiation 9/2, Blistering Cold 0/9
(94), Frost Bomb 5 (88) / 0, Chilled 4/1, Backlash 2/2, Tail Smash 0/2.

**Failures and causes**

- Runaway: in 94 the holder's move targets went 4451, 4458, 4465, 4480,
  4492 as her spot re-latched each 3 yd while she followed it; she ended at
  (4472, z 191.8) and the holder fell to z 172. In 108 at 0:40.5 the holder
  walked back from Tout as the Cold ended and she ran 21 yd onto it. At each
  landing the holder walked to the drag spot as she chased: she stopped at
  x 4440-4455. Core: a moving target in melee range gets a contact path.
- `air damage` 0k in 6/6 was the reader: `dmg` rows only record damage to
  players; her snapshot health drops 0.04-0.91% in every air phase.
- `air covers` 3 fails were the reader counting dead or busy paladins (107
  Ichcac dead 0:11; 94 Ichbaa dead, Ichbab carrying; 88 Icnbaa dead, Icnbab
  on cooldown). Now 3 PASS, 3 n/a.
- `heal split` 77: Icncba died at 0:00.004 before any split; 2/2 of 4 is the
  strategy's share for four.
- `cold drift` ≤ 3 yd can't hold: after Tout at 27 she chases to 20.75. Now 8.
- `asphyxiation` "no tick" can't hold under the plan: the first tick comes
  about as the 4th bomb lands. Now ≤ 3 per tomb; still FAIL 6/6 (failure 2).
  Tomb health at the hold's end: 91 air 1 814 0%, 813 89%, 812 83%, 811 81%,
  810 7%; tomb 897 (88) fell from 20% at 1:12.7 to gone at 1:23.9 under
  Ignite, disease, poison and Necrosis procs and the ghoul's Claw.

**Fix:** `SindragosaWalks.cpp` (`WaitsForHer`, `StandKind::Drag`, tanks to
the drag spot after the release), `SindragosaTick.cpp` (latch while still,
2 yd; L while out of combat), `SindragosaCommon.h` (T 18 yd),
`SindragosaTargets.cpp` and `SindragosaActions.cpp` (pet off a floored held
tomb). Reader and tests as in Fixes in place.

**Review:** the holder reaches only x 4407-4413 by her landing (all six
pulls), so a drag spot kept to while she can't chase first moved her at her
first Frost Breath (8.1-10.6 s, 1.5 s), too short a walk from T to the drag
spot: `far side` would fail at the pull. The holder now takes the drag spot
whenever `sg.drag` is `1` and holds still while she chases it: she drags in
steps, each ending within 0.4 s of it standing still inside 20.75 yd.

**Shared code:** none changed.

**Next window should show:** `--guide` `melee flank` ≤ 10%, `cold step`
25-30, `cold drift` ≤ 8 and `far side` passing in every pull; `--stands` the
holder's `hold` after each landing and Cold; her x never past about 4460
before the last phase; no healer dead at 0:00; no Frost Breath or Cleave
death on a non-tank; `--air` hide tombs at or above about 10% at the hold's
end and no cover tomb gone before it; `air damage`, `air covers`, `heal split`
passing.

## Round 3 (build f6aff54e5, first full window)

**Read:** `w147-sindragosa-25n-job7.md`, `w147-sindragosa-25h-job8.md`;
`--guide`, `--air`, `--cold`, `--unchained`, `--tanks` on all 60 traces;
openings of `631_222` (25N B), `631_172` (25H A); `--last` and `sg.hide` of
`631_254` (25N A); Instability rows of `631_256` (25N C); scratch timing of
Backlash against Icy Grip and of her x per pull; core
`boss_sindragosa.cpp` timers; `PlayerbotAI.cpp:336-421` (a casting bot
yields before its tick).

**Deaths** (25N / 25H): Frost Aura 313/309, her melee 154/225, Asphyxiation
155/89, Frost Breath 121 (ground breath 87, mostly B)/105, Cleave 89/85,
Backlash 10/62, Chilled 34/39, Ice Tomb 19/16, Frost Bomb 17/17, Blistering Cold 10/4,
Tail Smash 10/3. 25N B pulls lose healers and melee to her melee at
0:00-0:08 and wipe by 1:27-2:03; A and C first die at 1:13-1:39 to
Frost Bomb, Asphyxiation and Frost Aura as the first air phase ends.

**Failures and causes**

- B opening: `631_222` holder Icnfaa (warrior) `icc sindragosa taunt`
  FAILED at 0:00.024, Defensive Stance first cast 9.368, her first tank
  victim 13.2 s; her victims a pet, healer Icnfac (dead 3.0 s), melee. Every
  B pull: stance at 2.5-9.6 s, bear form at 1.7-11.4 s: the stand walk
  (`ACTION_RAID + 2`) outranks the class stance (`ACTION_HIGH + 9`), and
  Taunt and Growl need them. Same fix as Festergut and Blood-Queen.
- 25H Backlash: 1952 of 2554 non-carrier hits within -1..+9 s of a grip;
  carriers keep casting into the grip (decision 141).
- `unchained last` (`631_256`): Incinerate started 5:42.2 lands 5:43.5 (last
  phase 5:43.07); Chain Heal 6:28.1 lands after Unchained Magic at 6:29.87;
  Heroism by carrier Icndan at 5:43.073. The hold blocks new casts only, and
  a casting bot runs no tick, so another bot's duty pass must cut it.
- Air tombs (`631_263` `--air`): bombs 1-4 hide behind 1-2 tombs; held tombs
  end at 0-97%, prisoners take 0-22 ticks.
- Last phase (`631_254`): she at x 4437.4; one hide window (tomb 1161,
  6:21.9-6:30.9), peaks 5-15 for the rest; A at 310°/31 off her lands its
  hide near (4460, 2458), likely off the floor. Not fixed.

**Fix**

- `SindragosaTanks.cpp` `GetSgTankStance`, node `icc sindragosa tank stance`
  at `ACTION_RAID + 12` in the between-pulls block, gated on
  `IsSgPresent` (her fly-in on).
- `SindragosaTick.cpp` `UpdateGrip`: grip due at pull + 33.5 s or touchdown +
  32 s, `sg.gripstop` from 6.5 s before it until her Cold cast ends (review:
  landing + 35 s left 3.6 s, under Instability's 5 s, before grips that
  came 32.1 s after the bots saw her land on f6aff54e5);
  `SindragosaUnchained.cpp` `UpdateHolds` holds heroic carriers through it
  and reads the last phase from her live state; `CutStoppedCasts` requests
  an interrupt of a carrier's preparing cast under either stop.
- `SindragosaWalks.cpp` `UpdateBombHide`: among floor hides, the nearest
  within 5% of the most health reachable 1 s before the blast, else the
  nearest.
- Reader `opening` and `unchained grip`, with tests.

**Shared code:** none changed.

**Next window should show:** `opening` PASS in every pull, B's 25N median
near A's and C's; `melee flank`, `far side`, `air damage` passing on B;
`unchained grip` 0 unstable and `backlash` hits cut by about three quarters
at 25H; `unchained last` PASS; `--air` hides over 3 or more tombs per air
phase, held tombs at 20-30% at the release, `asphyxiation` at most 3 ticks.

**Verdict on r2:** the holder fix holds where a tank holds her (25N A and C
`melee flank` and `far side` 40/40, no runaway before the last phase); the
B and 25H flank failures come from the opening and tank deaths, not the
chase.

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
