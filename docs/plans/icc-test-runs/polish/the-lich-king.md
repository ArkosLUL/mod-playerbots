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

**Fight model** (builds `71cd04ca2` to `5d8570dba`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:35, him at 84-91%); the first
  Shambling often still lives at the second spawn, and the raid falls apart
  from about 1:20 (second Shambling, the 1:15 and 1:38 Infests, tank deaths).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre;
  a victim change mid-cast turns the cone. A stun cancels its 1 s Enrage
  cast; a completed cast first shows gone in the snapshots at 1,014 ms or
  later, and one stunned in its last 300 ms can too. Holy Wrath travels 20
  yd/s, so it lands late in the cast. At AT a Shambling stands within reach
  of the holder's Thunder Clap, Swipe and Shockwave and of a Challenging Shout
  aimed at it, which also takes him (10 yd plus his 5.5 yd reach); r11 holds
  both. The free tank's death turns its Shambling onto the holder within
  0.1 s.
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four, and its stand re-latches (r14).
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. Group heals clear it: with four healers alive 1.3% of members
  hit died per phase two Infest at 25n on `f1cd37a61`, 25.5% once r10's split
  heals replaced them.
- `lk.line` leaks: pets, Death and Decay, Starfall and procs took him up to 2%
  (0.05% a second) while it held on `f094c7a60`; on `f12edcb70` he fell about
  0.035% a second over long holds, 0.15-0.2% while pushed.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s. Soul
  Shriek turns on the raid wherever a spirit tank walks through its spirit.
- Defile: 38 s after each Quake (38.5-38.7 behind Infest's cast), then every
  32.5 s; a Val'kyr wave (20 s after the first Quake, then every 45 s,
  drifting about 0.05 s a cycle) within 5 s of it moves one of them 5 s past
  the other (boss script's Defile and Val'kyr events). The first Defile lands
  while the first wave still carries. Heroic Harvest Souls cancels it; the
  return recasts it at once.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it.
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it.

**Compositions on `5d8570dba`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 48%, median 68% | phase one only, 84%, 90% |
| B | phase two 10, best 55%, median 68% | phase one only, 86%, 91% |
| C | phase two 10, best 45%, median 68% | phase one only, 86%, 91% |

25n deaths: his melee 260, Soul Shriek 219, Infest 213, Raging Spirit melee
150, Shockwave 24, Ice Burst 20, Soul Reaper 18, Shambling melee 13; median
wipe 6:01 (5:13 on `f12edcb70`). 25h: Shambling melee 256, his melee 222,
Shockwave 198, Infest 177, ghoul melee 124.

**Open failures**, ranked by pulls missed on `5d8570dba` (current reader; r14
targets 1):

1. `add tank` 6 of 30 at 25n, 27 at 25h: traps foul the free tank's stand
   (r14), 8 25h emerges with no free tank alive, a held first Shambling
   alive at the second spawn.
2. `enrage` 1 at 25n, 16 at 25h: mostly both hunters dead; a hunter past
   Tranquilizing Shot's range (2) or inside its 5 yd minimum (2).
3. `ghouls` 15 of 30 at 25h.
4. `defile spread` 13 of 25: Val'kyr chasers and edge casters skip the first
   Defile's prespread (question 3).
5. `valkyr drops` 11 of 30, `valkyr drag` 10 of 28, `valkyr split` 9 of 25;
   not root-caused.
6. `holder adds` 2 and 6: threat turns.
7. `reaper cover` 8 of 21: externals spent before the first Soul Reaper
   (question 4).
8. `healer split` 2 and 6; `edge casters` 4 of 16; `reaper swap` 3 of 16;
   `winter adds` 2 of 30.
9. No guide line: Soul Shriek 219 and his melee 260 deaths at 25n; spirits
   follow a new holder to (0, 3) after a role flip (question 2).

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
  `5d8570dba`: infest cover, tanks and lust everywhere, reaper swap 13/16,
  reaper cover 13/21, valkyr split 16/25, valkyr drops 19/30.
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
  cast, the duties rerun on its first sighting. Verdict on `f12edcb70`:
  defile spread 13/18 (8/19), works; enrage 25n works, 25h no change.
- r13: the free tank's reach, tank forms from the intro, the line wait.
  Verdict on `5d8570dba` (A/B/C; before, `f12edcb70`): reach works at 25n,
  add tank 9/10, 6/10, 9/10 (24/30; 18/30), 103 of 107 first victims the
  free tank; partial at 25h, 0/10, 1/10, 2/10 (3/30; 5/30), 44 of 71: traps
  foul its stand (r14). Tank forms work: every druid tank in Dire Bear at the
  pull, warrior hits 45-56k (53-72k); icch8's warrior and icch15's druid
  still died at 3.5 s to two 50k hits. Line wait works: winter adds 10/10,
  8/10, 10/10 (28/30; 20/30), phase two in 30 (29), median wipe 6:01 (5:13).
  Edge casters reader: 12 of 16 waves pass.
- r14: a trap-fouled free tank stand re-latches within 27 yd of its reach
  Shambling; the reader's `enrage` and `holder adds` rules; see Round 14.
  Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before every due Shambling (r11, reasoned): it would stop
  the pushes that took him through 70% before the fourth one; r13 holds only
  a push its measured rate can't finish.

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
   `f1cd37a61`): reached in no pull on `5d8570dba`. Recommended: defer until
   phase two holds again.
