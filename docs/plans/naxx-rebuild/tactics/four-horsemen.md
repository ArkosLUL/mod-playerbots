# Four Horsemen: proposed play

Audit: [../audit/four-horsemen.md](../audit/four-horsemen.md). Facts: [../facts/four-horsemen.md](../facts/four-horsemen.md). Guide tags
as in [instructor-razuvious.md](instructor-razuvious.md). Front = Thane Korth'azz and Baron Rivendare; rear = Lady Blaumeux and Sir
Zeliek; a baiter is the bot nearest to a rear boss, so that he shoots only it. "Model" is a calculation, not a measured pull.

**The fight here.** 1.02M health each on 10, 3.08M on 25, berserk at 10 min. All four start together and run to their corners. Marks from
24 s on get harder with every one a player has. Model on 25: Thane dead at 50 s, Baron at 1:40, Lady at 2:25, Sir at about 3:15.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Order in front | Thane first with high damage, else both at once and swap (`wt25`); both at once (`wt10, bc25`) | 60 yd between the corners | Thane, then Baron | Keep: all on Thane, then all on Baron |
| 2 | Front tanks | 2, swap at 3 to 4 marks (all) | Marks every 12 s in 55 yd: 0, 500, 1.5k, 4k, 12.5k, 20k. They fade after 25 s | No swap | Main tank on Thane, off-tank on Baron. When Thane dies, main tank walks over and taunts Baron. Off-tank steps out of 55 yd until his marks are gone |
| 3 | Meteor | One stack within 8 yd of Thane, tank included (all) | Shared within 8 yd exactly, 47.5-52.5k on 25 | Ranged stay out | Everyone who hits Thane stands in one 5 yd stack at his feet |
| 4 | Front healing | One healer for each front tank (`wt25`) | Tanks are 73 yd apart | 25: one healer for both. 10: the same | One healer halfway between them reaches both. On 25 a second one stands in the stack |
| 5 | Baiters | 10: a ranged and a healer. 25: two ranged or a third tank (`wt10, wt25`) | Rear bosses shoot the nearest player: 2.5k / 9k per 2 s | 10: ranged and healer. 25: ranged and three healers | 10: as today. 25: two ranged damage dealers (shadow priest, balance druid, warlock first) |
| 6 | Rear healers | "Avoid marks entirely": in reach of friends, out of the boss's (`wt25`) | Marks 45 yd, exact | Stand in the marks and swap along | **Question 1.** 25: two healers in the middle, never moving |
| 7 | Baiter swap | At 3 marks (`bc25`), 3 to 4 (`wt25`) | Mark every 15 s | At 4 and 5 in turn | Both go right after the third mark: 45 s here, 45 s away, so every turn starts at zero |
| 8 | A baiter dies | - | The boss punishes the whole raid, 6k every 2 s | Nobody goes | The next living ranged takes the place in the same tick; until then the other baiter stands between both places, in reach of both |
| 9 | Void Zones | Step out (all) | 2 yd, 90 s, on Lady's victim | Baiters only | Everyone in the rear. Shortest step out that keeps the bot in its job |
| 10 | Rear, last two bosses | All on one, or half on each and swap at 3 (`wt25, bc25`). Rough for melee on both (`wt25`) | Holy Wrath jumps 13 yd and grows 1.5 times per jump | Everyone on both in a heap | **Question 2** |
| 11 | Damage race in the front | Kill Thane before his marks hurt (`wt25`) | - | - | Heroism and all cooldowns at the pull, once both tanks hold; personal cooldowns again at Lady |
| 12 | Tank cooldowns | - | Baron: 5k and 1.5k a second for 8 s, every 15 s | None | Off-tank: one button from the third mark on. Main tank: one for his third mark at Baron |
| 13 | Dispels, interrupts | None | Nothing to dispel or kick | None | None |
| 14 | After a wipe | - | They return to the platform | Own clock per bot | Marks, turns and baiters in the raid state, dropped on reset |

## Questions for the user

You tuned this fight in August, so I ask before I change it.

**1. Where should the healers of the two rear bosses stand?**
Lady Blaumeux and Sir Zeliek shoot the nearest player and put marks on everyone within 45 yards. Today the healers stand in the corners
together with the bots that bait the shots. So the healers collect marks too, and have to run across the room with every swap. On 25
players that uses three of the four healers.

- **A. In the middle of the room, on the raised platform (recommended).** I found a place there that is more than 45 yards from both
  bosses. The healers get no marks and never move. The two baiters stand at new places that the healers can see, and walk 30 yards per swap
  instead of 39. On 25 players two healers are enough there, so the front has two instead of one. On 10 players nothing changes for the
  healer who baits, only his places.
- **B. In the corners, as today.** We only repair the swaps, the replacement of a dead baiter and the swap of the front tanks.

**2. How should 25 players kill the last two, Lady Blaumeux and Sir Zeliek?**
Zeliek's Holy Wrath jumps from player to player and gets stronger with every jump. The fifth player takes about 15,000 damage, the
eighth more than 50,000. Today all melee bots stand close together at his feet.

- **A. Everyone on Lady Blaumeux, then Zeliek with few melee (recommended).** At Lady Blaumeux everybody steps out of her Void Zones. At
  Zeliek the ranged spread out, and at most four melee hit him. The other melee wait outside his marks and take over after three marks.
- **B. Melee on Lady Blaumeux and ranged on Zeliek at the same time.** Nobody is idle and Holy Wrath finds no crowd. But she lives
  twice as long, so the melee reach marks that hit for 12,500 and 20,000, and have to leave her for 25 seconds.
- **C. As today:** everyone on both, one after the other. By my calculation this kills melee in the first 30 seconds at Zeliek.

## Assumptions

1. Swaps follow the number of marks, not a clock. You agreed to this in July; it was never built.
2. On 10 the front healer takes marks from Thane and Baron. Model: 4,000 and one 12,500 before Baron dies. If Baron is above 20% at 80 s,
   the healer steps out for one mark.
3. A real player who stands nearer to a rear boss than the baiter counts as the baiter.
4. No third tank. The 40-player version finds the bosses by name (Highlord Mograine instead of Baron), as today.

## Places

Navprobe, map 533. Floor 241.3, the platform 245.6. All on mesh.

| Who | Where | Distances and checks |
|---|---|---|
| Rear healers (25), C | (2520, -2950) | Lady 50.7, Sir 53.4, Thane 68.9, Baron 67.5 yd: outside all marks. 8 of 8 points at 2 yd on mesh |
| Baiter at Lady | (2490, -2940) | Lady 22.0, Sir 51.5, C 31.6. Clear sight to Lady and C, also from 1.5 yd round it (8 of 8). At 7 yd only 5 of 8 see C: dodge north or west |
| Baiter at Sir | (2510, -2918) | Sir 22.8, Lady 50.2, C 33.5. Clear sight to Sir and C. At 7 yd 4 of 8 see C: dodge away from the pedestal |
| Stack at Thane | (2538, -3021) | 7.7 yd from his corner, 67.4 from Baron's: no Baron marks |
| Baron's tank | (2589, -2968) | 65.8 yd from Thane: no Thane marks |
| Front healer | (2563.5, -2994.5) | 36.8 yd to both tanks, clear sight to both and to both corners |

Halfway between the baiters' places a player is 36 yd from Lady and 37 from Sir, so a swap never leaves a boss alone.

## Numbers a lane may tune

- Swap after mark 3 (2 to 4). Void Zone margin 3.5 to 6 yd. Holy Wrath spread 13.5 to 15 yd. Melee at Zeliek 3 to 5.
- Front healer's place 5 yd along the line between the tanks.
