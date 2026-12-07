# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`, suppressers in `--suppressers`,
abomination kills against their tanks in `--abominations`, add lives and their killers' age and
targeting in `--lives`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor. Suppressers (−10%
healing on her each) and, late, piled-up skeletons stall her at 75-85%. Each bot tank holds one
abomination and face-tanks any zombie meanwhile; damage dealers take abominations last and only under
a tank, so they live 26-53 s and pile past two from ~6:30 at 25N; once the tanks die, the loose
abominations, worms and zombies cascade through the raid. 25N wipes at ~6:20-9:25 unless she
fills; 25H wipes at 3:15-7:25 after zombies have picked off ~12 players one swing at a time (99k on
cloth). Heroic zombies run 8 yd/s (normal 5) against a player's 7, so on heroic the kite holds only
while a snare does. Worms (70k health at 25N, 112k at 25H, five per dead abomination) bite whoever
they spawned on.

**Compositions on `4f95646ef`** (10 pulls each; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | 30-33, all wipes | 31-33, all wipes |
| B | 30-31, all wipes | 29-31, all wipes |
| C | 31-32, kills at 5 (iccn3, clean) and 23 (iccn24) | 31-32, all wipes |

25N: she peaked at 65-100%, reaching 80% in 18 of 30 (A 9, B 3, C 6; medians 5:47, 6:22, 5:54).
25H: 55-65%. First tank death median 25N 6:49, 25H 3:47.

**Open failures, ranked by deaths across the 60 pulls on `4f95646ef`:**

1. Abomination melee, 573 (25N 315, 25H 258): own tank 43/57 (25N/25H), held by another tank 9/15,
   held by none 263/186, of which after both tanks' first deaths 162/150 and while every live tank
   held one 101/36. None with a tank free. First tank death to abomination melee in 10 of 30 at 25N,
   17 at 25H. Plan-level: question 1.
2. Zombie melee, 504 (25H 357, 11.9 a pull; 25N 147). Heroic killers 27-32 s old, targeted by a bot
   a median 8-22% of their samples, 111 never. Round 5 (decision 26).
3. Worm melee, 314 (25N 143, 25H 171): killers 12-18 s old, 275 of 314 never targeted. Round 5
   (decision 25).
4. Gut Spray, 157 (25N 93, 25H 64).
5. 25N skeletons and archmages: Lay Waste 58, archmage melee 49, Volley 47.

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
- Round 5, worms before archmages; on heroic, ranged take zombies right after suppressers: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10); worms before archmages (decision 25); on heroic, ranged kill zombies right after the
suppressers (decision 26). Done call: the loop's rule.

**Open questions** (round 5):

1. Abominations ahead of archmages? Recommended: yes, at both difficulties.

**Watch:** tank healing with one raid healer: by every tank death on `4f95646ef`, raid-duty effective
healing in its last 15 s was a median 0.00-0.14 of its health, all healing 0.53-0.96.

## Round 5 (traces on `4f95646ef`)

**Read:** w131 reports `w131-valithria-dreamwalker-25n-job3.md`, `-25h-job4.md` (30 valid pulls
each, one per pool), and w129's 60 on `d98c29b4a` for the verdict. Over each build's 60 traces:
deaths by mechanic per composition, `--abominations`, loose abomination kills against the tanks'
first deaths, first tank death and its mechanic, her marks. On `4f95646ef` also `--lives` per
composition, the adds up at each worm and zombie kill, healing on tanks in their last 15 s, and
`vd.target` time by role; `--lives` on iccn2 (`631_67_…1796666818`) and icch4 (`631_64_…1796666843`).

**Deaths a pull by mechanic:**

- 25N A: abomination 10.7, worm 5.1, zombie 4.4, Gut Spray 3.3, Lay Waste 2.4, Volley 2.2; B: 12.0,
  worm 5.2, zombie 4.4, Gut Spray 2.7, Volley 1.8; C: 8.8, zombie 5.9, worm 4.0, Gut Spray 3.3, Lay
  Waste 2.6.
- 25H A: zombie 12.6, abomination 9.2, worm 5.2, Gut Spray 1.8; B: zombie 9.5, 8.3, worm 7.0, Gut
  Spray 2.6; C: zombie 13.6, 8.3, worm 4.9, Gut Spray 2.0.

