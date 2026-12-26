# Our Flame Leviathan pulls with four towers, measured

25-man, test window 230 (2026-12-26, about 13:00): 30 pulls, **30 kills**, median 4:23, mean 4:29 (3:45 to 6:41), 0.8 vehicles lost a pull, 268.9M health,
1.0M damage a second. "Stacks" are Blue Pyrite stacks per demolisher, 10 at most. **Estimate** = replayed or worked out, not read. Scripts and parsed pulls:
`D:/OBSRecordings/leviathan-study/replay/` (`README.md`).

## TLDR

1. **Pyrite is the fight:** its ticks are 65% of all damage, demolishers deal 90.5%. A demolisher holds **5.4 of 10 stacks** on average, so almost half of the
   main damage is missing.
2. **A lost stack is what empties the tank.** 15.8 times a pull a demolisher loses 5 or more stacks, and each climb back costs about nine barrels and 14 s.
   Holding ten stacks needs one barrel per 8.4 s. Crates are not short: 73 fall, 54 are taken.
3. **Demolishers stand in the wrong place.** They drive to a point behind him, 54 yd out, at 5.1 yd/s on average, a good part of it round the fire he leaves
   behind him, and are still past 70 yd (the barrel's range) for 18% of their time at the station.
4. **Going to the nearest good place instead** (28 to 50 yd from him, not burning, near a crate when low on fuel) replays at 7.6 stacks against 6.2, 34 s
   faster, with **half the driving** and no more danger.
5. **1.6 of the five demolisher guns are empty** at any time, because the gunner is on the boss or on his way back. Without a gunner no crate gets picked up.
6. **While chased or dodging, a barrel goes out only if he is in the front 120° of the hull.** Turning to throw, as real drivers do, replays 5 s faster on top
   of 4.

## 1. Damage

| Source | Share |
|---|---|
| Blue Pyrite ticks (68605) | 65.0% |
| Hurl Boulder | 12.7% |
| Barrel impact (62489) | 10.3% |
| Fire Cannon (siege gunners) | 7.6% |
| Mortar (demolisher gunners) | 2.5% |
| Sonic Horn (five chopper drivers) | 1.1% |
| Ram | 0.3% |

## 2. Where the missing stacks go

Percent of all stack time (ten stacks on five demolishers for the whole pull); 46.4% is missing.

| Cause | Share |
|---|---|
| Opening, until the first ten stacks | 6.9 |
| At the station, out of reach | 5.4 |
| No fuel, outside a stun | 5.3 |
| No fuel, during a stun | 4.3 |
| Demolisher dead | 3.9 |
| At the station, in reach, climbing | 3.6 |
| Keeping the fuel reserve | 3.6 |
| Stun, in reach, with fuel (climbing) | 3.0 |
| Chased, out of reach / in reach | 2.9 / 2.8 |
| Stun, out of reach | 2.6 |
| Dodging a beam, in reach | 0.9 |

Stacks of 5 or more lost, per pull: no fuel 4.4, out of reach at the station 3.0, dodging in reach with fuel 2.3, chased in reach with fuel 2.2, chased out of
reach 1.4, refresh 0.7 s too late at the station 1.4, gunner loaded in the catapult 0.7.

**Opening:** demolishers are 140 yd away at the pull; the first barrel lands at 12.4 s, ten stacks at 36 s (median).

## 3. Where demolishers stand

- `StationPoint` puts all five in a fan behind him, swung toward the arena's middle by at most 90°. He is always on the move at 5.2 to 5.5 yd/s, circling
  the middle at 51 yd (median; 94 yd one time in twenty), so "behind him" keeps moving, and Mimiron's Inferno burns along his track.
- 20.7 times a pull a demolisher goes past 70 yd, 199 demolisher-s in all. 135 of those begin at the station, half of them on `station:detour` round
  the fire.
- The Inferno trail is a closed ring round the middle (x 200 to 350, y -110 to +10); inside x 230 to 330, y -70 to -10 almost nothing burns.
- A fixed place for all is worse than today: the best single spot has him in reach 72% of the time.
- They stand within 4.5 yd of each other 18.5% of the time, which also blocks catapult loads.

**Replays (Estimate).** The replay keeps the recorded path of the boss, the stuns, chases, empty guns and crate drops, and changes one rule. It runs about 0.8
stacks better than the real pulls and takes fewer crates (42 against 54), so compare rows with each other only. Demolisher speed 7 yd/s.

| Rule | Stacks | Time | Station: driving | past 70 yd | in fire, each |
|---|---|---|---|---|---|
| Today's places (recorded) | 6.25 | 4:29 | 5.1 yd/s | 18% | 0.1 s |
| Always inside the ring, no thought for crates | 6.06 | 4:38 | 1.9 | 7% | 25 s |
| **Nearest place 28 to 50 yd from him, not burning, near a crate when low** | **7.63** | **3:55** | 2.5 | 1% | 7 s |
| The same without the crate part | 6.99 | 4:10 | 2.2 | 1% | 6 s |
| The same, at least 35 yd from him | 7.61 | 3:55 | 2.9 | 1% | 9 s |
| Nearest place + turn, throw, turn back when chased, from 40 yd on | 7.90 | 3:49 | 2.5 | 1% | 7 s |
| Nearest place + gun always manned | 8.17 | 3:43 | 2.6 | 1% | 7 s |
| Nearest place + manned gun + turn | 8.47 | 3:37 | 2.7 | 1% | 8 s |
| The same, and a chased one stays within 60 yd of him | 8.60 | 3:35 | 2.7 | 1% | 8 s |
| Nearest place + the whole bar spent in the opening | 7.27 | 4:03 | 2.6 | 1% | 7 s |
| Nearest place + manned gun + barrels at any angle | 8.77 | 3:32 | 2.6 | 1% | 7 s |

- "In fire" is too high: the replay crosses fire on the way because it plans no path; the module's drive code goes round it. The gain is that much smaller.
- **Safety, per pull:** time within 25 yd of him falls from 82 to 9 demolisher-s. Within 20 yd of the chased vehicle it is 27 s against 17, and with him near
  enough to ram it 1.5 s against 1.2.
- The rule that matters: new place only when he is past 58 yd or under 28, the spot burns, or no crate is within 49 yd at 25 fuel or less. Otherwise
  stand still. Five places at least 11 yd apart.

## 4. Barrels while chased or dodging

`ThrowInPassing` throws only with him in the front 120°, because `CastVehicleSpell` turns the hull first and that would spoil the escape. That is our own
code's limit; the server checks facing only for a caster who is a player (`Spell::CheckRange`), and Hurl Pyrite Barrel 62490 has no facing flag, so it would
take a barrel thrown backwards. But no player on video throws one, and the driver can only aim up and down, so throwing at any angle would be a cheat. On
today's places: any angle and 1 s earlier 4:17, earlier alone 0 s.

## 5. Guns and stuns

- Two gunners are thrown per cycle. Mean 1.6 guns empty: stacks 5.6 with a gunner, 4.8 without; in a stun 7.1 against 3.9, and without a gunner the
  demolisher is out of fuel for 54% of the stun. Gun always manned, on today's places: 4:09.
- All 25 seats are taken (5 siege engines x 2, 5 demolishers x 2, 5 choppers). The five chopper drivers deal 1.1% and carry riders back.
- 4.3 stuns a pull, 30% of the fight; from the end of one to the next 39 s (30 to 55): second rider lands 10 s in, then 29 s for the four turrets.
  He loses 0.57% a second in a stun, 0.30% outside.
- Four riders at once would be about break-even, since two more guns stand empty.
- Players per raid who may ride (ranged, no hunter): seven or eight. Of the five chopper drivers 2.7 are such players on average. Choppers stand at their
  station 80% of the time and carry somebody 10% of it.

## 6. Crates

73 lifts shot a pull, 54 crates taken. A crate lies for 180 s, and 93% of them have a demolisher within 49 yd at some moment. The nearest demolisher at the
fall is 49 yd away (median). Crates reached from 70 yd instead of 49: 4:17 on today's places.

## Ruled out

| Idea | Why |
|---|---|
| No fuel reserve in the opening, or a smaller one later | replays 11 s slower, the tank is empty when the stack must be held |
| One fixed place in the middle | out of reach more often than today |
| Refresh a second earlier, alone | no gain; it only helps together with throwing at any angle |
