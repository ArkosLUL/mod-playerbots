# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--topoff`, `--smash`, `--defensives`, `--phasing`, `--berserk`), tests in `tools/botobs/tests/test_algalon.py`.
`--verdict` takes ~90 s a pull, `--stars` ~30 s, `--bigbang`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run
them per pull in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the
swap tank deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers
under the line with the healer-first window's lead, the windows and healing on healers inside and outside them,
healer explosion deaths by what sent the star off and the first healer death's cause; `--topoff` the raid under the
line at a window's open and at the hit by star, and what the raid healers healed in the windows; `--pairhole` each
cast's pair stars, one alive at its cast with the star windows it waited through, and Big Bang 2's leftovers with
the deaths of other causes in the 5 s after each; `--defensives` the FAILED personal node stretches with the potion
drunk before; `--phasing` the hiders Big Bang's 64445 strip missed; `--berserk` (2 s) what was short of the yield
after Berserk and the paladins who could have shielded. Swap tank deaths a minute by healers alive mix
fight time (late P1 is deadlier): compare them per P1 stretch. Rounds 1-43: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters (designs per the brief, w53b) carry all professions at 450 (w34) and four
healers.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under
the ~15 k DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
alone near it), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's five, and a second one on
Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at a time, 8 s apart, clear
of meteors, casts and their aftermaths. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars
with most left `late` to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An
under-star above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their
hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro
Boosts (3 min) used at Big Bang 1 miss Big Bang 2. The handler (the third tank) kites constellations into spare
holes. A constellation flies straight at its victim, eating the first hole it crosses; each awake one Barrages a random
raid member every 5 s (6-9 k), a wave's three in sync. The swap pair needs a hole within ~43 yd of the tank
slot (the pair star, Q7). Big Bang 2's approach is the crowded one: a meteor at cast − 47.6 (12-19 under the line
after it), wave 3 at − 44, the meteor at − 22, wave 2's star (killed as `leftover` from wave 3's rise since r41),
the pair star and two or three under-stars. He resets (Ascend) once nobody unphased is left. A paced explosion
(65108: shadow, 20.5-21.5 k before resists) lands 10-18 k on everyone unphased (16% less covered), leaving full bots
at 25-40%. A pull potion bars every other one for the fight.

**What kills a raid.** P2 takes 51-55 s with the raid whole, so P1 must end by ~305 s; at full strength it runs
287-299 s; each damage dealer dead in its first half costs ~8-10 s, each Big Bang ~10 s of the raid's damage. From
Berserk on the raid still takes 3-4% off him: 6% at P1 + 360 is the coin flip. A P1 break starts in Big Bang 2
(P1 + 178-200) or with a healer dying, then swap tanks, Barrage and paced explosions.

**Compositions on fea718ac9 (w90, r42, 59 pulls).** Kills A 13 of 20, B 11 of 19, C 10 of 20; clean 9, 7, 8. Wipes:
9 before Berserk (A 2, B 2, C 5). Deaths before it a pull A 7.8, B 6.5, C 13.8 (star explosions 3.0, 1.8, 5.1; C has
no Aura Mastery). w91 runs r43.

**Open failures, ranked (w90, 25 wipes, 976 dead: 419 after Berserk; before it star explosions 195, loose 119, on
tank 95, Barrage 73, Smash 29, DoT 20, Big Bang 12, Dark Matter 8, other 6).**

1. Big Bang 2's cast and the 12 s after: 3+ dead in 12 of 59 pulls (w88 4 of 30), 10 of them wipes (A 4, C 6):
   under-stars off in the cast (29 dead) or after the hit (32; 7 stars 0.2-4.5% above band). Stuck (r20, r26), Q9 spent.
2. Berserk: 16 of 25 wipes; 7 within 2% of the yield, 0.4-6.5 s of the raid's damage (w88 3 of 8, w83 3 of 27). Stuck
   (r17, r21, r22): Q16.
