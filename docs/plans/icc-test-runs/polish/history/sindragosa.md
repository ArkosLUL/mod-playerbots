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

## Round 5 (build 5d8570dba, first window)

**Read:** `w149-sindragosa-25n-job7.md`, `w149-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; `--unchained` on all 30
25H traces, Backlash hits against Instability drops, takeoffs and
`sg.unchained` nodes (`631_180`, `631_211`); snapshot tomb health, damage on
tombs against damage on her per class and the tomb multiplier's vetoes over
the 25N air phases; deaths of the 57 25N last-phase beacons (`631_243`);
25H tank deaths (`postmortem --death`) and melee flank samples.

**Deaths** (25N / 25H): Frost Aura 316/281, Asphyxiation 256/82, her melee
132/287, Frost Breath 89/127, Cleave 52/92, Chilled 48/34, Ice Tomb 16/11,
Backlash 10/15, Blistering Cold 11/0, Tail Smash 3/8, Frost Bomb 0/3. 25N:
first deaths at 1:35 as the first air phase releases, Asphyxiation 8.5 and
Frost Aura 10.5 a pull. 25H: first death median 0:44, her melee 9.6 a pull.

**Failures and causes**

- Air tomb wear: the raid dealt 83-93k a second to tombs against the 109k
  five 652k tombs need to reach 20% in the 24 s to the release, leaving them
  at 25-75%. `IccSindragosaTombMultiplier` zeroed DoTs (`MostlyPeriodic`) on
  a held tomb at any health and area damage within 12 yd of one (vetoes:
  corruption, immolate, serpent sting, death and decay, blood boil,
  consecration, divine storm, fan of knives, volley, seed). In the air these
  classes dealt tombs a fraction of their damage on her: hunters 2.8 against
  8.1k a second, retribution 4.4 against 9.0, balance 3.5 against 7.0, shadow
  2.8 against 7.5, warlocks 4.5 against 7.5. Spread wear leaves every
  prisoner a partly worn tomb, where one-tomb wear freed most.
- 25H Backlash, 486 non-carrier hits: 308 in the air (A 134, B 62, C 112).
  Carriers cast at 47-49.9 s, she took off at about 49.9 s, and
  `AssignUnchained` dropped every node in the air, so they walked to the
  stage carrying Instability (`631_180`: 34 hits, all in the air). On the
  ground 160 came from a carrier walking, Instability up, to a node re-picked
  by the usual ranking (nearest S) once her drift fouled its own
  (`631_211` Icidaf, node 375 to 589, 13 hits); 17 at a node, 1 without one.
- Last-phase beacons: 25 of 57 died before their tomb landed, mostly to the
  14.7k Ice Tomb hit (`631_243`: a hunter at 39% as it landed), so 4 of 20
  last phases had no tomb to hide behind. `GetSgHealTarget` ranked the raid
  side by health under `MediumHealth` only.
- 25H tanks: a 59k warrior takes 38-39k hits with no heal landing in the
  first 1.6 s; the melee flank fails come from the opening and from the
  window after a holder dies, her victim the free tank at M. Nothing in the
  traces shows a bot fault; question 2.
- `cold drift` (25N iccn26 26 yd, iccn24 20 yd): not looked at.

**Fix**

- `SindragosaUnchained.cpp` `AssignUnchained`: in an air phase a heroic
  carrier keeps its node while it holds Instability and drops it after
  (149); on the ground an unstable carrier whose node fouls, or with none,
  takes the clear node nearest itself, healers too, until Instability drops
  (`SgState::unchainedNear`). `UpdateHolds` and `CutStoppedCasts`: heroic
  carriers hold and have casts cut in an air phase.
- `SindragosaTargets.cpp` `GetSgHeldTombs` marks a held tomb worn at its
  floor plus 25 points; `IccSindragosaTombMultiplier` zeroes DoTs and area
  damage only near worn tombs.
- `SindragosaHeals.cpp` `GetSgHealTarget`: raid healers take a beaconed
  non-tank first, under `AlmostFullHealth`.
- Reader `--unchained`: Backlash hits on non-carriers by where the carrier
  stood (air, a node re-picked within 6 s, its node, none), a test.

**Shared code:** none changed.

**Next window should show:** 25H `--unchained` no hits in the air and few
from re-picked nodes, Backlash deaths down; `--air` held tombs below 25-75%
at the release, 25N Asphyxiation deaths under 6.5 a pull and more pulls in
the last phase, `air damage` still passing; 25N last-phase beacons alive to
their tomb, `buffet peak` under 11 of 20; `tomb pace` passing in some pulls.

**Verdict on r4:** the bomb hide spread spread (four or five tombs per bomb)
but failed its aim in A, B and C: `asphyxiation` 10/10 each, 25N
Asphyxiation deaths 6.5 to 8.5 a pull. Hide spots from the tomb hold:
`buffet peak` 25/27 to 11/20 (A 3/7, B 5/8, C 3/5), `healer hide` no worse
(3/16). The heroic crowded cast cut held its target, ground hits 210 to 178
with at most 17 left at a node (107 from casts in flight), but `backlash`
still fails 10/10 in A, B and C on air and re-pick hits. The `unchained
last` grace holds (0/20).

## Round 6 (build 852104884, first window)

**Read:** `w150-sindragosa-25n-job7.md`, `w150-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition, and the new lines as a
baseline; `--unchained` on the 30 25H traces; air tomb snapshot health at the
3rd blast and the release, prisoners' release delay and ticks over the 25N
air phases; last-phase beacons dead before their tomb; 25H tank deaths in the
first 15 s (`postmortem --death`, `631_178`) and the 25N C opening wipe
(`631_263`).

**Deaths** (25N / 25H): Frost Aura 355/295, her melee 180/230, Asphyxiation
169/87, Cleave 95/80, Frost Breath 85/137, Ice Tomb 29/27, Chilled 28/50,
Tail Smash 4/14; 25N Blistering Cold 12; 25H Backlash 11, Frost Bomb 5. A
pull: 25N Frost Aura 11.8, her melee 6.0, Asphyxiation 5.6 (8.5); 25H Frost
Aura 9.8, her melee 7.7 (9.6), Frost Breath 4.6.

**Stuck, nothing picked:** `asphyxiation` (r3, r4, r5) still fails 56 of 59
and `backlash` (r3, r4, r5) 17 of 30 25H, so both are stuck and no failure is
picked, as in Putricide's and Rotface's stuck rounds. The round builds only
the user's decisions 171 and 172 and the reader lines that judge them.

**Failures and causes** (not picked)

- Air tombs: 25N tombs stand at median 60% at the 3rd blast and 37% at the
  release (46% on 5d8570dba), 25H 58% (62%); prisoners are freed 9.1 s (25N)
  and 7.2 s (25H) after the release, median 10 and 8 ticks, unchanged. The
  4th marker is live 0.5 s after the 3rd blast, so the 4th bomb's hides are
  known then, about 6 s before the release.
- 25H Backlash, 98 non-carrier hits: 54 at a node (17 on 5d8570dba), 38 in
  the air (A 22, B 0, C 16), 6 from a re-picked node.
- 25H opening: in 6 pulls a tank died at 0:01-0:15 to two of her swings,
  33.6k and 25.4k, before any heal landed (`631_178`: a 59k warrior, its own
  Shield Wall held by the tank defensive hold at 40.57%); the other early tank
  deaths come at 0:40-0:47, after the first Cold.
- `631_263` (25N C) wiped at 98%: her first swings went to melee and healers,
  and no tank held her until 0:34.7, though the holder's taunt went out at
  0:00.05.
- Last-phase beacons: 37 of 91 died before their tomb landed (A 15/35, B
  11/21, C 11/35).

**Fix** (decisions 171, 172)

- `SindragosaWalks.cpp` `UpdateKeptTombs` (`RefreshDuties`): once three of an
  air phase's markers have blasted and one is live, keeps
  (`SgState::keptTombs`, `sg.tombkeep`) the air tombs with a hide from it,
  prisoners out of danger first, then others, healers, tanks, then the
  healthiest; half the air tombs, at least two. `UpdateBombHide` re-picks a
  hide among the kept. `SindragosaTargets.cpp` `AirBreakable`: an unkept air
  tomb is no longer held, and ranged break it in sight unless a bot hides
  behind it from the live bomb.
- `SindragosaSupport.cpp` `GetSgFlyInShieldTarget`, a pre-pull node: through
  her fly-in, healer bots put Power Word: Shield, Renew, Rejuvenation,
  Lifebloom or Riptide on each tank in reach and sight, the holder first; a
  paladin's Sacred Shield on the first only.
- `SindragosaTanks.cpp`: the first 10 s of the pull on the ground are a tank
  button window for the holder and her victim, physical buttons only; a human
  tank is called the same.
- Reader: `--air` kept tombs, hides and spares; `--guide` `fly-in hots`,
  `opening button`, `spare tombs`; tests.

**Shared code:** none changed.

**Next window should show:** `spare tombs` passing, most spares broken by
the release, prisoners freed sooner with fewer ticks, 25N Asphyxiation deaths
under 5.6 a pull; `fly-in hots` and `opening button` passing; fewer 25H tank
deaths in the first 15 s and `melee flank` under 26 of 30.

**Verdict on r5:** the heroic air hold cut 25H air Backlash 308 to 38 (B 0)
and the nearest re-pick cut re-pick hits 160 to 6, both on aim, but `backlash`
still fails 17 of 30 (A 6, B 5, C 6) on node and A and C air hits. The wear
line lowered held tombs at the release (25N 46% to 37%, 25H 62% to 58%) and
25N Asphyxiation deaths fell 8.5 to 5.6 a pull, but ticks per prisoner held
at 10 and 8 and `asphyxiation` still fails in A, B and C. The beacon-first
heal failed: beacons dead before their tomb 44% to 41%, `buffet peak` 11/20
to 17/27. `tomb pace` now passes 5 of 17.

## Round 7 (build 347e9b710, first window)

**Read:** `w151-sindragosa-25n-job7.md`, `w151-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; 25H Backlash by the
carrier's spot and the victim's `sg.stand`; air tomb damage a second from
landing to the 3rd blast, the release, touchdown and the last prisoner out;
prisoners still tombed at touchdown and Asphyxiation deaths by time from it
(25N); spare tombs' health at the latch and the release; her first swings
and the events before them (25H); `opening button` fails.

**Deaths** (25N / 25H): Frost Aura 390/273, her melee 131/239, Frost Breath
89/170, Cleave 75/103, Asphyxiation 140/79, Chilled 43/33, Ice Tomb 36/14;
25N Blistering Cold 26, 25H Backlash 12. A pull: 25N Frost Aura 13.0,
Asphyxiation 4.7 (5.6), her melee 4.4 (6.0); 25H Frost Aura 9.1, her melee
8.0 (7.7), Frost Breath 5.7.

**Picked:** 25H Backlash on stage walkers (the stuck rule waived, decision
187) and the 25H opening's first swing (part of `melee flank`). Asphyxiation
(waived in decision 188's form): its cause is a plan change, question 1.

**Causes**

- Stage walk Backlash: at takeoff carriers still unstable keep their ground
  node (149), mostly node 531 (4459.2, 2459.6) and 505/506; everyone else
  walks from S or M to the stage, a straight line passing 18.7-19.7 yd off
  that node with her drifted north, inside Backlash's 20 yd, as the
  Instability drops 1.2-4.6 s into the air phase. All 70 victims noted
  `sg.stand` `stage`; in 60 the carrier stood 24 yd or more off the stage
  itself, so only the walk crossed the splash. The stand wait covered beacons
  only.
- Opening first swing: in 5 25H pulls (`631_179` icch12 C, icch10 A, icch23
  B, icch2 B, icch4 A) a melee warrior at M, 17 yd from L and inside her
  reach, took `sg.target` `boss` at 0:00.03 with `icc.opener` `hold`. The
  shared opener's hold multiplier lets the first pick through so melee run
  in, so its auto attack landed (Trauma and Deep Wounds procs at
  0:00.07-0:00.13) before the holder's taunt, and her first swing at
  0:00.10-0:00.13 (60-75k) killed it. 25N: 30 of 30 first swings on a tank.
  The rejected idea "her first victim comes from the zone pull either way"
  was wrong here; dropped.
- Asphyxiation, not picked: tomb damage a second 92k landing to the 3rd
  blast, 109k to the release, 91k to touchdown, 50k after it, when 72% of
  melee and 91% of tank damage moves to her. 25N: 3.3 of 5 prisoners still
  tombed at touchdown, 42% of ticks after it, 116 of 140 deaths after it
  (median 5 s). Even at 100k a second, five 652,626 tombs outlast 3 ticks.
- Spare tombs: fired on (25N 244 of 282) but at the latch a median 48%
  (kept 62%) and 33.5% at the release 5.6 s later; dead by it 25N 14 of 282,
  25H 2 of 110.

**Fix**

- `SindragosaTargets.cpp` `ResolveTarget`: a DPS bot gets no target
  (`sg.target` `opener`) while `IsRaidOpenerHeld(ICC_OPENER, her)`; the
  target hold `Block` keeps the other pickers off her until a tank has held
  her 2 s (5 s cap).
- `SindragosaUnchained.cpp` `AssignUnchained`: heroic, `SgState::unstable`
  lists living untombed members holding Instability; `BacklashHazards` gives
  their positions but the bot's own. `SindragosaWalks.cpp` `UpdateWalks`: a
  stage walk also waits (`sg.stand` `wait`) while its straight walk passes
  within `BACKLASH_KEEP` (23 yd, moved to `SindragosaCommon.h`) of one.
- Reader: `--guide` `first swing`; `--unchained` splits air hits on bots
  walking to the stage (`stage walk`); tests.

**Shared code:** none changed (`ICC_OPENER` and `IsRaidOpenerHeld` used as
they are).

**Next window should show:** 25H `first swing` 30 of 30, no melee dead at
0:00; `--unchained` `stage walk` near 0 and 25H non-carrier hits well under
129, with no more Frost Bomb deaths from a later stage arrival.

**Verdict on r6:** 171 kept 2-3 tombs per air phase and the spares were
fired on, but almost none died by the release (25N 14 of 282, 25H 2 of 110),
so its aim failed; 25N Asphyxiation deaths still fell 169 to 140, ticks per
prisoner 10 to 9, prisoners freed 8.9 s after the release (9.1). 172:
`fly-in hots` 60/60, `opening button` 52/60, 25H tank deaths in the first
15 s 6 to 3 (the 3 at 3.2-3.7 s walking to the drag spot, three 33-45k
swings with only HoTs landing). 25H Backlash rose 98 to 129, air hits 38 to
70, all on stage walkers.

## Round 8 (build ab30657c7, first window)

**Read:** `w152-sindragosa-25n-job7.md`, `w152-sindragosa-25h-job8.md`;
`--guide --air --unchained --tanks` on all 60 traces, tallied per
composition; per touchdown her spot, facing and victim and each air tomb's
angle off her facing (scratch); each 25H Backlash of 3 or more with its
carrier's node notes, moves and casts; the 25H openings: the holder's hits
and the healers' casts and movement.

**Deaths** (25N / 25H): Frost Aura 344/249, her melee 152/268, Asphyxiation
186/81, Frost Breath 101/125, Cleave 60/107, Chilled 39/46, Ice Tomb 33/21;
25N Blistering Cold 25; 25H Frost Bomb 12, Tail Smash 12, Backlash 9. A pull:
25N Frost Aura 11.5, Asphyxiation 6.2 (4.7), her melee 5.1; 25H her melee
8.9, Frost Aura 8.3, Frost Breath 4.2.

**Picked:** decision 196 (`asphyxiation`); 25H Backlash splashing 9-18 at
once (decision 187).

**Causes**

- Asphyxiation: at touchdown melee DPS take her at once (`631_270`: 6 of 8 on
  her at +2 s) while 3.6 prisoners a 25N landing are still tombed. Of 137
  landings 117 had an air tomb in her back half 2 s after touchdown, 1.4 a
  landing: the x 4426 column at 90-112° off her facing once she stops at x
  4426-4431, and the H tomb behind her. She touched down facing south in 1 of
  4 `631_270` landings and turned to her victim within 1 s.
- Backlash, 63 of 102 hits in 5 pulls:
  - Instability before the first pick: an Arcane Blast finished 95 ms after
    Unchained Magic landed (`631_191` Ichcah 0:11.895; `631_161`, `631_181`,
    `631_198`, `631_199` alike). The pick for a carrier holding it is the
    clear node nearest itself but, for damage dealers, within 46 yd of her
    (`PickUnchainedNode`); S and the escapes keep the near ring, so it lies
    across her: node 466 57 yd off (`631_161`, walk ends by T), node 316
    across L (`631_198`, 9 hits on M at 0:15.1).
  - Re-picks walked the old way: her drift fouls the node, the new one lies
    across the raid (`631_191` 376, 505, 315; `631_162` 375, 314, 225), and
    `WalkTo`'s new COMBAT move is refused by the move gate
    (`IsWaitingForLastMove`, `move` `r wait`, `hms` up to 4.5 s), so it keeps
    to the old node: 18 and 15 hits.
  - Heals cast once clear: `631_184` Ichfae, re-picked across S while clear,
    healed three times walking (0:16.0-0:18.5); its Instability ran out at
    0:23.45 inside S: 17 hits.
- 25H opening (question 2): in every pull all five healers walk to S for the
  first 3-4 s, casting only HoTs; `631_184` Ichfaa took 35k, 36k and 34k at
  0:00.1, 0:01.7 and 0:03.1 with one 10k heal.
- Spare tombs, not picked: ranged focus the lowest spare, so one of three
  goes unfired and none dies by the release; 196 adds melee after touchdown.

**Fix**

- `SindragosaTick.cpp` `UpdateRearTombs`: on the ground, air tombs 90° or
  more off her line to her victim (else her facing) go in
  `SgState::rearTombs`. `SindragosaTargets.cpp` `RearTombPick`: melee DPS
  bots not hiding, braked or chilled too, take the nearest after danger and
  prisoner role (`sg.target` `rear`); `SindragosaWalks.cpp` `StandFor`: no M
  stand while their pick is one (review: a human skull on her keeps M).
- `SindragosaUnchained.cpp` `PickUnchainedNode`: a carrier holding
  Instability takes the nearest clear node at any distance from her.
  `SindragosaWalks.cpp` `UpdateWalks`: heroic, one holding Instability with
  nobody within 23 yd stops while its straight walk passes within 23 yd of a
  non-carrier (`sg.unchained` ` wait`, halted by the stand action).
- `SindragosaActions.cpp` `WalkTo`: a walk whose spot moves clears its own
  last move, so the new one goes out at once (every Sindragosa walk).
- Reader: `--guide` `rear tombs`, an `--air` landing line; tests.

**Shared code:** none (`IccSindragosaBossWalkAction` is hers).

**Next window should show:** `rear tombs` passing in every pull, `--air`
landing lines with melee DPS on the rear tombs and those prisoners out
sooner, 25N Asphyxiation deaths under 6.2 a pull; 25H no Backlash of 9 or
more at once, re-picked hits well under 58, `backlash` under 17/30; `far
side` and `cold step` no worse from walks turning at once.

**Verdict on r7:** on aim. The opener hold: 25H `first swing` 25/30 to
30/30, no melee dead at 0:00 (25N 28/30, two healers took her first swing at
0:00.1). The stage walk wait: Backlash on stage walkers 70 to 6, 25H
non-carrier hits 129 to 102, `backlash` 21 to 17 of 30.

## Round 9 (build eb505e4c1, first window)

**Read:** `w153-sindragosa-25n-job7.md`, `w153-sindragosa-25h-job8.md`;
`--guide --air --unchained --tanks --stands` on all 60 traces, tallied per
composition; per landing the prisoners and their ticks against ab30657c7;
each 25H Backlash with its carrier's pick, Instability aura and moves; the
25H openings: the holder's hits, the healers' distance and actions; every
`move` refused by the gate behind another of her walks (scratch); healer
carriers' distance to the holder.

**Deaths** (25N / 25H): Frost Aura 374/305, her melee 158/224, Asphyxiation
165/86, Cleave 81/137, Frost Breath 78/101, Chilled 52/38, Ice Tomb 34/11;
25H Frost Bomb 17, Backlash 13; 25N Tail Smash 8, Blistering Cold 6. A pull:
25N Frost Aura 12.5, Asphyxiation 5.5, her melee 5.3; 25H Frost Aura 10.2,
her melee 7.5, Cleave 4.6.

**Picked:** decision 197 (the 25H opening); 25H Backlash on the holder
(decision 187); her walks held by the move gate.

**Causes**

- 25H opening: `631_176` Ichyaa took 29k, 35k and 33k at 0:00.1, 1.6 and
  3.4 and died at 0:03.388; under 50% from 0:01.7 while all five healers,
  24-25 yd off, ran `icc sindragosa stand` until 3.2 s. The new `tank heal`
  line fails 29 of 30 25H pulls.
- Backlash on the holder, 9 hits. In 5 pulls Instability landed 57-274 ms
  after the carrier's role pick (`631_218` Icibab 57 ms, node 466;
  `631_196` 116 ms, 441; `631_209` 274 ms, 395, 3 hits; `631_199` 211 ms,
  491; `631_176` 235 ms, 466): `AssignUnchained` re-picked only on a fouled
  node, so it kept its role node 25-32 yd from T and walked past the holder
  unstable. In `631_205` a waiting carrier (`spot 516 wait`) cast to 3
  stacks: the wait held its walk, not its casts.
- Move gate: `631_190` Ichwba's unchained walk to node 189 was refused
  (`ok 0`, `r wait`) for 4.3 s behind its own stand move, so it kept
  walking to S and splashed 6 stage walkers at 0:51.672. r8 cleared the gate
  only when a walk's own spot moved. Window totals (`--stands` gate lines:
  refusals, time held, holds of 1 s or more): 25H unchained after stand
  209, 199 s, 60; stand after unchained 208, 186 s, 70; 25N stand after
  splash 231, 202 s, 47; buffet hide after splash 247, 189 s, 51; buffet
  hide after stand 149, 119 s, 36.
- Healer carriers out of reach (question 3): damage-dealer carriers take
  nodes 466, 441, 491, 505, 506, 516, 531 first.
- Asphyxiation: no new bug; the limit is tomb wear (item 1).

**Fix**

- `SindragosaWalks.cpp` `FallingTank`, `UpdateWalks`: a healer bot on its
  stand walk (not parked at its stand, which keeps its heal side), not
  unchained-held or beaconed, with a live, untombed tank under 50% within
  38 yd and sight, stops (`SgBotState::tankHeal`, halted,
  `sg.stand` `heal`); `SindragosaHeals.cpp` `GetSgHealTarget` returns that
  tank first.
- `SindragosaUnchained.cpp` `AssignUnchained`: a carrier whose Instability
  differs from its pick's re-picks (the nearest node once unstable);
  `UpdateHolds`, `CutStoppedCasts`: a waiting carrier holds and cuts casts.
- `SindragosaActions.cpp` `WalkTo`: a walk whose last move another of her
  walks booked (`SgBotState::booked`, `SetSgWalkBooked`/`GetSgWalkBooked`
  in `SindragosaState.cpp`) clears it and goes out at once.
- Reader: `--guide` `tank heal`, `--stands` gate lines; tests.

**Shared code:** none (`IccSindragosaBossWalkAction` is hers).

**Next window should show:** `tank heal` passing in most pulls and no 25H
holder dead in the first 5 s; no Backlash on the holder from a carrier's
node walk, `backlash` under 13/30; the `--stands` gate lines near empty;
`far side`, `cold step` and `healer hide` no worse from walks taking over at
once (watch for a bot flicking between two walks).

**Verdict on r8:** on aim. 196: `rear tombs` 49/51; 25N prisoners past 12
ticks 31% to 24%, median out after landing 5.0 to 4.8 s, latest 21.2 to
14.9 s; still tombed at a landing 25N 3.61 to 3.57, 25H 2.82 to 3.39,
because the tombs outlast the damage. Carrier rules: 25H non-carrier hits
102 to 26 (re-picked walks 58 to 7), `backlash` 17 to 13 of 30. Walks
turning at once: `far side` 5 to 3 fails, `cold step` 5 to 5.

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

## Round animated (animated guide, no window)

**Read:** `g-guides.PLAN.md` round 2; `tactics/sindragosa.md` (rows checked
against the code); decisions 244-251; `facts/sindragosa.md` Gaps 1 (Tail
Smash); `--guide` on 25N `631_289`, `631_276` and 25H `631_249`, `631_232`
(50b75b0cb) for the new lines' baselines; `postmortem --coverage "icc
sindragosa"` on `631_289` and `631_249`.

