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
**Done call:** decision 50, good enough as on `f89dd28f9` (25n, 25h and 10n
pass; 10h 6/6/9 clean per design), 10h waived, no polish rounds. Decision 62
then folded the video guide in (round `guide`): one window for kill data, no
polish after it until the user says.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 60-94k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks through him and 40 yd on to its stand under his
  plain swings for 9 s, dealing no threat but its taunt. A Daze (1604) from
  behind can let him follow it onto the tank spot.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd. A walking main tank drags
  him, and the inner group after him, through Bone Slice.
- Storms end with him on an anchor: from 180 the recentre pull walks east
  onto the storm stack and back; from 60/300 it walks west, clear of the raid.
  Bone Storm's hits can be parried from the front (Deterrence works facing
  him); Coldflame is partly resistible.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second and ignores immunities; heroic
  spikes go on in storms. At 10 all three ranged are Coldflame baits 31 yd
  out, so a bait's spike gets two ranged; at 10H that is too slow (median
  11.0 s) and pinned bots die to Impaled or to Coldflame and Bone Storm.
- Threat at 10: a combat rogue outran the walking main tank at 0:14-0:23 in 15
  of 60 10-man pulls on `42a171ef9`; his swings at it killed the healers.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest judged build of each size** (10 pulls each):

| | 25n `71b843665` | 25h `71b843665` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 clean | 10 clean | 10 clean | 6 clean |
| B | 10 clean | 8 clean | 10 clean | 7 clean |
| C | 10 clean | 9 clean | 10 clean | 3 clean |

10h on `f89dd28f9`: 6/6/9 clean (decision 50). The guide window is the first
at five healers on 25.

**Open failures** (10h waived):

