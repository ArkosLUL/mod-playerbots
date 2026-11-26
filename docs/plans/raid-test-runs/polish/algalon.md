# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-22: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; one finisher takes each star's last ticks) and paces the rest one at a time, 8 s apart, clear of meteors,
casts and their aftermaths. Hiders reach their hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are
phased a field pulse (up to 1.2 s) later. The handler (the third tank) kites constellations into spare holes; the
swap tank not holding him taunts constellations off healers in the 30 s before each cast. Holes are the raid's
shelter; the swap pair, going last, needs one within ~43 yd of the tank slot. Three constellations wake at P1 + 60
and dive on healers as the shelter kill lands (~1:31). Wave 2's single star can't live to Big Bang 2 (drain death
P1 + 176.5); until r23 it died as a `deadline` kill at P1 + 162-175 on the unphased raid.

What kills raids: Berserk (w57: 8 wipes; phase 1 294-312 s in the kills, P1 median 306.5 s among pulls reaching P2)
and, newly first in w57, tanks dead to Big Bang: 20 tank deaths in 12 pulls (w56 6), then him loose. Phase 1 runs
long on dead damage dealers (star explosions, Barrage) and melee out of his reach (w57 a pull: Cosmic Smash 254 s,
the stage 62, `nearhole` 34). C still collapses in phase 1 on stars over a drained raid.

**Compositions on 42db19dba (window 57, round 22; one pull in each of 30 pools).** Clean A 3/10, B 5/10, C 1/10
(w56 4, 5, 3).

| Design | Clean | Not clean |
|---|---|---|
| A | uld13, 19, 22 | kills uld25 20 (P2 69 s), uld28 7; Berserk wipes uld1 (P1 311 s; Big Bang 2-3 a tank each), uld7 (317), uld10 (333; Big Bang 2 two tanks, holes 2), uld16 (323; Big Bang 2 the pair 49-63 yd from any hole); uld4 P1 wipe (Big Bang 3 both pair tanks, its near hole eaten at the cast start) |
| B | uld2, 17, 23, 26, 29 | P1 wipes uld8 (Smash 3:30, Big Bang 2 and 3 a tank each), uld11 (Big Bang 3 all three tanks), uld14 (Big Bang 2-3 tank hits, Barrage, tank at 4:25); uld5 (tanks dead, loose, wipe 6:20); Berserk wipe uld20 (311) |
| C | uld9 | kills uld12 18, uld18 8 (Big Bang 2 a tank), uld24 7; P1 wipes uld3 (Barrage, Big Bang 3 a tank), uld6 (tank 1:29, stars on a drained raid 3:12-3:30, Big Bang 3 a tank); uld30 (tanks dead, wipe 6:22); Berserk wipes uld15 (308), uld21 (305), uld27 (351) |

No build has met the done rule for all three designs; A met it on 37cc72a94 and c9b718c29 (two pools each), A and B
on ce636f992, C on 008c167b4.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (tank healers disc + resto
druid, so two raid healers); 0.9-1.5 k/s behind in P1's first 200 s of its collapses, so more of C under the line
for stars and Barrage.

**Open failures, ranked (window 57, `--deaths`: 599 dead; loose 304, on tank 95, star explosions 88, Barrage 45,
Big Bang 24, Smash 16; phase 1: loose 109, star explosions 88, Barrage 45, on tank 35, Big Bang 14).**

1. Berserk: 8 wipes, P1 median unchanged. Picked r17 (holes), r21 (Smash), r22 (`nearhole` wait): a fourth pick
   calls stuck.
2. Tanks hit at Big Bang (`--pairhole`, P1 casts): 42 hits, 20 dead (w56 17, 6; w55c 12, 3). Nearest hole to the
   tank slot over 43 yd in 16 of 90 casts: 24 hits, 10 dead (w56 11 casts, 5 hits). Built r23 (Q7). Within 35 yd
   still 14 hits, 9 dead (w56 6): holes eaten at the cast start, the handler on `hold` (uld4 Big Bang 3 4:57.2).
3. Star kills on a drained raid: 21 `deadline` kills 0-22 s before Big Bang 2's cast, 11 dead, 4.5 under the line
   each (w56 25, 32 dead). Stuck (r2, r3, r7), waived once by Q8: built r23.
4. Under-stars going off in a Big Bang cast on bots outside a field: picked r6, r10, r20 and still present: stuck.
5. Tank deaths with tank healers alive (C most): Q2 stands. Barrage 45.

Leads, not picked:

