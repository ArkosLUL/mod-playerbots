# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--smash`, `--defensives`, `--phasing`), tests in `tools/botobs/tests/test_algalon.py`. `--verdict`
takes ~90 s a pull, `--stars` ~30 s, `--bigbang`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run them per
pull in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap tank
deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers under the
line with the healer-first window's lead, the windows and healing on healers inside and outside them, healer
explosion deaths by what sent the star off and the first healer death's cause; `--pairhole` each cast's pair stars,
one alive at its cast with the star windows it waited through, and Big Bang 2's leftovers with the deaths of
other causes in the 5 s after each; `--defensives` the FAILED personal node stretches with the potion drunk
before; `--phasing` the hiders Big Bang's 64445 strip missed. Swap tank deaths a minute by healers alive mix
fight time (late P1 is deadlier): compare them per P1 stretch. Rounds 1-41: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters (designs per the brief, w53b) carry all professions at 450 (w34) and four
healers. He runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with a fight-end
reset (w63). Core `36aa5ea3b`'s (w64) shared Spell and Unit changes are unchecked.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under
the ~15 k DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's five, and a second one on
Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at a time, 8 s apart, clear
of meteors, casts and their aftermaths. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars
with most left `late` to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An
under-star above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their
hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro
Boosts (3 min) used at Big Bang 1 miss Big Bang 2. The handler (the third tank) kites constellations into spare
holes. A constellation flies straight at its victim and eats the first hole it crosses; each awake one Barrages a
random raid member every 5 s (6-9 k), a wave's three in sync. The swap pair needs a hole within ~43 yd of the tank
slot (the pair star, Q7). Big Bang 2's approach is the crowded one: a meteor at cast − 47.6 (12-19 under the line
after it), wave 3 at − 44, the meteor at − 22, wave 2's star (killed as `leftover` from wave 3's rise since r41),
the pair star and two or three under-stars. He resets (Ascend) the moment nobody unphased is left. A paced
explosion (65108: shadow, 20.5-21.5 k before resists) lands 10-18 k on everyone unphased (16% less covered),
leaving full bots at 25-40%; one fired with nobody under the line kills nobody (w88: 4, 0 dead). A pull potion
bars every other one for the fight.

**What kills a raid.** Since r41 it seldom breaks in P1 (w88 1 of 30, w83 12 of 67) and runs into Berserk instead:
P2 takes 51-55 s with the raid whole, so P1 must end by ~305 s, and at full strength it runs 287-299 s; each
damage dealer dead in P1's first half costs ~8-10 s (w88 uld5: 3 ranged dead by 3:20, P1 316 s). A P1 break
starts with a healer dying (r39: none in 33 of 38 kills), then swap tanks, Barrage and paced explosions. Swap tanks
dying with four healers up come of melee bursts: 54-95 k in 2 s, his melee 71% of their last 6 s.

**Compositions on d4ef8aa94 (w88, r41; 30 pulls).** Kills A 8, B 7, C 7 of 10; clean 5, 5, 6; median deaths 4.
Wipes: 7 at Berserk, uld18 in Big Bang 2's cast. w83 (r39, 67 pulls): kills 14/22, 14/20, 12/25.

**Open failures, ranked (w88, 30 pulls, 353 dead: 225 after Berserk in 13 pulls; before it star explosions 54,
Barrage 28, on tank 16, loose 12, Smash 5, DoT 4, Dark Matter 4).**

1. Berserk: 7 of 8 wipes, fed by P1 damage dealer deaths. Picked r17, r21, r22: stuck.
2. Paced kills on a raid under the line: `deadline` 10 dead, `leftover` 9 + 3 within 5 s (r42), chewed and
   `urgent`/`pair` 8. The drained-raid family (`deadline`, `drainwait`) is stuck, Q8 spent; Q15 asks a top-off.
3. Under-stars going off in a Big Bang cast on unphased bots (w88 19, uld25 6, uld3 3) and Big Bang 2's after
   the hit (uld18 10): stuck since r20 and r26; Q9 spent.
4. Barrage (28 before Berserk, 19 pulls), often on bots an explosion left low: 950-1500 awake constellation-seconds
   a pull, the kite eating 2-9 of 7-19 runs, up to 49 s `nohole`. No bug found (r40).
5. Swap tank deaths (16 before Berserk), mostly melee bursts with tank healers in range.
6. Big Bang 2's pair hole: 6 of 13 pair stars made it (the rest waited `under` 15-31 s); 2 of 30 casts lacked a
   hole within 43 yd.
7. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
8. Raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold); Black Hole DoT in Big Bang 2's cast.

Leads, not picked:

