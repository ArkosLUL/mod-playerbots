# Heigan the Unclean: audit of today's strategy

Server facts: [../facts/heigan-the-unclean.md](../facts/heigan-the-unclean.md). Script: core `boss_heigan.cpp` (`script:`), eruptions
in `mod-individual-progression/src/naxx40Scripts/instance_naxxramas.cpp`. Code under `src/Ai/Raid/Naxx/` as of `400a49a94`:
`A` = `Action/NaxxActions_Heigan.cpp`, `H` = `NaxxBossHelper.h`, `T` = `NaxxTriggers.cpp`, `M` = `NaxxMultipliers.cpp`,
`D` = `Definition/NaxxDefinition_Heigan.cpp`.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Phase from `REACT_PASSIVE` or Plague Cloud, a clock per instance (`H:1232-1282`) | Yes. Anchored on a pull above 99% health or on a phase change | Keep the reading; the clock moves to `RaidInstanceState` |
| 2 | Safe place for the **next** eruption by arithmetic (`H:1302-1307`, `:1384-1393`) | Yes: script goes 3, 2, 1, 0, 1, 2, 3 … in both phases (`script:114-123`, `:140-148`), and index i is section 3 - i | Keep, it is the core of the fight |
| 3 | Four safe places at z 264.00 (`H:1218`, `A:24`) | **Works by luck.** The floor there is z 273.67. navprobe calls the target off the mesh (`FARFROMPOLY`), and the path only ends right because an incomplete path is accepted (`TravelMgr.cpp:728`). Height lookups from 264 land at z 103 to 126 | **Change:** z 273.67 |
| 4 | Everyone parks at one offset from the place (`A:21-26`: 3 yd, main tank 2 yd) | Yes. The tightest place has 3.9 yd to the next section | Keep |
| 5 | Ranged and healers hold the ledge in the slow dance (`A:69-86`) | Yes: 37 to 39 yd from all four places, so outside Spell Disruption (30 yd, exact centre distance) | Keep |
| 6 | They leave it 12 s before the phase ends (`H:1228`, `:1291-1298`) | Works, but early: the last slow eruption is at 85 s, the cloud starts at 91 s, and the walk to the first place is 42 yd, 6 s | **Change:** leave right after the 85 s eruption. 7 s more casting per round, and one eruption less to dodge |
| 7 | Main tank and melee dance in both phases (`A:39-67`) | Yes | Keep |
| 8 | Main tank without aggro stops dancing in the slow phase (`A:47-50`) | Lets the threat nodes run, but leaves him in an erupting section (6.7-7.4k) | Change: taunt from the dance, never leave it |
| 9 | Without a clock: melee and ranged wait on the ledge, the main tank stays put (`A:52-64`) | Yes; only after a late arrival | Keep |
| 10 | Nothing but instants, cures and the dance in the 2.5 s before each eruption and in the whole fast dance (`M:30-90`) | Runs, but it also zeroes **every melee and tank ability** (`M:74`, `:89`), though none of them stops a walk. Only a swing already running goes on. Costs melee and tank a quarter of the slow dance, and the tank his threat | **Change, worst defect** |
| 11 | Bots on the ledge are exempt (`M:60-63`) | Yes | Keep |
| 12 | Aspect of the Pack only in the fast dance (`M:47-50`) | Yes | Keep |
| 13 | Decrepit Fever removed at +5, main tank first, then the first member in the group (`A:101-129`, `:161-180`) | Both ids are listed, range fits (cures reach 40 yd). But every dispeller picks **the same** member, so three paladins and priests press on one player while the others keep it | Change: split by index like Noth's curse |
| 14 | Shaman tries `cure disease` or `cleanse spirit` (`A:143-144`) | `cure disease` is a priest's spell. Only restoration shamans have Cleanse Spirit; the others have Cure Toxins (526), which removes a disease | Change |
| 15 | Threat redirect off in the fast dance | Yes | Keep |

State is renewed after 10 s unwatched, so a wipe is covered. Nothing reads a real player, and a player's skull is ignored.

## What the script does that no code answers

- **He starts on the ledge** (2793.86, -3707.38, 276.63). At the pull the ranged run to the ledge while he still stands there. Spell
  Disruption comes at 12 to 15 s at the earliest, so this costs nothing if the tank has him down by then.
- **Decrepit Fever** at 17 s and every 22 to 25 s within 20 yd (exact) of him: maximum health halved, 3.0 / 4.5k per 3 s for 21 s.
  Only the tank and the melee ever get it.
- **The fast dance leaves him attackable.** The cloud reaches 21 yd round him (exact), and from the four places he is 37 to 42 yd away.
  With his 7.5 yd reach a 30 yd spell gets there. Today the ranged use instants only; a place is held for 1 to 2.4 s between steps
  (16.7 to 20.4 yd each, 2.4 to 2.9 s of every 4 s).
- **Burst** has no branch for him (`M:654-722`): cooldowns run while melee cannot reach him.
- He has no adds and no berserk.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 174 | The ranged must leave 12 s early because the ramp is a long walk | The walk is 42 yd (navprobe), 6 s. Leaving at 85 s gets everyone past 21 yd before the first cloud tick |
| 25 | The multiplier zeroes both redirects in the fast dance | True, and still wanted |

The rest of the section (schedule, safe index, clearances, phase reading) matches the script.
