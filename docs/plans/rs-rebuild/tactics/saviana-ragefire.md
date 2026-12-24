# Saviana Ragefire: tactics

For the interview and the boss lane. Server facts and the audit are in `../facts/saviana-ragefire.md`, videos in
`../facts/video-minibosses.md` (keys `pp`, `hu`: 25 heroic; `mt`: 25 normal; `su`: 25-man clip; `ch`: 10-man), guide tags
in `../rs-rebuild.SOURCES.md`, floor and sight in `../facts/probes-minibosses.md` and `../facts/probes-tactics.md`. +x is north, +y is west. She stands on a
shore: the lake lies west of her (+y), the land east (-y). Her code has no cheat today.

**The fight here.** Heroic equals normal; only 10 against 25 differs (3 or 6 beacons). 18.1M health on 25: about 80-115 s of
damage plus about 16 s for each flight, so two flights, the second at 95 s. No berserk.

## Tactic table

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 1 | Where she is tanked | No guide says. All videos: at her spawn, the tank at the water's edge with his back to the lake, melee behind her, raid on land | Main tank within 3 yd of (3152.4, 619.4), 17 yd **inland** of her landing point, so she faces the land | She lands at (3151.1, 636.4) every time. (3150, 645, 78.2) is on the mesh, 8.6 yd west of that, her contact distance being 8.3 | Tank on (3150, 645), so she faces the lake. Melee at her tail, ranged and healers on land 15-30 yd east of her |
| 2 | Flame Breath | Face her away (all). No source names a tank cooldown for it. `mt` lost six players when she turned to the raid with Enrage up | Non-tanks avoid her whole front half. No cooldown | At 10 s, then every 20-30 s: 25-32k (10), 34-43k (25) in a cone of 60° (10) or 24° (25), 30 yd deep. Can't be interrupted | It goes out over the water. A magic-capable tank cooldown per breath through `NextTankDefensive`. Nobody else in front |
| 3 | Enrage | Removed at once (all). 2-5 s in `pp` and `hu` | Only the generic hunter rule (Tranquilizing Shot on enrage), never seen to fire. No code for a rogue's Anesthetic Poison | At 15 s, then every 15-20 s, for 10 s: +150% attack speed and a 7.6k (10) or 10k (25) Fire Nova on the whole raid every 2 s | One hunter on duty, the next as reserve, shot before the first nova at 2 s. Without a hunter: assumption 4 |
| 4 | Threat | One tank is enough (`typeh`); a flip between two tanks turned her to the raid (`mt`) | Nothing but standing | Takes taunts, no diminishing returns | The main tank keeps her; the second tank doesn't hit her above 90% of his threat |
| 5 | Takeoff and flight | Raid prepares for the beacons | Phase read off `IsLevitating()`, which the server also changes for other reasons | At 30 s, then every 65 s. She turns passive at takeoff, 6.5-7.5 s before the beacons; hovers 47 yd out over the lake | Phase from her react state (`sav.phase`), at takeoff everyone goes to his place for question 1 |
| 6 | Flame Beacons and blast | Two schools: stack and let the marked run out, or spread out first | Marked bots take one of 8 slots on an 18 yd ring, unmarked melee and healers take rings of 12 and 20 yd. Unmarked ranged stay where they are | 5 s after the mark: 9k and 5 s of confusion to everyone within 10 yd, and each player hit burns everyone within 8 yd for 2.5k a second. Any role, tanks too | **Question 1** |
| 7 | Hitting her in the air | Not named | Nothing | About 7 s in reach, only from the shoreline or the lake bed: 43 yd from the tank spot, too far for 30 yd spells | Nobody walks for it; a hunter in reach shoots |
| 8 | Landing | The unmarked tank or a plate wearer takes her if the first is confused (`choco`, `medpri`, `hu`) | Main tank within 20 yd in the air, no taunt; a marked main tank just leaves | Lands about 16-17 s after takeoff and goes for the top of her kept threat list, skipping confused players | An unmarked tank stands on (3150, 645) before she lands and taunts; if both are marked, the one whose confusion ends first |
| 9 | Healing | Area healing in the air phase, fire resistance aura or totem (`ith, witot, kurn`) | Generic | Nova hits everyone within 100 yd, walls don't help | Fire resistance through `RaidResistAura`; group heals after the blast |
| 10 | Pack D (Assaulter, 2 Invokers) | Joined the fight in both 25-man views that show the start (`pp`, `mt`) | Nothing | Patrols to 40 yd from her | Killed before the pull (`trash.md`) |

