# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits` and
`--infest`), tests in `tools/botobs/tests/test_the_lich_king.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`. Older rounds:
`history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `a0320f695`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r4 the DPS start on a Shambling once it stands at its tank: at
  25n 99 of 104 die, 8-55 s after the DPS start (median 29 s); at 25h 16 of
  59, in 38-68 s.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone. Class stuns still
  pin one away from its tank now and then (casts 6 yd or more off: 25n 4,
  25h 9).
- Infest lands at about 0:07, 0:30, 0:52 and 1:15, at 25h on 24-25 members
  for 13.3k (median), half a non-tank's 26-34k; its ticks (2k, +15% a tick)
  then kill a cloth member in about 5 s. The first two clear (median 4-5 s).
  At the third the four healers cast all the time (median 100% of the 8 s
  after it) yet put 36k/s on the infested (12k/s on tanks, 17k/s overheal)
  against 35k/s of ticks and 8k/s of other damage on them: a median 8 die
  with it on, 9 at the fourth (29 of 30 pulls each), then the tanks fall and
  his melee and the adds finish the raid: wipes 1:25-2:21, never out of
  phase one. Throughput, not mana (open question 2).
- At 25n the first winter comes in 29 of 30 pulls, phase two in 28 (a median
  16 alive), the second winter 4 times. Each winter a Raging Spirit (2.66M)
  spawns every 20 s, rooted 3 s, then attacks its top threat; the spirit
  tank's taunt only matches that top threat and forces it for 3 s, after
  which a member past 110% (melee) or 130% (ranged) of the tank takes it.
  Soul Shriek is a 15 yd cone at its victim. A killed spirit lives a median
  37 s, so the third (spawned 44 s in) and often the second outlive the
  winter of about 70 s: 1 leftover in 12 pulls, 2 in 13, 3 in 1. Leftovers go
  to the free tank at (20, 4) in phase two, 9 yd from the stack at K2: Soul
  Shriek there is phase two's first death in 15 of 28 pulls, 3.5-5 s in.

**Compositions on `a0320f695`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:34-13:55, phase two 10 (alive 7-25), winter2 2; Soul Shriek 72, Raging Spirit 66, Infest 62, his melee 51 | 1:25-2:20; Infest 136, Shambling 57, ghouls 53, Shockwave 42 |
| B | 4:31-9:49, phase two 9 (alive 2-25), winter2 1; Raging Spirit 92, Soul Shriek 58, his melee 52, Shockwave 36 | 1:28-2:21; Infest 111, his melee 60, Shambling 58, ghouls 56 |
| C | 4:29-9:10, phase two 9 (alive 2-24), winter2 1; Raging Spirit 80, Soul Shriek 71, his melee 48, Infest 27 | 1:33-2:21; Infest 109, ghouls 64, his melee 55, Shambling 46 |

**Open failures**, ranked by deaths over the 60 pulls on `a0320f695`:

1. Raging Spirits at 25n: melee 238, Soul Shriek 201. The first winter 168
   (76 flips off a live tank, r6 targets them), phase two's leftovers 242
   (open question 1), the second winter 29.
2. Infest at 25h: 356 (open question 2); 25n 104, 98 of them in phase two.
3. His melee: 151 at 25n (phase one 28, phase two 123, once its tanks die to
   spirits, Soul Shriek and Soul Reaper), 151 at 25h.
4. Drudge Ghoul melee: 173 at 25h.
5. Shamblings: melee 161 at 25h, 41 at 25n; Shockwave 97 at 25h, 68 at 25n
   (43 in the first winter, a Shambling still alive there).
6. B's spirit tanks (warrior, bear) at 25n die in 10 of 19 first-winter
   tankings (A 2 of 20, C 5 of 18).

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared. Verdict: works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling, lowest first, ranged within
  30 yd; a per-Shambling threat brake (`lk.addbrake`); every non-holder off him
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n (alive at
  the first winter from 60 of 60 to 10); at 25h kills stay rare.
- r4: a Shambling is killable only once held at its tank, and melee DPS step
  out of its 2 yd boundary (`lk.boundary`). Verdict: works; Shockwave 229 to
  65 (25n) and 110 to 58 (25h), inside-boundary deaths 77 to 2 and 48 to 2.
- r5: winter healers first in the tank cluster; DPS threat brake on held
  Raging Spirits (`lk.spiritbrake`). Verdict: works in A and C (first-winter
  spirit melee 58 to 28 and 58 to 41, spirit tanks dead 7 of 20 to 2 of 20
  and 10 of 20 to 5 of 18), partial in B (in the winter 10 times, not 6, its
  tanks still dead 10 of 19); flips off a live tank barely moved (87 to 76).
- r6: DPS take a Raging Spirit only once settled: its victim a tank player in
  its melee reach for 3 s, braked off it till then (`lk.spiritwait`).
  Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), four healers at 25 unless a fifth is shown necessary,
druids Innervate healers (8), DPS kill each Shambling once the add tank holds
it, him above 70% while one lives (11, in since r3; "holds" read as "stands at
its tank" since r4).

**Open questions:**

1. Phase two keeps every leftover spirit on the free tank at (20, 4), 9 yd
   from the stack (boss doc Layout, from the WT diagram), so Soul Shriek's
   15 yd cone sweeps the stack: on `a0320f695` 64 casts hit 436 members at
   25n and it is phase two's first death in 15 of 28 pulls. Recommendation:
   while a spirit lives, the free tank holds it 12 yd or more north of him on
   the holder's side, spirit between them and the free tank outward, so the
   cone points away from K2; back to (20, 4) once none lives. The holder and
   the stack stay as they are.
2. A fifth healer at 25h? Infest is 25h's top killer (356): at the third
   one the four healers cast all the time yet put 36k/s on the infested
   against 35k/s of ticks, so a median 8 die with it on, 9 at the fourth.
   A fifth adds about a quarter. Recommendation: yes at 25h only, the
   design's italic healer (A holy priest, B resto druid, C holy paladin) for
   a DPS; 25n keeps four, its Infest deaths come in phase two after the
   spirits.

**Watch next:**

- r6 (25n, `--spirits`): each first-winter spirit's "DPS after" about 5-8 s,
  not 0.0-0.4 s; flips off a live tank far under 76 in the first winter;
  deaths "before a tank held it" far under 59 and "after it left a live
  tank" under 86; first-winter spirit melee under 111. The cost: a killed
  spirit's life not far over 37 s and leftovers into phase two not above
  today's (Soul Shriek in phase two not above 143). If settled spirits still
  flip: a longer settle, or Misdirection and Tricks of the Trade on the
  spirit tanks.
- B's spirit tanks at 25n, once the flips are gone.
- 25h Infest per the answer to question 2.

## Round 6

**Read:** `w133c-the-lich-king-25n-job4.md` and
`w133c-the-lich-king-25h-job5.md` (head `a0320f695`, 30 pulls each, one per
pool); all 60 traces through the reader (`--phases`, `--spirits`) and
scratch scripts (deaths per phase; each spirit flip off a live tank with the
new victim's `lk.spiritbrake`, `lk.target` and the time since the last taunt;
per spirit its first DPS cast, first taunt and arrival at its tank; Infest
damage, healing and healer activity at 25h; the spirit figures per
composition on `4f95646ef`'s 60 traces too); rows cited from 25n
`631_480_…_1796675906` (iccn24).

**Deaths by mechanic:** 25n Raging Spirit melee 238, Soul Shriek 201, his
melee 151, Infest 104, Shockwave 68, Shambling melee 41, Pain and Suffering
36, Remorseless Winter 27; by phase one 65, first winter 287 (spirit melee
111, Soul Shriek 57, Shockwave 43), phase two 484 (Soul Shriek 143, his melee
123, spirit melee 99, Infest 98), second winter 87. 25h Infest 356, ghouls
173, Shambling melee 161, his melee 151, Shockwave 97, all in phase one.

**Verdict on r5** (first winter, `4f95646ef` to `a0320f695`): A works (spirit
melee 58 to 28, Soul Shriek 22 to 7, spirit tanks dead 7 of 20 to 2 of 20);
C works (58 to 41, 44 to 22, 10 of 20 to 5 of 18); B partial (in the winter
10 times, not 6: spirit melee 49 to 42, Soul Shriek 10 to 28, tanks dead 5
of 10 to 10 of 19). The (7, 62) tank's nearest healer 13 yd (44), its
healing 3.1k/s (1.8k); phase two reached 25 to 28; deaths after a spirit
left a live tank 142 to 86. Flips off a live tank 87 to 76 (this round's
count): the brake doesn't stop them. Pain and Suffering in the first winter 8
to 14 (C 5 to 12), Remorseless Winter 25 to 27.

**Picked:** Raging Spirits at 25n (439). Phase two's 242 are leftovers on the
free tank by the stack, open question 1, not built; this round takes the
first winter's 76 flips off a live tank (ranged 59, melee 16, healer 1).

**Root cause**, a bug against the intent that each spirit stays on its spirit
tank: DPS start on a spirit at its spawn, before any tank holds it.
On `a0320f695` `WinterPick` (`Jobs/LichKingTargets.cpp:88`) handed ranged DPS
any spirit in combat within 30 yd and melee any after the held one,
`LatePhasePick` (`:303`) any in combat. Medians over 84 first-winter spirits:
the first DPS cast 0.4 s after it appears, the first taunt 3.5 s, at its tank
(a tank its victim within
6 yd) 5.0 s. A taunt only matches the top threat (`Spell::EffectTaunt`,
`MatchUnitThreatToHighestThreat`), so the threat DPS built before it, plus
spells in flight, procs and DoTs once the brake engages, pass 130% by the
aura's end: 47 of 72 flips came 2.9-3.4 s after the last taunt on the spirit,
and 59 of 76 new victims were braked at the flip or in the 3 s before.
iccn24 spirit 724: appears 3:00.455, ten ranged cast at it from 3:00.515, it
attacks Icnyan (elemental) 3:03.242, Icnyaa taunts 3:03.540, Icnyan braked
3:04.686 with a Lightning Bolt and an Overload still landing, the spirit on
Icnyan 3:06.736, then Icnyar, Icnyal, Icnyar until the next Hand of
Reckoning 3:11.032.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `State/LichKingTick.cpp:137` `Scan`: a spirit is settled once a tank
  player, its victim, has held it in its melee reach (then within 8 yd) for
  3 s (`SPIRIT_SETTLE_MS`); a new victim restarts the count
  (`LkState::spiritHolds`).
- `Jobs/LichKingTanks.cpp` `UpdateBrake`: a DPS bot is braked on an
  unsettled spirit while a bot tank can take it (a winter: either spirit
  tank; else the free tank), `lk.spiritwait`, so the pickers skip it, melee
  by the held spirit wait, and the brake's stop, multiplier and target hold
  keep `dps assist` off it (review: a bare no-pick let `dps assist` choose;
  on `a0320f695` its first cast after one hit a Raging Spirit 181 times in
  the 25N winters).
- Reader `--spirits`: per spirit how many DPS bots `lk.target` handed it and
  how long after it appeared the first did; `lk.spiritwait` spans. Test.
- Boss doc: Mechanics, Duties (`GetLkTarget`), Decisions, Known gaps, Test
  runs, What a trace answers.

Not fixed: phase two's leftovers (open question 1); Infest at 25h, which is
throughput (open question 2: at the third Infest 24 members take 13.3k, the
healers busy 100% of the time put 36k/s on them against 35k/s of ticks; the
only idle is priests' wands, 68 casts over 148 priest windows); B's spirit
tanks; his melee in phase two.

Shared code: none.

**Next window should show:** see Watch next r6; also no rise in deaths
"before a tank held it" on the spirits' summoners and no fall in spirits
killed inside the first winter.
