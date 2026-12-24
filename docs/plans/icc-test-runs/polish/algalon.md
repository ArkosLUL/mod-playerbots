# Polish log: Algalon the Observer (25-man, no hard mode)

Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`, pools `uld1`-
`uld30` (design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then
`--deaths`, `--bangcost`; `--help` for the rest; `--verdict` takes ~90 s a pull, so run pulls in parallel), tests in
`tools/botobs/tests/test_algalon.py`. Mechanics and decisions: `docs/raids/ulduar/algalon.md`. Rounds up to 47: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/algalon.md` and `.../polish/history/algalon.md`; round 48 was stopped
without a commit; rounds 49 and 50: [history](history/algalon.md).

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

**Status on `f43c5bc90`** (30 pulls, round 51 not in it): 23 kills, A 8, B 7, C 8 of 10; 16 clean (5 deaths or fewer);
median 6:16. The build before round 49, `9aed8c1b4`, whose hide round 51 brings back: 23 kills, A 9, B 6, C 8; 15 clean.
Its deaths before Berserk, 189 by nearest cause: star explosions 85, Algalon on the tank 28, Barrage 26, Algalon loose
21, Cosmic Smash 18, Black Hole 6, Big Bang 4, void Dark Matters 3.

**Open failures, ranked**

1. Berserk with 6-18% left: 5 of 7 wipes on `9aed8c1b4`. Each had lost 6 bots or more by then, mostly to stars, so it
   is a damage problem. Rounds 49 and 50 bought ~2 s a Big Bang and paid for them in deaths; proposal 22 (two tanks,
   below) is next.
2. Star explosions: 85 dead, 14 of them inside a Big Bang's cast (12 at Big Bang 2).
3. Raid gone before Berserk: 2 of 7.
4. Swap tank deaths and Barrage: no bug found (r40).

Leads, not picked: the no-clear fallback opens a `deadline` kill the keep test drops next tick; a star within 7 yd of a
hunter finisher stops its shots; battle-rezzed bots lack raid buffs; Big Bang 2 is overbooked (its stars need ~60 s of
the five members' 44); core `ChaseMovementGenerator` keeps the cannot-reach flag with the target in reach; shared
`UsePotionAction::isPossible` misses the potion lockout. From round 49:

- A hider already in its hole but not yet phased can be walked out again by a lower node (11 of ~1,900 hiders, 3 of
  them on `wait`; e.g. `603_150` Uldzax, Big Bang 1).
- After the strip the raid targets him again a median 0.75 s late.

**Fixes in place** (held unless said)

| Round | Fix |
|---|---|
| 1-3 | A dropped star keeps its slope 4 s; no due kill within 16 s of a hit with anyone under the line |
| 4-5 | Constellations up to 7.5 yd count as low; two holes kept out of the kite (Q4 a) |
| 6 | A released star draining into the cast stretches the hide past its flat 3 s |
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
| 49, 50 | Melee walk back in the void: out (r50). Hide without the flat 3 s, then with a 1.5 s floor: out (r51) |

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
- A later hide (`684b578a7`; margin 5.6 s down to 3.7, then a 1.5 s floor): Big Bang 1-3 cost 6.5-9.5 s of damage instead
  of 8.6-9.7, but star deaths in the casts went 14 → 17 and Cosmic Smash 2 → 9 in 30 pulls, with and without the floor.
- Phased melee walking back to him (`b86971650`): void Dark Matter deaths 2 → 5.

**User answers in force**

- Decision 409 c (2026-12-24): the later hide goes, everyone leaves 3 s early again. With it both halves of the Ulduar
  speedrun study's proposal 14 are out. The study's melee opener and meteor distance are not agreed.
- Proposal 22 (2026-12-23), as a try: two tanks and 19 damage dealers. It was to wait for round 49's hide to pass a
  window; the orchestrator orders it.
- Done rule (2026-11-28): 8 of 10 kills per design on one build, whatever the deaths; the stuck rule stands (waivers Q8
  and Q9 are spent).
- Four healers at 25 (Q2). Tank druids stay bears in every boss fight (Q5).
- Q4 (a) and (b), Q6, Q7, Q10, Q11, Q13, Q14 (b), Q15 (a), Q16 (a), Q17 (a): built, in the table above; the wording is
  in the round 47 log. Q12 (healers after the first healer death) was never answered.
- Never spend damage dealers on wanding stars down.

**Done** (the user, 2026-11-30: "Algalon is good enough") on `b59b5c059`: kills 17, 16, 14 of 20. Reopened for kill time
only.

**Open questions.** None.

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
