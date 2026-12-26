# Halion 25H, round 7: tactics

From 30 pulls of window 234 (round 6, `be4cc1a46`) and 30 of window 231 (round 5). "Strong" means 20 or more alive.
Guides are in `build-toc-wt/_guides-rs/text/`, code in `src/Ai/Raid/RS/Halion/`.

## Answer

- **Setup A can win today, B and C hardly.** With 23 up he would die at 8:05 to 8:10 (A, C) and 8:35 (B); the Berserk comes at 8:00. `measured`, extrapolated
- **27 of 30 pulls aren't strong at 7:30.** Of 24 that reached phase three strong, 11 broke because the group inside bled out, 9 on a loose Inferno. `measured`
- The 9 raiders inside take 20.9k a second and get 19.9k healed, mostly by single heals. `measured`
- **The condition of 439 for Heroism at the pull is met:** 3 pulls were strong at 7:30 (none in window 231). They had 8, 7 and 3% left and ended in a
  wipe at 3.3%, a kill at 8:14 and a kill at 7:59. `measured`
- Together: from 2 kills in 30 to perhaps 6 to 10, mostly A and C. B stays 10 to 20 s late. `guess`

## Verdict on round 6

| Built | Result | Verdict |
|---|---|---|
| Tank's swings on Halion | sets off 0.0 a minute (3.5) | stays |
| Misdirection split, brake against the realm's tank | Infernos held in phase three 81% (70), on no tank after 50% 0.18 s a minute (1.21) | stay |
| Same, phase one: 73%, out under 75 | 39 waves got away and killed 7 in all | stays; judge it by phase three only |
| Healer cleaned from 70% under Freedom | 10% dead, out over 8 | goes, see 5 |

**Raid deaths did not rise.** The reader counts until the first tank dies after 75%, and tanks now live longer. While strong it is 1.64 a minute (2.00 in window
231), in phase three 4.0 (6.6). Outside, Cleave, swings, Fire Breath and Meteor fell from 116 deaths to 38. Inside they rose: Dusk Shroud 12 to 60, patches 19 to 30, swings and
breath 8 to 42. `measured`

## The changes (25H only)

### 1. Group heals inside in phase three

**Why.** The same healers heal less in phase three than in phase two: priest 6.1k a second (8.7k), shaman 8.5k (9.2k), druid 10.7k (12.6k). `measured`

| Casts a minute | Phase two | Phase three | Heals |
|---|---|---|---|
| Circle of Healing | 4.3 | 2.2 | 25k |
| Chain Heal | 16.1 | 6.5 | 20k |
| Wild Growth | 8.0 | 6.0 | 34k |
| Healing Wave | 9.6 | 18.9 | 8k |

**Now** the class trigger wants 6 people under 85% (`src/Ai/Base/Trigger/HealthTriggers.cpp:46`). Of the 9 raiders inside, six are that low 55% of the time, three 80%. And
the priest casts heals ahead for the tank first. **Instead,** inside in phase three, with three raiders of their own realm under
85% in reach:
- Holy priest: Circle of Healing, and Prayer of Mending when ready, before his heals ahead.
- Druid: Wild Growth before single heals.
- Shaman: Chain Heal instead of a single wave on a raider. He keeps healing the tank ahead.
- A spike on the tank and a hurt Consumption carrier still come first.

**Source.** `halion.wipal.md:31`, area healers carry the raid in this aura fight; `halion.feral.md:32`; `kills-inside.md` §3, Chain Heal goes to the raid. `sourced`

**Arithmetic.** Back at the rates of phase two this is about 4k a second more, against a gap of 1k. `measured`

**Replay,** 21 pulls; today's plan comes within 1% of the recorded health. `measured`

| | Raid health inside | Last 20 s before the first death | Raiders dead | Tanks dead |
|---|---|---|---|---|
| Today | 77 | 68 | 21 | 3 |
| With this change | 85 | 82 | 19 | 5 |

The gain is 14 points of health when the collapse starts; the first deaths mostly stay.

**Risk.** The tank inside, who died first in 5 or 6 of 24.
**Starts at** `HalionDefinition.cpp:61` and `:65`, `Jobs/HalionHeals.cpp:50`. An own node; the class trigger stays.
**Must move:** Circle of Healing to 5 a minute, Chain Heal to 12, Shroud deaths while strong from 60 to 20. **Out** if the inside tank dies first in more than 9 of 30.

### 2. The Inferno in phase three: nobody pulls it off, and a loose one burns

**Why.** Of 73 waves on a strong raid 60 were held and killed 33 people. The other 13 killed 103, nine of them three or more each. `measured`

