# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--constellations`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`.
Rounds 1-20: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6). Star waves every 60 s from P1 + 16.5 top up to four alive and drain 1 %/s: 4, then 1, then 3
(4 when wave 2's star died first), then up to 4. The planner puts most stars under Big Bang (the bulk takes each to
the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is phased; one finisher takes each
star's last ticks) and paces the rest one at a time, 8 s apart, clear of meteors, casts and their aftermaths.
Overshoot leaves under-stars 1-4 ticks early: 49 of ~210 in-cast star deaths in w53b came at hit − 5..−3. Hiders
reach their hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s)
later: 90% by hit − 4 in w53b, 96% in w55c after r20. The handler (the third tank) kites constellations into spare holes; the swap
tank not holding him taunts constellations off healers in the 30 s before each cast. Holes are the raid's shelter.
Three constellations wake at P1 + 60 (1:26) and dive on healers just as `urgent` (no hole, cast ≤ 30 s) kills the
shelter star (~1:31): until Big Bang 1 that is the raid's only hole.

What kills raids: Berserk above all (w53b: phase 1 288-311 s in the kills, 315-377 s in the Berserk wipes; phase 2
52-71 s). Phase 1 runs long on dead damage dealers (w53b, pulls reaching phase 2: star explosions 3079 dead DPS
seconds, Barrage 1318) and on the Big Bang tax: melee damage halves from cast − 13 s (28% of the 17 s before the
cast out of his reach on `nearhole`) and is out of reach 45% of the 12 s after the hit; and on Cosmic Smash: its
three meteors land a median 8.5 yd from him, and melee spent ~300 s a pull (14% of their P1 seconds) out of his
reach from a wave's markers to 3 s past its impact (w55c, `--melee`; picked r21). Then tank burst (holders
take 73-110 k in 6 s with both tank healers alive), and him loose; a star going off on the unphased raid while it
is drained; under-stars going off in the cast on hiders still outside a field; no soaker, so no under-stars.

Wave 3's stars belong under Big Bang 2. From r15 (Q6) a 5-member team works them on 25-man (P1 + 136.5 to the
cast). Wave 2's single star is never under Big Bang 1 in practice; it ends as a deadline kill at P1 + 162-169 s that
takes the 5-member team off wave 3 for 3-4 s, after which wave-3 stars can go `late` (w53b uld3: 1848 at 46%).

**Compositions on 2676bc65a (window 55c, round 20 and the boss folder refactor; one pull in each of 30 pools).**
Clean A 3/10, B 1/10, C 2/10. Berserk wipes had P1 317-333 s with 2-7 P1 deaths; kills 288-313 s.

| Design | Clean | Not clean |
|---|---|---|
| A | uld16, 19, 28 | uld22 kill 8 (Barrage 3, Quantum Strike 2); Berserk wipes uld1 (P1 320 s), uld4 (319), uld7 (330), uld10 (323), uld25 (322); uld13 (Big Bang 1: a star 0.7 s into the cast on 24 bots; Big Bang 2 soaker phased at the impact, Ascend 3:38) |
| B | uld23 | kills over 5 after Berserk: uld2 8, uld5 7, uld11 7, uld14 8 (P1 313 s), uld26 8 (Barrage, Smash); Berserk wipes uld8 (333), uld17 (321), uld20 (321), uld29 (318) |
| C | uld12, 21 | uld30 kill 20 (stars, Barrage, P2 88 s); Berserk wipes uld3 (324), uld15 (332), uld18 (P2 92 s), uld9 (P1 never ended); uld6 (stars in Big Bang 1 and 2 on 19 and 13 runners, Big Bang 3 soaker dead, Ascend 5:09), uld24 (tanks dead after Big Bang 3, loose, Ascend), uld27 (Big Bang 3: a star 0.7 s into the cast on 22 bots) |

A met the done rule on 37cc72a94 (windows 46-47) and c9b718c29 (window 51), two pools each; A and B on ce636f992
(windows 36-37), C on 008c167b4: no build has all three, and none under the ten-pool rule yet.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (tank healers disc + resto
druid); 0.9-1.5 k/s behind in P1's first 200 s of its collapses, so more of C under the line for stars and Barrage.

