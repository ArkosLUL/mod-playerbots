# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--stars`, `--melee`, `--collateral`,
`--bigbang`, `--holes`, `--constellations`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`.
Rounds 1-19: `history/algalon.md`.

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
later: 90% by hit − 4, 96% by hit − 3. The handler (the third tank) kites constellations into spare holes; the swap
tank not holding him taunts constellations off healers in the 30 s before each cast. Holes are the raid's shelter.
Three constellations wake at P1 + 60 (1:26) and dive on healers just as `urgent` (no hole, cast ≤ 30 s) kills the
shelter star (~1:31): until Big Bang 1 that is the raid's only hole.

What kills raids: Berserk above all (w53b: phase 1 288-311 s in the kills, 315-377 s in the Berserk wipes; phase 2
52-71 s). Phase 1 runs long on dead damage dealers (w53b, pulls reaching phase 2: star explosions 3079 dead DPS
seconds, Barrage 1318) and on the Big Bang tax: melee damage halves from cast − 13 s (28% of the 17 s before the
cast out of his reach on `nearhole`) and is out of reach 45% of the 12 s after the hit. Then tank burst (holders
take 73-110 k in 6 s with both tank healers alive), and him loose; a star going off on the unphased raid while it
is drained; under-stars going off in the cast on hiders still outside a field; no soaker, so no under-stars.

Wave 3's stars belong under Big Bang 2. From r15 (Q6) a 5-member team works them on 25-man (P1 + 136.5 to the
cast). Wave 2's single star is never under Big Bang 1 in practice; it ends as a deadline kill at P1 + 162-169 s that
takes the 5-member team off wave 3 for 3-4 s, after which wave-3 stars can go `late` (w53b uld3: 1848 at 46%).

**Compositions on ed8522b9b (window 53b, round 19; one pull in each of 30 pools).** Clean A 5/10, B 1/10, C 3/10.

| Design | Clean | Not clean |
|---|---|---|
| A | uld10, 16, 22, 25, 28 | uld7 kill 6 (Berserk on the tanks, P1 310 s); wipes uld1 (P1 325 s), uld19 (P1 315 s), uld4 (P2 tanks dead 5:43-5:50, then Berserk), uld13 (Big Bang 1: the only hole 52-80 yd off, under-stars at hit − 3.7 on 8 runners, 7 dead) |
| B | uld20 | kills uld2 16, uld8 7, uld14 6 (Berserk on the tanks), uld17 10 (Barrage, Smash); Berserk wipes uld5 (P1 342 s), uld11 (377 s), uld23 (344 s), uld26 (324 s), uld29 (318 s) |
| C | uld6, 15, 30 | uld21 kill 13 (tanks, Barrage); wipes uld3 (wave-3 1848 `late`, off 1.2 s after Big Bang 2's hit, 8 dead), uld9, uld12 (Big Bang 2 under-stars on runners: 4 and 16 dead), uld18 (a hole eaten at Big Bang 3's cast start, 9 dead), uld24 (Big Bang 1: soaker phased at the impact, Ascend 2:07), uld27 (P1 322 s) |

A met the done rule on 37cc72a94 (windows 46-47) and c9b718c29 (window 51), two pools each; A and B on ce636f992
(windows 36-37), C on 008c167b4: no build has all three, and none under the ten-pool rule yet.

**C against A and B** (windows 36-37). Tanks: pair prot paladin + blood DK (A: prot paladin + prot warrior, B: prot
warrior + prot paladin), handler the bear (as B). Healers: disc, resto shaman, holy priest, resto druid, no holy
paladin (A, B both have one), so the tank healers are disc + resto druid. C fell 0.9-1.5 k/s behind the raid's
damage in P1's first 200 s in its collapses, so stars caught more of C under the line and Barrage killed more in C.

**Open failures, ranked (window 53b, 568 deaths in 30 pulls: loose 252, star 109, on tank 103, Barrage 47, Big Bang
18, Smash 18, Black Hole DoT 8, Dark Matter 4).**

1. Berserk: 9 wipes and 4 unclean kills; loose and on-tank deaths follow it. Drivers above; no one bug found.
2. Under-stars going off in a Big Bang cast on hiders still outside a field: 47 dead (Big Bang 1 9, 2 18, 3 20) in
   17 pulls, uld12 and uld13 wipes. Picked r20 (casters pinned by their cast).
3. Star kills outside the casts on a drained raid (`deadline`, paced, `urgent`): 47 dead, 1-2 a pull.
4. Wave 3 `late` after wave 2's deadline kill (fight model): 15 dead after Big Bang 2.
5. Barrage 47. Tank burst: Q2 stands.
6. One-offs: Big Bang 1's only hole far from the raid (uld13); the soaker phased at Big Bang 1's impact, Ascend
   (uld24); a raid hole eaten at Big Bang 3's cast start with no handler alive (uld18).

Leads, not picked:

- Melee wait on `nearhole` from 15 s before each cast though the walk to it takes 2-3 s (`FarHoleSpot`,
  `ULDUAR_ALGALON_FAR_HOLE_SECONDS`): the largest Berserk lever found, ~9 s of P1 a pull by the damage curve.
- Hiders on the 22 yd `nearhole` spots who miss a field pulse are phased at ~hit − 4.3, after a star 3-4 ticks
  early: 26 of 256 at 20-24 yd out at such a star.
- The Cosmic Smash dodge breaks a cast only from its own action, which can't run mid-cast (same pitfall as r20).
- Dives and area threat: a constellation diving on a healer past the only hole (w53b uld23, uld25, uld29 before
  Big Bang 1), or one pulled across by the swap tank's Consecration (w51 uld5).
- A channel's ticks count in `pendingHp`: a team warlock's Drain Soul under 25% zeroes the star's work left.
- Finisher overshoot by its own shots: Explosive Shot ticks after the finish, Chimera, Kill Shot (w48 5 stars).
- Pair hit unphased at Big Bang (`noshelter`): w51 uld5 Big Bang 2 both (44-48 yd from the hole), w46 uld6, uld2,
  uld4.
- Phase 2 Unleashed Dark Matter loose 9-64 s each (w53b uld26 64 s, P2 94 s).
- Splash on a finished under-star (Living Bomb, Ignite, Wandering Plague; Mirror Image) (w46 uld6, uld3).
- Kite blocked 15-30 s: the handler in `taunt` with one held, a hole spare, its taunt cooling (w53b uld26 20.5 s).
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
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast (`algalon.hidebreak`) — pending.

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

## Round 20 (2026-11-25, window 53b build ed8522b9b: round 19)

**Data.** `window53b-algalon.md` (30 pulls, uld1-uld30); every pull's `--verdict`, `--deaths`, `--phases`,
`--holes`, `--stars`, `--constellations`, `--bigbang`. Scratch `alg20/`: per-role damage on him by second around
each hit, melee reach around each cast, each hider's phase time against each in-cast star death, and each hider's
cast at the cast start against its first `algalon.hide` row (folded into `--bigbang` as `pinned_hiders`).

Deaths per pull: the compositions table in State (window report for the full list).

**Stop rules.** Not polished (A 5, B 1, C 3 of 10). Not stuck: stars going off in a cast on hiders were picked in
r6 (the meteor wait, released stars) and r10 (stars in the cast's first seconds); this is the third pick on that
symptom, by a new cause. A fourth calls stuck.

**Verdict on round 19 (the handler's taunt line and keep spot): held.** Raid holes a constellation closed with Big
Bang due, before Big Bang 1: 5 in 30 pulls (w50-51: 8 in 12), one with the eater on the handler (uld1 1:44.7,
`kept`; w50-51 5); the rest dives on healers 12-26 yd off (uld23 1:40.6, uld25 1:35.5, uld29 1:40.5) and one on
nobody (uld23 1:43.6). No `urgent` cascade before Big Bang 1 (w51 uld5, uld6 wipes): urgent kills killed 4 in 30
pulls. `algalon.kite` `side` 174.5 s in 29 pulls, `blocked` 58 s in 26, `clear` 22.4 s. Holes at Big Bang 1: one in
29 pulls (unchanged).

**Picked: under-stars going off in a Big Bang cast on hiders still outside a field** (47 dead in 17 pulls, the uld12
and uld13 wipes, and phase 1 deaths behind Berserk). Berserk ranks first but is no single bug (State).

- In-cast star deaths at hit − 5..−3: 49 stars, 119 hits on hiders; at hit − 2.5 or later: ~155 stars, 15 hits.
  35 hiders died to them (tanks and soakers aside).
- Hider phase times (P1 casts, 1718 hider-casts): 78% by hit − 4.5, 90% by − 4.0, 96% by − 3.0, 35 never.
- Hiders mid-cast (a spell with a cast time) at the cast start: 438 of 1718, ~1 s left (p90 1.6, max 2.25 s; Shadow
  Bolt, Steady Shot, Chain Heal, Arcane Blast, Incinerate, Lightning Bolt). Their first `algalon.hide` row came +0.9
  (healers) / +1.05 s (ranged) after the cast start, p90 +1.8, against +0.24 s (p90 +0.36) for the rest, right as
  the cast ended (uld10 Big Bang 3: Uldeaj's Steady Shot to 4:58.92, run 4:59.09; Uldeag's Frostbolt to 4:59.12,
  run 4:59.22; both phased at hit − 3.6). Phased after hit − 4: 22-25% of them against 8-13%. They took 68 of the
  157 in-cast star hits on hiders and 13 of 35 deaths.
- Cause: `PlayerbotAI::UpdateAI` runs no trigger while a spell prepares (docs/engine/pitfalls.md). The hide action
  breaks a cast pinning the feet (`BreakCastPinningTheFeet`, `UldActions_Algalon.cpp:25`), but only once it runs,
  after the cast; `AlgalonHideCastMultiplier` holds only casts started in the cast.

**Bug**: the hide means every hider to start its walk once its slack is gone; one mid-cast starts when the cast
ends. **Fix** (`UldEncounter_Algalon.cpp/.h`): `BreakHidersCasts`, on the encounter tick during the cast: each bot
able to stay out whose movement its cast prevents, outside 4.5 yd of its shelter hole and with
`AlgalonShouldRunForShelter`, gets `RequestSpellInterrupt` (the ToC pattern), noted once per cast
(`algalon.hidebreak`, the spell id; `hideCastBreaks`, cleared at each cast start). The soaker and backup stay out
(`AlgalonStaysOut`), a bot with slack left keeps casting. Bots only, 10 and 25 alike; a human is never touched and
changes nothing for the bots. Shared code: none.

**Reader.** `--bigbang` per cast: hiders mid-cast at the cast start with each spell's time left, `run` start, break
and phase time, and how many of them and of the rest, tanks aside, phased under 4 s before the impact or never
(`pinned_hiders`, `hide_runs`, `phase_lead`; test `PinnedHiders`). `docs/raids/ulduar/algalon.md` records the rule
and the key.

**Not picked.** Berserk's melee tax (lead 1, ~9 s of P1 a pull); the 22 yd `nearhole` pulse misses (lead 2); wave 3
`late`; star kills on a drained raid; Barrage; Q2.

**Next window should show.** `--bigbang`: `algalon.hidebreak` rows, each broken hider's `run` before its spell's
time left ran out; phase 1 mid-cast hiders phased under 4 s before the impact or never, tanks aside, down to the
rest's share (w53b 81 of 513, 16%, against 118 of 1209, 10%; with 1 s or more left 46 of 150, 31%). Hider phase
times by hit − 4 above 90% (w53b 90.2%). In-cast star hits on hiders below 157 and deaths below 35 per 30 pulls,
the mid-cast share well under 68 hits / 13 dead. Watch: healing on the pair in the cast (a broken Chain Heal or
Greater Heal), Big Bang hits on hiders.
