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
polish for the mechanics: not polished, `--guide` fails on `852104884`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, engage on `2ecfc013c`,
round walks on `852104884`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 50-95k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks round him to the pull point 18 yd past his spot
  (`pull` from 3.5-5.2 s), then 4 yd to the tank spot, under his plain swings,
  dealing no threat but its taunt. Paladin main tanks (A, C) take him at
  0.2-0.8 s and mostly park on the pull point at 8.0-8.6 s; the B warrior
  taunts at 0.5-1.3 s and parks at 9.6-10.4 s. In 3 of 10 25h B engages on
  `852104884` he walked 15-16 yd toward the warrior at the door first, then
  stood while it walked round him, followed it back from 9.5 s and reached
  his spot only by 11-12 s. A Daze (1604) from behind can let him follow it
  onto the tank spot. Paladin main tanks lay Consecration at 1.6-2.6 s.
- Threat: a newcomer in melee range takes him at 110% of his victim's threat,
  out of it at 130% (`ThreatManager::ReselectVictim`). His melee reach is
  22.25 yd.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd from it, on the bearing
  from it to him. A main tank walking through him pushes him that way; one
  dodging past 22.25 yd at the pull point drags him off his spot, and a pull
  walk passing him from the side drags him along it (icch23 B: 16 yd past
  his spot, onto the pull point).
- Storms end with him on an anchor: from 180 (2.6 yd from the tank spot) the
  recentre pull walks 35 yd east onto the storm stack and round him back;
  from 60/300 it walks west, clear of the raid. Coldflame often holds the walk
  round him until Bone Slice resumes. At 25h a 180 storm can leave the tanks
  dodged 8 yd west of him (`tight`), where the 30° `round` point lies past
  the floor's west edge (x −427; past it the floor check keeps x and y with z
  −140) and under the cross's 8 s patches. Bone Storm ticks fall with
  √(d − 9) from his centre past 10 yd and can be parried from the front
  (Deterrence, 90 s cooldown against storms 90-95 s apart; none from a
  spike). Coldflame is partly resistible.
- Walk back: the off-tank, following the main tank's live position relatched
  every 2 yd, trails a main tank walking at full speed by 5-15 yd; lone
  swings in Bone Slice's first 4 s mostly come from that walk after a storm.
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

| | 25n `852104884` | 25h `852104884` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 10 of 10 | 10 of 10 | 6 of 10 |
| B | 10 of 10 | 9 of 10 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 10 of 10 | 10 of 10 | 3 of 10 |

10h on `f89dd28f9`: 6/6/9 clean (decision 50). 25h on `5d8570dba`: 8/8/10.

**Open failures** on `852104884`, of 60 pulls, per composition 25N A/B/C,
25H A/B/C:

1. Lone Bone Slice as it resumes: 39 swings at a tank with the other tank
   past 5 yd in Bone Slice's first 4 s, in 26 pulls (4/9/3, 4/2/4); 36 in 25
   with him within 8 yd of his spot. The main tank walking back round him
   after a storm, the off-tank 5-15 yd behind (iccn29 B's main tank dead
   alone at 3:03). r12 fix (decision 176).
2. Back on spot, 7 (0/0/0, 1/5/1): three B engages (icch20, icch26, icch8)
   10-15 yd off at 10 s, on it by 11-12 s (Fight model, engage); icch23 B
   dragged along the pull walk 16 yd past his spot; icch24 C 9.0 and icch5
   B 9.7 yd after post-storm pulls; icch26 B 13.8 yd with a Coldflame-held
   pull; icch7 A 8.0 yd.
3. Slice clear, 6 (0/0/0, 3/1/2): icch1, icch10, icch28, icch26, icch27,
   icch9. The walking main tank passing bots (icch1 two inner melee 10 yd
   from him; icch27 baits still at the storm stack; icch28 baits on spikes),
   a bait (icch9) or a spike's ranged (icch10) walking past a parked main
   tank, icch26's inner healers 4-6 yd from a main tank pulled onto them.
4. Stack inside, 5 (1/1/0, 0/2/1): iccn1, iccn29, icch11, icch20, icch21,
   1-2 ticks each. Not root-caused.
5. Frost aura, 3 (0/0/0, 1/1/1): icch28 17 of 20, icch2 7 of 8, icch27 19
   of 23. Not root-caused.