## Questions

### Q1. The air phase: spread out in advance, or stack and send the marked away?

Every 65 s Saviana flies up over the lake. About 7 s later she marks random players, 6 of them on 25-man and 3 on 10-man, healers
and tanks included. After 5 more seconds each mark explodes. Everyone within 10 yd of a marked player is hit and wanders
confused for 5 s, and each confused player burns everyone within 8 yd of him for 2.5k a second. Guides and videos are split: one
25 heroic raid stacks and the marked run out, a Classic raid spreads out singly (its kill isn't shown), and two raids just stand loose.

- **A (recommended): everyone spreads out at takeoff.** Each player takes his own place at least 12 yd from the next one on the
  shore, and nobody moves when the marks appear. Only a hunter at the water could reach her then, so the walk costs almost no damage. If someone
  is late, he catches one or two others. The shore has 28 such places, all checked: floor, a direct way and sight
  from the tank spot.
- **B: stack, then the marked run out.** The raid stays in one group, easy to heal, and only 3 or 6 players move. But one marked player who
  doesn't leave, for example a real player who is away for a moment, puts the whole group into the fire: ten confused players in one group
  take about 25k a second each.
- **C: stay loose, the marked go to the nearest free place.** The least walking. Marked bots are quick enough (5 s, about 15 yd), but the
  free places change every time, and two marked players may pick the same gap.

May lanes tune the 12 yd? Recommended: yes.

## Assumptions

1. **Tank at the water's edge, her back to the raid.** No guide names a place, but every video uses this one, and our landing point
   and floor fit it.
2. **One tank holds her; no planned swap.** Nothing in the fight stacks on the tank. The second tank exists for the landing.
3. **No Heroism** (`baltharus-the-warborn.md`, assumption 5). No video shows one here.
4. **No hunter in the raid:** a rogue with Anesthetic Poison on his off hand removes the Enrage with Shiv. That needs new
   code, since no bot uses that poison today. With neither class the tank takes a cooldown and the healers use raid cooldowns during Enrage.
5. **Marked players don't use immunities.** Divine Shield, Ice Block or Cloak of Shadows at the blast would spare them the confusion,
   by the spell data, but a spread raid doesn't need it. A marked tank is the exception: he uses what he has, if she is about to land.
6. **Stay out of the lake:** its bed is 15 yd below the shore, about 78 yd of walking from under her hover point back to the landing point.

## Numbers a boss lane may tune

- Spacing in the air phase: 12 yd centre to centre, blast 10 yd `(lane may tune)`
- Ranged and healers 15-30 yd east of the landing point on the ground `(lane may tune)`
- Tank spot within 1 yd of (3150, 645) `(lane may tune)` up to 3 yd towards the water, y 648
- Second tank's threat cap: 90% `(lane may tune)`
- Reserve hunter shoots if Enrage is still up after 1.5 s `(lane may tune)`

## What the probes showed

All of it is in `../facts/probes-tactics.md`; nothing is left to probe.

- **Spread places:** x 3112 to 3190 every 13 yd by y 606, 619, 632 and 645. All 28 have floor (z 75.8 to 79.2), a direct way from the landing point, at most
  50 yd (about 7 s on foot, against 11.5 s from takeoff to the blast), and sight from the tank spot.
- **Tank spot:** floor from y 645 to 648, sight to the landing point, the melee and the raid on land.
