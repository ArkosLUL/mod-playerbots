# Polish log: Shadron alone (25N)

Trace slug `shadron`, raid `os`, DC scenario `os-shadron`: dropped on the outer walkway at
(3363.1, 570.3, 96.4), 45 yd north of his perch, above the steep stretch the bot path filter cannot climb
from the entrance; DC engages him on the main tank and he walks to it; every trash entry despawned.
His portal is at his perch, a 55 yd bot path from the drop. A wipe sends him back to his perch. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/shadron.py` (`--summary`;
`--realm`, `--burst`, `--targets`, `--opener`, `--defensives`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/drakes.md#shadron`.

## State

Not pulled yet; no `615_` trace exists. Read the first pulls with
`tools/botobs/postmortem.py <trace> --verify --probes --coverage` before judging the strategy. No kill
is possible until the realm squad kills the Disciple and lifts Gift of Twilight (`--realm`, `--burst`):
check that first. Done: 8 of 10 clean kills per roster design at 25n, then the 10n check.
