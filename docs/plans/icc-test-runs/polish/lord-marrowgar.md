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
polish for the mechanics: not polished, `--guide` fails on `f6aff54e5`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, r9 on `f6aff54e5`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 60-94k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks through him and 40 yd on to its stand under his
  plain swings for 9 s, dealing no threat but its taunt. A Daze (1604) from
  behind can let him follow it onto the tank spot. With the main tank out
  of 20 yd, a rogue's generic Tricks of the Trade (cast ~0.5 s) goes to the
  top melee and redirects 6 s of its threat there: he took that Tricks
  target at 4.3-7.0 s in 13 of 39 25-man pulls on `f6aff54e5` (11 of 13 B),
  never a damage dealer in the 16 pulls with no Tricks on one. Its own
  Consecration or Death and Decay at 2.5-3.6 s adds to it. Paladin main
  tanks (A, C) lay their own Consecration at 1.6-2.6 s.
- Threat: a newcomer in melee range takes him at 110% of his victim's threat,
  out of it at 130% (`ThreatManager::ReselectVictim`).
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd from it, on the bearing
  from it to him. A main tank walking through him pushes him that way; one
  dodging past 22.25 yd at the pull point drags him off his spot.
- Storms end with him on an anchor: from 180 the recentre pull walks east
  onto the storm stack and back; from 60/300 it walks west, clear of the raid.
  Bone Storm ticks fall with √(d − 9) from his centre past 10 yd and can be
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
pulls; `f6aff54e5` left out the pulls the instance reset cut, 2 at 25n, 19
at 25h):

| | 25n `f6aff54e5` | 25h `f6aff54e5` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 3 of 3 | 10 of 10 | 6 of 10 |
| B | 7 of 8 | 4 of 5 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 3 of 3 | 10 of 10 | 3 of 10 |

Last full 25-man window: `f094c7a60`, 25n 10/8/10, 25h 10/9/10. 10h on
`f89dd28f9`: 6/6/9 clean (decision 50).

**Open failures**, `--guide` FAILs of 39 25-man pulls on `f6aff54e5` (reader
of r9):

1. Back on spot, 11: 8 engages where he took a damage dealer (iccn4, 8, 17,
   29; icch8, 20, 23, 29), each a rogue's Tricks of the Trade target, r9
   holds Tricks off a non-tank, brakes against his victim and holds ground
   spells; 2 chases after a pull off a main tank dodge (iccn21, iccn24), r9
   leashes it; icch2's main tank starting its walk late (12.2 yd), open.
2. Slice clear, 7: 4 of item 1's engages; iccn23 3:08 and icch21 1:31 with
   the off-tank 5-7 yd off after a storm; icch2 2:10 unread.
3. Personal saves, 4: the two wipes (iccn17, icch8); icch20 and icch23
   offered no pick to some bots that fell low (icch20's warrior and
   retribution paladin cast saves on their own, uncounted).
4. Slice shared, 3: the two wipes and iccn8's engage.
5. Storm covers, 3: the two wipes; icch9's second storm had two covers ready
   for five windows (opened +13.3 s).
6. Frost aura, 2: icch3 and icch21, one ranged bot 44+ yd from the holder,
   1-2 ticks.
7. Stack inside, 2: iccn21 and icch21 (C), ticks on lines laid before a pull
   ended.
8. Melee deaths at 0:06-0:08 in 4 pulls (item 1).
9. 10H spikes outlive their victims (waived, decision 50).
10. Not rechecked since `6e1e78f04`: the off-tank trailing the main tank round
    Coldflame after a 180 storm; members other than tanks channelling Ritual
    of Souls past the engage.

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
  the main tank parks. Worked: heroism, soaks, wrath and Deterrence PASS in
  all 39 on `f6aff54e5`.
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips Deterrence on cooldown or on a spike,
  covers nothing could cast or the kill cut, and personal saves for a bot low
  only on a spike. Worked on `f6aff54e5`: stack inside 31/60 → 2/39,
  post-pull walk-back misses 9 → 0, personal saves 12/60 → 4/39.
