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
r13-r15, r17, r19, r20, r24, r27); `enrage` (r18) stays waived. Round 27's
build is untested: the newest results are `241489236`'s.

**Fight model** (builds `71cd04ca2` to `241489236`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him, ranged and healers on four squares at 195-230°, 18.5-35.5
  yd, 27-41 yd from AT; S2 and S3 sit 41.4 and 39.2 yd from AT, past every
  caster's 30 yd. Ghouls spawn beside him at 10 s then every 30 s;
  Shamblings in front of him, 1-30 yd out, summoned at about 0:16, 1:16,
  2:16, 3:16, out 5 s later, a median 28 yd from AT, 44-57 yd at 25h once
  traps move him. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel): a crossing during a summon brings the new Shambling into
  the winter.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. The
  raid pushes him about 7.5 s a percent at 25n, 10-11 s at 25h. With every
  DPS on it from its emerge a Shambling dies a median 39-45 s after its
  first victim at 25n, 60-86 s at 25h, past the 60 s between summons. Under
  the hold he drains a median 0.02% a second at 25n (0.008-0.057; DoTs,
  pets, the holder about 0.003), 0.002-0.014 at 25h. With DPS on him until
  75%, 75% came at about 1:40 at 25n, 2:05-2:56 at 25h.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  (expiry or death adds one) to the nearest unit in reach: a player 10 yd
  3D, an add 10 yd from its combat reach in 2D, measured at the removal, so
  a member walking in during the cure's cast catches it. A carrier lands
  before the state tick lists it. Each removal gives him a Plague Siphon
  stack.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands: a 104° cone (90°
  at 10n) to about 20 yd plus anyone within 2 yd of its centre. A victim
  change mid-cast turns the cone. A stun cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, refused within the
  target's melee range.
- Shadow Traps (25h): arm after 5 s, trigger at 3 yd, knock back everyone
  within 10 yd, one every 15.5 s, near AT, the free tank's reach spot, L1
  and between the squares and the pile.
- Infest at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) every 20 s; Soul Shriek turns
  on the raid wherever a spirit tank walks through its spirit, and on phase
  two's walk in.
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. First Soul Reaper about 100 s after the
  first winter starts. Berserk at 15:00 (47008).
- The second winter: bots wait on the spurs at 46 yd; in iccn25 and iccn28
  (`ba5375e96`) 11 members each fell through the floor 45-49 yd from C,
  cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (distance over speed, up to 5 s): the `wait` refusals in
  trace `move` records.

**Compositions on `241489236`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 3, phase two 7; 38%, 55% | first winter 1, phase one 9; 70%, 72% |
| B | phase two 10; 56%, 65% | phase one 10; 71%, 73% |
| C | second winter 2, phase two 8; 39%, 68% | phase one 10; 71%, 72% |

25n deaths: his melee 345, Raging Spirit melee 191, Soul Shriek 138, Infest
101, Ice Burst 38, Remorseless Winter 34, Soul Reaper 21, Shambling melee 20,
Shockwave at most 8; median pull 7:56. 25h: Shambling melee 370, Shockwave
294, his melee 142, ghoul melee 83, Infest 39, Necrotic Plague 15; median
3:52.

**Open failures**, ranked by pulls missed on `241489236` (25n + 25h):

1. `add tank` 31 (25n 1, 25h 30): 25h Shockwave hits past the victim from
   the free tank's casts 71 (59 on melee; trap `hold` 33, no walk or stand
   18, trap `dodge` 6; r27 fixes all three), from loose Shamblings on non-tanks
   about 133, mostly onto the squares; the 25h free tank dies at 1:33-3:28
   under 2-4 Shamblings that outlive the summon gap.
2. `233c shriek` 29 (25n): the leftover spirit at (5, 23) outward of the
   free tank at (4, 20); melee `p2 spirit` 1 yd behind a spirit still hit;
   `p2 drag` cones sweeping the raid in the Val'kyr drag; a spirit on the
   holder near C at (-11, 6) aimed through K2.