- Holes eaten in the cast's first second with the handler on `hold` and the pair still out (uld4 Big Bang 3).
- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3, after a star 3-4 ticks early.
- The Cosmic Smash dodge breaks a cast only from its own action, which can't run mid-cast (same pitfall as r20).
- Dives and area threat: a constellation diving on a healer past the only hole before Big Bang 1, or one pulled
  across by the swap tank's Consecration.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Finisher overshoot by its own shots: Explosive Shot ticks after the finish, Chimera, Kill Shot.
- Phase 2 Unleashed Dark Matter loose 9-64 s each.
- Splash on a finished under-star (Living Bomb, Ignite, Wandering Plague; Mirror Image).
- Kite blocked 15-30 s: the handler in `taunt` with one held, a hole spare, its taunt cooling.
- Under-star release reads a stale bulk speed: `CommitBulkSpeed` commits only when the focus leaves a star.
- Tank healers heal only the pair: with both tanks topped they idle while the raid sits under the line.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rarely exercised.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: two holes kept out of the kite from 60 s before each Big Bang (user Q4 (a)) — held.
- r6: the meteor wait skipped when a star dies in the cast; a released star draining into the cast stretches the
  hide — held.
- r7: no kill lands 5-10 s after an impact while anyone is under the line (`smashrecovery`) — held. Tank druids stay
  in bear form — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut at once; the target guard judges the spell's own target;
  Explosive Shot ticks count in `pendingHp` — held (cuts nothing already flying).
- r10: Revenge held near stars; bots' pets' area and chain autocasts off near stars (`algalon.petsplash`) — held.
- r11: the swap tank not holding him taunts constellations off healers in the 30 s before each cast
  (`algalon.offtaunt`, user Q4 (b)) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on (`algalon.finishstar`,
  `algalon.finisher`) — held.
- r13: the tick breaks a personal-node Ice Block once its star is dead and none explodes on the bot within 4.5 s
  (`algalon.unblock`); class Deterrence held for unphased bots in P1 he is not hitting — held.
- r15: on 25-man two more ranged join the star team from wave 3's spawn to Big Bang 2's cast (user Q6), measured
  speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member (`FinishHandOverHp`), restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot (`MeleeHoleSpot`, `algalon.spot` `melee`) — held.
- r19: with Big Bang due or `urgent` running, the handler taunts only along lines clear of the raid's holes and
  `urgent`'s star (`side`/`blocked`), and holding stays 12 yd off them (`clear`) — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast (`algalon.hidebreak`) — held.
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash to the nearest clear spot 3 yd inside his melee
  reach first (`algalon.dodge` `reach`) — held, partly (Smash out-of-reach 225 → 254 s a pull in w57).
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast
  (`MeleeLeavesForFarHole`) — held on its mechanic (`nearhole` 98 → 34 s a pull, lead 11-14.5 → 5 s), no P1 gain.
- r23: the pair star (Q7) and `drainwait` (Q8) — pending.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after the strip.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast, and the
  `nearhole` spots are 22-30 yd out (r10).
- Capping the hand-off by what the finisher alone does by 3 s before the cast (r17): the team kept Big Bang 2's
  last stars to the cast, two team volleys `early` and one stall `above`, 2 wipes (w50); backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the bulk aims at the band's top tick, so the
  stars die no later; it only narrows the band.

**User answers in force:**

- 2026-11-24 (replaces 2026-11-22's "a kill isn't expected, stop rules waived" after window 34's first kills):
  Algalon runs under the normal done rule, each of A, B, C clean on one build (no hard mode to check), and the stop
  rules (polished, stuck) apply again.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers. Built r11.
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now. Algalon's own hold stays, no
  shared change.
- Q6 (2026-11-25, yes): on 25-man only, two more ranged join the star team (five members) from wave 3's spawn to Big
  Bang 2's cast. Built r15.
- Q7 (2026-11-26, yes): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite. Built r23.
- Q8 (2026-11-26, yes): the stuck rule on star kills over a drained raid is waived once: a due kill waits while
  anyone is under the line where its drain death is clear. Built r23.

**Open questions:** none.

## Round 23 (2026-11-26, window 57 build 42db19dba: round 22)

**Data.** `window57-algalon.md` (30 pulls, uld1-uld30); every pull's `--summary`, `--melee`, `--verdict`,
`--deaths`, `--bigbang`, `--holes`, `--stars` and the new `--pairhole`; the same for w56 (`--bigbang`, `--verdict`,
`--stars`, `--pairhole`) and w55c (`--bigbang`) for like counts. Scratch `alg23/`: per cast the nearest hole to the
tank slot and the stars near it in the 60 s before (folded into `--pairhole`), star deaths before Big Bang 2.

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 3, B 5, C 1 of 10). Berserk not picked (a fourth pick calls stuck). Star kills on a
drained raid stuck, waived once by the user (Q8). This round builds the user's answers Q7 and Q8.

