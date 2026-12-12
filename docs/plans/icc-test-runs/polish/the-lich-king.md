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

**Fight model** (builds `71cd04ca2` to `f12edcb70`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21: a pull that has him
  through 70% before it enters the first winter with no Shambling (15 of 30
  at 25n on `f12edcb70`).
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:32, him at 86-91%).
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
  him under it at 25n from 1,169 to 531. On `f12edcb70` he fell about 0.035% a
  second over long holds, 0.15-0.2% while pushed.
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
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it; before r13 tanks took their
  form only at the pull.

**Compositions on `f12edcb70`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 41%, median 69% | phase one only, 87%, 88% |
| B | phase two 10, best 55%, median 68% | phase one only, 89%, 91% |
| C | phase two 9, best 67%, median 68% | phase one only, 86%, 90% |

25n deaths: Soul Shriek 236, his melee 193, Raging Spirit melee 169, Infest
168, Shockwave 73, Shambling melee 44; by phase one 33, winter1 257, two 644;
median wipe 5:13 (5:25 on `f6aff54e5`), phase two held a median 48.8 s (50).
25h: Shambling melee 273, his melee 208, Infest 207, Shockwave 153, ghoul
melee 138.

**Open failures**, ranked by pulls missed on `f12edcb70` (r13 targets 1, 3, 7
and the tank forms):

1. `add tank` 12 of 30 at 25n, 25 at 25h: the free tank never closes to taunt
   range (Round 13); 17 25h emerges with no free tank alive.
2. `enrage` 6 at 25n, 19 at 25h: 13 open on non-tanks (loose Shamblings), 12
   on tanks with no stunner ready or a late call; 74 of 170 25h casts drew no
   stun call.
3. `edge casters` 18 of 25: mostly the reader's rule (Round 13).
4. `ghouls` 14 of 30 at 25h.
5. `valkyr drag` 12 of 25 (B and C); not root-caused.
6. `holder adds` 6 and 5 of 30.
7. `winter adds` 10 of 30: the line releases too close to the fourth spawn
   (Round 13).
8. Soul Shriek, 236 deaths at 25n (no guide line): spirits follow a new holder
   to (0, 3) after a phase two role flip (question 2).
9. `healer split` 2 and 6; `valkyr split` 8 of 23; `defile spread` 5 of 18;
   `valkyr drops` 5 of 29; `reaper cover` 3 of 13; `reaper swap` 2 of 10.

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
  `f12edcb70`: infest cover, tanks and lust everywhere, reaper swap 8/10,
  reaper cover 10/13, valkyr split 15/23, valkyr drops 24/29.
- r10 (decisions 86, 87, 88, 91, 92, 95, 96, 97, 114, 123), verdict on
  `f094c7a60`: soulstones and nitro work; valkyr drag works; edge casters
  partial; healer split partial and costs Infest deaths (r11); ghouls 25h no
  change; add tank regressed (r11); defile spread fails (r12).
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked bots' pets moved off; raid healers yield to
  group heals. Verdict on `f6aff54e5`: holder adds works, so AT stays beside
  him; add tank 25n works, 25h no change; winter adds partial; healer split
  works, Infest deaths no change.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage
  cast, the duties rerun on its first sighting. Verdict on `f12edcb70`
  (A/B/C; before, `f6aff54e5`): defile spread 3/4, 4/7, 6/7 (13/18; 8/19), a
  median 13, 9 and 6.5 bots prespread before each cast, 2 of 47 casts with
  none, works; enrage 25n 8/10, 8/10, 8/10 (24/30; 22/30), works, 25h 5/10,
  5/10, 1/10 (11/30; 10/30), no change; stun calls a median 117 ms into the
  cast (90th percentile 226; 0.2-0.5 s), no Holy Wrath on a cast. Costs:
  phase two held 48.8 s (50), 25n Infest deaths 168 (212).
- r13: the free tank's reach to a Shambling it must taunt, tank forms from the
  intro, the line wait; see Round 13. Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before every due Shambling (r11, reasoned): it would stop
  the pushes that took him through 70% before the fourth one (11 pulls on
  `f094c7a60`, 15 on `f12edcb70`); r13 holds only a push its measured rate
  can't finish.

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
   `f1cd37a61`): reached in no pull on `f12edcb70`. Recommended: defer until
   phase two holds again.
2. Phase two Soul Shriek after a role flip (Soul Reaper swap or the holder's
   death): the new holder walks its spirits to (0, 3) beside the stack until
   the new free tank taunts them off (iccn30). Recommended: the new holder
   stays at the leftover spot until its spirits are taunted off, then walks
   to (0, 3); measure the taunt lag first.

**Watch next** (the window after r13), `--guide` per pull:

- `add tank` up from 18/30 at 25n and 5/30 at 25h, `lk.stand` `addtank reach`
  before emerges past 27 yd with the emerge taunt cast; no `--shockwave` cone
  on the raid from a Shambling the free tank walked.