- r9: a rogue's generic Tricks of the Trade held while its pick is not a
  tank (review: the engage takeovers' common cause); brake against his
  victim while it is a living tank; damage dealers
  hold persistent ground area spells near him until Bone Slice opens in the
  first normal phase; his victim's dodge on a tank stand stays within 21.25
  yd of him while he stands; one 8-minute cover a storm (decision 145);
  reader counts frost aura ticks off a spike only. Verdict next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth. Blocking every tank
taunt as the other ICC bosses do (r8): the main tank's class taunt is how it
takes him back.

**User answers in force:** two tanks at 10 and 25; five healers at 25, two at
10 (decision 61); the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28); a change runs at
every difficulty unless its mechanic is heroic-only or normal loses by it
(decision 30); 10H bait spikes (decision 49) unbuilt and 10h waived (decision
50); the video guide is the main tactic source (decision 62); healers stay
inside him, soaks stay a triangle (decision 63); every mechanic in every pull
(decisions 127, 131); at most one 8-minute cover a storm (decision 145).

**Open questions:**

- Aura Mastery on the Frost Resistance Aura holder, as the sheet plans it,
  needs a `frostWantsMastery` hook in the shared ICC seam (`ICCSeams.cpp`,
  `RaidResistAura` already takes one), so the election prefers a paladin
  that knows Aura Mastery. Recommended: add it if `--covers` shows Aura
  Mastery never dealt.
- 25h engage: if the Dazed chase keeps costing pulls, the main tank waits for
  him inside the door and backs him to the tank spot facing him.
- Personal saves: `--guide` counts only the pick `lm.personal` offered, so a
  bot's own Enraged Regeneration, Lay on Hands or healthstone in a storm
  counts as missed (icch20). Recommended: count any personal save the bot
  casts in its window, as the guide asks for the save, not who chose it.

## Round 9 (build `f6aff54e5`, decision 145)

**Read:** reports `w147-lord-marrowgar-25n-job21.md` and `-25h-job22.md`
(39 valid: 28 at 25n, 11 at 25h; 21 cut by the instance reset left out),
`--guide`, `--brake` and `--recentre` on all 39, `--covers` and `--slices`
on single pulls; scratch reads of his victim per snapshot in the first 15 s,
threat per tank, Consecration and Death and Decay casts against `lm.brake`
notes, the main tank's dodges after a pull, storm lows with `lm.personal`
picks, and out-of-aura Coldflame ticks with Impaled spans.

