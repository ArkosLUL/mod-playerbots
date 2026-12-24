# Navprobe results: Halion's arena

Run 2026-12-24 on map 724 with the bot filter (`--nav 0x09`), round the centre (3156.04, 533.27). The flame ring and the burning trees
are game objects and are not placed. `off` is a point with no walkable floor within 4 yd.
+x is north, +y is west. The portal names carry wrong directions: `portal-in-E` is north, `portal-in-W` south,
`portal-out-N` west, `portal-out-S` east.

## Named points

| Point | x, y | From centre | Settled z | Mesh | Path from home |
|---|---|---|---|---|---|
| home | 3156.0, 533.8 | 0.5 | 72.9 | on | - |
| tank | 3141.1, 532.5 | 15.0 | 72.9 | on | PATHFIND_NORMAL, 15 yd (15 straight) |
| tank-meteor-step | 3170.6, 530.6 | 14.8 | 72.9 | on | PATHFIND_NORMAL, 15 yd (15 straight) |
| combustion-A | 3186.9, 497.9 | 47.0 | 72.3 | on | PATHFIND_NORMAL, 48 yd (47 straight) |
| combustion-B | 3164.9, 580.4 | 48.0 | 72.9 | on | PATHFIND_NORMAL, 48 yd (47 straight) |
| meteor-A | 3167.8, 511.0 | 25.2 | 72.9 | on | PATHFIND_NORMAL, 26 yd (26 straight) |
| meteor-B | 3160.2, 553.2 | 20.3 | 72.9 | on | PATHFIND_NORMAL, 20 yd (20 straight) |
| meteor-mid | 3158.6, 534.8 | 3.0 | 72.9 | on | PATHFIND_NORMAL, 3 yd (3 straight) |
| portal-in-E | 3191.0, 533.3 | 35.0 | 73.0 | on | PATHFIND_NORMAL, 35 yd (35 straight) |
| portal-in-W | 3121.0, 533.3 | 35.0 | 72.9 | on | PATHFIND_NORMAL, 35 yd (35 straight) |
| portal-out-N | 3156.0, 568.3 | 35.0 | 72.9 | on | PATHFIND_NORMAL, 35 yd (34 straight) |
| portal-out-S | 3156.0, 498.3 | 35.0 | 72.7 | on | PATHFIND_NORMAL, 36 yd (36 straight) |

## Floor rings

Settled z per angle (0 = +x, counter-clockwise).

| Angle | 15 yd | 20 yd | 25 yd | 30 yd | 35 yd | 40 yd | 44 yd | 47 yd | 50 yd |
|---|---|---|---|---|---|---|---|---|---|
| 0.0 | 72.9 | 72.9 | 72.9 | 72.9 | 73.0 | 73.2 | 73.5 | 73.8 | 74.5 |
| 22.5 | 72.9 | 72.9 | 72.9 | 72.9 | 73.0 | 73.2 | 73.5 | 73.8 | 74.2 |
| 45.0 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 73.0 | 73.0 |
| 67.5 | 72.9 | 72.9 | 72.9 | 72.9 | 72.8 | 72.8 | 72.8 | 72.8 | 72.7 |
| 90.0 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 |
| 112.5 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.8 | 72.8 | 72.8 |
| 135.0 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.8 |
| 157.5 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 73.0 | 73.0 |
| 180.0 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 73.0 | 73.0 | 73.2 |
| 202.5 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 |
| 225.0 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 | 72.9 |
| 247.5 | 72.9 | 72.9 | 72.9 | 72.9 | 72.8 | 72.8 | 72.7 | 72.6 | 72.6 |
| 270.0 | 72.9 | 72.9 | 72.9 | 72.8 | 72.7 | 72.6 | 72.5 | 72.4 | 72.3 |
| 292.5 | 72.9 | 72.9 | 72.9 | 72.8 | 72.6 | 72.4 | 72.2 | 72.1 | 72.0 |
| 315.0 | 72.9 | 72.9 | 72.9 | 72.8 | 72.8 | 72.6 | 72.5 | 72.5 | 72.5 |
| 337.5 | 72.9 | 72.9 | 72.9 | 72.9 | 73.1 | 73.3 | 73.6 | 73.9 | 74.3 |

Paths from home to every 25 and 44 yd slot: all direct.

## Sight

407 rays: home to every slot above, each 40 and 44 yd slot to the 20 and 25 yd slots 45° and 90° either side, and the
sight lines the current code needs. All clear.