**Previous fix (round 4): worked in every composition.**

- Kills by an abomination whose holding tank kited a zombie, `d98c29b4a` → `4f95646ef`: 25N A 20 →
  0, B 18 → 0, C 7 → 0; 25H A 18 → 0, B 12 → 0, C 11 → 0. Tanks' kiting while holding one, median a
  pull: 25N 21.2, 20.8, 7.8 s → 0.1, 0.1, 0.3 s (max 0.6, the `vd.tank` lapse); 25H 11.0, 6.9, 6.0 s
  → 0.1 s.
- Kills of others by an abomination a live tank held: 25N 57 → 9, 25H 60 → 15.
- Costs, one build so no regression call: abomination deaths a pull unchanged (25N 10.3 → 10.5, 25H
  8.6 → 8.6); held by none 207 → 263 and 156 → 186; own-tank kills 44 → 43 and 41 → 57; first tank
  death to abomination melee 8 → 10 of 30 at 25N, 4 → 17 at 25H, to a zombie 10 → 5 and 9 → 7.
- Her 80% mark at 25N in A 7 → 9, B 4 → 3, C 7 → 6 of 10; two kills (C). 25H peaks 50-70% → 55-65%.

**Picked: worm melee (314) and heroic zombie melee (357)**, as plan decisions 25 and 26 answer
round 4's questions; abominations rank first but are plan-level (question 1).

- Worms (`--lives`): killers a median 12-18 s old per composition; 124 of 143 at 25N and 151 of 171
  at 25H never targeted by a bot; all worms lived a median 6-11 s. An archmage was up at 126 and 151
  of those kills; no skeleton or suppresser at 17 and 38.
- Heroic zombies: killers 27-32 s old, a bot had them targeted a median 8-22% of their samples, 111
  of 357 never; zombies lived 26-30 s. No skeleton or suppresser was up at 150 of the 357 kills.
- Root cause: `TierOf` (`ValithriaTargets.cpp:37-55` as of `4f95646ef`) ranked archmages (2) ahead
  of worms (3) and zombies last with abominations (4).

**Fix** (`ValithriaTargets.cpp`): `TierOf(entry, heroic)`: skeleton 0, suppresser 1, worm 3,
archmage 4, abomination 5; a zombie 2 on heroic, else 5 beside abominations. Melee still never take
a zombie, so on heroic only ranged move to them; review added: nobody takes a zombie at 1 health,
already bursting. Reader `--lives` (not in `SUMMARY`): per add kind its median life, its melee
kills, the killer's age and the share of its samples a bot targeted it; test added.

**Next window should show:** worm killers targeted above 0% in `--lives` and worm melee under 4.8 a
pull at 25N and 5.7 at 25H, at least the kills with no skeleton or suppresser up (17, 38) gone; on
25H zombies living and their killers aged under 26-32 s, targeted above 8-22%, zombie melee under
11.9 a pull. Watch, as costs: 25N archmage deaths (melee 49, Volley 47, Column 6, Mana Void 6) and
heroic Acid Burst deaths (5), since more zombies now burst beside their kiter.

**Question for the user:**

1. **Abominations ahead of archmages?** Abominations kill the most (10.5 a pull at 25N, 8.6 at 25H)
   and live 26-53 s under a tank, because damage dealers take them last: melee spend 11-14% of their
   time on them and 26-27% on archmages. Two tanks (decision 7) can't hold a third: 137 kills came
   while every live tank held one, and abomination melee made 10 of 30 first tank deaths at 25N and
   17 at 25H, ahead of the cascade (312 kills after both tanks' first deaths). Archmages kill ~3.6 a
   pull at 25N (melee, Volley, Column, Mana Void), ~0.6 at 25H. Choice: damage dealers take a
   tank-held abomination right after worms (skeleton, suppresser, worm, abomination, archmage;
   heroic zombies stay third for ranged), or keep it last. Recommended: ahead, at both difficulties;
   the costs are each abomination's five worms sooner, which now rank above it, and archmages casting
   longer.

**Shared code:** none touched.
