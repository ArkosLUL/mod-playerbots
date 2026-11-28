# Polish log: Algalon the Observer (25-man, no hard mode)

Reader `tools/botobs/bosses/algalon.py` (`--verdict` first, then `--deaths`, `--segments`, `--stars`, `--handoffs`,
`--melee`, `--collateral`, `--bigbang`, `--holes`, `--pairhole`, `--constellations`, `--defensives`), tests in
`tools/botobs/tests/test_algalon.py`. Rounds 1-27: `history/algalon.md`.

## State

**Setup.** Trace slug `algalon` (pulls file under `algalon-the-observer`), raid `uld`, DC scenario `uld-algalon`
(Celestial Planetarium console with a lent key; he is passive until attacked). No hard mode. His health is the
snapshot `hp` of entry 32871. From window 34 the rosters carry all professions at 450 (perks, enchants). From
window 53b `uld1`-`uld30` run ten copies of each design (A, B, C by (n-1) mod 3). Windows 61-64 traces are RaidObs
schema v17. From window 63 he runs on his own gate (`AlgalonGate`: `IN_PROGRESS`, or in combat short of `DONE`) with
a fight-end reset. From window 64 the core is `36aa5ea3b` (the core sync): his script's diff is a renamed Brann
constant and an include order; its shared Spell and Unit changes are unchecked against him.

