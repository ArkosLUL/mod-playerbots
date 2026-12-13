# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, `--nightmares`, the last two each tank's death
against the raid healer and each Twisted Nightmares death against its healing, with its cause;
portal healers by stack band in `--stacks`; healers in `--mana`, suppressers, their half's damage
dealers' meets, each half-wave's own damage dealers' stand and first cast, and each suppresser
pick's target switch in `--suppressers`, abomination kills against their tanks in `--abominations`,
add lives and their killers' age, targeting and adds ahead in `--lives`, Gut Spray bystanders in
`--spray`, damage dealers' live time per pick in `--adds`, Vigor gains per bot dream in `--vigor`,
each stack lapse against the dream before it in `--lapses`, Nitro Boosts uses and zombie kills
against spent boots in `--nitro`, each half-wave's Frost Nova post and miss in `--novas`, each guide
tactic scored in `--guide`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack for 40 s, one stack
per cloud a dreamer bursts, so the clouds a dream collects set her pace. Normal has 14 clouds back
10 s after a burst, heroic 9 back after 25 s: a full bot dream collects a pull median of 8 at 25N
and 6 at 25H. A dreamer's stacks survive only from a cloud 13 s or more into its dream: exit to the
next entry takes 26.5 s (p90 28.1), the next dream's first cloud 3.4 s (p90 5.9); entry to entry
is about 46.5 s, past Vigor's 40 s, so keeping stacks takes two clouds a dream at least, an early
refresh and that late one. Suppressers (−10% healing on her each) stall her while they channel;
three spawn at each of two doors about 82 yd out, reach their spot 21 yd from her in about 10 s,
and channel about 9.5 s after first sight; Suppression can't be kicked and they are stun-immune,
but roots and snares hold. At 25 the two doors are random of four, so a third of waves bring six to
one half. Zombies follow threat and one-shot a caster in reach; heroic ones run 8 yd/s (normal 5)
against a player's 7, so there the kite holds only while a snare or Nitro Boosts does. Distracting
Shot's taunt holds a zombie 6 s against an 8 s cooldown. Each dead abomination leaves 8 worms at
25, each biting a random player. On heroic, every Vigor stack is a Twisted Nightmares stack (71941
and 71940 move together), 200 nature a stack a second, so kept stacks keep growing its damage: from
about 35 stacks 4 s of it tops a 28k healer, every dreamer reads low, and outside the dream portal
healers aim 14% of their casts at her at 30-39 stacks and 3% at 40+ (55-58% under 20, 44-49% at
20-29). In a dream only fellow dreamers can heal them. Once a tank dies, the loose abominations,
worms and zombies cascade through the raid.

