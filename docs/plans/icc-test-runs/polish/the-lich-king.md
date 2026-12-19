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
r13-r15, r17, r19, r20, r24, r27-r29); `enrage` (r18) stays waived. Round
29's build is untested: the newest results are `3f864d085`'s.

**Fight model** (builds `71cd04ca2` to `3f864d085`):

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

**Compositions on `3f864d085`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 2, phase two 8; 39%, 67% | first winter 1, phase one 9; 70%, 72% |
| B | phase three 2, phase two 8; 39%, 66% | phase one 10; 70%, 72% |
| C | second winter 2, phase two 8; 39%, 55% | phase one 10; 71%, 72% |

25n deaths: his melee 254, Raging Spirit melee 182, Soul Shriek 177 (114 in
the first winter, 78 of them melee), Infest 106, Ice Burst 50, Remorseless
Winter 39, killed by him 34, Shambling melee 23, Pain and Suffering 20,
Soul Reaper 17, Defile 14; median 32 deaths, 9:39. 25h: Shambling melee
417, Shockwave 251, his melee 124, ghoul melee 69, Infest 67, Necrotic
Plague 10; median 32 deaths, 3:57.

**Open failures**, ranked by pulls missed on `3f864d085` (25n + 25h):

1. `add tank` 33 (25n 3, 25h 30): the 25h free tank still dies under 2-4
   Shamblings; its own Shockwave hits past the victim 34 to 57, 24 from
   cones turned past 90° off the line out from C (5 before; r29 fix).
2. `233c shriek` 28 (25n): the first winter's spirits (114 deaths, 78
   melee); in phase two the leftover spirit outward of the free tank, melee
   just behind a spirit, cones in the Val'kyr drag, a spirit on the holder
   near C aimed through the raid.
