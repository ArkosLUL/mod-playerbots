# Polish log: Malygos (25N)

Trace slug `malygos`, raid `eoe` (25N, pools eoe1-eoe30, ilvl 213, design
A/B/C by (n−1) mod 3), DC scenario `eoe-malygos`: the raid drops at the
entrance's landing point and the main tank uses the Focusing Iris. Comps: 25
2 tanks, 5 healers. Reader `tools/botobs/bosses/malygos.py` (`--summary` runs
`--breath` and `--aggro`; `--guide` for the decision 354 tactics, `--sparks`,
`--brake`, `--tricks`, `--deaths`, `--speed` for the speed kill, `--ahead` the
breaths on the tank), tests in
`tools/botobs/tests/test_malygos.py`. Mechanics and decisions:
`docs/raids/eye-of-eternity.md`. Map 616 has no navmesh, vmaps or terrain:
every spot comes from the floor tiers in the boss doc, never navprobe.

## State

Two Phase 1s: the normal one, and at 25 the speed kill behind
`Playerbots.MalygosSpeedKill` (default 0, header key `malygos-speed-kill`).
Pulls of the two never share a window or a verdict. Both now hold Treants, Army
of the Dead and Shadowfiend for the Nexus Lords.

Round 5 is still to judge, by its "Next window must show" below. The normal
Phase 1's part of Round 3, the held summons, has no pull with the setting off.

### Normal Phase 1

**Fight model.** P1 to 50%: Arcane Breath (60072, 56272 at 10) is a 60°,
40 yd cone on his victim; its 5 s aura then explodes (61079, 56279) for
about 20k on every ally within 10 yd of each carrier, summons included. He
lands on one of four bearings (−135.95°, +46.51°, +134.45°, −44.60°) and the
layout rotates onto it: tank +46, stack +12 (clamped to 15 yd from him),
hunters −14, grip DK +4.5, flank spot +12 and 24 yd to his left. Power Spark
corpses carry 55852 for 60 s, pulsing 55849 (+50% damage) within 8 yd. P2 and
P3 deaths are Arcane Storm (61694), unavoidable, and Vortex. Floor: 266.10
out to r 29, 267.25 from 30.5 to 47.5, 268.25 to the 55.5 edge.

**Compositions, 30 pulls each:**

- 25 on `9bf26f496`: 29 kills, clean A 10, B 10, C 9 (eoe18 to the enrage),
  median 6:25, no death. By the count it passes the done rule; by `--guide`
  not, see below.
- 10 on `d0bdaba21`: 26 kills, clean A 10, B 8, C 8, median 8:04.

**Open failures**, by pulls missed on `9bf26f496`:

1. A summon takes the breath and blows up on the raid: 7 of 30, 20-21 hit in
   five of them. Answered by 414 f, built in Round 3, untested.
2. DPS threat cap 15/30 (10 players 21/26 traces), nearly all moments in the
   first 20 s after he lands; one melee died to his breath right after one
   (eoe18, 0:15). Round 1's back-out, `MALYGOS_THREAT_CAP` 0.90 to 0.85, is
   due once the normal Phase 1 may change again.
3. Pool shift 1/28 (10 players 7/20), off-tank on the flank 1/30.

**Fixes in place:** round 1 (worked): flank spot for the off-tank, breath
carriers and stray victims; DPS threat brake 90/80% (`malygos.brake`); Tricks
only onto the main tank; damage dealers into Power Spark pools; tanks off grip
duty. Round 2 (worked): the brake ends at 50%. Round 3, untested: the held
summons.

**Rejected:** heals ahead of the breath, in both Phase 1s (Round 4: they save
nobody at item level 213, 200 or 183). The flank on his right (clockwise): a
breath there would have caught a stack member in 4.7% of P1 samples against
4.1% on the left. Victim walks to the tank spot (the old rule): it dragged the
cone through the stack.

**User answers in force** (decision 354, `icc-test-runs.PLAN.md`): (a)
non-tank damage dealers shift into a Power Spark pool near him, the corpse
moved up to 5 yd toward him, only outside the breath cone and 15 yd from the
tank spot, in melee reach for melee; casters take one out of melee reach
without the melee; healers, tanks, the grip DK and hunters stay put. (b) The
off-tank stands on a flank spot about 24 yd from the stack. (c) In P1 DPS
threat stops at 90% of the main tank's (lane may tune). (d) Tricks of the
Trade only onto the main tank. (e) Anyone but the main tank who takes the
breath or holds his aggro goes to the flank spot until the explosion is over.
2026-12-24: the threat brake ends at 50%; 414 f, the held summons.

