# Polish log: Northrend Beasts (25H)

Trace slug `northrend-beasts`, raid `toc`. Traces under `env/dist/logs/botobs/`. Reader
`tools/botobs/bosses/northrend_beasts.py`, tests `tools/botobs/tests/test_northrend_beasts.py`. Older
rounds: `history/northrend-beasts.md`.

## State

**Status.** Done: polished at 25H on r3 (window 7: kills with 1/3/3 deaths), r4 passed the 10H check
(window 8: three kills, 0 deaths). Re-checks on 30 pools: window 54 clean 10/8/8, 55d passed, 64 (core
`36aa5ea3b`) 10/10/9, 67b 10/9/10. r5 reopened it for the user's manual-raid notes (2026-12-02).

**Fight model.** Heroic runs on timers from Gormok's attack: worms at 164.8 s, Icehowl at 351.3 s,
Berserk on every live beast at 520 s; a kill before a timer starts the next beast at once. Gormok:
Impale stacks on his tank (swap at 3), Staggering Stomp (casters past 20 yd), snobolds riding
players (Fire Bomb from seated ones). Worms: the mobile one spews a 24° cone (55 yd + reach) at its
victim and drops growing Slime Pools; the stationary one Sprays (Paralytic Toxin / Burning Bile, 10
yd splash) and Sweeps 15 yd. Icehowl: Whirl, Ferocious Butt, Arctic Breath (24° cone at a random
player, 5 s stun), the charge (crash, gaze, Trample at 12 yd), a clean charge ending in a 15 s daze
at +100% damage taken, a missed one in Frothing Rage.

**What kills raids** (r1-r4, toc1-toc3): the worm stage. Spew on non-tanks (emerge threat races,
cones swept by the holder), worm melee on a DPS past 110% / 130% of the holder's threat, Acidmaw's
holder paralysed by Toxin, Slime Pools on stuck or reaching bots; a worm-stage cascade then runs
Icehowl into Berserk (toc3 wipes at 8:29-8:39).

**Fixes in place.**

- r1 Spew cones in the walk path test, `spew reach guard`: held (r2).
- r1 Icehowl charge guard from his jump: held (r2).
- r2 no taunt or drag by the mobile holder while its worm spews at another tank, class taunts too:
  held (r3, 12 of 14 wedges swing 0-2°).
- r2 Spew escape reach 57.5 (hit range 56.5 + 1): held (r3, 2 of 55 non-tank ticks 54 yd and out,
  against 99 of 385).
- r3 `detour` tier for run and cure walks, `release cure` off a Spray dodge: held (r4, every holder
  Toxin span cured).
- r4 worm threat brake, 90% of the holder's threat, resume under 80%: held (window 8; r5: no bot took
  a worm swing).
- Core sync 2026-11-28: the breath spread runs the daze's last 5 s; r5 exempts ranged DPS.
- r5 ranged snobold picks in spell range only; ranged DPS hold through the daze: pending.

**Open failures, ranked** (r4, none picked since the done call).

1. Worm holders die (5 in window 6): Acidmaw's under Toxin, Bite and Spew; the enraged lone worm's;
   Dreadscale's mobile holder with Bile. Needs a healing and defensive read.
2. A Spray-Toxined ranged with no runner for 34.8 s (window 6).
3. Impale on a Gormok tank (4 stacks at 1:54; 1 stack after a 21.5k swing).
4. Melee DPS walk across the room to a ranged or healer rider's snobold (the pick has no range test
   for melee; the carrier walks it in meanwhile). Not in the user's notes; untested whether it costs.

**User's answers in force.** No one-tanking Gormok with Hand of Protection and a fixate taunt; the
Impale reset goes to a bot or human tank; no external on a Frothing Rage victim. r5 notes: ranged
stay on their spots instead of walking to a far snobold; in the daze, damage him as soon as they
reach him.

**Ideas rejected.** r3: no drag on a thin threat lead or while snared (trades pools under the melee
for the hold); the r4 brake answered the swings instead.

**Open questions.** None.

## Round 5 (2026-12-05, Custom `891b80df7`, the user's manual raid)

**Data.** Manual 25H raid of 2026-12-02 (instance 2, core `25ab67131`, fork `5288814be`): the user's
alts with the user on Deathsong (DK, melee), trace `649_2_gormok-the-impaler_1796202926`, kill 6:20.6,
0 deaths. Gormok 0:00-1:38, worms 1:53-4:05.7, Icehowl 4:17-6:20.6. No stop rules this round
(manual-observations plan); window 106's Beasts report wasn't written when the lane started. Also
read: 41 window traces of 2026-11-28/29 (core `36aa5ea3b`, 80 dazes) for the daze trade-off.