**Open failures, ranked (window 55c, 598 deaths in the report's 29 pulls: melee from him 316, star explosions 66,
Quantum Strike 53, Barrage 47, Smash 25, Ascend 21, Black Hole DoT 17, Phase Punch 17, Big Bang 16, Dark Matter 16).**

1. Berserk: 11 wipes and 6 unclean kills; melee, Quantum Strike and Phase Punch deaths follow it. Picked r21: melee
   out of his reach through each Cosmic Smash wave (fight model).
2. Under-stars going off in a Big Bang cast on bots outside a field: P1 casts 347 bot-hits (w53b 290), mostly a star
   0.7-3.2 s into the cast on 13-24 runners (uld3, uld6 Big Bang 1; uld6 Big Bang 2; uld13 Big Bang 1; uld27 Big
   Bang 3). Picked r6, r10, r20 and still present: stuck by the stop rule, left alone.
3. Star kills outside the casts on a drained raid (`deadline`, paced, `urgent`): 1-2 a pull.
4. Wave 3 `late` after wave 2's deadline kill (fight model).
5. Barrage 47. Tank burst: Q2 stands.
6. One-offs: the soaker phased at Big Bang 2's impact, Ascend (uld13); constellations loose on a DK tank's Army of
   the Dead ghoul at Big Bang 1 (uld24).

Leads, not picked:

- Melee wait on `nearhole` from 15 s before each cast though the walk to it takes 2-3 s (`FarHoleSpot`,
  `ULDUAR_ALGALON_FAR_HOLE_SECONDS`): ~9 s of P1 a pull by the damage curve; w55c 0-227 s of melee a pull.
- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3, after a star 3-4 ticks
  early: 26 of 256 at 20-24 yd out at such a star.
- The Cosmic Smash dodge breaks a cast only from its own action, which can't run mid-cast (same pitfall as r20).
- Dives and area threat: a constellation diving on a healer past the only hole before Big Bang 1, or one pulled
  across by the swap tank's Consecration.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Finisher overshoot by its own shots: Explosive Shot ticks after the finish, Chimera, Kill Shot (w48 5 stars).
- Pair hit unphased at Big Bang (`noshelter`): w51 uld5 Big Bang 2 both (44-48 yd from the hole), w46 uld6, uld2,
  uld4.
- Phase 2 Unleashed Dark Matter loose 9-64 s each (w53b uld26 64 s, P2 94 s).
- Splash on a finished under-star (Living Bomb, Ignite, Wandering Plague; Mirror Image).
- Kite blocked 15-30 s: the handler in `taunt` with one held, a hole spare, its taunt cooling.
- Under-star release reads a stale bulk speed: `CommitBulkSpeed` commits only when the focus leaves a star.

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
  `urgent`'s star (`side`/`blocked`), and holding stays 12 yd off them (`clear`) — held (w53b: one raid hole lost
  to a constellation on the handler before Big Bang 1 in 30 pulls, w50-51 5 in 12; no `urgent` cascade).
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast (`algalon.hidebreak`) — held
  (P1 mid-cast hiders phased late or never 16% → 2%).
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash to the nearest clear spot 3 yd inside his melee
  reach first (`algalon.dodge` `reach`) — pending.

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

**Open questions:** none.

## Round 21 (2026-11-26, window 55c build 2676bc65a: round 20 and the boss folder refactor)

**Data.** `window55c-algalon.md` (30 pulls, uld1-uld30; uld1's trace `603_68_…_1795693157` is missing from its pulls
table); every pull's `--summary`, `--verdict`, `--bigbang`, `--deaths`, `--melee`, and w53b's `--summary`,
`--verdict`, `--bigbang` for like counts. Scratch `alg21/`: melee out-of-reach seconds against the smash waves, his
move and the nearest meteor per wave, spots in his reach clear of every meteor (the first folded into `--melee`).

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 3, B 1, C 2 of 10). Under-stars going off in a cast were picked r6, r10 and r20 and
are still there: stuck by the rule, left alone, reported. Berserk is picked by a new cause (r17 took melee held off
by holes; this is Cosmic Smash), so the lane is not stuck.