**Compositions on `eb505e4c1`** (10 pulls each; round 17's strategy):

| | 25N | 25H |
|---|---|---|
| A | 9 clean, 10 kills | no kill, peak median 75%, best 85% |
| B | 9 clean, 9 kills | no kill, peak median 70-75%, best 75% |
| C | 10 clean, 10 kills | no kill, peak median 70-75%, best 80% |

25N: 29 kills, a median 6:14 and 1 death, passing the 8-of-10 rule; clean A 10→10→10→9→9, B
9→8→9→10→9, C 10→8→10→9→10 over the last five windows. 25H: a median 6:31 and 32 deaths. Not
polished: `--guide` checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `eb505e4c1` (25N/25H), `--guide`:**

1. Suppressers on her 4/16 (25N B 3, C 1; 25H A 6, B 6, C 4): decision 201 now at its option (b);
   round 18's ranged door stand.
2. Stacks kept 0/11 (A 4, B 2, C 5), one lapse each, the cap's cost; round 18's capped join for
   three of them.
3. Dreamers alive (heroic only) 10 (A 3, B 4, C 3): 30 bot Twisted Nightmares deaths (50 before).
4. Stacks per dream 0/5 (A 3, B 2), suppressers novaed 0/4 (B 2, C 2; question 2), slowed 0/2 (B 2),
   hunters on zombies 0/1 (B). Everything else passes 30/30; stack cap passes all 28 heroic pulls
   that tested it.

**Deaths across the 60 (25N/25H):** zombie melee 15/375 (25H 12.5 a pull), abomination melee 13/258
(8.6), worm melee 21/147 (4.9), Gut Spray 4/46, Twisted Nightmares 0/30, Flesh Rot 3/25, archmage
melee 2/20, Lay Waste 6/17, Frostbolt Volley 7/12, skeleton melee 0/7, Acid Burst 1/6, Fireball
0/4. 25H portal healers: first death a median 4:05 (4:58 on `ab30657c7`), 65 of 156 to zombies.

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
  `f12edcb70` (melee on a half-wave 0.3-0.4 s after first sight at 78 yd; suppresser kills 1.2-1.3 s
  sooner; hunter fails 4/8 → 0/0).
- Round 13, Frost Nova posts past hazards, walk clears a stale move, cast waits out the global
  cooldown with Evocation held, class Frost Nova held for bot mages: worked on `5d8570dba` (25H
  novaed 21 → 28 of 30, half-waves reached 171/232 → 222/255).
- Round 14, dreamer heals (decision 157): worked on deaths on `852104884` (Twisted Nightmares deaths
  101 → 20, dreamers alive 3 → 22 of 30), but cut a dream's last cloud: stack lapses 3 → 23 pulls.
- Round 15, the carry gate (instants only until Vigor outlasts the dream by 33 s), heals through the
  descent, ranged on own-half suppressers from 80 yd (decision 158): stacks worked on `347e9b710`
  (stacks kept 7 → 22 of 30, lapses 53 → 10, stacks per dream 15 → 26), held on `ab30657c7` (28 of
  30); suppressers partial (25H on her 10 → 16 of 30, 15 on `ab30657c7`); Twisted Nightmares deaths
  20 → 38 from the kept stacks, 50 on `ab30657c7`.
- Round 16, readers only (`--nightmares` causes, `--stacks`): `ab30657c7` re-measured the strategy
  within noise.
- Round 17, heroic stack cap (decisions 194, 202), dire dreamer heals, kite self-heal, suppresser
  sight walk: the cap worked on `eb505e4c1` (time at 30+ stacks 7,618 → 2,902 s, at 40+ 2,013 → 0,
  Twisted Nightmares deaths 50 → 30) at a cost in stacks kept (28 → 19 of 30); the sight walk held
  for its cause (refused picks switch in 2.1-2.4 s, was 3.1-3.6), suppressers on her still failing
  (25H 16).
- Round 18, ranged door stand (decision 201 option b), capped join, no cast started in `approach`:
  untested.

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
- Round 14's flight stop for a dreamer cast from a dream's start: lapsed stacks on `852104884`;
  round 15 waits for a carrying cloud.
- Holding a paladin dreamer's Beacon of Light while a dreamer is low (round 15 draft): her beacon
  transfers its dreamer heals; left until a window shows the cost.
- Round 16's reading that ranged `reach spell` walks stop under 1 yd: those rows are repeats the
  last-move gate refused (`wait`) while the first walk ran; bots walk on.
- One cloud a dream at the stack cap (decision 194's wording): it can't carry the stacks; two, by
  decision 202.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61), druids Innervating healers (decision 8); one raid healer, the rest on portals
(decision 10); the video guides' tactics and kill order (decision 62); a hunter pet in her, the
dream clouds' Vigor stacks the main lever (82); Nitro Boosts kept for where a run decides a death
(114); the dreaming paladin's Aura Mastery (115); each half's mage Frost Novas its suppressers
(116); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or
a window shows normal loses by it (30); every mechanic polished until bots do it every pull (131);
each half's damage dealers take a suppresser from 80 yd of her, melee (144) and ranged (158, built
round 15); heroic portal healers survive Twisted Nightmares with their stacks: the raid healer and
any free healer heal a portal healer first as it leaves the dream, dreamers heal each other before
her when one runs low, and stacks still never drop (157); round 10's results read before a fourth
zombie pick (answered yes); the stuck rule waived for `suppressers on her` in decision 177's form,
rounds going on while each round's fix holds for its own cause and stopping once one fails (193);
heroic dreamers at 25+ stacks keep clear of group bursts and take clouds only to carry their
stacks, plus the dire dreamer heal and the kite self-heal, judged by `--stacks` (194, built round
17), two clouds a dream at the cap (202); ranged keep their positions while the sight walk is
measured, then, with 25H failing `suppressers on her` in 10+ pulls, each half's ranged wait 30-35
yd out toward their half's doors between waves (201, option b built round 18). Done call: not
done; 25N meets the 8-of-10 rule on `eb505e4c1` (9/9/10), with `--guide` failing in 4 pulls; 25H
never killed.

