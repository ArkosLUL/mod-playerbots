# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`, `--stands`), tests in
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
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces; they
land about 17 s before the 3rd blast, the 4th marker drops about 0.5 s after
the 3rd blast, the release comes about 6 s after it, and Asphyxiation (8% max
health per s) starts about 1.4 s before the release. At touchdown she faces
her holder on the drag spot and stops at x 4426-4431 within about 1 s; the
x 4426 tomb column and the H tomb then lie in her back half, the x 4439
column 45-59° off her facing, its middle tomb on her breath line. Blistering
Cold: Icy Grip (33.5 s after the pull, 32-37 s after she touches down) pulls
everyone onto her, then a 5 s cast, 25 yd. Tail Smash 20 s after the pull,
16-20 s after she touches down, then every 22-27 s: 1 s cast, 20 yd round a
point 20 yd behind her. What kills raids: the holder at the first landing
(1:25-1:50) or a Cold, then Frost Aura, Frost Breath and Cleave on the raid;
Asphyxiation in air tombs still standing after touchdown; Frost Aura on
Mystic Buffet stacks in the last phase; 25H Backlash. 25H runs under the 30%
zone buff (decision 205) from 72e8bfe59.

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
A 310°/27, B 235°/28 (245; at H A (4443.36, 2463.89), B (4409.94, 2461.63),
to navprobe); r10 heal-range escape on the probed Unchained grid
(29.5-34 yd off her, 25-32 off Tout, 45° off her breath line: nodes 456 and
466 at H, 431 and 441 at L, none 18 yd north of H). Air: stage (4453.0,
2484.57), tomb columns x 4426 and 4439 at y 2471.57, 2484.57, 2497.57
(10-man (4432.5, 2478.07), (4432.5, 2491.07)).

**Status on 72e8bfe59** (30 pulls per difficulty, one per pool; 0 clean;
25H not like-for-like with earlier builds), closest and median:

- A: 25N 25%, 32%; 25H 24%, 40%.
- B: 25N 24%, 27%; 25H 26%, 59%.
- C: 25N 21%, 31%; 25H 30%, 45%.

50b75b0cb (r10 in, no kill in 60 pulls) was read only for the animated
round's tactic table and baselines; no round has judged it.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 60/60, `spare tombs` 50/60 (25N A9 B10 C8, 25H A6 B7
   C10): raid damage on tombs (about 90k/s), not the break order, is the
   limit.
2. The holder at the Cold and the first landing (r10 lines, baseline on
   72e8bfe59): `cold healers` 60/60 (38 of 562 healers in 38 yd), `cold
   aura` 60/60 (62 of 246 Colds), `cold cover` 60/60 (4 of 281 windows),
   `cold button` 59/60, `grip hots` 28/60, `tomb victim` 15/60 (29 swings).
   25H holders died at 1:25-1:50 in 8 pulls (healer carriers 51-74 yd
   off, a tombed holder still her victim, two 39-40k swings unbuttoned).
3. 25N `buffet peak` 22/33, `tomb pace` 13/15, `last covers` 15/28.
4. `backlash` 14/30 (25H A5 B5 C4): 81 non-carrier hits, about 70 from
   re-picked walks (r10); 25H Frost Bomb 39 deaths, 32 on healer carriers.
5. 25H Tail Smash, 8.2 hits a pull on 50b75b0cb, about 210 of 230 on heroic
   carriers walking between S and a node behind or west of her: `131 tail
   smash` fails 3 of 4 baseline pulls (animated).
6. `tank heal` 22/56 on the r10 reader (279/300 25H, 171/187 25N healers);
   `cold hits` 12/60, `melee flank` 10/60 (25H 8), `air covers` 9, `cold
   drift` 9, `healer hide`, `heroism` and `swap stacks` 6, `cover deals` and
   `far side` 5, `cold step` 4, `rear tombs` 3, `chilled last` 2, `first
   swing` 1.
7. Animated lines on four 50b75b0cb pulls: `249 cloak` 4/4, `244 purge` and
   `246 breath buttons` 2/2 graded, `248 melee wear` and `245 B healers` 1/1.

