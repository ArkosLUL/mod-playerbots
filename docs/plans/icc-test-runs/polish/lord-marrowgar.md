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
polish for the mechanics: not polished, `--guide` fails on `f094c7a60`.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, r8 on `f094c7a60`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 60-94k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks through him and 40 yd on to its stand under his
  plain swings for 9 s, dealing no threat but its taunt. A Daze (1604) from
  behind can let him follow it onto the tank spot. Until r8 the off-tank
  taunted 0.6-2.4 s in, mostly off the main tank, and he went back and forth.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd from it, on the bearing
  from it to him. A main tank walking through him pushes him that way.
- Storms end with him on an anchor: from 180 the recentre pull walks east
  onto the storm stack and back; from 60/300 it walks west, clear of the raid.
  Bone Storm ticks fall with √(d − 9) from his centre past 10 yd and can be
  parried from the front (Deterrence, 90 s cooldown against storms 90-95 s
  apart; none from a spike). Coldflame is partly resistible.
- Killing Spree ends 6.5 yd behind him, on a Coldflame line's first patch.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second and ignores immunities; heroic
  spikes go on in storms. At 10 all three ranged are Coldflame baits 31 yd
  out, so a bait's spike gets two ranged; at 10H that is too slow (median
  11.0 s) and pinned bots die to Impaled or to Coldflame and Bone Storm.
- Threat at 10: a combat rogue outran the walking main tank at 0:14-0:23 in 15
  of 60 10-man pulls on `42a171ef9`; his swings at it killed the healers.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest judged build of each size** (10 pulls each):

| | 25n `f094c7a60` | 25h `f094c7a60` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 clean | 10 clean | 10 clean | 6 clean |
| B | 8 clean | 9 clean | 10 clean | 7 clean |
| C | 10 clean | 10 clean | 10 clean | 3 clean |

10h on `f89dd28f9`: 6/6/9 clean (decision 50).

**Open failures**, `--guide` FAILs of 60 25-man pulls on `f094c7a60` (reader
of r8):

1. Stack inside, 31: 107 of 110 ticks on rogues within 6 s of a Killing
   Spree (r8 holds it, and fixes the 5 s `locked` dodge after it).
2. Back on spot, 22: B's engage (off-tank taunt, then he walks after it,
   10-33 yd off at 10 s) and the walk back through him after a pull (9 of 14
   post-pull misses); r8 holds off-tank taunts and walks round him.
   icch28 (16.9 yd) and icch20 (15.3) overshot while the pull walk passed him.
3. Personal saves, 19 (12 counting only bots low off a spike): none offered
   (fixed 28 yd model); r8 per-bot hit.
4. Slice clear, 9: mostly item 2's drag, plus spikes and tank deaths.
5. Frost aura, 4 (81-89%): ranged dodging or on anchors 43-51 yd from the
   aura holder, past its 40 yd.
6. Slice shared, 2: iccn8 and icch8, tank deaths.
7. Storm covers, 1: icch19's second storm bare 4.9 s, its fourth window
   skipped with two covers ready for three windows.
8. Melee deaths at 0:06-0:08 in 8 pulls, mostly B (engage threat).
9. 10H spikes outlive their victims (waived, decision 50).
10. Not rechecked on `f094c7a60`: the off-tank trailing the main tank round
    Coldflame after a 180 storm (icch23, icch29 on `6e1e78f04`); members
    other than tanks channelling Ritual of Souls past the engage.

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
  the main tank parks. Worked on `f094c7a60` for heroism, soaks, wrath (60 of
  60) and the aura (56); Deterrence and covers cast as dealt; personal saves
  never offered (r8).
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips Deterrence on cooldown or on a spike,
  covers nothing could cast or the kill cut, and personal saves for a bot low
  only on a spike (Impaled stuns). Verdict next window.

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
(decisions 127, 131).

**Open questions:**

- Aura Mastery on the Frost Resistance Aura holder, as the sheet plans it,
  needs a `frostWantsMastery` hook in the shared ICC seam (`ICCSeams.cpp`,
  `RaidResistAura` already takes one), so the election prefers a paladin
  that knows Aura Mastery. Recommended: add it if `--covers` shows Aura
  Mastery never dealt.
- 25h engage: if the Dazed chase keeps costing pulls, the main tank waits for
  him inside the door and backs him to the tank spot facing him.
- Cover budget (r8): with one each of Divine Sacrifice, Divine Hymn and
  Tranquility (B), storm 1 spends all three and storm 2 has none ready
  (iccn11, iccn23). Deal at most one 8-minute cover (Hymn, Tranquility) a
  storm while another storm comes before it returns? Recommended: yes.

## Round 8 (build `f094c7a60`, decision 131)

