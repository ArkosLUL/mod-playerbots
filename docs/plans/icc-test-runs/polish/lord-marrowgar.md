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
polish for the mechanics: not polished, `--guide` fails on `5d8570dba`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, engage on `2ecfc013c`,
round walks on `5d8570dba`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 50-95k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks round him to the pull point 18 yd past his spot
  (`pull` from 3.5-5.2 s), then 4 yd to the tank spot, under his plain swings,
  dealing no threat but its taunt. Paladin main tanks (A, C) take him at
  0.2-0.8 s and mostly park on the pull point at 8.0-8.6 s; the B warrior
  taunts at 0.5-1.3 s and parks at 9.6-10.4 s, as Bone Slice opens. A Daze
  (1604) from behind can let him follow it onto the tank spot. Paladin main
  tanks lay Consecration at 1.6-2.6 s.
- Threat: a newcomer in melee range takes him at 110% of his victim's threat,
  out of it at 130% (`ThreatManager::ReselectVictim`). His melee reach is
  22.25 yd.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd from it, on the bearing
  from it to him. A main tank walking through him pushes him that way; one
  dodging past 22.25 yd at the pull point drags him off his spot.
- Storms end with him on an anchor: from 180 (2.6 yd from the tank spot) the
  recentre pull walks 35 yd east onto the storm stack and round him back;
  from 60/300 it walks west, clear of the raid. Coldflame often holds the walk
  round him until Bone Slice resumes. At 25h a 180 storm can leave the tanks
  dodged 8 yd west of him (`tight`, the east side under an earlier cross):
  the 30° `round` point then lies past the floor's edge (x −427) and under
  the cross's 8 s patches, and the walk clamps to the tank's own spot. Bone
  Storm ticks fall with √(d − 9) from his centre past 10 yd and can be
  parried from the front (Deterrence, 90 s cooldown against storms 90-95 s
  apart; none from a spike). Coldflame is partly resistible.
- Killing Spree ends 6.5 yd behind him, on a Coldflame line's first patch.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second, ignores immunities and stuns
  (no saves cast on it); heroic spikes go on in storms. At 10 all three
  ranged are Coldflame baits 31 yd out, so a bait's spike gets two ranged; at
  10H that is too slow (median 11.0 s) and pinned bots die to Impaled or to
  Coldflame and Bone Storm.
- Threat at 10: a combat rogue outran the walking main tank at 0:14-0:23 in 15
  of 60 10-man pulls on `42a171ef9`; his swings at it killed the healers.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest judged build of each size** (clean of valid
pulls):

| | 25n `5d8570dba` | 25h `5d8570dba` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 8 of 10 | 10 of 10 | 6 of 10 |
| B | 10 of 10 | 8 of 10 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 10 of 10 | 10 of 10 | 3 of 10 |

10h on `f89dd28f9`: 6/6/9 clean (decision 50). 25h on `2ecfc013c`: 9/8/10.

**Open failures** on `5d8570dba`, of 60 pulls, per composition 25N A/B/C,
25H A/B/C:

1. Lone Bone Slice as it resumes: 20 swings at a tank with the other tank
   past 5 yd in Bone Slice's first 4 s, in 18 pulls (4/3/1, 3/3/4); 1 the
   first swing at 10 s (icch26 B, its warrior dead at 0:11, the off-tank
   11.7 yd off). Most come after a storm, the main tank still walking round
   him back to the tank spot (iccn8 B 3:01, its main tank dead at 3:02):
   open question.
2. Back on spot, 10 (1/0/1, 3/4/1): 5 a stalled 25h `round` walk (icch2,
   icch16, icch29, icch23, icch4, 13-27 yd off; r11 fix); icch13 A's first
   storm ended 29 yd south-east and he overshot the tank spot chasing the
   pull walk (a wipe at 52%); iccn9, iccn1, icch6, icch26 8.4-10.0 yd.
3. Slice clear, 8 (0/0/0, 2/6/0): icch2, icch16, icch29, icch5, icch17,
   icch23, icch20, icch4; 5 of them the item 2 stalls.
4. Personal saves, 8 (0/0/0, 3/4/1), regraded by decision 150: mostly storms
   that offered none, as `GetLmStormHit` counts only his current charge and
   under-reads a bot he is about to reach (icch12 0 of 4, icch2 3 of 5).
5. Stack inside, 3 (0/0/0, 1/0/2): icch24, icch19, icch27.
6. Frost aura, 3 (0/0/0, 1/2/0): icch29 15 of 18, icch26 7 of 9, icch7 11 of
   13.
