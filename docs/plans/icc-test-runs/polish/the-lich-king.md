# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`), tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `f89dd28f9`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r4 the DPS start on a Shambling once it stands at its tank: on
  `f89dd28f9` 87 of 101 die at 25n, 5 of 59 at 25h (`42a171ef9`: 86 of 103,
  12 of 60).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone. Class stuns still
  pin one away from its tank now and then.
- Misdirection and Tricks of the Trade move all their caster's threat, on any
  unit, to the recipient for 4 s and 6 s, past every brake. Since r8 they go
  only onto the holder while the caster's pick is him: on `f89dd28f9` 25n 506
  of 507 windows on the holder, 25h 150 of 151; turns onto a recipient are
  him onto the holder (meant), a Shambling onto the holder (25n 5, 25h 10)
  and one spirit.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 (the fourth often
  1.1 s late), at 25h on 24-25 members for 14.0k (median, absorbs included),
  half a non-tank's 26-34k; its ticks (2k, +15% a tick) then kill a cloth
  member in about 5 s. On `f89dd28f9` the first clears; died a cast at the
  second A 0, B 3.7, C 0; third 7.3, 9.4, 5.4; fourth 11.1, 4.8, 12.3; then
  the tanks fall and his melee and the adds finish the raid: wipes 1:19-2:22,
  never out of phase one. Members shielded at the hit: 0.6-3.2 a cast.
  Throughput, not mana; four healers stay (decision 39). Priests per comp:
  A disc and shadow, B and C disc, holy and shadow; only disc has Soul
  Warding (no 4 s shield cooldown).
- At 25n Infest also kills in phase two (Quake + 14 s, then 22.5 s): 121 on
  `f89dd28f9` (A 74, B 25, C 22), 85 of them after a tank death there.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s, rooted 3 s,
  then attacks its top threat; a taunt only matches that top threat and
  forces it for 3 s. Since r6 DPS wait until it has stood 3 s at a tank. A
  killed spirit lives a median 36-40 s, so the third and often the second
  outlive the winter of about 70 s.
- Soul Shriek, a 15 yd cone at its victim, turns on the raid wherever a spirit
  tank walks through its spirit: at the Quake hold the spirit tanks walk from
  the rim in to 38 yd beside the raid, and on phase two's walk in. Since r7
  phase two's leftovers sit 16 yd north of the free tank's spot. Deaths on
  `f89dd28f9`: phase two 97, first winter 47, second 21, three 16.
- Phase two's entry at 25n (`f89dd28f9`): a tank dies within 11 s of its
  start (end of the first winter, the Quake hold, the walk in) in A 2 of the
  10 pulls reaching phase two, B 6 of 7, C 6 of 9 (`42a171ef9`: 4, 5 of 6,
  6); 16 of those 28 deaths the bear druid's (B, C), to Raging Spirit melee
  (15-30k a swing) and Soul Shriek (16-21k), with Pain and Suffering and Ice
  Burst. The first Soul Reaper comes about 34 s into phase two. Cause not yet
  traced.

**Compositions on `f89dd28f9`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:34-13:24, phase two 10, winter2 6, three 2; Infest 82, Soul Shriek 59, spirit melee 42, Remorseless Winter 38 | 1:34-2:06; Infest 148, ghouls 52, Shambling 47, his melee 41 |
| B | 4:15-9:55, phase two 7, winter2 1, three 1; spirit melee 82, his melee 64, Soul Shriek 53, Infest 25 | 1:19-1:51; Infest 95, his melee 67, Shambling 55, ghouls 52 |
| C | 4:30-14:26, phase two 9, winter2 3, three 2; spirit melee 73, Soul Shriek 69, his melee 51, Shockwave 27 | 1:32-2:22; Infest 111, ghouls 69, Shambling 59, his melee 50 |

**Open failures**, ranked by deaths over the 60 pulls on `f89dd28f9`:

1. Infest: 354 at 25h (all phase one), 134 at 25n (phase two 121). r9's
   shields target 25h.
