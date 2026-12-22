# Polish log: Northrend Beasts (25H)

Trace slug `northrend-beasts` (files `649_*_gormok-the-impaler_*`), raid `toc`, scenario `totc-beasts`,
pools `toc1`-`toc30` (design A/B/C by (n-1) mod 3). Reader `tools/botobs/bosses/northrend_beasts.py`,
tests `tools/botobs/tests/test_northrend_beasts.py`. Mechanics and the whole plan:
`docs/raids/trial-of-the-crusader/northrend-beasts.md`. Rounds 1-5:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/northrend-beasts.md` and its `history/`.

## State

**Fight model.** Heroic runs on timers from Gormok's attack: worms at 164.8 s, Icehowl at 351.3 s,
Berserk on every live beast at 520 s. A kill before a timer starts the next beast's scene at once: 15 s
of walk-in before the worms, 11.5 s before Icehowl, with nothing to hit but what the last beast left.
Gormok: Impale stacks on his tank (swap at 3), Stomp (casters past 20 yd), a snobold thrown at a player
every 21 s, four in all. Worms: Spew and Slime Pools from the mobile one, Sprays (Toxin or Bile) and
Sweep from the other; the last one alive enrages. Icehowl: Whirl, Butt, Arctic Breath, the charge, 15 s
stunned at +100% damage taken after a clean one, Frothing Rage after a missed one.

**What kills raids.** Nothing wipes them. 25H on `9aed8c1b4`: 40 deaths in 30 pulls, by Acidmaw's swings
11, Icehowl's 10, Dreadscale's 9, Burning Bile 4, Slime Pool 2, and Crash, Impale, Spew and Bite 1 each.

**Compositions** (25H, `9aed8c1b4`): A 10 of 10 clean, B 9, C 10; 30 kills of 30, median 6:44.

**Done call.** Polished at 25H on r3, passed the 10H check on r4, done again on r5. Reopened 2026-12-22
for decisions 396 and 397 only: the stop rules don't apply, and no other mechanic is picked.

**Open failures, ranked** (none picked since r4).

1. Worm holders die: Acidmaw's under Toxin, Bite and Spew; the enraged last worm's; the mobile holder
   with Bile. Needs a healing and defensive read.
2. A Spray-Toxined ranged with no runner for 34.8 s.
3. Impale on a Gormok tank (4 stacks at 1:54; 1 stack after a 21.5k swing).
4. Melee walk across the room to a ranged or healer rider's snobold; the carrier walks it in meanwhile.
   Untested whether it costs. Round 6 leaves fewer of those walks.

**Fixes in place.** All held in the last window that measured them.

- r1 Spew cones in the walk path test, `spew reach guard`, charge guard from his jump.
- r2 no taunt or drag by the mobile holder while its worm spews at another tank; Spew escape to 57.5 yd.
- r3 `detour` tier for run and cure walks, `release cure` off a Spray dodge.
- r4 worm threat brake at 90% of the holder's threat, resume under 80%.
- r5 ranged snobold picks in spell range only, ranged DPS hold through the daze: works (no ranged
  `reach spell` walk on a snobold pick with Gormok up, ranged moving a median 0% of a daze, the first
  breath after a daze freezing 5.6).
- r6 the last two snobolds left for the walk-in, lust and cooldowns from the daze's start: holds, the kill
  13 s sooner (window 210, below).

**User answers in force.** No one-tanking Gormok with Hand of Protection and a fixate taunt; the Impale
reset goes to a bot or human tank; no external on a Frothing Rage victim; ranged stay on their spots
instead of walking to a far snobold; in the daze, damage him as soon as he is in reach. Decision 396: the
last two snobolds wait for Gormok's death unless one rides a healer. Decision 397: lust and cooldowns as
soon as he is stunned, in the Beasts strategy itself, no shared file touched.

**Tried and rejected.** r3: no drag on a thin threat lead or while snared (trades pools under the melee
for the hold); the r4 brake answered the swings instead. Not agreed, so not built: every other proposal
of `docs/plans/toc-speedrun-study/facts/northrend-beasts.md`.

**Open questions.** None.

## Round 6 (2026-12-22, decisions 396 and 397)

**Data.** The 30 pulls on `9aed8c1b4` (`649_410` to `649_441`), all 96 Beasts traces on disk for the
snobold ends, the core script. Every trace is 25H: there is no 10H, 25N or 10N pull to check the numbers
on, so they rest on shares that carry over. A snobold is 6.2/6.2/7.0/7.1% of Gormok's health on
10N/25N/10H/25H, and his health and the raid's damage scale together.

**Verdict on r5.** Holds, figures above.

**Decision 396** (`35b83c6d7`; `Gormok/Jobs/GormokSnobolds.cpp` `LeavesLastSnobolds`,
`BringsSnoboldToMelee`, numbers in `GormokCommon.h`).

- Today: he dies at 105.4 s with four snobolds dead in 24 of 30 pulls. The third is thrown at 67 s with
  him at 30-39%, the fourth at 88 s at 10-22%.
- In four of the pulls (`649_412`, `_419`, `_425`, `_428`) one ejected snobold lived 7.9 to 9.3 s past
  him: every duty tank still stood on its worm spot at about +14 s, the worms attacked at +15.0 to +16.4,
  nobody died up to 20 s into them and the healers' mana was the same (75% against 76%). So the last
  snobold has to be dead by about +9 s.
- Built: with two or fewer alive and him at 45% or less, DPS stay on him unless a healer carries one.
  Melee turn to one within his melee at 9%; a ranged rider walks it in from 14%. Once he is dead a loose
  one counts as a pick too, last.
- Expected: Gormok dead at about 98 s, the last snobold at about +9 s, the kill 7-8 s sooner.

**Decision 397** (`71aa29a90`; `Icehowl/Jobs/IcehowlDaze.cpp`, nodes `icehowl daze lust` and `icehowl
daze burst`).

- Today: lust at +3.5 s in the first daze (3.0-4.4), a DPS bot's first cooldown at a median +5.7 s, none
  within 2 s; he loses 23.6% of his health in it. The base gate waits for a tank to hold him, and nobody
  does right after the charge.
- Built: two nodes that cast lust, then each class's cooldowns, on their own. They stay out of the shared
  burst gate, which neither changes nor sees them. The rotation keeps Army of the Dead, Readiness, Fire
  Elemental Totem, potions and the tanks' cooldowns.
- Expected: lust within 1.5 s and the median first cooldown within 2 s; about 2 s off the kill.

**Retunes with their back-outs.**

- 396 as a whole goes if a snobold is alive when the worms attack in more than 6 of 30 pulls, if anyone
  dies between Gormok's death and 20 s into the worms in more than 2 pulls (0 today), or if the worm stage
  passes a 150 s median (146.6 today).
- Melee turn to a snobold at 9%: 12% if the last one dies later than +11 s in the median pull.
- 397 as a whole goes if lust lands outside a daze in any pull, if it isn't under 2 s in at least 25 of
  30, or if he loses no more in the first daze than today's 23.6%.
- Both go if total deaths pass 50 in 30 pulls (40 today) with the extra ones at those moments.

**Reader.** `--snobold`: his health at each throw, the snobolds alive at his death, when the last one died
and the worms attacked. `--charge`: per daze the seconds to lust and to the DPS bots' cooldowns and his
health at both ends, then every lust. Death Wish and Recklessness count from their `cast` rows, since
their actions report failure; no warrior in the 30 pulls cast either, so today's figures stand.

**Next window should show** (25H, 30 pulls): one or two snobolds alive at his death in most pulls, the last
one dead by +11 s, his death near 98 s; `burst` lines with lust under 1.5 s; a median kill near 6:34, clean
in at least 8 of 10 per composition.

**Window 210** (`9840f4b4f`, 25H, 30 kills of 30): median 6:31 from 6:44, 26 deaths from 40, clean 10/9/10. He
dies at 97.2 s with one snobold alive in 17 pulls and two in 13, the last one dead by +6.0 s (at most +11.3), none
alive at the worms' attack (+15.2), one pull with a death in between, worm stage 144.3 s. Lust at +0.1 s, 30 of 30
under 2 s, first cooldown at +1.1, first daze 26.9% of his health. No back-out fires, both decisions stay.

**Met on the way, not built.** The Fire Bomb dodge scans only while Gormok fights, so the first bomb of a
snobold ejected at his death (1-12 s in, up to 6.2k within 8 yd) isn't dodged. It needs one still on him
as he dies: none once the fourth is thrown at 88 s, unless a throw missed.

**New coordinates for navprobe.** None. **Shared code.** None changed.
