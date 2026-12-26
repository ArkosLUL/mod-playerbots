# Algalon 25n, round 53: two faults to mend

Evidence: 180 pulls of windows 214, 215, 219, 225, 231 (three tanks) and 233 (two tanks), designs A, B and C. "BB2" is the
second Big Bang, "P1+" the seconds since the fight began. An "under-star" is a star meant to die while the raid hides in the
holes.

## 1. Answer

- Today's plan can win. If phase two starts by P1+312 s, 114 of 117 pulls kill; later than that 3 of 21; 12 never get there
  (measured, 150 three-tank pulls). Median start 294 to 301 s, phase two then lasts 54 to 59 s, Berserk is at 360 s.
- 18 of the 33 wipes reach Berserk with 5 to 13% left. Ten seconds earlier would turn about 7 of 150 (measured, a regression).
- Two faults of our own cost pulls: melee turn back and forth under a meteor until it lands, and Drain Soul stops the whole team
  that finishes an under-star before BB2.
- Together about 1 to 2 kills more in 30 (guess, sums below), mostly in B. Neither buys seconds with deaths.
- 30 pulls cannot show so few kills: judge both by their own figures.

## 2. The changes

### Change 1: a bot that dodges a meteor keeps its spot

**Now.** Every tick `FindAlgalonSmashDodge` searches again from where the bot stands. Melee first look for a clear spot within
reach of him ("reach"), else for any clear spot ("clear"). As bot and boss move, the answer flips every 0.2 to 0.4 s and they
stand in the crater, often two to four at full health (measured: 225 uld16 four dead at P1+261, 231 uld16 four at +236).

**Instead.** All of phase one and two, outside Big Bang casts: the first spot stays the goal while all of this holds, else
search again: the bot is still under threat; the spot is 15 yards or more from every live marker (10 if it came from the "min"
search or below); it is clear of holes and dying stars; the way there is open. Big Bang casts stay as they are, the replay left
them out.

**Source.** Our pulls. Of 14,600 melee dodges, 13,896 with at most three flips lost 11 bots (0.08%), 704 with four or more lost
47 (6.7%) (measured). Raids step out of the circle once (sourced: videos `harmony-dk-7326`, `nota-hpal-4814` in
`docs/plans/ulduar-speedrun-study/facts/algalon.md`).

**Sums.** 36 of the 47 fell in 20 of the 150 three-tank pulls: 7 in 30 pulls. A dealer dead for a second costs 0.056 s of phase
one, so such a pull loses 11.8 s, the average pull 1.6 s (measured). Those pulls killed 14 of 20, the others 103 of 130: 0.4
kills in 30 by that alone, not proven (p 0.4); up to 1 with the seconds (guess).

**Replay** (42 pulls, A, B and C, 3,469 melee dodges): 62 stood within 10 yards at impact, today's rule replayed gives 62, the
kept spot 0. All 47 dead would have stood 15.1 to 17.9 yards away, none in a hole.

**Risk.** Melee may end just outside his reach when the tank drags him; the melee action brings them back after the impact. A
bot stuck on the way must search again: keep `ReleaseStalledWalk`.

**Start at** `src/Ai/Raid/Uld/Algalon/Classes/AlgalonActions.cpp:283` (`AlgalonCosmicSmashAction::Execute`; `_walk` already
holds the last spot, but nothing reads it as a goal) and `Jobs/AlgalonDodge.cpp:174`.

**Must move:** melee dead to Cosmic Smash after four or more flips, before Berserk: 7 in 30 pulls to 1 at most. All meteor
deaths before Berserk, 18 to 28 a window, to 14 or fewer. **Out** over 28 in 30, or if meteor-time deaths in Black Holes rise by
more than 3. Add the flip count (`algalon.dodge` changes per dodge) to `smash_waves` in `tools/botobs/bosses/algalon.py:4967`.

### Change 2: no Drain Soul on an under-star

**Now.** The line that tells the finishers when to stop takes off all damage still to tick, `PendingPeriodicHp`
(`Jobs/AlgalonScan.cpp:105`). It counts every tick left of Drain Soul's channel, fourfold on a target under 25%. One warlock
starts it, the sum says "nothing left to do", `ValidateUnderFinish` (`Jobs/AlgalonUnder.cpp:245`) drops the finish,
`StopCastsAtLine` (`:546`) cuts everyone's casts and the channel. The ticks are gone, the finish comes back, and it starts over.
Meanwhile the star falls only by its own 1% a second. Example (measured): 231 uld29, five bots on a star that needed 6%, from 18
to 8 s before the hit; it went off 6.2 s after the hit, three died, the pull wiped.

