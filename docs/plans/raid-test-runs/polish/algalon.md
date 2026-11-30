# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--topoff`, `--raidheal`, `--afterhit`, `--rebirth`, `--smash`, `--defensives`, `--phasing`,
`--berserk`), tests in `tools/botobs/tests/test_algalon.py`.
`--verdict` takes ~90 s a pull, `--stars` ~30 s, `--bigbang`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run
them per pull in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the
swap tank deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers
under the line with the healer-first window's lead, the windows and healing on healers inside and outside them,
healer explosion deaths by what sent the star off and the first healer death's cause; `--topoff` the raid under the
line at a window's open and at the hit by star, and what the raid healers healed in the windows; `--pairhole` each
cast's pair stars, one alive at its cast with the star windows it waited through, and Big Bang 2's leftovers with
the deaths of other causes in the 5 s after each; `--defensives` the FAILED personal node stretches with the potion
drunk before; `--phasing` the hiders Big Bang's 64445 strip missed; `--berserk` (2 s) what was short of the yield
after Berserk and the paladins who could have shielded; `--raidheal` P1's healing by spell, the judgements and the
raid's health before each cast; `--afterhit` the explosions just after a hit, their cover and presses; `--rebirth` how
long a corpse waited for each druid. Swap tank deaths a minute by healers alive mix fight time (late P1 is deadlier):
compare them per P1 stretch. Rounds 1-44: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry four healers.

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

**Compositions, windows 91 (r43) and 92 (r43 + r44), 126 pulls.** Kills A 30, B 28, C 22 of 42; w92 (4680e14ab) A 13,
B 15, C 11 of 22, clean 9, 14, 8. Wipes broken before Berserk A 5, B 4, C 12; deaths before it a pull A 8.1, B 5.5, C
12.2 (star explosions 2.7, 2.0, 5.0). C has no holy paladin (no Judgement of Light), B one non-tank druid (r45).

**Open failures, ranked (w91-92, 46 wipes, 1816 dead: 734 after Berserk; before it star explosions 408, loose 222,
Barrage 166, on tank 151, Smash 55, Big Bang 28, DoT 28, Dark Matter 18, other 6).**

1. Big Bang 2's cast and the 12 s after: 3+ dead in 23 of 126 pulls (A 5, B 6, C 12), 20 of them wipes: under-stars
   above their band (w90-92 24 of 185 pulls at Big Bang 2). Stuck (r20, r26), Q9 spent: Q17. The damage side is r45's.
2. Berserk: 25 wipes (A 7, B 10, C 8); 7 within 2.1% of the yield. Stuck (r17, r21, r22): Q16.
3. Paced kills on a raid under the line: chewed 102, `deadline` 69, drained 67, `pair` 17 dead. Stuck (Q8, Q15 spent).
4. Barrage (166). No bug found (r40).
5. Swap tank deaths (151), mostly melee bursts.
6. Under-stars `early`: 64 releases, 52 dead (C 37), two members' hits crossing the line at once or off-team splash.
7. Big Bang 2's pair hole: 28 of 61 pair stars made it; 17 of 125 casts lacked a hole within 43 yd.
8. Raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).

Leads, not picked:

- Paced kills dropped and reopened: 117 in w91-92's Big Bang 2 approaches, ~60 of 0.5 s or less in 8 pulls (the no-clear
  fallback opens a `deadline` the keep test drops next tick); few dead.
- A star wandering under 7 yd of a hunter finisher stops its shots (w91 uld6, 3.8 s).
- Battle-rezzed bots lack raid buffs. Raid healer mana at P1 + 240 s: holy priests 3%, resto shamans 24% (w88).
- Big Bang 2 is overbooked: leftover, pair star and two under-stars need ~60 s of the five's 44; a warlock without
  DoTs does half a hunter's damage on stars.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older: history r27-33, r38, r40, r44.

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
- r42: a `leftover` waits `raidhp` while a start 2 s later still finishes clear — held (dead each 0.45 → 0.29, w91-92
  0.5: noise).
