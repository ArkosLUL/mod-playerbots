# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, `--nightmares`, the last two each tank's death
against the raid healer and each Twisted Nightmares death against its healing; healers in `--mana`,
suppressers and their half's melee meets in `--suppressers`, abomination kills against their tanks
in `--abominations`, add lives and their killers' age, targeting and adds ahead in `--lives`, Gut
Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`, Vigor gains per bot
dream in `--vigor`, Nitro Boosts uses and zombie kills against spent boots in `--nitro`, each
half-wave's Frost Nova post and miss in `--novas`, each guide tactic scored in `--guide`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack for 40 s, one stack
per cloud a dreamer bursts, so the clouds a dream collects set her pace. Normal has 14 clouds back
10 s after a burst, heroic 9 back after 25 s: a full bot dream collects a pull median of 8 at 25N
and 6 at 25H. Suppressers (−10% healing on her each) stall her while they channel; three spawn at
each of two doors about 82 yd out, reach their spot 21 yd from her in about 10 s, and channel about
9.5 s after first sight; Suppression can't be kicked and they are stun-immune, but roots and snares
hold. Zombies follow threat and one-shot a caster in reach; heroic ones run 8 yd/s (normal 5)
against a player's 7, so there the kite holds only while a snare or Nitro Boosts does. Distracting
Shot's taunt holds a zombie 6 s against an 8 s cooldown. Each dead abomination leaves 8 worms at 25,
each biting a random player. On heroic, portal healers carry Twisted Nightmares, 200 nature a stack
a second, between waves: at 25 stacks it outdoes the healing they get, and in a dream only fellow
dreamers can heal them. Once a tank dies, the loose abominations, worms and zombies cascade through
the raid.

**Compositions on `5d8570dba`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 10 clean, 10 kills | no kill, peak median 70%, best 80% |
| B | 9 clean, 10 kills | no kill, peak median 65%, best 75% |
| C | 10 clean, 10 kills | no kill, peak median 65%, best 75% |

25N: a median 6:19 and 2 deaths, passing the 8-of-10 rule; clean A 6→7→9→8→10, B 6→7→8→8→9, C
6→9→8→10→10 over rounds 10-14's windows. 25H: a median 6:14 and 32 deaths. Not polished: `--guide`
checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `5d8570dba` (25N/25H), `--guide` at this round's rules:**

1. Dreamers alive (heroic only) 27 of 30 (A 10, B 8, C 9): a bot dies to Twisted Nightmares before
   the first tank death; 97 of the 101 such deaths are portal healers.
2. Suppressers on her 4/18 (25N A 1, B 2, C 1; 25H A 8, B 5, C 5).
3. Stacks kept 0/3: icch8, icch9, icch26, one lapse each at peaks of 24-30, not root-caused.
4. Suppressers novaed 0/2 (icch24, icch9 at 38-40%); suppressers slowed 0/2 (icch9, icch26).
5. Nitro close 25H 1 (icch1, 1 of 2 uses close); 25N tested 2, both passing. Everything else passes
   30/30 at both sizes.

**Deaths across the 60 (25N/25H):** zombie melee 288 (9/279, 25H 9.3 a pull), abomination melee 270
(4/266, 8.9), worm melee 210 (43/167, the top 25N killer at 1.4), Twisted Nightmares 101 (25H, 3.4),
Gut Spray 58 (2/56), Frostbolt Volley 20, Flesh Rot 18 (5/13), Acid Burst 15 (2/13), archmage melee
14, skeleton melee 11, Lay Waste 5, Column of Frost 3. Bot mages died 3/63, to worms 0/14.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under
  85% or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer, the rest on portals: worked on `d98c29b4a`; her 60% and 70% marks
  unmoved.
- Round 4, a tank with an abomination assigned never kites: worked on `4f95646ef`.
- Round 6, bots dodge Gut Spray's cone and core; no totems in Dream State: worked on `ba0a7ffd7`.
- Round guide, the video guide's tactics: worked at 25N on `f1cd37a61` (clean 0 → 6/6/6), failed at
  25H.
- Round 10, the user's set (decisions 82, 114, 115, 116): worked on `f094c7a60`: clouds a full bot
  dream 5/4 → 9/7, Aura Mastery, pet beacon, Frost Nova on suppressers, Nitro Boosts with the zombie
  close; 25N clean 6/6/6 → 7/7/9, kills 22 → 27 of 30; 25H still no kill.
- Round 11, hunters chain Distracting Shot; chased portal healers take an open portal they can
  reach; nature resist only while a hunter can Viper: worked on `f6aff54e5` (hunter fails 11/21 →
  4/8, stacks kept 17/18 → 2/12); 25N clean 7/7/9 → 9/8/8.
- Round 12, own-half melee meet suppressers from 80 yd (decision 144); Distracting Shot past the
  global cooldown and a channel; portal walk at half the pad, chased healer swaps portal: worked on
  `f12edcb70` (melee on a half-wave 0.3-0.4 s after first sight at 78 yd, was 4.7 s at 48 yd;
  suppresser kills 1.2-1.3 s sooner; hunter fails 4/8 → 0/0; stacks kept 2/12 → 0/5); 25N clean
  9/8/8 → 8/8/10.
- Round 13, Frost Nova: posts 28-40 yd past hazards, the walk clears a stale move and drops its
  cast, the cast waits out the global cooldown with Evocation held, the class Frost Nova held for
  bot mages: worked on `5d8570dba` (25H novaed 21 → 28 of 30, half-waves reached 171/232 →
  222/255, `spent before` 23 → 0, mage deaths to worms 4/20 → 0/14); suppressers on her still fail
  at 25H (8 → 12 of 30 passing).
- Round 14, dreamer heals (decision 157): bot healers heal a low dreamer before her, in Dream State
  above the flight; reader `--nightmares`, guide `dreamers alive`: unread.

**Ideas tried and rejected:**

- Round 5's and round 7's kill orders, and round 9's (never pulled): replaced by the guide round's.
- Round 8's raid healer walk to a far tank: failed on `6e62e1cd2`, replaced by the stand under her.
- The heroic 25-stack portal skip: removed in the guide round; Twisted Nightmares deaths its cost.
- Wowhead's refresh-then-gather dream flight and Nitro Boosts on every kite leg: replaced in
  round 10.
- `--nitro` yards off the last snapshot before the use (round 11 draft): 17 pulls fail against 2
  with the nearest snapshot; the nearest stays.
- Kicks or stuns on suppressers: Suppression has no interrupt flags, and they are stun-immune.
- A forced-priority nova walk (round 13 draft): it would block a forced spray dodge; combat
  priority with the stale move cleared instead.
- Every spell held while a mage stands posted (round 13 draft): it drops the mage's damage on the
  suppressers walking in; the cast waits out the global cooldown instead.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61), druids Innervating healers (decision 8); one raid healer, the rest on portals
(decision 10); the video guides' tactics and kill order (decision 62); a hunter pet in her, the
dream clouds' Vigor stacks the main lever (82); Nitro Boosts kept for where a run decides a death
(114); the dreaming paladin's Aura Mastery (115); each half's mage Frost Novas its suppressers
(116); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or
a window shows normal loses by it (30); every mechanic polished until bots do it every pull (131);
the melee of each half take a suppresser from 80 yd of her, ranged stay on 50 (144); heroic portal
healers survive Twisted Nightmares with their stacks: the raid healer and any free healer heal a
portal healer first as it leaves the dream, dreamers heal each other before her when one runs low,
and stacks still never drop (157); round 10's results read before a fourth zombie pick (answered
yes).

**Open questions:** Q1, ranged on their half's suppressers from 80 yd of her too (extending
decision 144); recommended yes: round 13's Frost Nova fix took 25H novaed to 28 of 30, yet
suppressers on her still fail 18 of 30 there, and melee alone moved their kills only 1.2 s.

**Watch:** dreamers alive at 25H (3 of 30 on `5d8570dba`) and Twisted Nightmares deaths (101, 62
inside the dream); her 25H peak (70/65/65%) and healing share while dreamers heal each other; 25N
clean 10/9/10 must hold (decision 30), the dreamer heals running there on the under-50% case;
suppressers on her (picked rounds 12 and 13: a third pick without Q1's answer makes it stuck);
stacks kept at 25H (3 lapses); Frost Nova `late` 19 of 255 heroic half-waves (the spray-cone walk
loop, the next Frost Nova pick); bot mage deaths to worms (0/14).

## Round 14 (traces on `5d8570dba`)

**Read:** window reports `w149-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines` and `--novas`; the 30 heroic traces by scripts over each Twisted Nightmares
death (`dmg`, `act` and `cast` rows, snapshots, `vd.healer`, Dream State spans): its stacks, in or
out of the dream, and its last 10 s of damage, healing by source and acts.

**Deaths by mechanic** (25N/25H): zombie melee 9/279, abomination melee 4/266, worm melee 43/167,
Twisted Nightmares 0/101, Gut Spray 2/56, Frostbolt Volley 0/20, archmage melee 0/14, Flesh Rot
5/13, Acid Burst 2/13, skeleton melee 0/11, Lay Waste 0/5, Column of Frost 1/2.

**Verdict on round 13, per composition:** Frost Nova worked: 25H suppressers novaed A 10, B 10, C 8
of 10 (21 → 28 of 30), half-waves reached 171/232 → 222/255; misses `spent before` 23 → 0, `late`
22 → 19 (the spray-cone loop, left alone), mage died 12 → 9, missed 2 → 3, never posted 2 → 1,
blocked 1. 25N 30 of 30, 271 of 284 half-waves reached. Suppressers on her 25N 25 → 26 (A 9, B 8,
C 9), 25H 8 → 12 (A 2, B 5, C 5): still failing. Bot mage deaths to worms 4/20 → 0/14. 25N clean
8/8/10 → 10/9/10.

**Pick:** Twisted Nightmares deaths, under plan decision 157. Not suppressers on her: picked rounds
12 and 13, Q1 still open.

**Root cause:** 97 of the 101 heroic Twisted Nightmares deaths were portal healers, at a median 25
stacks; a portal healer died first in 28 of 30 pulls, the first a median 3:19 into the pull against
the first tank's 5:23. In their last 10 s they took 48.75k from it against 24.4k healing (self 51%,
other portal healers 31%, raid healer 16%).

- In the dream (62 deaths, a median 6.8 s after entry): `icc valithria dream` (ACTION_RAID + 9,
  `ValithriaDefinition.cpp`) outranks `icc valithria heal` (+3) and every generic heal, and its
  flight returns true each tick while flying (`ValithriaActions.cpp`, `FlyTo`), so no heal below it
  runs while a bot flies; the flight is these deaths' top act in their last 10 s (145). icch23
  Ichyac, 32 stacks: healthy at 4:09 after a 41k Holy Shock, then only flight acts until it died at
  the dream's end, 4:21.9.
- Outside (35 deaths, a median 7.9 s after leaving): the heal-her gate yields only to someone under
  40% (`ValithriaHealers.cpp`, `HurtInReach`), while 25 stacks take 5k a second. Other portal
  healers cast on her 146 times against 14 on the dying one, the raid healer 43 of 245. icch16
  Ichqab, a portal paladin at 41% under 25 stacks, healed the pet and her.

**Fix:**

- `GetVdHealTarget` returns a low dreamer before her: anyone in Dream State or back from it this
  pull (a human portal taker too), on portal duty or carrying Twisted Nightmares, under 50% or under
  4 s of its DoT, within 40 yd and in sight, not already under another member's heal. Portal
  healers always; the raid healer while the dreamer left Dream State within 10 s, else once the
  raid holds. Probe `vd.lowheal`.
- `icc valithria dream heal` (ACTION_RAID + 9.2) above the flight: in Dream State a bot healer casts
  instants while flying, stops the flight for a cast ending before the descent (off the global
  cooldown, at most once per 2 s), and holds the flight while its heal casts.
- Per-class dreamer heal lists (`CastHeals`), heals over time renewed with 2 s left.
- Reader: `--nightmares`, in `--summary`; guide `dreamers alive` (no bot Twisted Nightmares death
  before the first tank death, `n/a` with none carried). Tests for both.

**Next window should show:** dreamers alive passing in more than 3 of 30 25H pulls; Twisted
Nightmares deaths well under 101, in-dream ones under 62; `vd.lowheal dream` notes in heroic dreams
with a low dreamer; the first portal healer death later than 3:19; her 25H peak no lower than
70/65/65%; 25N clean 8+ in each design.

**Shared code:** none.
