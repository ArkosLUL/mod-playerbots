# Polish log: Auriaya (25-man normal, no hard mode)

Trace slug `auriaya`, raid `uld`, DC scenario `uld-auriaya`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226, 2 tanks and 4 healers at 25. Reader `tools/botobs/bosses/auriaya.py` (`--help`; for this round `--floor`),
tests in `tools/botobs/tests/test_auriaya.py`. Mechanics and decisions: `docs/raids/ulduar/auriaya.md`. Older rounds:
`history/auriaya.md`.

## State

**Fight model.** The harness engages her alone, wherever her patrol has her. Her four Sanctum Sentries (two at 10) trail in and
reach the off-tank 13.0-14.5 s after the engage. Stacked, each gives the others +30% damage. They are dead by ~33 s.
Then the Feral Defender, up to 9 lives, each leaving a permanent pool. Sonic Screech is shared by standing in it,
Terrifying Screech every 35 s. Sentinel Blast ticks 5.8K, 11.6K, 17.5K: a third tick in a row kills.

**Status on `9c5770c57`** (window 212, 30 pulls): 30 kills, median 3:07 (same), slowest 3:30 (5:11), 7 deaths (45). A
bear in form and a defensive up at contact in all 29 pulls measured, no off-tank dead in the opening. The off-tank
fell under the floor again in one pull (`603_122`, a druid; the two before were Death Knights).

**Before round 3, on `9aed8c1b4`** (30 pulls): 29 kills, A 10, B 10, C 9 of 10; median kill 3:08. The wipe is `603_1084` (uld9),
the slowest kill `603_1077` (uld6, 5:11). Sentry melee: 16 deaths in 9 pulls.

**Open failures, ranked**

