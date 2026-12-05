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

## Round 5 (build 82c682723, window55d)

**Data.** `window55d-flame-leviathan-10n-job4.md` (27 valid of 40),
`window55d-flame-leviathan-25n-job3.md` (20 valid of 47). All 47 valid traces through `--hulls`, `--kite`, `--vents`, `--pyrite`,
`--mechanics` and the new `--rides`; frozen 10n pulls through a boss-health scan. Hard mode in every
pull (mhp 268.9M / 88.4M).

**Deaths, all on foot.** 10n (40 pulls): Lash 82, Vents 32, Ram 28, Fury 27, Inferno 25, Barrage 12;
each wipe 10-13. Of the 127 deaths in valid 10n wipes, 54 came with a chopper alive and 51 of those
had no pickup assigned. 25n (47): Inferno 28, Fury 14, Vents 12, Ram 9, Barrage 7, ≤4 a
valid pull. 10n hull damage by spell: Vents 24.5%, Barrage 22.5%, Ram 20.0%, Inferno 11.8%, Hammer
10.3%, Lash 9.7%.

**Previous fix (r4), by mechanic.** `--kite` per design, 10n / 25n: starts within 90° of his bearing
A 3/6%, B 11/10%, C 10/15% (was 23-25%); closing over 8 yd 10-15% / 11-16% (27-28%); turn-backs A
30/21%, B 10/16%, C 19/10% (28-29%); reroutes 28 / 20; stalled 1.6-3.9% (4.6-5.4%). Ram share of
10n hull damage A 21.9%, B 18.0%, C 20.7% (wipes 17-45%); Ram the top cause of the first hull lost
in 4 of 11 10n wipes (r4: 7); `gunner catapult` spans 1 (3), `fl.unload pursued` 5. Works in part.

**Failure picked: ferry and pickup legs bounce off the Inferno dodge.** uld9 10n (`603_354`): Ulddah
was thrown from demolisher 1481 at 2:14, boarded Ulddak's chopper at 2:58; Ulddak's `fl.drive` went
`ferry`, `hazard:inferno`, `ferry` every 1-2 s from 2:59 to 3:32 at ~(280, -15), 45 yd short of 1481
at (273, 31), which died at 3:35 with its gun empty since 2:14. Over all valid pulls a ferry run
ended in an Inferno dodge 388 of 618 times at 10n (63%), 612 of 1007 at 25n (61%); pickups 49% /
46%; station runs, which detour, 21% / 15%. A bounced ride back to a gun took a median 25.1 s
against 3.3 s (10n), 20.0 against 3.2 (25n); a bounced walk to a pickup 6.2 against 2.9, 5.1 against
2.3. `--rides` baseline: 10n pickups bounced 50 of 130, rides to a gun 29 of 95, rides that never
reached a gun 18 with a ferry leg (13 bounced) and 17 with none; 25n 70 of 247, 53 of 222, 12 (6) and
13. In 10n wipes a demolisher's gun sat empty with a ranged bot in a rear seat for 24% of live
demolisher time, 10% in kills. Cause: `FlameLeviathanDriveAction::Ferry()` and `Pickup()`
(`FlameLeviathanActions.cpp`) drove straight at the goal, while `HoldStation` routes through
`DetourAroundFire`. A bug: the strategy intends the ride.

**Second, probe only: unboardable guns.** uld13 10n (`603_347`): Uldhag sat in Uldhai's chopper
1:15-5:23; its demolisher 1487's gun was empty 2:11-5:25 and Uldhai never ran `ferry` after 1:17.
uld9 10n: 1487's gun empty 3:16-5:39 with Ulddah and Ulddac aboard choppers, no ferry. uld21 25n
(`603_215`): demolisher 1540's gun empty 2:14-5:19; Uldpau's chopper went `station` with Uldpap (its
gunner) aboard at 2:41, and Uldpap regunned another demolisher at 3:00. `FlameLeviathanFerryTarget`
and boarding take only guns `FlameLeviathanGunnerless` calls free, so it read them manned; the trace
cannot show the core's seat registry, and throw timing does not separate these from the 363 of 403
throws whose gun was manned again. `fl.gunseat` notes it.

