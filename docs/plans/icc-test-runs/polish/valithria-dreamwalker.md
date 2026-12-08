# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers in `--suppressers`, abomination kills against their tanks
in `--abominations`, add lives and their killers' age and targeting in `--lives`, Gut Spray
bystanders in `--spray`, damage dealers' live time per pick in `--adds`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor, so the one raid
healer, healing her too, runs low late. Suppressers (−10% healing on her
each) and, late, piled-up skeletons stall her at 75-95%. Each bot tank holds one abomination where
it meets it, often 45-65 yd from her by a door, and face-tanks any zombie meanwhile; damage dealers
take abominations only under a tank and within 50 yd of her. Once a tank dies, the loose
abominations, worms and zombies cascade through the raid. Zombies follow threat: at 25N each changes
victim ~6.6 times, mostly to a healer healing or a tank taunting, and one-shots a caster it turns on
in reach. Heroic zombies run 8 yd/s (normal 5) against a player's 7, so on heroic the kite holds
only while a snare does. Each dead abomination leaves 8 worms at 25 (70k health at 25N, 112k at
25H), each biting a random player. On heroic, portal healers carry Twisted Nightmares stacks between
waves (never 40 s apart), and inside a dream the DoT matches all the healing they get.

**Compositions on `42a171ef9`** (10 pulls each; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | wipes 30-33, a kill with 5 | wipes 31-33 |
| B | wipes 29-30 | wipes 29-31 |
| C | wipes 30-32, a kill with 1 | wipes 31-32 |

25N: a median 8:09 (6:42-9:16); she peaked at 70-100%, 80% in 25 of 30; first tank death median A
8:22, B 6:49, C 6:44. 25H: a median 6:11 (4:14-8:06), peak 55-70%; first tank death A 5:56, B 3:25,
C 4:47.

**Open failures, ranked by deaths across the 60 pulls on `42a171ef9`:**

1. Abomination melee, 349 (25N 144, 25H 205), ~93% after the first tank death: held by none 95/127
   (25N/25H), own tank 43/55, another tank 6/23. Of the first tank deaths with the raid healer alive
   (22/25), 9/11 stood past its 40 yd check and got a median 0 healing from it in their last 15 s
   (within reach 11.7k/17.5k); it was under 5% mana at 10/9. Round 8's fix.
2. Worm melee, 327 (25N 169, 25H 158), the top killer before the first tank death at 25N (A 4.9, B
   3.1, C 4.6 a pull) and 25H A (4.6). Killers never targeted 141/169, 130/158: a skeleton or
   suppresser stood within 50 yd at 139/122 of the kills. Kill order is the lever: question 1.
3. Zombie melee, 296 (25N 67, 25H 229). 25H pulls often open on zombie one-shots on ranged at
   0:21-0:59. Picked in rounds 1, 5 and 7; r1 failed, r5 (25H) and r7 (25N) held for their targets,
   so not stuck, but a failing fourth pick would be.
4. Frostbolt Volley 254 (136/118) and archmage melee 197 (132/65), up since archmages went last;
   Volley's first death median 7:59/5:40. Kicks stop 71% of Volleys at both.
5. 25N Lay Waste 96; Gut Spray 101 (49/52); Twisted Nightmares 43 (25H).

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer and three portal healers at 25; suppressers right after skeletons: worked
  on `d98c29b4a` (fewer channelling, life 17 s from 23); her 60% and 70% marks unmoved; worm deaths
  tripled on that build.
- Round 4, a tank with an abomination assigned never kites: worked on `4f95646ef` (kills while the
  holder kited 45/41 → 0/0, held-by-another-tank kills 57/60 → 9/15); abomination deaths overall
  unchanged, moved to loose ones and the tanks themselves.
- Round 5, worms before archmages; on heroic, ranged take zombies right after suppressers: heroic
  zombies worked on `a0320f695` (12.6/9.5/13.6 → 7.4/8.1/6.7 a pull); worms mixed, their killers
  still untargeted.
- Round 6, bots dodge Gut Spray's cone and core; no totems in Dream State: worked on `ba0a7ffd7`
  (Gut Spray 25N 3.6 → 2.5, 25H 3.1 → 2.6 a pull; melee bystander hits 341/296 → 189/227; no totem
  in 175 shaman dreams, shamans' Twisted Nightmares deaths 20 → 10); 25H melee spray deaths and
  Twisted Nightmares overall (47 → 50) unchanged.
- Round 7, kill order skeleton, suppresser, zombie (ranged), worm, abomination (held), archmage at
  every difficulty: worked on `42a171ef9` (abomination melee 286/351 → 144/205, held by none 238/278
  → 95/127; 25N zombie melee 150 → 67); worms 95/117 → 169/158, Volley 52/25 → 136/118 and archmage
  melee 63/22 → 132/65 rose.
- Round 8, the raid healer leaves her for a tank under 85% at any range and walks to 25 yd of it
  when nobody within 40 yd is hurt: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10); worms before archmages (decision 25); ranged kill zombies right after the
suppressers (decision 26), at every difficulty (decision 30: a change runs everywhere unless its
mechanic is heroic-only or a window shows normal loses by it); abominations after the worms, ahead
of the archmages (decision 31). Done call: the loop's rule.

**Open questions:**

1. **Worms ahead of suppressers?** (round 8) Worms now kill the most players before the first tank
   death: 25N 3-5 a pull, mostly ranged. At 139 of 169 (25N) and 122 of 158 (25H) worm kills a
   skeleton or suppresser stood within 50 yd, so the bots were on it and never touched the biting
   worm (141 and 130 never targeted, 10-12 s old). Choice: skeleton, worm, suppresser, zombie
   (ranged), abomination (held), archmage; or keep worms behind suppressers and zombies.
   Recommended: ahead. A focused worm dies in about 5 s, so each batch of 8 holds the suppressers
   back only seconds; the cost is their −10% healing each on her meanwhile.

**Watch:** the raid healer at the first tank death: none in 6 of 28 (25N, all dead) and 5 of 30
(25H, in 4 the last healer alive, whom the split puts on portals), under 5% mana at 10 of the other
22 and 9 of 25; in three pulls read it spent 35-50% of its
casts on her and ran dry at 3:28 and 5:03 (25N). If the walk brings those tanks into reach but they
still die, its mana is next. Archmages last: Volley 136/118, archmage melee 132/65, Lay Waste 96
(25N). Decision 30: 25N lost nothing by zombies third on `42a171ef9`. Twisted Nightmares 50 → 43.

## Round 8 (traces on `42a171ef9`)

**Read:** w139 reports `w139-valithria-dreamwalker-25n-job7.md`, `-25h-job8.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition and before the first tank
death, `--abominations`, `--lives`, `--adds`; each worm kill against the adds within 50 yd and the
bots' picks then; worm batch sizes; Volley casts, landings and kicks; tank taunts by target; each
first tank death against the raid healer's yards, mana, casts and healing (now `--tanks`).

**Deaths a pull by mechanic:**

- 25N A: Volley 6.1, Lay Waste 5.4, worm 5.0, archmage melee 4.2, abomination 2.6, zombie 1.7; B:
  abomination 7.4, worm 4.8, archmage 3.5, Volley 3.1, zombie 3.0, Gut Spray 2.7, Lay Waste 2.5; C:
  worm 7.1, archmage 5.5, Volley 4.4, abomination 4.4, zombie 2.0, Lay Waste 1.7. Kills: iccn13 (A,
  5 deaths, 7:52), iccn3 (C, 1, 8:08).
- 25H A: zombie 7.7, worm 6.0, abomination 5.6, Volley 5.2, archmage 2.6, Gut Spray 1.8, Twisted
  Nightmares 1.7; B: abomination 7.9, zombie 7.1, worm 4.9, Volley 2.8, Gut Spray 2.1; C: zombie
  8.1, abomination 7.0, worm 4.9, Volley 3.8, archmage 2.5.
- Before the first tank death: 25N A 13.6 (worm 4.9, archmage 1.9, Volley 1.7), B 8.1 (worm 3.1), C
  8.1 (worm 4.6); 25H A 13.1 (zombie 4.6, worm 4.6, Twisted Nightmares 1.5), B 5.5 (zombie 2.2,
  worm 1.5), C 7.6 (zombie 3.8, worm 1.5).

**Previous fix (round 7): worked for abominations in every composition and for 25N zombies.**

- Abomination melee a pull, `ba0a7ffd7` → `42a171ef9`: 25N A 9.2 → 2.6, B 13.9 → 7.4, C 5.5 → 4.4;
  25H A 12.0 → 5.6, B 13.0 → 7.9, C 10.1 → 7.0. Held by none 238/278 → 95/127. Damage dealers' time
  on abominations 25N melee 12 → 17%, ranged 7 → 9%, 25H 11 → 19%, 8 → 10%; on archmages 25N 24 →
  16%, 24 → 12%, 25H 27 → 15%, 15 → 12%. Abomination life 25N 28 s, 25H 41 s.
- 25N zombie melee A 5.2 → 1.7, B 4.8 → 3.0, C 5.0 → 2.0; ranged time on them 12 → 22%, life 28 →
  19 s. 25H unchanged as expected (6.9/6.9/7.8 → 7.7/7.1/8.1).
- Costs, one build so no regression call: worms 95/117 → 169/158 (abominations die sooner, 8 worms
  each), Volley 52/25 → 136/118, archmage melee 63/22 → 132/65, 25N Lay Waste 81 → 96; Gut Spray
  75/79 → 49/52. 25N peak 80%+ in 21 → 25 of 30, clean kills 3 → 2.

**Picked: abomination melee (349), through the tank deaths that loose them.** Worms (327) rank
second and need a kill-order call (question 1).

- ~93% of abomination melee came after the first tank death (25N 0.7/0.1/0.1 a pull before it, 25H
  under 0.5). First tank deaths by blow: abomination 11/13, Gut Spray 4/6, zombie 4/5 (25N/25H).
- Of 22 (25N) and 25 (25H) first tank deaths with the raid healer alive, the tank stood past 40 yd
  from it at the death and 5 s before in 9 and 11, mostly 45-65 yd from her (iccn20 Icnuaa 52 yd
  off for 15 s, icch24 Ichzab 64). In its last 15 s the raid healer healed it a median 0 (within
  reach 11.7k/17.5k) and cast on her 38/89 times.
- Root cause: `GetVdHealTarget` (`ValithriaHealers.cpp:240-248` on `42a171ef9`) counted only members
  within `HEAL_CHECK_RANGE` 40 yd, so a far tank under 85% never sent the raid healer off her, and
  the heal walk kept it within 36 yd of her. A bug: the raid healer exists to keep the raid up.

**Fix** (`ValithriaHealers.cpp`, `ValithriaActions.cpp`, `ValithriaTriggers.cpp`): a raid healer
heals her only while no tank anywhere is under 85% (others within 40 yd under 65% as before). With a
tank past 40 yd under 85% and nobody within 40 yd hurt, `GetVdTankToReach` has the heal node walk it
to 25 yd from the lowest such tank (`MoveTo` on the tank); inside 40 yd the generic heal takes over.
Reader `--tanks` (in `SUMMARY`), test added.

**Next window should show:** in `--tanks`, first tank deaths with the raid healer 40+ yd off under
9/11 and its healing on them above 0; first tank death later than 25N 7:31, 25H 4:55; abomination
melee under 144/205. Costs: her 80% mark (25N 25 of 30) and heal-her casts; the raid healer's deaths
before the first tank death (8/5) and its mana.

**Questions for the user:** question 1 (worms ahead of suppressers), in State.

**Shared code:** none touched.
