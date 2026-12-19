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
stays waived. Round 30's build is untested: the newest results are
`d4ae82a96`'s (round 29's build).

**Fight model** (builds `71cd04ca2` to `d4ae82a96`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him. Squares from r30: healers at (174°, 32.5), 18.4 yd from
  AT and 13.2 from him; ranged at (213°, 18.5) and (195.6°, 28.3), 30.3 and
  27.2 yd from AT; the spare (213°, 35.5) 39.2 yd (r29 and before: healers
  at (213°, 18.5), ranged at 41.4 and 39.2 yd). Ghouls spawn beside him at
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
  of the tick, so the pile is in reach from about 35 yd; allowed walks
  delivered in a median 0.8-1.0 s (max 2.6 s) on `d4ae82a96`.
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
  at 15:00.
- Every tank button but Frenzied Regeneration (1.5 s) and every taunt is
  off the global cooldown.
- The second winter: bots wait on the spurs at 46 yd; in iccn25 and iccn28
  (`ba5375e96`) 11 members each fell through the floor 45-49 yd from C,
  cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `d4ae82a96`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 3, phase two 6; 39%, 54% | first winter 1, phase one 9; 70%, 72% |
| B | phase three 2, second winter 2, phase two 6; 39%, 56% | first winter 1, phase one 9; 69%, 72% |
| C | phase three 3, second winter 1, phase two 6; 39%, 45% | phase one 10; 71%, 72% |

25n deaths: his melee 228, Raging Spirit melee 181, Soul Shriek 169, Infest
124, killed by him 80, Pain and Suffering 41, Remorseless Winter 34, Defile
21, Ice Burst 20, Soul Reaper 19, Shambling melee 18 (9 pulls); median 32
deaths, 11:35. 25h: Shambling melee 402 (30 pulls), Shockwave 231, his melee
121, ghoul melee 106, Infest 41, Remorseless Winter 17, Necrotic Plague 8;
median 33 deaths, 4:05.

**Open failures**, ranked by pulls missed on `d4ae82a96` (25n + 25h):

1. `233c shriek` 30 (25n): the first winter's spirits; phase two's leftover
   spirit, melee behind a spirit, cones in the Val'kyr drag.
2. `add tank` 28 (25h): Shambling melee 402, 17 of 135 25h Shamblings first
   on a non-tank with the free tank alive (22-54 yd off at 3.5 s); the r30
   set (decision 307) answers it.
3. `healer split` 23 (25n 15, 25h 8); `enrage` 22 (25h, after the hunters
   die); `226 plague` 21 (25n 5, 25h 16; now `308 plague`, r30).
4. `valkyr drag` 18, `valkyr drops` 17, `valkyr split` 14 (25n); `229
   squares` 18 (25h; squares moved r30); `233a frenzy` 17 (25h).
5. `233b burst` 16, `ghouls` 13 (25h), `reaper cover` 12, `edge casters`
   11, `reaper swap` 10 (25n; 2 before; question 1).
6. `232 spurs` 8, `edge walk` 7, `228 redirects` 8, `push` 6, `lust` 6,
   `side` 5, `holder adds` 7, `defile` 5, the rest 4 or fewer.
7. No guide line: 25n Soul Reaper takers dying in his haste (12 within
   15 s of 223 takeovers); the second winter's falls.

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
- r30: decisions 307-315 (round 30 below). Untested.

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
- Backing out the reach cap at its tripped line (r29, r30, reasoned): the
  extra own hits came from the face spot; decision 307's fix raises it.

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

1. `reaper swap` failed 10 of 30 at 25n (2 before), 9 at the first Soul
   Reaper. In 5 the `reaper` duty was named but no taunt was tried (no taunt
   in the 15-73 s before, no taunt DR on him); in iccn12 and iccn6 the taker
   was on a Defile run (`ACTION_EMERGENCY + 4`) that kept its ticks until
   the window closed. Recommendation: rank the swap taunt above the Defile
   run (it is instant, off the global cooldown and moves nobody), and trace
   why the taunt trigger refuses in the other five.

**Watch next:** round 30's list.

## Round 30 (build `d4ae82a96`'s results, decision 307's set)

**Read:** round 29's first reports `w181-the-lich-king-25n-job1.md` and
`w181-the-lich-king-25h-job2.md` (30 pulls each), the facts in
`facts/the-lich-king-shambling.md`. Scratch on the 60 traces: `--guide`,
`--tanks`, `--plague`, `--shockwave` per pull; reaper swaps (taker distance,
last taunt, DR, cast within 3 s); plague carriers' distance to the nearest
pile add at landing, walk times, ticks and the nearest curer; each
Shambling's first victim with the free tank's distance 3.5 s after its
spawn; a search for a square within a run of the pile, 11 yd off him, clear
of held cones and the squares kept.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and the plague; the
set is the user's (307-315).

**Verdicts on r29 (`d4ae82a96`):**

- 304 (25n, 223 takeovers): takers under 70% with a button 1 of 7 (all but
  one: missed), deaths within 15 s 12 (at most 5: missed; 11), tank healers
  on the first taker a median 9k (over 20k: missed; 10k). Most deaths came
  at 73-100% with no button (Icnnam 100%, Vampiric Blood, died at +5.5 s):
  314 replaces the 70% line.
- Face spot (25h): the free tank's own hits past its victim 51 (at most 34:
  missed; 57), turns past 90° 21 (at most 5: missed; 24), Shockwave deaths
  231 (under 280). Kept.
