# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--melee`,
`--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-26: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all professions at 450 (perks, enchants). From
window 53b `uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean
per design. Windows 61-63 traces are RaidObs schema v17. From window 63 he runs on his own gate (`AlgalonGate`:
`IN_PROGRESS`, or in combat short of `DONE`) with a fight-end reset; `e976e0bd8`'s default gate does not reach him.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; one finisher takes each star's last ticks, up to 12.5% on 25-man) and paces the rest one at a time, 8 s
apart, clear of meteors, casts and their aftermaths. Wave 3's stars join Big Bang 2's plan at their spawn only if
the carried bulk speed fits them; with none planned no bulk runs to measure it again (r27). Bulk finishes mostly
end 15-50 s before the cast; one still running in the last 15 s meets the `nearhole` approach. Between cast − 15
and − 8 a bulk overrunning the cast releases the stars with most left `late` to pacing. An under-star above its
band at the cast goes off after the hit on the raid just out of the void. Hiders reach their hole by hit − 5.5 at
best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later. The handler (the third
tank) kites constellations into spare holes; the swap tank not holding him taunts constellations off healers in
the 30 s before each cast. Holes are the raid's shelter; the swap pair, going last, needs one within ~43 yd of the
tank slot (the pair star, Q7). Three constellations wake at P1 + 60 and dive on healers as the shelter kill lands
(~1:31). Wave 2's single star drains to death at P1 + 176.5, 4 s before Big Bang 2's cast, or dies as a `deadline`
kill at P1 + 142-175. Big Bang 2's approach is the crowded one: wave 3 spawns at cast − 44, the meteor at cast − 22,
wave 2's death at cast − 4, the pair star and two under-stars all inside those 44 s. He resets (Ascend) the moment
nobody unphased is left.

What kills raids: phase 1 collapses round Big Bang 2 (w63: cast 90 dead, after it 121) and the tank and loose
cascade after it (w63 loose 129, on tank 75); Berserk fell to 2 wipes (w62 8).

**Compositions on e976e0bd8 (window 63, round 26; one pull in each of 30 pools).** Clean A 8/10, B 4/10, C 3/10
(w62 4, 5, 3).

| Design | Clean | Not clean |
|---|---|---|
| A | uld1, 4, 7, 10, 13, 16, 19, 28 | kill uld25 7; P1 wipe uld22 (an `urgent` kill next to the shelter star before Big Bang 1, 11 dead with the priest, no disperser for Big Bang 2) |
| B | uld11, 17, 26, 29 | kill uld23 20 (Berserk 13); P1 wipes uld2 (two `early` under-stars in Big Bang 2's cast, 27 dead), uld5 (a late pair star 0.7 s before wave 2's drain death, 18), uld8 (the near hole eaten mid-cast, 19 to Big Bang), uld20 (one wave-3 star planned under); Berserk wipe uld14 |
| C | uld6, 9, 18 | kills uld15 6, uld21 7 (three under-stars in the cast on runners, 9); P1 wipes uld3 (no wave-3 star planned under, its three after the hit, 15), uld12 (two under-stars after the hit, 10), uld24 (one above its band, 7), uld27 (four tank deaths after Big Bang 1), uld30 |

No build has met the done rule for all three designs; A met it on 37cc72a94, c9b718c29 and e976e0bd8, A and B on
ce636f992, C on 008c167b4.

**C against A and B** (w36-37): pair prot paladin + blood DK, no holy paladin (two raid healers): more of C under
the line for stars and Barrage.

**Open failures, ranked (window 63, `--deaths`: 440 dead, w62 561; loose 129, star explosions 124, on tank 75,
Barrage 45, Big Bang 28, Smash 20, Black Hole DoT 13; `--segments` P1: Big Bang 2's approach 37, cast 90, after it
121, Big Bang 3's approach 62, cast 27; Berserk 40, w62 151).**

1. Big Bang 2's under-stars going off after the hit: kept stars above their band at the cast 8 (w62 8), after-hit
   dead 46 → ~19. Picked r13, r25, r26 and still present: **stuck** (Q9).
2. Wave 3 left out of Big Bang 2's under plan by a slow carried bulk speed (uld3, 8, 10 none, uld20 one; w62
   uld17 one): picked r27.
3. Tank deaths with tank healers alive and the loose cascade (C most): Q2 stands.
4. Under-stars going off in a Big Bang cast on bots outside a field (uld2 27, uld21 9): stuck since r20.
5. Berserk: 2 wipes (w62 8). Picked r17, r21, r22: a fourth pick calls stuck.
6. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.

