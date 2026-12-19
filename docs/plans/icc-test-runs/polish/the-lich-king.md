# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off at 25n, 30% at 25h (decision 205). Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the video guide's tactics, then the
animated guide's by plan decision number), tests in
`tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived in decision 177's form
(rounds go on while each fix holds for its own cause) for `winter adds`
(picked r21-r23), `308 plague` (`226 plague` r20, r22, r24, r26, r27; r30)
and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r30); `enrage` (r18)
stays waived. Round 31's build is untested: the newest results are
`69c58383e`'s (round 30's build).

**Fight model** (builds `71cd04ca2` to `69c58383e`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6); at the
  engage he swings at his first victim (top threat) at once if in reach
  (r30's healers, 6.6 yd off: a death at 0:00 in 43 of 60).
- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him. Squares from r31: healers at (181.5°, 34.9), 23.4 yd from
  AT, 15.4 from him, 4.2 from E (the spare while he engages); ranged at
  (213°, 18.5) and (195.6°, 28.3), 30.3 and 27.2 yd from AT; the spare
  (213°, 35.5) 39.2 yd, 22.3 from E (r30: healers at (174°, 32.5), 18.4 yd
  from AT, took 57 of the free tank's 86 25h Shockwave hits past its
  victim; r29: healers at (213°, 18.5)). Ghouls spawn beside him at
  10 s then every 30 s; Shamblings in front of him, 1-30 yd out, summoned
  at about 0:16, 1:16, 2:16, 3:16, out 5 s later, a median 28 yd from AT,
  44-57 yd at 25h once traps move him. Each is in zone combat from its
  spawn, passive 5 s, then attacks its top threat, else a random non-tank;
  heal threat sends an untaunted one to a healer.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel): a crossing during a summon brings the new Shambling into
  the winter.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. The
  raid pushes him about 7.5 s a percent at 25n, 10-11 s at 25h. With every
  DPS on it from its emerge a Shambling dies a median 39-45 s after its
  first victim at 25n, 60-86 s at 25h, past the 60 s between summons. Under
  the hold he drains a median 0.02% a second at 25n, 0.002-0.014 at 25h.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack. A carrier at 7 yd/s runs 24.5 yd before 1.5 s short
  of the tick, so the pile is in reach from about 35 yd. On `69c58383e` 54
  of 67 25h misses were `stranded` (each pile side spot within 11 yd of a
  trap or its line through a 10.5 yd trap circle); in 17 of 24 25n misses
  melee DPS held the adds' sides until the emergency cure jumped it onto one.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands: a 104° cone (90°
  at 10n) to about 20 yd plus anyone within 2 yd of its centre. A stun
  cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, refused within the
  target's melee range.
- Shadow Traps (25h): arm after 5 s, trigger at 3 yd, knock back everyone
  within 10 yd, one every 15.5 s, near AT, the free tank's reach spot, L1
  and between the squares and the pile.
- Infest at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) every 20 s; Soul Shriek turns
  on the raid wherever a spirit tank walks through its spirit.
- Phase two's first seconds at 25n: the holder takes his 30k swings plus
  its spirit's 11-13k; the tanks take a median 113k in 8 s.
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. Soul Reaper 40 s after each Quake's cast
  start, then every 30.5 s (a 1 s retry out of melee), 7-12 s after a
  heroic Frostmourne return; its 5 s DoT ends with +100% melee haste on him
  for 5 s, so the taker faces hasted swings 5-10 s after the cast. Berserk
  at 15:00. A taker past 30 yd never taunts (the trigger refuses), and Hand
  of Reckoning can miss (2 of 68 at 25n on `69c58383e`, no fallback).
- Every tank button but Frenzied Regeneration (1.5 s) and every taunt is
  off the global cooldown.
- The second winter: bots wait on the spurs at 46 yd; 11 members each fell
  through the floor 45-49 yd from C in two pulls, cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `69c58383e`** (10 pulls each, all wipes, 0 clean; furthest
phase, then the median of each pull's lowest point; best 38-39% at 25n, 69%
at 25h):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 1, phase two 8; 68% | phase two 3, phase one 7; 72% |
| B | phase three 4, phase two 5, first winter 1; 68% | first winter 2, phase one 8; 72% |
| C | phase three 4, phase two 6; 53% | phase two 2, first winter 4, phase one 4; 70% |

25n deaths: his melee 197, Raging Spirit melee 162, Soul Shriek 158, Infest
141, killed by him 71, Ice Burst 53, Shockwave 44; median 32 deaths, 9:38.
25h: his melee 195, Shambling melee 183 (6.1 a pull), Shockwave 168,
Infest 92, Raging Spirit melee 90, ghoul melee 66; median 32 deaths, 3:58.
His first swing killed the healers' paladin at 0:00 in 26 25n pulls (A 8,
B 8, C 10) and 17 25h (A 5, B 4, C 8): r31 fix 1.

**Open failures**, ranked by pulls missed on `69c58383e` (25n + 25h):

1. `308 plague` 41 (13, 28): 25h `stranded` by traps, 25n crowded off the
   pile by melee (fight model).
2. `add tank` 37 (12, 25): 25h Shambling melee 183, 18 of 104 Shamblings
   first on a non-tank; the free tank's cones on the healers (r31 fix 3).
3. `233c shriek` 27 (24, 3); `233b burst` 26 (19, 7); `229 squares` 23
   (25h); `233a frenzy` 22 (25h); `enrage` 18 (25h).
4. `healer split` 17 (14, 3), `valkyr drag` 16, `valkyr split` 13, `nitro`
   13, `valkyr drops` 11, `reaper cover` 10 (25n).
5. `defile spread` 9, `231 inferno`, `holder adds`, `lust`, `232 spurs`,
   `edge casters`, `227 p2 shield` 8 each, `side` 7, `reaper swap` 5 (25n,
   r31 fix 2), `228 redirects` 5, the rest 4 or fewer.
6. No guide line: the engage death (43 of 60, r31 fix 1); 25n takers dying
   in his haste (9 within 15 s of 172 takeovers); the second winter's falls.

**Fixes in place:**

- r1-r2: no non-tank on-attacker DoTs, healer target pickers or phase one
  Army; Shamblings taunted first, in the emerge's last 1.5 s.
- r3-r4: a per-Shambling brake; melee out of its 2 yd boundary.
- r5-r6: winter healers first in the tank cluster; DPS take a spirit only
  once settled 3 s. Work.
- r7 (33): phase two's leftover spirit north of the free tank. Partial.
- r8-r9 (47): Misdirection and Tricks on the holder; Infest shields. Work.
- guide (62), r10: stuns and Tranquilize on Enrage, reaper swap, a raid
  cooldown per Infest, Val'kyr split and push, phase three, soulstones,
  nitro, valkyr drag, edge casters.
- r11: AoE taunts never with him in reach; holder AoE held near Shamblings.
- r12-r17 (146, 159, 173, 174, 190, 192): Defile pre-spread, instant stuns
  on Enrage, the free tank's reach and trap re-latch, tank forms, trap
  walks, externals held for Soul Reaper, melee out of held cones. Hold.
- r18 (200): the cover hunter. r19 (218): the fetch of a far Shambling.
- animated (226-233), r20: cures held all fight, the pile on the free
  tank's adds, plague nitro. Work.
- r21-r23 (253): focus, the hold from 72%, its lead the raid's push time to
  70%. Work.
- r24 (277-279): focus from the pull holds at 25n, fails at 25h; the fetch
  from AT's side holds at 25h.
- r26 (288, 289, 226): focus from 75% at heroic, partial; the stand walk
  re-aims mid-walk, works; the pile spot clear of members, partial.
- r27 (192): the melee cone check to 22 yd, the boundary sweep round the
  bot, trap dodges off Shambling cones. Work.
- r28 on `3f864d085`: phase two tank healers hold the stack walk to heal;
  partial.
- r29 on `d4ae82a96`: decision 304 missed (1 of 7 takers under 70% with a
  button, takeover deaths 12, most at 73-100%), replaced by 314 in r30; the
  free tank's face spot: own hits past its victim 57 to 51, turns past 90°
  24 to 21; partial.
- r30 on `69c58383e` (decisions 307-315): 25h Shambling melee 13.4 to 6.1
  a pull, the first winter in 11 (2), takeover deaths 12 to 9; the squares
  cost the engage death and cones on the healers (r31); plague, first
  victims, buttons missed. Partial.
- r31: the engage seat, the reaper taker's reach, square 1 moved 5 yd
  away from AT (round 31 below). Untested.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase
  saved, and him out of the ranged's 30 yd reach.
- Focus from 80% at 25h (r22): saves the free tank in about 2 of 9 early
  deaths; killing the first Shambling before the second needs about 88%.
- A fixed 15 s hold lead (r22): holds of 60-128 s drained him through 70%
  with the next Shambling up.
- Braking the holder again (r23): he drains about the same braked or not.
- Raising the hold above 72% against `winter adds` (r26, reasoned): it
  shuts the push the same way the fixed lead did.
- A cure slack past jump reach (r27): the core's player reach is exactly
  10 yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Backing out the reach cap at its tripped line (r29-r31, reasoned): the
  extra own hits came from the face spot, then (r30) the healers' square,
  its Shamblings a median 6 yd from AT.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), phase two's
leftover spirits north of the spare tank (33), Infest shields (47), five
healers at 25 (61), the video guides (62), every difficulty unless heroic
only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218. The
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234).
Focus (253, 277, 288): while a Shambling lives DPS switch to it, from the
pull on normal, from 75% on heroic; nobody takes him under 72% until it
dies (lane may tune). The ranged focus walk (272). Within 10 yd of him the
free tank fetches from its AT side (279), kept at every difficulty (289).
Polishing goes on (287). Tank healers put the reaper taker first from 5 s
before the due Soul Reaper (304). Shared, outside this lane: Ritual of
Souls stops at the pull (305). No Shambling melee deaths (307): every phase
one plague to the pile, squares moved so a carrier reaches it before the
first tick (308, replacing 226's first two and 278); one tank healer per
tank in phase one, externals on the free tank holding 2+ Shamblings under a
line (lane may tune) or a Frenzied one (309); heroic: no 72% hold while the
free tank holds the only Shambling (310); no soulstone, battle res or
stand-in for a dead free tank (311); Misdirection and Tricks onto the free
tank at each emerge (312); the free tank's button on every reaper taunt,
none else from 15 s before unless under 40% (314, amends 304); its taunt
kept from 8 s before (315). Every mechanic is polished until bots do it in
every pull.

**Open questions:**

1. (r30, with the user; not built) `reaper swap` failed 10 of 30 at 25n on
   `d4ae82a96`, 5 on `69c58383e`; in iccn12 and iccn6 (`d4ae82a96`) the
   taker was on a Defile run (`ACTION_EMERGENCY + 4`) that kept its ticks
   until the window closed. Recommendation: rank the swap taunt above the
   Defile run (it is instant, off the global cooldown and moves nobody).
   The untried taunts were takers past 30 yd: fixed in r31 (fix 2).

**Watch next:** round 31's list.

## Round 31 (build `69c58383e`'s results, decision 307's set)

**Read:** round 30's first reports `w185-the-lich-king-25n-job1.md` and
`w185-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60 traces:
`--guide`, `--tanks`, `--plague`, `--shamblings`, `--adds`, `--redirects`,
`--shockwave` per pull; first deaths and their spots; each reaper swap miss
(taker distance, taunt casts and results, notes); stranded and crowded
plague carriers; the free tank's Shockwave hits by the hit bot's `lk.stand`,
against round 29's 25h traces (`w181`).

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and the plague; the
set is the user's (307-315).

