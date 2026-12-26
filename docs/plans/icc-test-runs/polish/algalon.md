# Polish log: Algalon the Observer (25-man, no hard mode)

Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`, pools `uld1`-
`uld30` (design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then
`--deaths`, `--bangcost`, `--ahead`, `--turns`; `--help` for the rest; `--verdict` takes ~90 s a pull, so run pulls in
parallel), tests in `tools/botobs/tests/test_algalon.py`. Mechanics and decisions: `docs/raids/ulduar/algalon.md`.
Rounds up to 47: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/algalon.md` and `.../polish/history/algalon.md`;
round 48 was stopped without a commit; rounds 49 to 52: [history](history/algalon.md).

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

**Status on `f7be4cbe4`** (30 pulls, three tanks, rounds 51 and 52 in it, 53 not): 19 kills, A 6, B 6, C 7 of 10; 14
reach Berserk; median 6:18, phase 2 at P1 + 301 s. Dead before Berserk: his melee 70, star explosions 70, Barrage 31,
Cosmic Smash 28, Big Bang 9. The builds before, same roster: 26 (`0a1cfda74`), 26 (`0cbe79887`), 23 (`5f85eeacb`).

**Open failures, ranked** (150 pulls of the last five windows)

1. Berserk with 5-13% left: 18 of 33 wipes. A damage problem; ten seconds sooner would turn ~7 of the 150.
2. Melee turning back and forth under a meteor until it lands: 37 of the 46 melee dead to it. Round 53 answers it.
3. Drain Soul stops the finish of an under-star before Big Bang 2: 24 pulls (B 13), 54% killed against 83%. Round 53 too.
4. Star explosions, 44 to 70 a window; in `f7be4cbe4` 8 pulls had a star off just after Big Bang 2.
5. A tank dead to a Big Bang in 13 pulls, 6 of them kills: mostly the nearest hole is 45 yd off or more (`positions`).
6. Swap tanks dead from 60% or more within 4 s: 5 pulls in 30 with round 52 (`--ahead --window`).
7. Barrage: no bug found (r40).