**Done rule:** the general one (8 of each design's 10 pulls clean, then the
10-man check), with every `--guide` check passing in every pull it applies
to.

### Speed kill

How it runs: the boss doc's "P1 — the speed kill"; why and against what:
`docs/plans/malygos-speed-kill/`.

**The user's, not to retune:** 1 health before Phase 2; three pools or more
before the burn, but from five minutes on whatever there is (414 e);
Bloodlust and every damage cooldown, melee included, in the burn; cooldowns of
90 s or less from the pull; sparks collected from the start and banished far
from him (414 d); Treants, Army of the Dead, Shadowfiend, Feral Spirit and Fire
Elemental never in Phase 1 or the burn (414 f); without a Death Knight or two
warlocks, and always at 10 (414 g), the normal Phase 1, the first said to a
real player in raid chat. Ideas for a burn that falls short go to the user.

**Compositions** on `7a4835dc6`, 25, 47 pulls read (18 / 15 / 14):

| | kills | four pools at the burn | 1 health | burned before Vortex 3 |
|---|---|---|---|---|
| A | 18 of 18 | 12 of 18 | 8 | 8 |
| B | 13 of 15 | 5 of 13 | 6 | 3 |
| C | 14 of 14 | 4 of 14 | 0 | 3 |

All have three warlocks and two Death Knights for the sparks (A's third is its
off-tank). C has nine ranged damage dealers, not ten: its four pools take 49.0%
off him against 52.8. 10 plays the normal Phase 1.

**Open failures** on `7a4835dc6`, the first three answered in Round 5, untested:

1. Three pools or fewer in 24 of 45 burns: the kill 2:16 later, 1 health in 1.
2. 46 of 233 sparks reached him, in 27 of 45 burns; 30 of 114 from the tank's
   side, 16 of 119 from the pool's.
3. Both wipes: one Arcane Breath on the raid walking to the pool spot (21 and
   16 hit, 0:20 and 0:27). A damage dealer held him in the first 20 s of many
   pulls; `DPS threat cap` fails 24 of 47 (A 2, B 12, C 10).
4. Four pools without 1 health: 6 of 19 burns no stall touched, 0.3-5.5 s
   short. 4 of the 6 released at a Vortex landing (2 of 6 there reach it, 11 of
   13 elsewhere). In 12 of 45 burns no melee reached him before 50%.
5. 16 deaths to Arcane Barrage after Phase 1, 7 pulls, not traced.
6. Three healers died to the tank's own explosion 4-5 s into a Vortex
   (`616_174`, `616_206`): likely the mechanic.
7. `Banish refreshed in time` 36 of 45: one late refresh of five fails it, and a
   late one costs about 1 yd.

**Fixes in place, worked:** Round 3's side places, flight clearance (no grip
past him in 45 pulls), five-minute burn and held summons (none before the
Lords in 47 pulls).

**Done when** 8 of 10 pulls per design are clean kills with four pools or more
at the burn (three with two warlocks), no spark reached him before 50%, and
he enters Phase 2 at 1 health in most pulls.

**Rejected** (in the planner model): the pool spot at 16 yd (sparks freed there
reach his 12 yd in a second); freeing all sparks in one second; no side place
(2.6 sparks a pull still reach him against 0.2); a warlock waiting for a second
grip before he banishes at the side place (no gain). A Death Knight stepping up
to chain was rejected there too and is now in for renewals before a Vortex: the
pulls show what the model missed, 5 of 6 out of his reach lost 7 yd.

**Open questions** (none blocking):

- A's off-tank Death Knight as a third spark gripper, from his flank spot? He
  had a grip ready for 5 of A's 6 lost fourth sparks. Recommended only if A
  still burns with three pools after Round 5, since it changes his job.
- The three ideas for a burn that falls short, with their worth on these pulls:
  the plan's Test pulls. None recommended before Round 5 has a window.

## Round 5 (2026-12-25)

**Read:** the 47 pulls of `7a4835dc6` with the setting on (`616_66`-`616_340`,
stamps 1798192854 to 1798194768), an analyst's report on them, `spell_dk.cpp`,
`spell_warlock.cpp`, the spell data of Banish and Chains of Ice.

