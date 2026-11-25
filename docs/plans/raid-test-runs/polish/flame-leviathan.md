# Polish log: Flame Leviathan (25-man, four towers)

Reader `tools/botobs/bosses/flame_leviathan.py` (`--summary` is `--mechanics`; also `--riders`,
`--hulls`, `--pyrite`, `--vents`, `--ram`, `--fury`, `--inferno`, `--kite`, `--adds`, `--corners`),
tests in `tools/botobs/tests/test_botobs.py` (`FlameLeviathanReader`). Design doc
`docs/raids/ulduar/flame-leviathan.md`. Older rounds: `history/flame-leviathan.md`.

## State

**Setup.** Trace slug `flame-leviathan`, raid `uld`, DC row `uld-leviathan`: the raid boards beside
the vehicle line, DC stages the fleet inside the arena and pulls. Hard mode is all four towers; the
trace shows it as his `mhp` 268.9M at 25-man, 88.4M at 10-man (every window53b pull had it). 25-man:
5 each of siege engine, demolisher, chopper; 10-man: 2 each.

**Fight model.** Everything happens from vehicles; a crewed bot is immune to his AoE, so deaths
are bots on foot after their hull died (10n: Lash from the Freya adds kills most of them). Hulls die
to Battering Ram on the Pursued hull, Flame Vents when the reserve engine misses, Missile Barrage
(no answer) and Mimiron's Inferno on kiting hulls. Boss damage is Blue Pyrite from the demolishers
plus Systems Shutdown (riders kill his turrets: 20 s stun at +50% damage taken). Outside the stun
his loss rate tracks the fleet's pyrite stacks, so losing a demolisher early is what loses a pull:
8 of 11 10n wipes and all four 25n wipes lost a demolisher first (1:19-4:17), mostly to Ram. A
Pursued demolisher escapes only on Increased Speed (cast by its gunner) and a kite that runs away
from him; without a gunner aboard it lost a median 20-35 health points a span against 8 with one.
Gathering Speed makes him faster all fight; a long fight loses the fleet. Riders turn and reach
every activated turret.

**Compositions on ed8522b9b (window53b, r3's code, ten pools per design).**

| Design | 25n clean | 10n clean |
|---|---|---|
| A | 8/10 (uld16 kill 11, uld22 kill 6) | 4/9 (5 wipes 10-12, uld25 kill 7; uld16 no pull) |
| B | 7/10 (wipes uld5 27, uld11 29, uld26 28) | 5/9 (4 wipes 11; uld26 no pull) |
| C | 9/10 (uld18 wipe 30) | 6/10 (4 wipes 11-13) |

25n passes A and C, B is one short; 10n fails all three. Trend (25n median deaths): 28.5, 16.5, 2, 1
over the last four builds; 10n 11, 7, 3.

**Open failures, ranked.**

1. Pursued demolishers die to Ram early (10n Ram 17-45% of hull damage in wipes). Causes: the kite
   started toward him (r4 fix), the kite's fire detour shuttled backward and forward in place (r4
   fix), a loaded catapult held through the chase (r4 fix), and the gunner riding his seat (Q1).
2. Flame Vents 7-37% of 10n hull damage: with two siege engines the reserve is often Pursued or far
   (uld3 10n: 7 channels ran full with nobody firing).
3. Throw misses: up to 5 of 13 throws a pull (uld11 25n); riders at once 3 against the cap of 2 once
   (uld8 25n).

**Fixes in place.**

- r1: rider cap 2/1, riders ranged DPS but never hunters, Blink/Frost Nova/Disengage/charges
  blocked on his seats, a loaded gunner unloads to its gun at shutdown. Verdict r3: holds.
- r2: a bot's turn on a turning seat goes into its seat offset (shared `ServerFacade::SetFacingTo`);
  riders attack the nearest activated turret. Verdict r3: works on A, B, C at 10 and 25.
- r3: the kite detours round fire even under Ram (margin 0 inside his Ram cast range); a rider never
  leaves stranded while its Hookshot Aura 62336 lasts. Verdict r4: works on A, B, C (Inferno share
  of hull damage 16-34% → median ~4% at 10n, 22% → 3-10% in 25n wipes; stranded misreads 0), but
  the detour reverses: kite legs turning back 16% → 29%.