**Verdict on round 22 (melee leave for the far hole just in time): held on its mechanic, no P1 gain**, every
composition. `--melee` P1 `nearhole` seconds a pull A 32, B 33, C 36 (w56 mean 98; aim ≤ 40 met); melee's median
lead Big Bang 2 5.0 s (3.1-7.7), Big Bang 3 4.8 (3.6-6.8; w56 11-14.5). In-reach P1 seconds a pull A 1788 → 1754,
B 1754 → 1712, C 1754 → 1918; Smash out-of-reach rose 225 → 254. P1 median among pulls reaching P2 306.5 s (w56
306); Berserk wipes 8 (8), kills 14 (16). Melee late into holes not read beyond star explosion deaths (88, w56
81). Watch, not a regression call: tank Big Bang hits 12 → 17 → 42 over w55c-w57, which r22 can't reach (it moves no
tank and no star); the far half is where stars died, the near half holes eaten in the cast.

**Built: Q7, the pair star.**

- Evidence (`--pairhole`, 90 P1 casts): nearest hole to the tank slot within 35 yd in 59 (14 tank hits), 35-43 in
  15 (4), over 43 in 16 (24 hits, 10 dead). Each far cast had a star within 35 yd of the slot in the 60 s before,
  mostly gone under, its hole landing at hit − 4 .. hit + 0.6. uld16 Big Bang 2: holes 2, pair 49-63 yd off, both
  dead, wipe. Core: wave 2's lone star always spawns at slot 3 (`CollapsingStarPos[3]`, 54 yd from the tank slot).
- `PlanPairStar` (`AlgalonUnder.cpp:99`): with no hole outside the kite within 35 yd of the tank slot
  (`PairHoleUp`, `AlgalonCommon.cpp:206`), the star nearest the slot within 35 yd, 16 yd off the hold spot first,
  is latched while within 43 yd (`algalon.pairstar`) and kept out of the under plan (`:329`). With no hole at all it
  is the shelter star (`:141`), and `urgent` takes the shelter star before the lowest (`UrgentStar`,
  `AlgalonCommon.cpp:306`): w57's Big Bang 1 shelter kills landed 36-55 yd off the slot in 8 casts.
- `StarWindow` (`AlgalonStars.cpp:533`): from 45 s before the cast the pair star is due, label `pair`, behind every
  star dying sooner; aftermath and `smashrecovery` hold it, the raid's health doesn't; his ring filter only, never a
  fallback, and with no other star due the open kills still run (`:608`).
- Kite (`KiteableHole`, `AlgalonKiting.cpp:83`): the only hole within 35 yd of the tank slot is never kited (the
  hold spot rule stays).
- Review fix: a running pair kill fell to the `open` rule a tick later (label `open`, kept only with nobody within
  5 yd), so the reader counted a second window; it now keeps `pair` and its ring rule (`focusByPair`) like
  `deadline`. The reader's new docstring went (comments rule).

**Built: Q8, `drainwait`** (`AlgalonStars.cpp:571`): a due star whose own forecast death is clear of blackouts, the
last explosion and every other forecast death ± 8 s isn't opened while anyone is under the explosion's line; one due
because its own death collides still goes. Baseline: 21 `deadline` kills 0-22 s before Big Bang 2's cast, 11 dead
(w56 25, 32 dead).

Both bots only, 10 and 25 alike (the room, slots and spawn points are the same); a human tank changes only who the
pair is. Shared code: none. Reader `--pairhole` (`pair_hole_rows`, test `PairHole`); `pair` opens a kill window,
plan mark `p`. `docs/raids/ulduar/algalon.md` records both rules.

**Next window should show.** `--pairhole`: casts with the nearest hole over 43 yd from the tank slot well under 16
of 90 (aim ≤ 5) and tank hits there under 24; pair stars dying by `pair`, `open` or `urgent` before each cast within
35 yd of the slot. Big Bang 2 is the tight one (meteor at cast − 22, wave 2's death at cast − 4), so expect fewer
pair kills there. `--stars`: `drainwait` in the window timeline and wave 2's star drained at ~P1 + 176.5 rather than
killed at 167-175; dead to star deaths 0-22 s before Big Bang 2's cast under 11. Watch: an extra raid-wide explosion
per cast from the pair kill (star explosion deaths, w57 88), under-stars released `late` for Big Bang 2 (the pair
kill takes the team off the bulk), and a raid entering Big Bang 2's void just after wave 2's drain explosion.