2. His melee: 158 at 25h, 135 at 25n (phase two 104).
3. Raging Spirit melee at 25n: 197 (winter1 82, phase two 54, winter2 36);
   with phase two's entry tank deaths (B, C).
4. Soul Shriek at 25n: 181 (phase two 97, first winter 47).
5. Drudge Ghoul melee 173 and Shambling melee 161 at 25h.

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
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n; at 25h
  kills stay rare.
- r4: a Shambling is killable only once held at its tank, and melee DPS step
  out of its 2 yd boundary (`lk.boundary`). Verdict: works.
- r5: winter healers first in the tank cluster; DPS threat brake on held
  Raging Spirits (`lk.spiritbrake`). Verdict: works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled: its victim a tank player in
  its melee reach for 3 s, braked off it till then (`lk.spiritwait`).
  Verdict: works in all three (first-winter spirit melee 111 to 47).
- r7 (decision 33): while a spirit lives in phase two the free tank holds it
  16 yd north of its (20, 4) spot (`lk.stack` `p2 leftover`); melee DPS stand
  3 yd behind their spirit from its victim; ranged pick a spirit within 30 yd
  only. Verdict: works in A and C, partial in B (phase two Soul Shriek 204 to
  98); cost: his melee there 129 to 154.
- r8: Misdirection and Tricks of the Trade only on the holder while the
  caster's pick is him (`--redirects`). Verdict: works in all six comps
  (25h him onto a melee 23 to 0, 25n Shockwave on the holder from the pile 5
  casts killing 42 to 0, 25n phase one deaths 158 to 36, B's phase-one wipes
  4 to 0); cost: 25h Shamblings killed 12 to 5 of about 60.
- r9 (decision 47): in phase one every priest bot shields the member lowest
  in health points without Weakened Soul from 8 s before each Infest lands,
  ahead of its heals (`lk.infest`). Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11, in since r3;
"holds" read as "stands at its tank" since r4), phase two's leftover spirits
held 12+ yd north of the spare tank's spot (33, built r7 at 16 yd), four
healers at 25 and every tactic checked against the cached guides each round
(39), Infest shields in phase one (47, built r9), Soul Reaper externals once
phase two's entry tank deaths are fixed (48, waiting).

**Open questions:**

1. Shield phase two's Infests too (decision 47 says phase one)? At 25n phase
   two's Infest killed 121 on `f89dd28f9` (A 74), 88 after a tank death.
   Recommendation: yes, once the next window shows the phase one blanket cuts
   25h's Infest deaths without starving the heals.
2. Spread for each Defile (WT; WH: spread and regroup)? Recommendation: keep
   the stack: Defile killed 8 at 25n on `f89dd28f9`.
3. Drag him to the Val'kyrs to cleave them (WH)? Recommendation: no: his
   frontal and the spirits' cones would move with him through the stack.
4. Warlocks and hunters near the edge for the Val'kyrs (WH)? Recommendation:
   no: no bot code takes them back up.
5. Anesthetic Poison on an Enrage (WH)? Recommendation: no: bots don't manage
   weapon poisons.

**Watch next:**

- r9 (`--infest`): `lk.infest` windows in every phase one pull, 4-5 at 25h;
  shields inside about 6-8 a window in A, 8-10 in B and C; members shielded
  at each 25h hit well above 0.6-3.2; deaths a cast at the third and fourth
  Infest at 25h below 5-12. Cost: healer mana at the casts (25h 16-50% by the
  fourth), his and the Shamblings' melee deaths at 25h not up.
- Phase two's entry (B, C bear druid deaths); next failure candidate, then
  decision 48.
- The Quake hold's Soul Shriek (47 in the first winter).

## Round 9

**Read:** `w141-the-lich-king-25n-job1.md` and
`w141-the-lich-king-25h-job2.md` (head `f89dd28f9`, 30 pulls each, one per
pool); all 60 traces through the reader (`--redirects`, `--infest`,
`--shockwave`, `--shamblings`) and scratch scripts (deaths by phase and
mechanic; tank deaths around phase two's start with their last hits, his
victims and the tanks' `lk.taunt`, `lk.stack`, `lk.defensive`; Power Word:
Shield casts and shielded members per phase one Infest; Shamblings killed and
Shockwaves on the holder from afar, against the `42a171ef9` traces).

