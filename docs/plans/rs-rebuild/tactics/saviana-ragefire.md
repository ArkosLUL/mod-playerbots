# Saviana Ragefire: settled play

The play as the user settled it and lane `b-minibosses` built it. Lasting facts, duties and probes are in
`docs/raids/ruby-sanctum/saviana-ragefire.md`. Server facts: `../facts/saviana-ragefire.md`. Videos:
`../facts/video-minibosses.md` (`pp`, `hu` 25 heroic; `mt` 25 normal; `su` 25-man clip; `ch` 10-man). Guide tags:
`../rs-rebuild.SOURCES.md`. Floor and sight: `../facts/probes-minibosses.md`, `../facts/probes-tactics.md`. +x is
north, +y is west: the lake lies west of her, the land east.

**The fight here.** Heroic equals normal; only 10 against 25 differs (3 or 6 beacons). 18.1M health on 25: 80-115 s of
damage plus about 16 s for each flight, so two flights, the second at 95 s. No berserk.

| # | Mechanic | Guides and videos | What our server does | Settled play |
|---|---|---|---|---|
| 1 | Where she is tanked | No guide says. All videos: at her spawn, tank at the water's edge with his back to the lake, raid on land | Lands at (3151.1, 636.4) every time; (3150, 645, 78.2) is on the mesh, 8.6 yd west of that | Tank on (3150, 645), so she faces the lake. Melee at her flank. Ranged and healers stand on the stack all fight |
| 2 | Flame Breath | Face her away (all). `mt` lost six players when she turned to the raid with Enrage up | 10 s, then every 20-30 s: 25-32k (10), 34-43k (25), cone 60° (10) or 24° (25), 30 yd deep | It goes out over the water. A tank button in its cast |
| 3 | Enrage | Removed at once (all). 2-5 s in `pp` and `hu` | 15 s, then every 15-20 s, for 10 s: +150% attack speed and a 7.6k (10) or 10k (25) Fire Nova on the raid every 2 s | First hunter with the shot ready fires at once, the next after 1.5 s. Without a hunter a raid cooldown covers the Novas |
| 4 | Threat | One tank is enough (`typeh`); a flip between two tanks turned her to the raid (`mt`) | Takes taunts, no diminishing returns | One tank; the second stays under 90% of his threat |
| 5 | Takeoff and flight | Raid prepares for the beacons | 30 s, then every 65 s. Passive at takeoff, beacons 6.5-7.5 s later; hovers 47 yd out over the lake | Phase from her react state. At takeoff melee and the second tank join the stack |
| 6 | Flame Beacons and blast | Two schools: stack and let the marked run out, or spread out first | 5 s after the mark: 9k and 5 s of confusion to everyone within 10 yd; each player hit burns everyone within 8 yd for 2.5k a second. Any role, tanks too | **Decision 8:** the raid stacks round (3152.4, 619.4). Each marked player runs to one of seven places 18 yd round it, 13.8 yd apart. Bots step away from a marked player who stays |
| 7 | Hitting her in the air | Not named | 43 yd from the tank spot, too far for 30 yd spells | Nobody walks for it |
| 8 | Landing | The unmarked tank takes her if the first is confused (`choco`, `medpri`, `hu`) | 16-17 s after takeoff, on the top of her kept threat list, skipping confused players | The seat goes to an unmarked, unconfused tank while one lives; he waits on (3150, 645) and taunts |
| 9 | Healing | Fire resistance aura or totem (`ith, witot, kurn`) | Nova hits everyone within 100 yd, walls don't help | One paladin's fire resistance aura (`RaidResistAura`) |
| 10 | Pack D | Joined the fight in both 25-man views that show the start (`pp`, `mt`) | Patrols to 40 yd from her | Killed before the pull (`trash.md`); a mob that joins anyway is a target |

## The marked player who stands still

The user took the stack knowing that one marked player who stays puts his neighbours into the fire. What softens it:

- **From 2 s after the mark** bots make 11.5 yd of room round a marked player who stands still, from 3.5 s on round any who is
  still inside the stack. Three seconds are enough for the at most 11.5 yd they have to go.
- **After the blast** they keep 9.5 yd off a confused player.
- Only the bots in his circle move, and never onto a run place that another marked player uses.

## Kept assumptions

1. **One tank holds her; no planned swap.** The second tank exists for the landing.
2. **No Heroism** (decision 10).
3. **Marked players don't use immunities**; the run does the same for free.
4. **Stay out of the lake:** its bed is 15 yd below the shore.

## Built otherwise than the table said

- **The tank who will take the landing doesn't join the stack**, marked or not: he waits alone on his place, 26 yd from
  it, so his blast hits nobody and she never lands on a stacked raid.
- **No rogue answer to Enrage.** The table wanted Anesthetic Poison with Shiv for a raid without a hunter. No bot
  uses that poison; the raid cooldown stands in.

## Numbers a polish lane may tune

- Stack: 24 places within 4.4 yd of its middle. Run places: 18 yd out, every 45° but the tank's side.
- Step-aside: after 2 s and 3.5 s, 11.5 yd clear, 9.5 yd round a confused player.
- Second tank's threat: off at 90%, back at 80%. Reserve hunter after 1.5 s.
