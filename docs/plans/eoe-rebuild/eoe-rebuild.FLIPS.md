# Malygos: what flip-flops, and the fix of each

Work list of round 2 ([plan](eoe-rebuild.PLAN.md)). From 75 valid pulls: 30 normal at 25 (`3d49bc45e`), 15 normal at 25
(`f293774de`), 30 speed kills (`be4cc1a46`). Counts are a pull, summed over the raid, by `eoe_jitter.py`; causes come from
samples of 6 to 10 pulls. Names below are those of the old code, before round 1. The full report with tick by tick examples
(`jitter-causes.md`) and its scripts are in `build-toc-wt/perf/_pmon/eoe-refs/`.

## Why two movers alternate

`MovementAction::MoveTo` returns false for an order equal to the standing one (`IsDuplicateMove`). The engine takes that as
"did nothing" and runs the next mover, whose order replaces the first. On the next tick the first order is new again: a swap
every 0.1 to 0.5 s. The fix is to block the second mover while the first owns the bot (`e.Block` with `Family::Reach`,
`Family::SetBehind`, `Family::TankFace`, `Family::Charge`). Returning true for the first instead would stop the bot casting.

## Fix, one commit each, in this order

| # | What alternates | Now | Aim | Fix |
|---|---|---|---|---|
| 1 | Phase 2 melee: `set behind`, then `reach melee` back. The Nexus Lord slides on a hover disk while his own `isMoving()` says no, so `SetBehindTargetAction` walks to where he was | normal 3.3 goal flips, 13.5 turnbacks; 49% of the walks begun while he slides turn round within 2 s, 21% of the others | under 6 turnbacks | block `SetBehind` and `TankFace` while the target's vehicle base moves. Check first that the disk reports moving (its spline); if not, compare the Lord's places over time |
| 2 | Phase 1 melee and ranged: stack spot, Power Spark pool, stack. `FindPowerSparkPool` judges each corpse again every tick from where Malygos is, and he is walking | normal 9.2 false starts, 109 yd walked, ranged casts broken. All 92 looked at began while he moved, none of 107 entries while he stood | under 1 | latch the corpse per bot and keep it while its spot is usable. Leaving stays immediate. While he moves take a new one only if it will still do when he stops: at least not in a Vortex and not on his path. Waiting until he stands is the simple form, but it delays 139 good entries in 10 pulls, which is lost damage: weigh both |
| 3 | Phase 1 main tank: `malygos position` against `reach melee`, `reach spell` and Charge, all through each Vortex, when Malygos has no victim. `Phase1BossVictim` blocks Reach only while the tank is his victim | normal 24, in 30 of 30 pulls; speed kill 5.1 | under 1 | block Reach and Charge for the main tank also while Malygos has no victim, and in the speed kill while another tank is his victim |
| 4 | Phase 2: `malygos avoid surge of power` against `malygos seek bubble` | 4 of 30 pulls, 17 s each, the bot unsheltered beside the beam | none | the boss doc settles it: the bubble comes first, the dodge is only for a bot that cannot reach one. So the dodge keeps quiet while the bot has an open bubble to go to |
| 5 | Phase 2 melee: `malygos board disk` against `reach melee` and `set behind` | speed kill 7.6 in 26 of 30 pulls, 191 of 227 of them enhancement shamans; normal 1.4 | under 1 | block Reach and SetBehind for a melee bot while the conditions of the free disk row hold |
| 6 | Phase 2 ranged: Scion, other Scion, back. Taking and keeping use the same reach, and the Scions circle on that line (31.5 to 33.5 yd) | normal 2.7 | under 0.5 | keep the living current one, take another only when it is at least 3 yd inside reach |
| 7 | Phase 2 healers: Nexus Lord, other Lord, back, by the generic `dps assist` | normal 2.4 and 0.7 | under 0.5 | block `DpsAssist` for a healer whose target is a living Lord or Scion |
| 8 | Phase 3: a raider whose drake died plays Phase 1 at height 0, since `GetMalygosPhase` answers P1 for anyone on foot | main tank, 6 of 30 pulls, up to 261 goal flips | none | answer P3 while drakes fly, so that he stands still. Check that no row, rule or note of Phase 3 then misreads a bot without a drake |
| 9 | Phase 2 pets: while no Nexus Lord is up, the owner stops his pet again on every tick, which also resets its AI. Found by reading in round 1, not counted in a trace | not measured | one stop per change | stop the pet once, when the last Lord dies or the bot takes no Lord |
| 10 | Phase 2 melee: `set behind` leads past 30 yd from the centre, `malygos position` walks him back in | 4.1 turnbacks in 10 pulls of normal, found in round 2 | under 0.5 | `set behind` blocked when the nearer spot behind the target lies past 30 yd |

## Built in round 2, and when to take a fix out

Each is its own commit on `rr/eoe`. 2, 3, 4, 7, 8 and 9 revert cleanly, 1, 5, 6 and 10 by hand.

| # | Commit | Take it out if |
|---|---|---|
| 1 | `2b219997a` | stays. Window 270: 14.4 turnbacks a pull (old 17.4), of which 10.1 (13.6) follow a Lord whose disk slides past, so the aim of 6 was too low; time in reach is the same, 61% |
| 2 | `c1c6e0f31` | the damage dealers' share of time in a pool falls by over 5% (replay: 2.5%, 0.8 false starts a pull) |
| 3 | `b65b775c7` | the main tank is over 5 yd off his spot in more than 3 of 10 pulls when Malygos takes a victim again |
| 4 | `311ecd24b` | hits by the Phase 2 Surge rise |
| 5 | `6b0b2fec0` | a bot stands beside a free disk over 3 s without boarding |
| 6 | `b0e3b3d01`, then `762878f16` | the margin did not help (2.6 a pull, old 2.7) and cost time in reach, so round 3 replaced it. Take that out if ranged casts on Scions fall by over 5%, or more speed kills miss T0+54 |
| 7 | `08d35c30f`, `889d2363d` | healers stay on a target they should have left |
| 8 | `ed64b2a6d` | any bot reads Phase 3 outside it |
| 9 | `9cd601ab5` | pets pull something or get lost |
| 10 | `9020e2206`, `772f188f1` | melee damage on Lords falls by over 5% |

Still possible: a pool at the edge of the breath cone or of the 25 yd stack limit has no margin and may be left and retaken.

## Leave as it is

- Phase 1, Malygos, Power Spark, Malygos (19): the spark died in 182 of 215 cases looked at and reached him in 25; the rest are
  a Death Knight's Death Grip and Chains, and one spark out of reach. No bot left a living spark for a nearer one. In a trace a
  killed spark keeps its health, so it shows its death only by standing still.
- Phase 2, tank `malygos position` against `reach melee`, and `reach melee` against `reach spell`; ranged `malygos position`
  against `malygos seek bubble`: both orders lead the same way.
- The Death Knight's walk to the grip spot and back; rogues' Killing Spree (their "turnbacks" in Phase 1); a new bubble when
  one shrinks.
- Phase 2, tank: Nexus Lord, other Lord, back (1.5 a pull, old 1.0): he picks up a loose Lord.
- Phase 3 on the drake: no flip. The threat brake: its 90 and 80% are the margin.

## What the window after round 2 must show

The "Aim" column, no new pair above 1 a pull in `eoe_jitter.py`, and against the window before it: the damage dealers' share
of time in a Power Spark pool (fix 2) and hits by the Surge of Power in Phase 2 (fix 4) no worse. A fix that fails its line goes
or changes, alone.

Not looked at: the speed kill's own Phase 1 melee flips, `malygos position` against itself (2.8).