3. Paced kills on a raid under the line: `deadline` 54, chewed 45, drained 11, `pair` 9 dead, most P1 + 199-270 (Big
   Bang 2's `late` star, wave 4). Stuck (Q8 spent); Q15 (r43) is on it.
4. Barrage (73): 950-1500 awake constellation-seconds a pull. No bug found (r40).
5. Swap tank deaths (95), mostly melee bursts with tank healers in range.
6. Big Bang 2's pair hole: 17 of 27 pair stars made it (w88 6 of 12); 7 of 59 casts lacked a hole within 43 yd.
7. Explosion deaths around a personal pick: r34 (casts), r36 (potion lockout).
8. Raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold); Black Hole DoT in Big Bang 2's cast.

Leads, not picked:

- Battle-rezzed bots lack raid buffs and die again at once.
- Raid healer mana at P1 + 240 s: holy priests 3%, resto shamans 24% (w88).
- Big Bang 2 is overbooked: its leftover, pair star and two under-stars need ~60 s of the five's 44 (+3.3 %/s beyond
  the drain; three run +1.6; a team bot casts 56% of its star time, moves 32%).
- The soaker idles ~3 s at a cast's start: one Mind Blast (~2.9%) brings 5 of the 7 above-band stars under.
- Paced kills dropped within 1 s of opening: 72 in w90 (two due stars swapped each tick, a tank at the 9 yd edge, the
  2 s start re-added each tick), each breaking the bulk.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older: history r27-33, r38, r40.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill within 16 s of a hit with anyone under the line (`recovery`) — held.
