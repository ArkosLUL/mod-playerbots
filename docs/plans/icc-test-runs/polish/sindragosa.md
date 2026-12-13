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
652,626 in 25-man traces; they land about 17 s before the 3rd blast, the 4th
marker drops about 0.5 s after the 3rd blast, the release comes about 6 s
after it, and Asphyxiation (8% max health per s) starts about 1.4 s before
the release. Blistering Cold: Icy Grip (33.5 s after the pull, 32-37 s after
she touches down) pulls everyone onto her, then a 5 s cast, 25 yd. What kills
raids: a tank lost to her melee (25H: two swings before any heal at the
opening, or after the first Cold), then Frost Aura, Frost Breath and Cleave on
the raid; Asphyxiation in partly worn air tombs; Frost Aura on Mystic Buffet
stacks in the last phase; 25H Backlash.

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

**Status on 852104884** (30 pulls per difficulty, one per pool; 0 clean;
25N in the last phase in 27 of 30, 20 on 5d8570dba), closest and median:

- A: 25N 23%, 31%; 25H 71%, 81%.
- B: 25N 25%, 33%; 25H 77%, 87%.
- C: 25N 23%, 26% (one wipe at 98%); 25H 77%, 85%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 56/59 (25N 30/30, 25H 26/29): held tombs at the release
   median 37% 25N, 58% 25H; prisoners freed 9.1 and 7.2 s after it, 10 and 8
   ticks. 25N Asphyxiation deaths 5.6 a pull (8.5 on 5d8570dba). Stuck
   (picked r3, r4, r5); r6 builds decision 171 against it.
2. `backlash` 19/60 (25H 17/30: A 6, B 5, C 6; 25N 2): 98 25H non-carrier
   hits (486 on 5d8570dba), 54 at a node, 38 in the air (A 22, B 0, C 16), 6
   from re-picked nodes. Stuck (picked r3, r4, r5); question 1.
3. `melee flank` 27/60 (25H 26/30: A 8, B 8, C 10; 25N 1): 25H tanks die at
   0:01-0:15 in 6 pulls to two swings (33.6k, 25.4k) before any heal (r6
   builds decision 172), else at 0:40-0:47, after the first Cold.
4. 25N `buffet peak` 17/27 (A 7, B 5, C 5): 37 of 91 last-phase beacons
   died before their tomb landed (25 of 57 on 5d8570dba).
