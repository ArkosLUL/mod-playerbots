# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`),
tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull, `--bigbang`, `--stars` and
`--collateral` ~15 s, the rest ~2 s: run them per pull in parallel. Rounds 1-31: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry all professions at 450 (w34); `uld1`-`uld30` run ten copies of each
design (A, B, C by (n-1) mod 3, w53b). He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of
`DONE`) with a fight-end reset (w63). Core `36aa5ea3b` (w64): his script only renamed a constant; its shared Spell
and Unit changes are unchecked against him.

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
off healers in the 30 s before each cast. A constellation flies straight at its victim and eats the first hole it
crosses: a chased bot's follows it in within about a second, so it takes a hole no other hider is bound for (r30,
r31), else hides last; the handler keeps its held ones' lines off the raid's holes (r32). The swap pair needs a
hole within ~43 yd of the tank slot (the pair star, Q7). Wave 2's single star drains to death at P1 + 176.5, 4 s
before Big Bang 2's cast, or dies as a `deadline` kill at P1 + 142-175. Big Bang 2's approach is the crowded one:
wave 3 spawns at cast − 44, the meteor at cast − 22, wave 2's death at cast − 4, the pair star and two or three
under-stars inside those 44 s. He resets (Ascend) the moment nobody unphased is left.

**The Berserk margin.** Kills run P1 270-309 s (0-12 dead) and P2 49-69 s; w68's six Berserk wipes ran P1 312-331 s
with 4-11 dead (three with 4-5), then P2 77-97 s. P1 deaths, a dead tank most, decide it, but P1 also runs long
with few dead.

**Compositions on 1c6935688 (window 68, round 31; one pull in each of 30 pools).** Kills A 8, B 4, C 6 (w67 7, 6,
4; w66 9, 6, 7); clean A 7, B 3, C 6. A meets the done rule on this build; B and C don't.

