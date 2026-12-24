# General Zarithrian: settled play

The play as the user settled it and lane `b-minibosses` built it. Lasting facts, duties and probes are in
`docs/raids/ruby-sanctum/general-zarithrian.md`. Server facts: `../facts/general-zarithrian.md`. Videos:
`../facts/video-minibosses.md` (`pp`/`pq`, `hu` 25 heroic; `mt` 25 normal; `su` 25-man clip; `ch` 10-man). Guide tags:
`../rs-rebuild.SOURCES.md`. Floor and sight: `../facts/probes-minibosses.md`, `../facts/probes-tactics.md`. +x is
north, +y is west.

**The fight here.** Heroic equals normal; 4 adds per wave on 25-man, 2 on 10. Health 18.3M on 25, 5.4M on 10. With the
adds killed he dies in about 105-115 s at the damage our own raids dealt to Festergut. No berserk.

**Places.** Spawn (3049.7, 528.1). Middle of the platform C (3010, 531), 40 yd south of it. The adds stop at E (3003.8,
501.3) and W (3015.0, 561.8), 62 yd apart. The platform ends at x 2996. Three ways in: the north opening, which the
Flame Walls shut 7 yd north of him, and the lanes the adds use, east past Elite pair G, west past pair H.

| # | Mechanic | Guides and videos | What our server does | Settled play |
|---|---|---|---|---|
| 1 | Getting in, the pull | `mt` kills the east pair and walks in through its lane. `pp` walks in from the north and wakes him | He attacks at 23 yd in sight; nobody gets past him in the north opening. The walls shut at that moment. The east lane stays 52 yd from him | In through a lane whose pair is dead, then the tank pulls from C. See "The way in and the pull" |
| 2 | Where he is held | At his spawn, tank north of him, raid south (`pq, hu, mt, su`); or dragged to the far side (`choco, tth`; `ch`) | Only his victim is hit, his facing doesn't matter. He resets 8.7 yd north of his spawn; near C that edge is 44 yd away | **Decision 5:** in the middle. Holder on (3000, 531), so he stands at (3014, 530) |
| 3 | Cleave Armor | Swap at 2 (`kurn`), 2-3, 3 or 4, or one paladin clears himself (`wt, subtle`; `pq`, `mt`) | 9 s, then every 15 s: -20% armor per stack, 30 s. Can't be avoided | **Decision 6:** swap at 2 stacks, so at 24, 54, 84 s. Nobody takes him with more stacks than the holder has |
| 4 | Holding him and the swap taunt | - | Takes taunts, no diminishing returns; a Roar can drop the tank down the threat list | The clean tank taunts right after the cast that brings the holder to 2. Off duty he stays under 90% of the holder's threat |
| 5 | Intimidating Roar | Tremor Totem, Fear Ward on the tanks (nearly all) | 14 s, then every 30 s: everyone in sight within 100 yd, 4 s, ends on damage. While his tank is feared he turns on anyone who isn't | The **current holder** comes first: one priest's Fear Ward, Tremor Totem from a shaman of his group, a warrior's own Berserker Rage |
| 6 | Picking the adds up | The tank who isn't on him; a third tank on 25 (`wiwar, typeh, ith`) | They land 28.5 s after the pull and every 40 s, the second pair of 25-man 2 s later | The free tank waits on C, 30 yd from both ends, and taunts them; hunters and rogues send him threat while one is loose. With three tanks two share them |
| 7 | What to do with the adds | All kill them / ranged kill them / cleave them on him / hold and ignore | 741k health each on 25, 202k on 10. Immune to interrupt, silence, stun, slow and grip | **Decision 5:** everyone kills them on him, ranged from the landing, melee once one is within 20 yd of him. At 10% or less he alone is the target. A player's skull wins |
| 8 | Lava Gout | Kick it (all) | Can't be kicked: about 2.2k a second per add on its target | The add tank takes it |
| 9 | Blast Nova | Interrupt or stun it | Can't be stopped: 7-8k within 20 yd, first 20-30 s after an add engages | Adds die before it. Ranged and healers stand north of him, 23-28 yd out |
| 10 | Tank cooldowns | An external cooldown (`choco`) | - | A button when the swap is 1.5 s late, when a Roar catches the holder unwarded, and under 40% health |

## Where the videos' play fails here

- **Four adds per wave on 25.** The 25-man kills had two. Held and ignored, ours put about 9k a second on the add tank
  from 29 s, 18k from 69 s and 26k from 109 s, before resistances.
- **No interrupt works on them.**
- **x1.3 health** brings the third wave (109 s) into any fight that also kills the adds. A Roar runs from 104 to about
  109.5 s, over that landing.
- **Walking past him** to the south side, as `pp` tries, starts the fight here too.

## The way in and the pull

**Shut walls stop a bot's sight, spells, charges and fear runs, but not its walking**: a walk follows the offline mesh,
which has no doors in it. A real player's client should treat them as solid; not seen in game.

1. Kill the east Elite pair G, walk through its lane, gather round (3010, 505), 46 yd from him.
2. A tank ordered on him walks to C and taunts him from there; the other bots wait for that.

With a real player leading, he chooses the way and the moment. Bots keep 28 yd off him before the pull: one whose path to
its leader comes nearer takes an open lane, or waits while both pairs live. When a real player comes within 60 yd of him
on the north side, one bot tells the raid once to use the east lane. If he is pulled from the north all the same, the
bots walk in through the shut walls and fight as usual; most likely he resets.

A test run drops the raid at (3010, 505, 89.2), inside, with Baltharus and Saviana done.

## Kept assumptions

1. **His facing is free.**
2. **No Heroism here** (decision 10).
3. **The holder gets the first answer to the Roar, before healers.**
4. **Hand of Protection isn't used to clear stacks**: the tank couldn't attack for its 6-10 s and loses the boss.
5. **Pair G dies first**; the west lane past pair H does as well.
6. **With one living tank** he holds the boss and takes only adds that come within 20 yd of him. A paladin in that place
   clears himself at 4 stacks: taunt, Divine Shield, shield off within the taunt's 3 s.
7. **A bot left outside walks in through the shut walls** (decision 10).

## Built otherwise than the table said

- **No tank button at each swap.** The table wanted one at the last cast before it. With swaps on time the holder never
  goes past 2 stacks, so the buttons are kept for a late swap and an unwarded Roar.
- **Two side places** at (3018.5, 509) and (3018.5, 551) for priests and shamans, 21 yd from him: from the places north
  of him the holder is out of Tremor Totem's 30 yd.

## Numbers a polish lane may tune

- Swap at 2 stacks, 3 at most.
- The holder's place within 5 yd, never south of x 2997. The free tank's place within 5 yd of C.
- Fourteen places, two bots on each at most.
- Ignore the adds once he is at 10%.
- Keep-off distance 28 yd, notice at 60 yd.
