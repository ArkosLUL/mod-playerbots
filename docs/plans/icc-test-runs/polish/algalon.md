# Polish log: Algalon the Observer (25-man, no hard mode)

Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`, pools `uld1`-
`uld30` (design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then
`--deaths`, `--bangcost`; `--help` for the rest; `--verdict` takes ~90 s a pull, so run pulls in parallel), tests in
`tools/botobs/tests/test_algalon.py`. Mechanics and decisions: `docs/raids/ulduar/algalon.md`. Rounds up to 47: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/algalon.md` and `.../polish/history/algalon.md`; round 48 was stopped
without a commit.

## State

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk 360 s after phase 1 starts (P1 + 360), Ascend at P1 + 480.
Big Bang every 90.5 s (hits at P1 + 98, 188.5, 279, 369.5; 8 s cast, he stands still in it and 3 s after), soaked by a
Dispersion priest while the raid hides in holes; 64445 strips the phase 1 s after the hit, else a bot stays phased 10 s.
Meteors every 25.5 s from P1 + 30.9: Big Bang 2 has one in its cast (hit − 4.6) and one 22 s before it. Star waves every
60 s from P1 + 16.5 top up to four alive; a star drains 1 %/s. Most stars are timed to die in hit − 4 .. hit + 0.6,
while the raid is phased (under-stars); the rest are killed one at a time, 8 s apart (paced), each for 10-18k on
everyone unphased. The third tank (the handler) kites constellations into spare holes. Big Bang 2's approach is the
crowded one: a meteor, wave 3, a second meteor, wave 2's leftover, the pair star and two or three under-stars.

**What kills a raid.** Phase 2 takes 51-58 s, so phase 1 must end by ~305 s. Each damage dealer dead in its first half
costs 8-10 s, each Big Bang ~9 s. From Berserk on the raid still takes 2-4% off him. A break starts in Big Bang 2 or
with a healer dying; then swap tanks, Barrage and paced stars.

**Status on `9aed8c1b4`** (30 pulls, before round 49):

| Design | Kills | Clean (5 deaths or fewer) | Median kill, from P1 | Wipes |
|---|---|---|---|---|
| A | 9 of 10 | 5 | 5:53 | uld1 8.9% |
| B | 6 of 10 | 3 | 5:55 | uld2 8.2%, uld17 13%, uld20 23%, uld26 2.9% |
| C | 8 of 10 | 7 | 5:46 | uld12 10%, uld30 36% |

Before Berserk 189 died: star explosions 85, Algalon on the tank 28, Barrage 26, Algalon loose 21, Cosmic Smash 18,
Black Hole 6, Big Bang 4, void Dark Matters 3 (by nearest cause).

**Open failures, ranked**

1. Berserk with 6-18% left: 5 of 7 wipes. Each had lost 6 bots or more by then, mostly to stars, so it is a damage
   problem. Round 49 aims at it; proposal 22 (two tanks, below) is next.
2. Star explosions: 85 dead, 14 of them inside a Big Bang's cast (12 at Big Bang 2).
3. Raid gone before Berserk: B uld20, C uld30 (5:08).
4. Swap tank deaths and Barrage: no bug found (r40).

