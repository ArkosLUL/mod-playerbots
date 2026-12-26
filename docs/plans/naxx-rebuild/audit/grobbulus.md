# Grobbulus: audit of today's strategy

Server facts: [../facts/grobbulus.md](../facts/grobbulus.md). Script: core `boss_grobbulus.cpp` (`script:`). Code paths are under
`src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Grobbulus.cpp`, `N` = `Action/NaxxActions.h`,
`T` = `NaxxTriggers.cpp`, `D` = `Definition/NaxxDefinition_Grobbulus.cpp`. C is the room centre (3281.23, -3310.38), z 292.6.
"Injection" is Mutating Injection. "Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Injected melee and tanks step away to 18 yd from him (`D:27`, `N:71-84`, `A:27-47`) | **No.** The blast reaches exactly 20 yd centre to centre, and the other melee stand on the same side. 9.5-10.5k on all of them each time | **Change, worst defect** |
| 2 | Injected ranged run to a point 24 yd behind him (`D:28`, `N:28-43`, `A:10-25`) | **No.** With the tank outside, that point lies between him and the raid at C: the blast hits the melee or the ranged | **Change, worst defect** |
| 3 | No bot ever dispels the injection: it is on the engine's never-dispel list (`PlayerbotAI.cpp:86-87`, `:4637-4654`) | True, so it always runs its 10 s. The list is a sound rule: a dispel in the stack blows it up | Keep the list; this fight dispels on its own when the place is right |
| 4 | "Injection removed": ranged and healers go to C, 5 yd (`D:29`, `T:47-55`, `N:63-69`) | The trigger asks "has no injection", so it is on all fight long. That gives the ranged stack at C, by accident | Keep the place, name it for what it does |
| 5 | Main tank walks 8 points on a 35 yd circle round C, clockwise (`N:45-60`, `A:49-57`) | Works | Change the size, see the tactic file |
| 6 | When he walks: on a Poison Cloud cast, else every 15 s by his own clock (`T:57-94`) | The cast is a triggered instant and is never seen, so only the clock runs. It starts at first aggro, not at the first cloud, and nothing resets it after a wipe. He can stand up to 15 s on a fresh cloud | **Change**: walk when the cloud npc (16363) appears |
| 7 | Main tank does not dodge area damage by himself (`D:32`) | Right: he would leave the circle | Keep |
| 8 | Formation move, tank face and set behind are off for all (`D:33-34`) | So nobody turns him outward and melee never step behind him. Slime Spray hits every melee bot in front | **Change**: he faces the wall, melee behind |
| 9 | Clouds: nothing avoids them | The generic dodge skips every area above 15 yd (`MovementActions.cpp:1904-1972`), and the cloud's spell says 30 | **Change** |
| 10 | No redirect rule, burst at the pull | Works, the generic redirect to the main tank is right here | Keep |

## What the script does that no code answers

- **A cloud stays where an injection ends** (`spell_linked_spell` -28169 to 28240), also after a dispel, not after a death. So 12 of these
  come on top of his own every fight (Model). Today they lie in the raid.
- Cloud size, from the core (`SpellAuraEffects.cpp:6224-6229`): 6.5 yd after 15 s, 11 after 30, 15.5 after 45, 20 after 60 s. On 25 a
  second filter cuts it at 2 yd + 0.25 yd a second, 17 yd at the end (`script:206-228`, `237-252`). 2.8-3.2k / 3.7-4.3k a second. Gone
  after 60 s.
- Injection: first at 20 s, then every 6 s + 0.12 s per percent of his health, so 18 s at the start and 7 s at the end
  (`script:173-177`). Random player within 100 yd, never his victim.
- Slime Spray at 10 s, then every 20 s: 42° cone, 45 yd plus 1.5, 6.3-7.7k / 11.9-13.1k, and **one Fallout Slime per player hit**
  (`script:291-299`). Slimes have 75,600 / 189,000 health and a Disease Cloud of 15 yd, exact, about 600 every 2 to 3 s. Nobody has the
  job of tanking or killing them.
- The pull brings every living Stitched Giant within 300 yd (`script:109-120`). Six of them stand in his room. A raid that skips one
  fights it together with him.
- He patrols from the ramp at (3228, -3364) into the room, where he stops 60 s at (3249.9, -3309.4). On the ramp sight breaks.
- Berserk after 12 / 9 minutes. No danger.

## Creature data

15931, 29373, 16290, 29388, 16363, 29379 and the giants 16025, 29371 match the core's original rows (level 80-83). Nothing broken there.
One script is changed: `mod-individual-progression` (`data/sql/world/base/naxx40_spells.sql`, about line 183) gives the 10-player cloud
damage 28241 the 40-player script and drops the core's size filter, so on 10 the cloud ends at 20 yd instead of 17. Small; plan with 20.

## What `naxxramas.md` says that is wrong

It has no section on him.

| Line | Claim | Fact |
|---|---|---|
| 26 | A redirect of adds to the assist tank would be the gain | One slime every 20 s if only the tank is in front. A redirect is not worth a rule |
| 49 | No burst rule needed | Right |
