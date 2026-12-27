# Our bots on the Gunship Battle, 25 heroic

Source: 30 pulls of 2026-12-20 14:40 (server build stamp 1797766558000, no zone buff), all kills. Compared with 32 pulls of four builds of 2026-12-19, two
recorded pulls of 2026-12-24 and three pulls of 2026-12-25 that were cut off from outside after 85 to 102 s (no deaths). All raids are Alliance: our ship is
the Skybreaker. Numbers are medians, `[p10-p90]` where a spread matters.

## TLDR

1. 30 of 30 kills in 2:37 [1:35 to 3:37], two freezes a pull. The four cannons are frozen for 47% of the pull.
2. A freeze lasts 34.7 s. 15 s of it is waiting: the boarding party leaves on a 15 s clock in 59 of 59 freezes.
3. Since the upstream merge of 2026-12-20 the enemy captain never attacks our board tank (0 of 59 freezes, before the merge in most). Our boarders still count
   as passengers of their own ship, and the captain may only attack passengers of his ship. So we wait 15 s for something that can not happen.
4. The raid walks 5,800 yd a pull. The biggest parts are dodging rockets (1,770 yd) and walking to a set place (1,500 yd, 805 of it ranged and healers going
   back after a dodge). 54% of the dodges are bots that walked into a circle again or later, not bots a rocket was aimed at.
5. A rocket hits 10.9 s after its circle appears. Our bots leave after 0.1 s, walk back through circles, and get hit 10.7 times a pull all the same.
6. The rocket pack flies up to 40 yd. We use it for one fixed jump of 24 yd and walk the rest: about 690 yd a pull.

## Time line of a freeze (59 freezes)

| Moment | Seconds after the cannons freeze |
|---|---|
| The mage is visible (he runs 48 yd to his spot at (-372, 1994)) | -5.4 |
| Board tank lands on the enemy ship | 5.5 [3.3 to 15.3] |
| Party gets its "go" | 15.0 (always the clock) |
| Boarders land at (-383, 2023), 31 yd from the mage | 16.1 |
| First hit on the mage | 20.4 |
| Mage dead, cannons thaw (1.52M health, 7 to 8 melee) | 34.7 |
| Party home again | 40.0 |
| Cannon crews seated: first to fourth seat | 35.4 / 37.3 / 40.7 / 47.9 |

- First freeze 25.9 s after the start, second 36.8 s after the thaw. The next mage is visible 31.7 s after the thaw.
- After a thaw 36% of the gunners need more than 6 s to sit, 18 of 236 never do. When a rocket circle covers the cannon they switch between "enter cannon" and
  "dodge" 20 to 40 times. About 21 cannon seconds are lost per thaw.
- A kill needs 280 cannon seconds [254 to 301], so its length depends on the freezes. Model `model.py` (as played 2:30, real 2:37): a freeze of 24 s gives
  2:09, 20 s gives 2:01, 15 s gives 1:51, 15 s plus gunners who sit at once gives 1:42.

## The captain

- He can attack only players whose ship is his own (Saurfang for us, `npc_high_overlord_saurfang_igbAI`: `target->GetTransport() == me->GetTransport()`).
- General code since the merge `2b308c666` (upstream #3057, `9f98a5838`): `src/Bot/PlayerbotAI.cpp`, the once-a-second check which ship a bot stands on is
  skipped while the bot is on the passenger list of any ship. A rocket jump does not take it off the old list.
- Proof: his victims in 59 freezes were rogues only, 59 of 59, out of 60 rogues, 60 death knights, 50 paladins, 30 warriors, 30 shamans and 20 druids. Killing
  Spree teleports, and a teleport clears the ship, so the check runs again.
- Before the merge he took the tank 4.7 to 7 s after the landing, and the party left after 14 to 15 s even then, half the time on the clock.
- A real player who boards gets him, so today's fight is easier than it should be. When this is fixed, a party that lands without a tank meets his Cleave (23k
  a hit on 3.3 bots a pull now).

## Walking: 5,800 yd a pull [5,058 to 7,292], 2,250 a minute

| Who (bots) | On our deck | On the enemy ship | Main reasons |
|---|---|---|---|
| Boarders (8.3) | 2,054 | 1,211 | dodge 768, launch point 372, to the boarders 361, to and from the jump 970, to the mage 378 |
| Home ranged (5.7) | 680 | | walk back to the place 368, dodge 308 |
| Boarding healers (3) | 680 | 92 | walk back 278, dodge 234, jump 73 |
| Cannon crews (4) | 483 | | dodge 207, edge place in a freeze 152, back to the cannon 121 |
| Home healers (2) | 318 | | walk back 159, dodge 158 |
| Board tank | 201 | 124 | jump 136, dodge 50, stand 79 |
| Home tank | 184 | | walk back 74, to the boarders 60, dodge 41 |

By reason: dodge 1,767, walk to a set place 1,496 (ranged and healers back to their place 805, boarders to the launch point 372, gunners to the edge 152,
tanks 153), to and from a jump 1,193, reach melee 817, behind the target 174, to a cannon 121. 883 yd (15%) is turning round between two orders, mostly
between "rocket jump" or "stand" and "dodge".

## Rockets

- 49 a pull, each aimed at one bot (median 0.3 yd from its centre). Blast 4 yd; our bots leave at 5.5 yd and go to 6.5 yd. 4.7 bots stand inside per rocket.
- 454 dodge starts a pull: 216 by bots inside the circle at the start, 135 by the same bots again, 103 by bots that walked in later. What walks them back in:
  the walk to the launch point 75, the walk to the stand 66, the walk to the cannon 44, nothing named 58. These walks check only their end point for circles,
  not the way.
- Getting out of the circles needs 974 yd a pull (all duties). We walk 1,767 plus 1,496 back.
- 10.7 hits a pull at 8k each. Hurl Axe hits 226 times at 2.8k, no dodge possible.

Replay `calm.py` for the bots with no melee target on our deck (home ranged, healers, crews in a freeze) on the recorded rockets: a bot steps out of a
circle to the nearest clear place and stays there.

| Rule | Yards a pull | Dodges | Rocket hits on these bots |
|---|---|---|---|
| Real pulls | 2,150 | | 4.4 |
| Leave at once, stay out | 661 | 108 | 0.1 |
| Leave 5 s before the hit, stay out | 480 | 74 | 0.1 |
| Leave 3 s before the hit, stay out | 447 | 68 | 0.1 |

The replay moves the bots at 7 yd a second without lag and does not check the healing range.

## Jumps

- Rocket pack: spell 68645, 0 to 40 yd, 1 s cooldown. We jump from (-389, 2046) to (-383, 2023), 24 yd, both ways.
- A boarder walks 30 yd out and 30 yd back per crossing, 15.8 crossings a pull each way. One jump of 40 yd leaves 11 and 12 yd. All boarders: 1,105 yd now,
  413 with 40 yd jumps (`jump2.py`, from distances, landing places not yet checked). It also saves about 3 s each way.
- Boarders reach the mage 6.0 s after the "go" and jump home 5.2 s after his death.

## Who is idle

- Home ranged have no target 40% of the time. The mage stands 48 yd from our rail, out of their range.
- The four gunners do nothing useful in a freeze except shoot boarders. 47% of the pull is a freeze.

## Scripts

`D:/OBSRecordings/gunship-study/replay/`: `walk2.py` (walking), `freeze.py`, `cap.py`, `capaggro.py` (freeze and captain), `mage.py`, `seat.py`, `flip.py`,
`dodge.py`, `circ.py`, `again.py` (circles), `calm.py` (replay), `jump2.py`, `model.py`.
