# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-24: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.
Window 61 traces are RaidObs schema v17 (raid procs nobody catalogued kept).

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; one finisher takes each star's last ticks, up to 12.5% on 25-man) and paces the rest one at a time, 8 s
apart, clear of meteors, casts and their aftermaths. Bulk finishes mostly end 15-50 s before the cast; one still
running in the last 15 s meets the `nearhole` approach. An under-star above its band at the cast goes off after the
hit on the raid just out of the void. Hiders reach their hole by hit − 5.5 at best from the 22 yd `nearhole` spots
and are phased a field pulse (up to 1.2 s) later. The handler (the third tank) kites constellations into spare
holes; the swap tank not holding him taunts constellations off healers in the 30 s before each cast. Holes are the
raid's shelter; the swap pair, going last, needs one within ~43 yd of the tank slot (the pair star, Q7). Three
constellations wake at P1 + 60 and dive on healers as the shelter kill lands (~1:31). Wave 2's single star drains to
death at P1 + 176.5, 4 s before Big Bang 2's cast, or dies as a `deadline` kill at P1 + 142-175. Big Bang 2's
approach is the crowded one: wave 3 spawns at cast − 44, the meteor at cast − 22, wave 2's death at cast − 4, the
pair star and two under-stars all inside those 44 s. He resets (Ascend) the moment nobody unphased is left.

What kills raids: phase 1 collapses at Big Bang 2 (w61: 9 P1 wipes, 6 of them C) and Berserk (w61: 5 wipes; P1
median 298.7 s among 21 pulls reaching P2, w59 301.7 among 19). Phase 1 runs long on dead damage dealers and melee
out of his reach.

**Compositions on 26ff1522a (window 61, round 24; one pull in each of 30 pools).** Clean A 7/10, B 5/10, C 3/10
(w59 3, 5, 0).

| Design | Clean | Not clean |
|---|---|---|
| A | uld10, 13, 16, 19, 22, 25, 28 | P1 wipe uld4 (Big Bang 2's above-band star, then tanks dead at Big Bang 3's approach); Berserk wipes uld1, 7 |
| B | uld2, 8, 11, 14, 23 | kill uld29 8; P1 wipes uld5 (the soaker phased by a fresh hole 0.8 s before Big Bang 2's hit: Ascend), uld20 (tanks dead from P1 + 210 with tank healers alive); Berserk wipes uld17, 26 |
| C | uld12, 21, 27 | P1 wipes uld3, 18, 24, 30 (Big Bang 2's above-band stars, uld30 also an `early` star in the cast), uld6 (Big Bang 2 holes over 43 yd for 10, stars in the cast), uld9 (no hole, `urgent`'s kill on a meteor); Berserk wipe uld15 |

No build has met the done rule for all three designs; A met it on 37cc72a94 and c9b718c29 (two pools each), A and B
on ce636f992, C on 008c167b4; on 26ff1522a A 7 of 10.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (two raid healers); 0.9-1.5
k/s behind in P1's first 200 s of its collapses, so more of C under the line for stars and Barrage.

**Open failures, ranked (window 61, `--deaths`: 491 dead, w59 649; loose 203, star explosions 105, on tank 80,
Barrage 48, Smash 24, Black Hole DoT 11, Big Bang 7; phase 1: loose 110, star 105, on tank 49, Barrage 48).**

1. Under-stars above their band at the cast (w61 9, 7 at Big Bang 2; w59 4), going off 1-6 s after the hit: ~25
   dead, in 5 of 9 P1 wipes (uld3, 4, 18, 24, 30). The finisher over 35 yd off on `nearhole` (uld1, 4, 30), dead in
   the approach (uld3, 18), or in reach but too slow without instants (uld24). Picked r25.
2. Berserk: 5 wipes (w59 10). Picked r17 (holes), r21 (Smash), r22 (`nearhole` wait): a fourth pick calls stuck.
3. Tank deaths with tank healers alive, the collapses of uld6, 9, 20 (C most): Q2 stands.
4. Under-stars going off in a Big Bang cast on bots outside a field: picked r6, r10, r20 and still present: stuck.
5. Star kills on a drained raid round Big Bang 2 (`deadline` 16 dead, `drainwait` 7): Q8's waiver spent.

Leads, not picked:

- `urgent`'s shelter kill ignores meteors: uld9 lost its last hole at cast − 51 (a kite, then a constellation 3.7 yd
  up), the kill landed on a meteor (6 dead).
- A dead finisher's replacement is elected by class, not reach (uld3: 40 yd out, 6.5 s before the cast).
- The finisher's own pace without instants: 0.82 %/s a finish second (w59 1.16); a finish handed over under ~12 s
  before the cast can't reach the line alone (uld24).
- A bulk stalled on a star at −0.0 %/s (uld2 Big Bang 1: 26.2% at the cast).
- Big Bang 1 with nobody unphased within 120 yd at the hit (w59 uld16, the soaker dead 3.6 s after it).
- `early` releases off splash: w61 15 (w59 25), Living Bomb, Wandering Plague, Consecration, pets.
- A pair kill runs on once the raid drops under the line (r23: health never holds one).
- Holes eaten in the cast's first second with the handler on `hold` and the pair still out.
- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Phase 2 Unleashed Dark Matter loose 9-64 s each; kite blocked 15-30 s with a hole spare.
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
  reach first (`algalon.dodge` `reach`) — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast
  (`MeleeLeavesForFarHole`) — held on its mechanic, no P1 gain.
- r23: the pair star (Q7) — held: tank Big Bang hits 42 → 20, dead 20 → 7. `drainwait` (Q8) — its target missed on
  w59; w61 Big Bang 2's approach star dead 43 → 23.