**Verdicts on r30 (`69c58383e`, A/B/C alike unless named):**

- 25h Shambling melee 183 (under 200: met; 402); first winter 11 of 30
  (10: met; 2); Shamblings first on a non-tank 18 of 104 (at most 5:
  missed; 17 of 135), 25n 1 of 113.
- `308 plague` 13 and 28 pulls, 24 and 67 misses (at most 5 a size:
  missed); ticks on members 8 (at most 3: missed; 12); `229 squares` 23
  (at most 10: missed; 18).
- 25n takeovers with a button 98 of 172 (all but two: missed), deaths
  within 15 s 9 (at most 5: missed; 12); `reaper swap` 5 (at most 2:
  missed; 10; 6 before the reader fix).
- `--redirects`: 39 (25h) and 33 (25n) turns onto a window's recipient;
  not read per emerge.
- Back-outs: the 25h free tank died first in 0 (line 20) and 25n `reaper
  cover` 10 (line 12): 60% kept. `277 focus` 2 (line 5): 3 s settle kept.
  The free tank's own hits past its victim 86 (line 60; 326 casts made 51 on
  `d4ae82a96`, 234 made 86): tripped, but 57 hit square 1 with its
  Shamblings a median 6 yd from AT; Shockwave deaths 168 (line 280). Reach
  cap kept, the square moved (fix 3). 1 tick after a walk ran (line 3): far
  rule kept.

