# Navprobe results: minibosses and trash

+x is north, +y is west. Wrong direction words in the names: `zar-r-w` lies south of (3010, 531), `zar-r-s` east, `zar-r-n` west, `zar-r-e` north; `zar-inside-east` lies north of the Flame Walls and outside them; `centre-west` lies in the middle, north of the walls; `entr-s` lies south-east of the entrance, `entr-n` west of it.

Run 2026-12-24 on map 724 with the bot filter (`--nav 0x09`). `z` is the settled floor height, `off` a point with no
walkable floor within 4 yd (its z is then only the asked one), `drop` how far the floor lies from the height asked for when that is over 1 yd. Doors are not placed unless named.

## Points

| Point | x, y | Asked z | Settled z | Mesh | Note |
|---|---|---|---|---|---|
| bal-spawn | 3153.1, 389.5 | 86.3 | 86.2 | on |  |
| bal-tank | 3138.7, 381.3 | 87.6 | 87.6 | on |  |
| bal-assist | 3113.7, 381.3 | 87.6 | 85.8 | on | drop -1.8 poly 1.7 yd away |
| bal-heal | 3133.5, 414.7 | 85.5 | 85.5 | on |  |
| bal-firefield | 3153.3, 380.5 | 86.4 | 86.4 | on |  |
| bal-behind-door | 3155.5, 342.4 | 84.6 | 84.5 | on |  |
| bal-trigger | 3152.1, 362.9 | 85.5 | 85.5 | on |  |
| packA-1 | 3108.7, 397.4 | 85.0 | 85.0 | on |  |
| packA-2 | 3151.1, 464.8 | 72.2 | 72.2 | on |  |
| sav-spawn | 3151.4, 636.9 | 78.7 | 78.7 | on |  |
| sav-tank | 3152.4, 619.4 | 78.7 | 78.6 | on |  |
| sav-under-hover | 3155.5, 683.8 | 80.0 | 63.3 | on | drop -16.7 poly 3.3 yd away |
| sav-land | 3151.1, 636.4 | 80.0 | 78.6 | on | drop -1.4 |
| packD-1 | 3191.6, 629.5 | 79.0 | 79.0 | on |  |
| packD-2 | 3214.6, 576.7 | 77.5 | 77.5 | on |  |
| zar-spawn | 3049.7, 528.1 | 89.5 | 89.4 | on |  |
| zar-cand | 3010.0, 531.0 | 89.0 | 89.3 | on |  |
| zar-add1 | 3003.8, 501.2 | 89.5 | 89.4 | on |  |
| zar-add2 | 3015.0, 561.8 | 88.8 | 88.8 | on |  |
| zar-addspawn1 | 3044.0, 419.9 | 87.0 | 87.0 | on |  |
| zar-addspawn2 | 3062.6, 637.0 | 82.7 | 82.7 | on |  |
| zar-turn1 | 3045.7, 456.8 | 86.0 | 85.4 | on |  |
| zar-turn2 | 3059.2, 610.6 | 85.4 | 85.1 | on |  |
| zar-r-w | 2985.0, 531.0 | 89.0 | 89.0 | **off** | poly 21.7 yd away |
| zar-r-s | 3010.0, 505.0 | 89.0 | 89.2 | on |  |
| zar-r-n | 3010.0, 557.0 | 89.0 | 88.8 | on |  |
| zar-r-e | 3035.0, 531.0 | 89.0 | 89.2 | on |  |
| zar-inside-east | 3075.0, 526.0 | 86.0 | 85.3 | on |  |
| zar-edge1 | 3058.4, 528.0 | 89.0 | 89.1 | on |  |
| zar-edge2 | 3056.5, 501.0 | 89.0 | 89.0 | **off** | poly 18.1 yd away |
| elite-1 | 3031.7, 448.9 | 88.7 | 88.6 | on |  |
| elite-2 | 3047.0, 464.2 | 87.8 | 87.7 | on |  |
| elite-3 | 3058.7, 611.7 | 85.7 | 85.6 | on |  |
| elite-4 | 3067.2, 591.7 | 82.4 | 82.4 | on |  |
| cmd-1 | 3066.3, 420.6 | 82.4 | 82.4 | on |  |
| cmd-2 | 3100.1, 577.7 | 73.7 | 73.8 | on |  |
| centre-west | 3100.0, 526.0 | 74.0 | 74.5 | on |  |
| entrance | 3285.3, 533.1 | 92.2 | 90.3 | on | drop -2.0 poly 1.8 yd away |
| entr-s | 3254.5, 471.3 | 79.4 | 79.3 | on |  |
| entr-n | 3273.0, 596.0 | 83.3 | 82.4 | on |  |
| sav-y600 | 3152.0, 600.0 | 79.0 | 75.3 | on | drop -3.7 poly 3.4 yd away |
| sav-y610 | 3152.0, 610.0 | 79.0 | 77.0 | on | drop -2.0 poly 1.6 yd away |
| sav-y620 | 3152.0, 620.0 | 79.0 | 78.7 | on |  |
| sav-y630 | 3152.0, 630.0 | 79.0 | 78.6 | on |  |
| sav-y640 | 3152.0, 640.0 | 79.0 | 78.7 | on |  |
| sav-y650 | 3152.0, 650.0 | 79.0 | 76.4 | on | drop -2.6 poly 1.9 yd away |
| sav-y660 | 3152.0, 660.0 | 79.0 | 63.4 | on | drop -15.6 poly 2.2 yd away |
| sav-y670 | 3152.0, 670.0 | 79.0 | 62.7 | on | drop -16.3 poly 2.3 yd away |
| sav-y680 | 3152.0, 680.0 | 79.0 | 63.5 | on | drop -15.5 poly 2.3 yd away |
| sav-y690 | 3152.0, 690.0 | 79.0 | 64.3 | on | drop -14.7 poly 2.3 yd away |
| sav-x3110 | 3110.0, 645.0 | 79.0 | 78.9 | on |  |
| sav-x3120 | 3120.0, 645.0 | 79.0 | 78.7 | on |  |
| sav-x3130 | 3130.0, 645.0 | 79.0 | 78.6 | on |  |
| sav-x3140 | 3140.0, 645.0 | 79.0 | 78.6 | on |  |
| sav-x3150 | 3150.0, 645.0 | 79.0 | 78.2 | on |  |
| sav-x3160 | 3160.0, 645.0 | 79.0 | 78.2 | on |  |
| sav-x3170 | 3170.0, 645.0 | 79.0 | 78.7 | on |  |
| sav-x3180 | 3180.0, 645.0 | 79.0 | 78.7 | on |  |
| sav-x3190 | 3190.0, 645.0 | 79.0 | 78.7 | on |  |
| zar-x2960 | 2960.0, 530.0 | 89.0 | 89.0 | **off** | poly 49.1 yd away |
| zar-x2970 | 2970.0, 530.0 | 89.0 | 89.0 | **off** |  |
| zar-x2980 | 2980.0, 530.0 | 89.0 | 89.0 | **off** | poly 31.3 yd away |
| zar-x2990 | 2990.0, 530.0 | 89.0 | 89.0 | **off** | poly 9.9 yd away |
| zar-x3000 | 3000.0, 530.0 | 89.0 | 89.5 | on |  |
| zar-x3010 | 3010.0, 530.0 | 89.0 | 89.3 | on |  |
| zar-x3020 | 3020.0, 530.0 | 89.0 | 89.5 | on |  |
| zar-x3030 | 3030.0, 530.0 | 89.0 | 89.7 | on |  |
| zar-x3040 | 3040.0, 530.0 | 89.0 | 89.3 | on |  |
| zar-x3050 | 3050.0, 530.0 | 89.0 | 89.4 | on |  |
| zar-x3060 | 3060.0, 530.0 | 89.0 | 89.1 | on |  |
| zar-y430 | 3010.0, 430.0 | 89.0 | 89.0 | **off** | poly 46.7 yd away |
| zar-y440 | 3010.0, 440.0 | 89.0 | 89.0 | **off** |  |
| zar-y450 | 3010.0, 450.0 | 89.0 | 89.0 | **off** | poly 24.5 yd away |
| zar-y460 | 3010.0, 460.0 | 89.0 | 89.0 | **off** | poly 25.5 yd away |
| zar-y470 | 3010.0, 470.0 | 89.0 | 89.0 | **off** | poly 7.3 yd away |
| zar-y480 | 3010.0, 480.0 | 89.0 | 90.3 | on | drop +1.3 poly 1.8 yd away |
| zar-y490 | 3010.0, 490.0 | 89.0 | 89.1 | on |  |
| zar-y500 | 3010.0, 500.0 | 89.0 | 89.7 | on |  |
| zar-y510 | 3010.0, 510.0 | 89.0 | 89.4 | on |  |
| zar-y520 | 3010.0, 520.0 | 89.0 | 89.3 | on |  |
| zar-y530 | 3010.0, 530.0 | 89.0 | 89.3 | on |  |
| zar-y540 | 3010.0, 540.0 | 89.0 | 89.4 | on |  |
| zar-y550 | 3010.0, 550.0 | 89.0 | 89.0 | on |  |
| zar-y560 | 3010.0, 560.0 | 89.0 | 88.6 | on |  |
| zar-y570 | 3010.0, 570.0 | 89.0 | 88.8 | on |  |
| zar-y580 | 3010.0, 580.0 | 89.0 | 89.9 | on |  |
| zar-y590 | 3010.0, 590.0 | 89.0 | 89.0 | on | poly 3.7 yd away |
| zar-y600 | 3010.0, 600.0 | 89.0 | 89.0 | **off** |  |
| zar-y610 | 3010.0, 610.0 | 89.0 | 89.0 | **off** | poly 44.5 yd away |
| zar-y620 | 3010.0, 620.0 | 89.0 | 89.0 | **off** | poly 48.2 yd away |
| zar-y630 | 3010.0, 630.0 | 89.0 | 89.0 | **off** | poly 47.8 yd away |
| bal-spawn+doors | 3153.1, 389.5 | 86.3 | 86.2 | on |  |
| bal-firefield+doors | 3153.3, 380.5 | 86.4 | 86.4 | on |  |
| bal-behind-door+doors | 3155.5, 342.4 | 84.6 | 84.5 | on |  |
| zar-spawn+doors | 3049.7, 528.1 | 89.5 | 89.4 | on |  |
| zar-inside-east+doors | 3075.0, 526.0 | 86.0 | 85.3 | on |  |
| zar-edge1+doors | 3058.4, 528.0 | 89.0 | 89.1 | on |  |

