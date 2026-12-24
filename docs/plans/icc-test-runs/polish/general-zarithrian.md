# Polish log: General Zarithrian (Ruby Sanctum, 25-man normal)

Trace slug `general-zarithrian`, raid `rsn` (never `rsh`: heroic is the same fight), DC scenario `rs-zarithrian`, pools
`rsn1`-`rsn30` (design A/B/C by (n-1) mod 3) in the gear `icch` wears, 2 tanks and 5 healers at 25. Reader
`tools/botobs/bosses/general_zarithrian.py`, tests in `tools/botobs/tests/`. Mechanics, duties and probes:
`docs/raids/ruby-sanctum/general-zarithrian.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the
tactic table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/general-zarithrian.md`.

## State

**Fight model.** 18.3M at 25. Cleave Armor every 15 s takes 20% armor a stack, so the tanks swap at 2. Intimidating Roar
every 30 s fears everyone in sight, and he turns on whoever isn't feared. Flamecallers come at 18, 58 and 98 s, two pairs
each at 25, can't be interrupted and cast a 20 yd Nova 20-30 s after they start to fight. He evades 8.7 yd north of his
spawn. Shut flame walls block a bot's sight and spells but not its walk.

**Status.** Never pulled. Rebuilt without cheats in `321f47478`; the live server has run that code since the build of
2026-12-24 23:30.

**The first pulls must show** (25N): every swap at 2 stacks, each wave dead before a Nova, no add on a healer past 3 s, no
Roar with the holder feared, nobody north of him at the pull (`--armor`, `--adds`, `--roars`, `--pull`).

**Open failures, fixes in place, tried and rejected.** None yet.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 5: fought in the middle of the platform, the free
tank brings each wave onto him, everyone kills it there. 6: swap at 2 stacks. 10: no Heroism; a bot shut out walks in
through the closed walls. A tank cooldown comes on a late swap, an unwarded Roar or low health, not at every swap: the
lane's choice, told to the user, who hasn't objected.

**Open questions.** None.
