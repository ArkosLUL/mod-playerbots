# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--smash`, `--defensives`, `--phasing`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a
pull, `--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull in parallel.
`--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap tank deaths after it,
and phase 1 split by healers alive (time, deaths, swap tank deaths); `--defensives` the FAILED personal node
stretches with the potion drunk before; `--phasing` the hiders Big Bang's 64445 strip missed. Rounds 1-36:
`history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry all professions at 450 (w34); `uld1`-`uld30` run ten copies of each
design (A, B, C by (n-1) mod 3, w53b), four healers each. He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or
in combat short of `DONE`) with a fight-end reset (w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are
unchecked.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under
the ~15 k DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s
before the cast, Big Bang 2 one inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top
up to four alive, filling spawn slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from
the tank slot), then 3 (slot 2 the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner
puts most stars under Big Bang (the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit +
0.6, while the raid is phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's
five, and a second one on Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at
a time, 8 s apart, clear of meteors, casts and their aftermaths. Wave 3 joins Big Bang 2's plan at its spawn by the
carried bulk speed. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars with most left `late`
to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An under-star above its band at
the cast goes off after the hit on the raid just out of the void. Hiders reach their hole by hit − 5.5 at best from
the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro Boosts (3 min) used at Big Bang 1
are back only at Big Bang 3, so Big Bang 2's hiders run unboosted. The handler (the third tank) kites constellations
into spare holes. A constellation flies straight at its victim and eats the first hole it crosses, a chased bot's
within about a second of it going in. The swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7).
Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 4 (or a
`deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment nobody
unphased is left. A paced explosion lands 14-17 k on everyone unphased (16% less covered), leaving full bots at
25-40%. A pull potion bars every other one for the fight.

**What kills a raid in phase 1.** Healers dying, mostly in Big Bang 2's cast (star explosions, Black Hole DoT),
then after Big Bang 2 and in Big Bang 3's approach the swap tanks, Barrage and paced explosions on a raid healed by
fewer. Swap tank deaths per minute of phase 1 by healers alive (r36 build): 4 0.12, 3 0.56, 2 3.7, 1 4.7. A pull
losing a healer in P1 kills 39% of the time, 88% without (r34 build).

**The Berserk margin.** Kills run P1 283-308 s (w75), P2 51-59 s (w72); Berserk wipes P1 304-327 s (5-11 dead),
P2 75-102 s. P2's pace follows the living damage dealers (uld21 0.27 %/s four ranged down, uld3 0.33), so a damage
dealer dying in P1 costs ~10 s, about the whole margin.

**Compositions on ee7053a3a (w77, r36 on r35; 70 of 90 pulls, job 2 still running).** Kills A 15/23, B 15/22,
C 13/25 (job 1 alone 7, 8, 5 of 10; r35 build `c05038f7a`, w75, 60 pulls: 10/20, 12/20, 12/20), median deaths 5
(10.5). Wipes: A 8 (Berserk 5, P1 3: uld10, uld19 ×2), B 7 (Berserk 2, P1 5: uld5 ×2, uld17, uld20, uld26), C 12
(Berserk 8, P1 4: uld3, uld12 ×2, uld30). B met 8 of 10 on job 1 only.

**C**: prot paladin + blood DK pair, no holy paladin. **A**'s tank healers: holy paladin and disc priest.

**Open failures, ranked (r36 build, 70 pulls, `--segments`: 992 dead; loose 400, star explosions 187, on tank 173,
Barrage 105, Smash 47, Black Hole DoT 46; Berserk 332, after Big Bang 2 162, Big Bang 2 cast 154, Big Bang 3
approach 98).**