## Paths

| Path | Type | Length | Straight |
|---|---|---|---|
| bal-spawn>bal-tank | PATHFIND_NORMAL | 17 | 17 |
| bal-tank>bal-assist | PATHFIND_NORMAL | 25 | 25 |
| bal-spawn>bal-heal | PATHFIND_NORMAL | 32 | 32 |
| bal-spawn>bal-behind-door | PATHFIND_NORMAL | 47 | 47 |
| packA-1>bal-spawn | PATHFIND_NORMAL | 45 | 45 |
| packA-2>bal-spawn | PATHFIND_NORMAL | 86 | 75 |
| sav-spawn>sav-tank | PATHFIND_NORMAL | 18 | 17 |
| sav-under-hover>sav-land | PATHFIND_NORMAL | 78 | 48 |
| packD-1>sav-spawn | PATHFIND_NORMAL | 41 | 41 |
| packD-2>sav-spawn | PATHFIND_NORMAL | 87 | 87 |
| zar-spawn>zar-add1 | PATHFIND_NORMAL | 53 | 53 |
| zar-spawn>zar-add2 | PATHFIND_NORMAL | 49 | 48 |
| zar-spawn>zar-cand | PATHFIND_NORMAL | 40 | 40 |
| zar-addspawn1>zar-add1 | PATHFIND_NORMAL | 93 | 91 |
| zar-addspawn2>zar-add2 | PATHFIND_NORMAL | 92 | 89 |
| zar-inside-east>zar-spawn | PATHFIND_NORMAL | 28 | 25 |
| centre-west>elite-1 | PATHFIND_NORMAL | 107 | 103 |
| centre-west>elite-2 | PATHFIND_NORMAL | 87 | 81 |
| centre-west>elite-3 | PATHFIND_NORMAL | 97 | 95 |
| centre-west>elite-4 | PATHFIND_NORMAL | 75 | 73 |
| entrance>bal-spawn | PATHFIND_NORMAL | 205 | 195 |
| entrance>sav-spawn | PATHFIND_NORMAL | 177 | 169 |
| entrance>centre-west | PATHFIND_NORMAL | 191 | 185 |
| entrance>entr-s | PATHFIND_NORMAL | 75 | 69 |
| entrance>entr-n | PATHFIND_NORMAL | 71 | 64 |

