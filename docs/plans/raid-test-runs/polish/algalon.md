# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--smash`, `--defensives`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict` takes ~90 s a pull,
`--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull in parallel.
`--tankheal` lists phase 1's tank healer slot stretches and the first healer death with the swap tank deaths after
each; `--defensives` the FAILED personal node stretches with the potion drunk before. Rounds 1-35:
`history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry all professions at 450 (w34); `uld1`-`uld30` run ten copies of each
design (A, B, C by (n-1) mod 3, w53b). He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of
`DONE`) with a fight-end reset (w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are unchecked.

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
within about a second of it going in (r29-r32 handle both). The swap pair needs a hole within ~43 yd of the tank
slot (the pair star, Q7). Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's
star drained at − 4 (or a `deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets
(Ascend) the moment nobody unphased is left. A paced explosion lands 14-17 k on everyone unphased (16% less
covered), leaving full bots at 25-40%. A pull potion bars every other potion for the fight (r36).

**What kills a raid in phase 1.** Healers dying, mostly in Big Bang 2's cast (star explosions, Black Hole DoT),
then after Big Bang 2 and in Big Bang 3's approach the swap tanks, Barrage and paced explosions on a raid healed by
fewer (w75: 184 of 551 deaths; 8 P1 wipes). A pull losing a healer in P1 kills 39% of the time (r34 build 12/31),
88% without (28/32); with 10 s or more at 3 healers alive, r34 build 5 of 19, r35's 1 of 10.

**The Berserk margin.** Kills run P1 283-308 s (w75), P2 51-59 s (w72); Berserk wipes P1 304-327 s (5-11 dead),
P2 75-102 s. P2's pace follows the living damage dealers (uld21 0.27 %/s four ranged down, uld3 0.33), so a damage
dealer dying in P1 costs ~10 s, about the whole margin.

**Compositions on c05038f7a (window 75, round 35 on round 34; one pull in each of 30 pools).** Kills A 3, B 6, C 6
(r34 build `e611c0825`, w74, 63 pulls: 16/21, 14/21, 10/21; clean 14, 10, 7), clean 3, 5, 3. One build: no
regression call.

| Design | Kills (dead) | Wipes |
|---|---|---|
| A | uld4 2, uld13 4, uld19 1 | P1 uld22 (two healers to a 1:44 explosion), uld10, uld16; Berserk uld1 (P1 327 s, 8 dead), uld7 (314 s, 8), uld25 (305 s, 10), uld28 (P1 383 s) |
| B | uld2 3, uld8 1, uld20 4, uld23 11, uld26 0, uld29 0 | P1 uld5, uld14; Berserk uld11 (322 s, 5), uld17 (314 s, 11) |
| C | uld3 8, uld12 11, uld15 3, uld18 3, uld21 8, uld30 2 | P1 uld6, uld24 (a Big Bang 2 cast explosion, 10 dead), uld27 (failure 4, 12); Berserk uld9 (321 s, 5) |

**C**: prot paladin + blood DK pair, no holy paladin. **A**'s tank healers: holy paladin and disc priest.

**Open failures, ranked (window 75, `--segments`: 551 dead; loose 199, star explosions 123, on tank 97, Barrage
59, Smash 32, Black Hole DoT 24; Berserk 158, after Big Bang 2 94, Big Bang 3 approach 90, Big Bang 2 cast 83).**

1. Berserk: 7 wipes, fed by P1 deaths. Picked r17, r21, r22: stuck.
2. The P1 cascade after healers die in Big Bang 2's cast (above). r35 (Q11) on test; healer deaths in the cast
   are failure 3's.
3. Under-stars going off in a Big Bang cast on bots outside a field (Big Bang 2 cast explosions w75 39, w74 52 in
   63): stuck since r20. Big Bang 2's after the hit: stuck after r13, r25, r26; Q9 spent.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars): Q8's waiver spent. w75 uld27: a
   `deadline` switch left a 35% star to the team's Ignite and Fireball; it went off 1.3 s after the kill, 12 dead.
5. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
6. Swap tanks hit by Big Bang and raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).

Leads, not picked:

- Black Hole DoT in Big Bang 2's cast on low hiders: w75 18 in 30 pulls, w74 22 in 63.
- Barrage right after a paced explosion kills bots it left at 25-40%: a plan question (healer priority, or cover on
  every paced one: 75 of w72's 115 uncovered ones had a cover ready).
- Battle-rezzed bots lack raid buffs: ~19 of w72's 96 P1 deaths in pulls reaching P2 were second deaths.
- A disperser killed by a paced explosion releases Big Bang 2's under-stars `nosoak`; they go off together.
- Splash the hold misses: Fire Nova (61657 read as positive), Magma Totem, live Consecrations, Ignite.
- A chased swap tank leaving its hold at walk + 2 s past a meteor or hole goes `noshelter` 0.1-1 s short.
- P1 with one healer left (0 tank healers): w72 uld1, uld16, uld24 lost 14 swap tanks on it.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls): every boss's potion chain runs FAILED.
- Older leads: history, rounds 27-33 first.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rarely exercised.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: two holes kept out of the kite from 60 s before each Big Bang (user Q4 (a)) — held.
- r6: no meteor wait when a star dies in the cast; a released star draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under the line (`smashrecovery`); tank druids in bear — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut; the target guard judges the spell's target — held.
- r10: Revenge and pets' area and chain autocasts held near stars — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held for unphased bots in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent` on, the handler's taunt lines clear the raid's holes and `urgent`'s star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast — held.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — held, partly.
- r22: melee take the `nearhole` spot only at their walk there + 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside keeps 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held on its mechanic (above band 40% → 19%), not on deaths.
- r29: with a star under, chased bots hide last at walk + 2 s before its death; reachable kite holes only — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held on sharing (19 → 10), not on deaths.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held (`noshelter` 9 → 0).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first — held (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact — held (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held (casting
  through 16 in 90 pulls → 9 in 93; 114 of 237 breaks pressed nothing, 49 for a locked potion).
- r35: Q11, 25-man P1 with 3 healers alive keeps 2 tank healers — no gain on one build (swap tank deaths after
  the first P1 healer death 2.3 a pull → 2.8); re-judge on w76, ask to drop it if none again.
- r36: the personal pick skips a healing potion once the bot drank any potion this fight — pending.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off by what the finisher alone does by 3 s before the cast (r17): 2 wipes (w50); backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- Dropping every hide walk on a role change (r33, not built): it phased uld27's eight waiting melee early.

**User answers in force:**

- Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths; stuck rule stands.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers. Built r11.
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now; no shared change.
- Q6 (2026-11-25): on 25-man only, two more ranged join the star team from wave 3's spawn to Big Bang 2's
  cast. Built r15.
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite. Built r23.
- Q8 (2026-11-26): the stuck rule on star kills over a drained raid waived once; spent on r23.
- Q9 (2026-11-28): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher on
  hand-offs in its last 15 s; spent on r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be
  in it 1.5 s before the hit, else waits last at the raid's hole. Built r30, r31.
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1;
  10-man unchanged. Built r35.

**Open questions:** None.

## Round 36 (2026-11-29, windows 74 and 75: builds e611c0825 (r34) and c05038f7a (r35 on r34))

**Data.** `window75-algalon-25n-job1.md` (30 of 30 valid, r35), `window74-algalon-25n-job1.md` and `-job2.md` (63
pulls on r34's build; the trend's 14:33 row). On all 93 traces: `--deaths`, `--segments`, `--defensives`,
`--tankheal`; healers alive per 0.5 s of P1 from the snapshots, with deaths, swap tank deaths and the
`algalon.starwindow` value by that count; every `algalon.personalbreak` with its bot's next star death and notes;
every `algalon explosion personal action` row against the bot's potion casts. `--stars` and `--collateral` on uld27.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 3, B 6, C 6 of 10. Berserk stuck (r17, r21, r22); the under-star cast and
after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent). Failure 5 picked
the second time (r34, r36).

**Did r35 cause A's drop?** Mostly not. r35 changes the tank healer count only with exactly 3 healers alive on
25-man P1 (4 → 2 and 2 → 1 as before). A's drop came before it acts: A lost a healer in P1 in 8 of 10 pulls (r34
build 7 of 21), 6 of the 8 to star explosions (4 at 3:18-3:40, around Big Bang 2's cast), at 4 alive; B went the other
way (10/21 → 4/10), all pools 31/63 → 18/30. Two of A's seven wipes barely ran r35: uld22 lost two healers inside a
second, uld10 had 3 alive under 12 s.

**Verdict on round 35: no gain on its mechanic on one build**, in A, B and C. Swap tank deaths after the first P1
healer death 71 in 31 pulls (2.3) → 50 in 18 (2.8); per minute at 3 alive 1.05 → 0.83 (27 in 1537 s → 11 in
792 s). Cost: explosion and Barrage deaths per minute at 3 alive 1.41 → 2.35, all deaths 4.8 → 5.5; the `raidhp`
hold at 3 alive 35% → 30% of the time and P1 length (318 → 311 s for those reaching P2) show none. Pulls with
10 s or more at 3 alive killed 5 of 19 → 1 of 10. Only 10 such pulls: no regression call. Kept; re-judged on w76,
and if the swap tank deaths after the first healer death stay at 2.3 a pull or more, ask the user to drop Q11.

**Verdict on round 34: partly held.** `--defensives`: explosion deaths with a button ready and casting through
the last 1.5 s 9 in 93 pulls (w70+w72 16 in 90); with a button ready 54 (0.58 a pull, was 0.47). 237 breaks, 123
followed by a press (Ice Block 42, Shadow Ward 37, healthstones 35, Barkskin 11), 114 by none: 49 of those had a
FAILED personal action within 3 s; the two others traced had a pick that dropped (health back over the line, the
star's forecast moving past 1.5 s: w74 uld26 Ulebal healed 65 → 79% 0.5 s after its Haunt broke).

**Picked: personal presses that fail** (failure 5). `algalon explosion personal action` ran FAILED in 264 stretches
(r34 build 141 in 63 pulls, r35 123 in 30), 251 after the bot's own potion that pull; 35 of those bots died within
5 s, 33 to the explosion. Root cause: `ReadyConsumable` (`AlgalonExplosions.cpp:220`) offers "healing potion" whenever
the action is possible, useful and its item has no spell cooldown, but a drunk potion sets only
`Player::GetLastPotionId()` and `Spell::CheckCast` (core `Spell.cpp:5944`) refuses every other one until combat
ends. DPS bots drink Potion of Speed at the pull. w74 uld26 Ulebaj (hunter): Speed 0:32.783, Master Healthstone
2:07.392 (cooling), personal action FAILED 3:20.761, Steady Shot broken 3:22.032 and recast twice, "healing potion"
FAILED 3:23.929. A picked potion also blocks `strongest`, the button that only softens the hit.

**Fix** (`AlgalonExplosions.cpp` `ReadyConsumable`; Algalon only). The potion is skipped while
`GetLastPotionId()` is set (Vezax's burst does the same), so the pick falls back to the strongest button, or to
nothing, leaving the cast unbroken. 10 and 25 alike; bots only, so a real player changes nothing. Reader:
`failed_personals` and `--defensives`' "personal node runs that FAILED" line, `--verdict` per stretch after a
potion (`test_failed_personal_runs_name_the_potion_that_bars_the_next`). Docs: `docs/raids/ulduar/algalon.md`
(personal buttons, `--defensives`), `docs/engine/pitfalls.md` (the lockout). Shared `UsePotionAction::isPossible`
has the same gap: named, not changed.

**Next window should show.** "personal node runs that FAILED" near 0 after a potion (w75 118 in 30 pulls),
breaks with nothing pressed well under w75's 48, and presses of Shadow Ward, Barkskin and Divine Protection
where a potion was picked before. Deaths: of the 35 deaths within 5 s of a failed press only 1 had a class button
ready, so explosion deaths drop little; the gain is in casts kept. r35's re-judgment as above.

**Not picked.** Berserk (stuck): 7 wipes. Big Bang 2 cast star explosions (stuck). The `deadline` switch leaving
a star to the team's Ignite (stuck family, uld27). Black Hole DoT in Big Bang 2's cast (lead).
