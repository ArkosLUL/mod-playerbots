# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--smash`, `--defensives`, `--phasing`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict`
takes ~90 s a pull, `--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull
in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap tank
deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers under the
line, their deaths by what sent the star off and the first healer death's cause; `--defensives` the FAILED
personal node stretches with the potion drunk before; `--phasing` the hiders Big Bang's 64445 strip missed. Rounds
1-37: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters (designs per the brief, w53b) carry all professions at 450 (w34) and four
healers. He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with a fight-end reset
(w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are unchecked.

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
miss Big Bang 2. The handler (the third tank) kites constellations
into spare holes. A constellation flies straight at its victim and eats the first hole it crosses, a chased bot's
within about a second of it going in. The swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7).
Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 4 (or a
`deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment nobody
unphased is left. A paced explosion (65108: shadow, 20.5-21.5 k before resists) lands 10-18 k on everyone unphased
(16% less covered), leaving full bots at 25-40%. A pull potion bars every other one for the fight.

**What kills a raid in phase 1: a healer dying.** No phase 1 healer death: 32 of 38 kills (r36 build), 25 of 26
(r37); any: 11 of 32, 9 of 40. The first is a star explosion in 49 of those 72, mostly in Big Bang 2's approach and
cast, on a healer under the line. Then swap tanks (deaths a minute by healers
alive, r37 job 1: 4 0.08, 3 0.61, 2 1.6, 1 6.4), Barrage and paced explosions finish the raid.

**The Berserk margin.** Kills run P1 283-308 s (w75), P2 51-59 s (w72); Berserk wipes P1 304-374 s, P2 73-101 s.
P2's pace follows the living damage dealers, so each one dying in P1 costs ~10 s, about the whole margin.

**Compositions on 3276e215c (w79, r37 on r36; 66 of 90 pulls).** Kills A 14/21, B 9/22, C 11/23 (job 1: 6, 6, 8 of
10; the extra job's 36: 8/11, 3/12, 3/13, cause unknown: load normal, no shared code changed). r36's `ee7053a3a`
(w77, 70): 15/23, 15/22, 13/25.

**Open failures, ranked (r37 build, 66 pulls, `--segments`: 1179 dead; loose 392, star explosions 271, on tank 198,
Barrage 154, Big Bang 50, Smash 47, DoT 35; Berserk 282, after Big Bang 2 224, its cast 158, Big Bang 3 approach
152).**

1. Berserk: fed by P1 deaths. Picked r17, r21, r22: stuck.
2. Phase 1 healer deaths, mostly to star explosions on healers under the line (Q13), then the cascade (Q11, Q12).
3. Under-stars going off in a Big Bang cast on unphased bots: stuck since r20. Big Bang 2's after the hit: stuck
   after r13, r25, r26; Q9 spent.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars): Q8's waiver spent.
5. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
6. Swap tanks hit by Big Bang and raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).
7. Black Hole DoT in Big Bang 2's cast (24 in 66): hiders entering the void at 5-50% after an explosion 3-11 s before
   the cast, Barrage and the meteors (failure 4's family).

Leads, not picked:

- No disperser, no under plan: wave 4's leftovers drained together 17 s after Big Bang 3's hit (w79 uld9 22 dead,
  uld19 14); all four job-1 tank-soak pulls wiped.
- A chased healer's constellation ate Big Bang 1's only raid hole at hit − 6.8 s (w79 uld20): 24 hit, a wipe.
- Barrage right after a paced explosion kills bots left at 25-40% (w72: 75 of 115 uncovered ones had cover ready).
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

**Open questions:**

- **Q12 (r37).** Drop Q11? Swap tank deaths a minute at 3 alive 1.05 → 0.73 → 0.56 → 0.61 (r34-r37 builds), deaths
  and kills there flat. Recommendation: keep it (kept until answered).
- **Q13 (r38).** Healers first before each star explosion on the raid? In phase 1, from 6 s before a forecast star
  death outside a Big Bang hide (paced, pair or `deadline` kill, or drain), healers heal a healer under the
  explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank under the critical line, and the off swap
  tank taunts constellations off healers then too (Q4 (b) outside its 30 s). Why: a phase 1 healer death decides the
  pull (above); 43 of the 57 healers a first such explosion killed sat under 70% at it, many for 3-8 s, 13 of the
  other 14 full under 6-16 k of Barrage. Reach: drains and focus kills, 37 of w79's 74 healer explosion deaths;
  not chewed stars (16), Big Bang 2's cast (14) or after-hit under-stars (7). Cost: damage dealers wait for heals
  then; each one dying costs ~10 s against Berserk. Recommendation: yes, at 10 and 25.

## Round 38 (2026-11-29, window 79: build 3276e215c (r37 on r36))

**Data.** `window79-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 36 on disk at writing (`raidtest.py
report --pulls 3`: 66 valid); w77's 70 pulls (r36's build) for like counts. On the 66 `--phasing`, `--segments`,
`--deaths`, `--summary`, `--healerblast`; on job 1 `--stars`, `--holes`, `--bigbang`, `--tankheal`,
`--constellations`; on w77's 70 `--stars`, `--deaths`, `--segments`, `--summary`; trace rows of uld9, uld19, uld20,
uld22.

**Deaths.** Job 1: 389 in 30 (median 6); 66 pulls: 1179 (State). Job 1's wipes: A uld10 (two explosions at Big Bang
1's approach, 3 + 5, a tank soak at Big Bang 2), uld16 (an after-hit under-star in Big Bang 2, 11 incl. three
healers), uld19 (wave 2's drain and a chewed star 1.7 s apart at cast − 3, 5 + 5; no disperser after), uld22 (the
holy paladin to an explosion and Barrage at 3:19); B uld20 (Big Bang 1's only hole eaten, 24 hit), uld11 and
uld5 (P1 cascades from healers dead in Big Bang 2's cast), uld14 (Berserk); C uld21 (the pair star and an under-star
together in Big Bang 2's cast, 6), uld9 (wave 4's pair drained 17 s after Big Bang 3's hit, 11 + 11).

**Stop rules.** Not polished: kills A 14/21, B 9/22, C 11/23 (job 1: 6, 6, 8). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).

**Verdict on round 37: held** (66 pulls against w77's 70). `--phasing` missed strips 46 → 0; `algalon phase strip
hold` vetoed `hand of protection on party` 147 times in 44 pulls; Black Hole DoT deaths after the strip 7 → 0, DoT
overall 46 → 35 (Big Bang 2 cast 37 → 24). Kills fell on the extra job only (14/36 against job 1's 20/30, r36's
like); the change holds one spell in the ~31 s around each Big Bang, and one build calls no regression.

**Q12.** `--tankheal`, job 1: swap tank deaths a minute at 3 alive 0.61 (r36 0.56); after the first P1 healer death
2.53 a pull. Keep Q11.

**Picked: phase 1 healer deaths** (failure 2; Q11 in r35 addressed only the tank side). The pull's outcome follows
them: no P1 healer death 32/38 kills (r36 build), 25/26 (r37); any 11/32, 9/40. The first healer death's cause in
those 72: star explosion 49 (Big Bang 2 approach 12, cast 14), Barrage 7, Cosmic Smash 5, his melee 4, Black Hole
DoT 3. Healer health just before the explosion that killed them (first such death per pull, 136 pulls, 57 cases):
under 50% 26, 50-70% 17, 70-85% 1, 85%+ 13, the last all with 6-16 k of Barrage on them in the 8 s around it.
Examples: w79 uld11 Uldfae (resto shaman) at 17% 8 s and 21% 3 s before the 3:38.68 explosion (16.3 k landed);
uld22 Uldqab (holy paladin) full, 16.5 k at 3:18.61 and two 7.8 k Barrages at 3:19.10 with six constellations within
12 yd. r37's `--healerblast` baseline: 299 phase 1 explosions hit a healer, 111 with one under the line; 74 healer
explosion deaths, 59 under the line at the hit.

**Root cause: a plan gap, not a bug.** Nothing heals healers first: raid healers run the generic heal strategy, and
the encounter's own pick serves only tank healers (`GetAlgalonTankHealPick`, `AlgalonHealing.cpp:162-252`: holder
under 50%, then itself under 50%, then the partner). The planner holds paced kills while anyone is under the line
(`RaidAffordsExplosion`, `AlgalonStars.cpp:314`), but `deadline` and drain deaths can't wait
(`AlgalonStars.cpp:569-578`), so they land on whoever is low, healers included. Q13 asks for the priority.
Review, `--healerblast` by star on the 66: drained 17, chewed 16, Big Bang 2 cast 14, `deadline` 13, after-hit
under-stars 7, `urgent` 4, pair 2, paced 1. The paced hold works; Q13 reaches the 37 drains and focus kills, the
rest are failure 3 and splashed stars (failure 4).

Checked and dropped: an explosion in Big Bang 2's last 16 s split w79 job 1 (56% kills against 91% without) but
not w77's 70 (60% against 69%).

**Change.** No strategy change. Reader: `--healerblast` (`healer_blast_rows`, `healer_blast_deaths`, `blast_kind`;
tests `HealerBlasts`). Docs: `docs/raids/ulduar/algalon.md` reader list. No shared code.

**Next window should show.** On this build, nothing new to judge; once Q13 is built, `--healerblast`'s healers under
the line at phase 1 explosions well under 111 in 66 pulls and healer deaths to drains and focus kills well under 37
(74 overall), P1 healer deaths in well under 40 of 66 pulls, and kills up with them.

**Not picked.** Berserk (stuck). Big Bang 2 cast and after-hit star explosions (stuck). The dead-disperser drains
and uld20's eaten Big Bang 1 hole (leads, State). The extra job's low kills (no cause found). Leads moved out of
State: splash the hold misses (Fire Nova, 61657 read as positive; Magma Totem, live Consecrations, Ignite); a chased
swap tank leaving its hold at walk + 2 s past a meteor or hole goes `noshelter` 0.1-1 s short.
