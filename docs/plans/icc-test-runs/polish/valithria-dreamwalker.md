# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers in `--suppressers`, abomination kills against their tanks
in `--abominations`, add lives and their killers' age, targeting and adds ahead in `--lives`, Gut
Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`), tests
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
25H), each biting a random player, 11-22 yd from her (quartiles of their kills). On heroic, portal
healers carry Twisted Nightmares stacks between waves (never 40 s apart), and inside a dream the DoT
matches all the healing they get.

**Compositions on `6e62e1cd2`** (10 pulls each; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | wipes 31-32 | wipes 31-33 |
| B | wipes 29-31 | wipes 29-31 |
| C | wipes 31-32 | wipes 30-32 |

25N: a median 8:25 (6:57-9:11); she peaked at 65-95%, 80% in 26 of 30; first tank death median A
8:05, B 7:01, C 7:41. 25H: a median 6:21 (4:37-8:16), peak 55-75%; first tank death A 5:29, B 5:04,
C 5:31.

**Open failures, ranked by deaths across the 60 pulls on `6e62e1cd2`:**

1. Worm melee, 356 (25N 173, 25H 183), the top killer before the first tank death at 25N (A 4.2, B
   4.6, C 4.0 a pull) and 25H A (5.4). Killers never targeted 149/173, 138/183, behind skeletons,
   suppressers and zombies in the order. Round 9's fix.
2. Abomination melee, 350 (143/207), ~93% after the first tank death. Picked in rounds 4, 7 and 8:
   r4 and r7 held for their targets, r8 failed, so a failing fourth pick is stuck. First tank
   deaths by blow: 25N Gut Spray 10 of 30, abomination 7, zombie 5; 25H abomination 12, worm 5,
   Gut Spray 5.
3. Zombie melee, 309 (91/218); 25H 7.0-7.5 a pull, about half before the first tank death.
   Picked in rounds 1, 5 and 7: r1 failed, r5 and r7 held for their targets, so a failing fourth
   pick is stuck.
4. Frostbolt Volley 236 (151/85), archmage melee 201 (156/45), 25N Lay Waste 84: archmages last.
5. Gut Spray 94 (40/54); 25H Twisted Nightmares 63, up from 43.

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
  melee 63/22 → 132/65 rose. Its order is replaced by round 9's.
- Round 8, the raid healer leaves her for a tank under 85% at any range and walks to 25 yd of it
  when nobody within 40 yd is hurt: failed on `6e62e1cd2` (first tank deaths 40+ yd off it 9/22,
  11/25 → 8/23, 8/23; its healing on them a median 0 → 3.1k/1.1k, 13.0k/12.2k within reach;
  abomination melee 144/205 → 143/207).
- Round 9, kill order skeleton, worm, suppresser, zombie (ranged), abomination (held), archmage at
  every difficulty (decision 53): unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25 (decision 10); kill order skeleton,
worm, suppresser, zombie, abomination, archmage, zombies ranged only (decision 53, replacing the
orders of decisions 10, 25, 31 and 37); a change runs everywhere unless its mechanic is heroic-only
or a window shows normal loses by it (decision 30). Done call: the loop's rule.

**Open questions:** none.

**Watch:** decision 53's costs: suppressers channelling on her (a median 1.50/1.39 a minute on
`6e62e1cd2`, life 17.5/18.7 s), her 80% mark (25N 26 of 30), 25H zombie melee (7.3/7.5/7.0 a pull,
life 17.0 s). The raid healer at the first tank death: under 5% mana at 7 of 23 (25N) and 12 of 23
(25H), so mana more than reach now limits it on heroic. Archmages last: Volley 151/85, archmage
melee 156/45, Lay Waste 84 (25N). Twisted Nightmares 43 → 63. Decision 30: 25N clean kills 2 → 0 on
`6e62e1cd2`, one build.

## Round 9 (traces on `6e62e1cd2`)

**Read:** w142 reports `w142-valithria-dreamwalker-25n-job10.md`, `-25h-job11.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition and before the first tank
death, `--tanks` per first tank death, `--lives` and `--suppressers` per add kind; each worm kill
against her yards and the adds alive within 50 yd; Gut Spray tank deaths against cleanse casts and
early aura removals (25N).

**Deaths a pull by mechanic:**

