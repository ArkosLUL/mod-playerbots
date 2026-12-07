# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`, suppressers in `--suppressers`,
abomination kills against their tanks in `--abominations`, add lives and their killers' age and
targeting in `--lives`, Gut Spray bystanders in `--spray`, damage dealers' live time per pick in
`--adds`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor. Suppressers (−10%
healing on her each) and, late, piled-up skeletons stall her at 75-95%. Each bot tank holds one
abomination and face-tanks any zombie meanwhile; damage dealers take abominations only under a tank,
so they pile up; once the tanks die, the loose abominations, worms and zombies cascade through the
raid. Zombies follow threat: at 25N each changes victim ~6.6 times, mostly to a healer healing or a
tank taunting, and one-shots a caster it turns on in reach. Heroic zombies run 8 yd/s (normal 5)
against a player's 7, so on heroic the kite holds only while a snare does. Worms (70k health at
25N, 112k at 25H, five per dead abomination) bite whoever they spawned on. On heroic, portal healers
carry Twisted Nightmares stacks between waves (never 40 s apart), and inside a dream the DoT matches
all the healing they get.

**Compositions on `ba0a7ffd7`** (10 pulls each; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | wipes 31-33, a kill with 2 | wipes 30-33 |
| B | wipes 29-31 | wipes 29-31 |
| C | wipes 31-32, kills with 3 and 4 | wipes 31-32 |

25N: a median 8:07 (3:47-9:23); she peaked at 55-100%, 80% in 21 of 30; the three kills, all clean,
are the first since `4f95646ef`. 25H: a median 6:21 (4:12-8:23), peak 55-70%. First tank death
median 25N 7:27, 25H 4:41.

**Open failures, ranked by deaths across the 60 pulls on `ba0a7ffd7`:**

1. Abomination melee, 637 (25N 286, 25H 351): held by none 238/278 (25N/25H), own tank 38/64,
   another tank 10/9. Damage dealers spent 7-12% of their live time on abominations, 15-27% on
   archmages. Decision 31 built in round 7.
2. Zombie melee, 366 (25N 150, 25H 216). 25N zombies lived 28 s (25H 17-19 s), their killers never
   targeted; ranged spent 12% of their time on them (25H 23%). Decision 26 at every difficulty
   (decision 30) built in round 7.
3. Worm melee, 212 (25N 95, 25H 117): killers 7-16 s old, never targeted. Kill order is the lever;
   decision 25 is in, and ranged now take zombies ahead of them.
4. Gut Spray, 154 (25N 75, 25H 79): down since round 6; 25H melee deaths to it unchanged (42 → 43),
   mostly in the cone.
5. 25N skeletons and archmages, mostly after 8:00: Lay Waste 81, archmage melee 63, Volley 52.
6. Twisted Nightmares, 50 (25H portal healers): shamans' halved by round 6, paladins' and druids' up.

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
  every difficulty: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10); worms before archmages (decision 25); ranged kill zombies right after the
suppressers (decision 26), at every difficulty (decision 30: a change runs everywhere unless its
mechanic is heroic-only or a window shows normal loses by it); abominations after the worms, ahead
of the archmages (decision 31). Done call: the loop's rule.

**Open questions:** none.

**Watch:** tank healing with one raid healer: by every tank death on `4f95646ef`, raid-duty effective
healing in its last 15 s was a median 0.00-0.14 of its health, all healing 0.53-0.96. Archmages are
now last: on `ba0a7ffd7` archmage melee 63/22 (25N/25H), Volley 52/25. Worms now behind zombies for
ranged: worm melee 95/117. Melee now on held abominations: Gut Spray melee bystander hits 189/227,
melee deaths to it 30/43. Acid Burst 6/16, with ranged now on 25N zombies. Twisted Nightmares by
class on `ba0a7ffd7`: paladin 18, druid 14, shaman 10, priest 9 (one build). Decision 30: if 25N
loses by zombies third across builds, they go back to heroic only.

## Round 7 (traces on `ba0a7ffd7`)

