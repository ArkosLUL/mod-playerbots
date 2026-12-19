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
(picked r21-r23), `226 plague` (r20, r22, r24, r26, r27) and `add tank` (192;
r13-r15, r17, r19, r20, r24, r27, r28); `enrage` (r18) stays waived. Round
28's build is untested: the newest results are `add6f2e78`'s.

**Fight model** (builds `71cd04ca2` to `add6f2e78`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him, ranged and healers on four squares at 195-230°, 18.5-35.5
  yd, 27-41 yd from AT; S2 and S3 sit 41.4 and 39.2 yd from AT, past every
  caster's 30 yd. Ghouls spawn beside him at 10 s then every 30 s;
  Shamblings in front of him, 1-30 yd out, summoned at about 0:16, 1:16,
  2:16, 3:16, out 5 s later, a median 28 yd from AT, 44-57 yd at 25h once
  traps move him (the far ones at 270-300°, across C from AT). Each is in
  zone combat from its spawn, passive 5 s, then attacks its top threat, else
  a random non-tank; heal threat sends an untaunted one to a healer.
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
  Plague Siphon stack.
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
  its spirit's 11-13k (a bear holder of about 78k died 3.8 s in, iccn21);
  the tanks take a median 113k in 8 s.
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. First Soul Reaper about 100 s after the
  first winter starts, about 37-44 s into phase two; the free tank's taunt
  for it lands while a leftover spirit still hits it. Berserk at 15:00.
- The second winter: bots wait on the spurs at 46 yd; in iccn25 and iccn28
  (`ba5375e96`) 11 members each fell through the floor 45-49 yd from C,
  cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `add6f2e78`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 3, phase two 7; 39%, 65% | first winter 1, phase one 9; 70%, 72% |
| B | phase three 1, phase two 8, first winter 1; 39%, 67% | phase one 10; 71%, 73% |
| C | phase three 3, second winter 1, phase two 6; 39%, 66% | phase one 10; 70%, 72% |

25n deaths: his melee 284, Raging Spirit melee 202, Soul Shriek 132, Infest
109, killed by him 43, Remorseless Winter 37, Ice Burst 30, Shambling melee
19, Soul Reaper 18, Defile 14, Shockwave 8; median 31 deaths, 8:31. 25h:
Shambling melee 399, Shockwave 218, his melee 146, Infest 84, ghoul melee
80, Remorseless Winter 16, Necrotic Plague 12; median 33 deaths, 4:03.

**Open failures**, ranked by pulls missed on `add6f2e78` (25n + 25h):

1. `add tank` 32 (25n 2, 25h 30): 25h hits past the victim 185, 114 of them
   with the free tank dead (it dies at 1:47-4:56 under 2-4 Shamblings, to
   their melee; paladin free tanks often offered no button), 34 from its own
   casts, 37 on non-tanks and the holder with it alive. Every emerge whose
   reach walk passed the 12 yd held cap went untaunted (12 of 12, 9 to
   healers); r28 raises the cap.
2. `233c shriek` 26 (25n): the leftover spirit outward of the free tank,
   melee `p2 spirit` just behind a spirit, `p2 drag` cones in the Val'kyr
   drag, a spirit on the holder near C aimed through the raid.
3. `226 plague` 24 (25n 6, 25h 18): 25h later plagues ending by an add.
4. `enrage` 24 (25n 1, 25h 23): 52 open at 25h, most after both hunters
   died, about 17 with one alive.
5. `healer split` 21 (25n 13, 25h 8).
6. `229 squares` 20 (25h): square stands a nearby trap holds bots off.
7. `233b burst` 18, `valkyr drag` 17, `233a frenzy` 17 (25h: the free tank's
   buttons spent), `reaper cover` 13, `valkyr split` 10, `holder adds` 10,
   `nitro` 9, `valkyr drops` 9.
8. `lust` 7, `edge casters` 7, `232 spurs` 6, `ghouls` 6, `reaper swap` 5,
   `side` 5, `defile spread` 5, `tanks` 5, `277 focus` 4, `edge walk` 4,
   `228 redirects` 4, `227 p2 shield` 3, the rest 2 or fewer.
9. No guide line: 25n a tank dead within 11 s of phase two's start in 7 of
   29 pulls (r28 fix); the free tank taking the first Soul Reaper at 35-69%
   with a leftover spirit on it (died in iccn23, 10, 19, 8; question 1);
   ghoul melee at 25h; the second winter's falls.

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
- r24 (277-279): focus from the pull holds at 25n, fails at 25h; far pile
  carriers isolate, works; the fetch from AT's side holds at 25h.
- r26 (288, 289, 226): focus from 75% at heroic, partial; the stand walk
  re-aims mid-walk, works; the pile spot clear of members, partial.
- r27 (192) on `add6f2e78`: the melee cone check to 22 yd, the boundary
  sweep round the bot, trap dodges off Shambling cones: work (25h the free
  tank's hits past the victim 71 to 34, on melee 59 to 14, trap `hold` 33
  to 2, Shockwave deaths 294 to 218); `226 plague` by the jump aura: 25n 6
  (met), 25h 18 (missed, at most 14).
- r28: phase two tank healers hold the stack walk to heal, stopping one in
  flight, except in the edge set; the free tank's reach walk while holding a
  Shambling capped at 28 yd (was 12). Untested.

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

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), phase two's
leftover spirits north of the spare tank (33), Infest shields (47), five
healers at 25 (61), the video guides (62), every difficulty unless heroic
only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218. The
animated guide (225): the first two phase one plagues on the add pile,
later ones away from everyone (226); 227-233; 33, 47, 146, 200, 218 lane
may tune (234). Focus (253, 277, 288): while a Shambling lives DPS switch
to it, from the pull on normal, from 75% on heroic; nobody takes him under
72% until it dies (lane may tune). The ranged focus walk (272). A far pile
carrier isolates (278). Within 10 yd of him the free tank fetches from its
AT side (279), kept at every difficulty (289). Polishing goes on (287).
Every mechanic is polished until bots do it in every pull.