**2a. Now** the Ember tank opens with area attacks while the Embers are still passive (4 s). In three of the nine waves a bear's Maul, Mangle and Swipe took the
Inferno 20 yd from Halion's tank: 36 dead. **Instead** the Ember tank uses nothing that can hit an Inferno (area attack, Maul, cleaving strike) until it is on Halion's tank
or 8 s old. Taunts and single hits on Embers stay.

**2b. Now** on a loose Inferno 3.7 of 9.4 ranged shoot and it takes 40k a second; on the tank 8.8 of 9.6 and 71k. It then lives over 45 s
instead of 16 to 20, with 7 people in its aura instead of 1. The brake compares
them with its victim. **Instead,** out of the tank's reach (15 yd) and off him for 2 s, all ranged shoot it without a brake.

**Source.** `halion.aestu.md:36` (can't be taunted, Misdirection to the main tank), `:54`, `:89` (area damage once the tank has it); `halion.wowhead.md:60` (burn it fast against the
aura). `sourced`

**Arithmetic.** 2a: up to 36 of 136 deaths. 2b: 1.4M health at 71k is 20 s, not 35 or more. `measured`. No replay: old pulls don't show who it would chase next.

**Risk.** 2a: Embers are gathered up to 4 s later. 2b: it runs to a caster.
**Starts at** `Classes/HalionMultipliers.cpp:42` (`IsRaidAreaDamage`; check that it knows Maul), `Jobs/HalionAdds.cpp:84`.
**Must move:** held 81 to 90%, waves with three or more dead 9 to 3. **2a out** if Embers kill more healers outside than now. **2b out** if a loose Inferno lives over 30 s.

### 3. Heroism at the pull

**Now** one shaman a realm at 50%. **Instead** one shaman once the tank has held Halion for 5 s; none is left for phase three.

**Source.** `kills-outside.md:95`, three kills; `halion.aestu.md:79`, and `:41`: no more than two Meteor Strikes in phase one.

**Arithmetic.** The third meteor is marked at 1:43 with him at 78.4%. Heroism worth 20% brings him under 75% before it in 7 of 29 pulls, 25% in 16. It adds 2.9 points in
phase one. In phase three the 40 s with it did 240k a second, the next 40 s 220k: 1 point lost. So about 8 s, more where a wave is skipped.
`measured`, but the 20 to 25% is a `guess`.

**Risk.** Threat in the opening; no haste for healers after 50%.
**Starts at** `Jobs/HalionLust.cpp:74`; commit `95040290c` holds finished code.
**Must move:** median time of 75% from 2:05 to 1:55. **Out** if it moves less than 5 s, or he leaves his tank in the first minute more often than now.

### 4. The druid's Innervate goes to the emptiest healer in his realm

**Why.** The shaman inside has 43% mana at 50%, 23% a minute later, 12% after two. The restoration druid gave all 15 Innervates to himself, mostly at 50 to 65%. `measured`
**Instead** from 50% on it goes to the healer with the least mana in his realm, under 50%, as on Blood-Queen (`ICC/BloodQueen/Jobs/BloodQueenMana.cpp:30`).
**Source.** `halion.aestu.md:91`. `sourced`
**Risk.** The druid runs dry; he has 49% when the raid breaks.
**Must move:** shaman's mana two minutes in from 12 to 30%. **Out** if the druid falls under 15% first.

### 5. Under Freedom a healer waits for 90% again

**Why.** Under Freedom 3 of 22 healers cleaned between 60 and 90% died, two of them in a healthy raid; from 90% 1 of 26. Of all 27 dead, 6
fell to something else and 9 were under 40%: change 1 has to save those. `measured`
**Source.** Round 5's limit, from our pulls. **Risk.** Longer waits.
**Starts at** `Jobs/HalionCarriers.cpp:49`. **Must move:** dead carriers 10 to 6%. **Out** if more than 12% wait over 8 s.

## Order of building

- 1, 2, 4 and 5 in one round, each its own commit with its own figure.
- 3 as the last commit, so it can go out alone. Only it moves the time of 75%.
- 25 normal and 10-man keep their paths. 25N stays at 30 of 30.
- Reader: count raid deaths a minute while 20 are up, and Infernos in phase three apart from phase one.
- No new places to stand, so no floor check.

## For the user

- **Rulings in the way:** none. What B misses then (10 to 20 s, `guess`) is only in his health modifier (1.3), which is ruled fixed.
- **Without a source, not in the plan:** keeping one Divine Hymn or Tranquility for phase three. Nearly all are spent by 4:15, raids break from 5:15. A guide or video
  showing when real raids use them would settle it.
- **For `raid-positions`:** `rs halion stand` (133 s of ranged casting a pull); melee inside in his front half (27 to 31%, aim 20).
- **Stays out:** the Ember tank inside in phase two (first tank dead in 2 of 29).