- r4: the kite starts at the node running furthest from his bearing; a kite detour turns at most
  90° off the leg, else it reroutes to a clear node away from him, else the old fan; a catapult
  passenger unloads to its gun once its demolisher is Pursued or the ram target. Verdict: next
  window.

**Ideas rejected.**

- r1's heading limits (turret within ±90° of his heading, a front rider held to the front pair, the
  15 s stall jump, the facing-based stranded jump), r2: riders can turn; the limit was a bot gap.
- Q1 of r1 (aim throws from behind him so riders land on rear seats), r2: with turning every seat
  reaches every activated turret, so only the landing side matters.
- Skipping the kite's fire detour while Ram's 20 s debuff is up, r3: hulls burned with him 72 yd
  away.
- Kite start at the nearest node whose leg keeps a 50-70 yd clearance from him, r4: in replay it
  still left 9-36% of starts within 90° of his bearing; the most-away node left 0-4%.
- Latching the kite detour until reached, r4 (reasoned, not run): a backward detour then shuttles on
  a ~7 s cycle instead of a tick, the same stall.

**User answers in force (2026-11-25).** Riders kill all of his turrets, not only their own seat's
pair; riders are ranged DPS, hunters excluded if the turrets sit inside a hunter's minimum range
(they do, r1); 2 riders at 25 and 1 at 10, the other demolisher gunners stay and shoot down the
Pyrite carriers; the throw stays capped at 70 yd; a gunner still in the catapult when the stun
starts gets back on its gun. Riders can turn: a Death Knight thrown onto a front seat faced the rear
turrets and killed all four alone.

**Open questions.** Q1 (r4): a rider's own demolisher Pursued while it rides has no Increased
Speed. Recommended: wait for r4's kite fix; if `--hulls` still shows `gunner his seat` spans losing
a median over 15, throw only in the first seconds after a Pursued switch has landed on another hull.

## Round 4 (build ed8522b9b, window53b)

**Data.** `window53b-flame-leviathan-25n-job3.md` (30 pulls),
`window53b-flame-leviathan-10n-job4.md` (28 pulls; uld16 and uld26 lost to a DC login timeout).
All 58 traces `603_71…`-`603_158…` through `--hulls`, `--inferno`, `--kite`, `--ram`, `--vents`,
`--summary`; window51's 10n traces for the r2 baseline. All counted kills had four towers.

**Deaths, all on foot.** 25n (150): Vents 35, Ram 33, Lash 31, Fury 25, Inferno 14, Barrage 12; 114
of them in the four wipes (uld5 B 27, uld11 B 29, uld18 C 30, uld26 B 28), the rest ≤6 a pull but
uld16 A 11. 10n (150): Lash 70, Vents 22, Ram 20, Fury 19, Inferno 12, Barrage 7; every wipe 10-13,
Lash taking most of them after 4:00 once the hulls were gone.

**Previous fix (r3), by mechanic.** Inferno's share of hull damage at 10n: A 2.6-9.1%, B 1.4-24.8%,
C 1.3-22.5% (window51 16-34%, top cause in 4 of 6); 25n wipes 2.9-10.4% (window51 22%). Works. The
stranded fix holds: `stranded with the hookshot still on 0` in every summary. Side effect: kite legs
turning back on the last one within 1 s rose from 16% (window51 10n) to 29% (10n) and 28% (25n).

**Failure picked: Pursued demolishers lose their kite.** 8 of 11 10n wipes lost a demolisher first,
at 1:40-4:17, Ram its top cause in 7; the four 25n wipes lost one first at 1:19-2:46 (`--hulls`).

- Kite start: `Kite()` (`UldActions_FlameLeviathan.cpp`, old line 1165) took the node nearest the
  hull. New `--kite` start scoring: 54 of 234 10n starts (23%) and 85 of 345 25n (25%) ran within
  90° of his bearing in the first 4 s; 27-28% closed over 8 yd, at a median 3 blasts a kite against
  0. Uld3 10n demolisher 1460: kite at 2:04.9, 41 yd from his edge, leg to node 2 at 45° off his
  bearing, gap 7 yd at 2:08.9, 81.6 → 0 by 2:39.
- Detour reversal: `DetourAroundFire`'s fan reaches 172° off the leg. Replaying the trace's fire,
  45% of walled kite ticks found only a detour behind; the hull turns back, the 30 yd lookahead
  clears, it turns again. Uld7 10n demolisher 1487 (gunner riding): 2:40-2:48 between (270, -51)
  and (274, -52), move goals alternating node 4 (365, -95) and points west of the hull, while he
  closed from 61 to 18 yd; 79.6 → 0.8 by 3:17. Stalled kiting (under 8 yd net in 4 s): 4.6-5.4%
  of kite time.
