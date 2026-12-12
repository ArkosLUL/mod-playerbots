# Polish log: Deathbringer Saurfang (25N, 25H)

Trace slug `deathbringer-saurfang`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-deathbringer-saurfang` (stage B): preDone 0, 1, 2, the event
NPC (Muradin 37200, the pools are all Alliance) un-hidden, each pull started
from its gossip with the raid in the room, never an engage. Reader
`tools/botobs/bosses/deathbringer_saurfang.py` (`--guide` judges the guide
tactics, `--opening` the intro, `--kites` the kites, `--sight` each slot's
sight, `--beasthits` beast hits on non-tanks, `--taunts` tank taunts at
beasts and the Scent windows), tests in
`tools/botobs/tests/test_deathbringer_saurfang.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/deathbringer-saurfang.md`. Older rounds:
`history/deathbringer-saurfang.md`.

## State

**Fight model.** Each pull replays his intro: the gossip starts fixed core
timers, the NPC reaches its first step about 30.4 s later (Horde 27.3 s),
and he attacks the nearest player 15.6 s after that (Horde 66.2 s), so the
pull lands about 46.0 s after the gossip (Horde 93.5 s). Until then he is
immune, can't attack and drops any combat. Blood Power (0-100) rises with
his spell damage and +3 per beast hit; at 100 he Marks a random non-tank,
permanently: each of his swings then hits every marked player for 6.2-6.8k
(25), armor ignored, and a marked death heals him 5% (20% heroic). Rune of
Blood on his victim every 20-25 s leeches and heals him: the other tank
taunts at once. Boiling Blood on 3 players every 15-20 s. Blood Nova every
20-25 s hits everyone within 12 yd of a ranged victim: 10 slots 13.5 yd
apart. Blood Beasts from 30 s after the pull, every 40 s, 5 at 25, 8 yd/s,
-95% area damage; on heroic Scent of Blood 10 s after each wave slows the
raid 80% and gives the beasts +300% damage. Frenzy at 30%. Berserk 8 min
(6 min heroic). 25H kills land 5:00-5:50, so one marked death (+20%) there
turns a kill into the berserk.

**Status.** `f6aff54e5` (60 pulls): 25N done, 30 of 30 clean, kills
3:47-4:44; 25H not, clean A 6, B 7, C 10 of 10. All seven 25H wipes were
the berserk after a marked death: six on slot 11, one the slot 7 bait
paladin planned onto its own Mark. Slot 11's holders took most other
deaths. Round 3 (decisions 138, 139, 140, 147 and the Mark plan) is not
pulled yet.

**Open failures** (pulls failing a `--guide` line on `f6aff54e5`, round 3
reader):

1. Slot 11 blind, 60: the shut door hides it. Dropped in round 3.
2. Beast hits on non-tanks, 60. By rule (25N / 25H): stack kill duty
   219 / 468, rogue stun 146 / 223, melee beast 105 / 181, melee reach
   79 / 157, him 34 / 52, slot kill 4 / 22. Round 3 (decision 139).
3. Mark healing plan, 28: Marks on slots 4, 8, 10, 11 out of the 38.5 yd
   bot heal reach of the slot 7 bait; the bait planned onto its own Mark in
   6 pulls (died in icch1, icch6). Round 3.
4. Shared Blood Novas, 18: 42 shared, mostly the north trap hunter walking
   from slot 6 past slots 1 and 2. Round 3 (decision 140).
5. Covers over 50 in Frenzy, 15 (25N B 2, 25H A 4, B 5, C 4): every duty
   cast, too few covers for a long Frenzy. Capacity, not a bug.
6. Kites caught, 14: one caught kite a pull, most with Nitro Boosts. Not
   root-caused.
7. Beasts die at once, 10 (25H A 4, B 5, C 1). Not root-caused; round 3
   gives a far beast fewer ranged, so watch it.
8. Rune swap, 7 (25H): the free tank's taunt spent on a scented beast.
   Round 3 (decision 147).
9. Shadowfury, 3: the warlock on slot 11 was blind. Falls with slot 11.
10. Single misses: control (icch10, 2 of 3 cast), Hand of Protection
    (icch11, 3 of 4 timed).

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, every stand parked in all 120.
- R1 Army of the Dead 10 to 4.5 s before the pull (decision 102,
  `dbs.army`): works in all 120; ghouls drew the first wave in 0.2 s on
  `f094c7a60`.
- R1 Demonic Circle on each slot warlock's slot from the intro on (decision
  69, `dbs.circle`): works in all 120.
- R1 Frost Trap per side 9 to 2 s before every wave (decision 68,
  `dbs.trap`): works, every wave in all 120; the north walk shares Novas.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): a kite caught in 10 then 14 pulls; Nitro
  only inside kites.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon, n/a.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works, every judged wave in all 120.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes, so lust casts in Frenzy: works, 10 of 10 in every
  composition at 25N and 25H.
- R3 slot 11 dropped, its holder stacks (decision 138): not yet pulled.
- R3 hunters on slots 4 and 5 (decision 140): not yet pulled.
- R3 stack ranged on the melee beast, melee only on a held beast
  (decision 139, `dbs.held`): not yet pulled.
- R3 beast taunt keeps the swap reserve in Scent windows; Righteous
  Defense, Death Grip or Mocking Blow for the rest (decision 147): not yet
  pulled.
- R3 Mark plan by spell range (40 yd, Beacon 60), never a healer's own
  Mark: not yet pulled.

**Rejected.**

- Frost Trap before the pull (decision 68's first trap): an untriggered trap
  lasts the spell's 30 s and the first wave comes 30 s after the pull, so it
  is gone by then; the first trap goes down before the first wave instead.
- Earthbind Totem at the spawn: it drops at the shaman's feet, inside his
  Blood Nova spread for its whole life.
- Divine Intervention on marks 4 and 5: kept out by decision 63.
- Slot 11 west of the door: 9.2 yd of causeway lie between the door
  (x -469.62) and slot 10, short of the 13.5 yd spacing.
- The beast taunt free of its swap reserve in Scent windows: on `f6aff54e5`
  tanks took 7 of 50 scented beasts loose on a player, and swaps came late.

**User answers in force.** 30 (every difficulty unless the mechanic is
heroic only), 61 (guide comps, five healers at 25), 63 (no Divine
Intervention on marks), 68 (Frost Trap at the spawn), 69 (kiting with Blink
and Demonic Circle), 70 (spread spots before the pull), 102 (Army about 10 s
before the pull, from the intro's timers), 103 (rogue Kidney Shot backup to
Hammer of Justice), 114 (Nitro Boosts only where the run decides a death),
121 (balance druid Typhoon on a chasing beast), 125 (premade talents stay),
131 (every mechanic in every pull: 25N's misses get fixed though it passes),
138 (drop slot 11), 139 (stack ranged on the melee beast, melee once it is
stunned or tanked), 140 (hunters on slots 4 and 5; trap stands 12.75 yd
clear of slots 2 and 3 only if shares remain), 147 (the main taunt stays
ready for the swap in Scent windows too, a second taunt for the rest).

**Done call.** 25N done on `f094c7a60` and `f6aff54e5` (30 of 30 clean
each); 25H not yet.

**Open questions.** None. Answered: 1 (the door blinds slot 11), 2 (ghouls
draw the first wave), 3 (the DC row runs from the gossip), 4 (decision 125,
Typhoon n/a), 5-8 (decisions 138, 139, 140, 147).

## Round 3 (build `f6aff54e5`)

**Read.** `w147-deathbringer-saurfang-25n-job11.md` (25N, 30 pulls) and
`w147-deathbringer-saurfang-25h-job12.md` (25H, 30 pulls); all 60 traces
through `--guide` with the old and new reader, `--beasthits`, `--marks`,
`--taunts`; scratch scripts for death stands, Mark positions and heals,
Nova shares, Shadowfury waves and Scent windows.

**Deaths by mechanic.** 25N: Boiling Blood 11 (9 pulls), Mark 5 (3), Blood
Nova 2. 25H: his swings after the berserk 141, Mark 54, Boiling Blood 14,
Blood Nova 7, Rune of Blood 2.

**Deaths by pull.** 25N, all on slot 11: one unmarked in iccn2, iccn5,
iccn8, iccn11, iccn14, iccn17, iccn23, iccn26, iccn29 (0:49-2:14); marked
in iccn13 (3:16), iccn19 (2:45, then the next holder), iccn9 (four, two
marked). 25H wipes: icch1 (A, the bait paladin on its own Mark, 5:07),
icch13, icch19, icch28 (A, marked on slot 11 at 2:47-3:41), icch5, icch14,
icch26 (B, unmarked on slot 11 first, then marked at 2:54-4:53). 25H kills
with a death: slot 11 in icch11, icch20, icch23, icch29, icch21 (marked);
icch6 the bait paladin on its own Mark (5:04); icch7 a melee at 0:00.

**Root causes.**

- Slot 11: blind behind the door (round 2). Dropped (`SaurfangCommon.h`
  slots); the stack keeps stand id 12, which the reader reads.
- Mark plan: `PlannedHealer` and `LeastLoadedHealer` used the 38.5 yd
  `HealDistance`, but heals reach 40 yd and Beacon 60, so the bait on slot 7
  lost Marks on slots 4 and 8 (38.8-39.2 yd) and 10. The plan also gave
  the bait its own Mark (iccn23, icch1, icch6, icch9, icch18, icch21); in
  icch1 and icch6 it died healing itself through the Frenzy splash.
- Beast hits: stack ranged ran their kill duty on far beasts, drawing them
  onto the stack beside the back spawns; melee hit the rooted back beast
  before a stun or tank had it, so its first threat went to them.
- Nova shares: the north trap hunter came from slot 6, past 1 and 2.
- Scent windows (25H): 50 beasts loose on a player, 7 taken by a tank, 43
  never; 16 hits on non-tanks there, about 128k. Tank pairs: A paladin and
  death knight, B warrior and bear druid, C paladin and bear druid.
- Reader rules that were wrong: Shadowfury, melee beast and rogue stun
  judged waves in the last 5 s of a pull (6 of 9 Shadowfury FAILs, icch15);
  bait judged waves after the bait paladin died (icch1); the Mark plan's top
  healer is now the lowest-guid holy paladin, and a healer's own Mark is
  exempt from the share check.

**Changes.** `SaurfangCommon.h` (10 slots, stack id 12), `SaurfangTick.cpp`
(healer slots 1, 3, 2, 10; hunters 4 and 5), `SaurfangState.h` and
`SaurfangTargets.cpp` (`dbs.held` latch, stack ranged on the melee beast or
the nearest within 32 yd, melee only on held beasts), `SaurfangTanks.h/.cpp`,
`SaurfangActions.cpp`, `SaurfangTriggers.cpp` (`GetDbsBeastTaunt`: swap
reserve always, else Righteous Defense on the victim, Death Grip or Mocking
Blow, reach by `IsInSpellReach`, since `CanCastSpell` passes an
out-of-range target), `SaurfangMarks.cpp` (reach 40 / Beacon 60 with sight,
never its own Mark, direct heals within 40). Reader: the rules above, a
`melee wait for held beasts` guide line read off melee casts (`dmg` rows log
only damage players take), `--taunts`; five tests.
Shared code: none.

**Next window should show** (25N and 25H, every pool):

- `every slot in sight` and `Shadowfury each wave` passing in all 60; no
  death on a dropped slot; 25H clean 8 or more of 10 in A and B.
- `nobody hit by a beast` far below the stack kill counts above, and
  `melee wait for held beasts` passing.
- `Mark healing plan` failing far under 28, no healer on its own Mark.
- `rune swap at once` passing on 25H; `--taunts` showing Righteous Defense,
  Death Grip or Mocking Blow and more scented beasts taken than 7 of 50.
- `Blood Nova spread` failing under 18; `beasts die at once` no worse
  than 10.

**Previous fix verdict.** Round 2's lust works: `lust in Frenzy` passes
10 of 10 in every composition at 25N and 25H.
