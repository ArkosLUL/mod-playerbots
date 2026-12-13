# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, `--nightmares`, the last two each tank's death
against the raid healer and each Twisted Nightmares death against its healing, with its cause;
portal healers by stack band in `--stacks`; healers in `--mana`,
suppressers and their half's damage dealers' meets in `--suppressers`, abomination kills against
their tanks in `--abominations`, add lives and their killers' age, targeting and adds ahead in
`--lives`, Gut Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`, Vigor
gains per bot dream in `--vigor`, each stack lapse against the dream before it in `--lapses`, Nitro
Boosts uses and zombie kills against spent boots in `--nitro`, each half-wave's Frost Nova post and
miss in `--novas`, each guide tactic scored in `--guide`), tests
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
next entry takes 26.5 s (p90 28.1), the next dream's first cloud 3.4 s (p90 5.9). Suppressers
(−10% healing on her each) stall her while they channel; three spawn at each of two doors about
82 yd out, reach their spot 21 yd from her in about 10 s, and channel about 9.5 s after first
sight; Suppression can't be kicked and they are stun-immune, but roots and snares hold. Zombies
follow threat and one-shot a caster in reach; heroic ones run 8 yd/s (normal 5) against a player's
7, so there the kite holds only while a snare or Nitro Boosts does. Distracting Shot's taunt holds
a zombie 6 s against an 8 s cooldown. Each dead abomination leaves 8 worms at 25, each biting a
random player. On heroic, every Vigor stack is a Twisted Nightmares stack (71941 and 71940 move
together), 200 nature a stack a second, so kept stacks keep growing its damage: from about 35
stacks 4 s of it tops a 28k healer, every dreamer reads low, and outside the dream portal healers
aim 14% of their casts at her at 30-39 stacks and 4% at 40+ (56-58% under 20, 46% at 20-29). In a
dream only fellow dreamers can heal them. Once a tank dies, the loose abominations, worms and
zombies cascade through the raid.

**Compositions on `347e9b710`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 10 clean, 10 kills | no kill, peak median 75%, best 80% |
| B | 9 clean, 10 kills | no kill, peak median 70%, best 75% |
| C | 10 clean, 10 kills | no kill, peak median 70%, best 80% |

25N: 30 kills, a median 6:17 and 1 death, passing the 8-of-10 rule; clean A 9→8→10→10→10, B
8→8→9→8→9, C 8→10→10→8→10 over the last five windows. 25H: a median 6:30 and 31 deaths. Not
polished: `--guide` checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `347e9b710` (25N/25H), `--guide`:**

1. Suppressers on her 4/14 (25N A 2, B 1, C 1; 25H A 7, B 4, C 3): **stuck** (picked r12, r13,
   r15); question 1.
2. Dreamers alive (heroic only) 12 (A 5, B 4, C 3): 18 bot Twisted Nightmares deaths before the
   first tank death, 38 in all; question 2.
3. Stacks kept 0/8 (25H A 2, B 3, C 3; 10 lapses) and stacks per dream 0/4 (B 2, C 2).
4. Suppressers slowed 0/5 (A 1, B 3, C 1), novaed 0/4 (A 1, B 1, C 2); hunters on zombies 0/1
   (icch24 84%). Everything else passes 30/30 at both sizes; nitro close 1 of 1 tested at 25N.

**Deaths across the 60 (25N/25H):** zombie melee 366 (16/350, 25H 11.7 a pull), abomination melee
279 (5/274, 9.1), worm melee 163 (21/142), Gut Spray 43 (2/41), Twisted Nightmares 38 (25H), Flesh
Rot 19 (3/16), Frostbolt Volley 22, archmage melee 15, Lay Waste 14, Acid Burst 9 (1/8), skeleton
melee 6, Column of Frost 3. 25H portal healers: first death a median 3:43 (first tank 5:23); 46
before the first tank death: Twisted Nightmares 17, zombie melee 17, abomination melee 8, worm 2.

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
  (stacks kept 7 → 22 of 30, lapses 53 → 10, stacks per dream 15 → 26); suppressers partial (25H on
  her 10 → 16 of 30; ranged target them from 78-85 yd but hit them only about 45 yd out); Twisted
  Nightmares deaths 20 → 38 from the kept stacks, healing per stack band unchanged.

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
zombie pick (answered yes). Done call: not done; 25N meets the 8-of-10 rule on `347e9b710`
(10/9/10), with `--guide` failing in 4 pulls; 25H never killed.

**Open questions** (round 16, both open):

1. Waive the stuck rule for `suppressers on her`, in decision 177's form (rounds go on while each
   round's fix holds for its own cause, and stop once one fails)? Recommended: yes.
2. Hold heroic stacks near a ceiling instead of letting them grow? Recommended: (b), a ceiling of
   25. Both stated in full in Round 16.

**Watch:** while stuck, no Valithria change ships; the next window's pulls re-measure this build's
strategy. `--stacks` (time at 30+ stacks, deaths per 1000 s, casts on her by band) and the
`--nightmares` causes judge question 2 and the drafted heal fixes; paladin dreamers back at low
health re-beaconing her before healing themselves; Frost Nova `late` on heroic half-waves (the
spray-cone walk loop).

## Round 16 (traces on `347e9b710`)

**Read:** window reports `w151-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`; the 30 heroic traces through `--nightmares`, `--lapses` and `--suppressers`, and
by scripts against the 30 heroic traces on `852104884`: portal-healer time, Twisted Nightmares
damage, healing and deaths by stack band in and out of the dream (now `--stacks`), each Twisted
Nightmares death's last 5 s and 10 s (damage by source, `vd.kite`, `vd.lowheal`, casts, other
healers' picks; now its `--nightmares` cause), portal-healer deaths before the first tank death,
and ranged targets, positions and `move` rows over three suppresser half-waves of icch25
(`631_255`).

**Deaths by mechanic** (25N/25H): zombie melee 16/350, abomination melee 5/274, worm melee 21/142,
Gut Spray 2/41, Twisted Nightmares 0/38, Frostbolt Volley 0/22, Flesh Rot 3/16, archmage melee
0/15, Lay Waste 0/14, Acid Burst 1/8, skeleton melee 0/6, Column of Frost 0/3. 25N killed all 30
(iccn2 B the one unclean, 6 deaths); 25H wiped all 30 at 29-33 deaths.

**Stop rules:** not polished. `suppressers on her` was picked in rounds 12, 13 and 15 and still
fails 25H 14, 25N 4: **stuck**, so no strategy change (question 1). The reader gains the two views
below, which judge question 2 and the drafted fixes.

**Verdict on round 15, per composition** (25H passes of 10, `852104884` → `347e9b710`):

- Carry gate: stacks kept A 1 → 8, B 3 → 7, C 3 → 7; stacks per dream A 3 → 10, B 8 → 8, C 4 → 8.
  Of the 10 lapses left, 8 fell 0.4-8.5 s into the next dream, 6 of them after a last cloud 13 s or
  more in (the next first cloud late), 2 after one at 10.8 and 11.6 s; 2 fell outside it.
- Ranged on suppressers: on her A 4 → 3, B 1 → 6, C 5 → 7 (25N A 9 → 8, B 9 → 9, C 7 → 9). Ranged
  target their half's suppressers from first sight 78-85 yd out but stand 20-35 yd from her, and
  their `reach spell` walks move them under 1 yd (icch25 1:10-1:14), so they hit them only about
  45 yd out: channelled 86% → 88%, at 83% → 79% health; first meet about 11.5 s on both.
- Dreamers alive A 7 → 5, B 7 → 6, C 8 → 7; Twisted Nightmares deaths 20 → 38 (A 12, B 15, C 11),
  before the first tank death 10 → 18. Not the instant-heal flight: per stack band, in-dream healing
  kept pace with the DoT as before (30-39 stacks 0.98 of its damage on both builds, 40+ 0.90 →
  0.92). The kept stacks are the cause: portal-duty seconds at 30+ stacks 3,585 → 7,366 over the 30
  pulls, at 40+ 63 → 1,912; deaths at 30+ 11 → 29, at a median 36.5 stacks (about 30).
- Descent: deaths within 5 s of leaving the dream 4 → 7, at a median 42 stacks.
- 25N clean 10/8/8 → 10/9/10 (decision 30 holds).

**Twisted Nightmares, not picked** (stuck). By `--nightmares` cause, `852104884` → `347e9b710`: hit
(other damage 40%+ of the last 5 s, mostly worms and zombies) 7 → 8, dream 3 → 8, exit 4 → 7, kite
1 → 8, out 5 → 7. Per 1000 portal-duty seconds outside the dream: 0.2 under 20 stacks, 1.5 at 20-29,
3.8 at 30-39, 8.6 at 40+; inside 0, 0, 0.9, 5.8.

- In the dream and at the exit: in 14 of the 15 the dying bot's own `vd.lowheal` sat on `fly` or
  `descent` (instants only) for 2-10 s of its last 10 s, at a median 43 stacks (8.7k a second at
  40+). `GetVdDreamHeal` (`ValithriaHealers.cpp:471-478`) gives `Fly` to any low dreamer until the
  healer's Vigor carries, however close to death it is. icch7 Ichhab, 48 stacks, died 12.9 s in
  after 10 s of `fly` picks, 63.9k from other portal healers against 101.3k.
- Kiting: `GetVdHealTarget` (`ValithriaHealers.cpp:441-445`) returns none while the bot kites, so a
  kiting portal healer heals nobody, itself included: icch4 Ichead, 51 stacks, kited its last 10 s
  and died to 61k of it in 5 s.
- From 30 stacks, outside the dream, the low-dreamer line (50% or 4 s of the DoT) holds every portal
  healer: 72-82% of their time on `vd.lowheal out`, 14% of their casts on her at 30-39, 4% at 40+.
  Weighted by Vigor's healing at each band's midpoint, their casts on her peak at 20-29 stacks and
  fall about 55% at 30-39 and over 80% at 40+.

**Drafted, not built** (for the waiver):

- `GetVdDreamHeal`: a low dreamer under 2 s of its DoT or 25% health takes `Heal` (a cast that stops
  the flight) even before the healer's Vigor carries: a death drops every stack anyway.
- `GetVdHealTarget`: a kiting bot healer under Twisted Nightmares casts instants on itself
  (`CastHeals` within 0 ms), the kite unchanged.
- Suppressers: find why `reach spell` walks stop short of a target 45-55 yd away before any ranged
  walk-out (a plan change if it needs new positions).

**Questions:**

Answered: question 1 plan decision 193 (yes), question 2 plan decision 194 (option b plus the heal
fixes).

1. Waive the stuck rule for `suppressers on her`, in decision 177's form? Rounds 12 (melee from 80
   yd), 13 (Frost Nova) and 15 (ranged from 80 yd) each held for their own cause (25H passes 8 on
   `f12edcb70`, then 12, 10 and 16 on `347e9b710`), yet it fails in 14 of 30 25H pulls. While
   stuck, no Valithria change ships, the Twisted Nightmares fixes above included. Recommended: yes.
2. Heroic stack ceiling (changes how decision 157 reads, "not by gathering fewer clouds"). Keeping
   every stack doubled portal-healer time at 30+ stacks, where they mostly heal each other and die 3
   times as often as at 20-29 (9 times at 40+). (a) Keep stacks growing and build only the drafted
   heal fixes;
   (b) a heroic dreamer at 25+ stacks keeps clear of the group's bursts and takes one cloud a dream,
   13 s or more in, so its stacks carry, never drop, and grow by about one a wave; (c) skip a wave
   at the ceiling and let the stacks drop (the old 25-stack skip). Recommended: (b), with the heal
   fixes, judged by `--stacks`.

**Reader:** `--nightmares` names each death's cause (`hit`, `dream`, `exit`, `kite`, `out`) and
counts them; `--stacks` bands portal-duty bots' live time, the DoT against healing taken, deaths and
out-of-dream casts on her by stacks. Tests for both.

**Next window should show:** the same strategy as `347e9b710`; `--stacks` and the causes as above
within a window's noise.

**Shared code:** none.
