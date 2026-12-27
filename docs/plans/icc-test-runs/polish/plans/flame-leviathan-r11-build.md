# Flame Leviathan round 11: proposals 3 and 4 of the video study, and stands at 10-man

Scenario `uld-leviathan`, four towers, 25-man and 10-man. The tactics are the user's picks (decisions 444 and 453 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build them as written, three changes that can each come out alone.

**Source, read it first:** `docs/plans/leviathan-video-study/leviathan-video-study.PLAN.md`: § Proposals rows 3 and 4, the lines
starting with 3 and 4 in "Details for the builder", and the table of what each must show. Then § Round 10 of
`docs/plans/icc-test-runs/polish/flame-leviathan.md`: both of its changes stay, and this round builds on them.

**3, a chased demolisher turns, throws and drives on.** Round 9 already refreshes in passing with him in the front 120°, and
brought nothing: 2.4 barrels a pull. New is the turn. With him behind the hull and 40 to 70 yd away, once per refresh, only when
the stack would run out before the chase ends, never while a beam or fire has to be dodged. The turn takes a player 1.3 s, so
the hull loses that way too: no turn faster than a player's, no barrel at an angle a player cannot throw.

**4, a gunner loads as soon as his spare is there.** Only while a spare is ready to take that very gun (25-man, round 10's spares);
without one the full bar stays the rule, and so at 10. It loosens the user's order of 2026-12-23 no further than that.

**453, stands at 10-man.** `TakesStands` is the one gate; the review of round 10 put it there because 444 said "10-man as it is".
The seats, the ferries and the full bar at 10 stay as they are. It replayed 4:54 to 4:38, driving 4.6 to 2.8 yd/s. Read what else
that gate or the 25-man check beside it holds back (`FetchCrate`, the fire dodge), and open only what the stands need.

**The replay** is `D:/OBSRecordings/leviathan-study/replay/joint.py`; the `README.md` beside it says how to run it
(`A:/Whisper/venv/Scripts/python.exe`, without `-I`). It runs about 0.8 stacks better than real pulls. Replay 3 and 4 on top of
round 10 before you build, and say how much each is worth now that he dies at 3:30.

**Must stay as it is:** no Blue Pyrite shot down before the pull; no hunter thrown; a real player keeps any seat and the whole
cycle works with a real player in any of them; no cheats; siege engines, choppers and corner posts.

**Baseline:** at 25 window 244's 30 pulls on `38b8f5668` (medians A 3:42, B 3:23, C 3:27; window 243's on `b2819878e` were 3:30, 3:28, 3:38); at 10 the newest pulls are 38 on `f43c5bc90` (window 214), before the
stands, so 10-man needs its own pulls in the next window: name the aims for both sizes.
Any new place needs a floor check: name it in your report.
