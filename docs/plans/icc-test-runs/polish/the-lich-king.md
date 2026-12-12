# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the video guide's tactics), tests in
`tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `f6aff54e5`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him among the raid (2-18 yd from
  C) at about 0:16, then every 60.4-61.1 s, a median 20.1 yd from AT. Each is
  in zone combat from its spawn, passive 5 s, then attacks its top threat,
  else a random non-tank. A ghoul wave emerges about 5 s before each
  Shambling. The fourth spawns at 3:16-3:21: a pull that has him through 70%
  before it enters the first winter with no Shambling (11 of 30 at 25n on
  `f094c7a60`).
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:28, him at 90%).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre;
  a victim change mid-cast turns the cone. A stun cancels its 1 s Enrage
  cast; a completed cast first shows gone in the snapshots at 1,014 ms or
  later. Holy Wrath travels 20 yd/s, so it lands late in the cast. At AT a
  Shambling stands within reach of the holder's Thunder Clap, Swipe and
  Shockwave and of a Challenging Shout aimed at it, which also takes him (10
  yd plus his 5.5 yd reach); r11 holds both.
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. Group heals clear it: with four healers alive 1.3% of members
  hit died per phase two Infest at 25n on `f1cd37a61`, 25.5% once r10's split
  heals replaced them. r11 brought group heals in 25n phase two back from
  10.0 to 16.7 a minute, with no fewer Infest deaths.
- `lk.line` leaks: pets, Death and Decay, Starfall and procs took him up to 2%
  (0.05% a second) while it held on `f094c7a60`; r11 cut non-member casts on
  him under it at 25n from 1,169 to 531.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s. Soul
  Shriek turns on the raid wherever a spirit tank walks through its spirit.
- Defile: 38 s after each Quake (38.5-38.7 behind Infest's cast), then every
  32.5 s; a Val'kyr wave (20 s after the first Quake, then every 45 s,
  drifting about 0.05 s a cycle) within 5 s of it moves one of them 5 s past
  the other (boss script's Defile and Val'kyr events). Heroic Harvest Souls
  cancels it; the return recasts it at once.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it.
- Tanks enter Bear Form or Defensive Stance only at the pull (20 of 30 25h
  pulls at 0:00-0:04); a druid at AT died to one hit at 0:01.5 (iccn8).

**Compositions on `f6aff54e5`** (10 pulls each, all wipes, 0 clean):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 51% | phase one only, best 86% |
| B | phase two 9, best 46% | phase one only, best 87% |
| C | phase two 10, best 57% | phase one only, best 87% |

25n deaths: Soul Shriek 240, Infest 212, his melee 199, Raging Spirit melee
134, Shockwave 56, Shambling melee 36, Ice Burst 30; median wipe 5:25 (5:14
on `f094c7a60`), phase two held a median 50 s (38.9; 274.5 on `f1cd37a61`).
25h: Shambling melee 305, his melee 178, Infest 174, Shockwave 164, ghoul
melee 151.

**Open failures**, ranked by pulls missed on `f6aff54e5` (r12 targets 2
and 6):

1. `add tank` 7 of 30 at 25n, 24 at 25h (Shockwave 164, Shambling melee 305
   at 25h); not root-caused.
2. `enrage` open: 8 of 30 at 25n, 20 at 25h (Round 12).
3. `edge casters` 23 of 27; not root-caused.
4. `ghouls` 21 of 30 at 25h.
5. `valkyr split` 12 of 23.
6. `defile spread` 11 of 19: the spread starts at the 2 s cast (decision
   146).
7. `healer split` 3 and 8 of 30; Infest deaths at both (fight model).
8. `winter adds` 9 of 29; `valkyr drops` 8 of 29, `valkyr drag` 8 of 27;
   `holder adds` 3 and 5 of 30; `reaper cover` 7 of 14.
9. Tank form at the pull (fight model).

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s,
  and spares ghouls its taunt 55.5-63 s after the last Shambling appeared.
  Works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling threat
  brake; every non-holder off him at 72% while a Shambling lives. Works at
  25n; at 25h kills stay rare.
- r4: a Shambling is killable only once held at its tank; melee step out of
  its 2 yd boundary. Works.
- r5: winter healers first in the tank cluster; DPS brake on held Raging
  Spirits. Works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled at a tank for 3 s. Works.
- r7 (decision 33): phase two's leftover spirit held 16 yd north of the free
  tank's spot; melee behind their spirit. Works in A and C, partial in B.
- r8: Misdirection and Tricks only on the holder. Works.
- r9 (decision 47): phase one Power Word: Shield blanket before each Infest.
  Works.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three. On
  `f6aff54e5`: infest cover 59/60, tanks and lust 60/60, reaper swap 9/11,
  reaper cover 7/14, valkyr split 11/23, valkyr drops 21/29.
- r10 (decisions 86, 87, 88, 91, 92, 95, 96, 97, 114, 123), verdict on
  `f094c7a60` (A/B/C; before, `f1cd37a61` re-read): soulstones 60/60,
  nitro 60/60, works; valkyr drag 5/7, 5/6, 4/7 (3/30), works; edge casters
  3/7, 0/6, 1/7 (0/30), partial; healer split 25n 10/10, 8/10, 9/10, 25h
  5/10, 7/10, 8/10, partial and costs Infest deaths (r11); ghouls 25h 4/10,
  3/10, 3/10 (8/30), no change; add tank 25n 6/10, 2/10, 7/10 (30/30), 25h
  3/10, 0/10, 2/10 (11/30), regressed (r11); defile spread 0/7, 0/3, 0/4
  (6/24), fails (r12).
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked bots' pets moved off; raid healers yield to
  group heals. Verdict on `f6aff54e5` (A/B/C; before, `f094c7a60`): area
  taunts with him within 15.5 yd 0 at both (22, 13), phase one holder swaps
  20 at 25n (55) and 12 at 25h (37); holder adds 25n 10/10, 8/10, 9/10
  (18/30), 25h 10/10, 8/10, 7/10 (16/30), works, so AT stays beside him
  (question 3 closed); add tank 25n 8/10, 6/10, 9/10 (15/30), works, 25h
  1/10, 2/10, 3/10 (5/30), no change; winter adds 8/10, 5/9, 7/10 (13/29),
  partial; healer split 27/30 and 22/30 (27, 20) with group heals back,
  works, but Infest deaths 212 and 174 (169, 177), no change.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage
  cast, the duties rerun on its first sighting; see Round 12. Verdict
  pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before a due Shambling (r11, reasoned): it would stop the
  pushes that took him through 70% before the fourth one in 11 pulls.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11), phase two's
leftover spirits held 12+ yd north of the spare tank's spot (33), Infest
shields in phase one (47), five healers at 25 (61), the video guides folded
in (62), every difficulty and size unless heroic only (30); r10's set: 86,
87, 88, 91, 92, 95, 96, 97, 114, 123; the Defile pre-spread 3 s before it is
due (146); kept as they are: 90 (no Anesthetic Poison), 93 (no Infernal), 94
(Vile Spirits extras wait), 119 (loose centre stack, 13 spots 6 yd apart).
Every mechanic is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in no pull on `f6aff54e5`. Recommended: defer until
   phase two holds again.

**Watch next** (the window after r12), `--guide` per pull:

- `--defile`: `prespread` on most bots before every cast, none on the tanks,
  edge casters, chasers, soaker or trapper; `defile spread` up from 8/19
  toward every landing, with no more Defile hits.
- `enrage` up from 22/30 at 25n and 10/30 at 25h, with no Holy Wrath called
  on an Enrage cast and `lk.stun` noted sooner after the cast start (0.2-0.5
  s on `f6aff54e5`).
- Cost: damage lost to the 3 s walk (phase two length, him at 40%), Infest
  deaths in phase two (group heals reach fewer while spread), stun cooldowns
  spent on casts (heroic Frenzy chains).

## Round 12 (build `f6aff54e5`)

**Read:** `w147-the-lich-king-25n-job5.md` and `w147-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--adds`,
`--shamblings`, `--infest`, `--defile` and 25n `--phases`, and scratch reads:
Enrage casts against the Shambling snapshots and stun casts (stop time,
stunners, call to cast), Defile and Val'kyr cast times from the Quake, group
heals a minute by phase and casts on him under `lk.line`, both against
`f094c7a60`.

**Deaths by mechanic:** 25n Soul Shriek 240, Infest 212, his melee 199,
spirit melee 134, Shockwave 56, Shambling melee 36, Ice Burst 30; phase two
held a median 50 s. 25h Shambling melee 305, his melee 178, Infest 174,
Shockwave 164, ghoul melee 151, all in phase one.

**Failures and causes:**

- Enrage: the reader called a cast stopped only when the Shambling showed no
  cast by 850 ms, but a completed cast first shows none at 1,014 ms or later,
  and a stun landing 0.8-1.0 s in still cut 6 of 14 casts (0.5-0.8 s: 42 of
  50). Read as "no cast before its cast time ends", `enrage` passes 22/30 at
  25n (A 7, B 7, C 8) and 10/30 at 25h (2, 4, 4), not 17 and 6. Of the 41
  phase one Enrages still open: about 11 had only Holy Wrath called (20
  yd/s travel; a lone one cast at 264-398 ms mostly missed, with another
  stunner it held only under 450 ms); about 12 had no stun call, mostly 25h
  Shamblings loose on non-tanks with no stunner in reach; the rest were
  called 0.2-0.5 s in (200 ms scan, then the 250 ms duty pass) and landed at
  0.70-0.97 s or missed, or a paladin tank's Hand of Reckoning (RAID + 13)
  went before its stun (RAID + 8). Call to cast: Hammer of Justice a median
  117 ms (tail 640), Kidney Shot 50 ms.
- Defile spread fails 11 of 19: spreading at the 2 s cast is too late
  (decision 146). On 25n traces Defile came at Quake + 38.5-38.7 s, then
  every 32.5 s, pushed to the wave + 5 s whenever a Val'kyr wave (Quake + 20
  s, then 45 s) fell within 5 s (205.2-205.4, 340.4, 475.6 s).
- 25h adds (`add tank` 6/30, `ghouls` 9/30) and `edge casters` 4/27: not
  root-caused this round.

**Fix** (every difficulty and size):

- Defile pre-spread: `UpdateQuake` records the Quake's cast start
  (`Jobs/LichKingWalks.cpp`); `UpdateDefileDue` and `DetectDefileCast`
  (`Jobs/LichKingDefile.cpp`) keep the next Defile and Val'kyr wave as the
  script schedules them, and from 3 s before the due cast until it starts (at
  most 2.5 s past due) the bots that spread walk to their spread spots
  (`lk.defilerun` `prespread`); the cast re-picks spots with the landing
  check as before.
- Enrage: only instant stuns on the cast, at assignment and cast, so no Holy
  Wrath or Intimidation; both stay for unanswered Enrages and Frenzy
  (`Jobs/LichKingControl.cpp`). The scan that first sees a new Enrage cast
  reruns the duties at once (`State/LichKingTick.cpp`).
- Reader: `enrage` reads stopped as no cast before its cast time ends;
  `--defile` counts the `prespread` bots before each cast; tests.

Shared code: none.

**Verdict on the previous fix:** r11 in Fixes in place.

**Next window should show:** see Watch next.