**Tactics changed**

- 244, `Jobs/SindragosaUnchained.cpp`: a normal last-phase carrier latches
  its stop at 2 Instability (`UNCHAINED_LAST_STACKS`), a heroic one stays
  silent; under her 8% (`UNCHAINED_FREE_PCT`) every carrier casts freely.
  `LastPhasePurge`/`UpdatePurge`: a holy paladin healer without Forbearance
  casts Divine Shield, a mage without Hypothermia Ice Block (cancelled at
  once), once a pull, skipped when beaconed or tombed; new node `icc
  sindragosa purge` (`ACTION_RAID + 12`).
- 245, `Jobs/SindragosaCommon.h` `TOMB_SPOTS`: A 310°/27, B 235°/28 (23.3 yd
  off the Tail Smash point); `UpdateCold` sends a last-phase beaconed bot
  whose spot lies over 26 yd off her straight to it (`sg.cold beacon`);
  `UpdateBuffetHide`: raid healers hide behind any newest tomb, tank healers
  only in reach.
- 246, `Jobs/SindragosaTanks.cpp`: `DEFENSIVE_BUFFET_STACKS` 5 to 3.
- 248, `Jobs/SindragosaTargets.cpp` `WearsLastTomb`, `LastTombPick`: a
  last-phase melee DPS bot that is chilled or hiding behind the newest tomb
  takes it to its floor (`sg.target wear <tomb>`); `StandFor` keeps it off its
  stand.
- 249, `UpdateHolds`: a rogue at its Chilled stop with Cloak of Shadows ready
  casts it through the purge node and keeps attacking.
- Tail Smash (131, facts Gaps 1): `State/SindragosaTick.cpp` `UpdateTail`
  predicts her next smash (21 s after the pull, 17 s after a touchdown, 23 s
  after each cast); `Jobs/SindragosaWalks.cpp` `TailWaitDue`: a stand or
  carrier walk crossing 23 yd of the point behind her waits while the smash
  is due before it could clear (`sg.stand tail`); never the holder, swapper
  or a bot holding Instability.
- Reader: `131 tail smash`, `249 cloak`, `244 unchained last` (normal ≤ 2,
  heroic none), `244 purge`, `244 free cast`, `248 melee wear`, `245 tomb
  spots`, `245 B healers`; `246 breath buttons` takes the victim from the
  breath's `dmg` rows (her cast row names none, so it read n/a in every
  pull), own button from 3 stacks, external from 5; tests.

**Answers replaced:** 84 on normal (by 244). Boss-doc lane choices: tank
buttons from 5 to 3 stacks (246), tomb spots 31 to 27/28 yd and healer
hides only in reach (245).

**Not built:** taunt from behind a tomb (246 declines); seven healers (220);
211 waits on 209; guide rows 5, 7, 19 don't apply on this server or roster.

**Dead code removed:** none. 84's all-carrier stop was replaced in place;
the `--coverage` NEVER nodes are the drake pull's, Hand of Freedom, tank
stance and 25N `unchained magic`, all live mechanics that did not fire.

**Shared code:** none.

**Review.** The touchdown smash was timed from her descent start, 3 s late
(`TAIL_LANDED_MS` 19 to 16 s). A chilled melee hiding behind an older tomb
took the newest, out of its reach; it now wears only the tomb it hides
behind. `245 tomb spots` 25-31 yd passed the old 31 yd spots (21 of 38 window
156 tombs read 31.0), now 25-30; `244 unchained last` passed silent normal
carriers, now fails when none stacks.

**Next window's `--guide` should show** (baselines on the four pulls above,
25N then 25H): `131 tail smash` 0 hits (0, 1; 7, 4); `249 cloak` passing (0
of 23, 26; 22, 17 stops); `244 purge` passing (0 of 2, 0 of 1; n/a twice);
`244 unchained last` worst ≤ 2 on normal, none on heroic (both 25N fail, their
carriers silent; both 25H pass);
`244 free cast` graded once she reads under 8% (n/a all four); `248 melee
wear` wear picks and no chilled waits (5 waits on `631_289`, n/a three);
`245 tomb spots` at 27-28 yd (31.0 on `631_289`); `245 B healers` passing
(0 of 1 on `631_289`); `246 breath buttons` passing (1 of 3, 0 of 1; n/a
twice); `tomb pace`, `buffet peak` and `healer hide` no worse.

**Verdict on r10:** not judged; 50b75b0cb carries it, so the next polish
round judges r10 and this round together.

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

## Round 15 (build ba5375e96, first window)

**Read:** window 163 reports 25N job 3 and 25H job 4; `--guide`, `--tail`,
`--last`, `--hits`, `--tanks`, `--cold`, `--air`, `--unchained` on all 60
pulls; scans of deaths below the floor, Frost Bomb deaths against tomb stays
and `sg.stand`, the height of 65,741 Sindragosa walk targets, Frost
Resistance Aura rows; tracks icch10 (631_61), icch13 (631_100), icch5,
icch17, iccn17; a replay of the stage walk on icch10 and icch13 positions.

**Deaths a pull** (25N; 25H): Frost Aura 9.5; 9.5, her melee 5.3; 8.0,
Asphyxiation 4.3; 5.1, Cleave 4.0; 3.2, Frost Breath 2.9; 3.1, Chilled 1.9;
0.7, Blistering Cold 1.3; 0.4, Backlash 0.9; 0.4, Ice Tomb 0.6; 0.4, Frost
Bomb -; 1.1.

**Verdict on r14** (floor height check): holds in A, B and C at 25N and
25H. `balcony floor` fails 1 of 60 (59 of 117): iccn17's four 25N deaths at
(4437.1, 2445.2, z 199.5) stood alive 6-20 s on a lower step and died to her
at the wipe, so the line now reads z 150 and passes all 60. No Sindragosa
walk target lies under z 199. 25N Frost Aura 12.4 to 9.5 a pull, Cleave 2.0
to 4.0. Back-outs not met: no fall, so `EDGE_KEEP` stays 2; no walk target
off the balcony, so `FLOOR_Z_SLACK` stays (`--stands` carries no positions
to show a stand moved off its spot).

**Picked: 25H Frost Bomb** (32 deaths, 23 pulls; 25N none). `--air` bomb
deaths (new): 22 bots on `sg.stand` `wait` as the marker dropped, all at an
air phase's first blast (1:07, 2:57, 4:47); 7 prisoners freed 0.2-1.6 s
before the 4th blast; 2 killed in their tombs; 1 on the stage.

The waits: heroic healer carriers held on their node into the air (149)
start for the stage about 2 s in. The straight walk from S's side crosses
the beacon columns, so `UpdateWalks` yields the stand (`beaconYields`,
`SindragosaWalks.cpp`) through the 7 s beacon window; the tombs land, the
marker drops 0.3 s later and the hide lies 40+ yd off. icch10 (631_61)
Ichkae waited 50.3-62.0 s, died at 67.2 s at (4425.2, 2464.7); icch13
(631_100) waits match beacons at 164.4 and 274.4 s. The frees: spares and
asphyxiating tombs break at any time (`AirBreakable`,
`SindragosaTargets.cpp`); icch5 Ichfaa was freed 1.6 s before the blast and
died short of its hide at (4441.1, 2486.3). At 25N 12 prisoners freed within
3 s of the 4th blast all lived. The tomb shields its prisoner: 174 of 176 25H
prisoners tombed through a blast lived, 1 of 8 freed under 2 s before one.

**Fix 1** (bug, every mode, `StageDetour`): a stage walk a beacon blocks
heads for a point 12-30 yd east or west of the stage (every 3 yd), on the
floor, 12 yd clear of every beaconed player and spot with a clear leg to it,
shortest walk via it first; with none it waits as before. The replay: from
about 3 s after the beacons a detour via (4453.0, 2463.57) clears both
walkers whose direct walk is blocked; earlier a beaconed player crossing
their path leaves none. To navprobe: x 4453.0, y 2454.57-2472.57 and
2496.57-2514.57, mainly (4453.0, 2463.57).

**Fix 2** (retune of 171's timing, heroic): no air tomb breaks within 4 s
of a due blast (`BLAST_HOLD_MS`, `st.blastHold`); it is held to its floor
and breaks once the blast passes. Back-out: `BLAST_HOLD_MS` to 0 if 25H
Asphyxiation rises past 5.5 a pull (5.1) or a prisoner still dies freed
under 4 s before its blast.

**Reader:** `--air` bomb deaths (the stand before the marker, `in tomb`, or
freed how long before the blast); `balcony floor` at z 150; an aura held
from before the trace opened counts from its first row: `cold aura` passes
13 of the 22 failing pulls on rerun. Tests.

**Not built:** front hits (question below); round 14's question stays open.

**Question for the user.** In ground phases the free tank waits at M with
the melee (decision 120). When the holder dies, she takes the free tank,
turns onto M, and her Frost Breath and Cleave sweep M and S: most of the 68
25H ground breath hits on non-tanks. The options: (a) the free tank waits on
her front flank away from the raid, 45°/18 (at H (4438.73, 2497.30), to
navprobe): 13.8 yd off T, outside Cleave's 10 yd from the holder and her 24°
breath cone (75° on 10N), so a holder death turns her 45° toward the west,
away from M and S; auto attack off there, since she parries hits from her
front and parries haste her swings; (b) it waits at T beside the holder,
taking every breath and Cleave too; (c) keep M. Recommended: (a); its cost
is the free tank's damage, and a leftover tomb on the x 4439 column (0.4 yd
off) can block it after a landing.

**Code, shared code:** `SindragosaWalks.cpp`/`.h`, `SindragosaTargets.cpp`,
`SindragosaState.h`, `SindragosaTick.cpp`; shared none.

**Next window should show:** 25H Frost Bomb deaths well under 32, none on a
`wait` stand or freed under 4 s before its blast, `in tomb` near 2 (`--air`
bomb deaths); 25H Asphyxiation at most 5.5 a pull; `balcony floor` passing;
`cold aura` near its 9 real misses.

## Round 16 (build 2d065a8dd, first window)

**Read:** window 167 reports 25N job 1 and 25H job 2; `--guide`, `--air`,
`--hits`, `--tanks`, `--stands` on all 60 pulls; `--air` bomb deaths per
composition; tracks of the 25H bomb victims (icch8 631_42 Ichiaf and the
other wait deaths); a replay of `StageDetour` on their positions and the
beacon spots at each beacon; `ValidateStaticFloorPoint` and `FloorSpot`.

**Deaths a pull** (25N; 25H): Frost Aura 8.9; 9.9, her melee 6.3; 7.9,
Asphyxiation 4.5; 5.2, Cleave 4.1; 3.0, Frost Breath 2.3; 3.9, Blistering
Cold 1.5; 0.5, Chilled 1.4; 0.67, Frost Bomb 0.07; 0.67.

**Verdict on r15.** Fix 2 (heroic blast hold) holds in A, B and C: no
prisoner freed under 4 s before its blast died (7 on ba5375e96), 25H
Asphyxiation 5.2 a pull (back-out 5.5 not met). Fix 1 (stage detour) fails
for the walkers it was for, in A, B and C at 25H: Frost Bomb fell from 32
deaths to 20 (A 8, B 4, C 8), but 19 of them stood on `wait`, 1 in its tomb.
It works near the stage: 4338 detour moves over 60 pulls. 25N: 2 bomb
deaths (A one freed 0.1 s before its blast, C one on the stage).

**Picked 1: 25H Frost Bomb waits** (19 deaths, 14 pulls). Every victim was
a heroic healer carrier held on a far S-side node (x 4399-4429, y
2429-2440) into the air. icch8 (631_42) Ichiaf at (4429.2, 2429.6): held at
50.18 s on Ichiad's Instability until 54.39, started for the stage at 54.69,
waited on the beacons 54.91-61.93, took a bomb hide at 62.39 37.8 yd off and
died 5.6 yd short at 67.08. The replay finds 3-6 clear east detours (x 4453,
y 2454-2472) from 1-2 s after the beacons in every case; the C++ found none,
because `StageDetour`'s `FloorSpot(bot, way)` runs
`ValidateStaticFloorPoint`, a navmesh raycast from the bot, which fails
across the lower step south of S. Fix (bug, every mode,
`DetourWalkClear`): a detour needs a normal `PathGenerator` path from the
bot ending within 1.5 yd of it, each leg 12 yd clear of beacons and their
spots; the straight-line hazard check stays as a prefilter.

