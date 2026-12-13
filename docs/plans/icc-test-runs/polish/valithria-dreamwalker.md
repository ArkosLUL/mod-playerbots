# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, `--nightmares`, the last two each tank's death
against the raid healer and each Twisted Nightmares death against its healing; healers in `--mana`,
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
and 6 at 25H (5 in half the 25H pulls on `852104884`). A dreamer's stacks survive only from a
cloud 13 s or more into its dream: exit to the next entry takes 26.5 s (p90 28.1), the next
dream's first cloud 3.4 s (p90 5.9). Suppressers
(−10% healing on her each) stall her while they channel; three spawn at each of two doors about
82 yd out, reach their spot 21 yd from her in about 10 s, and channel about 9.5 s after first
sight; Suppression can't be kicked and they are stun-immune, but roots and snares hold. Zombies
follow threat and one-shot a caster in reach; heroic ones run 8 yd/s (normal 5) against a player's
7, so there the kite holds only while a snare or Nitro Boosts does. Distracting Shot's taunt holds
a zombie 6 s against an 8 s cooldown. Each dead abomination leaves 8 worms at 25, each biting a
random player. On heroic, portal healers carry Twisted Nightmares, 200 nature a stack a second,
between waves: at 30 stacks every dreamer reads low (4 s of it tops a healer's pool), and in a
dream only fellow dreamers can heal them. Once a tank dies, the loose abominations, worms and
zombies cascade through the raid.

**Compositions on `852104884`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 10 clean, 10 kills | no kill, peak median 75%, best 80% |
| B | 8 clean, 8 kills | no kill, peak median 70%, best 80% |
| C | 8 clean, 8 kills | no kill, peak median 70%, best 80% |

25N: a median 6:21 and 2 deaths, passing the 8-of-10 rule; clean A 7→9→8→10→10, B 7→8→8→9→8, C
9→8→10→10→8 over the last five windows; its 4 wipes (85-95%) are cascades after a tank death. 25H:
a median 6:41 and 32 deaths. Not polished: `--guide` checks still fail at both sizes.

**Mechanics missed, by pulls of 30 on `852104884` (25N/25H), `--guide`:**

1. Suppressers on her 5/20 (25N A 1, B 1, C 3; 25H A 6, B 9, C 5): round 15 builds decision 158.
2. Stacks kept 1/23 (25H A 9, B 7, C 7) and stacks per dream 0/15 (25H A 7, B 2, C 6): round 14's
   dream heal stopped the flight from a dream's start; round 15's carry gate.
3. Dreamers alive (heroic only) 8 (A 3, B 3, C 2): 10 bot Twisted Nightmares deaths before the
   first tank death, 3 in the dream; round 15 heals through the descent.
4. Suppressers novaed 1/3, slowed 0/2; hunters on zombies 0/1 (icch1 84%); raid healer reach 1/0
   (iccn24 85%); skeleton life 1/0 (iccn25 26.3 s); nitro close passes 6 of 6 tested at 25N, 30/30
   at 25H. Everything else passes 30/30 at both sizes.

**Deaths across the 60 (25N/25H):** zombie melee 382 (31/351, 25H 11.7 a pull), abomination melee
317 (47/270, 9.0), worm melee 200 (49/151), Gut Spray 80 (17/63), Flesh Rot 25 (5/20), Lay Waste 25
(5/20), Twisted Nightmares 20 (25H), Frostbolt Volley 20, archmage melee 15, skeleton melee 10,
Fireball 7, Acid Burst 7. 25H portal healers: first death a median 4:08; 56 before the first tank
death, zombie melee 29 (mostly kiting), Twisted Nightmares 10, abomination melee 7, Gut Spray 6.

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
  sooner; hunter fails 4/8 → 0/0); suppressers on her still fail at 25H (18-20 of 30 through
  `852104884`).
