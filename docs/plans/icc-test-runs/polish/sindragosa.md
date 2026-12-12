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
as she rises, beacons and lands. Ice Tombs 113k/453k/113k/453k in the DB,
652,626 in 25-man traces; Asphyxiation (8% max health per s) starts 22.5 s
after the tomb, about as the 4th bomb lands. Blistering Cold: Icy Grip
(33.5 s after the pull, 35-40 s after her landing descent starts, so 32-37 s
after she touches down) pulls everyone onto her, then a 5 s cast, 25 yd.
What kills raids: a tank lost to her melee (25H: at the opening or after the
first Cold), then Frost Aura, Frost Breath and Cleave on the raid;
Asphyxiation in partly worn air tombs; Frost Aura on Mystic Buffet stacks in
the last phase; 25H Backlash.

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

**Status on 5d8570dba** (30 pulls per difficulty, one per pool; 0 clean;
25N in the last phase in 20 of 30, 27 on f12edcb70):

- A: 25N 24-54%, median 31%; 25H 70-88%, median 81%.
- B: 25N 30-48%, median 33%; 25H 78-90%, median 88%.
- C: 25N 31-58% (one reset), median 38%; 25H 74-89%, median 84%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 60/60: hides spread over four or five tombs per bomb, but
   the raid's 83-93k a second on tombs (109k needed) left them at 25-75% at
   the release; 25N Asphyxiation deaths 8.5 a pull (6.5 on f12edcb70). The
   tomb multiplier barred DoTs and area damage at any health. Third pick in
   r5 (r3, r4): stuck if it still fails most pulls on the r5 build.
2. `backlash` 32/60 (25H 30/30; 25N 2 pulls of 1-2 hits): 486 25H
   non-carrier hits (A 190, B 104, C 192), 308 in the air from Instability
   carried past takeoff, 160 from walks to a re-picked node, 17 at a node, 1
   without. Third pick in r5 (r3 grip, r4 cast cut): stuck if 25H still
   fails most pulls.
3. `melee flank` 28/60 (25H A 7, B 10, C 10; 25N B 1): melee in her front at
   the opening and after a holder dies; 25H tanks take two 38-39k hits before
   a heal lands (question 2). Block and crush are in the combat logs only.
4. `cold drift` 16/60 (9-26 yd): not looked at.
5. 25N `buffet peak` 11/20: 25 of 57 last-phase beacons died before their
   tomb landed, leaving no hide in 4 of 20 last phases. r5 heals beacons.
6. 25N `tomb pace` 11/11: last-phase tombs live long; the r5 wear line lets
   DoTs and area damage on the newest one.
7. `last covers` 9/17, `cold hits` 7/60, `cover deals` 4/55, `far side`
   4/60, `cold step` 3/60, `air covers` 3/56, `healer hide` 3/16, `heroism`
   2/20, `unchained hold`, `air damage`, `chilled reset`, `chilled last` 1.

**Fixes in place** (verdicts on 5d8570dba)

- r1 far side (120): 56/60, fails 25H B 1, C 3.
- r1 air tombs (117) 60/60; Instability hold (83, 84) `unchained hold` 59/60.
- r1 heal split (85) 60/60, Nitro (114) 41/41, spare AM (118) 5/5.
- r2 holder (wait, T 18, latch while still, drag spot): 25N `melee flank` 29/30.
- r2 pets off a floored held tomb: holds.
- r2 reader (`air damage`, `air covers`, `heal split`, `cold drift`,
  `asphyxiation`): `air damage` 59/60.
- r3 tank stance from her fly-in: `opening` 60/60.
- r3 heroic grip stop (141) and its cast cut: `unchained grip` 30/30.
- r3 last-phase cast cut with the r4 reader grace: `unchained last` 20/20.
- r4 bomb hide spread (142): spreads, but `asphyxiation` 60/60 (failure 1).
- r4 hide spots raycast from the tomb: `buffet peak` 25/27 to 11/20 fails.
- r4 heroic crowded cast cut: 25H ground Backlash 210 to 178 hits.
- r5 heroic carriers keep their node into the air while unstable, casts cut
  and held there (149).
- r5 an unstable carrier whose node fouls takes the clear node nearest itself.
- r5 held-tomb wear line: DoTs and area damage until 25 points above the floor.
- r5 heal split: a beaconed non-tank first, under `AlmostFullHealth`.
- r5 reader `--unchained`: Backlash hits by where the carrier stood.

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
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): every bot
  reads the same health, so all pile onto one tomb.
- Back to one hide tomb per bomb: against 142, and on f12edcb70 it left the
  last tomb untouched; the raid needs more damage on tombs, not less spread.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131);
heroic grip stop (141); bomb hides over every held tomb (142); a heroic
carrier keeps its ground node into the air until Instability drops (149).
Done call: not done; baseline f6aff54e5, 5d8570dba 0 clean of 60.

**Open questions**

1. Air tombs released from the 3rd bomb: break every held tomb no bot needs
   as a hide for the 4th bomb once the 3rd blasts, keeping two or three.
   Breaking after the 4th bomb, at 83-93k a second, takes about 1.5 s per
   tomb even at its 130k floor, so the last prisoners pass 3 Asphyxiation
   ticks however well tombs are worn. Changes WH 20% (117). Recommend yes.
   Answered: plan decision 171, to build.
