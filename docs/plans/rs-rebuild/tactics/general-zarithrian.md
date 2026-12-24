# General Zarithrian: tactics

For the interview and the boss lane. Server facts and the audit are in `../facts/general-zarithrian.md`, videos in
`../facts/video-minibosses.md` (keys `pp`/`pq`, `hu`: 25 heroic; `mt`: 25 normal; `su`: 25-man clip; `ch`: 10-man), guide
tags in `../rs-rebuild.SOURCES.md`, floor and sight in `../facts/probes-minibosses.md` and `../facts/probes-tactics.md`. +x is north, +y is west. Cheats are
named by their trace key.

**The fight here.** Heroic equals normal; 25-man has 4 adds per wave, 10-man 2. Health 18.3M on 25, 5.4M on 10. At the damage our own
raids dealt to Festergut (215-235k a second on 25, 59k on 10 heroic; `docs/raids/icecrown-citadel/festergut.md`) he dies in 78-91 s
if nobody hits the adds, in about 105-115 s if all are killed. At the videos' damage 115 s. No berserk.

**Places.** Spawn (3049.7, 528.1). Centre of the platform C (3010, 531), 40 yd south of it. The adds stop at E (3003.8, 501.3) and
W (3015.0, 561.8), east and west of C, 62 yd apart. The platform ends at x 2996. It has three ways in: the opening in the north, which the
Flame Walls shut 7 yd north of him, and the lanes the adds use, from the east past the Elite pair G and from the west past pair H.

## Tactic table

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 1 | Getting in, the pull | `mt` kills the east Elite pair and walks in through its lane, far from him (`mt-0432-sheet-pathmap` 5:53-6:20, `mt-0558`). `pp` walks in from the north and wakes him (`pp-0447`) | Nothing | He attacks at 23 yd in sight. The north opening is 34 yd wide with him in the middle, so nobody gets past more than 18 yd from him. The walls shut at that moment. The east lane stays 52 yd away from him | **In through the east lane**, gather at (3010, 505), 46 yd from him, then the tank pulls from C. See "The way in and the pull" |
| 2 | Where he is held | At his spawn, tank north of him against the walls, raid south (`pq, hu, mt, su`); or dragged to the far side with the raid where he stood (`choco, tth`; `ch`) | At his spawn, tanks on the same point | Only his victim is hit, no cone: his facing doesn't matter. He resets 8.7 yd north of his spawn; near C that edge is 44 yd away | **Question 1** |
| 3 | Cleave Armor | Swap at 2 (`kurn`), 2-3, 3 or 4, or one paladin clears himself with Divine Shield (`wt, subtle`; `pq`, `mt`) | Swap at 5 stacks, at no armor left; a tank with 5 stacks may do nothing at all for 30 s | At 9 s, then every 15 s: -20% armor per stack, 30 s. Can't be dodged, blocked or missed | **Question 2** |
| 4 | Holding him and the swap taunt | - | `zar.threat`, `zar.taunt` | Takes taunts, no diminishing returns; a Roar can drop the tank down the threat list | Real taunts: the free tank taunts right after the cast that brings the holder to the limit. The tank who gave him up doesn't hit him until the next swap, unless he is far below on threat. **Both go** |
| 5 | Intimidating Roar | Tremor Totem, Fear Ward on the tanks (nearly all). In `mt` a feared tank cost a druid, a warded one nothing | Nothing in this fight; the priests' own rule wards the main tank even when the other one holds him | At 14 s, then every 30 s: everyone in sight within 100 yd, 4 s, ends on damage. While his tank is feared he turns on anyone who isn't | `RaidAntiFear` with the **current holder** as first target: Fear Ward from one priest per Roar, Tremor Totem from the shaman in his group, a warrior holder's own Berserker Rage. Nobody else breaks it early while the holder has none of them |
| 6 | Picking the adds up | The tank who isn't on him (`wowhead, tth, choco`); a third tank on 25 (`wiwar, typeh, ith`) | The other tank taunts every add in sight, with `zar.threat` and `zar.taunt` | They land 28.5 s after the pull and every 40 s, the second pair of 25-man 2 s later. They go for whoever tops their list, often a healer | The free tank stands at C, 30 yd from both ends, before they land, and takes them with real taunts; Misdirection and Tricks go on him. With three tanks the third takes the second pair |
| 7 | What to do with the adds | All kill them / ranged kill them / cleave them on him / hold and ignore | `rti` skull, only once an add stands within 20 yd of him | 741k health each on 25, 202k on 10. Immune to interrupt, silence, stun, slow and grip | **Question 1**. Direct targeting, a player's skull wins |
| 8 | Lava Gout | Kick it (all) | - | Can't be kicked: 10-11k (25) on the add's target, about 2.2k a second per add | Only the tanks take it; healers count the add tank as a tank |
| 9 | Blast Nova | Interrupt or stun it | - | Can't be stopped: 2.5 s cast, 7-8k within 20 yd, first 20-30 s after an add engages | Adds die before it, or it hits only the players at the boss. Ranged and healers stay more than 20 yd from the adds |
| 10 | Tank cooldowns | An external cooldown on the tank (`choco`); `mt`'s tank took 20.9K in one hit at three stacks | None | - | One cooldown at the last cast before a swap, `NextTankDefensive(physicalOnly)`; another when a Roar catches the holder unwarded |