7. Slice shared, 2 (0/0/0, 2/0/0): icch16 54 of 61, icch13 28 of 34.
8. Deterrence, 2 (0/0/0, 1/1/0): icch16, icch20.
9. 25h wipes and heavy pulls: icch13 A reset at 52% (item 2), icch29 B reset
   at 17% (both tanks dead to Bone Slice at 3:03 and 3:12, after a stalled
   round walk), icch16 A 13 dead and icch23 B 10, both after stalled round
   walks. Both wipes had bots drop off the floor's west edge (z 42 to 34 and
   lower, some to −117) at x −427 to −426, y 2212-2219: icch29's tanks at
   3:01, walking on from the `tight` spot toward the 30° point (−427.85,
   2218.87) once the patches expired, the off-tank dying down there (z 24);
   10 of icch13's at 1:56, after both tanks died. Wants a navprobe there.
10. 10H spikes outlive their victims (waived, decision 50).
11. Not rechecked since `6e1e78f04`: members other than tanks channelling
    Ritual of Souls past the engage.

Deaths on `5d8570dba`: 25N Bone Slice 1; 25H Bone Slice 44 in 11 pulls,
Coldflame 10 in 6, Impaled 7 in 3, Bone Storm 6 in 4. Kill medians 25N 3:06,
25H 4:16 (4:06 on `2ecfc013c`).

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
  `5d8570dba`.
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips Deterrence on cooldown or on a spike,
  covers nothing could cast or the kill cut, and personal saves for a bot low
  only on a spike. Worked: stack inside 31/60 → 2/39 on `f6aff54e5`.
- r9: a rogue's generic Tricks of the Trade held while its pick is not a
  tank; brake against his victim while it is a living tank; damage dealers
  hold persistent ground area spells near him until Bone Slice opens; his
  victim's dodge on a tank stand stays within 21.25 yd of him; one 8-minute
  cover a storm (decision 145); frost aura reader off a spike. Worked: Tricks
  on a non-tank and swings at a non-tank with every tank alive 0/60 on
  `2ecfc013c` and `5d8570dba`.
- r10: before Bone Slice resumes, the off-tank stands beside the main tank's
  stand while the main tank walks to it and it is clear of Coldflame. Worked
  in part: lone swings in Bone Slice's first 4 s 50 in 31 pulls → 20 in 18,
  at 10 s 12 → 1, slice shared 4 → 2.
- r11: each `round` step takes the first of 30°, 60° and 90° on the floor and
  clear of Coldflame; `--recentre` prints `stood`; `--guide` counts a
  bot's own unoffered personal save (decision 150). Verdict next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth. Blocking every tank
taunt as the other ICC bosses do (r8): the main tank's class taunt is how it
takes him back. The off-tank beside the main tank's stand after Bone Slice
resumes (r10): a `round` stand runs 30° (7 yd) ahead of the main tank.

**User answers in force:** two tanks at 10 and 25; five healers at 25, two at
10 (decision 61); the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28); a change runs at
every difficulty unless its mechanic is heroic-only or normal loses by it
(decision 30); 10H bait spikes (decision 49) unbuilt and 10h waived (decision
50); the video guide is the main tactic source (decision 62); healers stay
inside him, soaks stay a triangle (decision 63); every mechanic in every pull
(decisions 127, 131); at most one 8-minute cover a storm (decision 145); a
personal save cast in its window counts though not offered (decision 150); a
`frostWantsMastery` hook only if `--covers` shows Aura Mastery never dealt
(decision 151): dealt and cast in 30 of 60 25n storms and 41 of 86 25h on
`5d8570dba`, so not built.

**Open questions** (waiting on the user; not built):

- Walk back after a post-storm pull: from 2 s before Bone Slice resumes, the
  main tank holds where it stands until the off-tank is beside it, then
  finishes the walk to the tank spot. Recommend yes, held only while he
  stands within 8 yd of his spot so back on spot still passes: the lone
  swings left (item 1) are mostly that walk. Answered: plan decision 176,
  to build.
- 25h engage: if the Dazed chase keeps costing pulls, the main tank waits for
  him inside the door and backs him to the tank spot facing him.

## Round 11 (build `5d8570dba`, decisions 150, 151)

**Read:** reports `w149-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices`, `--recentre`, `--covers` and
`--brake` on all 60; scratch reads of the main tank's `lm.stand`, `lm.walk`
and `move` rows in every phase opening on a `round` stand (here and on
`2ecfc013c`), where each storm ended and where the tanks dodged, and every
bot under 25% in a storm with its casts from the storm's start.

