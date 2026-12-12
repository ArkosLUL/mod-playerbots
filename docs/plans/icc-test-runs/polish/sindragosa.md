# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground phase, then an air phase 50 s in and every 110 s
while above 35%; at 35% the last phase (Mystic Buffet, last-phase beacons
every 18-22 s), no more air phases. Air phase: she rises where she stands,
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
hangs at the far station for all four bombs (blast 5.5 s after each marker,
sight-blocked by tombs), and lands at L 5.5 s after the 4th. Air damage only
as she rises, beacons and lands. Ice Tombs 113k/453k/113k/453k; Asphyxiation
(8% max health per s) starts 22.5 s after the tomb, about as the 4th bomb
lands. Blistering Cold: Icy Grip pulls everyone onto her, then a 5 s cast,
25 yd.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact. A holder walking ahead of
her therefore drags her along at its own pace; with her latched spot
re-latched while she moved, T kept moving ahead and the holder walked her
off the balcony tip (floor ends near x 4476 on her line).

**Layout (decision 120)**, unprobed: hold spot H (4426.0, 2484.57), her
facing north. Drag spot (4446.75) is H plus her chase stop: the holder's stand
while she lies over 2 yd south of H, still while she chases it, and every
tank's in the air after the release, so she lands and chases a still tank to H.
At the pull the holder is still south of her (x 4407-4413 as she lands).
Stands polar from her latched spot (latched only while she stands still, 2 yd
drift; round L through the fly-in): T 0°/18, M 257°/17, S 270°/30, Tout
0°/27, escapes 270°/30, 250°/30, 230°/31, A 310°/31, B 235°/31. Air: stage
(4453.0, 2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57,
2497.57 (10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on f094c7a60** (three pulls per difficulty, pools 1-3, no kill;
every pool rule unjudged):

- A: 25N wipe 82% (she chased the free tank, Cleave killed six melee at
  0:10); 25H 97% (the holder walked her north, both tanks dead by 0:24).
- B: 25N 79% (a healer and a melee to her first swing at 0:00); 25H 95%
  (healer at 0:00, holder at 0:03, breath on the ranged at 0:11).
- C: 25N 69% (three air phases, 9 Asphyxiation deaths, breath on tanks);
  25H 85% (Backlash after Icy Grip, Tail Smash at 0:44).

**Open failures**, ranked by pulls missed:

1. Positioning runaway, 6/6: `melee flank` 18-61% in front, `cold drift`
   17-26 yd in 5, `cold step` 20-23 yd in 2, she off the tip in 94, breath and
   Cleave on the raid. Fixed in r2, unverified.
2. Asphyxiation, 6/6 (4-16 ticks per prisoner): the non-hide air tombs reach
   the release at 57-100% (hiders hit only their hide's tomb, ranged cast
   little between hides); hide tombs drain through the 20% floor (DoT and
   proc ticks, pets, swings until the hold node runs) and three broke before
   the release, one 1 s before the 4th bomb (88: 5 Frost Bomb deaths). Pets
   fixed in r2; the wear itself is question 2.
3. Opening first swing, 3/6: healers dead at 0:00 (77, 107, 108). Fly-in
   stands now round L, so walks to S stay out of her reach; her first victim
   can still be a non-tank.
4. 25H Backlash after Icy Grip, 2/3 (107: 8, 108: 78 hits): carriers gripped
   into the raid with Instability. Question 1.
5. Ice Tomb landing deaths (9 25N, 4 25H) and Frost Aura after the tanks or
   healers fell: read again once 1-3 hold.

**Fixes in place**

- r1 far side (120): stands, drag, Tout and escapes with floor checks, air
  stage and columns, ranged on her in the air within 30 yd. Verdict r2: she
  reaches x 4423 in 6/6, but overshoots north and runs away (failure 1).
- r1 air tombs (117): two columns of three, nearest free spot per beacon.
  Verdict r2: passes 6/6.
- r1 Instability (83, 84): carriers hold at 3 stacks before the last phase.
  Verdict r2: `unchained hold` passes 6/6; last phase never reached.
- r1 heal split (85): 3 and 2 at 25. Verdict r2: right in 6/6 (77's fail was
  the reader counting a healer dead at 0:00).
- r1 spare Aura Mastery (118), Nitro Boosts (114): nitro passes in the 5
  pulls that used it; spare never dealt (no last phase).
- r2 holder: waits while she chase-moves at it or beyond her melee range
  (`sg.stand` `hold`); T at 18 yd; her spot latches only while she stands
  still, 2 yd; drag spot while she lies south of H, and for every tank after
  the release; fly-in stands round L.
- r2 pets: the tomb hold calls a pet off a held tomb at its floor.
- r2 reader: `air damage` from her snapshot health, `air covers` excuses dead
  paladins, `heal split` counts the healers dealt a duty, `cold drift` 8 yd,
  `asphyxiation` 3 ticks per tomb; `--air` tomb health and prisoners.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Holding non-tanks off her first swing: her first victim comes from the
  zone pull either way.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131).
Done call: not done; baseline f094c7a60.

**Open questions**

1. 25H Backlash: should carriers stop casting from about 6.5 s before the
   earliest Icy Grip (33.5 s after the pull, 35 s after each landing) until
   the Cold ends, heroic only? Recommend yes: the grip drops them into the
   raid with up to 3 Instability, and the burst follows within 3 s.
2. Air tomb wear: should bomb hides spread over the held tombs (each bot
   behind the held tomb with the most health that covers it, not the nearest),
   so melee wear every tomb toward its floor before the release? Recommend
   yes, keeping the 20% floor: the non-hide tombs now hold 57-100% at the
   release, about 1M damage the raid can't deal before Asphyxiation kills.

## Round 2 (build f094c7a60, first window)

**Read:** `w145-sindragosa-25n-job3.md`, `w145-sindragosa-25h-job4.md`;
traces `631_77` (25N B), `631_88` (25N A), `631_91` (25N C), `631_94` (25H A),
`631_107` (25H B), `631_108` (25H C), `--guide`, `--air`, `--cold`, snapshots,
`act` rows; core `TargetedMovementGenerator.cpp`, `boss_sindragosa.cpp`.

**Deaths** (25N / 25H): Frost Aura 25/28 (mostly after tanks or healers
fell), her melee 17/23, Frost Breath 12 (91) / 14 (107 at 0:11), Cleave
10/7 (88: six at 0:10), Ice Tomb 9/4, Asphyxiation 9/2, Blistering Cold 0/9
(94), Frost Bomb 5 (88) / 0, Chilled 4/1, Backlash 2/2, Tail Smash 0/2.

**Failures and causes**

- Runaway: in 94 the holder's move targets went 4451, 4458, 4465, 4480,
  4492 as her spot re-latched each 3 yd while she followed it; she ended at
  (4472, z 191.8) and the holder fell to z 172. In 108 at 0:40.5 the holder
  walked back from Tout as the Cold ended and she ran 21 yd onto it. At each
  landing the holder walked to the drag spot as she chased: she stopped at
  x 4440-4455. Core: a moving target in melee range gets a contact path.
- `air damage` 0k in 6/6 was the reader: `dmg` rows only record damage to
  players; her snapshot health drops 0.04-0.91% in every air phase.
- `air covers` 3 fails were the reader counting dead or busy paladins (107
  Ichcac dead 0:11; 94 Ichbaa dead, Ichbab carrying; 88 Icnbaa dead, Icnbab
  on cooldown). Now 3 PASS, 3 n/a.
- `heal split` 77: Icncba died at 0:00.004 before any split; 2/2 of 4 is the
  strategy's share for four.
- `cold drift` ≤ 3 yd can't hold: after Tout at 27 she chases to 20.75. Now 8.
- `asphyxiation` "no tick" can't hold under the plan: the first tick comes
  about as the 4th bomb lands. Now ≤ 3 per tomb; still FAIL 6/6 (failure 2).
  Tomb health at the hold's end: 91 air 1 814 0%, 813 89%, 812 83%, 811 81%,
  810 7%; tomb 897 (88) fell from 20% at 1:12.7 to gone at 1:23.9 under
  Ignite, disease, poison and Necrosis procs and the ghoul's Claw.

**Fix:** `SindragosaWalks.cpp` (`WaitsForHer`, `StandKind::Drag`, tanks to
the drag spot after the release), `SindragosaTick.cpp` (latch while still,
2 yd; L while out of combat), `SindragosaCommon.h` (T 18 yd),
`SindragosaTargets.cpp` and `SindragosaActions.cpp` (pet off a floored held
tomb). Reader and tests as in Fixes in place.

**Review:** the holder reaches only x 4407-4413 by her landing (all six
pulls), so a drag spot kept to while she can't chase first moved her at her
first Frost Breath (8.1-10.6 s, 1.5 s), too short a walk from T to the drag
spot: `far side` would fail at the pull. The holder now takes the drag spot
whenever `sg.drag` is `1` and holds still while she chases it: she drags in
steps, each ending within 0.4 s of it standing still inside 20.75 yd.

**Shared code:** none changed.

**Next window should show:** `--guide` `melee flank` ≤ 10%, `cold step`
25-30, `cold drift` ≤ 8 and `far side` passing in every pull; `--stands` the
holder's `hold` after each landing and Cold; her x never past about 4460
before the last phase; no healer dead at 0:00; no Frost Breath or Cleave
death on a non-tank; `--air` hide tombs at or above about 10% at the hold's
end and no cover tomb gone before it; `air damage`, `air covers`, `heal split`
passing.