1. 10H spikes outlive their victims: bait spikes median 11.0 s on
   `42a171ef9` (10.1 s in a `f89dd28f9` wipe). Decision 49 (melee break a
   bait's spike at 10H) is not built: decision 50.
2. 25h engage: a Dazed main tank lets him follow it onto the tank spot, the
   inner group within 5 yd of it (icch5 on `6e1e78f04`, 11 splashed).
3. 25h: the off-tank trails the main tank round Coldflame after a 180 storm
   (icch23, icch29 on `6e1e78f04`).
4. 25h: stacked tanks die to the shared swings when healing falls behind;
   five healers (decision 61) now cover it.
5. Minor: inner splash beside a walking tank; members other than tanks still
   channel Ritual of Souls past the engage.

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
- r6: damage dealer threat brake (`lm.brake`, 90% / 80% of the top living
  tank's threat), braked bots' splash onto him dropped. No round judged it;
  the done call came on `f89dd28f9`.
- guide: storm cover rotation on `lm.cover`, healer paladins' Avenging Wrath
  and personal saves in storms, hunters on the 60 and 300 anchors with
  Deterrence, Frost Resistance Aura, Heroism after the main tank parks.
  Verdict next window (`--guide`).

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth.

**User answers in force:** two tanks at 10 and 25; five healers at 25, two at
10 (decision 61); the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28); a change runs at
every difficulty unless its mechanic is heroic-only or normal loses by it
(decision 30); 10H bait spikes (decision 49) unbuilt and 10h waived (decision
50); the video guide is the main tactic source (decision 62).

**Open questions** (round `guide`):

- Healers inside him (current; the sheet's groups stand on his platform) or
  in the video's ranged spread? Inside no Coldflame line reaches them (none
  gets within 5.6 yd of him), while a healer on the bait ring stands in the
  lines and 45 yd from the main tank, past heal range. Recommended: inside.
- Bone Storm soaks: the three-anchor triangle (current) or the guides' two
  opposite soaks? Opposite soaks bounce him through the mid-room stack; from
  the triangle his paths run 17 yd off it. Recommended: the triangle.
- Aura Mastery on the Frost Resistance Aura holder, as the sheet plans it,
  needs a `frostWantsMastery` hook in the shared ICC seam (`ICCSeams.cpp`,
  `RaidResistAura` already takes one), so the election prefers a paladin
  that knows Aura Mastery. Recommended: add it if `--covers` shows Aura
  Mastery never dealt.
- 25h engage: if the Dazed chase keeps costing pulls, the main tank waits for
  him inside the door and backs him to the tank spot facing him.

## Round guide (video guide, baseline `f89dd28f9`)

**Read:** `_guides/text/lord-marrowgar.video.md` with the sheet's phase 1 and
Bone Storm maps, its review section and the boss's "Outside the guides"
lines; the older guides where it is silent. Baseline traces on `f89dd28f9`:
25H `631_162_…743`, `631_163_…752`; 25N `631_247_…187`, `631_255_…222`; 10H
`631_75_…290`, `631_87_…300`; node coverage on 255, 162 and 87.

**Tactics already as the guide says:** him tanked mid-room, unmoved, pulled
back after storms; both tanks sharing Bone Slice (our 5 yd split, not a
frontal cone); melee and casters under him; 6-8 baits at range, hunters
first; spikes killed at once, a healer's first; the storm stack with anchors
stepping off the cross; taunt back after the storm.

**Tactics changed** (all difficulties, one code path; Marrowgar files, its
reader and tests, plus the Marrowgar row of `ICCSeams.cpp`):

1. Storm cover rotation (`DealLmStormCover`, tick): each 6 s window of three
   ticks from the second tick (25: five, 10: three) dealt 1.5 s ahead to one
   holder, Divine Sacrifice, Divine Hymn, Tranquility, Aura Mastery (only on
   a paladin holding Frost Resistance Aura), each once a storm, the late
   windows first when fewer are ready. Replaces the shared threshold deal,
   which dealt nothing in any baseline storm.
2. Personal saves in a storm window for non-tank bots
   (`GetRaidPersonalDefensive`, `icc lm storm defensive`, `icc.personal`).
3. Hunters soak: the bait slot order puts the first two baits (hunters) on
   the ring slots nearest the 60 and 300 anchors (baseline 0 of 2).
4. Anchor hunters cast Deterrence as he comes within 10 yd and face him
   (`icc lm anchor deterrence`).
5. Frost Resistance Aura while a non-tank bot paladin lives (ICC hook
   `resistSchools`; baseline 0 ticks under it, 0-30% resisted).
6. Heroism from 5 s with the main tank within 3 yd of its spot, else 15 s
   (hook `burstWindow`; baseline 3.4-6.2 s, main tank 10-31 yd off).
7. Review: a healer paladin bot casts Avenging Wrath as the storm aura
   lands (`icc lm storm wrath`), the guide's healer cooldown the rotation
   lacked (no healer paladin cast it in the six baseline pulls).

**Answers replaced:** none. No decision set storm covers, soaks, Deterrence,
Heroism, healer cooldowns or a resistance aura; 28, 49, 50 and 61 stand.

**Dead code removed:** Marrowgar's `GetRaidCover` call (its Anti-Magic Zone
filter with it) and the lead-in-only cover hold (`RaidHitLeadIn`), both
replaced by the rotation; `lm.cover` replaces its `icc.cover` deals (the
reader reads both). Coverage: `icc lm storm cover` never fired (that deal),
`icc lm tank stance` never (warrior tanks already in stance: a real
mechanic, kept), `icc lm brake` none in 162 (fires elsewhere, kept).

**Baseline `--guide`** (162, 163 / 247, 255 / 75, 87): heroism FAIL in all
six; slice shared and slice clear PASS; stack inside FAIL 163 (2 ticks), 75
(8), 87 (4); baits PASS; frost aura FAIL all (0 ticks under it); spikes PASS
but 87 (10.1 s); healer spikes PASS; hunter soaks FAIL all (0 of 2); storm
covers FAIL all (none); deterrence n/a (no hunter soak); storm wrath FAIL
162, 247 (0 of 2), 87 (0 of 3), n/a without a healer paladin; personal
saves n/a at 25, FAIL 0 of 2 cast at 10H; back on spot FAIL 247 (8.7 yd),
255 (8.2).

**Next window's `--guide` should show:** heroism PASS; frost aura PASS with
resisted up about 10 points; hunter soaks PASS (2 of 2 at 25, 1 at 10);
deterrence PASS, at most one tick landing under it; storm covers cast in
every storm with no gap over 2 s from the first cast; storm wrath PASS
where a healer paladin plays; personal saves PASS
where anyone drops under 25%; the rest no worse, and no new deaths in storms
or on the anchors.
