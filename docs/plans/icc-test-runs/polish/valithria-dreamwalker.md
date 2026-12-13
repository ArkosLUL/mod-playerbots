# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, `--nightmares`, the last two each tank's death
against the raid healer and each Twisted Nightmares death against its healing, with its cause;
portal healers by stack band in `--stacks`; healers in `--mana`, suppressers, their half's damage
dealers' meets and each suppresser pick's target switch in `--suppressers`, abomination kills
against their tanks in `--abominations`, add lives and their killers' age, targeting and adds ahead
in `--lives`, Gut Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`,
Vigor gains per bot dream in `--vigor`, each stack lapse against the dream before it in `--lapses`,
Nitro Boosts uses and zombie kills against spent boots in `--nitro`, each half-wave's Frost Nova
post and miss in `--novas`, each guide tactic scored in `--guide`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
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
but roots and snares hold. Zombies follow threat and one-shot a caster in reach; heroic ones run 8
yd/s (normal 5) against a player's 7, so there the kite holds only while a snare or Nitro Boosts
does. Distracting Shot's taunt holds a zombie 6 s against an 8 s cooldown. Each dead abomination
leaves 8 worms at 25, each biting a random player. On heroic, every Vigor stack is a Twisted
Nightmares stack (71941 and 71940 move together), 200 nature a stack a second, so kept stacks keep
growing its damage: from about 35 stacks 4 s of it tops a 28k healer, every dreamer reads low, and
outside the dream portal healers aim 14% of their casts at her at 30-39 stacks and 3% at 40+
(55-58% under 20, 49% at 20-29). In a dream only fellow dreamers can heal them. Once a tank dies,
the loose abominations, worms and zombies cascade through the raid.

**Compositions on `ab30657c7`** (10 pulls each; strategy as `347e9b710`):

| | 25N | 25H |
|---|---|---|
| A | 9 clean, 10 kills | no kill, peak median 75%, best 80% |
| B | 10 clean, 10 kills | no kill, peak median 65%, best 75% |
| C | 9 clean, 10 kills | no kill, peak median 70%, best 75% |

25N: 30 kills, a median 6:17 and 1 death, passing the 8-of-10 rule; clean A 8→10→10→10→9, B
8→9→8→9→10, C 10→10→8→10→9 over the last five windows. 25H: a median 6:37 and 31 deaths. Not
polished: `--guide` checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `ab30657c7` (25N/25H), `--guide`:**

1. Suppressers on her 1/15 (25N C 1; 25H A 5, B 6, C 4): stuck rule waived (decision 193); round
   17's sight walk; question 1.
2. Dreamers alive (heroic only) 13 (A 4, B 5, C 4): 50 bot Twisted Nightmares deaths; round 17's
   stack cap and heal fixes (decision 194).
3. Stacks per dream 0/4 (A 1, B 2, C 1); stacks kept 1/2 (iccn21; icch25, icch4).
4. Suppressers slowed 0/2 (icch20, icch23), novaed 0/1 (icch9), hunters on zombies 0/1 (icch23 30%
   of 27), dream aura 0/1 (icch23 75% of 4). Everything else passes 30/30 at both sizes.

**Deaths across the 60 (25N/25H):** zombie melee 17/349 (25H 11.6 a pull), abomination melee 1/252
(8.4), worm melee 28/151 (5.0), Twisted Nightmares 0/50, Gut Spray 1/46, Flesh Rot 2/20, archmage
melee 0/15, Frostbolt Volley 0/13, Lay Waste 0/13, skeleton melee 0/12, Acid Burst 0/8, Fireball
0/6. 25H portal healers: first death a median 4:58 (3:43 on `347e9b710`).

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
- Round 17, heroic stack cap (decision 194: refresh and carry clouds only from 25 stacks), dire
  dreamer heals, kite self-heal, suppresser sight walk: untested.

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
- One cloud a dream at the stack cap (decision 194's wording): it can't carry the stacks (entry to
  entry 46.5 s against 40 s), so the cap takes a refresh and a carry; question 2.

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
17). Done call: not done; 25N meets the 8-of-10 rule on `ab30657c7` (9/10/9), with `--guide`
failing in 2 pulls; 25H never killed.

**Open questions** (round 17, both open):

1. Ranged positions for suppressers: keep them, or have each half's ranged wait toward their doors
   between waves? Recommended: keep them one more window.
2. Two clouds a dream at the stack cap instead of decision 194's one? Recommended: yes. Both stated
   in full in Round 17.

**Watch:** the round 17 checks under Round 17's "Next window should show"; paladin dreamers back at
low health re-beaconing her before healing themselves; Frost Nova `late` on heroic half-waves (the
spray-cone walk loop).

## Round 17 (traces on `ab30657c7`)

**Read:** window reports `w152-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide` and `--suppressers`; the 30 heroic traces through `--stacks`, `--nightmares`,
`--lapses` and `--vigor`; by scripts over the 25H pulls, 246 own-half suppresser half-waves up to
the first tank death: bot positions at first sight, first casts, focus, kills and channel; each
`vd.target` suppresser pick against the bot's snapshot target and the `icc valithria target` act
verdicts; `reach spell` `move` rows of icch25.

**Deaths by mechanic** (25N/25H): zombie melee 17/349, abomination melee 1/252, worm melee 28/151,
Twisted Nightmares 0/50, Gut Spray 1/46, Flesh Rot 2/20, archmage melee 0/15, Frostbolt Volley 0/13,
Lay Waste 0/13, skeleton melee 0/12, Acid Burst 0/8, Fireball 0/6. 25N killed all 30 (iccn25 A and
iccn9 C unclean, 6 and 8 deaths); 25H wiped all 30 at 30-33 deaths.

**Verdict on round 16** (readers only, 25H passes of 10, `347e9b710` → `ab30657c7`): suppressers on
her A 3 → 5, B 6 → 4, C 7 → 6; dreamers alive A 5 → 6, B 6 → 5, C 7 → 6; stacks kept A 8 → 8, B 7
→ 10, C 7 → 10; stacks per dream A 10 → 9, B 8 → 8, C 8 → 9; 25N clean 10/9/10 → 9/10/9. Same
strategy, within a window's noise.

**Suppressers on her** (decision 193). On the 246 half-waves, own-half ranged stood a median 19 yd
from her, 80 yd from the wave at first sight; their first cast came 3.9 s after it, the suppresser
52 yd from her (melee 5.4 s); focus held (1.06 suppressers aimed at a sample, 6% split); the three
died 11.5, 14.5 and 16.7 s after sight, channelling from 9-10 s. Round 16's `reach spell` walks
"under 1 yd" are `wait` rows: repeats `IsWaitingForLastMove` refused while the first walk, half the
gap (`MovementActions.cpp:983-984`), ran. The new `--suppressers` line: of bot suppresser picks,
`icc valithria target` FAILED first on 25N ranged 130 of 2,018 and melee 249 of 1,836, 25H 137 of
1,580 and 141 of 1,699; those switched a median 3.1-5.3 s late (pull medians), the rest 0.2 s. For a
resolver pick (alive, in world, not friendly, a valid attack target) `AttackAction::Attack` has one
refusal left, sight (`AttackAction.cpp:149`), so the bot kept its old target, mostly an abomination.
Fix: `IccValithriaTargetAction::Execute` walks (`ReachCombatTo`) toward a suppresser pick out of
sight once `Attack` refused it (`GetVdHiddenSuppresser`, tanks excluded), a ranged bot stopping
once `Attack` takes it; its moves are `move` rows `by icc valithria target`. The rest of the delay
is the walk in: question 1.

**Twisted Nightmares** (decision 194). `--stacks` over the 30: portal-duty time at 30+ stacks 7,621
s, at 40+ 2,016 s; deaths per 1000 s in/out of the dream 0.6/0.8 at 20-29, 1.7/4.0 at 30-39,
11.7/11.2 at 40+; casts on her outside 55/58/49/14/3% by band. 49 portal-healer deaths to it, a
median 39 stacks: dream 16, out 11, kite 9, exit 7, hit 6. Dreams entered at 25+ stacks still took
a median 6 clouds (187 windows; 6 at 1-24, 7 at 0). Fixes:

- Cap: `StacksCapped` (heroic, Vigor 25+); `UpdateDream` leaves capped bots out of the group;
  `CappedFlight` (`ValithriaDream.cpp`) refreshes under 6 s of Vigor, else, while Vigor won't carry,
  waits 12 yd off its nearest unburst cloud from 10 s left (`approach`, the shared cloud last) and
  flies into it from 7 s left (`carry`), else holds 15 yd from her on the shared cloud's bearing, 5
  yd up (`clear`). `VdDreamStillMs` lets a capped healer cast until its refresh or approach.
- Dire: `GetVdDreamHeal` stops the flight for a cast on a Twisted Nightmares carrier under 25% or 2
  s of it before Vigor carries (`vd.lowheal dire`), ending before the descent.
- Kite: `IccValithriaKiteAction` casts instants on itself on each kite tick while it carries
  Twisted Nightmares under 50% or 4 s of it (`GetVdKiteSelfHeal`, `vd.lowheal kite`).

**Not picked:** suppressers slowed (icch20, icch23), novaed (icch9), hunters on zombies and dream
aura (icch23), stacks kept 25N (iccn21): single pulls, not root-caused this round.

**Reader:** `--suppressers` times each suppresser pick's switch, refused picks apart, and counts
sight walks (`suppresser_switches`); `--guide` scores `stack cap` (heroic dreams entered at 25+, a
median 2 clouds or fewer) and leaves those dreams out of `stacks per dream`; `vd.dream` `clear`,
`approach`, `carry`; `--lapses` counts `dire` as a heal. Tests for each.

**Questions:**

1. Ranged positions for suppressers (a plan change). After the sight walk, the delay left is the
   walk in: ranged wait about 19 yd from her and first hit a wave about 52 yd out, 3.9 s after
   sight, while channels start at 9-10 s. (a) Keep the positions and measure the sight walk first;
   (b) each half's ranged wait 30-35 yd out toward their half's doors between waves, inside the raid
   healer's 40 yd, at the cost of zombie and abomination exposure. Recommended: (a), then (b) if
   25H still fails `suppressers on her` in 10 or more pulls.
2. Decision 194 says a capped dreamer takes one cloud a dream; that can't carry the stacks (entry to
   entry 46.5 s against Vigor's 40 s), so round 17 takes two, a refresh under 6 s of Vigor and the
   carrying cloud 13 s or more in, growing about two a wave instead of six. Keep two? Recommended:
   yes.

Answered: question 1 plan decision 201 (option a, then b on 10+ fails), question 2 plan decision
202 (two clouds).

**Next window should show:** 25H `stack cap` passing (dreams entered at 25+ at a median 2 clouds),
`vd.dream` `clear`/`approach`/`carry` on capped bots, stacks kept no worse (28 of 30), `--stacks`
time at 30+ well under 7,621 s and at 40+ under 2,016 s, Twisted Nightmares deaths under 50 with
fewer `kite` and `dream` causes, `vd.lowheal` `dire` and `kite` noted, her peak no lower (median
75/65/70%); `--suppressers` refused picks switching sooner than 3-5 s with sight walks counted, 25H
`suppressers on her` above 15 of 30; 25N clean 8+ in each design (the sight walk runs there too).

**Shared code:** none.