**Instead.** The target guard forbids channels that carry their own periodic damage or leech (Drain Soul) on a star that is an
under-star or being finished. The warlock then casts Shadow Bolt (guess), which the line reads correctly. Other stars and the
boss stay as they are; so does the sum, other dots rely on it.

**Source.** Our pulls, and the code above. The old polish log noted it twice, untried.

**Sums.**

| 150 three-tank pulls | Pulls | A star off 1 to 17 s after BB2 | Dead to it | Kills |
|---|---|---|---|---|
| Finish dropped by Drain Soul | 24 (A 5, B 13, C 6) | 13 | 19 | 13 |
| Not | 126 | 6 | 7 | 104 |

Late star p under 0.001, kills p under 0.01 (measured). By design with and without: A 80 and 82%, B 46 and 76%, C 50 and 89%. At
the others' rate the 24 pulls would kill 7 more: 1.4 in 30 at most.

**Replay** of 57 finishes in the last 16 s before BB2: without Drain Soul 42 of 43 reach the line before the cast, at 2.87% a
second beyond the drain; with it 7 of 14, at 1.27%. Shadow Bolts in its place cannot be replayed.

**Risk.** A star may die before the raid is hidden; the stop line stays and guards against that. Mind Flay ticks through a
second spell and was not seen to do this; leave it alone.

**Start at** `Classes/AlgalonMultipliers.cpp:93` (`AlgalonTargetGuardMultiplier::GetValue`, the Collapsing Star branch; the flag
belongs into the cached `StarSpell`). `MostlyPeriodic` lets channels through, so add a separate test.

**Must move:** stars off 1 to 17 s after BB2, 4 pulls in 30 to 2 at most; BB2 finishes that start three times or more, 9 to 3 at
most; B at 8 kills or more. **Out** if stars that die before BB2's shelter, or late ones, reach 8 in 30.

## 3. Order of building

Both in one round, nothing else beside them: different code, separate figures. No floor check needed.

Not now:

- **Who shoots stars.** Bots are picked by their id, not by what they do to a star: affliction 5.2k a second, shadow 4.9k,
  hunters 4.5k, arcane 3.0k, elemental 2.5k (measured). Test alone, after change 2.
- **Ranged walk back to their slot after each dodge,** 90% of it needless, perhaps 4 to 5 s of phase one (guess):
  `raid-positions`.
- **A tank dead to a Big Bang** in 13 of 150 pulls, 6 kills; mostly the nearest hole is 45 yards or more off: `raid-positions`.

## 4. Verdicts for the polish log (the lane writes them)

**Round 52, healing ahead: stays; the lost kills are not its doing.** Its log lacks two windows with it in: 219 (`0cbe79887`) 26
kills, 225 (`5f85eeacb`) 23, then 231 (`f7be4cbe4`) 19. Window 219 healed exactly like 231: a cast heal under way at 57% of his
hits, a tank dead within 4 s in 5 of 30, yet 26 kills (measured). Between `0a1cfda74` and `f7be4cbe4` his folder got only the
round itself, its fix and the area taunt; Ulduar's shared code did not change. What differed in 231 (measured):

- **Server load.** 32 gaps over 0.4 s between snapshots a pull in the first 175 s, 3 to 7 before. Damage a living dealer 1.7%
  lower in nearly every class, phase two at 301 s, not 294 to 298.
- **Healthstones,** 4.8 used a pull, 8.6 to 12.4 before. No link to kills proven: 15 of 22 without, 4 of 8 with.
- **Chance.** 19 of 30 against 98 of 120: p about 0.05.

**Proposal 22, two tanks and 19 dealers: failed, the third tank stays.** 14 kills (A 7, B 2, C 5). Phase two starts at 274 s,
about 25 s earlier, so the time does go to dealers, both how many and how long they live. But 76 tank deaths before Berserk
against 15 to 39 with three tanks, in 21 of 30 pulls, mostly from BB2's approach on. By P1+210 7.0 bots are dead, not 2.9. No
video raid has a third tank (sourced), but ours loses the raid without one.

## 5. For the user

No ruling is in the way, and no page or video is missing. For whoever runs the windows: ten seconds decide Algalon, so a loaded
server probably costs him kills (guess); pull him beside fewer raids.
