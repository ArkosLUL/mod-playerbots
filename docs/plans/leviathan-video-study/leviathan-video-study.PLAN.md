# Flame Leviathan 25, hard mode (four towers): how real raids beat him, and what costs ours time

The user's ask (2026-12-26): "let's run the same research for Flame Leviathan hard mode 25". Same format as the
[Halion study](../halion-video-study/halion-video-study.PLAN.md). Research only: no code changes, the user picks what gets built, and only the picks go to the
progression loop.

**Status:** research finished 2026-12-26: our 30 pulls of window 230, 26 kills on video and two guides. **Picked by the user the same day: all four** ("Pass
all 4"), sent to the raid progression loop. 4 loosens the user's own rule that a demolisher is topped up before it throws its gunner: only while a spare
waits to take that gun; without one the rule stands.

Our bots win every pull (30 of 30, median 4:23), so this study is about time, lost vehicles and needless driving. The December study read eight kills in
one sheet ([facts](../ulduar-speedrun-study/facts/flame-leviathan.md)); its proposals 1 and 2 are built. Read that sheet first and don't repeat it.

**Questions, in this order**
1. **Who sits where and who gets thrown?** How many siege engines, demolishers and choppers are manned? Who goes into the catapult: the gunner, or somebody
   else? How many at a time? **Who mans that demolisher's gun while its gunner is on the boss?** How does the thrown player come back, and how long does it
   take?
2. **Pyrite:** the driver's stacks and fuel through the whole fight, how often the stack runs out and why. Who shoots the lifts, where do the crates fall,
   who fetches them, does anybody bring them (choppers)?
3. **Where do demolishers stand?** Distance to him, do they follow him or hold a place he circles around, what do they do when he turns away from them? Do
   they throw while driving away, driving backwards, or dodging a beam?
4. **The chase:** where does the chased vehicle drive (along the wall, circles in the middle, which way round), does it pull him away from the demolishers,
   does a chased demolisher keep its stack up?
5. **The stuns:** time of each Systems Shutdown, time between them, what the raid does in the 20 s.
6. **The adds of Freya's tower:** who kills them, where, does anybody hold them, or are they ignored?
7. **The beams:** who gets hit, how do they step out, is a frozen vehicle freed?
8. **The clock:** his health every 30 s, vehicles lost, deaths, kill.

## Results

1. **A demolisher's pyrite stack is the fight, and ours hold 5.4 of 10.** Pyrite ticks are 65% of our damage ([ours](facts/ours.md)). In the raids whose five
   stacks can be read, seven of eight average 7.3 to above 9; the eighth, Vodka, holds 5.3 and flies the same three gunners every wave
   ([demolishers](facts/kills-demolisher.md), [others](facts/kills-others.md)).
2. **Real drivers don't chase a point behind him.** They stand 5 to 20 s, mostly at his flank, move a little when he comes close or gets far, and drive to the
   crates when low on fuel. Still for 23 to 54% of the time between stuns, 2.5 to 4.4 yd/s on average; ours 5.1 yd/s, with 18% of the station time out of
   barrel range.
3. **Two gunners share one gun.** While one is on the boss the other sits in his place, and next time they swap. Shown in eleven raids and taught by
   TankSpot. The extra seats come from fewer choppers (three or four) or one siege engine less. Ours have 1.6 of 5 guns empty.
4. **A chased driver turns round, throws one barrel and turns back,** 1.3 to 2.3 s, and keeps ten stacks that way. Nobody throws sideways or backwards: the
   driver can only aim up and down.
5. **Partners alone do not bring the stuns closer together.** Gap from one stun to the next: 21 s with two teams of three high damage riders, 30 to 60 s in
   most raids, ours 39 s. Our stuns are fine.
6. **Our pace is already good:** 4:23 at 268.9M health, against 3:55 to 4:56 in the five raids with the same health.

## Proposals

Ranked by worth. Times are replays of our 30 pulls, each row on top of the ones above it; today is 4:29 (mean). The replay runs 0.8 stacks better than the
real pulls and crosses fire it should drive round, so expect less than it says.

| | Now | Change | Worth | Driving | Decisions |
|---|---|---|---|---|---|
| 1 | Demolishers follow a point 54 yd behind him | **Each stands still while he is 28 to 58 yd away, its place does not burn, and a crate is in the gunner's reach when low on fuel.** Otherwise it goes to the nearest place where all of that holds | 4:29 to 3:55 | **half** (5.1 to 2.5 yd/s) | none |
| 2 | The gun stays empty while its gunner is on the boss, 46 s a time | **Two spare gunners at 25:** three choppers instead of five, the two freed ranged players wait on a chopper's back seat and take the gun as its gunner loads | to 3:43 (alone 4:09) | none | two choppers less, their horns are under 0.5% of the damage |
| 3 | A chased demolisher throws only with him in the front 120° | It turns to him, throws the refresh and drives on, only with him 40 yd or more behind | to 3:37 | none | none |
| 4 | A gunner loads only when his demolisher has a full bar | **Once a spare is ready to take that gun, he loads at once** | about 5 s (Estimate) | none | changes the user's "topped up before the catapulting"; its reason, no crates while he is away, is gone with a spare |

**Order:** 1 and 2 together or 1 first; 3 after 1. 4 only with 2.

**Not proposed**

| Idea | Why not |
|---|---|
| Barrels at any angle, without turning | the server allows it, a player can't do it: a cheat |
| Empty the whole bar in the first 20 s, as most drivers do | they have rows of crates shot down before the pull, which the user turned down. Ours replay 8 s slower |
| A chased demolisher stays within 60 yd of him | 2 s, and less safe |
| Three or four riders a wave | needs three or four spares; Reset's four take the turrets down no faster than our two |
| One fixed place, or only the middle of the room | out of reach or out of fuel more often than today |
| Crates carried by chopper | seen in one raid, twice. Crates are not short once 1 is in |
| All siege engines at his nose, plants come to them | the fastest kills do it, but with better gear; ours must keep the lashers off the riders on foot |
| Tar on the ward's beam before the plants appear | kills a wave in 10 s in one raid, but needs a chopper that carries nobody, and 2 takes two of them away |

## Details for the builder

- **1, what it replaces:** `StationPoint` for demolishers only, `HoldStation` and `FetchCrate` in `FlameLeviathanDrive.cpp`. Siege engines, choppers and
  corner posts stay. The replayed rule is `joint()` in `D:/OBSRecordings/leviathan-study/replay/joint.py`:
  - go when he is past 58 yd or under 28 (both from his centre, aimed 2 s ahead of him), the place burns, another standing demolisher is within 8 yd, or fuel
    is 25 or less and no free crate lies within 49 yd;
  - pick the nearest grid point (8 yd steps, x 180 to 370, y -120 to 40) with him 34 to 50 yd away, 13 yd from any Inferno patch, 11 yd from the other
    demolishers' goals, and a crate within 45 yd when low, if any such point exists; stop there.
- **1, keep:** the beam dodge, the kite and `LineUpCatapult` go first as today. Deal the goals in one place for all five, emptiest first, or two pick the same
  spot. Points must be on the floor: check the grid with `navprobe`. The rule needs hysteresis exactly as above; without it the hull shuttles.
- **1, crates:** without the crate part the gain falls from 34 to 20 s.
- **1, safety:** within 25 yd of him 82 to 9 demolisher-s a pull, within 20 yd of the chased vehicle 17 to 27 s, in his Ram's reach 1.2 to 1.5 s. At least 35
  yd from him costs nothing but driving (2.9 yd/s), if Ram turns out to be a problem.
- **2, seats:** `SeatPlan` in `FlameLeviathanBoarding.cpp` opens five chopper seats at 25; three, with the two left over sent to a rear seat. They must be
  able to ride (`CanRide`: ranged, no hunter), or the thrown gunner cannot get back on his gun later. All 30 raids had seven or eight such players, and on
  average 2.7 of the five chopper drivers were such players.
- **2, no fixed pairs:** `AssignFerries` already takes any passenger to a demolisher without a gunner. New is only that a spare goes to the **next demolisher
  to throw** (`IsNextToThrow`) and waits there. Whoever comes back from the boss is the next spare, so a death costs one spare, not a pair.
- **2, the seat:** the gun counts as taken while its gunner is in the catapult (`IsOpenFor`, `GunSeatHolder`, `IsGunnerless`); it has to open at that moment.
  Check that a thrown player who clicks back (`unload`) finds another seat.
- **2, people:** a real player in any of these seats keeps it, and a real player who drives a chopper is one of the three. 10-man stays as it is.
- **2, side gain:** a chased demolisher without its gunner has no Increased Speed. It lost a median 35 health points a chase, against 8 with him.
- **3:** `ThrowInPassing` with him behind and 40 to 70 yd away, once per refresh, only when the stack would run out. 5 to 7 turns a pull. Not while dodging a
  beam. Give the turn the 1.3 s it takes a player, so he gains about 7 yd.
- **4:** `CatapultTurn` and `IsFuelledForThrow`; keep the wait when no spare is at that demolisher.

## What each must show

Per pull at 25 with four towers, 30 pulls against the build before it.

| | Must show | Back out if |
|---|---|---|
| 1 | stacks 6.5 or more (5.4), station time past 70 yd 5% or less (18%), mean speed at the station 3.5 yd/s or less (5.1) | more than 1.2 vehicles lost a pull (0.8), or crates taken fall under 45 (54) |
| 2 | empty guns 0.5 or fewer (1.6), 1.5 s to 10 s from load to the spare on the gun, out of fuel in a stun halved (4.3% of stack time) | the gap between stuns grows past 45 s (39), or riders on foot die more often |
| 3 | stacks lost in a chase with fuel, in reach: 1 or fewer (2.2) | Ram blasts on a chased demolisher rise |
| 4 | gap between stuns 35 s or less | the thrown gunner's demolisher is dry more often than with 2 alone |

## The moments every sheet covers

1. **Raid:** server, date, gear if readable, his full health, all four towers shown up (frame), vehicle of the camera.
2. **Seats and throws:** each throw with its time, who was thrown, from which seat, who took the gun, when he was back on a gun. The stack count and the
   fuel bar at the throw.
3. **The camera's own vehicle:** for demolishers, stacks and fuel every 5 s for at least one full minute between two stuns and one stun; each time the stack
   ran out, with the reason; crates taken (time, fuel before). For siege engines and choppers, what they do second by second for a minute.
4. **Places:** his place, the demolishers' places and the chased vehicle's path on the minimap or the floor, every 5 s for at least two chases. Distances as
   Estimate.
5. **The clock** and every stun with start and end.
6. Anything a voice call, chat line or caption says about seats, pyrite, throws or the chase.

## Rules for every sheet

- Evidence first: a frame name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say
  what a video can't show.
- **Compare like with like.** Note each video's server, date and gear. On Classic he has 331M health, on private servers up to 390M, ours has 269M. A tactic
  that depends on the script needs a check against [the boss doc](../../raids/ulduar/flame-leviathan.md).
- Judge a tactic by what it does to the fight, not by the guild's fame.
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted
  before the pull. **Already decided, so no proposal against them:** no pyrite shot down before the pull; the thrown players are ranged damage dealers and
  never hunters; the demolisher that throws its gunner gets fuel first; siege gunners help kill the adds; the whole cycle works with a real player in any
  seat; no cheats, no raid icons.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section, a thumbnail or a transcript: the lead does those. If a video would settle something, name it in your report.
  Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- **Never read `env/dist/logs/botobs/` directly**: test raids are fighting on this PC. Start `ffmpeg` with `nice -n 10` and `-threads 2`, at most two at once.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in
  files (`python -I <file>`), never inline.

## Files

- Our strategy: [boss doc](../../raids/ulduar/flame-leviathan.md), round log [polish](../icc-test-runs/polish/flame-leviathan.md), code
  `src/Ai/Raid/Uld/FlameLeviathan/`, core script `boss_flame_leviathan.cpp` in the server repo.
- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/fl/`.
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`. `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`.
- Videos: `D:/OBSRecordings/leviathan-study/<id>/<id>.mp4`, what YouTube says about each in `<id>.info.json` beside it. The December study's videos:
  `build-toc-wt/_guides-uld/video-raw/<name>.mp4` in the server repo (`fati-enh`, `starkadal`, `fusion-a`, `hpal-wk1`, `konyg-fl`, `brae-fl`, `ooze-fl`,
  `lmao-fl`, `eidolon-fl`; pull and kill times in [SOURCES](../ulduar-speedrun-study/ulduar-speedrun-study.SOURCES.md)).
- Frames: `D:/OBSRecordings/leviathan-study/frames/<id>-MMSS.jpg` (video time).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [ours](facts/ours.md) | window 230's 30 pulls: where the time goes, replays of the changes | done |
| [demolishers](facts/kills-demolisher.md) | 13 kills seen from a demolisher | done |
| [others](facts/kills-others.md) | kills seen from a siege engine, a chopper, a thrown player or a healer; two guides | done |