**Deaths:** 25N Bone Slice 31 in 4 pulls (iccn17 B wiped, 29 dead from
0:09), his melee 6 in 3 (iccn2 0:08, iccn23 0:06, 4 in iccn17's wipe),
Impale 1; 25H Bone Slice 31 in 5 (icch8 B wiped, main tank dead at 0:11),
Impaled 3, his melee 2 at 0:07, Bone Storm 2, Coldflame 1.

**Previous fix (r8) verdict**, per composition 25N A/B/C, 25H A/B/C: stack
inside 2 (0/0/1, 0/0/1), worked; no off-tank taunt while the main tank
lived, worked; back on spot 11 (1/3/2, 0/5/0), none from the walk back after
a pull, worked; personal saves 4 (0/1/0, 0/3/0), worked in part; Deterrence
0 and covers 3 FAIL, reader rules held. Early melee deaths not fewer (4 in
39 against 8 in 60): item 1 below.

**Picked, worst first:**

1. Engage threat (back on spot 8, slice clear 4, slice shared 1, both wipes).
   He took a damage dealer at 4.3-7.0 s in 13 pulls (25N 1/7/0, 25H 0/4/1),
   each one that had laid Consecration or Death and Decay at 2.5-3.6 s:
   iccn17 Icnran Consecration 2.6 s, `lm.brake` 1 at 4.9 s, his victim at
   6.7 s; icch8 Ichiam Death and Decay 3.1 s, brake 4.3 s, victim 4.7 s.
   The brake stops casts, not the ground aura's ticks. And it measured the
   top tank: in B the bear off-tank led the walking warrior (iccn8 at 4.0 s,
   7,619 to 5,121 damage dealt, read as threat), so 90% of the bear passed 110% of the main tank, his
   victim (`ReselectVictim`, melee range). Ground spells from 5 s on never
   took him (iccn14 5.1 and 8.4 s, icch2 8.0 s). Fix: `UpdateBrake` measures
   his victim while it is a living tank (`MarrowgarTargets.cpp`);
   `IsLmOpening` and `IccLmBrakeMultiplier::LeavesGroundArea` hold spells
   with `SPELL_EFFECT_PERSISTENT_AREA_AURA` (Consecration 48819, Death and
   Decay 49938) cast from or aimed within 20.25 yd of him until Bone Slice
   opens in the first normal phase (`MarrowgarMultipliers.cpp`).
   Review: the damage dealer taken was in all 13 the target of a rogue's
   generic Tricks of the Trade (cast ~0.5 s, buff 1.3-1.7 s, 6 s redirect),
   picked because the walking main tank was past its 20 yd (iccn8: both
   rogues on Icniaw at 0.52 s); the 16 pulls with no Tricks on a melee had
   ground spells at 2.2-3.3 s and no takeover. The redirected threat is
   invisible to the brake. Fix: `icc lm tricks hold` blocks the generic
   "tricks of the trade" while its pick is not a tank (`IsLmTricksOffTank`,
   `MarrowgarTargets.cpp`); `--brake` lists Tricks on a non-tank (iccn8:
   4, the later three braked 6.9-13.0 s in the pull). The ground hold stays: B's two
   Tricks targets with none by 5 s were not taken (iccn14, icch2).
2. Post-pull chase (back on spot 2, 25N C: iccn24 1:21, iccn21 2:55). The
   pull ended with him standing 19.9-20.6 yd from the main tank at the pull
   point (-383.37, 2211.29); a Coldflame dodge to (-380.54, 2214.12) took it
   past his 22.25 yd leash, he walked after it, then followed its `round`
   walk north to y 2233, 22 yd off his spot as Bone Slice resumed. Fix: his
   victim's dodge on a tank stand, while he stands, first takes a spot within
   `LM_CHASE_HOLD` 21.25 yd of him (`FindLmDodgeSpot` leash,
   `MarrowgarColdflame.cpp`, `MarrowgarActions.cpp`), else any spot.
3. Decision 145: `DealWindow` deals at most one of Divine Hymn and
   Tranquility a storm (`StormCover::eightMinute`, `MarrowgarDefensives.cpp`).
   icch9's first storm cast both (+13.6 s, +18.5 s).
4. Reader: frost aura counts ticks off a spike only, as stack inside does.
   icch9's 6 and icch2's 7 free ticks were all on Impaled hunters at the 300
   anchor, 46-50 yd from the holder. Regraded: FAIL 3 → 2 (icch9 and icch2
   pass, icch3 now fails at 7 of 8: its one free tick was a bait 44 yd off).

Not fixed: icch2's late engage walk; slice clear after a storm (item 2 of
State); personal saves in icch20 and icch23 (question); icch9's second
storm, two covers for five windows.

**Shared code touched:** none. The shared threat brake pattern in
`docs/raids/README.md` still reads "against the top tank".

**Next window should show:** no damage dealer as his victim in the first
15 s, no Tricks of the Trade on a non-tank (`--brake`), no Consecration or Death and Decay from one before 10 s; back on spot,
slice clear and slice shared PASS in B; no 0:06-0:08 melee deaths; no chase
after a main tank dodge (`--recentre` under 8 yd as Bone Slice resumes); no
storm with both Divine Hymn and Tranquility (`--covers`); stack inside,
Deterrence, heroism, soaks and wrath still PASS; kills no slower (25N
3:01-3:15, 25H 3:55-4:33 on `f6aff54e5`).
