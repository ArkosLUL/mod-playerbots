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

**The measure is kill time with the speed kill on** (decision 441, 2026-12-26):
pull to kill, 25N. The user is happy with the normal strategy: it stays.

### Normal Phase 1

**Fight model.** P1 to 50%: Arcane Breath (60072, 56272 at 10) is a 60°, 40 yd
cone on his victim; its 5 s aura then explodes (61079, 56279) for about 20k on
every ally within 10 yd of each carrier, summons included. He lands on one of
four bearings (−135.95°, +46.51°, +134.45°, −44.60°) and the layout rotates
onto it: tank +46, stack +12 (clamped to 15 yd from him), hunters −14, grip DK
+4.5, flank spot +12 and 24 yd to his left. Power Spark corpses carry 55852
for 60 s, pulsing 55849 (+50% damage) within 8 yd. P2 and P3 deaths are Arcane
Storm (61694), unavoidable, and Vortex. Floor: 266.10 out to r 29, 267.25 from
30.5 to 47.5, 268.25 to the 55.5 edge.

**Compositions, 30 pulls each:**

- 25 on `9bf26f496`: 29 kills, clean A 10, B 10, C 9 (eoe18 to the enrage),
  median 6:25, no death. By the count it passes the done rule; by `--guide`
  not, see below.
- 25 on `3d49bc45e`, the held summons in: 57 of 60 clean, all kills, medians A
  6:04, B 6:15, C 6:21.
- 10 on `d0bdaba21`: 26 kills, clean A 10, B 8, C 8, median 8:04.

**Open failures**, by pulls missed on `9bf26f496`:

1. A summon takes the breath and blows up on the raid: 7 of 30, 20-21 hit in
   five of them. Answered by 414 f, built in Round 3.
2. DPS threat cap 15/30 (10 players 21/26 traces), nearly all moments in the
   first 20 s after he lands; one melee died to his breath right after one
   (eoe18, 0:15). `MALYGOS_THREAT_CAP` stays 0.90 (settled after window 223).
3. Pool shift 1/28 (10 players 7/20), off-tank on the flank 1/30.

**Fixes in place:** round 1 (worked): flank spot for the off-tank, breath
carriers and stray victims; DPS threat brake 90/80% (`malygos.brake`); Tricks
only onto the main tank; damage dealers into Power Spark pools; tanks off grip
duty. Round 2 (worked): the brake ends at 50%. Round 3: the held summons.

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
10-man check), with every `--guide` check passing in every pull it applies to.

### Speed kill

How it runs: the boss doc's "P1 — the speed kill" and "After the burn"; why
and against what: `docs/plans/malygos-speed-kill/`.

**The user's, not to retune:** the strategy (sparks held, freed on one spot at
about 55%, one burn) and the setting stay; three pools or more before the
burn, from five minutes on whatever there is (414 e); Bloodlust and every
damage cooldown, melee included, in the burn; cooldowns of 90 s or less from
the pull; sparks collected from the start and banished far from him (414 d);
Treants, Army of the Dead, Shadowfiend, Feral Spirit and Fire Elemental never
in Phase 1 or the burn (414 f); without a Death Knight or two warlocks, and
always at 10 (414 g), the normal Phase 1, the first said to a real player in
raid chat. 1 health before Phase 2 is a means (441).

**Where the time goes**, medians of 30 pulls on `dda78e56e`, 5:07 in all:
landing to release 171 s, set by the fourth spark (it appears 130-150 s after
the landing); release to untouchable (T0) 29 s, fixed; T0 to the last add dead
71 s; from there 23 to 26 s, the script's, plus Phase 3 when he has health
left.

**Compositions** on `dda78e56e`, 25, 30 clean kills of 30:

| | kill | four pools at the burn | 1 health | burned before Vortex 3 | sparks that reached him |
|---|---|---|---|---|---|
| A | 5:18 | 9 of 10 | 7 | 6 | 7 of 48 |
| B | 4:56 | 9 of 10 | 7 | 7 | 8 of 51 |
| C | 5:24 | 8 of 10 | 0 | 8 | 3 of 46 |

All have three warlocks and two Death Knights for the sparks (A's third is its
off-tank). C has nine ranged damage dealers, not ten. 10 plays the normal
Phase 1.

**Open failures**, by seconds, on `dda78e56e`:

1. The adds live 71 s, 26% of the ranged's time in the pools. Round 6,
   untested.
2. 9 of 30 burn after the third Vortex, 5:55 against 4:58. In 4 the fourth
   spark was lost with both Death Grips spent.
3. Three pools in 4 of 30 burns: 6:18.
4. C's burn leaves 0.3-5.5% with four pools: 113 s from T0 to the kill, not
   97.
5. A flight that parks the long way round: 11 s in eoe23. Round 6, untested.
6. No kill time seen from these: `DPS threat cap` fails 7 of 30, `Banish
   refreshed in time` 9 of 30.

