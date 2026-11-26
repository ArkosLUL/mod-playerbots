# Polish history: Flame Leviathan

## Round 1 (build d9964f052, window48)

**Data.** `window48-flame-leviathan.md`; traces `603_15_…1795608370` (uld1 A), `603_18_…1795608381`
(uld4 A), `603_16_…1795608360` (uld2 B, kill), `603_17_…1795608370` (uld5 B),
`603_14_…1795608330` (uld3 C), `603_13_…1795608288` (uld6 C). Sections `--summary`, `--hulls`,
`--vents`, `--pyrite`, new `--riders`; scratch reads of turret health, rider snapshot columns
(target, dealt) and act verdicts; core `boss_flame_leviathan.cpp`, VehicleSeat.dbc, Spell.dbc.

**Deaths per pull.** All on foot after the hull died (`--hulls`: 0 aboard). uld1 29: Lash 6,
Vents 6, Ram 5 from 7:05; uld4 31: Lash 10, Vents 8 from 6:27; uld5 28: Ram 13, Lash 11 (first at 2:51, the crew
of a siege engine the Inferno killed at 2:48); uld3 30: Lash 9, Inferno 7; uld6 26: Fury 7, Ram 7,
Lash 7, mostly 7:15-8:46; uld2 kill 12 from 6:09 (Inferno 5, Barrage 4).

**Failure picked: riders stall on turrets they cannot face.**

- Damage per rider by its target turret's bearing against his heading (`--riders`, all six
  pulls): ≤45° 2.9-4.1k/s, 69-79° 113-726/s, behind 62-718/s. Bearings are fixed: seats 0-3 are
  rear-left, rear-right, front-left, front-right (VehicleSeat 3043/3065/3071/3072); from a rear
  seat the turrets sit at 0/17/45/79°, from a front seat 0/69/116/148°.
- Mechanism: `set facing` (ACTION_MOVE + 7) fires past ±45° (`IsFacingValue`), cannot turn a
  passenger for long (his moves reset it) and outranks the rotation. uld2 Uldyap (warlock,
  rear-right) on turret 69309 at 79°: snapshot dealt flat at 204,985 from 3:28 to 5:36 while the
  act log shows only `set facing OK`; on 69311 at 45° it dealt ~5k/s at once. At 69-79° riders did
  1127/s while he stood still against 374/s while he moved.
- Effect: stays of 181 s (uld5, three riders, rear-right turret alive), 323 s (uld4), 338 s and
  285 s (uld3), 863 s (uld6, only 2 shutdowns in 19 min).
- Pairs: 25-man partner is seat ^ 2, so a pair is one side; a turret is `NOT_SELECTABLE` until a
  rider of its side boards. Uldyap alone killed its side's two turrets in 26 s, then could not touch
  the other side's 69309 (99.0% for 30 s) until Uldyaj landed there.
- Hunters: shot minimum range `max(1.5 + 2.0 + 4/3, 5)` = 5 yd (`Spell::CheckRange`,
  `GetMeleeRange`; turret model 28829 reach 2.0), own turret 1.2 yd and partner 2.6/4.8 yd from
  every seat; seated hunters cast Raptor Strike/Mongoose Bite/Wing Clip, 0.6-1.7k/s. 2-3 hunter
  stays per pull.
- A gnome mage Blinked off his seat 2-6 s after every landing (uld1 Uldxag 4 times, `blink OK`
  after Escape Artist and Frost Nova); Blink is a spell, not a movement the `Exclusive` rule vetoes.
- Riders at once: max 4 in every pull (the old rule loaded while seats needed riders).

**Classification.** Bug (riders do not do what the strategy intends) plus the user's answers.

