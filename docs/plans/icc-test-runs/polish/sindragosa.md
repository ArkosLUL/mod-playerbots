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
lands. Blistering Cold: Icy Grip (33.5 s after the pull, 35-40 s after her
landing descent starts, so 32-37 s after she touches down) pulls everyone
onto her, then a 5 s cast, 25 yd. What kills raids:
a tank lost at the opening (her melee and Cleave on the raid), Frost Aura
once tanks or healers fall, Asphyxiation in unworn air tombs, 25H Backlash.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`).

**Layout (decision 120)**, unprobed: hold spot H (4426.0, 2484.57), her
facing north; drag spot (4446.75) while she lies over 2 yd south of H and for
every tank after the air release. Stands polar from her latched spot (latched
while she stands still, 2 yd drift; round L through the fly-in): T 0°/18,
M 257°/17, S 270°/30, Tout 0°/27, escapes 270°/30, 250°/30, 230°/31,
A 310°/31, B 235°/31. Air: stage (4453.0, 2484.57), tomb columns x 4426 and
4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07),
(4432.5, 2491.07)).

**Status on f6aff54e5** (30 pulls per difficulty, one per pool; 0 clean):

- A: 25N last phase in 9 of 10, closest 20%, median 30%; 25H 71-86%,
  median 83%.
- B: 25N median 98% (8 wipes at 97-99.5% by 2:03: no tank held her at the
  opening); 25H 77-99%, median 91%.
- C: 25N last phase in 9 of 10, closest 25%, median 32%; 25H 68-88%,
  median 78%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 55/59: tombs other than the hide tomb reach the release
   at 57-100%, prisoners take up to 22 ticks; some held tombs break before
   the 4th bomb. r3 hides by tomb health (142).
2. `melee flank` 30/60: 25N B 9/10 and 25H B 9/10 (no stance, r3 fix);
   25H A 8/10, C 4/10, unrooted: a tank dies before the first air phase in
   8 of 20 25H A and C pulls (holder at 38% 0.25 s into icch10).
3. `opening` 18/60, all B: the warrior and bear tanks took Defensive
   Stance or bear form 2-11 s after the pull. r3 stance.
4. 25H `backlash` 29/30, `unchained grip` 29/29: 76% of non-carrier hits
   within 9 s of Icy Grip, 14% in the air, 9% elsewhere. r3 grip stop (141);
   the air share is question 1.
5. `unchained last` 18/18: casts begun before the hold (or before Unchained
   Magic landed) finish into it, and a carrier's Heroism slipped through the
   250 ms phase lag. r3 cast cut.
6. `buffet peak` 13/18: bots hide behind the first last-phase tomb only,
   peaks 5-15; likely A's hide off the floor with her at x 4437. Next round.
7. `cold hits` 12/59, `cold drift` 10, `cold step` 9 (B 6), `far side` 9
   (all B), `air covers` 9/49, `tomb pace` 7/18, `last covers` 6/16,
   `air damage` 5 (all B), `swap stacks` 3/18, `heroism` 2/18.

**Fixes in place**

- r1 far side (120): verdict r3: `far side` 51/60, every fail a B pull no
  tank held.
- r1 air tombs (117): `air tombs` 59/59.
- r1 Instability (83, 84): `unchained hold` 60/60; `unchained last` 0/18,
  r3 cast cut.
- r1 heal split (85): 60/60. r1 Nitro (114) 56/56, spare AM (118) 3/3.
- r2 holder (wait, T 18, latch while still, drag spot, fly-in stands round
  L): verdict r3 holds wherever a tank holds her: 25N A and C `melee flank`
  20/20, `far side` 40/40; her x stays ≤ 4449 before the last phase in 59/60
  (runaway gone); last-phase drift to 4463-4473 in 4/18.
- r2 pets off a floored held tomb: verdict r3 open (failure 1).
- r2 reader (`air damage`, `air covers`, `heal split`, `cold drift`,
  `asphyxiation`): `air damage` 54/59, every fail a B pull.
- r3 tank stance from her fly-in (`icc sindragosa tank stance`).
- r3 heroic grip stop (141, `sg.gripstop`) and the stop's cast cut.
- r3 bomb hides by tomb health (142).
- r3 reader: `opening`, `unchained grip`.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Holding non-tanks off her first swing: her first victim comes from the
  zone pull either way; the fix is a tank ready to taunt.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131);
heroic grip stop (141); bomb hides over every held tomb (142). Done call:
not done; baseline f6aff54e5.

**Open questions**

1. Heroic carriers in the air phase: they stage and hide with the raid (no
   grid nodes in the air), so Instability carried from the ground expires
   among it (14% of 25H non-carrier Backlash on f6aff54e5). Choice: a carrier
   with Instability at takeoff keeps its ground node until Instability drops,
   then stages; or leave it. Recommended: keep the node, since Instability
   lasts at most 5 s after its last cast and beacons land about 10 s after
   takeoff.

## Round 3 (build f6aff54e5, first full window)

**Read:** `w147-sindragosa-25n-job7.md`, `w147-sindragosa-25h-job8.md`;
`--guide`, `--air`, `--cold`, `--unchained`, `--tanks` on all 60 traces;
openings of `631_222` (25N B), `631_172` (25H A); `--last` and `sg.hide` of
`631_254` (25N A); Instability rows of `631_256` (25N C); scratch timing of
Backlash against Icy Grip and of her x per pull; core
`boss_sindragosa.cpp` timers; `PlayerbotAI.cpp:336-421` (a casting bot
yields before its tick).

**Deaths** (25N / 25H): Frost Aura 313/309, her melee 154/225, Asphyxiation
155/89, Frost Breath 121 (ground breath 87, mostly B)/105, Cleave 89/85,
Backlash 10/62, Chilled 34/39, Ice Tomb 19/16, Frost Bomb 17/17, Blistering Cold 10/4,
Tail Smash 10/3. 25N B pulls lose healers and melee to her melee at
0:00-0:08 and wipe by 1:27-2:03; A and C first die at 1:13-1:39 to
Frost Bomb, Asphyxiation and Frost Aura as the first air phase ends.

**Failures and causes**

- B opening: `631_222` holder Icnfaa (warrior) `icc sindragosa taunt`
  FAILED at 0:00.024, Defensive Stance first cast 9.368, her first tank
  victim 13.2 s; her victims a pet, healer Icnfac (dead 3.0 s), melee. Every
  B pull: stance at 2.5-9.6 s, bear form at 1.7-11.4 s: the stand walk
  (`ACTION_RAID + 2`) outranks the class stance (`ACTION_HIGH + 9`), and
  Taunt and Growl need them. Same fix as Festergut and Blood-Queen.
- 25H Backlash: 1952 of 2554 non-carrier hits within -1..+9 s of a grip;
  carriers keep casting into the grip (decision 141).
- `unchained last` (`631_256`): Incinerate started 5:42.2 lands 5:43.5 (last
  phase 5:43.07); Chain Heal 6:28.1 lands after Unchained Magic at 6:29.87;
  Heroism by carrier Icndan at 5:43.073. The hold blocks new casts only, and
  a casting bot runs no tick, so another bot's duty pass must cut it.
- Air tombs (`631_263` `--air`): bombs 1-4 hide behind 1-2 tombs; held tombs
  end at 0-97%, prisoners take 0-22 ticks.
- Last phase (`631_254`): she at x 4437.4; one hide window (tomb 1161,
  6:21.9-6:30.9), peaks 5-15 for the rest; A at 310°/31 off her lands its
  hide near (4460, 2458), likely off the floor. Not fixed.

**Fix**

- `SindragosaTanks.cpp` `GetSgTankStance`, node `icc sindragosa tank stance`
  at `ACTION_RAID + 12` in the between-pulls block, gated on
  `IsSgPresent` (her fly-in on).
- `SindragosaTick.cpp` `UpdateGrip`: grip due at pull + 33.5 s or touchdown +
  32 s, `sg.gripstop` from 6.5 s before it until her Cold cast ends (review:
  landing + 35 s left 3.6 s, under Instability's 5 s, before grips that
  came 32.1 s after the bots saw her land on f6aff54e5);
  `SindragosaUnchained.cpp` `UpdateHolds` holds heroic carriers through it
  and reads the last phase from her live state; `CutStoppedCasts` requests
  an interrupt of a carrier's preparing cast under either stop.
- `SindragosaWalks.cpp` `UpdateBombHide`: among floor hides, the nearest
  within 5% of the most health reachable 1 s before the blast, else the
  nearest.
- Reader `opening` and `unchained grip`, with tests.

**Shared code:** none changed.

**Next window should show:** `opening` PASS in every pull, B's 25N median
near A's and C's; `melee flank`, `far side`, `air damage` passing on B;
`unchained grip` 0 unstable and `backlash` hits cut by about three quarters
at 25H; `unchained last` PASS; `--air` hides over 3 or more tombs per air
phase, held tombs at 20-30% at the release, `asphyxiation` at most 3 ticks.

**Verdict on r2:** the holder fix holds where a tank holds her (25N A and C
`melee flank` and `far side` 40/40, no runaway before the last phase); the
B and 25H flank failures come from the opening and tank deaths, not the
chase.