3. `healer split` 25 (25n 14, 25h 11; 21 before).
4. `enrage` 24 (25h): most after both hunters died.
5. `226 plague` 23 (25n 8, 25h 15): 25h later plagues ending by an add.
6. `233b burst` 23 (25n 22), `valkyr drag` 23 (25n; 17 before).
7. `229 squares` 21 (25h): square stands a nearby trap holds bots off.
8. `233a frenzy` 15 (25h: the free tank's buttons spent), `reaper cover`
   12, `holder adds` 11, `valkyr split` 10, `valkyr drops` 9, `ghouls` 9.
9. `edge casters` 7, `277 focus` 5, `232 spurs` 5, `lust` 4, `side` 4,
   `nitro` 4, `winter adds` 4, `tanks` 4, the rest 3 or fewer.
10. No guide line: 25n a tank dead within 15 s of phase two in 6 of 30
    pulls (3 with one tank healer left); the new holder dying in his haste
    5-10 s after a Soul Reaper swap (9 of 158 takeovers, 7 of them over 70%
    with no button; question 1); the free tank's taunt spent on a spirit
    just before a Soul Reaper (question 2); 25h ghoul melee; the second
    winter's falls.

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
- r27 (192): the melee cone check to 22 yd, the boundary sweep round the
  bot, trap dodges off Shambling cones. Work.
- r28 on `3f864d085`: phase two tank healers hold the stack walk to heal
  (except in the edge set): healing on the tanks in 8 s 33k to 88k, but a
  tank still dies within 15 s in 6 of 30; partial. The free tank's reach
  walk while holding a Shambling capped at 28 yd (was 12): missed emerges
  with it alive 22 to 14, other hits past the victim with it alive 37 to
  16; works, its own hits wait on r29.
- r29: decision 304 (button and heal-first for the Soul Reaper taker); the
  free tank's face spot through the centre of all its held Shamblings.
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
- Braking the holder again (r23): he drains about the same braked or not.
- Raising the hold above 72% against `winter adds` (r26, reasoned): it
  shuts the push the same way the fixed lead did.
- A cure slack past jump reach (r27): the core's player reach is exactly
  10 yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Backing out the 28 yd cap at its tripped line (r29, reasoned): the extra
  own hits came from the face spot, which the cap only exposed.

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
The free tank takes its defensive with the reaper taunt when under 70%,
and tank healers put it first from 5 s before the due Soul Reaper, every
difficulty (304). Shared, outside this lane: a bot channelling Ritual of
Souls stops when its raid enters combat (305). Every mechanic is polished
until bots do it in every pull.

**Open questions:**

1. 9 of 158 25n Soul Reaper takers died in his haste 5-10 s after the
   cast, 7 of them over 70% at the taunt with no button (iccn6 Icngaa 90%,
   died at +10.2 s), out of 304's reach. Recommendation: the free tank
   takes a defensive with every reaper taunt at any health, and spends no
   button from 15 s before the due Soul Reaper unless under 40%.
2. iccn16's free tank spent its taunt on a spirit 0.8 s before the Soul
   Reaper and the swap failed (`reaper swap` 2 pulls at 25n).
   Recommendation: the free tank taunts nothing else from 8 s (its taunt's
   cooldown) before the due Soul Reaper until it lands.

**Watch next:** round 29's list.

## Round 29 (build `3f864d085`)

**Read:** round 28's first reports `w178-the-lich-king-25n-job1.md` and
`w178-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide` per pull; `--tanks` pickup line at 25n; each Soul Reaper
takeover at 25n (the taker's health at its taunt, button, death within 15
s, tank healers' healing in the 5 s before); Shockwave hits past the victim
at 25h by the free tank's state and the cone's turn off the line out from
C; emerges against the free tank's held Shamblings; Soul Shriek deaths by
winter and role; tank deaths in the 5 s before a Soul Reaper; Spell.dbc
global cooldowns of the tank buttons and taunts.

**Deaths:** State's table and lists.

**Stop rules:** 192 waives stuck for `add tank`; 304 is the user's pick.

**Verdicts on r28:**

- Heal hold (25n): tank healers' healing on the tanks in phase two's first
  8 s a median 88k (met, over 60k; 33k), `heal` holds in all 30 pulls
  (met), a tank dead within 15 s in 6 of 30 (missed, at most 2; 3 of them
  with one tank healer left). Back-out line (Soul Shriek over 170 with tank
  healers among the first dead): Shriek 177, but 114 in the first winter,
  before the hold, and 45 in phase two (3 tank healers); tank healers were
  among phase two's first three deaths in 5 pulls, tanks in 23 slots. Kept.
- 28 yd cap (25h): missed emerges with the free tank alive 22 to 14,
  measured on both builds by its distance to the Shambling at its first
  victim; hits on non-tanks and the holder with it alive 37 to 16 (met,
  under 30); holder hits 30 to 22 (under 40); 25n `add tank` 3 (under 4).
  Its own hits 34 to 57 tripped the over-50 line: 24 from cones turned past
  90° (5 before).

**Picked:**

1. Decision 304. At 25n 158 takeovers in 20 pulls: 7 takers under 70% at
   the taunt, 2 with a button, 1 died (iccn26 Icobab 42% with Barkskin);
   iccn22 (`631_23_the-lich-king_1797689001`) paladin Icnwaa used Divine
   Protection at 5:41 as the free tank, so none at its 62% taunt at 6:59.8.
   Tank healers put a median 10k on the first taker in the 5 s before.
   `UpdateReaper` and `IsReaperDue` (`Jobs/LichKingTanks.cpp`) time the due
   Soul Reaper off its aura on any member (40 s after a Quake's cast start,
   30.5 s after the last, 7 s after a heroic return), the window from 5 s
   before to 10 s after; the free tank elected for its reaper taunt under
   70% opens its button window (`GetLkTankDefensive`), and a tank healer's
   split heal takes it first in that window while under almost-full and in
   reach (`ReaperTaker`, `Jobs/LichKingHealers.cpp`), ahead of the Beacon
   feed. Every difficulty and size, every reaper taunt. Review: with no bot
   tank free, a human tank not holding him is the taker (`LkReaperTaker`),
   healed first and called to its button the same way.
2. 25h free tank's own Shockwave hits (`add tank`): its face spot was 2.5
   yd past one held Shambling from C, so one farther out aimed back across
   C. icch19 (`631_54_the-lich-king_1797689076`): Shamblings at (146°,
   28.1), (149°, 25.5) and (153°, 25.5) with the tank at (149°, 27.3).
   `AddTankStand` (`Jobs/LichKingStands.cpp`) now stands on the line out
   from C through the centre of its held Shamblings within 8 yd, 2.5 yd
   past the farthest; none held, or the centre within 2.5 yd of C, keeps
   the old fallback. Bug fix, every difficulty.
3. Reader: `--tanks` lists each Soul Reaper takeover (taker's health at its
   reaper taunt, button, death within 15 s, tank healers' healing in the
   5 s before); tests.

**Not picked:** questions 1 and 2; `233c shriek` (first winter melee);
`healer split`; `enrage`; `226 plague` at 25h; `229 squares`; `valkyr drag`
17 to 23 (unexamined).

**Retunes and back-outs:**

- The 28 yd cap stays past its tripped line: back to 12 if the 25h free
  tank's own hits past the victim stay over 50 after the face fix (57),
  other hits with it alive rise over 30 (16), or 25n `add tank` over 4 (3).
- The face spot is a bug fix; back it out if its own 25h hits rise over 57
  or Shockwave deaths over 280 (251).
- The reaper window's 10 s late tail: cut to 3 s if tank deaths in the 5 s
  before a Soul Reaper rise over 6 at 25n (2 of 193).

**Next window must show:** 25h the free tank's own hits past the victim at
most 34 (57), turns past 90° at most 5 (24), other hits with it alive under
30 (16); 25n `--tanks` takeovers under 70% with a button in all but one (2
of 7), takeover deaths within 15 s at most 5 (11), tank healers' healing on
the first taker in the 5 s before a median over 20k (10k); `reaper swap`
at most 2 (2).

**For later:** the 25h free tank dying under 2-4 Shamblings; `233c
shriek`; a walk round a trap for square stands; the second winter's falls.

**Questions:** 1 and 2 (State).

Shared code: none.
