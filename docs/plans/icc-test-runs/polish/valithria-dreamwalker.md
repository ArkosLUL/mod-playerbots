# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers and their half's melee meets in `--suppressers`,
abomination kills against their tanks in `--abominations`, add lives and their killers' age,
targeting and adds ahead in `--lives`, Gut Spray bystanders in `--spray`, damage dealers' live time
per pick in `--adds`, Vigor gains per bot dream in `--vigor`, Nitro Boosts uses and zombie kills
against spent boots in `--nitro`, each guide tactic scored in `--guide`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack for 40 s, one stack
per cloud a dreamer bursts, so the clouds a dream collects set her pace. Normal has 14 clouds back
10 s after a burst, heroic 9 back after 25 s: a full bot dream collects a pull median of 8 at 25N
and 6 at 25H on `f094c7a60` and `f6aff54e5` alike. Suppressers (−10% healing on her each) stall
her while they channel; they spawn about 82 yd out, reach their spot 21 yd from her in about 10 s,
and channel about 9.5 s after first sight. Zombies follow threat and one-shot a caster in reach;
heroic ones run 8 yd/s (normal 5) against a player's 7, so there the kite holds only while a snare
or Nitro Boosts does. Distracting Shot's taunt holds a zombie 6 s against an 8 s cooldown; then
threat returns it to the top damage dealer. Each dead abomination leaves 8 worms at 25, each biting
a random player. On heroic, portal healers carry Twisted Nightmares stacks between waves, and inside
a dream the DoT matches all the healing they get. Once a tank dies, the loose abominations, worms
and zombies cascade through the raid.

**Compositions on `f6aff54e5`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 9 clean, 10 kills | no kill, peak median 65%, best 75% |
| B | 8 clean, 9 kills | no kill, peak median 65%, best 70% |
| C | 8 clean, 9 kills | no kill, peak median 60%, best 75% |

25N: a median 6:19 and 3 deaths (6:32 and 3 on `f094c7a60`), passing the 8-of-10 rule. 25H: a
median 6:12 and 32 deaths.

**Mechanics missed, by pulls of 30 on `f6aff54e5` (25N/25H), `--guide` at this round's rules:**

1. Suppressers on her 20/30: own-half melee meet them a median 13-14 s after first sight, 22 yd
   from her, so 92% channel, at a median 82%/89% health.
2. Stacks kept 2/12: chased portal healers flapping between kite and portal walk, entering late or
   missing the wave; 2 paladins' Divine Shields cut a dream.
3. Hunters on zombies 4/8: the bot hunter in reach was channelling Volley or on its global cooldown,
   which `CanCastSpell` refuses, so the election skipped it.
4. Suppressers slowed 1/5 and novaed 1/5: snares go to zombies first and comps without a prot
   paladin carry no Avenger's Shield; stacks per dream 0/4 (25H pull medians 5 in 4 pulls, 1 on
   `f094c7a60`). Everything else passes 30/30 at both sizes; nitro close and pet beacon after this
   round's reader fixes.

**Deaths across the 60 (25N/25H):** zombie melee 368 (33/335, 25H 11.2 a pull), abomination melee
230 (13/217, 25H 7.2), worm melee 223 (59/164, the top 25N killer at 2.0), Twisted Nightmares 90
(25H), Gut Spray 60 (5/55), Flesh Rot 31 (5/26), Lay Waste 18, Acid Burst 14, Frostbolt Volley 13
(25H), archmage melee 13, skeleton melee 11 (25H).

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
- Round 11, hunters chain Distracting Shot and hold a shot in flight; chased portal healers take an
  open portal they can reach; nature resist only while a hunter can Viper: worked on `f6aff54e5` for
  hunters (no double shot, 25H hunters dry 7.6% → 0.06%, fails 11/21 → 4/8) and for stacks kept at
  25N (17 → 2 fails), partly at 25H (18 → 12); 25N clean 7/7/9 → 9/8/8, kills 27 → 28.
- Round 12, own-half melee meet suppressers from 80 yd (decision 144); Distracting Shot's election
  ignores the global cooldown and a channel, the cast drops the channel; a portal walk once begun
  holds at half the clearance pad, and a chased healer swaps to a reachable open portal; reader
  meets, nitro 14 yd, pet beacon only while the pet lives: unread.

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
(116); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or
a window shows normal loses by it (30); every mechanic polished until bots do it every pull (131);
the melee of each half take a suppresser from 80 yd of her, ranged stay on 50 (144, built round
12); round 10's results read before a fourth zombie pick (answered yes).

**Open questions:** none.

**Watch:** suppressers on her (25N passes 10/30, 25H 0/30 on `f6aff54e5`); melee on the far half
or walking out of a spray dodge while their half's suppressers walk in; stack lapses and chased
portal healers' entry delay (25H a mean 3.0 s, 9 of 28 chased waves missed, against 0.67 s
unchased); hunters on zombies (85%+ of the samples a hunter could take); suppressers slowed and
novaed in comps without a prot paladin or a living mage, a snare priority question if decision 144
leaves them walking in; 25H stacks per dream; a stuck zombie line if round 12 fails, since rounds
1, 5, 7 and 11 picked zombies; 25N clean 9/8/8 must hold (decision 30); her 25H peak (65/65/60%).

## Round 12 (traces on `f6aff54e5`)

