# Polish log: Baltharus the Warborn (Ruby Sanctum, 25-man normal)

Trace slug `baltharus-the-warborn`, raid `rsn` (never `rsh`: heroic is the same fight), DC scenario `rs-baltharus`, pools
`rsn1`-`rsn30` (design A/B/C by (n-1) mod 3) in the gear `icch` wears, 2 tanks and 5 healers at 25. Reader
`tools/botobs/bosses/baltharus_the_warborn.py`, tests in `tools/botobs/tests/`. Mechanics, duties and probes:
`docs/raids/ruby-sanctum/baltharus-the-warborn.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the
tactic table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/baltharus-the-warborn.md`.

## State

**Fight model.** 14.5M at 25. He splits at 66% and 33% (10-man: 50%): the wave throws everyone within 20 yd, then a clone
with his health steps out, and all clones vanish when he dies. Blade Tempest every 24 s in a 15 yd cone, Enervating Brand
every 26 s on four players, whose neighbours lose damage and healing, and who feed him Siphoned Might within 27 yd.

**Status.** Never pulled. Rebuilt without cheats in `321f47478`; the live server has run that code since the build of
2026-12-24 23:30.

**The first pulls must show** (25N): no Tempest on a non-tank, every ranged and healer carrier 12 yd clear by 6 s, each
clone on a tank within 5 s and 20 yd or more from him, nobody on a clone (`--tempests`, `--brands`, `--clones`,
`--targets`). Watch first whether a bot tank settles 15.1-16.3 yd out, on the edge of the Tempest.

**Open failures, fixes in place, tried and rejected.** None yet.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 7: loose groups, a marked ranged player or healer
runs 12 yd out, marked melee and tanks stay. 10: Heroism at the pull. No Earth Shield and no Misdirection or Tricks at
the pull: left out by the lane, told to the user, who hasn't objected.

**Open questions.** None.