**Verdict on round 20 (the tick breaks pinned hiders' casts): held** in every composition. P1 casts, tanks aside,
mid-cast hiders phased under 4 s before the impact or never: A 1 of 198, B 5 of 181, C 6 of 160 (12 of 539, 2.2%;
w53b 81 of 513, 16%); the rest 54 of 1243 (4.3%; w53b 106 of 1185, 9%); 280 casts broken. Phased by hit − 4: 96%
(w53b 90%). In-cast star hits on bots outside a field did not drop (347 against 290; Big Bang 1 169/120, 2 44/83,
3 134/87): the large ones are stars dying 0.7-3.2 s into the cast, before any runner could reach a hole, which no
hide timing reaches (failure 2). Median deaths 30.5 against 19.5, kills 13 against 15, P1 median among pulls
reaching P2 310 against 307 s: one build, no regression called, and no failure traced to the refactor.

**Picked: Berserk, through melee out of his reach in every Cosmic Smash wave.**

- `--melee` P1 out of reach with no hole across the way in: 14,949 s in 30 pulls against 49,909 s in reach;
  8,985 s of it (~300 s a pull, 14% of melee P1 seconds) from a wave's markers to 3 s past its impact; `nearhole`
  0-227 s a pull, `stage` ~60 s.
- uld10 Uldeah 3:51.5-4:00.1: dodge `clear` from 12.3 yd to 35.6 yd off him at (1646,-312) while the holder dragged
  him 15 yd west; still 3:53.5-3:56.5 under `algalon smash hold` (it vetoes `reach melee` within 19 yd of a marker),
  then the walk back after the impact: 8.6 s out. Four more such stretches for that bot in P1.
- Cause: `FindAlgalonSmashDodge` (`AlgalonDodge.cpp`) prefers ground near the bot's slot (`GetAlgalonDodgeAnchor`);
  a melee bot on him has none (`RawSlot` gives no kind), so the sweep takes the first passing bearing of the nearest
  clear ring, a fixed compass way, often away from him, and the hold keeps it there until the impact.
- 273 P1 waves outside the casts: meteors land a median 8.5 yd from him; a spot within 9 yd of him 15 yd clear of
  every meteor in 185 (68%), 10 yd clear in 86 more; he moved over 5 yd in 81.

**Bug**: the strategy keeps melee on him, but the dodge walks them out of his reach when a clear spot inside it
exists. **Fix** (`AlgalonDodge.cpp`): with no dodge anchor, a melee bot (not ranged, not a tank, unphased) whose
target is him first sweeps for the nearest spot 15 yd clear of every marker and 8 yd of every hole, its path clear
of holes, within his melee range less 3 yd (`ULDUAR_ALGALON_MELEE_SPOT_INSET`), ties going to the spot nearest him
(`algalon.dodge` `reach`); none, the old sweep. A hider's hole in a cast keeps priority. Bots only, 10 and 25 alike;
a human is never moved and changes nothing for the bots. Shared code: none (the sweep's accept hook existed).

**Reader.** `--melee` splits out-of-reach seconds by cause: `smash` from a wave's markers to 3 s past its impact
(spot none or smash), else the spot held (`melee_out_causes`; test
`test_out_of_reach_seconds_split_by_cosmic_smash_and_spot`). `docs/raids/ulduar/algalon.md` records the rule, the
key and the split.

**Not picked.** Under-stars in a cast (stuck); the `nearhole` wait (lead); star kills on a drained raid; Barrage; Q2.

**Next window should show.** `algalon.dodge` `reach` in every pull; `--melee` P1 `smash` seconds well under w55c's
~300 a pull (aim ≤ 150) and in-reach seconds up; Smash deaths not up (w55c 25 in 13 of 29 pulls); P1 median among
pulls reaching P2 down from ~310 s toward 300, fewer Berserk wipes. Watch: melee dying to Smash or a dying star
after a `reach` dodge, and melee stepping into a hole's field.
