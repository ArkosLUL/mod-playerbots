# Polish log: Algalon the Observer (25-man, no hard mode)

Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`, pools `uld1`-
`uld30` (design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then
`--deaths`, `--bangcost`, `--ahead`, `--turns`, `--upkeep`; `--help` for the rest; `--verdict` takes ~90 s a pull, so
run pulls in parallel), tests in `tools/botobs/tests/test_algalon.py`. Mechanics and decisions:
`docs/raids/ulduar/algalon.md`. Rounds up to 47: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/algalon.md` and
`.../polish/history/algalon.md`; round 48 was stopped without a commit; rounds 49 to 53: [history](history/algalon.md).

## State

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk 360 s after phase 1 starts (P1 + 360), Ascend at P1 + 480.
Big Bang every 90.5 s (hits at P1 + 98, 188.5, 279, 369.5; 8 s cast, he stands still in it and 3 s after), soaked by a
Dispersion priest while the raid hides in holes; 64445 strips the phase 1 s after the hit, else a bot stays phased 10 s.
Meteors every 25.5 s from P1 + 30.9: Big Bang 2 has one in its cast (hit − 4.6) and one 22 s before it. Star waves every
60 s from P1 + 16.5 top up to four alive; a star drains 1 %/s. Most stars are timed to die in hit − 4 .. hit + 0.6,
while the raid is phased (under-stars); the rest are killed one at a time, 8 s apart (paced), each for 10-18k on
everyone unphased. The third tank (the handler) kites constellations into spare holes. Big Bang 2's approach is the
crowded one: a meteor, wave 3, a second meteor, wave 2's leftover, the pair star and two or three under-stars.

**What kills a raid.** Phase 2 takes 51-58 s, so phase 1 must end by ~305 s: with phase 2 by P1 + 312 s 114 of 117 pulls
killed, later 3 of 21, 12 never got there (150 pulls, three tanks). Each damage dealer dead in its first half costs 8-10
s, each Big Bang ~9 s. From Berserk on the raid still takes 2-4% off him. A break starts in Big Bang 2 or with a healer
dying; then swap tanks, Barrage and paced stars.

**Status on `177bcd0c2`** (r54, window 245, 30 pulls): 29 kills, 25 clean, A 10, B 10, C 9 of 10, median 6:14. On r54's first
build 84 of 90 (windows 240, 240b). A tank dead from 60% or more in 3 of 30 pulls (aim 3), raid deaths 1.5 a pull.

**Status on `94dc0dac7`** (30 pulls, three tanks, rounds 51 to 53 in it): 22 kills, A 9, B 7, C 6 of 10, median 6:17.
Kills entered phase 2 at P1 + 285 to 308 s; the wipes at 307, 315, 321, 325, 328 and 346, two never. Before: 26
(`0a1cfda74`), 26 (`0cbe79887`), 23 (`5f85eeacb`), 19 (`f7be4cbe4`).

**Open failures, ranked**

1. Dealers dead and not brought back push phase 2 past 307 s: 9.5 dead before Berserk in a wipe, 1 in a kill (medians).
   Raid-seconds lost so in the 8 wipes (22 kills): star explosions 101 (16), Cosmic Smash 45 (0.4), Barrage 34, Big Bang
   33, hole fields 31. A star explosion is the first death in 6 of the 8. Round 54 answers part of it.
2. Tank deaths from Big Bang 2's cast to Big Bang 3: 17 of the 33 before Berserk, 14 of the 16 in wipes with a healer
   already dead.
3. Swap tanks dead to a Big Bang in ~7 pulls: mostly the nearest hole is 45 yd off or more (`positions`).
4. A constellation closing a hole on its hiders in Big Bang 2: 3 of 30 pulls, 5 dead in B's `603_41`.
5. Berserk with a few % left: 13 pulls still fight 5 s before it.

The scoreboard's "C dies to Arcane Barrage" is its reader's: it counts the first six deaths of failed pulls only.
Barrage lands the killing blow in phase 1 alike in all (A 12, B 12, C 9), mostly right behind an explosion.

