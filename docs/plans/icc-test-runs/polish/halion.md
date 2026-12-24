# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each, design
A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk after
8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two on
heroic turn through the middle every 29 s, 42-48k every 0.3 s on heroic.

**Status.** Never pulled. Rebuilt without cheats in `24171ceaa`, on the live server since the build of 2026-12-24 23:30.
`e1422c816` (Death Grip on stray Embers, druids shifting out of the snare, damage cooldowns held before 75% and 50%) needs
the next build.

**The first pulls must show**

- 25N and 10N: all three phases reached by at least one pull (`--phases`), everybody in the realm he was given
  (`--realms`), a tank on each dragon (`--tanks`), `--cheats` empty.
- 25H and 10H on top: three tanks and five healers, two and three at 10; the tank outlives an Inferno, a swing and a
  breath; the adds dead before the next meteor (`--adds`); no mass deaths to the beams (`--cutter`); corporeality near
  the middle.
- Figures only a trace has: the 25H swing (35k estimated) and Ember health (263k), the marker's facing against its arms,
  the beams' speed, whether a carrier's death leaves a patch, how far Combustion throws.

**Open failures, fixes in place, tried and rejected.** None yet. The review found the tank's external at the portal has only
about a 1 s window, so it may often be missed (`--covers`).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers**; the raid needs about 230,000
damage a second at 25 and 42,000 at 10. 4: tanks and healers as above. 10: Heroism in phase three, one per realm. 15:
Death Grip, the druids' shift and the cooldown hold.

**Open questions.** None.
