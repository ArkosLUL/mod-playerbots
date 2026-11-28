Anub'arak lane of `ar-core-sync.PLAN.md` beside this file: read that first. Worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-polish-anub-arak`, branch `rt/core-sync-anub` (already created from `Custom`); lane name `anub`.

Verified break, first: `587eaae63` moves all six Frost Sphere spawn points. `ANUBARAK_SPHERE_HOMES` in `src/Ai/Raid/ToC/Anubarak/Jobs/AnubarakCommon.h` still holds the old ones. Re-derive everything built on them: home indices such as `ANUBARAK_TANK_HOME_NORTH`, the heroic tank pair, `GetAnubarakPrepullSideStand`, the refill spots, and the "Heroic's tank pair is the east one" paragraph of `docs/raids/trial-of-the-crusader/anubarak.md`.

Leads:

- Spheres: `ca4e94478` and `2d654755c` change how a killed sphere falls and lands (all auras removed at once, `MoveFall`, Permafrost model aura 66185). That breaks `IsFrostSphereFalling` and `IsPermafrostPatch` (`src/Ai/Raid/ToC/Anubarak/Jobs/AnubarakCommon.cpp`).
- Timers: `9da7432a6` and `fa6af897c` change the phase and spike timings behind `ANUBARAK_SURFACED_MS`, `ANUBARAK_SUBMERGED_MS`, `ANUBARAK_WAVE_FIRST_MS` and `ANUBARAK_SPIKE_LIFE_MS`.
- Burrowers: `99a1f75b3` lets a burrower submerge below 80% health from the moment it spawns, which makes the `ANUBARAK_BURROWER_FREE_MS` window in `src/Ai/Raid/ToC/Anubarak/Jobs/AnubarakBurrowers.cpp` unsafe. `7ab1b4085` (Emerge on spawn) and `84244e7f8` (Daze Immunity, reset cleanup) are unchecked.

Docs only: `docs/raids/trial-of-the-crusader/anubarak.md` is stale for `792dc8092` (he stays submerged until his chamber areatrigger), `b307c61cb`, `29018e28a` and `d470d6a3f`.

Fact: areatrigger 5475 in the live world DB's `areatrigger` table is a box on map 649 centred at (744.226, 132.111, 150), 150 long, 165 wide and 30 high, orientation 1.57; `792dc8092`'s SQL may change or script it.

Live questions: where areatrigger 5475 sits relative to the staging stands (answer from the box above and the stands where you can, and say what a pull must still show); the Permafrost patch size without the old scale 2. The orchestrator pulls the fight as DC scenario `totc-anubarak` at 25-man heroic.