**Open questions:**

1. The free tank's first Soul Reaper taunt at 25n lands at 35-69% health
   with a leftover spirit still on it (iccn23 41%, iccn10 45%, iccn19 35%,
   each died); later swaps come at about 100%. Recommendation: the free
   tank takes its defensive with the reaper taunt when under 70% (the
   holder's line), and the tank healers put it first from 5 s before the
   due Soul Reaper.

**Watch next:** round 28's list.

## Round 28 (build `add6f2e78`)

**Read:** round 27's first reports `w175-the-lich-king-25n-job1.md` and
`w175-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide` per pull; `--shockwave`, `--shamblings`, `--focus` and
`--traps` at 25h, `--adds` at 25h; `--shriek`, `--spirits`, `--phases` and
`--tanks` at 25n; Shockwave hits past the victim by the free tank's state;
each emerge against the free tank's held Shambling and reach walk; tank
deaths, damage and healing in phase two's first seconds; the free tank's
health at each reaper taunt.

**Deaths:** State's table and lists.

**Stop rules:** 192 waives stuck for `add tank`; the phase two tank deaths
are a first pick.

**Verdicts on r27:** the free tank's cone fixes work at 25h (all three
comps, median lows 72-73%, within the back-out's 75%): its hits past the
victim 71 to 34, on melee 59 to 14 (met, under 20), melee in trap `hold`
33 to 2 (missed, 0), Shockwave deaths 294 to 218 (met, under 250); `add
tank` still 30 of 30 from the free tank dying and missed emerges. 25n
`add tank` 2, Shockwave deaths 8 (both met); 25n median lows 65-67%, under
the 70% back-out. Trap hits 5 in 30 25h pulls (at most 2 a pull), no
back-out. `226 plague` by the jump aura: 25n 6 (met), 25h 18 (missed).
`229 squares` 20 (missed, at most 17).

**Picked:**

1. 25n tank deaths early in phase two (7 of 29 pulls within 11 s: iccn29
   +1.6 s, iccn21 +3.8, iccn26 +4.1, iccn12 +5.5, iccn13 +5.9, iccn11 +6.2,
   iccn1 +10.3). iccn21 (`631_23_the-lich-king_1797684021`): at 5:18.4
   every healer started an `icc lich king stack` walk from its square; the
   bear holder took his 30k swings and spirit hits of 11-13k, got 14k
   healing and died at 5:22.16; one tank healer cast Sacred Shield on the
   free tank meanwhile. The stack node (`LichKingDefinition.cpp:83`, RAID
   + 3) outranks the split heal (`:87`, RAID + 1.5), so the walk wins every
   tick the tank is low. Tank healers healed the tanks 9-102k (median 33k)
   of a median 113k taken in the first 8 s. Fix (every difficulty and
   size): `IsLkTankHealDue` (`Jobs/LichKingHealers.cpp:210`), a tank healer
   whose split heal has a tank under the almost-full threshold (92% here,
   `AC_PLAYERBOTS_ALMOST_FULL_HEALTH`) in heal reach; in phase two it
   holds the plain stack walk (`Jobs/LichKingWalks.cpp:689`, `lk.stack`
   ending ` heal`). Defile, Val'kyr, edge and spirit walks run first and
   are untouched; a tank past heal reach releases the walk.
2. `add tank` at 25h, missed emerges while the free tank holds a Shambling:
   by the reach walk needed, up to 12 yd 5 of 56 missed, 12-20 yd 4 of 4,
   20-28 yd 5 of 5, past 28 yd 3 of 3; the missed ones went to healers 9,
   melee 3, ranged 2. icch16 (`631_47_the-lich-king_1797684096`): Shambling
   730 rose at (277°, 17), 51 yd from the free tank, went to a melee then
   the holder, whose Shockwave at 1:40.44 killed 9; the free tank taunted
   only at 1:35.7. `AddTankReach` (`Jobs/LichKingStands.cpp:221`) dropped
   the walk past `REACH_WALK_HELD`. Retune: 12 to 28 yd (`:44`), covering 9
   of the 12.
3. Reader: `--tanks` ends with phase two's pickup line (tank deaths within
   15 s, the tanks' damage taken and the tank healers' healing on them in
   8 s, tank healers holding to heal); tests.
