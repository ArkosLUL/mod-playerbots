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
(picked r21-r23), `226 plague` (r20, r22, r24, r26) and `add tank` (192;
r13-r15, r17, r19, r20, r24); `enrage` (r18) stays waived. Round 26's build
is untested: the newest results are `ba5375e96`'s.

**Fight model** (builds `71cd04ca2` to `ba5375e96`):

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
  3D, an add 10 yd from its combat reach in 2D. A carrier lands before the
  state tick lists it. Each removal gives him a Plague Siphon stack.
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

**Compositions on `ba5375e96`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 2, phase two 7; 39%, 67% | phase one 10; 76%, 83% |
| B | phase two 8, phase one 2; 51%, 69% | phase one 10; 71%, 84% |
| C | phase two 10; 46%, 68% | phase one 10; 73%, 82% |

25n deaths: his melee 229, Soul Shriek 178, Raging Spirit melee 155, Infest
88, Shockwave 85, Shambling melee 59; median pull 6:53. 25h: Shambling melee
352, Shockwave 278, ghoul melee 136, his melee 108, Infest 86; median 4:51.

**Open failures**, ranked by pulls missed on `ba5375e96` (25n + 25h):

1. `add tank` 45 (25n 15, 25h 30): 25h the free tank dies under two or more
   (one alive at the next emerge in 75 of 112 gaps; r26 builds 288); 25n 22
   killing casts, 14 on a tank (iccn18 2:40 and iccn5 5:02 the fetch run
   past its Shambling, r26 fixes the walk).
2. `226 plague` 38 by r26's reader (25n 16, 25h 22; 42 before): pile
   plagues onto a member (25n 7, 25h 3), later ones onto members (25n 3,
   25h 8) or adds (25n 7, 25h 8); 25h 13 pile carriers ending on nobody
   (trap-blocked walks). r26 fixes the pile spot, the stale cure rule and
   add reach; left: the trap-blocked walks, 12 later carriers still
   isolating at an emergency cure or death, 3 dying as a plague lands.
3. `233c shriek` 26 (25n); `enrage` 26 (25n 4, 25h 22).
4. `229 squares` 25 at 25h.
5. `233a frenzy` 20 at 25h; `healer split` 18; `ghouls` 17 at 25h;
   `valkyr drag` 16; `valkyr split` 15.
6. `holder adds` 11, `reaper cover` 10, `233b burst` 10, `nitro` 8, `tanks`
   7 (a paladin holder: he picks his victim), `valkyr drops` 7, `227 p2
   shield` 6, `edge casters` 5, `231 inferno` 5, `277 focus` 5 (25h),
   `winter adds` 4 (25n: holds from 70.7-72% drained him through 70% 11-34
   s after the Shambling emerged), `reaper swap` 4, `infest cover` 3, the
   rest 2 or fewer.
7. No guide line: his melee and Raging Spirit melee at 25n; ghoul melee at
   25h; the second winter's falls.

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
  70%. Work (25n `winter adds` 18 to 4).
- r24 (277-279) on `28812e801`: focus from the pull holds at 25n, fails at
  25h; far pile carriers isolate, works; the fetch from AT's side holds at
  25h, fails at 25n on its walk.
- r26 (288, 289, 226): focus from 75% at heroic; the stand walk re-aims
  mid-walk; the delivery spot clear of members; jump reach and isolation
  count an add's combat reach; the cure rule re-checked at its cast.
  Untested.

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

**Watch next:** round 26's list.

## Round 26 (build `ba5375e96`, no new window)

**Read:** round 25's reports `w163-the-lich-king-25n-job1.md` and
`w163-the-lich-king-25h-job2.md` (30 pulls each) and decisions 287-289.
Scratch on the same 60 traces: the free tank's `move` records round iccn18
2:40 and iccn5 5:02; every phase one plague's end, cure and the units in
reach; then `--guide`, `--plague` and `--shockwave` with this round's
reader.

**Deaths:** round 25's (State); nothing ran.

**Stop rules:** 287 waives stuck for `winter adds` and `226 plague`.

**Picked:**

1. Decision 288: focus from 75% on heroic (`FOCUS_FROM_HEROIC_PCT`,
   `LichKingTanks.cpp` `UpdateFocus`), from the pull on normal.
