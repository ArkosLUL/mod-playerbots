# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers, a hunter;
10 2 tanks, 3 healers, a hunter. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`, `--deaths`),
tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`.

## State

Not pulled yet; no `615_` trace exists. Read the first pulls with
`tools/botobs/postmortem.py <trace> --verify --probes --coverage` before judging the strategy. The
report's done rule counts a kill whatever the drake count: confirm three drakes joined each counted kill
from `--offtank` (a landing per drake). Done: 8 of 10 clean kills per roster design at 25n, then the 10n
check.