Leads, not picked:

- The handler on hold walks his constellations past the raid's near hole in the cast; one ate it at cast + 3.5 s
  and the hiders' re-route to the far one ran out of time (w63 uld8, 19 dead; w62 uld21 Big Bang 3, 20).
- A stray phase lost the pair hole at cast − 11 s; `PlanPairStar` took an under-star at 17% with the finisher on
  it, and the `deadline` fallback, its drain death being in the cast, landed it 0.7 s before wave 2's (uld5, 18).
  The fallback takes any separation over a natural one of 0.
- `urgent` with no hole before Big Bang 1 killed an under-star 0.6 s before the shelter star died chewed (uld22).
- The finisher alone runs ~0.7 %/s beyond the drain in Big Bang 2's last 15 s (w61 0.9): a 5-member hand-off
  (12.5%) under ~15 s before the cast can't reach the line.
- A finish star wandering 42-63 yd from every hole: no `nearhole` point within 28 yd of it (w62 uld10).
- The under plan's work ignores paced kills (the pair star, wave 2's deadline).
- Soakers dead to Big Bang 2 after explosions in its cast took their health; nothing heals them.
- `early` releases off splash (Living Bomb, Wandering Plague, Consecration, pets).
- Tank healers heal only the pair: with both tanks topped they idle while the raid sits under the line.
- Older leads (`urgent` and meteors, Smash drag, Drain Soul, phase 2 Dark Matter): round 27, then history.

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
- r9: casts on an under-star the team left are cut at once; the target guard judges the spell's own target —
  held (cuts nothing already flying).
