# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`),
tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull, `--bigbang` and `--stars` ~15 s, the
rest ~2 s: run them per pull in parallel. Rounds 1-29: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all professions at 450 (perks, enchants). From
window 53b `uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3). Windows 61-66 traces are RaidObs
schema v17. From window 63 he runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with
a fight-end reset. From window 64 the core is `36aa5ea3b`: his script only renamed a constant; its shared Spell and
Unit changes are unchecked against him.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's five, and a second one on
Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at a time, 8 s apart, clear
of meteors, casts and their aftermaths. Wave 3 joins Big Bang 2's plan at its spawn by the carried bulk speed.
Between cast − 15 and − 8 a bulk overrunning the cast releases the stars with most left `late` to pacing. An
under-star above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their
hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later. The
handler (the third tank) kites constellations into spare holes; the swap tank not holding him taunts constellations
off healers in the 30 s before each cast. A chased bot's constellation follows it in and closes the hole within
about a second, so it takes a hole of its own (r30), else hides last. The swap pair needs a hole within ~43 yd of
the tank slot (the pair star, Q7). Wave 2's single star drains to death at P1 + 176.5, 4 s before Big Bang 2's
cast, or dies as a `deadline` kill at P1 + 142-175. Big Bang 2's approach is the crowded one: wave 3 spawns at cast
− 44, the meteor at cast − 22, wave 2's death at cast − 4, the pair star and two or three under-stars inside those
44 s. He resets (Ascend) the moment nobody unphased is left.

**The Berserk margin.** Kills run P1 268-307 s (0-8 dead in it) and P2 51-72 s. w66's Berserk wipes ran P1
315-370 s with 4-31 dead in it (uld17, uld23: 318-324 s with 4-5 dead). P1 deaths decide Berserk, a dead tank most.

**Compositions on 8b01793b7 (window 66, round 29; one pull in each of 30 pools).** Kills A 9, B 6, C 7 (w65 7, 6,
6); clean A 9, B 4, C 5. A meets the done rule on this build.

| Design | Kills | Wipes |
|---|---|---|
| A | uld1 1, uld4 1, uld7 0, uld10 0, uld13 1, uld16 0, uld19 0, uld22 2, uld28 2 | Berserk uld25 (P1 316 s; tanks dead from 5:13, after Big Bang 3, 14 dead in P1) |
| B | uld2 0, uld5 0, uld8 5, uld11 11, uld14 1, uld29 8 | Berserk uld17 (P1 318 s, 4 dead), uld23 (324 s, 5); P2 uld26 (tanks dead after Big Bang 3, loose 19); P1 uld20 (a tank dead at 3:08, 4 tank deaths before Big Bang 3, Ascend) |
| C | uld6 2, uld9 10, uld18 2, uld21 8, uld24 2, uld27 0, uld30 1 | Berserk uld12 (P1 370 s, tanks dead from 5:40, 31), uld15 (321 s, 9); P2 uld3 (11 dead in P1, loose 11 in P2) |

**C** (w36-37): prot paladin + blood DK pair, no holy paladin (two raid healers): more of C under the line for
stars and Barrage.

**Open failures, ranked (window 66, `--deaths`: 308 dead, w65 451; loose 126, on tank 53, star explosions 43,
Barrage 27, Smash 22, Black Hole DoT 12, Big Bang 7; `--segments`, w65 in brackets: Berserk 101 (173), Big Bang 2
approach 20 (15), cast 23 (74), after 17 (36), Big Bang 3 approach 17 (42), cast 31 (26), after 17 (13), P2 56 (52)).**

1. Tank deaths with tank healers alive and the loose cascade (179 of 308; uld20, uld25, uld26, uld3): Q2 stands.
2. Berserk: 5 wipes (w65 8). Picked r17, r21, r22: stuck; its lever is P1's deaths (the margin above).
3. Chased bots sharing a hole (`--caughtout`): w66 19 holes, 2 bots left out (uld2, uld21). Picked r29, built Q10
   in r30.
4. Big Bang 2's under-stars after the hit: late hand-offs above band w62 6 of 9, w63 7 of 10, w64 4 of 10, w65 3
   of 16. Stuck after r13, r25, r26; Q9's waiver spent on r28.
5. Under-stars going off in a Big Bang cast on bots outside a field: stuck since r20.
6. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.

Leads, not picked:

- Swap tanks on `noshelter` with no near hole (w66 uld2, 8, 13, 23: nearest 15-64 yd; uld8's Uldcab dead twice).
  Big Bang 2's pair star (latched at cast − 44) is due behind wave 2's star, which dies at cast − 8 .. − 4, so it
  dies 40-49 s after the cast (w65 uld4, 10, 18, 21). A plan change (Q7's kill order).
- The second finisher is mostly the shadow-priest soaker: its Mind Blast put w65 uld9's star under band (2.6%, off
  at hit − 5.8, 3 dead).
- r27's carried bulk speed overshoots Big Bang 2's own bulk (median 1.42×); `late` releases 61-71%.
- A pair star taken off an under-star late is not killed (w64 uld3 69%, 6 dead; uld7 57%).
- Older leads (soakers unhealed after cast explosions, tank healers idle on a topped pair, a disperser's `deadline`
  death, the handler's hold walk, `PlanPairStar` at 17%, paced kills in the under plan, splash `early` releases,
  `urgent` and meteors, Smash drag, Drain Soul, phase 2 Dark Matter): rounds 27-29, then history.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rarely exercised.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: two holes kept out of the kite from 60 s before each Big Bang (user Q4 (a)) — held.
- r6: no meteor wait when a star dies in the cast; a released star draining into it stretches the hide — held.
- r7: no kill lands 5-10 s after an impact while anyone is under the line (`smashrecovery`); tank druids stay in
  bear form — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut at once; the target guard judges the spell's target — held.
- r10: Revenge held near stars; bots' pets' area and chain autocasts off near stars (`algalon.petsplash`) — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held for unphased bots in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent` on, the handler's taunt lines clear the raid's holes and `urgent`'s star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast — held.
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash 3 yd inside his reach first — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast — held on its
  mechanic, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held on its mechanic; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside keeps 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held (w64 5, all 61-71%).
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held: no Big Bang 2
  with a disperser plans under two (w63 4); overshoots (lead).
