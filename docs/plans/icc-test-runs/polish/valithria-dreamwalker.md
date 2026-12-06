# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-valithria`: the lower spire set done, dropped between her door and
bed at (4270, 2484, 365.35); she is friendly, so DC tracks her combat trigger
(38752), starts the fight by engaging a Risen Archmage on the main tank, and
counts a kill when her boss state reads done; the ICC zone buff is off. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/valithria_dreamwalker.py` (sections in its docstring, none
marked for `--summary` yet), tests in
`tools/botobs/tests/test_icecrown_citadel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`.

## State

Not pulled yet. Read the first pulls with `tools/botobs/postmortem.py <trace>
--verify --probes --coverage` before judging the strategy. Check that DC sees
each wipe and re-pulls (the fight re-arms about 10-15 s after one). Done: 8 of
10 clean kills per roster design at 25n and at 25h, then the 10n and 10h checks.
