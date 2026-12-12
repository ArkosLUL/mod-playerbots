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
polish for the mechanics: not polished, `--guide` fails on `2ecfc013c`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, engage on `2ecfc013c`):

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
  (1604) from behind can let him follow it onto the tank spot. A rogue's generic Tricks
  of the Trade, cast with the main tank past its 20 yd, gave him the top
  melee at 4.3-7.0 s (held since r9). Paladin main tanks lay Consecration at
  1.6-2.6 s.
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
  round him until Bone Slice resumes. Bone Storm ticks fall with √(d − 9)
  from his centre past 10 yd and can be parried from the front (Deterrence,
  90 s cooldown against storms 90-95 s apart; none from a spike). Coldflame
  is partly resistible.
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

| | 25n `2ecfc013c` | 25h `2ecfc013c` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 9 of 10 | 10 of 10 | 6 of 10 |
| B | 10 of 10 | 8 of 10 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 10 of 10 | 10 of 10 | 3 of 10 |

10h on `f89dd28f9`: 6/6/9 clean (decision 50).

**Open failures** on `2ecfc013c`, of 60 pulls, per composition 25N A/B/C,
25H A/B/C:

1. Lone Bone Slice as it resumes: 50 swings at a tank with the other tank
   past 5 yd in Bone Slice's first 4 s, in 31 pulls (5/7/3, 4/6/6); 12 the
   first swing at 10 s (B 9 of 20). The off-tank trailed the walking main
   tank. It killed the main tank in icch8, icch20 (0:10) and iccn26 (3:12).
   r10 fix reaches the 15 with the main tank parked as Bone Slice resumed (9
   at 10 s), not the 32 (19 pulls) after a storm with it still walking 4-41
   yd: the off-tank falls back to its live position as Bone Slice resumes.
2. Personal saves, 9 (0/0/0, 3/4/2): 5 offered none (open question); icch2,
   icch8, icch20 and icch23 offered saves that went uncast, unread.
3. Slice clear, 8 (0/1/1, 2/2/2): the three 25h wipes; inner bots walking
   from the stack to him past tanks held east of him (icch19 3:08, 5 hit;
   iccn26 3:08); a bait passing a tank (iccn15 1:32).
4. Stack inside, 7 (1/1/0, 2/1/2): 7 of 10 ticks on bots holding no stand
   2-6 s into a post-storm phase.
5. Frost aura, 5 (0/0/0, 2/1/2): 1-3 free ticks each, bots 43-55 yd from the
   holder at an engage or just after a storm.
6. Back on spot, 5 (0/0/1, 2/2/0): icch28's engage (the death knight
   off-tank held him 0.7-2.2 s); iccn30 2:52 pull held 3.5 s by Coldflame;
   the three 25h wipes.
7. Slice shared, 4 (0/0/1, 1/2/0): the wipes and iccn15's openings (item 1).
8. Deterrence, 3 (0/0/0, 1/1/1): two wipes; icch9 storm 1, its hunter
   Impaled to 1:01.1 and its anchor lost at 1:01.9.
9. 25h wipes: icch20 (item 1); icch2's main tank died at 1:39 to shared
   swings after a 180 storm, healing behind; icch13's storm 3 ended 11 yd
   south of the 180 anchor, its main tank stood under him 5 s, `round` and
   `pull` flipping, every walk `wait` (round points south of him need a
   navprobe), and died alone at 3:05.
10. Storm covers 1 (icch3, a 2.2 s gap); heroism 1 (icch8, main tank dead).
11. 10H spikes outlive their victims (waived, decision 50).
12. Not rechecked since `6e1e78f04`: members other than tanks channelling
    Ritual of Souls past the engage.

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
  the main tank parks. Worked: heroism, soaks and wrath PASS in all but the
  wipes on `2ecfc013c`.
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips Deterrence on cooldown or on a spike,
  covers nothing could cast or the kill cut, and personal saves for a bot low
  only on a spike. Worked: stack inside 31/60 → 2/39 on `f6aff54e5`.
- r9: a rogue's generic Tricks of the Trade held while its pick is not a
  tank; brake against his victim while it is a living tank; damage dealers
  hold persistent ground area spells near him until Bone Slice opens; his
  victim's dodge on a tank stand stays within 21.25 yd of him; one 8-minute
  cover a storm (decision 145); frost aura reader off a spike. Worked on
  `2ecfc013c`: Tricks on a non-tank 0/60, no damage dealer taken with every
  tank alive, back on spot 11/39 → 5/60, no storm with both 8-minute covers.
- r10: before Bone Slice resumes, the off-tank stands beside the main tank's
  stand while the main tank walks to it and it is clear of Coldflame;
  `--slices` prints seconds since Bone Slice resumed. Verdict next window.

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
(decisions 127, 131); at most one 8-minute cover a storm (decision 145).

**Open questions** (waiting on the user; not built):

- Aura Mastery on the Frost Resistance Aura holder, as the sheet plans it,
  needs a `frostWantsMastery` hook in the shared ICC seam (`ICCSeams.cpp`,
  `RaidResistAura` already takes one), so the election prefers a paladin
  that knows Aura Mastery. Recommended: add it if `--covers` shows Aura
  Mastery never dealt.