- Round 13, Frost Nova posts past hazards, walk clears a stale move, cast waits out the global
  cooldown with Evocation held, class Frost Nova held for bot mages: worked on `5d8570dba` (25H
  novaed 21 → 28 of 30, half-waves reached 171/232 → 222/255; on `852104884` 255/289).
- Round 14, dreamer heals (decision 157): worked on deaths on `852104884` (Twisted Nightmares deaths
  101 → 20, in the dream 62 → 3; dreamers alive 3 → 22 of 30; first portal-healer death 3:19 →
  4:08; 25H peak 70/65/65 → 75/70/70%), but stopping the flight from a dream's start cut its last
  cloud: stack lapses 3 → 23 of 30 pulls, stacks per dream fails 0 → 15.
- Round 15, the carry gate (instants only until Vigor outlasts the dream by 33 s), heals through the
  descent, ranged on own-half suppressers from 80 yd (decision 158), reader `--lapses`: unread.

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
round 15 since suppressers still channelled); heroic portal healers survive Twisted Nightmares with
their stacks: the raid healer and any free healer heal a portal healer first as it leaves the
dream, dreamers heal each other before her when one runs low, and stacks still never drop (157);
round 10's results read before a fourth zombie pick (answered yes).

**Open questions:** none.

**Watch:** stacks kept at 25H (0 lapses wanted; `--lapses` names each lapse's dream before) and
stacks per dream back to 6; dreamers alive (22 of 30) and Twisted Nightmares deaths (20, 3 in the
dream) with fewer casts early in a dream; suppressers on her, picked rounds 12, 13 and 15: still
failing next window makes it stuck unless the user waives it; ranged deaths away from her, now
walking toward the doors; 25N clean 10/8/8 must hold (decision 30); paladin dreamers back at low
health re-beaconing her before healing themselves (3 of 17 out-of-dream Twisted Nightmares deaths);
Frost Nova `late` 21 of 289 heroic half-waves (the spray-cone walk loop).

## Round 15 (traces on `852104884`)

**Read:** window reports `w150-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`, `--nightmares`, `--suppressers` and `--novas`; the 30 heroic traces by scripts
over each stack lapse (Vigor `aura` stacks, Dream State windows, `vd.lowheal` spans,
`dream_gains`), each portal-healer death (last hit, duty, `vd.kite`), exit-to-entry gaps and first
clouds, in-dream heal casts and healing by spell, health over each descent, and the last seconds of
the out-of-dream Twisted Nightmares deaths (snapshots, `heal`, `cast`).

**Deaths by mechanic** (25N/25H): zombie melee 31/351, abomination melee 47/270, worm melee 49/151,
Gut Spray 17/63, Flesh Rot 5/20, Lay Waste 5/20, Twisted Nightmares 0/20, Frostbolt Volley 4/16,
archmage melee 4/11, skeleton melee 1/9, Fireball 2/5, Acid Burst 3/4. 25N wiped in iccn5, iccn8
(B), iccn24, iccn30 (C) at 85-95%: cascades after a tank death; the early portal-healer deaths
there were worms.

**Verdict on round 14, per composition:** dreamer heals worked on deaths: dreamers alive 25H A 7, B
7, C 8 of 10 (3 of 30 on `5d8570dba`); Twisted Nightmares deaths 101 → 20 (A 8, B 6, C 6), in the
dream 62 → 3; the first portal-healer death 3:19 → 4:08; 25H peak 70/65/65 → 75/70/70%. It
regressed the stacks in all three: stacks kept passing 27 → 7 of 30 (A 1, B 3, C 3), 53 lapses;
stacks per dream 30 → 15 (A 3, B 8, C 4). 25N clean 10/9/10 → 10/8/8, its wipes not the dream heal
(flight-stopping heal time p90 0 s at 25N).

**Picks:** stacks kept and per dream (24 and 15 pulls); suppressers on her (25 pulls), under plan
decision 158; dreamers alive (8 pulls), through the descent.

**Root cause, stacks:** of 53 heroic lapses, 40 fell in Dream State (a median 2.2 s after entry,
at most 9.4) and 13 outside; 43 followed a dream whose last cloud came under 13 s in, 41 a dream
with 5 s or more of `vd.lowheal` `dream` or `hold`. `IccValithriaDreamHealAction` stopped the
flight for a low dreamer from a dream's first second, and from about 30 stacks every dreamer reads
low, so a healer gathered 1-3 clouds and healed: icch2 Ichcba's dream at 4:54.3 got its one cloud
at 3.3 s then 14.1 s of heals, and its 34 stacks lapsed at 5:37.6, two seconds before the next
portal opened; Ichcae entered at 4:54.2 with 7 s of Vigor, healed 12.2 s, got its first cloud 16.1 s
in and lapsed at 5:01.4. Vigor (40 s) carries to the next dream's first cloud only from a cloud
13 s or more into a dream: 33 s past the dream's end (gap p90 28.1 + first cloud 5). Casts gave 14%
of in-dream effective healing; Rejuvenation 16%, Wild Growth 13%, Renew 12%, Riptide 10%.

**Root cause, suppressers on her:** melee alone met them a median 12-13 s after first sample, 22 yd
from her, and 38-45 of 42-48 channelled a pull, at 77-88% health (icch2 40 of 42 at 88%). Mean
channelling to the first tank death 0.50-0.81 in the 20 failing 25H pulls. Decision 158's trigger
holds.

**Root cause, descent:** `GetVdDreamHeal` returned none in the last 3.5 s, so a dreamer without a
heal over time landed untended: icch27 Icidba (paladin, 31 stacks) Holy Lighted itself to 100% at
5:11.5, lost about 24% a second through the descent to 29% at 5:15.2, cast Hand of Freedom and
died at 5:16.3; icch9 Ichjba fell 74% → 21% in it, re-beaconed her at 6:04.1 and died at 6:05.7.
The median descent loss is 0 (HoTs), 2 of 192 heroic dreams at 25-34 stacks left under 30%.

**Not fixed:** paladin dreamers back at low health re-beacon her first (Ichdba, Icigba, Ichjba):
the beacon node (ACTION_RAID + 10) outranks the dreamer heal (+3), but her beacon transfers that
paladin's dreamer heals; a watch item. Portal healers to zombie melee (29 before the first tank
death, mostly kiting): heroic zombie speed, no guide check failing. Frost Nova `late` 21 of 289
heroic half-waves.