**Open questions** (round 18): 1. hunters kept off the door stand; 2. the other half's
mage on a six-suppresser half-wave. Both stated in full in Round 18.

Answered: question 1 plan decision 221 (hunters balance Distracting Shot with Frost Trap on the
walk-in); question 2 decision 222 (yes); the capped join's 11.5 s decision 223 (yes).

**Watch:** zombie and abomination deaths with ranged farther out (25H 12.5 and 8.6 a pull); 25H
portal healers' zombie deaths (46 → 65) and first death (4:58 → 4:05); paladin dreamers back at low
health re-beaconing her before healing themselves; Frost Nova `late` on heroic half-waves (the
spray-cone walk loop).

## Round 18 (traces on `eb505e4c1`)

**Read:** window reports `w153-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`, `--suppressers`, `--stacks`, `--nightmares` and `--lapses`, window 152's
(`ab30657c7`) through `--stacks`, `--lapses` and `--suppressers` to compare; by scripts over the 25H
pulls, the flight notes, Vigor and cloud positions around each stack lapse, portal-healer deaths
by mechanic, and the suppresser half-waves against door stands placed by hand.

**Deaths by mechanic** (25N/25H): as in State. 25N killed 29 (iccn20 B wiped with 30 deaths, iccn19
A killed with 6); 25H wiped all 30 at 30-33 deaths.

**Verdict on round 17** (`ab30657c7` → `eb505e4c1`):

- Sight walk (decision 193): held for its cause. Refused suppresser picks switched a pull median of
  2.05 s for ranged and 4.5 for melee at 25N (3.6, 5.3 before), 2.35 and 4.9 at 25H (3.1, 5.1),
  with 665 and 617 sight walks. `suppressers on her` still failed 25H A 5 → 6, B 6 → 6, C 4 → 4,
  25N 1 → 4 (B 3, C 1): decision 201 moves to option (b).
- Stack cap (decisions 194, 202), by `--stacks`: portal-duty time at 30+ stacks 7,618 → 2,902 s, at
  40+ 2,013 → 0; Twisted Nightmares deaths 50 → 30, dreamers alive fails A 4 → 3, B 5 → 4, C 4 → 3;
  stack cap passes 28 of 28. Cost: stacks kept fails 2 → 11 (A 4, B 2, C 5), stacks per dream 4 → 5;
  out-of-dream deaths per 1000 s at 30-39 stacks 4.0 → 6.7.
- Her peak a median 75/65/70% → 75/70-75/70-75%, best 80 → 85%. 25N clean 9/10/9 → 9/9/10.

**Suppressers on her** (decision 201). The new `--suppressers` line, per own-half half-wave at its
first sample (25N/25H, medians of pull medians): ranged (no hunters) 17/20 yd from her, first cast
on it 4.2/4.4 s later with the suppresser 53/52 yd out; melee 23/20 yd, 5.5/5.5 s, 45/46 yd.
Channels start 9-10 s after first sight. Fix: `GetVdRangedStand` (`ValithriaTargets.cpp`), node
`icc valithria ranged stand` at `ACTION_RAID + 4.5`, under the void step and over the target action:
between its half's waves a ranged bot but a hunter walks to a door stand 30-35 yd from her (boss
doc, Ranged door stand), dropped when the spot puts its pick out of spell reach less 3 yd or out of
sight. A hand-placed check over the 25H half-waves put the matching door group's first reach about
1.6 s sooner at least. Hunters stay: question 1.