- `reaper swap` 10 (at most 2: missed): question 1.

**Picked** (every difficulty unless named):

1. 308 (`Jobs/LichKingPlague.cpp`): 25n first steps isolate 187 of 235, 25h
   178; 12 ticks on members, 9 with no curer within 30 yd (icch22 free tank
   Ichxam 466k at 5.0 s, curer 31.7 yd; healers' S1 sat 30.3 yd from AT).
   `PileBound` takes every phase one plague; `FarFromPile` isolates only a
   carrier whose distance less jump reach and the add's reach exceeds its
   run to 1.5 s before the tick; isolation spots within 27 yd of a curer
   while one exists. `SQUARES` (`Jobs/LichKingStands.cpp`): healers (174°,
   32.5), ranged (213°, 18.5) and (195.6°, 28.3), spare (213°, 35.5); (230.4°,
   28.3) dropped. Navprobe pending.
2. 309 (`Jobs/LichKingHealers.cpp` `tankHealerOf`): with two tank healers in
   phase one the first (a paladin, Beacon on the holder) heals only the free
   tank, the second only the holder. `AssignReaperExternal`: the free tank
   holding 2 Shamblings under 60% or a Frenzied one, ahead of a low holder;
   Divine Sacrifice from a paladin in its party within 30 yd added last.
3. Fix 3 (`GetLkTankDefensive`): its own button on 3 Shamblings, or 2
   under 60%.
4. 310 (`UpdateFocus`): heroic, no hold while none lives or the free tank
   holds the only one.
5. 312: node `icc lich king shambling redirect` (`ACTION_RAID + 4.25`):
   Misdirection or Tricks onto the free tank from 1.5 s before each emerge
   to 10 s after, charges shot at that Shambling.
6. 314, 315 (`ReaperKept`): the reaper taunt's button at any health (bots
   and the human call); from 15 s before the due Soul Reaper the taker's
   other buttons only under 40%; from 8 s before no spirit or siphon taunt.
7. Fix 2 (`State/LichKingTick.cpp` `addTanked`): a Shambling is killable
   (focus, brake, splash) 3 s after its first tank victim.
8. Fix 1: a spell triggering an area spell (Mind Sear) counts as splash;
   node `icc lich king splash stop` (`ACTION_RAID + 9.25`) breaks a running
   area channel whose radius plus 3 yd reaches an unheld Shambling.
9. Fix 5: `REACH_WALK_HELD` 28 to 35 yd, the reach walk forced and never
   rested.
10. 311: nothing built. Reader: `308 plague` (every plague onto an add, onto
    nobody past 35 yd), new `SQUARES`; tests.

**Not picked:** `233c shriek`, `healer split`, `enrage`, `valkyr drag`, the
five untried swap taunts (question 1).

**Retunes and back-outs:**

- 60% load line (309, fix 3): to 70% if the 25h free tank still dies first
  in over 20 of 30 with no external on it; to 50% if 25n `reaper cover`
  rises over 12 (12).
- 3 s settle: to 1.5 s if 25h `277 focus` misses rise over 5 (2).
- 35 yd reach cap: back to 28 if the 25h free tank's own hits past its
  victim rise over 60 (51) or Shockwave deaths over 280 (231).
- The far rule's 0.5 s lag: to 1 s if over 3 carriers whose walk ran take
  a tick.

**Next window must show:** 25h Shambling melee under 200 (402), Shambling
first victims off a tank with the free tank alive at most 5 (17 of 135),
`308 plague` misses at most 5 per size, ticks on members at most 3 (12),
`229 squares` at most 10 (18), the first winter in 10 of 30 (2);
`--redirects` a window on the free tank at each emerge with a hunter or
rogue alive; 25n takeovers with a button at the taunt in all but two and
deaths within 15 s at most 5 (12), `reaper swap` at most 2 (10).

**For later:** `233c shriek`; a walk round a trap for square stands; the
second winter's falls.

**Questions:** 1 (State).

**Review fixes:** the splash stop and the triggered-area test count only enemy area effects (they
cut Divine Hymn and Tranquility, the Infest covers); a trap walk replaces a booked move (the forced
reach walk held it up to 5 s); the human free tank is called under the load; `--plague` ticks count
jumped plagues (icch22's 466k was one, unlisted before).

Shared code: none.
