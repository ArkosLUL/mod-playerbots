# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`, suppressers in `--suppressers`,
abomination kills against their tanks in `--abominations`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds: `history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor. Suppressers (−10%
healing on her each) and, late, piled-up skeletons stall her at 75-85%. Each bot tank holds one
abomination; damage dealers take abominations last and only under a tank, so they live 35-50 s and
pile past two from ~6:30 at 25N; once the tanks die, the loose abominations, worms and zombies
cascade through the raid. 25N wipes at ~6:30-9:10 before she is
full; 25H wipes at 4:20-7:40 after zombies have picked off ~12 players one swing at a time (99k on
cloth). Heroic zombies run 8 yd/s (normal 5) against a player's 7, so on heroic the kite holds only
while a snare does. Worms (70k health at 25N, 112k at 25H, five per dead abomination) bite whoever
they spawned on.

**Compositions on `d98c29b4a`** (10 pulls each, every one a wipe; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | 30-33 | 32-33 |
| B | 30-31 | 29-31 |
| C | 31-32 | 31-33 |

25N: she peaked at 65-95%, reaching 80% in 18 of 30 pulls (A 7, B 4, C 7; medians 5:40, 6:21,
6:25); cascade (first five deaths inside 30 s) median A 7:00, B 6:48, C 7:44. 25H: 50-70%.

**Open failures, ranked by deaths across the 60 pulls on `d98c29b4a`:**

1. Abomination melee, 565 (25N 308, 25H 257). Kills: both tanks dead 92/116 (25N/25H), every live
   tank holding one 115/40, their own tank 44/41, held by a tank that was kiting a zombie 45/41
   (round 4's fix). Tanks' first death 25N 7:08, 25H 4:21 (median).
2. Zombie melee, 516 (25H 365, first deaths median 0:58; 25N 151). On 25H 222 of 268 damage-dealer
   kills were kiters; 158 of 234 heroic kiting kills had no snare cast on that zombie for 8 s;
   killers a median 29 s old. Question 2.
3. Worm melee, 351 (25N 171, 25H 180; 61 and 66 on `3a80eba9f`): the killing worms lived a median
   15-18 s with no bot targeting them. Question 1.
4. 25N archmages: melee 72, Volley 51 (36 and 34 on `3a80eba9f`, when they ranked first).
5. Gut Spray, 135.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer and three portal healers at 25; suppressers right after skeletons
  (archmages third, worms fourth): suppressers worked on `d98c29b4a` (fewer channelling, life 17 s
  from 23); her 60% and 70% marks unmoved, 80% earlier in A and B; costs on that one build: worm
  deaths tripled, archmage deaths up at 25N, first tank death 1:30 sooner at 25N and 0:40 at 25H.
- Round 4, a tank with an abomination assigned never kites: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10). Done call: the loop's rule.

**Open questions** (round 4, unanswered):

1. Worms ahead of archmages (skeleton, suppresser, worm, archmage)? Recommended: yes.
2. On heroic, zombies right after suppressers for ranged, instead of last? Recommended: yes.

**Watch:** tank healing with one raid healer: raid-duty healing on a tank in its last 15 s fell from
0.39-0.51 of its health on `3a80eba9f` to 0.16-0.18 on `d98c29b4a`.

## Round 4 (traces on `d98c29b4a`)

**Read:** w129 reports `w129-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls
each, one per pool). Over all 60 traces and w127's 60 on `3a80eba9f`: deaths by mechanic and
composition, health marks, suppressers per minute, add lives, the raid healer's mana; per add-melee
death the killer's age, the bots targeting it and the victim's healing; abomination kills against
`vd.tank` and `vd.kite`; tank deaths' damage and healing; heroic zombie kills' speed, snare age and
snare-class bots in reach. `postmortem --death 1`/`--bot Ichqai` on icch16 (`631_166_…1796660832`);
`--abominations` on iccn28 (`631_152_…1796660753`); `--waves` on iccn8 and icch1.

**Deaths a pull by mechanic:**

- 25N A: abomination 10.4, worm 7.4, zombie 4.9, Gut Spray 2.5, archmage 2.3; B: abomination 12.5,
  zombie 4.9, Gut Spray 3.2, worm 3.1, Lay Waste 1.7; C: abomination 7.9, worm 6.6, zombie 5.3,
  archmage 3.4, Volley 2.5.
- 25H A: zombie 12.5, abomination 8.9, worm 6.4, Gut Spray 1.9; B: 11.4, 8.2, worm 6.2, Gut Spray
  1.7; C: 12.6, 8.6, worm 5.4, Gut Spray 2.1.

**Previous fix (round 3): suppressers worked in every composition; her clock moved only at 80%.**