**Fight model.** A 26 s intro, then phase 1 to 20%; Berserk (47008) 360 s after phase 1 starts, Ascend at 480 s.
Big Bang every 90.5 s (casts at P1 + 90, 180.5, 271, 361.5; 8 s), soaked by a Dispersion priest while the raid hides
in holes. Meteors every 25.5 s from P1 + 30.9: Big Bang 1 and 3 have one 8-10 s before the cast, Big Bang 2 one
inside it (hit − 4.6) and one at cast − 22. Star waves every 60 s from P1 + 16.5 top up to four alive, filling spawn
slots from the alive count up, and drain 1 %/s: 4, then 1 (always slot 3, 54 yd from the tank slot), then 3 (slot 2
the only one near the tank slot), then up to 4 (slots 0 and 2 near it). The planner puts most stars under Big Bang
(the bulk takes each to the top tick of a 4-5 tick band that dies in hit − 4 .. hit + 0.6, while the raid is
phased; a finisher takes each star's last 2.5 ticks per team member, 12.5 for Big Bang 2's five, and from r28 a
second one on Big Bang 2's hand-offs and resumed finishes inside its last 15 s) and paces the rest one at a time,
8 s apart, clear of meteors, casts and their aftermaths. Wave 3 joins Big Bang 2's plan at its spawn by the carried bulk speed (r27).
Bulk finishes mostly end 15-50 s before the cast; one still running in the last 15 s meets the `nearhole` approach.
Between cast − 15 and − 8 a bulk overrunning the cast releases the stars with most left `late` to pacing. An
under-star above its band at the cast goes off after the hit on the raid just out of the void. Hiders reach their
hole by hit − 5.5 at best from the 22 yd `nearhole` spots and are phased a field pulse (up to 1.2 s) later. The
handler (the third tank) kites constellations into spare holes; the swap tank not holding him taunts constellations
off healers in the 30 s before each cast. The swap pair, going last, needs a hole within ~43 yd of the tank slot
(the pair star, Q7). Wave 2's single star drains to death at P1 + 176.5, 4 s before Big Bang 2's cast, or dies as a
`deadline` kill at P1 + 142-175. Big Bang 2's approach is the crowded one: wave 3 spawns at cast − 44, the meteor at
cast − 22, wave 2's death at cast − 4, the pair star and two or three under-stars inside those 44 s. He resets
(Ascend) the moment nobody unphased is left.

**The Berserk margin.** Kills run P1 284-309 s (0-6 dead in it) and P2 51-73 s: ~355 of the 360 s. w64's 8
Berserk wipes had 5-12 dead in P1 and ran it 298-347 s; of 10 pulls reaching P2 after 306 s, 3 killed. So P1
deaths, mostly star explosions round Big Bang 2 and 3, decide Berserk.

What kills raids (w64): Berserk 198 dead, 8 wipes (w63 40, 1); Big Bang 2's cast and after 122 (w63 211); Big
Bang 3's approach and cast 77 (89).

**Compositions on 75bd5a0f4 (window 64, round 27; one pull in each of 30 pools).** Kills A 5, B 6, C 5 (w63 9, 5,
5); clean A 4, B 4, C 3.

| Design | Kills | Wipes |
|---|---|---|
| A | uld1 1, uld7 1, uld13 7, uld22 2, uld28 3 | Berserk uld4 (P1 317 s, 10 dead in it), uld10 (329 s), uld16 (P2 loose 6 at 5:28-5:50); P1 uld19 (disperser dead 6 s before Big Bang 2, two `nosoak` releases, 12 in the cast), uld25 (soaker dead in Big Bang 3's cast, Ascend, 24) |
| B | uld2 0, uld5 17, uld8 6, uld20 1, uld23 2, uld29 0 | Berserk uld11 (330 s, a late hand-off 3 dead), uld14 (309 s, Big Bang 3's cast 9), uld26 (319 s); P1 uld17 (Big Bang 3 approach 13: loose 6, tank 4) |
| C | uld9 8, uld12 1, uld18 1, uld27 6, uld30 1 | Berserk uld15 (322 s), uld24 (347 s); P1 uld3 (a hand-off 4.8 s out and the pair star above band, 9 dead after the hit), uld6 (Big Bang 3 approach 7, cast 10), uld21 (Big Bang 3 approach 19, loose 14) |

No build has met the done rule for all three designs; A met it on e976e0bd8 (kills 9).

**C against A and B** (w36-37): pair prot paladin + blood DK, no holy paladin (two raid healers): more of C under
the line for stars and Barrage.

**Open failures, ranked (window 64, `--deaths`: 478 dead, w63 440; loose 199, on tank 88, star explosions 86,
Barrage 48, Big Bang 21, Black Hole DoT 13, Smash 10; `--segments`: Berserk 198, Big Bang 2 approach 23, cast 67,
after 55, Big Bang 3 approach 42, cast 35, after 22, P2 23).**

1. Berserk: 8 wipes (w63 1, w62 8). Picked r17, r21, r22: stuck; its lever is P1's deaths (the margin above).
2. Big Bang 2's under-stars after the hit: a hand-off inside its last 15 s reached the cast above its band in w62 6
   of 9 (26 dead after the hit), w63 7 of 10 (17), w64 4 of 10 (14), against 1 of 121 handed earlier (`--handoffs`).
   Stuck after r13, r25, r26; Q9's waiver spent on r28.
3. Tank deaths with tank healers alive and the loose cascade (uld17, uld21 round Big Bang 3): Q2 stands.
4. Under-stars going off in a Big Bang cast on bots outside a field: stuck since r20.
5. Star kills on a drained raid round Big Bang 2 (`deadline`, `drainwait`): Q8's waiver spent.

Leads, not picked:

- r27's carried bulk speed, scaled to five, runs a median 1.42× Big Bang 2's own bulk (quartiles 1.03-1.67): three
  planned in 15 pulls, `late` releases 5 (61-71%, 3 dead); its share in the late hand-offs is unmeasured.
- A pair star taken off an under-star late is not killed: uld3's at 2:57.5 (69%), held by the gap after a 3:15.7
  `deadline` kill, 15.2% at the cast, 6 dead; uld7's 57%.
- A disperser killed by a `deadline` explosion 6 s before Big Bang 2's cast: two `nosoak` releases at 10-13%, one
  above band, 12 dead in the cast (uld19, a wipe).
- A soaker dead in Big Bang 3's cast with an under-star going off 0.5 s early: Ascend, 24 dead (uld25). Nothing
  heals soakers after explosions in the cast took their health.
- The handler on hold walks his constellations past the raid's near hole in the cast (w63 uld8, 19 dead).
- `PlanPairStar` takes an under-star at 17% with the finisher on it; the `deadline` fallback takes any separation
  over a natural one of 0 (w63 uld5, 18).
- The under plan's work ignores paced kills (the pair star, wave 2's deadline).
- `early` releases off splash (Living Bomb, Wandering Plague, Consecration, pets).
- Tank healers heal only the pair: with both tanks topped they idle while the raid sits under the line.
- Older leads (`urgent` and meteors, Smash drag, Drain Soul, phase 2 Dark Matter): rounds 27, 28, then history.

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
- r9: casts on an under-star the team left are cut at once; the target guard judges the spell's own target —
  held (cuts nothing already flying).
- r10: Revenge held near stars; bots' pets' area and chain autocasts off near stars (`algalon.petsplash`) — held.
- r11: Q4 (b)'s constellation taunts (`algalon.offtaunt`) — held.
- r12: one finisher takes an under-star's last ticks to its line while the team moves on — held.
- r13: the tick breaks a spent personal-node Ice Block; class Deterrence held for unphased bots in P1 — held.
- r15: Q6's two more ranged on 25-man, measured speeds scaled by team size — held.
- r16: the finisher hand-off at 2.5 ticks over the line per team member, restored r18 — held.
- r17: a held melee bot out of his reach takes the melee spot — held.
- r19: with Big Bang due or `urgent` on, the handler taunts only along lines clear of the raid's holes and
  `urgent`'s star, and holds 12 yd off them — held.
- r20: the tick breaks a bot hider's cast once its hide slack is gone in the cast — held.
- r21: a melee bot on him with no dodge anchor dodges Cosmic Smash 3 yd inside his reach first — held, partly.
- r22: melee take the `nearhole` spot only once their walk there plus 3 s is left before the cast — held on its
  mechanic, no P1 gain.
- r23: the pair star (Q7) — held; `drainwait` (Q8) — its target missed.
- r24: the finisher casts no instant on its finish star — held on its mechanic; finishes slower.
- r25: a `nearhole` finisher keeps its star 12-28 yd off; a buried slot's step-aside keeps 8 yd off a dying star —
  held on both.
- r26: `late` releases take the stars with most left, the finish star kept first — held (w64 5, all 61-71%).
- r27: Big Bang n's plan starts on the mean of cycle n − 1's bulk spans (`algalon.bulkspeed`) — held: no Big Bang 2
  with a disperser plans under two (w63 4); overshoots (lead 1).
- r28: Q9's second finisher on Big Bang 2's hand-offs and resumed finishes inside its last 15 s
  (`algalon.cofinisher`) — pending.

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
- Q8 (2026-11-26, yes): the stuck rule on star kills over a drained raid is waived once. Built r23.
- Q9 (2026-11-28, yes, after one window on r27): the stuck rule on Big Bang 2's after-hit under-stars is waived once
  for a second finisher (the next smallest hits, cast-time spells only) on hand-offs in its last 15 s. Built r28.

**Open questions:** none.

## Round 28 (2026-11-28, window 64 build 75bd5a0f4 on core 36aa5ea3b: round 27)

**Data.** `window64-algalon.md`; every w64 pull's `--verdict`, `--deaths`, `--segments`, `--stars`, `--phases`;
w63's `--phases` and `--segments`; the under-stars kept to each cast and their last hand-off in w62-w64 (now
`--handoffs`); uld3, uld11, uld19, uld25 notes; the core's Algalon diff over the sync.

P1 by `--segments`, w63 → w64: Big Bang 2's approach 37 → 23, its cast 90 → 67, after it 121 → 55, Big Bang 3's
approach 62 → 42, its cast 27 → 35; P2 12 → 23; Berserk on 40 → 198. P1 wipes 10 → 6, Berserk wipes 1 → 8.

**Stop rules.** Not polished (kills A 5, B 6, C 5 of 10). Berserk ranks first but was picked r17, r21, r22:
stuck, left alone; its wipes follow P1 deaths (State). Big Bang 2's after-hit under-stars are stuck after r13, r25,
r26; the user's Q9 waives that once, so this round builds it.

**Verdict on round 27: held, overshooting.** Big Bang 2s with a disperser planning fewer than two under-stars
4 → 0: two in 15 pulls, three in 15. The carried speed, scaled to five, against Big Bang 2's own bulk spans: median
1.42 (quartiles 1.03-1.67), above the 0.6-1.0 predicted. `late` releases 5 (w63 6), 61-71%, off 31-39 s after the
hit, 3 dead. Kept stars above band at Big Bang 2's cast 6 (w63 8). After Big Bang 2 121 → 55.

**Picked: Big Bang 2's under-stars after the hit (Q9).** Under-stars kept to Big Bang 2's cast whose finish last
started (a hand-off, or a resume after a paced kill) inside its last 15 s reached it above their band in w62 6 of
9 (26 dead after the hit), w63 7 of 10 (17), w64 4 of 10 (14), against 1 of 121 started earlier; Big Bang 1 and 3 (three members, 7.5 ticks): 0 of 11 late ones
above in w64. Root cause: the hand-off is 2.5 ticks per member (`FinishHandOverHp`, `AlgalonUnder.cpp:239` on the
window's build), 12.5 with five, and one finisher (`ElectFinisher`, `:209`) takes it alone at 0.4-1.3 %/s beyond
the drain:

- uld11 1870: handed 8.6 s out at 32.8%, hunter Uldfaj at +1.3 %/s (5.2 s of it on `nearhole`), 13.1% at the
  cast, off +4.0 s, 3 dead; a Berserk wipe at P1 330 s.
- uld10 1890: handed 18.8 s out at 38.1%, a `deadline` kill took the finisher at 3:10.7, resumed 11.9 s out at
  27.4%, +0.4 %/s, 10.9%, +2.1 s, 5 dead; Berserk wipe.
- uld4 1849: handed 32.6 s out at 55.2% (+0.4 %/s for 23 s), a `deadline` kill 3:17.1-3:18.7, resumed 7.8 s out
  at 21.5%, 10.9%, +2.1 s, 3 dead; Berserk wipe.
- uld3 1888: 4.8 s at 26.0% (after a `deadline` kill held the bulk), 15.0%, +4.2 s, 3 dead; a P1 wipe.

**Fix.** A hand-off with Big Bang 2 next and its cast 15 s or less away, or a finish resuming then after a paced
kill (`UnderBulkStar`, latched with no `algalon.finishstar` the tick before; added in review, as 3 of w64's 10 late
ones and 2 of its 4 above band were resumes), also elects a second finisher, the next by
`FinisherRank` from the rest of the team, while two others are able (one stays on the bulk; on 10-man the team is
two, so none). Both take the finish star through `StarFocusOf` (target exclusions, hold spot, the line cut) and
`IsAlgalonFinishing` (no instants); the second drops alone once off the team or unable to stay out. Only bots are
elected, so a human changes nothing. Probe `algalon.cofinisher`; reader: `finishing()` counts it, `--stars`
names both finishers and the second's damage, new `--handoffs` (a resumed finish shows its hand-off); tests
`UnderFinish`, `UnderHandoffs`. Shared code: none. Doc: `docs/raids/ulduar/algalon.md` Stars (the finisher), The
trace.

**Next window should show.** `--handoffs` Big Bang 2: late finishes, resumed ones too, with two finishers
(`--stars` "X and Y"), at
most 1 of them above its band (w64 4 of 10), under 5 dead after the hit from them (14); `--segments` Big Bang 2's
cast and after under 67 and 55; fewer Berserk wipes (8) as P1 deaths fall. Watch: a late-handed star going under
its band (`early` in Big Bang 2's last 15 s, two finishers' volleys) and Big Bang 3's carried speed (a second
finisher off the bulk still counts in the team size of cycle 2's spans).

**Not picked.** Berserk (stuck); the loose cascades round Big Bang 3 (uld17, uld21; Q2); uld19's disperser and
uld25's soaker, uld3's pair star, r27's overshoot (leads).

**Leads moved out of State.** `urgent` with no hole before Big Bang 1 killed an under-star 0.6 s before the shelter
star died chewed (w63 uld22); a finish star wandering 42-63 yd from every hole has no `nearhole` point within 28 yd
of it (w62 uld10).
