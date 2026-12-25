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

Round 3 is still to judge: its aims ("Next window must show") and back-outs are
in [history](history/malygos.md). Round 4 changed no strategy code.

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

## Round 4 (2026-12-25)

**Read**: `g-predict.PLAN.md` part 3; no new window. Phase 1 of the 30 valid
normal pulls at 25 of `9bf26f496` and the 30 of 2026-12-21, and of the 30 speed
kills and 30 normal pulls at 10 of `d0bdaba21`. 26 of the 56 on `9bf26f496`
froze 4-5 s and are left out.

**Asked**: heals ahead of Arcane Breath on his tank, for raids in lower gear,
unless a replay shows they save nobody.

**Replay**, as in Sartharion's Round 6 ([log](sartharion.md), scale included:
health 88% at item level 200, 73% at 183). His breath from its cast's start, the
explosion from its aura and his swings counted.

| Main tank dead in Phase 1, without / with heals ahead | 213 | 200 | 183 |
|---|---|---|---|
| normal, 25, 60 pulls | 2 / 2 | 3 / 3 | 5 / 5 |
| speed kill, 25, 30 pulls | 0 / 0 | 0 / 0 | 1 / 1 |
| normal, 10, 30 pulls | 0 / 0 | 0 / 0 | 0 / 0 |

The same with healing 20 and 40% weaker, healers slow to answer, no 25% button,
floors 25-70% and 0-2 healers ahead. Why:

- The breath's cast is 1.0 s, less than any heal, so an answer starts late.
- He was at full health before 93-98% of the breaths: a heal ahead has nothing
  to add.
- He died to a breath over his whole health (33-37k after a Power Spark), to
  two or more carriers blowing up at once or to an Arcane Storm on top, not
  between two heals.
- The explosion on him alone comes 5 s after the breath, and ordinary heals had
  him up by then.

**Decided**: left out in both Phase 1s; no strategy code changed. A heal ahead
would have cost 1-1.5 casts a minute at 213.

**Reader**: `--ahead`, `--ahead --window`: tank deaths to the breath, the health it
left, a cast heal under way, each beside the older builds' figures.

**Figures to compare** (`--ahead --window`): no tank dead within 4 s from 60% or
more in any set; the breath left him, lowest tenth and lowest, 39% and 21% on
`9bf26f496`, 45% and 18% in the speed kills, 63% and 37% at 10.

**Take it up again** if a pull shows him dead to a breath from under full health
with no cast heal under way.