- Catapult hold: `CatapultPassengerAction` reset its 10 s wait while Pursued and `ThrowPassenger`
  refuses while Pursued, so the gunner sat in the catapult the whole span: uld19 10n 1487
  83.4 → 0, uld27 10n 1481 91.6 → 4.2, uld12 25n 1528 65.8 → 4.7, all without Increased Speed.
- Gunner on his seat (not fixed, Q1): `--hulls` gunner column over all pulls, demolisher spans
  after the opening: 10n on its gun 35 spans median 8.6 lost, his seat 19 median 19.9 (7 lost over
  40), catapult 3 median 82.1; 25n on its gun 61 median 8.1, his seat 21 median 34.6 (10 over 40),
  another gun 14 median 35.2.

**Classification.** The three fixed causes are bugs: the strategy intends a kite that gets away and
a Pursued demolisher on Increased Speed. Who rides while its demolisher may be Pursued is a plan
choice (Q1).

**Fix.** `UldActions_FlameLeviathan.cpp`: `KiteAwayNode` picks the node at least 50 yd from him
and over 30 yd from the hull whose leg turns furthest from his bearing (replay: starts within 90°
of him 37-41% → 0-4%, first 30 yd walled 37-40% → 21-24%); `Kite()` starts there; a walled leg
detours within 90° (`ULDUAR_FL_KITE_DETOUR_MAX_TURN`), else reroutes to the most-away node at least
90° off his bearing with its first 60 yd clear (`kite:reroute`; replay found one in ~70% of walled
ticks), else the full fan. `CatapultPassengerAction` unloads at once while Pursued or the ram
target (`fl.unload pursued`). Constants in `UldEncounter_FlameLeviathan.h`. Same code with a real
player in the raid: the kite runs per driver, the unload per bot passenger. No shared code. Reader:
`--kite` scores starts, turn-backs, reroutes and stalls; `--hulls` Pursued spans name the
demolisher's gunner. Doc updated; the "kite can start toward him" gap is closed.

**Next window should show.** `--kite`: starts within 90° of his bearing ≲5% (23-25%), closing over
8 yd ≲10% (27-28%), turn-backs ≲16% of kite legs (28-29%), reroutes >0, stalled ≲3% (4.6-5.4%).
`--hulls`: no `gunner catapult` spans, `fl.unload pursued` notes; Ram's share of 10n hull damage
under 17-45%, first demolisher lost after 3:20. `--inferno`: Inferno's share not back above ~10%
median. Outcome: B 25n 8/10, more 10n kills.

**Question Q1 (plan).** When the rider's own demolisher is Pursued while it rides (19 10n and 21
25n spans), the demolisher has no Increased Speed and lost a median 20-35 health points a span
against 8 on a crewed one; 7 of the 15 10n spans losing over 40 were these. Choices: keep it; have
a rider jump back when its demolisher is Pursued (loses the turret kills; on foot 2-10 s, then the
chopper ride, of a 35 s span); or throw only just after a Pursued switch lands on another hull, so
the next switch is 31 s off (delays throws up to 31 s). Recommended: wait one window for r4's kite
fix, then the timed throw.

**Review.** Trace rows bear out all three causes: uld3 10n (`603_104`) Uldzac's kite at 2:04.9 drove
for (337.1, 61.9), ~50° off his bearing; uld7 10n (`603_128`) Uldbab's goals alternated node
(365.0, -95.4) and `kite:detour` points west near (252, -38) every 0.2-0.6 s from 2:40.4; uld19 10n
(`603_144`) Uldnak loaded at 1:34.0, the switch landed at 1:40.4 and it sat in seat 5 until the span
ended at 2:05.2, hull at 1.3. Two reroute gaps fixed in `Kite()`/`KiteAwayNode`: the 60 yd check saw only fire within the
45 yd hazard scan (blind to fire walling 20-60 yd out), now out to 60 yd plus Inferno's reach; and
from inside a patch's reach a 60 yd leg through it counted clear, so the reroute now needs the 30 yd
lookahead clear too, or the next tick walls it and the full fan's turn-back returns. The new reader
docstrings went (comments rule).
