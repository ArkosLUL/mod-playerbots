# Polish history: Algalon the Observer

Older rounds of [the polish log](../algalon.md), oldest first. Rounds up to 47:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/algalon.md`; round 48 was stopped without a commit.

## Round 49 (base 9c5770c57, judged on `9aed8c1b4`)

**Data.** The 30 baseline pulls, traces `603_150`-`603_183`, all read by script; single timelines of ~10 hides.

**The study's figures, checked** (phase 1 casts, `--bangcost`):

| | Big Bang 1 | 2 | 3 |
|---|---|---|---|
| Raid damage lost, study / here | 9.4 / 9.3 s | 8.8 / 8.7 s | 10.2 / 9.6 s |
| Last bot leaves him before the hit, median | 5.4 s | 4.9 s | 5.4 s |
| Melee in his reach 1 / 2 / 3 / 5 s after the phase | 6/23/42/60% | 7/33/56/84% | 10/41/58/75% |
| Stars off in the cast, bots outside at one | 64, 54 | 45, 84 | 64, 57 |
| Dead to stars in the cast | 0 | 12 | 2 |
| Dead to Cosmic Smash in the cast | 0 | 2 | 0 |
| Void Dark Matter deaths / back in a hole | 1 / 3 | 1 / 0 | 0 / 0 |

Two corrections. The study's 17 star deaths run to 4 s after the hit; up to the hit it is 14, which is also its limit.
And our melee don't stand by the hole in the void.

**Root causes**

1. In the void `dps assist` picks the Dark Matters (9,737 target samples against 1,125 of him), then `reach melee`, set
   behind and 68 Charges in 713 hides carry melee to them: a median 28.6, 20.5 and 20.3 yd from him at the strip.
2. A star due in the cast put at least 3 s on every hide margin (`UnderHideExtraMs`), though the first one dies only
   ~1.6 s before the hit. The forecast is good enough without it: read 2.5 s into the cast, 6 of 197 deaths came over
   0.5 s early, 2 over 1 s.

**The fix** (Algalon files only, two commits)

1. Node `algalon void return`: a phased melee dps out of the field walks to the nearest of 16 points 3 yd inside its
   reach of him, off holes and dying stars. Generic movers and charges are held meanwhile. No new coordinates: the
   points hang off his live position. Run over the baseline hides, 78/68/90% would be in reach as the phase drops.
2. The margin's extra is now 0 to 4 s, only what gets the raid in 1.5 s before the first star. The mean margin falls from
   5.6 to 3.7 s. Two things moved with it: a chased bot sharing a hole sets off 0.5 s behind the hiders' margin, and
   covers and personal buttons count a bot as caught outside from one field pulse (1 s) instead of 1.5 s, or they would
   be spent on a raid that is on time.

**The 1.5 s floor was not used.** Hiders are phased 0.57 s behind plan (median; p95 1.3 s). By that spread, bots outside
at a star go from ~108 to ~132 without a floor and ~115 with it. A star hit there kills 8%, so expect ~2 more deaths in
30 pulls, about 16, for 1.9 s more on him at each Big Bang against 1.2 s. That is close to the limit of 14: the next
window may well call for the floor.

**Next window should show** (30 pulls, `--bangcost`)

- Lost at most ~7 s at each Big Bang; the last bot leaving him 3.5-4 s before the hit.
- Melee in his reach: 60% or more 1 s after the phase, 75% or more at 2 s.
- Watch: Cosmic Smash dead in Big Bang 2's cast (2; bots are now unphased as its meteors land), hiders whose hole is
  closed in the cast (3 dead, `--caughtout`), covers pressed in the cast (15), a loose boss just after the hit.

**Back out**

- The void walk: more than 3 void Dark Matter deaths, or more than 3 bots back in a hole after the strip, in 30 pulls.
- The hide: more than 14 star deaths in the cast in 30 pulls. First the 1.5 s floor (the `0` in `UnderHideExtraMs`'s
  clamp becomes 1500), then the commit.

## Round 50 (window 213 on `d7cf9fb65`, 30 valid pulls)

**Verdict on round 49.** 21 kills of 30 (23), A 7, B 6, C 8 of 10, clean 16 (15), report median 6:14 (6:18), 383 deaths
(337). `--bangcost`, `9aed8c1b4` in brackets:

| | Big Bang 1 | 2 | 3 | Line |
|---|---|---|---|---|
| Raid damage lost, median | 6.5 s (9.5) | 7.0 s (8.6) | 9.4 s (9.7) | about 7 s: met twice |
| Melee in his reach at 1 / 2 s | 99 / 100% (6, 23) | 83 / 96% (7, 33) | 96 / 99% (11, 41) | 60 / 75%: met |

In the casts of all 30 pulls: star deaths 17 (14; back out over 14), void Dark Matter deaths 5 (2; back out over 3),
Cosmic Smash 9 (2), bots back in a hole 1. Eight of the nine wipes had such a death, all by Big Bang 2's cast. **Both back-outs are met.**

**Done by them:** the void walk's commit (`b86971650`) reverted; `UnderHideExtraMs` clamps to 1.5-4 s
(`ULDUAR_ALGALON_UNDER_HIDE_FLOOR_MS`), only with a star dying in the cast.

**Next window should show** (30 pulls): star deaths in the cast 14 or fewer, Cosmic Smash ones back near 2, the raid
damage lost under 9 s. More than 14 star deaths: revert `684b578a7` too.

**Verdict** (window 214, `f43c5bc90`, 30 pulls): 23 kills (21), A 8, B 7, C 8 of 10, 16 clean (16), median 6:16. Lost at
Big Bang 1-3 7.7, 8.2, 9.5 s. In the casts star deaths 17, Cosmic Smash 9, void Dark Matters 3 (5): the floor changed
neither. **Back-out met:** revert `684b578a7`, in the next build on the user's order.

## Round 51 (HEAD 3cb359172, judged on `f43c5bc90`, changed)

**Task.** Decision 409 c, the user's: take the later hide out; everyone leaves 3 s early again.

**Read.** Round 50's verdict (window 214, in [history](history/algalon.md)): both back-outs of round 49 met, the 1.5 s
floor changed neither.

**The fix.** `684b578a7` taken out by hand in `AlgalonCommon.h`, `AlgalonHide.cpp` and `AlgalonUnder.cpp`; all three equal
its parent, round 50's floor included. `git revert` conflicts in the boss doc. Back with it: the flat 3 s
(`ULDUAR_ALGALON_UNDER_HIDE_EXTRA_MS`), a chased bot setting off by the hiders' margin, and covers counting a bot as
caught outside from 1.5 s.

**Next window should show** (30 pulls, `--bangcost`; the build before round 49 / `f43c5bc90`)

- Star deaths in the casts 14 or fewer (14 / 17), Cosmic Smash near 2 (2 / 9), void Dark Matters near 2 (2 / 3).
- Raid damage lost at each Big Bang back at ~9 s (9.5, 8.6, 9.7 / 7.7, 8.2, 9.5): the price, not a failure.
- Kills 23 or more of 30 (23 / 23), each design 8 of 10 (A and C met it, B 7).

Cosmic Smash still at 9 clears the hide: then it came with something else in `d7cf9fb65`. Nothing to back out: the
round is itself a back-out.

**Verdict** (window 215, `0a1cfda74`, 30 pulls): 26 kills (23), A 10, B 7, C 9 of 10, 19 clean (16), median 6:19, 240
deaths. In the casts star deaths 11 (17; Big Bang 1-3: 3, 7, 1), Cosmic Smash 3 (9), void Dark Matters 1 (3). Raid damage
lost at Big Bang 1-3 9.6, 9.1, 10.0 s. The hide was what cost the bots; it stays 3 s early.

## Round 52 (HEAD `cd62b75f9`, judged on `f43c5bc90` and `0a1cfda74`, changed)

**Task.** `g-predict.PLAN.md` part 2: the shared predictive tank healing at Algalon. Shared code changed on its own: the
forecast reads the off hand too. He holds a weapon in each hand; Thorim, the Lich King and the other bosses planned for
it hold none there, so nothing changes for them.

**Read.** The 60 pulls of windows 214 and 215 (`--ahead --window`), `--bangcost` on window 215's 30, and a replay of heals
ahead and instants on all 60.

**The failure.** 47 times a tank went from 60% or more to dead in 4 s: 17 after Berserk, 6 to Big Bang, 1 in the holes, 23
to his melee before Berserk (22 in the reader, which wants half the damage his). His main hand takes up to 24-26k, his
off hand half, each every ~1.2 s, 55-65% land; Quantum Strike adds ~10k every 3-4.5 s with no timer. Tanks have 49-58k,
so two pairs of swings kill. A cast heal was under way at 47% of his hits, and at the first hit of 5 of the 22 deaths.

**The fix.** `Jobs/AlgalonPredict.cpp`, rows at `ACTION_RAID + 9.6` (spike) and `+ 9.5` (ahead).

- One healer ahead, a tank healer: paladin, druid, shaman, priest. All others answer spikes.
- Floor 25%, swings after the next at 0.6, nothing from Big Bang's cast to 3 s after it.
- Replay: 22 of 23 deaths outlived (17 on spikes alone), 17.7 casts a minute, 6.4 of them off the raid.

**Next window should show** (30 pulls, `algalon.py --ahead --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Pulls with a tank dead in 4 s to him before Berserk | 14 (11 of 30, then 3) | 3 of 30 at most | 7 or more |
| Kills | 49 (23, 26) | 26 of 30 at least | under 23 |
| His hits of 8k or more with a cast heal under way | 47% | 55% at least | - |
| Healer mana at +120 / +240 s | 61 / 43% | the same | under 50 / 33% |
| Raid deaths a minute to the first tank death | 0.59 | the same | over 0.80 |
| Pulls still fighting at Berserk | 26 | 13 of 30 or fewer | over 18 |

The last three say the heals cost the raid or the kill's pace: then the healer goes back to the raid and the spikes stay.
Star deaths in the casts (`--bangcost`) stay at 14 or fewer.

**Verdict** (windows 219, 225 and 231: `0cbe79887`, `5f85eeacb`, `f7be4cbe4`, 30 pulls each). It stays.

| | 219 | 225 | 231 | Line |
|---|---|---|---|---|
| Kills (A, B, C) | 26 (9, 7, 10) | 23 (8, 7, 8) | 19 (6, 6, 7) | aim 26, out under 23 |
| Pulls with a tank dead in 4 s before Berserk | 5 | - | 5 | aim 3, out at 7 |
| His hits with a cast heal under way | 57% | - | 57% | aim 55%: met |
| Healer mana at +120 / +240 s | 61 / 43% | - | 61 / 46% | met |
| Raid deaths a minute to the first tank death | 0.58 | - | 0.58 | met |
| Pulls still fighting at Berserk | 10 | - | 14 | aim 13, out over 18 |

The kills line was met in 231 alone, and the round is not why: 219 healed the same and killed 26. What else differed is in
[the log's round 53](../algalon.md).