**Read:** w137 reports `w137-valithria-dreamwalker-25n-job1.md`, `-25h-job2.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition, `--spray`,
`--abominations`, `--lives`, peak health and first tank death, shamans' totem casts inside Dream
State, Twisted Nightmares deaths by class, and damage dealers' live time per `vd.target` pick (now
in `--adds`).

**Deaths a pull by mechanic:**

- 25N A: abomination 9.2, zombie 5.2, Lay Waste 2.9, Volley 2.7, worm 2.5, Gut Spray 2.5, archmage
  melee 1.9; B: 13.9, zombie 4.8, worm 3.1, Lay Waste 2.1, Gut Spray 2.0, archmage 1.8; C: 5.5,
  zombie 5.0, worm 3.9, Lay Waste 3.1, Gut Spray 3.0, archmage 2.6, Volley 1.6. Kills: iccn13 (A,
  2 deaths), iccn6 (C, 4), iccn9 (C, 3), at 7:50-8:06.
- 25H A: abomination 12.0, zombie 6.9, worm 3.8, Gut Spray 2.9, Twisted Nightmares 2.0, Volley 1.5;
  B: 13.0, zombie 6.9, worm 2.8, Gut Spray 2.6, Twisted Nightmares 1.5; C: 10.1, zombie 7.8, worm
  5.1, Gut Spray 2.4, Twisted Nightmares 1.6, Lay Waste 1.2.

**Previous fix (round 6): Gut Spray worked at 25N in every composition and at 25H A and C; the
totem block worked.**

- Gut Spray deaths a pull, `a0320f695` → `ba0a7ffd7`: 25N A 3.9 → 2.5, B 3.4 → 2.0, C 3.5 → 3.0;
  25H A 3.7 → 2.9, B 2.7 → 2.6, C 3.0 → 2.4. Melee bystander hits 25N 341 → 189 (A 60, B 64, C 65),
  25H 296 → 227 (78, 69, 80); bystander hits by place, 25N cone 200, core 49; 25H 198, 77. Melee
  deaths to it 25N 44 → 30, 25H 42 → 43. `vd.dodge spray` spans 4858 (25N), 3962 (25H).
- No damage cost on one build: abomination life median 25N 39 → 36/43/43 s (A/B/C), 25H 46 →
  36/38/46 s; abomination melee a pull 25N 9.3/11.7/9.1 → 9.2/13.9/5.5, 25H 11.9/11.2/10.2 →
  12.0/13.0/10.1.
- Totems: none of 3073 shaman totem casts fell inside Dream State (175 shaman dreams). Shamans'
  Twisted Nightmares deaths 20 → 10, but paladins' 12 → 18 and druids' 3 → 14, so the total held:
  47 → 50 (A 1.2 → 2.0, B 1.9 → 1.5, C 1.4 → 1.6).

**Picked: abomination melee (637) and zombie melee (366), through the user's kill-order answers:
decision 31, and decision 26 extended to normal by decision 30.**

- Abominations: 238/278 (25N/25H) of the deaths came from one nobody held, 38/64 from its own tank,
  10/9 from one another tank held. Damage dealers' live time per pick over the 30 pulls: 25N melee
  archmage 24%, abomination 12%; ranged archmage 24%, abomination 7%; 25H melee 27%, 11%; ranged
  15%, 8%. Abominations lived a median 36-46 s.
- Zombies at 25N: ranged spent 12% of their live time on them (25H 23%, where they rank third);
  they lived a median 28 s (25H 17-19 s), and their killers were 39-51 s old and never targeted
  (median share 0%; 25H 11-20%).
- Root cause: `TierOf` (`ValithriaTargets.cpp:40-59` on `ba0a7ffd7`) ranked a held abomination
  last (5, archmages 4) and a normal zombie last too (5, heroic 2).

**Fix:**

- `ValithriaTargets.cpp` `TierOf`: skeleton 0, suppresser 1, zombie 2, worm 3, abomination 4,
  archmage 5, at every difficulty. Zombies stay ranged only, abominations only once a tank holds
  them.
- Reader `--adds`: melee and ranged bots' live time per pick, each bot cut at its first death;
  `TIERS` in the new order; test updated.

**Next window should show:**

- 25N ranged time on zombies up from 12% toward 23%; 25N zombie life under 28 s; zombie melee under
  150 (25N A/B/C 5.2/4.8/5.0 a pull).
- Damage dealers' time on abominations above 7-12% and on archmages below 15-27%; abomination life
  under 36-46 s; abomination melee under 286 (25N) and 351 (25H), held by none under 238/278.
- Costs, read before any regression call: archmage melee 63/22, Volley 52/25, Mana Void, Column of
  Frost; worm melee 95/117, now behind zombies for ranged; Acid Burst 6/16; Gut Spray on melee, now
  on held abominations ahead of archmages (melee bystander hits 189/227, melee deaths to it 30/43).
  If 25N loses by zombies third across builds, decision 30 sends them back to heroic only.

**Questions for the user:** none.

**Shared code:** none touched.