- Personal saves: `--guide` counts only the pick `lm.personal` offered, so a
  bot's own Enraged Regeneration, Lay on Hands or healthstone in a storm
  counts as missed (icch20). Recommended: count any personal save the bot
  casts in its window, as the guide asks for the save, not who chose it.
- 25h engage: if the Dazed chase keeps costing pulls, the main tank waits for
  him inside the door and backs him to the tank spot facing him.

## Round 10 (build `2ecfc013c`, decision 135)

**Read:** reports `w148b-lord-marrowgar-25n-job5.md` and `-25h-job6.md` (60
valid, 30 each); `--guide`, `--slices`, `--brake`, `--recentre`, `--covers`
and `--stance` on all 60; scratch reads of his victim and both tanks' tracks
in the first 12 s, the main tank's `lm.stand`/`lm.walk` on the engage, the
tanks' gap at each Bone Slice opening, every lone swing by its time since
Bone Slice resumed, non-tanks hit beside a tank, stack inside and frost aura
ticks, icch9's soaks, and melee Berserk uptime at 25n.

**Deaths:** 25N Bone Slice 4 in 2 pulls (iccn15 two ranged at 0:29 and 1:32;
iccn26 a healer at 3:08 and the main tank alone at 3:12). 25H Bone Slice 82 in
7 (wipes icch2 B 32, icch13 A 33, icch20 B 31; icch19 A 5 at 3:08-3:11),
Bone Storm 13 in 6, Impaled 8 in 3, Coldflame 7 in 5, his melee 1.

**Berserking (decision 135):** at 25n every melee bot but the death knights
carries Berserk (59620) again, 190 of 190: combat 55.0%, assassination
48.3%, arms 47.0%, retribution 44.6%, enhancement 52.1% (Berserking, not
Black Magic), feral 29.6% (33.2% on window 144's build); death knights'
Unholy Strength 59.3% frost, 66.4% unholy. 25N kills 2:52-3:19, median 3:05
(3:08 on `f6aff54e5`).

**Previous fix (r9) verdict**, 25N A/B/C, 25H A/B/C: Tricks of the Trade on a
non-tank 0 of 60 (13 engages of 39 before); swings at a non-tank with every
tank alive 0; no damage dealer Consecration or Death and Decay before 10.0 s
(six at 10.0-10.4 s); no melee death at 0:06-0:08 (4 pulls before); back on
spot 0/0/1, 2/2/0, 5 of 60 (11 of 39), none an engage takeover or a chase
after a dodge; no storm cast both Divine Hymn and Tranquility. Worked. 25H
clean 9/8/10.

**Picked:** lone Bone Slice as it resumes (both tanks share every swing).
The reader's new resume offset counts 50 swings at a tank with the other tank
past 5 yd in Bone Slice's first 4 s, in 31 of 60 pulls (5/7/3, 4/6/6); 12
were the first swing at 10.0 s, 9 of them B (icch8 95k and icch20 83k killed
the warrior; icch5, icch11, icch14 and icch23 took 58-69k). The off-tank's
stand sat 2 yd beside the main tank's live position (`DesiredStand`,
`MarrowgarStands.cpp`), relatched past 2 yd, so it chased a walking main
tank: icch23's bear trailed 8-10 yd from 4.5 s to 10.0 s, every other `icc lm
move to stand` a `wait`. The engage walk ends on the pull point; the B
warrior parks there at 9.6-10.4 s, so the trail is still open as Bone Slice
opens. After a 180 storm the main tank walks 35 yd east and round him back,
the off-tank 5-14 yd behind (iccn28 1:25-1:29, iccn15 1:32-1:35).

Fix (bug, Marrowgar only): before Bone Slice resumes in a normal phase, an
off-tank stands beside the main tank's held stand (`tank`, `pull` or `round`
spot) while the main tank walks to it and that spot is clear of Coldflame
(`OffTankBeside`); else beside the main tank, as before. A human main tank
holds no stand, so its off-tank follows it. Not after Bone Slice resumes: a
`round` stand runs 7 yd ahead of the main tank. Reader: `--slices` prints
each lone swing's seconds since Bone Slice resumed and counts those in its
first 4 s, with tests.

Not fixed (root causes in State items 2-10): icch13's stuck main tank needs
a navprobe; icch2's main tank died to shared swings; inner bots crossing
tanks that Coldflame held east of him; stack inside on standless walkers;
frost aura range after storms; icch9's Impaled soak; personal saves offered
and uncast, unread.

**Shared code touched:** none.

**Next window should show:** `--slices` "in Bone Slice's first 4 s" about
35 (50 in 31 pulls on `2ecfc013c`, 15 with the main tank parked as it
resumed); the 10 s swing shared in every pull whose main tank parks by then
and no main tank dead at 0:10; fewer slice shared and slice clear FAILs;
back on spot, heroism, soaks, wrath, Deterrence and Tricks still as on
`2ecfc013c`; kills no slower (25N median 3:05, 25H 4:06).
