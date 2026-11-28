Northrend Beasts, Lord Jaraxxus, Faction Champions and Yogg-Saron doc lane of `ar-core-sync.PLAN.md` beside this file: read that first. Worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-polish-northrend-beasts`, branch `rt/core-sync-rest` (already created from `Custom`); lane name `rest`.

Leads:

- Northrend Beasts worms: `598dfd263` delays a mobile worm's Spew after it emerges, while `ClockWorm` (`src/Ai/Raid/ToC/NorthrendBeasts/Jormungars/State/JormungarsTick.cpp`) arms it at once.
- Northrend Beasts Icehowl: `598dfd263` also moves the post-charge Arctic Breath to right as Staggered Daze ends, while `ReadBreathSpread` (`src/Ai/Raid/ToC/NorthrendBeasts/Icehowl/Jobs/IcehowlBreath.cpp`) turns the spread off for the whole daze.
- Northrend Beasts reader: `10354ef9b` retimes the intro and the wave transitions, and `berserk_due_ms` in `tools/botobs/bosses/northrend_beasts.py` still uses the old offsets.
- Jaraxxus reader: `6ce0d9abe` stacks repeated steals on the mage's one stolen copy, so `nether_steals` in `tools/botobs/bosses/lord_jaraxxus.py` undercounts.

Docs only, under `docs/raids/trial-of-the-crusader/` (the README included where it repeats them): `598dfd263`, `10354ef9b`, `c053546c8` (Northrend Beasts); `fb1348992`, `7fc82e47d`, `1f696e699`, `4a48b246a` (Jaraxxus); `22d9c6cd8` (Faction Champions now level 80) and `99feaa0ff` (Faction Champions' Death Grip). `5d631391e` makes a Guardian of Yogg-Saron cast Shadow Nova on the killing hit and die 100 ms later; `docs/raids/ulduar/yogg-saron.md` still calls the nova a death explosion.

Read only, report: whether `4cda0e087` (Flame Leviathan's Overload), `d1dd49c25` (Flame Leviathan hard reset on evade) and `6fc54f9d4` (Razorscale's Expedition dialogue timing) break anything the Ulduar strategies or their docs assume; change nothing for them.

The orchestrator pulls DC scenarios `totc-beasts` and `totc-jaraxxus` at 25-man heroic.
