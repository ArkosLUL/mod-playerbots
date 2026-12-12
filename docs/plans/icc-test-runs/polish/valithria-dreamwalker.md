# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers in `--suppressers`, abomination kills against their tanks
in `--abominations`, add lives and their killers' age, targeting and adds ahead in `--lives`, Gut
Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`, Vigor gains per bot
dream in `--vigor`, Nitro Boosts uses and zombie kills against spent boots in `--nitro`, each guide
tactic scored in `--guide`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack for 40 s, one stack
per cloud a dreamer bursts, so the clouds a dream collects set her pace. Normal has 14 clouds back
10 s after a burst, heroic 9 back after 25 s: on `f094c7a60` a full bot dream collected a median 9
at 25N and 7 at 25H (5 and 4 on `f1cd37a61`). Suppressers (−10% healing on her each) stall her while
they channel; they spawn about 82 yd out and reach their spot 21 yd from her in about 10 s. Zombies
follow threat and one-shot a caster in reach; heroic ones run 8 yd/s (normal 5) against a player's
7, so there the kite holds only while a snare or Nitro Boosts does. Distracting Shot's taunt holds a
zombie 6 s against an 8 s cooldown; then threat returns it to the top damage dealer. Each dead
abomination leaves 8 worms at 25, each biting a random player. On heroic, portal healers carry
Twisted Nightmares stacks between waves, and inside a dream the DoT matches all the healing they
get. Once a tank dies, the loose abominations, worms and zombies cascade through the raid.

**Compositions on `f094c7a60`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 7 clean, 10 kills | wipes 31-33, peak median 65% |
| B | 7 clean, 8 kills; wipes 31 | wipes 30-32, peak median 60% |
| C | 9 clean, 9 kills; wipe 32 | wipes 31-32, peak median 65% |

25N: a median 6:32 and 3 deaths (7:11 and 3.5 on `f1cd37a61`). 25H: a median 6:17 and 32 deaths.

**Mechanics missed, by pulls of 30 on `f094c7a60` (25N/25H), `--guide` at this round's rules:**

1. Hunters on zombies 11/21: misses fall at 0% hunter mana at 25H and in the gap after a taunt.
2. Suppressers on her 17/30: a half meets each pack only 50 yd from her, one at a time.
3. Stacks kept 17/18: chased portal healers entering late; 2 Divine Shields in a dream.
4. Suppressers novaed 1/4 and slowed 1/4; nitro close 1/1; stacks per dream 0/1; raid healer
   reach 1/0. Everything else passes 30/30 at both sizes.

**Deaths across the 60 (25N/25H):** zombie melee 394 (43/351, 25H 11.7 a pull), abomination melee
287 (24/263, 25H 8.8), worm melee 183 (78/105, the top 25N killer at 2.6), Twisted Nightmares 86
(25H), Gut Spray 66 (11/55), Flesh Rot 39 (11/28), Lay Waste 24 (8/16), Acid Burst 17 (6/11).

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
  dream 5/4 → 9/7, Aura Mastery inside every paladin's dream, Holy Lights on the parked pet, Frost
  Nova reaching suppressers (never before), Nitro Boosts with the zombie close (58/60), halves and
  stands traced and passing; 25N clean 6/6/6 → 7/7/9, kills 22 → 27 of 30; 25H still no kill.
- Round 11, hunters chain Distracting Shot and hold a shot in flight; chased portal healers take an
  open portal they can reach; the nature duty drops while no hunter is off Viper at 30%+ mana;
  reader rules for hunters on zombies, abomination half and suppressers novaed: unread.

**Ideas tried and rejected:**

- Round 5's and round 7's kill orders, and round 9's (never pulled): replaced by the guide round's.
- Round 8's raid healer walk to a far tank: failed on `6e62e1cd2`, replaced by the stand under her.
- The heroic 25-stack portal skip: removed in the guide round; Twisted Nightmares deaths its cost.
- Wowhead's refresh-then-gather dream flight and Nitro Boosts on every kite leg: replaced in
  round 10.
- `--nitro` yards off the last snapshot before the use (round 11 draft): 17 pulls fail against 2
  with the nearest snapshot, the zombie still closing then; the nearest stays.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61), druids Innervating healers (decision 8); one raid healer, the rest on portals
(decision 10); the video guides' tactics and kill order (decision 62); a hunter pet in her, the
dream clouds' Vigor stacks the main lever (82); Nitro Boosts kept for where a run decides a death
(114); the dreaming paladin's Aura Mastery (115); each half's mage Frost Novas its suppressers
(116); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or a
window shows normal loses by it (30); every mechanic polished until bots do it every pull (131),
round 10's results read before a fourth zombie pick (round 10's question, answered yes).

**Open questions:** meet suppressers on their walk in: let the melee of each half take a suppresser
from 80 yd of her instead of 50, so a pack dies before it channels; recommended yes (ranged stay on
the 50 yd reach for zombies and archmages).

**Watch:** hunters on zombies (85%+ of the samples a hunter could take; 25N 73-98%, 25H 17-98% on
`f094c7a60`) and 25H hunters' dry share (7.6% of their samples under 5% mana); a stuck zombie line
if round 11 fails, since rounds 1, 5 and 7 picked zombies; stack lapses and chased portal healers'
entry delay; suppressers on her; 25N clean 7/7/9 must hold (decision 30); her 25H peak (65/60/65%).

## Round 11 (traces on `f094c7a60`)

**Read:** window reports `w145-valithria-dreamwalker-25n-job7.md` and `-25h-job8.md`; all 60 traces
through `guide_lines` and scripts on the reader's functions (`zombie_takers`, `chased_by`, `vigor`,
`tank_stands`, `suppressers_novaed`, `nitro_uses`), Distracting Shot casts against taunt windows,
hunters' mana, aspects and `icc.aura` notes.

**Deaths by mechanic** (25N/25H): zombie melee 43/351, abomination melee 24/263, worm melee 78/105,
Twisted Nightmares 0/86, Gut Spray 11/55, Flesh Rot 11/28, Lay Waste 8/16, Acid Burst 6/11.

**Verdict on round 10, per composition:** worked at 25N in A, B and C (clean 6/6/6 → 7/7/9, kills
8/7/7 → 10/8/9); at 25H no kill in any (peak medians 65/60/65% against 65-67.5%), though stacks per
dream (29/30), Aura Mastery, pet beacon and Frost Nova all ran there.

**Picks:** every mechanic missed with a root cause (decision 131): hunters on zombies, stacks kept;
the reader's rules where a pass was out of the bots' hands; suppressers on her as a question.

**Root cause, hunters on zombies** (`ValithriaControl.cpp` `AssignDistracts` at `f094c7a60`): inside
a taunt window the zombie sat on the hunter 97%/92% of samples, outside it 13% at 25N.

1. No chain: taunted zombies were never loose, so nobody recast before the taunt faded.
2. Double casts: 137 of 920 (25N) and 75 of 658 (25H) shots came within 1.5 s of the other
   hunter's on the same zombie (iccn7 0:21.557 and 0:21.896), a cooldown wasted on a shot in flight.
3. Dry hunters: in the four worst pulls (icch2, icch22, icch28, iccn28) most misses with a ready,
   free hunter within 35 yd had it at 0% mana. icch2 Ichcau
   ran dry from 2:14 to the wipe, `icc.aura` nature, never on Viper, its partner dead at 0:30: the
   shared nature pick pins the last eligible hunter in Aspect of the Wild, whose hold blocks Viper.
   25H hunters sat under 5% mana in 7.6% of their samples, 25N 0.6%.

**Root cause, stacks kept:** 44 of 46 lapses were portal healers a zombie chased as their portal
opened: the kite hold outranks the portal walk and `AssignPortals` skipped kiters, so they entered
5-9 s late or missed the wave. iccn11 Icnlaf: open 3:19.775, ring kite 3:20.2-3:23.9, in 3:26.930,
lapse 3:30.409. The other 2 (icch24, icch27) were paladins' Divine Shield in a dream at 13 Twisted
Nightmares stacks, which removes Dream State: a life saved, left alone.

**Reader rules settled:** hunters on zombies 0/60 under ">= 50% of all chase samples", since most
samples had no hunter able to act: now scored on samples on a hunter or with a ready, unchased,
living bot hunter within 35 yd for 1 s, 85%+. Abomination half: 55 of 56 mismatches had their half's
tank holding another, 1 dead: now scored only where that tank was free (60/60). Suppressers novaed:
25H misses were mostly dead mages: now scored on suppressers first seen while their half's bot mage
lived (fails icch11 38%, icch12 17%, icch24 33%, icch2 43%, iccn26 43%).

**Suppressers on her:** damage dealers reach them at 50 yd (`ValithriaTargets.cpp:31`), 4.5 s
after spawn, a half kills them one at a time, most channel with 70-95% health; before the first
tank death still a mean 0.34-0.75 (25N) and 0.25-0.93 (25H) channelling. A plan change: the open
question.

**Fix:**

- Chain: a taunted zombie is loose once its taunt has 1.5 s left (`TauntLeft`), any victim, so the
  free hunter recasts before it fades; a cast stamps the zombie and holds its next election 1.5 s
  (`MarkVdDistractCast`, `distractedMs`).
- Portals: kiting healers claim too (`AssignPortals`); `Kiting` ends once the claimed portal stands
  open within 5 yd, or the straight walk to it stays outside the zombie's running reach with its
  speed edge counted (`EscapesToPortal`, `ClaimedOpenPortal`). Review: the walk to an open portal
  clears the forced hold of the kite leg still in flight (`IccValithriaPortalAction`); on
  `f094c7a60` 100 such walks waited a mean 2.2 s behind one.
- Nature: `IccValithriaResistSchools` wants nature only while a living hunter is off Viper at 30%+.
- Reader and tests: the three rules above.

**Next window should show:** hunters on zombies 85%+ in most pulls at both sizes, 25H hunters dry
well under 7.6%, no second shot within 1.5 s on one zombie; stacks kept with 0 lapses in most pulls
and no `vd.kite` past a reachable open claimed portal, no open-portal walk `wait` behind a kite
leg; 25N clean 7/7/9 or better.

**Shared code:** none.