**Verdict on r4 (threat brake).** Held where this trace shows it: worm melee on non-tanks only twice,
both on the human (3:17.0, 3:18.5, Acidmaw; a human has no brake), none on a bot; 219 bot-seconds
braked on Acidmaw; worm stage 132.7 s against window 6's 154-164.

**Note 1, Gormok: ranged walk at a far snobold and are leashed back (bug, fixed).**

- Evidence: 0:23.6 the snobold landed on Hellflame (ranged, west, 38.6 yd off Gormok); every DPS
  picked it (`nb.snobold 5140 ranged`), ranged on the east side 59-73 yd from it. Stormweaver
  `reach spell` 0:23.80 (16.7 yd west), into Gormok's 22 yd stomp trigger by 0:24.44, `gormok leave
  stomp range` from 0:26.15; Trueshot, Druidica, Agony, Smartface the same, 2-3 cycles each until the
  snobold died at 0:35.0. Malediction's snobold at 1:05.6 repeated it (Smartface 53 yd off). New
  `--snobold` line: 7 ranged, 27 `reach spell` walks (226 yd) and 30 stomp walks (197 yd) on a
  snobold pick with Gormok up. Bot-only window trace `649_250_…1795906185`: 21 and 17, so test runs
  show it too.
- Cause: `GetGormokSnoboldPick` (`GormokSnobolds.cpp`, old line 141) gives a healer or ranged rider's
  snobold to every DPS with no range test; generic `reach spell` (rel 20) walks a far one, the stomp
  walk (rel 63) undoes it.
- Fix: while Gormok is engaged a ranged DPS takes a snobold only within its spell range
  (`IsWithinCombatRange`, `reach spell`'s own test), 2 yd inside it to switch and the full range to
  keep its current target (`GormokSnobolds.cpp:135-155`), else stays on Gormok. `nb.snobold` writes
  `far` when every candidate was out of reach. The carrier still walks its snobold to Gormok's melee,
  where most ranged reach it.

**Note 2, Icehowl: ranged walk in the daze instead of hitting him (tactic, built).**

- Evidence: daze 5:51.1-6:06.1. Ranged closed 2-5 yd by `reach spell` at its start (to 44.1 yd, his
  reach 14), then the breath spread's 5 s lead (`ICEHOWL_SPREAD_DAZE_LEAD_MS`, `IcehowlBreath.cpp:358`)
  sent them to their bearings at 6:01.2-6:02.4: 26-44 yd walks (Hellflame and Malediction 44,
  Trueshot and Stormweaver 34). `--charge` daze table: ranged moving 25-35% of the stun.
- Trade-off measured on 80 dazes (scratch replay, layouts 5 s before the stun's end against 0.3 s
  after): a random post-daze breath target freezes 5.05 with today's lead, 5.95 with ranged left where
  they stood, 7.57 with no lead at all; the actual first breaths after a daze froze 5.09, 8.61 at the
  no-lead layout. The lead walked ranged 18.7 yd on average.
- Built: ranged DPS skip the breath-stand walk for the whole daze and take their bearings once it
  ends (`IcehowlTriggers.cpp:35-37`); `reach spell` still closes range. Healers and melee keep the 5 s
  lead: a healer walking costs no damage, and melee swing within reach on the way.

**Next window should show.** `--snobold`: few or no ranged walks on a snobold pick with Gormok up,
`far` picks for ranged on the far side, snobolds still dying (carried seconds as before, ~9-13).
`--charge` daze table: ranged moving under ~10% of the stun, no `icehowl move to breath stand` from a
ranged DPS inside a daze. `--breath` first after a daze: about 6 frozen on average (5.1 with the
full lead).

**Points to navprobe.** None: no new coordinate.

**Shared code.** None; Beasts files and the reader only.

**Review.** Root cause holds: the `--snobold` walk counts reproduce (27/30 here, 21/17 on
`649_250_…1795906185`); Stormweaver's accepted `reach spell` at 0:23.79, Hellflame 63.7 yd off, ran it
from 25 to 9 yd of Gormok before the stomp walk at 0:26.14, three cycles; the rider stood 32.5-72.3 yd
off at every accepted walk. The daze stand walks reproduce (26.0-44.2 yd, 6:01.2-6:02.2). One code
path at 10 and 25, N and H, with or without a player (a skull still wins; the carrier and the
post-Gormok picks are untouched). Daze build: the user's note asks for it; its cost, about 0.9 more
frozen on the first breath after a daze, is in the doc. Reading the next window: only `reach spell`
rows mean a far chase; a stomp walk alone on a snobold pick (Fel, Hellflame here) is a ranged already
in reach standing inside 22 yd.