**Fix.** `UldEncounter_FlameLeviathan.cpp`: `FlameLeviathanWantsCatapult` loads ranged DPS non-hunters
only, while riders + claims < cap (2/1) and not down to one turret with a rider aboard; seat plan
deals demolisher guns to non-hunter ranged first; `FlameLeviathanRiderTurret` picks the selectable
turret nearest the heading within ±90°; `FlameLeviathanRiderStranded`. `UldActions_FlameLeviathan.cpp`:
the seat action leaves when stranded or when its target lost no health for 15 s
(`fl.jump stranded/stalled`); `CatapultPassengerAction` unloads to its gun at shutdown or after
10 s (`fl.unload`). `UldDefinition_FlameLeviathan.cpp`: rule `flame leviathan seat hold` blocks
`set facing`, Frost Nova, Blink, Disengage and charges on his seats. Reader: `--riders` and a digest
line in `--summary`. No shared code.

**Next window should show** (`--summary` digest, `--riders`): riders at once ≤ 2, hunters seated 0,
no `ejected` stays from Blink, flank damage near the ahead rate (≥2k/s), no stay past ~90 s, more
shutdowns per minute (window48: one per 65-230 s), `fl.unload shutdown` where a loaded gunner met a
stun, fewer `dry` frames on the three gunned demolishers, and shorter fights with fewer on-foot
deaths. If flank stays low, the stall jump should show as `stalled` and a re-throw follow.

**Previous fix.** None (first round). Lane AF's catapult cycle works end to end: throws landed
12/22-18/21, 2-4 shutdowns a pull at 1.7-6.4x damage taken (most 2.1-3.0x).

## Round 2 (build 0200b8827, no new pulls)

**Data.** No pulls on r1's code yet; the prompt names `window48-flame-leviathan.md` again, read in
r1 (deaths per pull in history r1). This round acts on the user's correction of r1. Traces
`603_13_…1795608288` (uld6 C) and `603_16_…1795608360` (uld2 B) through `--riders`; core
`Vehicle.cpp`, `MovementHandler.cpp`, `Spell.cpp`, `boss_flame_leviathan.cpp`; Vehicle.dbc and
VehicleSeat.dbc rows 335-338, 340-342, 345, 380, 385.

**Failure picked: riders cannot keep a turn (a bot gap, not a game rule).**

- The game lets a rider turn: vehicle 341 (his seat 33114) seat 0 is VehicleSeat 3044, flags
  0xC201642B with `VEHICLE_SEAT_FLAG_ALLOW_TURNING` 0x400 and `CAN_ATTACK`, no `CAN_CONTROL`.
- A player's turn: the client sends a movement packet with `MOVEMENTFLAG_ONTRANSPORT` and its
  seat-relative facing in `transport.pos`; `WorldSession::HandleMoverRelocation`
  (`MovementHandler.cpp` ~433) does `mover->m_movementInfo = movementInfo`, so the offset keeps it.
- A bot's turn: `ServerFacade::SetFacingTo` only did `SetOrientation` (and sends no heartbeat while
  rooted, which a passenger is). `Vehicle::RelocatePassengers` (`Vehicle.cpp` 560) rebuilds every
  passenger's position and facing from `m_movementInfo.transport.pos` plus the base's orientation on
  each move of his (Leviathan → seat creature → rider), so the turn snapped back to his heading.
- Effect: `Spell::_cast` re-runs `CheckCast(false)` and `CheckRange` checks facing (±90°) for every
  cast-time spell (`Spell.cpp` 7411), so a cast at a turret past 90° failed at completion; r1's
  `set facing` loop came from the same snap.
- Trace (new `--riders` line, samples whose target sits past 90° of his heading): uld6 riders
  faced it 10 of 3,259 while he moved, 1,005 of 1,103 while he stood; uld2 25 of 66 moving.
- Turret activation is unchanged: a rider activates its seat's turret and its partner's
  (`ActivateTurrets`), Start the Engine reinstalls them, so a side needs a rider each cycle.

**Classification.** Bug, plus the user's answer that riders can turn.

