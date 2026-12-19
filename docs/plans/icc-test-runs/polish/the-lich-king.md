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
and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32); `enrage` (r18)
stays waived. Round 32's build is untested: the newest results are
`56e84e0b1`'s (round 31's build).

**Fight model** (builds `71cd04ca2` to `56e84e0b1`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6); at the
  engage he swings at his first victim (top threat) at once if in reach
  (r30's healers, 6.6 yd off: a death at 0:00 in 43 of 60; none before 0:23
  with r31's engage seat).
- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him. Squares: healers at (181.5°, 34.9), 23.4 yd from AT, 15.4
  from him, 4.2 from E (the spare while he engages); ranged at (213°, 18.5)
  and (195.6°, 28.3), 30.3 and 27.2 yd from AT; the spare (213°, 35.5) 39.2
  yd, 22.3 from E. Ghouls spawn beside him at 10 s then every 30 s;
  Shamblings in front of him, 1-30 yd out, summoned at about 0:16, 1:16,
  2:16, 3:16, out 5 s later, a median 28 yd from AT, 44-57 yd at 25h once
  traps move him. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank; heal threat sends an
  untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°: the 137° one (473.65,
  -2096.70) is 11.2 yd from AT on a 129° heading; the 223° one sits behind
  squares 2 and 4.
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

**Compositions on `56e84e0b1`** (10 pulls each, all wipes, 0 clean; furthest
phase, then the median of each pull's lowest point; best 38-39% at 25n, 69%
at 25h):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 2, phase two 7; 49% | phase two 3, first winter 4, phase one 3; 70% |
| B | phase three 3, second winter 1, phase two 6; 56% | phase two 1, phase one 9; 74% |
| C | phase three 2, phase two 8; 66% | phase two 1, first winter 3, phase one 6; 72% |

25n deaths: his melee 211, Raging Spirit melee 190, Soul Shriek 160, Infest
146, Remorseless Winter 71, killed by him 43, Shockwave 18; median 32
deaths, 9:08. 25h: Shambling melee 235 (7.8 a pull), Shockwave 164, his
melee 140, Remorseless Winter 89, ghoul melee 74, Raging Spirit melee 62;
median 32.5 deaths, 4:19. No death before 0:23.

**Open failures**, ranked by pulls missed on `56e84e0b1` (25n + 25h):

1. `308 plague` 41 (13, 28; 18 of 202 and 85 of 198 plagues): 25h
   `stranded` by traps, 25n crowded off the pile (Q1).
2. `add tank` 30 (7, 23): 25h Shambling melee 235; the free tank's cones
   (r32 fix 1).
3. `233c shriek` 31 (28, 3); `233a frenzy` 26 (25h); `233b burst` 24 (16,
   8); `nitro` 20 (13, 7); `229 squares` 19 (25h); `enrage` 15 (25h);
   `healer split` 15 (14, 1).
4. 25n `valkyr split`, `valkyr drag` 14, `reaper cover` 13, `valkyr drops`
   11, `edge casters`, `227 p2 shield` 10; then 8 or fewer, `reaper swap` 3
   (25n; 2 by the r32 reader).
5. No guide line: 25n takers dying within 15 s of a takeover (14 of 169);
   the second winter's falls.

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
- r29 on `d4ae82a96`: decision 304 missed, replaced by 314 in r30; the free
  tank's face spot: own hits past its victim 57 to 51; partial.
- r30 on `69c58383e` (decisions 307-315): 25h Shambling melee 13.4 to 6.1
  a pull, the first winter in 11 (2); plague, first victims, buttons
  missed. Partial.
- r31 on `56e84e0b1`: the engage seat works (43 deaths at 0:00 to none
  before 0:23); the reaper reach holds (no taker past 30 yd); square 1's
  move: free tank hits on it 57 to 26, past its victim 86 to 75. Partial.
- r32: decisions 321 (the shard facing) and 319 (the swap taunt over the
  Defile run), the ghoul line (round 32 below). Untested.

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
- Shamblings faced outward from C (r12-r31): at AT the front points at the
  raid; the shard facing (321) replaces it.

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
kept from 8 s before (315). The swap taunt over the Defile run (319); the
free tank turns its Shamblings' front off the raid, into the nearest ice
shard (321). Every mechanic is polished until bots do it in every pull.

**Open questions** (`facts/the-lich-king-video.md`, with the user, not
built), each recommending b: Q1 the raid's phase one spot (b: one group
about 10 yd from the pile, once the shard facing holds); Q2 who kills 25h
Shamblings (b: the plague, DPS on him, no 72% hold, only after Q1 b); Q3
phase two's leftover spirit (b: beside him, Shriek off the stack, cleaved).

**Watch next:** round 32's list.

## Round 32 (build `56e84e0b1`'s results, decisions 319 and 321)

**Read:** round 31's first reports `w188-the-lich-king-25n-job1.md` and
`w188-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60 traces:
`--guide` and `--shockwave` per pull; the free tank's hits by the hit bot's
`lk.stand` and its own; each cast replayed faced exactly into the 137°
shard; each reaper swap miss; takeovers; plague misses; Frenzy answers.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank`; the set is the
user's (319, 321).

**Verdicts on r31 (`56e84e0b1`):**

- Fix 1, the engage seat: `square 4 engage` in 60 of 60; no death before
  0:23 (none before 0:05: met; 43 of 60).