**Fix.** `FlameLeviathanActions.cpp`: `Ferry`/`Pickup` take `boss` and the branch name;
`DetourToClearGoal` runs `DetourAroundFire(boss, goal, true)` unless the goal lies inside a fire's
reach + 8 yd margin, where no detour clears it (straight, as before), and the leg notes
`ferry:detour` / `pickup:detour`. `FlameLeviathanCrew.cpp` `TickSeats` sets `fl.gunseat` per driven
demolisher (gun seat passenger, else catapult passenger, `0`, or the demolisher's own guid when it
has no gun seat) and drops it to `0` once undriven; `FlameLeviathanState.h` holds it, the tick's
reset clears it. Same code with a real player: the legs belong to whoever drives the chopper; the
probe reads the core. No shared code. Reader `--rides` (helpers `fire_bounces`, `gun_seat_state`,
tested); doc updated.

**Review.** A dead demolisher kept its last `fl.gunseat` holder to the pull's end, which `--rides`
listed as a stale seat; now pruned. `--rides` no longer fails on a chopper driver without `fl.drive`
notes (a real player). Replaying `DetourToClearGoal` on window55d's bounced legs: ferries detour
(mostly turning 1.2-1.8 rad), 65-73% of pickups keep the goal in fire's band and stay straight.

**Next window should show.** `--rides`: legs bounced 10n ferry ≲100 (388), pickup ≲140 (192);
bounced rides to a gun ≲10% (10n 31%, 25n 24%); fire detours taken >0; fewer rides that never
reached a gun (10n 35). `--hulls`: no `ferry`/`pickup` driver share rising at `station`'s cost.
`fl.gunseat`: for every gun `--rides` lists, whether the core holds a bot elsewhere (stale seat), no
seat, or nothing (then the bug is in the ferry target). Outcome: fewer 10n Lash deaths with a
chopper alive, B and C 10n back to ≥6 clean; 25n still clean.

**Question Q2 (plan).** A chopper rear seat or demolisher gun goes to whoever reaches it: a healer
whose hull died sat in a rear seat 3 min with no gunnerless demolisher (uld9 10n) while a rider
walked to its death, and healers took empty guns and never loaded again (uld18, uld30 10n), ending
that demolisher's throws. Choices: keep; ferry ranged DPS first and have a non-ranged gunner give
the gun to a ranged DPS ferried to it; also drop a rear-seat passenger with nowhere to go once a
raider on foot has no pickup. Recommended: both, after this window's `fl.gunseat` reading.

## Round 6 (build 6d49b57ea, window56)

**Data.** `window56-flame-leviathan-10n-job7.md` (15 valid of 55), `window56-flame-leviathan-25n-job6.md`
(29 valid of 31). All 44 valid traces through `--rides` (and the new gun seat lines), the wipes
outside the slow stretch through `--hulls`; trace scans of every `fl.gunseat` loss against the casts
before it (Grab Crate 62482, Load into Catapult 64414). Hard mode in every pull (mhp 268.9M / 88.4M).
Only uld4, uld1, uld7, uld2, uld5 10n started before the 18:15 slow stretch.

**Deaths, valid pulls, all on foot.** 10n (15): Lash 26, Inferno 10, Vents 8, Barrage 6, Ram 4,
Fury 4; wipes uld1 11, uld2 11, uld23 10, uld27 12. 25n (29): Inferno 14, Lash 10, Ram 10, Fury 9,
Vents 7, Barrage 3; uld21 wipe 29, uld19 kill 7, the rest ≤4. uld1 and uld2 10n lost both
demolishers at 3:07-4:27 to Vents (22-28% of hull damage) and Barrage.

**Previous fix (r5), by mechanic.** `--rides` per design, pickups bounced / rides to a gun bounced:
10n A 7/29, 5/24; B 7/24, 4/18; C 5/17, 2/14 (r5 50/130, 29/95); 25n A 29/118, 10/101; B 44/128,
13/112; C 35/107, 7/87 (r5 70/247, 53/222). Legs bounced a pull 10n ferry 3.1 (r5 14.4), pickup 4.1
(7.1); fire detours ferry 66 / 320, pickup 11 / 79. Rides that never reached a gun 10n 14 in 15
pulls (r5 35 in 27), 25n 53 in 29 (25 in 20): the rise is the lost gun seats below. Works.