3. `226 plague` 22 by the jump-aura reader (25n 8, 25h 14; the samples
   reader's 7 and 21 put 11 25h plagues on members that no member caught):
   25h later ones by an add 10, pile ones onto nobody 5; 25n pile ones onto
   a member 3, later ones onto members 3.
4. `229 squares` 24 at 25h (17 by r27's reader, which leaves out the cover
   hunter): bots on a square stand 6-30 yd off it, mostly still, a trap
   11-20 yd away; the stand sweep refuses a seat within 11 yd of a trap or a
   path across one.
5. `enrage` 23 at 25h.
6. `valkyr drag` 18 (25n; 6 at a median of exactly 10.0 yd, the
   threshold), `233a frenzy` 18 (25h), `healer split` 17, `233b burst` 15,
   `valkyr drops` 13, `holder adds` 11, `valkyr split` 11, `ghouls` 10
   (25h).
7. `reaper cover` 8, `nitro` 8, `reaper swap` 7, `227 p2 shield` 5,
   `defile spread` 5, `tanks` 4 (a paladin holder: he picks his victim),
   `edge walk` 4, `232 spurs` 4, `277 focus` 4 (25h), `lust`, `push`,
   `edge casters` 3, the rest 2 or fewer (`winter adds` 1; 25n 4 to 0).
8. No guide line: at 25n his melee, the first tank dying at 5:14-6:00 in
   early phase two (50-137k in 6 s, Raging Spirit melee and Soul Reaper
   beside it, Plague Siphon expired), and Raging Spirit melee; ghoul melee
   at 25h; the second winter's falls (unchecked since `ba5375e96`).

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
  70%. Work (25n `winter adds` 18 to 4 to 0).
- r24 (277-279) on `28812e801`: focus from the pull holds at 25n, fails at
  25h; far pile carriers isolate, works; the fetch from AT's side holds at
  25h, fails at 25n on its walk.
- r26 (288, 289, 226) on `241489236`: focus from 75% at heroic, partial
  (25h median low 72-73% from 82-84%, `add tank` still 30); the stand walk
  re-aims mid-walk, works (25n `add tank` 15 to 1, Shockwave deaths 85 to
  at most 8); the pile spot clear of members, jump reach counting combat
  reach and the cure rule re-checked at its cast, partial (`226 plague`
  25n 16 to 7, 25h 22 to 21).
- r27 (192): the melee cone check reaches Shockwave's 20 yd plus 2; a
  boundary step with no spot round its pick sweeps round the bot for one
  clean at 3.5 yd and 70°; trap dodges prefer a spot no Shambling fouls;
  `226 plague` reads member landings from the jump aura. Untested.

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
- Braking the holder again (r23): he drains about the same braked or not;
  the holds' length did the crossing.
- Raising the hold above 72% against `winter adds` (r26, reasoned): it
  shuts the push the same way the fixed lead did.
- A cure slack past jump reach (r27, dropped in review): the core's player
  reach is exactly 10 yd 3D, checked in the cure's own tick; the 9.7-10 yd
  misses it chased jumped to nobody.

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

**Open questions:** none.

**Watch next:** round 27's list.

## Round 27 (build `241489236`)

**Read:** round 26's first reports `w171-the-lich-king-25n-job1.md` and
`w171-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide`, `--plague` and `--phases` per pull; Shockwave hits past
the victim by the victim's duty and each hit melee's `lk.trap` and
`lk.boundary` at the landing; positions at chosen casts; the 25n first
tank deaths; Soul Shriek hits by the spirit's victim stand; `229 squares`
samples by stand, distance and nearest trap.

**Deaths:** State's table and lists.

**Stop rules:** 287 waives stuck for `226 plague`, 192 for `add tank`.

**Verdicts on r26:** 288 partial: the 25h median low came back to 72-73%
(82-84%), `add tank` stayed 30 of 30. 289 works: 25n `add tank` 15 to 1,
Shockwave deaths 85 to at most 8 (those within 10 yd of him not counted
apart); the free tank's refused stand moves 0 a pull at 25n, 1-3 at 25h.
226 partial: pile plagues onto a member 25n 3 (met, under 7), 25h 4
(missed, under 3); 25h pile ones onto nobody 13 to 4; later ones onto
someone 25n met, 25h about 19 (missed, under 16). Read by the jump aura
(review), 25h pile ones onto a member 1 and later ones onto someone 12,
both met; pile ones onto nobody 5.

**Picked:**

1. `add tank` at 25h. The free tank's 71 hits past the victim (59 on
   melee), by the hit member's state:
   - trap `hold` 33: a melee whose pick is him and whose reach a trap
     blocks stands 1.4-3 yd from the free tank's Shambling (icch14 1:38, six
     melee on `lk.trap hold`, `lk.target boss`; icch4 2:03.5, 6 died).
     `UpdateBoundary` searched spots only round its pick, him 25 yd off
     across the trap, so `SegmentClearOfTraps` failed every one. Fix: with no
     ring spot, `BoundarySweepSpot` tries rings 2-16 yd round the bot at 16
     bearings, on the floor, trap-clear and fouled by no Shambling, taking
     the one nearest the pick in the first ring that has any. Review: the
     sweep checks spots at the leave bounds (3.5 yd, 70°), since a spot
     clean only at the enter bounds left the arriving bot fouled, stepping
     again from there.
   - no walk or stand 18: icch30 2:50.546, melee on Shambling 673 stood
     7.6 yd and 50° into Shambling 760's cone, both on the free tank; 5
     died. `FoulOf` ignored a cone past the bot's melee reach plus 2 yd.
     Fix: `SHOCKWAVE_REACH` 20 plus the 2 yd slack.
   - trap `dodge` 6: `UpdateTrap` ignored Shamblings, landing dodges beside
     the pile (icch4: healer Ichead and melee). Fix: after the free tank's
     outward pass, a spot no Shambling fouls (`ShamblingFouls`) first, then
     any trap-clear one.