**Fixes in place** (verdicts on 72e8bfe59)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) `unchained hold` passes.
- r2 holder (wait, T 18, latch while still, drag spot); pets off a floored
  held tomb hold; reader lines: `air damage` passes.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` passes; last-phase cast cut with the r4
  reader grace: `unchained last` passes (normal replaced by 244).
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
- r5 heroic carriers keep their node into the air while unstable (149);
  held-tomb wear line (floor plus 25 points).
- r6 spare air tombs from the 3rd blast (171); fly-in HoTs and shields (172)
  pass.
- r7 DPS bots get no target through the ICC opener: `first swing` 59/60;
  heroic stage walk waits clear of Instability.
- r8 melee DPS break air tombs in her back half after touchdown (196): `rear
  tombs` fails 3 of 60.
- r9 healers stop their stand walk for a falling tank (197): on aim, about
  92% stop; a carrier unstable after its pick re-picks and a waiting one holds
  casts: re-picks then splashed (r10 fix); walks take over at once: the gate
  lines are empty.
- r10 decisions 219 and 209, the re-pick and wait fix, the tombed-holder
  taunt; the opening tank button (172) gave way to the Cold button. Not yet
  judged.
- animated: decisions 244-246, 248, 249 and the Tail Smash walk wait (131).
  Not yet judged.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): every bot
  reads the same health, so all pile onto one tomb.
- Back to one hide tomb per bomb: against 142, and on f12edcb70 it left the
  last tomb untouched; the raid needs more damage on tombs, not less spread.
- A Frost Resistance Totem by the holder (r10): party-only, and no shaman bot
  dropped one in 60 pulls; the aura paladin's Cold run moves instead.
- Skipping nodes whose walk crosses the Tail Smash zone (animated): every
  damage dealer node's walk from S crosses it, so walks wait instead.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); air tombs (117);
spare Aura Mastery (118); damage-dealer carriers on the free node nearest the
raid (119, narrowed by 219: healer carriers pick first); far side (120, 124:
kept, judged on air damage); every mechanic in every pull (131); heroic grip
stop (141); bomb hides over every held tomb (142); a heroic carrier keeps its
ground node into the air until Instability drops (149); two or three held
tombs kept for the 4th bomb, the rest broken (171, kept by 247); HoTs and
shields on both tanks through her fly-in (172); the stuck rule waived for
`backlash` until it passes (187) and for `asphyxiation` while each round's
fix holds for its own cause (188); melee DPS keep breaking air tombs after
she lands (196); a healer in heal reach of a tank under 50% stops its stand
walk (197); the holder survives the first Cold: heal-range Cold runs, HoTs
before the grip, externals through the Cold and the first landing, its
button saved for the Cold (209, built r10); five healers at 25H (220, over
210, restated by 244); healer carriers heal to 5 stacks once 209 is measured
(211, waiting); last phase: normal carriers cast to 2 Instability (lane may
tune 2-3), heroic ones stay silent, a holy paladin's Divine Shield or a
mage's Ice Block once, every carrier free under her 8% (244); last-phase tomb
spots 27 yd (lane may tune 26-31), raid healers hide behind B's tombs too
(245); tank buttons from 3 Buffet stacks (lane may tune 3-5), externals at 5,
no taunt from a tomb (246); last-phase melee chilled or hiding wear the
newest tomb to its floor (248); a rogue at its Chilled stop casts Cloak of
Shadows when ready and keeps attacking (249); 83, 211, 117, 141, 171, 197 and
209 numbers lane-tunable (250). Done call: not done; baseline f6aff54e5,
72e8bfe59 0 clean of 60.

**Open questions:** none.

## Round animated (animated guide, no window)

**Read:** `g-guides.PLAN.md` round 2; `tactics/sindragosa.md` (rows checked
against the code); decisions 244-251; `facts/sindragosa.md` Gaps 1 (Tail
Smash); `--guide` on 25N `631_289`, `631_276` and 25H `631_249`, `631_232`
(50b75b0cb) for the new lines' baselines; `postmortem --coverage "icc
sindragosa"` on `631_289` and `631_249`.

**Tactics changed**