Leads, not picked:

- The no-clear fallback opens a `deadline` kill the keep test drops next tick; a star within 7 yd of a hunter finisher
  stops its shots; core `ChaseMovementGenerator` keeps the cannot-reach flag with the target in reach; shared
  `UsePotionAction::isPossible` misses the potion lockout.
- Big Bang 2 is overbooked: its stars need ~60 s of the five members' 44.
- A star that isn't an under-star going off as Big Bang 2's cast starts halves the raid (`603_58`); a whole-team burst
  put one 5 s early (`603_51`).
- A hider already in its hole but not yet phased can be walked out again by a lower node (11 of ~1,900 hiders, 3 of
  them on `wait`; e.g. `603_150` Uldzax, Big Bang 1).
- After the strip the raid targets him again a median 0.75 s late.
- The star team is picked by id, not by damage on a star: affliction 5.2k a second, shadow 4.9k, hunters 4.5k, arcane 3.0k,
  elemental 2.5k. Test it alone.
- Ranged walk back to their slot after each dodge, 91% of it needless; slots and dodges cost all bots ~240 s of casting
  a pull: `positions`.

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
| 52 | Heals timed to his swings: held, a tank dead within 4 s in 5 pulls of 30 (7), a cast heal under way at 57% of his hits (47%) |
| 53 | A meteor dodge keeps its spot; no Drain Soul on an under-star: held, melee dead after four turns 0 (11), pulls with a star off just after Big Bang 2 2 (8) |
| 54 | Spare explosion covers, raid buffs after a battle rez, the bear's cleaves held near stars, a finish kept through a paced kill with time to spare: not yet played |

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
- Two tanks and 19 damage dealers (proposal 22, `60f627b19`, round 53): 14 kills of 30, A 7, B 2, C 5; phase 2 25 s sooner,
  76 tank deaths before Berserk against 15 to 39. The third tank stays (the user's try of 2026-12-23).
- In replays (60 pulls, r52), of heals ahead: a second healer (14 casts a minute off the raid against 6, no tank more),
  a 40% floor (20 of 23 against 22, 8.5 casts a minute), reading his main hand only (20 of 23).

**User answers in force**

- Decisions 414 and 415 (2026-12-24): heal his tank before the hits land, his melee on the tank holding him, not while
  the raid is in the holes nor on the bot staying for Big Bang.
- Decision 409 c (2026-12-24): the later hide goes, everyone leaves 3 s early again. With it both halves of the Ulduar
  speedrun study's proposal 14 are out. The study's melee opener and meteor distance are not agreed.
- Done rule (2026-11-28): 8 of 10 kills per design on one build, whatever the deaths; the stuck rule stands (waivers Q8
  and Q9 are spent).
- Four healers at 25 (Q2). Tank druids stay bears in every boss fight (Q5).
- Q4 (a) and (b), Q6, Q7, Q10, Q11, Q13, Q14 (b), Q15 (a), Q16 (a), Q17 (a): built, in the table above; the wording is
  in the round 47 log. Q12 (healers after the first healer death) was never answered.
- Never spend damage dealers on wanding stars down.

**Done** (the user, 2026-11-30: "Algalon is good enough") on `b59b5c059`: kills 17, 16, 14 of 20. Reopened for kill time
only.

**Open questions.** None.

## Round 54 (HEAD `94dc0dac7`, judged on it, changed)

**Task.** `fix`: what loses the 8 failed pulls, first between Big Bang 2's cast and Big Bang 3.

**Read.** The build's 30 pulls, all by script; `603_41`, `603_45`, `603_51`, `603_53`, `603_58` by hand.

**Verdict on round 53.** It stays: no back-out reached, three of seven aims met (four turns or more, Cosmic Smash, stars
off just after Big Bang 2). Table in the [history](history/algalon.md).

**Verdict on round 52** (`--ahead --window`). Still holds: a tank dead within 4 s in 3 of 30 pulls (5), a cast heal
under way at 57% of his hits, healer mana 62 / 42% at +120 / +240 s, raid deaths 0.52 a minute, 13 pulls still fighting
at Berserk.

**Fault 1, explosions nobody covered.** A paced star kills in two steps: the explosion, then an Arcane Barrage within ~2
s. The cover asked for two bots under the explosion's top roll, so it saw none of those deaths coming: their victims
stood at full health. 63 of 122 explosions outside a cast had no cover, 53 of the 63 with one ready. Covered they hit
for 12.0k, bare for 14.5k; 17 bots died at bare ones with a cover ready, 13 of them within that difference.

**The change.** With nobody caught, a cover also goes on any paced star about to die, if another cover is back before
the next Big Bang hits. A replay with each design's paladins saves ~21 deaths in 30 pulls and loses none of the 67
covers spent today.

**Fault 2, battle-rezzed bots.** They stood up without Kings, Fortitude and Mark: 80% of their health (24k to 17-19k),
so one explosion plus one Barrage killed them again. 76 came back, 30 died again before Berserk.

**The change.** One bot per buff casts the single-target one on them, a dealer before a healer, a tank healer last,
never a tank, the finisher or a form change, not in a cast nor in the void.

**Fault 3, the bear's cleaves.** Maul (glyphed) and Mangle under Berserk hit stars 33 times, 102k in 30 pulls (B 21k, C
81k, A has no bear). In `603_45` one star lost 9% so and went off 3.2 s after another: 9 dead. They chain from the bear,
up to 10.6 yd measured, with him up to 47 yd off, so the usual test round the target misses it.

