# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/rotface.py`
(sections in its docstring, none marked for `--summary` yet), tests in
`tools/botobs/tests/test_icecrown_citadel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`.

## State

Not pulled yet. Read the first pulls with `tools/botobs/postmortem.py <trace>
--verify --probes --coverage` before judging the strategy. His trace opens on
the engage, but his boss state moves only about 7 s later, when Putricide
reaches his balcony: check the first pulls count. Done: 8 of 10 clean kills per
roster design at 25n and at 25h, then the 10n and 10h checks.
