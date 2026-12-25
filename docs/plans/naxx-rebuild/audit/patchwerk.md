# Patchwerk: audit of today's strategy

Server facts: [../facts/patchwerk.md](../facts/patchwerk.md). Script: core `boss_patchwerk.cpp` (`script:`). Code paths are under
`src/Ai/Raid/Naxx/` as of `400a49a94`. "Soaker" is an off-tank whose job is to take Hateful Strike. "Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | No strategy at all (`Definition/NaxxDefinitions.h:50` says so) | Bots play him with their generic tank, melee and ranged behaviour | **Change**, see below |
| 2 | Commented-out triggers and an action (`NaxxStrategy.cpp:21-32`, `NaxxTriggers.cpp:496-524`, `NaxxTriggers.h:268-288`, `Action/NaxxActions.h:586-589`, `Action/NaxxActions_Patchwerk.cpp`) | Dead text, no tactic in it worth keeping | Drop, the file too |
| 3 | Generic Misdirection and Tricks to the main tank, all fight long | Works, and helps the main tank only. The soakers need the threat more | Change: main tank first, then the lower soaker |
| 4 | Burst cooldowns and Heroism at the pull (no branch in `NaxxMultipliers.cpp:647-735`) | Works | Keep the start, add the tank rule |
| 5 | Generic threat check of damage dealers | Holds them below the **main tank** only | **Change**: melee must stay below the lower soaker |

**Worst defect: nobody keeps the soakers second and third on threat.** Hateful Strike comes every second from 1.5 s on (`script:101,118`).
The script takes his victim, then the next players on the threat list who are in melee reach (`script:156-187`). On 10 the first of them
takes the hit. On 25 it takes two and hits the one with **more current health**. The hit is 20-27k raw on 10 and 79-81k raw on 25,
27-32k after a tank's armor. A melee bot in that list with 22k health is dead. Two things put it there:

- it has more threat than an off-tank, who generates little beside a main tank;
- on 25 the raid has two tanks by default. Then the second place always belongs to a melee bot, and the first strike on the only
  soaker makes the melee bot the healthier one. So the second strike kills it. Model: one dead melee every 2 s.

## What the script does that no code answers

- Every selected unit gets 1,000 threat a second (`script:189-196`), also when it dodges. So soakers who are once in the list stay in it,
  if melee hold their threat for the first 10 to 15 s. That is the time that decides the pull.
- If no second player is in melee reach, the main tank takes the strike himself. Soakers must never step out of his 8.8 yd.
- Frenzy at 5%: +25% damage, +40% speed (`script:131-138`). Model: 10 s on 25. No defensive is kept for it.
- Berserk at 6 minutes, then Slime Bolt on the raid every 3 s. Needs 15.6k damage a second on 10 and 47.1k on 25. We have about 28k and
  80k (estimates), so the berserk is not a danger.
- He patrols a line of 200 yd beside the slime channel (waypoints from (3294.4, -3232.7) to (3102.8, -3145.5), z 294.06). Where he is
  met decides where the raid stands, and the ranged can end up in the slime. No code chooses a place.
- Swing 0.75 s on 10 and 1.2 s on 25 on the main tank. The flag against parry haste is set, he has no cleave and no frontal attack.
- He can be hit from everywhere; the strike can be dodged, parried or blocked, which favours soakers in front or at the side.

## Creature data

16028 and 29324 match the core's original rows (level 83, 4.32M and 13.04M before x1.3). Nothing broken.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 20 | No node on purpose: one tank, no swap, the generic node is right | The generic node sends threat to the main tank only, while the strike chooses by the **second and third** place |
| 48 | A pure race against the berserk | Twice the damage it needs. He is a threat and healing fight |