4. Review: the hold dropped the walk but not its spline, so a healer whose
   walk began before a tank was in reach and low walked on, refused
   cast-time heals (iccn21 both walked from +0.1 s, due from +1.3 s;
   iccn13 one from +0.2, due +0.6). The split heal now stops a held
   healer and clears its booking (`Classes/LichKingActions.cpp`). The edge
   set (43-40%) skips the hold: within heal reach of the holder 37 yd out,
   held healers would wait near C for the second winter's run. In phase
   two a tank sits under 92% in about half the snapshots (12 25n pulls), so
   held healers lag set moves; watch `valkyr drops` and second winter
   deaths.

**Not picked:** the free tank's first Soul Reaper taunt at low health
(question 1); `233c shriek`'s four causes; `enrage` (hunters dead);
`233a frenzy` (buttons spent); `226 plague` at 25h; `229 squares`.

**Retunes and back-outs:**

- The 28 yd held cap: back out to 12 if the 25h free tank's own Shockwave
  hits past the victim rise over 50 (34), hits on the holder over 40
  (about 30), or 25n `add tank` over 4 (2).
- The heal hold is a bug fix; back it out if 25n Soul Shriek deaths rise
  over 170 (132) with tank healers among the first dead in phase two.

**Next window must show:** 25n the `--tanks` pickup line with a tank death
within 15 s in at most 2 of the pulls reaching phase two (7 of 29), the
tank healers' healing on the tanks in 8 s a median over 60k (33k), and
`heal` holds seen; 25h emerges missed with a reach walk past 12 yd at most
3 (12), hits past the victim on non-tanks and the holder with the free tank
alive under 30 (37); the r27 gains kept (free tank's hits at most 50).

**For later:** the 25h free tank dying under 2-4 Shamblings; `233c
shriek`; a walk round a trap for square stands; the second winter's falls.

**Questions:** 1 (State).

Shared code: none.