- r24: the finisher casts no instant on its finish star — held on its mechanic (`early` releases with a finisher
  instant in their share 11 → 1, below band at the cast 24 → 12); finishes slower (above band 4 → 9).
- r25: the `nearhole` spot of a ranged team member on an under-star keeps the star 12-28 yd off; a buried slot's
  step-aside keeps 8 yd off a dying star — pending.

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

## Round 25 (2026-11-28, window 61 build 26ff1522a: round 24)

**Data.** `window61-algalon.md` (30 pulls, uld1-uld30); every pull's `--verdict`, `--phases`, `--deaths`, `--stars`,
`--pairhole`, `--bigbang`, `--collateral`, `--defensives`; uld5 and uld9 `--holes`, `--phasing`; the new `--stars`
finish fields on every w61 and w59 pull. Scratch `alg25/`: P1 deaths per Big Bang segment, star deaths by plan and
window, finisher pace and reach, positions round uld5's soaker.

Deaths per pull: the compositions table in State. P1 deaths by segment (approach = the 30 s before a cast, cast =
the cast + 11 s): Big Bang 1's approach 5, after it 5, Big Bang 2's approach 33 (star 23, w59 43; C 22), its cast
58 (star 31, Smash 9), after it 146 (loose 66, on tank 27, star 26), Big Bang 3's approach 56, its cast 9, after 46.

**Stop rules.** Not polished (A 7, B 5, C 3 of 10). Berserk not picked (a fourth pick calls stuck). The pick: under-
stars going off after Big Bang 2's hit, second time (r13 took it through the team's Ice Block and Deterrence).

**Verdict on round 24 (finisher instants): held on its mechanic.** No finisher instant cast after a hand-off; the
ones left in `its own` (Explosive 28 finishes, Chimera 10, Aimed 9) were cast just before it (uld24 Aimed Shot at
3:15.6, the finish 3:16.3). `early` releases with a finisher instant in their share 11 → 1 (Explosive Shot ticks).
Per composition, at the cast below band A 12 → 5, B 5 → 3, C 7 → 4; `early` A 13 → 8, B 1 → 2, C 11 → 5. Cost:
the finisher's own pace 1.16 → 0.82 %/s a finish second, above band A 2 → 2, B 1 → 2, C 1 → 5. Clean pulls 8 → 15.

**Picked: under-stars above their band at Big Bang 2's cast** (9 at a cast, 7 at Big Bang 2; ~25 dead, 5 of 9 P1
wipes). Each died 1-6 s after the hit on 12-23 unphased just out of the void: uld24 9 dead, uld18 5, uld30 5, uld3 4,
uld4 2. Causes, from the new finish fields:

- On `nearhole`, out of reach (bug): uld4 Ulduaj took `nearhole` at 3:11.7 (cast − 15) and stood 44 yd off its finish
  star 14.3 s (45.3 → 10.8%, its own 5.9%); uld30 Ulefak 40-51 yd off 9.4 s, own 0.0% (`steady shot` FAILED, `far
  hole killed reach spell`); uld1 5.1 s. `RawSlot` (`AlgalonPositions.cpp:276`) ran `FarHoleSpot` before
  `StarTeamSpot` and placed the spot 22 yd round the hole nearest the bot's slot, toward the slot; uld4 had a hole
  16 yd from the star, uld30 one 4.4 yd from it.
- Finisher dead in the approach: uld3 (3:20.0, replacement Uldzau 38-40 yd out, walked in, one Steady Shot), uld18
  (3:24.2). Lead.
- In reach, too slow: uld24 Uldsak 25-28 yd off, 31.9 → 11.3% in 10.4 s, own 7.8% (one Steady Shot every ~6.7 s
  between vetoed instants). Lead.
- uld2's Big Bang 1 star at 26.2%: a team stall, no finish. Lead.

**Second pick (independent, small): the soaker walked into a fresh hole** (uld5, 23 dead, the only Ascend). In Big
Bang 2's cast Uldvao's slot was buried; `DisplaceFromHoles` (`AlgalonPositions.cpp:332`) put it 3.3 yd from a star
at 0.03%, which died at 3:32.744; the walk went on into its field, phased 3:33.785, 0.84 s before the hit, nobody
unphased within 120 yd: Ascend. It checks holes and markers, not dying stars, though the raw slot's check does.

**Fix.**

- `RawSlot` takes the team spot first; for a ranged star team member whose focus or finish star is an under-star,
  `FarHoleSpot` measures from that spot and `UnderStarHoleSpot` picks the point 22 yd round any non-kite hole that
  keeps the star 12-28 yd off, nearest the bot, else the one nearest that band. Everyone else unchanged.
- `DisplaceFromHoles` skips points within 8 yd of a dying star.

Bots only, 10 and 25 alike (a human is never moved). Shared code: none. Reader: `--stars` bulk finishes print the
finisher's seconds over 35 yd from its star and on `nearhole` (`far_ms`, `nearhole_ms`, test `UnderFinish`). Doc:
`docs/raids/ulduar/algalon.md` "Holes are a resource".

**Not picked.** Berserk (stuck if picked); tank deaths with healers alive (Q2); `urgent` on a meteor (uld9); star
kills on a drained raid (Q8 spent).

**Next window should show.** `--stars` bulk finishes: finishes on `nearhole` with little or no time over 35 yd (w61
uld4 14.3 s, uld30 9.4, uld1 5.1); under-stars above their band at the cast 9 → ≤ 4, at Big Bang 2 7 → ≤ 3, their
after-hit dead ~25 → < 10; `--phasing`: no soaker phased before a hit. Watch: hiders late from the new spots (Big
Bang cast star deaths on runners, Smash deaths there), `early` releases (w61 15) and below band (12).