**Deaths by mechanic:** 25n Raging Spirit melee 197, Soul Shriek 181, his
melee 135, Infest 134, Remorseless Winter 63, Shockwave 52, Shambling melee
49, Pain and Suffering 46; by phase one 36, first winter 247 (spirit melee
82, Soul Shriek 47, Shockwave 43, Shambling 39), two 409 (Infest 121, his
melee 104, Soul Shriek 97, spirit melee 54), second winter 175, three 61.
Reached: first winter 30, phase two 26, second winter 10, three 5. 25h all in
phase one: Infest 354, ghouls 173, Shambling melee 161, his melee 158,
Shockwave 83.

**Verdict on r8** (redirects, `42a171ef9` to `f89dd28f9`): works in all six
comps. Windows: 25n Misdirection holder 354 (other tank 1), Tricks holder 152
(melee 322 before); 25h Misdirection holder 112 (tank 1), Tricks holder 38
(melee 78 before). Turns: him onto a melee 25h 23 to 0, 25n 15 to 0; him onto
the holder 25h 27 (18 before 0:20, meant); a Shambling onto the holder 25n 5
(15 onto recipients before), 25h 10 (14); a spirit 39 to 1. Shockwaves on the
holder from more than 10 yd: 25n 5 casts killing 42 to 0, 25h 3 killing 5 to
1 killing 3. 25n phase one deaths 158 to 36 (Shockwave there 69 to 9), B's
phase-one wipes 4 to 0, phase two reached 25 to 26, the second winter 4 to
10. Cost: 25h Shamblings killed 12 to 5 of about 60 (25n 86 of 103 to 87 of
101); 25h Shockwave deaths 69 to 83.

**Phase two's entry** (decision 48's gate): not fixed. Pulls with a tank
death within 11 s of its start: A 2 of 10, B 6 of 7, C 6 of 9 (`42a171ef9`:
4 of 10, 5 of 6, 6 of 9); 16 of the 28 deaths the bear druid's: iccn11
Icnlab (holder) +1.7 s and +7.1 s to his melee after spirit melee and Soul
Shriek; iccn3 Icndab +6.5 s, +8.9 s spirit melee 22-26k; iccn24 Icnyab
+3.3 s, +10.6 s; iccn29 Icofab -8.9 s. So decision 48 waits.

**Picked:** Infest (488 over both difficulties, 354 at 25h), by decision 47.
No bug behind it: the strategy left shields to the priests' generic nodes,
3.4 shield casts in the 12 s before each 25h landing, 0.6-3.2 members
shielded at each hit. The phase two entry is not small (a tank's survival
through the Quake hold), so it is next round's candidate.

**Fix:**

- `Jobs/LichKingInfest.{h,cpp}`: `UpdateInfest` in the duty pass reads his
  Infest cast (start = now less its elapsed cast time) and opens `lk.infest`
  in phase one from 8 s before each landing: the first from the pull (cast
  at 5 s, lands at 7 s), the next 24.5 s after the last cast began, open
  through a cast and at most 5 s past a late one. `GetLkInfestShieldTarget`:
  a priest bot, Power Word: Shield known and ready, shields the member with
  the lowest health points in range (40 yd) and sight without Weakened Soul.
- `IccLichKingInfestShieldTrigger` and `Action` at `ACTION_RAID` + 9.5 (below
  the plague cure and walk, above every heal).
- Reader `--infest`: members shielded at each hit (an absorb on the hit's
  stamp counts, the hit's own removal comes first), the `lk.infest` windows
  and shields cast inside them. Tests.
- Boss doc: Infest row, Duties, Decisions, Targets, Test runs, What a trace
  answers.

Not fixed: phase two's entry; Infest in phase two (question 1); the Quake
hold's Soul Shriek.

Shared code: none.

**Next window should show:** see Watch next r9.
