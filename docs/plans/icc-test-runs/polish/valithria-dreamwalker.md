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
10 s after a burst, heroic 9 back after 25 s: on `f1cd37a61` a full bot dream collected a median 5
at 25N and 4 at 25H, the stacks peaking at a median 44.5 against 24. Suppressers (−10% healing on
her each) stall her while they channel. Zombies follow threat and one-shot a caster in reach; heroic
ones run 8 yd/s (normal 5) against a player's 7, so there the kite holds only while a snare or
Nitro Boosts does. Each dead abomination leaves 8 worms at 25, each biting a random player. On
heroic, portal healers carry Twisted Nightmares stacks between waves, and inside a dream the DoT
matches all the healing they get. Once a tank dies, the loose abominations, worms and zombies
cascade through the raid.

**Compositions on `f1cd37a61`** (10 pulls each):

| | 25N | 25H |
|---|---|---|
| A | 6 clean, 8 kills; wipes 32-33 | wipes 31-33 |
| B | 6 clean, 7 kills; wipes 31-32 | wipes 30-32 |
| C | 6 clean, 7 kills; wipes 31-32 | wipes 31-32 |

25N: a median 7:11 and 3.5 deaths, kills 6:22-8:07, the unclean ones 7-8 deaths. 25H: a median
6:30 and 32 deaths, her peak a median 65-67.5% per design.

**Open failures, ranked by deaths across the 60 pulls on `f1cd37a61` (25N/25H):**

1. Zombie melee, 426 (70/356); 25H 11.9 a pull, up from 7.3 on `6e62e1cd2`, the first a median
   1:30 in. Hunters held 24-30% of 25H chase samples (25N 42-44%); about 70% of the zombie kills in
   `--nitro` found the victim's Nitro Boosts spent in the 3 min before. Picked in rounds 1, 5 and
   7: r1 failed, r5 and r7 held for their targets, so a failing fourth pick is stuck.
2. Abomination melee, 350 (78/272); 25H 9.1 a pull, up from 6.9. Picked in rounds 4, 7 and 8: r4
   and r7 held, r8 failed, so a failing fourth pick is stuck.
3. Worm melee, 233 (92/141), the top 25N killer (3.1 a pull); 25H 4.7, down from 6.1.
4. Gut Spray 82 (17/65); 25H Twisted Nightmares 56, down from 63.
5. Lay Waste 25, Flesh Rot 25, Volley 24 and archmage melee 14 (Volley 236 and archmage melee 201 on
   `6e62e1cd2`).

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under
  85% or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer, the rest on portals: worked on `d98c29b4a` (fewer channelling, life 17 s
  from 23); her 60% and 70% marks unmoved.
- Round 4, a tank with an abomination assigned never kites: worked on `4f95646ef` (kills while the
  holder kited 45/41 → 0/0); abomination deaths overall unchanged.
- Round 6, bots dodge Gut Spray's cone and core; no totems in Dream State: worked on `ba0a7ffd7`
  (Gut Spray 25N 3.6 → 2.5, 25H 3.1 → 2.6 a pull; shamans' Twisted Nightmares deaths 20 → 10).
- Round guide, the video guide folded in (kill order skeleton, suppresser, archmage, zombie
  (ranged), abomination with worms; halves; tank stands 18 yd out; a disc raid healer under her; no
  heroic stack cap; hunters Distracting Shot zombies; suppressers snared; Amplify Magic; Crusader
  Aura in dreams): worked at 25N on `f1cd37a61` (clean 0/0/0 → 6/6/6 of 10, a median 32 → 3.5
  deaths; Volley 151 → 14, archmage melee 156 → 8, worms 173 → 92, abominations 143 → 78), failed
  at 25H (no kill; zombie melee 7.3 → 11.9 a pull, abominations 6.9 → 9.1, worms 6.1 → 4.7).
  `--guide` over the 60: kill order, skeleton life and Amplify Magic pass 60/60, dream aura 59;
  the raid healer's stand, reach and disc pass wherever traced (25H 30/30, 25N 13); suppressers on
  her pass 9/30 at 25N (mean 0.50-0.73 channelling) and 0/30 at 25H (0.94-0.96); suppressers slowed
  1/60 (19-33%); hunters on zombies 2/60; stacks kept 19/60; halves and stands untraced in all 60.
- Round 10, the user's set: the dream group flies straight to one shared cloud and leaves it on
  the first Vigor refresh near it, a solo refresh only under 6 s of Vigor (decision 82); Aura
  Mastery in Dream State (115); a mage per half posted on its suppressers' path for Frost Nova
  (116); Nitro Boosts only with the zombie within about 13 yd and as fast (114); a hunter pet parked
  in her for paladins' Holy Light under Beacon (82); `vd.side` and `vd.healer` restated per trace:
  unread.

**Ideas tried and rejected:**

- Round 5's and round 7's kill orders, and round 9's (never pulled): replaced by the guide round's.
- Round 8's raid healer walk to a far tank: failed on `6e62e1cd2` (its healing on those tanks a
  median 3.1k/1.1k against 13.0k/12.2k within reach), replaced by the stand under her.