**Failure picked: demolishers lose their gun seat.** `fl.gunseat` answered r5's probe: every gun held
30 s or more was "no gun seat", the demolisher's mechanic seat (accessory 33167) gone. uld17 25n
(`603_203`): Uldlaq's Grab Crate 62482 at 6.856, Load into Catapult at 7.559, demolisher 1534 read
no gun seat from 7.689 to the end; Uldlaq came back via a chopper and regunned 1528. Cause: Grab
Crate is a 40 yd/s missile and `spell_vehicle_grab_pyrite` (`boss_flame_leviathan.cpp`) reads
`GetCaster()->GetVehicleBase()` on landing: a gunner in seat 3 makes that the demolisher, whose
passenger 1 (the mechanic seat, not a player) it ejects, and `Unit::_ExitVehicle` unsummons an
accessory that leaves its vehicle. Over the 44 traces: 35 losses; loads within 0.5 s of the gunner's
own grab lost the seat 10 of 10, 0.5-1 s 16 of 16, 1-1.5 s 5 of 14, 1.5-2 s 0 of 9, later 4 of 338
(no grab 0 of 72). The 4 others had a second gunner's Load into Catapult hit the same demolisher
within 120 ms: 16 loads went into another demolisher, all with one within 4 yd of the gunner (<2 yd
13 of 23, 2-4 yd 3 of 39, beyond 0 of 411). A bug: the strategy intends each gunner to load into
its own demolisher.

**Second: Q2 as answered.** Gun time held by non-ranged bots in 4 of 15 10n and 13 of 29 25n pulls;
rear seats held with no free gun while a raider on foot had no pickup 266 s (6 pulls) 10n, 1690 s
(8, 1035 of it uld21's wipe) 25n.

**Fix.** `FlameLeviathanActions.cpp`: the turret action records each crate grab (crate, flight at
`ULDUAR_FL_GRAB_CRATE_SPEED` plus `_LAND_SLACK_MS` 1 s) and `LoadIntoCatapult` holds while it flies
or the crate stands free (5 s cap). `FlameLeviathanCatapult.cpp`: no load with another live
demolisher within `ULDUAR_FL_CATAPULT_STACK_YD` 4.5 yd of the gunner; `FlameLeviathanCanRide`
(Common) is the rider test. `FlameLeviathanCrew.cpp` `TickSeats`: `AssignFerries` deals `fl.ferry`
(riders, hunters, rest; sticky, then origin, then nearest gunnerless; a rider left over takes the
nearest gun a non-ranged bot holds); `DealDrops` sets `fl.drop` on a non-ranged bot gunner once its
rider's chopper is within 10 yd, and on idle bot passengers for unserved raiders (lowest tier first,
never for a lower tier); who left goes to `fl.yield` (last for pickups, never unserved, barred from
the reserved gun in `TickSeats` and `FlameLeviathanBoarding.cpp`). The passenger hops only onto a
gunnerless demolisher. Same code with a real player: humans are never told to leave or swapped off
a gun; a human passenger is ferried like a bot. No shared code. Reader `--rides` gains lost gun
seats by cause, gun time by holder, idle rear-seat time and `fl.drop` counts (tested).

**Next window should show.** `--rides`: gun seats lost 0 (10n 10, 25n 25), none "grab in flight";
rides that never reached a gun with none ≲0.3 a pull (10n 0.7, 25n 0.9); gun time "other" lower;
`fl.drop` on gunners where non-ranged bots held guns (the mechanic seat's seat 0, VehicleSeat 3077 of
vehicle 345, carries `CAN_ENTER_OR_EXIT` in `A:/WOW/dbc`); idle rear-seat time down. `--mechanics`:
more throws and stuns a pull. Outcome: no 25n wipe like uld21; 10n B and C ≥ A's clean rate.