1. Berserk: 15 wipes, fed by P1 deaths. Picked r17, r21, r22: stuck.
2. The P1 cascade after healers die in Big Bang 2's cast (those deaths are failure 3's); Q11 on it, Q12 open.
3. Under-stars going off in a Big Bang cast on unphased bots (75 dead in Big Bang 2's in 70 pulls):
   stuck since r20. Big Bang 2's after the hit: stuck after r13, r25, r26; Q9 spent.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars): Q8's waiver spent.
5. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
6. Swap tanks hit by Big Bang and raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).
7. Black Hole DoT in Big Bang 2's cast (37 in 70): hiders the strip missed (r37); the rest enter the void at 5-50%
   after an explosion 3-11 s before the cast, Barrage and the meteors (failure 4's family).

Leads, not picked:

- Barrage right after a paced explosion kills bots left at 25-40%: a plan question (healer priority, or cover on
  every paced one: 75 of w72's 115 uncovered ones had one ready).
- Battle-rezzed bots lack raid buffs: ~19 of w72's 96 P1 deaths in pulls reaching P2 were second deaths.
- A disperser killed by a paced explosion releases Big Bang 2's under-stars `nosoak`; they go off together.
- Splash the hold misses: Fire Nova (61657 read as positive), Magma Totem, live Consecrations, Ignite.
- A chased swap tank leaving its hold at walk + 2 s past a meteor or hole goes `noshelter` 0.1-1 s short.
- One strip miss with no cover (w77 uld10 mage, just out of Invisibility): cause unknown.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older leads: history, rounds 27-33 first.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rarely exercised.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: two holes kept out of the kite from 60 s before each Big Bang (user Q4 (a)) — held.
- r6: no meteor wait when a star dies in the cast; a released star draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under the line (`smashrecovery`); tank druids in bear — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut; the target guard judges the spell's target — held.
- r10: Revenge and pets' area and chain autocasts held near stars — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held for unphased bots in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent` on, the handler's taunt lines clear the raid's holes and `urgent`'s star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast — held.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — held, partly.
- r22: melee take the `nearhole` spot only at their walk there + 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside keeps 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held (above band 40% → 19%), no death gain.
- r29: with a star under, chased bots hide last at walk + 2 s before its death; reachable kite holes only — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held (sharing 19 → 10), no death gain.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held (`noshelter` 9 → 0).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first — held (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact — held (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held.
- r35: Q11's 2 tank healers at 3 alive (25-man P1) — held at 3 alive, not after the first healer death: Q12.
- r36: no healing potion pick once the bot drank any potion this fight — held (failed presses 118 → 27).
- r37: class Hand of Protection held around Big Bang (`algalon phase strip hold`) — pending.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off by what the finisher alone does by 3 s before the cast (r17): 2 wipes (w50); backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- Dropping every hide walk on a role change (r33, not built): it phased uld27's eight waiting melee early.

**User answers in force:**

- Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths; stuck rule stands.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers. Built r11.
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now; no shared change.
- Q6 (2026-11-25): on 25-man only, two more ranged join the star team from wave 3's spawn to Big Bang 2's
  cast. Built r15.
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite. Built r23.
- Q8 (2026-11-26): the stuck rule on star kills over a drained raid waived once; spent on r23.
- Q9 (2026-11-28): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher on
  hand-offs in its last 15 s; spent on r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be
  in it 1.5 s before the hit, else waits last at the raid's hole. Built r30, r31.
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1;
  10-man unchanged. Built r35.

**Open questions:**

- **Q12 (r37).** Drop Q11 (back to one tank healer at 3 healers alive, 25-man)? Swap tank deaths after the first P1
  healer death stayed over r36's 2.3 trigger (2.64 a pull on r35's build, 2.44 on r36's), but 48 of r36's 78 came at
  2 or fewer alive, where Q11 does nothing. At 3 alive they fell 1.05 → 0.73 → 0.56 a minute (r34-r36), deaths and
  kills there flat. Recommendation: keep Q11.

## Round 37 (2026-11-29, window 77: build ee7053a3a (r36 on r35))

**Data.** `window77-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 40 pulls on disk at writing
(`raidtest.py report --pulls 3`: 70 valid); `window75-algalon-25n-job1.md` and `-job4.md` (60 on r35's build) for
like counts. On all 130 traces `--tankheal` and `--phasing`; on the 70 `--deaths`, `--segments`, `--phases`; on
job 1 `--defensives`, `--stars`, `--handoffs`, `--collateral`; trace rows of uld24, uld12, uld10.

**Deaths.** Job 1: 389 in 30 (median 4.5); 70 pulls: 992 (State). Job 1's P1 starters: Big Bang 2 cast under-star
explosions (uld20 7 + 2, uld10 7 + 7, uld14 3), after-hit drain star (uld1 7), the `urgent` shelter kill at 1:47
(uld21 5), wave 2's drain at cast − 4 on a low raid (uld27 4), a tank dead at 3:24 with both tank healers 42-44 yd
off on `nearhole` (uld12).

**Stop rules.** Not polished: kills A 15/23, B 15/22, C 13/25. Berserk stuck (r17, r21, r22); the under-star cast
and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).

**Verdict on round 36: held** (job 1 against w75 job 1, 30 pulls each). Personal node runs FAILED after a potion
118 → 27, each a single run (the one traced: Barkskin USELESS mid hide, uld13); casts broken for a pick 63, 46
followed by a press, 17 by none (w75 48). Explosion deaths 123 → 75; with a button ready 18 (0.6 a pull, flat),
casting through the last 1.5 s with one ready 3.

**Re-judging round 35 (Q11): held at 3 alive, not after the first healer death.** `--tankheal`'s new split, r34 →
r35 build (60) → r36 build (70): swap tank deaths a minute at 3 alive 1.05 → 0.73 → 0.56; deaths a minute there
4.8 → 5.6 → 4.8; swap tank deaths after the first P1 healer death 2.3 → 2.64 → 2.44 a pull (48 of the 78 at 2 or
fewer alive). The 2.3 trigger r36 set is met: Q12.

**Picked: hiders Big Bang's strip misses** (failure 7, never picked). Bug: the strategy hides the raid for the hit
only, counting on 64445 to unphase every hider a second later. 64445 is physical (Spell.dbc SchoolMask 1) and its
1 s periodic tick strips the phase and 62169 (`spell_algalon_remove_phase_aura`, core
`boss_algalon_the_observer.cpp:1382`). Hand of Protection up at the hit keeps it off; one landing before the tick
removes it. w77 uld24: Uldsau phased 3:29.712, Hand of Protection from Uldsao 3:31.690, no 64445 at the hit
3:34.538, 62169 ticking to its death 3:39.710; Uldsan got 64445 at 3:34.539, Uldsaa's Hand of Protection landed
3:34.711 and 64445 came off the same ms with 819 ms left, dead 3:39.713. `--phasing`: r36 build 46 hiders missed in
70 pulls (45 under Hand of Protection; Big Bang 1 13, 2 29), 7 dead, 238 k DoT after the strip; r35 build 31 in 60
(all Hand of Protection), 7 dead. The caster is the class `protect party member` node's `hand of protection on
party` (`GenericPaladinStrategy.cpp:33`) on hiders the explosion left low: job 1 had 40 Hand of Protection auras, 18
within 10 s before to 1.5 s after a hit, 17 of them a missed strip.

**Fix** (`AlgalonDefinition.cpp`, `AlgalonCommon.cpp/.h`; Algalon only). `e.Block("algalon phase strip hold")` holds
`hand of protection on party` while the immunity hold runs (the cast within 20 s, casting, or the caster phased) and
while the cast is latched or ended under 3 s ago (`AlgalonPhaseStripPending`). Hand of Protection does nothing for a
non-tank here otherwise but against his melee when loose and Dark Matter. 10 and 25 alike (64445 is not
difficulty-mapped); bots only, so a real player changes nothing. Reader: `missed_strips` in `--phasing` and
`--verdict` (test `MissedStrips`), `healer_count_rows` in `--tankheal` (test `HealerCounts`). Docs:
`docs/raids/ulduar/algalon.md` (Big Bang, reader). No shared code.

**Next window should show.** `--phasing` missed strips near 0 (46 in 70), `algalon phase strip hold` vetoes on
`hand of protection on party`; Black Hole DoT deaths after the strip 0 (7 in 70), Black Hole DoT overall under 48 in
70. The rest of that DoT is hiders entering low, not touched.

**Not picked.** Berserk (stuck): 15 wipes. Big Bang 2 cast star explosions (stuck). Hiders entering the void low
after wave 2's drain, pair and `deadline` kills (Q8 family). Tank healers out of range on `nearhole` (2 of 88 casts).