**Stack lapses** (11 25H pulls, one each). Capped and out of the dream, 3 (icch13 Ichnba, icch25
Icibab, icch30 Icigad): another capped dreamer took the cloud first while this one waited 12 yd off
(`approach`), outside Vigor's 10 yd, then it aimed at farther clouds and reached none before the
descent. Capped in the dream, 2 (icch29, icch9): a late next entry behind a kite, a refresh cloud
taken by another. Uncapped, 6: a trailing group flight (icch24), entries 52-53.6 s apart (icch5,
icch28), a failed refresh (icch22), the group out of clouds (icch27, icch15). Fix, capped only:
`CappedFlight` (`ValithriaDream.cpp`) flies into its approach cloud from 8.5 s left once another
dreamer is within 8 yd of it (`join`), and `CapCarried` counts the Vigor 1.5 s short, so a joined
cloud carries and `VdDreamStillMs` lets the healer cast after it. Uncapped lapses not picked: five
causes, a pull each. Review: join covers icch13 only (Ichnab within 8 yd at 7.7 s left, Ichnba's
carry at 7 s, burst at about 7.3 s); in icch25 and icch30 the capped bot, hovering at its standoff,
started a generic Holy Light (1.4 s, at 8.2 s left) and Chain Heal (1.65 s, at 7.4 s), and a bot
mid-cast runs no triggers, so the burst passed before join or carry could fire. Fix:
`IccValithriaDreamAction` returns true through `approach`, so nothing below the dreamer heals
starts a cast there. The door stand's sight check now reads from the spot (`SeesFrom`), not the
bot.

**Twisted Nightmares** (30 deaths): hit 15, out 5, dream 4, exit 4, kite 3, a median 29 stacks. Not
picked: down 40% and spread.

**Not picked:** suppressers novaed (icch14, icch17, icch21, icch3: six suppressers on a half with
one post, a dead mage, `late`): question 2; slowed (icch14, icch17); hunters on zombies (icch29
75%); stacks per dream (icch8, icch10, icch13, icch22, icch29); portal-healer zombie deaths 46 →
65, not root-caused (they live longer now).

**Reader:** `--suppressers` prints each half-wave's own bot damage dealers' stand and first cast
(`suppresser_waves`, `wave_reach`); `vd.dream` `join`; `vd.stand` `door`. Tests for each.

**Questions:**

1. Decision 201 says each half's ranged wait toward the doors; round 18 keeps hunters near her. From
   a door stand 30-35 yd out, Distracting Shot's 35 yd would miss most of the 25 yd kite ring, which
   two hunters at about 19 yd cover between them. Keep hunters out? Recommended: yes.
2. A third of 25-man waves bring both doors to one half: six suppressers, one Frost Nova post
   (decision 116, each half's mage on its own half), so two or three get rooted. Let the other
   half's mage, idle that wave, post on the second pack? Recommended: yes; it walks across only when
   its own half is empty.

**Next window should show:** `vd.stand` `door` on ranged non-hunters at both sizes; the
`--suppressers` half-wave line with ranged 30-35 yd out at first sample, first cast sooner than 4.2
s at more than 53 yd; 25H `suppressers on her` passing in more than 14 of 30, 25N 26 or more;
`vd.dream` `join` on capped bots, stacks kept back toward 28 of 30 with no capped lapse after a
burst it waited beside, stack cap still passing, `--stacks` time at 30+ no more than about 2,900 s;
zombie and abomination deaths no higher (25H 12.5 and 8.6 a pull); 25N clean 8+ in each design.

**Shared code:** none.
