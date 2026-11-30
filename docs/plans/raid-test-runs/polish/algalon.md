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
how long a corpse waited for each druid; `--hold` his evading stretches and regenerations (a verdict). Swap tank deaths
a minute by healers alive mix fight time (late P1 is deadlier): compare them per P1 stretch. Rounds 1-46:
`history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. Rosters carry four healers.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s. Big
Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides in
holes; its physical 64445 unphases them 1 s after the hit, DoT included, else a hider stays phased 10 s under the ~15 k
DoT. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one inside it
(hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn slots from
the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2 alone near it),
then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang (the bulk takes each to the top tick of
a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is phased; a finisher takes each star's last 2.5 ticks
per team member, 12.5 for Big Bang 2's five, with helpers in its last 15 s) and paces the rest one at a time, 8 s apart,
clear of meteors, casts and their aftermaths. Between cast − 15 and − 8 a bulk overrunning the cast releases the stars
with most left `late` to pacing; with no disperser latched for 2 s all under-stars are released `nosoak`. An under-star
above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their hole by hit − 5.5
at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later; Nitro Boosts (3 min) used at
Big Bang 1 miss Big Bang 2. The handler (the third tank) kites constellations into spare holes. A constellation flies
straight at its victim, eating the first hole it crosses; each awake one Barrages a random raid member every 5 s (6-9
k), a wave's three in sync. The swap pair needs a hole within ~43 yd of the tank slot (the pair star, Q7). Big Bang 2's
approach is the crowded one: a meteor at cast − 47.6 (12-19 under the line after it), wave 3 at − 44, the meteor at −
22, wave 2's star (killed as `leftover` from wave 3's rise since r41), the pair star and two or three under-stars. He
resets (Ascend) once nobody unphased is left. A paced explosion (65108: shadow, 20.5-21.5 k before resists) lands 10-18
k on everyone unphased (16% less covered), leaving full bots at 25-40%.

**What kills a raid.** P2 takes 51-55 s with the raid whole, so P1 must end by ~305 s; at full strength it runs
287-299 s; each damage dealer dead in its first half costs ~8-10 s, each Big Bang ~10 s of the raid's damage. From
Berserk on the raid still takes 3-4% off him: 6% at P1 + 360 is the coin flip. A P1 break starts in Big Bang 2
(P1 + 178-200) or with a healer dying, then swap tanks, Barrage and paced explosions.

**Compositions.** Six uld pools wore tank gear on damage dealer death knights up to window 95 and were re-geared
before window 96: uld7, 13 (A), 8, 14, 26 (B), 15 (C), left out here. Window 95 (6f4010b9a, r43-r45), 51 pulls: kills A
13 of 17, B 11 of 15, C 12 of 19 (windows 91-92: 22 of 33, 23 of 28, 20 of 37); all 63: 17, 15, 14 of 21. Deaths before
Berserk a pull A 6.1, B 6.9, C 8.9 (star explosions 1.8, 1.7, 2.3). By deaths in P1: up to 4 all 28 killed, 5-8 8 of 13,
9 and more none of 10. C has no holy paladin, B one non-tank druid.

**Open failures, ranked (w95, 15 wipes, 483 dead: 215 after Berserk; before it loose 71, star explosions 65, on tank 42,
Barrage 37, Smash 16, Big Bang 15, DoT 11, Dark Matter 8, other 3).**

1. Berserk: 5 of 15 wipes were otherwise whole (short 0.2-5.5%). Stuck (r17, r21, r22), Q16 (a) built r46, not pulled.
2. Big Bang 2's cast: 3 wipes (A uld10 an under-star 0.9 s before its window; B uld20 one `early` by a finisher's volley
   and bleed; C uld27 the near hole eaten, 14 dead). 3+ dead from the cast to 12 s past the hit: 5 of 51 (w91-92 18 of
   98). Above the band (stuck, Q9 spent): Q17 built r47.
3. He regenerated to full: 2 wipes (B uld23, A uld4), built r47.
4. Paced kills on a raid under the line (A uld1 7 dead at P1 + 219). `late` releases at Big Bang 2: 26, 25 dead (w95).
   Stuck (Q8, Q15 spent).
5. Barrage, swap tank deaths (mostly melee bursts): no bug found (r40).
6. Under-stars `early`: 26 releases, 6 dead (w95; w91-92 64, 52).
7. Big Bang 2's pair hole; raid holes eaten by a constellation with Big Bang due (r23, r32).

Leads, not picked:

- Paced kills dropped and reopened: the no-clear fallback opens a `deadline` the keep test drops next tick; few dead.
- Shared `CastCasterFormAction` keeps every druid form at 65% mana or less, so a moonkin can't Rebirth on any boss.
- Core: `ChaseMovementGenerator` keeps the cannot-reach flag with the target in reach (3).
- A star under 7 yd of a hunter finisher stops its shots.
- Battle-rezzed bots lack raid buffs.
- Big Bang 2 is overbooked: leftover, pair star and two under-stars need ~60 s of the five's 44.
- Shared `UsePotionAction::isPossible` misses the potion lockout (pitfalls), for every boss.
- Older: r27-33, r38, r40, r44.

**Fixes in place** (round: fix; held unless said):

- r1: a dropped star keeps its slope 4 s; a kill colliding with another death drops.
- r2: no due kill within 16 s of a hit with anyone under (`recovery`).
- r3: a kill carried across the hit drops on a drained raid (rare).
- r4: constellations up to 7.5 yd count as low; a floor-moved kite spot refuses its hole.
- r5: Q4 (a)'s two holes kept out of the kite.
- r6: no meteor wait for a star dying in the cast; a released one draining into it stretches the hide.
- r7: no kill 5-10 s after an impact with anyone under (`smashrecovery`).
- r8: the ranged team holds 12-28 yd off its star (`starhold`).
- r9: casts on a left under-star are cut; the target guard judges the spell's target.
- r10: Revenge and pets' area and chain autocasts held near stars.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`).
- r12: one finisher takes an under-star's last ticks to its line, the team moving on.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held unphased in P1.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18.
- r17: a held melee bot out of his reach takes the melee spot.
- r19: with Big Bang due or `urgent`, the handler's taunt lines clear raid holes and its star.
- r20: the tick breaks a bot hider's cast once its hide slack is gone.
- r21: a melee bot on him with no dodge anchor dodges Smash 3 yd inside his reach first — partly held.
- r22: melee take `nearhole` only at their walk there + 3 s before the cast (no P1 gain).
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star (slower).
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a slot step-aside 8 yd off a dying star.
- r26: `late` releases take the stars with most left, the finish star kept first.
- r27: Big Bang n's plan starts on cycle n − 1's mean bulk span speed (`algalon.bulkspeed`; overshoots).
- r28: Q9's second finisher (above band 40% → 19%, no death gain; r47's since).
- r29: with a star under, chased bots hide last (walk + 2 s before its death); reachable kite holes only.
- r30, r31: Q10's own hole per chased bot (`algalon.ownhole`), a shared one to neither (no death gain).
- r32: a held constellation crossing a raid hole to the handler goes to a `line` spot first (7 → 2).
- r33: a hider's meteor dodge drops a stale hide walk reaching an impact (BB2 cast Smash deaths 15 → 0).
- r34: the personal node presses through a channel; the tick breaks a cast for a due pick — partly held.
- r35: Q11's 2 tank healers at 3 alive — held at 3 alive, not after the first healer death: Q12.
- r36: no healing potion pick once the bot drank any potion this fight (failed presses 118 → 27).
- r37: class Hand of Protection held around Big Bang (missed strips 46 in 70 → 0 in 66).
- r39: Q13 (`algalon.healerfirst`; healer explosion deaths 74 → 24).
- r41: Q14 (b) (`leftover`; dead in the last 14 s 43 of 70 → 1 of 30).
- r42: a `leftover` waits `raidhp` while a start 2 s later still finishes clear (dead each 0.45 → 0.29, then 0.5).
- r43: Q15 (a) (`algalon.healerheal` `raid`) — partly held (chosen kills' dead each 0.43 → 0.27).
- r44: an opened `leftover` is never dropped for a meteor (opened twice 6 of 57 → 1 of 65).
- r45: Judgement of Light, no early hide for a star above its band, cover and presses in the void, Fire Nova held, the
  last one out soaks — held; the rebirth walk — missed (the form, r47).
- r46: Q16 (a) (`algalon.berserkhold`) — not yet judged.
- r47: Q17 (a) (`algalon.finishhelp`), the step out (`algalon.unreach`), the Rebirth form — not yet judged.

**Tried and rejected:**

- A "finish stars under 15%" bypass of the 8 s gap: two explosions 3.2 s apart, 12 dead.
- Wands on under-stars: slow. DoTs on stars: 6 of 7 under-stars `early`.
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
- Q4 (2026-11-24): (a) two holes out of the kite from 60 s before each Big Bang (r4); (b) in the 30 s before it the swap
  tank not holding him taunts constellations off healers (r11).
- Q5 (2026-11-24): tank druids in bear in every boss fight: keep as is; no shared change.
- Q6 (2026-11-25): 25-man only, two more ranged on the star team from wave 3's spawn to Big Bang 2's cast (r15).
- Q7 (2026-11-26): before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap
  tanks' hole, kept out of the kite (r23).
- Q8 (2026-11-26), Q9 (2026-11-28): stuck rule waivers, spent on r23 and r28.
- Q10 (2026-11-28): in the cast a chased bot takes the nearest hole no other hider is bound for if it can be in it
  1.5 s before the hit, else waits last at the raid's hole (r30, r31).
- Q11 (2026-11-29): 25-man P1 with 3 healers alive keeps 2 tank healers (1 on the raid), with 2 alive 1; 10-man
  unchanged (r35); Q12 unanswered.
- Q13 (2026-11-29, yes; built r39): in phase 1, from 6 s before a forecast star death outside a Big Bang hide,
  healers heal a healer under the explosion line (21.5 k at 25, 16.9 k at 10) before anyone but a swap tank
  under the critical line, and the off swap tank taunts constellations off healers then too; 10 and 25.
- Q14 (b) (2026-11-29, yes; built r41): the star team kills wave 2's star when wave 3 rises, so the pair star kill
  fits at cast -11..-3.
- Q15 (a) (2026-11-30, yes; built r43): in the 6 s before a paced star explosion outside a Big Bang hide, healers
  not on the tanks heal anyone under the explosion line, healers first, then lowest health; 10 and 25.
- Q16 (a) (2026-11-30, yes; built r46): from Big Bang 4's end (Berserk with no cast running) the ready bot paladins take
  turns, Divine Shield then a taunt; the tanks' taunts held 15 s before, the shield kept all fight; 10 and 25.
- Q17 (a) (2026-11-30, yes; built r47): in the last 15 s before Big Bang 2's cast the finish of the last star above its
  band takes as many star team members as its rest needs (about 1% a second each), those in range first; never the
  soaker in the cast's first 3 s (that was (b)).

**Done** (the user, 2026-11-30: "Algalon is good enough"): window 98 (r47, b59b5c059) kills 17, 16, 14 of 20 (first two pulls a pool),
window 97 (r46) 18, 16, 13. No more rounds unless the user asks; round 48 was stopped unfinished (no commit).

**Open questions:** none.

## Round 47 (2026-11-30, window 95 (6f4010b9a, r43-r45); judges r45, builds Q17 (a))

**Data.** `window95-algalon-25n-job1.md` and `-job4.md` (63 pulls) against windows 91-92 (126), the six re-geared pools
left out of every per-design figure (51 and 98 pulls): `--raidheal`, `--afterhit`, `--rebirth`, `--handoffs`,
`--segments`, `--deaths`, `--berserk` on all 189, timelines of five late finishes and both regenerations. Round 46 isn't
pulled: not judged, not changed.

**Stop rules.** Not polished (kills A 13 of 17, B 11 of 15, C 12 of 19). Q17's answer waives the stuck rule on its stars.

**Verdict on round 45.** Aims met per reader, kills not separable from noise (A 67 → 76%, B 82 → 73%, C 54 → 63%).
- Light judge (`--raidheal`): held. C had one in 19 of 19 pulls, 2.1 k/s on the raid (aim 1.3 k; 0 before), raid healing
  12.4 → 13.3 k/s, 20.6 → 21.5 k a bot and 9.6 → 7.3 under at Big Bang 2's cast (aims 21.5 k, 7). A moved as much
  without it (21.1 → 22.1 k, 8.8 → 6.9), B not: its share can't be told.
- Cover in the void (`--afterhit`): held. The 5 stars that hit the raid after a hit (63 pulls) were all covered, 1 dead
  (w91-92 without the pools: 6 uncovered at + 1.0-1.7 s, 45 dead; 6 later, 22). Fewer came: above the band at Big Bang 2
  4 stars in 63 pulls against 18 in 126. 3+ dead from its cast to 12 s past the hit: A 5 of 33 → 1 of 17, B 3 of 28 → 1
  of 15, C 10 of 36 → 3 of 19 (18% → 10%, p 0.2).
- No early hide: no such star left to read (two at + 0.65 s, inside the strip). Fire Nova on stars: 218 hits → 3 (A 2,
  B 1). No Ascend on a living raid before Berserk.
- Rebirth walk (`--rebirth`), B: missed. Cast in 7 of 14 pulls with a P1 death (8 of 21; aim 80%), the rest 50-102 s with
  a corpse, up to 78 s in reach. The class node ran and failed there: 741 of 743 runs at 65% mana or less, 7 of 41
  above (w92 + w95): its prerequisite `caster form` (`DruidShapeshiftActions.cpp:40`) keeps moonkin form under
  `MediumHealth`, and Rebirth's `StancesNot` is moonkin. Cats never failed (29 of 29).

**Wipes** (15): Berserk with the raid whole B uld11, C uld9 (0.19% short), uld21, uld30, A uld25; regeneration B uld23, A
uld4; Big Bang 2's cast A uld10, B uld20, C uld27; Big Bang 3's cast B uld2; a paced star A uld1; attrition C uld30,
uld12, uld3.

**Picked: he regenerated** (2 wipes, each a kill in hand: 2 dead at 36.5%, 6 at 23.9%; 0 in the 1051 pulls before).
`603_23` at P1 + 231.5, `603_66` at + 284.6: he overran the holder's meteor dodge to 1.7 yd, his health froze, 5 s later
it rose a third each 2 s, and stood until Big Bang 3's cast (39 s) or the next dodge (at 11.4 yd he moved, hits landed
0.3 s on). The core's cannot-reach flag (`TargetedMovementGenerator.cpp:177`, `IsEvadingAttacks`), known from Thorim and
the MK II. No other stretch of 0.9 s or more without damage in 63 pulls, so a 500 ms grace hits nothing else.

