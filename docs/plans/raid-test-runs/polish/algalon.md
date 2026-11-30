# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--caughtout`, `--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--tankheal`,
`--healerblast`, `--topoff`, `--raidheal`, `--afterhit`, `--rebirth`, `--smash`, `--defensives`, `--phasing`,
`--berserk`), tests in `tools/botobs/tests/test_algalon.py`.
`--verdict` takes ~90 s a pull, `--stars` ~30 s, `--bigbang`, `--smash` and `--collateral` ~15 s, the rest ~2 s: run
them per pull in parallel. `--tankheal` lists phase 1's tank healer slot stretches, the first healer death with the swap
tank deaths after it, and phase 1 split by healers alive; `--healerblast` the phase 1 explosions on healers under the
line with the healer-first window's lead, the windows and healing on healers inside and outside them, healer explosion
deaths by what sent the star off and the first healer death's cause; `--topoff` the raid under the line at a window's
open and at the hit by star, and what the raid healers healed in the windows; `--pairhole` each cast's pair stars, one
alive at its cast with the star windows it waited through, and Big Bang 2's leftovers with the deaths of other causes in
the 5 s after each; `--defensives` the FAILED personal node stretches with the potion drunk before; `--phasing` the
hiders Big Bang's 64445 strip missed; `--berserk` (2 s) what was short of the yield after Berserk, the paladins who
could hold him with what locks the others' shield, and each hold; `--raidheal` P1's healing by spell, the judgements and
the raid's health before each cast; `--afterhit` the explosions just after a hit, their cover and presses; `--rebirth`
how long a corpse waited for each druid. Swap tank deaths a minute by healers alive mix fight time (late P1 is
deadlier): compare them per P1 stretch. Rounds 1-45: `history/algalon.md`.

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
2. Berserk: 25 wipes (A 7, B 10, C 8); 7 within 2.1% of the yield. Stuck (r17, r21, r22), Q16 (a) built r46.
3. Paced kills on a raid under the line: chewed 102, `deadline` 69, drained 67, `pair` 17 dead. Stuck (Q8, Q15 spent).
4. Barrage (166). No bug found (r40).
5. Swap tank deaths (151), mostly melee bursts.
6. Under-stars `early`: 64 releases, 52 dead (C 37), two members' hits crossing the line at once or off-team splash.
7. Big Bang 2's pair hole: 28 of 61 pair stars made it; 17 of 125 casts lacked a hole within 43 yd.
8. Raid holes eaten by a constellation with Big Bang due (r23, r32 aims hold).

Leads, not picked:

- Paced kills dropped and reopened: 117 in w91-92's Big Bang 2 approaches, ~60 of 0.5 s or less in 8 pulls (the no-clear
  fallback opens a `deadline` the keep test drops next tick), few dead.
- A star under 7 yd of a hunter finisher stops its shots.
- Battle-rezzed bots lack raid buffs. Holy priests have 3% mana at P1 + 240 s (w88).
- Big Bang 2 is overbooked: leftover, pair star and two under-stars need ~60 s of the five's 44.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older: r27-33, r38, r40, r44.

**Fixes in place** (round: fix — verdict):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops — held.
- r2: no due kill within 16 s of a hit with anyone under (`recovery`) — held.
- r3: a kill carried across the hit drops on a drained raid — held, rare.
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole — held.
- r5: Q4 (a)'s two holes kept out of the kite — held.
- r6: no meteor wait for a star dying in the cast; a released one draining into it stretches the hide — held.
- r7: no kill 5-10 s after an impact with anyone under (`smashrecovery`) — held.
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
- r30, r31: Q10's own hole per chased bot (`algalon.ownhole`), a shared one to neither — held, no death gain.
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
- r46: Q16 (a) (`algalon.berserkhold`) — not yet judged.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow.
- DoTs on stars: 6 of 7 under-stars `early`.
- The second wave-3 leftover inside the gap: lands 8-11 s after the first (r8).
- A longer meteor blackout (r3, r9).
- Hiding before the cast for a star dying in its first seconds: the tanks hold him until the cast (r10).
- Capping the hand-off at what the finisher alone does by cast − 3 s (r17): 2 wipes (w50), backed out r18.
- Opening the under window later than hit − 4 (r20, not built): the stars die no later; it only narrows the band.
- A Divine Shield hold in his reach at the Phase Punch 3 s after he moves: it pierces (r46, not built).
- Dropping every hide walk on a role change (r33, not built): eight melee phased early.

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
  unchanged (r35); Q12 unanswered, kept.
- Q13 (2026-11-29, yes; built r39): in phase 1, from 6 s before a forecast star death outside a Big Bang hide,
  healers heal a healer under the explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank
  under the critical line, and the off swap tank taunts constellations off healers then too; 10 and 25.
- Q14 (b) (2026-11-29, yes; built r41): the star team kills wave 2's star when wave 3 rises, so the pair star kill
  fits at cast -11..-3.
- Q15 (a) (2026-11-30, yes; built r43): in the 6 s before a paced star explosion outside a Big Bang hide, healers
  not on the tanks heal anyone under the explosion line, healers first, then lowest health; 10 and 25.
