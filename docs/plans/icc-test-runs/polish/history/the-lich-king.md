# Polish history: The Lich King

Older rounds of [the polish log](../the-lich-king.md), oldest first.

## Round 1 (build `71cd04ca2`)

**Read:** `w124-the-lich-king-25n-job1.md` and `w124-the-lich-king-25h-job2.md`
(head `71cd04ca2`, two builds after it). Traces 25n: A
`631_1_the-lich-king_1796590235`, B `631_5_the-lich-king_1796590219`, C
`631_6_the-lich-king_1796636227`; 25h: A `631_2_…_1796636227`, B
`631_3_…_1796636227`, C `631_4_…_1796636227`.

**Deaths per pull** (by cause): 25n A Raging Spirit 15, Soul Shriek 9,
Shambling 3, his melee 2, Shockwave 1; 25n B Shockwave 13, Raging Spirit 8,
Shambling 7; 25n C Shambling 19, Shockwave 9, his melee 2, Raging Spirit 2;
25h A Infest 14, Shambling 6, ghoul 5, his melee 4, Shockwave 3; 25h B his
melee 8, Infest 8, Shambling 8, Shockwave 5; 25h C Shockwave 13, Shambling 11,
his melee 5.

**Picked:** Shamblings on non-tanks (98 deaths, every pull).

**Root cause**, three threat leaks and a starved free tank:

- Non-tanks put threat on adds. Casts aimed at Shamblings by non-tanks in
  25n C's phase one: healers' Shoot 69 (Icndae 41, Icndac 28), three
  warlocks' Seed of Corruption 48 (`seed of corruption on attacker`), Serpent
  Sting, Living Bomb, Corruption, Shadow Word: Pain; the same in every pull.
  The Seeds land during the 5 s emerge (0:16.7-0:17.4), so the Shambling
  emerges onto a warlock: 25n C 647 on Icndav at 0:21.2, then back and forth
  between Icndal and the free tank Icndab until Icndal dies at 0:55.9; 712
  emerges at 1:22.2 on Icndal and kills Icndal, Icndar, Icndap, Icndad and
  Icndaf by 1:37.
- Healers run `dps assist` (Icndae OK at 0:12.36) and take ghouls, then
  Shamblings, as targets: `icc lich king target hold` and the resolver cover
  tanks and DPS only (`IsLkTargetHeld`, `LichKingTargets.cpp:496` at head).
- Army of the Dead ghouls take the first Shambling in four of six pulls
  (first victim) and hold it 8-30 s in the melee by him; 25h C's 6 Shockwave
  deaths came while its victim was an army ghoul.
- The free tank's pick was the nearest loose add, else its lowest own
  (`PhaseOnePick`, `LichKingTargets.cpp:176`): with ghouls always loose it
  stood at AT on a far ghoul, so 25n C Icndab cast 4 Swipes and 4 Mauls in
  110 s and never built threat on its Shamblings. Its taunt went to the
  nearest loose add (`AssignTaunts`, `LichKingTanks.cpp:222`): at 1:21.9 it
  taunted ghoul 701, and 712, emerged at 1:22.2, waited until 1:33.7.

**Fix** (bug: the strategy already says DPS ignore the adds and the add tank
holds the pile):

- `LichKingDefinition.cpp:79-83`: `icc lich king add dot hold` blocks
  `DebuffOnAttacker` for non-tanks while live; `healer target hold` blocks a
  healer's target pickers while live, and `ResolveTarget` hands a healer him
  in phase one, two, three and the outro (no skull), so a holy paladin keeps
  Judgement of Light; `army hold` blocks
  `army of the dead` in phase one and the winters.
- `AssignTaunts`: the free tank's taunt goes to the nearest loose Shambling
  first, and to no ghoul while a Shambling is still emerging.
- `PhaseOnePick`: the free tank picks its own lowest Shambling, else the
  nearest loose add (a Shambling first), else its lowest own add.
- Reader: `--shamblings` (each Shambling's first victim, time on tanks /
  non-tanks / others, victim changes; non-tank casts on Shamblings and ghouls)
  in `--summary`; Enrage and Frenzy now counted from casts, since aura rows
  never cover creatures (the old count read 0 with Enrage cast 9 times).

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show** in `--shamblings`: each Shambling on a tank except
its first seconds after emerging, no first victim an army ghoul, non-tank
casts on Shamblings near zero (Tranquilizing Shot and heroic Frenzy duties
only); healers' `lk.target` `boss` in phase one; `lk.taunt` `add` on each
Shambling within about a second of emerging; Shambling melee and Shockwave
deaths far under 98 over six pulls. 25n should reach the first winter with
most of the raid alive.

**Verdict on the previous fix:** none, first round.