**The change.** Both are held with a star other than the target within 12 yd of the bear: 160 of 826 casts.

**Fault 4, finishes that start over.** The tick drops the finish of an under-star whenever a paced kill opens and picks
it up after. Early that costs nothing. In Big Bang 2's last 15 s it left 3 of 15 above their band (18.4, 10.4 and 10.1%
left, 9 dead); of 41 not cut none was.

**The change.** In those 15 s the finisher stays on its star through the paced kill and the other four go, its helpers
too, **only while the four get the paced star down 1 s before the cast** by their measured pace. Once along, it stays
along until that kill ends. The review added this test: of the three cut stars only `603_49`'s kill had the time. In
`603_45` and `603_53` the finisher dealt 36k and 22k to paced stars that died 3.4 and 2.0 s before the cast, so without
it they die 4 to 5 s later, in it. Those two stay as they were.

**Cost.** Nobody walks for any of it. ~8 globals a pull for the buffs, ~0.2 s of the kill for the bear, one of five on a
late paced star. Gain: dealers alive in phase 1's second half, 8-10 s of phase 1 each.

**Next window should show** (30 pulls, `algalon.py --upkeep --window <report>`)

| | Was | Aim | Back out |
|---|---|---|---|
| 1: explosions outside a cast without a cover | 63 of 122 | 20 at most | - |
| 1: dead within 3 s of one | 49 (A 11, B 20, C 18) | 35 at most | over 60 |
| 2: health of a rezzed bot against before | 80% | 88% at least | - |
| 2: rezzed bots dead again before Berserk | 30 of 76 | 1 in 4 at most | - |
| 3: tank druids' damage on stars | 102k | 15k at most | 2 pulls lost to him loose off a bear |
| 4: Big Bang 2's under-stars above their band at the cast | 4, 3 cut | 3 at most | - |
| 4: paced stars off in its cast | 0 | 0 | 4 |
| Kills, B and C | 7, 6 | 8 each | - |

Kills can't judge one change: about 2 to 4 more in 30 (guess).

**Not picked.** The constellation closing a hole in the cast, the star off at its start and the 5 s early one: one to
three pulls each, all under the leads. "Stars died apart" in `--verdict` failed on pairs of under-stars, which are meant
to die together: the rule's fault, no bot's.