- r28: Q9's second finisher on Big Bang 2's late hand-offs and resumes (`algalon.cofinisher`) — held on its
  mechanic (above band 40% → 19%), not on deaths (after the hit 14 → 18).
- r29: with a star under, chased bots (bar tanks above the explosion's top roll) hide last to walk + 2 s before
  the earliest under-star death; the handler's kite hole counts only while reachable — held (holes closed by chased
  bots outside the tanks, holes/hit/dead, 5/12/10 → 2/1/0; no far kite hole left a handler out).
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — pending.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after the strip.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast, the `nearhole`
  spots are 22-30 yd out (r10).
- Capping the hand-off by what the finisher alone does by 3 s before the cast (r17): 2 wipes (w50); backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.

**User answers in force:**

- 2026-11-28, replacing 2026-11-24's normal done rule: polished at 8 of 10 kills per composition on one build,
  whatever the deaths; the stuck rule still applies.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers. Built r11.
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now; no shared change.
- Q6 (2026-11-25, yes): on 25-man only, two more ranged join the star team from wave 3's spawn to Big Bang 2's
  cast. Built r15.
- Q7 (2026-11-26, yes): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite. Built r23.
- Q8 (2026-11-26, yes): the stuck rule on star kills over a drained raid is waived once. Built r23.
- Q9 (2026-11-28, yes, after one window on r27): the stuck rule on Big Bang 2's after-hit under-stars is waived once
  for a second finisher (the next smallest hits, cast-time spells only) on hand-offs in its last 15 s. Built r28.
- Q10 (2026-11-28, yes): in the cast a chased bot takes the nearest hole no other hider is bound for when it can be
  in it 1.5 s before the hit, and waits last at the raid's hole only when none is. Built r30.

**Open questions:** none.

## Round 30 (2026-11-28, window 66 build 8b01793b7: round 29)