6. Personal saves, 3 (0/0/0, 1/1/1): icch28, icch8, icch30, nothing offered
   or cast: storms that offered none, as `GetLmStormHit` counts only his
   current charge.
7. Slice shared 1 (icch26 B 41 of 48, the wipe); healer spikes 1 (iccn26 B,
   healers 2.8 s against others 2.7 s).
8. 25h wipe: icch26 B at 23%: its main tank died to shared swings at 1:37
   (off-tank 3.2 yd off), then the off-tank's post-storm pull was held 9.1 s
   by Coldflame and it died at 3:20; 28 Bone Slice deaths.
9. 10H spikes outlive their victims (waived, decision 50).
10. Not rechecked since `6e1e78f04`: members other than tanks channelling
    Ritual of Souls past the engage.

Deaths on `852104884`: 25N Bone Slice 1; 25H Bone Slice 41 in 9 pulls,
Coldflame 3 in 2, Bone Storm 2 in 2; no fall off the floor's west edge. Kill
medians 25N 3:05, 25H 4:10.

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
  the main tank parks. Worked: no heroism, soak, cover, wrath or Deterrence
  FAIL on `852104884`.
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
  `2ecfc013c`, `5d8570dba` and `852104884`.
- r10: before Bone Slice resumes, the off-tank stands beside the main tank's
  stand while the main tank walks to it and it is clear of Coldflame. Worked
  in part: lone swings in Bone Slice's first 4 s 50 in 31 pulls → 20 in 18,
  at 10 s 12 → 1, slice shared 4 → 2.
- r11 (+ `2f7785951`): each `round` step takes the first of 30°, 60° and 90°
  on the floor (within 1 yd and 3 yd of its height) and clear of Coldflame,
  else the tank holds where it stands; `--recentre` `stood`; `--guide` counts
  unoffered own saves (decision 150). Worked: 25h `round` walks still 5 s or
  more 7 phases → 0, back on spot 10 → 7 with none a stalled walk, no fall
  off the west edge, personal saves 8 → 3.
- r12 (decision 176): from 2 s before Bone Slice resumes, with him within
  8 yd of his spot, the off-tank stands beside the main tank's live position
  and the main tank's stand walk stops (`lm.walk` `wait`) while the nearest
  living off-tank off a spike is over 4 yd off, until within 3 yd or parked;
  `--slices` names the victim's walk and counts lone swings with him on his
  spot, `--recentre` adds `waited`. Verdict next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth. Blocking every tank
taunt as the other ICC bosses do (r8): the main tank's class taunt is how it
takes him back. The off-tank beside the main tank's stand after Bone Slice
resumes (r10): a `round` stand runs 30° (7 yd) ahead of the main tank.
Checking "beside" once at the start of the walk back (r12 draft): in iccn23
the off-tank was 2.3 yd off 2 s before Bone Slice resumed and fell 7.6 yd
behind on the walk.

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
(decision 151): dealt on `5d8570dba`, so not built; the main tank walks back
beside the off-tank (decision 176, built in r12).

**Stuck watch:** lone Bone Slice as it resumes was picked in r1, r10 and r12.
If lone swings in Bone Slice's first 4 s with him within 8 yd of his spot
remain next window, call stuck.

**Open questions** (waiting on the user; not built):

- 25h engage: the main tank waits for him inside the door and backs him to
  the tank spot facing him. Evidence: three B engages (icch20, icch26, icch8
  on `852104884`, 3 of 10 25h B) had him 10-15 yd off his spot as Bone
  Slice opened, after he walked 15-16 yd toward the warrior at the door; a
  Dazed chase cost icch5 a wipe earlier. Recommend yes if back on spot keeps
  failing on B engages next window. Answered: plan decision 183, the main
  tank moves him onto his spot at every difficulty, no wait inside the door.
- The walk-back wait as built (through the normal phase within 8 yd of his
  spot): kept for now by plan decision 184.

## Round 12 (build `852104884`, decision 176)

**Read:** reports `w150-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices` and `--recentre` on all 60; scratch
reads of every lone swing in Bone Slice's first 4 s (his offset from his
spot, the main tank's `lm.stand`/`lm.walk` and both tanks' gap from 3 s
before it resumed), every non-tank hit beside a tank (its duty, stand,
spike rule and track), the B engages' tank and boss tracks (icch20, icch8),
and icch23's post-storm pull.

