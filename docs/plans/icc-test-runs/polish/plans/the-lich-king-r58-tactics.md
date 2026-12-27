# The Lich King 25 heroic, round 58: tactics

Read off windows 246 and 247, 30 pulls each, designs A, B and C ten each. "C" is the platform's middle. A Val'kyr
"lets go" of her player at half health; within about 50 yd of C he lives. Code paths are under
`src/Ai/Raid/ICC/LichKing/`.

## Answer

- Today's plan cannot win, even with nobody dead: the kill would come at 16:17 to 17:12, the Berserk at 15:00. It takes
  149k a second (measured).
- It ends at a median 51% (A 53, B 49, C 50), the sixth death at 7:26 (measured).
- From wave two on the raid is short of damage, not of aim: at 47 yd each Val'kyr still lacks 0.8 to 1.2M (measured).
- The five changes: 3 to 4 points more off him, one to two more alive a pull (guess from the replays).

## The changes

### 1. Hit him, not lost or empty Val'kyrs

**Now:** ranged turn to siphoners (Val'kyrs done with their player) while more than 6 are up. A pull puts 29M on them,
they heal 13M back, and a median of 7 die. Carriers past 50 yd take another 1.95M a pull (measured).

**Instead, phase two:** the limit goes from 6 to 12; one under 10% is still finished. A carrier past 50 yd is no longer
called; with none left inside, everybody hits him.

**Source:** real raids leave siphoners alone, 6 to 12 hang there at 40%
(`docs/plans/lich-king-video-study/facts/kills-phase2.md:13`, `:259`); decision 433, pick 6.

**Arithmetic:** ranged aim at siphoners 393 seconds a pull with 10 or more dealers alive, at about 11k: 3.3 to 4.3M,
2.5 to 3.2 points.

**Replay:** no call past 50 yd: 1.1M more off him a pull, no life lost; at 47 yd 11 lives in 30 pulls (measured).
The limit of 12 cannot be replayed.

**Risk:** each siphoner does 0.55 to 0.9k a second to the raid, against 36k in all (measured). More of them may hold
Infest up. Normal has no siphoners.

**Start:** `Jobs/LichKingTargets.cpp:41`, `:583`; `Jobs/LichKingValkyrs.cpp:113`.

### 2. A raid cooldown for every Infest that lands during a carry

**Now:** the next ready cooldown goes on every Infest, so those in a carry often have none: number 6 is covered in 3 of
30 pulls, 10 in 5 of 26, 12 in 2 of 26 (measured).

**Instead, phase two:** an Infest that lands while somebody is carried, or is about to be, always gets one. One in the
calm gets one only if another will be ready 22.5 s later. Shortest cooldown first.

**Source:** decision 433, pick 8; `kills-phase2.md` section 3.

**Arithmetic,** 12 or more alive: in a carry 0.42 and 0.36 deaths an Infest with a cooldown, 0.96 and 1.11 without; in
the calm 0.07 and 0.18 against 0.26 and 0.11 (windows 247 and 246, measured).

**Replay by cooldown** (today's rule gives 111 and 104 covered in a carry, recorded 96 and 90):

| Covered | 247 now, new | 246 now, new |
|---|---|---|
| in a carry | 111, 166 of 209 | 104, 141 of 185 |
| in the calm | 160, 99 of 217 | 140, 99 of 194 |

That is 18 to 28 fewer deaths in 30 pulls, part of it perhaps chance.

**Risk:** more calm Infests uncovered.

**Start:** `Jobs/LichKingInfest.cpp:118` (`DealCover`).

### 3. The first Bloodlust waits for the second wave

**Now:** cast 4 s into the pull. Wave one saves 2.52 of 3, wave two 1.28 (measured).

**Instead:** cast as wave two's players are lifted; if missed, on any later wave with 14 dealers alive, else phase three
as now. Phase one still gets it, at about 90 s, when the pace puts 70% after the fourth Shambling's summon (3:16).
Hold it only where a wave needs more than the dealers do in a carry: carriers x health to the let-go, against dealers x
10k x 21 s. 25 heroic: 5.84M against 3.8M, held. 25 normal: 3.0M, at the pull as today. 10 man by the same sum.

**Source:** one unbuffed raid did phase one without it (`facts/kills-phase1.md:32`); three buffed ones used it before
40% (`kills-phase3.md:179`). That it is wave two comes from our replay.

**Replay,** players let go inside 50 yd (today's plan replays 27 against 31 recorded, and 32 against 33):

| Damage in wave two | 247, of 75 | 246, of 69 |
|---|---|---|
| today | 27 | 32 |
| +15% | 43 | 41 |
| +20% (Bloodlust gave +21% at the pull) | 48 | 41 |

So 0.3 to 0.7 lives a pull.

**Risk:** 2.5 to 2.8M less in phase one, 70% about 12 s later; 2 or 3 pulls in 30 come near the fourth Shambling, which
costs 11 to 16 deaths (measured). It buys lives, not his health.

**Start:** `Jobs/LichKingCommon.cpp:544`; `Jobs/LichKingClock.cpp:36`, `:43`; `CountWaves` in
`Jobs/LichKingValkyrs.cpp:284`.

### 4. The free tank keeps the leftover adds at the camp (decision 455)

**Now:** he takes them along to the Val'kyr, a median 15 to 19 yd from the camp's spot, at most 36. In 17 and 14 of 30
pulls, always wave one. Shrieks and Shockwaves then hit 18 and 37 players, 8 and 3 died (measured).

**Instead, phase two:** while the Lich King is dragged, the free tank's spot is worked out from the camp, not the drag.
Undragged he tanks beside him again (324). It counts only with 2 healers within 38 yd (all, if fewer live), without dead
or carried ones; else he steps toward them until 2 are. The Lich King's holder never does this, even with an add on him.

**Replay:** 3 or more living, uncarried healers were within 38 yd of that spot all the time in both windows, 4 or 5 for
96% (measured). 3 to 8 fewer deaths in 30 pulls.

**Risk:** no cleave on the add during a carry, so it lives longer.

**Start:** `Jobs/LichKingStack.cpp:159`, `:242`; first try `6a60c4118`.

### 5. The free tank leaves for the first winter after a Shockwave, not into one

**Now:** round 56's way out holds: Shockwaves into the raid 10 to 4, no healer in reach 0.7 s, no hunter 1.5 s. Left:
two of 60 pulls lost 4 and 7 players, a third had one hit. He had just set off, 9 to 13 yd ahead
of his Shambling, and its Shockwave came 0.9, 1.6 and 3.7 s later (measured).

**Instead, phase one:** he leaves early only if no Shockwave is due within 8 s. If one is, he waits at the camp until it
is cast, at most 6 s. Reaching the ring in time comes first.

**Source:** the script: first one 20 to 25 s after its spawn, then every 20 to 25 s (`boss_the_lich_king.cpp:1795`,
`:1822`); 352 gaps read, shortest 20.1 s.

**Replay,** 60 pulls: Shockwaves in the first 8 s of the walk 33 to 12. All three bad ones fall in the wait. 43 pulls
wait, a median 5 s; he leaves a median 14.5 s before 70% (measured).

**Why not a stop or another side:** no melee stunner is within 8 yd then, and the hit ones stand where he starts.

**Start:** `Jobs/LichKingWayOut.cpp:147` (`ahead`).

## Outside the measuring

- **Frostmourne on normal:** Cyclone goes out (0 of 6 druids came back), the Hammer stays (1 of 1); hunters and warlocks
  stay (9 of 9). `Jobs/LichKingFrostmourne.cpp:231`, and the raid doc's lines on it.
- **Intimidation:** Val'kyrs stood still 0.7 s longer, but no more were freed: 1.99 a wave against 1.95 with 14 dealers.
  It stays.

## Order

All five in one round, one commit and one figure each. These come later, each alone.

1. Warlock circle at the drop edge: 231 against 168 saved in 30 pulls if it always works, 211 at 70% (replay). New place.
2. Threat rules (pick 12).
3. Cheap Shot on the second Val'kyr: +19 lives (replay); needs Vanish each time.

Pick 11 was built in round 55. 13 (area spells on ghouls, 4 to 5 s) waits for change 3, since both move 70%. 15 is
worth 0.3M: not now.

## Aims, 30 pulls at 25 heroic

| Change | Figure | Now | Aim | Out |
|---|---|---|---|---|
| all | median end; sixth death | 51%; 7:26 | 48%; 7:45 | none alone |
| 1 | he loses a second between waves, 7 to 9 up, 14+ dealers | 78k | 130k | under 100k |
| 1 | Life Siphon deaths, 12+ alive | 9 | 15 | over 25 |
| 2 | Infests in a carry covered, 12+ alive | 46% | 70% | under 55% |
| 2 | Infest deaths, 12+ alive | 176 | 155 | over 190 |
| 3 | wave two, alive of 3 | 1.28 | 1.75 | under 1.45 |
| 3 | 70%, median; pulls with a fourth Shambling | 2:55; 0 to 1 | 3:07; 1 | 3:15; 4 |
| 4 | dead to a leftover in a carry | 8, 3 | 2 | over 6, or 2 free tanks dead there |
| 5 | Shockwaves into the raid on the way out | 4 | 2 | over 6 |
| 5 | free tank caught by the winter | 0 | 0 | 2 |
| normal | kills | 8 | 8 | under 5 |

## For the user

- **Rulings in the way:** none. Pick 8's healer part is left out, it touches 413 and 414.
- **Bloodlust** leaves the pull at 25 heroic. I found no ruling on it.
- **Warlock circle** near 501.85 -2158.61 840.86, floor unchecked. Source: `the-lich-king.techno-video.md:136-166`.
- **Would help:** a 25 heroic kill without the zone buff that shows Bloodlust in phase two.
