# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-23: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all eleven professions at 450 with their perks and
enchants (`.dc test roster professions`): trends across window 33/34 compare unlike rosters. From window 53b
`uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3); the done rule is 8 of 10 clean per design.
From window 59 traces are RaidObs schema v16 (untargeted raid procs outside a reader keep-list and duration-only
aura refreshes not recorded).

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; one finisher takes each star's last ticks) and paces the rest one at a time, 8 s apart, clear of meteors,
casts and their aftermaths. Bulk finishes mostly end 15-50 s before the cast, so an under-star then rides its line
that long. Hiders reach their hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up
to 1.2 s) later. The handler (the third tank) kites constellations into spare holes; the swap tank not holding him
taunts constellations off healers in the 30 s before each cast. Holes are the raid's shelter; the swap pair, going
last, needs one within ~43 yd of the tank slot (the pair star, Q7). Three constellations wake at P1 + 60 and dive
on healers as the shelter kill lands (~1:31). Wave 2's single star drains to death at P1 + 176.5, 4 s before Big
Bang 2's cast: since r23 (Q8) it drains there when the raid is low (7 of 30 in w59) instead of a `deadline` kill at
P1 + 162-175. Big Bang 2's approach is the crowded one: wave 3 spawns at cast − 44, the meteor at cast − 22, wave 2's
death at cast − 4, the pair star and two under-stars all inside those 44 s.

What kills raids: Berserk (w59: 10 wipes; P1 median 301.7 s among 19 pulls reaching P2, w57 306.8 among 24) and
phase 1 collapses at Big Bang 2 (w59: 9 P1 wipes, 5 of them C; P1 deaths 317 → 451, star explosions 88 → 150,
in Big Bang 2's approach 11 → 43). Phase 1 runs long on dead damage dealers and melee out of his reach.

**Compositions on 9dcd80ed2 (window 59, round 23; one pull in each of 30 pools).** Clean A 3/10, B 5/10, C 0/10
(w57 3, 5, 1).

| Design | Clean | Not clean |
|---|---|---|
| A | uld19, 22, 28 | P1 wipes uld16 (Big Bang 1: nobody unphased within 120 yd at the hit, Ascend at P1 + 101), uld7 (Smash, Big Bang 2 the pair 55-62 yd from any hole, all three hit); Berserk wipes uld1, 4, 10, 13, 25 |
| B | uld5, 8, 23, 26, 29 | kills uld11 16, uld17 9; P1 wipes uld2 (Barrage 15), uld20 (tanks dead P1 + 159-162 with tank healers alive, loose); Berserk wipe uld14 |
| C | - | kill uld9 6; P1 wipes uld3 (Big Bang 2: wave 2's drain and a Kill-Shot under-star 0.7 s apart, 10 dead), uld15 (a Kill-Shot under-star 9 s after wave 2's star, 16 under, 8 dead), uld12, 27, 30; Berserk wipes uld6, 18, 21, 24 |

No build has met the done rule for all three designs; A met it on 37cc72a94 and c9b718c29 (two pools each), A and B
on ce636f992, C on 008c167b4.

**C against A and B** (windows 36-37): pair prot paladin + blood DK, no holy paladin (two raid healers); 0.9-1.5
k/s behind in P1's first 200 s of its collapses, so more of C under the line for stars and Barrage.

**Open failures, ranked (window 59, `--deaths`: 649 dead; loose 257, star explosions 150, on tank 99, Barrage 70,
Black Hole DoT 22, Big Bang 20, Smash 19; phase 1: star 150, loose 118, Barrage 70, on tank 57, Big Bang 10).**

1. Star explosions in Big Bang 2's approach (P1 + 150 .. 180.5): 43 dead (w57 11), C 30. Under-stars pushed under
   their band beside wave 2's drain death (uld3, uld15, 18 dead, the finisher's Kill Shot), a pair kill on a drained
   raid (uld1 14 under, 6 dead; uld20 13, 2), a released under-star killed 0.9 s before the pair star drained (uld18,
   6). Picked r24 (finisher instants).
2. Berserk: 10 wipes. Picked r17 (holes), r21 (Smash), r22 (`nearhole` wait): a fourth pick calls stuck.
3. Tanks hit at Big Bang: 20 hits, 7 dead (w57 42, 20). Nearest hole over 43 yd in 9 of 86 casts (5 at Big Bang 2),
   12 hits. Big Bang 2's pair star mostly dies after the cast (latched at wave 3's spawn, held by the meteor,
   wave 2's death and `smashrecovery`).
4. Under-stars going off in a Big Bang cast on bots outside a field: picked r6, r10, r20 and still present: stuck.
5. Tank deaths with tank healers alive (C most; B uld20): Q2 stands. Barrage 70.

Leads, not picked:

- Big Bang 1 with nobody unphased within 120 yd at the hit: he evades and Ascends (uld16, the soaker dead 3.6 s
  after the hit, a star in the cast 1.2 yd from a swap tank).
- `early` releases off the finisher: splash (Lightning Bolt 4.3%, Fire Nova, Wandering Plague, Death and Decay)
  and the leavers' shots; Big Bang 2 had 10 `early` in w59 (w57 2).
- A pair kill runs on once the raid drops under the line (r23: health never holds one).
- Wave 2's star chewed 6.5% during `drainwait` and dying 7 s early (uld15).
- Holes eaten in the cast's first second with the handler on `hold` and the pair still out.
- Smash: the holder's own dodge drags him over 5 yd in 30% of waves; the 19 yd hold then keeps melee off him.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3, after a star 3-4 ticks early.
- Dives and area threat: a constellation diving on a healer past the only hole before Big Bang 1.
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Phase 2 Unleashed Dark Matter loose 9-64 s each.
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
  reach first (`algalon.dodge` `reach`) — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast
  (`MeleeLeavesForFarHole`) — held on its mechanic, no P1 gain.
- r23: the pair star (Q7) — held: tank Big Bang hits 42 → 20, dead 20 → 7, casts over 43 yd 16 → 9 (aim ≤ 5 not
  met; Big Bang 2 5). `drainwait` (Q8) — its target missed: Big Bang 2's approach 11 → 43 star dead, mostly
  under-stars the finisher shot under their band beside the drain death (one build).
- r24: the finisher casts no instant on its finish star — pending.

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

## Round 24 (2026-11-27, window 59 build 9dcd80ed2: round 23)

**Data.** `window59-algalon.md` (30 pulls, uld1-uld30) and `window57-algalon.md` for like counts; every pull of both
windows' `--deaths`, `--phases`, `--stars`, `--pairhole`, `--collateral`, and w59's `--verdict`, `--bigbang`.
Scratch `alg24/`: P1 deaths per Big Bang cycle segment, star explosions under 2.5 s apart, wave 2's star's death,
early under-star releases with the finisher's share.

Deaths per pull: the compositions table in State (window report for the list). P1 deaths by segment, w57 → w59:
Big Bang 1's approach 7 → 7, after Big Bang 1 11 → 33, Big Bang 2's approach 18 → 60 (star 11 → 43, C 6 → 30),
its cast 33 → 61, after it 55 → 110, Big Bang 3's approach 37 → 69.

**Stop rules.** Not polished (A 3, B 5, C 0 of 10). Berserk not picked (a fourth pick calls stuck). The pick below
is a first: the finisher's own overshoot stood as a lead since r16.

**Verdict on round 23.**

- Q7, the pair star: held on its mechanic. `--pairhole` (86 P1 casts): nearest hole over 43 yd 16 → 9 (A 6 → 3,
  B 6 → 1, C 4 → 5), tank hits there 24 → 12, all tank Big Bang hits 42 → 20, tanks dead 20 → 7. Aim ≤ 5 not met:
  Big Bang 2 still 5 (uld7, 12, 24, 28 at 46-61 yd). Big Bang 1's pair star dies by `urgent`, `deadline` or `open`
  24-46 s before the cast; Big Bang 2's mostly after it (`under`/`gap`/`smashrecovery` 30-50 s after): latched at
  wave 3's spawn (cast − 44), its kill collides with the meteor (cast − 22), `smashrecovery` and wave 2's death
  (± 8 s of cast − 4). Before the cast only uld17 (`pair` 36.8 s before), uld1 (`open`, 14 under, 6 dead) and
  uld20 (`deadline`, 13 under, 2 dead).
- Q8, `drainwait`: shows in the timeline; wave 2's star drained at P1 + 173.5-177.6 in 7 pulls (uld3, 9, 12, 13, 18,
  27, 29), elsewhere killed `open` at 120-150 or `deadline` at 142-175. Its own explosion cost 8 dead outside
  collisions (w57's kills 13). Its target missed: star dead 0-22 s before Big Bang 2's cast 11 → 43. One build, so
  no regression call; the deaths came from what landed beside the drain death, below.

**Picked: under-stars the finisher shoots under their band (Big Bang 2's approach).** Bug: the finisher is meant to
take the last ticks to the line; the line cut (`StopCastsAtLine`, `AlgalonUnder.cpp:432`) interrupts casts,
channels and Auto Shot but an instant lands whole.

- uld3 (C): star 1876 handed to the hunter Uldzak at 3:13.1 at 36.3%; at 3:20.7 17.1%, then Kill Shot 8.5%, Auto
  Shot 2.0%, Steady Shot 1.9% → 4.5%, released `early` 3:21.5 (5.1 s before the cast). Wave 2's star drained at
  3:23.6; 1876 went off 0.7 s later on 18 under the line: 10 dead, wipe.
- uld15 (C): wave 2's star chewed at 3:15.6; 1851's finisher Kill Shot 8.2% took it 18.2 → 10.0% at 3:18.3
  (`early` at 7%); it drained at 3:24.6, 9 s after, on 16 under: 8 dead, wipe.
- Chimera Shot 2.9-3.8% in the finisher's share released uld24 1876 and 1877 and uld27 1878 21-33 s before the
  cast (their deaths at P1 + 166-168 as `deadline` kills, 1 dead each). A finisher instant in the share of
  `early` releases: w59 11 of 25 (Explosive Shot 5, Chimera 3, Kill Shot 2, Aimed 1), w57 15 of 32.
- New reader rows show the finisher's own damage per finish: uld3's 1876 finish 36.3 → 4.5% was Kill Shot 8.5%,
  Auto Shot 7.4%, Steady Shot 5.0%; finishes elsewhere carry Arcane, Chimera and Explosive Shot 2-4%.

**Fix.** `AlgalonTargetGuardMultiplier` (`AlgalonMultipliers.cpp:135`) holds any instant (no cast time, not a
channel, not Auto Shot or a wand) the finisher aims at its finish star (`IsAlgalonFinishing`,
`AlgalonStars.cpp:709`); its Steady Shot and Auto Shot go on, and the line cut stops those. Finishes mostly end
15-50 s before the cast at +1-2 %/s of the finisher's own (uld3's 5 s before); a hunter without Kill Shot needs
~5 s more for its 8%. Bots only (the finisher is always a bot), 10 and 25 alike. Shared code: none. Reader:
`--stars` bulk finishes list the finisher's own damage by spell (`bulk_finishes` `own`, test `UnderFinish`).
`docs/raids/ulduar/algalon.md` Bulk bullet records it.

**Not picked.** A pair kill on a drained raid (uld1, uld20: 8 dead; r23 lets health never hold it, and holding it
leaves Big Bang 2's tanks without a hole); the uld18 deadline kill landing 0.9 s before the pair star's drain (a
splash release); Big Bang 2's pair star dying after the cast; uld16's Ascend.

**Next window should show.** `--stars`: no Kill Shot, Chimera, Aimed, Arcane or Explosive Shot in any bulk finish's
`its own`; `early` releases with a finisher instant in their share near 0 (w59 11 of 25); Big Bang 2's approach
star dead well under 43 (aim ≤ 15), no C wipe there from an `early` under-star. Watch: under-stars `above` their
band at the cast (w59 4), finishes still running at the cast.
