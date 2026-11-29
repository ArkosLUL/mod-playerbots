# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--smash`, `--defensives`, `--phasing`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict`
takes ~90 s a pull, `--bigbang`, `--stars`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per pull
in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap tank
deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers under the
line with the healer-first window's lead, the windows and healing on healers inside and outside them, healer
explosion deaths by what sent the star off and the first healer death's cause; `--defensives` the FAILED
personal node stretches with the potion drunk before; `--phasing` the hiders Big Bang's 64445 strip missed. Rounds
1-38: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters (designs per the brief, w53b) carry all professions at 450 (w34) and four
healers. He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with a fight-end reset
(w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are unchecked.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under
the ~15 k DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s
before the cast, Big Bang 2 one inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top
up to four alive, filling spawn slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from
the tank slot), then 3 (slot 2 the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner
puts most stars under Big Bang (the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit +
0.6, while the raid is phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's
five, and a second one on Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at
a time, 8 s apart, clear of meteors, casts and their aftermaths. Wave 3 joins Big Bang 2's plan at its spawn by the
carried bulk speed. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars with most left `late`
to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An under-star above its band at
the cast goes off after the hit on the raid just out of the void. Hiders reach their hole by hit − 5.5 at best from
the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro Boosts (3 min) used at Big Bang 1
miss Big Bang 2. The handler (the third tank) kites constellations
into spare holes. A constellation flies straight at its victim and eats the first hole it crosses, a chased bot's
within about a second of it going in. The swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7).
Big Bang 2's approach is the crowded one: wave 3 at cast − 44, the meteor at − 22, wave 2's star drained at − 4 (or a
`deadline` kill 5-38 s earlier), the pair star and two or three under-stars. He resets (Ascend) the moment nobody
unphased is left. A paced explosion (65108: shadow, 20.5-21.5 k before resists) lands 10-18 k on everyone unphased
(16% less covered), leaving full bots at 25-40%. A pull potion bars every other one for the fight.

**What kills a raid in phase 1: a healer dying.** No phase 1 healer death: 32 of 38 kills (r36 build), 25 of 26
(r37); any: 11 of 32, 9 of 40. The first is a star explosion in 49 of those 72, mostly in Big Bang 2's approach and
cast, on a healer under the line. Then swap tanks (deaths a minute by healers
alive, r37 job 1: 4 0.08, 3 0.61, 2 1.6, 1 6.4), Barrage and paced explosions finish the raid.

**The Berserk margin.** Kills run P1 283-308 s (w75), P2 51-59 s (w72); Berserk wipes P1 304-374 s, P2 73-101 s.
P2's pace follows the living damage dealers, so each one dying in P1 costs ~10 s, about the whole margin.

**Compositions on 3276e215c (w79, r37 on r36; 66 of 90 pulls).** Kills A 14/21, B 9/22, C 11/23 (job 1: 6, 6, 8 of
10; the extra job's 36: 8/11, 3/12, 3/13, cause unknown: load normal, no shared code changed). r36's `ee7053a3a`
(w77, 70): 15/23, 15/22, 13/25.

**Open failures, ranked (r37 build, 66 pulls, `--segments`: 1179 dead; loose 392, star explosions 271, on tank 198,
Barrage 154, Big Bang 50, Smash 47, DoT 35; Berserk 282, after Big Bang 2 224, its cast 158, Big Bang 3 approach
152).**

1. Berserk: fed by P1 deaths. Picked r17, r21, r22: stuck.
2. Phase 1 healer deaths, mostly to star explosions on healers under the line, then the cascade (Q11, Q12).
   Picked r35 (cascade), r38 (Q13 asked), r39 (Q13 built): stuck unless r39's window shows them falling.
3. Under-stars going off in a Big Bang cast on unphased bots: stuck since r20. Big Bang 2's after the hit: stuck
   after r13, r25, r26; Q9 spent.
4. Star kills on a drained raid (`deadline`, `drainwait`, splashed stars): Q8's waiver spent.
5. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
6. Swap tanks hit by Big Bang and raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).
7. Black Hole DoT in Big Bang 2's cast (24 in 66): hiders entering the void at 5-50% after an explosion 3-11 s before
   the cast, Barrage and the meteors (failure 4's family).

Leads, not picked:

- No disperser, no under plan: wave 4's leftovers drained together 17 s after Big Bang 3's hit (w79 uld9 22 dead,
  uld19 14); all four job-1 tank-soak pulls wiped.
- A chased healer's constellation ate Big Bang 1's only raid hole at hit − 6.8 s (w79 uld20): 24 hit, a wipe.
- Barrage right after a paced explosion kills bots left at 25-40% (w72: 75 of 115 uncovered ones had cover ready).
- Battle-rezzed bots lack raid buffs: ~19 of w72's 96 P1 deaths in pulls reaching P2 were second deaths.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older leads: history, rounds 27-33 and 38 first.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill lands 16 s after a hit while anyone is under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rare.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: Q4 (a)'s two holes kept out of the kite — held.
- r6: no meteor wait for a star dying in the cast; a released star draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under the line (`smashrecovery`); tank druids in bear — held.
- r8: the ranged team holds 12-28 yd from its star (`starhold`) — held.
- r9: casts on an under-star the team left are cut; the target guard judges the spell's target — held.
- r10: Revenge and pets' area and chain autocasts held near stars — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line, the team moving on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held unphased in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent`, the handler's taunt lines clear raid holes and `urgent`'s star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone — held.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — held, partly.
- r22: melee take `nearhole` only at their walk there + 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on cycle n − 1's mean bulk span speed (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held (above band 40% → 19%), no death gain.
- r29: with a star under, chased bots hide last at walk + 2 s before its death; reachable kite holes only — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held (sharing 19 → 10), no death gain.
- r31: a hole two chased bots are bound for goes to neither until one takes another — held (`noshelter` 9 → 0).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first — held (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact — held (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held.
- r35: Q11's 2 tank healers at 3 alive — held at 3 alive, not after the first healer death: Q12.
- r36: no healing potion pick once the bot drank any potion this fight — held (failed presses 118 → 27).
- r37: class Hand of Protection held around Big Bang — held (missed strips 46 in 70 → 0 in 66).
- r39: Q13 (`algalon.healerfirst`, `algalon healer first`; off swap tank taunts in the window) — to judge.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him; a far star went off after.
- DoTs on stars: ticked on past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off at what the finisher alone does by cast − 3 s (r17): 2 wipes (w50), backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- Dropping every hide walk on a role change (r33, not built): it phased uld27's eight waiting melee early.

**User answers in force:**

- Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths; stuck rule stands.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers (r11).
- Q5 (2026-11-24): tank druids in bear form in every boss fight: keep as is for now; no shared change.
- Q6 (2026-11-25): 25-man only, two more ranged on the star team from wave 3's spawn to Big Bang 2's cast (r15).
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite (r23).
- Q8 (2026-11-26): the stuck rule on star kills over a drained raid waived once; spent on r23.
- Q9 (2026-11-28): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher on
  hand-offs in its last 15 s; spent on r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be in it
  1.5 s before the hit, else waits last at the raid's hole (r30, r31).
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1; 10-man
  unchanged (r35).

- Q12 (2026-11-29, unanswered): Q11 kept, as the lane recommended.
- Q13 (2026-11-29, yes; built r39): in phase 1, from 6 s before a forecast star death outside a Big Bang hide,
  healers heal a healer under the explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank
  under the critical line, and the off swap tank taunts constellations off healers then too; 10 and 25.

**Open questions:** None.

## Round 39 (2026-11-29, window 79: build 3276e215c (r37 on r36); builds Q13)

**Data.** No new pulls: `window79-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 36 stay the newest, r38
changed only the reader. r38's counts on the 66; `--healerblast` on w79 uld22 (`603_23_…1795968568`) for the
line (21,526) against healer health at the hit (21,510 and 14,955 under it).

**Deaths.** Job 1: 389 in 30. By mechanic: his melee 151 (17 pulls), Black Hole Explosion 100 (22), Arcane
Barrage 67 (20), Big Bang 31 (9), Quantum Strike 25 (13), Cosmic Smash 23 (9). The 66 by `--segments`: loose
392, star explosions 271, on tank 198, Barrage 154.

**Stop rules.** Not polished: kills A 6, B 6, C 8 of 10 (job 1). Berserk, the under-star cast and after-hit
explosions and drained-raid kills stuck (State). Failure 2 is on its third pick (r35 cascade, r38 question, r39
Q13 on the user's answer): judged next window, stuck if its target deaths hold.

**Verdict on round 38:** reader only, nothing to judge; r37's verdict (held) stands.

**Picked: phase 1 healer deaths (failure 2), building Q13.** Root cause (r38): nothing heals healers first.
Raid healers run the generic heal strategy, the tank healers' pick (`GetAlgalonTankHealPick`,
`AlgalonHealing.cpp:184`) serves only the pair and itself, and the paced hold (`RaidAffordsExplosion`,
`AlgalonStars.cpp:314`) can't hold `deadline` kills and drains (`AlgalonStars.cpp:574`). r37 build, 66 pulls: 111
phase 1 explosions on a healer under the line, 74 healer explosion deaths (59 under the line at the hit), 37
of them to drains and focus kills; a P1 healer death in 40 pulls (9 kills) against 26 without (25 kills).

**Change.**

- Tick: `HealerFirstStar` (`AlgalonExplosions.cpp:244`) names the soonest star forecast to die within 6 s and
  before the next cast starts, none in a cast: an under-star by its drain (`DrainDeathMs`), others by
  `ExplosionDueMs`, the focus star also by its finish band's fast end (`FinishFromMs`, `AlgalonStars.cpp:422`).
  Kept as `algalon.healerfirst`, cleared outside phase 1.
- `HealerUnderLine` (`AlgalonHealing.cpp:92`): while it names one, the lowest-health healer (humans included)
  unphased, in heal reach and sight, under min(top roll, its maximum).
- Tank healers: holder under 50%, self under 50% only with no such healer, partner under 50%, then that healer
  (`algalon.tankheal` `healer`, critical spells), then the old order.
- Other bot healers: node `algalon healer first` at `ACTION_RAID + 9` (`GetAlgalonHealerFirstPick`,
  `AlgalonHealing.cpp:283`): the lowest swap tank under 50% in reach, else that healer, with the same critical
  lists (`GetAlgalonHealSpell`, renamed from `GetAlgalonTankHealSpell`; struct `AlgalonHealPick`); probe
  `algalon.healerheal`.
- Off swap tank: `OffTankTauntSafe` (`AlgalonKiting.cpp:263`) also opens while `algalon.healerfirst` names a star;
  Q4 (b)'s other guards kept (holder at 70%+ and 2 stacks or fewer, no swap within 23 s without a disperser).
- Reader: `--healerblast` gives each explosion's window lead (`healer_first_lead`, 0.5 s shut slack), the windows
  and their time, and healing on healers inside and outside them (`healer_first_split`); tests `HealerBlasts`.
  Docs: `docs/raids/ulduar/algalon.md` (Healers, Constellations, The trace). No shared code.
- Review: `HealerUnderLine` skips a healer in Spirit of Redemption (1 HP for 15 s, else always the pick; B and
  C carry a holy priest, 27827 in 16 of the 30 newest traces).

**Next window should show** (against r37's 66): `algalon.healerfirst` windows in every phase 1, about 6 s each;
healers' healing on healers far higher inside them than outside; healers under the line at P1 explosions well
under 111, healer explosion deaths to drains and focus kills well under 37 (74 overall), a P1 healer death in
well under 40 of 66 pulls, kills up with them; `algalon.offtaunt` notes outside the 30 s before each Big Bang.
Watch swap tank deaths a minute at 4 healers alive (`--tankheal`, r37 job 1 0.08): tank healers now put a
healer ahead of a holder at 50-70%.

**Not picked.** Berserk, under-star cast and after-hit explosions (stuck); the dead-disperser drains and uld20's
eaten Big Bang 1 hole (leads, State).
