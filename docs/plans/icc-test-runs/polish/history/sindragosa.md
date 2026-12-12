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