## Rings

Per heading (0 = +x, counter-clockwise): settled z, `off` off the mesh, `x` no sight to the centre.

- **bal-16** (16 yd round 3153.1, 389.5): 0° 86.9; 30° 86.1; 60° 85.7; 90° 85.7; 120° 85.5; 150° 85.6; 180° 85.9; 210° 87.5; 240° 87.3 x; 270° 85.9; 300° 87.8 x; 330° 87.1
- **bal-28** (28 yd round 3153.1, 389.5): 0° 86.8; 30° 85.7; 60° 85.8; 90° 85.9; 120° 85.5; 150° 85.4; 180° 85.6; 210° 86.2 x; 240° 85.9 x; 270° 85.1; 300° 87.6 x; 330° 86.3 x
- **bal-35** (35 yd round 3153.1, 389.5): 0° 86.3; 30° 85.8; 60° 85.3; 90° 85.5; 120° 84.9; 150° 85.1; 180° 85.5; 210° 87.6 x; 240° 86.3 off x; 270° 85.0; 300° 86.3 x; 330° 86.3 x
- **bal-44** (44 yd round 3153.1, 389.5): 0° 85.5; 30° 85.5; 60° 84.3; 90° 84.5; 120° 87.4; 150° 83.9; 180° 85.5; 210° 86.4 x; 240° 86.3 off x; 270° 84.4; 300° 86.3 off x; 330° 87.3 x
- **bal-51** (51 yd round 3153.1, 389.5): 0° 85.3; 30° 85.4; 60° 79.2 off; 90° 84.4; 120° 84.0; 150° 80.8 off; 180° 85.5; 210° 86.6 x; 240° 86.2 off x; 270° 85.1; 300° 86.3 off x; 330° 87.2 x
- **sav-18** (18 yd round 3152.4, 619.4): 0° 78.6; 45° 78.7; 90° 78.7; 135° 78.6; 180° 78.0; 225° 76.5; 270° 75.6; 315° 76.9
- **sav-12** (12 yd round 3152.4, 619.4): 0° 78.3; 45° 78.5; 90° 78.6; 135° 78.4; 180° 78.0; 225° 77.1; 270° 76.6; 315° 77.3
- **sav-20** (20 yd round 3152.4, 619.4): 0° 78.6; 15° 78.9; 30° 79.0; 45° 78.8; 60° 78.7; 75° 78.7; 90° 78.7; 105° 78.7; 120° 78.7; 135° 78.6; 150° 78.7; 165° 78.6; 180° 78.0; 195° 77.6; 210° 77.0; 225° 76.3; 240° 75.6; 255° 75.2; 270° 75.2; 285° 75.4; 300° 76.0; 315° 76.8; 330° 77.7; 345° 78.5
- **zar-cand-25** (25 yd round 3010.0, 531.0): 0° 89.2; 22° 89.6; 45° 89.1; 68° 89.5; 90° 88.9; 112° 89.0; 135° 89.0 off; 158° 89.0 off; 180° 89.0 off; 202° 89.0 off; 225° 90.3; 248° 89.4; 270° 89.1; 292° 89.5; 315° 89.3; 338° 89.3
- **zar-spawn-25** (25 yd round 3049.7, 528.1): 0° 87.3; 22° 85.9; 45° 89.5; 68° 89.5 off; 90° 89.5 off; 112° 89.5; 135° 89.1; 158° 89.2; 180° 89.4; 202° 89.3; 225° 89.1; 248° 89.5 off; 270° 89.5 off; 292° 89.5 off; 315° 89.1; 338° 88.2
- **zar-cand-10** (10 yd round 3010.0, 531.0): 0° 89.5; 45° 89.7; 90° 89.3; 135° 90.4; 180° 89.6; 225° 89.7; 270° 89.3; 315° 89.1
- **cmd1-22** (22 yd round 3066.3, 420.6): 0° 80.4; 30° 78.9; 60° 78.7; 90° 80.1; 120° 82.6; 150° 82.4; 180° 82.4 off; 210° 82.4 off; 240° 82.4 off; 270° 82.4; 300° 84.0; 330° 82.3
- **cmd2-22** (22 yd round 3100.1, 577.7): 0° 72.8; 30° 72.4; 60° 74.1; 90° 75.6; 120° 73.7; 150° 73.7 off; 180° 73.7 off; 210° 73.7 off; 240° 73.7; 270° 74.1; 300° 73.0; 330° 72.8