**Fix.** Shared `src/Util/ServerFacade.cpp`: `SetFacingTo` also writes the seat-relative facing
(`KeepSeatFacing`) on an `ALLOW_TURNING` seat the bot does not control, as a client's packet does.
A rider's facing calls go through it (`set facing`, `PlayerbotAI::CastSpell` before and during a
cast, `AttackAction`). Affected seats where bots sit in Ulduar and ToC: only his seat 3044; the other
Ulduar vehicles' turning seats (siege engine seat 7, demolisher seats 1-2) hold creatures or no bot,
Kologarn's arm, Ignis and the Constrictor Tentacle seats do not turn; other raids unchecked.
`UldEncounter_FlameLeviathan.cpp`: `FlameLeviathanRiderTurret` picks the nearest activated turret;
`FlameLeviathanRiderStranded` is true only with no activated turret left, a live one waiting, riders
at the cap and the bot the lowest-guid bot rider (a human rider never blocks it). Seat action:
stalled jump and its state removed. Definition: `set facing` no longer blocked. Reader: `--riders`
and the `--summary` digest print the turned counts; `CAST_ARC_DEG` replaces `RIDER_ARC_DEG`.

**Next window should show** (`--riders`, `--summary`): the turned line near 100% while he moves
(window48 0-38%); flank and behind damage near the ahead rate (≥2k/s; window48 62-325/s); no
`stalled` ends; `stranded` only after two riders sat on one side; riders at once ≤ 2, hunters
seated 0; shutdowns every ~60 s or faster and shorter fights with fewer on-foot deaths. If riders
still miss a turret behind them, check for a transport spline overwriting the offset
(`Unit::UpdateSplinePosition`).

**Previous fix.** r1: no pulls on its code yet; its heading workarounds are withdrawn here.

## Round 3 (build c9b718c29, window51)

