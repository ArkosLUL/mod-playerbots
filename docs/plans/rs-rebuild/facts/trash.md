# Ruby Sanctum trash: settled facts and audit

No generated sheet: the trash runs on SmartAI. Sources: `data/sql/base/db_world` (`creature.sql`,
`creature_formations.sql`, `waypoint_data.sql`), `smart_scripts`, `creature_template` and
`creature_immunities` as cached in `%TEMP%/botobs/gamedata/worlddb` (refreshed 2026-12-15), spells through
`tools/botobs/fightmodel.py static --spell`. `core` = `src/server/game`, `ADD:n` =
`src/Ai/Raid/RS/Action/RSActions_ADD.cpp`, `ACT:n` = `RSActions.h`. Nothing here was seen in a trace: no
trace of map 724 exists. Onyx Flamecallers belong to Zarithrian (`general-zarithrian.md`). Compass: +x is
north, +y is west; the entrance (3285, 533) is the north end.

## How the fight works here

**No pack has to die for any encounter's script.** No trash entry appears in `instance_ruby_sanctum.cpp`: Baltharus and
Saviana are open from the start, Zarithrian opens on their deaths, Halion on Zarithrian's. Packs matter only as
adds to a boss pull. All 26 spawn on every size and difficulty (`spawnMask` 15) and come back after 14 days.

**Heroic is the same as normal** (`difficulty_entry_2/3` = 0; SmartAI rows are flagged 10-man 0x0A or 25-man
0x14, both with their heroic bit, `SmartScriptMgr.h:1963-1966`).

| Mob | Entry | Health 10 / 25 | Damage modifier | Count |
|---|---|---|---|---|
| Charscale Invoker | 40417 | 539,200 / 1,887,200 | 56 / 90.2 | 11 |
| Charscale Assaulter | 40419 | 674,050 / 2,359,175 | 56 / 90.2 | 9 |
| Charscale Elite | 40421 | 1,078,480 / 3,774,680 | 70.9 / 98.6, **swing 1.25 s** | 4 |
| Charscale Commander | 40423 | 1,078,480 / 3,774,680 | 50.9 / 98.6 | 2 |

Run speed 10 yd/s. Aggro at about 22 yd (level 82 against 80). The 25-man entries 40418, 40420, 40422 and 40424
are template rows only: `GetEntry()` returns the 10-man id on every size.

**Where they stand**

| Pack | Mobs (spawn guid) | At | Moves | Near |
|---|---|---|---|---|
| A | Commander 202823; Invokers 202799, 202800; Assaulters 202810, 202811 | (3066, 421, 82) | **Patrols** past (3096.6, 441.7), (3121.0, 464.9), (3151.1, 464.8) and **(3108.7, 397.4, 85.1)** | 45 yd from Baltharus at the near end |
| B | Commander 202824; Invokers 202801, 202802; Assaulters 202812, 202813 | (3100, 578, 74) | No | Between Saviana and Zarithrian |
| C | Assaulter 202814; Invokers 202803, 202804 | (3223, 449, 74) | Patrols (3196.5, 456.4) to (3259.1, 433.4), (3217.1, 390.8) | North to north-west of Baltharus, 64 yd at the near end |
| D | Assaulter 202815; Invokers 202805, 202806 | (3241, 624, 79) | **Patrols** (3214.6, 576.7) to **(3191.6, 629.5, 79.0)** | **40 yd from Saviana** at the near end |
| E | Assaulter 202816; Invokers 202807, 202808 | (3255, 478, 80) | No | South-east of the entrance, 69 yd |
| F | Assaulters 202817, 202818; Invoker 202809 | (3273, 596, 83) | No | West of the entrance, 64 yd |
| G | Elites 202819, 202820 | (3031.7, 448.9, 88.7), (3047.0, 464.3, 87.8) | No | On the east Flamecaller path |
| H | Elites 202821, 202822 | (3058.7, 611.7, 85.7), (3067.2, 591.7, 82.4) | No | On the west Flamecaller path |

Packs A to D are formations with flags 513: members help the leader and follow him, **the leader does not help
members** (core `CreatureGroups.cpp:205-243`). Attacking the leader brings the pack; attacking a member alone
may not. E to H have no formation and join by their own aggro only.

