# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`),
tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull, `--bigbang` and `--stars` ~15 s, the
rest ~2 s: run them per pull in parallel. Rounds 1-30: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all professions at 450 (perks, enchants). From
window 53b `uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3). Windows 61-67 traces are RaidObs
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
about a second, so it takes a hole no other hider, chased or not, is bound for (r30, r31), else hides last. The
swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7). Wave 2's single star drains to death at
P1 + 176.5, 4 s before Big Bang 2's cast, or dies as a `deadline` kill at P1 + 142-175. Big Bang 2's approach is the
crowded one: wave 3 spawns at cast − 44, the meteor at cast − 22, wave 2's death at cast − 4, the pair star and two
or three under-stars inside those 44 s. He resets (Ascend) the moment nobody unphased is left.

**The Berserk margin.** Kills run P1 268-311 s (0-12 dead in it) and P2 51-83 s. w67's Berserk wipes ran P1
308-344 s with 4-10 dead in it (uld12: 317 s, 4 dead, then P2 91 s). P1 deaths decide Berserk, a dead tank most.

**Compositions on e2c25d67a (window 67, round 30; one pull in each of 30 pools).** Kills A 7, B 6, C 4 (w66 9, 6,
7; w65 7, 6, 6); clean A 5, B 3, C 1. None meets the done rule on this build.

| Design | Kills (dead) | Wipes |
|---|---|---|
| A | uld1 3, uld4 0, uld7 11, uld10 4, uld19 1, uld22 4, uld25 13 | Berserk uld13 (P1 308 s; a tank dead in Big Bang 2 and 3, the second by r30); P1 uld16 (Big Bang 2 cast stars); P2 uld28 (19 dead in P1) |
| B | uld2 15, uld5 15, uld8 7, uld20 0, uld23 0, uld29 0 | P1 uld17 (no hole in Big Bang 1), uld26 (tanks dead from 4:44); P2 uld14 (21 dead in P1); Berserk uld11 (P1 336 s, 7 dead) |
| C | uld3 28, uld18 8, uld21 13, uld30 3 | Berserk uld6 (344 s, 10), uld12 (317 s, 4), uld24 (326 s, 10); P2 uld9 (tanks dead after a handler hit by r30); P1 uld15 (soaker killed by a star in Big Bang 3: Ascend), uld27 (Big Bang 2: tanks 42-51 yd out) |

**C** (w36-37): prot paladin + blood DK pair, no holy paladin (two raid healers): more of C under the line for
stars and Barrage.

**Open failures, ranked (window 67, `--deaths`: 536 dead, w66 308; loose 249, on tank 93, star explosions 69,
Barrage 49, Smash 27, Big Bang 17, Black Hole DoT 14; `--segments`, w66 in brackets: Berserk 163 (101), P2 72 (56),
Big Bang 1 cast 14 (3), after 20 (2), Big Bang 2 approach 18 (20), cast 51 (23), after 52 (17), Big Bang 3 approach
40 (17), cast 45 (31), after 50 (17)).**

1. Tank deaths with tank healers alive and the loose cascade (342 of 536): Q2 stands.
2. Berserk: 5 wipes (w66 5). Picked r17, r21, r22: stuck; its lever is P1's deaths (the margin above).
3. Under-stars going off in a Big Bang cast on bots outside a field (w67 cast star explosions: 9, 17, 9): stuck
   since r20. Big Bang 2's under-stars after the hit: stuck after r13, r25, r26; Q9's waiver spent on r28.
4. Swap tanks and the handler on `noshelter` beside another chased bot's own hole (`--caughtout`): w67 9, 5 hit,
   2 dead (uld13, uld25). r30's bug, fixed r31.
5. Chased bots sharing a hole: w67 10 holes (w66 19), 2 bots left out (uld7, both tanks, no free hole); closed on
   bound bots by chased bots outside the tanks 3/2/1 (w66 2/1/0), by tanks 6/0/0 (6/0/0).
6. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.

Leads, not picked:

- The raid's only hole eaten by a constellation on the gathering handler 5.5 s before Big Bang 1 (w67 uld17,
  `--holes`: 15 yd from the hold spot; no hole in the cast, wipe).
- Swap tanks on `noshelter` with no near hole (w67 uld20 51-54 yd, uld27 42-51, uld6 40-46, uld25 49 dead).
  Big Bang 2's pair star (latched at cast − 44) is due behind wave 2's star (dies cast − 8 .. − 4), so it dies
  40-49 s after the cast: a plan change (Q7's kill order).
- A pair hole eaten by a chased healer's constellation inside the cast (w67 uld13 Big Bang 2 at − 5.3 s, healer
  9 yd off it on `hold`, a tank dead): Q4 (b)'s taunts missed it.
- Older leads (the second finisher mostly the shadow-priest soaker, r27's bulk speed overshooting 1.42×, a late
  pair star not killed, soakers unhealed after cast explosions, idle tank healers, the handler's hold walk, splash
  `early` releases, `urgent` and meteors, Smash drag, phase 2 Dark Matter): rounds 27-30, then history.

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
  the earliest under-star death; the handler's kite hole counts only while reachable — held (w66 2/1/0, w67 3/2/1).
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held on sharing (19 → 10 holes), not on deaths
  (3/2/1, 2 left out); stranded tanks (failure 4).
- r31: a chased bot without an own hole binds its pick like any hider: a hole two chased bots are bound for goes to
  neither until one takes another — pending.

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
  in it 1.5 s before the hit, and waits last at the raid's hole only when none is. Built r30; r31 counts other
  chased bots as hiders bound for their pick.

**Open questions:** none.

## Round 31 (2026-11-29, window 67 build e2c25d67a: round 30)

**Data.** `window67-algalon.md`; every w67 and w66 pull's `--caughtout`, `--deaths`, `--segments`, `--phases`,
`--pairhole`; `--bigbang` on uld14-17, 26-28; `--stars` and `--holes` on uld17; per-cast timelines of the tanks'
hide states, `algalon.shelter`, `algalon.ownhole` and hole positions on uld13 (Big Bang 2, 3), uld25 and uld9
(Big Bang 3); `--caughtout` again with this round's own-hole marker.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 7, B 6, C 4 of 10 (8-of-10-kills rule). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent on r28).

**Did r30 cause the drop? In part.** Only Algalon's r30 touched his files between w66 and w67 (`git diff
8b01793b7 e2c25d67a -- src`: the rest is ToC, Mimiron, Thorim, Yogg-Saron). Most of the 5 extra wipes involve no
own hole: uld17 (the only hole eaten at cast − 5.5 s by the handler's constellation, 0 holes in Big Bang 1),
uld16 (6 under-star explosions in Big Bang 2's cast, no own hole in it), uld27 (Big Bang 2, tanks 42-51 yd out, no
own hole), uld15 (soaker killed by an under-star at cast + 2.6 s in Big Bang 3, Ascend), uld26 and uld14 (tank
deaths before Big Bang 3's cast), and the Berserk wipes (uld11, 6, 24: P1 326-344 s). Those are the stuck failures
(Berserk, cast star explosions 5/7 → 17/9 for Big Bang 2/3) swinging back after w66's good build. r30's own share:
uld13 (a tank dead in Big Bang 3, then Berserk) and uld9 (a handler hit in Big Bang 3, tanks dead 18-30 s later).

**Verdict on round 30: held on sharing, not on deaths, and it stranded tanks.** `--caughtout`: own holes 84 given,
82 in by the hit; holes shared by chased bots 19 → 10, bots left out 2 → 2 (uld7 Big Bang 2: both tanks on one
hole with a melee, no free hole); closed on bound bots by chased bots outside the tanks 2/1/0 → 3/2/1, by tanks
6/0/0 → 6/0/0. Swap tanks or the handler on `noshelter` with a hole within 30 yd 6 → 17 (dead 1 → 4); 9 of them
started in the tick another chased bot was given that very hole (5 hit, 2 dead: uld13 Uldhaz, uld25 Uldtam).

**Picked: r30's bug** (failure 4, a tank-death source feeding failure 1). Evidence, uld13 Big Bang 3 (cast 4:57.073,
hit 5:05.099): the pair hole 1980 (22 yd from the tank slot) was the only hole in reach of swap tank Uldhaz (24 yd,
`hold`), Uldhaa (22 yd, `hold`) and the chased healer Uldhad (17 yd, latched 1980 at − 5.8 s). At − 5.1 s
`algalon.ownhole` gave 1980 to Uldhad; in that tick Uldhaz went `noshelter`, Uldhaa at − 4.9 s (the next hole,
1922, 37-39 yd); Uldhad's constellation closed 1980 at − 2.1 s; both tanks hit, Uldhaz dead. Same shape: uld25 Big
Bang 3 (handler Uldtaz given hole 1986 at − 4.3 s, tank Uldtam 21 yd `noshelter`, dead), uld9 Big Bang 3 (healer
Ulddac given 1602 at − 4.1 s, handler Ulddab 18 yd `noshelter`, hit). Root cause: `AssignOwnHoles`
(`AlgalonHide.cpp:270`) counts non-chased hiders' picks as taken but sets chased bots' picks aside, then hands out
the nearest bot-hole pair; a chased tank bound for the same hole loses it, and `ShelterHole` → `NearestShelter`
(`AlgalonCommon.cpp:230`) adds 1000 yd to another bot's own hole, so the tank's pick becomes an out-of-reach hole and
`AlgalonHideSlackMs` (`AlgalonHide.cpp:403`) returns `noshelter`. Q10's own wording ("no other hider is bound
for") counts them.

**Fix.** `AssignOwnHoles` keeps each chased candidate's pick (`ShelterHole` before any own hole) and refuses a hole
any other chased candidate still without one is bound for. Two chased bots on one hole both wait last there (r29's
path) unless one can take another free hole, after which the other may own the first. Bots only (a human counts as
a hider at its nearest hole), 10 and 25 alike. Shared code: none. Reader: `--caughtout` marks a `noshelter` tank
whose nearest hole was another bot's own hole by then (`(Uldhad's own)`) and totals them; test `CaughtOut`
extended. Doc: `docs/raids/ulduar/algalon.md` "A hole of its own", `--caughtout`.

**Next window should show.** `--caughtout`: "on noshelter beside another bot's own hole" 0 (w67 9, 5 hit, 2 dead);
swap tanks or handler on `noshelter` with a hole within 30 yd back near 6 (w67 17); own holes still given where
one is free (w67 84); holes shared by chased bots under 19 with at most 2 left out; holes closed on bound bots no
worse than 3/2/1 outside the tanks and 6/0/0 by tanks.

**Not picked.** Tank deaths and the loose cascade (342 of 536; Q2 stands). Berserk (stuck): 5 wipes. Cast star
explosions (stuck). The handler's constellation eating the raid's only hole before Big Bang 1 (uld17, lead).