**Deaths:** 25N Bone Slice 1 (iccn8 B, its main tank alone at 3:02). 25H
Bone Slice 44 in 11 pulls (icch29 B 9, icch23 B 10, icch13 A 7, icch16 A 5,
icch2 B 4), Coldflame 10 in 6 (icch16 5), Impaled 7 in 3 (icch13 5), Bone
Storm 6 in 4 (icch16 3). Wipes: icch13 A at 52%, icch29 B at 17%.

**Stop rules:** not polished (25h `--guide` FAILs, 8/8/10 clean). Not stuck.
This is the third pick of a Coldflame-held recentre (r3, r4): if `stood`
still shows it next window, call stuck.

**Previous fix (r10) verdict**, 25N A/B/C, 25H A/B/C: pulls with a lone swing
in Bone Slice's first 4 s 5/7/3, 4/6/6 → 4/3/1, 3/3/4 (swings 50 → 20); the
10 s swing lone 12 → 1 (icch26 B, warrior dead at 0:11, off-tank 11.7 yd
off); slice shared 0/0/1, 1/2/0 → 0/0/0, 2/0/0; slice clear 8 → 8. Worked
in part. Back on spot 5 → 10 is not r10's: 10 phases opened on a `round`
stand on `2ecfc013c` too, 5 standing 5-14 s (icch2 and icch13 wiped there).

**Decision 151:** `--covers` shows Aura Mastery dealt and cast in 30 of 60
25n storms and 41 of 86 25h; no hook.

**Decision 150:** `--guide` personal saves now count the bot's own saves
(`own_saves`: an untriggered cast on itself of a class save or healthstone)
from 3 s before the storm to 2 s after it fell low. 13 FAILs → 8 (0/0/0,
3/4/1); the rest mostly storms that offered nothing (State item 4).

**Picked:** the 25h `round` walk standing still after a storm (State items
2, 3 and 9; 6 pulls, 4 of them wipes or 10+ dead). 10 phases opened on a
`round` stand, all 25h (25n none); in 7 (6 pulls) the main tank stood 5.8-9.5
s before Bone Slice resumed, 51 s; 78 s over every 25h phase (25n worst
2.9 s). In icch2,
icch16, icch29, icch23 and icch4 he was 13-27 yd off his spot as it resumed.
Root cause (bug): a storm ending on the 180 anchor leaves the tanks dodged
`tight` 8 yd west of him at (−426.0, 2211) (icch2, icch29, icch23, icch20),
the east side under an earlier cross at (−406.2, 2211). `RoundHim`'s only
point, 30° round at 13.5 yd, falls at x ≈ −429.7: past the floor's edge
(x −427) and 3.5 yd from the cross's 135° and 225° rays, whose 8 s heroic
patches cover it. `TankWalk`'s short point clamps to the tank itself: its
`move` rows read `there` again and again at (−427.0, 2211.3) in icch23 and
(−426.9, 2212.0) in icch29 until the patches expire. icch4 1:20 stalls the
same way with him at (−418, 2232.6) after a dodge north.

**Fix** (Marrowgar only, `RoundHim` in `MarrowgarStands.cpp`): each step
tries 30°, 60° and 90° (13.5, 15.1 and 18.4 yd, inside his 21.25 yd chase
hold) and takes the first whose point is within 1 yd of
`ValidateFloorPoint` and 6 yd clear of Coldflame; else the first on the
floor; else the old 30° point. Runs at every size and difficulty: a normal
3 s patch or an on-floor point simply keeps the 30° step. Reader:
`--recentre` adds `stood`, a main tank on a `round` stand, walk not `none`,
moving under 0.3 yd between samples up to 1 s apart, until Bone Slice
resumes; `--guide` personal saves count unoffered own saves. Tests for both.

Not fixed: icch13's overshoot (one pull); item 1's walk back (question);
the personal save prediction near his charges (item 4); stack inside, frost
aura and Deterrence (2-3 pulls each).

**Shared code touched:** none.

**Review:** icch29's tanks also dropped off the floor's west edge at 3:01
(State item 9); the 60° and 90° steps head in from that edge, the 30° one
still runs along it. A 60° or 90° step leads the off-tank 14-22 yd ahead of
the main tank (30°: 7 yd), so a round walk still taking one as Bone Slice
resumes can leave the main tank alone; and from 11.5 yd a 90° step dips to
9.8 yd of him, so he may back off.

**Next window should show:** `--recentre` `stood` with no 25h phase at 5 s
or more (7 phases in 6 pulls, 51 s on `5d8570dba`) and 25n no worse
than 2.9 s; back on spot under 10 and slice clear under 8 FAILs, no 25h wipe
from a stalled round walk; lone swings in Bone Slice's first 4 s at most 20;
personal saves at most 8; heroism, soaks, covers, wrath and Tricks as on
`5d8570dba`; kills no slower (25N median 3:06, 25H 4:16).