**Fix:**

- `GetVdDreamHeal`: `fly` (instants only, flight kept) until the healer's Vigor outlasts Dream State
  by 33 s (`VigorCarries`, `VIGOR_CARRY_MS`), then `dream` as before, `hold` only once carrying; in
  the last 3.5 s `descent`: instants until the landing point, then any heal ending before Dream
  State does (review: 199 of 772 heroic descents on `852104884` began standing still at a median
  23 yd up, where a cast would hold the bot aloft past Dream State into a fall).
- `ResolveTarget`: own-half suppressers within 80 yd for every damage dealer (decision 158).
- Reader: `--lapses`; `--suppressers` meets and `picks` count ranged; `vd.lowheal` `fly` and
  `descent` documented. Tests for each.

**Next window should show:** 25H stacks kept 0 lapses in most pulls, few `--lapses` rows with a last
cloud under 13 s; stacks per dream 6 in most 25H pulls; `vd.lowheal fly` early in heroic dreams,
`dream` after a late cloud, `descent` in the last 3.5 s; dreamers alive at least 22 of 30 and
Twisted Nightmares deaths near 20; suppressers on her passing in most 25H pulls, met by ranged 50-80
yd out and sooner than 12-13 s; no rise in ranged deaths away from her; 25N clean 8+ in each design.

**Shared code:** none.