**Read:** window reports `w147-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines`, `--vigor`, `--suppressers`, `--nitro` and scripts on the reader's functions
(`zombie_takers`, `chased_by`, `vigor`, `suppressers_snared`, `suppressers_novaed`, `nitro_uses`),
the snapshot casting column of hunters during misses, `vd.kite`, `vd.void` and `vd.portalclaim`
notes around each wave; round 11's traces on `f094c7a60` for the trend.

**Deaths by mechanic** (25N/25H): zombie melee 33/335, abomination melee 13/217, worm melee 59/164,
Twisted Nightmares 0/90, Gut Spray 5/55, Flesh Rot 5/26, Lay Waste 8/10, Acid Burst 1/13,
Frostbolt Volley 0/13, archmage melee 5/8, skeleton melee 0/11.

**Verdict on round 11, per composition:** hunters worked in A, B and C at both sizes: shots within
1.5 s of the other hunter's on one zombie 137/75 → 0/0, 25H hunters under 5% mana 7.6% → 0.06%,
fails 4/5/2 → 1/0/3 (25N) and 8/7/6 → 2/3/3 (25H), the rest the Volley channels below. Stacks kept
worked at 25N (fails 5/7/5 → 0/1/1), partly at 25H (4/6/8 → 5/2/5): chased healers still flap.
Nature resist: no dry hunter left. 25N clean 7/7/9 → 9/8/8.

**Picks:** every mechanic missed with a root cause: suppressers on her (decision 144), stacks kept,
hunters on zombies; the reader's nitro and pet beacon rules, where a fail was the reader's.

**Root cause, stacks kept:** of 17 lapses, 8 fell outside a dream (chased healers missing the wave;
icch1 Ichbab's previous dream cut by Divine Shield) and 8 inside one, 2-3 s after an entry 4.8-7.1
s after the open (icch9 Ichjae +6.8 s). At 25H 28 healer-waves were chased, 9 missed, 5 of them
flapping. icch10 Ichkad 4:58-5:02: `vd.kite` none/ring cw and `vd.void` step toggling every ~130
ms, its walk passing 9.9-10.4 yd from a snared zombie against a reach of about 10.16 (2.5 yd pad,
`ValithriaKite.cpp:59`, `EscapesToPortal` at `:61`), 3 yd/s net progress; the kite carried it 26 yd
from its claim (4189.3, 2459.2) by the close at 5:05.958.

**Root cause, hunters on zombies:** in the 12 failing pulls, samples missed with a ready hunter
within 35 yd had it channelling Volley 534, Auto Shot 506, Steady Shot 166, idle 142.
`ReadyDistract` (`ValithriaControl.cpp:205`) asked `CanCastSpell` (`:215`), which refuses during a
channel (`PlayerbotAI.cpp:3534`) and, through `CheckCast` (`:3620`), on the global cooldown, so the
200 ms election skipped the hunter. iccn21 1:37-1:44: both hunters channelled Volley while a zombie
chased Icnvav 8 s.

**Root cause, suppressers on her:** melee met their half's suppressers a median 13.1 s (25N) and
13.8 s (25H) after first sight, 22 yd from her: the resolver's 50 yd (`ValithriaTargets.cpp:31`,
`:109`) only reaches them on their last stretch, and melee often sit on the far half's abomination
or walk out of a spray dodge (iccn1 Icnbah 2:15.3, 44 yd out). Met before channelling: 348 of 1006
(25N), 280 of 851 (25H).

**Not fixed:** suppressers slowed and novaed (6 of 60): snares go to zombies first by design, and
comps without a prot paladin (icch8 B) carry no Avenger's Shield; re-judged after decision 144.
Stacks per dream (4 at 25H): pull medians unchanged from `f094c7a60` under one reader, first
clouds up to 7.5 s in (icch19), not root-caused.

**Fix:**

- Targets: a melee damage dealer's own-half suppressers count within 80 yd of her (`ResolveTarget`).
- Distract: `ReadyDistract` checks cooldown, cost, control, range and sight itself; the election
  prefers a hunter off the global cooldown; the action waits out the global cooldown and drops a
  channel before casting (`IsVdDistractOnGcd`).
- Portals: `UpdateKites` records the escaping healers (`VdState::escaping`), whose escape test uses
  half the pad (1.25 yd); `AssignPortals` moves a chased claimant whose open portal fails it to the
  nearest unclaimed open portal that passes (`ReachesPortal`).
- Reader: `--suppressers` meets line and `suppresser_meets`; `picks` counts a melee bot's own-half
  suppressers within 80 yd; nitro close at 14 yd, since the kite fires at about 13.2 and 24 of 218
  25H uses sat at 13-14 in the nearest snapshot (4 fails at 13); pet beacon counts Holy Lights only
  while the parked pet lives, since a dead hunter writes no note to end its span. Tests for each.

**Next window should show:** suppressers on her 0.5 or less in most 25N pulls and lower at 25H,
melee meeting them well before 13 s and beyond 22 yd, most met before channelling; hunters on
zombies 85%+ in all pulls, no miss with a hunter channelling Volley in reach; stacks kept with 0
lapses in most 25H pulls, no `vd.kite` flapping beside an open claimed portal, chased entry well
under 3.0 s; 25N clean 8+ in each design.

**Shared code:** none.
