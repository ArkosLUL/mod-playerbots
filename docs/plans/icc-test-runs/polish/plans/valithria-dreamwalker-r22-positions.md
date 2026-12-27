# Valithria Dreamwalker round 22: portal healers' places and flight

90 pulls on `1a067e078`: 30 at 25N, 60 at 25H. "Window" is a portal healer's time between two dreams (26.3 s). Scripts:
`window254/valithria-dreamwalker-r22/` in the session scratchpad. Figures are measured unless marked.

## 1. Answer

- **Build three changes for the four portal healers:** stop 6 yd short of a portal, land in an arc instead of a heap,
  wait on the far side of each cloud.
- **Saves a healer a window** (replay): 1.9 s of walking at 25N, 1.7 s at 25H; and 0.6 / 0.4 more clouds a dream.
- **Median kill** (replay): 25N 5:16 to 4:58, five waves in 27 of 30 pulls, not 15. 25H 5:01 to 4:53, five waves or
  fewer in 58 of 60, not 47. At half its worth: 5:02 and 4:57.
- **Costs:** a landing takes 2.2 s of its 3.5 s, not 1.6; healers enter the next dream farther apart.
- **Not planned:** ranged and melee. With no suppresser ever on her a kill ends 1.0 to 1.5 s sooner, and 1 of 102 ranged
  deaths came within 4 s of a door stand order.

**Which walks do a job:**

| Walk | Finding |
|---|---|
| `icc valithria dream`, "97 s lost" | Costs nothing: 0 of 5,753 casts in Dream State went to her, she is in another phase |
| `icc valithria portal` | Has to end at a portal, but 2 of its 2.9 s a window are too much: a portal opens from 7.5 yd, bots walk to 0 yd |
| Casts cut by an opening portal | 5 of 1,901 entries, nothing to win |
| Instants on the way | Riptide ready at 66-85% of the walks, Renew 37-54%, Holy Shock 10-18%; with 1 s of walk left not worth a rule |

One more cloud a dream alone takes 25N from 16 to 25 five-wave kills in the replay: more than all the walking.

## 2. The layout

"b" is the bearing from her to the middle of the dreaming group as its first bot starts down.

| Who | Place | When | Way | Why |
|---|---|---|---|---|
| Portal healers, landing | 20 yd from her at b -67.5°, -22.5°, +22.5°, +67.5°, one each, on her floor | last 3.5 s of the dream | 2.1-2.3 s of flight, cut short at 3.2 s (2%) | Eight portals open 20-30 yd out all round her (sourced, core script :1112-1117); a heap shares the near ones. The four stay within 37 yd, in heal range |
| 25H with a dreamer low | straight down, as today | same | 1.6 s | 27% of 25H dreams have a timed heal in the descent |
| Waiting | where they landed | until the pre-effects show, 11.5 s | none | real healers start from where they landed (sourced, `kills-classic.md:197`) |
| To a portal | 5.5 yd short of the claimed spot, straight line | as the pre-effect shows, 15 s before it opens | a mean 5 yd, not 20 | click range 5 yd plus reach 1 and 1.5; 14 entries came from 5-8 yd |
| Dreamers, uncapped | 3 yd past the shared cloud, toward the next | each cloud | hop 17 yd, not 20 | a cloud sees a player within 5 yd and bursts 10 yd wide 0.5 s later (sourced, core script :835-846) |
| First cloud | nearest the middle of the portal healers, not the leader | entry | p90 4.15 s, not 4.3 (25H 4.75) | makes up for entries farther apart |

Capped, refreshing and `wait` flights and the raid healer's stand stay.

**To navprobe:** nothing. Landings and walk ends lie in the 30 yd disc the raid doc's Layout names as probed.

## 3. Replay

- **Healing** (`model.py`, `replay.py`, `last.py`, 90 pulls): each finished heal on her or the parked pet with its stacks,
  suppression and Guardian Spirit, fitted to her 5% marks. Off by a median 0.2 s (25N) and 0.4 s (25H) a pull, 80%
  within 2.3 s.
- **Walks and flight** (`joint.py`): recorded landings, eight portals drawn as the core draws them, the core's cloud
  spawns. Today: 19.5 yd a walk (recorded 20.5), 8.3-8.7 clouds at 25N (8.1-8.4), 6.9-7.0 at 25H (6.9 in the first
  dream).

| Layout | Walk a window | Clouds 25N / 25H | Median kill 25N / 25H | Pulls past 5:10 |
|---|---|---|---|---|
| Recorded | 2.8 s | 8.1 / 5.8 | 5:16 / 5:01 | 15 of 30 / 14 of 60 |
| Today, replayed | 2.9 s | 8.7 / 7.0 | 5:06 / 5:00 | 14 / 12 |
| A: stop short | 1.9 s | same | 5:04 / 4:58 | 11 / 7 |
| B: A and the arc | 0.95 s | same | 5:02 / 4:57 | 7 / 5 |
| **C: B and the far side** | 0.95 s | 9.3 / 7.4 | **4:58 / 4:53** | 2 / 2 |