**Change.**
1. Q17 (a), `AlgalonUnder.cpp` `ElectFinishHelp`, `FinisherOrder`, `FinishersNeeded`, `ShareFinish` (the tick), replacing
   the co-finisher: at Big Bang 2's last 15 s with no bulk star left, members 12-31 yd off first until those in reach
   cover the rest at 1 %/s from 3 s on; 2 at least on a late or resumed finish (r28), one spare stays, the others drop.
   Of 105 late finishes (w91-95) 58 had one or none of the two in reach: 13 above the band (68 dead), 12 of them with an
   idle member in reach; 47 both: 3. At 10 the two members alike.
2. `AlgalonTanks.cpp` `TrackUnreachable`, `HolderStepsOut`; `AlgalonPositions.cpp` `StepOutSpot` (the holder's slot,
   `algalon.spot` `stepout`); a human holder is called.
3. Node `algalon rebirth form` (`RebirthCorpse`): a standing moonkin with a corpse in class range drops the form.
No player branch beside that call. Reader: `--handoffs` (helpers, at once, in reach, below the band), `--hold`, the
regeneration verdict (older traces too), `--rebirth` (failed runs, forms dropped); tests `UnderFinish`, `UnderHandoffs`,
`Evading`, `RaidHealing`. Docs: `algalon.md`. No shared code.

**Next window should show.** `--handoffs`, Big Bang 2: late finishes above their band under 5 of 105 (w91-95 16, w95 3 of
34), none with two in reach and time for it; below at most 2 of 100 (1) and `early` at Big Bang 2 no more than 9 in 63;
3 or more at once only on the short ones. `--hold`: no regeneration verdict; an `algalon.unreach` span over 0.5 s ends
within 3 s of its step out. `--rebirth`, B: cast in 80% of pulls with a P1 death, failed runs near 0, form drops 1 a
cast. Round 46's `--berserk` aims stand. Watch: two or three `stepout`s in a row (the chase path failing again), the
druid's form dropped with no cast after, damage on him in Big Bang 2's approach.

**Not picked.** Under-stars `early` (a finisher's volley and Piercing Shots, uld20), the eaten hole (uld27), Barrage.
