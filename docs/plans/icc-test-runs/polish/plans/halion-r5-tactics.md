# Halion 25H, round 5: keep both groups alive in phase three, enter sooner

From the 30 pulls of window 228. Scripts and parsed pulls:
`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/halion-r5`.
Guides are in `build-toc-wt/_guides-rs/text/`, code in `src/Ai/Raid/RS/Halion/Jobs/`.

## Answer

- **No.** With 23 or more alive he would die at a median 8:27 (7:51 to 10:16, 13 pulls), 27 s after the Berserk. `measured`, extrapolated
- **No pull gets that far:** all 30 fell below 20 alive by 7:35, 11 in phase two. The "20 pulls past 7:55" are mostly a few survivors, and an
  empty realm heals him 2% every 10 s. `measured`
- **No phase is slow while the raid lives.** Phase three does 228k a second (134k on him, 94k into adds), phase one 227k. Phase two does 187k on him,
  phase one 158k; it loses time at the door (median 11 s, up to 38) and by deaths: 0.246% a second with 23 up, 0.129% with 21 or fewer. `measured`
- **The 7.8 other deaths a pull are not the Berserk's:** the reader stops at half the raid dead. 5.2 fall with 20 or more up, 4.1 of them
  in phase three. They cost it its pace. `measured`
- Together the changes should bring first kills near 7:55, not yet 8 of 10. `guess`

## The changes (25H only)

### 1. The Inferno stays on Halion's tank

**Why.** 41 Infernos came in phase three with 22 or more up. 20 stayed on the tank 80% of the time and killed 2; the other 21 killed 134 and
broke 10 of the 18 pulls that got there that strong. `measured`

**Now.** The tank hits Halion 79% of the time the Inferno is on him: he leaves only if the next on Halion's threat is under 70% of his
(`HalionAdds.cpp:41`, `:135`), and the raid may go to 90%. The raid's brake compares with whoever holds the Inferno, and the holder never
stops (`:82`). Hunters shoot at once (`:73`). At 50% they spend Misdirection on Halion: in 5 pulls the first Inferno came 22 to 27 s later without
one, and all five raids broke.

**Instead**
- The tank attacks the Inferno until it dies, and returns to Halion only when someone there passes 90% of his threat.
- The brake is 90% of **Halion's tank's** threat, whoever holds it. The holder stops too.
- Hunters shoot early only while their Misdirection runs, and don't use it on Halion at 50% (`HalionThreat.cpp:162`).
- The Ember tank never targets the Inferno (4 sat on him in the ball: 64 dead).

**Source.** `halion.aestu.md:36` (not tauntable, an aggro pull wipes the raid), `:77` (Misdirection for every Inferno), `:69` (hold back). `sourced`

**Replay,** 122 Infernos, damage standing in for threat, tank factor 4.5 fitted. `measured`

| The tank loses it | Phase one (83) | Phase three (39) |
|---|---|---|
| Recorded; replay of today | 27; 30 | 22; 19 |
| Tank on it (3.2k a second, not 1.1k) | 0 | 2 |

The brake alone would hold back 3 and 6% of the damage on it.

**Risk.** Halion loose outside: the brake and a taunt cover it. In the 4 pulls without Misdirection at 50% he never left his tank. **Must move:** Infernos on the
tank 80% of the time, 49% to 80%. **Out** if Halion spends over 1 s a pull on a non-tank after 50% (0.1 now).

### 2. Nobody arrives in front of him at 75%, nobody misses the first window

**Why.** 41 died to his mouth within 4 s of arriving, in 12 pulls; five pulls lost 5 to 7 at once, more than the report's "one or two". `measured`

**Replay,** 627 arrivals: in his front half 39 of 488 hit; on flank or back 5 of 139, all by one breath, none by Cleave. `measured`

**Instead**
- Each waits outside at the portal on the bearing of his own clump place (`HalionPortals.cpp:208`; `clump.bearing`, `HalionClump.cpp:158`). Both realms
  share coordinates, so he arrives behind the shoulder and walks straight out. Map 724, 6 yd round (3156.04, 533.27), height 72.9. No new
  floor: bots of the 30 pulls stood on this ring at every 15° bearing.
- Everybody holds during a breath (`MayEnter`, `:88`). Today only the opening of the gate checks it.
- At the last moment before the first volley (`:106`) go in once the Inferno is dead, with up to five Embers left. In 6 of 30 pulls the adds were done 10 to 15 s
  after 75%, just too late, and the raid idled until 30 to 33 s. In all six the Inferno was dead at 11 s. Saves 20 s there, 4 s on average.