5. 25N `tomb pace` 12/17: last-phase tombs live long.
6. `cold hits` 12/60 (25N 11), `cold drift` 10/60 (25H 7): not looked at.
7. 25N `healer hide` 7/23, `last covers` 6/23, `swap stacks` 6/27, `chilled
   last` 3/27, `cover deals` 3/30, `air covers`, `far side`, `heroism`,
   `spare mastery` 2; `opening` 1/30 (`631_263`: no tank held her until
   0:34.7 though the holder's taunt went out at 0:00.05), `unchained hold`,
   `cold step` 1; 25H `air tombs` 1/29.

**Fixes in place** (verdicts on 852104884)

- r1 far side (120): 58/60, fails 25N 2.
- r1 air tombs (117) 59/60; Instability hold (83, 84) `unchained hold` 59/60.
- r1 heal split (85), Nitro (114) pass; spare AM (118) 11/13.
- r2 holder (wait, T 18, latch while still, drag spot): 25N `melee flank` 29/30.
- r2 pets off a floored held tomb: holds.
- r2 reader (`air damage`, `air covers`, `heal split`, `cold drift`,
  `asphyxiation`): `air damage` passes.
- r3 tank stance from her fly-in: `opening` 59/60.
- r3 heroic grip stop (141) and its cast cut: `unchained grip` 30/30.
- r3 last-phase cast cut with the r4 reader grace: `unchained last` passes.
- r4 bomb hide spread (142): spreads, `asphyxiation` still fails.
- r4 hide spots raycast from the tomb: `buffet peak` 17/27.
- r4 heroic crowded cast cut: holds.
- r5 heroic carriers keep their node into the air while unstable (149): air
  hits 308 to 38.
- r5 an unstable carrier whose node fouls takes the clear node nearest
  itself: re-pick hits 160 to 6.
- r5 held-tomb wear line (floor plus 25 points): release health down, ticks
  unchanged.
- r5 heal split beacon-first: fails its aim (beacons dead untombed 44% to 41%).
- r5 reader `--unchained`: Backlash hits by where the carrier stood.
- r6 spare air tombs from the 3rd blast (171), fly-in HoTs and shields and
  opening tank buttons (172), reader `fly-in hots`, `opening button`, `spare
  tombs`; baseline on 852104884: `fly-in hots` 60/60 and `opening button`
  43/59 fail, `spare tombs` none kept.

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
carrier keeps its ground node into the air until Instability drops (149);
once the 3rd bomb blasts, held tombs no 4th-bomb hide needs are broken, two
or three kept (171); HoTs and shields on both tanks through her fly-in and a
tank button on her first hits, every difficulty (172). Done call: not done;
baseline f6aff54e5, 852104884 0 clean of 60; `asphyxiation` and `backlash`
stuck.

**Open questions**

1. Backlash is stuck by the rule (picked r3, r4, r5), yet each round's fix
   removed the cause it aimed at: 25H non-carrier hits 486 to 98 on r5 alone
   (air 308 to 38, re-picks 160 to 6). What is left is a different cause, 54
   hits at a node, not yet read. Waive the stuck rule for Backlash for one
   round, to pick the at-node hits. Recommend yes. Answered: plan decision
   187, waived until it passes, not one round.
2. `asphyxiation` is stuck too (r3, r4, r5). Answered: plan decision 188,
   waived while each round's fix holds for its own cause.

## Round 6 (build 852104884, first window)

**Read:** `w150-sindragosa-25n-job7.md`, `w150-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition, and the new lines as a
baseline; `--unchained` on the 30 25H traces; air tomb snapshot health at the
3rd blast and the release, prisoners' release delay and ticks over the 25N
air phases; last-phase beacons dead before their tomb; 25H tank deaths in the
first 15 s (`postmortem --death`, `631_178`) and the 25N C opening wipe
(`631_263`).

**Deaths** (25N / 25H): Frost Aura 355/295, her melee 180/230, Asphyxiation
169/87, Cleave 95/80, Frost Breath 85/137, Ice Tomb 29/27, Chilled 28/50,
Tail Smash 4/14; 25N Blistering Cold 12; 25H Backlash 11, Frost Bomb 5. A
pull: 25N Frost Aura 11.8, her melee 6.0, Asphyxiation 5.6 (8.5); 25H Frost
Aura 9.8, her melee 7.7 (9.6), Frost Breath 4.6.

**Stuck, nothing picked:** `asphyxiation` (r3, r4, r5) still fails 56 of 59
and `backlash` (r3, r4, r5) 17 of 30 25H, so both are stuck and no failure is
picked, as in Putricide's and Rotface's stuck rounds. The round builds only
the user's decisions 171 and 172 and the reader lines that judge them.

**Failures and causes** (not picked)

- Air tombs: 25N tombs stand at median 60% at the 3rd blast and 37% at the
  release (46% on 5d8570dba), 25H 58% (62%); prisoners are freed 9.1 s (25N)
  and 7.2 s (25H) after the release, median 10 and 8 ticks, unchanged. The
  4th marker is live 0.5 s after the 3rd blast, so the 4th bomb's hides are
  known then, about 6 s before the release.
- 25H Backlash, 98 non-carrier hits: 54 at a node (17 on 5d8570dba), 38 in
  the air (A 22, B 0, C 16), 6 from a re-picked node.
- 25H opening: in 6 pulls a tank died at 0:01-0:15 to two of her swings,
  33.6k and 25.4k, before any heal landed (`631_178`: a 59k warrior, its own
  Shield Wall held by the tank defensive hold at 40.57%); the other early tank
  deaths come at 0:40-0:47, after the first Cold.
- `631_263` (25N C) wiped at 98%: her first swings went to melee and healers,
  and no tank held her until 0:34.7, though the holder's taunt went out at
  0:00.05.
- Last-phase beacons: 37 of 91 died before their tomb landed (A 15/35, B
  11/21, C 11/35).

**Fix** (decisions 171, 172)

- `SindragosaWalks.cpp` `UpdateKeptTombs` (`RefreshDuties`): once three of an
  air phase's markers have blasted and one is live, keeps
  (`SgState::keptTombs`, `sg.tombkeep`) the air tombs with a hide from it,
  prisoners out of danger first, then others, healers, tanks, then the
  healthiest; half the air tombs, at least two. `UpdateBombHide` re-picks a
  hide among the kept. `SindragosaTargets.cpp` `AirBreakable`: an unkept air
  tomb is no longer held, and ranged break it in sight unless a bot hides
  behind it from the live bomb.
- `SindragosaSupport.cpp` `GetSgFlyInShieldTarget`, a pre-pull node: through
  her fly-in, healer bots put Power Word: Shield, Renew, Rejuvenation,
  Lifebloom or Riptide on each tank in reach and sight, the holder first; a
  paladin's Sacred Shield on the first only.
- `SindragosaTanks.cpp`: the first 10 s of the pull on the ground are a tank
  button window for the holder and her victim, physical buttons only; a human
  tank is called the same.
- Reader: `--air` kept tombs, hides and spares; `--guide` `fly-in hots`,
  `opening button`, `spare tombs`; tests.

**Shared code:** none changed.

**Next window should show:** `spare tombs` passing, most spares broken by
the release, prisoners freed sooner with fewer ticks, 25N Asphyxiation deaths
under 5.6 a pull; `fly-in hots` and `opening button` passing; fewer 25H tank
deaths in the first 15 s and `melee flank` under 26 of 30.

**Verdict on r5:** the heroic air hold cut 25H air Backlash 308 to 38 (B 0)
and the nearest re-pick cut re-pick hits 160 to 6, both on aim, but `backlash`
still fails 17 of 30 (A 6, B 5, C 6) on node and A and C air hits. The wear
line lowered held tombs at the release (25N 46% to 37%, 25H 62% to 58%) and
25N Asphyxiation deaths fell 8.5 to 5.6 a pull, but ticks per prisoner held
at 10 and 8 and `asphyxiation` still fails in A, B and C. The beacon-first
heal failed: beacons dead before their tomb 44% to 41%, `buffet peak` 11/20
to 17/27. `tomb pace` now passes 5 of 17.
