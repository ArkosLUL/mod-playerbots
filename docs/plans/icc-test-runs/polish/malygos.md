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

**Where the time goes**, 30 pulls on `eda8d51cc`, median 4:38, average 5:05:
landing to release 145-166 s in a burn before the third Vortex, 192-239 s in
one after it; release to untouchable (T0) 30 s, fixed; T0 to the last add dead
40 s; from there 25 s, the script's, plus 45-133 s of Phase 3 when he has
health left. The fourth spark appears at 130-149 s and walks 11.

**Compositions** on `eda8d51cc`, 25, 30 clean kills of 30:

| | kill | four pools at the burn | 1 health | burned before Vortex 3 | pulls a spark reached him in before 50% |
|---|---|---|---|---|---|
| A | 4:34 | 9 of 10 | 7 | 6 | 4 |
| B | 4:48 | 7 of 10 | 6 | 7 | 2 |
| C | 4:46 | 9 of 10 | 4 | 6 | 4 |

All have three warlocks and two Death Knights for the sparks (A's third is its
off-tank). C has nine ranged damage dealers, not ten. 10 plays the normal
Phase 1.

**Open failures**, by seconds, on `eda8d51cc`:

1. 11 of 30 burn after the third Vortex, 5:44 against 4:19. In 8 the third
   spark was fetched late, so no grip was back for the fourth. Round 7,
   untested.
2. Two or three pools in 5 of 30 burns: 5:29 to 8:04. In two a pet stunned
   the fourth spark in mid grip, in one no warlock reached its side place.
   Round 7, untested.
3. Melee out of his reach until the second Vortex in 7 of 30: 4 to 22 s in 3
   of them. Round 7, untested.
4. He is 10 yd or more off the centre in 8 burns, which then need 4.1-5.1 s
   from the burn to 50%, not 2.4: for `raid-positions`, not needed now.
5. No kill time seen from these: `DPS threat cap` fails 9 of 30, `Banish
   refreshed in time` 10 of 30.

**Fixes in place, worked:** Round 3's side places, flight clearance,
five-minute burn and held summons; Round 5's Chains rule, spent spark, wait
for a fourth and opening threat brake; Round 6's adds fought from the pools,
Scions for every second ranged and the flight that parks at the first drake.

**Rejected:**

- Phase 1, in the planner model: the pool spot at 16 yd (sparks freed there
  reach his 12 yd in a second); freeing all sparks in one second; no side
  place; a warlock waiting for a second grip at the side place.
- Burning sooner with three pools: about 30 s won, 85 lost in Phase 3.
- Freeing the sparks before the fourth is gripped: 3 s won, a missed grip
  costs 80, and half the burns have no second to spare. Releasing when it
  appears, 10 s sooner: 8 s with three pools cost 5% health.
- A longer melee slide in the burn: 7 yd reaches him in few of the 8 burns
  and leaves the pools.
- All ranged on Scions first: 44 s in the replay against 42 for every second
  one. Spreading them over the Scions: 0.2 to 3 s.

**Open questions** (none blocking):

- Pulling while he flies under 90 yd out, not at a side point, lands him 10 s
  sooner in 18 of 30 pulls. The test tool clicks the Focusing Iris, not this
  strategy, and the fight itself stays as long. Should it wait?
- If late burns stay near a third: a druid roots a loose fourth spark (a new
  duty), or A's off-tank Death Knight becomes a third gripper (his job
  changes).

## Round 7 (2026-12-26)

**Read:** round 6's 30 pulls on `eda8d51cc` (`616_1`-`616_30`, stamps
1798281718 to 1798281759), the boss script, the plan
[malygos-r7-tactics](plans/malygos-r7-tactics.md) and its replay, run again.

**Round 6's verdict:** met, everything stays.

| | aim | now |
|---|---|---|
| last add dead after T0, median | 50 s | 40 s |
| ranged in three pools or more, T0+2 to T0+28 | 70% | 98% |
| kill, median | 4:40 (A 4:52, B 4:30, C 5:02) | 4:38 (A 4:34, B 4:48, C 4:46) |
| he dies after Phase 3 starts at 1 health | 2 s | 0.4-1.6 s, 17 pulls |

B missed its own figure by three burns with three pools. No back-out met: no
ranged or healer died by T0+50, and the last Lord by T0+33 at the latest.

**Picked:** the Death Grips before the burn, not the burn. The third spark
is banished on its way just before the second Vortex. After the landing both
grips are ready, but `PlanHeld` moved the warlock and the Death Knight only
in the Banish's last 10 s, unless he happened to stand in reach:

| third spark fetched, s after he landed | pulls | burn after Vortex 3 |
|---|---|---|
| by 123, or already on the spot | 18 | 3 |
| 127 to 165 | 12 | 8 |

**Built**, setting on only:

1. **Bring it at once** (`BringsNow`). Warlock and Death Knight walk when the
   grips are ready, up to 15 s sooner than today and to the same places.
   Further than 34 yd from its side place (6 pulls, 34 to 50) the spark is
   freed with the Death Knight waiting there and gripped as it walks in
   (`WalkInRoute`).
   From the second landing on, no grip for a spark on the pool spot 14 yd or
   more out. A warlock steps to a side place out of his reach while the spark
   is on its way there (eoe26: 31 yd, spark lost, 6:13).
2. **No pet stun**: Intercept, Gnaw and Charge off autocast until the burn.
   Two things the plan did not have: Swoop too, the Charge of flying hunter
   pets (none in these pulls), and `toggle pet spell` blocked meanwhile, since
   it switches an unholy Death Knight's Gnaw on again every 5 s.
3. **Melee slide 14 yd, not 7**, until 55%. The walk has a reason: standing at
   25 yd they hit nothing for 45 s.

Two claims of the plan are off, neither changes the build. A pet explains 6
of the 8 missed grips, not 7: in eoe27 the spark had stopped 0.4 s before the
Charge, so both of its misses have another cause. And the walk into reach
takes 0.8 to 4.5 s, not 3.3: eoe25 comes 1.2 s later than replayed, still 3 s
inside the release window.

Reader: `--speed` counts missed grips and those a pet hit, and gives his
health and place at the second Vortex and when each spark held away was
gripped. New note `malygos.sk.pets`.

**Next window must show**, setting on, 25, 30 pulls:

| | now | must be |
|---|---|---|
| third spark gripped by 128 s after he landed, or already on the spot | 20 | 27 |
| burns before the third Vortex | 19 | 25 |
| missed grips | 8 | 2 or fewer |
| 63% or less at the second Vortex | 23 | 28 |
| kill, median and average | 4:38, 5:05 | about 4:21 and 4:27 (A 4:26, B 4:15, C 4:24); at half effect 4:27 and 4:46 |

**Back out:**

- 1, at 19 or fewer burns before the third Vortex, or if a spark freed at a
  landing reaches him in more than 2 of 30 pulls.
- 2, if 6 or more grips are missed.
- 3, if his breath hits melee, or `DPS threat cap` fails in more than 9 of 30.

**Places** (map 616, height 266.1): only the melee's is new, on the line from
the pool spot to him, 6.7 to 7.4 yd from (754.395, 1301.27). Bots on foot
stood on all 36 of its 10° bearings from 6 to 18 yd out in these pulls.