**Source.** `halion.bear.md:24` (follow the tank, group on the left side); `kills-outside.md:126`, five of 13 kills leave more adds than that outside. `sourced`

**Risk.** Up to five Embers (0.7M health) for those outside. **Must move:** such deaths from 1.4 to 0.3 a pull; no raid in later than 20 s (6 of 30). **Out** if an outside
tank or healer dies in phase two in more than 2 of 30.

### 3. A Consumption carrier is cleaned when he can survive it

**Why.** The patch hits for 9 to 10k at once and again every second. 222 dispels inside with 20 or more up: `measured`

| Health at the dispel | Dispels | Dead within 4 s |
|---|---|---|
| under 40% | 18 | 12 |
| 40 to 60% | 24 | 4 |
| 60% and more | 180 | 6 |

13 of the 22 were healers. One dead healer of three empties the realm: 6 of the 18 pulls broke that way. With Freedom 6 of 144 died, without 16 of 78.

**Now** he is dispelled once alone, median 2.3 s (`HalionCarriers.cpp:236`). **Instead,** inside: ready from 60% health, a healer from 90%, or after 8 s; Freedom
before the dispel, healers first (`:332`); the nearest healer heals him while he waits.

**Source.** `video-halion-twilight.md:19`, real raids dispel after about 4 s; `halion.wt25.md:131`, Freedom. `sourced`. The health limits are from our pulls.

**Replay.** Of 2,468 moments with an inside player at 25 to 60%, 64% were back over 60% within 6 s. So about 9 of the 16 deaths under 60% go. `measured`

**Risk.** Each stack makes the patch 10% larger. **Must move:** dead carriers from 10% to 4%. **Out** if more than 1 in 10 waits past 8 s or blasts hit others more often.

### 4. Heroism on the pull

**Now** one a realm at 50%. **Instead** one shaman, once the tank has held Halion 5 s (`HalionLust.cpp:74`); none is left for phase three.

**Source.** `kills-outside.md:95`, three kills; `halion.aestu.md:79`. Allowed by 439, proposal 6.

**Arithmetic.** The third meteor is marked at 1:44 with him at 78.0%. At 262k a second (0:10 to 0:50), Heroism worth 20% puts him under 75% before it in 12 of 30
pulls, 25% in 19. That saves a wave of 3.4M and the wait: inside at 1:45, not 2:12. Near misses lose about 5 s; on average 12 s gained. In phase three the
40 s with it show no more damage than the next 40 (219k, 221k; 9 pulls). `measured`, but the 20 to 25% is a `guess`.

**Risk.** Threat in the opening. **Must move:** 75% before the third mark in 12 of 30 (0 now). **Out** under 8, or if Halion leaves his tank more often in the first
minute.

### 5. The burn finishes the Inferno first

**Now** all drop the adds at 7:20 (`HalionAdds.cpp:236`, `HalionBalance.cpp:48`). In the three pulls with 18 or more up an Inferno still lived, and 23, 21 and 19 alive became
14, 8 and 6 in 30 s. `measured`. **Instead** ranged kill a living Inferno first; Embers stay ignored.

**Source.** `halion.aestu.md:69`, Inferno, Halion, Embers. No replay, only three pulls. A living raid may gain 15 s in the burn (`guess`).
**Risk.** Less burn. **Must move:** 18 alive 30 s into it. **Out** if he loses health slower than before it.

## Order of building

1, 2, 3 and 5 together. 4 as its own last commit in the same round: only it moves the time of 75%, so it can go out alone. 25N keeps its code paths.

New reader figures: Infernos on Halion's tank, deaths on arriving, health at the dispel. The lane also puts `window228/ana/hal25h-r3.txt` and `-r4.txt` into
the polish log.

## For the user

- **Rulings in the way:** none. If raids live in round 5 and still miss by seconds, his 1.3 health modifier is the question.
- **No source, not in the plan:** Feign Death or Soulshatter by whoever holds the Inferno.
- **For `raid-positions`:** where the Ember tank takes an Inferno he holds; `rs halion stand`, 116 s of ranged casting a pull.
- **Not explained:** in `rsh10` the inside tank lost the dragon to a melee, and one Cleave killed eight at 2:35.