- Battle-rezzed bots lack raid buffs and die again at once (w88 uld13's Uldhaj three times in 15 s).
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older leads: history, rounds 27-33, 38 and 40 first.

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
- r39: Q13 (`algalon.healerfirst`, `algalon healer first`; off swap tank taunts in the window) — held (healer
  explosion deaths 74 → 24, every composition).
- r41: Q14 (b) (`leftover`: due like the pair star, never `drainwait`) — held (leftovers dying in Big Bang 2's last
  14 s 43 of 70 → 1 of 30; P1 wipes 12/67 → 1/30); its own explosion kills, r42.
- r42: a `leftover` waits `raidhp` while a start 2 s later still finishes clear — not yet judged.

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
- Q14 (b) (2026-11-29, yes; built r41): before Big Bang 2, the star team kills wave 2's star when wave 3 rises,
  so the swap tanks' pair star kill fits at cast -11..-3.

- Q15 (a) (2026-11-30, yes; not built): in the 6 s before a paced star explosion outside a Big Bang hide, healers
  not on the tanks heal anyone under the explosion line, healers first, then lowest health; 10 and 25.

**Open questions:** none.

## Round 42 (2026-11-30, window 88: build d4ef8aa94 (r41); judges Q14 (b))

**Data.** `window88-algalon.md` (30 of 30 valid, one pull per pool). On all 30: `--pairhole`, `--segments`,
`--phases`, `--deaths`, `--stars`, `--constellations`, `postmortem.py`; a scratch pass counting the raid under the
explosion line each second from wave 3's rise to the leftover's death.

**Deaths.** 353; 225 after Berserk in 13 pulls (7 wipes). Before Berserk: star explosions 54, Barrage 28, on tank
16, loose 12, Smash 5, DoT 4, Dark Matter 4. uld18 broke in Big Bang 2's cast (18) and after it (14). Among
explosions by star label: under in a cast 19, `chewed` after a hit 13 (uld18 10), `deadline` 10, `leftover` 9,
`open` 4 kills with nobody under the line, 0 dead.

**Stop rules.** Not polished: kills A 8, B 7, C 7 of 10. Berserk, under-star cast and after-hit explosions and
drained-raid kills stuck (State). The pick below is r41's own new kill, first picked now.

**Verdict on round 41 (Q14 (b)): held** (w83's 67 pulls before):

| | leftovers dead in BB2's last 14 s | their dead | BB2 pair stars made | no hole in 43 yd | BB2 cast + after dead | kills |
|---|---|---|---|---|---|---|
| A | 0 of 9 | 0 | 2 of 5 | 1 of 10 | 14 | 8/10 |
| B | 1 of 10 | 1 | 2 of 6 | 1 of 10 | 9 | 7/10 |
| C | 0 of 10 | 0 | 2 of 2 | 0 of 10 | 43 (uld18 32) | 7/10 |
| w83 | 43 of 70 | 31 | 14 of 39 | 11 of 66 | 207 | 40/67 |

The early leftovers (27 of 29, at cast − 32.6 .. − 38.1) killed 9 by their explosion and 3 more by Barrage within
5 s (w83's 27 early ones 8): the target moved, the explosion stayed.

**Picked: the leftover's own explosion** (12 dead in 9 pulls, 5 of the 7 Berserk wipes; each a damage dealer
~8-10 s of the margin). **Root cause: a bug.** `WaveLeftover` stars join the due list (`AlgalonStars.cpp:568` on
d4ef8aa94) and are held only by `recovery` and `smashrecovery`, never by raid health (`:592-597`): the window
opens at wave 3's rise, 3.6 s after the cast − 47.6 meteor put 12-19 under the line. The count falls ~1 a second
as healers work, and the star went off with 1-9 still under (uld22 9, 1 dead; uld27 4, 2 dead: Ulecah at 80%
(18.4 k) unhealed 16.5 s and Ulecaw at 54% after two Barrages 2.2 s before). Yet the kill has slack: its slow
finish clears the cast − 26 meteor blackout until ~cast − 40.

**Change** (`AlgalonStars.cpp`, `AlgalonCommon.h`). `LeftoverCanWait`: a leftover with anyone under the line is
held `raidhp` while its finish band shifted by `ULDUAR_ALGALON_STAR_LEFTOVER_HOLD_MS` (2 s) still collides with
nothing (`StarCollision`), so it goes when the raid is above the line or at the last slot before the cast − 22
meteor's blackout (~cast − 30 instead of − 35). Once the team is on it nothing changes. 10 and 25 alike, no player
branch. Reader: `--pairhole`'s leftover line counts deaths of other causes in the 5 s after (`after` in
`leftover_rows`, `LEFTOVER_AFTER_MS`; test `PairHole`). Docs: `docs/raids/ulduar/algalon.md` (Pair star, due
rule). No shared code.

**Next window should show** (`--pairhole`): leftovers waiting `raidhp` a few seconds and dying nearer cast − 30,
with fewer under the line (now 1-9, median 2) and well under 12 dead (9 + 3) across 30 pulls; leftovers still
dead before cast − 14 and pair stars and the 43 yd count no worse. Watch the cast − 22 meteor landing 8 s after
the explosion on bots it left low, and Big Bang 2's `late` releases.

**Q15 (plan change): top the raid up before a paced explosion.** Paced explosions outside a cast with anyone under
the line killed 27 in this window (`deadline` 10, `leftover` 9, chewed 6, `urgent` and `pair` 2) plus Barrage on
those they left low; the 4 kills with nobody under killed none. The raid sits under the line much of P1 (uld13's star
window read `raidhp` 47% of the time): a clothie at 80-93% is under a 21.5 k hit, and healers leave such bots
alone. Q13 made healers heal healers under the line first from 6 s before a forecast star death outside a Big
Bang hide (healer explosion deaths 74 → 24). Options: (a) extend Q13 to everyone: in those 6 s the healers not on
the tanks heal whoever is under the line, healers first, then lowest health, 10 and 25; (b) leave it. Recommended
(a): it targets exactly the bots each explosion kills, costs no star time, and r42's hold gives it a few more
seconds on the leftover.

**Not picked.** Barrage (no bug; kite hole supply), swap tank melee bursts, Berserk and the stuck star families.