**Read:** reports `w145-lord-marrowgar-25n-job21.md` and `-25h-job22.md`
(30/30 valid each), `--guide` on all 60 traces, `--covers` on icch19; scratch
reads of inner Coldflame ticks with `lm.dodge` and Killing Spree casts, tank
taunt casts with his snapshot target, the engage victim timeline in B, the
main tank's closest pass after a pull, bots under 25% in storms, and
Deterrence per anchor with cooldown and Impaled.

**Deaths:** 25N Bone Slice 23 in 5 pulls (iccn23 8 and iccn8 7 dead, both B),
his melee 3 at 0:06; 25H Bone Slice 44 in 8 (icch8 B wiped, 32 dead after
the main tank died at 0:11), Coldflame 7, Bone Storm 6, his melee 5 at 0:07,
Impaled 4.

**Previous fix (guide) verdict**, per composition at 25N/25H: heroism, hunter
soaks and storm wrath PASS in all 60 (were FAIL); frost aura PASS 56, FAIL
at 81-89% in icch24 (C), icch19, icch7 (A), icch26 (B); Deterrence cast in
most soak storms but FAIL 19 (4 / 15); covers cast every storm but FAIL 16
(3 / 13); personal saves FAIL 19 at 25H, 0 offered. Worked but for
Deterrence, covers and personal saves, below.

**Picked, worst first:**

1. Stack inside (31; 7 / 24). Root cause: Killing Spree's teleport (57840,
   TARGET_DEST_TARGET_BACK) puts the rogue 6.5 yd behind him, inside a line's
   first patch (10.1 yd out, 4.5 yd reach). Then the dodge's `MoveTo` came
   back as a duplicate for 5 s: `WalkTo` stamped `walkIssuedMs` on every
   refused retry, so the 500 ms stall clear never ran (Icifag issued 99333,
   refused 99662-104137, moved 104448). 86 of the 107 ticks were `locked`.
   Fix: `icc lm killing spree hold` while live (the brake multiplier's
   Killing Spree clause dropped); `WalkTo` stamps only an issued move
   (`MarrowgarActions.cpp`).
2. Back on spot (22; 14 / 8). (a) Engage: an off-tank taunt at 0.6-2.4 s in
   every pull, 74 of 109 off-tank taunts with him on the main tank; in B the
   warrior's one Taunt was spent and he walked east after the bear (iccn2, 8,
   11, 17, 20, 23, 26; icch5, 8, 17, 20, 26, 29). Fix: `icc lm off-tank
   taunts` (`Family::Taunt`, off-tank duty, main tank alive and not it).
   (b) The walk back from the pull point passed within 3 yd of him in 57 of
   76 phases and he backed off west: iccn25 3.4 → 11.6 yd off, ending at
   x −413.0 as the 11.5 yd back-off predicts; 9 of 14 post-pull misses.
   Fix: `RoundHim` (`MarrowgarStands.cpp`), the pull walk included.
3. Personal saves (19 at 25H). 62 of 68 lows were Impaled or had him within
   13 yd; the fixed 28 yd tick predicted about a quarter of the near damage.
   Fix: `GetLmStormHit` per bot, distance to his path. Review: 31 of the 68
   lows were on a spike, and Impaled is a stun (`SPELL_AURA_MOD_STUN`;
   `CanCastSpell` refuses under `UNIT_STATE_LOST_CONTROL`), so they can cast
   no save: the hit's Impaled term (it could only offer a healthstone that
   fails) is dropped, and `--guide` counts a bot low only off a spike.
   Regraded on `f094c7a60`: personal saves FAIL 12, all 25H.
4. Deterrence (19) and covers (16): reader rules. Deterrence: a hunter he
   reached late in storm N is reached early in N+1 inside the 90 s cooldown
   (459, 476, 496, 495), and the six left after that were all Impaled hunters.
   Covers: all 13 at 25H were the third storm cut by the kill with nothing
   cast (late-first deal starts at +18.5 s); iccn11 and iccn23 had nothing
   ready; iccn8 cut by the kill. Regraded on `f094c7a60`: Deterrence 0 FAIL,
   covers 1 (icch19).

Not fixed: slice clear (follows item 2), frost aura range, icch19's skipped
window, the 0:06 melee deaths (expected to drop with the taunt hold).

**Shared code touched:** none.

**Next window should show:** stack inside PASS in all but spike-pinned
pulls, no `locked` after a Killing Spree (none cast while live); back on
spot under 8 yd in at least 55 of 60, `round` spans on every walk back; no
off-tank taunt while the main tank lives; personal saves offered and cast by
75% of the bots low off a spike; Deterrence and covers PASS; fewer B deaths at 0:06; pulls
still open as Bone Slice resumes no more than on `f094c7a60` (`--recentre`).
