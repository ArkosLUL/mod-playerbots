# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa` (not built yet: a DC step kills whelps, handlers and
both drakes on the fresh instance, she flies in to land at L (4419.19,
2484.57, 203.38), the start waits for her to be attackable). Comps: 25 2
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--air`, `--cold`, `--last`, `--unchained`, `--tanks`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`.

## State

**Fight model.** Ground phase, then an air phase 50 s in and every 110 s
while above 35%; at 35% the last phase (Mystic Buffet, last-phase beacons
every 18-22 s), no more air phases. Air phase: she rises 20 yd where she
stands, flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6
beacons (7 s, ignoring sight, 200 yd), then hangs at the far station (4525.6,
2485.15, 245.1) for all four bombs (markers south of x 4425, blast 5.5 s
after each, sight-blocked by tombs), and flies back 5.5 s after the 4th. From
the floor, after both combat reaches (20.25), a 30 yd spell reaches her at
the beacon point within 23.2 yd across, a 40 yd one within 40.6; nothing
reaches her at the far station (the balcony tip is 46 yd off). Air damage
only comes as she rises, beacons and lands, about 5-8 s of each air phase.
Frost Aura covers 81.5 yd from the far station. Blistering Cold: Icy Grip
pulls everyone onto her, then a 5 s cast, 25 yd exact; her chase after it
drifts her about 6 yd toward the holder each time.

**Layout (decision 120)**, all unprobed: hold spot H (4426.0, 2484.57), her
facing north; the holder drags her there from L after each landing from the
drag spot (4446.75, 2484.57). Stands polar from her latched spot: T 0°/20, M
257°/17, S 270°/30, Tout 0°/27, escapes 270°/30, 250°/30, 230°/31, last-phase
tomb spots A 310°/31, B 235°/31 (θ from +x north toward +y west). Air: stage
(4453.0, 2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57,
2497.57 (10-man (4432.5, 2478.07), (4432.5, 2491.07)). Her drift north
narrows the floor: on the probed grid A's hide leaves the floor from 6 yd, S
and escape 1 from 12, Tout from about 20; runtime floor checks turn them
toward her tail.

**Status:** no pull yet; the scenario is stage B work.

**Open failures:** none measured. Risks to read first: the drag (does she
reach H), her drift onto the balcony in a long last phase, the stage and
columns on the real floor, beacon walks from the ground stands (up to 29 yd
inside 7 s), and non-beacons crossing the columns on their way to the stage
(M sits 5 yd from the spot at (4426, 2471.57)).

**Fixes in place**

- Far side (120): stands, drag, Tout and escapes with floor checks, air stage
  and columns; ranged take her in the air within 30 yd and sight
  (`sg.target` `flying`); the brake runs in the air too, so air damage
  can't pull her off the holder at the landing.
- Air tombs (117): the sheet's two columns of three, 13 yd apart; the
  nearest free spot per beacon, nearest pair first.
- Instability (83, 84): carriers hold spells at 3 stacks before the last
  phase, every carrier at once in it, healers too.
- Heal split (85): `sg.healer`, holy paladin, discipline priest, druid on
  the tanks, shaman and holy priest on the raid (two in five, rounded),
  their own node above the generic medium heals.
- Spare Aura Mastery (118): once a pull in the last phase, no deal open,
  living untombed average health under 55% (`sg.spare`).
- Nitro Boosts (114): only a Cold run, beacon walk or bomb hide that would
  arrive less than 0.5 s before its hit at the bot's run speed (`sg.boost`).

**Ideas rejected**

- Her facing south with the raid east (tested on the probed grid): an escape
  and spot B off the floor at H, and the holder south of her can't drag her
  north.
- Holding her on the balcony itself (x 4450): S 30 yd east lands on its
  edge, with no room left for her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120).

**Open questions:** whether the far side stays now that the far station is
out of every bot's reach; recommended to keep it for the first window and
judge it on `--guide` `air damage` against the ground deaths it costs.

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
