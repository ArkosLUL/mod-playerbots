# Heigan the Unclean: proposed play

Audit of today's code: [../audit/heigan-the-unclean.md](../audit/heigan-the-unclean.md). Server facts:
[../facts/heigan-the-unclean.md](../facts/heigan-the-unclean.md). Guide tags as in [anub-rekhan.md](anub-rekhan.md).

**The fight here.** 3.99M health on 10, 12.06M on 25 (×1.3 counted), no berserk, no adds. Two phases repeat: a slow dance of 90 s in
the arena (eruptions at 15 s, then every 10 s, the last at 85 s) and a fast dance of 45 s with him on his ledge in a deadly cloud
(eruptions at 7 s, then every 4 s, the last at 43 s). Three of four floor sections erupt each time for 6.7 to 7.4k; the safe one walks
1, 2, 3, 4, 3, 2, 1 in both phases.

| # | Mechanic | Guides | What our server does | Bots today | Proposed play |
|---|---|---|---|---|---|
| 1 | Pull | Tank takes him off the ledge at once (`wt25`) | He stands on the ledge (2793.9, -3707.4). First eruption 15 s, first Spell Disruption 12-15 s | Tank runs to place 1, ranged run to the ledge | Same. The first eruption leaves place 1 safe, so the tank pulls straight there. Threat redirects on him at the pull |
| 2 | Tank and melee, slow dance | Tank walks the sections with the melee behind him, at the edge of the safe one so nobody steps out (`wt25, ov25`) | Eruption 6 yd round each floor object | Everyone parks within 3 yd of the place, tank 2 yd | Same places and spreads. Step 0.25 s after each eruption, never earlier. One step is 16.7 to 20.4 yd, 2.4 to 2.9 s |
| 3 | Damage while dancing | Keep hitting; only casts stop | No melee ability stops a walk | **All melee and tank abilities off in the last 2.5 s before each eruption** | Instants and melee abilities always. Only casts and channels that cannot finish before the step stop, and only for those who must step |
| 4 | Ranged and healers, slow dance | On the ledge, 30 yd or more away (`wt25, ov25, bc25`) | Spell Disruption exactly 30 yd round him: casts take four times as long for 10 s. The ledge is 37 to 39 yd from all four places and never erupts | Ledge | Same. Stand still and cast. All four places are in sight of the ledge (navprobe). Spells of 30 yd reach him there because his own reach of 7.5 yd counts; anyone with a shorter spell takes the arena edge of the ledge, never the floor |
| 5 | Leaving the ledge | To zone 1 at once when he teleports (`wt25, bc25`) | Last slow eruption 85 s, he is on the ledge at 90 s, cloud ticks from 91 s for 7.5k within 21 yd | Leave at 78 s and dance the 85 s eruption | Leave at 85.25 s, straight to place 1. 42 yd is 6 s; they are 21 yd from the ledge after 3 s, so the first cloud tick finds nobody. Whoever is late uses a speed button |
| 6 | Fast dance | All dance from section 1; ranged may keep shooting (`wt25, wt10`) | He is attackable. From the places he is 37 to 42 yd away, so 30 yd spells reach (reach 7.5 yd). Cloud 21 yd | All walk, ranged use instants | Everyone at place 1 at 91 s, then one step per eruption. Ranged and healers use instants on the walk and one short cast if it ends before the next step (1.1 to 1.6 s remain after a step). Hunter opens with Aspect of the Pack; it goes off before the phase ends, because a daze kills |
| 7 | End of the fast dance | Tank picks him up again | He comes back at 45 s; the next eruption 15 s later has place 1 safe | Generic redirects go off here | Same. After the 43 s eruption the tank walks to place 1, melee follow, ranged go back to the ledge at once. Redirects on the tank |
| 8 | Decrepit Fever | Dispel at once, tank first (`wt25, wt10, bc25`) | 17 s, then every 22-25 s, 20 yd (exact) round him: maximum health halved, 3.0 / 4.5k every 3 s for 21 s. A disease | +5, but all dispellers take the same player | Tank first, then the others by index, one dispeller each, from the ledge (cures reach 40 yd, places are 37 to 39 yd away). Shaman: Cleanse Spirit, else Cure Toxins. A paladin in the melee cleans too |
| 9 | Tanks | One | 25: 32.7k a swing before armour, every 2.0 s | Main tank | One main tank. The second tank dances with the melee and deals damage. If the main tank dies he taunts at the current place |
| 10 | Tank cooldowns | None named | Danger: fever halves his health while he swings | Reactive | One button when the tank has Decrepit Fever and it is not gone after 2 s |
| 11 | Healing | Ledge healers | Someone who misses a step loses 7k; two misses kill | Generic | Same. Nothing planned. Healers keep the tank's shield and HoTs up before 85 s, as they walk for 6 s |
| 12 | Cooldowns and Heroism | None | Melee miss 45 of every 135 s | Generic, also into the fast dance | Heroism and cooldowns at the pull when the tank has hold. Melee hold a cooldown of 15 s or more once less than 15 s of slow dance is left, and through the fast dance. Ranged use theirs from the ledge |
| 13 | Late arrival or resurrected without a clock | None | None | Wait on the ledge while he is in the arena | Same |
| 14 | A wipe | None | Everything is his own timer; nothing is left behind | Clock renewed after 10 s | Clock in raid state, cleared on reset |

## Questions for the user

None.

## Assumptions

1. The eruption keeps the order and times of `boss_heigan.cpp:98-158`; the clock is read from his state change, never from a boss
   timer.
2. Ranged gain about 7 s of casting per 135 s round from row 5, and melee about a quarter of their slow dance from row 3.
3. One step every 4 s at 7 yd/s fits without a speed button (2.9 s at most plus the 0.25 s delay).

## Uncertain until a pull

- Whether everyone clears the ledge in time at 85.25 s when someone is still finishing a cast. The trace shows cloud hits (30122).
- How much of each 4 s step is left for a cast once server lag and turning count.

## Places

| Place | Coordinates | Checked |
|---|---|---|
| Ledge (ranged, healers) | (2794.3, -3706.7) z 276.5 | On mesh; sees all four places; 37 to 39 yd from each |
| Place 1 to 4 | (2794.9, -3668.1), (2775.5, -3674.4), (2762.3, -3684.6), (2756.0, -3704.0), all **z 273.67** | 3x3 grids on mesh. Today's z 264.0 is 9.7 yd under the floor. Paths: ledge to place 1 is 42.0 yd, steps are 20.4 / 16.7 / 20.4 yd |

## Numbers a lane may tune

Step delay 0.25 s; leaving the ledge at 85.25 s (keep it after the 85 s eruption); spread 3 yd (tank 2), never above 3.9 yd, which is
place 2's distance to the next section; cast cut-off before a step; cooldown hold 15 s; tank button 2 s into the fever.
