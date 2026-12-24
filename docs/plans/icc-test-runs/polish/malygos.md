# Polish log: Malygos (25N)

Trace slug `malygos`, raid `eoe` (25N, pools eoe1-eoe30, ilvl 213, design
A/B/C by (n−1) mod 3), DC scenario `eoe-malygos`: the raid drops at the
entrance's landing point and the main tank uses the Focusing Iris. Comps: 25
2 tanks, 5 healers. Reader `tools/botobs/bosses/malygos.py` (`--summary` runs
`--breath` and `--aggro`; `--guide` for the decision 354 tactics, `--sparks`,
`--brake`, `--tricks`, `--deaths`, `--speed` for the speed kill), tests in
`tools/botobs/tests/test_malygos.py`. Mechanics and decisions:
`docs/raids/eye-of-eternity.md`. Map 616 has no navmesh, vmaps or terrain:
every spot comes from the floor tiers in the boss doc, never navprobe.

## State

Two Phase 1s: the normal one, and at 25 the speed kill behind
`Playerbots.MalygosSpeedKill` (default 0, header key `malygos-speed-kill`).
Pulls of the two never share a window or a verdict. Both now hold Treants, Army
of the Dead and Shadowfiend for the Nexus Lords.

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

**Rejected:** the flank on his right (clockwise): a breath there would have
caught a stack member in 4.7% of P1 samples against 4.1% on the left. Victim
walks to the tank spot (the old rule): it dragged the cone through the stack.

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

**Compositions** on `d0bdaba21`, 25, 30 pulls: 26 kills, clean A 10, B 9, C 7
(eoe3, eoe6, eoe12), B's wipe eoe20. Not done: four pools at the burn in 5
of 30, 1 health in 3, a spark reached him in 22 of the 24 that burned. Three
Death Knights or two, always three warlocks. 10 plays the normal Phase 1.

**Open failures** on `d0bdaba21`, the first three answered in Round 3, untested:

1. 92 of 175 sparks reached him: 75 of 93 from the tank's side, 17 of 82 from
   the pool's.
2. 6 of 30 fell back at about 5:02 for want of sparks, 4 of them wiped.
3. Two or three pools at the burn leave him 16-25%, and the kill 1:30-2:10
   later than four do.
4. In 10 of the 24 burns no melee reached him before 50%: he stood 11-18 yd
   toward the tank, melee a median 24-30 yd off him (reach 22.8). 8 of the 10
   were released within 1.5 s of a Vortex landing, when he runs to the tank.
   Not answered: a 4 yd slide from a pool spot at −20 reaches him only while he
   stands within 7 yd of the centre.

**Done when** 8 of 10 pulls per design are clean kills with four pools or more
at the burn (three with two warlocks), no spark reached him before 50%, and
he enters Phase 2 at 1 health in most pulls.

**Rejected** (in the planner model): the pool spot at 16 yd (sparks freed there
reach his 12 yd in a second); freeing all sparks in one second; no side place
(2.6 sparks a pull still reach him against 0.2); a Death Knight stepping up to
chain a spark, or a warlock waiting for a second grip before he banishes at the
side place (no gain).

**Open questions:** none blocking.

## Round 3

**Read:** `w216-malygos-25n-job3.md` with its 30 traces (`616_64`-`616_93`,
`17981193*`), `w216-malygos-10n-job4.md`, `w217-malygos.md` (56 traces, 30
valid), `boss_malygos.cpp`, `Spell::EffectPullTowards`.

**Round 2's verdict:** the brake ending at 50% did what it should, and the
normal Phase 1 lost nothing (29 kills against 28). The speed kill ran in all 30
and kills whenever it burns (24 of 24); it burns too seldom with four pools.
Its Banish refreshes were on time, its back-out for sparks reaching him while
collecting (pool −18 to −20) triggered.

**Deaths by mechanic**, 25 speed kill: Arcane Storm 94 (5 pulls), Arcane Breath
14, Arcane Barrage 10, the explosion 7.

**Why sparks reached him** (`--speed`, positions at each grip):

