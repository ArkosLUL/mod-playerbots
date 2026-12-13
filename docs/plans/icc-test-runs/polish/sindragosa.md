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
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces; they
land about 17 s before the 3rd blast, the 4th marker drops about 0.5 s after
the 3rd blast, the release comes about 6 s after it, and Asphyxiation (8% max
health per s) starts about 1.4 s before the release. At touchdown melee and
tanks take her, so tomb damage halves. Blistering Cold: Icy Grip (33.5 s
after the pull, 32-37 s after she touches down) pulls everyone onto her, then
a 5 s cast, 25 yd. What kills raids: a tank lost to her melee (25H at the
opening or after the first Cold), then Frost Aura, Frost Breath and Cleave on
the raid; Asphyxiation in air tombs still standing after touchdown; Frost
Aura on Mystic Buffet stacks in the last phase; 25H Backlash.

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

**Status on 347e9b710** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 14%, 28%; 25H 73%, 83%.
- B: 25N 25%, 27%; 25H 79%, 85%.
- C: 25N 22%, 29%; 25H 72%, 82%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 60/60: 25N 3.3 of 5 prisoners still tombed at touchdown,
   116 of 140 Asphyxiation deaths after it; 4.7 a pull (5.6). r6's fix
   failed its aim, so stuck under decision 188's form; question 1.
2. `spare tombs` 38/60 (25N A7 B7 C9, 25H A5 B5 C5): spares fired on but
   16 of 392 dead by the release.
3. `melee flank` 26/60 (25H A9 B9 C7, 25N A1): 25H tanks die at 0:40-0:47
   after the first Cold (Cleave 39k, breath 35k, melee 33k on about 65k);
   at the opening a melee warrior died to her first swing in 5 pulls (r7)
   and 3 tanks at 3.2-3.7 s.
4. 25N `buffet peak` 23/29.
5. `backlash` 21/60 (25H A6 B6 C9): 129 non-carrier hits (98), 70 on stage
   walkers (r7), 32 at a node (A 26), 23 from re-picked nodes (B 14, C 9), 4
   without one.
6. `cold hits` 16/60 (mostly 25N, the 5th Cold late in the last phase),
   25N `tomb pace` 15/20, `cold drift` 10/60: not looked at.
7. 25N `last covers` 9/26; `opening button` 8/60 (25N A4 C3, 25H A1:
   paladin tanks offered none, Divine Protection not castable at the pull,
   likely a cooldown carried over, not verified); 25N `healer hide` 7/26,
   `chilled last` 5/29, `swap stacks` 5/29, `heroism` 2/29; `cold step`
   5/59, `unchained hold` 3/60, `far side` 3/60; `cover deals`, `chilled
   ground`, `air covers`, `opening` 1.

**Fixes in place** (verdicts on 347e9b710)

- r1 far side (120) 57/60; air tombs (117), heal split (85), Nitro (114),
  spare AM (118) pass; Instability hold (83, 84) `unchained hold` 57/60.
- r2 holder (wait, T 18, latch while still, drag spot): 25N `melee flank`
  29/30; pets off a floored held tomb hold; reader lines: `air damage`
  passes.
- r3 tank stance from her fly-in: `opening` 59/60; heroic grip stop (141)
  and its cast cut: `unchained grip` passes; last-phase cast cut with the r4
  reader grace: `unchained last` passes.
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
- r5 heroic carriers keep their node into the air while unstable (149): its
  carriers now splash the stage walk (r7); an unstable carrier whose node
  fouls takes the clear node nearest itself: re-pick hits 6 to 23; held-tomb
  wear line (floor plus 25 points); heal split beacon-first fails its aim.
- r6 spare air tombs from the 3rd blast (171): 2-3 kept, spares fired on,
  almost none dead by the release; fly-in HoTs and shields (172) `fly-in
  hots` 60/60; opening tank buttons (172) `opening button` 52/60, 25H tank
  deaths in the first 15 s 6 to 3.
- r7 DPS bots hold her target through the ICC opener; heroic stage walk
  waits clear of members holding Instability; reader `first swing`,
  `--unchained` `stage walk`. Not yet judged.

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
for `asphyxiation` while each round's fix holds for its own cause (188).
Done call: not done; baseline f6aff54e5, 347e9b710 0 clean of 60.

**Open questions**

Answered: question 1 plan decision 196 (yes).

1. Once she lands, melee DPS bots switch from the air tombs to her, and tomb
   damage drops from about 91k a second to 50k while 25N prisoners are still
   tombed in 3.3 of 5 tombs; 116 of 140 25N Asphyxiation deaths come after
   touchdown, a median 5 s after it. Should melee DPS bots keep breaking the
   released air tombs after she lands until every prisoner is out, skipping
   tombs in her front half (breath and Cleave), with the tanks on her?
   Recommend yes: it is the only lever left on `asphyxiation`, whose r6 fix
   failed, and it costs a few seconds of melee damage on her per air phase.

## Round 7 (build 347e9b710, first window)

