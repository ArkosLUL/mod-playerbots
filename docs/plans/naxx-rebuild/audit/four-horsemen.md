# Four Horsemen: audit of today's strategy

Server facts: [../facts/four-horsemen.md](../facts/four-horsemen.md). Script: core `boss_four_horsemen.cpp` (`script:`). Code paths are
under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_FourHorsemen.cpp`, `H` = `NaxxBossHelper.h`,
`M` = `NaxxMultipliers.cpp`, `T` = `NaxxTriggers.cpp`. Front = Thane Korth'azz and Baron Rivendare. Rear = Lady Blaumeux and Sir
Zeliek. A baiter is the bot that is nearest to a rear boss, so that he shoots only it. "Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Baiters: 10: first ranged and first healer. 25: first ranged and healers 1, 2, 3 (`H:2221-2229`) | Works while all live. The index counts dead players too, so a dead baiter is never replaced and his boss punishes the raid | **Change, worst defect**: count living players only |
| 2 | 25: three of four healers are in the rear | One healer is left for both front tanks and the raid, 60 yd apart | Change: two rear healers, two front |
| 3 | Swap by the bot's own clock: first after 76.5 s, then every 67.5 s (`H:2230-2248`) | Runs, but takes 4 and 5 marks in turn. Mark 4 hits for 4,000, mark 5 for 12,500 (`script:357-385`). Each bot has its own clock, so for a moment both can be on the same side | **Change**: swap on the third mark, one shared state |
| 4 | Places Sir (2502.03, -2910.90), Lady (2484.61, -2947.07), on 25 shifted 4.5 yd (`H:2167-2168`, `H:2250-2269`) | On mesh. They are 38.6 yd apart. A pedestal hides both from the platform in the middle, so every rear healer has to stand in the marks with a baiter | Change, question 1 |
| 5 | 25: two bots stand on one place | Void Zone and Holy Wrath hit both | Drop with row 4 |
| 6 | Void Zone dodge for baiters only (`H:2281-2335`, 6 yd) | Works, your fix of August (`734b01ba0`). The zone is an npc (16697) with 2 yd reach, exact, 90 s | Keep, and give it to everyone in the rear |
| 7 | Baiter shoots the boss of his corner (`H:2271-2278`) | Works | Keep |
| 8 | Main tank, damage dealers and spare healers: Thane, Baron, Lady, Sir. Assist tanks: Baron, Thane, Lady, Sir (`A:86-106`) | Works: they stand near each other for Meteor without a rule for it | Keep the order. Healers must not get a target |
| 9 | Everybody runs to the target of the order, no fixed place (`A:108-115`) | Meteor is shared within 8 yd exactly. Melee are close anyway; ranged stand up to 28 yd out and don't share it | Change: one stack at Thane |
| 10 | No swap between the front tanks | Baron's tank keeps him to the end. Model on 25: 3 marks when Thane dies at 50 s, 7 when Baron dies at 1:40. Marks 5, 6 and 7 hit for 12,500, 20,000 and 20,000 | **Change**: the main tank takes Baron when Thane is dead |
| 11 | Threat redirect in the first 10 s, not for baiters (`T:192-210`, `A:36-71`) | Works | Keep |
| 12 | Generic target picks off, threat ignored (`M:514-527`) | Works: all four bosses are on every bot's threat list, because the engage puts the whole zone in combat | Replace by `OwnTargeting` |
| 13 | No burst rule (`M:647-735`) | Cooldowns at the pull, which is what guides want | Keep |

## What the script does that no code answers

- Marks reach 45 yd (Lady, Sir) and 55 yd (Thane, Baron), **exact centre distance** (`Spell.cpp:9640-9662`), first at 24 s, then every
  15 s and 12 s. A mark lives 25 s. So a healer 46 yd away from both rear bosses never gets one.
- If nobody is in reach, Lady and Sir hit the whole raid for 5.7-6.3k every cast, about every 2 s (`script:325-333`).
- Rear phase: with Lady alone everybody is in her marks. Void Zones land on her victim every 15 s, 3,000 / 4,500 a second. Holy Wrath
  jumps to up to 10 players and gets 1.5 times harder with each: the 5th takes 15k, the 8th 51k on 25. A jump covers 10 yd plus both
  players' size, so **13 yd centre to centre** (`Spell.cpp:2236-2330`, `Object.cpp:1259`). Today all melee stand on him in a heap.
- Unholy Shadow on Baron's tank every 15 s: 5k and 1,500 a second for 8 s on 25. No extra healing.
- Meteor: 13.8-15.2k / 47.5-52.5k shared, first after 10-15 s. Two targets on 10 take 7k each, five on 25 take 10k each.
- Berserk after 10 minutes only. Speed is worth much here, but not for that reason.
- Real players can stand anywhere. A real player nearer to a rear boss than the baiter takes the shots, and nothing notices.

## Creature data

16063, 16064, 16065, 30549 and 30600 to 30603 match the core's original rows (level 83, 780,920 and 2,370,650 before x1.3). Void Zone
16697 is level 80 too. Nothing broken.

## What `naxxramas.md` says that is wrong

The section describes a plan of 23 July (`a9dc31029`, scope agreed with you). Most of it was folded into the doc by `b94735a7d`, but no
commit ever wrote the code (searched the whole history). Only the Void Zone dodge exists.

| Line | Claim | Fact |
|---|---|---|
| 112 | Rear victim and punish chosen "every tick" | Every cast, about 2 s |
| 118-121 | Wipe causes "the strategy is built against": dead baiters, two clocks, no tank swap, Void Zones | All but the last are still in the code (rows 1, 3, 10) |
| 119-120 | A mark lives 75 s | 25 s (duration index 63), so 45 s away from a boss clears it |
| 123-126 | Swaps follow the mark count; front tanks taunt within 30 yd | Never written. Rows 3 and 10 |
| 128-129 | A bot at Thane never sees Zeliek | He is on every bot's list from the engage. Same wrong comment at `M:607-611` and near `H:2200` |
| 48 | A pure race against the berserk | 10 minutes against a Model of about 3 |