- Q16 (a) (2026-11-30, yes; built r46): from Big Bang 4's end (Berserk with no cast running) the ready bot paladins take
  turns, Divine Shield then a taunt; the tanks' taunts held 15 s before, the shield kept all fight; 10 and 25.

**Open questions:** Q17 (round 45, history).

## Round 46 (2026-11-30, baseline window 92 (4680e14ab, r43 + r44); builds Q16 (a))

**Data.** `window92-algalon-25n-job2.md` and `-job6.md` (66 pulls): `--berserk` on all; raw taunts, swings, Phase
Punches, phases, Divine Shields, Forbearance and Avenging Wrath on the 37 pulls of windows 91 and 92 that saw him move
after Big Bang 4. Round 45 isn't pulled: not judged, not changed. Q17 waits.

**Stop rules.** Not polished (kills A 13, B 15, C 11 of 22). Berserk's stuck rule is waived by Q16's answer.

**Baseline.** 27 wipes in window 92: 12 over before he moved after Berserk, 15 after. 4 of the 15 ended within 2.0% of
the yield: uld3 C 1.35 and uld25 A 2.00 with one paladin able to shield each (a ret), uld21 C 0.52 (its last paladin, a
tank, had Lay on Hands on itself 1.5 s after Berserk: Forbearance) and uld13 A 0.42 (all three dead). Round 44's count
of ready paladins was too high: `--berserk` missed Avenging Wrath's marker (61987), which bars Divine Shield 30 s. In
the 37 pulls 12 paladins had pressed it too late, 8 a Divine Protection or self Lay on Hands after Berserk, 8 had spent
the shield in the fight. So the hold is worth 2-3 of window 92's wipes, not 13: 7 s at the 0.26-0.30 %/s these raids
still do is 2.0%, one paladin's Hand of Reckoning and Righteous Defense (5 s) 1.4%.

**What the traces and the core say.**
- His first swing as he moves again goes at the victim he had at the cast (no `UpdateVictim` in `PHASE_BIG_BANG`), so a
  shielded paladin who is that victim goes first and saves it.
- Everyone is unphased 1.0-1.2 s after the hit; a shield fits in the 1.8 s left, the global included.
- **Phase Punch pierces Divine Shield** (64412 `NO_IMMUNITIES`): 52-96 k under Berserk, due 15.5 s after the last, which
  was 2.9-3.5 s after he moved in the 20 of 37 pulls it landed; with its victim out of his reach it is spent. A taunt
  0.25 s early ends before it; the second paladin is one he is still running to, else it waits the punch out.
- Diminishing returns reset 15 s after the last taunt *ends* (3 s long), so "15 s before" is 18 s here. Windows 91-92:
  6 tank taunts in those seconds before Berserk, 56 from Berserk to the cast, 78 from 2.5 s before he moved to 5 s after.

**Change.** New `Jobs/AlgalonBerserk.{h,cpp}`: `BerserkTurn` (whose turn, each paladin asks; `algalon.berserkhold`),
node `algalon berserk hold` (`ACTION_EMERGENCY + 10`: shield 2.25 s before he is free, stand by, taunt 0.25 s before),
`TrackBerserk` in the tick (Berserk, the last Phase Punch, taunts held, the holder's casts broken, the human call).
`AlgalonTakeBossAction` and the human tank call hold taunts; `Block`s on Divine Shield all fight, Avenging Wrath from 30
s before, Divine Protection and self Lay on Hands from Berserk (the tank cutter too; earlier they still save a paladin
at critical health: 3 in the 37 pulls pressed one under 2 min before); `AlgalonExplosions.cpp` and the cooldown reserve
lose Divine Shield. 10 and 25, any phase; a human paladin is called once when no bot's turn is left, nothing else reads
players. Reader: `--berserk` gets each hold (who, when, the ms granted, how long on it, when in its reach, Quantum
Strikes, Phase Punch, deaths in it and to the next) and what locks each other paladin; two verdicts; a Divine Shield
reads `held` at an explosion death (tests `Berserk`). Docs: `algalon.md` (Berserk, cooldowns, node order, trace). No
shared code.

**Next window should show** (`--berserk`). In every pull where he moves again with a paladin able: a hold within 0.3 s
of it, the first on it 2.7-3.0 s with nobody else dead in it, 5 s held with one paladin, 6.5-7 s with two or more (w92
0), at most one killed by Phase Punch and none at the second hold; no tank taunt in the 18 s before. Avenging Wrath, or
Divine Protection or Lay on Hands pressed after Berserk, as a lock on none (12 and 8 in the 37 pulls); Divine Shield
spent before on none (8). Wipes within 2.0% with a paladin ready: 0 (w92 2). Watch: a hold missed (`granted` 0), a
paladin dying in P1 with its shield kept (explosion deaths of paladins), a loose Algalon in P1 + 354.5..360 nobody
taunts, the raid's pace in the hold.

**Not picked.** Big Bang 2's after-hit stars (Q17), Barrage, melee bursts.
