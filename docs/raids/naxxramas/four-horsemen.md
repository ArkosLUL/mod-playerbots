# Four Horsemen

Slug `four-horsemen`, prefix `horsemen.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/FourHorsemen/`; nodes `four
horsemen` prepull position, leave void zone, tank cooldown, taunt baron, redirect threat, position; `horseman` attract
alternatively, attack in order. Script `boss_four_horsemen.cpp`; the 40-player raid has `boss_four_horsemen_40.cpp` in
`mod-individual-progression`: marks every 12 s, each halves the threat; no shots at the nearest player and no punishing spells.

## Mechanics

Front pair: Thane Korth'azz 16064 (351039 on 40) and Baron Rivendare 30549 (Highlord Mograine 351037). Rear pair: Lady Blaumeux
16065 (351040) and Sir Zeliek 16063 (351038). 1.02M (10) / 3.08M (25) health each, combat reach 1.5 yd, Baron 2.25; berserk at 10
min.

They stand on the platform in the middle (floor 245.6, the room 241.3), start together, run to their corners and do nothing until
about 6 s: Thane (2542.9, -3015.0), Lady (2469.4, -2947.6), Baron (2583.9, -2971.6), Sir (2517.8, -2896.6).

| Ability | Script | Bots |
|---|---|---|
| Marks 28832 Thane, 28833 Lady, 28834 Baron, 28835 Sir, the same on every size | First 24 s after he stands in his corner, then every 12 s (front, 55 yd) or 15 s (rear, 45 yd, exact), 25 s long. By stack 0 / 500 / 1,500 / 4,000 / 12,500 / 20,000 | Swaps and rests by the stack, no clock |
| Rear pair | Turn to the nearest player every tick and shoot him within 45 yd: 2.5k / 9k every 2 s. Threat means nothing | Two baiters |
| Unyielding Pain 57381 (Lady), Condemnation 57377 (Sir) | Nobody within 45 yd: 4-6k to the whole raid every 2 s | Never leave a corner empty |
| Meteor 28884 / 57467 (Thane) | Shared by all within 8 yd of his victim, 47-52k on 25 | One stack |
| Unholy Shadow (Baron) | Every 15 s on his victim: 5k and 1.5k a second for 8 s | Tank buttons |
| Void Zone, creature 16697 (Lady) | Every 15 s under her victim, 90 s, hits within 2 yd every 2.5 s: 3k / 4.5k. The generic area dodge can't see it | Step out |
| Holy Wrath 28883 / 57466 (Sir) | Every 15 s on whoever has the most threat, jumps 13 yd to up to 10 players, 1.5 times as hard each time. Beyond 45 yd it fails, as while a resting baiter has the most | Room between players |

## Places

| Who | Where |
|---|---|
| Before the pull, the baiters | (2527, -2999) for Lady, (2568, -2945) for Sir: 40 yd from all four and out of their sight |
| Baiters | (2490, -2940) at Lady, (2510, -2918) at Sir, (2500, -2929) in reach of both |
| Rear healers, resting players | (2520, -2944) on the platform, within 1 yd, outside every mark |
| Thane's tank, Baron's tank | (2538, -3021), (2589, -2968): 73 yd apart, neither gets the other one's marks |
| Stack at Thane | 2.5 yd behind him, 5.5 from his tank; hunters 6 yd from the tank on the other side |
| Front healer | (2563.5, -2994.5), 37 yd to both tanks; (2490, -2960) while Lady is the target |
| Spread at Sir | 11 places within 32 yd of him, five for healers within 41, all 14 yd or more apart |

All checked with `navprobe` for floor, mesh and sight. Rear healers see both baiters and the first two places at Sir, but a dwarf
misses a gnome there: the platform's edge (y -2936.5) hides short players, the more the further south the healer stands. The stack
follows the spot where a tank holds Thane still.

## The fight

- **Order**: Thane, Baron, Lady, Sir. A player's skull goes first for everyone but tanks on their boss and baiters.
- **Tanks**: main tank on Thane, off-tank on Baron. When Thane is dead the main tank walks over and taunts Baron within 8 yd; the
  off-tank stops taunting and waits in the middle, out of the marks, to take over when the holder has four or dies.
- **Baiters** (`horsemen.first`, `horsemen.second`): two ranged damage dealers on 25, shadow priest, balance druid, warlock first;
  one and a healer on 10. Both change corners once either shows three marks and the other corner has fewer for them. A dead one is
  replaced in the same tick, on 10 the healer by a healer while two live; the survivor stands in reach of both until the new one is
  in reach. A real player whom a rear boss shoots has that corner, the two bots take turns at the other one: three marks, then rest,
  cut short when nobody else is in that boss's reach.
