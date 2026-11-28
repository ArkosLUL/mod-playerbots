# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`),
tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull, `--bigbang` and `--stars` ~15 s, the
rest ~2 s: run them per pull in parallel. Rounds 1-28: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all professions at 450 (perks, enchants). From
window 53b `uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3). Windows 61-65 traces are RaidObs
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
off healers in the 30 s before each cast. A chased bot hides last: its constellation follows it in and closes the
hole within about a second. The swap pair, going last, needs a hole within ~43 yd of the tank slot (the pair star,
Q7). Wave 2's single star drains to death at P1 + 176.5, 4 s before Big Bang 2's cast, or dies as a `deadline` kill
at P1 + 142-175. Big Bang 2's approach is the crowded one: wave 3 spawns at cast − 44, the meteor at cast − 22, wave
2's death at cast − 4, the pair star and two or three under-stars inside those 44 s. He resets (Ascend) the moment
nobody unphased is left.

**The Berserk margin.** Kills run P1 287-312 s (0-8 dead in it) and P2 49-71 s: ~355 of the 360 s, 7 of w65's 19
kills past it. w65's Berserk wipes had 4-13 dead in P1 and ran it 321-370 s. So P1 deaths decide Berserk, a dead
tank most: P1 tank deaths to Big Bang started 4 of w65's wipes.

**Compositions on 3309198bf (window 65, round 28; one pull in each of 30 pools).** Kills A 7, B 6, C 6 (w64 5, 6,
5); clean A 4, B 5, C 4.

| Design | Kills | Wipes |
|---|---|---|
| A | uld1 2, uld4 2, uld7 4, uld16 19, uld19 8, uld25 1, uld28 14 | Berserk uld10 (P1 346 s; no pair star at Big Bang 2, 8 dead in it), uld13 (320 s); P2 uld22 (loose 14, after a hole closed on both swap tanks) |
| B | uld8 7, uld14 0, uld20 0, uld23 2, uld26 5, uld29 4 | Berserk uld2 (331 s; a chased healer closed the only hole, 7 dead), uld11 (323 s, a late hand-off, 4), uld17 (P1 370 s); P1 uld5 (Big Bang 3 approach 24, tank deaths) |
| C | uld6 0, uld12 0, uld15 12, uld18 14, uld24 0, uld27 2 | Berserk uld3 (321 s), uld9 (327 s), uld21 (P2; Big Bang 3's pair star off in the cast, 11 dead); P1 uld30 (an under-star above band off at hit + 2.0: 31) |

No build has met the done rule for all three designs; A met it on e976e0bd8 (kills 9).

**C** (w36-37): prot paladin + blood DK pair, no holy paladin (two raid healers): more of C under the line for
stars and Barrage.

**Open failures, ranked (window 65, `--deaths`: 451 dead, w64 478; loose 183, star explosions 90, on tank 87,
Barrage 31, Big Bang 26, Black Hole DoT 10, Smash 7; `--segments`, w64 in brackets: Berserk 173 (198), Big Bang 2
approach 15 (23), cast 74 (67), after 36 (55), Big Bang 3 approach 42 (42), cast 26 (35), after 13 (22), P2 52 (23)).**

1. Berserk: 8 wipes (w64 8). Picked r17, r21, r22: stuck; its lever is P1's deaths (the margin above).
2. Holes closed in the cast on bots still bound for them (`--caughtout`, holes/hit/dead): by chased bots outside the
   tanks w65 5/12/10 (w64 7/13/5), by chased tanks 4/2/1 (7/5/3). Picked r29; two chased bots on one hole: Q10.
3. Big Bang 2's under-stars after the hit: late hand-offs above band w62 6 of 9, w63 7 of 10, w64 4 of 10, w65 3
   of 16 (18 dead after the hit). Stuck after r13, r25, r26; Q9's waiver spent on r28.
4. Tank deaths with tank healers alive and the loose cascade (uld5, uld22, uld21's P2): Q2 stands.
5. Under-stars going off in a Big Bang cast on bots outside a field: stuck since r20.
6. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.

Leads, not picked:

- Big Bang 2's pair star (latched at cast − 44) is due behind wave 2's star, which dies at cast − 8 .. − 4, so it
  dies 40-49 s after the cast: w65 uld4, 10, 18, 21 (nearest hole 43-70 yd from the slot, 7 tank hits, 2 dead), w64
  5 pulls. A plan change (Q7's kill order).
- The second finisher is mostly the shadow-priest soaker: its Mind Blast put uld9's star under band (2.6%, off at
  hit − 5.8, 3 dead); uld30's pair took 23.5 → 19.0% in 4.4 s, the drain alone.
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
  the earliest under-star death; the handler's kite hole counts only while reachable — pending.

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

**Open questions:**

- **Q10 (r29): should a chased bot hide in a hole of its own?** Two chased bots bound for one hole (a healer or
  melee one dove on, and the swap tank or handler that taunted others, last by design) can't both hide last (fight
  model): the first in closes it on the other. Windows 64-65: holes closed on bots still bound for them left 33
  hit and 20 dead, mostly swap tanks, and a dead swap tank starts the loose cascade (uld22's wipe); r29's timing
  helps only a lone chased bot. Choice: in the cast a chased bot takes the nearest hole no other hider is bound
  for when it can be in it 1.5 s before the hit, and waits last at the raid's hole only when none is.
  Recommended: yes.

## Round 29 (2026-11-28, window 65 build 3309198bf: round 28)

**Data.** `window65-algalon.md`; every w65 pull's `--deaths`, `--segments`, `--phases`, `--handoffs`, `--bigbang`,
`--pairhole`, `--stars`; w64's `--bigbang`, `--pairhole`, `--segments`, `--deaths`; per cast in both windows the holes
lost inside it with the bots bound for them and the tanks on `noshelter` with their nearest and kite hole (now
`--caughtout`); uld2, uld22, uld25 tracks.

Deaths per pull: the compositions table in State.

**Stop rules.** Not polished (kills A 7, B 6, C 6 of 10). Berserk stuck (r17, r21, r22); Big Bang 2's after-hit
under-stars stuck (r13, r25, r26; Q9 spent on r28).

**Verdict on round 28: held on its mechanic, not on deaths.** Big Bang 2's late finishes 16 (w64 10), above band
3 (4): A 1 of 5 (uld28 16.4%, off at hit + 8.1, 3 dead), B 1 of 6 (uld11 14.3%, + 3.1, 4), C 1 of 5 (uld30 10.6%,
+ 2.0, 11); dead after the hit 18 (14). Under band from the pair's volleys: uld9 2.6% (`early` 0.2 s before the
cast, off at hit − 5.8, 3 dead), uld5 3.7% (0). The second finisher was the shadow-priest soaker in 6 of the 8 read.
`--segments` Big Bang 2 cast 67 → 74, after 55 → 36. Kept.

**Picked: holes closed in the cast on bots still bound for them** (not stuck): w65 5 by chased bots outside the
tanks (12 hit, 10 dead), 4 by chased tanks (2, 1); w64 7 (13, 5) and 7 (5, 3). Counts from `--caughtout` as the
review fixed it: a bound bot counts only if still unphased at the hit (one at the rim phased by the hole's last
pulse is not out), and holes with no constellation found beside them stand apart (w65 6, 1 hit; w64 3, 0).
uld2 Big Bang 2: healer Uldyae, chased, in at hit − 4.6; the raid's only hole gone at − 3.6 with 8 still running
5-17 yd off; 7 dead to the hit, a Berserk wipe. uld22 Big Bang 2: melee Uldqan in at − 4.9, swap tanks 14 and
28 yd off: Uldqaz dead, the start of the P2 wipe. Also uld7 (melee; Uldbaz dead), uld15 Big Bang 3 (healer;
handler dead), uld9 (healer; holder hit).

Root cause: `AlgalonHideSlackMs` (`AlgalonHide.cpp:303` on the window's build) lets a chased bot hide last (margin
2 s while `hidersOut` counts its hole) only with no star under or as a tank above the explosion's top roll. With a
star under, every disperser cast, a chased healer or melee leaves at the hiders' own margin (2.5 s + 3-4 s) from
beside its hole and is in 1-2 s before runners due at that moment arrive. Those casts' explosions landed hit −
2.4 .. + 0.5, so 1-2.6 s more waiting was free (uld2's runners would have made it). The rest is two chased bots on
one hole: a chased swap tank or handler goes last at walk + 2 s before the hit by design, so whoever goes first
closes it (uld22, uld7, uld15; w64 uld3, uld19: closed-out tanks 12-28 yd off at hit − 4.5). No timing fixes that:
Q10.

**Second (independent, small): the handler's kite hole out of reach.** `ShelterHole` (`AlgalonCommon.cpp:242`)
returns a handler's kite hole while it holds a constellation, however far: uld25 Big Bang 2 Uldtam, kite hole 60 yd
with one 10 yd off, `noshelter` from the cast start, hit by Big Bang and an under-star, dead (the pull's only death);
uld17 Big Bang 3 Uldlaa 58 yd (nearest 28), dead; w64 uld5 Big Bang 3 51 yd (26), hit.

**Fix.**

- `AlgalonHideSlackMs`: with a star under, a chased bot other than a tank above the explosion's top roll hides last
  too, margin 2 s plus the earliest under-star death's (`CastStarDeathMs`) lead on the hit, while that is under its
  normal margin and hiders are out for its hole; no known death keeps the old margin; its meteor wait still weighs
  that death.
- `ShelterHole`: in the cast the handler's kite hole counts only while its walk plus 1.5 s fits the cast left
  (`ShelterInReach`); else its latched hole if not that one, else the nearest, where it holds last as a tank.

Bots only (a human is a counted hider), 10 and 25 alike. Shared code: none. Reader: new `--caughtout`
(`caught_out_rows`, test `CaughtOut`). Doc: `docs/raids/ulduar/algalon.md` Constellations (hides last), The trace.

**Next window should show.** `--caughtout`: holes closed by chased bots outside the tanks with their bound bots hit
well under 12 (aim ≤ 6) and dead under 10; a one-hole cast with a chased healer (uld2) with nobody hit; no handler
on `noshelter` with a kite hole over 45 yd and a nearer one. Watch: chased healers and melee hit by an under-star in
the cast (`--bigbang` "star went off ... bots hit: X (hold)"), Big Bang 2's cast segment (74).

**Not picked.** Berserk (stuck); Big Bang 2's pair star dying after the cast (lead, plan change); P2 loose cascades
(52; Q2); the second finisher's idling and volleys (lead).
