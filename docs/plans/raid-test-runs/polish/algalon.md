# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--smash`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull,
`--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull in parallel. The
`algalon.tankhealslots` probe gives the tank healer count over time. Rounds 1-33: `history/algalon.md`.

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
`nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro Boosts (3 min) used at Big Bang 1 are back
only at Big Bang 3, so Big Bang 2's hiders run unboosted. The handler (the third tank) kites constellations
into spare holes. A constellation flies straight at its victim and eats the first hole it crosses, a chased bot's
within about a second of it going in (r29-r32 handle both). The swap pair needs a hole within ~43 yd of the tank slot (the pair star,
Q7). Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 4
(or a `deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment
nobody unphased is left. A paced explosion lands 14-17 k on everyone unphased (16% less
covered), leaving full bots at 25-40%.

**What kills a raid in phase 1.** A healer dying (mostly in Big Bang 2's cast) leaves 3 alive, and
`TankHealerSlots` (`AlgalonHealing.cpp:63`, half the living healers) drops the 25-man to one tank healer; the swap
tanks die 40-110 s later, then the loose cascade (Q11). w68+w70: 19 of 19 pulls with 20 s or more of phase 1 on one
tank healer wiped (77 P1 tank deaths); the other 41 killed 34 (13).

**The Berserk margin.** w72 kills ran P1 290-301 s (0-6 dead), P2 51-59 s; its Berserk wipes P1 304-325 s (5-10
dead), P2 75-102 s. P2's pace follows the living damage dealers (uld21 0.27 %/s four ranged down, uld3 0.33), so a
damage dealer dying in P1 costs ~10 s, about the whole margin.

**Compositions on 6b408e72a (window 72, round 33; one pull in each of 30 pools).** Kills A 6, B 7, C 4 (w70 60
pulls: 16/20, 7/20, 8/20; w68 8, 4, 6), clean 4, 5, 4. One build: no regression call.

| Design | Kills (dead) | Wipes |
|---|---|---|
| A | uld4 0, uld7 1, uld10 2, uld22 1, uld28 6, uld19 32 (past Berserk) | P1 uld1 (after-hit under-star, 20 under), uld16 (holes beyond 43 yd, `early` under-star on 23); Berserk uld13 (P1 315 s, 9 dead), uld25 (318 s, 9) |
| B | uld5 3, uld11 4, uld14 3, uld17 6, uld20 0, uld26 9, uld29 1 | P1 uld2; Berserk uld8 (316 s, 5), uld23 (324 s, 5) |
| C | uld3 0, uld6 1, uld27 3, uld30 3 | P1 uld9, uld24 (holes beyond 43 yd); Berserk uld12 (313 s, 10), uld15 (309 s, 8), uld18 (325 s, 6), uld21 (304 s, 7) |

**C**: prot paladin + blood DK pair, no holy paladin: more of C under the line.

**Open failures, ranked (window 72, `--deaths`: 498 dead, w70 486; loose 238, on tank 86, star explosions 78,
Barrage 43, Big Bang 17, Smash 14, Black Hole DoT 14; `--segments`, w70 in brackets: Berserk 238 (133), P2 3 (30),
Big Bang 1/2/3 approach 2/16/36 (5/16/82), cast 7/64/9 (2/50/30), after 10/69/44 (12/38/73)).**

1. Berserk: 8 wipes (w70 6), fed by P1 deaths (96 in the pulls reaching P2: star explosions 46, Barrage 19, on
   tank 11). Picked r17, r21, r22: stuck.
2. Tank deaths and the loose cascade (324 of 498), started by one tank healer: Q11 with the user.
3. Under-stars going off in a Big Bang cast on bots outside a field (Big Bang 2: w72 36 dead in 11 pulls, w70 31 in
   60; runners 34-60 yd out): stuck since r20. Big Bang 2's after the hit: stuck after r13, r25, r26; Q9 spent.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars): Q8's waiver spent.
5. Explosion deaths with a personal button ready: 42 in w70+w72's 90 pulls, 16 mid-cast. Picked r34.
6. Swap tanks hit by Big Bang and raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).

Leads, not picked:

- Barrage right after a paced explosion kills bots it left at 25-40% (w70 job 4 uld19 Uldnaq). A plan question
  (healer priority, or cover on every paced one: 75 of 115 uncovered raid-wide ones had a cover ready, 11 dead).
- Bots back from a battle rez lack raid buffs (a mage at 17 k max): ~19 of w72's 96 P1 deaths in the pulls reaching
  P2 were second deaths.
- A disperser killed by a paced explosion releases Big Bang 2's under-stars `nosoak`; they go off together.
- Splash the hold misses: Fire Nova (61657 read as positive), Magma Totem, waves into live Consecrations.
- A chased swap tank leaving its hold at walk + 2 s past a meteor or hole goes `noshelter` 0.1-1 s short.
- Older leads: history, rounds 27-33 first.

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
- r29: with a star under, chased bots (bar tanks over the top roll) hide last to walk + 2 s before its death;
  the handler's kite hole counts only while reachable — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held on sharing (19 → 10), not on deaths.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held (tanks `noshelter`
  beside another's own hole 9 → 0).
- r32: a held constellation's line to the handler crossing a raid hole sends it to a `line` spot first — held
  (eats on the handler's own 7 → 2).
- r33: a hider's meteor dodge drops a hide walk the bot no longer runs when it would reach an impact — held (inside
  10 yd at the impact 10 → 0, Big Bang 2 cast Smash deaths 15 in 60 pulls → 0 in 30).
- r34: the personal node presses through a channel, and the tick breaks a cast in progress when its pick is due
  (`algalon.personalbreak`) — pending.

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

## Round 34 (2026-11-29, window 72 build 6b408e72a: round 33)

**Data.** `window72-algalon-25n-job1.md` (30 of 30 valid); every w72 pull's `--phases`, `--deaths`, `--segments`,
`--smash`, `--bigbang`, `--defensives`; `--verdict` on the 23 pulls with deaths; `--stars` on uld25; `--segments`,
`--phases`, `--defensives` on w70's 60 pulls (`window70-algalon-25n-job1.md` and `-job4.md`, round 32's build,
job 4 unread in r33); per-tick casts, health and acts of the 42 explosion deaths with a button ready, and the hide
roles, walks and holes of the Big Bang 2 victims in uld14, uld30. Another Algalon job on this build may still run.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 6, B 7, C 4 of 10. Berserk stuck (r17, r21, r22); the under-star cast and
after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent). r34's pick is new.

**Verdict on round 33: held**, on its mechanic in A, B and C. `--smash`: dodges refused behind a hide walk no
longer run 79 (w70 98), none inside 10 yd at the impact (w70 10, 6 hit, 3 dead); Big Bang 2 cast Cosmic Smash deaths
0 (w70 15 in 60 pulls). Its watch item rose: Big Bang 2 cast star explosion deaths 36 in 11 pulls (w70 31 in 14 of
60), but not through its mechanism: 3 of the ~68 bots those stars hit had a refused dodge; the rest ran `run` from
34-38 yd (uld30) or with every hole beyond 43 yd (uld16 12 bots, uld24 16), or caught an under-star after the hit
(uld1, uld25). One build: no regression call.

**Picked: explosion deaths with a personal button ready** (failure 5; bug, not stuck: never picked, r7 left it
untraced). The node presses when a star dies within 1.5 s and the bot is under the stacked hit, but a bot mid-cast
never asks. Two blocks:

- A cast in progress: `PlayerbotAI::UpdateAI` returns early while the generic spell is `SPELL_STATE_PREPARING`
  (`PlayerbotAI.cpp:343-418`), so no trigger runs until it ends. uld30 Ulefaq: Fireball 2:48.750 (2.0 s), Barrage
  to 62% at 2:49.729, no `act` row until it died at 2:50.696 to the explosion (16,823) with Ice Block ready. uld24
  Uldsaq the same on a Fireball.
- A channel: the engine runs, but `CanCastSpell` refuses while one is up (`PlayerbotAI.cpp:3510`), so
  `GetAlgalonExplosionPersonal` (`AlgalonExplosions.cpp`) finds no button and the trigger stays off. uld13 Uldhak:
  Drain Soul from 3:18.889, Barrage to 52% at 3:19.288, healed to 68%, killed by the explosion at 3:20.812 (12,861)
  with Shadow Ward ready; acts at 3:19.0-3:19.8 show the engine running, none for the node.

`--defensives` (now naming the cast): 42 explosion deaths with a button ready in 90 pulls (w72 12 of 78 explosion
deaths, w70 30 of 162), 16 casting through the last 1.5 s: Fireball 5, Drain Soul 4, Incinerate 4, Holy Light,
Arcane Blast, Maul. Most are ranged damage dealers, the deaths that push P2 into Berserk. 8 of the 16 had been hit 1 s
or more before the explosion; the rest dropped within 0.5 s (a Barrage or a first explosion), too late to press.
The ready-but-free deaths are mostly Barrage kills after an explosion (lead) or immunities held in a cast by design.

**Fix** (`AlgalonExplosions.cpp`, `AlgalonTick.cpp`, `AlgalonState.h`; Algalon only). Through a channel a button
counts as castable by its cooldown, the global cooldown and its excluded caster aura (Hypothermia, Forbearance)
instead of `CanCastSpell`; the action already breaks the channel before pressing. Each tick (250 ms) breaks a bot's
cast in progress (`RequestSpellInterrupt`) when its pick is due (`BreakPersonalCasts`), noting `algalon.personalbreak`
(the spell id, once per star). Review: breaking a cast in progress cancels the global cooldown it started
(`Spell::cancel`), so while that runs the pick skips it rather than waiting it out (`CastHoldsGlobalCooldown`).
10 and 25 alike; bots only, so a real player changes nothing. Reader: `--defensives` names
the cast an explosion death was in and lists the breaks with what followed; `--verdict` flags a break with nothing
pressed (tests `test_an_explosion_death_names_the_cast_it_was_locked_in`,
`test_a_cast_broken_for_a_personal_button_reads_what_followed`). Doc: `docs/raids/ulduar/algalon.md` (personal
buttons, the probe list, `--defensives`).

**Next window should show.** `--defensives` explosion deaths with a button ready and casting through the last
1.5 s near 0 (w72 6, w70 10 in 60), `algalon.personalbreak` rows mostly followed by a press, and fewer P1 deaths of
ranged damage dealers in the pulls reaching P2 (w72 96 P1 deaths, star explosions 46). Watch: breaks with nothing
pressed (wasted casts, also on the star team) and the star team's bulk speed.

**Not picked.** Berserk (stuck): 8 wipes. Big Bang 2 cast star explosions (stuck): far holes and unboosted runners.
Q11's cascade (with the user). Barrage after a paced explosion and second deaths after a battle rez (leads).
