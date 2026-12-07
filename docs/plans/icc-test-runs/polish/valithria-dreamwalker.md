# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds: `history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, about 6 stacks a
dream at 25N (40-61 by the end in the pulls read), so they never run dry and their heals on her grow
fivefold by 5:00.
Raid healers carry no Vigor and run dry. Suppressers (−10% healing on her each) and, late, piled-up
skeletons stall her at 75-85%. Raids die two ways: the ramp overruns the raid before she is full
(25N: cascade at ~8:30, Lay Waste and abomination melee once the tanks fall), or zombies pick off
players one swing at a time (25H: 30-60k swings, 13-15 deaths a pull, healers included, wipes at
5:00-8:50, median 6:30). Heroic zombies run 8 yd/s (normal 5) against a player's 7, so on heroic the kite holds
only while a snare does.

**Compositions on `6fb528b18`** (10 pulls each, every one a wipe; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | 30-33 | 31-33 |
| B | 30-31 | 30-31 |
| C | 30-33 | 30-32 |

25N: she peaked at 70-95%, reaching 80% in 17 of 30 pulls (median 6:32); 25H: 55-65%.

**Open failures, ranked by deaths across all 60 pulls:**

1. 25N's clock: the ~8:30 cascade (Lay Waste 378, abomination melee 223, Gut Spray 76) comes before
   she is full. Round 2's healer fix in place; the healer split (question 1) and suppressers
   (question 2) are the bigger levers.
2. Zombie melee, 515 (421 on 25H, first deaths at ~1:16): round 1's fix did not move it. 131 of 424
   heroic kills are ring kiters caught by an 8 yd/s zombie with no snare in the last 8 s; 116
   heroic victims (53 of 97 normal) were not kiting at all. Next pick unless the clock moves first.
3. Abomination melee on 25H (355), after zombies have killed the healers: expected to follow 2.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8). Done call: the loop's rule.

**Open questions:**

1. Healer split at 25 (plan change): one raid healer and three portal healers instead of two and two?
   Her healing rides on the portal healers' Vigor (a portal paladin's Holy Light on her ~99k at 5:00
   against a raid healer's unbuffed heals), and portal healers never run dry, so a third adds about
   half again to her healing. Recommend yes: the guides' 25-man layout keeps 1-2 healers outside,
   and portal healers heal anyone within 40 yd under 40%.
2. Suppressers into tier 1 (kill order)? Each channels −10% healing on her: 0.8-1.4 on average over
   0-7 min at 25N (1.5-2.2 at 25H), and 10-13 alive from 7:00, where she stalls. Recommend yes,
   right after skeletons, as Wowhead ranks them.

## Round 2 (traces on `6fb528b18`)