- Tanks in form at the pull: no 25h B warrior hit past 50k at 0:00-0:10.
- `winter adds` up from 20/30 at 25n, `lk.line` 2 only before a fourth
  Shambling the push can't beat; phase two reached no later.
- `edge casters` judged on fewer waves; its real rate.
- Cost: `holder adds` (the free tank off AT), DPS time on him lost to waits
  (median wipe 5:13, phase two reached in 29).

## Round 13 (build `f12edcb70`)

**Read:** `w148-the-lich-king-25n-job5.md` and `w148-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--adds`,
`--shamblings`, `--shockwave`, `--shriek`, `--defile` and `--phases`, and
scratch reads: each emerge against the free tank's distance to its spawn,
spawn bearing and range from him over 183 Shamblings, tank forms and hits on
tanks at the pull, Enrage casts against stun calls, his health at each line
release and Shambling spawn, Val'kyr waves against deaths and the pull's end.

**Deaths by mechanic:** see State, Compositions.

**Failures and causes:**

- `add tank`: the free tank stands at AT and never closes past Taunt's 30 yd.
  Emerges with it more than 30 yd off: 12 of 61 at 25h, 11 of 108 at 25n;
  each had its emerge taunt elected but never cast (`GetLkTauntTarget` needs
  30 yd and the movement owner vetoes reach), and went first to a non-tank.
  Killing Shockwaves at 25h by victim: holder 41, free tank 27, ranged 20,
  melee 16, healer 9, stand-in 4 (icch1: the holder died at 1:22.5, the free
  tank took over at L1 with its Shambling, and the cone killed 6). At 25n
  they come mostly in winter1 (3:37-4:50) off a Shambling alive into it, at
  the spirit and tank cluster spots (45 deaths, the free tank its victim).
- Tank forms: in B at 25h (warrior and druid tanks) the warrior lacked
  Defensive Stance at the pull in 7 of 10 and died in 6 (icch2, 29, 8, 14,
  23, 11); the druid out of Bear Form took a 103k hit (icch11), iccn23's
  druid 72.9k at 3.3 s. The class stance trigger (HIGH + 9) ranks under the
  raid rows, and nothing takes the form in the intro.
- `winter adds`: in 7 of 10 failures (iccn14, 24, 13, 28, 19, 17, 15) the
  line released at 70.9-73.5% when the third Shambling died, too close to
  the fourth spawn at 0.15-0.2% a second, so it spawned with him at 70.x%.
  In 3 (iccn25, 26, 4) leaks over a long hold took him from 71.5-71.8% to
  70% in about 42 s (a Water Elemental's Frostbolt, the holder DK, Deep
  Wounds, Starfall).
- `edge casters`: mostly the reader, judging waves the wipe cut off (iccn14,
  3, 30, 1, 13, 19 and the last of iccn25, 8, 28, 11, 9) and waves whose edge
  casters all died first (iccn20, 29).
- Soul Shriek at 25n, not fixed: phase two 112 casts, 62 past the victim, 326
  hits, 134 deaths; winter1 184 casts, 54 past, 251 hits, 105 deaths. iccn30:
  the holder died, the roles flipped, and both spirits followed the new
  holder to (0, 3) beside the stack (question 2).

**Fix** (every difficulty and size):

- Free tank reach (`Jobs/LichKingStands.cpp`): its elected taunt's Shambling,
  else the nearest emerging one, more than 27 yd from its stand sends it to
  27 yd of that Shambling (`lk.stand` `addtank reach`), unless it holds one
  and the walk would pass 12 yd, dragging that one's cone toward the raid.
  Covers 9 of 12 misses at 25h and all 11 at 25n.
- Tank forms: a node at RAID + 14.5 (`IccLichKingTankStanceTrigger` and
  action, `GetLkTankStance` in `Jobs/LichKingTanks.cpp`) puts a bot tank in
  Defensive Stance, else Dire Bear or Bear Form, from the intro on; it and
  the caster form block run between pulls on the Frozen Throne
  (`IsLkTankFormDue`).
- Line wait (`UpdateLine`): the push rate is measured while no Shambling lives
  and the line is off; once none lives and he is at 72% or under, decided
  once, the line holds (`lk.line` 2) when (pct - 70) / rate, plus 2.5 s if
  decided at a kill under the line, outlasts the time to the next spawn (60 s
  after the last), until 5 s past due; under 3 s measured, it pushes. On this
  window it would hold iccn14, 28, 19, 15, 24, 13 and 17 (and leak case
  iccn4) and keep iccn10, 22 and 29's pushes; iccn3 is a borderline wrong
  hold. Review: without the 2.5 s, iccn13, 24 and 4 push and miss (rate
  0.24, 0.225 and 0.21% a second since the pull, 0.18 or less after the kill);
  replayed on six builds' 25n pulls it cuts wrong pushes from 7 to 1 with no
  new wrong wait.
- Reader: `edge casters` judges only waves ending 3 s before the pull's end
  with a warlock or hunter alive; `--shamblings` prints `lk.line` 2 waits;
  tests.

Shared code: none.

**Verdict on the previous fix:** r12 in Fixes in place.

**Next window should show:** see Watch next.