**Read:** `w151-sindragosa-25n-job7.md`, `w151-sindragosa-25h-job8.md`;
`--guide` on all 60 traces, tallied per composition; 25H Backlash by the
carrier's spot and the victim's `sg.stand`; air tomb damage a second from
landing to the 3rd blast, the release, touchdown and the last prisoner out;
prisoners still tombed at touchdown and Asphyxiation deaths by time from it
(25N); spare tombs' health at the latch and the release; her first swings
and the events before them (25H); `opening button` fails.

**Deaths** (25N / 25H): Frost Aura 390/273, her melee 131/239, Frost Breath
89/170, Cleave 75/103, Asphyxiation 140/79, Chilled 43/33, Ice Tomb 36/14;
25N Blistering Cold 26, 25H Backlash 12. A pull: 25N Frost Aura 13.0,
Asphyxiation 4.7 (5.6), her melee 4.4 (6.0); 25H Frost Aura 9.1, her melee
8.0 (7.7), Frost Breath 5.7.

**Picked:** 25H Backlash on stage walkers (the stuck rule waived, decision
187) and the 25H opening's first swing (part of `melee flank`). Asphyxiation
(waived in decision 188's form): its cause is a plan change, question 1.

**Causes**

- Stage walk Backlash: at takeoff carriers still unstable keep their ground
  node (149), mostly node 531 (4459.2, 2459.6) and 505/506; everyone else
  walks from S or M to the stage, a straight line passing 18.7-19.7 yd off
  that node with her drifted north, inside Backlash's 20 yd, as the
  Instability drops 1.2-4.6 s into the air phase. All 70 victims noted
  `sg.stand` `stage`; in 60 the carrier stood 24 yd or more off the stage
  itself, so only the walk crossed the splash. The stand wait covered beacons
  only.
- Opening first swing: in 5 25H pulls (`631_179` icch12 C, icch10 A, icch23
  B, icch2 B, icch4 A) a melee warrior at M, 17 yd from L and inside her
  reach, took `sg.target` `boss` at 0:00.03 with `icc.opener` `hold`. The
  shared opener's hold multiplier lets the first pick through so melee run
  in, so its auto attack landed (Trauma and Deep Wounds procs at
  0:00.07-0:00.13) before the holder's taunt, and her first swing at
  0:00.10-0:00.13 (60-75k) killed it. 25N: 30 of 30 first swings on a tank.
  The rejected idea "her first victim comes from the zone pull either way"
  was wrong here; dropped.
- Asphyxiation, not picked: tomb damage a second 92k landing to the 3rd
  blast, 109k to the release, 91k to touchdown, 50k after it, when 72% of
  melee and 91% of tank damage moves to her. 25N: 3.3 of 5 prisoners still
  tombed at touchdown, 42% of ticks after it, 116 of 140 deaths after it
  (median 5 s). Even at 100k a second, five 652,626 tombs outlast 3 ticks.
- Spare tombs: fired on (25N 244 of 282) but at the latch a median 48%
  (kept 62%) and 33.5% at the release 5.6 s later; dead by it 25N 14 of 282,
  25H 2 of 110.

**Fix**

- `SindragosaTargets.cpp` `ResolveTarget`: a DPS bot gets no target
  (`sg.target` `opener`) while `IsRaidOpenerHeld(ICC_OPENER, her)`; the
  target hold `Block` keeps the other pickers off her until a tank has held
  her 2 s (5 s cap).
- `SindragosaUnchained.cpp` `AssignUnchained`: heroic, `SgState::unstable`
  lists living untombed members holding Instability; `BacklashHazards` gives
  their positions but the bot's own. `SindragosaWalks.cpp` `UpdateWalks`: a
  stage walk also waits (`sg.stand` `wait`) while its straight walk passes
  within `BACKLASH_KEEP` (23 yd, moved to `SindragosaCommon.h`) of one.
- Reader: `--guide` `first swing`; `--unchained` splits air hits on bots
  walking to the stage (`stage walk`); tests.

**Shared code:** none changed (`ICC_OPENER` and `IsRaidOpenerHeld` used as
they are).

**Next window should show:** 25H `first swing` 30 of 30, no melee dead at
0:00; `--unchained` `stage walk` near 0 and 25H non-carrier hits well under
129, with no more Frost Bomb deaths from a later stage arrival.

**Verdict on r6:** 171 kept 2-3 tombs per air phase and the spares were
fired on, but almost none died by the release (25N 14 of 282, 25H 2 of 110),
so its aim failed; 25N Asphyxiation deaths still fell 169 to 140, ticks per
prisoner 10 to 9, prisoners freed 8.9 s after the release (9.1). 172:
`fly-in hots` 60/60, `opening button` 52/60, 25H tank deaths in the first
15 s 6 to 3 (the 3 at 3.2-3.7 s walking to the drag spot, three 33-45k
swings with only HoTs landing). 25H Backlash rose 98 to 129, air hits 38 to
70, all on stage walkers.