**Data.** `window51-flame-leviathan-25n-job1.md`, `window51-flame-leviathan-10n-job5.md` (6 pulls
each, r2's code). Traces 25n `603_{1..6}_…179561725x/6x`, 10n `603_25_…1795619248` (uld6),
`603_26_…1795619329` (uld1), `603_27_…1795619363` (uld3), `603_28_…1795619369` (uld2),
`603_29_…1795619414` (uld4), `603_30_…1795619413` (uld5), through `--hulls`, `--inferno`,
`--pyrite`, `--vents`, `--riders`, `--mechanics`.

**Deaths, all on foot.** 10n (41): Lash 19, Vents 7, Ram 4, Inferno 3, Fury 3, Barrage 2; uld1 A
11 (Lash 6 from 4:33), uld4 A 10 (Lash 8 from 1:51), uld2 B 11 (Ram 3 at 4:20, Lash 3). 25n (35):
27 in uld4 A (Vents 5 at 5:29, then Lash 7, Fury 4, Ram 3), the rest ≤4 a pull.

**Previous fix (r2), by mechanic.** Riders turned onto a turret behind them while he moved: 25n A
97/96%, B 96/98%, C 97/97%; 10n 100% everywhere (window48 0-38%). Rider damage flank 3.5-5.8k/s,
behind 3.0-13.6k/s against ahead 4.4-5.7k/s (window48 62-325/s). 25n: 5-6 stuns a pull every
46-91 s, fights 4:53-8:06 (window48 7:18-19:00). Works on all three designs. Side effect found: a
rider leaves `stranded` 0.2 s after nearly every hookshot landing and is hooked back, 3-8 times a
landing until the aura's 5 s run out (`--summary` lists; 11-47 such jumps a pull); 25n saw 3-4
riders at once against the cap of 2.

**Failure picked: kiting hulls burn in the Inferno trail.**

- Early hull losses decide 10n: kills kept both demolishers to 3:20+, every wipe lost a siege
  engine or demolisher at 1:20-1:58, and fleet pyrite dropped to 1.5-8 stacks by 1:00-1:30 against
  the kills' 8-19 (`--pyrite`).
- Those losses are Inferno on kiting hulls: Inferno is 16-34% of 10n hull damage (top cause in 4 of
  6), 22% in the 25n wipe, and 93-100% of it lands on kiting hulls (73% in 25n uld1).
- Root cause: `Kite()` (`UldActions_FlameLeviathan.cpp`, old line 1183) skipped `DetourAroundFire`
  while `HasAura(SPELL_FL_BATTERING_RAM)` or he was in Ram cast range. 62376 lasts 20 s (DurationIndex
  18) and refreshes per blast, so the detour stayed off long after he fell out of range. New
  `--inferno` split of kite Inferno damage, in range / out of range with the debuff / neither:
  10n uld1 52/48/0, uld4 4/59/37, uld2 96/4/0, uld6 80/21/0, uld3 86/14/0, uld5 55/39/5; 25n uld2
  17/67/16, uld3 0/100/0, uld4 69/28/3, uld5 0/100/0.
- Example uld4 10n siege `12884903366`: blasts at 0:27 and 0:29, then at 0:46-0:51 it drove
  straight through the trail with him 72-81 yd away: 193,914 ×6 and 375,000, 92.6% → 12.8% in 4 s;
  dead at 1:20.
- Costs: Inferno on hulls median 113-127k, p90 187-198k; Ram median 34-48k. Ram's effect 3 is aura
  87 misc 127 (all schools), so a debuffed hull burns faster. The gate dates from a pull where the
  trail cost 0.7% of fleet health and full-margin detours took 62% of Ram hull damage.

**Second: the stranded rule misreads a fresh landing.** Hookshot 62323 effect 2 is MOD_FACTION 1770
on the caster (`HandleAuraModFaction` also drops `UNIT_FLAG_PLAYER_CONTROLLED`); FactionTemplate
1770 (faction 959, hostile mask 0) and his turret's 1965 (faction 965, our mask 8) are neutral to
each other, so `IsValidAttackTarget` fails the CvC check and `FlameLeviathanRiderTurret` finds
nothing. `spell_hookshot_aura` removes 62323 and 62336 only on a 500 ms tick that finds the rider
seated (`boss_flame_leviathan.cpp` 1683-1694); the bot reacts first, jumps `stranded`, and the next
tick hooks it back. Uld1 10n Uldxag: landed 0:11.371, jumped 0.2 s later and kept jumping until
62336 expired at 0:15.871, then sat and cast at the turret at 0:16.4.

**Classification.** Both bugs: the strategy intends a kite that keeps the hull alive and a rider
that shoots its turret.

**Fix.** `UldActions_FlameLeviathan.cpp` `Kite()`: always offers the fire detour; inside his Ram
cast range with margin 0 (only fire the leg enters), else the 8 yd margin. `DetourAroundFire` takes
the margin (header default 8, the station detour unchanged). `UldEncounter_FlameLeviathan.cpp`
`FlameLeviathanRiderStranded`: false while the bot has `SPELL_FL_HOOKSHOT_AURA`. Both run the same
with a real player in the raid (a human rider is never the leaver; the kite is per driver). No
shared code. Reader: `--inferno` kite-gate block, new `--kite` (legs aimed past him), the summary's
jump line counts `stranded with the hookshot still on`. Doc updated.

**Next window should show.** `--inferno`: "out of range, Ram debuff on" near 0% of kite Inferno
damage, and Inferno's share of hull damage well under 16-34% (10n) / 22% (25n wipe); Ram's share not
above its 13-27% (10n). `--summary`: `stranded with the hookshot still on 0`, a landing followed by
one seated stay, riders at once ≤ cap, earlier first turret damage, more stuns a minute. Outcome: no
siege or demolisher lost before 2:00 in most 10n pulls, an A 10n kill with ≤5 deaths, 25n still
passing. If kiting hulls still burn in range, check whether a non-closing detour existed
(`DetourAroundFire` returns none when every fan point closes on him).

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