2. `226 plague`, later plagues onto members at 25h: 7 at 9.7-10.0 yd
   (icch3, 12, 15, 16, 20, 21, 24), and icch17 onto a tank at 9.9. Review:
   none of them gave a member the jump aura (73787); 11 of the 13 25h
   member landings were the reader's 1 s nearest samples, up to 0.1 s
   off the removal (icch15: Ichpak 9.7 yd at the 2:33.659 sample, about
   10.5 yd at 2:33.755, walking off). The core's player reach is 10 yd 3D
   from the carrier, checked in the cure's own tick, so the lane's 1.5 yd
   cure slack was dropped. Fix: the reader takes a member landing from a
   jump aura within 0.25 s of the removal, else the nearest add in reach
   (`226 plague` on `241489236`: 25n 7 to 8, one real jump at a sampled
   10.6 yd in; 25h 21 to 14).
3. Reader: `229 squares` counted the cover hunter (6.3% of samples), whose
   `cover` stand leaves the squares by decision 200; left out now like
   `focus` (25h 24 to 17 misses). The rest (25.7% of samples) are bots on a
   square stand held off it by a trap; not fixed.

**Not picked:** `233c shriek` (State 2): four causes, none dominant. 25n
his melee: tank deaths early in phase two, not root-caused. `valkyr drag`:
a third of the misses sit at the threshold.

**Retunes and back-outs:**

- The 22 yd cone check and the sweep: back out if a composition's 25n
  median low rises over 70% or 25h's over 75% (melee stepping out of his
  reach), unless the free tank's hits on melee fall under 30.
- The trap dodge's clean pass: back out if `--traps` hits a 25h pull rise a
  third over `241489236`'s.

**Next window must show:** 25h the free tank's Shockwave hits on melee past
its victim under 20 (59), none on a bot in trap `hold`, more `lk.boundary`
steps, Shockwave deaths under 250 (294); `226 plague` by the jump-aura
reader 25h at most 14, 25n at most 8; `229 squares` at most 17 by this
reader; 25n `add tank` at most 2 and Shockwave deaths at most 8 still.

**For later:** a walk round a trap for square stands and pile walks;
`233c shriek`'s four causes; the 25n early phase two tank deaths; the 25h
Shamblings outliving the summon gap under 288; the second winter's falls.

**Questions:** none.

Shared code: none.