## Where the videos' play fails here

- **Four adds per wave on 25.** The 25-man kills had two. Held and ignored, ours put about 9k a second on the add tank from 29 s,
  18k from 69 s and 26k from 109 s, before resistances, and 4, 8, then 12 Novas every 25 s.
- **No interrupt works on them**, so the kick that every guide wants on Lava Gout, and that `pq` shows, does nothing here.
- **x1.3 health** brings the third wave (109 s) into any fight that also kills the adds, or that has less damage than ours at Festergut.
  A Roar runs from 104 to about 109.5 s, over that landing.
- **The reset edge** doesn't rule out the tank's place north of him: to pull him over it the tank would have to stand 23 yd north of
  the spawn, and the shut walls stand 7 yd north of it. It does punish a pull from outside: he stops 14 yd from a puller who
  stands at his 23 yd aggro range, which is exactly on the edge (x 3058.4).
- **Walking past him** to the south side, as `pp` tries, starts the fight here too.

## The way in and the pull

**What the core does.** His aggro range is 20 yd plus 3 for his level, 23 yd from centre to centre, and he needs to see the player
(`Creature.cpp:3371-3413`, `:1950-1957`; detection range 20 in his template; `Rate.Creature.Aggro` 1, no override in the files, the live value not read).
The walls shut in the same moment (`ScriptedCreature.cpp:702`). **Shut walls stop a bot's sight, spells, charges and fear runs, but not its walking**:
a walk follows the offline mesh, which has no doors in it, and no step of it tests sight (`MovementActions.cpp:655-700`). A real player's
client should treat them as solid, since they have a collision model; not seen in game.

**The way in, the same for everyone.**

1. Pack A is dead since Baltharus. Kill the east Elite pair G at (3031.7, 448.9) and (3047.0, 464.3).
2. Walk on through the lane: (3045.7, 456.8), (3025.9, 478.1), (3003.8, 501.3), then gather round (3010, 505), 46 yd from him. The way from the centre to the pair stays 39 yd or more from him, the lane 52.
3. When all are there, the holder walks to C (3010, 531) and taunts or shoots him from there: 40 yd, and a 30 yd taunt reaches 43 yd on him. He
   comes to the holder at (3000, 531). The others take their places north of him, 22 to 48 yd away.

**With a real player leading.** He chooses the way and the moment; a bot tank does step 3 only on his attack order. Two rules help him:

- **Bots keep off:** before the pull no bot goes nearer than 28 yd to him. A bot whose way to its leader would lead through the north opening, for example one who
  was revived late, takes the lane instead. The plain follow order takes the shortest path, 99 yd from the centre past him instead of 150 to 170 yd round, and would pull him.
- **A bot tells the player once,** when the raid comes within about 60 yd of him from the north: the walls shut at the pull, go in by the
  east lane.

If the player pulls from the north all the same, he stands outside the shut walls, and the boss, who runs to him, stops on his reset edge. The bots
walk in to the boss and fight as usual; most likely he resets, the walls open and the raid can start again.

**Without a real player** (test runs): the row drops the raid at (3010, 505, 89.2), inside, with Baltharus and Saviana set to done, and starts him on the main tank.
That point is also where a wiped raid is revived, so every further pull starts inside too. The Elites can stay: the nearest stands 55 yd away.

## Questions

### Q1. Where do we fight him, and what happens to his adds?

Every 40 s, first about 29 s after the pull, adds run onto the platform and stop at its east and west ends: 4 on 25-man, 2 on 10-man. They
shoot fire at one player and, 20 to 30 s later, start an explosion that hits everyone within 20 yd. No interrupt, stun or
slow works on them here. They stop 48-53 yd from where Zarithrian stands at the pull, but only 30 yd from the middle of the platform.

- **A (recommended): fight in the middle and kill each wave on top of him.** The tank pulls him 35 yd south to the middle. The raid stays
  on the north side. The free tank stands beside him, taunts the adds as they land, and they run into the melee. Everyone kills them there, one
  after the other, while splash damage also hits him. A wave takes the whole raid 13-19 s on 25-man and about 7 s on 10-man, so it dies before
  its first explosion. When he is nearly dead, the raid ignores the new wave and finishes him. It works with any two tanks, and a weaker
  raid is never buried in adds. It makes the fight about 25 s longer on 25-man.
