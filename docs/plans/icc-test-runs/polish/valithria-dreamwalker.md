# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers and their half's melee meets in `--suppressers`,
abomination kills against their tanks in `--abominations`, add lives and their killers' age,
targeting and adds ahead in `--lives`, Gut Spray bystanders in `--spray`, damage dealers' live time
per pick in `--adds`, Vigor gains per bot dream in `--vigor`, Nitro Boosts uses and zombie kills
against spent boots in `--nitro`, each half-wave's Frost Nova post and miss in `--novas`, each guide
tactic scored in `--guide`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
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
each biting a random player. On heroic, portal healers carry Twisted Nightmares stacks between
waves, and inside a dream the DoT matches all the healing they get. Once a tank dies, the loose
abominations, worms and zombies cascade through the raid.

**Compositions on `f12edcb70`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 8 clean, 9 kills | no kill, peak median 65%, best 80% |
| B | 8 clean, 8 kills | no kill, peak median 65%, best 75% |
| C | 10 clean, 10 kills | no kill, peak median 70%, best 75% |

25N: a median 6:20 and 1.5 deaths, passing the 8-of-10 rule; clean A 6→7→9→8, B 6→7→8→8, C
6→9→8→10 over rounds 10-13's windows. 25H: a median 7:00 and 31.5 deaths. Not polished: `--guide`
checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `f12edcb70` (25N/25H), `--guide` at this round's rules:**

1. Suppressers on her 5/22 (mean channelling to the first tank death; over the whole pull 6/29):
   all three of a half-wave still channel at about 9.5 s; melee kill them 1.2 s sooner than on
   `f6aff54e5`, too slowly at 25H.
2. Suppressers novaed 1/9: of 232 heroic half-waves with a living bot mage, 61 unreached
   (`--novas`): spent before 23 (the class rotation), late 22 (20 of them the walk to the post
   crossing an abomination's spray cone, looping dodge and walk), mage died 12, missed 2, never
   posted 2.
3. Suppressers slowed 1/7.
4. Stacks kept 0/4: 2 Divine Shields cutting a dream, 1 thin previous dream, 1 chased late entry.
5. Stacks per dream 0/1. Everything else passes 30/30 at both sizes; nitro close tested at 25N only
   (4, all passing).

**Deaths across the 60 (25N/25H):** zombie melee 322 (35/287, 25H 9.6 a pull), abomination melee 273
(28/245, 8.2), worm melee 240 (54/186, the top 25N killer at 1.8), Twisted Nightmares 91 (25H), Gut
Spray 60 (7/53), Flesh Rot 19 (3/16), Acid Burst 15, archmage melee 13, Lay Waste 12, skeleton
melee 11, Frostbolt Volley 11, Column of Frost 4, Mana Void 2. Bot mages died 8/66, to worms 4/20.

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
  bot mages; reader `--novas`, suppressers on her to the first tank death, lapses on raid duty
  aside: unread.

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
the melee of each half take a suppresser from 80 yd of her, ranged stay on 50 (144); round 10's
results read before a fourth zombie pick (answered yes).

**Open questions:** Q1, ranged on their half's suppressers from 80 yd of her too (extending
decision 144); recommended yes if round 13's Frost Nova fix leaves 25H suppressers on her failing,
since melee alone moved their kills only 1.2 s and ranged already spend 52-64% of their time on
them once in reach.

**Watch:** suppressers novaed at 25H (`--novas` misses `spent before` should all but vanish; `late`
should stay, as round 13 left the spray-cone walk loop, the next Frost Nova pick); bot mage deaths
to worms (4/20 on `f12edcb70`) now that the class Frost Nova is held; suppressers on her (picked
rounds 12 and 13: a third pick makes it stuck); stacks kept at 25H (Divine Shield in a dream, thin
dreams); 25H stacks per dream, trailing dreamers collecting 4-5 clouds against 7; 25N clean 8/8/10
must hold (decision 30); her 25H peak (65/65/70%).

## Round 13 (traces on `f12edcb70`)

**Read:** window reports `w148-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines`, `--suppressers`, `--vigor`, and scripts on the reader's functions
(`suppresser_meets`, `suppressers_novaed`, `holder_spans`, `dream_gains`) over `vd.nova`,
`vd.target`, `vd.healer`, `move` waits, `cast` rows and the snapshot casting column; round 12's
traces on `f6aff54e5` for the trend.

**Deaths by mechanic** (25N/25H): zombie melee 35/287, abomination melee 28/245, worm melee 54/186,
Twisted Nightmares 0/91, Gut Spray 7/53, Flesh Rot 3/16, Acid Burst 0/15, Lay Waste 0/12, skeleton
melee 0/11, Frostbolt Volley 0/11, archmage melee 6/7, Column of Frost 0/4, Mana Void 2/0.

