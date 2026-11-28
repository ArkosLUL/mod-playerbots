# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-25: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.
Windows 61-62 traces are RaidObs schema v17 (raid procs nobody catalogued kept).

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; one finisher takes each star's last ticks, up to 12.5% on 25-man) and paces the rest one at a time, 8 s
apart, clear of meteors, casts and their aftermaths. Bulk finishes mostly end 15-50 s before the cast; one still
running in the last 15 s meets the `nearhole` approach. Between cast − 15 and − 8 a bulk overrunning the cast
releases stars `late` to pacing. An under-star above its band at the cast goes off after the hit on the raid just
out of the void. Hiders reach their hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field
pulse (up to 1.2 s) later; one missing a pulse at ~hit − 4.3. The handler (the third tank) kites constellations into spare holes; the swap tank not
holding him taunts constellations off healers in the 30 s before each cast. Holes are the raid's shelter; the swap
pair, going last, needs one within ~43 yd of the tank slot (the pair star, Q7). Three constellations wake at P1 + 60
and dive on healers as the shelter kill lands (~1:31). Wave 2's single star drains to death at P1 + 176.5, 4 s
before Big Bang 2's cast, or dies as a `deadline` kill at P1 + 142-175. Big Bang 2's approach is the crowded one:
wave 3 spawns at cast − 44, the meteor at cast − 22, wave 2's death at cast − 4, the pair star and two under-stars
all inside those 44 s. He resets (Ascend) the moment nobody unphased is left.

What kills raids: phase 1 collapses at Big Bang 2 (w62: 7 P1 wipes, 4 of them C) and Berserk (w62: 8 wipes, w61 5).
Phase 1 runs long on dead damage dealers and melee out of his reach.

**Compositions on 0241babb6 (window 62, round 25; one pull in each of 30 pools).** Clean A 4/10, B 5/10, C 3/10
(w61 7, 5, 3).

