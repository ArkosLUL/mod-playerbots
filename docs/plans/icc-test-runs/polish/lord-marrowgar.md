# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring;
`--summary` prints `--slices`, `--guide` grades the video guide's tactics),
tests in `tools/botobs/tests/test_lord_marrowgar.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lord-marrowgar.md`. Older rounds:
`history/lord-marrowgar.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks (one pull per pool).
Decision 131 adds: every `--guide` line passes in every pull it applies to.
**Done call:** decision 50, good enough as on `f89dd28f9` (25n, 25h and 10n
pass; 10h 6/6/9 clean per design), 10h waived. Decisions 127 and 131 reopened
polish for the mechanics: not polished, `--guide` fails on `347e9b710`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, engage on `2ecfc013c`
and `347e9b710`, round walks on `852104884`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 50-95k at 25h, over its 54-61k
  health. Two tanks split it, 37-39k each a swing at 25h: healing falling
  behind still kills a stacked main tank (icch8 0:31 on `347e9b710`).
- Engage: he walks 15-26 yd toward the main tank at the door; it walks round
  him to the pull point 18 yd past his spot (`pull` from 3.5-5.2 s) and he
  follows back once it is past 22.25 yd, then it walks 4 yd to the tank spot,
  under his plain swings, dealing no threat but its taunt. Paladin main tanks
  (A, C) take him at 0.2-0.8 s and have him on his spot by 9 s; the B warrior
  taunts at 0.5-1.3 s, parks at 9.6-10.4 s, and he is 10-15 yd off as Bone
  Slice opens in 2-3 of 10 25h B engages, on his spot 0.5-4 s later. A Bone
  Spike Graveyard cast (3 s, at 10-15 s) roots him mid-walk (icch20 9 yd). A
  Daze (1604) from behind can let him follow the walk onto the tank spot.
  Paladin main tanks lay Consecration at 1.6-2.6 s.
- Threat: a newcomer in melee range takes him at 110% of his victim's threat,
  out of it at 130% (`ThreatManager::ReselectVictim`). His melee reach is
  22.25 yd.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, and once walking keeps closing on a moving victim until it stands
  still; backs off a victim within 10.9 yd to 11.5 yd from it. A main tank
  dodging Coldflame on the pull point as he arrives drags him on past his
  spot (iccn7 24.8 yd, iccn26 17.3); a pull walk passing him from the side
  drags him along it.
- Storms end with him on an anchor: from 180 (2.6 yd from the tank spot) the
  recentre pull walks 35 yd east onto the storm stack, where healers stand by
  heroic spikes, and round him back; from 60/300 it walks west, clear of the
  raid. Coldflame often holds the walk round him or the bear following it
  (`held`, `short`) until Bone Slice resumes. At 25h a 180 storm can leave
  the tanks dodged 8 yd west of him, where the 30° `round` point lies past
  the floor's west edge (x −427). Bone Storm ticks fall with √(d − 9) from
  his centre past 10 yd and can be parried from the front (Deterrence, 90 s
  cooldown against storms 90-95 s apart). Coldflame is partly resistible.
- Walk back: the off-tank, beside the main tank's live position relatched
  every 2 yd, makes the walk-back wait stop-and-go (0.1-0.6 s spans).
- Killing Spree ends 6.5 yd behind him, on a Coldflame line's first patch.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second, ignores immunities and stuns
  (no saves cast on it); heroic spikes go on in storms. At 10 all three
  ranged are Coldflame baits 31 yd out, so a bait's spike gets two ranged; at
  10H that is too slow (median 11.0 s).
- Threat at 10: a combat rogue outran the walking main tank in 15 of 60
  10-man pulls on `42a171ef9`; his swings at it killed the healers.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest judged build of each size** (clean of valid
pulls):

| | 25n `347e9b710` | 25h `347e9b710` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 9 of 10 | 10 of 10 | 6 of 10 |
| B | 10 of 10 | 8 of 10 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 10 of 10 | 10 of 10 | 3 of 10 |

10h on `f89dd28f9`: 6/6/9 clean (decision 50). 25h on `852104884`: 10/9/10.

**Open failures** on `347e9b710`, `--guide` FAILs of 60 pulls, per
composition 25N A/B/C, 25H A/B/C:

1. Back on spot 9 (1/3/0, 0/4/1): 7 post-storm phases where a pull ended with
   him 8-25 yd off and none may start after it, 4 off to the phase's end
   (icch29 51 s, iccn5 50 s, icch27 47 s, icch20 30 s, the wipe); causes in
   Fight model, chase, and icch29's pull point falling inside his leash as
   he moved. Engages icch20, icch26 (r13 fix). Question 2.
2. Personal saves 8 (0/0/0, 1/5/2): all unoffered; stack bots took two
   near-full ticks 8-10 yd from him in a storm's first 4-15 s. The known
   gap: `GetLmStormHit` counts only his current charge.
3. Stack inside 8 (0/1/0, 3/1/3), 1-4 ticks: bots walking in to him after a
   storm before their stand latches, two flung by a charge, a ranged on a
   spike. Not fixed.
4. Slice clear 6 (1/1/0, 2/2/0): 12 non-tank hits outside the icch8 wipe, 7
   beside a main tank on `wait` (icch7 5, r13 fix), others a bait or inner
   bot crossing a walking main tank.
5. Lone Bone Slice as it resumes (stuck, question 1): 15 swings in 11 pulls in
   its first 4 s, 9 with him on his spot, 7 of those with the main tank
   waiting on an off-tank 5-27 yd off that Coldflame held behind on the pull.
6. Slice shared 2: the wipes, icch8 (shared swings killed the main tank) and
   icch20 (post-storm, him 14.4 yd off, the bear held 10-16 yd behind).
7. Deterrence 1 (icch9).
8. 10H spikes outlive their victims (waived, decision 50).
9. Not rechecked since `6e1e78f04`: members other than tanks channelling
   Ritual of Souls past the engage.

Deaths on `347e9b710`: 25N Bone Slice 1; 25H Bone Slice 63 (55 in the icch20
and icch8 B wipes, 6 in icch7), Bone Storm 8, Impaled 5, Coldflame 3. Kill
medians 25N 3:05, 25H 4:04.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank.
  Worked: 25h farther 191 → 15.
- r2: post-storm pull decided as the storm ends. Worked: late starts 22 → 0.
- r3: tank stands walk through Coldflame to the clear point nearest the
  stand. Worked in part (finished by r4).
- r3 (decision 28): a spike holding a healer goes first. Worked: Impaled
  deaths 15 → 6 at 25h.
- r4: clear point over the stand's half facing the tank; a pull ends with him
  within 8 yd; a tank stand walk breaks a pinning cast. Worked: open
  post-storm pulls 18/51 → 5/54.
- r5: a warrior tank duty out of Defensive Stance casts it first. Worked:
  25h B 6 → 8 clean on `71b843665`.
- r6: damage dealer threat brake (`lm.brake`). Not judged alone.
- guide: storm cover rotation, healer paladins' Avenging Wrath, personal
  saves, hunter soaks with Deterrence, Frost Resistance Aura, Heroism after
  the main tank parks. Worked: no heroism, soak, cover or wrath FAIL on
  `347e9b710`.
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips for Deterrence and personal saves. Worked:
  stack inside 31/60 → 2/39 on `f6aff54e5`.
- r9: Tricks of the Trade held off a non-tank; brake against his victim
  while it is a living tank; persistent ground area spells held until Bone
  Slice opens; his victim's dodge on a tank stand stays within 21.25 yd of
  him; one 8-minute cover a storm (decision 145). Worked: Tricks on a
  non-tank and swings at a non-tank with every tank alive 0/60 since.
- r10: before Bone Slice resumes, the off-tank stands beside the main tank's
  stand while it walks to one clear of Coldflame. Worked in part.
- r11 (+ `2f7785951`): `round` steps of 30°, 60°, 90° on the floor and clear
  of Coldflame. Worked: no 25h `round` walk still 5 s, no fall off the edge.
- r12 (decision 176): from 2 s before Bone Slice resumes, with him within
  8 yd of his spot, the main tank waits (`lm.walk` `wait`) for the off-tank
  beside it. Worked in part: lone swings in Bone Slice's first 4 s with him
  on his spot 36 in 25 pulls → 9 in 8 on `347e9b710`.
- r13 (decision 183): the engage's phase is exempt from the 5 s pull cutoff,
  so an engage leaving him settled off his spot gets another pull. Verdict
  next window.
- r13: the main tank's wait ends while the off-tank's walk is `held`;
  `--recentre` cuts `lm.walk` at a death and adds `off`. Verdict next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk. Forcing bear form
on druid tanks (r5): they shift by 1.5 s, and it would undo caster form for
Rebirth. Blocking every tank taunt (r8): the main tank's class taunt is how
it takes him back. The off-tank beside the main tank's stand after Bone Slice
resumes (r10): a `round` stand runs 7 yd ahead of the main tank. Checking
"beside" once at the start of the walk back (r12 draft): iccn23's bear fell
from 2.3 to 7.6 yd behind on the walk. Cutting the walk-back wait back to end
as Bone Slice resumes (decision 184, judged r13): 46.0 of the 65.5 s waited
after it resumed started in its first 4 s, where lone swings fell 36 → 9; the
rest is stop-and-go with no Coldflame tick on the waiting tank.

**User answers in force:** two tanks at 10 and 25; five healers at 25, two at
10 (decision 61); the loop runs without asking; a spike holding a healer goes
first (decision 28); a change runs at every difficulty unless its mechanic is
heroic-only or normal loses by it (decision 30); 10H bait spikes (decision
49) unbuilt and 10h waived (decision 50); the video guide is the main tactic
source (decision 62); healers stay inside him, soaks stay a triangle
(decision 63); every mechanic in every pull (decisions 127, 131); at most one
8-minute cover a storm (decision 145); a personal save cast in its window
counts though not offered (decision 150); a `frostWantsMastery` hook only if
`--covers` shows Aura Mastery never dealt (decision 151, dealt, not built);
the main tank walks back beside the off-tank (decision 176, r12); the wait
holds through the normal phase (decision 184, kept r13); an engage leaving him
off his spot gets the main tank moving him onto it at every difficulty, no
door wait (decision 183, r13).

**Stuck:** lone Bone Slice as it resumes, picked r1, r10, r12, still present
on `347e9b710` (9 swings in 8 pulls with him on his spot): called stuck r13,
not picked; waiver asked (question 1).

**Open questions** (waiting on the user; not built):

Answered: plan decision 191 (Marrowgar done, no more rounds; both closed
unbuilt).

1. Waive the stuck rule for lone Bone Slice as it resumes in decision 177's
   form? r12's fix held for its cause (36 → 9); 7 of the 9 left have another:
   an off-tank Coldflame holds behind the main tank on the post-storm pull.
   Recommend yes.
2. Post-storm re-pull: when a post-storm pull leaves him settled over 8 yd
   off his spot, the main tank pulls again after the 5 s cutoff, as decision
   183 does for the engage. 4 of 120 phases on `347e9b710` left him off to
   the phase's end (icch20's a wipe). Cost: that pull walks through the
   swings, outside decision 176's 8 yd wait. Recommend yes.

## Round 13 (build `347e9b710`, decisions 183, 184)

**Read:** reports `w151-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices` and `--recentre` on all 60; scratch
reads of every main tank `wait` span against Bone Slice resuming (cut at
death), the tank and boss tracks of each `back on spot` FAIL (icch20, icch26,
icch29, iccn7, iccn26) and of the A and B engages (icch1, icch29), every
non-tank hit beside a tank, every `stack inside` tick, every bot low in a
storm off a spike; `postmortem.py` on the icch8 wipe.

**Deaths:** 25N Bone Slice 1 (iccn26 B, the main tank alone at 3:05 after a
post-storm pull left him 17.3 yd off, the bear 11.5 yd behind). 25H Bone
Slice 63: icch8 B wipe 28 (main tank dead to shared swings at 0:31, 37-39k a
swing from 53%, the bear 2.0 yd off; rezzed, dead the same way at 1:55),
icch20 B wipe 27 (phase 3: him 14.4 yd off after the pull, the bear held by
Coldflame 10-16 yd behind; the parked main tank took 70k alone at 3:08.9),
icch7 A 6, icch26 B 1, icch22 A 1. Bone Storm 8 in 6, Impaled 5 in 4,
Coldflame 3 in 3.

**Stop rules:** not polished: `--guide` FAILs in 23 pulls (25n 6, 25h 17).
Stuck: lone Bone Slice as it resumes (State); not picked.

**Previous fix (r12, decision 176) verdict:** lone swings in Bone Slice's
first 4 s with him within 8 yd of his spot 36 in 25 pulls → 9 in 8 (pulls
25N A/B/C 1/0/2, 25H 1/2/2); all lone swings in its first 4 s 39 in 26 → 15
in 11. Worked in part. 7 of the 9 hit a main tank on `wait` for an off-tank
5-27 yd off, left behind on the post-storm pull by Coldflame (`held` or
`short`; icch22's 39.8 yd at −2 s); icch9's main tank was parked, the bear
9.1 yd off. Back on spot 7 → 9 (25n 0 → 4, all post-storm, none a stalled
walk), slice clear 6 → 6.

**Decision 184:** keep the wait through the normal phase. Wait spans starting
after Bone Slice resumed: 65.5 s in 60 pulls, 46.0 s of them starting in its
first 4 s, where the 36 → 9 came from; the other 19.5 s are 53 stop-and-go
spans of 0.1-0.6 s on walks begun earlier, with 4 lone and 3 shared swings
and no Coldflame tick on the waiting main tank. Cutting it to end as Bone
Slice resumes drops the part that works. The harm found is another (picked
2). icch8's `waited` 72.0 s was a dead main tank's last `wait` running on:
5.7 s with the reader fix.

**Picked 1, decision 183 (engage spot):** he walks 15-26 yd toward the door
in every engage and follows the main tank's pull back; in B he was still off
as Bone Slice opened in icch20 (15.2 yd, a Bone Spike Graveyard cast rooting
him at 9 yd until 14 s) and icch26 (9.7 yd, on his spot 0.5 s later).
`PullFits` (`MarrowgarStands.cpp`) bars any pull from 5 s before Bone Slice
resumes, so an engage leaving him settled off his spot (icch5's Dazed chase
14 yd past it, earlier) stays so until the first storm. **Fix:** the engage's
phase (`sliceWindow` 1) is exempt from that cutoff: the main tank pulls him
back whenever he settles over 8 yd off, up to three pulls, every difficulty;
no door wait.

**Picked 2, slice clear (bug):** of 12 non-tank hits beside a tank outside
the icch8 wipe, 7 were beside a main tank on `wait`. icch7 A 3:01-3:06: the
post-storm pull from 180 left the main tank on its pull point by the storm
stack, healers by heroic spikes around it (Ichhao Impaled 0.8 yd off); it
waited for the bear, `held` by Coldflame 4.2-4.5 yd off from 3:02 to 3:04.5,
so the wait never ended; swings at +0.1 s (as it began), +2.6 s (in it)
and +3.9 s (on the stop-and-go walk after) killed 3, 2 and 1 healers and
ranged. icch26's main tank waited on a `held` bear 3:02.3-3:03.2 too.
Root cause (`WaitsForOffTank`, `MarrowgarStands.cpp`): the wait ends on
distance or the off-tank parked, never on an off-tank that cannot come.
**Fix:** the main tank walks on while the nearest off-tank's walk to its
stand is `held`, by the search its own walk runs (`FindTankWalk`, split out
of `TankWalk`); review: a real-player off-tank, which holds no stand, by
the same search toward the main tank. icch26's hit at 3:04.4 and icch22's
at 1:33.3 came with the bear `short`, still coming: not changed.

**Reader:** `--recentre` ends each tank's `lm.walk` span at its death and
adds `off`, his time over 8 yd off his spot from Bone Slice resuming to the
phase's end, with a total line. Tests for both.

**Not fixed:** back on spot after a storm (question 2: a pull after the
cutoff); personal saves (the known gap); stack inside (bots walking in before
their stand latches, or flung by a charge); lone swings (stuck); Deterrence
in icch9.

**Shared code touched:** none.

**Next window should show:** `--recentre` with no engage phase `off` over a
few seconds and any engage pull after +10 s ending with him within 8 yd; no
main tank `wait` while the off-tank is `held`, and non-tank hits beside a
waiting main tank under 7; lone swings in Bone Slice's first 4 s with him
on his spot no worse than 9; back on spot no worse than 9;
heroism, soaks, covers and wrath as on `347e9b710`; kills no slower (25N
median 3:05, 25H 4:04).