**Read:** w125 reports `w125-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls each,
one per pool); `--mana`, `--health` and kill and snapshot scans over all 60 traces; timelines from
`631_161_…1796644620` (iccn2 B), `631_155_…1796644565` (iccn4 A), `631_99_…1796644305` (icch1 A).

**Deaths a pull by mechanic:**

- 25N A: Lay Waste 14.8, abomination 6.3, zombie 2.9, Gut Spray 2.1; B: 13.3, 6.5, Gut Spray 3.0,
  zombie 2.8; C: 9.7, 9.5, zombie 3.7, Gut Spray 2.5. Lay Waste's first death median 8:33.
- 25H A: zombie 14.5, abomination 12.4, Gut Spray 2.2, worm 1.7; B: 14.6, 9.7, worm 2.6, Gut Spray
  2.2; C: abomination 13.4, zombie 13.0, worm 2.3, Gut Spray 1.4. Zombies' first death median 1:16.

**Previous fix (round 1, zombies): failed** in every composition. Zombie deaths a pull: 25H A 14.5,
B 14.6, C 13.0 (12, 12, 20 on `71cd04ca2`); 25N 2.9, 2.8, 3.7 (2, 2, 4). `--chase` share at 7 yd/s
or more still 28-41% on 25H. The kill shape persists: icch2 (`631_107_…`) Ichcav 2:29, Ichcal 4:32,
Ichcaq 5:19 died on the ring at 7.5 yd to a zombie at 7.9-8.0 yd/s whose last snare was 0.7-19 s old.

**Picked: 25N's clock, through the healers** (the cascade's ~680 deaths at 25N; decision 8 sets the
healer work first).

Root causes (lines as of `6fb528b18`):

- Raid healers run dry, portal healers never: 58 of 65 raid-duty healers fell under 5% mana at 25N
  (median 4:14) and spent 30% of their living time there, against 2 of 55 portal healers (25H: 53 of
  60 at 3:31, 28%; 6 of 60). The split (`ValithriaHealers.cpp:67-75`) gives raid duty to the two
  lowest-guid non-paladins, the disc priest and resto shaman in every design: the "priests and
  shamans heal her less" figure is that duty.
- Innervate went to damage dealers: resto druids hold portal duty, and their self-Innervate
  (`RestoDruidStrategy.cpp:82`, `medium mana` at 25) never outranks `icc valithria heal` at 63
  (`ValithriaDefinition.cpp:52`): 1 cast in 30 pulls. Balance druids cast it on themselves under
  40% mana (`BalanceDruidStrategy.cpp:203`, 43). Only cat druids give it to a healer, under 15%
  (`CatDruidStrategy.cpp:103`, 39 on raid healers, 2 on portal healers).
- Raid healers topped the raid: they heal her only while everyone within 40 yd is at 85%
  (`ValithriaHealers.cpp:229`), false 43% of the pre-cascade time at 25N (61% at 25H). The generic
  engine then put 2564 of 4141 player casts at 25N on targets at 65% or more, Power Word: Shield 859
  of them. Overheal on raid members, Beacon of Light's free transfers aside: raid duty 41% at 25N,
  27% at 25H (portal 82%, 61%, paid by Vigor).
- Raid healers' heals on her are worth little: no Vigor reaches them, while a portal paladin's Holy
  Light on her went from ~21k at 0:00 to ~99k at 5:00 (iccn2 Icncac's Glyph of Holy Light splash, a
  tenth of it: median 2071 → 9870). They cast 44% of the heals aimed at her at 25N (4356 of 9925),
  by that ratio about a fifth of her healing at most. So this fix moves the clock little: question 1.
- Suppressers: 0.8-1.4 channel on her on average over 0-7 min in 8 pulls at 25N (−8 to −14%
  healing taken), 1.5-2.2 in 6 at 25H; 10-13 alive from 7:00 in 12 pulls at 25N, when she stalls:
  question 2.

**Fix** (`ValithriaHealers.*`, `ValithriaActions.*`, `ValithriaTriggers.*`, `ValithriaDefinition.cpp`):

- `icc valithria innervate` at `ACTION_RAID + 3.5`, above the heal node: every druid bot but a tank,
  outside Dream State, Innervates the healer with the least mana under 60% in range and sight,
  itself included, skipping portal-duty healers and anyone carrying Emerald Vigor; `innervate` and
  `innervate on healer` blocked while she is live.
- Raid healers heal her unless a tank within 40 yd is under 85% or anyone else under 65%; replayed
  on the snapshots, that blocks them 27% of the pre-cascade time at 25N (43% at 25H).
- Reader `--mana`: per healer its duty, casts and share on her, first time and share of time under
  5% mana, Innervates taken; each Innervate with its target's mana; overheal by duty, beacon aside.

**Next window should show:** in `--mana`, Innervates on raid-duty healers from resto, balance and cat
druids, about 3 per druid, none self-cast by a damage dealer; raid healers' `dry` share under 30%
at 25N and 28% at 25H, their first dry later than 4:14 and 3:31; raid duty's share of casts on her
above 47% and 36%, its overheal under 41% and 27%; no more worm or tank deaths before the cascade.
Her 80% mark gains a little at most.

**Checks read on icch1** (`631_99_…`): no death inside a Dream State window, `owned` on both
abomination tanks, the paladin's beacon `her`, and the 25-stack cap held portal healers out (Ichbab
after 4 dreams, Ichbae at 25 by 5:11).

**Shared code:** none touched; the generic Innervates are blocked by name inside this encounter only.
