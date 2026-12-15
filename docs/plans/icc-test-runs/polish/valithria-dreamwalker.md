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
against spent boots in `--nitro`, each half-wave's Frost Nova post and miss in `--novas`, Frost
Traps, trap walks, kite slows and each half-wave's slicked suppressers in `--traps`, each guide
tactic scored in `--guide`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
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
Boosts does. Distracting Shot's taunt holds a zombie 6 s against an 8 s cooldown. Each dead
abomination leaves 8 worms at 25, each biting a random player. On heroic, every Vigor stack is a
Twisted Nightmares stack (71941 and 71940 move together), 200 nature a stack a second, so kept
stacks keep growing its damage. In a dream only fellow dreamers can heal them. Once a tank dies, the
loose abominations, worms and zombies cascade through the raid. From `72e8bfe59` 25H pulls run with
the 30% zone buff (decision 205): there portal healers at 30-39 stacks died to Twisted Nightmares 0
times in 2,243 s out of the dream (0.7 per 1000 s in it).

**Compositions on `72e8bfe59`** (10 pulls each; round 18's strategy, 25H with the zone buff):

| | 25N | 25H |
|---|---|---|
| A | 8 clean, 9 kills | 6 clean, 8 kills |
| B | 9 clean, 10 kills | 6 clean, 7 kills |
| C | 7 clean, 8 kills | 8 clean, 9 kills |

25N: 27 kills, a median 6:21 and 2.5 deaths; clean A 10→9→9→8, B 9→10→9→9, C 10→9→10→7 over the
last four windows (8-of-10 met on `eb505e4c1`, missed by C now). 25H: its first kills, 24, a median
6:23 and 3.5 deaths (32 on `eb505e4c1` without the buff). Not polished: `--guide` checks fail at
both sizes.

**Mechanics missed, by pulls of 30 on `72e8bfe59` (25N/25H), `--guide`:**

1. Suppressers on her 6/3 (25N A 2, B 1, C 3; 25H A 1, B 2), every one a wipe or 6+ deaths; 25H 16
   on `eb505e4c1`.
2. Stacks kept 0/7 (A 2, B 4, C 1), 10 lapses: five from clouds run out, round 19's carry cloud.
3. Dreamers alive (heroic only) 6 (B 4, A 1, C 1), one Twisted Nightmares death each.
4. Stacks per dream 0/5 (3 under round 19's reader rule), suppressers novaed 0/1 (icch15), nitro
   close 0/1 (icch20). Everything else passes 30/30. No hunter laid a Frost Trap: round 19's
   `frost trap` check would fail all 60.

**Deaths across the 60 (25N/25H):** zombie melee 39/112 (25H 3.7 a pull, 12.5 on `eb505e4c1`),
abomination melee 42/52 (1.7, 8.6), worm melee 50/51 (1.7, 4.9), Gut Spray 7/10, Flesh Rot 7/5,
Frostbolt Volley 6/5, Acid Burst 6/3, Twisted Nightmares 0/6, Lay Waste 0/5. Of 113 players worms
killed, 35 were warlocks and 9 healers.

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
  Twisted Nightmares deaths 50 → 30) at a cost in stacks kept (28 → 19 of 30); the sight walk held.
- Round 18, ranged door stand (decision 201 option b), capped join, no cast started in `approach`:
  the door stand worked for its cause on `72e8bfe59` (ranged 25 yd out at a half-wave's first
  sample, first cast 3.2-3.3 s after first sight at 59-60 yd; 25H `suppressers on her` 16 → 3, the
  buff confounding); join and approach held, the lapses left coming from clouds run out.
- Round 19, stack cap 30 (decision 208) with a held carry cloud, heroic ranged on zombies first
  (207), hunters' Frost Trap duty (221), second-pack nova (222), kite slows, worms taunted off
  anyone, no warlock DoTs on loose worms, portal healers heal her only: untested.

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
- Hunters on the door stands (round 18 question 1): Distracting Shot would miss most of the kite
  ring; decision 221 sends them out only to lay Frost Trap.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61, kept for now), druids Innervating healers (decision 8); one raid healer, the rest on
portals (decision 10); the video guides' tactics and kill order (decision 62), heroic ranged taking
zombies before archmages (207); a hunter pet in her, the dream clouds' Vigor stacks the main lever
(82); Nitro Boosts kept for where a run decides a death (114); the dreaming paladin's Aura Mastery
(115); each half's mage Frost Novas its suppressers (116), the idle half's mage a second pack
(222); no Lay on Hands on her (119); a change runs everywhere unless its mechanic is heroic-only or
a window shows normal loses by it (30); every mechanic polished until bots do it every pull (131);
each half's damage dealers take a suppresser from 80 yd of her, melee (144) and ranged (158);
heroic portal healers survive Twisted Nightmares with their stacks, dreamers healing each other
before her and stacks never dropping (157); the stuck rule waived for `suppressers on her` while
each round's fix holds for its own cause (193); heroic capped dreamers keep clear of group bursts
and take clouds only to carry their stacks (194), two clouds a dream at the cap (202), the cap 30
(208, built round 19), the capped join from 11.5 s in (223); each half's ranged but hunters wait
30-35 yd out toward their doors between waves (201 option b); hunters off the door stands but
laying Frost Trap on the walk-in, placement and timing measured on both jobs (221); 25H pulls with
the 30% zone buff (205); the chased bot slows its own zombie, tanks taunt worms off anyone,
warlocks keep DoTs off loose worms, portal healers heal her, not the raid (agreed round 18). Done
call: not done; 25N met the 8-of-10 rule on `eb505e4c1` (9/9/10), missed it on `72e8bfe59` (C 7);
25H 6/6/8.

