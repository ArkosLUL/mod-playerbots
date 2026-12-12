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

**Fight model** (builds `71cd04ca2` to `f094c7a60`):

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
  the raid never leaves phase one (median wipe 2:24, him at 90%).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre;
  a victim change mid-cast turns the cone. A stun cancels its 1 s Enrage
  cast. At AT a Shambling stands within reach of the holder's Thunder Clap,
  Swipe and Shockwave and of a Challenging Shout aimed at it, which also takes
  him (10 yd plus his 5.5 yd reach).
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. Group heals clear it: with four healers alive 1.3% of members
  hit died per phase two Infest at 25n on `f1cd37a61`, 25.5% once r10's split
  heals replaced them.
- `lk.line` leaks: pets, Death and Decay, Starfall and procs took him up to 2%
  (0.05% a second) while it held on `f094c7a60`.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s. Soul
  Shriek turns on the raid wherever a spirit tank walks through its spirit.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it.
- Tanks enter Bear Form or Defensive Stance only at the pull (20 of 30 25h
  pulls at 0:00-0:04); a druid at AT died to one hit at 0:01.5 (iccn8).

**Compositions on `f094c7a60`** (10 pulls each, all wipes, 0 clean):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 63% | phase one only, best 88% |
| B | phase two 8, best 64% | phase one only, best 89% |
| C | phase two 10, winter2 1, best 39% | phase one only, best 87% |

25n deaths: Soul Shriek 209, his melee 171, Infest 169, Raging Spirit melee
157, Shockwave 101, Shambling melee 52; median pull 5:14 (9:57 on
`f1cd37a61`). 25h: Shambling melee 241, his melee 213, Shockwave 199, Infest
177, ghoul melee 143.

**Open failures**, ranked by pulls missed on `f094c7a60` (r11 targets
1-4):

1. Shamblings on the holder: `holder adds` fails 12 of 30 at 25n (3 on
   `f1cd37a61`) and 14 at 25h; `add tank` 15 of 30 and 25 of 30.
2. `defile spread` 14 of 14: the spread starts at the 2 s cast, members
   still 2.7-4.0 yd apart at the landing (question 2).
3. `winter adds` 16 of 29 at 25n (0 on `f1cd37a61`).
4. Infest in phase two at 25n and phase one at 25h (above).
5. `enrage` open: 13 of 30 at 25n, 19 at 25h; 8 at 25n open in a winter or
   phase two, where the stun duties don't run.
6. `edge casters` 16 of 20; `ghouls` 20 of 30 at 25h; `healer split` 3 and
   10 of 30 (not root-caused).
7. Tank form at the pull (fight model).

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s,
  and spares ghouls its taunt 55.5-63 s after the last Shambling appeared.
  Works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling threat
  brake; every non-holder off him at 72% while a Shambling lives. Works at
  25n until r10; at 25h kills stay rare.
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
  `f094c7a60`: infest cover 59/60, tanks 60/60, reaper swap 10/11, reaper
  cover 8/12, valkyr split 9/18, valkyr drops 22/28; enrage fell from 28/30
  to 17/30 at 25n with r10's Shambling flips.
- r10 (decisions 86, 87, 88, 91, 92, 95, 96, 97, 114, 123), verdict on
  `f094c7a60` (A/B/C; before, `f1cd37a61` re-read): soulstones 60/60,
  nitro 60/60, works; valkyr drag 5/7, 5/6, 4/7 (3/30), works; edge casters
  3/7, 0/6, 1/7 (0/30), partial; healer split 25n 10/10, 8/10, 9/10, 25h
  5/10, 7/10, 8/10, partial and costs Infest deaths (r11); ghouls 25h 4/10,
  3/10, 3/10 (8/30), no change; add tank 25n 6/10, 2/10, 7/10 (30/30), 25h
  3/10, 0/10, 2/10 (11/30), regressed (r11); defile spread 0/7, 0/3, 0/4
  (6/24), fails. Edge walk, push and sacrifice too rarely reached to judge.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked bots' pets moved off; raid healers yield to
  group heals; see Round 11. Verdict pending.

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
87, 88, 91, 92, 95, 96, 97, 114, 123; kept as they are: 90 (no Anesthetic
Poison), 93 (no Infernal), 94 (Vile Spirits extras wait), 119 (loose centre
stack, 13 spots 6 yd apart). Every mechanic is polished until bots do it in
every pull, not some.

**Open questions** (recommendation after each):

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached once on `f094c7a60`. Recommended: defer until phase
   two holds again.
2. Defile spread (decision 86): starting at the 2 s cast, no pull spreads in
   time. Recommended: walk to the spread spots 3 s before each Defile is due
   (the core casts it 38 s into the phase, then 32.5 s after the last, later
   when another cast pushes it), back to the stack after its landing.
3. AT beside him (decision 92): if r11 leaves `holder adds` failing, move AT
   out of the holder's area reach, 14 yd or more from his spot, on the same
   bearing. Recommended: wait one window.

