# Baltharus the Warborn: settled play

The play as the user settled it and lane `b-minibosses` built it. Lasting facts, duties and probes are in
`docs/raids/ruby-sanctum/baltharus-the-warborn.md`. Server facts: `../facts/baltharus-the-warborn.md`. Videos:
`../facts/video-minibosses.md` (`pp`, `hu` 25 heroic; `mt` 25 normal; `su` 25-man clip; `ch` 10-man). Guide tags:
`../rs-rebuild.SOURCES.md`. Floor and sight: `../facts/probes-minibosses.md`, `../facts/probes-tactics.md`. +x is
north, +y is west; a heading of 0° is north, 90° west. Distances run from the boss's centre.

**The fight here.** Heroic equals normal; only 10 against 25 differs. Splits at 50% on 10, at 66% and 33% on 25.
14.5M health on 25: 62-67 s at the damage our own 25-man raids dealt to Festergut, about 90 s at the videos'. No
berserk.

| # | Mechanic | Guides and videos | What our server does | Settled play |
|---|---|---|---|---|
| 1 | Where he is tanked | Tank's back against a root, trunk or rock, boss turned away from the raid (all guides, all videos) | Solid starts right behind the spot, 16.5 yd south-south-east (210°) of his spawn: at 18 yd on that line sight and path end. A bot's knockback stops at the first obstacle (`MotionMaster.cpp:636`) | Holder stands still on (3138.3, 381.0). The boss comes 1.5 yd towards him and faces away from the raid by himself |
| 2 | Cleave, Blade Tempest | A tank cooldown for each Tempest (`choco, wiwar, wowth`; `mt`, `pp`, `su`); everybody else behind or beside him | Tempest at 15 s, then every 24 s: 560% weapon damage over 4 s, 60° cone to 15 yd. He can't turn during it. His own chase stops at 15.5 yd, his melee reaches 16.3 | Holder stands half a yard outside the cone. One button per Tempest if he is inside it all the same, one from 15 Siphoned Might, one under 40% health. Melee on his flank |
| 3 | Threat on him | One tank | Takes taunts, no diminishing returns | Real threat; the holder's tank taunts when the boss leaves him. The other tanks stay under 90% of his threat |
| 4 | Repelling Wave | Only a wall helps the tank; nobody steps out in any video | At each split: 4-5k, 3 s stun, thrown up to 31 yd, everyone within 20 yd. Clears his debuffs | Melee take it and walk back; everyone else stands 28 yd out. No damage stop. HoTs on every tank from 4% above the split |
| 5 | The clone | A second tank waits out of the wave, takes it at once and leads it away (`typeh, tth, kurn, wiwar`); `pp`, `mt`, `su` put both 25-man clones on one tank | Appears 12 yd to his right with his current health; own pool and threat; 4 brands on 10, 10 on 25; dies with him | Next free tank waits on (3125.1, 389.5), taunts it and holds it on (3109.1, 389.5). Clone 2 goes to a third tank if one is free, else to the same tank |
| 6 | Kill target | The original only (all but `ith`) | A killed clone costs up to 66% of extra health on 25 and gains nothing | Always the original, by the instance script. A player's skull wins |
| 7 | Enervating Brand on the raid | Marked player leaves everyone by 12 yd (all guides). On 25 nobody moves (`pp, hu, mt`) | 2 marks per cast on 10, 4 on 25. Each lowers damage and healing of everyone within 12 yd, -2% every 2 s for 10 s | **Decision 7:** three loose groups 28 yd out. A marked ranged player or healer runs to a free place 12.5 yd from everyone and comes back when the mark is gone. Marked melee and tanks stay |
| 8 | Brand on the boss (Siphoned Might) | A cooldown while it is up (`wowhead, wispr`). `su` shows +74% | Each marked player within about 27 yd of him adds up to 10% to his damage | Run places lie 27.5 yd or more from him and every clone; see row 2 for the button |
| 9 | Heroism | Both 25 heroic kills at the pull | - | At the pull, by the generic rule (decision 10) |

## Kept assumptions

1. **The clones are never a target**, on any size: they vanish with him.
2. **Tank at the end of the boss's reach.** Plain positioning on real numbers, no cheat; no guide mentions it.
3. **Nobody holds damage before a split.** The server delays the split until his cast is over anyway.
4. **Packs A and C die before the pull** (`trash.md`).
5. **Tanks:** main tank on him, first assist tank on clone 1. A real player who tanks keeps what he holds. One living
   tank holds everything beside the boss.

## Numbers a polish lane may tune

- Groups at 125° (healers), 75° and 28° (ranged), seven places 3.5 yd apart, 28 yd from his spawn. All five healers of
  a 25-man fit the first one, in heal reach (38 yd) of both tanks.
- Run places: 17, 35 to 44 yd out. Clear of players 12.5 yd, of boss and clones 27.5 yd.
- Clone tank: waits 28 yd south of his spawn, holds 44 yd south.
- Siphoned Might stack for a button: 15. HoT lead before a split: 4%.