25N kills cluster near 5:00 and 5:30, so its median jumps: read the pulls past 5:10. No pull ends later; C wins a median
9.5 s, at least 4.5, and about 30 where it saves a wave.

**Dropped:** landings 90° apart (0.1 s less walk, first cloud later); 4 yd past a cloud (lost when it drifts); planning
clouds ahead (no gain); skipping portals from 96 to 90% (no gain, stacks run out 10 s after the opening).

**Cannot show:** zombies on a healer's way, stack lapses, entries 1.2 s apart (replayed 0.6), cloud drift (assumed; 3 yd
holds from 0 to 7 yd/s). Later 25H dreams take fewer clouds than the replay's.

## 4. What to change

Under `src/Ai/Raid/ICC/Valithria/`:

1. **Stop short.** `Jobs/ValithriaCommon.h:64-65`: park 6, unpark 7 (used only at `Jobs/ValithriaHealers.cpp:410`).
   `GetVdPortalWalk` (`:435`) returns the point 5.5 yd short, the void test (`:452`) takes it too. `claimSpot` stays on the
   portal, `RealPortalAt` needs it.
2. **Arc.** Descent in `GetVdFlight` (`Jobs/ValithriaDream.cpp:344-352`). `UpdateDream` (`:259`) hands out the places once, as
   the first dreamer comes under `VD_DESCENT_MS`, so that the longest flight is shortest. Cut a flight to what the time
   left less 300 ms allows: a bot still in the air falls. The heroic low-dreamer choice (`LowDreamer`) is made once too.
3. **Far side.** `GetVdFlight` (`:377-382`), `UpdateDream` (`:296-315`): keep the next cloud (free, nearest the shared one),
   aim 3 yd past the shared one toward it, `CLOUD_ARRIVE` 3 to 5. **Trap:** `NoteBursts` (`:250`) marks the cloud nearest
   the dreamer as burst, which between two clouds can be the next one: prefer the shared cloud within 10 yd. First
   pick: from the mean place of the living portal healers, dreaming or holding a claim.

Reader: `WALK_JOBS` for `icc valithria dream`, else the scoreboard asks for `positions` again; back-out rows for section 5.

## 5. How the test decides

| Change | Figure, 30 pulls a size | Today 25N / 25H | Aim | Out at |
|---|---|---|---|---|
| 1 | yards a portal walk | 20.7 / 20.5 | 5-6 | over 13 |
| 1 | entries over 3 s after the opening | 0 / 0.1% | same | over 1% |
| 2 | dreams still over 3.5 yd up at the end | 0 / 0.1% | same | over 1% |
| 2 | portal healer deaths | 1 / 8 | same | over 4 / 12 |
| 3 | clouds in a healer's first dream | 8.4 / 6.9 | 9.0 / 7.3 | under today's |
| 3 | `stacks kept` failed | 0 / 1.5 | same | over 3 |
| all | pulls past 5:10 | 15 / 7 | 3 / 1-2 | over 10 / 7 |
| all | median kill | 5:16 / 5:01 | 4:58 / 4:53 | over today's |
| all | clean | 30 / 29.5 | same | under 29 at 25H |

## 6. Round 21's verdict, for the log (25N / 25H)

| Change | Result | Verdict |
|---|---|---|
| 1 pet heals | 100% / 100% finished | worked |
| 2 pillars | sprays on others 1.9 / 1.6, off place 14% / 12% | worked |
| 3 free tank | abomination deaths, 30 kills: 11 / **26** (limit 12, before 4 / 20) | **past its limit at 25H** |
| 4b, 5 walks | melee 261 / 256, ranged 119 / 119 yd a minute | worked |
| 4b, 5, 7 adds | on her 67 / 52 s, 0 failed; skeletons 11% / 11%; archmages 12.6 / 12.0 s | worked |
| 6 runs, kites | burst hits 0.1 / 0.2; zombie deaths 16 / **35** (limit 28, before 18 / 23) | **zombies past the limit at 25H** |
| 8 skip | full within 30 s: 13 of 13 / 22 of 22 | worked |

Median kill 6:24 to 5:16 and 6:13 to 5:01; clean 30 of 30 and 59 of 60.

**Causes at 25H:** 59 of 70 zombie kills hit somebody the zombie had been on for under 1 s; only 5 had chased from over
22 yd, so the old 45 yd kite start could save those 5 at most. 44 of 52 abominations killed within 15 s of their spawn; 24
of 43 left the tank after 2.3-3.6 s, a taunt's length (guess: the taunt ran out). For a later round.

## 7. For the user

- **Rulings in the way:** none.
- **Question:** changes 3 and 6 of round 21 passed their 25H limits while 59 of 60 pulls were clean. Keep them or take them
  back? I would keep both and work on the causes.
- **No video or guide** shows the arc or the far side; both rest on the core's reach figures against ours.