- **Healers**, paladins first: one at the front healer's place, on 25 the last two in the middle, the rest in the stack and, with
  Thane dead, at the front healer's place. One at a time rests at five of Baron's marks if he is above 20%.
- **Void Zones**: whoever stands within 3.5 yd (melee 2.75) takes the shortest step out that keeps his target or his baiting.
  While one lies within 5 yd of the target nobody circles behind it: that spot is in the zone, and the step out leads back.
- **Lady and Sir**: with the front pair down everyone goes to Lady, and both baiters hold Sir from two places 18 yd apart. The
  first tank stands 1.5 yd from her, so he is the nearest and takes her shots.
- **Out of sight**: the platform hides Lady from Baron's corner, and Lady and Sir from its own top. `Attack()` refuses such a
  target, so a damage dealer or tank without a place walks to one that sees it: (2490, -2960) for Lady, (2518, -2914) for Sir (four
  yards further out a pedestal hides him), the front healer's for the front pair. A place beside a boss takes the floor's height,
  241.3: with the platform's, the walk ends at its edge.
- **Sir alone**: every ranged and healer has a place of its own from the moment Lady becomes the target. On 25 one tank and three
  melee fight him, real players counted; at three marks they change with melee who have none and wait in the middle.
- **The walk to Sir** leaves the raid bunched for 12 s and starts only if his next Holy Wrath is that far off: a bunch takes ten
  hits. He tries one every 16.6 s (15 on 40), and failed tries count: while Lady lives most fail, so the last hit says nothing. The
  two healers in the middle leave last, or nobody heals his baiter meanwhile.
- **Heroism and damage cooldowns** wait until tanks hold both front bosses, 15 s at most. **Tank buttons**: Baron's tank from
  three marks on.

## Decisions

| Choice | Why |
|---|---|
| Baiters wait apart before the pull | The bosses reach their corners after 6 s, a baiter needed 14 s from the raid: two to three punishing volleys left the raid at 3-40% health at 0:10 on both sizes |
| Swap on the third mark | The fourth costs 4,000, and 45 s away outlasts the 25 s, so every turn starts at none. The old clock swapped at four and five |
| Lady before Sir, few melee at him | All melee on Sir in one heap cost six or seven deaths a pull to Holy Wrath |
| Rear healers in the middle | In reach of both baiters, 51 yd from Lady and 47 from Sir |
| No threat brake for the damage dealers | Each front boss has a tank of its own, the rear pair has no threat |

## Tried and dropped

- **Rear healers at (2520, -2950)**: some never saw the baiter at Sir, and he died without a heal.
- **Pulling three into one corner**, as speed kills do: ruled out, needs an overgeared raid.
- **A clock for the swaps**: a clock per bot left a corner empty; one for all did not see a late start.
- **Healers swapping along with the baiters**: they took every mark for nothing.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `horsemen.zeliek`, `horsemen.blaumeux` | raid | Who each rear boss is on |
| `horsemen.first`, `horsemen.second`, `horsemen.filler` | raid | The baiters; a replacement still on its way |
| `horsemen.turn` | raid | Swaps so far. Even: the first one is at Lady |
| `horsemen.thanetank`, `horsemen.barontank` | raid | Whose job each front boss is |
| `horsemen.tankshold` | raid | `1` once the damage cooldowns are free |
| `horsemen.tosir` | raid | `1` once the walk to Sir may start |
| `horsemen.resting`, `horsemen.heap` | per bot | `1` while it waits out its marks; while it is one of the melee at Sir |
| `horsemen.slot` | per bot | Its place at Sir, from 0; 11-15 are the healers' |
| `horsemen.duty`, `horsemen.target` | per bot | `bait lady`, `bait sir`, `rest`, `thane`, `baron`, `front healer`, `stack healer`, `rear healer`, `slot`, `heap`, `reserve`, `damage`; the resolver's pick |
| `horsemen.defensive`, `horsemen.humancall` | per tank | The button pressed; a real tank told to press one |

`tools/botobs/bosses/four_horsemen.py`: `--falls` (each one's death, the front pair against 75 s), `--baiters` (first shot, marks
at each swap, replacements, punishing volleys), `--marks`, `--wrath` (players per Holy Wrath, melee at Sir), `--zones`,
`--support`, `--tanks`, `--deaths`, `--summary`.