- The heroic 25-stack portal skip (from before the loop): removed in the guide round, the guide
  keeping stacks up every wave; Twisted Nightmares deaths are its cost.
- Wowhead's refresh-then-gather dream flight (from before the loop): a median 5 clouds a full dream
  at 25N and 4 at 25H on `f1cd37a61`, replaced in round 10.
- Nitro Boosts on every kite leg: 20-23 uses a pull, 11-22% with the zombie within 13 yd on
  `f1cd37a61`, replaced in round 10.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61), druids Innervating healers (decision 8); one raid healer, the rest on portals
(decision 10); the video guides' tactics and kill order skeleton, suppresser, archmage, zombie,
abomination and worms, zombies ranged only (decision 62, replacing 53 and the orders of 10, 25, 31
and 37); a hunter pet in her, Beaconed and Holy Lighted, the strategy winning without it, the dream
clouds' Vigor stacks the main lever (82); Nitro Boosts kept for where a run decides a death (114);
the dreaming paladin's Aura Mastery on Crusader Aura (115); each half's mage Frost Novas its
suppressers on their path (116); no Lay on Hands on her (119); a change runs everywhere unless its
mechanic is heroic-only or a window shows normal loses by it (30). Done call: the loop's rule;
rounds run on the user's pick (62; round 10's set: 82, 114, 115, 116).

**Open questions:** whether a fourth zombie pick may run (rounds 1, 5 and 7 picked it); recommended:
read round 10's Nitro rule and Frost Nova posts on 25H first.

**Watch:** clouds a full bot dream (target 6, from 5/4) and peak stacks (44.5/24), her 25H peak
(65-67.5%); Aura Mastery inside dreams (25N 4/3/0 and 25H 7/9/12 of the generic casts on
`f1cd37a61`); suppressers novaed (none yet) and channelling; Nitro uses near a zombie (11-22%) and
zombie kills on spent boots (~70%); the posted mages' damage, since Frost Nova pulls one damage
dealer per half off the adds; Holy Lights on the parked pet and pets back on follow after the
fight; halves and tank stands, traced from round 10. Decision 30: 25N 6/6/6 clean on `f1cd37a61`
must hold.

## Round 10 (traces on `f1cd37a61`)

**Read:** window reports `w144-valithria-dreamwalker-25n-job15.md` and `-25h-job16.md`; 25N kill
`631_355_…1796831771` (iccn11 B) and 25H wipe `631_418_…1796832187` (icch2 B) through `--summary`,
`--guide`, `--dream`, `--vigor` and `--nitro`; all 60 traces through scripts on the reader's
functions (`dream_gains`, `clouds_per_dream`, `vigor`, `zombie_takers`, `suppressers`,
`nitro_uses`, `zombie_kill_boots`, the Aura Mastery and Frost Nova casts, `guide_lines`).

**Deaths by mechanic** (25N/25H): zombie melee 70/356, abomination melee 78/272, worm melee 92/141,
Gut Spray 17/65, Twisted Nightmares 0/56, Lay Waste 18/7, Volley 14/10, Flesh Rot 12/13, Acid Burst
8/6, archmage melee 8/6. 25N A 6/8/10, B 6/7/10, C 6/7/10 (clean/kills/pulls); 25H 0/0/10 each.

**Verdict on the guide round, per composition:** worked at 25N in A, B and C alike (0 → 6 clean);
failed at 25H in all three (no kill, 31-33 deaths in A, 30-32 B, 31-32 C). Its tactics' scores are
under State.

**Pick:** the user's set, decisions 82, 115, 116 and 114, the stacks first.

**Root cause, stacks** (`ValithriaDream.cpp` at `aa92b4a82`): a full bot dream collected a median 5
clouds at 25N (A 5.5, B 5, C 5) and 4 at 25H, paladins 6/5, the rest 5/4 (`dream_gains`, 911/625
full dreams). Three causes:

1. Each burst waited out a fixed 1.3 s at the cloud (`CLOUD_POP_MS`, :31, :85) before the group
   moved on: the shared cloud switched a median 0.93 s after the Vigor gain (p25 0.61, p75 1.09;
   883 gains over ten 25H pulls), about 4 s of a 16 s flight.
