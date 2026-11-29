# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--smash`, `--defensives`, `--phasing`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict`
takes ~90 s a pull, `--stars` ~30 s, `--bigbang`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per
pull in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap tank
deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers under the
line with the healer-first window's lead, the windows and healing on healers inside and outside them, healer
explosion deaths by what sent the star off and the first healer death's cause; `--pairhole` each cast's pair stars,
one alive at its cast with the star windows it waited through; `--defensives` the FAILED personal node stretches
with the potion drunk before; `--phasing` the hiders Big Bang's 64445 strip missed. Swap tank deaths a minute by
healers alive mix fight time (late P1 is deadlier): compare them per P1 stretch. Rounds 1-39: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters (designs per the brief, w53b) carry all professions at 450 (w34) and four
healers. He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with a fight-end
reset (w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are unchecked.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under
the ~15 k DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's five, and a second one on
Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at a time, 8 s apart, clear
of meteors, casts and their aftermaths. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars
with most left `late` to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An
under-star above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their
hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro
Boosts (3 min) used at Big Bang 1 miss Big Bang 2. The handler (the third tank) kites constellations into spare
holes. A constellation flies straight at its victim and eats the first hole it crosses; each awake one Barrages a
random raid member every 5 s (6-9 k). The swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7).
Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 3 (or
a `deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment nobody
unphased is left. A paced explosion (65108: shadow, 20.5-21.5 k before resists) lands 10-18 k on everyone unphased
(16% less covered), leaving full bots at 25-40%. A pull potion bars every other one for the fight.

**What kills a raid in phase 1.** A healer dying: no phase 1 healer death 33 of 38 kills (r39 build), 25 of 26
(r37); any 7 of 29, 9 of 40. Then swap tanks, Barrage and paced explosions finish the raid. Swap tanks dying with
four healers up (41 in 67 pulls, 39 with every tank healer within 40 yd) come of melee bursts: 54-95 k in 2 s,
~16 k a swing, his melee 71% of their last 6 s, Quantum Strike 12%.

**The Berserk margin.** Kills run P1 283-308 s (w75), P2 51-59 s (w72); Berserk wipes P1 304-374 s, P2 73-101 s.
P2's pace follows the living damage dealers, so each one dying in P1 costs ~10 s, about the whole margin: with all
18 alive P1 runs 291-299 s (w83).

**Compositions on 4504795d5 (w83, r39 on r37; 67 pulls).** Kills A 14/22, B 14/20, C 12/25 (job 1: 6, 8, 6 of 10);
clean 13, 14, 10; median deaths 4. r37's `3276e215c` (w79, 66): 14/21, 9/22, 11/23, median 22.

**Open failures, ranked (r39 build, 67 pulls, `--segments`: 964 dead; loose 373, star explosions 215, on tank 154,
Barrage 118, Big Bang 38, DoT 24, Smash 20; Berserk 317, Big Bang 2 cast 105, after it 102, Big Bang 3 approach
98).** 15 of 27 wipes reached Berserk.

1. Berserk: fed by P1 deaths. Picked r17, r21, r22: stuck.
2. Under-stars going off in a Big Bang cast on unphased bots (w83: uld16 10 dead, uld18 18, uld30's disperser at
   Big Bang 1): stuck since r20. Big Bang 2's after the hit: stuck after r13,
   r25, r26; Q9 spent.
3. Star kills on a drained raid (`deadline`, `drainwait`, chewed drain stars, two of them `early` releases killing
   5 each in Big Bang 2's approach): Q8's waiver spent.
4. Big Bang 2's pair hole (Q14, r40): 25 of 39 pair stars missed the cast; 11 of 66 casts had no hole within
   43 yd, 7 of them wipes.
5. Phase 1 healer deaths: Q13 held (r39); 29 of 67 pulls still lose one (first: explosion 15, Barrage 8, loose
   5). Picked r35, r38, r39.
6. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
7. Raid holes eaten by a constellation with Big Bang due (61 in 67, 39 by a healer's chaser; r23, r32 aims hold);
   w83 uld2's two forced an `urgent` kill 3.8 s after another explosion, 12 dead.
8. Black Hole DoT in Big Bang 2's cast (17 in 67): hiders entering the void low.

Leads, not picked:

- No disperser, no under plan: wave 4's leftovers drained together 17 s after Big Bang 3's hit (w79 uld9, uld19).
- Barrage kills bots an explosion left at 25-40% (w72: 75 of 115 uncovered ones had cover ready; w83 job 1: 31
  of 58 within 10 s of one, many to 2-3 Barrages in 6 s).
- Battle-rezzed bots lack raid buffs: ~19 of w72's 96 P1 deaths in pulls reaching P2 were second deaths.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older leads: history, rounds 27-33 and 38 first.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rare.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: Q4 (a)'s two holes kept out of the kite — held.
- r6: no meteor wait for a star dying in the cast; a released star draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under the line (`smashrecovery`); tank druids in bear — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut; the target guard judges the spell's target — held.
- r10: Revenge and pets' area and chain autocasts held near stars — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line, the team moving on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held unphased in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent`, the handler's taunt lines clear raid holes and `urgent`'s star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone — held.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — held, partly.
- r22: melee take `nearhole` only at their walk there + 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on cycle n − 1's mean bulk span speed (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held (above band 40% → 19%), no death gain.
- r29: with a star under, chased bots hide last at walk + 2 s before its death; reachable kite holes only — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held (sharing 19 → 10), no death gain.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held (`noshelter` 9 → 0).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first — held (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact — held (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held.
- r35: Q11's 2 tank healers at 3 alive — held at 3 alive, not after the first healer death: Q12.
- r36: no healing potion pick once the bot drank any potion this fight — held (failed presses 118 → 27).
- r37: class Hand of Protection held around Big Bang — held (missed strips 46 in 70 → 0 in 66).
- r39: Q13 (`algalon.healerfirst`, `algalon healer first`; off swap tank taunts in the window) — held (healer
  explosion deaths 74 → 24, every composition).

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off at what the finisher alone does by cast − 3 s (r17): 2 wipes (w50), backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- Dropping every hide walk on a role change (r33, not built): it phased uld27's eight waiting melee early.

**User answers in force:**

- Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths; stuck rule stands.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers (r11).
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now; no shared change.
- Q6 (2026-11-25): 25-man only, two more ranged on the star team from wave 3's spawn to Big Bang 2's cast (r15).
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite (r23).
- Q8 (2026-11-26): the stuck rule on star kills over a drained raid waived once; spent on r23.
- Q9 (2026-11-28): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher on
  hand-offs in its last 15 s; spent on r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be in it
  1.5 s before the hit, else waits last at the raid's hole (r30, r31).
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1; 10-man
  unchanged (r35).
- Q12 (2026-11-29, unanswered): Q11 kept, as the lane recommended.
- Q13 (2026-11-29, yes; built r39): in phase 1, from 6 s before a forecast star death outside a Big Bang hide,
  healers heal a healer under the explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank
  under the critical line, and the off swap tank taunts constellations off healers then too; 10 and 25.

- Q14 (b) (2026-11-29, yes): before Big Bang 2, the star team kills wave 2's star when wave 3 rises, so the
  swap tanks' pair star kill fits at cast -11..-3.

**Open questions:** None.

## Round 40 (2026-11-29, window 83: build 4504795d5 (r39 on r37); judges Q13, asks Q14)

**Data.** `window83-algalon-25n-job1.md` (30 of 30) and the extra job's 37 (`raidtest.py report --pulls 3`: 67
valid); r37 build's 66 (w79) for like counts. On both: `--healerblast`, `--tankheal`, `--holes`, `--pairhole`,
`--caughtout`; on the 67 also `--segments`, `--deaths`, `--stars`; `--collateral`, `--bigbang`, `--constellations`,
`--loose`, `--swaps` on w83 uld1 (`603_2_…1795979638`), uld30 (`603_52_…1795980169`), uld2 (`603_35_…1795980140`).

**Deaths.** 67 pulls, 964 (State). Wipes 27: 15 reached Berserk (uld23 with 10 damage dealers by P1 + 240 s, its
P1 402 s); the rest broke in P1: under-stars in Big Bang 2's cast or just after (uld16 10, uld18 9 + 9), two
`early` releases 23.8 and 28.1 s before Big Bang 2's cast chewed into cast − 6 on a raid hit 5 s before (uld1,
uld3, 5 dead each), uld30's disperser killed at Big Bang 1 by two `early` releases (Ascend, 23), uld2's `urgent`
kill 3.8 s after another explosion with both raid holes eaten by healers' chasers (12), `late` and `nosoak`
releases after the hit (uld23 5, uld5 7).

**Stop rules.** Not polished: clean A 13/22, B 14/20, C 10/25 (job 1 kills 6, 8, 6; B 8 of 10). Berserk, under-star
cast and after-hit explosions and drained-raid kills stuck (State). Failure 5 (healer deaths) held its target.

**Verdict on round 39 (Q13): held** in every composition (67 against r37's 66):

| | explosions with a healer under the line | healer explosion deaths | pulls with a P1 healer death | kills |
|---|---|---|---|---|
| A | 33 → 17 | 23 → 9 | 11/21 → 10/22 | 14/21 → 14/22 |
| B | 47 → 22 | 16 → 7 | 14/22 → 7/20 | 9/22 → 14/20 |
| C | 31 → 12 | 35 → 8 | 15/23 → 12/25 | 11/23 → 12/25 |

Explosions hitting a healer 299 → 315, so the exposure held; drained, chewed and `urgent` healer deaths 37 → 11,
`deadline` 13 → 2. Windows open at 46 of 51 explosions with a healer under the line; healers' healing on healers
24% inside them, 11% outside. Swap tank deaths in P1 before Berserk 113 → 73; a minute at 4 healers alive 0.08 →
0.13, but by P1 stretch 90-180 s 0.05 → 0.09, 180-270 s 0.24 → 0.28, 270-360 s 1 → 6 deaths over 19.5 → 28.8 min:
more pulls now spend late P1 with four healers. Not the windows: 20 of 73 within a window or 6 s after (19% of P1),
and deaths at 4 alive more than 6 s from any explosion rose (11 → 27), not those near one (12 → 14).

**Picked: Big Bang 2's pair hole** (failure 4, last picked r23; the worst failure not stuck). With no hole within
43 yd the swap tanks take Big Bang 2: 11 of 66 casts (r37 6 of 65), 17 tank hits, 3 dead; those pulls lost 2.4 a
pull in its cast and 3.3 in `--segments`' stretch after it against 1.4 and 1.2, 7 of 11 wiped (19 of 55 otherwise). 25 of 39 pair stars latched for
Big Bang 2 missed the cast (r37 23 of 37). `--pairhole`'s new waits: a missed one waited under 14.8 s, `drainwait`
6.8, gap 4.6, `smashrecovery` 2.9 (killed ones: under 14.0, raidhp 5.3, deadline 4.5, pair 3.9, `drainwait` 0.8).

**Root cause: a plan gap.** The pair star rises with wave 3 at cast − 44 at full; its kill band at 9-5.5 %/s
(`FinishBand`, `AlgalonStars.cpp:282`; paced kills ran 4-6 %/s with five members as with three) reaches the
meteor's blackout at cast − 25.4, so the bulk takes the team. Once wave 2's star is due with anyone under the line
it holds in `drainwait` (`AlgalonStars.cpp:574-577`) to drain at cast − 3; the pair sorts behind it (`:555`) and
its kill collides with that drain ± 8 s (`:579`), and `smashrecovery` holds cast − 16.4 .. − 11.4. Example w83 uld8
(`603_38_…1795980141`): 2:42.63 `under`, pair 1895 100%, smash blackout +17..26; 3:01.24 `drainwait` (1793 22%),
3:04.09 `smashrecovery`, 3:09.34 `drainwait`; 1793 drained 3:23.60; cast 3:26.52 with 1895 at 57%, nearest hole
65 yd, Uldcaz hit and dead. uld6 (`603_34_…1795980122`) and uld15 (`603_42_…1795980622`) run the same.

**Q14 (plan change).** Big Bang 2's swap tank hole. When no hole lies within 35 yd of the tank slot after Big Bang
1, the pair star comes from wave 3 and in 2 of 3 casts never dies in time, because the approach leaves it no slot:
a kill from full lands on the meteor (cast − 22), and after the meteor wave 2's star, held to drain at cast − 3,
blocks the rest. Options: (a) the pair star first at wave 3's rise, before the under-stars: a 17-20 s kill only
sometimes beats the meteor's blackout; (b) wave 2's star (about 40% then) killed as soon as wave 3 rises, like a
pair kill, held only by the aftermath, `smashrecovery` and the 8 s gap, so it no longer drains at cast − 3 and the
pair kill fits in cast − 11 .. − 3, where 23 of the 28 made ones in both builds died; (c) leave it. Recommended (b): the raid is ~38 s past
Big Bang 1's hit then, and Q8's `drainwait` deaths came of that star going 8-10 s after the meteor, not before it.

**Change.** No strategy change. Reader: `--pairhole` gives a pair star alive at its cast the `algalon.starwindow`
time from its latch, and a closing line counts pair stars dead before their cast (`window_time`, `waits` in
`pair_hole_rows`; test `PairHole`). Docs: `docs/raids/ulduar/algalon.md` (Pair star, reader). No shared code.

**Next window should show.** Nothing new to judge on this build; once Q14 is answered and built, `--pairhole`'s Big
Bang 2 pair stars dead before the cast well over 14 of 39, `drainwait` time on missed ones near 0, casts with no
hole within 43 yd well under 11 of 66.

**Not picked.** Barrage (118): a random target per constellation every 5 s, no bug found. Swap tank melee bursts at
four healers (every tank healer within 40 yd in 39 of 41). Berserk and the stuck star families (State).