- Suppressers channelling on her, `3a80eba9f` → `d98c29b4a`: 25N over 7:00-8:00 A 3.2 → 2.7, B 4.4
  → 2.5, C 3.9 → 2.3; over 8:00-9:00 6.6 → 5.1, 7.3 → 3.8, 6.6 → 4.5; 25H over 5:00-6:00 3.0 → 2.1,
  3.1 → 1.8, 3.5 → 1.9. Killed ones' median life 25N 22.5-23.3 → 17.0-17.3 s, 25H 22.3-25.5 →
  16.9-18.0 s.
- Split as asked: one raid and three portal healers, three claims a wave. The lone raid healer's
  share under 5% mana: 25N A 4%, B 25%, C 14%; 25H A 5%, B 11%, C 9%.
- Her marks: 60% and 70% within 10 s of `3a80eba9f` in every 25N composition (A 2:38, 4:35; B 3:00,
  4:49; C 2:40, 4:47). 80% in A 6 → 7, B 3 → 4, C 8 → 7 of 10, medians A 6:30 → 5:40, B 7:50 →
  6:21, C 6:27 → 6:25. 25H peaks 55-65% → 50-70%.
- Costs, one build so no regression call: worm melee 25N 2.0 → 5.7 a pull, 25H 2.2 → 6.0 (killing
  worms' median age 9 → 15 s and 11 → 18 s; 160 of 171 and 174 of 180 had no bot targeting them).
  25N archmage melee 36 → 72, Volley 34 → 51. Deaths before the cascade 25N A 3.8 → 4.5, B 4.9 →
  6.3, C 3.2 → 5.6; cascade A 8:21 → 7:00, B 8:04 → 6:48, C 8:17 → 7:44. First tank death 25N 8:37
  → 7:08, 25H 4:59 → 4:21.

**Picked: abomination melee** (565, the most deaths; 25N 308, 25H 257).

- Kills by an abomination a live tank held, of anyone but that tank: 57 at 25N, 60 at 25H, the
  holder a median 24-25 yd off it. In 45 and 41 of them the holder was kiting a zombie (25N A 20,
  B 18, C 7; 25H A 18, B 12, C 11); tanks kited while holding one 18-38 s a pull at 25N, 14-17 s at
  25H.
- Root cause: `Kiting` (`ValithriaKite.cpp:80` as of `d98c29b4a`) exempted a tank only while
  `HoldsAbomination` (`ValithriaTanks.cpp:49-54`), true once the abomination's victim is the tank. A
  tank given an abomination still on someone else, with a zombie after it, kited the ring instead;
  the kite (emergency +5, an exclusive hold) outranks the taunt (raid +7) and the target action, so
  it never went for its abomination. iccn28: Icoeaa held one from 6:34.8 and kited a `ring cw` leg
  until 7:32 while it killed six, three of them healers.
- The rest is plan-level: both tanks dead (92, 116), more abominations than tanks (115, 40), the
  tank itself (44, 41).

**Fix** (`ValithriaKite.cpp`, `ValithriaTanks.*`):

- `OwnedAbomination`, the tank's assigned abomination while alive; `HoldsAbomination` and the taunt
  read it. `Kiting` exempts a tank with one assigned, on it yet or not, so the tank taunts it back or
  walks to it and face-tanks the zombie meanwhile, as the doc's ring-kite decision intends.
- Reader `--abominations` (not in `SUMMARY`): per abomination melee death, its own tank, held by
  another tank and that tank's kite leg, or held by none; the time tanks kited while holding one;
  test added.

**Next window should show:** `--abominations` kills while the holding tank kited near 0 (45 at 25N,
41 at 25H) and tanks' kiting while holding near 0 s (`vd.tank` lapses up to 0.5 s after its
abomination dies); kills by a held abomination of others well under 57 and 60. Watch, as costs:
tank deaths to zombie melee (the first tank death was a zombie's in 10 of 30 at 25N, 9 at 25H), the
first tank death (7:08, 4:21) and the cascade's start.

**Questions for the user:**

1. **Worms ahead of archmages?** Since worms rank after suppressers and archmages, their bites kill
   5.7 a pull at 25N and 6.0 at 25H (2.0 and 2.2 when they shared a tier with suppressers); the
   worms that kill have lived 15-18 s with no bot attacking them. A worm has 70k health at 25N (112k
   at 25H). Choice: skeleton, suppresser, worm, archmage, or keep archmages ahead of worms.
   Recommended: worms ahead; they die in seconds, archmages wait that long, suppressers keep their
   place.
2. **Heroic zombies earlier?** On 25H zombies kill ~12 a pull, nearly all while their victim kites: an
   8 yd/s zombie catches a 7 yd/s kiter whenever no snare holds (158 of 234 kiting kills had none
   cast for 8 s), and zombies live ~30 s because they rank last. Choice: on heroic, ranged take
   zombies right after suppressers (still ranged only), or keep them last. Recommended: right after
   suppressers on heroic; normal zombies (5 yd/s) stay last.

**Shared code:** none touched.
