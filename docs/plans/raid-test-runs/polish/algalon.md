# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--smash`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull,
`--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull in parallel. The
`algalon.tankhealslots` probe gives the tank healer count over time. Rounds 1-32: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry all professions at 450 (w34); `uld1`-`uld30` run ten copies of each
design (A, B, C by (n-1) mod 3, w53b). He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of
`DONE`) with a fight-end reset (w63). Core `36aa5ea3b` (w64) only renamed a constant in his script; its shared
Spell and Unit changes are unchecked.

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
Between cast − 15 and − 8 a bulk overrunning the cast releases the stars with most left `late` to pacing; with no
disperser latched for 2 s all under-stars are released `nosoak`. An under-star above its band at the cast goes off
after the hit on the raid just out of the void. Hiders reach their hole by hit − 5.5 at best from the 22 yd
`nearhole` spots and are phased a field pulse (up to 1.2 s) later. The handler (the third tank) kites constellations
into spare holes. A constellation flies straight at its victim and eats the first hole it crosses, a chased bot's
within about a second of it going in (r29-r32 handle both). The swap pair needs a hole within ~43 yd of the tank slot (the pair star,
Q7). Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 4
(or a `deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment
nobody unphased is left.

**What kills a raid in phase 1.** A healer dying (mostly in Big Bang 2's cast) leaves 3 alive, and
`TankHealerSlots` (`AlgalonHealing.cpp:63`, half the living healers) drops the 25-man to one tank healer; the swap
tanks die 40-110 s later, then the loose cascade (Q11). w68+w70: 19 of 19 pulls with 20 s or more of phase 1 on one
tank healer wiped (77 P1 tank deaths); the other 41 killed 34 (13).

**The Berserk margin.** Kills run P1 285-315 s (0-5 dead) and P2 51-63 s; w70's six Berserk wipes ran P1 311-387 s
with 4-17 dead, then P2 57-93 s. P1 deaths decide it, but P1 also runs long with few dead.

**Compositions on f3e80e652 (window 70, round 32; one pull in each of 30 pools).** Kills A 8, B 3, C 5 (w68 8, 4,
6; w67 7, 6, 4; w66 9, 6, 7), clean 7, 3, 4: A meets the done rule. B's kills fall (6, 6, 4, 3): watch.

| Design | Kills (dead) | Wipes |
|---|---|---|
| A | uld4 2, uld7 0, uld10 3, uld13 0, uld16 4, uld19 1, uld22 2, uld25 9 | Berserk uld1 (P1 387 s, 17 dead), uld28 (311 s, 4) |
| B | uld14 1, uld26 1, uld29 0 | P1 uld2 (two splashed stars, 14 dead), uld8 (under-stars `nosoak`, drained together, 23 dead), uld11, uld17, uld20 (one tank healer); Berserk uld5 (351 s, 7), uld23 (317 s, 7) |
| C | uld3 1, uld6 2, uld12 2, uld15 1, uld21 7 | P1 uld24, uld27, uld30 (one tank healer from Big Bang 2's cast); Berserk uld9 (324 s, 13), uld18 (326 s, 10) |

**C**: prot paladin + blood DK pair, no holy paladin: more of C under the line for stars and Barrage.

**Open failures, ranked (window 70, `--deaths`: 486 dead, w68 432; loose 207, on tank 82, star explosions 81,
Barrage 47, Smash 30, Black Hole DoT 15, Big Bang 11; `--segments`, w68 in brackets: Berserk 133 (161), P2 30 (30),
Big Bang 1/2/3 approach 5/16/82 (10/28/16), cast 2/50/30 (16/36/43), after 12/38/73 (31/24/23)).**

1. Tank deaths and the loose cascade (289 of 486), started by one tank healer in 6 of w70's 8 P1 wipes: Q2 stands;
   picked r33 as Q11.
2. Berserk: 6 wipes (w68 6). Picked r17, r21, r22: stuck.
3. Under-stars going off in a Big Bang cast on bots outside a field (w70 Big Bang 2: 20 dead): stuck since r20.
   Big Bang 2's under-stars after the hit: stuck after r13, r25, r26; Q9's waiver spent on r28.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars; w70 uld2 14, uld30 9): Q8's waiver spent.
5. Big Bang 2's meteor on hiders whose hide walk outlived its role (w70 6 carried inside 10 yd, 3 dead). Picked r33.
6. Swap tanks hit by Big Bang: w70 11 in 7 casts, 3 dead; 6 with no hole within 43 yd of the tank slot, the rest
   after a late chased start or a meteor (lead).
7. Raid holes eaten by a constellation with Big Bang due: w70 18 (w68 28), 2 the handler's own (7).

Leads, not picked:

- A disperser killed by a paced explosion releases Big Bang 2's under-stars `nosoak`; they drain and go off together
  (uld8, 23 dead).
- Splash the hold misses (w68: Wandering Plague 270 k, unholdable; Consecration 241 k, Fire Nova 198 k, Magma Totem
  151 k): Fire Nova is never held (`CastsPositiveSpell` reads 61657, a dummy on the caster, as positive), Magma
  Totem's 20 s outlasts the 25 yd margin, waves spawn into live Consecrations. w70 uld2's two splashed stars: 14 dead.
- A chased swap tank leaving its hold at walk + 2 s with a meteor or hole on its way goes `noshelter` 0.1-1 s short
  (uld5, uld27 Big Bang 2): 0.5 s over the 1.5 s catch-out leaves no slack.
- Older leads (the straight-walk fallback through a meteor, Big Bang 1's shelter kill falling to `urgent`, a pair
  star drained after the hit, an own hole given while another chased bot was in it, the shadow-priest soaker as
  second finisher, r27's bulk overshoot, Smash drag, phase 2 Dark Matter): rounds 27-33, then history.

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
- r10: Revenge and pets' area and chain autocasts held near stars (`algalon.petsplash`) — held.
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
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held on its mechanic (above band 40% → 19%), not on deaths.
- r29: with a star under, chased bots (bar tanks above the top roll) hide last to walk + 2 s before the earliest
  under-star death; the handler's kite hole counts only while reachable — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held on sharing (19 → 10), not on deaths.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held in A, B, C (tanks on
  `noshelter` beside another's own hole 9 → 0).
- r32: a held constellation's line to the handler crossing a raid hole sends it to a `line` keep spot first;
  `side` spots and new kites keep those lines clear — held (eats on the handler's own 7 → 2).
- r33: a hider's meteor dodge drops a hide walk the bot no longer runs when it would reach an impact — pending.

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
- Dropping every hide walk on a role change (r33, not built): the outlived walk phased uld27's eight waiting melee
  before the meteor.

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
- Q11 (2026-11-29, yes): on 25-man, in phase 1, with 3 healers alive, 2 of them stay tank healers (1 on the
  raid); with 2 alive it stays 1; 10-man unchanged.

**Open questions:** None.

## Round 33 (2026-11-29, window 70 build f3e80e652: round 32)

**Data.** `window70-algalon-25n-job1.md` (30 of 30 valid); every w70 pull's `--deaths`, `--segments`, `--phases`,
`--holes`, `--caughtout`, `--constellations`, `--pairhole`, `--stars`, `--collateral`, `--smash`; `--verdict` on
the 14 wipes and the two dirty kills; `--loose`, `--tankheal`, `--soak` and `--bigbang` on the P1 wipes and the
tank-hit pulls; the `algalon.tankhealslots` timeline of every w68 and w70 trace; per-tick walks, hide roles and
refused moves of 11 bots in Big Bang 2's meteor (uld5, uld8, uld18, uld27). A second Algalon job on this build may
still run; its pulls aren't read here.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills B 3, C 5 of 10 (A 8 meets the rule). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).
r33's two picks are new.

**Verdict on round 32: held**, on its mechanic in every composition. `--holes`: raid holes a constellation closed
with Big Bang due 18 (w68 28, w67 38; A 2, B 9, C 7), on the handler's own 2 (7, 21; both B: uld8, uld14); no Big
Bang 1 lost its only hole on the handler (w68 uld26). Cost: `line` 0-3.1 s a pull, kite runs ending in an eat 1-7 a
pull (w68 0-7). Barrage deaths 47 (30) all sit in P1 cascades (uld27 7, uld30 6, uld17 5, uld20 4). B 4 → 3 and C 6
→ 5 kills came from P1 wipes that start with a healer dying in Big Bang 2's cast, not from the handler; one build,
no regression call.

**Picked 1: one tank healer after a healer death** (failure 1, the worst). `algalon.tankhealslots` dropped to 1 in
the 8 P1 wipes: uld17 (3:19, Barrage on tank healer Uldlac), uld30 (3:29.9, a below-band under-star in Big Bang 2's
cast), uld24 (3:32, an `early` release in it), uld20 (3:36, Black Hole DoT), uld27 (3:44), uld11 (4:04), uld8, uld2;
the swap tanks died 40-110 s later (`--tankheal`: medians 42-95 k taken in 6 s against 7-40 k healed, healers 19-74 k
into others). `TankHealerSlots` (`AlgalonHealing.cpp:63`) returns `min(2, healers / 2)` in phase 1, so 3 alive
means one. w68 and w70 together: the 19 pulls that ran 20 s or more of phase 1 on one tank healer killed 0 (77 P1
tank deaths after the drop); the other 41 killed 34 (13 P1 tank deaths). Plan change (an assignment), not built:

- **Q11.** On 25-man, in phase 1, with 3 healers alive, keep 2 of them as tank healers (1 left on the raid) instead
  of dropping to 1? Why it matters: one healer down is already a wipe in every pull above. The cost: the raid tops up
  slower, so the `raidhp` window holds star kills longer, more stars drain, and phase 1 runs closer to Berserk. With
  2 alive it stays 1 (the raid is never left without a healer); 10-man (1 tank healer) is unchanged.
  Recommendation: yes.

**Picked 2: Big Bang 2's meteor on hiders whose hide walk outlived its role** (failure 5; bug, independent, small).
A hider starts its run, then its `algalon.hide` role turns `wait` (the meteor wait), `hold` or `noshelter`. Nothing
stops the run's forced walk, and its booking refuses the meteor dodge (`r=wait`, equal priority). uld5 Uldvax: run at
3:26.875 straight to (1621.3, −340.1) across a meteor at (1631.3, −335.6); `wait` at 3:27.801, 12.3 yd from it,
dodge refused, walked on to 1.0 yd and died at the impact (54 k). Same in uld8 Uldcac (Nitro Boosts, 7.1 yd, dead),
uld27 Ulecab (`noshelter` at 3:27.881, 7.3 yd, dead) and Ulecaz (5.0 yd, 30 k, then killed by Big Bang), uld5 Uldvar
and Uldvaa. Window 70: 6 carried inside 10 yd, 3 dead; uld18 Uldmaf's death is the straight-walk fallback (lead).
Replaying the drop test on the 22 refused dodges in four traces flags those six and 2 harmless ones; the 8 uld27 melee
whose outlived walk phased them before the impact stay unflagged.

**Fix** (`AlgalonActions.cpp` `AlgalonCosmicSmashAction`, `AlgalonHide.cpp` `AlgalonWalkMeetsSmash`; Algalon only).
For a hider in the cast whose role is no longer `run`, the dodge drops a forced booking it didn't make when that
walk, at the bot's run speed (to the hole's in-radius plus a field pulse when it ends on a hole), would put it
within 10 yd of an impact; its own walk is kept as before. 10 and 25 alike; humans run no bot movement, so a real
player changes nothing. Reader: `--smash` names each dodge refused behind a hide walk no longer run and totals them
with those inside 10 yd (`stale_hide_holds`, test `StaleHideWalk`). Doc: `docs/raids/ulduar/algalon.md` (the meteor
paragraph in "Big Bang", `--smash`).

**Next window should show.** `--smash` "dodges refused behind a hide walk no longer run" inside 10 yd near 0 (w70
98 refused, 10 inside, 9 of them in Big Bang 2's cast; 6 hit, 3 dead), and Big Bang 2 cast Cosmic Smash deaths
under 10 (w70 10). The refusals outside 10 yd stay: those walks phase the bot first. Watch: hiders on `wait` running
late after the impact (Big Bang 2 cast star explosion deaths, w70 20), and tanks on `noshelter` hit by Big Bang
(w70 11).

**Not picked.** Berserk (stuck): 6 wipes. Cast star explosions (stuck). uld8's `nosoak` release after the disperser
died and uld2's splashed stars (leads). Tank Big Bang hits (failure 6): beyond-43-yd casts are at r23's ≤ 5 aim, the
rest leads.
