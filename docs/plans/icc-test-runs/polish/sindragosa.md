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
everyone onto her, then a 5 s cast, 25 yd. What kills raids: a tank lost to
her melee (25H at the opening or after the first Cold), then Frost Aura,
Frost Breath and Cleave on the raid; Asphyxiation in air tombs still standing
after touchdown; Frost Aura on Mystic Buffet stacks in the last phase; 25H
Backlash.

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

**Status on eb505e4c1** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 23%, 26%; 25H 73%, 82%.
- B: 25N 26%, 29%; 25H 81%, 86%.
- C: 25N 19%, 28%; 25H 77%, 81%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 59/60: at touchdown 25N 3.6 prisoners still tombed a
   landing (25H 3.4); 25N 5.5 Asphyxiation deaths a pull (25H 2.9). Held
   tombs end the hold at a median 39% (25N), spares at about 51%: raid damage
   on tombs (about 90k/s), not the break order, is the limit.
2. `spare tombs` 41/60 (25N A9 B8 C8, 25H A7 B5 C4).
3. `melee flank` 28/60 (25H A8 B10 C9, 25N A1): after a holder dies. New
   `tank heal` fails 25H 29/30, 25N 23/27: healers walk to S while the
   holder drops (r9); 25H healer carriers sit a median 62 yd off the holder
   (question 3).
4. 25N `buffet peak` 19/28, `tomb pace` 18/21.
5. `cold drift` 16/60; `backlash` 13/30 (25H A4 B5 C4): 26 non-carrier hits,
   8 at a node, 7 walking to a re-picked node, 6 in the air, 6 on stage
   walkers; 9 on the holder (r9).
6. `last covers` 10/25, `cold hits` 8/60, `cold step`, 25N `healer hide`
   5/26, `swap stacks` and `chilled last` 5/28, `cover deals` and `opening
   button` 4, `air covers`, `far side` and `heroism` 3, `rear tombs` 2/51
   (25H), `air damage`, `spare mastery`, `first swing`, `chilled ground` 1.
   Not looked at: the Cold lines, `tomb pace`, `last covers`.

**Fixes in place** (verdicts on eb505e4c1)

- r1 far side (120) 57/60; air tombs (117), heal split (85), Nitro (114),
  spare AM (118) pass; Instability hold (83, 84) `unchained hold` passes.