**Watch next** (the window after r11), `--guide` per pull:

- `holder adds` 0 at 25n and 25h; `--tanks` no Challenging Shout or Roar
  with him within 15.5 yd (22 of 23 at 25n, 13 of 14 at 25h), phase one
  holder swaps to the free tank near 0 (55 at 25n, 37 at 25h); `add tank`
  back to 30/30 at 25n.
- `winter adds` 0 at 25n; `--shamblings` no pet casts on him under `lk.line`
  (about 1,100 on `f094c7a60`).
- `--infest`: deaths per phase two Infest hit back near `f1cd37a61` (1-5%
  with three or four healers); Chain Heal, Circle and Prayer of Healing back
  in the healers' mix; `healer split` must not drop.
- `enrage` back to 28/30 at 25n; phase two held as long as on `f1cd37a61`
  (median 274.5 s against 38.9 s).
- Cost: the holder's threat on him (more brake trips), Thunder Clap's slow on
  him less often, Infest deaths at 25h phase one.

## Round 11 (build `f094c7a60`)

**Read:** `w145-the-lich-king-25n-job5.md` and `w145-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces and on the 60 of
`f1cd37a61`, `--phases`, `--shamblings` and scratch reads: Shambling victims
by tank role, AoE taunts against his distance, role swaps, `lk.line` spans
with his health, casts on him under the line, deaths per Infest hit by
healers alive.

**Deaths by mechanic:** 25n Soul Shriek 209, his melee 171, Infest 169,
spirit melee 157, Shockwave 101, Shambling melee 52; by phase against
`f1cd37a61`: phase one 7 → 95 (Shockwave 52), the first winter 98 → 243,
phase two 586, held a median 38.9 s (274.5). 25h Shambling melee 241, his
melee 213, Shockwave 199, Infest 177, ghoul melee 143, all in phase one.

**Failures and causes:**

- Shamblings on the holder: their time on the holder at 25n went from 10.8 s
  to 155.4 s over 30 pulls; phase one role swaps with both tanks alive 1 →
  53 (25h 45 → 51). Of 23 Challenging Shouts and Roars at 25n, 22 had him
  within 15.5 yd and 18 role swaps came right after one (iccn2 0:50.650: the
  free tank's shout took him, `lk.tank` flipped, the old holder taunted the
  add back). `AoeTauntSpell` (`Jobs/LichKingTanks.cpp`) checked only the
  spell. 20 Shamblings turned from the free tank onto the holder, most after a
  holder Thunder Clap, Swipe (Bear) or Shockwave, the add 9.4-10.7 yd off at
  AT: the splash multiplier let every tank through
  (`Classes/LichKingMultipliers.cpp:81`).
- Shamblings into the first winter: under `lk.line` non-holders still hit him
  (25n: about 1,100 pet casts, Shadow Bite 318, Frostbolt 253; Death and
  Decay 111, Starfall 50): `IccLichKingBrakeStopAction` stopped the bot, never
  its pets. Lines lasted 1-83 s from 70.3-72% down to 70%.
- Infest: deaths per hit with four healers alive, 25n phase two 1.3% → 25.5%,
  three 3.5% → 18.8%; 25h phase one four 21.3% → 29.0%. The split heal node
  (`LichKingDefinition.cpp:77`, ACTION_RAID + 1.5) casts single-target heals
  ahead of the engine's Chain Heal, Circle and Prayer of Healing, and under
  five healers nobody keeps the engine.
- Enrage open (25n 3 → 14 in phase one) follows the flips above.

**Fix** (every difficulty and size):

- No Challenging Shout or Roar while him within its 10 yd reach plus 2 yd,
  at the election and the cast (`Jobs/LichKingTanks.cpp`).
- In phase one, with a free tank assigned, the holder's area damage within 12
  yd of a Shambling not on it is held while that one is not yet held at its
  tank or its victim leads the holder's threat by under 40k
  (`HolderMayFlip`, `Jobs/LichKingPlague.cpp` `GetLkSplashAdds`); the free
  tank stays unheld.
- The brake also fires on a braked bot's pet or guardian whose victim it is
  braked on: the minion's cast stops, it goes to the bot's pick, else all
  are called back (`Classes/LichKingTriggers.cpp`, `LichKingActions.cpp`).
- Raid healers skip the split while the engine's `group heal setting` fires
  (`Jobs/LichKingHealers.cpp`).
- Reader: `--guide` `holder adds` and `winter adds`, `--tanks` phase one
  holder swaps and area taunts near him, with tests. On
  `f094c7a60` `holder adds` passes 18/30 at 25n and 16/30 at 25h, `winter
  adds` 13/29 at 25n (27/30, 22/30 and 30/30 on `f1cd37a61`).

Shared code: none.

**Verdict on the previous fix:** r10 in Fixes in place.

**Next window should show:** see Watch next.
