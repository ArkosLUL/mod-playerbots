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
against spent boots in `--nitro`, each Acid Burst's kick, hits and ready kickers in `--bursts`,
each half-wave's Frost Nova post and miss in `--novas`, Frost Traps, trap walks, kite slows and
each half-wave's slicked suppressers in `--traps`, where each abomination settled in
`--abominations`, each guide tactic scored in `--guide`, round 21's back-outs in `--backouts` and
over a window in `--window <report>...`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on
shortening timers (zombies' stays 30 s), so the add count ramps until it outpaces the raid. Her
healing comes almost wholly from the portal healers: Emerald Vigor gives +10% healing and 200 mana
every 3 s a stack for 40 s, one stack per cloud a dreamer bursts, so the clouds a dream collects set
her pace. Normal has 14 clouds back 10 s after a burst, heroic 9 back after 25 s: a full bot dream
collects a pull median of 8 at 25N and 6 at 25H. A dreamer's stacks survive only from a cloud 13 s
or more into its dream: exit to the next entry takes 26.5 s (p90 28.1), the next dream's first cloud
3.4 s (p90 5.9); entry to entry is about 46.5 s, past Vigor's 40 s, so keeping stacks takes two
clouds a dream at least, an early refresh and that late one. Suppressers (−10% healing on her each)
stall her while they channel; three spawn at each of two doors about 82 yd out, reach their spot 21
yd from her in about 10 s, and channel about 9.5 s after first sight; Suppression can't be kicked
and they are stun-immune, but roots and snares hold. At 25 the two doors are random of four, so a
third of waves bring six to one half. Zombies follow threat and one-shot a caster in reach; heroic
ones run 8 yd/s (normal 5) against a player's 7, so there the kite holds only while a snare or Nitro
Boosts does. At 1 health a zombie roots and casts Acid Burst for 0.75 s, which a kick ends.
Distracting Shot's taunt holds a zombie 6 s against an 8 s cooldown. Each dead abomination leaves 8
worms at 25, each biting a random player. On heroic, every Vigor stack is a Twisted Nightmares stack
(71941 and 71940 move together), 200 nature a stack a second, so kept stacks keep growing its
damage. In a dream only fellow dreamers can heal them. Heroic Nightmare Clouds hit her 8k every 3 s
each until burst (unmeasured). Once a tank dies, the loose abominations, worms and zombies cascade
through the raid. From `72e8bfe59` 25H pulls run with the 30% zone buff (decision 205): portal
healers at 30-39 stacks died to Twisted Nightmares 3 times in 9,756 s on `50b75b0cb` (0.35 per
1000 s out of the dream, 0.25 in), none reaching 40. The damage dealers deal about twice what the
adds need, so walking costs no kill time; healing sets the length, in steps of one portal wave.

**Compositions on `414f52d69`** (10 pulls each; round 20's strategy, 25H with the zone buff):

| | 25N | 25H |
|---|---|---|
| A | 9 clean, 9 kills | 9 clean, 10 kills |
| B | 9 clean, 9 kills | 7 clean, 8 kills |
| C | 9 clean, 10 kills | 9 clean, 9 kills |

25N: 28 kills, a median 6:24 and 1 death; clean A 8→10→9, B 9→10→9, C 7→10→9 over the last three
windows (8-of-10 met). 25H: 27 kills, a median 6:13 and 2 deaths; clean A 6→9→9, B 6→7→7, C
8→8→9, B one short. Not polished: `--guide` checks fail at both sizes.

**Mechanics missed, by pulls of 30 on `414f52d69` (25N/25H), `--guide`:**

1. Stacks kept 1/5 (iccn1; icch7, icch16, icch23, icch25, icch27).
2. Acid burst kicked 3/1 (iccn5, iccn24, iccn30, icch21: 64-73%).
3. Stacks per dream 0/4 (icch16, icch17, icch20, icch23, a median 5 each); dreamers alive (heroic
   only) 4 (icch4, icch5, icch14, icch26); suppressers on her 1/3 (iccn23, icch6, icch23, icch24).
4. Suppressers novaed 2/1 (iccn15, iccn22, icch1), frost trap 1/1 (iccn16, icch10).

**Mechanics missed that no guide line scored** (the video study, 30 25H pulls on the same strategy):
pet heals cut (38 of 8,048 finished), sprays on others 7 a kill, abominations 13-14 yd short of
their place, melee 308 and ranged 170 yd a minute. Round 21's build.

**Deaths across the 60 (25N/25H):** abomination melee 20/49, zombie melee 30/38, worm melee 34/36,
Flesh Rot 9/3, Gut Spray 1/11, Twisted Nightmares 0/8, archmage melee 4/2, Volley 3/2, Lay Waste 2/4,
Column of Frost 1/0, Mana Void 1/0, Acid Burst 0/1. The 2 and 3 wipes hold most of the abomination
deaths (4/18 in kills) and many zombie ones (17/21).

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
  dream 5/4 → 9/7; 25N clean 6/6/6 → 7/7/9, kills 22 → 27 of 30; 25H still no kill.
- Round 11, hunters chain Distracting Shot; chased portal healers take an open portal they can
  reach; nature resist only while a hunter can Viper: worked on `f6aff54e5` (hunter fails 11/21 →
  4/8, stacks kept 17/18 → 2/12); 25N clean 7/7/9 → 9/8/8.
- Round 12, own-half melee meet suppressers from 80 yd (decision 144); Distracting Shot past the
  global cooldown and a channel; chased healer swaps portal: worked on `f12edcb70` (suppresser kills
  1.2-1.3 s sooner; hunter fails 4/8 → 0/0).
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
- Round 17, heroic stack cap (decisions 194, 202), dire dreamer heals, kite self-heal, suppresser
  sight walk: the cap worked on `eb505e4c1` (time at 30+ stacks 7,618 → 2,902 s, at 40+ 2,013 → 0,
  Twisted Nightmares deaths 50 → 30) at a cost in stacks kept (28 → 19 of 30); the sight walk held.
- Round 18, ranged door stand (decision 201 option b), capped join, no cast started in `approach`:
  the door stand worked for its cause on `72e8bfe59` (first cast 3.2-3.3 s after first sight; 25H
  `suppressers on her` 16 → 3, the buff confounding); join and approach held.
- Round 19, stack cap 30 (decision 208) with a held carry cloud, heroic ranged on zombies first
  (207), hunters' Frost Trap duty (221), second-pack nova (222), kite slows, worms taunted off
  anyone, no warlock DoTs on loose worms, portal healers heal her only: worked on `50b75b0cb`
  (round 20's verdict).
- Round 20, bot mages and shamans kick Acid Burst (decision 267), voids live only while burning and
  the spray dodge on the spray's own cone (both 265), an uncapped dreamer's `wait` off a held cloud:
  the kick and the voids worked on `414f52d69`, `wait` in part, the 10N cone unpulled (round 21's
  verdict).
- Round 21, eight changes from the video study (decision 429): pet heals finish, abominations at the
  room pillars, a free tank stays put, spray dodge on its timer, melee's own half first, ranged in
  reach first with the door stand only before a wave, no run from a covered burst, kites from 20 yd,
  old worms up, portals skipped at 97%: untested.

**Ideas tried and rejected:**

- Round 5's and round 7's kill orders, and round 9's (never pulled): replaced by the guide round's.
- Round 8's raid healer walk to a far tank: failed on `6e62e1cd2`, replaced by the stand under her.
- The heroic 25-stack portal skip: removed in the guide round; Twisted Nightmares deaths its cost.
- Wowhead's refresh-then-gather dream flight and Nitro Boosts on every kite leg: replaced in
  round 10.
- `--nitro` yards off the last snapshot before the use (round 11 draft): the nearest stays.
- Kicks or stuns on suppressers: Suppression has no interrupt flags, and they are stun-immune.
- A forced-priority nova walk (round 13 draft): it would block a forced spray dodge.
- Every spell held while a mage stands posted (round 13 draft): it drops the mage's damage on the
  suppressers walking in.
- Round 14's flight stop for a dreamer cast from a dream's start: lapsed stacks on `852104884`;
  round 15 waits for a carrying cloud.
- Holding a paladin dreamer's Beacon of Light while a dreamer is low (round 15 draft): her beacon
  transfers its dreamer heals; left until a window shows the cost.
- Round 16's reading that ranged `reach spell` walks stop under 1 yd: those rows are repeats the
  last-move gate refused (`wait`) while the first walk ran; bots walk on.
- One cloud a dream at the stack cap (decision 194's wording): it can't carry the stacks; two, by
  decision 202.
- Hunters on the door stands (round 18 question 1): Distracting Shot would miss most of the kite
  ring; decision 221 sends them out only to lay Frost Trap.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61, kept for now), druids Innervating healers (decision 8); one raid healer, the rest on
portals (decision 10); the video guides' tactics and kill order (decision 62), heroic ranged taking
zombies before archmages in reach; a hunter pet in her, the dream clouds' Vigor stacks the main lever
(82); Nitro Boosts kept for where a run decides a death (114); the dreaming paladin's Aura Mastery
(115); each half's mage Frost Novas its suppressers (116), the idle half's mage a second pack
(222); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or
a window shows normal loses by it (30); every mechanic polished until bots do it every pull (131);
each half's damage dealers take a suppresser from 80 yd of her, melee (144) and ranged (158);
heroic portal healers survive Twisted Nightmares with their stacks, dreamers healing each other
before her and stacks never dropping (157); the stuck rule waived for `suppressers on her` while
each round's fix holds for its own cause (193); heroic capped dreamers keep clear of group bursts
and take clouds only to carry their stacks (194), two clouds a dream at the cap (202), the cap 30
(208), the capped join from 11.5 s in (223); round 21's eight changes (429), replacing 201 and 207,
melee kept near their column (4 in full), tanks on zombies (9) and hybrids healing her (10) for
later tests; hunters off the door stands but laying Frost Trap on the walk-in (221); 25H pulls with
the 30% zone buff (205); the chased bot slows its own zombie, tanks taunt worms off anyone, warlocks
keep DoTs off loose worms, portal healers heal her, not the raid (agreed round 18); decisions 144,
158, 194, 202, 223 and 208 within 30-35 stacks lane may tune (264); voids past their burn and the
10N spray dodge fixed as botched mechanics (265); bot mages and shamans in reach kick each Acid
Burst (267). Done call: not done; 25N met the 8-of-10 rule on `414f52d69` (9/9/9); 25H 9/7/9, B one
short; `--guide` fails at both.

**Open questions:** none; facts gap 4 (unburst Nightmare Clouds wear her down) stays unasked unless
25H still wipes with round 21 built.

**Watch:** paladin dreamers back at low health re-beaconing her before healing themselves; Frost
Nova `late` on heroic half-waves (the spray-cone walk loop); the trap duty dropping once a pack's
lead is within 28 yd (iccn1, icch2); heroic group pace at 4-6 clouds a dream with nobody capped
(`stacks per dream`); a portal healer kiting at a wave swapping portals and entering late (iccn16,
6.3 s after its portal opened).

## Round 21 (traces on `414f52d69`)

**Read:** window reports `w198-valithria-dreamwalker-25n-job18.md` and `-25h-job19.md`; an analyst's
pass over their 60 traces and 30 25H ones of 2026-12-20 (`631_1257` to `631_1286`), its figures
checked on single traces; every Acid Burst of 20 pulls, 10 a size, against its kicks; the video study
(`docs/plans/valithria-video-study`). The user ordered its proposals 1, 2, 3, 4b, 5, 6, 7 and 8 in
one round (429), so the failures picked are the study's.

**Deaths by mechanic:** as in State.

**Verdict on round 20** (`50b75b0cb` → `414f52d69`):

- Acid Burst kicks (267): worked; 319 of 368 and 336 of 363 bursts kicked (8% and 4% before),
  `acid burst kicked` fails 60 → 4 of 60, deaths 1/2 → 0/1. Of 49 kicks refused in 20 pulls 42 came
  after another bot's had landed.
- Voids live while burning (265): worked, no step 30 s after a void's first sample.
- `wait` (stacks): in part; 31 flights, but 13 dreams still hover 3 s or more (aim under 12), `stacks
  per dream` fails 4 (aim under 3), uncapped lapses stay (icch23, icch25).
- Aims met: 25N clean 9/9/9. Missed: 25H B 7.

**Causes and fixes** (code in `Jobs/` unless named):

- **1, pet heals.** `PlayerbotAI` cuts a heal on a full-health target, and the parked pet is always
  full. `CastHeals` (`Classes/ValithriaActions.cpp`) marks the cast with `MarkHealAhead()`.
- **2, pillars.** `tank face` turned the abomination sideways at 18 yd. `UpdatePillarTanks`
  latches a tank whose abomination is on him within 8 yd, the pillar place within 35° of outward;
  `GetVdTankStand` walks him to `PillarStand`; `PillarStep` pushes him along the wall; `tank face` is
  blocked, his reach while he waits or holds (`IsVdTankAnchored`). `WatchAbominations` reads each
  spray's time off its aura, and `Sprayed` waits 8.5 s.
- **3, free tank.** `ResolveTarget` gives him only adds within 12 yd of his 18 yd stand. Damage
  dealers now wait until the abomination stood within 8 yd of its tank, not only until it targets
  one: a taunt from 30 yd ends after 3 s, about when it arrives, and their damage would turn it.
- **4b and 5, targets.** Melee rank (other half, kind), ranged (out of reach unless a skeleton,
  kind, other half). `GetVdRangedStand` walks only while the suppresser timer on the Lich King
  controller has 10 s or less left.
- **6, runs.** `CoverBursts` runs the kick election over zombies under 15%; who has 60% health stays
  for a covered burst (the biggest hit seen is 15.2k). In the 20 pulls 6 unkicked bursts had an
  elected kicker that dodged, since the dodge outranked the kick: the kick now runs above it. Kites
  start at 20 yd and end at 22; `Chased` keeps the 45 for the nova and door walks and the Volley's
  freeing. A spray dodge rings its target only if that is in reach. Healers' reach to adds is blocked.
- **7, old worms.** `WatchWorms` times a worm on tanks; after 10 s it ranks behind suppressers.
- **8, portal skip.** `LatchPortalSkip` drops the claims as a wave opens with her at 97% or more.
- **Review.** `ChasingZombie` returned the first zombie in the list, so one 40 yd off hid one in
  melee once kites start at 20 yd: now the nearest. The healer hold blocks `reach spell` and `reach
  melee` by name, since the family also held a druid's walk to a Rebirth. A tank waits until his
  abomination is 43 yd from her, not 50: at 50 on the door line it is 34 yd from his stand, past his
  taunt, so he ran out. The reader took a hunter's reach as 37 yd, the code 32.

**Back-outs** (`--window <report>...`, pooled over 30 pulls; deaths and channelling per kill):

| Change | Figure | 25N | 25H | Taken back at |
|---|---|---|---|---|
| 1 | pet heals finished | 0.6% | 0.6% | under 80% |
| 2 | sprays on others a kill | 7.1 | 7.3 | over 5 |
| 2 | abominations settled over 8 yd from their place | 64% | 65% | over 25% |
| 3 | abomination melee deaths, 30 kills | 4 | 20 | over 12 |
| 4b / 5 | melee / ranged yd a minute | 306 / 172 | 303 / 169 | over 270 / 135 |
| 4b, 5 | `suppressers on her` failed | 1 | 3 | over 3 |
| 4b, 5 | suppresser seconds on her a kill | 106 | 101 | over 125 |
| 4b, 5, 7 | skeletons over 15 s | 8.9% | 12.5% | over 15% |
| 4b, 5 | archmage median life; median kill | 13.0 s; 6:24 | 13.4 s; 6:13 | over 15 s; 6:30 |
| 6 | burst hits a pull; zombie melee deaths, 30 kills | 2.1; 18 | 1.9; 23 | over 6; over 28 |
| 8 | skipped portals with her at 100% within 30 s | - | - | under 80% |

**Reader:** `--backouts` and `--window`; `--abominations` lists where each settled; `pet beacon` counts
heals finished; `tank stand` measures the pillar stand, `kill order` and `own half` the new ranks;
lapses after a skipped portal aside. Checked against the analyst's figures on `631_235`: equal.

**Next window should show:** each limit above held, and `vd.stand` `pillar` on both tanks, `tank
stand` passing (median 5 yd or less), `pet beacon` passing; `vd.portalskip` in some kills; the median
kill under 6:00 once pet heals land (estimate); 25N clean 8+ in each design, 25H B back to 8+. Watch a
tank fidgeting at the pillar: 32.0 and 30.8 yd are the fallback.

**Retunes** (numbers chosen here, each its change's back-out): pick range 12 yd round the tank's stand,
his wait until his abomination is 43 yd from her, dealers from 8 yd, kite 20/22 yd, stay from 60%
health (tank at the pillar 50%), 3 yd more reach for the current pick.

**To navprobe before the merge** (map 631): pillar stands (4203.65, 2516.19, 364.87) and (4203.65,
2452.59, 364.87), both probed by the study; their side steps (4209.15, 2514.89) and (4198.15, 2514.89)
west, (4209.15, 2454.09) and (4198.15, 2454.09) east, unprobed.

**Questions:** none.

**Shared code:** none.
