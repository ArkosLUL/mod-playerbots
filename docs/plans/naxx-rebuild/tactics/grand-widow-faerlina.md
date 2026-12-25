# Grand Widow Faerlina: proposed play

Audit: [../audit/grand-widow-faerlina.md](../audit/grand-widow-faerlina.md). Facts:
[../facts/grand-widow-faerlina.md](../facts/grand-widow-faerlina.md). Guide tags as in [anub-rekhan.md](anub-rekhan.md). The raised
round floor she stands on is at z 261.0; two steps at y -3636 lead down to the entrance side at z 259.1.

**The fight here.** 2.90M health on 10, 8.79M on 25, no berserk. One phase with four worshippers (25: two followers too). Frenzy after
60 to 80 s kills the tank unless a worshipper's Widow's Embrace puts it off for a minute. Estimated kill: 100-130 s, so two Embraces.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Where she is tanked | Edge of the round floor (`wt25, wt10`) | Spawn (3353.25, -3620.1), worshippers 3 to 9 yd from her | Wherever the tank stands | At her spawn. Main tank north of her, so she faces the wall; melee south of her |
| 2 | Tanks | 3 on 25 (her, worshippers, followers), 2 on 10 (`wt25, bc10`) | Fireball and melee from each worshipper | One assist tank with one job in Frenzy | Same numbers. With two tanks on 25, the off tank takes worshippers, the main tank everything else. No swap |
| 3 | Worshippers' place | Away from her and from area damage (all) | Embrace reaches 15 yd (10) and 17.5 yd (25), centre to centre | Nobody holds them | Off tank 10.5 yd west of her: inside the Embrace, outside cleaves. Nobody ever has to walk |
| 4 | Followers (25) | On her, killed by cleave, casters 30 yd off (`wt25`) | Silence 10 yd, charge at a random player, 419k health | Random targets | Third tank holds them at her side; melee kill them first, then her. Ranged and healers 20+ yd away |
| 5 | Protect the worshippers | Nobody damages them (all) | 84k (10, repaired data) / 210k (25) health | Area damage and `dps assist` hit them | No target and no splash on them, except row 6 on 10. Splash hold by the spell's own radius |
| 6 | Frenzy, 10 players | Kill one worshipper beside her (`wt10, bc10`) | Any worshipper death within 15 yd gives the Embrace. Early use costs nothing: always 60 s | Assist tank alone, after Frenzy | Every 50 s all damage dealers kill the lowest-guid worshipper (3 to 4 s). First at 45 s. Late: kill it at once |
| 7 | Frenzy, 25 players | Priest mind controls one and uses its Embrace on her (`wt25, bc25`) | Works: 3 s cast, 20 yd. **A dead worshipper does nothing.** After Frenzy the Embrace no longer removes it (core defect) | Nothing ever fires | Shadow priest starts Mind Control 48 s after the pull and after each Embrace, casts it the moment he has control. Next priest if he is dead, silenced or resisted |
| 8 | Frenzy gets through | - | 25: 28k a hit every 1.1 s, for good | Tranquilizing Shot (can't work) | Tank buttons one after the other, Hand of Sacrifice, Pain Suppression, Heroism if not used. See question 1 |
| 9 | Poison Bolt Volley | Dispel, Cleansing Totem in the groups (all) | **Whole raid**, every 7 to 15 s, 12k per player undispelled on 25 | Class nodes, below every raid action | Cleansing Totem down all fight near the ranged; paladins and druids cure above the raid actions, tank first, then lowest health |
| 10 | Rain of Fire | Walk out (all) | Hits up to 11.5 yd from its centre (a random player's place), 6 s, 3.0-3.4k per 2 s on 25 | `avoid aoe` | Shared dodge, shortest way out that keeps the bot's reach. The two tanks at her side step only if the circle covers them for 2 more ticks |
| 11 | Ranged and healers | Spread a little (`wt25`) | Only Rain asks for space | Free | Loose group on the entrance side, 20 to 25 yd from her, 4 yd apart |
| 12 | Target order | Followers by cleave, then her; worshippers never (`wt25`) | - | Generic | Player's skull, then followers (25), then her |
| 13 | Interrupts, stuns | None | Fireball is weak; worshippers can be kicked | None | None. Never crowd control a worshipper: the priest needs it |
| 14 | Heroism, cooldowns | Silent | Short fight, no berserk | At the pull | At the pull: a kill before the third Embrace saves the most |
| 15 | After a wipe | - | Adds respawn with her | No state | Embrace clock in the raid state, dropped on reset. A charmed worshipper ends the priest's duty by itself |

## Questions for the user

**1. May I fix a bug in the core's Faerlina script?** On 25 players, Widow's Embrace should end her Frenzy. The script removes the
10-player version of the Frenzy buff, so on 25 players nothing happens. For the same reason the Embrace does not stop her poison volleys on 25 players.

- **A. Fix it in your core branch (recommended).** It is a change of three lines. If a priest is late, the sacrifice still saves the tank, and each
  Embrace also stops the poison volleys for 30 seconds.
- **B. Leave it.** The bots only use the Embrace before the Frenzy. That works too, but one missed Mind Control then costs the tank.

Not asked here: on 10 players the worshippers (entry 16506) have 40 health instead of 83,888. Question 3 of `thaddius.md` asks
whether to repair such adds. Rows 5 and 6 need the repair. Without it, one splash kills all four at the pull and row 8 is the fight.

## Assumptions

1. The Embrace is used **before** the Frenzy on both sizes, on a clock. The guides use it after; here early use loses nothing.
2. The 25-player raid brings at least one priest, better two. Without one, row 8 is all there is.
3. Worshippers that are left over at the end stay alive.

## Places (all z settled by navprobe, `--nav 0x09`)

| Who | Where | Checked |
|---|---|---|
| Main tank | (3353.25, -3612.5) z 261.0 | 3x3 grid on mesh, sight from ranged and healers clear |
| Off tank with worshippers | (3343, -3618) z 261.0, 10.5 yd from her spawn | 3x3 grid on mesh; sight from the priest, ranged and healers clear at (3339.5, -3618), 3.5 yd west |
| Priest for Mind Control | (3344, -3634) z 260.5, on the step, 16 yd from the worshippers | On mesh, sight clear to tank, her and worshippers |
| Healers | (3347, -3640) z 259.1 | On mesh, sight clear to all three |
| Ranged | (3352, -3643) z 259.1, 23 yd from her | On mesh, sight clear, path 28 yd to the worshippers |

## Numbers a lane may tune

- Embrace clock 48 s (25) and 45 to 50 s (10); worshipper distance 9 to 13 yd; ranged 20 to 25 yd; spread 4 yd.
