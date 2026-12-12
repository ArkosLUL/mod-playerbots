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
