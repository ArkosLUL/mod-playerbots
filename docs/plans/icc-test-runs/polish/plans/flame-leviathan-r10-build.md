# Flame Leviathan round 10: proposals 1 and 2 of the video study, in one build

25-man with four towers (scenario `uld-leviathan`). The tactic is the user's pick (plan decision 444): build it as written, and
keep each of the two able to come out alone. 3 and 4 follow in round 11: build nothing of them.

**Source, read it first:** `docs/plans/leviathan-video-study/leviathan-video-study.PLAN.md`: § Proposals rows 1 and 2, every
"Details for the builder" line starting with 1 or 2, and the table of what each must show with its back-out. `facts/ours.md`
beside it holds the replays.

**The replay:** `D:/OBSRecordings/leviathan-study/replay/joint.py`, `joint()` is the rule for 1; the `README.md` beside it says
how to run it (`A:/Whisper/venv/Scripts/python.exe`, without `-I`). It crosses fire it should drive round and runs 0.8 stacks
better than real pulls. Where the code has to differ from it, replay the difference before you build it.

**The code** is in `src/Ai/Raid/Uld/FlameLeviathan/`. He was given an old-mistakes pass after the study was written, so a
function it names may have moved or changed: search for it, and read the boss doc's text on it before you change it.

**Must stay as it is:** no Blue Pyrite shot down before the pull; no hunter thrown; a demolisher is topped up before it throws
its gunner (only 4 changes that); a real player keeps any seat, and one who drives a chopper is one of the three; the whole
cycle works with a real player in any seat; no cheats; 10-man's seats and stations; siege engines, choppers and corner posts.

**1's places** are grid points, 8 yd apart, x 180 to 370, y -120 to 40, map 603. All 504 are on the floor (navprobe, z
409.2 to 410.1, no model above); name in your report any other place you add. The rule's own numbers (28, 58, 34 to 50, 13, 11, 8, 49, 45 yd, fuel 25) are the
replay's: change one only with a replay beside it.

**Baseline:** window 241's 30 pulls on `7bb049ffc`, the build before this one, report below. Measure on them the figures the
study's table names as "today" (stacks, station time past 70 yd, mean speed at the station, vehicles lost, crates taken, empty
guns, load to the next gunner on the gun, out of fuel in a stun, gap between stuns), since the study's are window 230's. If
`tools/botobs/bosses/flame_leviathan.py` does not print one of them, add it.