**Fixes in place, worked:** Round 3's side places, flight clearance,
five-minute burn and held summons; Round 5's Chains rule, spent spark, wait
for a fourth and opening threat brake.

**Rejected:**

- Phase 1, in the planner model: the pool spot at 16 yd (sparks freed there
  reach his 12 yd in a second); freeing all sparks in one second; no side
  place; a warlock waiting for a second grip at the side place.
- Burning sooner with three pools: about 30 s won, 85 lost in Phase 3.
- Freeing the sparks before the fourth is gripped: 3 s won, a missed grip
  costs 80, and half the burns have no second to spare.
- All ranged on Scions first: 44 s in the replay against 42 for every second
  one.

**Open questions** (none blocking), for the next round if late burns stay near
a third:

- A druid roots a loose fourth spark: about 55 s in each of 4 pulls, but only
  two or three had a grip back in time, and it is a new duty.
- A's off-tank Death Knight as a third spark gripper, from his flank spot: it
  changes his job.

## Round 6 (2026-12-26)

**Read:** round 5's 30 pulls on `dda78e56e` (`616_32`-`616_61`, stamps
1798274826 to 1798274870), the boss script, the plan
[malygos-r6-tactics](plans/malygos-r6-tactics.md) and its replay, run again.

**Round 5's verdict:** met, everything stays.

| | aim | now |
|---|---|---|
| four pools at the burn | 8 of 10 | 26 of 30 (A 9, B 9, C 8) |
| burn before the third Vortex | half | 21 of 30 (A 6, B 7, C 8) |
| renewals losing 4 yd or more | under 5% | 2 of 71 |
| sparks that reached him | under 25 in 233 | 18 of 145, same share as 29 |
| a breath on five or more in the first 30 s | none | none |
| 1 health in most A and B pulls | | 7 and 7 of 10 |

Back-outs, none met: all 5 spent sparks were dead within 0.6 s, 4 of the 5
burns had four pools; 8 of the 9 burns after the third Vortex got four; no
Banish ended during a Vortex; 55% at 2:08 (2:13). The two parts under question
stay: a spent spark's pulls kill 317 s after the landing, the four that lost
the fourth with no grip left 353, and three pools burned at once would take
about 405.

**Picked:** the 71 s the adds live. Their 6.1M health needs about 25 s from
four pools, but 43% of the ranged stood in none by T0+7 and nearly all left by
T0+15. Two causes, both in the traces and the code:

- At T0 the speed kill is over while `GetMalygosPhase` answers Phase 1 for up
  to 500 ms, so the normal Phase 1's places went out: 128 walks by ranged.
- The first bubble lands at T0+10 and `malygos seek bubble` took the rest.

**Built**, setting on and after a burn only:

1. Ranged hold the burn spot while a pool is up, then stand, or walk under the
   nearest Scion (20 yd ring) when nothing is in reach. No bubble before T0+50
   or over 50% health. Healers: only a bubble within 36 yd of the burn spot.
   The only new walk is the one to a Scion: standing there hits nothing.
2. Every second ranged takes a Scion first.
3. The flight parks at the first drake's bearing; at 1% or less when Phase 3
   starts, only Flame Spike.

Two things the plan did not have: a ranged bot that went under 50% stays on
the bubble rule until 80% (while no bubble is up it keeps its place), and a druid or shadow priest with its summon ready
takes a Lord first, or 414 f's summons would go on a Scion they cannot reach.

Replayed again with the 50% rule in: 115 of 290 ranged get there by T0+50 (62
before T0+32), which costs 1 s: last add at 43.5 s, 48 with pools worth 55%.

Reader: `--speed` ends with the last Lord and last add after T0, the ranged's
share in three pools, deaths by T0+50 and Phase 3's length. New note
`malygos.sk.out`.

**Next window must show**, setting on, 25, 30 pulls:

| | now | must be |
|---|---|---|
| last add dead after T0, median | 71 s | 50 or less (replay 42-48) |
| ranged in three pools or more, T0+2 to T0+28 | 26% | 70% or more |
| kill, median | 5:07 (A 5:18, B 4:56, C 5:24) | about 4:40 (A 4:52, B 4:30, C 5:02) |
| he dies after Phase 3 starts at 1 health | 0.7 s, eoe23 11.6 s | within 2 s in every pull |

**Back out:**

- 1, if the last add dies at a median T0+60 or later, or more than 3 of 30
  pulls lose a ranged or healer between T0 and T0+50.
- 2, if the last Lord dies after T0+35 (24 now) while the last add misses
  T0+50.
- 3, if a drake dies in the first 7 s of Phase 3.

**Places** (map 616, height 266.1): the burn spot, already in use, and the
ring 20 yd from (754.395, 1301.27); bots stood on all 36 of its 10° bearings
in these pulls. The flight ring, 45 yd at 261.1, is today's.