## Sight

| From > to | Sight |
|---|---|
| bal-tank>bal-spawn | clear |
| bal-assist>bal-spawn | clear |
| bal-assist>bal-tank | **blocked** |
| bal-heal>bal-spawn | clear |
| bal-heal>bal-tank | clear |
| bal-heal>bal-assist | clear |
| packA-1>bal-spawn | clear |
| packA-2>bal-spawn | clear |
| sav-tank>sav-spawn | clear |
| packD-1>sav-spawn | clear |
| packD-2>sav-spawn | clear |
| zar-add1>zar-add2 | clear |
| zar-spawn>zar-add1 | clear |
| zar-spawn>zar-add2 | clear |
| zar-spawn>zar-cand | clear |
| zar-cand>zar-add1 | clear |
| zar-cand>zar-add2 | clear |
| zar-r-w>zar-cand | clear |
| zar-r-s>zar-cand | clear |
| zar-r-n>zar-cand | clear |
| zar-r-e>zar-cand | clear |
| zar-r-w>zar-add1 | clear |
| zar-r-w>zar-add2 | clear |
| zar-r-e>zar-add1 | clear |
| zar-r-e>zar-add2 | clear |
| zar-r-s>zar-add2 | clear |
| zar-r-n>zar-add1 | clear |
| zar-spawn>zar-addspawn1 | clear |
| zar-spawn>zar-addspawn2 | clear |
| zar-spawn>zar-turn1 | clear |
| zar-spawn>zar-turn2 | clear |
| zar-cand>zar-addspawn1 | clear |
| zar-cand>zar-addspawn2 | clear |
| zar-cand>zar-turn1 | **blocked** |
| zar-cand>zar-turn2 | clear |
| elite-1>zar-spawn | clear |
| elite-2>zar-spawn | clear |
| elite-3>zar-spawn | clear |
| elite-4>zar-spawn | clear |
| hover-from-y650 | clear |
| hover-from-y660 | clear |
| hover-from-y670 | clear |
| bal-tank>bal-spawn+doors | clear |
| bal-assist>bal-spawn+doors | clear |
| bal-assist>bal-tank+doors | **blocked** |
| bal-heal>bal-spawn+doors | clear |
| bal-heal>bal-tank+doors | clear |
| bal-heal>bal-assist+doors | clear |
| zar-add1>zar-add2+doors | clear |
| zar-spawn>zar-add1+doors | clear |
| zar-spawn>zar-add2+doors | clear |
| zar-spawn>zar-cand+doors | clear |
| zar-cand>zar-add1+doors | clear |
| zar-cand>zar-add2+doors | clear |
| zar-r-w>zar-cand+doors | clear |
| zar-r-s>zar-cand+doors | clear |
| zar-r-n>zar-cand+doors | clear |
| zar-r-e>zar-cand+doors | clear |
| zar-r-w>zar-add1+doors | clear |
| zar-r-w>zar-add2+doors | clear |
| zar-r-e>zar-add1+doors | clear |
| zar-r-e>zar-add2+doors | clear |
| zar-r-s>zar-add2+doors | clear |
| zar-r-n>zar-add1+doors | clear |
| zar-spawn>zar-addspawn1+doors | **blocked** |
| zar-spawn>zar-addspawn2+doors | **blocked** |
| zar-spawn>zar-turn1+doors | **blocked** |
| zar-spawn>zar-turn2+doors | **blocked** |
| zar-cand>zar-addspawn1+doors | **blocked** |
| zar-cand>zar-addspawn2+doors | clear |
| zar-cand>zar-turn1+doors | **blocked** |
| zar-cand>zar-turn2+doors | **blocked** |
| elite-1>zar-spawn+doors | **blocked** |
| elite-2>zar-spawn+doors | **blocked** |
| elite-3>zar-spawn+doors | **blocked** |
| elite-4>zar-spawn+doors | **blocked** |
| behind-door>bal-spawn+doors | **blocked** |
| zar-inside-east>zar-spawn+doors | **blocked** |