| Design | Clean | Not clean |
|---|---|---|
| A | uld7, 10, 16, 25 | kills uld4 15, uld22 21; P1 wipe uld1 (Big Bang 3's pair star on 14 under, 8 dead); Berserk wipes uld13, 19, 28 |
| B | uld2, 8, 14, 20, 29 | P1 wipes uld17 (Big Bang 2's cast star on 10, a drained star on 12 under), uld23 (an `early` under-star in Big Bang 2's cast); Berserk wipes uld5, 11, 26 |
| C | uld3, 6, 24 | kill uld27 10; P1 wipes uld9 (Big Bang 2's star above its band, 7 dead), uld12 (wave 2's star 3.1 s after a deadline kill, 7 dead), uld18 (Big Bang 2's `late` star at 19% off at hit + 1.1, 10 dead), uld21 (Big Bang 3 with no hole, 20 dead); Berserk wipes uld15 (a `late` star at 22%, 10 dead), uld30 |

No build has met the done rule for all three designs; A met it on 37cc72a94 and c9b718c29 (two pools each), A and B
on ce636f992, C on 008c167b4; on 26ff1522a A 7 of 10, on 0241babb6 B 5.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (two raid healers); 0.9-1.5
k/s behind in P1's first 200 s of its collapses, so more of C under the line for stars and Barrage.

**Open failures, ranked (window 62, `--deaths`: 561 dead, w61 491; loose 188, star explosions 156, on tank 90,
Barrage 47, Big Bang 25, Smash 19, Black Hole DoT 16; phase 1 by segment: Big Bang 2's cast 98 (star 60), after it
65, Big Bang 3's approach 65, its cast 53).**

1. Big Bang 2's under-stars going off after the hit (w62 46 dead in 6 pulls, w61 ~25): `late` releases at 19-29%
   (r26), kept stars above their band from a late hand-off the finisher alone can't close (uld9, 19, 22, 30), a
   late bulk (uld1, 18) or a far finish star (uld10). Picked r13, r25, r26: a fourth pick calls stuck.
2. Berserk: 8 wipes (w61 5). Picked r17 (holes), r21 (Smash), r22 (`nearhole` wait): a fourth pick calls stuck.
3. Tank deaths with tank healers alive (C most): Q2 stands.
4. Under-stars going off in a Big Bang cast on bots outside a field: picked r6, r10, r20 and still present: stuck.
5. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.
6. Big Bang 3 with no hole (uld21: 5 holes to the kite, 4 stray; `urgent`'s kills in the cast, 20 dead): one pull.

Leads, not picked:

- The finisher alone runs ~0.7 %/s beyond the drain in Big Bang 2's last 15 s (w61 0.9): a 5-member hand-off
  (12.5%) under ~15 s before the cast can't reach the line.
- A finish star wandering 42-63 yd from every hole: no `nearhole` point within 28 yd of it (uld10, 8.2 s over 35 yd).
- The under plan's work ignores paced kills (the pair star, wave 2's deadline): Big Bang 2's last under-star gets
  the team at cast − 10..− 5 (uld1, 18, 19, 22).
- A `late` star at 50%+ costs 0-4 dead after the aftermath (uld4, 12, 16, 21).
- Soakers dead to Big Bang 2 after explosions in its cast took their health (uld9, 18); nothing heals them.
- `urgent`'s shelter kill ignores meteors (w61 uld9). A dead finisher's replacement is elected by class, not reach.
- A bulk stalled on a star at −0.0 %/s (w61 uld2). Big Bang 1 with nobody unphased within 120 yd (w59 uld16).
- `early` releases off splash (Living Bomb, Wandering Plague, Consecration, pets). A pair kill runs on once the raid
  drops under the line. Holes eaten in the cast's first second with the handler on `hold` and the pair still out.
- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Phase 2 Unleashed Dark Matter loose 9-64 s each; kite blocked 15-30 s with a hole spare.
- `CommitBulkSpeed` commits only when the focus leaves a star: release reads a stale bulk speed.
- Tank healers heal only the pair: with both tanks topped they idle while the raid sits under the line.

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
- r9: casts on an under-star the team left are cut at once; the target guard judges the spell's own target;
  Explosive Shot ticks count in `pendingHp` — held (cuts nothing already flying).
- r10: Revenge held near stars; bots' pets' area and chain autocasts off near stars (`algalon.petsplash`) — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on (`algalon.finishstar`,
  `algalon.finisher`) — held.
- r13: the tick breaks a personal-node Ice Block once its star is dead and none explodes on the bot within 4.5 s
  (`algalon.unblock`); class Deterrence held for unphased bots in P1 he is not hitting — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member (`FinishHandOverHp`), restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot (`MeleeHoleSpot`, `algalon.spot` `melee`) — held.
- r19: with Big Bang due or `urgent` on, the handler taunts only along lines clear of the raid's holes and
  `urgent`'s star, and holds 12 yd off them — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast (`algalon.hidebreak`) — held.
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash to the nearest clear spot 3 yd inside his melee
  reach first (`algalon.dodge` `reach`) — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast
  (`MeleeLeavesForFarHole`) — held on its mechanic, no P1 gain.
- r23: the pair star (Q7) — held: tank Big Bang hits 42 → 20, dead 20 → 7. `drainwait` (Q8) — its target missed on
  w59; w61 Big Bang 2's approach star dead 43 → 23.
- r24: the finisher casts no instant on its finish star — held on its mechanic; finishes slower (above band 4 → 9).
- r25: the `nearhole` spot of a ranged team member on an under-star keeps the star 12-28 yd off; a buried slot's
  step-aside keeps 8 yd off a dying star — held on both (finishes over 35 yd on `nearhole` 3 → 1, no soaker
  phased at a hit); above band at the cast 9 → 10.
- r26: `late` releases take the stars with most left, the finish star kept first — pending.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after the strip.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast, the `nearhole`
  spots are 22-30 yd out (r10).
- Capping the hand-off by what the finisher alone does by 3 s before the cast (r17): the team kept Big Bang 2's
  last stars to the cast, two team volleys `early` and one stall `above`, 2 wipes (w50); backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the bulk aims at the band's top tick, so the
  stars die no later; it only narrows the band.

**User answers in force:**

- 2026-11-24 (replaces 2026-11-22's waiver, after window 34's first kills): the normal done rule, each of A, B, C
  clean on one build (no hard mode to check), and the stop rules (polished, stuck) apply again.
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

## Round 26 (2026-11-28, window 62 build 0241babb6: round 25)

**Data.** `window62-algalon.md` and `window61-algalon.md` (30 pulls each); every w62 pull's `--verdict`, `--deaths`,
`--stars`, every w61 pull's `--deaths`, `--stars`; uld21 `--bigbang`, `--phasing`, `--holes`; uld10 and uld22
finisher positions, casts and holes from the raw trace. Scratch `alg26/`: deaths per Big Bang segment, star
explosions by plan, bulk and finisher pace per window, `late` releases.

Deaths per pull: the compositions table in State. P1 by segment (approach = the 30 s before a cast, cast = the cast
+ 19 s), w61 → w62: Big Bang 1's approach 5 → 11, Big Bang 2's approach 33 → 25, its cast 101 → 98 (star 41 → 60),
after it 96 → 65, Big Bang 3's approach 63 → 65, its cast 22 → 53 (uld21 20), after it 44 → 80; Berserk on 122 →
151.

**Stop rules.** Not polished (A 4, B 5, C 3 of 10). Berserk not picked (a fourth pick calls stuck). The pick is the
third of Big Bang 2's under-stars going off after the hit (r13, r25): still present next window, it calls stuck.

**Verdict on round 25: held on its mechanisms, its target missed.**

- Finishers on `nearhole` over 35 yd from their star: w61 uld4 14.3 s, uld30 9.4, uld1 5.1 → w62 only uld10 (8.2 s:
  both holes 42-63 yd from the wandering star, no point 22 yd round one within 28 yd of it).
- No soaker phased before a hit (w61 uld5's Ascend).
- Under-stars above their band at the cast (reader tally) 9 → 10, at Big Bang 2 7 → 8 (A 2 → 4, B 2 → 3 with uld11's
  1851, a pair star the reader counts, C 5 → 3), further above it (w61 10.8-14.9%, w62 12.2-25.3%); Big Bang 2's
  after-hit dead ~25 → 46. Below band 12 → 9. One build: no regression call.
- The bulk's pace in Big Bang 2's approach held (+3.5 %/s beyond the drain from cast − 46 to − 15 in both); in its
  last 15 s the bulk ran 24 s summed over pulls (w61 3 s) and the finisher +0.7 %/s (w61 +0.9): more work left late.

**Picked: `late` releases of nearly finished under-stars** (bug: `late` is meant to free the bulk so pacing kills
the star). Big Bang 2 saw 14 `late` releases (w61 6), 6 at 19-29%: uld15 1884 22% at cast − 13.9, uld18 1844 19% at
− 10.9, uld20 1839 29%, uld21 1862 27%, uld29 1890 21%, uld3 1860 21%. In 5 of those pulls the big star (52-68%)
went `late` 1-3 s later anyway. Two drained into hit + 1.1 s: uld18 3:35.670 on 16 under, 10 dead; uld15 3:35.686 on
21 under, 10 dead; both wipes. `PlanUnderStars` (`AlgalonUnder.cpp:350`) sorted kept stars bulk- or finish-latched
first, then most left, and released whatever overflowed the cast after them: a latched big star nearly filling the
time pushed a small one with seconds of work over.

**Fix.** The late budget sorts the finish star first, then least left first, so an overflow releases the stars with
most left (dying furthest past the hit, pacing's after the aftermath) and keeps the near-done ones under. 10 and 25,
no hard mode; the bulk and finisher are bots, a human's damage only moves the health it reads. Shared code: none.
Reader: `--stars` under-star lines print each star's death against that Big Bang's hit and the raid dead to it
(`under_cycles` `died`, test in `StarsUnder`). Doc: `docs/raids/ulduar/algalon.md` `late`.

**Not picked.** The slow finisher on a late hand-off (uld9, 19, 22, 30; r17's cap by its own reach was rejected);
the far finish star (uld10); Big Bang 3 without a hole (uld21, one pull); soakers dead to Big Bang 2 (uld9, 18).

**Next window should show.** `--stars` Big Bang 2: no `late` release under 35% (w62 6 of 14); under-stars going off
after the hit on fewer dead (w62 46 → < 20); `late` stars at 50%+ going off 25 s or more after the hit with ≤ 4 dead
each. Watch: the bulk dropping a latched big star mid-work, near-done stars still reaching the cast above their band.
