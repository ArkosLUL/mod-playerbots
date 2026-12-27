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
`--abominations`, each guide tactic scored in `--guide`, rounds 21's and 22's back-outs in
`--backouts` and over a window in `--window <report>...`), tests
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

**Compositions on `1a067e078`** (round 21's strategy; 25H with the zone buff, over two windows):

| | 25N | 25H |
|---|---|---|
| A | 10 of 10 clean, 5:03 | 20 of 20 clean |
| B | 10 of 10 clean, 5:26 | 19 of 20 clean |
| C | 10 of 10 clean, 5:27 | 20 of 20 clean |

Every pull a kill: a median 5:16 and 1 death at 25N, 5:01 and 2 deaths at 25H; pulls past 5:10, the
sixth wave, 15 of 30 and 14 of 60. Not polished: `--guide` checks fail at both sizes.

**Open failures, by cost** (fails of 30 at 25N, of 60 at 25H on `1a067e078`):

1. Healing time: a portal healer walked 20 yd to its portal and took 8.4 / 6.9 clouds in its first
   dream. Round 22.
2. Heroic zombie melee 70 deaths in 60 pulls, abomination melee 52: causes in round 22's verdict, no
   fix yet. One pull of 90 unclean (icch8, B).
3. Stacks per dream 0/11, stacks kept 0/3: heroic group pace.
4. Acid burst kicked 12/15: costs nothing, a burst hits 0.1-0.2 players a pull.

**Deaths on `1a067e078`** (30 pulls 25N / 60 pulls 25H): zombie melee 16/70, abomination melee 11/52, worm
melee 6/12, Gut Spray 2/0, Flesh Rot 2/1, Twisted Nightmares 0/1, Fireball 0/1.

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
  old worms up, portals skipped at 97%: worked on `1a067e078` (median kill 6:24 → 5:16 and 6:13 →
  5:01), changes 3 and 6 past their limits at 25H, kept until the user answers.
- Round 22, portal healers stop short of the portal, land in an arc and wait past each cloud:
  untested.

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
- Landings 90° apart (first cloud later), 4 yd past a cloud (lost when it drifts), clouds planned
  ahead and portals skipped from 90-96% (no gain): round 22's replay.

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
Burst (267). Done call: 8 of 10 met in every design at both sizes on
`1a067e078`; `--guide` fails at both.

**Open questions:** round 21's changes 3 (free tank stays put) and 6 (kites from 20 yd) passed their 25H
death limits while 59 of 60 pulls were clean: keep them or take them back? Recommended: keep both and
work on the causes.

**Watch:** paladin dreamers back at low health re-beaconing her before healing themselves; Frost
Nova `late` on heroic half-waves (the spray-cone walk loop); the trap duty dropping once a pack's
lead is within 28 yd (iccn1, icch2); a portal healer kiting at a wave swapping portals and entering
late (iccn16, 6.3 s after its portal opened).

## Round 22 (traces on `1a067e078`)

**Read:** the reports `w250-valithria-dreamwalker-25n-job13.md`, `-25h-job9.md` and
`w252-valithria-dreamwalker.md` (its build `3fdde6d96`, the same Valithria code), 90 pulls in
`--window`; the plan `plans/valithria-dreamwalker-r22-positions.md`, with its replay scripts rerun
where the code depends on them.

**Verdict on round 21** (`414f52d69` → `1a067e078`, 25N / 25H; limits in its entry): worked. All kills, median
6:24 → 5:16 and 6:13 → 5:01.

| Change | Result | Verdict |
|---|---|---|
| 1 pet heals | 100% / 100% finished | held |
| 2 pillars | sprays on others 1.9 / 1.6, off their place 14% / 12% | held |
| 3 free tank | abomination deaths in 30 kills 11 / **26** (limit 12, before 4 / 20) | past its limit at 25H |
| 4b, 5 walks | melee 261 / 256, ranged 119 / 119 yd a minute | held |
| 4b, 5, 7 adds | on her 67 / 52 s, 0 failed; skeletons 11% / 11%; archmages 12.6 / 12.0 s | held |
| 6 runs, kites | burst hits 0.1 / 0.2; zombie deaths 16 / **35** (limit 28, before 18 / 23) | past its limit at 25H |
| 8 skip | full within 30 s: 13 of 13 / 22 of 22 | held |

Neither was taken back: they are the user's (429), and 25H went from 25 clean of 30 to 59 of 60. The
old kite start could save 5 of 70 zombie victims at most.

**Picked:** healing sets the kill in steps of one wave, and 15 of 30 normal pulls needed a sixth. A portal
healer lost 2.9 s of each 26.3 s window to its walk: it walked onto the portal, which opens from 8 yd,
and all four landed in a heap and shared the near portals. `icc valithria dream`'s "97 s lost" costs
nothing: no cast in Dream State reaches her.

**Changes** (`Jobs/`; one path at every size and difficulty):

1. **Stop short.** `PortalStand` ends the walk 5.5 yd from the claim, parked within 6, again from 7.
   The void test takes that point; `claimSpot` stays on the portal.
2. **Arc.** `AssignLandings` hands out places 45° apart, 20 yd from her, once a dream, 0.3 s before the
   first bot's descent (a scan plus a tick), so that nobody starts straight down first; every order is tried (up to 6
   dreamers), as swapping pairs was up to 0.4 s worse. `LandingInReach` cuts a flight to the time
   left less 0.3 s. A dreamer low on Twisted Nightmares sends all straight down.