**Deaths:** 25N Bone Slice 1 (iccn29 B, its main tank alone at 3:03, the
bear 6.5 yd off). 25H Bone Slice 41 in 9 pulls (icch26 B wipe at 23%: 28;
icch27 C 3 and icch28 A 2 ranged and icch1 A 2 melee splashed beside a
walking main tank; main tanks at 3:03-3:09 in icch20 B and icch7 A alone,
icch8 B with the bear 2.0 yd off; icch10 A and icch9 C a ranged walking past
a parked main tank), Coldflame 3 in 2 (icch26, icch21), Bone Storm 2 in 2
(icch9, icch7).

**Stop rules:** not polished: `--guide` FAILs in 19 pulls (25n 3, 25h 16).
Not stuck; see the stuck watch in State.

**Previous fix (r11 + `2f7785951`) verdict:** `--recentre` `stood` at 25h:
phases of 5 s or more 7 in 6 pulls (51 s) → 0, worst 4.5 s (icch27 C 2:57),
then icch7 A 1.8 s; 25n worst 0.3 s (2.9 s before). Back on spot 1/0/1,
3/4/1 → 0/0/0, 1/5/1, none a stalled `round` walk. No bot fell off the
west edge. Slice clear 8 → 6, personal saves 8 → 3. Worked. Lone swings in
Bone Slice's first 4 s rose 20 in 18 pulls → 39 in 26 (25n 8 → 16 pulls);
one build, not called a regression.

**Picked:** lone Bone Slice as it resumes (State item 1), with decision 176.
Of 39 lone swings in its first 4 s, 36 found him within 8 yd of his spot;
23 hit a main tank still walking to its stand, 13 one that had just parked
(12 of them walking 2 s before), the off-tank 5-15 yd behind. Root cause
(the strategy as built): from the moment Bone Slice resumes the off-tank
follows the main tank's live position, relatched every 2 yd
(`OffTankBeside`, `MarrowgarStands.cpp`), while the main tank walks on at
full speed. iccn23 B 3:05: 2 s before, the main tank on `round` with the
bear 2.3 yd off; it then walked 24 yd round him to the tank spot and the
bear fell 3.0 → 7.6 yd behind, three swings of 37-59k. iccn8 B 1:30: from
3 s before the bear trailed the walking main tank by 8-9 yd, bound for its
spot beside the main tank's `round` point ahead; the main tank, still
walking at the +0.4 s swing, parked at +1.1 s. Before it resumes the
off-tank leads to the main tank's stand (r10), which in iccn8 kept it
chasing a point ahead of the main tank while both walked round.

**Fix** (decision 176, Marrowgar only): from 2 s before Bone Slice resumes,
with him within 8 yd of his spot, the off-tank stands beside the main tank's
live position (`WalkBackTogether`), and the main tank's stand walk stops
(`lm.walk` `wait`, `StopMoving` with the last move cleared, a dodge in
flight excepted) while the nearest living off-tank off a spike is over 4 yd
off, and walks on once it is within 3 yd or parked on its stand
(`WaitsForOffTank`). Checked throughout the phase, not once: iccn23's bear
was beside at −2 s and fell behind on the walk. A human off-tank counts by
spec. Runs at every size and difficulty. Reader: `--slices` names each lone
swing's victim's `lm.walk` and counts those in Bone Slice's first 4 s with
him within 8 yd of his spot; `--recentre` adds `waited` per phase and
leaves a `wait` out of `stood`. Tests for both.

Not fixed: the B engage (open question); icch23's pull dragging him along
the walk (one pull); slice clear's walkers, stack inside and frost aura (not
root-caused this round); personal saves (storms that offered none).

**Shared code touched:** none.

**Next window should show:** `--slices` lone swings in Bone Slice's first 4
s with him within 8 yd of his spot near 0 (36 in 25 pulls on `852104884`)
and slice shared passing everywhere; `--recentre` `waited` mostly 1-4 s a
phase, back on spot no worse than 7 FAILs and `stood` still under 5 s;
slice clear no worse than 6; heroism, soaks, covers, wrath, Deterrence and
Tricks as on `852104884`; kills no slower (25N median 3:05, 25H 4:10).
