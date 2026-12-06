# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank; the room's Darkfallen despawned; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (sections in its docstring, none
marked for `--summary` yet), tests in
`tools/botobs/tests/test_icecrown_citadel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-prince-council.md`.

## State

Not pulled yet. Read the first pulls with `tools/botobs/postmortem.py <trace>
--verify --probes --coverage` before judging the strategy. Check that engaging
one prince pulls the other two. Done: 8 of 10 clean kills per roster design at
25n and at 25h, then the 10n and 10h checks.