- r2 holder (wait, T 18, latch while still, drag spot): 25N `melee flank`
  29/30; pets off a floored held tomb hold; reader lines: `air damage`
  passes.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` passes; last-phase cast cut with the r4
  reader grace: `unchained last` passes.
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
- r5 heroic carriers keep their node into the air while unstable (149);
  held-tomb wear line (floor plus 25 points); heal split beacon-first fails
  its aim.
- r6 spare air tombs from the 3rd blast (171): 2-3 kept, spares fired on;
  fly-in HoTs and shields (172) pass; opening tank buttons (172) 56/60.
- r7 DPS bots get no target through the ICC opener: `first swing` 59/60;
  heroic stage walk waits clear of Instability. Pass.
- r8 melee DPS break air tombs in her back half after touchdown (196):
  `rear tombs` 49/51, 25N prisoners past 12 ticks 31% to 24%. A carrier
  holding Instability takes the nearest node and waits while its walk would
  splash: 25H non-carrier hits 102 to 26. On aim.
- r9 healers stop their stand walk for a tank under 50% in reach (197); a
  carrier whose Instability lands after its pick re-picks; a waiting
  carrier holds its casts; a walk taking over from another of hers goes out
  at once. Not yet judged.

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

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131);
heroic grip stop (141); bomb hides over every held tomb (142); a heroic
carrier keeps its ground node into the air until Instability drops (149);
two or three held tombs kept for the 4th bomb, the rest broken (171); HoTs
and shields on both tanks through her fly-in and a tank button on her first
hits (172); the stuck rule waived for `backlash` until it passes (187) and
for `asphyxiation` while each round's fix holds for its own cause (188);
melee DPS keep breaking air tombs after she lands until every prisoner is
out, skipping her front half, the tanks on her (196); a healer in heal reach
of a tank under 50% stops its stand walk and heals until the tank is back
over 50%, Cold runs, splash dodges and hides first (197, built r9).
Done call: not done; baseline f6aff54e5, eb505e4c1 0 clean of 60.

**Open questions**

3. On 25H, healer bots that carry Unchained Magic stand too far from the
   tank to heal it. Damage-dealer carriers choose their grid node first and
   take the free nodes nearest the raid (decision 119), 25-32 yd from T. The
   healer carriers choose after them and get nodes 55-87 yd away. Over the
   window a healer carrier stood a median 62 yd from the holder, and more
   than 40 yd (out of heal reach) in 77% of samples. Should healer carriers
   choose their nodes before damage-dealer carriers, so they get the nodes
   nearest the tanks? The cost: damage dealers then stand farther out and
   may lose some damage on her for the Unchained window. Recommend yes: on
   25H a dead holder loses the pull, and 25H `melee flank` fails 27 of 30
   after a holder dies.

Answered: question 2 plan decision 197 (yes), built r9; question 3 plan
decision 219 (yes); decision 210's seven healers deferred by decision 220.

## Round 9 (build eb505e4c1, first window)

**Read:** `w153-sindragosa-25n-job7.md`, `w153-sindragosa-25h-job8.md`;
`--guide --air --unchained --tanks --stands` on all 60 traces, tallied per
composition; per landing the prisoners and their ticks against ab30657c7;
each 25H Backlash with its carrier's pick, Instability aura and moves; the
25H openings: the holder's hits, the healers' distance and actions; every
`move` refused by the gate behind another of her walks (scratch); healer
carriers' distance to the holder.

**Deaths** (25N / 25H): Frost Aura 374/305, her melee 158/224, Asphyxiation
165/86, Cleave 81/137, Frost Breath 78/101, Chilled 52/38, Ice Tomb 34/11;
25H Frost Bomb 17, Backlash 13; 25N Tail Smash 8, Blistering Cold 6. A pull:
25N Frost Aura 12.5, Asphyxiation 5.5, her melee 5.3; 25H Frost Aura 10.2,
her melee 7.5, Cleave 4.6.

**Picked:** decision 197 (the 25H opening); 25H Backlash on the holder
(decision 187); her walks held by the move gate.

**Causes**

- 25H opening: `631_176` Ichyaa took 29k, 35k and 33k at 0:00.1, 1.6 and
  3.4 and died at 0:03.388; under 50% from 0:01.7 while all five healers,
  24-25 yd off, ran `icc sindragosa stand` until 3.2 s. The new `tank heal`
  line fails 29 of 30 25H pulls.
- Backlash on the holder, 9 hits. In 5 pulls Instability landed 57-274 ms
  after the carrier's role pick (`631_218` Icibab 57 ms, node 466;
  `631_196` 116 ms, 441; `631_209` 274 ms, 395, 3 hits; `631_199` 211 ms,
  491; `631_176` 235 ms, 466): `AssignUnchained` re-picked only on a fouled
  node, so it kept its role node 25-32 yd from T and walked past the holder
  unstable. In `631_205` a waiting carrier (`spot 516 wait`) cast to 3
  stacks: the wait held its walk, not its casts.
- Move gate: `631_190` Ichwba's unchained walk to node 189 was refused
  (`ok 0`, `r wait`) for 4.3 s behind its own stand move, so it kept
  walking to S and splashed 6 stage walkers at 0:51.672. r8 cleared the gate
  only when a walk's own spot moved. Window totals (`--stands` gate lines:
  refusals, time held, holds of 1 s or more): 25H unchained after stand
  209, 199 s, 60; stand after unchained 208, 186 s, 70; 25N stand after
  splash 231, 202 s, 47; buffet hide after splash 247, 189 s, 51; buffet
  hide after stand 149, 119 s, 36.
- Healer carriers out of reach (question 3): damage-dealer carriers take
  nodes 466, 441, 491, 505, 506, 516, 531 first.
- Asphyxiation: no new bug; the limit is tomb wear (item 1).

**Fix**

- `SindragosaWalks.cpp` `FallingTank`, `UpdateWalks`: a healer bot on its
  stand walk (not parked at its stand, which keeps its heal side), not
  unchained-held or beaconed, with a live, untombed tank under 50% within
  38 yd and sight, stops (`SgBotState::tankHeal`, halted,
  `sg.stand` `heal`); `SindragosaHeals.cpp` `GetSgHealTarget` returns that
  tank first.
- `SindragosaUnchained.cpp` `AssignUnchained`: a carrier whose Instability
  differs from its pick's re-picks (the nearest node once unstable);
  `UpdateHolds`, `CutStoppedCasts`: a waiting carrier holds and cuts casts.
- `SindragosaActions.cpp` `WalkTo`: a walk whose last move another of her
  walks booked (`SgBotState::booked`, `SetSgWalkBooked`/`GetSgWalkBooked`
  in `SindragosaState.cpp`) clears it and goes out at once.
- Reader: `--guide` `tank heal`, `--stands` gate lines; tests.

**Shared code:** none (`IccSindragosaBossWalkAction` is hers).

**Next window should show:** `tank heal` passing in most pulls and no 25H
holder dead in the first 5 s; no Backlash on the holder from a carrier's
node walk, `backlash` under 13/30; the `--stands` gate lines near empty;
`far side`, `cold step` and `healer hide` no worse from walks taking over at
once (watch for a bot flicking between two walks).

**Verdict on r8:** on aim. 196: `rear tombs` 49/51; 25N prisoners past 12
ticks 31% to 24%, median out after landing 5.0 to 4.8 s, latest 21.2 to
14.9 s; still tombed at a landing 25N 3.61 to 3.57, 25H 2.82 to 3.39,
because the tombs outlast the damage. Carrier rules: 25H non-carrier hits
102 to 26 (re-picked walks 58 to 7), `backlash` 17 to 13 of 30. Walks
turning at once: `far side` 5 to 3 fails, `cold step` 5 to 5.