**Round 3's verdict** (speed kill): no `why=sparks`, no grip past him, no summon
before the Lords: met. Sparks reaching him 46 of 233, from 92 of 175: met. Four
pools at most burns: A only (12 of 18, B 5 of 13, C 4 of 14). Tank side no worse
than the pool's: not met. Its back-outs' counts are there (15 of 94 sparks
gripped to a side place later reached him, 18 of 96 side grips came under 24
yd), but the causes below explain the losses, so no constant moved. Round 4
changed no code.

**What keeps 31 of 45 burns past the third Vortex:** the fourth spark, every
time. Health, the 12 s rule and the raid's places block none.

- 12 of 31 had lost one of the first three. **The cause of the largest group:**
  a renewal before a Vortex skipped Chains of Ice because the aura of an older
  one was still there. It slows 95% and loses 10% each second, so after 2 s it no
  longer holds:

  | At the renewal | renewals | lost 4 yd or more |
  |---|---|---|
  | a new Chains | 131 | 5 |
  | Chains 2-10 s old, a knight in reach | 12 | 9 |
  | none, no knight in reach (side places) | 6 | 5 |

- In 17 of the other 19 the fourth came with three warlocks holding and too few
  grips ready (19 of 31 had none). Nobody restrained it, so the raid killed it
  off the spot or it reached him.
- 24 of 31 released within 3 s of the landing, 17 with three pools or fewer:
  after a Vortex the code waited for a fourth only while one was already walking.

**The warlock deaths:** `616_190`, `616_279`, one breath on the whole clump. The
tank's first Taunt only drew level with the damage dealers, and one at 90% kept
swinging and passed him.

**Built**, speed kill only:

1. Chains count while they slow 80% or more. A renewal under 16 yd from him waits
   for Chains or a second warlock until 6.5 s before the Vortex. A knight steps
   up to 8 yd (5.4 for a side place): the only new walk, for sparks he cannot
   reach from his place.
2. A loose spark with no free warlock: the holder of the spark nearest him on the
   pool spot banishes it, which frees his own, and the raid kills that one.
   Replayed on the 31 late burns (positions up to the swap only): a swap in 19,
   10 of them for a release before the third Vortex; 14 of the 24 that burned
   with three pools or fewer get one.
3. After a Vortex that came 30 s or more into the hold (was 40) it waits for four
   until 15 s before the next, then takes three; with a pool among the three and
   no spark walking, at once. 14 of 45 pulls reached 55% 0-5 s before the second
   Vortex: that one must not count, or six of the late burns would have gone
   with three before the third. A pool counts with 25 s left, was 30.
4. Threat brake 50/40% for 20 s after he lands.
5. With a pool up, a spark held off the pool spot is fetched even while another
   walks in: the pool's 60 s are running.

Reader: `--speed` names spent sparks and the renewals that lost ground.

**New stands** (z 266.10, r 19.4; they move with him): a knight chaining at a side
place, for the four bearings in history's order: (749.21, 1282.57), (758.96,
1282.41); (758.77, 1320.18), (749.03, 1319.92); (735.66, 1306.32), (735.57,
1296.57); (773.21, 1296.53), (773.14, 1306.28).

**Next window must show**, setting on, 25: `free why=swap` in most pulls whose
fourth comes with no grip ready; four pools in 8 of 10 burns (was 21 of 45);
half the burns before the third Vortex (was 14 of 45); renewals losing 4 yd or
more under 5% (was 20 of 154); sparks reaching him under 25 in 233; no breath on
five or more in the first 30 s; 1 health in most A and B pulls. C may stay short.

**Back out or retune if:**

- A spark freed by a swap reaches him or is not killed within 4 s in more than 1
  of 10 swaps: `SPEED_KILL_SWAP_LAND_MS` 4500 to 6000; still so, take 2 out.
- Swaps end with three pools or fewer in more than half: `SPEED_KILL_POOL_LEFT_MS`
  back to 30000, so only the sure ones are made.
- The wait after a Vortex brings a fourth in under 3 of 10: take 3 out.
- Renewals miss their time before a Vortex (`free why=end` during one) more than
  now: `SPEED_KILL_VORTEX_UNCHAINED_MS` 5000 to 7000.
- 55% comes over 10 s later than the median 2:13: `SPEED_KILL_OPENING_MS` 20000
  to 12000.
