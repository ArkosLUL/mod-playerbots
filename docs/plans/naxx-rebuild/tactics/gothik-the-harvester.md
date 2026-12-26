# Gothik the Harvester: proposed play

Audit: [../audit/gothik-the-harvester.md](../audit/gothik-the-harvester.md). Facts:
[../facts/gothik-the-harvester.md](../facts/gothik-the-harvester.md). Guide tags as in [instructor-razuvious.md](instructor-razuvious.md).
A wall with a gate along y -3360.8 cuts the room: living side south, dead side north. "Model" is a calculation.

**The fight here.** 1.09M health on 10, 3.26M on 25, no berserk. Phase 1 lasts 4:34: 23 waves of living adds, and each one that dies
comes back as a spectral add on the dead side. Phase 2: he teleports between the sides every 20 s until 30%. Model: 40 to 50 s for phase 2.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Sides | Split evenly, or everyone living, "more common" (`wt25, wt10`) | Gate shut at the pull. It opens at 2:00 when one side is empty, else below 30% | All living | **Question 1** |
| 2 | Phase 1 place | Near the three platforms where adds appear (picture on `wt25`) | Adds appear at y -3430, x 2670 / 2692 / 2714 | Hold at (2691.2, -3387.0) | Keep the hold for ranged and healers. Tanks meet the adds 15 yd south of it |
| 3 | Tanks | 2; they take every add but the trainees (`wt25, wt10`) | Trainees hit softly, knights and riders hard | No pick-up rule | 2 on both sizes. Main tank riders, off-tank knights, trainees die untanked |
| 4 | Living knight | Melee keep away (`wt25`) | Shadow Mark within 8 yd exactly; only marked players take the rider's volley (5.7-6.3k on 25) | Melee stand on it | Only its tank within 8 yd. Ranged kill it, melee take riders and trainees |
| 5 | Kill order | Riders as soon as possible, trainees die on their own (`wt25, wt10`) | - | A fixed order by entry | Same order as today: spectral rider, living rider, spectral knight, horse, living knight, spectral trainee, trainee. Pick held until it dies |
| 6 | The gate at 2:00 | One-sided raids "can be overwhelmed later" (`wt25`), no detail | Model: 15 spectral trainees and 4 knights at once on 25, 10 and 2 on 10. Each trainee: 0.7k around it within 20 yd every 2.5 s | Unprepared | Ranged and healers 26 yd from the gate at the hold, tanks at the gate opening from 1:55. Area damage from 2:01 on the pile. Tank defensives at 2:00, one after the other |
| 7 | Death Plague | Dispel, or kill them fast (`wt25, bc25`) | Disease from living trainees | Generic nodes, below raid actions | Cleansing above raid actions, tanks first |
| 8 | Phase 2, where to stand | Each side hits him while he is there; together below 30% (`wt25, bc25`). They describe the shut gate only | He lands at (2705.95, -3412.45) living and (2692.65, -3321.06) dead, clears his threat and waits 2 s | **Held on the living side, half the time idle** | Two standing places at the gate, 15 yd apart, each in range of one landing place. Ranged and healers step across right after each teleport: 2.2 s of walking for 20 s of damage |
| 9 | Phase 2, melee and tank | Taunt after each change of side (`wt25`) | 66 yd between the landing places, through the gate | As above | Melee follow him, Sprint and Intervene allowed. A tank taunts 2 s after each landing: main tank living, off-tank dead side |
| 10 | Shadow Bolt | Needs nothing special (`wt25`) | 1 s cast without a pause, 2.9-3.5k / 4.5-5.5k, can be kicked | Nobody | Two or three kickers in fixed order; each kick also silences his only filler spell |
| 11 | Harvest Soul | Kill him in about a minute (`wt25`) | -10% stats every 15 s, up to 9 | - | Nothing to dodge: speed is the answer |
| 12 | Below 30% | Everyone on him | Teleports end | - | Ranged stay at the place in range, no more steps |
| 13 | Heroism, cooldowns | Damage cooldowns for phase 2 (`wt25, wt10`) | - | Burst held for phase 2 | Heroism as phase 2 starts. Personal cooldowns that are ready again by 4:34 (up to 2 min) also at 2:00 |
| 14 | Leftover adds in phase 2 | Kill them, then him (`bc25`) | They stay | - | Adds first while more than 3 live, then him |
| 15 | After a wipe | - | Gate opens again, waves restart | Per-bot timers | Side, picks and kick order in the raid state, dropped on reset |

## Questions for the user

**1. Should the whole raid stay on the living side in phase 1, or should we split it?**
Today all bots stay on the living side, and it was once noted that splitting the raid is not planned. Every add they kill comes back as
a ghost on the other side of the gate. Nobody is there, so the ghosts wait. After 2 minutes the server notices the empty side, opens the
gate, and about 19 ghosts run at a 25-player raid at the same moment (about 12 in a 10-player raid).

- **A. Everybody on the living side (recommended).** The raid gathers at 2:00 and kills the ghosts with area damage. That minute is the
  hard part of the fight. In return the gate stays open, so in the last phase everybody can follow Gothik and hit him all the time.
  Guides call this the more common way.
- **B. Split the raid before the pull, as the fight was designed.** The ghosts then arrive a few at a time and are killed at once. But the
  gate stays shut until Gothik is at 30% health. He changes sides every 20 seconds, so each half of the raid can hit him only half of
  the time. On 10 players each side also has only one healer. This needs more new code and has never been tried here.

## Assumptions

1. Two tanks on both sizes, two healers on 10, four on 25.
2. No crowd control on trainees: they die faster than a polymorph is cast.
3. Everybody may cross the gate in phase 2 once it is open; the bot reads the gate from the server, not from the clock.
4. The 40-player version: adds found by name, since its entries are 351043 to 351052.

## Places

Navprobe, map 533. "Sight" is with the open gate; with the gate shut the wall blocks both.

| Who | Where | navprobe |
|---|---|---|
| Phase 1 hold, ranged and healers | (2691.2, -3387.0), z 267.68 | Today's place |
| Phase 2, he is on the living side | (2695, -3375) | Floor 267.683, 39.0 yd from his landing place, clear sight to **both** landing places. Spells of 30 yd reach 39 with his size (7.5) and the caster's (1.5) |
| Phase 2, he is on the dead side | (2692.5, -3360), in the gate opening | Floor 267.683, 38.9 yd from his landing place, clear sight to both. Path from the first place 15.2 yd, normal |
| Tanks at 2:00 | In the opening, x 2680 to 2704, y -3365 | Floor 267.68 across the opening |

Whether he stays where he lands is not checked: he casts without a pause at 45 yd, so he should. The first pull shows it.

## Numbers a lane may tune

- Tanks' distance from the hold 12 to 20 yd; time to gather before 2:00, 3 to 8 s.
- Number of adds alive that still come before him in phase 2: 2 to 5.
- Step to the other place 0 to 1.5 s after the teleport. Slot spread at both places 4 yd or less, or a 30 yd spell falls short.