Leads, not picked: the no-clear fallback opens a `deadline` kill the keep test drops next tick; a star within 7 yd of a
hunter finisher stops its shots; battle-rezzed bots lack raid buffs; Big Bang 2 is overbooked (its stars need ~60 s of
the five members' 44); core `ChaseMovementGenerator` keeps the cannot-reach flag with the target in reach; shared
`UsePotionAction::isPossible` misses the potion lockout. From rounds 49 and 53:

- A hider already in its hole but not yet phased can be walked out again by a lower node (11 of ~1,900 hiders, 3 of
  them on `wait`; e.g. `603_150` Uldzax, Big Bang 1).
- After the strip the raid targets him again a median 0.75 s late.
- The star team is picked by id, not by damage on a star: affliction 5.2k a second, shadow 4.9k, hunters 4.5k, arcane 3.0k,
  elemental 2.5k. Test it alone, after round 53.
- Ranged walk back to their slot after each dodge, 90% of it needless, perhaps 4-5 s of phase 1 (guess): `positions`.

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
| 53 | A meteor dodge keeps its spot; no Drain Soul on an under-star: not yet played |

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
  76 tank deaths before Berserk against 15 to 39. The third tank stays.

- In replays (60 pulls, r52), of heals ahead: a second healer (14 casts a minute off the raid against 6, no tank more),
  a 40% floor (20 of 23 against 22, 8.5 casts a minute), reading his main hand only (20 of 23).

**User answers in force**

- Decisions 414 and 415 (2026-12-24): heal his tank before the hits land, his melee on the tank holding him, not while
  the raid is in the holes nor on the bot staying for Big Bang.
- Decision 409 c (2026-12-24): the later hide goes, everyone leaves 3 s early again. With it both halves of the Ulduar
  speedrun study's proposal 14 are out. The study's melee opener and meteor distance are not agreed.
- Proposal 22 (2026-12-23), two tanks and 19 damage dealers, as a try: played and out, see above.
- Done rule (2026-11-28): 8 of 10 kills per design on one build, whatever the deaths; the stuck rule stands (waivers Q8
  and Q9 are spent).
- Four healers at 25 (Q2). Tank druids stay bears in every boss fight (Q5).
- Q4 (a) and (b), Q6, Q7, Q10, Q11, Q13, Q14 (b), Q15 (a), Q16 (a), Q17 (a): built, in the table above; the wording is
  in the round 47 log. Q12 (healers after the first healer death) was never answered.
- Never spend damage dealers on wanding stars down.

**Done** (the user, 2026-11-30: "Algalon is good enough") on `b59b5c059`: kills 17, 16, 14 of 20. Reopened for kill time
only.

**Open questions.** None.

## Round 53 (HEAD `be4cc1a46`, judged on `f7be4cbe4` and `60f627b19`, changed)

**Task.** The plan [algalon-r53-tactics](plans/algalon-r53-tactics.md): two faults to mend, nothing beside them.

**Read.** The plan's 180 pulls (windows 214, 215, 219, 225, 231; 233 with two tanks): its counts of dodges, finishes,
phase 2 starts, gaps and tank deaths and its dodge replay run again, `--turns` on the five three-tank windows. They
held.

**Fault 1, meteors.** `FindAlgalonSmashDodge` searched anew each tick from where the bot stood, so the goal jumped between a
spot in his reach and one outside it. In 180 pulls 13,896 melee dodges with three turns or fewer lost 11 bots, 704 with four
or more lost 47. Replaying the recorded walk orders gives the 62 bots inside 10 yd at the impact that were there; with the
first spot kept, none.

**The change.** The first spot stays the goal while the bot is threatened, the spot is clear of markers (15 yd, 10 if it came
from a lower search), holes and dying stars, at most 24 yd off (the search's reach, or a rezzed bot would walk to the spot it
had when it died), and the way is open. A walk that stalled searches again. During a Big Bang's cast nothing changed; a
spot reached only across a hole is never kept. All roles.

**Fault 2, Drain Soul.** `PendingPeriodicHp` takes every tick left of the channel off the star's health, fourfold under
25%. `ValidateUnderFinish` then sees nothing left to do and drops the finish, and `StopCastsAtLine` cuts the whole team,
the channel included. Example `f7be4cbe4` uld29: 7 finishes on one star in 10 s, a Drain Soul under way at six of the
seven drops; it went off 6.2 s after Big Bang 2's hit, 3 dead, wipe.

**The change.** The target guard refuses channels that tick themselves (Drain Soul, Drain Life) on an under-star; a star
being finished always is one. The sum stays, other dots rely on it: a player's own Drain Soul can still stop a finish.

**Next window should show** (30 pulls, three tanks, `algalon.py --turns --window <report>`)

| | Was (150 pulls; 231 alone) | Aim | Back out |
|---|---|---|---|
| 1: melee dead after four turns or more | 37; 11 | 1 at most | - |
| 1: dead to Cosmic Smash before Berserk | 18 to 28 a window; 28 | 14 at most | over 28 |
| 1: dead in a hole's field near a meteor | 5; 0 | the same | 5 or more |
| 2: pulls with a star off 1 to 17 s after Big Bang 2 | 19; 8 | 2 at most | 8, with the next line |
| 2: pulls with one off before the shelter | 3; 1 | the same | added to the line above |
| 2: stars of Big Bang 2 with 3 finishes or more | 40; 9 | 3 at most | - |
| 2: B's kills | 7, 7, 7, 7, 6 of 10 | 8 | - |

Window 231 had 8 late stars without the change, so read that back-out with the finishes: if they did fall, the stars
came from elsewhere. Kills cannot judge either change: about 1 to 2 more in 30 (guess). It costs no seconds and should
cost no deaths.

**Verdict on round 52.** Stays; its table is in the [history](history/algalon.md). The kills back-out was met (19, out
under 23) but is not its doing: `0cbe79887` had the same round in, healed alike (57% of his hits, 5 pulls) and killed
26. Between `0a1cfda74` and `f7be4cbe4` his folder got the round, its fix and the area taunt, all three already in
`5f85eeacb` (23 kills). After that: Ritual of Souls, the pre-pull count-down, faster aura checks, a knockback fix. None
reaches his fight but by the healthstones. What the traces show in 231:

- **Server load:** 32 gaps over 0.4 s between snapshots a pull in the first 175 s, 3 to 7 before. A living dealer did 1.7%
  less, nearly every class; phase 2 at 301 s, not 294 to 298. Within the window the gaps are even, so this is likely, not
  proven.
- **Healthstones:** 4.8 used a pull, 8.6 to 12.4 before; no link to kills (15 of 22 without, 4 of 8 with).
- **Chance:** 19 of 30 against 98 of 120, p about 0.05.

**Verdict on proposal 22** (`60f627b19`, 30 pulls, two tanks, 19 dealers). Out: 14 kills, A 7, B 2, C 5; median 5:58.

- **Where the time goes:** to dealers, how many and how long they live. Phase 2 starts at 274 s, not 294 to 301; the pull is
  then won if the raid is still there, and 13 of 30 never reached it (1 to 4 with three).
- **Where the tanks die:** 76 swap tank deaths before Berserk in 21 pulls (15 to 39 in 9 to 16 with three), 30 of them
  between Big Bang 2 and the next approach. 49 went from 60% to dead in 4 s (10 to 20). By P1 + 210 s 7.0 are dead, not
  1.7 to 3.4, and his melee takes the raid from there (222 dead, 8 to 41).
- With three tanks the same stretch, Big Bang 2's cast to Big Bang 3, holds most tank deaths too (24 of 39 in 231).