- Fix 2, the reaper reach: no taker past 30 yd off a stack walk; 25n
  `reaper swap` 3 (at most 2: missed; 5): iccn16 7:23.7 a taker on a Defile
  run and puddle exit to about 40 yd; iccn21 5:41.2 Growl 4.5 s late from
  16-18 yd, ready, no Defile, the trigger never active, the taker at (44°,
  38.9) beside the 43° shard (inference: line of sight); iccn24 9:05.5 the
  second winter 1.07 s later (reader, fixed).
- Fix 3, square 1: the 25h free tank's own hits past its victim 75 (at
  most 40: missed; 86), on square 1 26 (at most 10: missed; 57); 25n 17,
  all square 1 healers 18-22 yd off under `addtank face` turned 30-41°;
  25n Shockwave deaths 18 (44).
- 25h Shambling melee 235 (under 200: missed; 183); first winter 12 (10:
  met; 11); 25n takeover deaths 14 of 169 (at most 5: missed; 9 of 172);
  `229 squares` 19 (at most 15: missed; 23).
- Back-outs: square 1 kept (25h member ticks 7, line 8; 25n plague misses
  18, line 24); the reaper reach kept (25n Defile deaths 13, line 25); the
  engage seat kept (no death before 0:10).

**Picked** (every difficulty):

1. Decision 321 (video fix a2): 25h free tank casts 268, hits by its note
   `addtank face` 41, `addtank reach` 15 (3 casts), `addtank` 12. Causes:
   the face spot 2.5 yd past the adds, re-latched only on a 2 yd move
   (iccn2 0:27-0:39: an add sliding 1.3 yd, the cone turned 30-41°), with
   outward at 140° about 28° from square 1; icch29 1:21.7 square 3's trap
   dodge put healers behind an add while the tank stood inward on a reach
   walk, and its face walk turned the cone onto them (9 hits); trap sweeps
   moving squares to 156-163°. Each cast faced exactly into the shard: 25n
   members in the cone 20 to 0, 25h 59 to 34 (20 melee the boundary step
   moves, 11 healers and 2 ranged in squares, 1 holder). `AddTankStand`
   (`Jobs/LichKingStands.cpp`): the free tank 4 yd past its held
   Shamblings' foremost on the line from their centre to the 137° shard
   (`ADD_SHARD`), never within 5 yd of its centre; re-latched at 0.5 yd
   while its Shambling faces over 15° off its shard line. Trap dodges,
   re-latches and sweeps pick within 20° of that line, keep within 30°
   (`FacesShard`). Melee boundary steps and trap dodges also avoid the
   cone toward the shard of a Shambling the free tank or stand-in holds
   within 8 yd of AT (`TurnsToShard`, `Jobs/LichKingWalks.cpp`). Reader:
   `--shockwave` turns read off the line to the shard (r31 by that line:
   25h 51 of 268 past 45°, 18 past 90°; 25n 9 of 109, 0).
2. Decision 319: node `icc lich king reaper taunt` (`ACTION_EMERGENCY +
   4.5`, over the Defile run's + 4) runs the taunt action only for an
   elected reaper taunt (`IsLkReaperTauntDue`, `Jobs/LichKingTanks.cpp`);
   past 30 yd it still refuses. Reader: `reaper swap` leaves out a Soul
   Reaper whose 3 s reach a phase step (iccn24 8 of 8 now); test.
3. Video fix a1: the boss doc's stale ghoul cleave lines.

**Not picked:** `308 plague` (with Q1); `233c shriek`, `233b burst` (25n
phase two, with Q3); `233a frenzy` (12 of 14 sampled 25h Frenzies drew no
button, spent earlier, e.g. Survival Instincts 1:35 then Frenzies
1:46-2:39; creature auras aren't traced, so stun holds can't be read); the
reach walk's cones (15 hits, 3 casts); iccn21's shard line of sight (one
pull); 25n takeover deaths; Q1-Q3.

**Retunes and back-outs:**

- The face spot 4 yd past the foremost Shambling (was 2.5 past the
  farthest from C): to 2.5 if the 25h free tank's stand moves issued rise
  over 1430 (715) or refused over 52 (26).
- Pick within 20°, keep within 30° of the shard line (were 45° and 70° off
  the line from C): to 30° and 45° if 25h free tank casts past 45° off the
  shard line stay over 25 (51).
- Re-latch at 0.5 yd past a 15° turn (else 2 yd): to 2 yd if 25n stand
  moves refused rise over 10 (0).
- The shard clearance 5 yd from its centre: navprobe decides.

**Next window must show:** 25h free tank casts past 45° off the shard line
at most 20 (51), past 90° at most 5 (18); its own hits past its victim at
most 40 (75), at most 10 on squares (square 1 26); 25n at most 5 (17); 25h
Shockwave deaths under 120 (164); 25h Shambling melee under 200 (235); 25n
`reaper swap` at most 2 (2), none on a Defile run in taunt range; the
engage seat still clear before 0:05.

**Navprobe:** the face spot with Shamblings at AT, about 4 yd from AT
toward the shard, (138.7°, 33.9) = (478.13, -2102.27), moving with them,
never within 5 yd of the shard at (137°, 41) = (473.65, -2096.70), a GO.

**For later:** `308 plague` stranded and crowded carriers (Q1); Frenzy
buttons and stun holds; the reach walk's cones; a Righteous Defense on the
holder after a resisted reaper taunt; 25n takers dying in his haste; a
walk round a trap for square stands; the second winter's falls.

**Questions:** Q1-Q3 (State).

Shared code: none.
