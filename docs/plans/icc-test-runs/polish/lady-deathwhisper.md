# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--kicks` the
Frostbolt and Deathchill Bolt kicks, `--guide` the video guide's tactics),
tests in `tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Phase 1 waves of 7 at 25, the same every
wave: the low door fanatic-adherent-fanatic, the high door
adherent-fanatic-adherent, 1 at the entrance at x -524 on the stairs behind
the raid; from 5 s, every 60 s (N) or 45 s (H). Heroic phase 2 adds 3 from one
door every 45 s, alternating. 25H Cult Fanatic damage modifier 80.5 (25N 56.3),
Deformed 241.5: a swing kills cloth in one or two hits. Every fanatic kind
casts Shadow Cleave on its victim, first at 14-16 s, then every 9.5-11 s: a
104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd reach, and anyone
within 2 yd of the fanatic. Adherents melee their victim and cast Deathchill
Bolt on it (2 s, every 9-13 s, kickable); Shroud of the Occult reflects
spells, so only a physical kick lands on a shrouded one (a Reanimated one only
takes no magic damage, 71234, so any kick lands).
Adds open on a random player and go to healers on heal threat. Phase 2: every
12 s 3 shades (25H) each chase the player nearest its spawn bar her victim,
rooted 2 s, then 5.1-5.3 yd/s for 5 s; it blasts only on its own victim, its
first swing (71494 procs on its melee hit), 20 yd round the victim for ~23k
(25H; 25N hits the victim only); touching anyone else does nothing (Round 9
check). A bot mid-cast runs no triggers, so it can't dodge.

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at 2:41-4:19 (median 2:50). 25H
needs about 5 min of phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on
`6e62e1cd2`, 20 on `f1cd37a61` (A 7, B 5, C 8; 4:26-6:33).

What kills 25H on `f1cd37a61`: all 30 wipe at 4:08-10:39 (median 7:13; A
4:08-10:39, B 4:12-10:08, C 4:48-10:22; 4:10 on the build before). The first
tank dies at 0:19-10:03 (median 4:02), 19 of 30 in phase 1. Deaths: fanatic
melee 310 (30 pulls), her melee 149 (20), adherent melee 98, Shadow Cleave 97,
Frostbolt Volley 59 (15), Necrotic Strike 38, Vengeful Blast 38 (10), Death
and Decay 26, Deathchill Bolt 20, Shadow Bolt 14, Deathchill Blast 13. On
`6e62e1cd2` a phase 1 tank under 35% lived a median 3.6 s more.

**Status on `f1cd37a61`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
4:06-5:19, median 4:22, 0-3 deaths): done rule met. 25H: A 0/10, B 0/10,
C 0/10, all wipes, 29-34 deaths.

**Open failures, 25H, ranked** (30 pulls, `f1cd37a61`):

1. The first tank dies in phase 1 in 19 of 30, fanatic melee 10.3 deaths a
   pull. Round 9 moves the tanks to the platform corners (decision 64) and
   kites the Deformed (65, which killed 21 tanks); the defensive window
   (decision 57) is not built.
2. Phase 2 (reached in 20 of 30): her melee 149 deaths; the pickup over 10 s
   in 5 of 20. Round 9: takeover cooldowns (67), pickup Nitro (114).
3. Phase 2 raid damage: Volley 59, Vengeful Blast 38 (43 of 854 shades
   blasted), Death and Decay 26; Aura Mastery on a volley 42 of 92 casts.
   Round 9: shade escape (66), Aura Mastery and Divine Sacrifice turns (99).
4. Adds up at the break in all 20 (the push hold fails at heroic); adherent
   melee 98, Shadow Cleave 97, Necrotic Strike 38; Deathchill Blast landed 187
   of 432. Round 9: one interrupter per adherent spot (100).
5. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold and no Dominate Mind duty while chased: works; mid-cast
  victims 58 of 96 blasts to 1 of 59.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: phase 1 replaced by the corners in Round 9; the 25H phase 2
  add tank keeps them.
- R3 tank pick (`TankPick` `threat` tier): works; 25H fanatic losses 2.6 to
  1.2 a pull-minute.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only; 25H ranged on her 60-99% of phase 1.
- R4 pickup tank (`ldw.pickup`): works; the third bot tank picks her up at 25
  (guide round): 25H pass 15 of 20, 25N 30 of 30.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 201 on `42a171ef9`, 97 on `f1cd37a61`.
- R6 melee fanatics first under the barrier (decision 42): works; fanatic
  melee deaths 18.6 to 11.8 a pull.
- R6 healer stand (`ldw.heal`, decision 41): works; a tank holding adds had no
  healer in 40 yd 0-15% of the time.
- R7 Deathchill Bolt kick duty (`ldw.kick`): works; 25H bolts before the first
  tank death kicked 10% to 64-69%.
- R8 entrance add to the tank holding the fewest adds (decision 56): works;
  25H 209 of 218 (107 of 174 before), 25N 87 of 94.
- Guide round (`--guide` lines, 25H pass/FAIL over A, B, C; 25N): works on
  two tanks share her 19/1, 26/4; tanked at the center 18/2, 27/3; lust 14/6,
  29/1; Vampiric Might purged 29/1, 18/2; area damage held for Mind 30/0
  both; Frost Resistance Aura 20/0, 26/4; dominated deaths 23/7, 25/5.
  Partial: add tank at the next door 7/8; reanimated adds die fast 12/18,
  18/0. Fails at heroic: wave cleared before the push 0/20 (25N 28/2);
  Deathchill Blast kicked 0/29 (25N 6/1). Aura Mastery on volleys 3/14, 8/22,
  rebuilt in Round 9.
- Round 9 (decisions 64-67, 99, 100, 114): verdict due; baseline in Round 9.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): 25H 266 a window,
  25N 214, none left for a pickup; gated by decision 114 in Round 9.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Phase 1: the raid on her platform, each side's tank bringing its adds to
the platform corners, a Frost Trap between them (decision 64, replacing 13);
the Deformed Fanatic kited while casters kill it (65); the takeover tank fires
its damage cooldowns (67). Shades: outrun, after the check that one blasts
only on its victim (66); Divine Sacrifice in turn for their blasts, Aura
Mastery with Frost Resistance Aura in turn for Frostbolt Volley (99); her tank
dragging her off a shade deferred (101). One fixed interrupter per adherent
spawn spot, three players taking turns on her Frostbolt, each with a backup
(100). Nitro Boosts only where the run decides a death (114). Curse of Torpor
kicks and a death knight range tank skipped (98). Hunters Misdirect the
entrance add as it spawns (decision 14) onto the tank holding the fewest adds
(56). Phase 1 ranged stay on her while melee kill the adds, heroic only
(decision 29, with the Deformed and Reanimated picks). A change runs at every
difficulty unless its mechanic is heroic only or a window shows normal loses
by it (decision 30). Healers within 40 yd of the tanks (41). Melee kill a
Reanimated Adherent, then fanatics, before adherents in phase 1 (42).
mod-dungeon-scale keeps the mana percent on a rescale (43, module commit
`1092464`). A tank holding a Cult or Deformed Fanatic presses its weakest
defensive from 60%, the others from 35% (57, not built yet). Done call: 25N
met on `e01f91cf8`, `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`, `98994c87b`
(A 10, B 9, C 10), `6e1e78f04`, `42a171ef9`, `b377e9b0b`, `6e62e1cd2` and
`f1cd37a61` (30 of 30 where not given); no change may cost 25N.

**Open questions.** None.

## Round 9 (on `f1cd37a61`)

**Read.** `w144-lady-deathwhisper-25n-job3.md`,
`w144-lady-deathwhisper-25h-job4.md`; `--guide`, `--barrier`, `--adds` and
`--shades` over all 60 traces; scratch scripts for first tank deaths, shade
legs and Nitro uses, Deformed lives; spell 71494's DBC row.

**Deaths.** 25N: 30 kills, 0-3 deaths (median 0): fanatic melee 7, the rest
player spells. 25H: 30 wipes, 29-34 deaths: fanatic melee 310, her melee 149,
adherent melee 98, Shadow Cleave 97, Volley 59, Necrotic Strike 38, Vengeful
Blast 38, Death and Decay 26, Deathchill Bolt 20, Shadow Bolt 14, Deathchill
Blast 13, Frostbolt 8.

**Picked.** The change set is decisions 64-67, 99, 100 and 114, as the window
assigned; evidence behind each:

- 64: the side tanks stood at the door stands (`DeathwhisperTanks.cpp:231` on
  `f1cd37a61`), a median 32 yd off the corners in 631_92; ranged and healers
  8% on her platform.
- 65: 25H 55 Deformed lived a median 12 s on a tank and killed 21 tanks and
  22 melee.
- 66, the check: Vengeful Blast is cast by 71494, a proc aura (aura 42,
  ProcTypeMask 4: done melee auto attack), so a shade blasts only on reaching
  the victim it swings at. Escape: the dodge took the nearest clear spot
  (`DeathwhisperHazards.cpp:225`), legs ending 16 yd off (`LDW_SHADE_CLEAR`);
  in 631_117 `reach melee` walked the victim back, then a wall at y 2272
  cornered it past the shade. 25H 43 of 854 shades blasted, killing 38.
- 114: Nitro went on every shade dodge (`DeathwhisperActions.cpp:61`): 25H 266
  (blasted 2.4% against 6.4% without), 25N 214 where one blast hits one
  player; none on a pickup (5 of 20 25H pickups over 10 s).
- 67: tank damage cooldowns fired only on a real player's pull order.
- 99: Aura Mastery on a volley 42 of 92 25H casts; no Divine Sacrifice duty.
- 100: one free kick pool by guid (`DeathwhisperInterrupts.cpp:143`):
  Deathchill Blast landed 187 of 432 25H casts, bolts 64% kicked.

**Fix.** Every difficulty and size; Nitro shade gating heroic or lethal.

- Corners (`ldw.door`): a side tank with no add pick, her or its own add
  walks to (-626.0, 2194.0, 51.26) low or (-626.0, 2228.8, 51.0) high.
  Platform: ranged and healers on a 3.5 yd ring at (-638.0, 2211.4, 51.55)
  behind her, only while their target and tanks stay in reach. The
  lowest-guid hunter off Misdirection duty and unchased lays Frost Trap at
  (-626.0, 2211.4, 51.79) (`ldw.trap`).
  Derived from walked floor z 51.0-51.9, not navprobed.
- Deformed kite (`ldw.kite`, `DeathwhisperKite.cpp`): its tank keeps 8 yd
  past its reach, near its corner, generic movers held.
- Shade escape: 15 yd trigger, 24 yd clear, legs 28/20/13 yd on 13 bearings
  scored away from the shade and inside the room, held while chased; Nitro on
  a leg of 10 yd or more only on heroic or a lethal blast (`ldw.nitro`).
- Pickup tank over 20 yd from her uses Nitro; the takeover tank fires Avenging
  Wrath, Berserk, Dancing Rune Weapon, Berserking or Blood Fury within 10 s
  of taking her, which other tanks hold (`ldw.takeover`).
- Aura Mastery by the lowest-guid ready paladin on each volley; Divine
  Sacrifice when a shade nears its victim and the blast would hit 3 or more
  (heroic) or kill it (`ldw.sacrifice`); both held for these duties.
- Interrupters: one per adherent spawn spot, physical kicks first
  (`ldw.spot`); a melee one targets its spot's adherent. Frostbolt: 3 slots
  each with a backup (`ldw.rota`), the nth to slot ((n-1) mod 3)+1.
- Reader: 10 `--guide` lines with a fixture and 10 tests. Shared code: none.
- Review: the escape clears every shade on the victim (on `f1cd37a61` 208 of 852 25H shades shared
  their victim with another); Divine Sacrifice skips a rooted shade (593 of 852 spawned within 10 yd
  of their victim); a spot interrupter in the Frostbolt rotation still kicks its own spot in phase 2.

**Next window should show** (baseline on `f1cd37a61`, 25H then 25N FAIL
counts): corners median within 6 yd (FAIL 30, 30); platform 70% (FAIL 30,
30); trap down 60% of phase 1 (FAIL 30, 30); Deformed kill nobody (FAIL 14,
2); shades at most 2% blasted (FAIL 12, 12); Nitro only on shades and pickups
(FAIL 19, 30: no note before); takeover cooldowns timed (FAIL 15, 30); Divine
Sacrifice on blasts (FAIL 25, 17); bolts 80% kicked (FAIL 25, 12); Frostbolt
90% (FAIL 9, 8). 25H fanatic melee under 10.3 a pull and no rise with melee
spot interrupters off the fanatics; 25N stays clean.

**Previous fix verdict (guide round).** Mostly works, kept; per tactic in
State's Fixes in place. Pickup 25H A 6/1, B 3/2, C 6/2 pass/FAIL, 25N 30
pass. Fails at heroic in every composition: the push (A 0/7, B 0/5, C 0/8)
and Deathchill Blast (A 0/10, B 0/9, C 0/10); Aura Mastery on volleys A 0/7,
B 1/2, C 2/5. Pulls ran longer (25H median 4:10 to 7:13, break 13 to 20 of
30); one build, no call on the outcome.