**Verdict on round 12, per composition:** targets worked in A, B and C: melee first target a
half-wave 0.3-0.4 s after first sight, 78 yd out; suppresser kills 25N 12.5/14.9/16.8 →
11.2/13.7/15.5 s, 25H 12.7/15.9/18.0 → 11.5/14.6/16.9 s; channelling mean 25N 0.53 → 0.41 (A 0.39,
B 0.45, C 0.40), 25H 0.95 → 0.87 (A 0.88, B 0.82, C 0.87), to the first tank death 0.70 → 0.56.
While their suppressers channel, a half's melee spend 65-70% on them, 12-15% on skeletons (kill
order), 7-9% retargeting: throughput, not targeting. Hunters worked in all three at both sizes
(fails 1/0/3 and 2/3/3 → 0). Stacks kept worked at 25N (0/1/1 → 0) and at 25H (5/2/5 → 0/2/3).

**Picks:** suppressers novaed and on her, through the Frost Nova misses; the reader's suppressers on
her and stacks kept scopes.

**Root cause, Frost Nova:** novaed suppressers channel later (25H median 10.0 s against 9.2) and
shorter (4.2 s against 6.0). Of 232 heroic half-waves with a living mage 171 were reached (25N 247
of 272). Misses (25H): the mage still walking at +7 s 20, Frost Nova spent by the class rotation
19 (`GenericMageStrategy.cpp:150`, "enemy is close", fired with `vd.nova none` 42/46 times, mostly
on worms: icch14 both mages at 65.3 s, the wave at 70 s), mage dead 10. Walks broke on an
abomination's spray cone covering the 28 yd spot (17 gaps, median 3.7 s, then `none` let Flamestrike
casts in), and a lower-priority move gated the walk (`move` wait 1.4 per missed wave against 0.5
per reached): icch14 Ichoah 4:04 walked 40 yd past her through a cone. The floor on the door
bearings is sampled at 24-44 yd (z 364.6-364.9) by suppressers walking in, so posts out to 40 yd
stand on it.

**Review correction:** `--novas` on the 30 heroic traces gives 61 misses: spent before 23, late 22,
mage died 12, missed 2, never posted 2. The `late` walks are mostly not gated by a lower-priority
move: of 82 refused nova walk moves in late or missed waves, 70 waited on the mage's own forced
`icc valithria dodge`, 2 on a kite, 10 on a combat move. In 20 of the 24 late or missed waves the
mage was dodging spray: the straight walk to a clear post crosses the cone, the dodge steps back
out, and the loop runs until the wave passes (icch12 Ichmah 3:09-3:17, seven spray dodges,
each nova walk refused about 330 ms on the dodge). The ring search and the combat-move clear leave
that loop. In the `missed` example 54648 is a triggered proc (`tr` 1), not a global cooldown:
Evocation (relevance 90 against the nova's 66.3) took the due tick at 4:11.828, the nova cut its
channel at 4:11.991 and failed on Evocation's global cooldown; the review holds Evocation while the
nova is due.

**Root cause, reader:** past the first tank death the adds cascade and every suppresser channels
(25H 0.87 whole pull against 0.56 before); a raid-duty healer's lapse (icch23 Ichyaf, raid healer
from 3:49.99) is no portal miss.

**Not fixed:** stacks kept's Divine Shields (icch26 Icicac 2:45.2, icch15 Ichpba: a life-saving
bubble against a cut dream); expiry after thin dreams (icch30 Icigad, icch9 Ichjae); a chased late
entry (icch15 Ichpad +2.1 s). Stacks per dream: trailing dreamers (mean gap over 6 yd) collect a
median 4-5 clouds against 7 (68 of 516 dreams), a lead not yet root-caused.

**Fix:**

- Post: `NovaSpot` steps out from 28 to 40 yd in 3 yd steps past hazards, preferring a spot it
  stands on; `vd.nova blocked` when none is clear.
- Walk: clears a stale move of combat priority or lower and interrupts the cast.
- Cast: holds the tick while only the global cooldown blocks Frost Nova (`IsVdNovaOnGcd`); review:
  `icc valithria nova evocation hold` keeps Evocation off the due tick (`IsVdNovaDue`).
- `icc valithria frost nova hold` blocks the class `frost nova` for bot mages while she is live.
- Reader: `--novas` per half-wave with its miss reason; suppressers on her averaged to the first
  tank death; a Vigor lapse counts only on portal duty or with no split noted. Tests for each.

**Next window should show:** `--novas` misses `spent before` near zero, `late` lower only by its
combat-move and covered-spot cases (the spray-cone walk loop stays), 25H half-waves reached over
171 of 232, `missed` with Evocation gone; suppressers novaed
passing in most 25H pulls; suppressers on her lower at 25H; bot mage deaths to worms no higher
than 4/20; 25N clean 8+ in each design.

**Shared code:** none.