2. A dreamer flew alone to its nearest cloud until its Vigor outlasted the dream by 19 s
   (`Refreshed`, :45-49, :153), so each dreamer's first burst was its own, and heroic's 9 clouds,
   back only after 25 s, went to those solo pops.
3. Refreshed dreamers then gathered on the moving leader (`GATHER_RANGE` 6, :170-175): non-paladins
   gathered a mean 3.0-3.1 s a dream, paladins 1.1-1.2 s, since Crusader Aura's +20% reaches only
   the paladin's party (2.4 times against 2).

**Root cause, Nitro:** the kite used Nitro Boosts on every leg (`ValithriaActions.cpp:128` at
`aa92b4a82`): 20-23 a pull per design, 11-22% with the zombie within 13 yd; zombie kills found the
victim's boots spent in the 3 min before 53 of 78 times at 25N and 251 of 361 at 25H (25H kills by
class: shaman 90, hunter 68, warlock 42).

**Other evidence:** the generic node cast Aura Mastery 25N 11/8/6 times per design over 10 pulls,
4/3/0 in Dream State, 25H 13/15/15, 7/9/12 inside. Suppressers slowed 19-33% per design, never
novaed. `vd.side` and `vd.healer` were set before the trace opened and never restated, so halves
and stands read n/a in all 60 pulls and the raid healer checks in 17 of 30 at 25N.

**Fix:**

- Dream (82): every bot dreamer but one under 6 s of Vigor flies straight to the cloud nearest the
  group's lowest guid; a cloud counts as burst once a dreamer's Vigor duration rises with it nearest
  within 15 yd (`NoteBursts`), the 1.3 s wait only a fallback; no gather (`UpdateDream`,
  `GetVdFlight`).
- Aura Mastery (115): a paladin bot dreamer with its own Crusader Aura and over 5.5 s of Dream
  State casts it (`icc valithria dream mastery`); the generic one is held for paladin bot healers.
- Frost Nova (116): per half, its lowest-guid free bot mage walks to 28 yd from her on the lead
  suppresser's bearing and novas once the walking ones within 20 yd are inside 9 yd or one inside 9
  is nearer her (`AssignNovas`, `GetVdNova`, `icc valithria nova`, other movement held).
- Nitro (114): only with the chasing zombie within the kiter's running reach plus 5.5 yd and at
  90%+ of its speed (`IsVdNitroDue`).
- Pet (82): while a holy paladin, bot or player, lives, the lowest-guid bot hunter's pet, Tenacity
  first, parks passive on stay 2 yd from her; paladins Holy Light it while their beacon sits on her,
  kept there while a pet hunter is named; the fight's end returns parked pets to follow.
- Review: a mage holds its post until Frost Nova's own cooldown runs (`NovaReady` read the global
  cooldown, so each cast dropped the post and two mages on a half traded it).
- Traces: `vd.side` and `vd.healer` restated per trace generation.
- Reader: `--vigor`, `--nitro`; `--guide` lines stacks per dream (6+), dream mastery, suppressers
  novaed (50%+, counted as slowed), nitro close (75%+), pet beacon (75%+); tests.
- Decision 30: everything runs at every size and difficulty; at 10 no design has a hunter (no
  pet), only A a mage (one post), C no paladin healer (no dream aura or Aura Mastery); the boss doc
  said every design had a hunter at 10, corrected.

**Next window should show:** clouds a full bot dream above 5/4 (`--guide` stacks per dream, 6+),
peak stacks above 44.5/24 and her 25H peak above 65-67.5%; dream mastery passing wherever a paladin
dreams; suppressers novaed 50%+ and channelling under 0.73/0.96 mean; nitro close 75%+ on far fewer
uses, under 70% of zombie kills on spent boots; pet beacon 75%+ (A and C park a Tenacity worm, B a
wolf); halves and stands traced; 25N still 6+ clean per design.

**Navprobe** (none run here; z is her floor): the parked pet at (4205.65, 2483.89, 364.87), 2 yd
from her toward the entrance. Frost Nova posts, 28 yd from her on the door bearings (the post
follows the lead suppresser, so these are the door-line points), a mage on each: NE (4216.58,
2459.06, 364.87), NW (4216.37, 2508.83, 364.87), and at 25 SE (4190.77, 2459.03, 364.87), SW
(4190.90, 2508.82, 364.87). The walk refuses a spot in a column, burst or void, not one off the
floor.

**Shared code:** none.
