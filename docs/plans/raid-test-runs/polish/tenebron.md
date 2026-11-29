# Polish log: Tenebron alone (25N)

Trace slug `tenebron`, raid `os`, DC scenario `os-tenebron`: dropped on the outer walkway at
(3282.5, 668.9, 86.3), 45 yd east of his perch; DC engages him on the main tank and he walks to it; every
trash entry despawned. A wipe sends him back to his perch. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/tenebron.py` (`--summary`; `--targets`, `--opener`, `--defensives`,
`--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/drakes.md#tenebron`.

## State

Not pulled yet; no `615_` trace exists. Read the first pulls with
`tools/botobs/postmortem.py <trace> --verify --probes --coverage` before judging the strategy. The
walkway is 6-12 yd wide there: watch for ranged and healers left in Shadow Breath's 15 yd cone. Done:
8 of 10 clean kills per roster design at 25n, then the 10n check.