**What they do** (seconds after engaging: first, then repeat)

| Mob | Spell | Timing | Effect 10 / 25 | Answer |
|---|---|---|---|---|
| Invoker | Scorch 75412 / 75419 | 2-6, 8-12 | 1 s cast at the victim, 30 yd, 7.4-8.6k / 11.6-13.4k fire | Kick works (`InterruptFlags` 15) |
| Invoker | Flame Wave 75413 | 9-14, only with someone within 10 yd | **2.5 s cast**, everyone within 10 yd: 8.7-10.3k fire, thrown back, -50% speed 6 s | **A kick does nothing**: `InterruptFlags` is 1 and `EffectInterruptCast` needs 8 (core `SpellEffects.cpp:3939-3943`). A silence aura does stop it (`PreventionType` 1, `SpellAuraEffects.cpp:3205-3215`). Else step out |
| Assaulter | Cleave 15284 | 2-6, 8-12 | 110% weapon, 3 targets in front | Stay behind |
| Assaulter | Shockwave 75417 / 75418 | 9-12, 13-16 | Instant, 15 yd, **90 / 24 degree** cone: 12.6-15.4k / 16.2-19.8k and 2 s stun | Stay out of the front; turn it from the raid |
| Elite | Skull Crack 15621 | 2-6, 8-12 | Weapon hit and 2 s stun on the tank | Tank cooldown, trinket |
| Commander | Mortal Strike 13737 | 2-6, 8-12 | 130% weapon, -50% healing 5 s | Tank cooldown |
| Commander | **Rallying Shout 75414** | 5-8, then 50 | A 50 s aura on every mob within 20 yd but himself | Below |

- **Rally.** Each mob under the shout counts its allies within **8 yd** every 2 s and takes that many stacks of
  +25% damage (`instance_ruby_sanctum.cpp:194-218`; the Commander counts as an ally). A pack of five stacked on
  one tank is four mobs at **+100%**, for 50 of every 50 s. The aura sits on each mob, so by its data killing
  the Commander stops the next shout, not the running one. What works: mobs more than 8 yd apart, or keeping
  them out of 20 yd of him at 5-8 s.
- **CC.** Trash is immune to charm, fear, sleep, stun, knockout, polymorph, turn, horror and sap
  (`creature_immunities` -201), so the guides' Hibernate, Wyvern Sting, Repentance, Sap and stuns all fail. It
  is **not** immune to silence, interrupt, root, snare, disarm, grip or banish, nor to the freeze mechanic of a
  Freezing Trap (14309, `MECHANIC_FREEZE`; its stun aura has no other mechanic; not seen in a trace):
  Death Grip and roots can hold a mob off the pack. They take taunts.

**What can kill a raid:** the tank of pack A or B once five mobs stand on him under Rally (melee, two Scorches,
Mortal Strike) and the melee round two Invokers whose Flame Waves overlap (19k). The elites are the hardest
single hitters: a swing every 1.25 s and a stunned tank who can't avoid it; both of a pair on one tank is the
test there. The other packs hold nothing special.

**What a tactic choice rests on**

- Clear before the boss: **A** before Baltharus, **D** before Saviana, and **G or H** before Zarithrian: each stands
  in a lane that leads onto his platform far from him, while the north opening passes him inside his aggro range
  (`general-zarithrian.md`). In the fight itself they don't matter: 57 yd or more from where the adds stop, and his
  shut walls block their sight to him. **C** comes to 64 yd from Baltharus's spawn, and a melee player thrown by his wave can land
  about 24 yd from its way, with an aggro range of 22: safer dead. B, E and F touch no boss room.
- On A and B, splitting the pack 20 yd and spreading it over 8 yd pays more than burning the Commander first.
- Kick Scorch; save silences for Flame Wave.

## Audit of the current strategy

No gate, and none is possible by boss state: trash fights happen with no boss in progress (conventions 1, 2).
All nodes hang on `RsTrashActive` (ACT:511-520): in combat and any living Charscale within 40 yd, **engaged or
not**. So a patrol walking by, or a leftover elite, switches trash play on inside a boss fight, where it ties with
the Zarithrian tank node at `ACTION_RAID + 6`. It scans 100 yd (`Playerbots.SightDistance`) per trigger, and once
more **per action considered** in the multiplier (32, 33).