2. Phase two Soul Shriek after a role flip (Soul Reaper swap or the holder's
   death): the new holder walks its spirits to (0, 3) beside the stack until
   the new free tank taunts them off (iccn30 on `f12edcb70`). Recommended:
   the new holder stays at the leftover spot until its spirits are taunted
   off, then walks to (0, 3); measure the taunt lag first. Answered: plan
   decision 159, to build.
3. The first Defile's spread: it lands while the first Val'kyr wave still
   carries, and the prespread skips every bot on a Val'kyr chase (held until
   the carrier stops) and the edge casters, so they clump (ranged 0.4-1.1 yd
   apart: iccn20, 22, 14, 27); 13 of 25 `defile spread` fails, 1 Defile
   death at 25n. Recommended: a chaser already in range of its Val'kyr
   prespreads too, to a spot keeping that range. Answered: plan decision
   173, to build.
4. Externals for Soul Reaper: healers spend Pain Suppression, Guardian Spirit
   and Hand of Sacrifice 25-150 s before the first Soul Reaper (iccn19: 314,
   317, 319 s against 345 s; iccn10, 6, 8); 8 of 21 `reaper cover` fails.
   Recommended: from phase two hold Pain Suppression and Guardian Spirit for
   the Soul Reaper victim; leave Hand of Sacrifice free. Answered: plan
   decision 174, to build.

**Watch next** (the window after r14), `--guide` per pull:

- 25h `add tank` up from 3/30 and first victims the free tank up from 44 of
  71; no `addtank` stand more than 27 yd from an emerging Shambling while a
  trap sits near AT or its reach spot (icch10, 14, 30, 1, 12, 25, 22 on
  `5d8570dba`).
- 25n `add tank` unchanged (24/30): no traps there.
- `enrage` and `holder adds` on the current reader: 25h opens only with no
  hunter alive or one out of range.
- Cost: no trap hit on the free tank, 25h median wipe 2:35 no shorter.

## Round 14 (build `5d8570dba`)

**Read:** `w149-the-lich-king-25n-job5.md` and `w149-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--shockwave`,
`--shamblings`, `--adds`, `--defile` and `--tanks`, and scratch reads: each
emerge against the free tank's `lk.stand`, its distance to the Shambling and
the nearest trap; Enrage casts against stun casts, Tranquilizing Shot and the
hunters' range; holder-add turns against deaths; Defile casts against Val'kyr
waves and the ranged spread; externals against Soul Reaper; forms and hits on
tanks at the pull.

**Deaths by mechanic:** see State, Compositions. Killing Shockwaves at 25h by
victim: free tank 55 (mostly melee 2-7 yd from it at the AT face spot; icch8
1:40 killed 15 with the soulstoned free tank off AT), ranged 42, melee 26,
holder 25, healer 13.

**Failures and causes:**

- `add tank` 25h: Shadow Traps landed within 2-6 yd of AT (icch10, 14, 30, 1,
  12, 25). `SweepAround` re-latches the stand to the clear spot nearest the
  bot, here at r 31-34 from C and 31-46 yd from the emerging Shambling, so the
  emerge taunt (30 yd) never cast and it went to a non-tank. icch22: the
  reach spot sat 2.2 yd from a trap and the re-latch never moved toward it.
  icch23, 17 and 3: holding the first Shambling, still alive at 1:16, the
  12 yd cap kept it put. 8 emerges came with no free tank alive.
- `add tank` 25n (6): iccn26 0:37 first Shambling loose onto ranged (5 died);
  iccn5 and iccn23 a Shambling alive into winter, at the Quake and spirit
  spots; iccn2 and iccn18 one melee inside its 2 yd boundary; iccn16 2:39 it
  walked 11 yd to the free tank through his melee (6 died).
- `enrage` (reader): 11 of 34 "open" took a stun (mostly Hammer of Justice)
  cast 714-984 ms into the 1 s cast; no Enrage aura followed, the hunter's
  duty dropped and the Shambling didn't swing for 5-6 s, yet the next
  snapshot came after the cast time. Real opens at 25h: about 17 with both
  hunters dead, icch19 0:51 and icch16 1:14 with the hunter at 40-44 yd,
  icch20 2:28 and icch15 1:50 with it at 4 yd; 25n iccn5 5:37, both dead.
- `holder adds` (reader): most 25h turns were the free tank dying. Threat
  turns: iccn8 0:22, iccn27 0:29, icch2, 10, 1, 21 (two), 15.
- `defile spread`: question 3; later Defiles prespread 14-17 bots.
- `reaper cover`: question 4.

**Fix** (every difficulty and size; only heroic has traps):

- Free tank trap sweep (`Jobs/LichKingStands.cpp`, `Jobs/LichKingTraps.cpp`):
  `AddTankReach` hands its Shambling (the taunt's, else the nearest emerging
  one; none past the 12 yd hold cap) to `UpdateStand`. A fouled stand's
  `SweepAround` keeps to spots within 27 yd of it, else takes any clear spot
  and sweeps again after 1 s; a re-latched spot past 27 yd of it sweeps
  again. Covers the six AT cases and icch22.
- Reader: `enrage` reads a stun cast inside the Enrage cast, after its last
  snapshot still casting, as stopped once the Shambling is seen past the
  cast (a stun with a later snapshot still casting missed: iccn5 4:28 and
  one in icch15 were Tranquilized); `holder adds` skips a turn the free tank died just
  before (9 such turns, each 13-223 ms after the death); tests. Fails
  re-judged: enrage 27 to 17, holder adds 14 to 8.

Shared code: none.

**Verdict on the previous fix:** r13 in Fixes in place.

**Next window should show:** see Watch next.
