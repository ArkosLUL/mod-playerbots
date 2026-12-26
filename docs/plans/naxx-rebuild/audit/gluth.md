# Gluth: audit of today's strategy

Server facts: [../facts/gluth.md](../facts/gluth.md). Script: core `boss_gluth.cpp` (`script:`). Code paths are under
`src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Gluth.cpp`, `H` = `NaxxBossHelper.h`, `M` = `NaxxMultipliers.cpp`,
`T` = `NaxxTriggers.cpp`, `D` = `Definition/NaxxDefinition_Gluth.cpp`. The door is the tank place (3331.48, -3109.06).
"Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | The holder stands at the door, 2 yd (`A:116-129`) | Works, on both sizes | Keep |
| 2 | The other boss tank waits at the door on 25, but at (3278.29, -3162.06) on 10 (`A:141-147`, `H:1112`) | On 10 that is **75 yd from the holder**, beside a zombie grate: out of taunt range | **Change** |
| 3 | First assist tank taunts at 5 wounds on the main tank (`T:261-286`) | On 25 it works. On 10 row 2 stops it | Change: at 3 wounds |
| 4 | The way back: no rule. The main tank only may not taunt while he has 5 wounds (`M:575-587`) | A tank counts another tank's aggro as his own, unless he is the marked main tank of the group (`AttackerCountValues.cpp:13-32`). So the swap back depends on that mark | **Change**: same rule both ways |
| 5 | Decimate is seen by his cast (`H:1156-1183`, also by name) | **Never.** Decimate 28374 / 54426 is instant and never shows as a cast. So the tank place before Decimate (`A:151-160`) and the redirect to the zombie tank (`A:226-238`, `T:322`) are dead code | **Change**: his own 3 s stun aura (same ids), and the fixed clock of 110 / 90 s |
| 6 | Third and further tanks kite zombies on 12 points, 12 yd round (3293.6, -3149.0) (`A:109-196`) | Works with 3 tanks, but the circle passes 12.5 yd from the ranged and lies 41 yd from him | Keep the idea, move the circle |
| 7 | **10 players: two tanks, so nobody kites** (`A:44-60`) | Every zombie that no hunter stops walks into him: +5% each. Model: 11 before the first Decimate, 2.0M of his 3.6M health | **Change, worst defect**, question 1 |
| 8 | Hunters 1 and 2 shoot zombies that run at him, from two places beside the ranged (`A:61-79`, `A:176-185`) | Works, but the zombies then run into the ranged and healers, whom nobody protects | Change: one kiter |
| 9 | After Decimate all damage dealers take the low zombie nearest to the **door** (`A:80-98`) | All of them the same one, one after the other. Model on 25: 18 zombies of 65k health each and about 10 s of time | **Change**: spread over the nearest ones, area damage |
| 10 | Starfall, Blizzard, Volley, Rain of Fire on a low zombie (`T:250-259`) | Works | Keep, on the same trigger as row 9 |
| 11 | Hunters lay Frost Traps where they stand (`A:198-217`) | Works, but at the ranged, not on the way of the zombies | Change: at the kite circle |
| 12 | **Every** hunter shoots Tranquilizing Shot at his Enrage (`T:288-309`, `A:250-262`, RAID+4) | Works: one lands, the others lose a shot and mana | Change: one elected hunter, a rogue's Anesthetic Poison as fallback |
| 13 | Redirect to whoever holds him, first 10 s (`A:240-244`, `T:322`) | Works | Keep |
| 14 | Ranged at (3301.45, -3139.29), healers at (3303.09, -3135.24), 3 yd (`A:187-193`) | Works: 28 and 24 yd from him, clear sight, off the grates | Keep |
| 15 | Generic picks, flee and pets on zombies off (`M:563-597`) | Works | Replace by `OwnTargeting` |

## What the script does that no code answers

- He turns to a zombie as soon as it is within 6.5 yd plus both sizes, so **20 yd centre to centre** (`script:84-95`). When he reaches
  it he eats every zombie in reach. For that time nobody holds him, so his next victim is open.
- Decimate drops every player to 5% as well (`script:222-250`). He is stunned for 3 s, then hits: the tank has 3 s to get off 5%.
  Nothing prepares a shield, a heal or a cooldown for it. Buttons pressed before it are lost.
- After Decimate the zombies are passive and **walk** at 2.5 yd/s to him. They can be slowed, rooted and stunned, not feared.
- Healthy zombies run 6.0 yd/s on 10 and 8.0 on 25. Players run 7.0: on 25 nobody outruns them without slows.
- Zombies: first at 10 s, then every 10 s. 10: one at (3267.9, -3172.1). 25: two, at (3253.2, -3132.3) and (3308.3, -3185.8). They
  start on him, not on a player, and need 9 s / 6 s to get in his reach. Infected Wound raises physical damage taken by 100 per hit.
- Enrage every 22 s for 8 s: +25% / +25%, on 25 +100% speed and +50% damage.
- He resets if no living player is within 50 yd of him (`script:138-170`), and the fight starts when the first one drops in.
- Berserk after 6 minutes: no danger at our damage.

## Creature data

15932, 29417, 16360 and 30303 match the core's original rows (level 83 and 80; zombies 504,000 and 1,008,000). Nothing broken.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 19 | The Decimate wave gets its own redirect | It never fires (row 5) |
| 142-143 | The waiting tank stands at the door, in taunt range | On 25 only (row 2) |
| 147-148 | 10 players use the 25-player places | Except the waiting tank |
| 133-139 | No Fear Ward; Tranquilizing Shot needs him as its named target | Right, keep both |