**Picked 2: 293, the ground's free tank** (`front hits` 58; 25H ground
breath 104 and Cleave 52 hits on non-tanks, 25N ground 34 and 2). Built as
decided: on the ground a free tank's stand is F 45°/18 (`StandKind::Flank`,
`sg.stand` `F`, floor-checked and turned toward her tail like the others),
and it is restrained like the brake (`OnFlank` in `ResolveTarget`,
`IsSgRestrained`, `GetSgHoldDue`): no target on her, auto attack stopped,
its actions on her and area damage within 30 yd zeroed, `sg.target`
`flank`. A holder death makes it the holder (`AssignTanks`), which lifts the
restraint before its taunt. Its threat stays low, so she takes the top
damage dealer until that taunt lands. Its Cold run is unchanged (Tout or the
escapes). Baseline: `293 free flank` fails 60 of 60 (100% of samples on the
raid's side, 128-263 casts on her a pull).

**Picked 3: 292, the last phase's free-tank hide.** A free tank's Mystic
Buffet hide takes only the newest last-phase tomb nearer B than A
(`NewestOnSpotB`); with none it stays at M. Baseline: `292 free hide` fails
31 of 33 graded (25N 24/25, 25H 7/8).

**Reader:** `293 free flank` (free tank samples within 25 yd of her on the
raid's side, y below hers, at most 10%, and no cast on her; not graded in a
ground phase's first 10 s nor 16 s from each Icy Grip) and `292 free hide`
(every free-tank `buffet` on a B tomb); docstring keys `F`, `flank`. Tests.

**Review fix:** F joins the raid spots a heroic carrier's node keeps 24 yd
off on the ground (`UnchainedRaidSpots`): with her at H the third
damage-dealer node, (4439.19, 2509.57), lay 12.3 yd off F, so the free tank
stood in its Backlash and held its spells (23 yd). Untested: the free tank's
walk back to F from a Cold escape on S's side crosses her front about 9 yd
off T, and its walk to M at 35% passes 5.5 yd ahead of her (Cleave, breath).

**Not built:** 25H `grip hots` (mostly the last grip of a wipe with healers
dead); 25N last-phase Cleave (question below).

**Question for the user.** In the last phase the free tank still waits at M
with the melee between swaps (decision 120): a holder death turns her onto M
and S, 121 25N last-phase Cleave hits on non-tanks. The options: (a) it
waits at F, held off her like on the ground, walking to T for each swap
(13.8 yd, about half M's walk); (b) keep M, attacking. Recommended: (a); its
cost is the free tank's damage in the last phase, and the swap walk gets
shorter. A stand moved over 5 yd, so not built.

**Code, shared code:** `SindragosaCommon.h`, `SindragosaState.h`/`.cpp`,
`SindragosaWalks.cpp`, `SindragosaTargets.cpp`, `SindragosaUnchained.cpp`;
shared none.

**Next window should show:** 25H Frost Bomb deaths near none on a `wait`
stand, far healers taking detours (`--air` bomb deaths); `293 free flank`
and `292 free hide` passing; 25H ground Frost Breath and Cleave hits on
non-tanks well under 104 and 52 (`--hits`); 25H Asphyxiation at most 5.5 a
pull (5.2); no rise in deaths to her melee at a holder death (the flank
tank's low threat); 25H no Backlash on the free tank at F (`--unchained`)
and no free tank death to Cleave or breath on its walk back from a Cold.

## Round 17 (build a4720a670, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r16 and
r17 readers), `--hits`, `--tanks`, `--air`, `--cold`, `--last` on all 60
pulls and on 2d065a8dd's 60; holder deaths with the free tank alive;
free-tank hits, deaths and Backlash; healer distances at Cold landings
against their Unchained Magic timing.

**Deaths a pull** (25N; 25H): Frost Aura 9.3; 10.5, her melee 6.7; 7.4,
Asphyxiation 5.1; 6.3, Cleave 3.4; 2.6, Frost Breath 2.8; 3.1, Chilled 1.9;
0.9, Backlash 1.3; 0.4, Ice Tomb 0.8; 0.17, Blistering Cold 0; 0.33, Frost
Bomb 0.03; 0.23.

**Verdict on r16.** Fix 1 (path-checked stage detour) works in A, B and C:
25H Frost Bomb 20 deaths in 14 pulls to 7 in 5, 25N 1. 293 (F) works: 25H
ground Cleave on non-tanks with a tank on her 17 to 2, breath 19 to 13;
ground totals breath 104 to 63, Cleave 52 to 48, the rest with no tank up
(breath 21, Cleave 34) or within 6 s of a tank death (24, 8). `293 free
flank` failed 58 of 60 on the r16 reader only because Icy Grip's forced jump
70122 counted as a cast on her; positions held 0-3% on the raid's side. 292
passes 16 of 16 graded, but last-phase beacons went A 119, B 39. Review fix
(F off carrier nodes): one 25H Backlash on the free tank, walking to F.

**Reviewer points.** (1) The flank tank's zero threat: 25H ground holder
deaths with it alive 47 (45); its taunt median 0.3 s after the death on both
builds, her swing back onto a tank median 1.9 s (2.8); her melee on non-tanks
with a tank up on the ground 25H 21 in 9 pulls (25 in 9), 25N 18 in 3 (7 in
2; 12 of them iccn1 5:16-5:31 after a landing). Soulstone self-resurrection
(47882) explains icch26 0:08 and icch23 6:03. No harm shown; no change. (2)
Its walk back to F from a Cold: no Cleave or breath hit on it with a Cold
walk in the 3 s before; its ground hits all came at F, its ground deaths
mostly tombed at landings. No change.

**25H Asphyxiation 6.3 against the 5.5 back-out.** Per prisoner unchanged:
8.4 ticks mean on both builds, freed p50 8.2 s and p90 11.7 s after the
release on both, tomb health at the hold's end median 38% (39%), spare
health at the 4th bomb 52% (51%). Pulls ran longer with fewer bomb deaths:
91 air phases (84), 542 prisoners (497), 0.35 deaths per prisoner (0.31).
Blast hold code unchanged since 2d065a8dd: kept, back-out restated per
prisoner at 0.40.

**Picked 1: 25H `cold healers`** (25 of 30 pulls; 192 of 270 landings, 71%,
against 187 of 229, 82%). 70 of the 78 misses were healer carriers whose
Unchained Magic dropped in the 6 s before the landing, left on far nodes
(183, 251, 375, 350, 180, 226; 40-69 yd off the holder) on `sg.cold`
`unchained N` or a late `heal range` re-pick. More of them live into a Cold
now that fewer die to Frost Bombs; rounds 11 and 13 named this. Root cause:
`UpdateCold` (`SindragosaWalks.cpp`) sends a carrier to its node while the
aura lasts and re-picks only once it drops, too late to reach heal range.
Fix (bug, every mode; only heroic carriers have nodes): a heal-range runner
without Instability whose Unchained Magic ends by 1 s after the Cold lands
(`UnchainedEndsInCold`, `COLD_CARRIER_LEAD_MS` 1000 against the cast's time
left) runs as a non-carrier from the start. Heroic carriers cast nothing
from the grip stop on, so it gains no Instability on the way. Back-out: drop
the lead if 25H `backlash` fails over 13 pulls or a Cold hit lands on a
healer carrier on its heal-range run.

**Picked 2: reader.** `293 free flank` leaves out Icy Grip's forced jump;
`front hits` grades only while a tank lives untombed and counts the rest
apart (25N 19, 25H 24 failing; 26 and 30 on the r16 reader). Tests.

**Not built:** the post-touchdown breath on the x 4439 middle prisoner
(question below); 25N last-phase Cleave (r16 question); the last phase's
`buffet peak` 32/37, not root-caused.

**Question for the user.** After each touchdown her first Frost Breath hits
the prisoner on the x 4439 column's middle spot (4439.0, 2484.57), on her
breath line; once Asphyxiation starts its tomb no longer cuts frost, so the
breath lands in full (icch9 Ichjan 49,524 at 1:37.9): about 10 25H and 12
25N hits. Options: (a) after touchdown ranged break that tomb first (a
target-order change); (b) leave that spot empty when there are fewer beacons
than spots (25N only, 5 of 6); (c) leave it. Recommended: (a), which covers
every mode and only reorders tombs ranged break anyway.

**Code, shared code:** `SindragosaWalks.cpp`; reader and tests; shared
none.

**Next window should show:** 25H `cold healers` back to 82% or more, near
no miss by a healer carrier whose Unchained Magic dropped before the landing
(`--cold`); 25H `backlash` failing at most 13 pulls and no Cold hit on a
healer carrier's heal-range run; `293 free flank` passing; 25H Asphyxiation
at most 0.40 deaths per air-phase prisoner (`--air`).

## Round 18 (build 1a2673e0e, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r18
reader) and `--air` on all 60 pulls; Asphyxiation deaths per air-phase
prisoner; Frost Bomb hits on players inside a block; healer-bot casts on
asphyxiating prisoners against the healer's range; tomb snapshot health as
the hold ends; the last phase's free-tank stands and casts.

**Deaths a pull** (25N; 25H): Frost Aura 9.2; 10.1, her melee 7.0; 8.2,
Asphyxiation 4.6; 5.9, Frost Breath 4.2; 2.7, Cleave 3.8; 3.1, Chilled 1.2;
0.7, Backlash 0.6; 0.4, Frost Bomb 0; 0.1.

**Verdict on r17.** Works in A, B and C: 25H `cold healers` fails 4 pulls
(25), healers in reach at 241 of 246 Cold landings (98%; 71%); 25N 6. 25H
`backlash` 13, at the back-out line (over 13), and the one 25H Cold hit
(`escape 3`) was not on a heal-range run: kept. The r15 blast hold holds:
0.33 25H deaths per air-phase prisoner over 535 (0.35), 25N 0.27 over 499.
`293 free flank` passes 60/60.

**Built 298** (the user's). `OnFlank` (`SindragosaState.cpp`) restrains the
last phase's free tank as on the ground: at F, no target, braked, auto
attack off, unless it is the elected swapper and its taunt has not missed.
Unchained raid spots keep off F in the last phase too. Baseline: `298 last
flank` fails all 36 graded pulls, 0 s at F, 16-68 s at T or M, with casts on
her. Risk: its F-to-B buffet hide walk passes about 2 yd from her centre.

**Built 299** (the user's; numbers lane-tuned). Air tomb floor 10% at 25,
15% at 10 (`AIR_TOMB_FLOOR_PCT_25`, `_10`), wear line 15 points over it
(`AIR_TOMB_WEAR_MARGIN_PCT`), so DoTs and area damage stop at 25% (30%); the
last phase keeps 20% (40%) and 25. On 1a2673e0e no held air tomb broke
before the 3rd blast: 1,034 tombs, lowest 13%, median 38% as the hold ended;
`299 air wear` 0-10 worn and 4-27 high a pull. DPS bots fire personal burst
(offensive potion included) only on an air tomb unheld or above its wear
line (`IsSgBurstTomb`), never elsewhere before the last phase; the Ice Tomb
joins the shared `AllowPersonalBurstOnAdds`. `299 cooldowns` fails 60/60
(none on air tombs). Back-outs: floor back toward 20% (25%) on over 2 held
air tombs broken before the 3rd blast in a window (0 now); margin back toward
25 if tombs held at the wear line drop under the floor before the 3rd blast.
No 10-man traces: its 15% is untested. Review: no Army of the Dead, Summon
Gargoyle, Mirror Image, Force of Nature or Fire Elemental Totem while a bot
targets a held tomb (`IsSgOnHeldTomb`), since the hold can't stop what they
summon at the floor.

**Built 300** (the user's), checked first. Asphyxiation strips 69700, but
the ice block (GO 201722) blocks sight: healer-bot casts on asphyxiating
prisoners came from 0.3-2.3 yd (24) and one from 3.3; prisoners whose
nearest healer stood 0-2 yd off were healed in 14 of 97, 2-4 yd 0 of 338.
`GetSgHealTarget` (`SindragosaHeals.cpp`) now ranks a prisoner without 69700
first, like a beacon, still checking sight and range. `300 prisoner heals`
fails 41 of 44 graded (mostly 0-2 of 1-9 in reach healed).

**Question for the user.** Healers hide from bombs 3.5 yd behind a tomb,
outside its block, so 300 reaches few prisoners. Options: (a) a raid healer
bot (`sg.healer` 2) hides inside the block, about 1.5 yd from the tomb
centre, once that tomb's prisoner asphyxiates; (b) every healer does; (c)
leave it. Players inside a block took no Frost Bomb hit on 1a2673e0e (7 bomb
hits in all). Recommended: (a), watching healer bomb deaths.

**Reader.** New `298 last flank`, `299 cooldowns` (replaces `cooldowns
saved`), `299 air wear`, `300 prisoner heals`; tests.

**Code, shared code:** Sindragosa `State`, `Unchained`, `Targets`,
`Multipliers`, `Actions`, `Walks`, `Common`, `Heals`, `Definition`; shared:
the `ICCScripts.cpp` loader calls `AddSC_IccSindragosaBotScripts`, which
registers the Ice Tomb with `AllowPersonalBurstOnAdds`; `BurstCooldowns` and
`BurstWindowStrategy` unchanged.

**Next window should show:** `298 last flank` passing with no rise in
`front hits`; `299 cooldowns` passing; `299 air wear` more tombs worn, at
most 2 broken before the 3rd blast; Asphyxiation deaths per air-phase
prisoner under 0.33 (25H) and 0.27 (25N), at most 0.40; `300 prisoner heals`
passing where graded.

## Round 19 (build 2d1369fdf, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r19
reader) and `--air` on all 60 pulls and `--guide` on the 60 of 1a2673e0e;
kept tombs' health from the 3rd marker to the 4th blast and the prisoner
releases; casts on a kept tomb as it broke (icch5); icch19's 2:22 breath
(`--tanks`, `--hits`, her snapshot victim); Asphyxiation per air-phase
prisoner on both builds; DPS `sg.target` rules in the hold.

**Deaths a pull** (25N; 25H): Frost Aura 10.3; 12.3, her melee 7.7; 7.1,
Cleave 4.2; 1.8, Frost Breath 2.7; 2.9, Asphyxiation 2.3; 3.4, Frost Bomb
0; 2.2, Chilled 1.5; 1.0, Backlash 1.2; 0.2.

**Verdict on r18.** 298 works in A, B and C: `298 last flank` 51/53 (two
pulls, one cast and 0.5 s at M), `front hits` 42 to 28 pulls. 299 works for
Asphyxiation: killing blows per air-phase prisoner 0.33 to 0.21 at 25H
(102 over 492), 0.27 to 0.15 at 25N (69 over 460); ticks per prisoner 8.3
to 6.3 and 8.6 to 7.0; first tick to release 8.0 to 5.5 s (25H). `299
cooldowns` 59/60 (iccn19: Army of the Dead at 1:38 on the ground,
braked). No held air tomb broke before the 3rd blast. 300: `300 prisoner
heals` 28/32 graded, no change (the question).

**Regression, 25H Frost Bomb 0.1 to 2.2 a pull.** Kept tombs: 5 of 237 at
25H broke 0.06-1.3 s before the 4th blast (icch5, icch9, icch22, icch25,
icch28; 0 of 245 on 1a2673e0e), and 53 of the 58 4th-blast deaths stood
behind them (icch28's 19 wiped it at 2:33). Kept tombs' lowest before the
blast: 25H median 26% (37%), 23 under 5% (0), the lowest per pull 0-3% (8%
at the 20% floor); 25N none broke, lowest 1%. Cause: hiders target their
kept tomb (`AirTombPick`, rule `hide`) down to the 10% floor in the 5.5 s
after the 4th marker, and damage lands past it: icch5 tomb 797 fell 42% at
the 4th marker to 9.6% at 84.2 s, 6.7% at 84.7 (a Shadow Bolt cast at 82.8
s, 23%, landing), 2.3% at 84.9 and broke at 85.0, 0.6 s before the blast,
9 dead behind it. The hold node stops auto attack, target and pet
(`IccSindragosaHoldAction`) but not a cast in progress, and a bot mid-cast
runs no triggers. icch28 also kept tomb 868 at 9% at the 4th marker: the
keep ranks a DPS prisoner's tomb over health. 25H tombs drop 652k at 10%
by 65k, under a dozen hiders' 1 s.

**Built (retune, decisions 171/299, lane-tunable).**
`HeldTombFloorPct` (`SindragosaTargets.cpp`): a kept air tomb's floor is
the air floor plus `KEPT_TOMB_MARGIN_PCT` 10 (20%, 10-man 25%), its wear
line 15 over that; hide shares (`UpdateBombHide`) use it.
`UpdateKeptTombs` ranks a tomb at or under that floor after the rest. Bug
fix: `CutFlooredTombCasts`, from the duty pass every 250 ms, asks a duty bot
casting or channelling at a held tomb at its floor to interrupt
(`RequestSpellInterrupt`, as `CutStoppedCasts`). Back-outs in State.
Rejected backing the whole floor out (State).

**Other failures read, not fixed.** `299 air wear` high tombs are the
raid's damage: DPS bots spend the hold 58-73% on `hide`, 22-29% tombed,
3-5% idle; spare tombs at the release median 27-37%. icch19 2:22: her holder
died to her melee at 2:14.9 and soulstoned, the free tank took her and
died at 2:19.6; she took a melee DPS at M (4433.6, 2468.0) and her Frost
Breath, cast at 2:21.2 on it, hit 17 at M and S before the holder's taunt.
Last phase not root-caused.

**Reader.** New `kept tombs` (a tomb hidden behind from the 4th bomb
stands until its blast, by its prisoner's release); `299 air wear` grades a
kept tomb at floor + 20; tests.

**Code, shared code:** Sindragosa `Targets`, `Walks`, `Tick`; none shared.

**Next window should show:** `kept tombs` passing in every pull, the
lowest kept tomb at 8% or more; 25H 4th-blast Frost Bomb deaths near 0;
Asphyxiation killing blows per air-phase prisoner at most 0.27 (25H) and
0.18 (25N); `299 cooldowns` passing.

## Round 20 (build 6fb397d49, first window)

**Read:** the 25N job 1 and 25H job 2 window reports (round 19's first
pulls after the crash fix); `--guide` and `--air` on all 60 pulls and
`--air` on the 60 of 2d1369fdf; each air-phase prisoner's ticks and death
by its tomb's kind (kept, spare) on both builds; healers within 2 yd of a
prisoner and what they cast (icch5, iccn11); the new `313 block heals` on
all 60.

**Deaths a pull** (25N; 25H): Frost Aura 11.2; 11.8, her melee 6.4; 6.9,
Cleave 4.2; 2.6, Asphyxiation 3.7; 5.1, Frost Breath 2.2; 2.7, Chilled 1.5;
1.0, Backlash 0.9; 0.3, Ice Tomb 0.7; 0.2, Blistering Cold 0.5; 0.7, Frost
Bomb 0.1; 0.33.

**Verdict on r19.** Kept tombs work in A, B and C: `kept tombs` 60/60,
none broke before the 4th blast, 25H Frost Bomb 2.2 to 0.33 a pull (10
deaths, mostly bots at stand `none` at the 4th blast, some freed just
before). The lowest kept tomb was 6% in two pulls (icch11, icch15; target
8%). The floored-tomb cast cut runs without a crash on the guid lookup.
`299 cooldowns` 60/60. But Asphyxiation rose, counted alike on both
builds: killing blows per air-phase prisoner 25H 0.20 to 0.29 (97/492 to
151/524), 25N 0.14 to 0.20 (64/460 to 100/489); ticks per prisoner 6.3 to
7.7 and 7.0 to 7.7. Kept-tomb prisoners took it: 25H 6.8 to 8.8 ticks,
0.19 to 0.33 deaths (spare 5.8 to 6.7, 0.20 to 0.26); 25N 8.5 to 9.6
ticks (spare 6.0 to 6.5). Every composition rose: 25H ticks A 7.0 to 8.3,
B 6.4 to 7.3, C 5.3 to 7.4; 25N A 7.3 to 8.3, B 6.7 to 7.5, C 6.8 to 7.4.
Kept tombs at the 4th marker are often the healthiest (58% and up), so
their prisoners wait longest. The r19 back-out (toward 0 past 0.27 at 25H
with none broken) fired.

**Why `300 prisoner heals` fails (40/42 graded).** Healers in reach
rarely cast on the prisoner. icch5: tank healer Ichfac (`sg.healer` 1)
stood 1.7 yd from prisoner Ichfaw and never healed it, since a tank
healer skips a raid prisoner. iccn11: raid healer Icnlae passed 1.7 yd
from prisoner Icnlao on its stand walk to S and cast totems; the stand
walk (`ACTION_RAID` + 2) outranks the heal (`ACTION_MEDIUM_HEAL` + 7.5).

**Built.**

- Retune (171/299, lane-tunable): `KEPT_TOMB_MARGIN_PCT` 10 to 5, a kept
  floor of 15% (10-man 20%). Back-outs in State.
- Decision 313, block heals (`UpdateBlockHeal`, `WalkKind::Block`,
  `BlockPrisoner`; node `icc sindragosa block heal` at `ACTION_EMERGENCY`
  + 2, under the beacon walk): a raid healer bot in combat, untombed,
  unbeaconed, without Unchained Magic and not unchained-held takes one
  tomb whose prisoner, not itself, asphyxiates, one healer per tomb. It
  keeps that tomb while open, else takes the one DPS break last (prisoner
  other, healer, tank; healthiest; nearest). Its spot lies 1.5 yd behind
  the tomb's centre from the oldest live marker in the air, else from her
  (`HideSpot`, floor-checked). On the ground a tomb is open only 40° or
  more off her line to her victim (10N's 75° breath cone is 37.5° a side)
  or over 62 yd from her. A Cold run, a splash dodge, a bomb hide on
  another tomb and a Tail Smash dodge go first; it waits out a due Tail
  Smash it would walk into (review: the x 4426 column lies inside
  `TAIL_KEEP` after touchdown). Parked, its heal pick
  returns that prisoner first, under `AlmostFullHealth`, in reach and
  sight. The walk is `MOVEMENT_COMBAT` without an interrupt, so a holy
  priest's Hymn channel isn't cut. `TombInfo` records its prisoner's guid;
  `sg.hide` notes `block <tomb>`.

**Other failures read, not fixed.** Last phase, Colds, `tank heal` 20/56
and `front hits` not root-caused this round.

**Reader.** New `313 block heals`: in each stretch of 6 s or more with a
prisoner asphyxiating, every raid healer bot alive and free of beacon,
Unchained Magic, Instability and tomb as it starts, up to one per
asphyxiating prisoner, stands within 2 yd of one before it ends; healer
Frost Bomb deaths counted. Baseline on 6fb397d49: 25H fails 30/30, 24 of
120 raid healer windows met, 2 healer bomb deaths (0.07 a pull); 25N
fails 30/30, 23 of 172 met, none. `--air`
prisoner lines add the tomb's kind and health at the 4th marker, its
block healers and a death. `KEPT_MARGIN_PCT` 5. Tests.

**Code, shared code:** Sindragosa `State`, `Tick`, `Walks`, `Heals`,
`Targets`, `Triggers`, `Actions`, `Definition`; none shared.

**Next window should show:** `313 block heals` passing, healer Frost Bomb
deaths near 0; `300 prisoner heals` passing where graded; `kept tombs`
still 60/60; Asphyxiation under 0.29 (25H) and 0.20 (25N) killing blows
per air-phase prisoner, 25H kept-tomb prisoners under 8.8 ticks; no rise
in Frost Breath or Cleave hits on raid healers.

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

## Round 24 (the rework 334-340; w194 on 6bfeb8f2b, w198 on 9aed8c1b4)

**Read:** decisions 334-340; w194 25N job 1 and 25H job 2 (6bfeb8f2b, 30
pulls each, 60 raids at once) with every pull's `--guide`, `--cold`
(`free out` runs), `--hits` (ground Cleave and Frost Breath on block
healers) and `sg.hide` `wait` spans; w198 25N job 13 and 25H job 14
(9aed8c1b4, an upstream merge check beside 90-120 raids at once, 27 valid
25H pulls) for deaths only, not judged against w194.

**Deaths a pull** (6bfeb8f2b): 25N Frost Aura 10.8, her melee 6.7, Cleave
4.7, Asphyxiation 0.9; 25H Frost Aura 11.8, her melee 8.4, Cleave 3.9,
Asphyxiation 1.7, Frost Breath 2.4. 9aed8c1b4: 25N 8.9, 7.9, 5.0; 25H
11.6, 8.3, 3.5.

**Verdict on r23** (by mechanic): 326 holds (`326 free hide` 0 fails of
39 graded, 54 of 54 before; no free tank tombed on 84 waits). 327 `swap
stacks` 27 of 52 (44, target under 44) met; `swap rhythm` 24 of 50 (36 of
53, target under 15) better, short. Tomb cover: `buffet cover` 16 of 32
(39 of 54, target under 20) met, but 25N last-phase Asphyxiation 340
ticks (72; trigger 150) and `tomb pace` 12 (5; trigger 10): back-out
applied. 328: 23 of 47 fail, not most: the wait stays at F.

**Verdict on r22** (first window since 0a51a109f): `free out` failed by
its own back-out: five last-phase free tanks hit there (631_17, 19, 28,
35, 48), tank Cold hits in 8 pulls (trigger 6). Root cause: the spot,
45°/27 off her as she stood 12-21 yd north of L, lay off the floor and
fell back to the balcony edge 19-24 yd off her (e.g. at (4450.3, 2499.0)
with her at (4431.2, 2484.6)). The rework moves it to 225°/27 on the
interior floor, so it is kept (question 1). Blocks: about ten block
healers killed by Cleave or Frost Breath, most on the walk back to S:
back-out triggered, but at L every air pair lies on S's side. Rear tombs
under her body: moot, H is gone.

**Built** (decisions authorize the moves over 5 yd):

- 334: `ICC_SG_HOLD`, the drag spot and `sg.drag` removed; the anchor
  resets to L at takeoff; in the air the holder takes T and the free tank
  F once tombs are let go; on the ground the holder always takes T. Every
  polar constant mirrored (`SindragosaCommon.h`), `COLD_RANGE` and
  `TAIL_KEEP` moved there; `TowardTail` turns a floor-checked stand and
  the free tank's Cold run toward her tail on either side.
- 336: `ICC_SG_BEACON_SPOTS_25` (three pairs) and `_10` (P1); 25N's five
  leave one spot empty (the lane's pick).
- 338: a warlock parked on S with no circle 28.5-36 yd off her latched
  spot (`CIRCLE_KEEP` = the Cold's 29.5 less a yard of parking,
  `CIRCLE_USE` 36) summons one (48018), fly-in included; its Cold run is
  `circle` when the circle lies over 26 yd off her, within 40 yd of it and
  clear of beacons and tombs; once gripped within 29.5 yd it teleports
  (48020, `ACTION_EMERGENCY` + 6.5, cutting a cast). `sg.circle` per
  warlock.
- 339, 340: no code; the grid rules and A, B read the mirrored stands.
- Leftover: `FloorSpot` rejects a floor over 1.5 yd off L's height, so no
  stand or free tank wait lands on the z 199.5 step.
- Tomb cover back-out: `TOMB_COVER_MARGIN_PCT` 20 to 10,
  `TOMB_COVER_MS` 14000 to 8000.
- Review: a warlock summons only standing 28.5-36 yd off her latched
  spot (an edge-bent S inside 28.5 re-summoned every GCD); `338 circle`
  skips a warlock holding Unchained Magic or Instability through the
  Cold, which the code sends on an escape instead.

**Navprobe before the merge** (z 203.38; T, S and the DC tank point
already probed): Tout (4419.19, 2457.57) and its turns (4426.18,
2458.49), (4412.20, 2458.49), (4432.69, 2461.19), (4405.69, 2461.19); M
(4435.75, 2488.39); F (4406.46, 2471.84); escapes (4447.38, 2494.83),
(4442.94, 2504.50); A (4439.87, 2467.21), hide (4442.94, 2464.64); B
(4442.13, 2500.63), hide (4445.40, 2502.92); free out (4400.10,
2465.48), turned (4395.81, 2471.07), (4393.11, 2477.58); air pairs
(4426.0, 2479.57), (4426.0, 2482.57), (4438.0, 2487.57), (4438.0,
2490.57), (4438.0, 2471.57), (4438.0, 2474.57); 328's wait if moved
(4429.51, 2469.83).

**Reader.** `--guide`: `334 hold` replaces `far side` (her within 3 yd of
L facing within 45° of east, 5-15 s after the pull and each landing);
`336 tomb pairs` (pairs within 5 yd, at most one alone, groups 10 yd
apart); `338 circle` (each warlock ready at the pull, each grip ported);
`293 free flank` and `245 tomb spots` read the raid's side as x above
hers; `245 B healers` 35° against 320°; `tomb pace` covered slack 20;
air tombs rule names the pair hit. Tests.

**Code, shared code:** Sindragosa `Common`, `Walks`, `Targets`, `State`,
`Tick`, `Triggers`, `Actions`, `Definition`; none shared.

**Next window should show:** `334 hold` passing; `336 tomb pairs`
passing (one 25N beacon alone); `338 circle` passing where a warlock is
gripped; no free tank hit at `free out`; last-phase 25N Asphyxiation
under 150 ticks and `tomb pace` 10 or fewer; `245 tomb spots` on the
raid's side; `front hits` (40) and `131 tail smash` (31) no worse; no
block healer killed by Cleave or Frost Breath on the ground; no death at
z 199.5 or below the floor.

**Questions.**

1. r22's `free out` back-out fired on the far side. Keep the free tank's
   Cold run at 225°/27 on the new layout? Recommendation: keep it one
   window and back it out on any free tank hit there.
2. At L the grid gives heroic healer carriers one S-side node within 38
   yd of T (none in the last phase); the others sit 58-64 yd off it.
   Recommendation: no rule change before the window; read `--unchained`
   healer node distances against 25H holder deaths while healers carry.

## Round 25 (355-357; w200 on 1d5de4ee3)

**Read:** decisions 355-357 (the user's feedback on r24's 25H recording)
and their investigations; w200 25N job 1 and 25H job 2 (1d5de4ee3, 30
pulls each, all wipes) with every pull's `--guide`, `--air` and
`--unchained`; the core's point sight check and area radius; the DBC
effects of Blizzard, Rain of Fire, Hurricane, Volley, Flamestrike and
Death and Decay.

**Deaths a pull** (1d5de4ee3): 25N Frost Aura 13.5, her melee 5.9,
Chilled 2.8, Cleave 2.8, Frost Breath 2.2, Backlash 2.1 (carriers' own,
last phase), Ice Tomb 0.53, Asphyxiation 0.27; 25H Frost Aura 14.6, her
melee 6.9, Cleave 2.8, Frost Breath 2.7, Chilled 1.5, Asphyxiation 0.87,
Ice Tomb 0.63, Backlash 0.17.

**Verdict on r24:** the rework holds. `334 hold` failed 57 pulls, every
fail at the pull with her facing east 4.7-5.7 yd off L, where her fly-in
ends: a reader tolerance, now 6 yd there. `336 tomb pairs` 9 fails (8
25N), `338 circle` 11, `tomb pace` 9 (target 10), `front hits` 29 (40),
`131 tail smash` 28 (31), no death below the floor; `245 tomb spots` 21
(19). r22's `free out` question is superseded by 357. Back-outs: the
tomb cover's is met (`buffet cover` 33 of 57 graded, over 20; 25N
last-phase Asphyxiation 189 ticks from the guide's ground count, over
150): applied. `CIRCLE_USE`'s (toward 40 on `sg.circle` `0` after a
drift) is met on its words only: 6 of 7 traced circles behind missed
ports lay 12-24 yd off her, too near: not applied.

**Failures picked** (the user's three, by decision):

- 355 Backlash: 25H carriers splashed 8 players a pull, 114 of 239 hits
  from DPS carriers the grid put on the platform south and west of her,
  57-65 yd from S; 44% of carrier ground samples on the balcony.
- 356 air tombs: the median tomb stood at 22.4% (25N) and 19.1% (25H) at
  the 4th blast and the release took 9.4/8.9 s. Causes: everyone took one
  tomb at the release (`PickTomb(AnyTomb)`); melee took only her back half
  after touchdown (P2); ground AoE never landed (aimed inside the ice
  block: Blizzard, Flamestrike, Volley, Rain of Fire, Hurricane 0 casts in
  60 pulls, Death and Decay 4); the splash cut zeroed every area spell
  within 12 yd of a held tomb under floor + 15, a median 17 s into the
  24 s hold; P1 lagged 15-18 points and held 19 of 25H's 39 tomb deaths.
- 357 swap and free tank: breaths hit both tanks 3 of 412 (25N) and 4 of
  332 (25H), three of the 25H ones the outgoing tank walking from A's
  hide across her front to F 225°.

**Built:**

- 355: `PickUnchainedNode` takes only the six rim nodes, its role's first
  (a DPS node over `UNCHAINED_CAST_REACH` 50 off her last); one holding
  Instability takes the nearest free rim node, clear walks first. The
  grid clear rules, sight tries and the healer side rule are gone.
- 356: kept and spare tombs gone (`UpdateAirHold`): every air tomb holds
  at its floor until the release. Once four markers are counted,
  `lastBlastMs` marks the last blast; ranged raid DPS lead (`lead`, a
  held tomb in sight outside melee range, spread by health per attacker),
  and a spell whose first hit lands 0.4 s after it (`RELEASE_LAND_MS`)
  passes the floor, the multiplier and the cast cut. The release and
  ground leftovers spread the same way, each bot's hide tomb first.
  `IccSindragosaTombAoeAction` (`ACTION_RAID` + 2.5, `sg.aoe`): ranged
  DPS or a DK casts its first ready ground AoE between the live air
  tombs. Splash cut: damaging area spells only, radius + 6 yd from where
  they land, at floor + 5 (`SPLASH_FLOOR_MARGIN_PCT`); multi-target ones
  only against a floored tomb within 5 yd of the target; a ground cast
  splashing one is cut. Melee tombs (`melee`): 40° off her line to her
  victim, over 10 yd from it. Bomb hides: a ranged bot over 1 yd off its
  hide waits, casting, until its run plus 2 s (`HIDE_WALK_LEAD_MS`) is
  left (`bomb <tomb> wait`).
- 357: F 320°/14, `COLD_FREE` 300°/27; the swapper is elected once the
  breath's cast ends (`breathEndMs`), walks to T at once and taunts there
  (`SWAP_TAUNT_AFTER_MS` 0).
- r24's back-out: the tomb cover is gone (`UpdateTombCovers`,
  `sg.tombcover`); the last phase holds only its newest tomb.

**Retunes and back-outs** (lane-tunable numbers): `SWAP_TAUNT_AFTER_MS`
to 8000-10000 if holder deaths at last-phase breaths rise over
1d5de4ee3; `RELEASE_LAND_MS` to 1000 on a Frost Bomb death behind a tomb
broken before the blast; `SPLASH_FLOOR_MARGIN_PCT` to 10 if held tombs
break before the 4th blast (`299 air wear`); `HIDE_WALK_LEAD_MS` to 3000
on a ranged bomb death after a `wait`; melee 40°/10 yd back to 90° if
`front hits` on melee rise; rim nodes: none to tune before a window.

**Navprobe:** F (4429.91, 2475.57), free out (4432.69, 2461.19), rim
nodes and the triangle centre already probed. Free out's turns, unprobed:
(4438.28, 2465.48) and (4442.57, 2471.07). The AoE point is dynamic.

**Reader.** `--guide`: `355 rim`, `356 break` (every tomb standing at the
release gone within 4 s), `356 aoe` (a ground AoE in every air phase with
two tombs), `356 melee tombs` (replaces `rear tombs`), `357 swap` (each
swap within 6 s after a breath, no breath on both tanks); `spare tombs`
and `kept tombs` retired; `299 air wear` grades breaks before the 4th
blast; `293 free flank` grades her breath cone (30°), not the raid's
side; `334 hold` allows 6 yd after the pull. `--air`: the release line
(each tomb's time to go), prisoners' tombs by nearest inmate. Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Tick`, `Walks`,
`Targets`, `Tanks`, `Unchained`, `Multipliers`, `Triggers`, `Actions`,
`Definition`; none shared.

**Next window should show:** `356 break` passing in most pulls (release to
gone under 4 s), `356 aoe` in every air phase, `356 melee
tombs` passing; `asphyxiation` ticks and Asphyxiation deaths no higher,
`299 air wear` fails down, no Frost Bomb death behind a tomb broken
before its blast; 25H `355 rim` passing and `backlash` under 20; `357
swap` passing, no breath on both tanks, holder deaths at last-phase
breaths no higher; `293 free flank` passing; `334 hold` passing; 25N
last-phase Asphyxiation under 189 ticks, `buffet cover` read against 33.

## Round 26 (358-359; w202 on d8e1b007f)

**Read:** decisions 358-359; w202 25H job 1 and 25N job 2 (d8e1b007f, 30
pulls each, all wipes) with every pull's `--guide`, `--air` and tomb
snapshots; the core's `AuraEffect` tick timer, `Spell` state and cast
time, crit and damage bonus calls; the DBC area and trigger effects of
Blizzard, Rain of Fire, Hurricane, Volley, Consecration, Death and
Decay, Mind Sear and Explosive Trap.

**Deaths a pull** (d8e1b007f): 25N Frost Aura 10.7, her melee 6.4,
Cleave 4.0, Frost Breath 3.1, Chilled 3.1, Backlash 1.5, Blistering Cold
1.1, Tail Smash 0.37, Ice Tomb 0.27, Asphyxiation 0.13; 25H Frost Aura
13.4, her melee 7.3, Cleave 3.0, Frost Breath 2.4, Chilled 1.4, Frost
Bomb 1.2, Blistering Cold 1.1, Ice Tomb 0.70, Asphyxiation 0.17.

**Verdict on r25:** 355 works (`355 rim` 30/30). 356: ground AoE now
lands (1215 25H, 2069 25N casts on tombs, none before) and Asphyxiation
deaths fell (25H 26 to 5, 25N 8 to 4), `356 break` passes 22 of 30 25H
(median 1.5 s) but 6 of 30 25N (worst 4.5-5 s); air tombs still broke
before the 4th blast, 62 of 387 at 25H in 29 pulls, 31 of 449 at 25N in
18, and 25H Frost Bomb deaths rose to 35 in 13 pulls (7). 357: one
breath on both tanks in 60 pulls (7 of 744 before), but `357 swap` fails
55: 30 25H and 27 25N tank hand-overs came before any last-phase breath
and 59/48 over 8 s after one, deaths and late swaps not yet split.
Back-outs: `RELEASE_LAND_MS` and `SPLASH_FLOOR_MARGIN_PCT`'s are met
(bomb deaths behind early-broken tombs, held tombs broken early) and
superseded by 359; `SWAP_TAUNT_AFTER_MS`, `HIDE_WALK_LEAD_MS` and the
melee 40°/10 yd: not met.

**Failures picked** (the user's two, by decision):

- 359 early breaks: the floor gates stopped only aimed damage at the
  floor. Early-broken tombs went a median 1.85 s before the blast while
  survivors stood at a median 8.0% (25H) and 13.4% (25N) at it, losing
  about 2.1% a second at the floor to damage nobody aimed: Blade Flurry
  and cleaves off a neighbour, Chain Lightning, Death and Decay,
  Explosive Trap and Consecration ticks, DoTs and procs (tomb `dmg` rows
  were untraced, so per-source shares wait for r26's).
- 358 block heals: a raid healer stood inside an asphyxiating prisoner's
  ice block (313), which a player can't.

**Built:**

- 359: `SindragosaTombModel` (Duties). A ledger per held air tomb each
  duty pass, a horizon at the 4th blast plus 0.4 s, `SgAirActionFits`
  in the tomb multiplier (every Spell and Melee action), `SgAirAoeFits`
  in the tomb AoE, `SgSwingStops` in the hold node, `CutOverdraft`
  cutting booked casts on a tomb past its spare, longest first. Air
  tomb picks rank open tombs by spare; `lead` stays for closed ones
  after the 4th marker. Gone: the asphyxiation break (`AirBreakable`),
  the heroic blast hold (`BLAST_HOLD_MS`), the air DoT wear line, the
  splash line, `SgFirstHitMs`, `IsSgLeadCaster`, `ReleaseWaitMs`; the
  last phase's newest tomb keeps its floor rules. Tomb hits traced
  (`RaidObs::LogHitsOn` from the air phase on).
- 358: the block walk, its trigger and action, `BlockPrisoner` and the
  cover-tomb hold are gone; hides keep 2.5 yd off a tomb's centre
  (`BLOCK_KEEP`), so bomb hides step 3.5 to 2.5 and buffet hides 4 to 3.

**Retunes and back-outs** (lane-tunable numbers): margin 1% at 25, 2% at
10 (`MARGIN_PCT_25`, `_10`): up 1 point on any `359 hold` early break.
Drain floor 0.5%/s, prior 1%/s (`DRAIN_MIN_PCT_S`, `DRAIN_PRIOR_PCT_S`):
floor to 1.0 if early breaks persist with the `--model` error under
minus the margin; prior to 0.5 if the 25-man median at the blast tops
15%. Swing factors 2x top roll, pets 2x more (`SWING_CRIT`,
`PET_HITS`): to 1.5 if melee tombs sit over 15% at the blast with no
early break. Open at 1% spare (`OPEN_SPARE_PCT`), burst over 15%
(`AIR_BURST_SPARE_PCT`). `BLOCK_KEEP` 2.5: back to 2.0 if bomb deaths
behind tombs rise over d8e1b007f's 35 (25H).

**Navprobe:** none new; hide spots only move outward along rays already
raycast from the tomb.

**Reader.** `359 hold` replaces `299 air wear` (no air tomb gone before
its phase's 4th blast, each at floor + 10% or less then; on d8e1b007f it
fails 60 of 60). `--model`: per air phase with a 4th blast, each tomb's
health at it or how long before it broke, the model's projections at
-10, -5 and -2 s, its time per state, hits on it by spell from -10 s,
and the -2 s error on shut tombs. `313 block heals` and the block column
in `--air` gone. Tests.

**Code, shared code:** Sindragosa `TombModel` (new), `State`, `Tick`,
`Common`, `Targets`, `Walks`, `Heals`, `Multipliers`, `Triggers`,
`Actions`, `Definition`; none shared.

**Next window should show:** `359 hold` passing: no air tomb broken
before the 4th blast, the 25-man median at it 11-13% (8.0% 25H, 13.4%
25N), the `--model` error on shut tombs within the margin; `356 break`
median 2 s or less, 25N's worst under 4 s; 25H Frost Bomb deaths under
35 and Asphyxiation no higher (5 25H, 4 25N); `300 prisoner heals` n/a,
no healer within 2 yd of a prisoner.

## Round 27 (366-368, tomb retune; w203 on 4c6e27d26)

**Read:** decisions 366-368 with the user's amendments (ranged run to
their own ground place; one carrier shares another's place); w203 25H
job 1 and 25N job 2 (4c6e27d26, 30 pulls each, all wipes) with every
pull's `--guide`, `--model` and tomb snapshots; the DBC rows of Disengage
781 (leap back, about 15.5 yd, 25 s) and Blink 1953 (20 yd forward to
the first collision, 15 s), neither needing a facing.

**Deaths a pull** (4c6e27d26): 25N Frost Aura 12.5, her melee 7.2, Frost
Breath 3.2, Cleave 2.9, Chilled 2.2, Backlash 1.4, Blistering Cold 0.50,
Ice Tomb 0.47, Tail Smash 0.37, Asphyxiation 0.10; 25H Frost Aura 15.4,
her melee 6.9, Cleave 2.8, Chilled 1.8, Frost Breath 1.8, Ice Tomb 0.70,
Blistering Cold 0.53, Asphyxiation 0.23, Frost Bomb 0.03.

**Verdict on r26:** 359 keeps the tombs: no air tomb broke early at 25H
(29 pulls before), one at 25N 19.7 s early at 65% spare (not the
model's), 25H Frost Bomb deaths 35 to 1. But they stood high: a median
14% (25H) and 16% (25N) at the 4th blast (aim 11-13%), the release took a
median 2.4/3.2 s a pull (aim 2 s), and air-tomb Asphyxiation ticks rose to
36/57 a pull (21/40). The model shut tombs only about 6%/3% of the hold:
183 of 212 25H and 323 of 362 25N tombs over 13% at the blast were open
2 s before it; shut ones ended a median 11.8%/13.1%, the 2 s error +0.9/
+1.2 points (worst -7.7/-4.3). The raid dealt 145k a second of the 152k
the 23.2 s hold needed (25H), 115k of 127k (25N); DPS bots hid 67-76% of
it, melee had no target 6.8%/3.5% (their hide tomb shut), and the top
third of tombs had more healers hiding behind them (0.75 against 0.51
25H, 1.04 against 0.54 25N): bomb hides counted healers as takers. 358
holds; `300 prisoner heals` n/a.

**Built:**

- 366: `sg.cold` `step`, a melee DPS bot along her bearing to it (M's
  within 4.5 yd of her) to `COLD_STEP` 27 or its own range if farther,
  turned ±15° then ±30° off the floor, beacons, tombs and 23 yd of the
  Tail Smash point; `own`, ranged DPS and healers without a heal-range
  node, to S (30 yd along her bearing to S while S lies under 27 yd off
  her). The escapes stay for other tanks; the carriers' raid spots take
  the step for them.
- 367: `UpdateColdLeap`, the cold leap trigger and action
  (`ACTION_EMERGENCY` + 6.4, over the Cold walk): a hunter or mage on its
  Cold run within 29.5 yd, not falling nor carrying Unchained Magic
  (review: a Blink would stack Instability through 141's grip stop), its
  spell ready and its spot past the leap (15.5/20 yd) faces away from
  (hunter) or toward (mage) the spot and casts where the landing is on
  the floor, clear of beacons and tombs, 23 yd off the Tail Smash point;
  it walks the rest. `sg.leap`.
- 368: the rim nodes give way to six slots on five places (Layout), from
  a 1.25 yd lattice search: the farthest place from L least, 21.5 yd off
  each other and S, M, F, T, 24 off the Tail Smash point. None fit 23, so
  `BACKLASH_KEEP` 23 to 21.5. Slot 3 shares 455 with slot 1 (two healers;
  the only place in T's reach), last in the healer order so a 10H pair
  spreads.
- Tombs: ranged DPS pick open air tombs in sight by spare per tank or DPS
  attacker, keeping their target at 75% of the best (`AIR_PICK_KEEP`);
  melee and tanks `near` while their hide tomb is shut; bomb hides count
  only tank and DPS takers.

**Retunes and back-outs:** `DRAIN_PRIOR_PCT_S` 1.0 to 0.5 (r26's
condition met: 25N median 16%); `SWING_CRIT` 2.0 to 1.5 (met on 25N's 16%
with no model-made early break, melee tombs not split out): both back on
any model-made `359 hold` early break. Margins kept (the one break had 65%
spare). `BACKLASH_KEEP` 21.5: back to 23, places refit, if 25H `backlash`
on non-carriers widens past 14 pulls. `AIR_PICK_KEEP` 0.75: to 0.9 if
ranged targets churn (`--targets`). `COLD_STEP` 27 (26.5-29.5): to 28.5
on melee `cold hits`. 25N throughput caps its mean near 18%, so 11-13% may
be out of reach there by targeting alone.

**Navprobe:** places 2 (4472.94, 2484.57, 203.38) and 4 (4442.94,
2509.57, 203.38), between grid nodes; the melee step at L (4445.50,
2490.64) is floor-checked live.

**Reader.** `368 places` replaces `355 rim`; `366 cold runs` and `367
leap` new, sharing `free_grips` with `338 circle`; docstring `step`,
`own`, `near`, `sg.leap`, slots; `--unchained` sources say place. On
4c6e27d26 the new lines fail as they should (melee 0 of 31, ranged 0 of
19; 0 of 12 leaps). Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Walks`,
`Unchained`, `Targets`, `TombModel`, `Triggers`, `Actions`, `Definition`;
none shared.

**Next window should show:** `366 cold runs` and `367 leap` passing,
`cold hits` under 12, Blistering Cold deaths no higher (16 25H, 15 25N);
`368 places` 30/30 at 25H, `backlash` no wider (14); `359 hold` with no
early break and the median at the 4th blast nearer 11-13%, `356 break` 2
s or less, air-tomb Asphyxiation under 36/57 ticks a pull; `near` picks
in `--targets`.

## Round 28 (382-385; w204 on 533cbd94e)

**Read:** decisions 382-385 with 209, 245, 254, 326, 338, 353-357 and
366-368; w204 25H job 1 and 25N job 2 (533cbd94e, 30 pulls each, all
wipes) with every pull's `--guide` and snapshots.

**Deaths a pull** (533cbd94e): 25N Frost Aura 9.7, her melee 7.2, Cleave
4.3, Frost Breath 3.4, Chilled 2.3, Blistering Cold 1.8, Backlash 1.4, Ice
Tomb 0.47, Asphyxiation 0.30, Tail Smash 0.20; 25H Frost Aura 14.7, her
melee 7.3, Cleave 3.1, Frost Breath 1.9, Chilled 1.3, Blistering Cold 1.2,
Ice Tomb 0.67, Asphyxiation 0.33, Tail Smash 0.30, Frost Bomb 0.07.

**Verdict on r27:** 366's melee step holds (797 of 815, 872 of 886 at
26-28 yd), `COLD_STEP` 27 stays. `368 places` 30/30; 25H `backlash` 15
pulls, one past its line of 14, but its hits fell 140 to 95: `BACKLASH_KEEP`
21.5 kept. The tomb retune holds: no early break, tombs at the 4th blast
13%/15% (14/16), break 2.3/3.0 s (2.4/3.2, aim 2), Asphyxiation ticks 35/56
(36/57); no back-out met, margins, `DRAIN_PRIOR_PCT_S` 0.5 and
`SWING_CRIT` 1.5 stay. Two bugs took Blistering Cold deaths to 36/55
(16/15): 367's Disengage (382) and `own`'s edge spots 10-24 yd off her
once S lay under 27 yd from her (16 of the 21 last-phase healer hits).

**Causes:** 382: 49 of 472 Disengages flew exactly backwards; right ones
still faced the pull a snapshot before (233 of 233), wrong ones their spot
(30 of 32), so the walk already ran and its facing won. Where it overwrites
the action's was not found by reading. 383: S was polar from her latch, so
each Cold's 6 yd drift moved it. 384: two spots 27-28 yd off her, hides from
14-22 yd away.

**Built** (coordinates with her at L):

- 382: the leap ends the bot's walk and spline before it faces; a failed
  cast is left to the walk. Behind a tomb it may turn up to 30° to pass
  the block by 5 yd.
- 383: S, H and HT fixed on L's ground while S lies 28-36 yd off her
  latch, else moved once; circles within 3 yd of S. The heal-range nodes,
  the grid and `own`'s edge spots are gone: a stand under 26 yd off her
  runs 30 yd out along its bearing, turned up to 60°. The frost aura
  paladin steps like melee. Heroic carriers wait at their place 29-42 s
  after the last cast.
- 384: one spot at 333°/20 (3° off the decision's 336°, inside its 5°: M
  13.0 and H 11.6 yd off it, not 12.1 and 10.9). Hides by role, each
  checked for floor, her sight and, holder healers, his; fallback straight
  behind, then 4 yd. Hiders step out along the shadow to 14-16 yd from 4.5
  s before the next landing; a late ranged or healer hide starts there, a
  late melee one waits for the next tomb. Instability in the last phase
  takes places 2, 4, 6 only, shared (5 is 17.5 yd off HT).
- 385: the last-phase Cold run to the ranged hide, for the holder's healers
  their own; warlocks to their circle first. It stays until its Buffet is
  gone.
- Two tombs on one spot: prisoners matched one to one, oldest tomb to
  longest tombed.
- Review: the leap waits out the global cooldown (40 of 329 first Blink
  tries failed on it, 34 leapt later; a failed try now ends the leap).
  Holder healers walk to HT once no Instability lies within 21.5 yd of the
  way (carriers kept places 1, 3 or 5 into 25H last phases, up to 5 s).

T, Tout, F, M, the free tank's Cold run and its hide are unchanged.

**Baselines (25H / 25N, 533cbd94e) and aims:**

| Line | Then | Aim |
|---|---|---|
| 382 leap way | 24 of 390 / 25 of 405 wrong (Blinks counted), 17 / 24 hit | 0 |
| 383 ranged ground | off S 33% / 33%, walked after 85% / 74% | 0 |
| 383 healer ground | off H 66% / 67%, walked 100% / 100% (747 runs); holder within 38 yd 80 / 86 of 90 | 0; no fewer |
| 383 holder cold | 10 of 116 / 7 of 126 (decision's window: 12, 6) | no more |
| 383 carrier wait | 175 of the 240 picked again walked off | 0 |
| 384 tomb spot, last beacons | 0 of 30 pulls | all |
| 384 hide walk | melee 21 / 20, ranged 19 / 19, healers 19 / 19 yd; about 3 s | under 15 |
| 384 moving | melee 33 / 35, ranged 34 / 36, healers 34 / 34% | under 30 |
| 384 frozen | 0 / 0 | 0 |
| buffet peak (median of pulls' worst) | melee 5 / 5, ranged 6 / 5, healers 5 / 6 | no rise |
| 384 holder sight | 8% / 12% out of reach or behind a tomb | under 10 |
| 385 last cold | 22 hits in 29 casts (ranged 11, healers 8) / 50 in 46 (28, 13); 4% / 3% behind a tomb | 0 hits |

**Back-outs:** two tomb spots (384) if a last-phase beacon freezes anyone
but its player in 3 of 30 pulls or non-tanks' Buffet peaks rise. 333° to
330° if M or H still splash. `HIDE_LEAVE_MS` 4500 to 6000 if hiders are
frozen. `NEXT_CAST_LATEST_MS` 42 s down if carriers stand idle.

**Navprobe** (tomb at 333°, the rest probed by the decisions): tomb
(4437.01, 2475.49); hides melee (4441.11, 2474.81), ranged (4444.77,
2473.18), holder healers (4443.44, 2470.57), T and Tout in sight from the
last; step out (4449.48, 2469.13), all z 203.4.

**Reader.** New lines above with their row functions; `384 tomb spot`
replaces `245 tomb spots`, `245 B healers` gone, `last beacons` wants spot
7, `366 cold runs` takes `tomb`, `buffet peak` names each role; `--last`
gives tombs by bearing and range. Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Tick`, `Beacons`,
`Unchained`, `Walks`, `Actions`; none shared.

## Round 29 (388; w206 on b126547b0)

**Read:** decisions 388, 384, 385, 368, 244-248; w206 25H job 1 and 25N
job 2 (30 pulls each) with every pull's `--guide`, `--last`, `death.acts`
and `dmg` rows; the figures below are over all 60.

**Deaths a pull:** 25N Frost Aura 6.8, her melee 3.4, Frost Breath 2.7,
Cleave 1.8, Chilled 1.7, own Backlash 1.7, Blistering Cold 0.37, Ice Tomb
0.30, Tail Smash and Asphyxiation 0.20; 25H Frost Aura 13.7, melee 6.6,
Cleave 3.7, Frost Breath 2.9, Chilled 2.1, Blistering Cold 0.60, Ice Tomb
0.50, Tail Smash 0.33, Backlash 0.30, Asphyxiation 0.20.

**Verdict on r28:** 25N 0 to 15 kills (A 8, B 2, C 5; 4, 0, 3 clean); 25H
none, medians 12/15/15%. 382 (0 wrong leaps), 383's ranged ground (1 pull)
and 384's walks (5-13 / 13-18 yd), `moving` and holder sight met. Missed:
`384 frozen` (its back-out line, 6 of 30 pulls), Buffet peaks up, last-phase
Cold hits 18/20, 25H Backlash 95 to 271 hits.

**Causes**

- *Frozen by another's beacon (9):* 6 the old tomb's prisoner, freed
  0.2-1.4 s before the landing or still inside; 2 beside its ice block,
  where the splash sweep finds no spot (`sg.splash` `blocked` 5-7 s); 1 by
  Icy Grip. No hider: they leave 4.5 s before.
- *Tombs die early:* 65% at 4.8/3.9 s, 40% at 6.6/5.7, 20% at 8.0/6.8,
  then 3.7/4.25% a second of what had landed.
- *25H Backlash:* ground 94, air 69, last 108. F drifts to 16 yd off places
  1 and 3; 5 is 17.5 yd off HT; 2 19.9 off the air stage. A cast in flight
  as Unchained Magic lands gives a stack, the carrier loses its slot (erased
  and handed on in the same pass, or none free) and drops it 17-54 yd into
  a walk across S or H.
- *First tank death by roster (25N 2, 10, 9 of 10):* swap timing, stacks,
  healers in reach and heals alike; damage taken is not (boss doc, Known
  gaps). One bug in all rosters: a healer hiding from Buffet lost every tick
  to a loop of `dps assist` setting her as its target and `hold` clearing
  it, so it cast 50/58% of its hide against 84/86% outside, and with the
  holder under 60% tank-duty healers stood idle 27-29% of it (7% outside).
- *Last-phase Cold:* 12 of 18 (25N) and 6 of 20 (25H) hit players already in
  a tomb, 20 yd off her or gripped to her feet: not avoidable on one spot.
  Of the free 20, 9 ran to a carrier place she had drifted within 8-25 yd
  of; ranged with every turn fouled stood 0-15 yd off her.

**Built** (coordinates with her at L)

- (a) `UpdateTombBreak` (`sg.tombbreak`) lets the newest tomb go so it
  breaks 4 s before the next landing: `TOMB_BREAK_LEAD_MS` 4000 (3-5 s) plus
  0.5 s and its health over 6000/7000 a second per living untombed ranged
  DPS bot, 9 s at most. Measured 7.7k/9.0k at 90-65%; the lower rate holds
  4 s with little leak (3 to 5.4 s over gaps of 18.7-22 s). Prisoners walk
  0.3 s after, 12 yd off in 2-3 s, so by 1-2 s before the landing nobody
  has an order to stand at the spot. A dying prisoner still opens it first.
- (b) `TOMB_FLOOR_PCT` 40 at both sizes, wear line 65%. Tombs should stand
  16/15 s.
- (c) `UNCHAINED_FREE_PCT` 5.
- (d) Places give way to the raid's spots, up to 5 yd, floor-checked; one
  pick per Instability, by the fewest players in reach where it drops,
  staying put included (`spot park`), in the air too. Offline on w206's
  windows: ground 137 to 79, air 70 to 6, last 252 to 18 players in reach.
  T, M, F, S, H, HT unmoved.
- Hiding healers keep their target. Cold: carriers' runs and fouled ones
  turn round her, a spot she drifts to is picked again. A dodge the sweep
  can't place goes straight out.

**Baselines and aims** (25N / 25H)

| Line | w206 | Aim |
|---|---|---|
| 384 frozen | 9 in 6 pulls / 0 | 0 |
| 388 old tomb, before the next landing | 6.8 / 8.0 s, 30 of 158 and 9 of 65 under 3 | 3-5 s, none under 3 |
| tomb stands (before the 6th death) | 13.5 / 11.5 s | 16 / 15 |
| tomb over its floor | 8.0 / 6.8 s over 20%, 7.3 / 6.5 over 40% | about 11 / 10 over 40% |
| hiders stacked at the break | 3 / 2.5 | 0-1 |
| Buffet peaks, melee / ranged / heal | 5/6/4.5, 6/7/6 | 4 or under |
| own Backlash deaths | 49 under 8%, 23 at 3-8%, 36 under 5% / 9 | under 36, none over 5% |
| her loss a second under 8% | 0.16% / 0.12% (3 pulls) | no lower |
| Backlash splash | 0 / 271 (94, 69, 108) | under 90 |
| first tank death, A B C | 2, 10, 9 / 10, 10, 9 of 10 | fewer |
| 6th death after 35% | 119 / 66 s | later |
| 388 hide heals | 50 of 84% / 58 of 86% | 85% of it or more |
| 385 free Cold hits | 6 / 14 | 0 |

**Back-outs:** (a) `frozen` in 3 of 30 pulls with leads of 3 s or more: two
spots, back to the user; median lead over 5.5 s: rates to 7500/8500, under
3: to 4500/5500. (b) last-phase Asphyxiation in 5 of 30 pulls, or `frozen`
from tombs still standing: floor 30. (c) none (the user's number); report
if her loss under 5% falls below 0.17% a second or 25N kills drop. (d) more
than 150 hits: `BACKLASH_KEEP` 23 for `park` only; `spot park` with 5
victims: ties to the slot.

**Navprobe** (x y): 5 in the last phase (4468.68, 2463.96), drifted (4467.1,
2461.7), (4469.1, 2463.8); 2 in the air (4474.50, 2484.57), drifted (4476.8,
2487.0), (4472.8, 2489.0); 1 and 3 as F drifts (4444.7, 2454.0), (4447.3,
2450.9), (4446.4, 2450.2), (4440.4, 2453.5); 4 (4441.2, 2512.5); 6 (4464.9,
2508.5), (4462.4, 2507.6). Each is floor-checked live from the old place and
falls back to it.

**Reader:** `388 old tomb` (for `tomb pace`), `388 hide heals`,
`--collapse`, `--unchained` hits by phase and place, `--last` tomb lives,
`385 last cold` with frozen ones apart, `spot park`; 5%, 40%. Tests.

**Code, shared code:** Sindragosa `State`, `Tick`, `Beacons`, `Common`,
`Targets`, `Unchained`, `Walks`, `Actions`; none shared.

## Round 30 (393; built before round 29 was pulled)

**Built:** `CoverStacks` (`Jobs/SindragosaSupport.cpp`): the holder's external
is due from 3 Buffet stacks when it is a warrior or druid with no tank button
ready or running, from 5 otherwise. Healers, range, order and the swap's
priority as before.

**Baseline** (b126547b0, 60 pulls, now in `--tanks`
and `hard_breaths`): last-phase breaths on a tank at 3+ stacks, tank deaths
within 1 s of landing, 25N / 25H: warrior 3 of 20 / 3 of 12, druid 8 of 49 / 6
of 18, paladin 4 of 57 / 4 of 23, death knight 1 of 26 / 2 of 14.

**Limit of the fix:** 5 of the 31 deaths meet its condition (warrior or druid
at 3-4 stacks, no button, no external) and a healer had an external ready in
one of them. 21 of the 31 began the breath under 45% health: the tank's health
as the breath starts decides more than the external.

**Next window must show:** `246 breath buttons` misses down; warrior and druid
deaths at 3-4 stacks with neither button nor external 0 where an external was
ready; paladin and death knight breath deaths not up (6 of 83 / 6 of 37).
**Back-out:** to 5 for every class if those rise past 12 in 60 pulls.

**Reader:** `hard_breaths`, `--tanks` lists them, `246 breath buttons` follows
393. **Shared code:** none.

## Round 31 (399; w208 on e6b08333b, w209 on 51896ce62)

**Read:** decision 399 and its facts sheet, its figures re-run; both windows'
120 pulls, 25H and 25N, through `--guide`, `--last`, `--collapse` and the new
`--lastheal`.

**Deaths a pull (w209):** 25N Frost Aura 1.4, Asphyxiation 0.67, Frost Breath
0.60, melee 0.53, own Backlash 0.47, Chilled 0.30. 25H Frost Aura 10.6, melee
8.4, Cleave 4.3, Frost Breath 2.0, Chilled 2.0, Blistering Cold 0.53, Tail
Smash 0.53, Ice Tomb 0.47.

**Verdict on r29** (25N/25H, w208 then w209): 25N 15 to 22 to 27 kills.

| Line | b126547b0 | Aim | Now | |
|---|---|---|---|---|
| 384 frozen, pulls | 6 / 0 | 0 | 6, 4 / 3, 3 | missed |
| old tomb's lead | 6.8 / 8.0 s | 3-5, none under 3 | 3.8, 4.0 / 3.7, 3.9, 19% under 3 | half |
| tomb stands, over 40% | 14.3, 7.3 / 12.3, 6.5 s | 16, 11 | 16.3, 7.3 / 16.3, 6.6 | half |
| hiders stacked at its break | 3 / 2.5 | 0-1 | 2, 2 / 2, 1 | half |
| Buffet peaks melee, ranged, heal | 5, 6, 4.5 / 6, 7, 6 | 4 | 5, 5, 3 / 6.5, 6, 4 | healers |
| own Backlash deaths | 49 / 9 | under 36 | 27, 17 / 3, 0 | met |
| Backlash on others | 271 | under 90 | 121, 76 | met |
| first tank death | 21 / 29 | fewer | 11, 5 / 29, 28 | 25N |
| hide heals against outside | 60, 67% | 85% | 103, 102% | met |

**r30** (w209): 393 holds: paladins and death knights died to 8 breaths at 3+
stacks, under its line of 12; `246 breath buttons` misses 0 and 1 (3, 3).

**Causes at 25H** (59 last phases, 53 lose the holder first)

- *Silence:* two healers or fewer able 68% of the time, 47 of the 53 deaths.
- *Externals:* one ready at 43 of 53, 33 of the 51 ready ones on a silent
  healer. To the pull's end the holder fell under 35% 261 times with one ready
  and none on it; 12 got it in 2 s.
- *Lone healer:* no duty, 12 deaths in 268 s. *Low holder:* 39% of its healers'
  casts under 60% went elsewhere, as party heals rank above the job's pick.
- *Deaths at 6+ stacks* (15, 18 with later tank deaths) come not past the swap
  but at the breath that ends their own hold, begun at 2-3 stacks. The first
  breath ends about 17 s in, as the first tomb lands; the free tank was elected
  at once at 2, took a third walking and met the next breath at 6-7. Holds begun
  before 32 s: 5 of 62 died from 0-1 stacks, 9 of 13 from 2-3.

**Built** (heroic (a); (b), (c) every difficulty)

- (a) `RelayHealers`, `RelayStops`, `LastHealSpot` in
  `Jobs/SindragosaUnchained`: State, and the boss doc's Duties. To 2
  Instability, shed from 3 Buffet; nobody goes out while her Icy Grip is near.
- (b) `COVER_LOW_PCT` 35 in `AssignCover`; Hand of Sacrifice from 50% of the
  paladin's own health (it died in 6 of 16 last-phase ones). No class action
  adds a second one to a covered holder (`GetSgCoveredHolder`).
- (c) `AssignHealers` deals a lone healer the tanks, and a relayed one its
  place's side, 1 tanks, 2 raid, out of the split; `GetSgLowHolder` (60%)
  and the multiplier `icc sindragosa holder heal`; `ShedsFirst` in
  `UpdateSwap`: a free tank at 2 stacks sheds first while the holder has 4 or
  fewer and a tomb stands or lands within 2 s.

**Next window (25H, `--lastheal`)**

| | Before (59 phases) | Aim |
|---|---|---|
| first tank death, median; holder first | 66 s; 53 | over 80 s; under 70% |
| two healers or fewer able | 68% | under 55% |
| a carrier's casts, effective healing; the raid's | 0.03, 1.2k; 2.9k a second | 0.08, 2.0k; 5k |
| its time at 4+ Buffet | 1% | under 20% |
| deaths charged to carriers | 4 | see (a) |
| healers' Backlash on others | 143 | under 100 |
| an external ready at the holder's death | 43 of 53 | under a third |
| `399 low cover` dips met | 12 of 261 (25N 7 of 97) | 70% |
| casts on the low holder | 61% (25N 60%) | 90% |
| holder deaths at 6+ stacks | 15 of 53 | under 10% |

**Back-outs**

- (a) 399's: heroic healers silent again if 25H's median first tank death is
  still 66 s or less, or if charged deaths rise over 4 in 59 last phases by
  more than holder-first losses fall under 53. Over 20% of carrying time at 4+
  Buffet: shed from 2.
- (b) 40% if over half the holder deaths still have one ready, 30% if over half
  have none left. Over 13 holy paladins dead under their own Hand of Sacrifice
  in 60 25H pulls (13; 25N 5): out of the low cover.
- (c) Over 16 tank deaths to breaths at 3-5 stacks in 60 25H pulls (10): the old
  election.
- 25N under 22 clean of 30 (26): (b) or (c), as (a) never runs there.

**Navprobe**, place 1 in heroic's last phase, z 203.38, with her latched at L,
6 and 13 yd east of it; clearance at L to T (the holder; heal reach 38), F, the
tomb, the holder healers' hide, HT, Tout and `free out` (Cold runs only):

| From her | x | y | T | F | tomb | hide | HT | Tout | free out |
|---|---|---|---|---|---|---|---|---|---|
| 286°/41 | 4430.49 | 2445.16, 2439.16, 2432.16 | 24.2 | 30.4 | 31.0 | 28.5 | 25.6 | 16.8 | 16.2 |
| 286°/39 | 4429.94 | 2447.08, 2441.08, 2434.08 | 22.3 | 28.5 | 29.3 | 27.1 | 24.6 | 15.0 | 14.4 |
| 284°/40 | 4428.87 | 2445.76, 2439.76, 2432.76 | 23.0 | 29.8 | 30.8 | 28.7 | 26.2 | 15.3 | 15.9 |

S, H and M lie 36-44 yd off all three, the other hides 30 or more. The bot
probes them live from T and shuts the place if none stands. Place 2 (4472.94,
2484.57) is unchanged, 57 yd off T: raid healing only.

**Reader:** `--lastheal` (`last_healing`), `399 low cover`; `357 swap` within
10 s of the breath, `244 unchained last` and `healer hide` allow the relay.

**Code:** Sindragosa's `State`, `Tick`, `Unchained`, `Walks`, `Heals`,
`Support`, `Tanks`, `Multipliers`, `Definition`. **Shared code:** none.

## Round 32 (404's Guardian Spirits, 407; w212 on 9c5770c57)

**Read:** decisions 399, 404, 407, the facts sheet, the scripts behind 407
re-run, w212's 60 pulls (25H and 25N, 30 last phases each) through `--guide`,
`--lastheal` and the new `--aims`.

**Deaths (30 pulls):** 25H Frost Aura 429, melee 191, Chilled 69, Cleave 59,
Frost Breath 58, Backlash 17, Ice Tomb 12, Blistering Cold 11, others 10. 25N,
last phase: Frost Aura or Chilled 42, own Backlash 27 of 109.

**Verdict on r31** (25H, `--lastheal`; table in the boss doc): met: first tank
death 82 s (over 80), holder first 19 of 30 (under 70%), carriers 0.13 casts and
2.2k, time at 4+ Buffet 7%, casts on the low holder 91%. Nearly: external ready
at the holder's death 7 of 19 (a third), deaths at 6+ stacks 2 of 19 (10%).
Missed: two healers or fewer able 64% (55), healers' Backlash on others 164
(100), `399 low cover` 16 of 67 dips (70%), charged deaths 11 (kept, 404). 25N:
29 kills, 23 clean, no back-out.

**Causes:** decision 407's, held on the same pulls: the hide starts at 3 stacks
and lasts till clean, so a cast a tomb covers (295 of 431) finds 32% of ranged
and 30% of melee hidden; S lies 18 yd from the hide; a late arrival's walk was a
hazard along its whole length; carriers have two places, a relay and 2 stacks.

**Built,** a commit each, last phase only, every difficulty and size but (d):

1. *407a* `a02501403`: the hazard is where the beacon will freeze (`FreezeSpot`).
2. *404* `4e0e41a99`: no class Guardian Spirit but on the holder.
3. *407b* `0f6cc5276` with `9cf70b507` (take both out together): S2 for ranged
   and raid healers, their Cold run and the circles; M2; a dodge there clears 12
   yd, else S2 itself fouls.
4. *407c* `ddeea6660`: `Jobs/SindragosaBuffet`, one clock (`sg.tick`) every
   role reads; hides at every covered cast, melee at 2 stacks.
5. *407d* `e94e584f1`, heroic: far shadow, healers to 4 Instability on normal too.
6. *Review:* a far shadow the tomb leaves in her sight (6% of covered casts on
   w212's tombs) sheds at 3 stacks; the 3-stack cut reaches channels, heals
   aside; the holder's healers time their step from HT.

**Off the decision's letter:** S2 lies 5 yd beside the line, not 4: there one or
two block rotations of four hide a point, so its sight would change from tomb to
tomb. Far shadow at 51 yd where the floor allows, else 50 to 47, S2 and HT
turned off it. HT follows her latch like S2. The holder's healers stay behind
the tomb between casts; chilled bots hide at every covered one. The free tank's
beacon wait keeps 21.5 yd off the far shadow. **No floor place** (her about 13
yd east): old place 2, in her sight, one healer at a time; the rest silent,
hiding for the casts.

**Lane numbers:** behind the tomb 0.5 s before the cast (0.3-1); 4 Instability
(3-5); covered until 3.5 s before the next landing.

**Next window must show** (`sindragosa.py --window <report>`, to the sixth death):

| | 25H now (25N) | Aim |
|---|---|---|
| (a) dodges from a beacon freezing over 10.5 yd off, a pull | 28 (54) | 5 |
| (b) ranged walks to the stand over 10 yd, a pull | 29 (62) | 8 |
| (b) ranged time on her; casts on her a second | 30%, 0.22 (33%, 0.24) | 40%, up |
| (c) out of sight at a covered cast: ranged, healers, melee, free tank | 32, 61, 30, 44% (32, 88, 31, 42) | 75, 70, 40, 75% |
| (c) stacks off the tanks; melee at 3+ | 1.5, 28% (1.5, 34%) | 0.8, 10% |
| (c) a hide: ranged, melee, healers | 7.7, 8.0, 11.7 s | 3.5, 5 s, - |
| (c) swaps to a clean tank | 68 of 133 (84 of 241) | 75% |
| (d) healer time: carrier casting, silent | 5, 46% (9, 28%) | 20, 25% |
| (d) healing a second: free, hidden, carrier, silent | 13.8, 13.2, 9.9, 1.5k | - |
| (d) Backlash hits off carriers, a pull | 3.3 (0) | 6 or fewer |
| Guardian Spirits off the holder | 11 of 23 (16 of 29) | 0 |
| first tank death | 82 s (130) | 75 s or later |
| sixth death; her health lost by then | 86 s, 20% (146 s in 6 pulls) | 110 s, 27% |

**Back-outs**

- (a) `384 frozen` over 8 pulls of 30 (25N 5, 25H 3): the walk a hazard again.
- 404: fewer than 12 Guardian Spirits on the holder in 30 25H pulls (12): the
  block holds them back.
- (b) `cold hits` over 14 of 30 at 25H (9; 25N 12), or ranged on her under 30%:
  S again, hides as built.
- (c) Her health lost a second under 0.20% (0.23) with the sixth death before
  100 s: melee go at 3 stacks, ranged too if their time on her is under 30%.
  First tank death before 75 s: the free tank from 1 stack again.
- (d) = (e), 25H, among the first six deaths of 30 last phases: Backlash and
  carriers' (3 and 56 of 180) up by more than Frost Aura and Chilled (129) fall,
  with the sixth death no later than 86 s. Whole phases, a phase: 0.27 and 6.3
  against 16.5. 25N, where only the cap changed: 0.9 and 0.77 against 1.4; own
  Backlash deaths over 36 in 30 pulls (25): 2 again.
- 25N under 26 kills of 30 (29) or 20 clean (23): (c) first, then (b).

**Navprobe**, z 203.4, y with her at L; 6 and 13 yd east take y -6 and -13, the
tomb (4437.01, 2475.49) too.

| Place | x | y | Her sight |
|---|---|---|---|
| S2 | 4444.75 | 2465.93 | in sight |
| M2 | 4439.49 | 2487.44 | in sight |
| HT normal; heroic | 4447.19; 4445.15 | 2464.57; 2464.43 | any |
| far 51, 50, 49 | 4466.90, 4466.01, 4465.12 | 2465.87, 2466.33, 2466.78 | hidden |
| far 48, 47 | 4464.23, 4463.34 | 2467.23, 2467.69 | hidden |
| S2 for far 50, 49, 48, 47 | 4444.07, 4443.35, 4442.59, 4441.82 | 2465.41, 2464.95, 2464.53, 2464.17 | in sight |
| HT for far 50, 49, 48, 47 | 4444.30, 4443.48, 4442.69, 4441.93 | 2464.30, 2464.11, 2463.86, 2463.55 | any |
| hides: melee, tank | 4441.12, 4440.57 | 2474.81, 2473.67 | hidden |
| hides: ranged at most, holder healers | 4444.14, 4443.44 | 2471.86, 2470.57 | hidden |
| place 1 | 4430.49 | 2445.16 | in sight |

Place 5: (4473.51, 2486.33) at L, (4472.94, 2484.57) at both others. The bots
probe S2, HT and the far places live. By the grid the far places have no floor
at 13 yd. At L with far 51: S2 25.2 and HT 24.2 off place 1, HT 13.7 off the
tomb, T 47.7 off the far shadow. 10-man: the same places, fewer people on them;
its one healer carrier takes place 1, from 3 Buffet stacks the far shadow.

**Reader:** `--aims`, `--window`, `407 ticks` (for `healer hide`, `326 free
hide`, `328 tomb arrival`); `244`, `298`, `368`, `tank heal` follow the places.
**Code:** Sindragosa's `Beacons`, `Buffet` (new), `Support`, `Targets`,
`Unchained`, `Walks`, `Actions`, `Multipliers`, `Definition`, `State`, `Tick`.
**Shared code:** none.

## Round 33 (409d, the needless dodges; w214 on f43c5bc90)

**Read:** decisions 407 and 409d, the two window 214 reports, every counted 25H
pull's last phase (28 of 30) through scripts and `--window`, 700 traces for the
splash's reach. The verdict on r32 stands in State, both causes with it.

**The dodge: the trigger comes in, no place moves.** 70157's splash is 10 yd
centre to centre in the DBC and the core's check; over 700 pulls it hit one
standing bot beyond 10.1 yd (13.1) and missed thousands at 11-15; 378 of 380
beaconed bots froze on the spot. So `LAST_SPLASH_TRIGGER` 11 starts and ends a
last-phase dodge and gives up a hide (`c8654e120`). Every hide spot stays where
it was, 11.2 yd off or more, hidden as before.

*The same sum elsewhere:* a place's floor stays `SPLASH_TRIGGER` 12, now 11 plus
`PARK` 1, held by a `static_assert`. S2 12.3, M2 12.2, the free tank's beacon
wait 13, tail dodge exits, Cold spots, a dodging bot's shadow and leap landings
all hold; the air's 12 and 13.5 keep places 15 yd off (the stage), its detour
points at 12 are walked through, not parked on.

**What it does not reach** (question 1). Of 29.6 a pull only about 8 start at
S2, M2 or a hide's edge. About 13 are damage dealer carriers on the way to
places 4-6, 3 the free tank on the way to its wait, 4 melee wearing the old
tomb: their walk goes through the splash, the dodge pushes out for 0.2 s, up to
24 times a beacon. 25N: 12 of 32, but 54 of its 61 s of dodging were bots parked
at 11-12.5 yd. Expect 15-20 a pull at 25H and about 12 at 25N, not 5.

**The carriers** (`9541f4b76`, heroic's last phase):

- *A third heal place.* Three healers carry at once 47% of the time and had two
  places. Slot 3 opens on place 2's old spot while the far shadow has a floor;
  the order is 1, far, 3. Those sharing a place move to a free one once their
  Instability is gone (22 of 30 doubles on place 1 began with the phase: on the
  ground 1 and 3 are one place).
- *The cap.* 2 Instability with another living, untombed carrier within 20.5 yd,
  else 4. A carrier that already holds 2 or more when a neighbour arrives stops
  at once: its cast is cut, it keeps its place and casts nothing until
  Instability runs out (5 s at most) and bursts, then goes to 2, or to 4 once
  the neighbour is gone.
- *Damage dealer place 5* was not in the far place's 20 yd: it lay 21.5 off, and
  is now slot 3's. The dealers hit in its name were hiding in or walking through
  the tomb's shadow 12-19 yd off the far place, so a hide there no longer counts
  as reached within 20.5 yd of it and they walk on to the raid's side. 5 stands
  with 6, 38 yd off the far place, 1 yd off 6's old spot to clear slot 3.
- *Review:* the cap's cut read a latch a casting bot never updates, now its
  stacks; a damage dealer with a healer slot from the ground gives it up (2 of
  28 pulls, one in the far shadow for 48 s).

**Coordinates to navprobe**, z 203.4, her at L:

| Place | x | y | Off |
|---|---|---|---|
| healer 3 (was dealer 5's, probed in r32) | 4473.51 | 2486.33 | far 21.5, M2 34, S2 35 |
| dealers 5 and 6 | 4463.73 | 2505.48 | healer 3 21.5, her 49.2 |

With the far place at 50 to 47: (4473.64, 2486.42) to (4473.97, 2486.38) and
(4463.71, 2505.49) to (4463.79, 2505.31). With her 6 yd east both are the old
places 2 (4472.94, 2484.57) and 6 (4464.19, 2504.57); healer 3 then reaches
melee, S2 lies 37-41 yd off. The bots check each floor live, else keep the old
spot.

**Next window must show** (`--window`, 25H, to the sixth death):

| | f43c5bc90 | Aim | Expected |
|---|---|---|---|
| needless dodges a pull (25N) | 29.6 (32.1) | 5 | 15-20 (12) |
| their seconds (25N) | 18 (61) | - | 9 (10) |
| Backlash on others | 12.1 | 6 | 9-10 |
| of it from heal places 1, 2, far, 3 and 5 | 4.1 | 1.5 | 1.5 |
| Backlash on another carrier | 11.6 | - | 5 |
| heal places with a carrier within 20 yd | 68% | 25% | 25% |
| silent healer time | 36% | 36% | 33-36% |

**Back-outs**

- Dodge: `384 frozen` over 8 of 30 pulls (25H 3 of 34, 25N 0 of 30), or a
  standing bot hit by a tomb from over 10 yd: 12 again, S2 and M2 at 13.
- Third place: `spot 3` carriers heal under 3.1k a second (the shared far
  shadow's), or 25H's silent healer time over 40%: back to the shared far
  shadow, cap kept.
- Cap: silent healer time over 36% with places shared over 25%: 3 when shared.
- 25H under 4 of 30 kills (6) or the sixth death before 95 s (100): all of 409d.

**Questions**

1. *Bots whose own walk crosses the place where a beaconed player will freeze.*
   They step into the splash and jump out again, many times in a row. A bot
   walking to its raid spot already waits outside, or crosses when it is out 0.5
   s before the tomb lands. May the walks of carriers and of the free tank do
   the same, and melee on the old tomb wait at their own spot? Yes: about 5
   needless dodges a pull are left instead of 15-20.
2. *Heroic damage dealers with Unchained Magic in the last phase.* They cast
   nothing there, so they gain no Instability and cannot hurt anyone, but still
   walk about 40 yd to their own places. May those without Instability stay with
   the ranged and hide with them? Yes: it saves both walks, and removes 13 of
   the 20 in question 1.
3. *Instability brought into the last phase.* In its first 5.5 s healers run
   from their ground place past the tanks, and Backlash hits 3.1 players a pull.
   May heroic carriers stop casting from 37% of her health until the phase
   starts? Yes: it costs each about 7 s of casting once a pull.
4. *Bots hiding behind the tomb stand 20.0-20.3 yd from the healer in the far
   shadow.* Backlash reaches 20, but that healer stops while anyone is within
   20.5, 39 s a pull. May it be 20.1? Yes; back to 20.5 if hits from there rise.

**Reader:** `--aims` says what each Backlash burst's carrier did and how long
heal places are shared; `spot 3` is a heal place. **Code:** Sindragosa's
`Walks`, `Unchained`, `Common`, `State`. **Shared code:** none.

## Round 34 (414 h-k and 415; window 215 on 0a1cfda74)

**Read:** decisions 414 h-k and 415, the window 214 and 215 reports, all 126
counted pulls through `--window` and scripts, the shared healing's code and
README. The verdict on r33 stands in State. It answers r33's four questions.

**415, heals timed before the hits.** At 25H 16 tanks in 12 of 30 pulls went from
60% or more to dead within 4 s with the raid up; 14 in the last phase, 9 with a
breath among the hits, 2 with a cast heal under way at the first one.
`Jobs/SindragosaPredict` feeds the shared part her swings and the breath she is
casting.

- *Who heals ahead:* one healer, in the last phase only: the first paladin,
  shaman, druid, then priest dealt the tanks who is untombed, standing, not
  beaconed, without Unchained Magic or its hold, with the holder in reach and
  sight. Nobody when none is.
- *When it stops:* as one of these ends (an ice block, Instability's hold, a walk
  to hide), before a cast that would run past the healer's Buffet step, while a
  paladin's Beacon of Light is missing, and as the holder dies.
- *Spikes*, the fast heals against a hit that would kill: every healer bot
  neither tombed nor unchained-held, ground and last phase; instants only on a
  stand walk, none on another (review).
- *Why one, and not on the ground:* replayed on this window's and the last one's
  34 deaths, spikes alone save 25, with one healer ahead too 30, with two still
  30; 4 of the 34 fell on the ground, and the mana is needed later.

**The breath, first user of `casts`,** checked on 862 real ones of this window:
834 hit one player, a median 71 ms after the cast's end (p95 108). None went over
its top roll times the tank's own cut (0.80 a paladin, warrior or death knight,
0.845 a bear) and the Buffet stacks; the least resisted was 10%, as the formula
says. The trace now has the size read (`sg.breathhit`), so the reader checks
each.

**Shared code, a bug fixed in its own commit:** the forecast put a boss's next
swing right at the end of a cast under way. The core restarts the swing timer
there: after her breath the next swing came a median 1.79 s later (p10 1.4, her
swing is 1.5 s), after the Lich King's Infest 1.86 s (n 271), after Defile 1.93 s
(n 85). It now counts a full swing from the cast's end. The Lich King's heals
ahead change with it: they land after the real swing following Infest or Defile.

**414**

- *(h)* carriers', the free tank's and hiding bots' walks wait outside the next
  tomb's splash, or cross it when out 0.5 s before it lands; chilled melee stay
  at M2 while anyone is beaconed, not on the old tomb.
- *(i)* heroic damage dealers without Instability take no last-phase place until
  she is under 7% (review).
- *(j)* heroic carriers stop from 37% until the last phase.
- *(k)* the far shadow's carrier stops for bots within 20.1 yd.

**Found on the way, fixed for (i):** damage dealers' Backlash is 4.8 of the 11.4
hits on others a pull. In 22 of 276 last-phase windows a cast ended up to 0.5 s
after Unchained Magic landed and gave them Instability in the ranged group. Casts
were cut every 250 ms, now every 50 in the last phase: about half of the 22.

**Review fixes:** spikes counted instants of healers on a dodge, hide or carrier
walk, whose row takes every tick, about 20% of their last-phase time at 25H, so
nobody else was asked. Damage dealers left with the ranged would burst there
under 5%, where every carrier casts freely (388): 16 of 30 25H pulls got there,
for a median 26 s; now out from 7%, 8-20 s before. The breath's cone is 75° on
10N. A paladin's missing Beacon no longer stops its heals ahead with the holder
under 60%, where that Beacon can't be cast.

**Next window must show** (`--window`; 25H, 25N in brackets):

| | 0a1cfda74 | Expected |
|---|---|---|
| pulls with a tank dead from 60% in 4 s | 12 of 30, 16 deaths (0) | 5 or fewer (0) |
| cast heal under way, last phase: swings, breaths | 30%, 23% (34, 35) | 60% of both |
| breaths over the size read | - | none |
| needless dodges a pull | 19.8 (18.1) | 5-8 (5-8) |
| Backlash on others | 11.4 | 7-8 |
| of it damage dealers'; the phase's start | 4.8; 1.8 | 2.5; under 0.5 |
| kills | 10 (30) | 12 or more (30) |

**Back-outs**

- Heals ahead, spikes kept: healer mana at the sixth death under 50% or the
  lowest healer's median under 10% (62, 23; 25N 45 and 20, was 61, 44); deaths
  before the first tank's over 2.2 a minute (1.63; 25N 0.6, was 0.33); or tanks
  still dying so in over 8 of 30 pulls.
- (h): first tank death before 70 s (80), or `384 frozen` over 8 of 30 (3).
- (i): Backlash on others from `spot park` over 4 a pull (2.7); its 7%: Backlash
  on others from 7% down over 6 a pull that gets there (3.9 in 16 pulls).
- (j): 25H kills under 6 or the sixth death before 93 s (98).
- (k): Backlash from the far shadow over 2 a pull (1.1).

**Question 1.** *The holy paladin's Beacon of Light copies its heals to one
tank.* Half of the time it sits on the tank she is not hitting, so heals on the
raid do not reach the one who needs them. May the paladin keep it on the tank
that holds her, as for the Lich King, moved at each swap (one instant cast)?
Yes: his heals on hurt players then heal the holder too.

**Reader:** `--ahead`, also in `--window`: each figure on heals with its old
value, aim and back-out. **Code:** Sindragosa's `Predict` (new), `Common`, `Unchained`,
`Walks`, `Targets`, `Actions`, `Triggers`, `Definition`, `State`, `Tick`.
**Shared code:** `RaidPredictiveHealing.cpp` (the swing after a cast). No new
coordinates.

## Round 35 (420, the user's order; built before round 34 was judged)

**Read:** decisions 420 and 388, both window 215 reports (60 last phases on
0a1cfda74, the build before r34), the core's area target search. No verdict on
r34: its aims and back-outs stay (below).

**What the traces say of 0a1cfda74.** Melee at 25H could hit her for 55% of the
last phase, a tomb for 9%, neither for 35%: 11 hidden, 7 chilled before the
first tomb, 5 chilled beside one, 4 between two, 4 walking, 3 in the Cold. The
order's 19% counted chilled time only. Before the first tomb, between two and in
the Cold no place helps, so the aim is 28%, not 8%. Ranged were on her for 33%:
every one of them wore each new tomb.

**Built**

- *(a)* The tomb spot 5° and 1 yd nearer melee, 338°/19: both of 384's margins
  are used up.
- *(b)* `MT`, 4 yd along her flank from M2: 19.0 yd off her, 8.2 off the tomb,
  93° off her facing. Open once a tomb stands, shut 3 s before the next lands
  and while she stands over 21 yd off it. Both places and the way between them
  reach her.
- *(c)* A chilled melee dealer hits the tomb from there, and no longer waits at
  M2 while anyone is beaconed (414 h kept it off the old tomb for the splash:
  the 3 s cover that).
- *(b), from the review:* no Killing Spree while anyone is beaconed. From MT the tomb is always in its
  10 yd, and on 0a1cfda74 it left 2 of the 7 frozen on the old tomb. A walk begun during one stood
  still up to 4.7 s (28 times, 60 pulls), as each refused retry restarted the wait of the stall
  release (`IccSindragosaBossWalkAction::WalkTo`); now 0.5 s.
- *(d)* Ranged stay on her. Only those hiding, chilled or without sight of her
  wear the new tomb, plus as many `hands` as it needs to be gone 4 s before the
  next lands: its health over the time left, less 3000 a second per melee dealer
  and 1500 per ranged one, one hand per 5000. The break call counts with the
  same rates, so it comes earlier.

**Cleave.** Area attacks reached the tomb from M2 already: the core adds the
tomb's 6 yd to the spell's radius. Melee's splash took about 2k a second off it,
so the slide gives time on target, not cleave. What cost cleave was the hold: from
65% of the tomb's health, about 5 s after a landing, no area attack near it ran,
on her neither. One that hits at once now runs to 50%, one that lasts still
stops at 65%. A tomb should reach 40% about 8 s after landing (7), be let go
about 11 s after it (14), mostly to melee and hiders, and go 4 s before the next
as now.

**Checked on paper** (all sizes, her drift from 4 yd west to 14 east): the
holder's healers reach T at 26 yd and Tout at 30 from their hide, their line 6.4
yd or more past the tomb; every stand but MT and F is 12 yd or more off a
landing; every hide but melee's 28 off her; no carrier place lost that was not
already. The far shadow kept its place, 0.5 yd beside the line instead of 5: 5
beside the turned line lost place 3.

**Unprobed, at L:** tomb (4436.81, 2477.45); MT (4438.16, 2485.56); M2 (4439.10,
2489.43); S2 (4444.71, 2468.03), normal (4445.35, 2468.60); HT heroic (4444.92,
2464.41); far shadow (4466.66, 2465.93); hides: melee (4440.94, 2477.08), ranged
(4445.15, 2474.08), Cold (4445.66, 2475.45), holder's healers (4444.57,
2472.74); places 3 (4473.52, 2486.30), 4 (4443.13, 2510.55), 5 and 6 (4463.74,
2505.45).

**Next window must show** (`--window`, its `cleave` block; 25H, 25N in brackets):

| | 0a1cfda74 | Expected | Back out |
|---|---|---|---|
| melee on neither | 35% (33) | 28 (26) or less | over 35 (33) |
| melee on her | 55% (56) | more | under 50 |
| ranged on her | 33% (41) | 39 (47) | under 33 (41) |
| damage a second on her | 145k (109k) | 155k (116k) | under 145k (109k) |
| tombs gone under 3 s before the next | 28 of 130 (14 of 164) | no more | over a third (a fifth) |
| frozen without a beacon | 7 in 3 pulls (0) | 5 or fewer (0) | over 7 (3) |

Back out what fired: melee time or frozen players, MT; ranged time or damage,
the hands; late tombs, 5000 a hand down to 3500 first, then the hands.

**From round 34, still to judge** (`--ahead`, `--aims`; its text is in the
history). Expected at 25H: 5 pulls or fewer of 30 with a tank dead from 60% in 4
s (12), a cast heal under way at 60% of last-phase swings and breaths (30, 23),
needless dodges 5-8 a pull (19.8; 25N 18.1), Backlash on others 7-8 (11.4), 12
kills or more (10; 25N 30). Back-outs:

- Heals ahead, spikes kept: healer mana at the sixth death under 50% or the
  lowest healer's median under 10% (62, 23; 25N 45, 20); deaths before the first
  tank's over 2.2 a minute (1.63; 25N 0.6); or tanks still dying so in over 8.
- (h): first tank death before 70 s (80), or `384 frozen` over 8 of 30 (3).
- (i): Backlash on others from `spot park` over 4 a pull (2.7), or from her 7%
  down over 6 a pull that gets there (3.9).
- (j): 25H kills under 6 or the sixth death before 93 s (98).
- (k): Backlash from the far shadow over 2 a pull (1.1).

**Question 1** (from round 34). *The holy paladin's Beacon of Light copies his
heals to one tank.* Half of the time it sits on the tank she is not hitting, so
his heals on the raid do not reach the one who needs them. May he keep it on the
tank that holds her, as for the Lich King, moved at each swap (one instant cast)?
Yes: his heals on hurt players then heal that tank too.

**Reader:** `--cleave`, also in `--window`; `sg.tombhands`. **Code:** Sindragosa's
`Common`, `Targets`, `Walks`, `Unchained`, `Multipliers`, `Actions`, `Definition`, `State`, `Tick`.
**Shared code:** none.

## Round 36 (423, the user's order; ten 25H and ten 25N pulls of 24171ceaa read)

**Order:** the holy paladin keeps Beacon of Light on the tank she is hitting,
moved at each swap, every size, as for the Lich King. Round 35's question 1,
answered yes; nothing else in this round.

**What the traces say of 24171ceaa** (`--light`). The class node keeps the first
tank it picked until the 90 s run out. On her tank: ground 65%, last phase 48%
(25N 58, 56). Of the last phase it was off him 27% with the paladin able to
cast, 12% silent, 8% with the holder under 60%, 3% in ice. Of 46 new holders 21
got it, after a median 2.2 s (25N 35 of 58, 5.5 s). 77% of his direct heals
reached her tank, 45% as a copy; 19% were copied to the other (25N 72, 44, 24).

**Built, from the Lich King's files**

- *The cast* (+4.75, under spikes, Hand of Freedom and beacon heals, over the
  heal ahead and the stand walk; the Buffet hide and the carrier's walk go
  first): when it is missing on the holder or has under 5 s left, he is within
  60 yd and in sight, and no holder under 60% waits for a direct heal. So one on
  the right tank is not cast again before it runs low. The class beacon nodes
  are held while she is live.
- *The heals:* a heal on the beaconed tank makes no copy. So with it on the hurt
  holder a tank-side paladin heals the lowest other hurt member whose heal it
  copies. The heal ahead takes the same one. A holder under 60% in the last
  phase still gets the direct heal (399c); a prisoner of his side and a free tank
  hurt worse than the holder keep their turn.

**The cases asked for**

| Case | What the beacon does |
|---|---|
| air phase | she hits nobody: stays on the living tank that has it, re-cast there only under 5 s, on the holder when it is gone; moves at touchdown |
| the paladin in an ice block, or silent (his Unchained Magic hold; heroic from 37% to the last phase) | not cast; stays where it is and moves on his first free cast. A carrier still allowed to cast pays one Instability for it, normal and heroic |
| her tank dies | `sg.tank` names the other living tank within 0.25 s, the beacon follows on his next free cast; no living tank, no cast |
| the holder in an ice block | not cast until he is out |
| two holy paladins | both on her tank: the two auras stack, each copies its own heals. No roster of ours has two, so untested |
| no holy paladin | nothing (10-man designs without one) |

**Copies that do not land.** A copy needs the tank within 60 yd *and* in sight
of the paladin, and the tank's 53651 on the healed member. Read on eight pulls:
715 of about 755 landed, 13 of 14 misses looked into had an ice block between
paladin and tank. The heal on the other member is picked by that test. The
shared forecast still counts every copy: the review took fa9432542's fix to it
back out, as 423 is Sindragosa's alone and the Lich King, Thorim, Algalon,
Yogg-Saron and Anub'arak, which use it too, would need new pulls. Worth making
with the next change to `RaidPredictiveHealing`, which pulls them anyway.

**Replayed** on the same pulls, 1.25 s to each cast: on her tank 99% of the
ground and 79% of the last phase (25N 99, 93), 6.7 casts a pull (7.0; 25N 11.0
for 9.1). What stays off at 25H is the paladin's silence and ice.

**Next window must show** (`--window`, its beacon block; 25H, 25N in brackets):

| | 24171ceaa | Expected | Back out |
|---|---|---|---|
| on her tank, ground | 65% (58) | 90 (95) | under 70 (75) |
| on her tank, last phase | 48% (56) | 75 (88) | under 55 (65) |
| a new holder without it | 2.2 s (5.5), 21 of 46 (35 of 58) got it | 3 s or less, most | - |
| casts a paladin | 7.0 (9.1), none early | about the same | over 10 (14), or over 1 early a pull |
| direct heals reaching her tank | 77% (72) | 88 (88) | under 75 (70) |
| his mana, last phase's start and end | 72, 39% (76, 47) | about the same | under 55 or 20 (60 or 30) |

Back out: the shares or the heals, the whole cast (class nodes back); casts,
re-cast only on a change that held 3 s; mana, the heals on others (heal the
holder directly, the beacon still follows). His heals ahead now more often land
as copies, so 415's share of swings with a heal under way should rise over 38%.

**From round 35, still to judge** (420, built in e31714109, in the same next
window; `cleave` block; its text is in the history):

| | 0a1cfda74 | Expected | Back out |
|---|---|---|---|
| melee on neither | 35% (33) | 28 (26) or less | over 35 (33) |
| melee on her | 55% (56) | more | under 50 |
| ranged on her | 33% (41) | 39 (47) | under 33 (41) |
| damage a second on her | 145k (109k) | 155k (116k) | under 145k (109k) |
| tombs gone under 3 s before the next | 28 of 130 (14 of 164) | no more | over a third (a fifth) |
| frozen without a beacon | 7 in 3 pulls (0) | 5 or fewer (0) | over 7 (3) |

Back out what fired: melee time or frozen players, MT; ranged time or damage,
the hands; late tombs, 5000 a hand down to 3500 first, then the hands.

**Reader:** `--light`, also in `--window`; `--window --jobs <n>`. **Code:** Sindragosa's
`Heals`, `Predict`, `Actions`, `Triggers`, `Definition`. No tank place or run
touched. **Shared code:** none.

## Round 37 (window 219 on 0cbe79887: rounds 34-36 judged)

**Verdicts**, 25H, 25N in brackets where measured:

- *r36, 423 (Beacon of Light):* on her tank 100% of the ground and 86% of the
  last phase (100, 95; aim 90, 75), a new holder gets it after 0.6 s, 7.5 casts,
  98% of his direct heals reach her tank (96). Holds.
- *r35, 420 (cleaved tomb):* melee on neither 27% (22; aim 28, 26), on her 57%
  (59), ranged on her 46% (51; aim 39, 47), damage on her 166k (125k; aim 155k,
  116k), 3 of 105 tombs gone under 3 s before the next (13 of 151), 1 frozen
  without a beacon (3). Holds.
- *r34, 414-415:* first tank dead at a median 88 s (back-out 70), sixth player
  101 s (93), 15 kills (6), healer mana 61%, the lowest 30% at the end (50, 10),
  a tank dead in one burst in 8 pulls (none; back-out over 8). Holds. Two
  back-outs fired by the letter:
  - (i) Backlash on others from her 7% down 18 a pull that gets there (6): free casting under
    her 5%, the user's 244. Kept, question 2.
  - (k) from the far shadow 3.6 a pull (2): not its 20.1 yd stop. Of 173 hits
    above 5%, 1 was on a bot 20.1-20.5 yd off at the last cast; 84 on bots that
    stepped into hides 19.4-20.0 yd off it, 39 with the carrier on a beacon or
    Cold run. The hides moved instead.

**Causes and fixes**

- *Bug, the ice block's shield.* 69700 (-99% Frost) went off 92 of 505 25H and
  101 of 630 25N prisoners, all healers, 0.4-7 s after the tomb formed: a stunned
  healer's shared `dps assist` runs `Unit::Attack`, which strips the attacker's
  auras that forbid attacking it. 6 of the 8 prisoners dead to a last-phase Cold
  were healers without it. No tombed bot gives an attack order now.
- *Bug, Tricks at the pull.* The holder stands 27 yd from the melee, so both
  rogues gave Tricks of the Trade to a melee; in the 14 pulls where it was the
  same one, she turned on the raid at 0:09 in 2 (the two opening wipes). Held off
  non-tanks for 15 s.
- *Retune, the swap (357's 8-10 s).* Of 160 swaps 25 picked a tank under 75%
  with the holder healthier, 15 of them resurrected earlier; 13 died in 15 s (15 of the
  other 135). It waits up
  to 8 s after the breath while the free tank is under 75% and the holder is
  healthier (`sg.swap` `hurt`).
- *Retune, the tomb break (lane may tune 3-5 s).* Broken a median 6.1-6.3 s
  before the next: the clock before a beacon is out assumed 20 s between tombs,
  they come 18-22 s apart. Now 21 s: the breaks replay to 5.4 s, 5 of 88 under 3.
- *Retune, heroic hides* 21 yd off the far shadow, drawn in along their line, 5 yd
  behind the tomb at least; not the Cold's. New places, map 631, z 203.38, with her
  at (4419.19, 2478.31): ranged (4443.30, 2468.57) at the farthest, the holder's
  healers (4442.75, 2467.32). No tank place or run moved.

**Next window must show** (`--window`, `--guide`; 25H, 25N in brackets):

| | 0cbe79887 | Expected | Back out |
|---|---|---|---|
| prisoners that lose 69700 (`ice guard`) | 92 of 505 (101 of 630) | 0 | - |
| wipes in the first 30 s | 2 | 0 | - |
| swaps onto a tank picked under 75%, the holder healthier, dead in 15 s | 25 of 160, 13 (0 of 192) | under 12, 6 | holders dead in a wait over 4, or first tank death before 80 s |
| tomb gone before the next | 5.9 s, 3 of 105 under 3 s (5.7, 13 of 151) | 5.4 s (5) | over a third (a fifth) under 3 s |
| Backlash on others from the far shadow | 3.6 a pull | 1.8 | no fall, or out of sight at covered casts ranged under 65%, healers 55% (79, 60) |

**Two questions for the user**

1. *May the retribution paladins put Hand of Sacrifice on the tank she is hitting
   when he drops under 35% health?* Yes, I'd do it. Today only healers are
   asked for such a spell. In 25H a tank died in 16 of 28 last phases. In 11 of
   those 16, a retribution paladin stood in range with Hand of Sacrifice ready.
   The healers' spells would still go first. The cost: the paladin takes 30% of
   the tank's damage for 12 s.
2. *Under 5% of her health, may bots with Unchained Magic stop casting shortly
   before an Icy Grip can come, until the Blistering Cold has landed?* Yes, I'd do
   it. Today they cast freely under 5% (your decision 244). Icy Grip then pulls
   the whole raid onto her, and the Backlash of those casts hits everyone there.
   In 25H this killed 24 players in 5 of 28 last phases, and one of those raids
   wiped with 3.7% of her health left. The cost: six players cast nothing for
   10 to 16 s.

**Reader:** `ice guard` new; `383 carrier wait` graded walk-backs a Cold caused
(29 fails, now 2), `357 swap` missed the breath before the phase (27, now 14); swap
health in `--last` and `--window`. **Code:** Sindragosa's `Targets`, `Tanks`, `Walks`,
`Beacons`, `Definition`, `State`. **Shared code:** none; `pitfalls.md` has the
`Unit::Attack` trap.

## Round 38 (432 a and b; window 222 on 9e5afc2f4: round 37 judged)

**Read:** `w222-sindragosa.md`, 60 25H pulls: 47 ran on a server with world
updates of 2-3.3 s and count for causes only, 13 count (A 2, B 6, C 5: 2, 1, 0
clean, 5 kills). Beside them the 34 25H last phases of 0cbe79887. The analyst's
report checked where a fix rests on it.

**Deaths** in the 13: Frost Aura 138, Cleave 44, melee 44, Frost Breath 29,
Backlash 8. All wipes are the last phase; closest 3.5, 3.7, 5%.

**Verdict on round 37**, no composition apart (2, 6 and 5 pulls): *ice guard*
0 of 233 prisoners lost it, holds. *Tricks held at the pull*: no opening wipe,
holds. *Hides off the far shadow*: 0.2 Backlash hits a pull from there, holds.
*Tomb break*: gone 4.3-5 s before the next at most pulls, 6 of 57 under 3 s,
holds. *Swap*: 6 of 77 onto a hurt tank, 5 of them dead in 15 s; 11 waits, a
holder dead in 1; too few to judge. Out of sight at covered casts ranged 67%,
healers 60 (back-outs 65, 55): not the 21 yd, see 1 and 2.

**Causes and fixes**

1. *Bug, stale hides.* A bot picked its hide once per Buffet cast and kept it
   while hidden. After a Cold or a tank's death she stands about 6 yd off, so the
   ice block no longer covered it: of the parked hiders hit after a Cold she had
   stood at her new place 1 s or more in 87 of 87 (0cbe79887), 81 of 97 (the 13).
   Now a hide she sees is picked again once she has moved
   (`UpdateBuffetHide`, `FindTickSpot`, `Jobs/SindragosaWalks`).
2. *Bug, the hides' clock.* The next cast was timed from the last one seen; the
   core keeps the aura's phase, so after a late cast the next comes early: 0.3 s
   or more early at 6.8% of casts on 0cbe79887, 13.4% in the 13, with a fixed
   phase 0.3 and 0.8%. Whole-raid late walks: 154 of the 13's 195 hits on bots
   still walking to a hide. Now read off her aura 70128 (`UpdateBuffetTick`).
3. *Bug, the low holder's external.* 399 b lets a silenced carrier press it, but
   the hold's own Block still vetoed the action: 9 of 32 turns in the 13, 17 of
   68 on 0cbe79887. Dropped from the Block (`SindragosaDefinition`); the pick
   itself still refuses held healers above 35%.
4. *432 a.* `AssignCover` takes a retribution paladin only under 35% and only
   when no healer can press one. Generic paladin casts already gave the holder
   3 of 3 of theirs, so no extra save rule.
5. *432 b.* Heroic: under 5% `LastGripNear` stops carriers from 5.5 s before the
   earliest grip until the Cold lands. Its window ended 13 s after that time,
   before 6 of 84 Colds landed (0cbe79887 and the 13; a beacon delays the grip):
   now 19 s, and to the end of a Cold still cast then, for the healer carriers
   above 5% too. Normal keeps casting: no Backlash reaches others.

*Not a cause:* casts and channels at the step: 11 of 55 late walks on
0cbe79887 (4 channels). Nothing cut.

**Next window must show** (25H; `--window`, `--guide`):

| | 0cbe79887 | the 13 | Expected | Back out |
|---|---|---|---|---|
| parked hiders hit at covered casts | 5.8% of 4563 | 8.0% of 2109 | under 2% | over 5% |
| hiders hit still walking | 5.1% | 15.5% | under 4% | over 8% on a healthy server |
| out of sight there, ranged, healers | 79, 60% | 67, 60 | 82, 66 | under 75, 55 |
| `399 low cover` | 18 of 46 | 8 of 30 | half | - |
| `432 sacrifice` | - | 2 of 35 | half | the paladin dead in 13 s after over half its Hands |
| `432 grip stop`, casts there | 15 of 15 fail | 5 in 1 grip | 0 | over 7 of 30 wipes under 5% (5 on 0cbe79887) |
| healer time silent (19 s window) | - | 28% | 30 | over 35% |
| ranged time walking (re-pick at 0.5 and 2 yd) | - | 4% | 5 | over 8% |

**Reader:** `432 sacrifice`, `432 grip stop`, `407 stale hides` and, in
`--window`, hide hits by cause new; `244 free cast` leaves the grip stop out,
`432 grip stop` a save on the holder; `334 hold` graded her fly-in at 6 yd where
it ends 4.9-9.5 off L (now 10, 13 of 13 pass); swap waits end with the waiting
tank's death; Hand of Sacrifice counts as ready only within 31.5 yd at 50%
health. **Code:** Sindragosa's `Buffet`,
`Walks`, `Unchained`, `Support`, `Common`, `Definition`, `State`. No new
absolute place, no tank place or run touched. **Shared code:** none.

## Round 39 (f31924e91 pulled: round 38 judged)

**Read:** `w224-sindragosa.md`, 30 25H pulls, all on a healthy server: clean A 9,
B 4, C 7 of 10, kills 10, 5, 7. The analyst's report checked where a fix rests
on it.

**Deaths:** 7 of the 8 wipes follow the holder's death in the last phase; one B
pull lost 8 to a single Cleave at 0:21 and wiped at 71%. Cleave's victims are
all from her turning onto the raid: that pull, and after a holder's death.

**Verdict on round 38** (A/B/C). No back-out fires.

| | Expected | Back out | Read |
|---|---|---|---|
| parked hiders hit | under 2% | over 5% | 4.2% (1.6/3.7/7.5): three C pulls make it, medians 1.5/2.7/2.5; stays |
| hit still walking | under 4% | over 8% | 6.4% |
| out of sight, ranged, healers | 82, 66% | under 75, 55 | 80, 60 (82/78/79, 62/59/58) |
| `399 low cover`, `432 sacrifice` | half | - | 16 of 32, 10 of 26: met; no Hand cost the raid its paladin (2 of 22 dead in 13 s) |
| `432 grip stop`, casts there | 0 | over 7 of 30 wipes under 5% | 0 in 21 grips, 3 of 30: holds |
| healer time silent | 30 | over 35% | 32% |
| ranged time walking | 5 | over 8% | 7% |

**Causes and fixes** (`Jobs/SindragosaTanks`, `Support`, `Walks`, `State`,
`Definition`)

1. *Bug, the opening Cleave.* Tricks was held for 15 s (r37), so every rogue
   cast it as the hold ended, onto the strongest melee: 56 of 60 targets braked
   within 9 s (19 s of a stopped melee a cast), and in 8 of 30 pulls she turned
   to one at 0:18-0:21. At 0:30-1:00 4 of 50 braked, none was turned to. Now 45
   s. In the lost pull the free warrior tank then used Intervene on the rogue and
   drew the Cleave into the melee: blocked for tanks.
2. *Bug, no cooldown left for the last phase.* 209 asks for externals through the
   first Cold and the first landing; r10 built it for every ground Cold. The
   later ones, the last some 10 s before the phase, took 41 externals and 21 tank
   buttons. The 8 first tanks to die (B 5, C 3) had nothing running, 7 of them a
   cooldown spent there still away. B and C feel it, their tanks having 180 s
   buttons where A's death knight has 45 and 60 s ones. Later Colds now cover
   only a holder under 50% (`ColdCoverDue`); the 10 without any cover killed
   nobody.
3. *Bug, her run into the raid.* As the holder died, the next one stood still
   behind his tomb for her chase to end (`hold`). An ice block breaks her line of
   sight, so she did not stop at 21 yd but ran 20 yd north onto him, 3 of 3
   times (once 5 dead to the Cleave after); from the open wait she stopped after
   7-10. He now goes to T at once unless she sees him, and drops a heal he is
   casting more than 5 yd from T (one stood 2.5 s in a Holy Light).

*Left alone:* breaths foreseen to kill, see the open question. A holy paladin's
own Hand of Sacrifice killed him in 3 of 46 casts, at 60, 78 and 95% health: no
threshold tells them. Healers' Unchained Magic walks
(53 s of casting a pull): the reader read them as needless, not knowing they
keep Backlash off others; the places are the user's (368, 409d). For `positions`.

**Next window must show** (25H; `--window`, `--guide`):

| | f31924e91 | Expected | Back out |
|---|---|---|---|
| she turns to a non-tank in the first 60 s | 8 of 30 pulls | 1 or none | over 3 of 30: hold Tricks longer |
| Tricks targets braked in the first 60 s | 60 of 110 | under 1 in 5 | - |
| ready as the last phase starts: PS, GS, HoS | 7, 4, 20 of 29 | PS and GS two thirds each, HoS 9 in 10 | - |
| a tank dead within 6 s of a later ground Cold | 0 | 0 | over 2 of 30 pulls |
| a tank dead before the 6th death (A/B/C) | 0/4/3 pulls | half | - |
| her way in the 3 s after it, median; over 12 yd | 11 yd; 4 of 11 | under 10; none from a hide | over 12 yd more often than now, or the next holder dead within 5 s of over half |
| `246 breath buttons` | 1 of 28 fails | same | over 6 |
| clean, A/B/C | 9/4/7 | 9/8/8 | - |

**Reader:** `--window` prints rows 1-3, 5 and 6 (`tank loss`). `cold button` and
`cold cover` grade a later Cold only with the holder under 50%; `399 low cover`
and `432 sacrifice` leave out dips healed within 0.75 s (13 of the 16 missed);
`cold healers` measured 38 yd where heals reach 41.5 (54 of 72 misses);
`WALK_JOBS` for the carrier and beacon walks. Still read as needless though they
dodge: bomb and Buffet hides, splash. **No new place, no tank place or run
touched. Shared code:** none.

## Round 40 (f8552ef2d pulled: round 39 judged)

**Read:** `w227-sindragosa-25h-job1.md`, 30 25H pulls, and round 38's 30 beside
them, as the causes below are older than round 39. The analyst's report checked
where a fix rests on it.

**Verdict on round 39** (A/B/C). No back-out fires.

| | Expected | Read |
|---|---|---|
| she turns to a non-tank in the first 60 s | 1 or none | 1 of 30: met |
| Tricks targets braked | under 1 in 5 | 0 of 58: met |
| ready as the last phase starts: PS, GS, HoS | 20, 20, 27 | 12, 13, 28 of 30 (6/3/8, 5/5/10, 1/5/10): PS and GS missed, most spent on the first landing, which 209 asks for |
| a tank dead within 6 s of a later ground Cold | 0 | 0: met |
| a tank dead before the 6th death | half | 12 pulls (4/5/3), was 7: missed |
| her way after it, median; over 12 yd | under 10; none from a hide | 3 yd; 3 of 15, all from a hide |
| `246 breath buttons` | 1 | 0 fails |
| clean | 9/8/8 | 4/4/3: missed, p 0.04 against round 38, whose 20 looks high |

**Picked:** healers' deaths. They are 42 (r38) and 51 (r39) of the last phase's
first-six deaths, C 25 in its 10 pulls, and leave the holder with one healer.

**Causes and fixes** (`Jobs/SindragosaHeals`, `Unchained`, `Support`, `Common`,
`State/SindragosaTick`, `Definition`)

1. *Bug, nobody sees place 1.* Up to the 6th death 826 heals were cast past a
   healer under 65% there, within 38 yd, and none went to it (elsewhere 17%); it
   sent none to the raid either. Silent on it they died 15.2 and 17.5 times per
   1000 s (r38, r39), silent elsewhere 4.4 and 4.2: 25 of 79 deaths. Its duty is
   the tanks, so it kept healing a tank at 60-100% while it fell: 16 of the 23
   with casts before had one this turns. Now it heals itself when the
   next Backlash would leave it under 45% (`HealsSelfFirst`), about 1 in 7 of
   its casts on tanks; a holder under 60% stays first (399c).
2. *Bug, the heal pick ignores Backlash.* In pull 16 two healers 22 yd off cast on
   players at 57-67% beside a carrier at 37%, 10.7k (29%) from its own Backlash.
   Carriers now count with the health it leaves (`HealthPctAfterBacklash`), those
   at 85% or more with their own, here and in 1: no heal fits in.
3. *Bug, paladins dead under their own Hand of Sacrifice:* 13 of 119 in both
   windows, 8 of 31 in r39's last phases, 3 healers and a dealer among the first
   two deaths of their pulls. Nothing at the cast tells them, the health under it
   does. The holder now drops the Hand with the paladin under 30% and himself at
   50% or more: 35 of the 119, 9 of the 13 dead among them, no tank dead within
   13 s. When a Hand is cast stays as it was.
4. *Bug, the last phase's cooldowns gone just before it.* (a) 404 keeps Guardian
   Spirit for the holder from the phase's start; 5 of 30 went to others at
   35-38%, and a tank died while 4 of them cooled. Now from 45%. (b) The holy
   paladin cast Avenging Wrath 5-20 s before the phase in 14 of 29 pulls; it locks
   Divine Shield for 30 s, so 244's purge came 11-52 s late and he stayed silent.
   Held from 45% until the purge, or her 5%, while Divine Shield is ready.

*Left alone:* `melee flank` 28 costs 2.3 s a kill. `338 circle`, `383 healer
ground`, `cold healers`: no death tied to them. A retribution paladin's Hand on
the holder at 50% instead of 35% would have had time in 2 more of 12 deaths.
Pull 27 opened with two healers dead to her first swings, the known gap.

**Next window must show** (25H; `--window`, `--guide`):

| | f31924e91, f8552ef2d | Expected | Back out |
|---|---|---|---|
| healers among the last phase's first 6 dead | 42, 51 | under 30 | over 51: fix 2 goes |
| dead on place 1, per 1000 s there | 8.7, 10.4 | under 5 | over 9: the self heal goes |
| a tank dead before the 6th death | 7, 12 pulls | 6 or fewer | over 12: fixes 1 and 3 first |
| paladins dead under a Hand | 3 of 38, 8 of 31 | 2 or fewer | a tank dead within 5 s of a dropped Hand in over 3 pulls |
| Guardian Spirits off the tanks from 45% | 2, 5 | 0 | - |
| Guardian Spirit ready as the last phase starts | 4 of 29, 13 of 30 | over 13 | under 13: fix 4a goes |
| `244 purge` | 14 of 30 fail | 3 or fewer | over 10: fix 4b goes |
| healer time silent | 32, 33% | 30% | - |
| clean, A/B/C | 9/4/7, 4/4/3 | 8/8/8 | - |

25N stays 30 of 30 clean.

**Reader:** `--window` prints `healer loss`. **No new place, no tank place or run
touched. Shared code:** none.

## Round 41 (360f5758b pulled: round 40 judged)

**Read:** window 229's 30 25H pulls through the reader's `--window` output and scripts over every last phase to its 6th
death. Each analyst claim a fix rests on was run again.

**Verdict on round 40** (A/B/C). No back-out fires. 22 kills, 20 clean, as round 38; round 39's 11 was a low draw.

| | Expected | Read |
|---|---|---|
| healers among the last phase's first 6 dead | under 30 | 46 (7/18/21), was 51: missed |
| dead on place 1, per 1000 s there | under 5 | 6.4 (0/14.0/5.6), was 10.4: missed |
| a tank dead before the 6th death | 6 or fewer | 5 (1/2/2), was 12: met |
| paladins dead under a Hand | 2 or fewer | 3 of 39, no tank dead within 5 s of the 12 dropped: missed by one |
| Guardian Spirits off the tanks from 45% | 0 | 0: met |
| Guardian Spirit ready as the phase starts | over 13 | 18 of 30: met |
| `244 purge` | 3 or fewer | 2: met |
| healer time silent | 30% | 33%: missed |
| clean | 8/8/8 | 9/4/7: B and C missed |

**Picked:** place 1. A healer died in a stay there or within 8 s of it in 1 of 59 stays in A, 10 of 45 in B, 11 of 58 in
C; on place 3 in 6 of 95. 18 of the 46 healers above began their fall from 70% health on it. The scoreboard's Frost Aura
is how they end: B 23 and C 25 of the first six dead over all pulls, A 4. Silent there a healer gets 1.0k healing a
second, on place 3 2.4k, in the far shadow 2.8k: a raid healer's lowest player stood there at 125 casts and got 1 of
them, elsewhere 36-62%.

**Causes and fixes** (`Jobs/SindragosaUnchained`, `Heals`, `Classes/SindragosaMultipliers`, `Definition`)

1. *Bug, carriers spend their 4 Instability on totems.* Place 1 lies over 30 yd from the raid's totems, where the class
   code drops the set anew, above its heals. 64 of the shamans' 290 stacks were totems, 10 of the paladins' 209 Divine
   Favor; one shaman came at 48% health, cast four totems, fell silent without a heal and died. The raid lost its totems
   too. Restoration shamans are 16 of the 46, one healer in five. Healers carrying Unchained Magic now cast neither, nor
   totems on a walk; Mana Tide stays.
2. *Bug, a carrier kept place 1 with nothing left to wait for.* Stopped for a grip, a beacon or its stacks and free of
   Instability it stayed, unhealed: 331 s, one stop up to 24 s. It goes back to the raid now, and nobody walks out to a
   place in the last 5 s before a grip's stop (30 stays on all places passed without a cast in one).
3. *Bug, round 40's self heal was passed by.* Beacon of Light, Renew, Sacred Shield and Fear Ward went on tanks at 60% or
   more while the healer was due its own heal; five of the dead cast Beacon of Light last, at 7-47%. The beacon waits,
   and class heals and buffs on others and the pre-heals on beaconed players are held then. Spike answers still go out.
4. *Tuned, the self heal from 60% instead of 45%.* The 5 s of silence cost two Frost Aura ticks and the Backlash, 45-55%
   at 3 stacks: 6 of 13 going silent under 55% died within 12 s, none of 39 at 85% or more. Replayed, 54 of 223 tank
   casts turn instead of 25, about 1 more a pull. A holder under 60% still comes first (399c).
5. *Tuned, who takes place 1.* Of 58 stays begun under 70% health 15 ended in a death, of 104 others 7. Carriers at 70%
   or more now pick first; before, fewest Buffet stacks did. In 14 of the low ones a healthier carrier picked in the
   same moment. A low one with no healthier beside it still takes place 1 (407d): open question 2.

No reason to walk is added: 2 ends stays that heal nobody, 5 only changes the place.

**Left alone:** Chilled to the Bone, 15% of the last phase's damage off the tanks: the stop at 4 holds (2.5% of melee
ticks above it). Six healers dead as air prisoners: heals see them only from inside the block (188). B's one raid cover
paladin is its holy one, refused while a carrier: B cast 5 Divine Guardians, A 15, C 14, but one saves about 65k, 1.4 s
of the raid's damage taken. `melee flank` costs 1.7 s. The healers' Unchained Magic walks take 3-4% of their last phase
in every design.

**Next window must show** (25H; `--window`, `healer loss`):

| | 360f5758b | Expected | Back out |
|---|---|---|---|
| stays on place 1 ending in a death | 22 of 162 (1/10/11) | 14 or fewer | over 1 in 7: 5 goes |
| of them begun under 70% health | 58 | 45 or fewer | - |
| held there without Instability | 331 s | under 60 | - |
| totems and Divine Favors cast by carriers | 77 | 5 or fewer | - |
| healers among the last phase's first 6 dead | 46 (7/18/21) | under 30 | over 51: 2 goes |
| a tank dead before the 6th death | 5 pulls | 6 or fewer | over 9: 4 back to 45% |
| healer time silent | 33% | 33% or less | over 38%: 2 goes |
| clean, A/B/C | 9/4/7 | 8/8/8 | - |

25N stays 30 of 30 clean; only fix 1 runs there.

**Reader:** `healer loss` prints rows 1-4. **No new place, no tank place or run touched. Shared code:** none.

## Round 42 (e548a2feb pulled: round 41 judged)

**Read:** window 232's 30 25H pulls through the pooled reader output and scripts over every last phase to its 6th death,
window 229's 30 beside them. Each analyst claim a fix rests on was run again.

**Verdict on round 41** (A/B/C). 18 clean, was 20; 18 kills, was 22.

| | Expected | Read |
|---|---|---|
| stays on place 1 ending in a death | 14 or fewer | 23 of 154 (6/9/8), was 22 of 162: over 1 in 7 by one, change 5 is out |
| of them begun under 70% health | 45 or fewer | 50, 14 with a death: missed |
| held there without Instability | under 60 s | 96 s, was 331, 69 of it waiting off a crowd: missed, holds |
| totems and Divine Favors cast by carriers | 5 or fewer | 0, was 77: met |
| healers among the last phase's first 6 dead | under 30 | 35 (10/14/11), was 46: missed, no back-out |
| a tank dead before the 6th death | 6 or fewer | 9 (1/5/3): missed, back-out was over 9 |
| healer time silent | 33% or less | 34%: missed by one point |
| clean | 8/8/8 | 9/4/5: B and C missed |

*Change 5* did what it says (a low stay with a healthier carrier free fell from 11 of 58 to 5 of 50) and saved nobody: low
starts ended in a death in 26%, now 28%; 14 of the 23 died after leaving.

*Healthstones* cannot be told from noise. Pulls with 3 or fewer used: 17 kills of 27, over 3: 1 of 3; the 30 before, 19
of 27 and 3 of 3. Without the pulls that used over 3, place 1 still reads 20 of 138, just over 1 in 7. Of 74 deaths among
the first six without a stone, 55 had overkill under the 5,200 it heals: an upper bound, since the next tick follows in
3 s. 22 to 18 lies within 1.5 standard deviations either way.

**Why B loses more.** Over the last 120 pulls clean A 31, B 16, C 22 of 40. Raid damage taken is alike (45.4, 45.3, 46.7k
a second); healing done is 30.0k in A, 27.4k in B, 27.9k in C, and B's tanks take 14.6k against 12.5k. A tank is among
the first six dead in 17 of B's pulls, 1 of them clean. So: more healing on the raid, and externals that land. All three
fixes run in every setup.

**Causes and fixes** (`Jobs/SindragosaHeals`, `Support`, `Unchained`, `Classes/`, `Definition`)

1. *Bug, Judgement of Light lapses for 57% of the last phase.* It healed 8.6M over the 30 pulls, 5-7k a second while up.
   The class node keeps it at 27; this boss's heal row, spike answers and the Unchained hold all come before it. While it
   was down the holy paladin was free 15% of the time, hiding 14%, silent in her sight 11%, in the far shadow 7%,
   carrying 6%, dead 3%. A row of its own recasts it in its last 6 s, below a tank in danger, silent carriers too: of
   84 casts under Unchained Magic none added Instability (12 near a stack each had a Holy Light landing 1-50 ms before).
2. *Bug, an external behind the global cooldown is not owed.* The owner is picked every 250 ms among bots who can cast
   now, so a paladin striking on every global was never picked. One warrior died with a Hand ready: Crusader Strike 0.74
   s before the dip, Consecration 0.85 s after; in another pull both retribution paladins did so. If nobody is ready at
   once, one ready but for the global cooldown now owes it, and presses it before the next strike.
3. *Bug, an owed external waits out a walk.* Its row lay under the forced walks, which take every tick: a splash walk
   cost 1.35 s, a Cold run 2.4 s. It lies above them now; all three are instants. It passes the holy paladin's last-phase
   Divine Shield too, which waits out one global cooldown when both are due.
4. *Bug, healers cast nothing as they walk,* for the same reason: 1,657 s in 30 last phases at 0.31 casts a second,
   standing 0.76. Those without Unchained Magic now cast instants on their duty's target, the paladin his judgement.
5. *Round 41's change 5 out:* fewest Buffet stacks pick place 1 first again.

No reason to walk is added, none removed.

**Left alone:** damage dealers cast no instant on her walks either (19-24% of the time against 65-75% standing): next
round. B's Divine Sacrifices, 5 against 13 and 14: Divine Sacrifice would stack Instability. 32 deaths in 4 pulls to her
breath and Cleave after a holder's death. `melee flank` counts hiders and tomb wearers, 1.7 s a kill.

**Next window must show** (25H; `--window`, `healer loss`, `--guide`):

| | e548a2feb | Expected | Back out |
|---|---|---|---|
| Judgement of Light on her, last phase | 43% | 70% or more | under 55%: 1 goes |
| free healers' casts a second walking | 0.31 | 0.45 or more | under 0.35: 4 goes |
| dips under 35% answered in 1.5 s, a healer ready / only a Hand | 21 of 26 / 6 of 11 | 9 in 10 of both | under 21 of 26: 2 goes |
| `cold hits` / `366 cold runs` | 2 / 1 pulls | the same | over 4 of either: 3 and 4 go |
| healers among the last phase's first 6 dead | 35 (10/14/11) | under 30 | - |
| a tank dead before the 6th death | 9 (1/5/3) | 6 or fewer | over 12: 1 goes |
| healer mana at the end | 61% | 50% or more | under 40%: 4 goes |
| clean, A/B/C | 9/4/5 | 8/8/8 | - |

25N stays 30 of 30 clean; 1-4 run there too.

**Reader:** `healer loss` prints rows 1 and 2. **No new place, no tank place or run touched. Shared code:** none.

## Round 43 (90de859d4 pulled: round 42 judged)

**Read:** the 60 25H pulls of windows 235 and 237 through the pooled reader output and scripts over every last phase to
its 6th death, all 180 landings, and window 237's 30 25N pulls. Each analyst claim a fix rests on was run again.

**Verdict on round 42:** it holds, nothing goes out.

| | Expected | Window 235 | Window 237 |
|---|---|---|---|
| Judgement of Light on her, last phase | 70% or more | 93% | 93% |
| free healers' casts a second walking | 0.45 or more | 0.53 | 0.55 |
| dips under 35% answered in 1.5 s, a healer ready / only a Hand | 9 in 10 | 30 of 32 / 5 of 5 | 24 of 28 / 12 of 13 |
| `cold hits` / `366 cold runs` | 2 / 1 pulls | 3 / 2 | 2 / 2 |
| healers among the first 6 dead (A/B/C) | under 30 | 15 (4/8/3) | 35 (10/19/6): missed |
| a tank dead before the 6th death | 6 or fewer | 4 (1/3/0) | 11 (2/7/2): missed, back-out was over 12 |
| healer mana at the end | 50% or more | 67% | 62% |
| clean | 8/8/8 | 9/7/9 | 8/5/9: B missed |

Per design: A and C reach 8 of 10 in both, B in neither. Kills 26 and 27, median 6:23. 25N 30 of 30, 7:33.

**Why B loses more.** A tank falls before the 6th death in 10 of its 20 pulls (A 3, C 2), the holy paladin is among the
first 5 dead in 9 (A 3, C 2), and 11 of those 14 pulls are not clean. The two belong together: with the paladin dead or
tombed 19 of 46 dips under 35% end in the holder's death within 4 s, else 2 of 242. B holds her with a druid and a
warrior, who dip more. Raid damage and healing are alike in all three.

**Causes and fixes** (`Jobs/SindragosaSupport`, `Tanks`, `Walks`, `Classes/SindragosaActions`)

1. *Tuned, Hand of Sacrifice from a carrier.* 7 of 15 the holy paladin cast under Unchained Magic cost it its life
   within 13 s, 1 of 27 without. A carrier now needs 80% health, not 50%: that refuses 10 of the 15, 5 of the 7 deaths
   among them. The cover then falls to a retribution paladin (432 a), ready at 7 of those 10. Two had nobody.
2. *Tuned, the Hand is dropped sooner:* paladin under 50% (was 30%) and 20 points below the holder, who still needs 50%.
   Replayed over 83 Hands it cuts 52, 5 of the 10 deaths 1.5-8.6 s early. No holder fell under 35% in the time cut, 3
   did with those hits put back in the last 2 s, none died.
3. *Bug, her first swing after an air phase kills a damage dealer:* 6 of 180 landings (A 2, B 1, C 3), 75-205k each. In
   5 the holder had been tombed in that air phase (5 of 23 such landings, 1 of 157 others). The core suppresses the
   threat of a tank it saw stunned until he makes threat again or taunts, and the taunt duty waited for a victim, which
   she lacks in the air. The holder now taunts in the last 15 yd of the descent.
4. *Bug, damage dealers cast nothing as they walk:* a walk under way took each tick. Ranged cast 24% of their walking
   time, melee 19%, standing 74% and 66%. A stand, Buffet hide or Unchained walk under way now leaves the tick to their
   rotation, whose cast times stay refused while moving. Walks out of a hazard keep every tick, carriers stay silent.

No reason to walk is added, none removed.

**Decision 448, built into this round:**

5. *Who gives the Hand.* A retribution paladin was ready at 32 of the holy paladin's 42 last-phase Hands; 2 of 41
   retribution Hands cost their paladin its life within 13 s, 8 of 42 holy ones. It now goes ahead of the holy paladin's
   at the breath, Cold and landing covers and, under 35%, while that one carries Unchained Magic, a global cooldown
   counted as ready. Priests stay first, a carrying retribution paladin last.
6. *A stand-in for Judgement of Light* (443 c): in the last phase, one retribution paladin, its Wisdom held meanwhile.
   One was up with the Light off her and the holy paladin dead or tombed for 168 s of 7,317 (A 46, B 100, C 22): 2.3%
   of the phase, about 0.25% of its healing.

**Left alone:** B's druid and warrior take 10 of the 15 first tank deaths at 3 or more Buffet stacks, mostly to a
breath: open question 1. Paladins that died without a Hand were mostly silent carriers without a place, under Frost
Aura.

**Next window must show** (25H; `--window`, `--guide`):

| | 90de859d4, 60 pulls | Expected in 30 | Back out |
|---|---|---|---|
| paladins dead within 13 s of a last-phase Hand | 10 of 83 | 2 or fewer | retribution ones over 4: 5 goes |
| last-phase Hands from the holy paladin | 42 of 83 | under a third | - |
| holders dead within 5 s of a dropped Hand | 0 replayed | 0 | over 3: 2 goes |
| the holy paladin among the first 5 dead | 14 (3/9/2) | 4 or fewer | - |
| a tank dead before the 6th death | 15 (3/10/2) | 6 or fewer | over 12: 1 goes |
| her first swing on a non-tank as she lands | 6 of 180 | 1 or fewer of 90 | a tank dead within 10 s of a landing in over 2 pulls: 3 goes |
| casting while walking, ranged / melee | 24% / 19% | 35% / 25% or more | - |
| `cold hits` / `366 cold runs` | 5 / 4 pulls | 2 / 2 | over 4 of either: 4 goes |
| ranged out of her sight at a covered Buffet cast | 83% | 83% | under 75%: 4 goes |
| clean, A/B/C | 17/12/18 of 20 | 8/8/8 | - |
| median kill | 6:23 | 6:23 or less | - |

25N stays 30 of 30 clean; 2-4 run there too.

**Reader:** `--window` counts her first swings on non-tanks as she lands. `399 low cover` and `432 sacrifice` hold a
carrier's Hand to the 80% floor. `338 circle` graded grips whose warlock ran behind the last phase's tomb, as 385 asks:
178 of the 183 others ported, so it no longer does.

**No new place, no tank place or run touched. Shared code:** none.

## Round 44 (7bb049ffc pulled: round 43 judged)

**Read:** window 241's 30 25H and 30 25N pulls, 60 and 87 air phases, by the plan's scripts, the reader's new figures and a
replay. Plan: [sindragosa-r44-build](../plans/sindragosa-r44-build.md), the user's order (451).

**Verdict on round 43:** every aim met, all of it stays.

| | 90de859d4, 60 pulls | Aim in 30 | 7bb049ffc, 30 pulls |
|---|---|---|---|
| kills / clean, A/B/C | 53 / 17, 12, 18 of 20 | 8/8/8 | 28 / 9, 9, 9 of 10 |
| median kill | 6:23 | 6:23 or less | 6:15 |
| paladins dead within 13 s of a last-phase Hand | 10 of 83 | 2 or fewer | 1 of 37 |
| last-phase Hands from the holy paladin | 42 of 83 | under a third | 6 of 37 |
| holders dead within 5 s of a dropped Hand | 0 replayed | 0 | 0 |
| a tank dead before the 6th death | 15 | 6 or fewer | 2 |
| her first swing on a non-tank as she lands | 6 of 180 | 1 or fewer | 0 of 58 |

25N 30 of 30, 7:24 (7:33).

**Checked against the plan**

- Pair changes were undercounted: the script counts a hide only from the marker's note, up to 0.25 s after bots picked, and
  missed 22% of them. A damage dealer changes 1.14 times an air phase at 25H, not 0.94, and 640 of 825 at least once, not
  581.
- Hunters: the plan's one case is the rule. Of the 23 s to the 4th blast 12.8 s went to a tomb in melee reach, 9.8 s of it
  with another over 13.9 yd off standing. Auto Shots: none from within 8.8 yd, 20 from there to 13.8, 227 from beyond.
- 278 of 4,560 bots at a 25H blast stood within 2.2 yd of a tomb, inside its ice block (358 forbids it).

**Replay** of the deal on the recorded markers, tombs and damage rates. It walks and changes pairs less than the bots did
(3.8 s for 6.1), so compare its rows with each other:

| Tombs at 12.5% before the 4th blast | 25H, of 360 | 25N, of 425 | changes a dealer, 25H | walk, 25H |
|---|---|---|---|---|
| dealt at each bomb (7bb049ffc) | 292 | 201 | 0.58 | 3.8 s |
| one deal, even per pair | 307 | 225 | 0.00 | 2.8 s |
| one deal, even per tomb (built) | 307 | 244 | 0.00 | 2.8 s |
| the same, ranged to the nearest pair | 319 | 251 | 0.00 | 2.3 s |

A tank weighed as half a damage dealer changed nothing, so the deal counts bots. The last row goes past the plan: an idea
if the walk stays over 4.5 s.

**Changes**

1. *One pair for all four bombs* (`DealTombPairs`, `UpdateBombHide`, `Jobs/SindragosaWalks.cpp`). It waits 0.25 s from the
   first tomb, so a scan between two landings deals no half set. The one walk left at a marker: to the side of its own
   pair the bomb can't see. Tombs up to 6 yd apart make a pair (partners 3.0-4.9 yd, pairs 9.6 or more). Not in the plan:
   of a pair's hides in time, one outside the partner's ice block goes before a nearer one inside it. With none in time
   the nearest hide of any pair is taken, as before.
2. *Ranged and healers stay after the 4th blast* until no air tomb stands or she lands (`UpdateWalks`). `owned` feeds only
   the two movement blocks, so no cast waits by it. The release pick now wants a tomb in sight, since they can't walk into
   it. Nor can healers step into reach of anyone for those 2-3 s, as before the blast.
3. *Hunters' picks*, before and after the blast, skip a tomb inside Auto Shot's minimum range while an open one beyond it
   is in sight (`Jobs/SindragosaTargets.cpp`). With one pair, as on 10-man, they fight on as before.

**Result** (window 243, 30 pulls each on b2819878e, 60 and 89 air phases):

| | 25H (before) | 25N (before) | Aim |
|---|---|---|---|
| pair changes a damage dealer an air phase | 0.28 (1.14) | 0.16 (0.99) | missed at 25H by little; met |
| walk, tombs' landing to the 4th blast | 4.0 s (6.1) | 3.6 s (5.6) | met |
| tombs at 12.5% before the 4th blast | 287 of 360 (302) | 340 of 445 (285 of 435) | missed; met |
| tombs broken early / deaths to Frost Bomb | 0 / 0 | 0 / 0 | met |
| ranged and healers backing off after it | 0 of 666 (273 of 667) | 0 of 1,040 (434 of 1,022) | met |
| last tomb gone after it, median | 2.7 s (2.0) | 3.1 s (2.7) | missed; at 25H past 2's out of 2.4 s |

Kills and kill time are the same as before. The user ordered both changes (451), so 2 stays until they decide. Why the last tomb
falls 0.4 to 0.7 s later isn't known; that is the next read of these pulls, with `hopsum.py`'s hunter figure, not taken yet.

**Next window must show** (30 pulls each; `--window`, `air phases`). Nothing broke early and nobody died to a Frost Bomb in
147 air phases, so the plan's "half as many again" is a count here.

| | 25H now | 25N now | Expected | Back out |
|---|---|---|---|---|
| pair changes a damage dealer an air phase | 1.14 | 0.99 | 0.2 or fewer | - |
| walk, tombs' landing to the 4th blast | 6.1 s | 5.6 s | 4.5 s or less | - |
| tombs at 12.5% before the 4th blast | 302 of 360 | 285 of 435 | 320; 310 | under 260; 245: 1 goes |
| tombs broken early / deaths to Frost Bomb | 0 / 0 | 0 / 0 | 0 / 0 | over 4 or over 2: 1 goes |
| ranged and healers backing off after it | 273 of 667 | 434 of 1,022 | 0 | - |
| last tomb gone after it, median | 2.0 s | 2.7 s | 1.7 s; 2.4 s or less | over 2.4 s; 3.2 s: 2 goes |
| a hunter's damage to the 4th blast (`hopsum.py`) | 227k | - | 250k or more | under 200k: 3 goes |
| clean, A/B/C | 9/9/9 | 10/10/10 | 8 or more each | - |

**Reader:** `--air` prints and `--window` pools the first six rows. **No new place, no tank place or run touched. Shared
code:** none.