1. The off-tank falls under the floor at ~8 s and stands there all fight: 3 of 60 pulls (this round's fix).
2. A bot that did fall stays there: `auriaya fall from floor trigger` can't fire for it (round 4, question).
3. A Sentry that loses its target after the off-tank's death holds the whole raid: 241 s in 1084, 154 s in 1077, 0 s in
   the other 58. Round 4 found why the revived off-tank never taunts it: it sinks through the floor. Not seen since r3
   keeps the off-tank alive in the opening.
4. Sentry melee on non-tanks, half of it turned onto them by AoE and splash.
5. A bear casts Nature's Grasp in form too, off the generic `being attacked` row (16 of 20 pulls).

**Fixes in place**

| Round | Fix | Verdict |
|---|---|---|
| 1 | DPS wait for the pack to be engaged; the off-tank walks to the nearest loose Sentry | Held: Sentry deaths 15 in 3 pulls, then 4 |
| 2 (`61011f323`) | DPS take the off-tank's Sentry; he keeps one until it dies; the main tank takes two when he is dead | Holds: 4 Sentry deaths in 3 pulls, then 16 in 30 |
| 3 | Bear form before the pull, a big defensive before the pack arrives | Holds on `9c5770c57` (window 212) |
| 4 | The off-tank's walk to a loose Sentry follows the navmesh | Holds on `f43c5bc90` (window 214): no off-tank under the floor, 2 low walk rows in 58 pulls (24%) |

**Window 214** (`f43c5bc90`, 58 pulls): 58 kills, all clean, Sentries at the off-tank at 13.9 s (13.7).

- Sentry melee killed 34, 17.6 in 30 pulls: over the back-out of 10 (6 in window 212, 16 in 30 on `9aed8c1b4`). The walk is
  not the cause: Sentries stand on non-tanks 5.3 s a pull (5.0). They live 0.6-1.4 s longer at 5% less raid damage, as
  `9481747bb` and `262fc32ad` hold Bladestorm, Starfall, Feral Spirit, Kill Command, Empower Rune Weapon and Cold Blood
  until a tank has held the Sentry (rank 3, so a boss to that rule). Whether that explains all of the deaths is not shown.
- The generic `reach melee` and `reach spell` have the walk's fault too: in `603_312` a death knight and a mage aimed at
  (1968.9, 47.4, -27.7) and spent the fight under the floor from 0:13. Only the fall trigger (question below) would fetch them.

**User answers in force.** If the off-tank dies, the main tank takes up to two loose Sentries; no third tank. DPS take
the off-tank's Sentry. The harness keeps engaging her, not a Sentry. Proposal 4 of the Ulduar speedrun study
(2026-12-23): the off-tank has a big defensive up before the Sentries reach him, and a bear is in Dire Bear Form before
the pull with no Nature's Grasp ahead of the shift, in Auriaya's own code. **Not agreed: a limit on how long the raid
waits for an idle Sentry.**

ICC plan decision 404 (2026-12-23): fix the fall in Auriaya's own taunt walk, not in the shared `MoveTo`.

**Done** by the 8 of 10 rule since `61011f323`; reopened for the wipe, then for the fall.

## Round 4 (decision 404, on `2615b5376`)

**Read.** `w212-auriaya.md` and its 30 traces `603_*_auriaya_1798021*.ndjson` (`9c5770c57`), and round 3's 30 on
`9aed8c1b4`, all by script. Deaths on `9c5770c57`: 7 in 30 pulls, Sentry melee 6 in 5 pulls (first at a median 0:22),
Auriaya melee 1.

**Verdict on round 3:** holds, see State.

**Root causes.**

1. **The walk.** `AuriayaSentryTauntAction` used `MoveTo(WorldObject*, distance)`: a point on the straight line to the
   Sentry, its floor looked up from 2 yd over a height between tank (412.4) and Sentry (416-417). On that line lie
   (1951-1956, 60-64), where no bot stood in 60 pulls, and the slope at (1966, 54), floor 417.0, lookup from ~416.8.
   There it finds nothing and falls to the raw terrain, z −27.71. 264 of 1,092 of his walk rows (24%) were aimed there, in
   nearly every pull.
2. **The fall.** Most such walks do nothing. But a walk of ~440 yd is over `ReactDistance`, and `DispatchMovement`
   (`MovementActions.cpp:4089`) then teleports a bot of low activity to its end, as he can be before the fight reaches
   him. 1078, 1103 and 122: 27 yd in under 0.3 s, from the walk onto (1951.3, 64.1), (1952.0, 63.5) and (1951.9, 63.5).
3. **Nobody fetches him.** The fall trigger asks `GetAuriaya`, which searches within `SightDistance` in 3D; she is ~440
   yd above him, so he reads as not in her fight.
4. **The Sentry nobody could taunt** (failure 3): in 1077 and 1084 it loses its target as the off-tank dies at 0:14, at
   (1964, 51) and (1966, 48), and sinks at 8 yd/s through the floor, back at 2:46 and 4:13. 45 of the 264 low walk rows
   were the off-tank walking after it.

**The fix** (Auriaya files only). `GetAuriayaSentryTauntSpot` (`AuriayaTanks.cpp`): the navmesh path to the Sentry, cut 20
yd short of it, and an ordinary walk to that point. No whole path (the Sentry under the floor, or in the air): no walk
that tick. Same stand-off, taunt reach and relevance; at 10 and with a human off-tank nothing differs. The review's
addition: inside 25 yd without a line of sight he walks on to the Sentry, where a stop at 20 yd left him standing. `603_127` had
it at 0:28: he stood on the slope at (1965, 54), the Sentry 22-24 yd off at (1943, 64), 5 yd lower.

**Her other walks:** pool dodge and raid position go to fixed stations or raycast spots, no low row in 60 pulls; the fall
teleport too. Clean. Of the generic ones, `reach spell` (2 of 4,402) and `reach melee` (1 of 30,605) aim under the floor
now and then, nobody fell by one; shared code, left alone.

**For the navprobe.** No fixed new coordinate; the point is on the navmesh. Points of the old walk worth a look, all
expected to be off the mesh or on the slope: (1951, 64), (1954, 62), (1956, 60), (1966, 54), (1968, 53).

**Next window should show** (`--floor`, last line): 0 bots under the floor and 0 walks to a Sentry aimed there in 30
pulls (1 bot, 24% before). At 3 falls in 60 pulls a clean window can be luck, so the walk rows are the proof. **Back
out** if the Sentries reach the off-tank later than 15 s at the median (13.0-14.5), or Sentry melee kills over 10 (6).

**Question.** Should the fall trigger look for her without the height, so a fallen bot is fetched? Recommended: yes, it
is the net under every other walk. One read in Auriaya's files; not built, since only the walk was agreed.
