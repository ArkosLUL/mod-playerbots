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
each half-wave's slicked suppressers in `--traps`, each guide tactic scored in `--guide`), tests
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
1000 s out of the dream, 0.25 in), none reaching 40.

**Compositions on `50b75b0cb`** (10 pulls each; round 19's strategy, 25H with the zone buff):

| | 25N | 25H |
|---|---|---|
| A | 10 clean, 10 kills | 9 clean, 10 kills |
| B | 10 clean, 10 kills | 7 clean, 10 kills |
| C | 10 clean, 10 kills | 8 clean, 10 kills |

25N: 30 kills, a median 6:17 and 1 death; clean A 9→9→8→10, B 10→9→9→10, C 9→10→7→10 over the
last four windows (8-of-10 met). 25H: 30 kills (24 on `72e8bfe59`), a median 6:11 and 2 deaths
(3.5); clean A 6→9, B 6→7, C 8→8, B one short. Not polished: `--guide` checks fail at both sizes.

**Mechanics missed, by pulls of 30 on `50b75b0cb` (25N/25H), `--guide`:**

1. Acid burst kicked 30/30 (round 20's line; 0-27%): 29 of 360 bursts at 25N and 14 of 358 at 25H
   met a kick by chance; the build for decision 267.
2. Dreamers alive (heroic only) 4 (icch12, icch21, icch28, icch3): dreamers at 25-37 stacks dying
   to worms and an abomination, Gut Spray, zombie melee or Acid Burst on top of Twisted Nightmares.
3. Stacks kept 1/2 (iccn16, icch18, icch22); stacks per dream 0/3 (icch1, icch6, icch23, a median
   5 each).
4. Frost trap 1/1 (iccn1 40%, icch2 43%), suppressers on her 1/0 (iccn29, mean 0.55), suppressers
   novaed 1/0 (iccn12, 44%). Everything else passes 60/60.

**Deaths across the 60 (25N/25H):** worm melee 18/25 (25H 0.8 a pull, 1.7 on `72e8bfe59`), zombie
melee 16/32 (1.1, 3.7), abomination melee 3/11 (0.4, 1.7), Flesh Rot 3/4, Twisted Nightmares 0/4,
Acid Burst 1/2, archmage melee 1/0, Column of Frost 0/1, Gut Spray 0/1. No wipe.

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
  anyone, no warlock DoTs on loose worms, portal healers heal her only: worked on `50b75b0cb`
  (round 20's verdict).
- Round 20, bot mages and shamans kick Acid Burst (decision 267), voids live only while burning and
  the spray dodge on the spray's own cone (both 265), an uncapped dreamer's `wait` off a held cloud:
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
(208), the capped join from 11.5 s in (223); each half's ranged but hunters wait 30-35 yd out
toward their doors between waves (201 option b); hunters off the door stands but laying Frost Trap
on the walk-in, placement and timing measured on both jobs (221); 25H pulls with the 30% zone buff
(205); the chased bot slows its own zombie, tanks taunt worms off anyone, warlocks keep DoTs off
loose worms, portal healers heal her, not the raid (agreed round 18); decisions 144, 158, 194, 201,
202, 223 and 208 within 30-35 stacks lane may tune (264); voids past their burn and the 10N spray
dodge fixed as botched mechanics (265); bot mages and shamans in reach kick each Acid Burst (267,
built round 20). Done call: not done; 25N met the 8-of-10 rule on `50b75b0cb` (10/10/10); 25H
9/7/8, B one short; `--guide` fails at both.

**Open questions:** none; facts gap 4 (unburst Nightmare Clouds wear her down) stays unasked while
25H kills 30 of 30.

**Watch:** paladin dreamers back at low health re-beaconing her before healing themselves; Frost
Nova `late` on heroic half-waves (the spray-cone walk loop); the trap duty dropping once a pack's
lead is within 28 yd (iccn1, icch2); heroic group pace at 4-6 clouds a dream with nobody capped
(`stacks per dream`); a portal healer kiting at a wave swapping portals and entering late (iccn16,
6.3 s after its portal opened).

## Round 20 (traces on `50b75b0cb`)

**Read:** window reports `w156-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60
traces through `--guide`, `--stacks`, `--vigor`, `--traps` and `--lapses`; by scripts over all 60,
Acid Burst casts with their kicks and ready kickers, hovers per heroic dream, and the four heroic
dreamers' deaths.

**Deaths by mechanic** (25N/25H): as in State; no wipe.

**Verdict on round 19** (`72e8bfe59` → `50b75b0cb`), each fix by its mechanic:

- Frost Trap duty (221): worked; `frost trap` passes 58 of 60, 409 of 573 half-waves slicked (71%),
  none before; `hunters on zombies` still 60/60.
- Kite slows and heroic ranged on zombies first (207): zombie melee deaths 1.3/3.7 → 0.5/1.1 a pull.
- Worms off anyone, no warlock DoTs on loose worms: worm deaths 1.7/1.7 → 0.6/0.8 a pull.
- Held carry cloud and cap 30 (208): no capped lapse from clouds run out; 25H `stacks kept` fails
  7 → 2, `stack cap` passes 30/30; at 30-39 stacks 3 Twisted Nightmares deaths in 9,756 s.
- Second-pack nova (222): `suppressers novaed` fails 0/1 → 1/0 (iccn12, 44%); `suppressers on her`
  6/3 → 1/0.
- Portal healers heal her only: 25N clean 8/9/7 → 10/10/10.

**Acid Burst kicks** (decision 267). No bot kicked one on purpose: 29 of 360 bursts at 25N and 14
of 358 at 25H met a kick by chance; in a sampled pull each burst had 2-5 ready bot mages or shamans
in reach. Acid Burst killed 1/2, among them a 32-stack heroic dreamer (icch12, 18.7k). Fix:
`AssignBurstKicks` (`ValithriaControl.cpp`), in the 200 ms scan, elects per bursting zombie every
bot mage and shaman alive, in control, out of the dream and not in Evocation, with Counterspell or
Wind Shear ready, paid for, in reach and sight, one zombie each, and breaks its cast or channel
(`RequestSpellInterrupt`); `GetVdBurstKick` and node `icc valithria burst kick`
(`ACTION_EMERGENCY + 5.3`, above kite slow and kite, under freedom and dodge) cast it. Everyone in
reach kicks, since the cast lasts 0.75 s. Review: 27 of 718 bursts came within 750 ms of another
zombie's, so a kicker takes the reachable one with the fewest kickers so far, not the first listed.

**Voids past their burn** (265, facts gap 2). The scan kept a void live for the creature's 36 s
against its 30 s burn aura 71085. Fix: `ValithriaTick.cpp` adds a void only while it carries 71085
(`SPELL_VD_MANA_VOID_BURN`), so the step, the hazard spots and the portal wait end with the burn.

**10N Gut Spray** (265, facts gap 3). The dodge used 104° at every size; 10N's cone is 15°
(`spell_cone` 70633). Fix: `SprayArc` (`ValithriaHazards.cpp`) reads the difficulty id's cone, else
104°, widened by 16° to trigger and 36° to clear: 120° and 140° on 104° as before, 31° and 51° at
10N. Untested until the 10N check.

**Stacks kept, clouds run out** (icch22 Ichxba, uncapped at 29 stacks). Once every unburst cloud
was held for capped dreamers' carries the shared cloud went empty; it hovered 7.6 s, its last cloud
came 9.2 s into the dream, and its stacks lapsed. 12 heroic dreams held a hover of 3 s or more. Fix:
flight `wait` (`GetVdFlight`, `ValithriaDream.cpp`): with no shared cloud, an uncapped bot whose
Vigor won't carry waits 9 yd off the nearest held cloud, outside its 5 yd trigger and inside the
10 yd Vigor burst, so the holder's carry refreshes it too.

**Not picked:** dreamers alive (4 composite deaths, the kick answering one); stacks per dream (3,
heroic group pace; `wait` may add a cloud); lapses after a late next entry (icch18, iccn16); frost
trap (2), suppressers on her (iccn29) and novaed (iccn12), one or two pulls each.

**Reader:** `--bursts` and the `acid burst kicked` guide line (75%+ of bursts met by a kick or a
ready kicker in reach); `wait` among the flights; `vd.burstkick` in the banner. Tests for each.

**Next window should show:** `vd.burstkick` notes and `acid burst kicked` passing in most pulls,
Acid Burst deaths (1/2) and hits down; no `vd.void` step 30 s or more after its void's first sample;
`wait` flights in 25H dreams, fewer than 12 hovers of 3 s or more and no uncapped lapse from clouds
run out; `stacks per dream` failing under 3; 25N clean 8+ in each design, 25H B back to 8+.

**Retunes:** none.

**Questions:** none.

**Shared code:** none.