- **Grips flew past him.** Death Grip pulls in a straight line at about 30
  yd/s; from ±45° to the pool spot that passes about 6 yd from him, and he takes
  the buff within 12. Of 46 grips passing within 8 yd, 21 fed him inside 1.5 s
  and 12 were noted as missed; of 105 that stayed 12 yd clear, none did. All
  the bad ones came from the tank's side.
- **Banish where they walk aimed too near**: `PlanWalking` clamped to 15.5-22 yd
  and the Banish landed at a median 13. 50 of the 62 on the tank's side were
  lost.
- **A loose spark does not stand still in a Vortex** (the plan said so): 9 of 9
  walked all 16 s, one from 103 yd to 11. Nobody banished those beyond 27 yd.
- **He lands on held sparks.** Every Vortex ends on the centre, but the regrip
  measured from where he had parked, up to 12 yd toward the tank. 12 sparks
  held at the pool spot lay 10-13 yd from the centre when he landed. A renewal
  with no Chains and no second warlock lets one drift 4-7 yd.

**Built** (user order 414 d-g):

- d: no grip whose flight passes within 14 yd of him unless it only moves away;
  a side place for sparks from the tank's side; Banish at 22-30 yd; before a
  Vortex every loose spark banished; regrip under 16 yd from him or the centre;
  a rune kept for Chains; at the release, sparks no ready grip can bring stay
  banished.
- e: `why=sparks` is gone; from 5:00 after the landing the release needs no
  number of pools.
- f: `MalygosHoldsSummons` and `malygos summon`, both strategies.
- g: 25 players only, conf text with it.

Reader: `--speed` and `sparks kept from him` name each spark's side, new checks
`grips clear of him` and `summons for the Lords`. Fixed: it took the speed
kill's bearing from where he was at his first lost health, 90° off in about ten
pulls, and failed `off-tank on the flank` for it (16 of 30; now 6, all of them
pulls that fell back).

**Planner model** (scratch Python, 160-300 pulls a setup; the old rules in it
lose 3.7-3.9 of 6.5 sparks a pull, the window 3.1 of 5.8). New rules, three
Death Knights: 96% with four pools, 0.2 sparks a pull reaching him, burn at
2:37. Two: 61% with four and the rest three but for a few, 0.7, 3:16. Expect
worse in the game.

**New spots** for the four bearings in State's order, all on the 266.10 tier.
navprobe cannot answer map 616; bots stood at r 20-25 all round in the traces of
both windows. The side places are for him on the centre and move with him,
within r 28; forward stands are capped at r 40, where every 30° sector has
samples.

| | pool r 20 | knights r 21 | side places r 23.5 |
|---|---|---|---|
| −135.95° | (754.06, 1281.27) | (754.04, 1280.27) | (733.85, 1289.86), (774.55, 1289.18) |
| +46.51° | (753.87, 1321.26) | (753.84, 1322.26) | (774.43, 1313.55), (733.74, 1312.48) |
| +134.45° | (734.40, 1301.46) | (733.40, 1301.47) | (742.84, 1321.73), (742.45, 1281.03) |
| −44.60° | (774.39, 1301.41) | (775.39, 1301.42) | (766.29, 1281.00), (766.00, 1321.70) |

**Next window must show**, setting on, 25: no `back why=sparks`; `grips clear of
him` passing everywhere; `to=side` grips followed by a `hold` within 3 s; far
fewer sparks reaching him than 92 of 175, the tank's side no worse than the
pool's; four pools at most burns. Either setting: `summons for the Lords`
passing, no explosion by a summon, `malygos summon` casting in P2.

**Back out or retune if:**

- Sparks gripped to a side place still reach him: `SPEED_KILL_SIDE_DISTANCE`
  23.5 to 26.
- Death Knights reach the side place too late (`grip` under 24 yd from him):
  `SPEED_KILL_FORWARD_FROM` 70 to 85.
- A Banish where they walk is late or out of reach: `SPEED_KILL_WALK_BANISH_NEAR`
  and `FAR` 22/30 to 20/26.
- Melee lose damage before 55%: pool spot −20 back to −18, knights to −19,
  `SPEED_KILL_MELEE_SLIDE` 7 to 5.
- Burns from 5:00 leave him over 30%: a question for the user, not a retune.
