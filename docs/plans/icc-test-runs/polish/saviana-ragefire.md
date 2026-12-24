# Polish log: Saviana Ragefire (Ruby Sanctum, 25-man normal)

Trace slug `saviana-ragefire`, raid `rsn` (never `rsh`: heroic is the same fight), DC scenario `rs-saviana`, pools
`rsn1`-`rsn30` (design A/B/C by (n-1) mod 3) in the gear `icch` wears, 2 tanks and 5 healers at 25, a hunter required.
Reader `tools/botobs/bosses/saviana_ragefire.py`, tests in `tools/botobs/tests/`. Mechanics, duties and probes:
`docs/raids/ruby-sanctum/saviana-ragefire.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/saviana-ragefire.md`.

## State

**Fight model.** 18.1M at 25. On the ground a breath every 20-30 s and an Enrage every 15-20 s that brings a Fire Nova on
everyone every 2 s until a hunter removes it. Every 65 s she flies: six players are marked, and after 5 s each mark hits
everyone within 10 yd and confuses them for 5 s, burning all within 8 yd. She lands at a fixed point on her kept threat.

**Status.** Never pulled. Rebuilt without cheats in `321f47478`; the live server has run that code since the build of
2026-12-24 23:30.

**The first pulls must show** (25N): nobody caught by a blast, every Enrage gone before its first Nova, no breath on a
non-tank, a tank on her within 2 s of each landing (`--beacons`, `--enrages`, `--breaths`, `--tanks`).

**Open failures, fixes in place, tried and rejected.** None yet.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 8: the raid stacks in the air phase and the marked
run out. 10: no Heroism, since Halion comes within the debuff's 10 minutes. The marked tank uses no immunity and takes
the hit alone: left out by the lane, told to the user, who hasn't objected.

**Open questions.** None.