- r10: Revenge held near stars; bots' pets' area and chain autocasts off near stars (`algalon.petsplash`) — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on — held.
- r13: the tick breaks a personal-node Ice Block once its star is dead and none explodes on the bot within 4.5 s;
  class Deterrence held for unphased bots in P1 he is not hitting — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent` on, the handler taunts only along lines clear of the raid's holes and
  `urgent`'s star, and holds 12 yd off them — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast — held.
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash to the nearest clear spot 3 yd inside his reach
  first — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast — held on its
  mechanic, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held on its mechanic; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a buried slot's step-aside keeps 8 yd off a dying star —
  held on both; above band at the cast 9 → 10.
- r26: `late` releases take the stars with most left, the finish star kept first — held: Big Bang 2's `late`
  releases 6, all at 53-70% (w62 6 of 14 under 35%), each off 28-32 s after the hit or killed before the cast, ≤ 1
  dead; after-hit under-star dead 46 → ~19.
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans, each in the cycle it began in
  (`algalon.bulkspeed`) — pending.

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

- 2026-11-28, replacing 2026-11-24's normal done rule: polished at 8 of 10 kills per composition on one build, whatever the deaths (window 63: kills A 9, B 5, C 5); the stuck rule still applies.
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

**Open questions:**

- Q9 (r27): Big Bang 2's kept under-stars still reach the cast above their band (8 a window) and go off after the
  hit (~19 dead): stuck after r13, r25, r26. The lead behind most of them is the lone finisher, ~0.7 %/s beyond
  the drain, on a hand-off that comes under ~15 s before the cast. Waive the stuck rule once to try a second
  finisher (the next smallest hits, cast-time spells only) on a hand-off inside the cast's last 15 s?
  Recommended: yes, after one window on r27, since more wave-3 stars under Big Bang 2 changes that count; r17's
  cap on the hand-off is the rejected alternative.

## Round 27 (2026-11-28, window 63 build e976e0bd8: round 26)

**Data.** `window63-algalon.md`, `window62-algalon.md`; every w63 pull's `--verdict`, `--deaths`, `--stars`,
`--segments`; uld8 `--bigbang`, `--holes`, `--phasing`, `--constellations` and positions; uld5, uld3, uld10, uld22
notes; the BB1 bulk spans and BB2 under counts of every w62 and w63 pull (scratch `alg27/`). The build also
carries `ba5d5a178`/`70379252c` (his gate, between-pulls rows, fight-end reset) and `e976e0bd8`, whose default-gate
change only touches `BossStateGateOpen`, which `AlgalonGate` does not use.

Deaths per pull: the compositions table. P1 by `--segments`, w62 → w63: Big Bang 1's approach 11 → 12, Big Bang
2's approach 25 → 37, its cast 98 → 90, after it 65 → 121, Big Bang 3's approach 65 → 62, its cast 53 → 27, after
it 80 → 16; Berserk on 151 → 40.

**Stop rules.** Not polished (A 8, B 4, C 3 of 10; A meets it). Big Bang 2's under-stars after the hit picked
r13, r25, r26 and still present: stuck, left alone, Q9. Berserk not picked (a fourth pick calls stuck). The pick
below is a new failure.

**Verdict on round 26: held.** Big Bang 2's `late` releases 14 → 6, none under 35% (w62 6): uld28 53%, uld17 58%
(killed before the cast, 0 dead), uld6 67%, uld1 68%, uld25 69%, uld30 70% (off 28-32 s after the hit, 0-1 dead).
After-hit under-star dead 46 → ~19 (uld24 7, uld12 5, uld2 4, uld6 1); kept stars above their band at the cast 8
(w62 8, 10.9-16.1%): A 1, B 3, C 4.

**Picked: wave 3 left out of Big Bang 2's under plan** (bug: "Wave 3 must go under"; the plan's speed is a
mis-measurement). Big Bang 2's planned under-stars: w63 uld3 0, uld8 0, uld10 0, uld20 1 (uld22's 0 had no
disperser); w62 only uld17 1. A wave-3 star joins at its spawn if the bulk's work by the measured speed ends 5 s
before the cast (`PlanUnderStars`, `AlgalonUnder.cpp:400`), and its work left never shrinks while untouched, so a
no at the spawn stands until a bulk re-measures, which never comes with none planned. The speed carried from Big
Bang 1 was its last bulk span of 4 s (from the switch) alone, emulated from the trace: uld3 +0.5 %/s beyond the
drain, uld8 +0.9, uld10 +0.4, uld20 +0.7, each with the finisher off it; the cycle's spans averaged +1.7, +0.5,
+2.0, +1.2. uld3's wave 3 then sat paced: 1876 killed at 4:06, 1877 and 1878 drained 4:20.7 and 4:23.7 on 11-14
under the line, 15 dead, a wipe. Also `CommitBulkSpeed` stamped a span cut by the cast with the new cycle
(`bigBangCount` rises first, `AlgalonTick.cpp:111`), so the next plan dropped the speed for the paced kills'.

**Fix.** The bulk's spans add up per cycle, each counted in the cycle it began in (`bulkFromCycle`); at the
cycle change the plan takes the ending cycle's mean (team size time-weighted), or the paced kills' after under
4 s of bulk; within a cycle the latest 4 s span still rules, so `late` release timing is unchanged. Emulated on
the BB1 spans, the carried speed for 5 members rises from a median 0.62 to 0.85 of Big Bang 2's own bulk
(w62 0.77 → 0.92), and uld3, uld10 admit 2. 10 and 25 alike; bots only run the bulk, a human's damage only moves
the health it reads. Probe `algalon.bulkspeed` on the tracker at each cycle change; reader `--stars` prints it per
Big Bang and a phase 1 Big Bang with none planned; new `--segments` (deaths per Big Bang approach, cast and after,
then P2 and Berserk), tests in `UnderBulk` and `DeathCauses`. Shared code: none. Doc: `docs/raids/ulduar/algalon.md`
Stars, Plan.

**Not picked.** uld8's hole eaten mid-cast, uld5's late pair star and fallback, uld22's `urgent` pair (one pull
each, leads); tank deaths (Q2).

**Leads moved out of State.** `urgent`'s shelter kill ignores meteors (w61 uld9); a dead finisher's replacement
is elected by class, not reach; a pair kill runs on once the raid drops under the line; the holder's own Smash
dodge drags him over 5 yd in 30% of waves, and the 19 yd hold then keeps melee off him; a team warlock's Drain
Soul under 25% zeroes its star's work left (`pendingHp`); phase 2 Unleashed Dark Matter loose 9-64 s each, the
kite blocked 15-30 s with a hole spare.

**Next window should show.** `--stars`: fewer phase 1 Big Bang 2s with a disperser planning under two under-stars
(w63 4: uld3, 8, 10 none, uld20 one); emulated, uld3 and uld10 reach two, but a cycle whose whole Big Bang 1 bulk ran
slow still plans none (uld8's mean +0.5 is under its latest span's +0.9); its `algalon.bulkspeed` line within
~0.6-1.0 of the bulk's own; `--segments` after Big
Bang 2 under w63's 121. Watch: `late` releases at Big Bang 2 (w63 6, all ≥ 53%) and kept stars above band (8).