- 244, `Jobs/SindragosaUnchained.cpp`: a normal last-phase carrier latches
  its stop at 2 Instability (`UNCHAINED_LAST_STACKS`), a heroic one stays
  silent; under her 8% (`UNCHAINED_FREE_PCT`) every carrier casts freely.
  `LastPhasePurge`/`UpdatePurge`: a holy paladin healer without Forbearance
  casts Divine Shield, a mage without Hypothermia Ice Block (cancelled at
  once), once a pull, skipped when beaconed or tombed; new node `icc
  sindragosa purge` (`ACTION_RAID + 12`).
- 245, `Jobs/SindragosaCommon.h` `TOMB_SPOTS`: A 310°/27, B 235°/28 (23.3 yd
  off the Tail Smash point); `UpdateCold` sends a last-phase beaconed bot
  whose spot lies over 26 yd off her straight to it (`sg.cold beacon`);
  `UpdateBuffetHide`: raid healers hide behind any newest tomb, tank healers
  only in reach.
- 246, `Jobs/SindragosaTanks.cpp`: `DEFENSIVE_BUFFET_STACKS` 5 to 3.
- 248, `Jobs/SindragosaTargets.cpp` `WearsLastTomb`, `LastTombPick`: a
  last-phase melee DPS bot that is chilled or hiding behind the newest tomb
  takes it to its floor (`sg.target wear <tomb>`); `StandFor` keeps it off its
  stand.
- 249, `UpdateHolds`: a rogue at its Chilled stop with Cloak of Shadows ready
  casts it through the purge node and keeps attacking.
- Tail Smash (131, facts Gaps 1): `State/SindragosaTick.cpp` `UpdateTail`
  predicts her next smash (21 s after the pull, 17 s after a touchdown, 23 s
  after each cast); `Jobs/SindragosaWalks.cpp` `TailWaitDue`: a stand or
  carrier walk crossing 23 yd of the point behind her waits while the smash
  is due before it could clear (`sg.stand tail`); never the holder, swapper
  or a bot holding Instability.
- Reader: `131 tail smash`, `249 cloak`, `244 unchained last` (normal ≤ 2,
  heroic none), `244 purge`, `244 free cast`, `248 melee wear`, `245 tomb
  spots`, `245 B healers`; `246 breath buttons` takes the victim from the
  breath's `dmg` rows (her cast row names none, so it read n/a in every
  pull), own button from 3 stacks, external from 5; tests.

**Answers replaced:** 84 on normal (by 244). Boss-doc lane choices: tank
buttons from 5 to 3 stacks (246), tomb spots 31 to 27/28 yd and healer
hides only in reach (245).

**Not built:** taunt from behind a tomb (246 declines); seven healers (220);
211 waits on 209; guide rows 5, 7, 19 don't apply on this server or roster.

**Dead code removed:** none. 84's all-carrier stop was replaced in place;
the `--coverage` NEVER nodes are the drake pull's, Hand of Freedom, tank
stance and 25N `unchained magic`, all live mechanics that did not fire.

**Shared code:** none.

**Review.** The touchdown smash was timed from her descent start, 3 s late
(`TAIL_LANDED_MS` 19 to 16 s). A chilled melee hiding behind an older tomb
took the newest, out of its reach; it now wears only the tomb it hides
behind. `245 tomb spots` 25-31 yd passed the old 31 yd spots (21 of 38 window
156 tombs read 31.0), now 25-30; `244 unchained last` passed silent normal
carriers, now fails when none stacks.

**Next window's `--guide` should show** (baselines on the four pulls above,
25N then 25H): `131 tail smash` 0 hits (0, 1; 7, 4); `249 cloak` passing (0
of 23, 26; 22, 17 stops); `244 purge` passing (0 of 2, 0 of 1; n/a twice);
`244 unchained last` worst ≤ 2 on normal, none on heroic (both 25N fail, their
carriers silent; both 25H pass);
`244 free cast` graded once she reads under 8% (n/a all four); `248 melee
wear` wear picks and no chilled waits (5 waits on `631_289`, n/a three);
`245 tomb spots` at 27-28 yd (31.0 on `631_289`); `245 B healers` passing
(0 of 1 on `631_289`); `246 breath buttons` passing (1 of 3, 0 of 1; n/a
twice); `tomb pace`, `buffet peak` and `healer hide` no worse.

**Verdict on r10:** not judged; 50b75b0cb carries it, so the next polish
round judges r10 and this round together.
