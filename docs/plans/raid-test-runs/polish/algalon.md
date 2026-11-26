# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--constellations`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`.
Rounds 1-21: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6); each wave chips everyone within ~20 yd 4-8 k on 25-man. Star waves every 60 s from P1 + 16.5
top up to four alive and drain 1 %/s: 4, then 1, then 3 (4 when wave 2's star died first), then up to 4. The
planner puts most stars under Big Bang (the bulk takes each to the top tick of a 4-5 tick band that dies in
hit − 4 .. hit + 0.6, while the raid is phased; one finisher takes each star's last ticks) and paces the rest one
at a time, 8 s apart, clear of meteors, casts and their aftermaths. Hiders reach their hole by hit − 5.5 at best
from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later: 96% by hit − 4 after r20. The
handler (the third tank) kites constellations into spare holes; the swap tank not holding him taunts
constellations off healers in the 30 s before each cast. Holes are the raid's shelter. Three constellations wake
at P1 + 60 (1:26) and dive on healers just as `urgent` (no hole, cast ≤ 30 s) kills the shelter star (~1:31):
until Big Bang 1 that is the raid's only hole. Wave 2's single star can't live to Big Bang 2 (its drain death is
P1 + 176.5); it dies as a `deadline` kill at P1 + 162-175 s on the unphased raid.

What kills raids: Berserk above all (w56: phase 1 287-311 s in the kills, 318-360 s in the Berserk wipes; phase 2
50-55 s). Phase 1 runs long on dead damage dealers (star explosions, Barrage) and on melee out of his reach: ~400 s
a pull in w56, from Cosmic Smash waves (226, r21), the `nearhole` wait before each cast (98, r22) and the stage at
the pull (60). Then tank deaths and him loose: C collapses in phase 1 (5 of 10 in w56) after stars on a drained raid
take healers, or the pair is caught outside a hole at Big Bang.

**Compositions on 6d49b57ea (window 56, round 21; one pull in each of 30 pools).** Clean A 4/10, B 5/10, C 3/10
(w55c 3, 1, 2).

| Design | Clean | Not clean |
|---|---|---|
| A | uld4, 7, 22, 28 | kills uld13 7, uld25 9 (Big Bang 2 on all three tanks, their hole eaten in the cast); Berserk wipes uld1 (P1 360 s), uld10 (344), uld19 (326, Big Bang 2 on the pair); uld16 (stars, tanks dead from 4:25, P1 never ended) |
| B | uld2, 5, 8, 23, 29 | uld14 kill 12 (stars, Smash); Berserk wipes uld11 (318), uld17 (354; a star at a meteor's impact 1:48, 4 dead), uld20 (351; melee out of reach 628 s), uld26 (325) |
| C | uld3, 12, 18 | uld15 kill 18 (P2 68 s); uld27 Berserk wipe (330); P1 collapses: uld21 (two stars 0.7 s apart 5.6 s before Big Bang 2, 10 dead), uld9 (Big Bang 2 holes 49-62 yd off, a star on 18 under the line after it, 6 dead), uld6 (Big Bang 2 on a tank 47 yd from any hole), uld24 (a tank dead to Big Bang 2's meteor and a star, Ascend 4:38), uld30 (Big Bang 3 on both pair tanks 52-60 yd from any hole) |

No build has met the done rule for all three designs; A met it on 37cc72a94 and c9b718c29 (two pools each), A and B
on ce636f992, C on 008c167b4.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (tank healers disc + resto
druid, so two raid healers); 0.9-1.5 k/s behind in P1's first 200 s of its collapses, so more of C under the line
for stars and Barrage.

**Open failures, ranked (window 56, `--deaths`: 525 dead; loose 266, on tank 97, star explosions 81, Barrage 31,
Big Bang 19, Smash 13; phase 1: loose 115, star explosions 81, on tank 38, Barrage 31).**

1. Berserk: 8 wipes (uld16 too, its tanks dead) and 4 kills over 5 dead past it; P1 among pulls reaching P2
   median 306 s (w55c ~310). Picked r17 (melee
   held off by holes), r21 (Cosmic Smash), r22 (`nearhole` wait): a fourth pick calls stuck.
2. Star kills outside the casts on a drained raid: P1 39 dead to focus kills, 19 to stars chewed. Worst: wave 2's
   `deadline` kill at P1 + 167-175 s, ~10 s after a meteor, with 5-11 under the line: 23 dead in 10 pulls (18 in C).
   Picked r2, r3, r7 and still present: stuck by the stop rule, left alone (Q8).
3. The swap pair caught outside a hole at Big Bang (`noshelter`): 17 tank hits in 10 pulls (A 6, C 3, B 1), 6 tank
   deaths, uld30's wipe. Half the hole was 47-70 yd off at the cast (a tank covers ~43), half a constellation ate
   it in the cast before the tanks, going last, got there. Plan change: Q7.
4. Under-stars going off in a Big Bang cast on bots outside a field: picked r6, r10, r20 and still present (w56 15
   dead): stuck, left alone.
5. Tank deaths with tank healers alive (C most): Q2 stands. Barrage 31.

Leads, not picked:

- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3, after a star 3-4 ticks
  early.
- The Cosmic Smash dodge breaks a cast only from its own action, which can't run mid-cast (same pitfall as r20).
- Dives and area threat: a constellation diving on a healer past the only hole before Big Bang 1, or one pulled
  across by the swap tank's Consecration.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Finisher overshoot by its own shots: Explosive Shot ticks after the finish, Chimera, Kill Shot.
- Phase 2 Unleashed Dark Matter loose 9-64 s each.
- Splash on a finished under-star (Living Bomb, Ignite, Wandering Plague; Mirror Image).
- Kite blocked 15-30 s: the handler in `taunt` with one held, a hole spare, its taunt cooling.
- Under-star release reads a stale bulk speed: `CommitBulkSpeed` commits only when the focus leaves a star.
- Tank healers heal only the pair: with both tanks topped they idle while the raid sits under the line (C has
  two raid healers for 21 bots).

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
  reach first (`algalon.dodge` `reach`) — held, partly: P1 `smash` out-of-reach seconds A 267 → 203, B 309 → 241,
  C 324 → 232 a pull (aim ≤ 150 missed); Smash deaths 25 → 13.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast
  (`MeleeLeavesForFarHole`) — pending.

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

**Open questions:** Q7 and Q8 (round 22).

## Round 22 (2026-11-26, window 56 build 6d49b57ea: round 21)

**Data.** `window56-algalon.md` (30 pulls, uld1-uld30); every pull's `--summary`, `--phases`, `--verdict`,
`--melee`, `--deaths`; `--stars` on uld4, uld12, uld18, uld28; `--bigbang` on uld19, uld25, uld28, uld30; `--smash`
on uld20, uld27; w55c's `--melee` (`alg21/`) for like counts. Scratch `alg22/`: star deaths by planner window with
the dead each took, the raid under the explosion line over time, melee `nearhole` leave and settle times (the
first folded into `--melee`).

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 4, B 5, C 3 of 10). Stuck, left alone: under-stars in a cast (r6, r10, r20) and,
newly called, star kills on a drained raid (r2 `recovery`, r3 carried kill, r7 `smashrecovery`; still 39 P1 dead to
focus kills). Berserk is picked by a third cause (r17 holes, r21 Cosmic Smash): allowed, a fourth calls stuck.

**Verdict on round 21 (melee dodge Cosmic Smash inside his reach): held, partly**, in every composition.
`algalon.dodge` `reach` in all 30 pulls (30-140 changes a pull). P1 out of reach in a wave to 3 s past its impact:
A 267 → 203 s a pull, B 309 → 241, C 324 → 232 (all 8,733 → 6,765, −23%; aim ≤ 150 missed); in reach A 1544 → 1788,
B 1676 → 1754, C 1737 → 1754. Smash deaths 25 in 13 of 29 pulls → 13 (`--deaths`; 17 by killing blow, 9 pulls). P1
among pulls reaching P2: median 306 s (w55c ~310); Berserk wipes 8 (w55c 11); kills 16 (13).

**Picked: Berserk, through melee waiting on `nearhole` before each cast.**

- `--melee` P1 out of reach on `nearhole`: 0-227 s a pull, mean 98 (all 30: 2,933 s).
- uld20 Big Bang 2 and 3: all 8 melee took `nearhole` 14.0-14.8 s before the cast and stood still 1.5-4.0 s later;
  `--melee` `nearhole` 212 s, the pull's P1 351 s.
- All 30 pulls: per leave, median lead 11-14.5 s before the cast, walk done in a median 2-4 s (p90 up to 10 s);
  2,883 melee seconds standing on the spot before the cast, ~96 a pull.
- Cause: `FarHoleSpot` (`AlgalonPositions.cpp:85`) gates every bot on `BigBangDueWithin(…_FAR_HOLE_SECONDS = 15)`, a
  lead set for ranged 45-64 yd from the only hole (doc). Melee lose all damage there; ranged mostly keep casting.

**Bug**: the strategy keeps melee on him until the walk to their hole is due, but the far-hole approach takes
them off ~11 s early. **Fix** (`AlgalonPositions.cpp:76`, `AlgalonCommon.h:164`): outside the cast, a bot that is not
ranged takes the `nearhole` spot only once its straight walk there at its own run speed plus 3 s
(`ULDUAR_ALGALON_MELEE_FAR_HOLE_MARGIN_MS`) is all that is left before the cast (`MeleeLeavesForFarHole`); ranged keep
15 s; the spot, the hide and the cast are unchanged. The test reads the bot's own distance and speed, so once it
walks the lead shrinks with the clock and the spot holds (review: at a flat 7 yd/s the ret paladins, ~8 yd/s with
Pursuit of Justice, and the cat, ~9, outran the clock and dropped the spot mid-walk; speeds from uld w56 snapshots).
Bots only, 10 and 25 alike; a human is never moved and changes nothing for the bots. Shared code: none.

**Reader.** `--melee` prints per Big Bang how long before the cast melee first took `nearhole` (median, latest,
earliest; `melee_nearhole_leads`, test `test_melee_leaving_for_a_far_hole_are_timed_against_the_cast`).
`docs/raids/ulduar/algalon.md` records the rule and the line.

**Q7 (plan change, the swap pair outside a hole at Big Bang).** 17 tank hits in 10 pulls, 6 tank deaths; uld30
lost both pair tanks at Big Bang 3 (52-60 yd from any hole) and wiped. Half are holes beyond the ~43 yd a tank
covers in the cast (uld6 47, uld27 54, uld10 62, uld1 70 yd); half a hole a constellation ate in the cast before the
tanks, going last, got there (uld25 Big Bang 2 3:30.8, all three tanks; uld28, uld19). Choice: (a) from 15 s before
the cast the holder walks him along the edge toward the raid's nearest hole until both pair tanks are within 40 yd
of it; (b) the star team kills one star within 35 yd of the tank slot before each cast as the pair's own hole, kept
out of the kite; (c) leave it. Recommended: (b): (a) moves him off the hold spot the rings, star clearances and the
melee arc are keyed on, while (b) only chooses where a paced kill lands. Neither stops the holes eaten in the cast.

**Q8 (stuck rule waiver).** Wave 2's star dies on the raid at P1 + 167-175 s in nearly every pull: its `deadline`
kill lands ~9 s before its drain death, 8-10 s after a meteor, with 5-11 under the line (uld12 3:13.4: 11 under,
3 dead; C's two raid healers lifted 15 chipped bots only to 11 in 8 s). The planner holds a due kill on a low raid
only 16 s after a hit or 10 s after an impact. Waive the stop rule to try holding a due kill while anyone is under
the line when its drain death is clear of blackouts and other stars? Recommended: yes; the drain death then lands
at the latest moment, with up to 9 s more healing.

**Not picked.** Star kills on a drained raid and under-stars in a cast (stuck); the pair at Big Bang (Q7); the
`stage` wait at the pull (60 s a pull, by design); Barrage; Q2.

**Next window should show.** `--melee`: each Big Bang's melee `nearhole` median lead about 4-7 s (w56 11-14.5), P1
`nearhole` seconds well under w56's 98 a pull (aim ≤ 40) and in-reach seconds up; P1 among pulls reaching P2 below
306 s, fewer Berserk wipes. Watch: melee phased after hit − 4 or hit by an under-star in the cast (`--bigbang`
pinned and late hiders), melee arriving at `nearhole` after the cast start.