**Picked** (every difficulty):

1. The engage death (43 of 60; A 13, B 12, C 18): the healers' paladin,
   standing 6.6 yd from E on r30's square (174°, 32.5), took his first
   swing at 0:00 (icch3 Ichdba 66.9k at 0:00.004, him 7 yd off); r29's
   squares, 25 yd off, had none. `StandFor` (`Jobs/LichKingStands.cpp`):
   while he engages (out of combat, then up to 10 s until his victim is a
   tank) a group whose square centre is within 12 yd of E takes the free
   square, spread kept (`square <n> engage`).
2. `reaper swap` (25n): of 6 misses, iccn10 (Defile puddle exit to 33.6
   yd, taunt failed out of range, never retried), iccn7 (Defile run to 30.9
   yd, taunted 4.2 s late), iccn23 and iccn3 (`p2 drag leftover`/`free`
   walks to 39.5 and 34.7 yd) were takers past 30 yd, where the trigger
   refuses; iccn21 twice a resisted Hand of Reckoning from 5-6 yd; iccn19 a
   Val'kyr-carried spare (reader). `UpdateBot` (`Jobs/LichKingWalks.cpp`):
   while `IsLkReaperTauntKept`, the free tank's stack spot past 25 yd from
   him moves to 25 yd on that line (it steers its Defile and puddle exits
   too), unless off the platform or in a puddle (`lk.stack` adds `reaper`).
   Reader: `reaper swap` counts a spare only alive and on `lk.tank` 1 or 2.