- 25N A: Volley 5.8, archmage melee 5.7, worm 5.1, abomination 3.9, Lay Waste 3.4, zombie 2.8; B:
  abomination 6.3, worm 5.9, archmage 3.4, Volley 3.2, zombie 3.0, Lay Waste 2.9; C: archmage 6.5,
  worm 6.3, Volley 6.1, abomination 4.1, zombie 3.3, Lay Waste 2.1. No kill.
- 25H A: worm 8.5, zombie 7.3, abomination 5.6, Volley 2.6, Twisted Nightmares 1.6; B: abomination
  8.3, zombie 7.5, worm 4.3, Twisted Nightmares 2.6, Gut Spray 2.0, Volley 2.0; C: zombie 7.0,
  abomination 6.8, worm 5.5, Volley 3.9, Twisted Nightmares 2.1, Gut Spray 2.0.
- Before the first tank death: 25N A 12.6 (worm 4.2, archmage 2.5, zombie 1.7), B 10.6 (worm 4.6),
  C 9.3 (worm 4.0, zombie 1.8); 25H A 12.4 (worm 5.4, zombie 4.0), B 7.9 (zombie 3.3, worm 1.6), C
  10.0 (zombie 3.5, worm 3.2).

**Previous fix (round 8): failed; abomination melee unchanged in every composition.**

- Abomination melee a pull, `42a171ef9` → `6e62e1cd2`: 25N A 2.6 → 3.9, B 7.4 → 6.3, C 4.4 → 4.1;
  25H A 5.6 → 5.6, B 7.9 → 8.3, C 7.0 → 6.8.
- First tank deaths with the raid healer alive and 40+ yd off it at the death and 5 s before: 25N 9
  of 22 → 8 of 23, 25H 11 of 25 → 8 of 23. Its healing on those tanks in their last 15 s, a median
  0 → 3.1k/1.1k, against 13.0k/12.2k on tanks within reach. It was under 5% mana at 7 and 12 of
  them.
- First tank death median 7:31 → 7:41, 4:55 → 5:12: 25N A 8:22 → 8:05, B 6:49 → 7:01, C 6:44 →
  7:41; 25H A 5:56 → 5:29, B 3:25 → 5:04, C 4:47 → 5:31.
- One build, no regression call: 25N clean kills 2 → 0, Volley 136 → 151, archmage melee 132 → 156;
  25H Twisted Nightmares 43 → 63, worm 158 → 183.

**Picked: worm melee (356), through plan decision 53.**

- Killers never targeted (`--lives`): 149 of 173 (25N), 138 of 183 (25H), median worm life 5.8 s.
  At the kill the worm stood a median 17 yd from her (quartiles 11-22, 1 of 355 past 50 yd), so the
  resolver's 50 yd reach covered it, while a zombie stood within 50 yd at 138/129 kills and a
  suppresser at 129/126.
- Root cause: `TierOf` (`ValithriaTargets.cpp:38-57` on `6e62e1cd2`) ranked worms fourth:
  melee took them only once no skeleton or suppresser stood within 50 yd, ranged once no zombie
  did either. Skeletons stay ahead: one stood within 50 yd at 84/50 of the kills, so the new order
  reaches at most 89/133 of them, the most at 25H.
- No second fix: abomination melee (350) is at its third pick; of the 16 tank deaths to Gut Spray
  at 25N, the blow was the spray's opening 9-13k hit on a tank low from melee, and cleanses already
  remove 581 of 584 sprays on tanks early.

**Fix** (`ValithriaTargets.cpp`): `TierOf` skeleton 0, worm 1, suppresser 2, zombie 3 (ranged
only), abomination 4 (held), archmage 5. Reader `TIERS` follows the order; `--lives` counts each
kind's kills with an add ahead of it in `TIERS` within 50 yd of her (`ahead`).

**Next window should show:** worm melee under 173/183 and its killers never targeted under 149/138
(`--lives`), worm kills with no skeleton near her (kills minus `ahead`) under 89/133; worm deaths
before the first tank death under 25N 4.2/4.6/4.0 and 25H A 5.4 a pull.
Costs: suppressers channelling (a median 1.50/1.39 a minute), suppresser life 17.5/18.7 s, her 80%
mark (25N 26 of 30), 25H zombie melee 7.3/7.5/7.0 a pull and zombie life 18.9/17.0 s.

**Questions for the user:** none; round 8's question 1 is answered by decision 53.

**Shared code:** none touched.
