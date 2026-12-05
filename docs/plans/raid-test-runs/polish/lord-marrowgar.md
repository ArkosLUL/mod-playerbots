# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring, none marked
for `--summary` yet), tests in `tools/botobs/tests/test_icecrown_citadel.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/lord-marrowgar.md`.

## State

Not pulled yet. Read the first pulls with `tools/botobs/postmortem.py <trace>
--verify --probes --coverage` before judging the strategy. Done: 8 of 10 clean
kills per roster design at 25n and at 25h, then the 10n and 10h checks.