3. The free tank's cones (25h): its own hits past its victim 86, 71 on
   `square` bots, 57 on square 1 (r29: 13 of 51). `SQUARES[0]` (174°, 32.5)
   to (181.5°, 34.9) = (468.74, -2125.57), 5.0 yd straight off AT: 23.4 yd
   from AT, 15.4 from him, 4.2 from E (fix 1 covers the engage). Navprobe
   pending, as for r30's squares. Reader `SQUARES` follows.

**Not picked:** `308 plague` (25h trap routing, 25n melee off the adds'
sides: for later), `233c shriek`, `233b burst`, `healer split`, the
resisted Hand of Reckoning (2), question 1 (with the user).

**Retunes and back-outs:**

- Square 1 at (181.5°, 34.9): back to (174°, 32.5) if 25h ticks on members
  rise over 8 (8) or `308 plague` 25n misses over 24 (24).
- The reaper reach at 25 yd: to 27 if 25n Defile deaths rise over 25 (19).
- The engage seat's 12 yd and 10 s: to the intro only if a healer dies to
  his melee before 0:10 in over 2 pulls a size.

**Next window must show:** no death before 0:05 (43 of 60), `square 4
engage` on the healers at the engage; the 25h free tank's own Shockwave
hits past its victim at most 40 (86), at most 10 on square 1 (57); 25n
`reaper swap` at most 2 (5), `lk.stack` `reaper` on takers that drifted;
25h Shambling melee still under 200 (183), the first winter in 10 or more
(11); takeover deaths at most 5 (9); `229 squares` at most 15 (23).

**For later:** `308 plague` stranded carriers at 25h (a walk round a trap's
circle) and melee crowding the adds' sides at 25n; a Righteous Defense on
the holder after a resisted reaper taunt; `233c shriek`; a walk round a trap
for square stands; the second winter's falls.

**Questions:** 1 (State).

Shared code: none.