2. Decision 289, the fetch walk. iccn18: the fetch move at 2:39.6 to (156.4,
   17.1) booked a COMBAT lock; its re-aim at 2:40.0 was refused (`wait`),
   the `addtank fetch` note ended at 2:40.5 within 5 yd, the walk back to AT
   was refused at 2:41.1 and issued at 2:41.7, after the 2:40.3 cast landed
   at 2:41.5 (4 died). iccn5: the fetch at 4:59.2 to (193.8, 25.4), refused
   at 4:59.8, 5:00.9 and 5:02.0; the 5:02.3 cast killed 5. Over all 60 the
   free tank's stand moves: 25n 1139 issued, 971 refused; 25h 872 and 663.
   Fix: the stand walk lowers its own booking one step under its new move
   while it walks (`IccLkWalkAction::WalkTo` `reaim`), as its forced walks
   already did; a stand spot moving over 0.5 yd re-aims at once.
3. `226 plague`. The reader judged a later plague on the free tank (cured
   onto its adds by 226's design) as one meant for nobody: fixed, 42 to 38
   misses. `--plague`'s new miss list on the rest:
   - Pile plagues onto a member (25n 7, 6 of them 0.5-1.1 yd off; 25h 3,
     0.6-1.3 yd; iccn4 Icneah 0:34.7, iccn25 Icnzas 1:05.0): the raid-side
     spot 2 yd off the add sits in the melee on the Shambling's back. Fix:
     bearings up to 90° either way in 30° steps, the first with no member
     within 3.5 yd, else the first trap-clear one; re-picked at most each second while
     a member stands within 2.5 yd.
   - Later plagues onto members 9.4-10.0 yd off (25n 3, 25h 4): the cure
     rule came from the 250 ms duty tick and was cast later. Fix:
     `GetLkCureTarget` re-checks it on live positions.
   - Later plagues onto adds (25n 7, 25h 8): 3 `isolated` cures with the
     add 9.6-9.9 yd off: the core reaches an add 10 yd from its combat
     reach in 2D, the bot measured 10 yd 3D to a 200 ms old centre. Fix:
     jump reach and the isolate circles count an add's combat reach and
     live position. The other 12 ended with the carrier still isolating:
     6 `emergency` cures 4.0-4.4 s in (add 0.6-7.4 yd off), 6 deaths.
   - Left: those 12 isolate walks; 25h 13 pile carriers ending on nobody
     (trap-blocked walks), 3 plagues ending without a jump; 25h later
     plagues onto members 0.3-1.2 yd off: 3 carriers dying within 0.3 s
     of the cast, 1 `emergency` cure after 4.2 s on a jumped one still
     walking to the pile.

**Retunes and back-outs** (lane-tuned numbers):

- `DELIVER_CLEAR` 1.5 yd (3.5 from the spot), `DELIVER_KEEP` 0.5, 30° steps
  to 90°: back to the raid-side spot if pile plagues onto a member exceed
  round 25's 7 (25n) or 3 (25h), or pile ones ending on nobody pass 2 (25n).
- The stand re-aim: back out if 25n Shockwave deaths within 10 yd of him
  stay over 5, or the free tank's refused stand moves don't fall under 100
  per 30 pulls.
- Live cure re-check and add reach: back out if Necrotic Plague deaths pass
  15 at either difficulty.

**Verdicts:** r24 and r25 as round 25 (no new window): 277 holds at 25n,
fails at 25h (now 288); 278 works; 279 holds at 25h, failed at 25n on the
walk (now 289).

**Next window must show:** 25h `lk.focus` first set at or under 75%, his
median low back near 71-72% and `add tank` under 30; 25n a Shambling alive
at the next emerge in at most 5 of about 100 gaps still; the free tank's
refused stand moves under 100 per 30 pulls and 25n Shockwave deaths within
10 yd of him at most 5; `226 plague` pile plagues onto a member under 7 and
3, later ones onto someone under 10 (25n) and 16 (25h).

**For later:** `winter adds` (holds draining him through 70% before the
Shambling dies); 25h trap-blocked pile walks (a walk round traps); later
carriers not clear of adds a second before the first tick; the
second winter's falls; `tanks` with a paladin holder he picked.

**Questions:** none.

Shared code: none.