**Open questions:** none.

**Watch:** 25N deaths before the first tank death (about 95 on `72e8bfe59` against about 50,
worms leading, bots on door stands only 16 of them); `hunters on zombies` with hunters walking out
to trap; paladin dreamers back at low health re-beaconing her before healing themselves; Frost Nova
`late` on heroic half-waves (the spray-cone walk loop).

## Round 19 (traces on `72e8bfe59`)

**Read:** window reports `w154-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60
traces through `--guide`, `--suppressers`, `--stacks`, `--lapses` and `--vigor`, window 153's
(`eb505e4c1`) to compare; by scripts over all 60, deaths by place and role, Frost Trap casts and
slicks, hunters' yards from her, clouds and refreshes per dream around each lapse, and worm kills
by class.

**Deaths by mechanic** (25N/25H): as in State. 25N wipes iccn19 (A), iccn12 and iccn30 (C), 32-33
deaths each; 25H wipes icch1 and icch16 (A), icch2, icch5 and icch8 (B), icch24 (C), 30-32 each.

**Verdict on round 18** (`eb505e4c1` → `72e8bfe59`):

- Door stand (decision 201 b): held for its cause. Ranged at a half-wave's first sample a median
  25 yd from her (17/20), first cast 3.2-3.3 s after first sight (4.2/4.4) with the suppresser 59-60
  yd out (53/52). `suppressers on her` 25H 16 → 3 (the zone buff confounds), 25N 4 → 6, all six in
  wipes or 6+ deaths. 25N deaths before the first tank death about 50 → 95, worms leading and melee
  worm deaths up; bots on a door stand died 16 of those, so the stand is not the cause on one build.
- Capped join and `approach`: no capped lapse beside a burst it waited for. Lapses 10 in 7 pulls
  (11 in 11): five from clouds run out (icch14 Ichoba and Ichoaf, icch2 Ichcba and Ichcac, icch8
  Ichiba at about 6:25), the rest in the dream after a late next entry or with no next entry.

**Stack lapses, clouds run out** (5). A solo uncapped dreamer's refreshes took 5-7 clouds while 2-3
capped dreamers spent theirs on refreshes; by the carry window no unburst cloud was left. Fix:
`ReserveCarries` (`ValithriaDream.cpp`) holds, per capped dreamer whose Vigor won't carry, by guid
its nearest unburst cloud no other holds, the shared one last, until burst; `CappedFlight`
approaches and carries into it; the shared cloud never takes a held one and `NearestUnburst` takes
one last.

**Stack cap 30** (decision 208, due: 25H zombie and worm deaths 12.5 → 3.7 and 4.9 → 1.7 a pull).
Out of the dream at 30-39 stacks no Twisted Nightmares death in 2,243 s, 0.7 per 1000 s in it, 0.4
out at 20-29; 40+ untested under the buff, so 30, not 35 (`VD_STACK_CAP`).

**Hunters and Frost Trap** (decision 221). No bot Frost Trap and no slick in 60 pulls; hunters stood
a median 24 yd from her (p25 17, p90 31). Fix: `AssignTraps` and `GetVdTrap`
(`ValithriaControl.cpp`), node `icc valithria trap` at `ACTION_RAID + 6.2` under the nova: per
pack whose lead is over 38 yd out, the half's nearest free hunter walks to 28 yd on the lead's
bearing and lays the trap; Distracting Shot (`+14`) outranks it, and from 28 yd covers the ring
within ±82° of the hunter's bearing. Freezing Trap is blocked. Measured on both by `--traps` and
`frost trap` against `hunters on zombies`. Review: the duty follows the pack (half and door), not
the lead, whose latched side died with it.

**Second pack** (decision 222): `PackLeads` splits a half's walking suppressers by door; the other
half's mage takes the second pack once its own half is empty.

**Agreed polish:** `GetVdKiteSlow` (node `icc valithria kite slow`, `ACTION_EMERGENCY + 5.2`): a
kiter Disengages, snares or lays Frost Trap on its own zombie; `GetVdTankTaunt` takes worms off any
non-tank, healers first; `IccValithriaWormDotMultiplier` zeroes a warlock's DoT on a worm off a tank
(35 of 113 worm kills were warlocks); `GetVdHealTarget` keeps portal healers on her. Heroic ranged
rank zombies before archmages (`TierOf`, decision 207).

**Not picked:** dreamers alive (6 deaths, one a pull); suppressers novaed (icch15) and nitro close
(icch20), one pull each; lapses after a late next entry (4).

**Reader:** `STACK_CAP` 30; `stacks per dream` counts only heroic dreams left under the cap (5 → 3
fails on `72e8bfe59`); `kill order` ranks heroic ranged's zombies first; `--traps` and the `frost
trap` guide line; slicked suppressers count as slowed. Tests for each.

**Next window should show:** `vd.trap` `walk` and `cast` on hunters, `frost trap` passing (a slicked
suppresser in half the half-waves) with `hunters on zombies` still 85%+; `vd.kiteslow` on kiters and
25H zombie deaths under 3.7 a pull; no capped lapse from clouds run out, `stacks kept` failing under
7 of 30, `stack cap` passing at 30+ and `--stacks` deaths at 30-39 still near 0; worm deaths under
1.7 a pull, warlocks fewer than 35 of them; `vd.nova` on the idle half's mage in six-suppresser
half-waves; 25N `suppressers on her` failing 4 or fewer and clean 8+ in each design.

**Questions:** none.

**Shared code:** none.
