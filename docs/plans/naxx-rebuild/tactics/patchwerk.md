# Patchwerk: proposed play

Audit: [../audit/patchwerk.md](../audit/patchwerk.md). Facts: [../facts/patchwerk.md](../facts/patchwerk.md). Guide tags as in
[instructor-razuvious.md](instructor-razuvious.md). A soaker is an off-tank whose job is to take Hateful Strike. "Model" is a
calculation, not a measured pull.

**The fight here.** 5.62M health on 10, 16.95M on 25, berserk at 6 min. One phase, nobody moves. Hateful Strike every second on the
second or third player on threat, 27-32k after a tank's armor on 25. Frenzy below 5%. Model: dead after 3:10 to 3:30.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Tanks | 25: 3, one on him and two soakers. 10: 2, one soaker (all) | 25: of two candidates the healthier one is hit. 10: always the first candidate | 2 on both sizes, off-tank as damage dealer | 3 on 25, 2 on 10. No swap. The third tank takes a damage dealer's place |
| 2 | Who tanks | The least geared tank holds him (`wt25, wt10`) | Strikes hit far harder than his swings | Main tank | Main tank holds him: his role is fixed by the group and every threat tool knows it |
| 3 | Soakers on threat | 2nd and 3rd at all times (all) | Threat list in melee reach; 1,000 extra threat a second for each candidate | No rule | Both soakers use their threat buttons from the first second. Taunts are never pressed on him |
| 4 | Melee threat | Never above a soaker (all) | A melee bot in the list dies to one hit | Held below the main tank only | Shared threat brake against the **lower soaker**: hold at 90% of his threat, free at 80%. Nobody opens before all tanks have hit him for 3 s |
| 5 | Misdirection, Tricks | Silent | - | Main tank, all fight | First 8 s main tank, then always the soaker with less threat |
| 6 | Where he is held | Away from the slime, close to the tanks' side (pictures on `wt25`) | Walks a line beside the slime channel; stops 32 s and 38 s at its ends | Where the generic pull ends | Where the main tank meets him on his line. No walk after the first 5 s |
| 7 | Soakers' place | In front with the main tank, or behind (`wt25`) | He turns for the strike only for a moment, no parry haste, no cleave | - | At his side, 90° from the main tank, 4 yd from his edge. They can parry and block there, and he need not turn far |
| 8 | Melee, ranged | Two stacks, melee at his back (all) | Nothing hits an area | Generic | Melee behind him. Ranged and healers 20 to 25 yd out on the side away from the slime. Nobody moves |
| 9 | Healers | 25: 5 to 7. 10: 2 to 3 (all) | - | 4 and 2 | **5 on 25**, 2 on 10. Two on each soaker (paladin: beacon on one, heals the other), one on the main tank |
| 10 | Healing the strike | A heal lands as the strike does; shields; Beacon (`wt25`) | A soaker is hit every 2 s on 25 on average, every second on 10 | Heals after the fact | Shared predictive healing on both soakers. A discipline priest keeps shields on all tanks |
| 11 | Tank cooldowns | Spread them, the biggest in Frenzy (all) | Frenzy +25% damage, +40% speed | None planned | Soakers alternate, one button at a time from 20 s on. Nothing with more than 60 s cooldown after he falls under 25%; all of it at 5% |
| 12 | Outside help for tanks | Pain Suppression, Divine Sacrifice (`wt25`) | - | Generic | Pain Suppression and Hand of Sacrifice at 5%, one per soaker |
| 13 | Heroism, damage cooldowns | Heroism in the fight, cooldowns active in Frenzy (all) | 2-minute cooldowns come back once | At the pull | Heroism and cooldowns once the brake first allows full damage (about 10 s). Second use when ready |
| 14 | Potions, healthstones | Potion before the pull, stones for tanks (`wt25`) | - | Generic | Soakers use a healthstone below 40% |
| 15 | A soaker dies | Strikes go to the damage dealers (all) | Next on threat in reach | - | 25: the other soaker plus one plate wearer with a defensive; all melee brake at once. 10: main tank's strikes until a druid or fresh tank steps in |
| 16 | After a wipe | - | Starts again on his line | - | Soaker roles in the raid state, dropped on reset |

## Questions for the user

None. The guides agree, and the script leaves no second way.

## Assumptions

1. 25-player test groups for this wing need a third tank and a fifth healer. With two tanks a melee bot dies every few seconds.
2. A real player who tanks counts as a tank by role; bots fill the missing soaker places.
3. Nobody goes into the slime to lower his health on purpose (a trick from `bc25`): with three tanks it buys nothing.
4. The 40-player version gets the same play by name, untested.

## Places

No fixed place. Everything is relative to him, because he is met anywhere on his line.

| Who | Where | navprobe |
|---|---|---|
| His line | Waypoints (3294.4, -3232.7), (3260.0, -3230.9), (3239.9, -3221.1), (3217.5, -3195.8), (3191.6, -3171.2), (3163.7, -3148.4), (3135.2, -3140.7), (3102.8, -3145.5) | From the server's waypoint table; floor 294.06 |
| Ranged and healers | 20 to 25 yd from him, on the side away from the channel | **Unchecked.** navprobe does not know slime. The strip is about 24 yd wide at x 3257 to 3305 (y -3221 to -3245). The code has to ask the server for liquid under a slot, and the first pull has to show it |

If the strip is too narrow where he is met, the ranged stand along the strip, not across it.

## Numbers a lane may tune

- Brake 85 to 92% / 75 to 82% of the lower soaker; opening wait 2 to 5 s.
- Time after which redirects go to the soakers: 5 to 12 s. Health line for healthstones 35 to 50%.
