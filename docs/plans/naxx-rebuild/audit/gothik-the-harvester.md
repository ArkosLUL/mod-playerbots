# Gothik the Harvester: audit of today's strategy

Server facts: [../facts/gothik-the-harvester.md](../facts/gothik-the-harvester.md). Script: core `boss_gothik.cpp` (`script:`). Code
paths are under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Gothik.cpp`, `H` = `NaxxBossHelper.h`,
`M` = `NaxxMultipliers.cpp`, `T` = `NaxxTriggers.cpp`. The gate wall runs along y -3360.8. South of it is the living side.
"Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Anyone north of the gate walks back to (2691.2, -3387.0) (`T:491-494`, `A:11-59`, RAID+4) | Works in phase 1. Bot paths ignore closed doors, so before 2:00 it also walks a bot through the shut gate | Change: phase 1 only |
| 2 | The same rule in phase 2, although the gate is open after 2:00 | He spends 20 of every 40 s on the dead side (`script:428-444`). The whole raid waits on the living side each time | **Change, worst defect** |
| 3 | He may be hit only from his own side (`H:1484`) | Follows row 2: with the gate open his Shadow Bolts and Harvest Soul still hit everybody, and nobody hits back for half of phase 2 | **Change** |
| 4 | Add order: spectral rider 70, living rider 60, spectral knight 50, horse 40, living knight 30, spectral trainee 20, trainee 10 (`H:1486-1509`) | Works | Keep the order, see the notes on lines 257-258 below |
| 5 | A tie goes to the nearest add, asked again every tick (`H:1514-1546`) | Three trainees run past each other, so the pick flips. A caster that changes its target mid cast loses the cast | Change: hold the pick while it lives, ties by guid |
| 6 | Everybody gets an add as target, healers too (`A:11-59`) | Healers walk to it | Change: no target for healers |
| 7 | Tanks share the damage order | Nobody picks up knights and riders on purpose. Living adds pick a random player on their side (`script:233-271`) | Change: tanks take loose knights and riders first |
| 8 | Adds found through `possible targets no los`, sides by coordinates | Works, and it also sees adds behind the shut gate, which the side test then drops | Keep |
| 9 | Lookups by entry: 16124-16127, 16148-16150, boss fallback 16060 (`H:1486`) | 25-player adds keep the base entry, so they are found. **40 players: adds are 351043-351052 and nothing is found**, silently | Change: names, or both sets of entries |
| 10 | Multiplier: generic target picks off (`M:529-561`) | Works | Replace by `OwnTargeting` |
| 11 | Burst held to phase 2 (`M:730-733`) | Works | Keep |
| 12 | Phase 2 read from his `DISABLE_MOVE` flag (`H:1439-1484`) | Works: set at the engage (`script:217-231`), removed at phase 2 (`script:463-478`) | Keep |
| 13 | No redirect (`M:612-621`) | Right in phase 1. In phase 2 every teleport clears his threat list (`script:428-444`) | Keep off |

## What the script does that no code answers

- Shadow Bolt 29317 / 56405: 1 s cast, again and again, 45 yd, 2.9-3.5k on 10 and 4.5-5.5k on 25. It can be interrupted and nobody
  does. Shutting the school stops him for the length of the kick, because he has nothing else to cast.
- Harvest Soul: -10% to all stats for 60 s, first after 5-15 s, then every 15 s, 100 yd, through walls. It stacks to 9, so a slow
  phase 2 gets harder: every 20 s the raid stands idle costs more than one stack.
- He is passive for 2 s after each teleport and has no threat list: the first damage takes him. No tank taunt is timed on it.
- Teleports end and the gate opens below 30% (`script:449-457`). Nothing depends on it.
- At 2:00 the gate opens if one side has no player (`script:481-499`), and every waiting spectral add attacks at once. Model: 15 trainees
  and 4 knights on 25, 10 and 2 on 10. No gathering place, no rule for area damage, no tank ready.
- Spectral trainees: Arcane Explosion every 2.5 s, 20 yd exactly centre to centre, 665-735 each on 25. 15 of them make about 4k a second
  on anybody near all of them. That is the danger of 2:00.
- Living knights: Shadow Mark on everyone within 8 yd (exact) every 5-7 s for 15 s. Living riders' Shadow Bolt Volley hits only marked
  players (`script:769-772`), 5.7-6.3k on 25. So the answer to the volley is: nobody but the tank within 8 yd of a knight.
- Death Plague (living trainees): a disease, can be dispelled. Only the generic class nodes do it.
- Trainees can be polymorphed, shackled (the spectral ones) or slowed. Not needed at our damage.
- He evades when he leaves x 2618-2767, y -3435 to -3285 (`script:197-205`); a tank who drags him far loses the fight.

## Creature data

The boss, all seven adds and their 25-player versions match the core's original rows (level 80-83). Nothing broken.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 245 | 24 waves, phase 2 after about 4:45 | 23 waves, phase 2 at 274 s, 4:34 (`script:119-145`) |
| 257 | Spectral rider: Unholy Frenzy "snowball" | It frenzies only itself (`script:642`). Its danger is Drain Life and Unholy Aura 55606 / 55608, 350 / 500 every 2 s in 45 yd, which the living rider carries too (`creature_template_addon`) |
| 258 | Living rider: Shadow Bolt Volley is the biggest raid damage of phase 1 | It hits only players with Shadow Mark. Same sentence in the helper's comment |
| 244 | Flag set on the pull | Right |
| 250-253 | The gate opens at 2:00 with a one-sided raid | Right, and the reason why phase 2 needs no side rule at all: the gate stays open |
| 276-277 | Splitting the raid is out of scope | It was never tried. It is question 1 of the tactic sheet |