- r43: Q15 (a) (`algalon.healerheal` `raid`) — partly held (chosen kills' dead each 0.43 → 0.27).
- r44: an opened `leftover` is never dropped for a meteor — held (opened twice 6 of 57 → 1 of 65).
- r45: Judgement of Light, no early hide for a star above its band, cover and presses in the void, Fire Nova held, the
  last one out soaks, the rebirth walk — not yet judged.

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

**Open questions:** Q16 (round 44, history), Q17 (round 45).

## Round 45 (2026-11-30, windows 91 (59007f607, r43) and 92 (4680e14ab, r43 + r44); asks Q17)

**Data.** The four reports' 126 pulls (60 and 66) against window 90 (59): per pull the reader's deaths, stars,
`--topoff`, `--pairhole`, `--handoffs`, `--berserk`, explosions and covers, hide leads, star team and finishers by
member, healing by spell, judgements, Rebirths, dropped kills; timelines of six late finishes and the Ascend wipe.

**Stop rules.** Not polished: kills A 30, B 28, C 22 of 42 (w92 13, 15, 11 of 22). The stuck families stand; this
round changes what an after-hit star does to the raid, never when it dies.

**Verdict on round 43 (`--topoff`, w90 → w91-92): partly held.** Kills the bots chose (`deadline`, `urgent`, `pair`,
`open`): under the line 5.0 → 2.7 at the hit became 4.6 → 2.1, dead each 0.43 → 0.27 (A 0.47 → 0.31, B 0.26 → 0.21,
C 0.58 → 0.29). Healing under the line in the windows 4.1 → 4.3 k/s (aim well over 4.4), picks `raid` 30% (aim 40%).
Chewed (0.96 → 1.17 each) and drained (1.7 → 3.9) untouched. Not separable: how much of the fall is the lower open.

**Verdict on round 44 (leftovers, w91 → w92): held.** Opened more than once 6 of 57 → 1 of 65 (handler 8.7 yd off),
none dropped for a meteor; inside the last 14 s 5 → 6, mostly second leftovers. Dead each 0.54 → 0.46 (w90
0.29; A 0.60, B 0.18, C 0.61): noise between builds, its part can't be told.

**What separates them.** P1 is as fast in all three (299-304 s), star team and finisher speeds match (five +3.4 to
+3.5 %/s), explosions on 10+ are covered more in C (65%) than A (48%) or B (42%): no Aura Mastery isn't it.
- **C has no holy paladin, so no Judgement of Light.** Its three paladins all judge Wisdom (`--raidheal`); with one,
  Light heals 1.34-1.41 k/s on the raid (11%) and 0.4 k/s on the pair. C's raid reaches Big Bang 2's cast at 20.6 k a
  bot (A 21.7, B 22.4) with 9.4 under the line (7.8, 6.4), 18.6 k 25 s before it (20.2, 20.0).
- So the same event kills more: 3+ dead from Big Bang 2's cast to 12 s past it in 12 of 42 pulls (10 wipes; A 5 and 4,
  B 6 and 6). An above-band star is about as common (w90-92 A 8, B 5, C 11 pulls), but the raid stood at 12.5 k at the
  strip (A 16.8, B 18.9) and it killed 9.6 a time (3.6, 4.5).
- **B has one druid to battle rez** (balance), parked on a slot 38 yd from the corpse: it cast Rebirth in 21 of 43
  pulls with a death (A 1.76 a pull from three, C 1.56), else the corpse lay 95 s, 27 s in reach. One or two deaths cost
  B 113 dealer-seconds (A 23, C 3): at 3-4 deaths P1 takes 311 s against 300 and 297, kills 4 of 9 against 12 of 12 and
  13 of 16. 10 of its 14 wipes are Berserk's.

**Picked: an explosion in the seconds after a hit on a drained raid** (6 of C's 12 wipes broken before Berserk, 2 of
A's 5, 3 of B's 4). Bugs, each on its own:
1. C's missing Light (above).
2. `CastStarDeathMs` counted an under-star above its band, which can't die in the cast, so every margin grew 3 s: hiders
   in 5.0 s before the hit (2.0 with no star), 20 of 546 casts, w90-92.
3. Cover and personals read only the unphased: all 8 stars at hit + 1.1..1.6 s landed uncovered (65 dead, 7 with a
   cover ready, 13 of the dead a button), the 6 later ones covered.
4. Fire Nova's own spell reads positive, so `AlgalonSplashHoldMultiplier` never held it: 2.3 hits a pull on stars.
5. C uld27 (`603_294`): an under-star killed the soaker 2.6 s into Big Bang 3's cast with both swap tanks in:
   `KeepBigBangSoaker` had nobody else, Ascend on 21 alive at 24%.
Independent: B's Rebirth.

**Change.** `AlgalonBuffs.cpp` `ElectLightJudge` (`algalon.lightjudge`, node, `Block` on Wisdom; none with a bot holy
paladin or another's Light); `AlgalonUnder.cpp` `CastStarDeathMs`, `UnderHideExtraMs`; `AlgalonExplosions.cpp`
`DiesAfterStrip`, `StarCatches`, `CatchingStar`; `AlgalonMultipliers.cpp` (named splash before the positive test);
`AlgalonBigBang.cpp` `LastOneOut`; `AlgalonPositions.cpp` `RebirthSpot` (`algalon.spot=rebirth`). 10 and 25 alike; a
human's Light or soak counts, nothing else reads players. Reader: `--raidheal`, `--afterhit`, `--rebirth` (test
`RaidHealing`), `thin_covers` counts the void. No shared code.

**Next window should show.** `--raidheal`, C: a judge all P1, Light ~1.3 k/s, at Big Bang 2's cast 21.5 k and about 7
under. `--afterhit`: stars at + 1.0-1.6 s covered, presses before them, dead under 4 each (8.1); hiders in 2-3 s where
no star died in the cast. `--rebirth`, B: cast in 80% of pulls with a death, waits under 30 s; B's P1 at 3-4 deaths near
300 s. Fire Nova hits on stars 0; no Ascend before Berserk. Watch: rebirth walks dying to meteors, C's healer mana,
strays at casts with no star dying in them.

**Q17 (waives the stuck rule on Big Bang 2's under-stars once more).** At Big Bang 2 the star team leaves one or two
stars to die inside the cast, while the raid hides. In 17 of 185 pulls (w90-92) the last one was 0.1-9.5% of its health
too high as the cast began and blew up 1-4 s after everyone was back: 13 of those pulls wiped (A 3, B 4, C 6), 96 dead.
One or two ranged finish it, picked by the size of their hits; in 9 of the 17 one of them stood out of range, in 15
another star team member in range stood idle. May more of them help?
- (a) In the cast's last 15 s the finish takes as many star team members as its rest needs (about 1% a second each),
  those in range first. Bigger hits come in, so a star may now and then go a second early.
- (b) (a), and the soaking priest keeps shooting it for the cast's first 3 s (in range and little enough over in 5 of
  the 17).
- (c) No.

Recommended (a).

**Not picked.** The window flaps (lead), Barrage, melee bursts.
