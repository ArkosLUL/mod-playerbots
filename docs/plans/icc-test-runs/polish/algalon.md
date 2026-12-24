# Polish log: Algalon the Observer (25-man, no hard mode)

Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`, pools `uld1`-
`uld30` (design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then
`--deaths`, `--bangcost`, `--ahead`; `--help` for the rest; `--verdict` takes ~90 s a pull, so run pulls in parallel), tests in
`tools/botobs/tests/test_algalon.py`. Mechanics and decisions: `docs/raids/ulduar/algalon.md`. Rounds up to 47: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/algalon.md` and `.../polish/history/algalon.md`; round 48 was stopped
without a commit; rounds 49 to 51: [history](history/algalon.md).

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

**Status on `0a1cfda74`** (30 pulls, round 51 in it, 52 not): 26 kills, A 10, B 7, C 9 of 10; 19 clean (5 deaths or
fewer); median 6:19, 240 deaths. By killing blow: Algalon's melee 116 (in 12 pulls, median 5:52), Barrage 44, star
explosions 24, Cosmic Smash 22, Big Bang 10, Quantum Strike 8, Hand of Sacrifice 6, Black Hole 4. The build before,
`f43c5bc90`, with the later hide: 23 kills, A 8, B 7, C 8; 16 clean; 6:16.

**Open failures, ranked**

1. Berserk with 6-18% left: 5 of 7 wipes on `9aed8c1b4`. Each had lost 6 bots or more by then, mostly to stars, so it
   is a damage problem. Rounds 49 and 50 bought ~2 s a Big Bang and paid for them in deaths; proposal 22 (two tanks,
   below) is next.
2. Star explosions: 85 dead, 14 of them inside a Big Bang's cast (12 at Big Bang 2); 11 in the casts on `0a1cfda74`.
3. Raid gone before Berserk: 2 of 7.
4. Swap tanks dead from 60% or more within 4 s: 22 deaths before Berserk in 14 of 60 pulls (`--ahead --window`). Round
   52 answers them.
5. Barrage: no bug found (r40).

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
| 51 | Everyone leaves 3 s early again: held, star deaths in the casts 11 (17), Cosmic Smash 3 (9) |
| 52 | Heals timed to his swings: not yet played |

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

- In replays (60 pulls, r52), of heals ahead: a second healer (14 casts a minute off the raid against 6, no tank more),
  a 40% floor (20 of 23 against 22, 8.5 casts a minute), reading his main hand only (20 of 23).

**User answers in force**

- Decisions 414 and 415 (2026-12-24): heal his tank before the hits land, his melee on the tank holding him, not while
  the raid is in the holes nor on the bot staying for Big Bang.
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

**Verdict on round 51** (window 215, `0a1cfda74`): every line met but B's 8 kills (7). It is in the
[history](history/algalon.md).