**Data.** `window66-algalon.md`; every w66 pull's `--caughtout`, `--deaths`, `--segments`, `--phases`; `--bigbang`
on uld2, 9, 12, 20, 21, 24, 29; `--caughtout` again with this round's own-hole and shared lines.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 9, B 6, C 7 of 10 (the 8-of-10-kills rule), so A alone meets it on this
build. Berserk stuck (r17, r21, r22); Big Bang 2's after-hit under-stars stuck (r13, r25, r26; Q9 spent on r28).

**Verdict on round 29: held, in every composition.** `--caughtout`, holes closed on bots still bound for them
(holes/hit/dead): by chased bots outside the tanks 2/1/0 (w65 5/12/10): B uld2 Big Bang 1 (healer Uldyae in at
− 3.9 s, tank Uldyaa 18 yd off, hit), B uld20 Big Bang 3 (melee closer, Uldoaq at the rim, not hit); A and C none.
By chased tanks 6/0/0 (w65 4/2/1): B uld20, uld29; C uld9, uld12, uld21, uld24. No handler on `noshelter` with a
far kite hole (w65 2, both dead). Big Bang 2's cast segment fell 74 → 23 and star explosions 90 → 43 in the same
window; r29 can't claim all of that.

**Picked: Q10**, the user's yes of 2026-11-28. The new `--caughtout` lines on w66: 19 holes were the last shelter
of two or more chased bots on `hold` (16 of 30 pulls), 2 bots left out: uld2 Big Bang 1 (Uldyaa, Uldyab and
Uldyae on one of 2 holes; the healer in at − 3.9 s, Uldyaa out and hit, then `noshelter` 45 yd from the other) and
uld21 Big Bang 3 (Uldpaz, Uldpad and Uldpab on the pair hole, one of 3; Uldpab out, `noshelter` 45 yd from the
next). The other 17 all got in, 11 within 0.1 s of each other (both last at walk + 2 s); nearly all hold a tank.
Root cause: `ShelterHole` (`AlgalonCommon.cpp:259` on the window's build) gives a chased bot its latched or nearest
hole like any hider and `CountHidersOut` leaves chased bots out of the count, so nothing keeps two of them off one
hole, and r29's hold-last only times a lone one.

**Fix.**

- `AssignOwnHoles` (`AlgalonHide.cpp`, in the tick after `CountHidersOut`): in the cast each chased bot without one
  gets a hole (`algalon.ownhole`), nearest bot-hole pair first, that no other unphased hider is bound for (bots by
  `ShelterHole`, the handler too, humans by the nearest hole; chased bots' current picks aside, a chased handler's
  reachable kite hole counted as its own), in reach (`ShelterInReach`: walk + 1.5 s) by a straight walk clearing
  every other hole like a dodge (`WalkClipsOtherHole`). Kept for the cast; dropped for a dead owner or a gone hole.
- `ShelterHole`: the kite hole in reach, then the own hole, then the latched hole unless it is another bot's own,
  then `NearestShelter`, which now weighs own holes like kite holes (+1000 yd).
- The owner's `hidersOut` is 0, so it goes in at the hiders' margin; a chased bot with none keeps r29's hold-last
  at its shelter, and so does an owner whose hole a human is nearest to.

Bots only (a human counts as a hider at its nearest hole), 10 and 25 alike. Shared code: none. Reader:
`--caughtout` lists own holes (`in by the hit`) and holes shared by chased bots (`left out`); test `CaughtOut`
extended. Doc: `docs/raids/ulduar/algalon.md` Constellations (a hole of its own), The trace.

**Next window should show.** `--caughtout`: own holes given in most pulls, nearly all in by the hit; holes shared
by chased bots well under 19 (aim ≤ 8) with at most 2 bots left out; holes closed on bound bots no worse than 2/1/0
outside the tanks and 6/0/0 by tanks. Watch: a swap tank sent to a far own hole slowing the pickup after the cast
(`--loose`, `--swaps`), Big Bang 2 and 3 cast segments (23, 31), tanks on `noshelter`.

**Not picked.** Tank deaths and the loose cascade (179 of 308; Q2 stands): uld20 lost a tank at 3:08 and four
more before Big Bang 3, uld25 and uld26 theirs after Big Bang 3, uld12 from 5:40. Berserk (stuck): uld17 and uld23
ran P1 318-324 s with 4-5 dead. Swap tanks on `noshelter` with no near hole (lead).
