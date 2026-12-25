# Instructor Razuvious: proposed play

Audit: [../audit/instructor-razuvious.md](../audit/instructor-razuvious.md). Facts:
[../facts/instructor-razuvious.md](../facts/instructor-razuvious.md). Guides: `wt25`, `wt10` (Warcraft Tavern boss pages), `ov25`,
`ov10` (its raid overviews), `bc25`, `bc10` (wowtbc.gg raid pages). "Model" is a calculation, not a measured pull. "Understudy" is the
Death Knight Understudy.

**The fight here.** 4.35M health on 10, 13.14M on 25, no berserk. One phase. He kills any player he hits (Model: about 57k a swing on
25), so mind controlled Understudies tank him with a taunt and Bone Barrier. Estimated kill: 2:30 to 3:00, so about eight turns.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Who controls | 25: at least 2 priests, better 3 (`wt25, bc25`). 10: both tanks at the crystals (all) | 25: Mind Control, 3 s cast, 60 s, reaches 24 yd centre to centre, breaks beyond 26. 10: Force Obedience, instant, 100 yd, 90 s | 25: every priest, from too far away. 10: both tanks | Exactly two. 25: shadow priest first, then the healing priest whose loss costs least (holy before discipline). 10: the two tanks. A dead one is replaced by the next priest |
| 2 | Which Understudy | One each | 2 on 10, 4 on 25 | All priests take the same one | One per controller by guid, kept for the whole fight. A dead one is replaced by a spare |
| 3 | Turns | Alternate taunts, always under the barrier (all) | Taunt cooldown and effect 20 s, barrier 20 s long, 30 s cooldown | Both judge alone | One shared turn: every 20 s the other controller presses Bone Barrier, then the taunt. The barrier is back 10 s before the next own turn |
| 4 | Renewing control | Cancel after two taunts and cast again (`wt25`) | He turns to a player as soon as nobody holds him | Nobody renews | Renew right after an own turn ends, while the other holds him for 20 s. On 25 the second controller starts 15 s after the first, so the two never recast together |
| 5 | Spare and released Understudies | Main tank holds them off to the side (`wt25`) | Swing hard, no immunity to taunts in their template | Picked up by chance | 25: main tank holds the spares, off-tank any that breaks free. 10: nobody is spare; a released one is taken again by its own tank within a second |
| 6 | Pull | Main tank shoots an Understudy, he waits a few seconds (`wt25, wt10`) | He joins at once (`boss_razuvious.cpp:362-379`), first Strike at 20 s | Generic | First control starts the fight: that Understudy takes him with barrier and taunt. The second control follows at once |
| 7 | Healing | 1 healer on the active Understudy, 1 on Knife targets (all) | A controlled Understudy is not in anybody's healing list | No healing on it | One healer (discipline or druid) only on the active Understudy. Knife victims go to the top of the normal list |
| 8 | Damage | Everyone on him, no cleave near the Understudies (all) | Understudy damage counts for the kill (`:218-225`) | Same | Keep. No area damage and no chain spells while an Understudy is within 10 yd of him |
| 9 | Where to stand | Two in the ring, raid outside its opening (picture on `wt25`) | Shout 60 yd, Knife 46.5 yd: nothing to dodge | Free | Raid stands still, places below. Melee behind him |
| 10 | Tank cooldowns | None named | Strike every 20 s on the active Understudy | None | None on him. If he gets loose: taunt by the next controller out of turn, and the hit player uses his defensive |
| 11 | Fallback | - | A lone controller has the barrier 20 s of every 30 s | - | One controller alone: taunts in turn, 10 s without a barrier, with every healer on it |
| 12 | Heroism, cooldowns | Silent | No phase to save them for | At the pull | At the pull, once the first taunt has landed |
| 13 | Dispels, interrupts | None | Nothing to dispel or kick | None | None |
| 14 | After a wipe | - | Understudies are summoned again by his reset | Per-bot timers | Turn, controllers and pairs live in the raid state and drop on reset |

## Questions for the user

None. All guides play it the same way, and today's 25-player play cannot start at all.

## Assumptions

1. Both sizes run with two tanks; no third tank.
2. On 25 every roster has a shadow priest and at least one healing priest, so two controllers always exist.
3. The raid loses one healer's work on 25 (the second controller), not more.
4. A real player who controls an Understudy counts as a controller; bots fill the missing place only.
5. The 40-player version stays as it is today: its bots do not control anything.

## Places

Navprobe, map 533. The ring he stands on is flat, floor 267.685, about 30 yd wide round (2770, -3099.4), and opens to the east.

| Who | Where | navprobe |
|---|---|---|
| Both controllers (25) | (2783, -3099.5) | On mesh, 13 yd from the ring's middle, clear sight to all four Understudy places, which are 11.5, 15, 25 and 27 yd away. They run at the raid at the pull; for a far one step to 22 yd |
| Spares and their tank (25) | (2778.5, -3113.7), second (2779, -3085.5) | On mesh, 15 yd from the controllers |
| Ranged and healers | (2795, -3099.5) | On mesh, clear sight to everything above |
| Tanks (10) | At their crystals (2798.4, -3110.2) and (2798.4, -3088.7) | As today |

He is held wherever the active Understudy stands. If he drifts more than 15 yd from the ring's middle, the active one walks back first.

## Numbers a lane may tune

- Cast distance for Mind Control 20 to 23 yd centre to centre; controllers' leash 24 yd (it breaks at 26).
- Start offset between the two controls 10 to 20 s; lead of the barrier before the taunt 0 to 1 s.
- How many healers watch the active Understudy: 1, 2 if it falls under 50% before its turn ends.
