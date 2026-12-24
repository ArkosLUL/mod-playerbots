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
and `--infest`; `--guide` judges the guides' tactics and the user's by plan
decision number; `--ahead` lists 413's casts, spikes and saves; `--aims`
measures 402, 403, 410 and 413; `--window <report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived in decision 177's form
(rounds go on while each fix holds for its own cause) for `winter adds`
(picked r21-r23, r33, r38), `308 plague` (`226 plague` r20, r22, r24, r26, r27;
r30, r35, r36) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32);
`enrage` (r18) stays waived; 323's per-difficulty back-out is waived too
(332), and 405 and 409g have none: no floor cheat, a drop kills. The newest
results are `d0bdaba21`'s (round 41's build, window 216).

**Fight model** (builds `71cd04ca2` to `d0bdaba21`):

- His intro ends at E (465.07, -2123.47), 2 yd from the middle line's first
  stop; at the engage he swings at his first victim (top threat) at once.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. A player backs up at 4.5 yd/s
  whatever its speed buffs, runs at 7; the move code takes a re-issue to one spot
  in the other direction only once the last move is cleared.
- Phase one (386): one walk round the ring, three lines stepping together,
  stops as (θ, yd from C) in the doc's Layout, the stairs at 180. Ghouls spawn
  beside him at 10 s then every 30 s; Shamblings in a 15 yd disc 15 yd in front
  of him, summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later. Each is in
  zone combat from its spawn, passive 5 s, then attacks its top threat, else a
  random non-tank; heal threat sends an untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°, solid until the first winter
  opens them: a bot without sight of its target stands idle, healers can't see
  it.
- 25h draws a median 9 Shadow Traps before the first winter, at 3:05; 25n has
  none and gets there at 2:19.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack.
- A Shambling's swing on a non-tank is 30-78k; three up kill about three times
  as fast as two. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim
  from wherever it stands: a 104° cone (90° at 10n) to about 20 yd plus anyone
  within 2 yd of its centre. A stun cancels its 1 s Enrage cast.
- Infest lands at about 0:07 then every 22.5 s in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts
  (`d0bdaba21`). A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback; Soul
  Shriek's silence (73800) blocks Hand of Reckoning.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s;
  bots wait on the spurs at 46 yd. The script kills under Z 700.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838).
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `d0bdaba21`** (10 pulls each, all wipes, 0 clean; the median
low): 25n A 59%, B 40%, C 44%, 30 of 30 reaching phase two, 14 the second winter,
13 phase three, best 29%; 25h A 65%, B 69%, C 67%, 29 the first winter and phase
two, none the second winter, best 52%.

**Open failures**, ranked by pulls missed on `d0bdaba21` (25n + 25h):

1. Phase one's tanks, healing and saves (r42): `413 ahead` 60, `413 saves` 59,
   `413 holder` 8 (2, 6), `413 free tank` 6 (1, 5).
2. Its Shamblings and ghouls: `386 ghouls` 59 (29, 30), `386 two dead` 30 (27, 3),
   `323 dps` 26 (5, 21), `386 front` 23 (12, 11), `308 plague` 22 (13, 9), `add
   tank` 17 (9, 8).
3. Val'kyrs: `valkyr drops` 53 of 59 (29, 24), 371 deaths (208, 163); `405 valkyr`
   27 of 57, `valkyr split` 19 of 57 (10, 9), `edge casters` 15 of 31, `valkyr
   drag` 13 of 59 (10, 3).
4. Raging Spirits: `233c shriek` 40 of 55 (19, 21), their melee 232 deaths (157,
   75), a third to a half after the tank died; `233b burst` 40 of 40 (15, 25).
   Leftover Shamblings in phase two, 41 deaths in 4 pulls at 25n (question 1).
5. Phase two's tanks and healing: his melee 497 deaths (234, 263), Infest 211 (59,
   152); `reaper cover` 27 of 50 (16, 11), `defile spread` 14 of 54, `227 p2
   shield` 11 (3, 8), `healer split` 7 at 25n.
6. 25h `233a frenzy` 29 of 29, `enrage` 11 (6, 5).
7. The walk's end: `386 end` 25 (13, 12), the held Shamblings 10-20 yd off, `386
   places` 16 (2, 14).
8. Late, 25n: `side` 7 of 13, `edge walk` 7 of 14, `push` 7 of 15.

**Fixes in place:**

- r1-r11: no non-tank on-attacker DoTs or healer target pickers; the emerge
  taunt; a per-Shambling brake; Misdirection and Tricks on the holder, Infest
  shields, AoE taunts never with him in reach. Work.
- r12-r28 (146-233, 279, 289): Defile pre-spread, instant stuns, externals held
  for Soul Reaper, held cures, plague nitro, the stand walk re-aim. Work; the
  phase two heal hold partial.
- r30-r34 (307-324, 347-351): Shambling, plague and reaper duties, the engage
  seat, the leftover spirit beside him, melee opening out of his reach, no
  phase one channels. Work; loose adds partial.
- r35-r36 (371-373, 386): trap clearances on the 3 yd trigger, the ring walk,
  held facing, the plague's goals. Work; ghouls on the death knight partial.
- r37 (390): the holder backs up and its healers follow; no Distracting Shot.
  Works; its walk ended late (r38).
- r38 (402, 403): steps from 85%, the holder backs up from 120° off, stop 4
  clear of the shard, traps left towards the next place, the 71% stop for
  Infest, ranged help on a Shambling, pets home. Held; 25n's phase one Infests
  kill more without hymns (13, was 1, in two casts). Its winter seats: r41.
- r39 (405): nobody walks in the second winter's gap, every walk ends on the
  floor once the ring is down, no floor cheat. Held on `0a1cfda74`: `405 deaths`
  0 and 0, `405 gap` 0 of 8, `405 dips` 1 of 53 (a drop's); `405 valkyr` partial.
- r40 (409g): a bot a Val'kyr drops with no floor under it falls to its death.
  Works; the rim wall fixed in r41 and holding, a member dead in her arms in r42.
- r41 (410, 412): three winter groups, the spirit tanks between them, the Shambling
  before the spirits, Misdirection on both. Works at both sizes; the melee's place
  beside a Shambling fixed in r42; the 25h spheres partial.
- r42 (413): heals ahead of the hits, saves one at a time. No result yet.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase
  saved, and him out of the ranged's 30 yd reach.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32): a 25h Shambling took
  60-86 s against 60 s summons; replaced by the plague (323). Every ranged bot on
  each one from 35% (403's replay): 70% 14 s later, 14 of 25 pulls past the fourth
  summon.
- The leftover spirit 16 yd north of the free tank (33, r7-r32): replaced by
  the spot beside him (324).
- A cure slack past jump reach (r27): the core's player reach is exactly 10
  yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Shamblings faced outward from C (r12-r31) or into the nearest ice shard (321,
  r32-r35): a member stood in a held one's cone in 26% of 25h samples.
- Every stand 11 yd off traps (r12-r34): four live traps leave nowhere to
  stand; 371 keys on the 3 yd trigger instead.
- Trap squares (229, 308, 371; r23-r35) and turning the layout by his health
  (351): melee crossed traps, ghouls shared the pile; replaced by 386's walk.
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul for a third of each Shambling's life.
- A hunter's Distracting Shot on each new Shambling (386, r36): 47 of 96
  casters dead within 12 s (390).
- Two winter clusters 60° apart (to r40) with their guards in one (to r37), then
  six seats and guards between them (402): built for a 104° cone that is a strip;
  replaced by 410's groups. Guards alone on the spheres: under one bot on each.
- The floor rescue (`lk.floorsnap`, to r38), widened, or the wait moved inside its
  44 yd: it hid our own walks through the floor (405).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. The ring walk of 386, its stops, steps, triangle, rim side,
circles at the end place and ghouls on a DPS death knight, judged by how fast
the plague kills the Shamblings. The holder faces him on every step, its
healers walk once it stands, no Distracting Shot (390). 402: a step's trap is
walked off towards the next place; no stand behind a shard; four ranged on
spheres, the rest on the leftover Shambling (lane may tune); no Hymn of Hope or
Divine Hymn round a phase one Infest; the stop at 71% (lane may tune) for
Infest, 10 s at most and never past the next summon. 403: ranged help on a
Shambling at 50% from 20 s before the third or while three are up (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats, the floor is
handled as a real raid does. 409g: a dropped bot dies as a real player does,
nobody walks to or resurrects it. 410: three tight winter groups, the spirit
tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a
fourth asked first). 412: hunters misdirect a fresh Shambling, then each spirit, in
both winters. 413: predictive healing whole, phase one, every size (floor, lead,
return health lane may tune). The 90% threat brake stays. Every mechanic is polished until
bots do it in every pull.

**Open questions:** 1 and 2, in Round 42.

## Round 42 (build `d0bdaba21`'s results, decision 413)

**Read:** `w216-the-lich-king-25h-job1.md` and `w216-the-lich-king-25n-job2.md`
(30 pulls each), their 60 traces and window 215's 60 for the figures before 413,
`PlayerbotAI::UpdateAI`, `UnitAI`'s swing timer, the Shockwave's script.

**Stop rules:** waived, the scope is the user's: 413 whole.

**Verdict on r41 (410, 412):** works at both sizes; no back-out met. Deaths in the
first winter, 30 pulls a size:

| Line | Before, 25h; 25n | Aim | `d0bdaba21` |
|---|---|---|---|
| to Shamblings | 57; 58 | 5; 20 | 5; 23, 15 of those melee beside one (below) |
| to Raging Spirits | 96; 64 | 44; 50 | 54; 38 |
| to Ice Burst | 79; 8 | 33; 7 | 46; 0 |
| spheres burst | 65 of 205; 26 of 240 | fewer | 47 of 232; 15 of 240 |
| his strip: median hit, deaths | 5; 5, 29 | 7, 14 | 6; 5, 2 |
| second winter 25n: spirits, Ice Burst | 32, 2 in 8 | no more a pull | 29, 9 in 14 (3 pulls) |
| `409 drops`, `409 his dips` missed | 11, 3 | 0 | 3, 1, both 25h |
| `412 redirects` missed | all | 60% a pull | 4 of 29; 3 of 30 |

The 25h spheres are the miss: first shot at a median 5.0 s before the burst, three
bots on it 3 s before (question 2).

**Bugs of r41, fixed:**

1. *Dead in her arms* (`LichKingFall`): three 25h members died while a Val'kyr held
   them past the edge, took a Soulstone or Reincarnation there and walked back in.
   Such a death counts as a fall now (`lk.drop` `body`): no self or raid resurrect.
2. *Melee beside a Shambling* (`MeleeSpiritStand`): they stood 3 yd inward of the
   pile and followed only once it had moved 2 yd, so 15 died within 1.9 yd of one,
   inside the 2 yd its Shockwave always hits. Now 4 yd off every Shambling, inside
   their reach, followed from 1 yd.
3. *Reader:* a Val'kyr still up as the second winter starts carried its member (three
   false `405 dips`), and the floor came back 44 ms early once (a false `405 gap`).

**Built (413), phase one, every size:**

- *(a)* `LichKingPredict` (own file, opened per phase by `PredictsHits`): swing timers
  of him and each held Shambling, sized at their maximum in their state now. Floor
  40%, landing 0.3 s after the hit, let go 0.2 s before landing at 90%.
- *(b)* `lk.spike`: a death within 2.5 s asks instants, then the fastest heals, each
  healer once, none whose heal can't change the fall.
- *(c)* `LichKingSaves`: one at a time, 1.5 s apart, for a predicted death, a Frenzied
  Shambling or 15 Siphon stacks; in the first 10 s only for a death. `save hold`
  keeps every other row off the buttons.
- *(d)* healers whose place a step moves dodge the trap, heal, and follow once he
  stands. *(e)* the free tank taunts him from where it stands. *(f)* a returned main
  tank takes him back at 70%. *(g)* no taunt during a Shockwave, or where the turn
  points it at three or more of a camp (a non-tank's Shambling excepted).

Review fixed: heals ahead, spikes and saves cover a player off-tank; the second tank
healer takes the tank no heal follows yet; heals ahead yield to a dying raid member; a
plague carrier answers a spike with instants only; a spike drops no resurrection; a
stronger own button before an external; the first tank dead stays the returning one when
both die in turn, and gets a tank healer; melee within 3.5 yd of a Shambling count
against a taunt only in its cone; no Righteous Defense on a Shockwaving Shambling's victim.

Checked by replaying `0a1cfda74`: the 40% floor asks for a heal at the first hit of
each of the seven two-hit deaths, 35% misses one; it asks at 86% of his swings, ten
heals landing a minute, a paladin casting 44% of its time.

**Next window must show** (phase one, 30 pulls a size, `--guide` 413 and `--aims`):

| Line | `d0bdaba21` 25h; 25n | Aim |
|---|---|---|
| pulls losing his tank; the free tank | 6, 5; 2, 1 | 3, 3 at 25h; no more at 25n |
| cast heal under way at his hits | 43%; 48% | 75% |
| Shockwaves killing 5+ after a tank's death | 0 (3 on `0a1cfda74`) | 0 |
| pulls reaching the winter | 29; 30 | 29; 30 |
| saves on top of another | 110 of 403; 74 of 307 | under 10 |
| paladin mana at its end | 56%; 52% | over 25% |
| other deaths | 52; 10 | no more |
| first winter: melee dead within 2 yd of a Shambling | 0; 15 | 0 |

**Back out:**

- *(a)* paladin mana under 25%, or other phase one deaths above 52 at 25h: floor 35%
  first if only mana fails, else heals ahead off.
- *(c)* a tank dead with `lk.save` never noted and its button ready: siphon back to a
  tank's health; dead with all on cooldown: siphon from 20 stacks.
- *(f)* the returned tank dead within 20 s of its taunt in 2 pulls: 90%.
- *Melee 4 yd off:* first winter Shamblings outliving it more often than 5 of 60 at
  25n: 3 yd, followed from 1 yd.

**What would point to another cause:** a tank dead with heals landing on time and
`lk.ahead`'s size far under the hit: the size model, not the timing. Many `broken`
casts: walks still cut them.

**Navprobe:** no new fixed coordinate; every place is found live on checked floor.

**Missed, not coded:** a Shambling's cone at a winter's end, its tank walking in past
it: 12 deaths in 3 pulls (question 1 would cover it). A rogue's Sprint running out in
the floor gap sank it 4 yd once. State's open failures 2, 3 and 5-8.

**Questions:**

1. After the first winter the free tank drops its Shambling for its spirit: 41 dead
   in 4 of the 5 25n pulls with one left (72 on `0a1cfda74`). Should it keep the
   Shambling first in phase two too, held beside him and led in from the ring last?
   (a) Yes; (b) no, only kill it faster in the winter. Recommend (a).
2. At 25h one Ice Sphere in five still bursts: ranged start on it 18 yd from its
   target, 5 s before. (a) From 28 yd; (b) one more guard; (c) leave it. Recommend
   (a): the leftover Shamblings die in time now, so the shots are free.

**Shared code:** `PlayerbotAI::UpdateAI` spares the one cast `MarkHealAhead` marked from
the full-health interrupt; the mark ends with that cast, and only this fight sets it.