Leads, not picked: the no-clear fallback opens a `deadline` kill the keep test drops next tick; a star within 7 yd of a
hunter finisher stops its shots; battle-rezzed bots lack raid buffs; Big Bang 2 is overbooked (its stars need ~60 s of
the five members' 44); core `ChaseMovementGenerator` keeps the cannot-reach flag with the target in reach; shared
`UsePotionAction::isPossible` misses the potion lockout. New in round 49:

- A hider already in its hole but not yet phased can be walked out again by a lower node (11 of ~1,900 hiders, 3 of
  them on `wait`; e.g. `603_150` Uldzax, Big Bang 1).
- After the strip the raid targets him again a median 0.75 s late.

**Fixes in place** (held unless said)

| Round | Fix |
|---|---|
| 1-3 | A dropped star keeps its slope 4 s; no due kill within 16 s of a hit with anyone under the line |
| 4-5 | Constellations up to 7.5 yd count as low; two holes kept out of the kite (Q4 a) |
| 6 | A released star draining into the cast stretches the hide (round 49 keeps this, drops the flat 3 s) |
| 7, 8 | No kill 5-10 s after an impact with anyone under; the ranged team 12-28 yd off its star |
| 9, 10 | Casts on a left under-star are cut; Revenge and pets' area casts held near stars |
| 11 | The swap tank not holding him taunts constellations off healers (Q4 b) |
| 12, 16, 18 | One finisher takes an under-star's last ticks, handed off at 2.5 ticks a team member |
| 13, 34 | The tick breaks a spent Ice Block, and a cast for a due personal button (partly held) |
| 15 | Two more ranged on the 25-man star team before Big Bang 2 (Q6) |
| 17, 21, 22 | The melee spot; Smash dodged inside his reach first (partly); `nearhole` only at walk + 3 s |
| 19, 32 | The handler's taunt lines and constellation paths keep off raid holes |
| 20, 33 | The tick breaks a hider's cast with its slack gone; a meteor dodge drops a stale hide walk |
| 23 | The pair star: the swap tanks' own hole (Q7) |
| 26, 27 | `late` releases take the stars with most left; Big Bang n's plan starts on the last one's speed |
| 29-31 | Chased bots hide last, or in their own hole (Q10) |
| 35, 39, 43 | 2 tank healers at 3 alive (Q11); healers healed first (Q13), the raid before a paced star (Q15) |
| 36, 37 | No second potion; Hand of Protection held round Big Bang |
| 41, 42, 44 | Wave 2's star killed as wave 3 rises (Q14 b), waiting for raid health, never dropped for a meteor |
| 45 | Judgement of Light, cover and presses in the void, the last one out soaks |
| 46 | The paladin hold at Berserk (Q16): 7 pulls, 5.3-7.1 s each, 2-3% taken off him after it. Two kills from 4.2 and 4.6%, five wipes from 5.0% and up |
| 47 | Finish helpers (Q17): 2 of 17 late Big Bang 2 finishes above their band, 1 dead (was 16 of 105). Step-out: he regenerated in no pull but uld1, 3 s before its end. Rebirth form: 9 of 10 druids of design B rezzed, the tenth never had a corpse in reach |
| 49 | Melee walk back in the void: out (round 50). Hide without the flat 3 s: kept with a 1.5 s floor, not judged yet |

**Tried and rejected**

- Finishing stars under 15% inside the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow. DoTs on stars: 6 of 7 under-stars went off early.
- A second wave 3 leftover inside the gap: it lands 8-11 s after the first.
- A longer meteor blackout: it moves every due kill.
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast.
- Capping the hand-off at what the finisher alone does by cast − 3 s: 2 wipes.
- Opening the under window later than hit − 4: the stars die no later.
- A Divine Shield hold in his reach at the Phase Punch 3 s after he moves: it pierces.
- Dropping every hide walk on a role change: eight melee phased early.

**User answers in force**

- Proposal 14 of the Ulduar speedrun study (2026-12-23): the hide keeps to the star forecast without the flat 3 s (its
  other half, phased melee walking back to him, met its back-out). The study's melee opener and meteor distance are not agreed.
- Proposal 22 (2026-12-23), as a try in round two, once the hide of round 49 has passed a window: two tanks and 19 damage dealers.
- Done rule (2026-11-28): 8 of 10 kills per design on one build, whatever the deaths; the stuck rule stands (waivers Q8
  and Q9 are spent).
- Four healers at 25 (Q2). Tank druids stay bears in every boss fight (Q5).
- Q4 (a) and (b), Q6, Q7, Q10, Q11, Q13, Q14 (b), Q15 (a), Q16 (a), Q17 (a): built, in the table above; the wording is
  in the round 47 log. Q12 (healers after the first healer death) was never answered.
- Never spend damage dealers on wanding stars down.

**Done** (the user, 2026-11-30: "Algalon is good enough") on `b59b5c059`: kills 17, 16, 14 of 20. Reopened for kill time
only.

**Open questions.** None.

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