- r3: a kill carried across the hit drops while the raid is drained — held, rare.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: Q4 (a)'s two holes kept out of the kite — held.
- r6: no meteor wait for a star dying in the cast; a released one draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under (`smashrecovery`); tank druids in bear — held.
- r8: the ranged team holds 12-28 yd off its star (`starhold`) — held.
- r9: casts on a left under-star are cut; the target guard judges the spell's target — held.
- r10: Revenge and pets' area and chain autocasts held near stars — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line, the team moving on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held unphased in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent`, the handler's taunt lines clear raid holes and its star — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone — held.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — held, partly.
- r22: melee take `nearhole` only at their walk there + 3 s before the cast — held, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside 8 yd off a dying star — held.
- r26: `late` releases take the stars with most left, the finish star kept first — held.
- r27: Big Bang n's plan starts on cycle n − 1's mean bulk span speed (`algalon.bulkspeed`) — held; overshoots.
- r28: Q9's second finisher (`algalon.cofinisher`) — held (above band 40% → 19%), no death gain.
- r29: with a star under, chased bots hide last (walk + 2 s before its death); reachable kite holes only — held.
- r30: Q10's own hole per chased bot (`algalon.ownhole`) — held (sharing 19 → 10), no death gain.
- r31: a hole two chased bots share goes to neither until one takes another — held (`noshelter` 9 → 0).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first — held (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact — held (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held.
- r35: Q11's 2 tank healers at 3 alive — held at 3 alive, not after the first healer death: Q12.
- r36: no healing potion pick once the bot drank any potion this fight — held (failed presses 118 → 27).
- r37: class Hand of Protection held around Big Bang — held (missed strips 46 in 70 → 0 in 66).
- r39: Q13 (`algalon.healerfirst`; off swap tank taunts in the window) — held (healer explosion deaths 74 → 24).
- r41: Q14 (b) (`leftover`: due like the pair star, never `drainwait`) — held (dead in the last 14 s 43 of 70 → 1 of
  30).
- r42: a `leftover` waits `raidhp` while a start 2 s later still finishes clear — held (dead each 0.45 → 0.29), 3 of
  59 lost at the last slot (r44).
- r43: Q15 (a) (`algalon.healerheal` `raid`) — not yet judged (w91).
- r44: an opened `leftover` is never dropped for a meteor — not yet judged.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow, a damage dealer off him.
- DoTs on stars: ticked past the team, 6 of 7 under-stars `early`.
- Opening the second wave-3 leftover inside the gap: lands 8-11 s after the first, worse (r8).
- Lengthening the meteor blackout: moves every due and serial deadline (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off at what the finisher alone does by cast − 3 s (r17): 2 wipes (w50), backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- Dropping every hide walk on a role change (r33, not built): phased eight waiting melee early.

**User answers in force:**

- Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths; stuck rule stands.
- Q2 (r1): no 5th healer at 25.
- Q4 (a) (r4): two holes out of the kite from 60 s before each Big Bang.
- Q4 (b) (2026-11-24): in the 30 s before each Big Bang the swap tank not holding him taunts constellations off
  healers (r11).
- Q5 (2026-11-24): tank druids in bear in every boss fight: keep as is; no shared change.
- Q6 (2026-11-25): 25-man only, two more ranged on the star team from wave 3's spawn to Big Bang 2's cast (r15).
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite (r23).
- Q8 (2026-11-26): the stuck rule on drained-raid star kills waived once; spent on r23.
- Q9 (2026-11-28): the stuck rule on Big Bang 2's after-hit under-stars waived once for a second finisher; spent r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be in it
  1.5 s before the hit, else waits last at the raid's hole (r30, r31).
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1; 10-man
  unchanged (r35).
- Q12 (unanswered): Q11 kept, as recommended.
- Q13 (2026-11-29, yes; built r39): in phase 1, from 6 s before a forecast star death outside a Big Bang hide,
  healers heal a healer under the explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank
  under the critical line, and the off swap tank taunts constellations off healers then too; 10 and 25.
- Q14 (b) (2026-11-29, yes; built r41): the star team kills wave 2's star when wave 3 rises, so the pair star kill
  fits at cast -11..-3.
- Q15 (a) (2026-11-30, yes; built r43): in the 6 s before a paced star explosion outside a Big Bang hide, healers
  not on the tanks heal anyone under the explosion line, healers first, then lowest health; 10 and 25.

**Open questions:** Q16 (round 44).

## Round 44 (2026-11-30, window 90: build fea718ac9 (r42); asks Q16)

**Data.** `window90-algalon-25n-job3.md` and `-job9.md` (59 of 60 valid, two pulls a pool but uld11) against window 88
(30, r41) and window 83 (67): per pull the reader's deaths, segments, star rows, `--pairhole`, `--stars`,
`--handoffs`, `--topoff`; raw focus and window rows for opened and dropped kills, snapshots for star team time and
his health; `--berserk` (new) on all 156.

**Stop rules.** Not polished: kills A 13 of 20, B 11 of 19, C 10 of 20. Big Bang 2's under-stars, Berserk and
drained-raid kills stuck (State).

**Is the drop round 42's?** Mostly noise. 22 of 30 (w88) against 34 of 59 is p 0.17 (A 0.68, B 0.69, C 0.44), the two
jobs 18 of 30 and 16 of 29, and w83, before r41, had 40 of 67 (p 0.86): w90 sits on w83, w88 was the high draw. Wipes
before Berserk 1 of 30, 9 of 59, w83 12 of 67 (w88 against w83 p 0.06). No other cause: by commit time the builds
share DC, core and rosters, only r42 changed Algalon's code, load p95 324 ms. Big Bang 2's plan is the same (2.4
under-stars a pull, `late` 0.43 and 0.45, in band 1.8 and 1.5, the five's bulk +3.5 and +3.25 %/s). r42's own cost is
the 3 slipped pulls below, 3 of the ~9 kills between w88's rate and w90's; they can't explain the rest.

**Verdict on round 42, by its mechanic (leftovers):**

| | w88 | w90 | w90 A | B | C |
|---|---|---|---|---|---|
| leftovers | 29 | 59 | 19 | 19 | 21 |
| dead to it + within 5 s | 10 + 3 | 13 + 4 | 5 + 1 | 3 + 1 | 5 + 2 |
| lead on the cast, median | 36.0 s | 31.0 s | 31.0 | 32.0 | 30.5 |
| dead inside the last 14 s | 1 | 6 | 2 | 0 | 4 |
| opened and dropped | 1 | 7 | 0 | 1 | 6 |

Held in A and B, flat in C (0.30 to 0.33 each). Without the late and second ones, 52 leftovers killed ~5. Under the line at the
hit 2.6 to 2.4: the wait bought 5 s, not a raid above it.

**Picked: the leftover lost at its last slot** (r42's bug). uld15 (`603_243`, `603_126`) and uld21 (`603_268`), all
C, all wipes. With the handler 7-10 yd from the star (the 9 yd rule shuts the kill) the wait ran to the last slot,
opened at 2:52.6-2:52.9 at 26-30%, 7.6 s before the cast − 22 meteor's blackout, and was dropped 0.5 s later: the
forecast finish (`FinishBand`, a fixed 2 s start, then 5.5 %/s) slides a second a second until the team's hits are
measured, so it reached the blackout, and the drain death at cast − 3 read clear (`StarWindow`, the keep test).
Real kills took a median 5.6 s from opening, 2-3 s under that forecast. Left, the stars went off at cast − 12.8, − 8.9
and − 3.7, in the approach r41 had cleared: `603_243` lost 4 to an `early` star beside it and 9 after the hit.

**Change** (`AlgalonStars.cpp:542`). The kill under way is kept when its star is a `WaveLeftover` and its finish
collides with nothing but a meteor. Not backed out: with the slip gone r42 is the cheaper half (~0.1 dead a
leftover against 0.45). 10 and 25 alike, no player branch, r43's code untouched. Reader: `--pairhole` counts how
often the team went on a leftover (`opened`); `--berserk` (`berserk_row`; tests `PairHole`, `Berserk`). Docs:
`docs/raids/ulduar/algalon.md` (Pair star, due rule, Berserk, reader list). No shared code.

**Next window should show** (`--pairhole`): no leftover opened more than once with its death inside cast − 14 (w90 3
of 59; a second leftover of the same wave still can), dead within 5 s well under 0.29 a leftover, C like A. Watch one
kept landing 0-4 s before or up to 5 s after the meteor (it was dropped before). r43's `--topoff` aims stand, w91
is their first.

**Q16 (plan change; waives the stuck rule on Berserk).** 7 of this window's 25 wipes stopped 0.1-1.8% short of the
yield (w88 3 of 8, w83 3 of 27): 0.4-6.5 s of the raid's damage, while after Big Bang 4 he kills one raid member every
0.5-1.2 s. A player holds him with Divine Shield plus a taunt: a taunting player is never suppressed
(`ThreatManager.cpp:123`), shield or not, so he swings at an immune paladin. Four taunts last 3 + 1.95 + 1.27 +
0.82 = 7 s (his template obeys taunt diminishing returns). Each of those 13 wipes had 1-3 paladins up with Divine
Shield ready and no Forbearance. May the bots do it?
- (a) Yes: from Big Bang 4's end (Berserk itself with no cast running) the ready paladins take turns, shield then
  Hand of Reckoning or Righteous Defense; the tanks' taunts are held 15 s before; Divine Shield is kept for it all
  fight (the explosion node pressed it in 22 of 296 paladin-pulls). 10 and 25, a player paladin is left alone.
- (b) The same, but the explosion node keeps Divine Shield and whoever used it doesn't hold.
- (c) No: phase 1 deaths only.

Recommended (a): it would likely have turned 7 of w90's wipes (A 2, B 3, C 2; 34 to 41 of 59), 3 of w88's (22 to 25 of 30).

**Not picked.** Big Bang 2's cascade (failure 1, stuck), the star team's output and the flaps (leads), Barrage.