2. 25H tanks: HoTs and shields on both tanks during her fly-in, and a tank
   cooldown on her first hits; a 59k warrior takes two 38-39k hits in 1.6 s
   before any heal lands, and her melee kills 9.6 a pull from there. A new
   opening duty. Recommend yes. Answered: plan decision 172, to build at
   every difficulty.

## Round 5 (build 5d8570dba, first window)

**Read:** `w149-sindragosa-25n-job7.md`, `w149-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; `--unchained` on all 30
25H traces, Backlash hits against Instability drops, takeoffs and
`sg.unchained` nodes (`631_180`, `631_211`); snapshot tomb health, damage on
tombs against damage on her per class and the tomb multiplier's vetoes over
the 25N air phases; deaths of the 57 25N last-phase beacons (`631_243`);
25H tank deaths (`postmortem --death`) and melee flank samples.

**Deaths** (25N / 25H): Frost Aura 316/281, Asphyxiation 256/82, her melee
132/287, Frost Breath 89/127, Cleave 52/92, Chilled 48/34, Ice Tomb 16/11,
Backlash 10/15, Blistering Cold 11/0, Tail Smash 3/8, Frost Bomb 0/3. 25N:
first deaths at 1:35 as the first air phase releases, Asphyxiation 8.5 and
Frost Aura 10.5 a pull. 25H: first death median 0:44, her melee 9.6 a pull.

**Failures and causes**

- Air tomb wear: the raid dealt 83-93k a second to tombs against the 109k
  five 652k tombs need to reach 20% in the 24 s to the release, leaving them
  at 25-75%. `IccSindragosaTombMultiplier` zeroed DoTs (`MostlyPeriodic`) on
  a held tomb at any health and area damage within 12 yd of one (vetoes:
  corruption, immolate, serpent sting, death and decay, blood boil,
  consecration, divine storm, fan of knives, volley, seed). In the air these
  classes dealt tombs a fraction of their damage on her: hunters 2.8 against
  8.1k a second, retribution 4.4 against 9.0, balance 3.5 against 7.0, shadow
  2.8 against 7.5, warlocks 4.5 against 7.5. Spread wear leaves every
  prisoner a partly worn tomb, where one-tomb wear freed most.
- 25H Backlash, 486 non-carrier hits: 308 in the air (A 134, B 62, C 112).
  Carriers cast at 47-49.9 s, she took off at about 49.9 s, and
  `AssignUnchained` dropped every node in the air, so they walked to the
  stage carrying Instability (`631_180`: 34 hits, all in the air). On the
  ground 160 came from a carrier walking, Instability up, to a node re-picked
  by the usual ranking (nearest S) once her drift fouled its own
  (`631_211` Icidaf, node 375 to 589, 13 hits); 17 at a node, 1 without one.
- Last-phase beacons: 25 of 57 died before their tomb landed, mostly to the
  14.7k Ice Tomb hit (`631_243`: a hunter at 39% as it landed), so 4 of 20
  last phases had no tomb to hide behind. `GetSgHealTarget` ranked the raid
  side by health under `MediumHealth` only.
- 25H tanks: a 59k warrior takes 38-39k hits with no heal landing in the
  first 1.6 s; the melee flank fails come from the opening and from the
  window after a holder dies, her victim the free tank at M. Nothing in the
  traces shows a bot fault; question 2.
- `cold drift` (25N iccn26 26 yd, iccn24 20 yd): not looked at.

**Fix**

- `SindragosaUnchained.cpp` `AssignUnchained`: in an air phase a heroic
  carrier keeps its node while it holds Instability and drops it after
  (149); on the ground an unstable carrier whose node fouls, or with none,
  takes the clear node nearest itself, healers too, until Instability drops
  (`SgState::unchainedNear`). `UpdateHolds` and `CutStoppedCasts`: heroic
  carriers hold and have casts cut in an air phase.
- `SindragosaTargets.cpp` `GetSgHeldTombs` marks a held tomb worn at its
  floor plus 25 points; `IccSindragosaTombMultiplier` zeroes DoTs and area
  damage only near worn tombs.
- `SindragosaHeals.cpp` `GetSgHealTarget`: raid healers take a beaconed
  non-tank first, under `AlmostFullHealth`.
- Reader `--unchained`: Backlash hits on non-carriers by where the carrier
  stood (air, a node re-picked within 6 s, its node, none), a test.

**Shared code:** none changed.

**Next window should show:** 25H `--unchained` no hits in the air and few
from re-picked nodes, Backlash deaths down; `--air` held tombs below 25-75%
at the release, 25N Asphyxiation deaths under 6.5 a pull and more pulls in
the last phase, `air damage` still passing; 25N last-phase beacons alive to
their tomb, `buffet peak` under 11 of 20; `tomb pace` passing in some pulls.

**Verdict on r4:** the bomb hide spread spread (four or five tombs per bomb)
but failed its aim in A, B and C: `asphyxiation` 10/10 each, 25N
Asphyxiation deaths 6.5 to 8.5 a pull. Hide spots from the tomb hold:
`buffet peak` 25/27 to 11/20 (A 3/7, B 5/8, C 3/5), `healer hide` no worse
(3/16). The heroic crowded cast cut held its target, ground hits 210 to 178
with at most 17 left at a node (107 from casts in flight), but `backlash`
still fails 10/10 in A, B and C on air and re-pick hits. The `unchained
last` grace holds (0/20).