| Node | What it does | Against the server | Broken |
|---|---|---|---|
| `rs trash main tank` +6 | Takes every mob in combat within 100 yd but the Commander and one Invoker; with a Commander alive, stands 20 yd to the side of the assist tank (ADD:243-319) | Splitting the pack is the right answer to Rally | Both cheats, below. Splits into two groups, so within each group mobs still count each other. Nine grid sweeps of 100 yd per tick, four for ids that can't match (ADD:44-58). `SetTarget`, no attack. `RsReleaseIfFollowing` drops his target when his master moves (`RSShared.h:53-63`) |
| `rs trash assist tank` +6 | Commander and the lowest-guid Invoker (ADD:321-349) | Right split | As above; on 25-man every assist tank takes the same two and they fight over them |
| `rs trash ranged` +5 | Ranged and healers move toward 25 yd from the nearest tank in 7 yd steps (ADD:351-414) | Out of Flame Wave and Shockwave: right | Pulls them in from up to 100 yd too; stands relative to the tank, not to the mobs |
| `rs trash melee flank` +5 | Runs `rear flank` | Behind the front cone: right | - |
| `rs trash adds` +5, `attack rti target` +4 | Sets `rti` to skull; one bot puts the skull on Commander, then Invoker, Flamecaller, then the rest (ADD:156-204, ACT:484-504) | Order debatable, above | **Icon and `rti` writes**, never reset, a player's skull overwritten (5, 6, 10). Everyone on one target while two tanks hold two groups |
| `RsTrashAddsMultiplier` | No formation moves or follow near a Charscale (`RSMultipliers.cpp`, `RsTrashAddsMultiplier`) | | Scan per action, ungated |

The heroic ids `NPC_CHARSCALE_*_H` (`RSTriggers.h:26-32`) are dead in every test here (`GetEntry()`), so the ranks
and sets work through the normal ids only.

**Cheats**

| Where | What | Hides | Gated by `raid`? |
|---|---|---|---|
| ADD:219-220 | `SetFacingTo` on every mob a tank holds, each tick, away from the raid's ranged | Shockwave and Cleave on the raid, and on the tank whenever he stands on the raid's side of a mob; tanks never have to turn a pack | **No** |
| ADD:216-217 through `RsForceThreat` (`RSShared.h:43-51`) | +1,000,000 threat and `FixateTarget`, each tick, on every mob in combat | Pickup, losing mobs, walking in from 100 yd | Yes |

`RSScripts.cpp` has nothing for trash.

**Nothing answers:** Flame Wave (step out, silence); Rally inside one tank's group; stunned tanks on elites; which
pack to pull when, and never pulling a boss with A, D, G or H near. Kicks on Scorch come only from the generic
class strategies, if at all: not seen in a trace.

## Points to probe

| # | Point (x, y, z) | Question |
|---|---|---|
| 1 | (3108.70, 397.44, 85.05), (3151.12, 464.81, 72.15) | Pack A's near points: path and sight to Baltharus's spawn (3153.06, 389.49, 86.26) |
| 2 | (3191.59, 629.54, 79.01), (3214.61, 576.73, 77.51) | Pack D's near points: path and sight to Saviana's spawn (3151.39, 636.85, 78.74) |
| 3 | (3031.67, 448.93, 88.69), (3047.01, 464.25, 87.80), (3058.69, 611.66, 85.68), (3067.24, 591.73, 82.44) | Elites: path from (3100, 526) without waking Zarithrian; sight to his spawn (3049.70, 528.13, 89.52) |
| 4 | (3066.27, 420.57, 82.43), (3100.12, 577.73, 73.71) | Commander packs: 20-25 yd of floor on two sides to split the pack |
| 5 | (3285.26, 533.11, 92.23) to (3254.51, 471.26, 79.44) and (3273, 596, 83.30) | Ways in from the entrance past packs E and F: which can be skipped on the way to Baltharus and to Saviana |
