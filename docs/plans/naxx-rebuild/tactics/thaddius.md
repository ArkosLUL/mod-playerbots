# Thaddius: proposed play

Audit of today's code: `../audit/thaddius.md`. Server facts: `../facts/thaddius.md`. Guide tags: `tools/guides/sources/naxx.json`
(`wt25`/`wt10` Warcraft Tavern, `wtbc25` wowtbc.gg; `almar` has no text on him). +x is north, +y west; headings in degrees
from +x. "Stack" = +10% damage for each other player of the same charge within 13 yd.

**The fight here.** Two adds, Stalagg and Feugen, who must fall within 5 s of each other; then a jump to Thaddius, who wakes
14 s after the second one. Thaddius 39.5M health on 25, 5.0M on 10; adds 2.7M each on 25, 1.1M each on 10 (195 until the repair of 2026-12-25).
Berserk 6 minutes after he wakes, none before. On 25 that is 110,000 damage a second for the whole raid: the stacks decide it.

| # | Mechanic | Guides | What our server does | Our bots today | Proposed play |
|---|---|---|---|---|---|
| 1 | Pull | Two halves of equal damage, one on each walkway (`wt25`) | Each add notices players at about 23 yd | Both halves wait on the catwalk, 39 and 40 yd from their add | Keep (user's tuned play) |
| 2 | Tanks | Two, one per add; one on Thaddius | Every 20 s (`wt25` says 30 s) both tanks swap platforms, threat included | Each takes the add of the platform he stands on, still, 20 yd from its spawn; coil breaks at 28 yd | Keep. A third tank deals damage |
| 3 | Both adds fall together | Watch the other side, stop damage (`wt25`) | A dead one comes back after 5 s and heals the living one | Damage dealers of the lower add stop from 30% on; hold at 5% | Keep |
| 4 | Static Field, Power Surge | Heal; mitigate the surge | 3.5k to all within 60 yd of Feugen every 3 s; Stalagg hits three times as fast for 10 s of every 19 | Healers heal, no tank button | One tank button per surge while Stalagg is his. Nobody moves |
| 5 | The jump | Easy, but a miss is deadly; Levitate, Slow Fall as help (`wt25`, `wtbc25`) | 14 s from the second death until he wakes, with an empty threat list | All run to one of two edges, jump, walk to his feet | Keep the edges and the jump. Tank first. Whoever has arrived heals and drinks |
| 6 | Redirects | - | New threat list | Hunters and rogues on the tank above 95% | Keep |
| 7 | Where each charge stands | One group on each side of him, the tank alone in front (`wt25`) | 50:50 by chance. Every 5 s each player hits everyone within 13 yd without his charge for 4.5k | Minus on Stalagg's side of him, plus on Feugen's. Ranged camps 32 yd apart, melee camps 16 | Same sides, same melee points. All ranged and healers except hunters stand with the melee of their charge: 16 yd to cross, 2.3 s. Hunters 14 yd out: 28 yd, 4.0 s. The walk avoids 4.5k from every player of the other charge (settled below) |
| 8 | Before the shift lands | Be ready to move | 3 s cast, every 30 s, the first 20 s after he wakes | Nothing: a caster can't leave a cast he began | While he casts it, no bot starts a spell that ends more than 1 s after the shift. Instants go on |
| 9 | A player without a charge (raised, late) | Stay away from the raid until the next shift (`wtbc25`) | Hit by both charges | Stands 8 yd from both camps | Waits on "center ranged", 16 yd from both camps, and still casts or heals from there |
| 10 | Tank and charge | Tank alone (`wt25`) | His charge counts like any other | Tank goes to the camp of his charge | Keep: stacks for his threat, he stays in melee range |
| 11 | Chain Lightning | Heal the five targets | 7-8k, five targets, every 15 s | Nothing | Nothing. Spreading would cost the stacks |
| 12 | Ball Lightning | Always someone in melee range | 20k on the highest threat when nobody is within 12.8 yd | Follows from the tank's place | Tank jumps first; no more needed |
| 13 | Cooldowns, Heroism | Damage cooldowns together with the charge buff (`wt25`) | First stacks 23 to 28 s after he wakes | Free the moment he wakes | Hold until the first shift has settled, 5 s after its cast (settled below) |
| 14 | Interrupts, dispels, soaks | None | None | None | None |
| 15 | Raid cooldowns | - | Raid-wide damage comes in small steps | None | One if three or more players are under 40%; no plan by the clock |
| 16 | After a wipe | - | Charges are removed; adds return | Sides kept for 30 s | Per-instance state, cleared by the reset |

## Settled with the user (2026-12-26)

**Places (row 7):** casters and healers with the melee of their charge, hunters further out. **Cooldowns (row 13):** Heroism and damage cooldowns
after the first charges, once both groups stand together.

**What the first pulls add** ([first-pulls.md](../first-pulls.md#thaddius)): rows 1 to 3 say "keep", but that play fails when the raid does not stand
split already. Each tank owns one add from before the pull, whatever is nearer. Bots go to where their add **is**. If a
tank dies, the other half still gets a holder. The stop for the lower add also stops auto shots, swings and pets. `flee` and its
kin are off in his own phase.

Already done, on the user's yes of 2026-12-25: the two adds of the 10-player version have their original health back.

## Assumptions

- Minus stays on Stalagg's side of him, plus on Feugen's side.
- The adds die on the platforms where they stand; no raid icon decides who goes where, a player's skull still wins.
- 40-player version: same places, entries 351000 to 351002 added to the lookup, nothing else.
- Nobody uses Levitate or Slow Fall: the bots' jump is a fixed arc.

## Places

Floor by navprobe on map 533 (all on the mesh, settled height 302.8-303.2); path from camp to camp is straight, 16.4 yd.
Jumps were not probed, they are today's.

| Who | Place | From him |
|---|---|---|
| Minus: melee, casters, healers | (3508.29, -2920.12), today's melee point | 8.5 yd at 131° |
| Plus: melee, casters, healers | (3519.74, -2931.69), today's melee point | 7.8 yd at 319° |
| Minus, hunters | (3504.47, -2916.15); 5.5 yd from their camp, so they share its stack | 14 yd |
| Plus, hunters | (3524.24, -2935.92); 6.2 yd from their camp | 14 yd |
| No charge | (3504.68, -2936.68), today's center ranged | 13.7 yd |

The platform ends about 9 yd north-west of him (headings 22° to 68° fall into the pit), so no camp may turn that way. Casters
inside 13.5 yd of him set off the generic "enemy too close" row (`RangeTriggers.cpp:14-18`): it must be off here.

## Numbers a lane may tune

Camp points ±2 yd (never under 13.5 yd between the two camps); hunters 13.5 to 15 yd; the 1 s of row 8; the 5 s of row 13; the
30%, 5% and 8% of the add balance only with pulls that show a revival.