- **B: fight at his spawn and ignore the adds, as three of the four 25-man videos do.** One tank keeps him at his spawn with his back to the walls,
  which stand 7 yd north of it.
  The other holds all adds 25 yd or more away from everyone, and nobody hits them. It is the fastest kill (about 80-90 s with our raids' best
  damage). But the add tank carries eight adds here where the videos had four. If he dies, they kill healers, as in the
  25 normal video. If the fight passes 109 s, there are twelve. It also needs one tank to keep the boss
  all fight, so a paladin (question 2, B).
- **C: fight in the middle, hold the adds 20 yd away from him, and only ranged kill them.** The melee never get hit by an explosion and stay on him.
  The ranged need about 25 s per wave on 25-man, so the add tank takes about one round of explosions, and there is no splash damage.

May lanes tune the health below which a new wave is ignored (first value: 10%)? Recommended: yes.

### Q2. Cleave Armor: two tanks take turns, or one paladin all fight?

Every 15 s Zarithrian takes 20% of his tank's armor, for 30 s each time. Nothing avoids it. With one tank the armor is gone
after five casts, at 69 s. On our server Divine Shield removes all stacks at once, as in two of the videos. The shield also makes him
leave the paladin, unless the paladin taunts him in the same moment and ends the shield within 3 s.

- **A (recommended): swap after 2 stacks.** Swaps come at 24, 54 and 84 s. The old tank's stacks are gone exactly when he is needed again.
  Each time, the tank who comes free has about 5 s until the next wave lands (29, 69 and 109 s), so he is the one who picks it up.
  It works for every tank class, and the holder never loses more than 40% of his armor.
- **B: one paladin holds him all fight** and uses Divine Shield, taunt, and shield off at 4 stacks (54 s); that lasts until 114 s.
  The other tank does nothing but adds, as in the 25-man kills. He tanks at -80% armor for a moment, the shield works once, and one of our
  three test raids has no paladin among its first two tanks, so that raid needs A anyway.
- **C: swap after 3 stacks.** Fewer swaps (39 and 84 s), but -60% armor, and the first swap falls 10 s after a wave lands, while the
  free tank is still busy with it.

Whatever the answer, a paladin tank whose partner is dead uses B's shield trick.

## Assumptions

1. **His facing is free.** The guides turn him from the raid; here only his victim is hit.
2. **No Heroism here.** Halion comes next, and a raid that had it can't get it again for 10 min. No video shows one here.
3. **The holder gets the first answer to the Roar, before healers.** While he is feared, everyone who isn't is a target.
4. **Hand of Protection isn't used to clear stacks.** It would work on a tank of any class, but he can't attack for
   its 6-10 s, loses the boss, and can't get another one for 2 min. The swap does the same for free.
5. **The raid goes in by the east lane, so Elite pair G dies first** (`trash.md`, assumption 4). The west lane past pair H would do as well; the
   east one is the one seen on video, and pack A beside it is dead by then.
6. **With one living tank** he holds the boss, the adds are killed by everyone, and he takes them only if they reach the melee.
7. **A bot left outside walks in through the shut walls.** A real player couldn't. No proposed pull relies on it; it only happens when
   a player pulls too early. The strict alternative: it stays out for that pull.

## Numbers a boss lane may tune

- Swap at 2 stacks, 3 at most `(lane may tune)`
- The holder's place in Q1 A and C: (3000, 531), so the boss stands near (3014, 530) `(lane may tune)` within 5 yd, never south of x 2997
- Gathering place (3010, 505); bots keep 28 yd off him before the pull `(lane may tune)`
- The free tank's place: C (3010, 531) `(lane may tune)` within 5 yd
- Ranged and healers 23-28 yd north of the boss, spread from north-east to north-west `(lane may tune)`
- Ignore a new wave once he is below 10% `(lane may tune)`
- B only: shield at 4 stacks `(lane may tune)`

## What the probes showed

All of it is in `../facts/probes-tactics.md`.

- **Holder's place:** (3000, 531) has floor, a full path from his spawn (50 yd) and sight to the boss, E and W. The platform ends 4 yd further south, at x 2996.
- **Raid places:** all 14 places 23 and 28 yd round (3014, 530) have floor and see the boss, the holder, E and W.
- **The way past him:** floor only from y 512 to 546 at his x, so 18 yd from him at best.
- **The shut walls:** they block sight from x 3057 on, 7 yd north of his spawn.
- **Gathering places:** (3010, 505) and (3010, 557) have floor and see his spawn.

- **The shut walls close both lanes too:** east (3045.7, 456.8) > (3025.9, 478.1) > (3003.8, 501.3) is blocked on both legs, west (3059.2, 610.7) >
  (3034.5, 583.2) on its first; with the walls open all are clear. A real player who comes late stays outside.