| Design | Kills (dead) | Wipes |
|---|---|---|
| A | uld4 6, uld7 1, uld10 1, uld13 3, uld16 2, uld22 2, uld25 4, uld28 1 | Berserk uld1 (P1 317 s, 9 dead); P1 uld19 (tanks dead from 3:53) |
| B | uld2 2, uld14 14, uld23 1, uld29 1 | P1 uld5 (Big Bang 1's pair star at hit + 1.5 s), uld26 (Big Bang 1's holes eaten), uld20 (Big Bang 2 under-star early, tanks); P2 uld8; Berserk uld11 (316 s, 4), uld17 (323 s, 5) |
| C | uld6 0, uld18 4, uld21 1, uld24 4, uld27 0, uld30 4 | Berserk uld3 (318 s, 10), uld9 (312 s, 5), uld15 (331 s, 11); P1 uld12 (a splashed under-star killed Big Bang 3's soaker) |

**C**: prot paladin + blood DK pair, no holy paladin: more of C under the line for stars and Barrage.

**Open failures, ranked (window 68, `--deaths`: 432 dead, w67 536; loose 203, on tank 76, star explosions 61,
Barrage 30, Black Hole DoT 22, Smash 16, Big Bang 9; `--segments`, w67 in brackets: Berserk 161 (163), P2 30 (72),
Big Bang 1/2/3 approach 10/28/16 (-/18/40), cast 16/36/43 (14/51/45), after 31/24/23 (20/52/50)).**

1. Tank deaths with tank healers alive and the loose cascade (279 of 432): Q2 stands.
2. Berserk: 6 wipes (w67 5). Picked r17, r21, r22: stuck.
3. Under-stars going off in a Big Bang cast on bots outside a field: stuck since r20. Big Bang 2's under-stars after
   the hit: stuck after r13, r25, r26; Q9's waiver spent on r28.
4. Raid holes eaten by a constellation with Big Bang due: w68 28 (w67 38), 7 (21) the handler's own. Picked r32.
5. Star kills on a drained raid (`deadline`, `drainwait`; w68 15 dead): Q8's waiver spent.
6. Swap tanks or the handler on `noshelter` within 30 yd of a hole: w68 12 (w67 17); 2 bots left out of shared holes.

Leads, not picked:

- Splash the hold misses (w68, off the star team on stars: Wandering Plague 270 k, unholdable; Consecration 241 k,
  Fire Nova 198 k, Magma Totem 151 k, Death and Decay 97 k): Fire Nova is never held (`CastsPositiveSpell` reads
  61657, a dummy on the caster, as positive; the totem's 61654 does the damage), Magma Totem's 20 s outlasts the
  25 yd margin, waves spawn into live Consecrations. 4 of 6 `early` releases draining into a cast were splashed
  (uld1, 8, 12, 16; uld12's killed the soaker). A cause of failure 3; small, Algalon-only.
- Big Bang 1's shelter kill, held by `raidhp`, the bulk and the P1 + 56.4 meteor, falls to `urgent` at cast − 30 as
  the first constellations wake (19 of 30); 6 lost that hole within 15 s. Due sooner would be a plan change.
- A pair star the planner can't kill before the cast drains when it will: uld5's at hit + 1.5 s (the hide only
  covers hit + 0.6) on 18 under the line, 3 healers dead, a wipe.
- An own hole given to a chased tank while another chased bot was already in it (uld13 Big Bang 1, a tank dead).
- Healers' constellations eating raid holes (w68 16 of 28); latched kites eating them (r32 checks new kites).
- Swap tanks on `noshelter` with no near hole; Big Bang 2's pair star due behind wave 2's star (Q7's kill order).
- Older leads (the shadow-priest soaker as second finisher, r27's bulk overshoot, soakers unhealed after cast
  explosions, idle tank healers, Smash drag, phase 2 Dark Matter): rounds 27-31, then history.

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
- r22: melee take the `nearhole` spot only at their walk there plus 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside keeps 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held (w63 4 → 0
  Big Bang 2s planning under two); overshoots (lead).
- r28: Q9's second finisher (`algalon.cofinisher`) — held on its mechanic (above band 40% → 19%), not on deaths.
- r29: with a star under, chased bots (bar tanks above the top roll) hide last to walk + 2 s before the earliest
  under-star death; the handler's kite hole counts only while reachable — held (w66 2/1/0, w67 3/2/1).
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held on sharing (19 → 10), not on deaths.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held in A, B, C (tanks on
  `noshelter` beside another's own hole 9 → 0).
- r32: a held constellation's line to the handler crossing a raid hole sends it to a `line` keep spot first;
  `side` spots and new kites keep those lines clear — pending.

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
- Q8 (2026-11-26, yes): the stuck rule on star kills over a drained raid waived once; spent on r23.
- Q9 (2026-11-28, yes): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher on
  hand-offs in its last 15 s; spent on r28.
- Q10 (2026-11-28, yes): in the cast a chased bot takes the nearest hole no other hider is bound for when it can be
  in it 1.5 s before the hit, else waits last at the raid's hole. Built r30, r31.

**Open questions:** none.

## Round 32 (2026-11-29, window 68 build 1c6935688: round 31)

**Data.** `window68-algalon.md`; every w68 pull's `--deaths`, `--segments`, `--phases`, `--caughtout`,
`--pairhole`, `--holes`, `--verdict`, `--bigbang`, `--stars`, `--collateral`, `--constellations`; w67's `--holes`;
`--tankheal` on uld19, `--darkmatter` on uld9; per-tick timelines of each raid hole's eater, its line to the
handler and the handler's `algalon.kite` on uld26, uld7, uld8, uld13, uld28 and uld30; splash casts against star
positions on uld12.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills B 4, C 6 of 10 (A 8 meets the 8-of-10-kills rule). Berserk stuck (r17, r21,
r22); the under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent on r28). r32's pick is new.

**Verdict on round 31: held** in A, B and C. `--caughtout`: swap tanks or the handler on `noshelter` beside another
bot's own hole 0 (w67 9, 5 hit, 2 dead); on `noshelter` with a hole within 30 yd 12 (17; A 5, B 0, C 7); own holes
90 given, 83 in by the hit (84, 82); holes shared by chased bots 11 (10), 2 left out (uld7 Big Bang 2, uld13 Big
Bang 1); closed on bound bots by chased bots outside the tanks 3/1/1 (3/2/1), by tanks 3/1/0 (6/0/0). uld13's
left-out tank is a new shape: Uldhad (chased healer) was in hole X at hit − 3.5 s, Uldham was given X as its own
at − 3.4, and Uldhad's constellation closed it at − 2.5 with Uldham 6 yd off (dead): a chased bot already inside
no longer binds its hole (lead).

**Picked: raid holes eaten by the handler's own constellations** (failure 4), w68 uld26's wipe and w67 uld17's.
`--holes`: 28 raid holes lost with Big Bang due (w67 38), 7 (21) with the eater's last victim the handler, on
`taunt` 2 (8), `side` 0 (4), `kept` 1, `gather` 1 (2), `nohole` 1 (1), kite stages 2 (6). uld26 Big Bang 1 (cast
1:56.068): the raid's only hole (1638.5, −312.3) up since 1:08. At 1:39.757 the handler Ulebab taunted the second
constellation from a `side` spot whose line cleared the hole by 8.7 yd; at 1:40.257 it left for its slot (1652.8,
−329.1) on `kept` with both held: their lines to it passed 4.9 and 3.5 yd from the hole, unchanged for 3 s, and
they flew straight over it (eaten 1:43.757, the second, by then on swap tank Ulebaa, 1:48.071). `urgent` killed
the next star at 1:54.702 on 20 under the line (3 dead); Big Bang 1's only hole lay 47-73 yd from 15 bots, all
three tanks hit, 5 dead to the void's DoT, the tanks dead by 3:08, a wipe. Same line, 3.0-5.8 yd for 3-5 s
before each eat, in uld7 (`taunt`, `stage`), uld8 (`gather`), uld13 (`wait`), uld30 (`taunt`); uld28's (`kept`)
hole spawned on the lines 1 s before the eat, beyond any fix.
Root cause (window build): the handler's guards look only at the moment of a taunt (`TauntLine`,
`AlgalonKiting.cpp:240`, the loose one's line) and at its own distance from a raid hole (`KeepSpot`, :166, 12 yd);
`HandlerConstellation` (:316) otherwise returns no constellation on `kept`, so `IsAlgalonRaidPositionDue` walks it
to its slot, and a kite hole's stage and cross legs (`KiteHoleFits`, :90) ignore the raid's holes. The doc's own rule, "nothing it pulls
crosses the raid's holes", covers the held ones.

**Fix** (`AlgalonKiting.cpp`, `AlgalonActions.cpp`; Algalon only). `KeepSpot` also fires when a low held
constellation's straight line to the handler passes within 7.5 yd of a raid shelter point (the 60 s reserve's two
holes, `urgent`'s star), and every keep spot must clear every held line by 9.5 yd; that case (`line`) runs ahead
of taunting a loose one or kiting. `TauntLine`'s `side` spots must clear every held line, and `KiteHoleFits`
refuses a kite hole whose stage leg (from the held ones' centre) or cross leg, or for `behind` the loose one's
line, passes within 7.5 yd of one. A held line leading away from a point never counts (review): uld26's
eater sat 9.1 yd off the hole at 1:40.5, so no spot could clear it by 9.5 and `line` gave up for both. 10 and
25 alike (the 10-man handler is the swap tank not holding him); the handler is always a bot, so a human changes
nothing. Reader: `--holes` counts the eats on the handler's own;
`line` joins the kite stages; test extended. Doc: `docs/raids/ulduar/algalon.md` "Nothing it pulls crosses the
raid's holes", the probe list, `--holes`.

**Next window should show.** `--holes` "by the handler's own" near 0 (w68 7, w67 21) and no Big Bang 1 with its
only hole eaten on the handler; `line` spans in `--constellations`; total raid holes lost under 28. Watch the
cost: kite runs ending with one eaten (w68 0-7 a pull), Barrage deaths (30), `nohole` time, and the handler
oscillating between `line` and its slot.

**Not picked.** Tank deaths and the loose cascade (279 of 432; Q2 stands): uld19 lost six tanks from 3:53 with
both tank healers up (101 k taken in 6 s, 40 k healed). Berserk (stuck): 6 wipes. Cast star explosions (stuck);
its splash cause, Fire Nova never held, is State's first lead. uld5's pair star after the hit (lead).
