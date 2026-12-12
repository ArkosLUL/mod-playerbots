# Polish history: Deathbringer Saurfang

Older rounds of [the polish log](../deathbringer-saurfang.md), oldest first.

## Round 1 (no pulls, code `258403f19`)

**Read.** No window reports or traces: the boss has never been pulled.
Implemented the approved decisions 68, 69, 70, 102, 103, 114, 121 from the
core script `boss_deathbringer_saurfang.cpp`.

**Intro timing (decision 102).** Gossip removes the NPC's gossip flag
(:1008, Horde :664); the walk to the first step starts at 24.5 s (:1014;
Horde 21.4 s, :668), 14.7 yd at 2.5 yd/s; `EVENT_INTRO_FINISH` comes 15.6 s
after the NPC arrives (:1094; Horde 66.2 s, :746) and attacks the nearest
player within 100 yd (:1160-1167; Horde :844-852). Army casts between 10 and
4.5 s before that, so its 4 s channel ends before the pull; bots key on the
first-step arrival (within 0.5 yd of (-541.32, 2211.37)).

**Opening spots (decision 70).** Before the intro ends he is immune to all
(:347), `CanAIAttack` is false (:414-417) and an engage only stops combat
(:368-372), so every stand qualifies and nobody walks in at the pull but the
melee, who wait on the stack. `Reset` clears `_introDone` (:350): every pull
runs the intro. The hold lasts only while the intro runs (at most 120 s).

**Changes.** Opening stands, Army and Circle (`SaurfangOpening`); Frost Trap
duty with six trap stands (`SaurfangTraps`); kite, Typhoon and escape duties
(`SaurfangKite`); rogue stun (`UpdateStun`, a `stun` target rule); Typhoon
out of the control duty, Kidney Shot in it once the rogue holds combo points
on that beast; Nitro on kites only (8 yd chaser, 10 yd walk); class Freezing
Trap blocked while he is live. Eight new `--guide` lines with tests.

**New coordinates (need navprobe; z is the stack's 540.64).** Hunter trap
stands per tank spot, north then south: 1 (-500.39, 2218.77),
(-498.75, 2203.21); 2 (-503.83, 2215.29), (-493.86, 2203.24); 3
(-495.01, 2219.69), (-503.21, 2206.37). Each faces him and drops the trap
2 yd ahead, 6.47 yd from his spot.

**Next window should show** (25N and 25H, every pool):

- `--opening`: every stand holder parked at the pull; each bot DK's Army
  lead 8-12 s by the reader; every bot warlock's circle down.
- `--guide`: Frost Trap within 10 s before every wave, at most 25% of kites
  hit, every Nitro Boosts inside a kite, Typhoon n/a, a rogue
  on a beast of every wave; every older line still passes or reads n/a.
- No bot killed by a beast while kiting from a slot; no beast pulled before
  its wave by ghouls; slot 11 healing and hit by Blood Novas like the others.

**Previous fix verdict.** None: round 1.

## Round 2 (build `f094c7a60`)

**Read.** `w146-deathbringer-saurfang-25n-job1.md` (25N, 30 pulls) and
`w146-deathbringer-saurfang-25h-job2.md` (25H, 30 pulls); all 60 traces
through `--guide`, then scratch scripts per failing line (now `--sight`,
`--beasthits` and the guide rules below); `--marks` on every pull with a
death.

**Deaths by pull.** 25N, slot 11's holder: iccn2 (3:26), iccn4 (1:56,
marked), iccn8 (4:10), iccn14 (3:57), iccn17 (4:06), iccn20 (1:22, then the
next holder marked at 3:12), iccn23 (1:41), iccn26 (1:54), iccn29 (3:56);
iccn15 the slot 7 paladin, marked (3:19). 25H wipes, each the berserk after
a marked death on slot 11: icch2 (B, 4:25, an unmarked one at 3:54 first),
icch3 (C, 2:53), icch13 (A, 3:44), icch17 (B, 2:23), icch23 (B, 3:14),
icch26 (B, 5:33, an unmarked one at 1:12 first). 25H kills with a death,
slot 11 unmarked: icch5 (1:01), icch11 (2:32), icch14 (4:20).

**Slot 11 is blind.** By slot, casts aimed at another unit a minute held:
slot 11 0-0.4 in every pull, the others 16.8 or more; heals taken from
others: slot 11 median 0.7 a minute, the others 28.6. The door (GO 201825,
x -469.62) shuts when he reaches his spot, between slot 11 (x -465.35) and
the raid. A new spot is a plan change and navprobe needs the server:
question 5.

**Lust never cast (60/60).** Heroism and Bloodlust read as area spells
(`IsRaidAreaDamage`), so `icc dbs area damage` zeroed them on every non-tank
shaman. Other ICC bosses lust fine, so the hold is Saurfang's own. Fix: a
`CastBuffSpellAction` passes unless it summons or hits several targets, so
Magma Totem, Blade Flurry and Sweeping Strikes stay held; Army stays held by
its own block.

**Reader rules that were wrong.**

- Demonic Circle: slot warlocks had theirs 80 of 80; stack warlocks never
  do, since only slot holders kite. The rule now judges slot warlocks only.
- Control: casts land within 0.45 s of a duty (399 of 402 in 0.3 s); the
  misses were duties released inside 0.5 s with their need (beast held, on a
  tank, a ghoul or a pet). Only duties held 0.5 s or cast are judged: 52
  FAILs to 1.
- Rune swap: in 10 swaps he was already on the other tank with no taunt.
  A swap now counts once his target is another tank within 2 s.

**Beast hits, Nova shares, swaps.** Counted and traced to their stands
(open failures 3, 4, 9); each needs a new assignment or position, so they
are questions 6-8. Kites, slow beast kills, covers and the single misses
are not root-caused yet.

**Changes.** `SaurfangMultipliers.cpp` (lust). Reader: `--sight` and
`--beasthits` sections, an `every slot in sight` guide line, the Circle,
control and swap rules above, `--summary` as `--marks`; five tests. Shared
code: none (read `RaidSplash`, `RaidCombatHelpers`).

**Next window should show** (25N and 25H, every pool):

- `lust in Frenzy` passing: Heroism or Bloodlust once he is in Frenzy with
  no beast up, every pull.
- `Demonic Circle down`, `stuns and slows on beasts` and `rune swap at
  once` passing but for the Scent-window swaps; `every slot in sight` still
  FAIL on slot 11 until question 5 is answered.
- 25H faster kills than 5:08-5:48, and still every older line passing.

**Previous fix verdict.** Round 1 worked where it could be judged: opening
25 of 25 parked, Army leads 9.5-10.2 s, Frost Trap and the rogue on every
wave of all 60, circles down on every slot warlock, Nitro only on kites.
Kites caught in 10 pulls; Typhoon idle as decided.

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
