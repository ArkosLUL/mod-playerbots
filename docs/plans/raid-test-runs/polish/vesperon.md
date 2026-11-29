# Polish log: Vesperon alone (25N)

Trace slug `vesperon`, raid `os`, DC scenario `os-vesperon`: dropped on the outer walkway at
(3145.7, 565.7, 89.4), 45 yd north of his perch; DC engages him on the main tank and he walks to it;
every trash entry despawned. His portal is at his perch, a 64 yd bot path from the drop. A wipe sends him
back to his perch. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/vesperon.py` (`--summary`; `--realm`, `--targets`, `--opener`, `--defensives`,
`--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/drakes.md#vesperon`.

## State

Not pulled yet; no `615_` trace exists. Read the first pulls with
`tools/botobs/postmortem.py <trace> --verify --probes --coverage` before judging the strategy. Twilight
Torment hits back every damaging hit until the realm squad kills the Disciple (`--realm`): check how
fast it dies. Done: 8 of 10 clean kills per roster design at 25n, then the 10n check.