3. **Far side.** Uncapped dreamers aim 3 yd past the shared cloud toward `nextCloud`, kept while free;
   the first pick is from the portal healers' middle. `NoteBursts` takes the shared cloud within 10
   yd, but not for a bot that was refreshing or capped: that one flies to a cloud of its own.
   The shared cloud moves on after 1.3 s, and in 13 of 318 moves of 6 pulls the old one burst just after:
   if that one is nearer, it takes the burst, or the next cloud would be skipped for 5 s.

**Walks:** each new order replaces a longer one; nobody walks who stood before.

**Must move** (30 pulls a size, `--window`; medians are true ones):

| Change | Figure | Now 25N / 25H | Aim | Out at |
|---|---|---|---|---|
| 1 | yards a portal walk | 20.1 / 19.8 | 6-7 | over 13 |
| 1 | entries over 3 s after the opening | 0 / 0.1% | same | over 1% |
| 2 | dreams ended over 3.5 yd up | 0 / 0.1% | same | over 1% |
| 2 | portal healer deaths | 1 / 8 | same | over 4 / 12 |
| 3 | clouds in a healer's first dream | 8.4 / 6.9 | 9.0 / 7.3 | under 8.3 / 6.8 |
| 3 | `stacks kept` failed | 0 / 1.5 | same | over 3 |
| all | pulls past 5:10 | 15 / 7 | 3 / 1-2 | over 10 / 7 |
| all | median kill | 5:16 / 5:01 | 4:58 / 4:53 | over today's |
| all | clean | 30 / 29.5 | same | under 29 at 25H |

`vd.dream` must read `arc` in most dreams' last 3.5 s, `descend` only with a dreamer low.

**Claims found wrong:** the replay split the portals the cheapest way, the code claims greedily by guid:
6.8 / 7.1 yd a walk instead of 5.7 / 5.9, 0.15 s of the 1.9 s saved, so the aim is 6-7 yd. A
portal opens from 8.0 yd, not 7.5 (`INTERACTION_DISTANCE` is 5.5). `acid burst kicked` failing in 27 of
90 was not named.

**Reader:** round 22's rows in `--backouts` and `--window`, with limits per difficulty; `arc`;
`WALK_JOBS` for `icc valithria dream`.

**To navprobe:** nothing, all inside the probed 30 yd disc. **Shared code:** none. **Question:** in State.
