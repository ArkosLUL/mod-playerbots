# Thorim polish history (25-man hard mode)

Rounds moved out of `../thorim.md`, oldest first. Rounds 1-7 read the traces with throwaway scripts; the reader `tools/botobs/bosses/thorim.py` exists from round 8.

## Round 1 (build 61011f323, DC 5443dbc)

**Data:** window 7, one pull per pool, all void: `tr-20261122-102044-33` (uld1), `-102606-34`
(uld2), `-101241-29` (uld3); traces
`env/dist/logs/botobs/603_{33,34,29}_thorim_{1795342850,1795343172,1795342366}.ndjson`. Window 6's
`603_3_thorim_1795299232` (uld3, old drop) read for comparison. Every DC record says `start:
engaged`; the refresh stopped after 5 of 25 members, so the raid opened at 38-100% health and some
casters under 10% mana. No DC veto rows inside a pull.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795342850 | wipe 5:37 | Lightning Orb 9 (5:33); arena Champion 8, Warbringer 4, Evoker 2 (4:11-5:20); Iron Ring Guard Impale 2 (gauntlet, 2:14-2:25); Runic Colossus Smash 1 |
| uld2 | 1795343172 | wipe 6:00 | Lightning Orb 13 (5:56); Champion 6, Warbringer 3, Evoker 2, Commoner 1; Deafening Thunder 2 (5:02); Runic Smash 1 (2:16) |
| uld3 | 1795342366 | wipe 6:14 | Lightning Orb 27 (5:52-6:10, some bots twice); Evoker 2, Champion 2 in the same seconds; Runic Smash 1 (2:10) |

**Failure picked: the raid opens on the start pack before DC's start step** (3 of 3 pulls, and
window 6's one). The in-fight deaths are not picked: an unrefreshed raid doesn't measure the
strategy, and the brief keeps the in-fight plan out of this round.

- Pre-roll: all 25 stand on the drop (2152.00, -232.00) with no target. From -2.0 / -2.2 / -3.0 s
  (uld3 / uld1 / uld2) the non-tank, non-healer bots take the start pack's Dark Rune Acolyte 32886 as
  their target one by one (13 / 13 / 17 of them by the engage) and walk at it (move generator 8,
  heading -117°, the bearing to its spawn (2129.09, -277.14), 50.6 yd from the drop). No tank or
  healer has a target before the pull. Window 6: Uldzay on the Acolyte at +0.18 s, same pattern.
- uld3's first in-pull snapshot (+6 ms): Thorim and the whole pack target Uldzak, the MM hunter who
  took the Acolyte at -1.7 s, so his shot opened it. `pull` src `engage` (Thorim engaged a player).
- Code: `ThorimDpsPriorityTrigger::IsActive` (`UldTriggers_Thorim.cpp:21-45`) had no combat check;
  for DPS it fires whenever `GetThorimDpsTarget` (`UldEncounter_Thorim.cpp:1187`) offers a pick,
  which needs only Thorim alive and hostile, and the arena tiers start with acolytes inside
  `ULDUAR_THORIM_DPS_TARGET_RANGE` (50) and the arena box. `ThorimDpsPriorityAction::Execute` then
  `Attack()`s. The `ulduar` strategy sits on both engines (`PlayerbotAI.cpp:1947-1948`) and
  `BossStateGate` is open while no boss is in progress (`RaidEncounterRules.h:211-224`).
- Core: the pack is a mock fight (`boss_thorim_start_npcs`); `DamageTaken` from a player or pet
  turns all six on that player and `SetInCombatWithZone`s Thorim. The Acolyte is passive and heals
  the mock fight out of combat; the rest are in combat with each other.
- The drop is not the cause: it's 31 yd from the pack, but the picker reaches 50 yd. A drop past
  ~52 yd would hide the bug, which also fires for a human-led raid walking into the arena.

**Classification: bug.** No strategy starts an encounter; this node steers targets inside the fight.

**Fix** (`UldTriggers_Thorim.cpp`, Thorim only): `ThorimDpsPriorityTrigger::IsActive` returns false
until Thorim is in combat, the pull signal `ThorimSplitActive` and `ThorimEncounterStateIsStale`
already read (`JustEngagedWith` at the pull). No size or mode branch, so 10/25 and normal/hard mode
alike. A battle-rezzed DPS out of combat still picks, since the gate is the boss's combat, not the
bot's.

**Risk for window 8, unmeasured: Acid Breath on the pre-pull formation.** Before the pull
`GetThorimArenaAnchor` walks the arena squad in: tank and melee to the centre (2134.99, -263.12),
ranged and healers to ring slots (the arena healers did, headings -88° and -136°, in all three
traces; the tank never moved in the 4-5 s pre-roll, cause unknown). In the mock fight the Behemoth
casts Acid Breath 62315 (enemy cone 24°, 50 yd, 6000 damage) at its victim every 12 s, the Captain,
who stands by the centre; by spawn coordinates the centre is ~9° off the Behemoth-Captain line,
inside the 12° half-angle. A hit puts that bot in combat with the Behemoth, and with Thorim still out
of combat nothing holds the generic pickers (`ThorimDpsPicked` needs a pick or the split), so `dps
assist` or `tank assist` would open on it. The pre-roll keeps no creature or damage rows, so if
window 8 still reads `start: engaged`, look for a bot near the centre that takes the Behemoth as its
first target.

**Question for the user (plan change, pre-pull positions):** if window 8 shows the pull opening off
the Behemoth, may round 2 hold the arena anchors until Thorim is in combat, so the arena squad
waits where it stands and walks in at the pull? Recommended: yes. The start pack dies first and
phase 1's adds come 20 s after its sixth death, so walking 35-40 yd at the pull costs nothing.

**Next window should show** (DC record, pre-roll `snap` rows): every Thorim pull `start: step`, so
the runner counts it; no non-tank with a target before the pull; the first in-pull snapshot's pack
on the DC main tank (aggro start on the Behemoth); a full refresh (all 25 near full health and mana
at the open). Only then do the in-fight deaths say anything; round 2 reads them.

**User answer (2026-11-22):** yes. If the next window shows the pull starting early from the
Behemoth's Acid Breath, round 2 holds the arena group at the drop until Thorim is in combat and
walks it to its spots at the pull.

## Round 2 (build 1b45df985 with round 1, DC 2ce3824)

**Data:** window 9, one pull per pool, all void (`start: engaged`): `tr-20261122-132528-10` (uld1),
`-132749-11` (uld3), `-133049-12` (uld2); traces
`env/dist/logs/botobs/603_{9,11,12}_thorim_{1795353942,1795354089,1795354265}.ndjson`. Throwaway
scripts read the pre-roll `snap` rows, the first in-pull `dmg`/`cast` rows and the DC records'
`bossPulls[].startMs`. No DC veto rows inside a pull. Phase 2 never started (`thorim.p2start` 0
throughout); every pull ended at the Lightning Orb.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795353942 | wipe 6:09 | Lightning Orb 18 (5:54); arena Champion 6, Warbringer 2, Evoker 2 (5:54-6:03); Runic Smash 1 (4:43) |
| uld2 | 1795354265 | wipe 6:15 | Lightning Orb 18 (6:03); Warbringer 6, Champion 5, Evoker 1 (6:03-6:18) |
| uld3 | 1795354089 | wipe 6:15 | Lightning Orb 18 (6:01); Champion 11, Evoker 1 (6:02-6:18) |

**Round 1 verdict: held.** No bot holds a target in any pre-roll snapshot of the three pulls
(window 7: 13-17 DPS on the Acolyte), and the first bot action on the pack is never a pick.

**Failure picked: the pull still opens before DC's start step**, now from the Behemoth's Acid
Breath, the risk round 1 named. In-fight deaths not picked: the pulls are still void.

- Pre-roll: the arena squad reaches its anchors (tank and melee on the centre (2135.0, −263.1),
  ranged and healers on ring slots), and 2-7 s later one snapshot drops every bot at the centre
  plus the one on ring slot (2129.4, −251.4), 6-7 bots, by 10-64% each (the tank least): uld3 at
  −3.8 s, uld2 at −0.25 s, uld1 in the open's own tick. Nobody at the drop or on another ring slot
  drops. The in-pull rows name it: Acid Breath 62415 from the Behemoth, 8-11.6k direct plus ~1k
  ticks every 2 s on the same bots, the next direct hit 12 s later.
- What opens each pull, matched to DC's `startMs` within 0.3 s:
  - uld1: Uldxai (enhancement shaman at the centre) Lightning Shield 49279 on the Behemoth at
    +9 ms, same tick as the first breath; pull `src: engage`.
  - uld3: the first breath (−3.8 s) hits no shaman, so the bots only enter combat (the trace opens
    on `mark` at 0); the second breath at +8.23 s hits Uldzaj (enhancement, just arrived) and his
    Lightning Shield lands at +8.230. DC `startMs` 1795354097484.
  - uld2: the second breath at +11.663 s hits Uldyap; his imp Dagham casts Firebolt on the
    Behemoth at +11.669. DC `startMs` 1795354276972.
- Core: `boss_thorim_start_npcs::DamageTaken` from a player or pet zone-combats Thorim
  (`boss_thorim.cpp:1073-1092`); `EVENT_JB_ACID_BREATH` casts at the victim every 12 s
  (`:1238-1240`), the Captain during the mock fight. Summons (`:354`, `:362`): Behemoth
  (2146.6, −266.7), Captain (2131.3, −259.2); the centre is 9° off that line, the drop 73°.
- Code: `GetThorimArenaAnchor` (`UldEncounter_Thorim.cpp:2156`) answered before Thorim's combat,
  so `ThorimArenaPositioningTrigger` walked the squad into the cone before the pull.

**Classification:** the user's 2026-11-22 answer covers it.

**Fix** (`UldEncounter_Thorim.cpp`/`.h`, Thorim only): `GetThorimArenaAnchor` returns false until
Thorim is in combat. Before the pull the arena squad stays where DC dropped it (nothing else moves
it: the gauntlet squad stood at the drop all pre-roll in every trace); at the pull the leash (drop
35.4 yd from the centre, past 30) and the anchor walk it in. Its users: the positioning
trigger/action, the leash action (split only, so unchanged) and `ThorimArenaAnchorSettled` (the
anchor guard is off before the pull). No size or mode branch. A human-led raid now follows its master
until the pull instead of forming up early.

**Watch:** the Behemoth turns on the DC tank at the drop, with the raid around him. Its breath timer
runs on from the mock fight, so a breath in the first ~5 s while the squad walks in can hit more
bots than the 3-5 around the tank its in-fight breaths hit in window 9. One breath left its targets
at 35-90% health, so it is no wipe at full health; count bots hit by 62415 in the first 15 s.

**Next window should show:** every Thorim DC record `start: step` and counted; no 62415 hit and no
bot target before the open; the open's first damage on the pack from the DC tank; then, with valid
pulls, the in-fight read starts: so far every pull dies to the Lightning Orb without phase 2.

## Round 3 (build b40af8aab with round 2 and lane T, DC 4d3978b)

**Data:** window 10, one pull per pool, all valid (`start: step`): `tr-20261122-152622-4` (uld1),
`-5` (uld2), `-6` (uld3); traces `env/dist/logs/botobs/603_{4,5,6}_thorim_{1795361316,1795361326,1795361326}.ndjson`.
First pulls with full DK talents and soulstoned tanks. Window 9's six bot-led pulls
(`603_{9,11,12,13,14,15}_thorim_*`, void at the time) read for the gauntlet too. Throwaway scripts read
`snap`, `act`/`move` (lever and lead actions), `dmg` (62415) and `death` rows. No DC veto row inside a pull.
`thorim.squad` notes are missing from uld2/uld3; the corridor squad was read off positions there.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795361316 | wipe 6:10 | Lightning Orb 22 (5:47-6:05); arena Champion 4 (5:47-6:00); gauntlet Runic Smash 4, Iron Ring Guard 3 (3:43-4:06) |
| uld2 | 1795361326 | wipe 6:10 | Lightning Orb 19 (5:47-6:05); Champion 6, Warbringer 3, Evoker 2 (4:26, then 5:51-6:05); Runic Smash 1 (2:38) |
| uld3 | 1795361326 | wipe 6:11 | Lightning Orb 19 (5:48-6:06); Champion 10 (5:52-6:05); Impale 1 (3:01), Runic Smash 1 (3:25), Colossus Smash 1 (4:04) |

**Round 2 verdict: held.** All three DC records `start: step`. No 62415 hit before the open; the only
pre-roll targets are in the last snapshot (−0.10 to −0.51 s), all on the Behemoth: DC's own aggro start.
The breath now lands on the raid gathered at the drop: 4 / 10 / 14 bots at +5.0 / +7.9 / +7.4 s
(uld1/2/3), 6-12 again at +17-20 s, no death (first death 2:38). Not picked: health, no lives.

**Failure picked: the bot-led gauntlet stops at the dead Runic Colossus.** Phase 2 never starts because
nobody reaches the Rune Giant, let alone Thorim:

| Pull | lever action / at its stop / lever pulled | Colossus dead | after it |
|---|---|---|---|
| uld1 | 26.8 / 33.0 / 189.6 s | ~290 s | squad idle at y −355..−410 until the orb |
| uld2 | 27.2 / 34.5 / 117.8 s | ~208 s | idle 2.5 min |
| uld3 | 28.1 / 33.5 / 159.2 s | ~254 s | idle |
| window 9 (6) | at its stop 39-50 s, pulled 73.9-240.2 s | 166-343 s | idle; nobody past y −410, Giant never engaged |

- Walk: `ThorimGauntletLeadTrigger` (`UldTriggers_Thorim.cpp:115`) is the waypoint step or
  `ThorimGauntletLeadColossus` (`UldEncounter_Thorim.cpp:1580`), which returns nullptr once the Colossus is
  dead. Nothing else moves the squad: the Giant (spawn (2134.57, −440.32, 438.33), `boss_thorim.cpp:386`)
  is ~100 yd on up a ramp and `GatherThorimEncounterTargets` drops anything past 50 yd
  (`UldEncounter_Thorim.cpp:1104`); the Iron Honor Guards at (2220.3, −436.2) and (2198.1, −428.8) are
  56-80 yd from where the squad stood. A real player leading walks on himself, so this only bites bot-led.
- Lever (the small second, same lane-N code): the action walked to `MoveTo(lever, GetInteractionDistance()
  − 1)`. `MoveTo(WorldObject*)` measures `GetDistance`, net of the bot's 1.5 reach and the lever's 1.17
  size (scale 3), so every leader stopped 6.6-6.7 yd from the centre, approaching from the west (all nine
  pulls). `IsAtInteractDistance` (`GameObject.cpp:3067`) is the lock spell's range (lock 1845 → Opening
  68398, range 5) around display 295's box ×3: local x −5.75..6.75, y −5.43..5.48. At local x −6.5..−6.7
  the bot was outside, so the action re-issued the same move ("there") until a fight swung the leader in
  diagonally (inside at local (−5.19, −4.15) in uld1 at 189.6 s). Waits of 25-198 s at the stop (nine pulls), out of the 5 min clock.

**Classification: bug.** The user-approved lane N (2026-11-21) has a bot lead the gauntlet with no player
in it; its walk ends at the Colossus and its lever walk stops short of use range.

**Fix** (Thorim files only, no size or mode branch, same code with or without a real player):
- `ThorimGauntletLeadRuneGiant` (`UldEncounter_Thorim.cpp:1594`, header `:555`): past the last waypoint
  and the portcullis, the bot leader walks to the Giant while he is alive, attackable and out of combat.
  "Colossus dead" is the Giant losing `UNIT_FLAG_IMMUNE_TO_PC` (`boss_thorim.cpp:1376`, with the first
  doors at `:1367`), not the cached Colossus lookup, which arena melee also fill from 162 yd and which can
  read empty while he lives. The portcullis gate keeps the 150 yd Giant scan off the arena, where a miss
  would read as "Giant dead" to `ThorimBalconyOpen`. The action (`UldActions_Thorim.cpp:312`) paths to the
  Giant's own position at combat priority, not `MoveTo(unit, d)`, whose straight-line point can land off
  the mesh up the ramp; and walks all the way in, since once an Iron Honor Guard engages the Giant spawns
  guards every 10-20 s until he is pulled (`boss_thorim.cpp:1285`, `:1510-1516`) and the squad's picker takes
  guards first. Followers tether as before (25 yd, healers 20).
- Lever action (`UldActions_Thorim.cpp:285`): `MoveTo(lever, 0)`, touching distance (~2.7 yd from the
  centre). Bots have stood 0.3-4 yd from it on most bearings in these traces, the west side included.
- Probe `thorim.leverpulled` (`ObsValue` on the latch, header `:435`).
- Review: the Giant walk also needs the leader within 150 yd of the Giant's spawn. The scan reaches
  ~159 yd with both sizes (Giant combat reach 7.5), a leader done with the left lane can stand ~165 yd
  out, and that miss is cached for every bot as "Giant dead" to the balcony walk.

**Not fixed, predicted next blocker: no bot may hit Thorim from the balcony in phase 1.** Phase 2 starts
only on damage from a player above z 430. `GetThorimDpsTarget` picks him for a corridor bot up there
(`UldEncounter_Thorim.cpp:1259`, meant for exactly this), but `ThorimDpsTargetAllowed` (`:1148`) forbids
him to every bot while he is on the balcony, so `ThorimDpsPriorityAction` refuses the pick and drops him as
a target, and `ThorimBalconyGuardMultiplier` (`UldMultipliers_Thorim.cpp:90`) zeroes Attack/Reach on him
for corridor bots above the floor during the split; the generic pickers are off for non-tanks then. Every
earlier phase 2 had a human hit him. If window 11 shows the squad at the edge with Thorim untouched, that is
round 4: allow him for a corridor bot past `ULDUAR_THORIM_BALCONY_5` (clear of both trap fields).

**Next window should show** (lead `move` rows, `thorim.leverpulled`, Giant `snap` rows): the lever pulled
~6 s after the lever action starts (~30-45 s, was 74-240 s); the Colossus dead ~100 s later; then
`thorim gauntlet lead action` moves aimed at (2134.6, −440.3, 438.3) with the leader's distance to the Giant
closing (a `nopath` row or a flat distance means the route needs navprobe); Iron Honor Guards and the Giant
engaged and the Giant dead; corridor bots above z 430 on the balcony chain. Sif's clock (~170 s from the
pull) is likely still missed, so a phase 2 here would be normal mode. Gauntlet deaths may rise (Honor
Guards, Rune Detonation, Stomp); the orb still wipes if the predicted blocker holds.

## Round 4 (data from build 697052475: round 2 code, round 3 merged but not built)

**Data:** window 10's rerun, one pull per pool, all valid (`start: step`): `tr-20261122-162559-4` (uld1),
`-5` (uld2), `-6` (uld3); traces `env/dist/logs/botobs/603_{6,7,8}_thorim_{1795364897,1795364926,1795364898}.ndjson`,
read through `raidtest.py report --boss thorim --raid uld --head 697052475 --pulls 10` and throwaway scripts over
`snap` rows (bot height and progress; Thorim, Colossus, Giant). No DC veto row inside a pull. Stop rules, verdict
and ranking skipped: round 3 has no pulls yet. Phase 2 never started.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795364897 | wipe 6:07 | Lightning Orb 27 (5:44-6:03); arena Champion 2, Warbringer 1 (5:44-5:49) |
| uld2 | 1795364926 | wipe 6:09 | Lightning Orb 20 (5:46-6:05); Champion 6, Warbringer 2, Evoker 2 (5:46-6:04) |
| uld3 | 1795364898 | wipe 6:10 | Lightning Orb 11 (5:46-6:05); Champion 9, Warbringer 3 (5:47-6:04); gauntlet Runic Colossus 7 (5:50-5:57), Runic Smash 2 (5:17, 5:33) |

Gauntlet, round 2 code: the Colossus died at ~2:21 (uld1) and ~2:32 (uld2), then the squad stood at y −351..−411
until the orb; uld3 only reached him at ~5:17 and died there. Nobody went up the ramp.

**Failure picked: the blocker round 3 predicted, no bot may hit Thorim from the balcony in phase 1.**

- Code: `ThorimDpsTargetAllowed` (`UldEncounter_Thorim.cpp:1148`) refused Thorim to every bot while he is above
  the floor line, so for a corridor DPS on the platform `ThorimDpsPriorityTrigger` fired every tick on the pick
  `GetThorimDpsTarget` offered (`:1258`, any corridor bot above the floor line) and the action dropped it.
  `ThorimBalconyGuardMultiplier` (`UldMultipliers_Thorim.cpp:90`) zeroed Attack/Reach on him for corridor bots
  above the floor during the split, and `thorim disable automatic targeting` (`UldDefinition_Thorim.cpp:156`)
  holds the generic DPS pickers then. Healers keep theirs, but the trigger pulled him off them too.
- Core: `boss_thorim::DamageTaken` (`boss_thorim.cpp:515-547`) starts phase 2 only for `who->IsPlayer()` above
  z 430 once `_isHitAllowed` (the Rune Giant's `JustDied`, `:1474-1483`), so pets cannot either.
- Traces: none reached the balcony. No bot in these three pulls stood above z 427.3; across all 16 Thorim
  traces on disk, all bot-only, only one bot is ever above z 430 in phase 1, briefly at 0:53 (`603_3`).

**Classification: bug.** The strategy means the corridor squad to hit him from the platform: `GetThorimDpsTarget`
offers him for that, and the balcony walk leaves the edge tick "to whatever shoots him"
(`UldActions_Thorim.cpp:360`). Without a human nothing ever starts phase 2.

**Fix** (Thorim files only, no size, mode or player branch):
- `ThorimBalconyHitAllowed` (`UldEncounter_Thorim.cpp:1174`, header `:500`): a bot above the floor line, in the
  corridor squad, during the split (Thorim in combat on his balcony), whose `thorim.balcony` latch has passed
  `ULDUAR_THORIM_BALCONY_5` (read, never advanced: the walk owns it). The ranged hold spots use the same step gate;
  the latch only advances along the chain, so both Paralytic Fields are behind the bot.
- Review: the bot must also stand at or past `BALCONY_5` (`ThorimBalconyWaypointReached`, `:142`, the latch's own
  test). The walk only rereads the latch once the Giant is dead, so a step left from an earlier pull on the same
  instance could read as past it from the Giant's ramp and hand him to a bot ~140 yd off, behind the second doors.
- `ThorimDpsTargetAllowed` allows Thorim for that bot (Sif stays forbidden); `GetThorimDpsTarget` offers him only
  to that bot (`:1292`); `ThorimBalconyGuardMultiplier` passes Attack/Reach on him for it (`:120`).
- Geometry: the jump edge (2137.1, −291.2) is 8.9 yd from Thorim (2131.0, −297.6), inside his 9.08 yd melee
  reach, so the walk's end is the firing spot for melee and ranged; `BALCONY_5` is 21.4 yd from him, and the
  north trap (2134.9, −339.7) is south of both.
- Arena bots never pass the gate (squad, height), and the arena target guard still drops him for them, so the
  arena hold is unchanged. A corridor healer or tank past `BALCONY_5` may now keep him if a generic picker hands
  him over; a wand or swing from up there starts phase 2 as well.
- With a real player in the raid the code is the same: the first corridor bot past `BALCONY_5` starts phase 2
  unless the player hit him first.

**Next window should show** (rounds 3 and 4 together; round 3's lever and Giant checks come first): after the
Giant dies, corridor bots' `thorim.balcony` reaching 5-6; their `thorim.dpstarget` naming Thorim only from then;
the first player `dmg` row on Thorim from a corridor bot at z ~438, seconds after the first one reaches the edge;
Thorim under z 429.6 within ~2 s and `thorim.p2start` set; no arena bot and no corridor bot short of
`BALCONY_5` ever targeting him before that. A squad at the edge with Thorim untouched means the gate stays shut
(read the step latch, LOS, and which multiplier zeroed `attack`). Then the Lightning Orb deaths stop and phase 2
deaths become the read; Sif's clock (~170 s from the pull) is likely missed, so normal mode.

## Round 5 (build d2874f536 with rounds 3 and 4)

**Data:** window 11, one pull per pool, all valid (`start: step`, no DC veto row inside a pull):
`tr-20261122-182719-4` (uld1), `-5` (uld2), `-6` (uld3); traces
`env/dist/logs/botobs/603_{4,5,6}_thorim_{1795372129,1795372130,1795372131}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head d2874f536 --pulls 10` and throwaway scripts over `snap`
(hp and position of Thorim, Sif, Colossus, Giant, Honor Guards, start pack), `note` (`thorim.leverpulled`,
`thorim.balcony`, `thorim.dpstarget`, `thorim.p2start`), `act`/`move` (lever, lead, balcony), Sif's `cast` rows and
`death` rows. `dmg` rows only carry damage to bots, so the first hit on Thorim is read off the pick and the drop.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795372129 | wipe 6:10 | ramp pile 13 (1:34-2:20: Iron Honor Guard 7, Colossus 3, Giant 2, Iron Ring Guard 1); corridor Iron Ring Guard 2 (1:20-1:24); Lightning Orb 11, Warbringer, Champion, Evoker 1 each (5:46-6:05) |
| uld2 | 1795372130 | wipe 6:10 | ramp pile 11 (1:26-2:00: Iron Honor Guard 6, Iron Ring Guard 4, Colossus 1); corridor Runic Smash 3, Iron Ring Guard 1 (1:01-1:14); Champion 8, Lightning Orb 7, Warbringer 1 (5:47-6:06) |
| uld3 | 1795372131 | **kill** 6:34, normal mode | Iron Ring Guard 1 (1:23), Colossus Smash 1 on the ramp (2:34), Thorim Chain Lightning 2 (4:33) |

"Ramp pile" is every gauntlet death south of the Colossus' spawn (y < −395), where Colossus, Honor Guards and
Giant were fought at once.

**Hard mode: no pull.** Sif cast Touch of Dominion (62507) at 0:46.6 / 0:47.1 / 0:50.0 and 62565 on Thorim 150 s
later, at 3:16.7 / 3:17.2 / 3:20.1 (uld1/2/3); uld3's phase 2 came at 3:51.2, 31 s late, and Sif was last seen
at 3:25.0. Phase 1 starts 20 s after the sixth start-pack death (26.5 / 27.0 / 30.0 s), not at the pull.

| Pull | lever action / pulled | lead aims at Giant | Colossus engaged / dead | Giant engaged / dead | balcony walk / `BALCONY_5` | phase 2 |
|---|---|---|---|---|---|---|
| uld1 | 0:27.0 / 0:32.8 | 1:07.9 | 1:19 / never (89% at 2:41, then reset) | ~1:59 / never | none | never |
| uld2 | 0:27.2 / 0:32.0 | 1:04.7 | 1:20 / never | ~1:59 / never | none | never |
| uld3 | 0:30.4 / 0:37.3 | 1:33.2 | 1:39 / ~3:08 | 1:59 / ~3:26 | 3:26.7 / 3:47.4 | 3:51.2 |

**Round 3 verdict: lever held, Giant walk fires too early.** Lever pulled 4.8-6.9 s after the action started
(was 25-198 s at the stop). The lead walk paths up the ramp and reaches the Giant in all three pulls, but it
aimed at him with the Colossus alive and untouched each time (lead `move` rows to (2134.57, −440.32, 438.33) at
the times above), so the squad fought Colossus, both Honor Guards and the Giant at once (uld1/uld2 also one
Honor Guard the Giant spawned).
uld1 and uld2 died there (24 deaths); uld3's bear tank held Colossus and Giant together and lived.

**Round 4 verdict: held** (uld3, the only pull to reach the platform). Uldzau (hunter) latched `BALCONY_5` at
3:47.44, took Thorim as `thorim.dpstarget` at 3:47.73 (the first pick of him by anyone), stepped to the edge at
3:50.96; `thorim.p2start` at 3:51.15, Thorim under z 429.6 at 3:51.25. No arena bot targeted him before. One
leak: at `BALCONY_4` (3:45.68) `dps assist` handed him to the same hunter, who cast one Serpent Sting (49001)
before `thorim dps priority action` failed and `drop target` cleared him at 3:47.15; it did not start phase 2.
Not fixed: harmless, 1.5 s.

**Why uld1 and uld2 never started phase 2:** the whole corridor squad (12) died in the ramp pile by 2:20 / 2:00,
so nobody killed the Giant (`ACTION_ALLOW_HIT` never sent) or reached the platform; the arena squad held until the
not-in-time orb (phase 1 + 5 min, 5:46-5:47) and Berserk adds.

**Stop rules:** not polished (one kill, normal mode). Not stuck: rounds 3, 4 and 5 picked three different causes,
and rounds 3-4's targets now work (uld3 reached the Giant and started phase 2).

**Failure ranking** (all pools): ramp pile 25 (+ the 30 orb/arena deaths of the two wipes it caused); corridor
trash 7 (Iron Ring Guard 4, Runic Smash 3); phase 2 Chain Lightning 2.

**Failure picked: the bot leader walks to the Rune Giant with the Colossus alive** (all three pulls).

- Code: `ThorimGauntletLeadRuneGiant` (`UldEncounter_Thorim.cpp:1646`) gated the walk on the Giant without
  `UNIT_FLAG_IMMUNE_TO_PC`. Past the last waypoint, `ThorimGauntletLeadColossus` (`:1632`) returns nothing once
  the leader is inside 30 yd of the Colossus, or when the cached Colossus lookup reads empty (all three pulls: the
  leader stood 37 / 72 / 58 yd out), so the Giant check came next and passed.
- Core/DB: the flag is set only on the 10-man templates (`2026_08_03_02`: 32872, 32873). In 25-man the creature's
  template is the difficulty row (`Creature::InitEntry`, `m_creatureInfo`), and 33148/33149 have `unit_flags` 0, so
  the 25-man Giant is pullable from the start. Trace: the Giant took player damage at ~1:59-2:01 in all three
  pulls with the Colossus at 91-95%.
- The Colossus' `JustDied` (`boss_thorim.cpp:1363-1377`) opens the first doors (GO 194557, (2227.7, −413.3))
  before it clears the Giant's flag; Thorim's `Reset` → `CloseDoors` shuts them. Shut doors did not stop the walk.

**Classification: bug.** Round 3's intent is "after the Colossus".

**Fix** (`UldEncounter_Thorim.cpp`/`.h`, Thorim only): `ThorimColossusDoorsOpen` (`:1467`) reads the first doors
(`GO_STATE_ACTIVE`), found once within 150 yd and cached by guid in `ThorimEncounterState::colossusDoorsGuid`;
`ThorimGauntletLeadRuneGiant` gates on it instead of the flag. A miss reads as shut, so the leader holds as in
round 2. Same code for 10/25 and both modes (at 10-man the doors and the flag change together); with a real
player leading the gauntlet nothing changes, the lead nodes only run for a bot leader.

**Seen, not fixed:** after uld3's Giant died at (2186.9, −438.5, 427.6), 8 of the 11 living corridor bots stood
below z 429.6, so `ThorimBalconyOpen` skipped them and they walked back through the corridor (still there at
4:20). The Giant was dragged down the ramp by a tank holding the Colossus; with the fix he should be fought at
his spot (z 438). If window 12 still shows bots on the ramp below 429.6 after his death, that is a candidate.

**Next read after this: Sif's clock.** Measured: last waypoint at 65-93 s, Colossus engaged at 1:19-1:39 here;
alone he died 23-33 s after the engage in window 10 (`603_{6,7}`, 1:58 → 2:21 / 2:32), against ~86 s in uld3's
pile. Giant ~30 s from full (uld3: 70% to dead in 21 s), balcony walk ~25 s, plus ~15 s up the ramp and the Honor
Guards. Serial, that puts phase 2 around 3:10-3:50 against a 3:17-3:20 deadline: hard mode on a fast pull at best.
No question yet: window 12 gives the serial timings.

**Next window should show** (lead `move` rows, Colossus/Giant `snap` hp, `thorim.balcony`, Sif's 62565): no lead
move aimed at (2134.57, −440.32, 438.33) while the Colossus is alive; the first such move within ~1 s of the
Colossus' death; Honor Guards engaged only after that; no gauntlet deaths at y < −395 before the Colossus dies;
the Giant dead and most of the corridor squad on the balcony chain; phase 2 in all three pulls, so no Lightning
Orb wipe. Hard mode only where phase 2 lands before Sif's 62565 cast (`thorim.sifjoined` emitted).

## Round 6 (build ebe746ad1 with round 5)

**Data:** window 12, one pull per pool, all valid (`start: step`, no DC veto row inside a pull):
`tr-20261122-194109-4` (uld1), `tr-20261122-194109-5` (uld2), `tr-20261122-194110-6` (uld3); traces
`env/dist/logs/botobs/603_{4,5,6}_thorim_{1795376561,1795376561,1795376560}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head ebe746ad1 --pulls 10`, `postmortem.py` and throwaway scripts
(session scratchpad `thorim_r6/`) over `snap` (positions, hp, mana, Thorim's victim), `note` (`thorim.leverpulled`,
`thorim.balcony`, `thorim.p2start`, `thorim.sifjoined`, `thorim.ringspot`), lead `move` rows, `cast` (Sif 62507/62565,
Unbalancing Strike, cooldowns), `aura` (62130), `dmg` (Chain Lightning hops, phase 2 intake by source), `heal` and `death`.

**All three pulls reached phase 2 in hard mode** (Sif joined, no 62565 cast) and wiped there; no death in phase 1.

| Pull | Out | Phase 2 | Thorim at wipe | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | wipe 6:33, 33 deaths | 3:15.8 | 13.1% | Thorim loose (melee on non-tanks after the tanks fell) 14; tanks 5 (melee 3, Unbalancing Strike 2); Lightning Charge 5; Chain Lightning 3; Frostbolt Volley 3; Blizzard 2; Unbalancing Strike on a non-tank 1 |
| uld2 | wipe 5:48, 31 deaths | 3:18.6 | 39.2% | Thorim loose 15; tanks 4 (melee 2, Unbalancing Strike 1, Sif Frostbolt 1); Chain Lightning 3; Lightning Charge 3; Frostbolt Volley 3; Sif Frostbolt 2; Unbalancing Strike on a non-tank 1 |
| uld3 | wipe 6:55, 32 deaths | 3:09.2 | 9.4% | Thorim loose 20; tanks 4 (melee 3, Lightning Charge 1); Chain Lightning 3; Frostbolt Volley 3; Blizzard 1; Unbalancing Strike on a non-tank 1 |

Tank deaths count soulstone and rez repeats. Two of uld1's five tank deaths took a Chain Lightning hop (29.4k and 11k)
in the killing burst; the 5:43.4 one went from 93.6% to dead in one tick (hop 5 plus Unbalancing Strike).

| Pull | lever pulled | Colossus engaged / last seen | lead aims at Giant | Honor Guards engaged | Giant engaged / last seen | `BALCONY_5` | phase 2 | Sif 62507 + 150 s | sifjoined |
|---|---|---|---|---|---|---|---|---|---|
| uld1 | 0:36.1 | 1:34.3 / 1:52.8 | 1:53.2 | 2:00.6, 2:11.8 | 2:12.2 / 2:59.5 | 3:12.6 | 3:15.8 | 3:18.4 | 3:43.9 |
| uld2 | 0:34.2 | 1:37.2 / 2:02.4 | 2:02.9 | 2:07.7, 2:12.7 | 2:24.2 / 3:01.5 | 3:15.4 | 3:18.6 | 3:17.6 | 3:46.6 |
| uld3 | 0:33.1 | 1:23.8 / 1:53.5 | 1:53.9 | 2:01.0, 2:05.5 | 2:14.5 / 2:52.0 | 3:05.9 | 3:09.2 | 3:16.8 | 3:37.4 |

"Last seen" is the last snapshot, at 0-0.7% hp. uld2's balcony edge step was at 3:17.8 and the hit that starts phase 2
precedes `thorim.p2start` by up to ~1 s, so it beat the deadline by under a second; uld1 by ~3 s, uld3 by ~8 s. All 12
corridor bots stood on the balcony at phase 2 and on the floor 30 s later (round 5's walk-back did not recur).

**Round 5 verdict: held, and nothing got worse.** Every check passed: the first lead move at the Giant came 0.4-0.5 s
after the Colossus' last snapshot and none before; Honor Guards were engaged only after it; no gauntlet death at all
(ramp pile 25 → 0, corridor trash 7 → 0); the Giant died and the corridor squad took the balcony chain in all three;
phase 2 in all three, so no Lightning Orb. The shorter pulls are the hard-mode phase 2 race, not phase 1: uld2's 5:48
is P2 +145 s with Thorim at 39%, where window 11's wipes were the orb at 5:46-5:47 with Thorim untouched.

**Watch item (cached Colossus lookup), checked: real, harmless this window.** `GetThorimRunicColossus`
(`UldEncounter_Thorim.cpp:1001`) caches one guid per instance for 500 ms; arena melee refresh it from ~162 yd through
`ThorimTickBarrierBail` (`:1664`) and `TickRunicSmash` (`:928`, run by every bot from `ThorimRunicSmashTrigger`), and that
150 yd scan misses. With the doors gate a miss now only skips a tick: from the last waypoint (1:20.1 / 1:17.8 / 1:04.0)
to the 30 yd stop the leaders got lead orders at most 2.6 s apart and closed 68-77 → 37.5 yd in 9-12 s (two walked back
once to pick up an add). The same miss can drop the Runic Smash latch (`TickRunicSmash` clears `runicSmashSide`): no
Runic Smash death this window (round 5's uld2 had 3). Not fixed; if Runic Smash deaths come back, let only a scanner
within 150 yd of the Colossus' spawn refresh the cache.

**Stop rules:** not polished (no kill). Not stuck: rounds 3-6 picked four different causes, each fixed one held.

**Failure ranking** (96 deaths): the tanks falling, then Thorim loose on the raid, 62 (13 + 49) in all three pulls;
Sif 11 (Volley 9, Frostbolt 2); Chain Lightning 9, plus a hop in two tank deaths; Lightning Charge 8 (4 of them one cast
in uld1's melt); Blizzard 3.

**The top cause, the tanks falling, is the hard-mode damage race, not a bug.** Phase 2 intake was 5.33 / 3.80 / 6.16 M,
Sif 54 / 55 / 52% of it (Volley 1.86 / 1.29 / 1.91 M, undodgeable; Blizzard 244 / 182 / 394k, tanks 206 / 160 / 289k of it
on the tank spot), Thorim melee 26-34%, Chain Lightning 5-6%, Unbalancing Strike 5-6%, Lightning Charge 2-6%. Healer mana
at phase 2 start [61, 54, 86, 80] / [82, 48, 43, 49] / [59, 59, 100, 57]; at the first tank death [33, 20, 5, 30] (+118.6 s)
/ [1, 26, 1, 30] (+106.9 s) / [44, 27, 30, 15] (+190.0 s, the stack ceiling, Thorim 15%). The tank handling works: an
Unbalancing Strike swap followed every landed strike, mostly within 0.1-3.7 s (uld2's +26.6 s strike took a second taunt,
6.5 s; uld3's one 20 s gap was a strike that missed, no 62130 aura), burst and Heroism went out at P2 +0-35 s, and melee
held Thorim in 98-100% of snapshots from P2 +15 s to +100 s. Thorim's `mhp` read
27.19 M. Raid damage on him ran 0.41-0.47%/s, about 30 s short of a kill when uld3's tanks fell. Question 1 below.

**Failure fixed: Chain Lightning crossing between melee ring slots** (the race's largest strategy-side leak). Seven
casts were lethal: camp pairs 2 (uld1 +27.0 s: 2 dead; +117.4: 1), slot to slot 2 (uld2 +102.3: Uldyak, Uldyan,
Uldyag; uld3 +132.4: Uldzay, Uldzat), a tank to slot 2 3 (uld1 +147.5 and +177.6: tank Uldxaa twice; uld3 +147.5:
Uldzaj). 32 / 54 / 56% of all Chain Lightning damage landed on hops after the chain crossed to another group.

- Trace: the solver's slot points stood 8.3-8.8 yd apart at p10 and 12.4 at the median, never inside the jump; the
  bodies of two different slots were within 8 yd of each other in **60.7 / 59.9 / 77.9%** of phase 2 snapshots (median
  closest pair 7.1-7.4 yd). Bodies drift up to ~6 yd off their point (p90 5.5-5.9 yd, bearing p90 36-38°) after a slot's
  composed bearing moves, without Thorim moving (81-86% of the > 4.5 yd cases had the boss within 2 yd of where he was
  at the bot's last ring move). uld2 +102.3: slot 0 solved at 234° stood at −90° (36° off, "arrived"), 7.1 yd from slot
  1; uld3 +132.4: slot 0 solved 248° stood at −86..−100°, 7.3 yd from slot 1.
- Core: `Spell::SearchChainTargets` hops to the closest unhit target with `IsWithinDist(unit, 5.0)` (3D, both combat
  reaches; `spell_jump_distance` 5.0 for 62131/64390, `2026_03_11_00`).
- Code: `ThorimRingWantsMove` (`UldEncounter_Thorim.cpp:2590`) keeps an arrived ring bot until it is 5 yd
  (`GetDistance`, ~6.5 exact) off its point, unless `RingSpotBeatsTheDeadband` (`:644`) sees it in the lit cone or a
  Blizzard zone; nothing re-checks the separation the solver (`RingBearingSeparated`, 60°) put between the points.

**Classification: bug.** The solver means the slots to sit out of each other's jump; the deadband undoes it.

**Fix** (`UldEncounter_Thorim.cpp`/`.h`, Thorim only): `RingBodyBridgesChain` (`:610`) is true when a ring bot stands
within `ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP` (5) + `ULDUAR_THORIM_RING_CHAIN_MARGIN` (0.5) of a living floor body outside
its own slot (another slot, a tank, the camp; the core's `IsWithinDist`), and its own point is clear of every such body
by the same measure. `RingSpotBeatsTheDeadband` ORs it in, after the zone check (no walk into a Blizzard) and only for a
point outside the lit cone. A point that is not clear stays put, so the other bot, whose point is clear, is the one
that moves. Pure read, no latch. No size, mode or player branch: a real player's body counts like a bot's; a human
never gets a melee slot entry (`EnsureMeleeSlot` runs only for the bot itself), so a human melee is a body outside every
slot. Replayed on these snapshots it would fire in 14-31% of ring snapshots, ~2-3 new moves per ring bot per minute; the
tank-to-slot-2 bridge stays (slot 2's point is 7.1 yd from the off-tank spot).

**Review:** counting another slot's ring body where it stands deadlocked the commonest bridge. Two adjacent slots at
the solver's minimum (8.8 yd apart), each drifted toward the other, block each other's points, so neither moves: in the
replay 24 / 36 / 14% of phase 2 snapshots (uld1/2/3) kept a ring-to-ring pair inside 8 yd that neither escape clears,
the stuck pairs' points a median 8.8 yd apart. `RingBodyBridgesChain` now counts another slot's ring bot at its slot's
point (`RingSlotPointsApart`, `:604`, the chord between the composed bearings), since it walks back too, and every
other body where it stands; and a bot within `ULDUAR_THORIM_RING_CHAIN_MIN_STEP` (1 yd) of its point never moves for a
bridge, so a body that won't leave can't make it reissue the move every tick. Replayed: such stuck pairs in 9 / 9 / 13%
of snapshots; the escape fires in 24-38% of ring snapshots, 2.5-3.2 new moves per ring bot per minute. Both lethal
slot-to-slot casts still fire through the 6 s before the cast (uld2's drifted slot 1 bots now too, blocked before by
slot 0's bodies).

**Questions for the user** (plan changes, not built):
1. Hard mode at ilvl 226 is now a race the rosters lose at the mana wall (+100-120 s) or the stack ceiling (+190 s).
   Keep polishing Thorim's mechanics on the 226 rosters with the stop rule waived, as for Algalon and Vezax? Or give
   `uld-thorim` a 5th healer (one DPS fewer, ~4% damage)? Recommended: keep polishing with the stop rule waived; revisit
   a 5th healer only if the mana wall is still the first tank death once the chain and tank-spot leaks are closed.
2. The off-tank spot (2114.25, −252.65) sits 7.1 yd from slot 2's default point, so every chain reaching a tank runs
   into slot 2 (3 lethal casts, 2 tank deaths). Move the off-tank spot 3.5 yd west of the tank spot instead,
   (2107.25, −252.65), ~10 and ~14 yd from slots 0 and 2, after navprobe and a Blizzard-track check? Recommended: yes.

**Next window should show** (snapshot geometry with `thorim.ringspot`, Chain Lightning `dmg` rows, `death`): bodies of
two ring slots within 8 yd in well under 60-78% of phase 2 snapshots (target under ~15%); no Chain Lightning hop from one
ring slot straight to another; melee Chain Lightning deaths in the ring from 5 toward 0 (tank-to-slot-2 bridges remain);
melee still on Thorim in 98%+ of snapshots and raid damage on him no lower than 0.41-0.47%/s. Gauntlet unchanged: phase
2 in hard mode (`thorim.sifjoined`) in all three, no phase 1 deaths. The pulls still wipe at the mana wall or the ceiling.

## Round 7 (build a55056c40 with round 6)

**Data:** window 13, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261122-205906-4`
(uld1), `-5` (uld2), `-6` (uld3); traces `env/dist/logs/botobs/603_{4,5,6}_thorim_{1795381228,1795381235,1795381236}.ndjson`,
read through `raidtest.py report --boss thorim --raid uld --head a55056c40 --pulls 10` and throwaway scripts (session
scratchpad `thorim_r7/`) over `snap` (hp, position, target and `dealt` of every unit), `note` (`thorim.leverpulled`,
`thorim.balcony`, `thorim.p2start`, `thorim.sifjoined`, `thorim.squad`, `thorim.smashside`), `move` and `act` rows, Sif's
`cast` rows and `death`. Window 12's three pulls (`603_{4,5,6}_thorim_{1795376561,1795376561,1795376560}`) re-read for the
gauntlet. `thorim.squad` notes are missing from uld2/uld3 again; the corridor squad was read off positions.

**Three kills, all normal mode.** Sif cast 62565 at 3:13.5 / 3:17.9 / 3:15.6 in all three pulls (uld1 included: the
orchestrator's note said uld1 was hard mode, it was not), no `thorim.sifjoined`, and Sif dealt no damage; phase 2 came at
3:32.1 / 3:34.9 / 3:24.2. Not polished: no kill counts.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795381228 | kill 6:03, normal | Iron Ring Guard Impale 3 (melee 1:09.5, gauntlet tank 1:11.1, ranged 1:17.6); Runic Smash 1 (the same tank after his soulstone, 1:17.2); Rune Detonation 1 (melee, 2:38.3) |
| uld2 | 1795381235 | kill 5:58, normal | Iron Honor Guard melee 1 (ranged, 2:47.6) |
| uld3 | 1795381236 | kill 5:41, normal | none |

**Round 6 verdict: held.** Bodies of two ring slots within 8 yd in 18.6 / 11.8 / 9.7% of phase 2 snapshots (window 12:
60.7 / 59.9 / 77.9%); no Chain Lightning death and no slot-to-slot hop; melee on Thorim in 100% of snapshots from P2 +15 s to
+100 s. Chain Lightning still crosses from the tanks into a slot (uld2: 80% of its 117k after a crossing, every cast seeded
on a tank), the bridge the pending off-tank spot question is about. Phase 2 was normal mode, so its intake says nothing
about the hard-mode race. The gauntlet half of the check failed: phase 2 missed Sif in all three and phase 1 had 6 deaths.

**Why uld1 had 5 deaths.** After pack 1's Acolyte died (0:49.7), the gauntlet picker's first tier (acolytes within 50 yd)
handed the squad pack 2's Acolyte 35-45 yd south, still out of combat; chasing it pulled pack 2's two Iron Ring Guards
(0:57.5, 0:59.3) with pack 1's two at 50-60%, so four guards lived from 0:59 to 1:11 and Impale killed three bots in 8 s.
The gauntlet tank, at 1-23% health, was moving south toward the Colossus approach while tanking; he died at 1:11.1, took his
soulstone (15%), and the lead walk to the 30 yd Colossus stop (straight `MoveTo`, unwaypointed, no smash check) put him at
(2228.9, −358.7), 7 yd from the y −359 Left Hand bunny row, as the 62058 smash landed (1:17.2). The Rune Detonation death was a
melee on the Giant. The same double pull happened in all six pulls of windows 12 and 13; only uld1 lost bots to it.

**Step timeline** (pack dead = 62507 − 20 s):

| Pull | pack dead | lever | Colossus engaged / dead | lead at Giant | Honor Guards engaged | Giant engaged / dead | `BALCONY_5` | phase 2 | 62565 |
|---|---|---|---|---|---|---|---|---|---|
| uld1 | 0:23.5 | 0:29.6 | 1:26.8 / 2:01.8 | 2:02.2 | 2:11.8, 2:14.7 | 2:23.3 / 3:13.2 | 3:29.8 | 3:32.1 | 3:13.5 |
| uld2 | 0:27.8 | 0:33.0 | 1:47.3 / 2:11.8 | 2:12.4 | 2:18.0, 2:19.1 | 2:28.8 / 3:15.3 | 3:31.7 | 3:34.9 | 3:17.9 |
| uld3 | 0:25.5 | 0:32.1 | 1:37.7 / 2:03.4 | 2:04.2 | 2:10.7, 2:13.5 | 2:22.4 / 3:07.4 | 3:20.8 | 3:24.2 | 3:15.6 |

**Where the gauntlet loses time** (seconds per segment from the lever; the deadline is 62565, 163.5-165.0 s after the lever):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | Giant dead to hit | lever to phase 2 | vs 62565 |
|---|---|---|---|---|---|---|---|---|---|---|
| w13 uld1 | 6.1 | 12.4 | 39.3 | 5.5 | 35.0 | 10.0 | 61.5 | 18.9 | 182.5 | +18.6 |
| w13 uld2 | 5.1 | 16.8 | 40.5 | 17.0 | 24.4 | 6.3 | 57.3 | 19.6 | 181.9 | +16.9 |
| w13 uld3 | 6.6 | 14.3 | 44.3 | 7.0 | 25.7 | 7.3 | 56.7 | 16.8 | 172.1 | +8.6 |
| w12 uld1 | 7.7 | 15.7 | 33.0 | 9.5 | 18.5 | 7.8 | 59.0 | 16.3 | 159.8 | made |
| w12 uld2 | 6.6 | 17.0 | 34.5 | 11.5 | 25.2 | 5.3 | 53.8 | 17.1 | 164.4 | made |
| w12 uld3 | 6.3 | 12.7 | 34.4 | 3.5 | 29.7 | 7.5 | 51.1 | 17.3 | 156.2 | made |

No shared code changed between the two builds' gauntlets; window 13 is the same strategy on worse luck. The fights run well
below what the squad can do: 3.9-4.2 M of corridor health at 23.5-33k average against 40-56k on the Colossus. The Honor
Guard, Acolyte and Giant segment is the largest (51-62 s; the adds alone took 29-42 s for 652k), then the corridor trash
(33-44 s for 1.09 M). Moving-without-damage DPS bot-seconds by the move's source, six pulls of nine DPS bots: Honor Guards +
Giant 580 `thorim gauntlet positioning action`, 233 `reach melee`, 104 `flee`; corridor trash 423 `thorim runic smash
action` (the lane dodge, needed), 180 `reach melee`, 139 positioning; to the Colossus 124 smash, 102 positioning.

**Failure picked: the bot-led gauntlet tether drags DPS off live targets** (the biggest time loss that is a bug).

- Code: `ThorimGauntletPositioningTrigger` (`UldTriggers_Thorim.cpp:45`) and its action's trail branch
  (`UldActions_Thorim.cpp:231`) walk every non-healer to a bot leader's position once more than
  `ULDUAR_THORIM_LEAD_FOLLOW_DISTANCE` (25 yd) away, at `ACTION_RAID`, whatever the bot is fighting. The leader walks on in the
  fight at combat priority: down the corridor while tanking Iron Ring Guards, and up the ramp to the Giant "until he is in
  combat" (round 3), leaving the Honor Guards and the Acolyte on the DPS and pets at the ramp foot.
- Trace: between the first trash pull and the Giant's death, 517 tether orders went to a DPS bot holding a live gauntlet
  target, 443 of them from this branch (57-91 a pull; the lane formation branch 74); 279 of the 517 sent a melee or ranged
  bot farther from its target and out of its reach. uld1, melee Uldxat on the ramp Acolyte at 1-5 yd:
  tethered toward the leader at 2:18.8, 2:19.5, 2:21.3, 2:22.0, 2:22.6, 2:26.6, each answered by `set behind` or `reach
  melee`; ranged Uldxaq on the foot Honor Guard at 6-8 yd sent 67 and 94 yd up the ramp (2:22.6, 2:31.2). That Honor Guard,
  held by a hunter pet, went 83% → 16% in 30 s (2:17-2:47, ~7k dps). Per pull, 116-185 DPS bot-seconds moving without
  damage behind the tether and the reach back to the target, three quarters of it on the Honor Guards and Giant.
- The boss doc already says a tether on non-healers "would fight `reach melee`"; the bot-leader branch did exactly that.

**Classification: bug.** The tether is meant to keep the squad with the leader between fights, not to pull it off the mob it
is killing.

**Fix** (Thorim files only, no size or mode branch): `ThorimGauntletFighting` (`UldEncounter_Thorim.cpp:1435`) is true while
the bot's current target is an Iron Ring or Honor Guard, a gauntlet Acolyte (33110), the Colossus or the Giant, alive, hostile,
in combat and within the 50 yd pick range. `ThorimTrailsGauntletLeader` (`:1457`) holds the 25 yd trail for a non-healer
while it fights; healers keep their 20 yd tether, and the gate walk and the lane formation are unchanged. Trigger and action
share it. With nothing left in range the tether walks the bot to the leader as before, where the picker hands it his target.
A real player leading changes nothing: non-healers never trailed a human leader.

**Review:** that bot-leader-only trail (`ThorimGauntletLeaderIsBot`, now removed) was a bot-only branch, and its one reason,
a tether fighting `reach melee`, is what the fighting gate removes. Non-healers now trail a real player leader the same way,
one code path for every raid; bot-led pulls are unchanged. Replayed on the six pulls, the gate holds ~400 of the 443 trail
orders sent to a DPS with a live gauntlet target; the rest had a mob at full health with no target (23) or past 50 yd (19).

**Not fixed, measured** (all six pulls):
- **The squad is pinned at the last waypoint while the leader waits at his 30 yd Colossus stop.** The Runic Smash dodge keeps
  followers swapping between the two last waypoints (y −329), 55-65 yd from the Colossus, outside the 50 yd pick range, until
  one drifts in: leader at the stop to engage 15.0 (he arrived mid-trash) / ~9 / 4.8 s (w13), 3.9 / 4.2 / 1.7 s (w12). Question 3.
- **Generic `flee` paths below the corridor floor** in the right lane: a 4-5 yd ranged or healer flee west at the ramp foot
  (2217, −423) sank 6 / 1 bots (w13 uld1/uld3) and 7 / 2 (w12) to z ~390 and back over 6.5-7 s; at (2219, −354) one ranged
  went to z 264 for 56 s (w13 uld1), outside the fall rescue's 110 yd. Needs navprobe; next-round candidate (hold `flee` for
  corridor bots there, or fix the spot).
- **The Runic Smash latch is still cleared by arena scans** (round 6's watch item): `thorim.smashside` flips to 0 from arena
  bots about every second. Its only smash death this window was on the unwaypointed approach, where the lane logic does not
  run, so it stays unfixed.

**Stop rules:** not polished (three normal-mode kills). Not stuck: rounds 3-7 picked five different causes; each fix held.

**Questions for the user** (new tactics, not built; seconds per pull from these traces):
1. **A balcony runner.** One corridor ranged DPS starts the balcony walk once no Honor Guard or Acolyte lives and the Giant is
   under ~70%, so it stands at `BALCONY_5` when he dies and starts phase 2 at once. The walk from his death to the hit took
   16.8-19.6 s (w13) and 16.3-17.3 s (w12); the runner's lost damage on the Giant is ~1.5-2 s. Saves ~12-14 s. Recommended: yes.
2. **The gauntlet tank waits at the lever** once the main tank has the start pack, instead of walking to it after the sixth
   death: the lever went 5.1-6.6 s (w13) and 6.3-7.7 s (w12) after that death, Sif's clock having started at it. Saves ~5-6 s.
   Recommended: yes.
3. **The gauntlet tank pulls the Colossus himself** at his 30 yd stop once no corridor trash lives near him (the smash stops at
   the engage and the squad's tether brings it in), instead of waiting for a follower to drift inside 50 yd. Saves 2-9 s,
   ~4 s on average. Recommended: yes.
The pending off-tank spot question (2107.25, −252.65) is unchanged and not built. Window 13 missed the deadline by 8.6 / 16.9 /
18.6 s; the fix (est. 6-10 s) plus questions 1 and 2 would cover all three.

**Next window should show** (`move` rows by `thorim gauntlet positioning action`, `snap` target and `dealt`, segment times):
non-healer trail orders (to the leader's position) issued while the bot's target is a live, in-combat gauntlet mob within
50 yd near 0 (was 57-91 a pull); DPS bot-seconds moving without damage behind the tether and the reach back from 116-185 a pull
toward ~20; the Honor Guard + Acolyte + Giant segment from 51-62 s toward ~45 s and the corridor trash no longer; lever to phase
2 under the 163-165 s budget on the faster pulls, so `thorim.sifjoined` in at least one. Watch: DPS finishing the ramp-foot adds
without healers (healers still trail the leader to the Giant), so Honor Guard or Acolyte deaths at the foot; bots idle there
with no target for more than ~3 s after their adds die (the tether should walk them up); longer lead stalls in the corridor
(the leader waits up to 15 s a step while DPS finish trash).

**User answers (2026-11-22):** Q1: keep polishing on the 226 rosters with the stop rule waived. Q2: move
the off-tank spot to (2107.25, -252.65), navprobed on the floor at z 419.371 with a straight path from the
tank spot, then compare before and after, since boss positioning affects other things. Only the waiting
tank stands there (the holder takes the anchor), 3.5 yd from it like today, so a trade stays inside the
ring's 5 yd reposition tolerance.

## Round 8 (builds the user's Q2 answer; round 7 not judged here)

**Data:** the "before" numbers come from window 12 (`603_{4,5,6}_thorim_{1795376561,1795376561,1795376560}`, build ebe746ad1,
hard mode, round 5 ring code) and window 13 (`603_{4,5,6}_thorim_{1795381228,1795381235,1795381236}`, build a55056c40, normal
mode, round 6 ring code), read with the new reader `tools/botobs/bosses/thorim.py --phase2` and replays in session scratchpad
`thorim_r8/` (`replay.py`, `bliz.py`, `hazards.py`, `spots.py`). Window 14's three Thorim pulls landed while this round ran
(`tr-20261123-095334-{4,5,6}`, traces `603_{3,5,6}_thorim_{1795427707,1795427695,1795427705}`: uld1 a hard-mode wipe at 5:55, 32
deaths, phase 2 at 3:18.2; uld2 and uld3 normal-mode kills with 2 and 1 phase 1 deaths). They run the same phase 2 code as
window 15 minus this change, so they are the closest "before" and get their own column; round 7's verdict, the stop rules
and the ranking are left to the round that reads window 14's report. Deaths by mechanic: rounds 6 and 7's tables, and
window 14 uld1: phase 2 Thorim melee on a non-tank 22, on a tank 3, Blizzard 2, Chain Lightning 2, Lightning Charge 2,
Frostbolt Volley 1; uld2 Iron Ring Guard Impale 1, Whirling Trip 1; uld3 Iron Ring Guard melee 1.

**Change** (`UldEncounter_Thorim.cpp`, Thorim only, no size, mode or player branch):
- `ULDUAR_THORIM_PHASE2_OFFTANK_SPOT` (2114.25, −252.65, 419.508) → **(2107.25, −252.65, 419.371)**, 3.5 yd west of the tank
  spot instead of east, navprobed by the orchestrator (floor, straight path from the tank spot).
- **Bug found building it:** `TryGetThorimPhase2Spot` (`:2515`) sent the anchor tank (`MainTank` role, latched for the phase)
  to the tank spot even while the other tank held Thorim, so after every trade that took him off the anchor tank both tanks
  stood on the tank spot: the waiting tank stood within 2 yd of the holder for **40-58%** of its waiting time in all nine
  pulls of windows 12-14, and the off-tank spot was used about half the time. The doc and the user's answer both say every waiting tank takes
  it. Now a tank he is hitting takes the tank spot, any other the off-tank spot while a tank holds him, and the anchor tank
  keeps the tank spot only while no tank holds him (its pickup, unchanged). A human tank holding him makes the bot tank the
  waiting one (`PlayerbotAI::IsTank` reads a human by spec); no human is moved.

**Every other user of the old spot, and what moves** (Thorim rests 4.8-7.4 yd south-east of the tank spot, bearing −37° to
−61°, in all six pulls):

| User | Old spot | New spot | Moves |
|---|---|---|---|
| Code: positioning trigger/action, `ThorimTankOnAnchor` (tank anchor guard) | only reader of the constant | same | the waiting tank's point, 7 yd west |
| Melee ring (`SolveRingBearings` off Thorim's live position and the tank-spot bearing) | not an input | not an input | nothing in the solve; `RingBodyBridgesChain` counts the waiting tank where it stands, so slot 2's bridge escapes should fire less |
| Static melee fallback spots | MELEE1 4.5 yd, MELEE2/3 8.7 | 11.5 / 8.7 | no |
| Ranged homes, shelters, opening spots | nearest 18.9 (RANGE4, RANGE6) | nearest 21.7 (OPENING1), 22.9 (orb 2 slot 2 shelter) | no |
| Chain spread: a non-tank body (players and pets) within 8 yd of the spot, settled P2 snapshots, replayed at fixed points | 84-100%; slot 2 67-100% | 18-36%, w13 uld1 88%; slot 2 0-46% | the target |
| Sif's Blizzard track (`boss_thorim_sif_blizzard` waypoints) | 7.2 yd off the path | **1.0 yd** (leg (2104.3, −256.3) → (2109.3, −246.4)); tank spot 4.1 | replayed zone drops (one per 2 s along the traced bunny, 10 s life, 9.8 yd reach), hard-mode ticks a pull: old 46/30/50, new 55/36/61 = the tank spot's |
| Sif's Frost Nova (teleport box x 2108-2150, y −284..−238) | inside; her floor spots 2.5-8.0 yd at nearest | outside; 8.1-9.8 | fewer novas on the waiting tank |
| Arena tether and scan box (phase 1 only: `ThorimArenaLeashBreached` returns early outside the split) | 23.2 yd from the centre | 29.65 yd, inside the 30 yd leash and the box | no |
| Thorim's melee reach for the waiting tank | 2.9-5.7 yd from his centre | 7.1-10.2; past 9.0 yd (where `reach melee` fires: 0.75 + 0.5 contact + 1.5 + 6.25) in 16/17/99.6% (w12) and 0/0/87% (w13) of snapshots | the waiting tank steps up to ~1.7 yd in (reach is exempt from the tank anchor guard); the positioning row only walks it back past 2.5 yd exact (`GetDistance` nets its 1.5 reach), so no tug-of-war expected |
| Thorim's position and facing | holder always on the tank spot; facing p50 0.0-0.2° off the boss→tank-spot axis | unchanged for the holder | during a taunt from the off-tank spot he faces ~19° off the axis instead of ~47°, until the taunter reaches the tank spot |

**Before/after measures** (`thorim.py <trace> --phase2`, one line each; settled = from P2 +15 s, held by a tank; "waiting" =
any living floor tank he is not hitting). Window 12 is hard mode on round 5's ring code, window 13 normal mode on round 6's,
window 14 the current code (uld1 hard, uld2/uld3 normal): compare a window 15 pull with window 14 first, then the same mode.

| Measure (reader line) | w12 uld1 / uld2 / uld3 (hard) | w13 uld1 / uld2 / uld3 (normal) | w14 uld1 (hard) / uld2 / uld3 (normal) | After should |
|---|---|---|---|---|
| CL casts; hits on players | 12, 32 / 5, 15 / 11, 31 | 6, 22 / 5, 19 / 7, 21 | 7, 27 / 9, 23 / 7, 20 | same |
| CL hits on tanks (damage) | 7 (77k) / 0 / 9 (44k) | 4 (13k) / 6 (13k) / 2 (6k) | 2 (26k) / 0 / 2 (23k) | about the same (the pair still bridges) |
| CL hits on slot 0/1/2; slot 2 damage | 0/0/6, 72k / 3/3/0, 0 / 3/3/9, 112k | 0/0/4, 26k / 3/2/3, 39k / 4/3/0, 0 | 3/5/3, 29k / 6/3/0, 0 / 0/3/3, 15k | slot 2 hits and damage down |
| CL tank-to-ring hops; CL deaths | 2, 3 / 0, 3 / 2, 3 | 2, 0 / 3, 0 / 0, 0 | 1, 2 / 0, 0 / 0, 0 | hops toward 0 |
| Tank deaths, first at | 5 +118.6 s / 4 +106.9 / 4 +190.0 | none | 4 +82.4 s / none / none | no earlier |
| Thorim off the tank spot p50 | 6.6 / 4.8 / 6.2 yd | 4.8 / 4.8 / 7.4 | 7.2 / 4.8 / 7.5 | unchanged |
| Facing off the axis p50; share over 20° | 0.2°, 3.5% / 0.2°, 2.3% / 0.2°, 2.4% | 0.0°, 1.1% / 0.0°, 1.4% / 0.2°, 1.6% | 0.2°, 3.3% / 0.0°, 2.3% / 0.2°, 2.0% | unchanged |
| Trades; Thorim moved across one p50 / p90 | 13, 0.0/0.0 / 6, 0.0/13.8 / 12, 0.0/2.1 yd | 6, 0.0/0.0 / 6, 0.0/0.0 / 9, 0.0/2.6 | 6, 0.0/0.0 / 8, 0.0/0.0 / 7, 0.0/2.6 | p50 0, p90 no higher (a taunt from 7-10 yd may step him toward the taunter) |
| Strike to swap p50 / max; time on a non-tank with a tank up | 0.3/3.6 s, 5.0 s / 0.5/6.4, 2.1 / 0.3/2.4, 1.9 | 0.3/1.5, 3.4 / 0.2/3.1, 0.3 / 0.2/3.1, 0.0 | 0.2/3.2 (1 unanswered), 2.0 / 0.3/0.7, 1.7 / 0.2/0.3, 0.2 | no slower |
| Waiting tank offset from the tank spot (median); on the holder | (+3.5, 0) 40.0% / (0, 0) 58.0% / (0, 0) 52.9% | (+1.5, 0) 43.6% / (+3.5, 0) 41.6% / (+1.8, 0) 40.2% | (0, 0) 51.3% / (0, 0) 52.4% / (+1.9, 0) 42.8% | (−3.5, 0) or up to ~1.7 yd toward him; on the holder ~0% |
| Waiting tank from Thorim p50; past 9.0 yd | 5.7, 5.3% / 4.8, 0.5% / 6.2, 0.3% | 4.4, 0% / 3.2, 0% / 5.6, 0% | 7.2, 4.1% / 4.8, 0% / 5.5, 0% | 7-10 yd; past 9.0 where he rests far |
| Waiting tank moves (accepted): positioning, reach melee | 12, 1 / 2, 0 / 5, 2 | 1, 0 / 2, 0 / 3, 0 | 4, 1 / 3, 0 / 2, 0 | positioning up by the trade walks only; reach melee some; **20+ positioning a pull = tug-of-war** |
| Waiting tank within 8 yd of a non-tank body / ring body / slot 2 | 94.5 / 44.9 / 44.9% · 100 / 65.9 / 53.7% · 77.4 / 52.9 / 52.9% | 100 / 99.6 / 98.7% · 97.3 / 52.9 / 52.9% · 82.7 / 39.2 / 39.2% | 91.6 / 46.3 / 46.3% · 100 / 20.0 / 13.9% · 55.9 / 47.7 / 44.1% | non-tank ~20-40%, slot 2 under ~10% |
| Holder within 8 yd of a ring body | 19.5 / 33.8 / 18.5% | 99.6 / 5.3 / 13.0% | 34.9 / 10.5 / 18.0% | unchanged (the holder's spot did not move) |
| Ring: in his front arc; two slots within 8 yd; on Thorim to +100 s; moves per ring bot a minute | 23.2%, 62.3%, 100%, 4.7 / 25.4%, 60.3%, 100%, 4.3 / 31.8%, 83.5%, 100%, 4.0 | 24.1%, 16.1%, 100%, 3.2 / 31.9%, 8.0%, 100%, 2.0 / 58.2%, 5.2%, 100%, 2.7 | 31.6%, 27.3%, 99.8%, 7.4 / 18.8%, 4.3%, 100%, 3.3 / 30.1%, 16.0%, 100%, 2.7 | front arc and uptime unchanged; moves a little down |
| Camp off Thorim p50; a camp body within 8 yd of a tank | 25.3, 6.3% / 25.7, 1.1% / 25.4, 0.0% | 26.7, 1.8% / 26.7, 0.4% / 24.2, 2.3% | 24.7, 0.9% / 25.8, 0.7% / 24.1, 0.0% | unchanged |
| Tank hazards holder / waiting: Blizzard hits (damage) | 28 (86k) / 35 (120k) · 29 (96k) / 17 (63k) · 37 (145k) / 40 (143k) | none (normal mode) | 27 (99k) / 18 (36k) · none · none | hard mode: waiting about the holder's (replay +6-11 ticks a pull over the old spot) |
| Lightning Charge, Frost Nova hits holder / waiting | LC 1/4, FN 0/1 · LC 0/0, FN 1/1 · LC 2/1, FN 1/1 | LC 1/1 · 2/3 · 0/2, FN 0 | LC 0/1, FN 1/0 · LC 0/1 · LC 1/1 | Frost Nova on the waiting tank no higher; LC read only |
| Thorim health lost | 0.45 / 0.42 / 0.41 %/s | 0.66 / 0.70 / 0.73 | 0.42 / 0.65 / 0.70 | no lower in the same mode |

**Watch in window 15:** the waiting tank on the old line `(+3.5, 0)` or "on the holder" above a few percent means the build
missed the change; positioning moves by the waiting tank past ~20 a pull mean `reach melee` and the positioning row fight
over it (then hold Reach for a waiting tank on its spot); a hard-mode pull is needed for the Blizzard and Frost Nova lines.
Round 7 (gauntlet) is judged on window 14 by the next round.

**Review:** the positioning action backed the anchor tank (`MainTank` role) into every spot, so after its taunt from the
off-tank spot it walked the 3.5 yd east to the tank spot backward, its back to Thorim, without parry or block for the walk
(the old east spot cost the off-tank the same, walking west forward). Now the tank he hits backs in only when its spot lies
away from him (`ThorimPhase2PositioningAction::Execute`); every other move is forward. The root cause holds in five of the
nine pulls read per snapshot with `thorim.p2role`: the anchor tank waiting on an off-tank holder in 207-363 snapshots a
pull, the reverse in 3-28.

**Stop rules:** not checked this round (window 14 belongs to the next one). Not stuck: no failure was picked.

## Round 9 (window 14: build 1fa3c332c with round 7 and the shared PickDefensive fix; round 8 merged, not built)

**Data:** window 14, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-095334-4`
(uld1), `-5` (uld2), `-6` (uld3); traces `env/dist/logs/botobs/603_{3,5,6}_thorim_{1795427707,1795427695,1795427705}.ndjson`,
read through `raidtest.py report --boss thorim --raid uld --head 1fa3c332c --pulls 10`, `thorim.py --deaths --phase2`,
`postmortem.py` (deaths, `--bot` timelines) and scripts in session scratchpad `thorim_r7/` (`seg.py`, `budget.py`, `branch.py`,
`tetherloss.py`) and `thorim_r9/` (`perbot_seg.py`, `movesrc.py`, `corr_targets.py`, `loose.py`, `pack2.py`, `replay_hold.py`,
`p2heal.py`, `bliz_heal.py`) over `snap`, `move`, `act`, `heal`, `dmg`, Sif's `cast` rows (`"sp":62565`) and `note`
(`thorim.leverpulled`, `thorim.p2start`, `thorim.sifjoined`). Windows 12 and 13 (six pulls) re-read for the corridor.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795427707 | wipe 5:55, **hard mode** (phase 2 3:18.2, no 62565 cast) | phase 2: Thorim melee on a non-tank 22, on a tank 3, Blizzard 2 (the holy paladin twice), Chain Lightning 2, Lightning Charge 2, Frostbolt Volley 1 (a tank) |
| uld2 | 1795427695 | kill 6:30, normal (62565 at 3:16.6, phase 2 3:56.3) | Iron Ring Guard: Whirling Trip 1 (ranged, 1:15.2), Impale 1 (ranged, 1:22.3) |
| uld3 | 1795427705 | kill 6:06, normal (62565 at 3:18.2, phase 2 3:42.6) | Iron Ring Guard melee 1 (ranged, 1:31.2) |

**Step timeline and segments** (from the lever; budget lever → 62565 163.7 s; uld1's deadline 62507 + 150 s = 3:19.3):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs 62565 |
|---|---|---|---|---|---|---|---|---|---|---|
| uld1 | 4.5 | 12.2 | 46.0 | 3.2 | 24.3 | 7.7 | 55.8 | 15.2 | 164.4 | made by 1.1 |
| uld2 | 6.3 | 14.4 | 48.0 | 13.5 | 40.3 | 6.5 | 62.2 | 18.6 | 203.5 | +39.7 |
| uld3 | 6.4 | 14.5 | 46.2 | 12.3 | 30.4 | 7.3 | 57.0 | 20.2 | 188.1 | +24.4 |

**Round 7 verdict: the mechanic stopped, no time came back.** Trail orders sent to a DPS bot holding a live gauntlet target
88 / 57 / 91 a pull (window 13) → 8 / 5 / 4; DPS bot-seconds moving without damage behind the tether and the reach back 185 / 144 /
116 → 42 / 27 / 55. But the Honor Guard + Acolyte + Giant segment stayed at 56-62 s (target ~45), DPS walking up the ramp with no
target grew 19 / 12 / 15 → 72 / 58 / 69 bot-seconds, and the corridor trash got longer, 39-44 s → 46-48 s (window 12: 33-34.5 s),
at 22-25k squad dps against 31-33k in window 12. Lever to phase 2 made the budget in one pull (uld1, by ~1 s), as asked.

**Why uld2 and uld3 missed Sif's clock** (against uld1): uld2 +39.1 s = Colossus +16.0, to Colossus +10.3, adds and Giant +6.4,
balcony +3.4, the rest +3.0; uld3 +23.7 s = to Colossus +9.1, Colossus +6.1, balcony +5.0, the rest +3.5.
- The Colossus is dead DPS from the corridor: 42.8k with all nine DPS (uld1), 33.6k with eight (uld3, a warlock dead), 25.1k with
  seven (uld2, the balance druid and a warlock dead); per-bot output and movement on him are otherwise alike.
- To the Colossus: the squad stood 12-13.5 s with no target while the leader waited at his 30 yd stop (round 7's "pinned at the
  last waypoint", round 7 question 3). Balcony 15-20 s (question 1).

**Why Thorim's melee reached 22 non-tanks in uld1:** every one died after both tanks were down (5:28.8, P2 +130.6 s); with a tank
up he spent 2.0 s on a non-tank all phase. The first tank death (blood DK Uldxam, +82.4 s) came with healer mana at 46.6%, not
the mana wall (window 12: 5-33% at +107-190 s). Thorim lost 0.42%/s, the same as window 12's hard-mode pulls (0.41-0.45). What
differed: the holy paladin Uldxab died at +80.6 s and +119.4 s, 1.8 s and 0.4 s before a tank death, to Blizzard on top of a
Volley (11.7k at full health, then two 5.6-5.9k ticks); healers took 30k of Blizzard in uld1 against 0 in all three window 12
hard-mode pulls. At +80.6 s her escape (`ThorimCampBlizzardEscape`, `UldEncounter_Thorim.cpp:2710` at c350347ff) walked from a
zone dropped 6.5 yd from her, slowed by the Volley, past the next zone's edge (8.7 yd): it tests the end point clear by 11 yd,
not the walk. Chain Lightning one-shot two melee stacked 0.4 yd apart at +72 s (28.3k, 37.7k). The DK tank cast Death Strike 5
times in the 82 s before his first death against 17 Icy Touches spending the Frost rune (class rotation, shared, not touched).
**Classification:** the hard-mode race round 6 described, on one hard-mode pull. Not picked. Candidate if a second hard-mode
pull shows a healer Blizzard death: score the escape walk with `ThorimWalkUnderBlizzard`.

**Stop rules:** not polished (two normal-mode kills). Not stuck: rounds 3-9 picked seven different causes.

**Failure ranking:** the uld1 phase 2 wipe 32 (the race, above); corridor Iron Ring Guards 3 (and the DPS they took from the rest
of the gauntlet); no other phase 1 death.

**Failure picked: the bot-led corridor fights both trash packs at once** (all nine 25-man pulls of windows 12-14).

- Pack 2 (Acolyte (2227.5, −345.4), guards (2217.7, −337.4) and (2235.3, −338.3)) started moving 6-16 s after pack 1, with both of
  pack 1's guards up, every pull. Three paths opened it, whichever came first:
  - **The picker** (first in four pulls: w13 uld1, uld3, w14 uld2, uld3). `GetThorimDpsTarget`'s gauntlet tiers
    (`UldEncounter_Thorim.cpp:1200-1206` at c350347ff) take any Acolyte in the 50 yd sweep, idle or not; a DPS took pack 2's Acolyte
    from 41-49 yd within 1 s of pack 1's Acolyte dying (w14 uld2 0:57.77 Uldyax at 48 yd, pack 2 moved 1:00.3).
  - **The leader** (first in four: w12 ×3, w14 uld1). `ThorimGauntletLeadStep` (`:1508` at c350347ff) steps on whenever the squad is
    within 30 yd, fight or not: all 63 lead moves between the first corridor engage and the last guard's death came with engaged
    trash up, 52 of them with the leader's own target engaged. The right lane's fifth waypoint (2212.1, −318.2) is 20.0 yd from pack
    2's west guard: w14 uld1's pack 2 moved at 0:55.3, the leader 20.4 yd away, before any bot targeted it.
  - **A Disengage** (w13 uld2). Hunter Uldyau, his target pack 1's dying Acolyte, cast Disengage at 1:03.96 and stood 22.3 yd
    from pack 2's east guard when pack 2 turned on him at 1:04.82, with no bot targeting pack 2 and the leader 33-40 yd off.
    Neither half of the fix below holds it.
- Effect: the tank-leader walks south onto pack 2 and pack 1's guards stay on ranged and pets. Iron Ring Guard seconds on non-tank
  players 22 / 88 / 51 (w14; w12-13 28-71); w14 uld3: pack 1's guards sat on a voidwalker and a hunter 0:58-1:30 while the tank held
  pack 2, then killed the warlock; uld2: one pack 1 guard on the warlock Uldyav for 30 s (0:52.8-1:22.3) until Impale killed him,
  pack 2's guards on the druid Uldyas until Whirling Trip did. Window 13 uld1's three Impale deaths were the same four-guard window.
  Round 7 likely made it worse: DPS no longer trail the leader mid-fight, so the fight no longer moves with the tank (corridor 39-44
  → 46-48 s, guard seconds on ranged 20-32 → 20-58).
- Core: `boss_thorim_gauntlet_npcs` is a plain `ScriptedAI`, out of combat until aggro or damage; `JustEngagedWith`
  `CallForHelp(25)`, and the packs stand ~40 yd apart, so only bots join them.

**Classification: bug.** The corridor squad and its leader are meant to clear the corridor pack by pack, like round 7's tether is
meant to move the squad between fights; neither a picker handing out the next pack nor a tank walking off the guards he holds is
part of the strategy.

**Fix** (`UldEncounter_Thorim.cpp`, Thorim only, no size, mode or player branch):
- `DropIdleGauntletMobsWhileFighting` (`:1182`, called in `GetThorimDpsTarget` `:1235`): while any corridor mob (`IsThorimGauntletMob`,
  `:1167`: Iron Ring and Honor Guards, gauntlet Acolyte 33110, Colossus, Giant) in the bot's 50 yd sweep is in combat, the idle ones
  are dropped from the gauntlet picks. With nothing engaged the picker opens the next pack as before, so the walk-in, the Colossus and
  the Giant open unchanged. The arena entries and the start pack are not filtered.
- `ThorimGauntletLeaderFighting` (`:1423`): the leader's target is an engaged corridor mob within 50 yd (`ThorimGauntletFighting`, round
  7) or a corridor mob attacks him. `ThorimGauntletLeadStep` (`:1581`) and `ThorimGauntletLeadColossus` (`:1607`) hold while it is true;
  the waypoint bookkeeping before it still runs, the Runic Smash lane dodge is a separate row and still moves him, and the Giant walk is
  not held (the Giant spawns Honor Guards until he is pulled). Replayed (lever to Colossus): the own-target half holds 52 of the 61 lead moves made with an engaged corridor mob within 50 yd;
  most of the rest had a guard at 100% (just aggroed) as target or one on him.
- A real player leading changes nothing for the lead (the lead nodes run only for a bot leader); the picker runs the same for every
  corridor bot behind any leader.

**Next window should show** (`pack2.py`, `loose.py`, `replay_hold.py`, `perbot_seg.py`, `budget.py` on the new traces):
- pack 2's first movement after pack 1's last death in every pull, and no bot targeting an idle corridor mob while another is
  engaged in its 50 yd;
- no `thorim gauntlet lead action` move while the leader's target is an engaged corridor mob (52 over nine pulls before);
- Iron Ring Guard seconds on non-tank players from 22-88 toward ~20 a pull, and no Iron Ring Guard death (3);
- all nine corridor DPS alive at the Colossus, so the Colossus in ~24-30 s; the corridor itself no longer than 46-48 s (serial packs
  add a walk between them but lose the loose guards);
- still open: the 12-13.5 s wait at the Colossus stop and the 15-20 s balcony walk (questions 1 and 3), so hard mode only on the
  faster pulls. Round 8's phase 2 measures land in the same window (its table above).
- Watch: a leader holding more than ~15 s on one step while nothing dies (a guard kited out of reach), and pack 2 now opened by DPS
  from 39-50 yd once pack 1 is dead rather than by the tank. A bot's own escape to ~22 yd of pack 2 (Disengage, w13 uld2) still
  opens it early.

**Questions for the user:** none new. Round 7's three (balcony runner, the gauntlet tank waiting at the lever, the gauntlet tank pulling
the Colossus) stand, recommended yes; this window adds 12.3 / 13.5 s at the Colossus stop (uld3 / uld2, 3.2 s in uld1) and balcony
walks of 15.2-20.2 s.

**User answers (2026-11-23) to round 7's questions:** Q1 (balcony runner): no. Starting phase 2 while the gauntlet squad
is still deep in the corridor is a recipe for disaster; the gauntlet clear itself has to get faster. Q2 (the gauntlet
tank waits at the lever while the start pack dies): yes. Q3 (the gauntlet tank pulls the Colossus from his 30 yd stop
once the corridor trash is dead): yes. Round 10 builds Q2 and Q3 and works on the user's direction: optimize how the
gauntlet is cleared.

## Round 10 (window 15: build 523b2f60f with rounds 8 and 9; window 15a: build c350347ff, round 8 only)

**Data:** window 15, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-122603-8`
(uld1), `tr-20261123-122522-7` (uld2), `tr-20261123-122644-9` (uld3); traces
`env/dist/logs/botobs/603_{8,7,9}_thorim_{1795436805,1795436765,1795436846}.ndjson`. Window 15a: `tr-20261123-112654-{1,2,3}`,
traces `603_{1,2,3}_thorim_{1795433300,1795433289,1795433304}`. Read through `raidtest.py report --boss thorim --raid uld --head
523b2f60f --pulls 10` (window 15a's report from the orchestrator), `thorim.py --phase2`, `postmortem.py --bot`/`--probes`, round 7
and 9 scripts (`budget.py`, `seg.py`, `dps.py`, `perbot_seg.py`, `movesrc.py`, `loose.py`, `pack2.py`) and new ones in session
scratchpad `thorim_r10/` (`startpack.py`, `notarget.py`, `tethergap.py`, `leadstop.py`, `smashlatch.py`, `smashcost.py`,
`dodgeundo.py`, `smashhits.py`, `waittank.py`, `holderpos.py`, `colaggro.py`) over `snap`, `move`, `act`, `dmg` (62465), `haz` (62057/62058),
`note` (`thorim.smashside`, `thorim.leverpulled`, `thorim.p2start`, `thorim.p2role`, `thorim.anchortank`) and Sif's `cast` rows.

| Window | Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|---|
| 15 | uld1 | 1795436805 | wipe 5:46, **hard mode** (phase 2 3:09.1, deadline 62507 + 150 s = 3:14.7) | phase 1: Rune Giant Stomp 1 (the gauntlet tank, 2:27.1); phase 2: Thorim melee on a non-tank 17, on a tank 4, Chain Lightning 4 (one cast at 5:06.2 after the tanks fell), Lightning Charge 4, Blizzard 2, Sif Frostbolt 1 |
| 15 | uld2 | 1795436765 | kill 5:54, normal (62565 3:16.6, phase 2 3:33.0) | none |
| 15 | uld3 | 1795436846 | kill 5:37, normal (62565 3:16.0, phase 2 3:20.9) | Runic Colossus Smash 62339 1 (melee, 1:58.1) |
| 15a | uld1 | 1795433300 | kill 6:40, normal (phase 2 3:35.6) | Iron Ring Guard Impale 1, melee 1 (1:06-1:16); Runic Smash 2 (one cast, 1:20.7); Giant Stomp 1, Rune Detonation 1 (3:13-3:17); Chain Lightning 2 (4:02.6) |
| 15a | uld2 | 1795433289 | kill 6:05, normal (phase 2 3:35.9) | Iron Ring Guard melee 1 (1:12.2); Chain Lightning 3 |
| 15a | uld3 | 1795433304 | kill 5:47, normal (phase 2 3:25.8) | Iron Ring Guard Whirling Trip 1 (1:15.1); arena Champion Mortal Strike 1 (2:22.8); Iron Honor Guard Shield Smash 1 (2:27.4) |

**Round 8 verdict (off-tank spot): held in four of six pulls, one gap.** The waiting tank stood at (−3.5, 0) and on the holder
1.2-1.5% (w15 uld1, uld2; w15a uld1; windows 12-14: 40-58%). In w15 uld3 (50.8%) and w15a uld2 (30.0%; w15a uld3 14.7%) the
anchor tank, holding Thorim again after its taunt from the off-tank spot, stopped 2.1-2.3 yd short of the tank spot on the
off-tank side ((−1.9, −0.9) / (−2.2, −0.7) in every snapshot it held), inside the tanks' arrival test (`GetDistance` ≤ 1 yd,
2.5 yd exact), so the waiting tank on its spot stood within 2 yd of it; the other tank's holds sat on (0, 0). Other lines:
trades moved him p50 0 yd; strike to swap p50 0.2-0.4 s; waiting-tank moves 4-9 a pull (no tug-of-war); tank-to-ring chain
hops 0-2; Thorim lost 0.54-0.74 %/s in normal mode (w13: 0.66-0.73). Hard mode (w15 uld1): Blizzard on the waiting tank 45 hits
(160k) against the holder's 21 (75k) (w14 uld1: 18 (36k) / 27 (99k)), the cost of the new spot's 1 yd clearance from the
Blizzard track; first tank death at +103.1 s (w14 +82.4). Candidate next round: the holder stopping short (a bug: round 8
means the holder on the tank spot).

**Round 9 verdict (corridor packs one at a time): held.** Pack 2 first moved 3.5-4.1 s after pack 1's last death in all three
pulls (before: with pack 1's guards up in nine of nine); no lead move while the leader's target was an engaged corridor mob (52
over nine pulls before); Iron Ring Guard seconds on non-tank players 2 / 19 / 6 (w14 22 / 88 / 51); no Iron Ring Guard death (w14:
3). Corridor 43.0 / 47.2 / 36.7 s (w14 46-48).

**Stop rules:** not polished (the one hard-mode phase 2 wiped). Not stuck: rounds 3-10 picked eight different causes.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → 62565 163.2-164.8 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w15 uld1 | 5.3 | 12.6 | 43.0 | 16.0 | 19.5 | 7.5 | 43.2 | 17.4 | 159.2 | made by 5.6 |
| w15 uld2 | 6.4 | 14.2 | 47.2 | 9.7 | 21.2 | 7.3 | 61.8 | 18.7 | 180.0 | +16.4 |
| w15 uld3 | 6.5 | 11.8 | 36.7 | 16.2 | 28.8 | 7.2 | 52.3 | 15.4 | 168.5 | +4.9 |
| w15a uld1 | 6.1 | 12.6 | 44.5 | 3.7 | 31.4 | 7.6 | 62.7 | 18.6 | 181.1 | +17.1 |
| w15a uld2 | 6.8 | 14.6 | 39.0 | 8.3 | 35.2 | 7.5 | 57.3 | 20.1 | 182.0 | +18.8 |
| w15a uld3 | 5.2 | 12.6 | 51.8 | 2.0 | 25.7 | 7.8 | 54.0 | 17.3 | 171.2 | +6.4 |
| fastest on record per segment | 4.5 | 11.8 | 33.0 | 2.0 | 18.5 | 5.3 | 43.2 | 15.2 | 156.2 (w12 uld3) | |

**Where the seconds go** (window 15, against the fastest segments):
1. **Honor Guards, Acolyte and Giant, 43-62 s.** The leader walks past the adds and pulls the Giant at his spawn ("all the way in",
   round 3: the Giant spawns an Honor Guard 20 s after the first one engages, then every 10 s until he is pulled), and holds him
   alone 4.5 / 19.5 / 9.8 s while the squad kills the adds 40-60 yd down the ramp; then the squad walks up, 5-8 s with almost no
   damage, and the Giant dies 22-25 s after it arrives. Ranged had no target 19-32% of the segment; 10-14 tether orders a pull sent a
   DPS between targets toward the leader at the Giant while an engaged add was within 50 yd, most when the next pick was out of
   sight up the ramp (`Attack()` needs line of sight, so the tether is what brings them in). Where to fight the Giant is a tactic:
   question below.
2. **The wait at the Colossus stop, 3.7 / 4.6 / 8.4 s** (w14 −0.3-10.0, w15a 1.0-5.8): the leader stands 30 yd out until a follower
   drifts inside the 50 yd pick range. User's Q3, built.
3. **The lever, 5.3-6.5 s after the sixth start-pack death:** the gauntlet tank has soldiers or the Captain on him for
   19-54 mob-seconds of the start pack (`startpack.py`, w15a uld1/uld3) and walks ~35 yd to the lever after it. User's Q2,
   built.
4. **Corridor trash, 36.7-47.2 s at 22-29k** against 37-54k on the Colossus: DPS walk 19-69% of it, 34-151 bot-seconds of it Runic
   Smash dodges; pack 2 starts 3.5-4.1 s after pack 1 dies (round 9's serial cost, accepted). The dodge itself is needed: 93 smash
   hits landed on the corridor squad in these six pulls (1-25 a pull), 2 deaths in w15a uld1, each costing the rest of the gauntlet
   DPS (two dead ranged made a Colossus 40 s against 24 s in window 14).
5. **Balcony walk, 15.4-18.7 s:** walking pace for ~150 yd; the user ruled out the runner.

**Bug picked with the two answers: arena scans switch the Runic Smash dodge off.** `GetThorimRunicColossus`
(`UldEncounter_Thorim.cpp:1011` at 523b2f60f) dropped its cached guid on every 500 ms rescan and scanned from whichever bot asked,
and every bot runs `TickRunicSmash` through `ThorimRunicSmashTrigger::IsActive` (the squad check comes after
`ThorimRunicSmashImminent`). Arena bots ask from 158-175 yd, past the 150 yd search: a miss reads "no Colossus" and clears
`runicSmashSide` and `runicSmashSeenMs`. Between the lever and the Colossus' engage, arena bots cleared the latch 13 / 16 / 22 times
(w15 uld1/2/3; `smashlatch.py`), leaving it off 31.6 / 17.4 / 29.6 s of 66 / 64 / 57 s. While it is off the dodge trigger is quiet and
`ThorimPreferredGauntletLane` gives no safe lane. **81 of the 93 corridor smash hits landed in a cast during which the latch had
dropped** (`smashcost.py`, six pulls). The boss doc's own rule is "armed 10 s from the last scan that saw a cast". Churn from it is
small (13 of 341 dodges undone within 4 s, one leader lane flip), so this is a damage and lives fix more than seconds.

**Classification:** Q2 and Q3 are the user's answers; the latch is a bug (round 6 and 7 saw it, unfixed while it cost no death).

**Fix** (Thorim files only, no size, mode or player branch):
- **Lever wait (Q2).** `ThorimLeverWaiting` (`UldEncounter_Thorim.cpp`): the bot gauntlet leader, Thorim in combat on his balcony
  (`ThorimSplitActive`), lever not yet pulled and still locked (`GO_FLAG_NOT_SELECTABLE`), the leader not past the portcullis, and no
  start-pack mob attacking him (`ThorimStartPackOn`: the main tank has the pack). `ThorimGauntletLeverTrigger` fires on it until he is
  at interact distance; the action walks him to touching distance and uses the lever the moment it unlocks. Rule `thorim lever wait`
  (`UldDefinition_Thorim.cpp`): `OwnMovement` keeping Attack and AvoidAoe with only the lever action as mover, and a `Block` on tank
  assist, taunts and the DPS pickers, so he neither walks back to the pack nor taunts soldiers to the gate. A start-pack mob on him
  drops the wait and he tanks it as before. Followers at the gate: `ThorimFightingStartPack` keeps a non-healer whose target is a live
  start-pack mob within 50 yd on the pack (trigger and action of the gate walk); healers still gather on the leader, ~30 yd from the
  pack. The same holds for a real player waiting at the gate: his non-healers finish the pack first.
- **Colossus pull (Q3).** `ThorimGauntletLeadColossus`: within 30 yd of an out-of-combat Colossus and with no Iron Ring Guard or
  corridor Acolyte (33110) alive within 50 yd (`ThorimCorridorTrashNear`), it keeps the Colossus as the lead target; the lead action
  then walks to his own position at combat priority until he is in combat, and `ThorimGauntletColossusPull` fires
  `ThorimDpsPriorityTrigger` for the leading tank so `GetThorimDpsTarget` hands him the Colossus and he attacks it (proximity aggro
  is unproven: in seven pulls checked nobody came within 32 yd exact of the idle Colossus; `colaggro.py`). His `JustEngagedWith`
  interrupts the smash cast and cancels the next. Beyond 30 yd the walk to the stop is unchanged.
- **Latch (bug).** `GetThorimRunicColossus` keeps a live cached Colossus and returns it to every bot; only a bot within 150 yd of his
  spawn (2227.5, −396.18) scans, so an arena miss no longer clears anything and arena bots read his real casts. The barrier bail
  (`ThorimBarrierBailColossus`, `ThorimTickBarrierBail`) now checks the gauntlet squad, since arena melee would otherwise see a
  shielded Colossus (harmless, but noise in `thorim.barrierbail`).

**Estimated gain** on window 15: Q2 ~5-6 s, Q3 2.7-7.4 s (the stop wait less ~1 s to aggro): uld3 made by ~8 s, uld2 still ~7 s
late, uld1 ~13 s early. The latch fix saves hits and lives, not measured seconds. The ramp (item 1) decides the slow pulls.

**Next window should show:**
- Q2: `thorim gauntlet lever action` moves within ~1-6 s of the pull; the leader at interact distance before the sixth start-pack
  death; `thorim.leverpulled` within ~1 s of the sixth death (62507 − 20 s; was 4.5-7.7 s); no Growl or tank assist from him while he
  waits; gauntlet non-healers on the pack until it dies (no gate-walk move while their target is a start-pack mob). Watch the main
  tank's health with all six on him and the Behemoth's Acid Breath on the gate group; a start-pack death would be new.
- Q3: a lead move at the Colossus' own position and the leader's `thorim.dpstarget` on him within ~1 s of the leader reaching
  his stop with the corridor clear, the Colossus engaged within ~2-3 s of the arrival (`leadstop.py`: wait 3.7-10 s before); "to
  Colossus" 2-12 s (was 9.7-16.2). Watch a 62465 hit on the leader during the walk-in.
- Latch: `thorim.smashside` never back to 0 between the first seen cast and the Colossus' engage (cleared 13-22 times a pull before),
  no arena bot setting it to 0; corridor smash hits well under 10 a pull (1-25), no Runic Smash death.
- Lever to phase 2 ~150-170 s; hard mode in two of three if the ramp segment stays near 43-52 s.

**Questions for the user** (tactics, not built):
1. **Fight the Rune Giant where the squad kills his adds.** Today the gauntlet tank pulls the Giant at the top of the ramp and holds
   him alone 4.5-19.5 s while the squad kills two Honor Guards and an Acolyte 40-60 yd lower, then the squad walks up 5-8 s with
   almost no damage; the gauntlet healers trail the tank up and leave the add fight 15-30 yd behind. Should the tank, once the Giant is
   pulled, walk him back down to ~15 yd from the add fight, so adds and Giant die in one place? Saves ~5-8 s a pull and keeps the
   healers on everyone; costs the Giant's Stomp (around him) and Rune Detonation (a random player) landing among the squad up to ~20 s
   earlier. Recommended: yes.

**Review (round 10).** The latch cause holds: `smashlatch.py` and `smashcost.py` rerun on the six pulls give the same clears
(arena bots 158-175 yd out, 13 / 16 / 22 a pull) and 81 of 93 hits. At the Colossus stop no Iron Honor Guard is within 50 yd
(nearest 73-77 yd), so the pull's picker hands the leader the Colossus, not a guard behind the shut doors (scratchpad
`thorim_r10_review/nearstop.py`). Q2 and Q3 are the user's answers, the latch a bug; no size, mode or player branch; Thorim files
only. Fixed:
- The start-pack exemption covered only the gate walk: while the leader walks from the pack to the gate, non-healers more than
  25 yd behind still took the tether toward him. `ThorimTrailsGauntletLeader` now skips a `ThorimFightingStartPack` bot too.
- `thorim lever wait` let a bear's Feral Charge and a Warbringer Charge through (`Family::Charge` is no mover), taking a waiting
  leader back into the pack whenever his target came within 25 yd; the rule now holds charges.

**User answer (2026-11-23) to round 10's question:** yes. Once the Rune Giant is pulled, the gauntlet tank walks him back down to
about 15 yd from the Honor Guard/Acolyte add fight, so the squad and healers fight both together.

## Round 11 (window 16: build 2d7853f0e with round 10)

**Data:** window 16, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-133438-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795440972,1795440974,1795440980}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head 2d7853f0e --pulls 10` (its `thorim.py` phase 2 lines), `postmortem.py --death`/
`--probes`, round 7 and 10 scripts (`seg.py`, `budget.py`, `dps.py`, `lead.py`, `leadstop.py`, `smashlatch.py`, `smashcost.py`,
`smashhits.py`, `startpack.py`, `holderpos.py`) and new ones in session scratchpad `thorim_r11/` (`r10checks.py`, `ramp.py`,
`addfight.py`, `gianttrack.py`, `stood.py`, `rampidle.py`, `shortstop.py`, `tankacts.py`, `rawpos.py`) over `snap`, `move`, `act`,
`aura` (32182), `dmg` (62465) and `note` rows. For the Giant hold: windows 13-16's twelve pulls plus window 15a's three for the add
fight, window 11 uld3 (`603_6_thorim_1795372131`, the one pull whose Giant came down the ramp) and all 37 Thorim traces for stood
positions.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795440972 | kill 5:51, normal (62565 3:22.3, phase 2 3:34.9) | none |
| uld2 | 1795440974 | kill 5:45, normal (62565 3:24.6, phase 2 3:26.5) | none |
| uld3 | 1795440980 | kill 5:43, normal (62565 3:19.4, phase 2 3:24.2) | phase 2 Chain Lightning 1 (melee at 5:06.5, 31k, his Fire Elemental 2.2 yd off) |

**Round 10 verdict:**
- **Lever wait (Q2): held.** The leader stood 2.7 yd from the lever by 0:05 in all three; `thorim.leverpulled` 0.11 / 0.18 / 0.08 s
  after the sixth start-pack death (was 4.5-7.7 s), so lever → 62565 is 169.8-169.9 s (was 163.2-164.8). No taunt, tank assist,
  charge or picker from him while waiting; no gate-walk move by a non-healer with a start-pack target; main tank lowest 79 / 97 / 98%;
  no start-pack death.
- **Colossus pull (Q3): held as built, no seconds back.** Engaged 1.8 / 0.5 / 0.5 s after the leader reached his stop (was 3.7-10 s);
  "to Colossus" 9.5 / 9.3 / 7.3 s (w15 9.7-16.2); no 62465 hit on him during the walk-in. But the squad, held on the last lane
  waypoints 55-65 yd out until the engage, now walks in after it: squad damage on him stayed under 10k/s for 6-9 s and the Colossus
  took 35.7 / 31.4 / 32.6 s (w15 19.5-28.8). To-Colossus plus Colossus 40-45 s (w15 31-45). Question 1.
- **Smash latch: held.** `thorim.smashside` never cleared between the first seen cast and the engage (13-22 arena clears a pull
  before); all 25 corridor smash hits (11 / 4 / 10) landed with the latch held (w15: 81 of 93 with it dropped, 15.5 a pull); no Runic
  Smash death. Under 10 a pull in one of three.
- **Lever to phase 2 150-170 s: missed.** 182.6 / 171.8 / 174.8 s, 12.7 / 1.9 / 4.9 s after 62565: normal mode in all three.

**Round 8 gap (the anchor tank short of the tank spot): still there, now root-caused.** uld2's anchor tank (warrior) held him from
(−2.7, −0.5) for 33 of its 212 holding snapshots (4:06.5-4:14.5), the waiting tank on the holder 8.1%; uld1 and uld3 sat on (0, 0).
The tanks' arrival test `GetDistance(spot) ≤ 1` nets the bot's combat reach, 1.5 × its model scale, and Heroism 32182 / Bloodlust 2825
carry +30% `SPELL_AURA_MOD_SCALE`, so under lust it passes to 2.95 yd exact. The tank had stepped 0.9 yd in from the off-tank spot
(`reach melee`), took him at 4:06.5 standing 2.78 yd off the tank spot, and logged no positioning row (rotation only) until Heroism
ended at 4:15.2; at its next pickup (4:34.2, no lust) it walked to (0, 0) in 0.7 s. Window 15's (−1.9, −0.9) and (−2.2, −0.7) holds,
2.1-2.3 yd exact, pass even without lust (2.5 yd).

**Gauntlet timeline** (seconds per segment from the lever; budget lever → 62565 169.8-169.9 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w16 uld1 | 0.1 | 14.6 | 46.8 | 9.5 | 35.7 | 3.8 | 53.5 | 18.7 | 182.6 | +12.7 |
| w16 uld2 | 0.2 | 15.2 | 34.5 | 9.3 | 31.4 | 5.3 | 59.3 | 16.8 | 171.8 | +1.9 |
| w16 uld3 | 0.1 | 14.8 | 41.0 | 7.3 | 32.6 | 8.5 | 54.3 | 16.5 | 174.8 | +4.9 |
| fastest before | 4.5 | 11.8 | 33.0 | 2.0 | 18.5 | 5.3 | 43.2 | 15.2 | 156.2 | |

Against the fastest segments the Colossus loses 13-17 s (the walk-in above, then Runic Barrier), the adds and Giant 10-16 s, the
corridor 1.5-14 s. On the ramp the leader pulls the foot Honor Guard, walks up past the second one and the Acolyte (both take him)
and pulls the Giant 11.5-12 s after the first guard engages; the squad kills the foot guard and the Acolyte at the ramp foot, then
walks ~65 yd up to the second guard and the Giant: DPS spent 84-101 bot-seconds a pull without a target between the first guard's
engage and the Giant's death (w15 85-96), the Giant stood 40-62 yd (p50) from the hold spot below, and died 18.6-20.1 s after the last
add.

**Stop rules:** not polished (no hard mode). Not stuck: rounds 3-11 picked nine different causes.

**Failure ranking:** deaths, phase 2 Chain Lightning 1 (a melee in a pile with a guardian; normal mode, not picked). On the clock:
the Colossus walk-in 6-9 s (question 1), the ramp walk (the user's answer, built), the corridor trash (spread 34.5-46.8 s).

**Change** (Thorim files only, no size, mode or player branch):
1. **Rune Giant hold (the user's answer).** `ThorimGauntletGiantHeld` (`UldEncounter_Thorim.cpp`): the bot gauntlet leader, past the
   portcullis and within 150 yd of the Giant's spawn, while the Giant is in combat on him. `ThorimGauntletGiantHold` adds the walk:
   farther than `ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE` (3 yd, 2D exact) from `ULDUAR_THORIM_RUNE_GIANT_HOLD_SPOT`
   **(2187.79, −432.78, 426.39)**, the lead trigger fires and the lead action walks him there at combat priority. While he holds the
   Giant, `GetThorimDpsTarget` hands him the Giant and the tank branch of `ThorimDpsPriorityTrigger` fires until he targets him; rule
   `thorim giant hold`: `OwnMovement` keeping Attack and AvoidAoe with the lead action as the only mover, and a `Block` on tank assist,
   charges and the DPS pickers, so `tank face`, `reach melee` or a Feral Charge cannot walk the Giant into the add fight. Taunts stay
   (an add taunted off a healer comes to him). With a real player leading nothing changes: the lead nodes run only for a bot leader.
   - The spot: the median position of the Honor Guards and Acolytes fought off the leader over fifteen 25-man pulls is
     (2202.6, −430.7, 418.8); the spot is 15.0 yd (2D) up the ramp from it. The Giant stood on it in window 11 uld3 (2:21.2) and
     players within 0.6 yd ((2188.02, −433.31, 426.31) w11 uld3, (2187.7, −431.8, 426.34) w13 uld2).
   - Stomp (62413: 10 yd around the Giant, a ~3 yd knockback every 8 s) pushes the tank down-ramp; the 3 yd tolerance walks him back,
     so the Giant should settle 1-8 yd up-ramp of the spot, 15-22 yd from the adds.
2. **Balcony walk from the ramp (needed by 1).** The Giant now dies at z ~426 with the squad at z 412-426, below the floor line, where
   `ThorimBalconyOpen` refused every bot (window 11 uld3: 8 of 11 walked back down the corridor). `ThorimOnBalconySide`: above the
   floor line, or inside the ramp box `ULDUAR_THORIM_RAMP_BOX_*` (x 2150-2235, y −445..−385); below the line the walk also needs the
   second Colossus doors (GO 194558, (2135.08, −417.905, 440.0)) open, which the Giant's death does and Thorim's reset undoes, not the
   Giant scan, whose cached miss reads "Giant dead". `ThorimBalconyWalk` (the `thorim balcony guard` gate) takes the same side test.
3. **Holder arrival (round 8's gap, bug).** `ThorimTankSpotNeedsMove`: the tank Thorim is hitting counts as arrived only within
   `ULDUAR_THORIM_PHASE2_HOLDER_TOLERANCE` (1 yd, 2D exact); the waiting tank keeps the 1 yd net test, which leaves room for its reach
   step. The holder needs no such room: Thorim chases his victim.

**New coordinate to navprobe before the merge:** `ULDUAR_THORIM_RUNE_GIANT_HOLD_SPOT` (2187.79, −432.78, 426.39): on the mesh at that
z; a path down from the Giant's spawn (2134.57, −440.32, 438.33); a path up to `ULDUAR_THORIM_BALCONY_1` (2141.0, −408.0, 438.247)
with the second doors open. The ramp box is a region test, not a walked point.

**Estimated gain:** the walk up the ramp (most of the 84-101 idle DPS bot-seconds, ~5-8 s) against a balcony walk starting ~30 yd
farther down (~4-5 s): about 1-4 s a pull. The hold's case is one place to fight and heal, not the clock.

**Next window should show:**
- Hold: a `thorim gauntlet lead action` move to (2187.79, −432.78) within ~1 s of the Giant's first hit on the leader; the Giant's
  `snap` track coming down the ramp and his distance to the spot p50 under ~8 yd (40-62 now); the leader's `thorim.dpstarget` the
  Giant while he holds; no `tank face`, `reach melee` or charge move from him then; DPS bot-seconds without a target from the first
  Honor Guard's engage to the Giant's death well under 84-101; the Honor Guards + Acolyte + Giant segment under 53.5-59.3 s.
- Balcony: `thorim balcony advance action` moves from corridor bots below z 429.6 within ~1 s of the Giant's death; nobody walking
  north of y −385 after it; the first `BALCONY_5` latch 18-22 s after his death (15.4-20.2 now).
- Holder: the anchor tank's holds on (0, 0) in ~98%+ and the waiting tank on the holder under ~2% in every pull, Heroism or not;
  holder positioning moves no more than ~5 above the waiting tank's (a tug-of-war shows as dozens).
- Watch: Stomp and Rune Detonation hits and deaths among the squad and healers at the hold (none before); a Giant that turns on a
  squad member instead of the leader (no hold then, he walks into the adds).
- Unexplained, not picked: uld2's ring had two slots within 8 yd in 94.1% of settled snapshots (uld1 31.2%, uld3 64.5%; window 15
  3.9-38.3%) with its slot bearings 90° apart and no Chain Lightning death; reread if ring Chain Lightning deaths come back.

**Questions for the user** (tactics, not built):
1. **The squad walks to the Colossus with the leader.** Since round 10 he pulls the Colossus from his 30 yd stop at once, but the
   squad still waits on the last lane waypoints (y −318/−329), 55-65 yd out, until the engage ends the smash: squad damage stays
   under 10k/s for 6-9 s after the pull and the Colossus took 31-36 s against 19-29 before. Extend each lane by one index-matched
   waypoint near y −360 (left x ~2242, right x ~2212, ~39 yd from him, picked from trace positions and navprobed) so the Runic Smash
   dodge holds the squad there when the leader goes on? Saves ~6-9 s a pull. Recommended: yes.

**Review (round 11).** The holder cause holds: in uld2 Heroism 32182 sat on both tanks 3:35.2-4:15.2, Uldyaa took Thorim at 4:06.5
from (−2.7, −0.5), 2.75 yd exact, with no positioning move until the swap at 4:14.5, Uldyab 0.9 yd from it on the off-tank spot.
32182 carries aura 61 (`SPELL_AURA_MOD_SCALE`, +30%) and `Player::SetObjectScale` sets combat reach to 1.5 × scale, so `GetDistance`
≤ 1 passed to 2.95 yd. Giant hold: window 11 uld3's Giant walked the ramp at ~7.3 yd/s and stood on the hold spot at 2:21.2; GO
194558 is `DATA_THORIM_SECOND_DOORS`, opened only by the Giant's `JustDied` and closed by Thorim's `CloseDoors` on reset. The hold
is the user's answer, the holder a bug; no size, mode or player branch (a real gauntlet leader keeps the job); Thorim files only.
`pb-check` passes. Fixed:
- `ThorimBalconyWaypointReached` also counts a waypoint once the bot's y passes it, a measure of progress only on the balcony: a
  ramp-box bot at y > −408 read as past `BALCONY_1` (> −396: `BALCONY_2`) and was aimed at a balcony waypoint from the floor below.
  Waypoints now count only above the floor line. In window 11 uld3 every box bot stood at y < −428 when the Giant died.
- `ThorimBalconyGuardMultiplier` still zeroed phase 2's reach only above the floor line while the guard rule now covers the ramp box;
  it takes `ThorimOnBalconySide` too, so a phase 2 straggler on the ramp is not reach-walked back through the corridor.
- The findings doc said the doors stand in for the Giant scan below the line; the walk needs both.

Left: the hold spot is not navprobed (no Docker in the review), though the Giant and players stood on it and walked the ramp to it.
The leader walks the Giant ~54 yd down with his back to him (~7 s, no dodge, parry or block from behind): watch the Giant's melee on
him during the walk.

## Round 12 (window 18: build c01caf9cc with round 11)

**Data:** window 18, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-153900-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795448420,1795448430,1795448432}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head c01caf9cc --pulls 10` (its `thorim.py` phase 2 lines), `postmortem.py --death`, round 7,
10 and 11 scripts (`seg.py`, `budget.py`, `leadstop.py`, `r10checks.py`, `holderpos.py`, `gianttrack.py`, `ramp.py`, `rampidle.py`) and new
ones in session scratchpad `thorim_r12/` (`holder.py`, `corridor.py`, `tgtdps.py`, `idle.py`, `nodmg.py`, `balcony.py`, `walkback.py`,
`giantdmg.py`, `holdmoves.py`, `colpos.py`, `ev.py`, `botrow.py`, `snapsq.py`, `auras.py`) over `snap`, `move`, `act`, `aura`, `dmg`, `cast`
and `note` rows. Window 16's three pulls (`603_{1,2,3}_thorim_{1795440972,1795440974,1795440980}`) re-read as the baseline.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795448420 | kill 5:55, normal (62565 3:20.7, phase 2 3:37.8) | phase 2: Dark Rune Champion Mortal Strike + melee on an arena ranged walking to its spot, P2 +3.9 s |
| uld2 | 1795448430 | kill 5:59, normal (62565 3:16.5, phase 2 3:30.9) | phase 2: Thorim's first melee (29.2k) on a warlock 10.5 yd from his landing, P2 +1.1 s |
| uld3 | 1795448432 | kill 5:46, normal (62565 3:20.7, phase 2 3:29.2) | phase 1 at the Giant hold: Rune Detonation 10.6k + Stomp 8.8k + Iron Honor Guard Cleave 8.9k on a rogue in 0.34 s (2:42.7) |

**Round 11 verdict:**
- **Giant hold: positions held, no time came back.** The Giant stood p50 4 / 3 / 5 yd from the spot (w16: 47 / 62 / 40); the leader's only
  accepted move from the Giant's engage to his death was the hold walk (no `tank face`, `reach melee`, charge or taunt). But the hold walk
  was refused ("wait") for **2.7 / 3.0 / 2.8 s** after the Giant engaged (check: within ~1 s), and the Honor Guards + Acolyte + Giant segment
  was 59.7 / 55.5 / 53.0 s against 53.5 / 59.3 / 54.3 (check: shorter). DPS bot-seconds dealing no damage over the last 2 s in that
  segment 60 / 40 / 52 (w16 71 / 77 / 64); the snapshot-target count used before reads 112 / 85 / 89 (w16 85 / 101 / 84), but casters cast
  with an empty snapshot target, so it overcounts ranged. The Giant took 8-13% while the adds lived and died 20-23 s after the last add
  (w16 18.6-20.1): the picker kills adds first, so the hold only moves where the serial kill happens.
- **Balcony walk from the ramp: held.** First `thorim balcony advance action` move +0.1-0.5 s after the Giant's death (median +0.5-0.8);
  nobody on the floor north of y −385 afterwards; first `BALCONY_5` +20.3 / +18.7 / +17.1 s (predicted 18-22). Giant death to phase 2
  22.8 / 21.9 / 20.5 s (w16 18.7 / 16.8 / 16.5): the hold's ~4 s cost, as estimated.
- **Holder arrival: held.** The tank Thorim hits stood on (0, 0) in 94.0-97.4% of holding snapshots, the rest the 3.5 yd trade walk from
  the off-tank spot along y +0.0 (no short hold like w16's (−2.7, −0.5)); under Heroism 94.0 / 96.8 / 96.2%, without 96.7 / 96.4 / 97.4%.
  Waiting tank on the holder 1.9 / 1.5 / 1.2% (w16 uld2 8.1%); waiting-tank positioning moves 7 / 6 / 5.
- **Stomp and Rune Detonation on the squad** (leader excluded): Stomp 11 / 13 / 14 hits (w16 15 / 22 / 9), Rune Detonation 26 / 4 / 14
  (w16 21 / 19 / 13); one death (uld3, above). The Giant turned on a squad melee once (uld2 2:25.2-2:25.4) and came straight back.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → 62565 168.5 / 169.5 / 170.0 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w18 uld1 | 1.6 | 13.0 | 39.0 | 12.1 | 32.7 | 6.3 | 59.7 | 22.8 | 185.6 | +17.1 |
| w18 uld2 | 0.5 | 15.0 | 49.2 | 7.2 | 30.0 | 5.1 | 55.5 | 21.9 | 183.9 | +14.4 |
| w18 uld3 | 0.05 | 14.7 | 48.7 | 13.0 | 21.3 | 7.5 | 53.0 | 20.5 | 178.6 | +8.5 |
| w16 uld1 / 2 / 3 | 0.1-0.2 | 14.6-15.2 | 46.8 / 34.5 / 41.0 | 9.5 / 9.3 / 7.3 | 35.7 / 31.4 / 32.6 | 3.8-8.5 | 53.5 / 59.3 / 54.3 | 18.7 / 16.8 / 16.5 | 182.6 / 171.8 / 174.8 | +12.7 / +1.9 / +4.9 |

uld1's lever came 1.6 s after the pack: a start-pack mob was on the leader until 0:28.8, which drops the wait as designed. uld2's corridor
lost ~6 s between the packs (pack 2 engaged 11.3 s after pack 1, not 4.5): a Runic Smash flip took the leader from the left lane back to
the right while the squad stood. uld3's pack 2 took 28.8 s: a mage's Frost Nova (1:10.98) rooted its guards in the smash lane, the leader
walked back to them and the melee stayed in the safe lane 14-19 yd away until the smash flipped at 1:26.2 (`reach melee` against
`thorim runic smash action` 9.4 flips a minute, 2.6 before). Both one-pull cases, not picked.

**Stop rules:** not polished (three normal-mode kills, 1 death each). Not stuck: rounds 3-12 picked ten different causes.

**Failure ranking:** deaths are one a pull from three different mechanics; the failure is Sif's clock, missed by 8.5-17.1 s. On the clock,
against window 16: the adds and Giant unchanged, the balcony +4 s; the hold walk's lock and the overshoot it causes ~5 s in all three pulls
(below); the Colossus stop 5.2 s in uld3 (below); the Colossus walk-in (the pending lane waypoint question, not built).

**Bug 1 (all three pulls): the hold walk waits out the leader's own walk to the Giant.**
- Trace: the leader re-issues the walk to the Giant's spawn (2134.57, −440.32, 438.33) at combat priority every ~5 s on the way up. The Giant
  engaged at 2:27.07 / 2:24.40 / 2:26.77 with the leader at x ~2154-2156, but every hold move until 2:29.81 / 2:27.43 / 2:29.55 came back
  `wait` (`hms` counting down from the Giant walk's booking), so he ran on to x 2134.7-2140 and only then turned: ~15-20 yd up and back,
  ~4.5-5 s, with the Honor Guards on him (Hamstring, a 3 s Shield Smash stun and a Stomp knockback on the way down in uld1). He reached the
  spot 15.1 / 13.6 / 12.2 s after the engage; the squad, its foot adds dead, stood without damage for 2-6 s and walked up to meet the guard he carried.
- Code: `ThorimGauntletLeadAction::Execute` (`UldActions_Thorim.cpp:291-297` at c01caf9cc) walks to the Giant with `MoveTo(…,
  MOVEMENT_COMBAT)`, booking `last movement` for the walk's length (up to `MaxWaitForMove`, 5 s); the hold walk is also `MOVEMENT_COMBAT`, and
  `MovementAction::IsWaitingForLastMove` refuses anything not strictly above the booking (pitfalls, "A single mover is refused its own
  re-target").
- **Classification: bug** (round 11's walk-down, delayed by its own previous leg).

**Bug 2 (uld3): the Colossus stop sits on the pull test.**
- Trace: the leader reached (2235.44, −359.53), 37.50 yd exact from the Colossus, at 1:41.8; every later lead move re-issued that same
  point as `dup` until a DPS pulled the Colossus at 1:46.97 (leader `tank assist` at 1:46.60); uld1 and uld2 stopped 37.5 yd out too and
  pulled at once (0.5-2.0 s).
- Code: the action walks to `MoveTo(colossus, ULDUAR_THORIM_LEAD_COLOSSUS_DISTANCE)`, a point where `GetDistance` is 30 to float precision,
  and `ThorimGauntletLeadColossus` / `ThorimGauntletColossusPull` pull only at `GetDistance ≤ 30`; one arrival lands a hair over, and
  `MoveTo(WorldObject*)` then recomputes the same point (needToGo ~0), a duplicate.
- **Classification: bug** in round 10's Colossus pull (the user's Q3).

**Fix** (Thorim files only, no size, mode or player branch; the lead nodes run only for a bot leader, so a real player leading is unchanged):
1. `ThorimGiantWalkBooked` (`UldEncounter_Thorim.cpp`): the bot's `last movement` is a combat-priority walk aimed within 3 yd
   (`ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE`) of the Giant's spawn. The hold branch of the lead action lowers that booking to
   `MOVEMENT_NORMAL` before its own combat-priority walk, the Onyxia / Putricide re-aim precedent; a forced dodge still blocks it, and any
   other booking (an AvoidAoe step) is left alone.
2. The walk to the Colossus stops `ULDUAR_THORIM_LEAD_COLOSSUS_STOP_MARGIN` (1 yd) inside the 30 yd pull test (29 yd); the beyond-the-stop
   and pull tests keep 30, so a leader waiting there for trash does not move between them.

`pb-check` passes (syntax check of the 14 including TUs, pblint, codestyle).

**Next window should show:**
- Hold: the first hold move (`thorim gauntlet lead action` to (2187.79, −432.78)) accepted within ~0.5 s of the Giant's engage, no `wait`
  row aimed at the hold spot; no leader position west of x ~2148 after the engage; the leader at the spot ~7-10 s after the engage (12.2-15.1 now);
  the Honor Guards + Acolyte + Giant segment ~3-5 s shorter than 53-60 s.
- Colossus: in every pull the leader's lead move to the Colossus' own position within ~1 s of reaching his stop (36.5 yd exact), no `dup`
  rows there; "to Colossus" no longer 12-13 s from a stall.
- Phase 2 ~3-8 s earlier, so hard mode is possible on the fastest pool; the others stay 5-12 s late until the Colossus walk-in question
  and the serial add-then-Giant kill are addressed.
- Watch: the Giant's melee and the carried Honor Guards on the leader during the shorter walk down (his health dipped to 22-29% at
  2:33-2:36 in uld2/uld3 this window).

**Seen, not picked:** ranged squad bots at the ramp foot (z 412) lose line of sight to adds on the ramp (z 416-422); `invalid target` then
drops the target (`AttackersValue::IsValidTarget` needs LOS) while `GetThorimDpsTarget` reads `possible targets no los`, so they idle until the
25 yd trail walks them up (uld2: four ranged 2:18.9-2:23.5). Generic LOS handling, shared.

**Questions for the user:** none new. The lane waypoint near y −360 stays pending and unbuilt.

## Round 13 (window 19: build 99188e0f1 with round 12)

**Data:** window 19, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-164646-6` (uld1),
`tr-20261123-164525-4` (uld2), `tr-20261123-164546-5` (uld3); traces `env/dist/logs/botobs/603_{6,4,5}_thorim_{1795452448,1795452367,1795452388}.ndjson`,
read through `raidtest.py report --boss thorim --raid uld --head 99188e0f1 --pulls 10` (its `thorim.py` lines), `thorim.py --phase2`,
`postmortem.py`, round 7 and 12 scripts (`budget.py`, `seg.py`, `ev.py`, `botrow.py`, `colpos.py`) and new ones in session scratchpad
`thorim_r13/` (`r12checks.py`, `leadstall.py`, `cohesion.py`, `chain.py`, `chainstats.py`, `ringat.py`, `thorimtrack.py`, `anchordrift.py`,
`anchorgeo.py`, `relatch_geo.py`, `at.py`) over `snap`, `move`, `act`, `cast`, `aura`, `dmg` (64390) and `note` rows (`thorim.ringspot`,
`thorim.leverpulled`, `thorim.p2start`, `thorim.sifjoined`). Windows 14-18 (15 pulls) re-read for the chains and the ring anchor.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795452448 | kill 5:52, normal (62565 3:15.4, phase 2 3:26.0) | phase 1: Rune Giant Stomp on a melee at the hold spot after a Rune Detonation (2:39.5) |
| uld2 | 1795452367 | kill 6:17, normal (62565 3:21.0, phase 2 3:57.7) | phase 1: Dark Rune Champion Mortal Strike on an arena healer (1:59.1) |
| uld3 | 1795452388 | wipe 5:28, **hard mode** (phase 2 3:15.1, deadline 62507 + 150 s = 3:23.1) | one Chain Lightning cast at 4:12.2 (P2 +57 s): both tanks and two melee (3 by its blow, the holder by the next swing); the tanks' second lives: Unbalancing Strike 1 (4:22.8), Thorim melee 1 (5:03.6); then Thorim melee on non-tanks 24, Unbalancing Strike on a healer 1, Lightning Charge 1 |

**Round 12 verdict: both fixes held.**
- **Hold walk:** the first hold move was accepted −0.27 / +0.09 / −0.26 s from the Giant's engage (w18 refused 2.7-3.0 s); no `wait` aimed at the
  hold spot until the leader stood on it (uld1's one, 2:30.7, came behind a `reach melee` booking after he arrived); westmost leader position
  after the engage x 2158.2 / 2156.5 / 2159.0 (w18 2134.7-2140); leader on the spot +4.3 / +7.7 / +10.7 s (w18 12.2-15.1); his lowest health
  67 / 38 / 43% (w18 22-29%). Honor Guards + Acolyte + Giant 51.2 / 55.8 / 53.2 s (w18 59.7 / 55.5 / 53.0): shorter only in uld1.
- **Colossus stop:** the lead move to his own position 0.3 s after the leader reached his stop (36.5-37.1 yd exact) in uld1 and uld3; in uld2 the
  leader arrived as the trash died and went straight in; no `dup` row. "To Colossus" 9.5 / 1.5 / 5.8 s (w18 12.1 / 7.2 / 13.0).

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 169.9 / 169.8 / 169.9 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w19 uld1 | 0.2 | 17.2 | 45.7 | 9.5 | 30.5 | 4.8 | 51.2 | 21.5 | 180.5 | +10.6 |
| w19 uld2 | 0.2 | 17.0 | 61.5 | 1.5 | 36.5 | 10.9 | 55.8 | 23.2 | 206.5 | +36.7 |
| w19 uld3 | 0.1 | 12.3 | 40.2 | 5.8 | 24.0 | 5.6 | 53.2 | 20.8 | 161.9 | made by 8.0 |
| w18 uld1 / 2 / 3 | 1.6 / 0.5 / 0.05 | 13.0-15.0 | 39.0 / 49.2 / 48.7 | 12.1 / 7.2 / 13.0 | 32.7 / 30.0 / 21.3 | 5.1-7.5 | 59.7 / 55.5 / 53.0 | 22.8 / 21.9 / 20.5 | 185.6 / 183.9 / 178.6 | +17.1 / +14.4 / +8.5 |
| w16 uld1 / 2 / 3 | 0.1-0.2 | 14.6-15.2 | 46.8 / 34.5 / 41.0 | 9.5 / 9.3 / 7.3 | 35.7 / 31.4 / 32.6 | 3.8-8.5 | 53.5 / 59.3 / 54.3 | 18.7 / 16.8 / 16.5 | 182.6 / 171.8 / 174.8 | +12.7 / +1.9 / +4.9 |

uld3 is the fastest lever-to-phase-2 since window 12 (156.2 s) and the first hard mode since window 15.

**Why uld2's phase 2 came at 3:58** (+44.6 s against uld3, budget missed by 36.7 s):
- **Corridor +21.3 s.** Pack 1 died ~1:12.9 and pack 2 engaged at 1:33.0. The leader stepped to the right lane's waypoints 2 (1:14.4) and 3
  (1:17.6); the squad stood on waypoints 0 (five ranged) and 1 (four melee), 31-43 yd behind, with no move order from 1:20.8 to 1:27.1, while his
  lead step held on the 30 yd cohesion check (`ThorimGauntletLeadStep`, `UldEncounter_Thorim.cpp:1760` after this round) for up to its 15 s
  stall. A Runic Smash dodge at 1:27.1 moved everyone to the left lane and broke it. Cause: `ThorimGauntletPositioningTrigger`
  (`UldTriggers_Thorim.cpp:53`) moved only bots standing off the lane to the leader's waypoint; a bot standing at an earlier waypoint of the lane
  never moved, and waypoints 2-5 have overlapping radii, so a leader walking 2 → 3 never left the lane for the trail branch. `leadstall.py`
  (leader idle on a lane waypoint, no engaged corridor mob, a squad non-healer past 30 yd, followers in the lane behind him): 7.5 / 2.7 / 1.0 s in
  window 19, 1.3 s in w18 uld2, 1.0 s in w15 uld3. Plus 5.9 s at waypoint 0 waiting for the squad from the gate (0:41.7-0:47.7).
- **Colossus +12.5 s.** He lost only 4% in the first 9 s after the pull (the squad walks in from the last waypoints, the pending lane waypoint
  question), then charged north at 2:11 and was finished at y −363..−370, so the ramp walk started 40 yd north of his spawn: **ramp +5.3 s**.
- Honor Guards + Acolyte + Giant +2.6 s, balcony +2.4 s, walk to trash +4.7 s.

**uld3's hard-mode wipe: not the windows 14-15 pattern.** The aftermath is the same (24 non-tanks to Thorim's melee once no tank stood), but the
tanks did not fall to the race: at 4:11.8 both tanks stood at 93-100% health, healers at full health with 41-60% mana, Thorim at 75.8%. One
Chain Lightning (cast 4:11.71 on a melee) hit 8 players at ×1.35-1.6 per hop (`EffectChainAmplitude`, boss doc): three slot-1 melee stacked at
(2114.5, −260.5), then a 7.6 yd hop (likely through Uldzal's pet, 2.6 yd from the last melee) to slot 2's Uldzam and Uldzat, then Uldzax 4.3 yd on, then the holder
4.0 yd on (61.5k) and the waiting tank 3.5 yd on (92.4k). Windows 14-15's first tank death came at +82-103 s with healers at 47% mana or a
healer down to Blizzard.

**Root cause: the ring anchor was stale.** `SolveRingBearings` latches `ringAnchor` once, at Thorim's landing (144° to the tank spot), and never
again. At 4:01.8 the waiting tank taunted from the west off-tank spot; Thorim walked to him and, once the taunter walked back east to the tank
spot, rested 1.6 then (4:07.6) 4.5 yd south-west of it, where the bearing to the tank spot is 44°. Slot 2's solved bearing 54° then put its point
4.4 yd from the holder: the slot stood behind the tanks. The round 8 move of the off-tank spot west is what lets a taunt re-seat him on that
side; before it (windows 12-14) he rested south-east in 100% of settled snapshots:

| Pulls | Thorim south-west of the tank spot | latched slot point within 8 yd of a tank spot (replay) | reader: holder within 8 yd of a ring body |
|---|---|---|---|
| w18 uld1, w16 uld2, w16 uld3, w15a uld2 | 89 / 94 / 90 / 61% of settled snapshots | 89 / 94 / 90 / 61% | 80.2 / 12.8 / 67.6 / 47.8% |
| w19 uld3, w15 uld1 | 13 / 1% | 24 / 96% | 47.0 / 71.4% |
| the other nine post-round-8 pulls | 0% | 0% in six; 100 / 100 / 90% in w16 uld1, w15a uld1, w15a uld3 | 8.9-36.3%; 92.7 / 88.0 / 36.3% |

The long chains of windows 15-19 run through such a slot or across a pet: w16 uld3 (8 hops, tanks 7th and 8th at 49k and 64k, one death),
w15a uld1 (8, two deaths), w15 uld1 (7, four deaths). Each of these crossed a 9-12 yd gap no player hop can make (8 yd with both reaches), so
pets bridge slots too; uld3's 7.6 yd hop had Uldzal's pet 2.6 yd from the last melee.

**Classification: bug.** The ring's slots are meant at +90 / +180 / +270° from the tank side, leaving it clear (boss doc); a latch taken on the
other side of the tank spot puts a slot on it.

**Stop rules:** not polished (one hard-mode pull, a wipe). Not stuck: rounds 3-13 picked eleven different causes; round 12's both held.

**Failure ranking:** the uld3 phase 2 wipe, 32 deaths, triggered by the chain through the stale-anchored slot (4 deaths in the cast, the rest
Thorim loose); then one phase 1 death each in uld1 (Stomp at the hold) and uld2 (arena Champion). On Sif's clock: uld2's corridor stall (7.5 s,
independent and small, fixed as the second), the Colossus walk-in (the pending question), uld2's charged Colossus.

**Fix** (Thorim files only, no size, mode or player branch):
1. **Ring anchor.** `RingAnchorBearing` (`UldEncounter_Thorim.cpp:546`) aims at the midpoint of the tank and off-tank spots, so the tank side is
   the pair. `RelatchRingAnchor` (`:843`, from `SolveRingBearings` every 500 ms solve, `:927`): with Thorim not moving and a tank (bot or human)
   holding him, when a latched slot point (8.8 yd round his live position) lies within 8 yd (`ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP` + 2 ×
   `DEFAULT_COMBAT_REACH`) of either tank spot and the live anchor's ring clears the spots by at least `ULDUAR_THORIM_RING_ANCHOR_GAIN` (0.5 yd)
   more, it re-latches: each slot takes the new +90 / +180 / +270 bearing of the permutation whose largest turn from its composed bearing is
   smallest (ties: least total), and the arrival latches drop (erased one by one, so `thorim.ringarrived` records it). Replay over 18 pulls
   (`relatch_geo.py`): latched slot point within 8 yd of a tank spot 42.3% of settled snapshots → 2.0%, 0-3 re-latches a pull, none in eight
   of the nine pulls already clear (w18 uld3: two in the opening). Rejected: a bearing threshold (25°: 16%, 35°: 29%; at 4-6 yd, 20° of drift
   already brings a slot within the jump) and
   the tank spot alone as anchor (the waiting tank 6.4-7.0 yd from a slot whenever he sits south-west; the midpoint 8.2-9.0, 7.7 at his deepest).
   In uld3 it would have re-latched at 4:07.6 (slot 2's three melee turning 100°, ~13.5 yd), 4.1 s before the chain.
2. **Lane followers.** `ThorimGauntletPositioningTrigger` (`UldTriggers_Thorim.cpp:81`) also fires for a squad bot standing in the lane at an
   earlier waypoint than the leader's, unless it is fighting (`ThorimGauntletFighting`: its target a gauntlet mob in combat within 50 yd); the
   action already walks it to the leader's waypoint. The boss doc's intent: followers take the leader's waypoint.

**Next window should show:**
- Ring: `thorim.ringspot` `bearing` (the latched one) changing for all slots at once only where Thorim settled with a latched slot point within
  8 yd of a tank spot: none in a pull where he rests south-east, 1-3 where he settles south-west. Latched slot point within 8 yd of a tank spot
  (from the notes' `bearing` and his position) in under ~5% of settled snapshots (42% before; 61-94% in the four south-west pulls). Reader:
  holder within 8 yd of a ring body at or under ~35% in every pull (47-93% in the drifted pulls); no Chain Lightning with both tanks in it after
  four or more ring bodies. Watch: melee on Thorim to +100 s still ~100%, moves per ring bot a minute (2.6-3.5, 8.1 in w19 uld3) up by at most
  one walk per re-latch; a re-latch while he is being dragged (it should never fire with him moving).
- Corridor: `leadstall.py`'s in-lane-behind spans gone (7.5 / 2.7 / 1.0 s), a `thorim gauntlet positioning action` move to the leader's
  waypoint from a follower standing behind him in the lane within ~1 s of his waypoint index advancing; the corridor trash no longer 61.5 s
  from a stall. Watch: a follower walking into pack 2 ahead of the leader's engage, or pulled off a live corridor mob (the fighting gate).
- Hard mode still only on the faster pulls; the Colossus walk-in (pending question) and pet bridges remain.

**Seen, not picked:**
- **Pets bridge ring slots.** The 7-8 hop chains of windows 15-16 each crossed a 9-12 yd gap between slots that only a pet can make (the
  recorder logs no pet damage). Pets are chased onto their slot bearing at range 0 (~6.5-7 yd from him) within 22.5°, so two adjacent slots' pets can sit
  ~5.4 yd apart. Next-round candidate if the re-latch does not stop the long chains.
- uld2's Colossus charged north at 2:11 (49%) and was finished at y −363..−370; the leader then started the ramp walk 40 yd north of the spawn.

**Questions for the user:** none new. The lane waypoint near y −360 stays pending and unbuilt.

**Review (round 13).** The anchor cause holds: in uld3 Thorim stood 4.54 yd from the tank spot at bearing 44° from 4:07.6 to the cast,
slot 2 latched at 54° (`thorim.ringspot`), its point 4.4 yd from the holder, Uldzax on it and 4.0 yd from him; the 64390 cast at
4:11.71 hit 8 and killed Uldzat, Uldzax and Uldzaa, then Uldzab on the next swing. `relatch_geo3.py` (the code's rule: no distance
gate, 0.5 yd gain) rerun on the 18 pulls gives 42.3% → 2.0% at 0-3 re-latches a pull; with the midpoint anchor at landing too
(scratchpad `thorim_r13_review/relatch_midland.py`) 1.2%, 19 re-latches. The snapshot's moving flag is the `isMoving()` the code
reads, so the replay's settle test is the code's. Corridor: in uld2 the leader stood on right lane waypoint 3 from 1:19.7 to 1:27.2
with five ranged on waypoint 0 and four melee on 1, and both healers stopped on waypoint 2 once inside it (no positioning move after
1:20.8), which is the in-lane gap. Both are bugs against the doc's intent (tank side clear, followers on the leader's waypoint); no
size, mode or player branch (a real tank or gauntlet leader takes the same path); Thorim files only; no comments. `pb-check` passes.
Fixed: the findings doc still said the ring "cannot rotate as the boss shuffles", above the re-latch paragraph.

Left: the re-latch has no settle time, so a stop mid-drag can fire it (in the replay's 0-3 a pull; w18 uld3 two in the opening). In
uld3's re-latch slot 2 turns 100° and its straight walk passes ~2.6 yd from the off-tank spot for ~2 s: watch chains during re-latch
walks next window.

**User answer (2026-11-23) to round 11's question:** yes. One more lane waypoint near y −360 in each lane (left x ~2242, right
x ~2212, about 39 yd from the Colossus), index-matched like the other lane pairs, so the squad walks up to the Colossus with the
leader. Points picked from trace positions; round 14 builds it.

## Round 14 (window 21: build 90400b39c with round 13)

**Data:** window 21, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-184054-5` (uld1),
`tr-20261123-184054-6` (uld2), `tr-20261123-183954-4` (uld3); traces `env/dist/logs/botobs/603_{5,6,4}_thorim_{1795459306,1795459310,1795459237}.ndjson`,
read through `raidtest.py report --boss thorim --raid uld --head 90400b39c --pulls 10` (its `thorim.py` lines), `postmortem.py --death`,
round 7, 10 and 13 scripts (`budget.py`, `leadstop.py`, `leadstall.py`, `chain.py`) and new ones in session scratchpad `thorim_r14/`
(`ringcheck.py`, `ringtime.py`, `track.py`, `bunnypos.py`, `smashreach.py`, `finegrid.py`, `sink.py`, `sinkwide.py`, `stoodat.py`,
`wpcheck.py`) over `snap`, `move`, `note`, `dmg`, `heal`, `cast` (Sif `"sp":62507`/`62565`) rows; all 46 Thorim traces on disk for the
corridor floor, the smash reach and the new waypoints.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795459306 | kill 5:55, normal (62565 3:24.9, phase 2 3:38.0) | none |
| uld2 | 1795459310 | kill 5:59, normal (62565 3:18.2, phase 2 3:37.8) | none |
| uld3 | 1795459237 | wipe 6:04, **hard mode** (62507 0:46.0, no 62565 cast, `thorim.sifjoined`; phase 2 3:12.2 against 3:16.0) | phase 2: Thorim melee on a non-tank 17, on a tank 1; Blizzard 5; Unbalancing Strike 3; Sif Frostbolt 2, Frostbolt Volley 2; Chain Lightning 1; Lightning Charge 1 |

**Round 13 verdict:**
- **Ring re-latch: held.** It fired where a latched slot point came within 8 yd of a tank spot: uld3 at 4:03.0 (2.2 s after a trade left
  Thorim south-west of the tank spot) and 5:22, uld1 once at 4:11; uld2 never needed it. Latched slot point within 8 yd of a tank spot 3.9 /
  0.0 / 16.0% of settled snapshots; uld3's rest is geometry, Thorim resting 4.6 yd south-south-west of the tank spot, where the best ring
  clears the off-tank spot by 8.0 yd. Holder within 8 yd of a ring body 10.0 / 26.3 / 40.7% (≤ ~35% asked: uld3 over); moves per ring bot a
  minute 3.8 / 4.0 / 5.6; melee on Thorim to +100 s 100 / 100 / 99.7%.
- **Chains through the tanks:** none lethal. One in uld2 (5:34.6, normal mode): three slot 2 melee, then holder 13k and waiting tank 16.6k,
  all at full health. Not the anchor: a lit orb (5:33.8) turned slot 2's solved bearing 56° → 78°, which the 60° anchor separation allows,
  and that point stood 7.5 yd from the holder. uld3's one Chain Lightning death (3:38.7) hopped 8.9 yd from the RANGE2 camp into slot 1,
  before any re-latch, no tank in it.
- **Lane followers: held.** `leadstall.py` in-lane-behind spans gone: 0.0 / 1.8 / 1.5 s, all on waypoint 0 with the squad still walking
  from the gate (w19 7.5 / 2.7 / 1.0 with followers on earlier waypoints). Corridor trash 40.7 / 43.3 / 45.5 s (w19 45.7 / 61.5 / 40.2). No
  phase 1 death in any pull.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 170.0 / 170.0 / 169.4 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w21 uld1 | 0.09 | 17.0 | 40.7 | 14.0 | 35.5 | 7.0 | 48.0 | 20.8 | 183.0 | +13.1 |
| w21 uld2 | 0.05 | 13.6 | 43.3 | 8.5 | 36.7 | 7.3 | 56.2 | 24.0 | 189.6 | +19.6 |
| w21 uld3 | 0.58 | 15.0 | 45.5 | 7.5 | 24.3 | 3.5 | 47.0 | 22.9 | 165.6 | made by 3.8 |
| w19 uld1 / 2 / 3 | 0.1-0.2 | 12.3-17.2 | 45.7 / 61.5 / 40.2 | 9.5 / 1.5 / 5.8 | 30.5 / 36.5 / 24.0 | 4.8-10.9 | 51.2 / 55.8 / 53.2 | 21.5 / 23.2 / 20.8 | 180.5 / 206.5 / 161.9 | +10.6 / +36.7 / made by 8.0 |

uld1's 14.0 s to the Colossus: a Runic Smash flip (1:34.8) took the leader from the right lane's last waypoint across 30 yd to the
left's, then 4.3 s to his stop and 1.5 s there. The Colossus took 35.5 / 36.7 s in uld1/uld2 with the squad walking in from 67-69 yd.

**uld3's hard-mode wipe: the race again.** First tank death at P2 +101.7 s (4:53.9, bear Uldzab: nine Thorim swings, 98.8k in 10 s, Thorim
56.7%), healers alive at 28-53% mana; Thorim lost 0.37%/s (hard-mode pulls before: 0.41-0.45). Six melee died before it, by P2 +78.6 s:
Sif's Volley 2 and Frostbolt 1, Chain Lightning 1, Blizzard 2. The waiting tank took Blizzard 49 hits (195k) against the holder's 28 (95k),
the round 8 spot's cost (w15 uld1 45 / 21).

**Seen, not picked: the ring under Blizzard.** At 4:24.6 Blizzard covered slot 0's latched 176° with Thorim south-west of the tank spot,
beside Sif's track; the solver's relax 1 (slot separation dropped) moved it to 134° (4.6 yd from the off-tank spot), then 308°, slot 1's
own bearing, within 0.5 s. Off their arrived latch the three melee lost the movement guard, and generic `avoid aoe` walked them in 3-5 yd
hops still inside the zone, over the tank spots (Uldzag 100 → 72 → 38 → 18%, eight ticks, 44k); the Volley at 4:30.4 and the next ticks
killed all three. One pull; which constraint gives way when Blizzard covers the ring is a tactic. If a second hard-mode pull shows it, ask:
may a covered slot step out past the ring to a clear spot until the 10 s zone fades, instead of merging into another slot or the tank side?

**Stop rules:** not polished (one hard-mode pull, a wipe). Not stuck: rounds 3-14 picked twelve different causes; round 13's held.

**Failure ranking:** the uld3 hard-mode race, 32 deaths (not a bug: rounds 6 and 9); no phase 1 death. On Sif's clock, missed by 13.1 /
19.6 s on the normal pulls: the Colossus walk-in (the user's answer, built here), the lane flip at the last waypoint (30 yd).

**Change: the user's lane waypoint** (Thorim files only, no size, mode or player branch).
- **Where the floor is.** Between y −344 and −366 the corridor floor narrows to x ~2216-2240 (`finegrid.py`); x 2212 at y −360 is off it.
  Every deep sink in the 46 traces (five, to z 388 down to −28) was a westward `flee` or barrier bail from x 2215-2220 aimed past that
  edge (`sink.py`). So the pair sits where players stood and leaders stopped for the pull:
  - left `ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_2_YARDS_1` **(2237.20, −360.50, 412.1348)**: 1.9 yd from the uld1 leader's stop (2235.3, −360.52);
    a pet stood on it, players walked through (2239.4, −360.1); 124 player samples within 2 yd, none below the floor.
  - right `ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_2_YARDS_1` **(2219.50, −360.57, 412.1348)**: the uld2 leader's stop; ranged stood within
    1-2 yd for minutes ((2220.41, −361.33), (2221.4-2221.7, −360.7)); 2405 samples within 2 yd on the floor (the 9 below are one bot
    already fallen under at (2219.1, −353.8)).
  - 36.97 / 36.50 yd from the Colossus spawn (`GetDistance` ~29.5 / 29, inside the 30 yd pull test), not 39: north of y −358 the right
    lane strip between the floor edge and the left hand's blast is under 2 yd wide. 17.7 yd apart, so a dodge there crosses 17.7 yd
    instead of the last pair's 30.
- **Radius 2 yd.** A smash reaches 10 yd plus the target's reach (`smashreach.py`: 605 hits, farthest 11.3 yd 2D), and the lane test is
  net of the bot's reach (3.5 yd exact, ~4 under Heroism). Left clears the right hand's nearest bunny by 16.0 yd, right the left's by
  15.7, so a bot at the disc's edge stays clear; at 10 yd both discs would cover the centre line, which both rows hit, and a bot there
  would read as in either lane and never dodge.
- **Gather before the pull** (`ThorimGauntletSquadWithin`, the lead step's cohesion loop factored out): the leader now pulls from the
  new pair, so `ThorimGauntletLeadColossus` also waits until every squad non-healer bot is within 20 yd
  (`ULDUAR_THORIM_LEAD_COLOSSUS_GATHER_DISTANCE`), under the step's 15 s cap from his arrival. The step's 30 yd would pass at once:
  followers trail 25 yd behind and only take his waypoint once he stands on it. Followers on the other lane's waypoint are 17.7 yd off.
- **No follower opens the idle Colossus.** `GetThorimDpsTarget` offers an out-of-combat Colossus only through
  `ThorimGauntletColossusPull` (the bot leader, at his stop, trash clear, squad gathered): the new pair is inside every follower's 50 yd
  pick, which would otherwise pull him onto a DPS during the gather (before round 10 a follower's pick did, 1-10 s late). A real player
  leading pulls him himself, as with any lead job; a non-tank fallback leader pulls through the same gate.

`pb-check` passes (syntax over the 14 including TUs, pblint, codestyle).

**Coordinates to navprobe before the merge:** both points on the mesh at z 412.13; the paths left lane last waypoint (2242.1904, −329.0533)
→ left new, right lane last waypoint (2212.1956, −328.0144) → right new (its straight line skims the floor edge at x ~2217, y −345..−355
where bots fell: no path segment under z ~410), left new ↔ right new (the dodge), and each new point → the Colossus spawn (2227.5,
−396.18, 412.18).

**Next window should show:**
- After pack 2's death, a `thorim gauntlet lead action` move to (2237.20, −360.50) or (2219.50, −360.57); followers' `thorim gauntlet
  positioning action` moves to the same index in the safe lane once he stands on it; his Colossus attack only once every squad
  non-healer is within 20 yd (≤ 15 s after his arrival).
- The Colossus' first victim the gauntlet leader; no follower targeting him before his engage.
- Squad damage on the Colossus over 10k/s within ~2 s of the engage (6-9 s now), the Colossus segment from 31-37 s toward ~25 s; "to
  Colossus" up to ~4 s longer for the gather; lever to phase 2 ~3-5 s shorter, so hard mode on more than the fastest pool.
- No smash hit on a bot standing on the new pair; no bot under z 409 near it.
- Watch: the Colossus aggroing on the squad at 36.5 yd (nobody stood inside 37.5 yd of him idle before); a Colossus tanked within 3.5 yd of
  the pair after his Charge pulling off-lane melee back to it (the formation's off-lane walk has no fighting gate).

**Questions for the user:** none new (the ring-under-Blizzard question waits for a second hard-mode pull).

**Review (round 14).** The cause holds: at the Colossus' first health drop the w21 uld1/uld2 squads stood 67-69 yd from him (the
y −329 waypoints sit 68.7 / 69.9 yd from his spawn; earlier rounds' 55-65 is about their `GetDistance`) and he lost 1.5 / 2.1% in the
first 6 s, against 9.8% in uld3, whose squad had already walked to 40-48 yd; w16 the same (56-98 yd, 1.4-5.7%). Leader stops
(2235.3, −360.52) and (2219.44, −360.29); the uld2 leader walked right waypoint 5 to the new right point at z 412.13 (x 2216-2219.6 over
y −337..−355). Within 1 yd of the new left point 33 floor samples in 8 pulls, none below (floor to x 2239.8 at y −360); of the right
235, 8 below from one fallen bot. Smash reach rerun: 605 hits, farthest 11.34 yd. No size, mode or player branch (the gather counts
squad bots like the step's cohesion check; a real leader pulls him himself); Thorim files only; no comments. The user's x ~2242 / ~2212
at ~39 yd moved onto the floor and inside the 30 yd test, within the answer's "picked from trace positions". In the 30 Colossus fights on
disk the leader never stood within 3.5 yd of either new point, so the off-lane walk without a fighting gate stays a watch. `pb-check`
passes. Fixed: the findings doc credited the trace-picked coordinates to the user and gave 55-65 yd for the ~69 yd of the old last
waypoints.

Left: the answer's "navprobed" is still open (no Docker in a lane or review): both points and the three paths above before the merge.
The leader alone still walks the 16-18 yd between the last two lane discs (y ~−340 to −357) with no lane index, so with no smash dodge,
as on the old walk to his stop; followers cross it on his index once he stands on the new point.

## Round 15 (window 23: build e440e6f17 with round 14)

**Data:** window 23, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-205728-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795467529,1795467529,1795467538}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head e440e6f17 --pulls 10` (its `thorim.py` lines), `postmortem.py`, round 7-14 scripts
(`budget.py`, `dps.py`, `pack2.py`, `leadstall.py`, `smashcost.py`, `smashhits.py`, `corridor.py`, `walkin.py`, `leadstop.py`, `p2heal.py`)
and new ones in session scratchpad `thorim_r15/` (`r14checks.py`, `sifclock.py`, `barrier.py`, `p2rank.py`, `tankdeaths.py`, `p2open.py`,
`opening.py`, `hpfine.py`, `victim.py`, `immune.py`, `dealt.py`, `bosscasts.py`, `swap.py`, `flat.py`, `ringbliz.py`, `meleebliz.py`) over
`snap`, `move`, `act`, `cast`, `aura`, `dmg`, `heal` and `note` rows. Hard-mode phase 2s compared: w14 uld1
(`603_3_thorim_1795427707`), w15 uld1 (`603_8_thorim_1795436805`), w19 uld3 (`603_5_thorim_1795452388`), w21 uld3
(`603_4_thorim_1795459237`); all 31 Thorim phase 2s on disk for the untouchable scan.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795467529 | wipe 6:13, **hard mode** (62507 0:51.0, no 62565, `thorim.sifjoined`; phase 2 3:00.0 against 3:21.0) | phase 2: Thorim melee on a non-tank 15, Blizzard 4, Chain Lightning 3, Thorim melee on a tank 3, Sif Frostbolt 2, Frostbolt Volley 2, Unbalancing Strike 2, Lightning Charge 1 |
| uld2 | 1795467529 | kill 6:21, normal (62565 3:20.3, phase 2 3:55.8) | phase 1: Iron Ring Guard Impale 1 (ranged Uldyau, 0:56.8), Runic Smash 2 (ranged Uldyas 1:02.6, Uldyau's second life 1:18.7) |
| uld3 | 1795467538 | kill 5:48, normal (62565 3:17.4, phase 2 3:31.7) | none |

**Round 14 verdict: the pull line held, the Colossus now runs on Runic Barrier.**
- Gather: at the leader's walk-in move (1.1-1.2 s after he stood on the new right point: 1:28.3 / 1:44.7 / 1:39.5) every squad
  non-healer stood 15.6-22.1 yd exact from him (inside the 20 yd `GetDistance` test), healers 15.1-17.0.
- No follower opened the Colossus: nobody but the leader targeted him before his first health drop; his first swing went to the
  leader in all three.
- Walk-in: the squad stood 37-45 / 48-54 / 47-55 yd from him at his first health drop (w21 uld1/uld2: 67-69) and he lost 12.0 / 7.7 /
  7.9% in the first 6 s (w21 1.5 / 2.1 / 9.8%).
- "To Colossus" 11.2 / 10.5 / 7.0 s (w21 14.0 / 8.5 / 7.5); the Colossus 20.2 / 37.8 / 33.3 s (w21 35.5 / 36.7 / 24.3): shorter only in
  uld1. What decides it is Runic Barrier (62338, −51% damage taken, 20 s): it landed at +11.7 / +12.0 s with him at 67 / 60% in uld2 /
  uld3 (w21 at +11.2-17.7 s, 21-81%), and the rest took 21-26 s; uld1 killed him in 20.2 s before any barrier, the only Colossus of six
  without one.
- Falls: no player under z 409 within 20 yd of either new point; the only corridor players under z 400 were uld2's two healers at the
  ramp foot (2217.3, −422.5) at 2:37.9, the known flee sink.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 169.9 / 169.7 / 169.8 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w23 uld1 | 0.12 | 12.6 | 36.2 | 11.2 | 20.2 | 3.5 | 44.5 | 20.6 | 148.9 | made by 21.0 |
| w23 uld2 | 0.25 | 14.2 | 51.2 | 10.5 | 37.8 | 5.2 | 62.0 | 24.4 | 205.3 | +35.6 |
| w23 uld3 | 0.23 | 14.1 | 52.5 | 7.0 | 33.3 | 5.2 | 51.0 | 21.0 | 184.2 | +14.4 |
| w21 uld1 / 2 / 3 | 0.05-0.58 | 13.6-17.0 | 40.7 / 43.3 / 45.5 | 14.0 / 8.5 / 7.5 | 35.5 / 36.7 / 24.3 | 3.5-7.3 | 48.0 / 56.2 / 47.0 | 20.8 / 24.0 / 22.9 | 183.0 / 189.6 / 165.6 | +13.1 / +19.6 / made by 3.8 |

uld1 is the fastest lever-to-phase-2 on record (156.2 s before, w12 uld3). Against it:
- **uld2 +56.4 s:** corridor +15.0 (pack 2 opened 28.8 s after pack 1, uld1 18.7: Impale killed a ranged at 0:56.8 and Runic Smash
  another at 1:02.6; 12 smash hits, and 16 of uld2/uld3's 25 landed at y −300..−310 in the right lane, where pack 1 is fought), the
  Colossus +17.6 (barrier at +11.7 s, two ranged dead: 27k against 52k), adds and Giant +17.5 (62.0 s, two DPS down), balcony +3.8.
- **uld3 +35.3 s:** corridor +16.3 (pack 2's Acolyte took 22 s with eight DPS on it at 2-8k/s while the squad crossed lanes under the
  smash, and healed itself 63 → 77%; 13 smash hits), the Colossus +13.1 (barrier at +12.0 s), adds and Giant +6.5.
- uld1 took one smash hit, no corridor death and no barrier. The latch held through every cast (`smashcost.py`: 26 of 26 hits).
Not picked: the corridor under Runic Smash and Runic Barrier luck; the orchestrator asked for the hard-mode phase 2 this round.

**Hard-mode phase 2, third wipe in a row** (five pulls since window 14; tank intake and mana from `p2rank.py`, `p2heal.py`):

| Pull | first tank death | Thorim then | healer mana then | non-tank deaths before it | Thorim %/s 0-30 s / 30-60 / 60-90 / 90-120 |
|---|---|---|---|---|---|
| w14 uld1 | +82.4 s, melee | 65.4% | 47% | Chain Lightning 2, Blizzard 1 | 0.20 / 0.59 / 0.49 / 0.53 |
| w15 uld1 | +103.1 s, melee | 53.5% | 38% | Lightning Charge 2 | 0.29 / 0.55 / 0.48 / 0.45 |
| w19 uld3 | +57.1 s, one Chain Lightning (round 13 fixed it) | 75.7% | 55% | Chain Lightning 2 | 0.31 / 0.54 / 0.44 / 0.35 |
| w21 uld3 | +101.7 s, melee | 56.8% | 42% | Volley 2, Blizzard 2, Chain Lightning 1, Frostbolt 1 | 0.28 / 0.53 / 0.45 / 0.41 |
| w23 uld1 | +131.0 s, melee | 58.4% | 26% (one healer dead) | Frostbolt 2, Blizzard 2, Chain Lightning 1, Volley 1, Lightning Charge 1 | **0.00** / 0.28 / 0.44 / 0.48 |

What kills the tanks (20 tank deaths): Thorim's melee 13, Unbalancing Strike 4, Chain Lightning 1, Volley 1, Blizzard 1. His swings on a
tank grow with the Lightning Charge stacks, median 6.6-9.2k over the first 30 s to 11.5-14.2k by +90-150 s (max 16.8-30.4k), and a tank
dies 3.7-16 s into a hold, 100% → dead in 2-3 swings. Tank intake from phase 2 to the first tank death: Thorim melee 36-51%, Blizzard
18-27%, Unbalancing Strike 6-13%, Volley 6-9%. What kills the raid before the tanks: Chain Lightning 6, Blizzard 5, Lightning Charge 3,
Volley 3, Frostbolt 3; after them Thorim loose on 15-24 a pull.

Ranked:
1. **The damage race.** Thorim stands at 53-76% when the first tank falls. The raid deals 130-145k/s on him from +30 s (0.44-0.59%/s),
   half that in the first 30 s while the corridor squad comes off the balcony (0-25k/s from its nine DPS until +20 s, by design) and the
   camp clears Evokers; at that pace he needs ~200 s of floor against tanks falling at +82-131 s. Not a bug.
2. **w23 uld1: Thorim untouchable for 25 s (bug, fixed below).** The raid dealt 56-68k/s to +15 s, then 0.4-5.7k/s from +17 to
   +41.5 s and 130k/s after; he went 97.8% → 100.0% at +23.3 s and held there.
3. **The melee ring under Blizzard** (round 14's watch, now in a second hard-mode pull): w23 uld1 melee took 55 Blizzard ticks for 248k
   with 3 melee deaths (w21 uld3: 21 for 102k, 2 deaths; w14-w19 0-13). Each time slot 0's solved bearing swung 207 → 183 → 159 → 281°
   (4:11.0-4:12.5) and 193 → 169 → 283° (5:27.7-5:28.8) inside 1.5 s; off the arrived latch, generic `avoid aoe` walked them in 3-5 yd hops
   through two overlapping zones (double ticks, 10.3k a second). Tactic: question 1.
4. **Blizzard on the tanks**, 236-298k a pull since round 8's spot (w21, w23; holder 28-83k, waiting tank 74-197k before the first tank
   death). The waiting tank still takes Thorim at 79-100% health, so it taxes healing, not the hold. Not picked.
5. **Sif's Volley and Frostbolt**: 50-57% and 14-22% of non-tank intake before the first tank death; the Volley is uninterruptible and Sif
   unselectable, so nothing kicks either. Nothing to do.
6. **Healer mana**: 26-55% at the first tank death in all five; not the binding limit here (window 12's two pulls were).

**Failure picked: Thorim's cannot-reach latch (w23 uld1).**
- Trace: the corridor tank Uldxam came down from the balcony (Thorim's victim from +9.4 s, mid-jump at z 430) and dragged him onto the
  tank spot; at +16.5-16.7 s Thorim stopped 2.4 yd from him while he was still walking in, and from then until +41.7 s Thorim's health
  did not fall with 9 melee, 8 ranged and both tanks on him, Uldxam standing still on (2110.75, −252.65) the whole time. Uldxaa's swap
  taunts at +26.95, +33.16 and +39.16 (`thorim unbalancing strike swap action` OK, then FAILED, victim unchanged) did nothing, so Uldxam
  held him 38 s through a landed Unbalancing Strike. Thorim's Chain Lightning, due at +26.4 s, never cast; the next, at +41.57 s (cast time
  500 ms), ended it, and damage resumed within 0.2 s. Cost: ~25 s at zero plus 2.2% regenerated, about 29 s of the race (at the first tank
  death he would have stood near 44%, not 58%: still a wipe).
- Core: `ChaseMovementGenerator` flags the victim unreachable when a chase path fails (`TargetedMovementGenerator.cpp:177`), and
  `Creature::IsEvadingAttacks` (`Creature.h:138`) is then true, so every hit and taunt evades; 5 s on, `IsEvadeRegen`
  (`CombatManager.h:128`) regenerates him. The flag clears only on a dispatched chase move (`TargetedMovementGenerator.cpp:194`), a finalised one, a lost target or a cast
  that stops him; with the victim standing still inside his reach (8.25 yd exact: contact 0.5 plus 6.25 and 1.5), `PositionOkay` holds
  and nothing re-paths. Mimiron's MK II has the same latch, fixed bot-side (`mimiron unreachable step action`).
- Rare: 1 of the 31 phase 2s on disk shows a held stretch of 3 s or more (`flat.py`, and the reader's new line over every trace).

**Classification: bug.** The strategy holds Thorim on the tank spot for the raid to burn; a latched flag voids the hits and the swap.

**Fix** (Thorim files only, no size, mode or player branch):
- `ThorimUnreachableBy` (`UldEncounter_Thorim.cpp:3113`): phase 2, Thorim alive and in combat; reads `GetCannotReachTarget()` into the new
  probe `thorim.unreach` (stamped when it changes) and returns him when the flag has named this bot for
  `ULDUAR_THORIM_UNREACH_GRACE_MS` (1 s) and the bot is below the floor line (a balcony bot's answer is its jump).
- `ThorimUnreachableStep` (`:3138`): a point his `GetCombatReach()` plus the bot's plus `ULDUAR_THORIM_UNREACH_STEP_MARGIN` (4) from his
  centre (11.75 yd), straight away from him, else turned in 30° steps up to 120° until it lies within `ULDUAR_THORIM_UNREACH_ARENA_RADIUS`
  (30) of the arena centre (the off-tank spot sits at 29.65), preferring one clear of Blizzard; nothing once the bot stands 2 yd short of
  it or farther. (Review: each point is also pulled back onto the navmesh and must still stand 9.75 yd from him.)
- `ThorimUnreachableTrigger` / `ThorimUnreachableStepAction` (`UldTriggers_Thorim.cpp:189`, `UldActions_Thorim.cpp:467`) at ACTION_RAID + 3,
  `MOVEMENT_FORCED` (a combat-priority positioning booking cannot refuse it), backing out while facing him; both `thorim movement guard` and
  `thorim tank anchor guard` pass it. The chase re-paths as soon as the bot leaves 8.25 yd, which clears the flag; the positioning row then
  walks it back. A human the flag names is not moved, as with any job a human does.
- Reader: `thorim.py --phase2` prints `untouchable`: the flag's spans, whom they named, step moves, and stretches of 3 s or more a tank
  held him without his health falling (works on old traces; w23 uld1 reads "+16.5..+41.7 s 97.8% to max 100.0%").

`pb-check` passes (syntax over 41 TUs, pblint, codestyle, botobs tests).

**Next window should show:**
- `thorim.unreach` in every phase 2 (a "0" note at least); any span naming a floor bot past 1 s followed within ~0.5 s by a
  `thorim unreachable step action` move from it and the flag back to 0 within ~2 s of the step; the reader's held-without-losing-health
  stretches at 0 (w23 uld1: 25.2 s).
- Watch: step moves by a holder more than a few a pull (a flag that flickers, then raise the grace); Thorim dragged off the tank spot
  by a step and the ring re-latching behind it; a step walking a holder into a Blizzard zone or the off-tank spot.
- Gauntlet: hard mode only on a fast pull with no barrier luck; the corridor (Runic Smash hits 12-13 against 1) is next round's candidate.

**Seen, not picked:** the blood DK holder channelled Army of the Dead for 4 s on Thorim (w23 uld1 +22.7-26.7 s, during the latch), shared DK
class code.

**Questions for the user** (tactic, not built):
1. **The melee ring under Blizzard.** When Sif's Blizzard covers a melee slot, the solver gives up the slot's spacing and swings it onto
   another slot or the tank side within 1.5 s, and generic `avoid aoe` then walks the melee in short hops through the zones: 248k and 3
   melee deaths in w23 uld1, 102k and 2 in w21 uld3. May a covered slot's melee instead step straight out past the ring to the nearest point
   11 yd clear of every zone (about 3-6 yd farther from Thorim, out of his melee reach for up to the zone's 10 s) and walk back once it
   fades, with `avoid aoe` held off ring melee in phase 2? Recommended: yes; the uptime it costs (a covered slot sits out up to ~10 s of a
   36-41 s Blizzard cycle) is less than the melee lost to it now.

**Review (round 15).** The cause holds. In w23 uld1 Thorim's health stops at 97.79% at +16.7 s, the holder stands on the tank spot from
+17.0 s with Thorim 3.6 then 4.8 yd off him, health jumps 97.77 → 100.00% at +23.0-23.3 s (the 5 s regen delay plus a 2 s regen tick after
a flag set near +16.6 s), all three swap taunts land OK then FAILED with the victim unchanged, and his +41.6 s Chain Lightning (500 ms cast)
ends it; only a set cannot-reach flag gives all of that. Not explained: at +20.4-20.7 s he moved 1.2 yd under his chase (moving 1, move
generator 5) without the flag clearing, since the regen still came on the first timer; the new probe will show such moves. The reader
over the 31 phase 2s on disk finds the one held stretch and no other. No size, mode or player branch; Thorim files only; no comments.
Fixed: the step trusted the 30 yd disc as floor. Thorim lands 2.7-6.4 yd from the centre on the balcony side (bearing ~260°) and the
corridor tank lands ~15 yd out there, while across 49 traces no player stood on the floor past 22.5-26.6 yd at bearings 255-315°, so the
first case the step answers could aim into the wall under the balcony. Each point now takes the ground height and
`CheckCollisionAndGetValidCoords`, as `RingPoint` does, and must still stand 9.75 yd from him; the constant is renamed
`ULDUAR_THORIM_UNREACH_ARENA_RADIUS`, and the fix line above no longer says his reach doubled. `pb-check` passes.

## Round 16 (window 24: build baf47824b with round 15)

**Data:** window 24, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261123-220519-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795471607,1795471611,1795471614}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head baf47824b --pulls 10` (its `thorim.py` lines), round 7-15 scripts (`budget.py`, `seg.py`,
`dps.py`, `leadstop.py`, `leadstall.py`, `pack2.py`, `smashcost.py`, `barrier.py`, `sifclock.py`, `p2rank.py`, `meleebliz.py`, `chain.py`) and
new ones in session scratchpad `thorim_r16/` (`leadtl.py`, `squadat.py`, `pets.py`, `revive.py`, `othertgt.py`, `sinkport.py`, `flees.py`,
`zgrid_top.py`, `opencl.py`, `opening.py`, `blizdeath.py`) over `snap`, `move`, `act`, `cast`, `aura`, `dmg`, `death` and `note` rows; all 36
Thorim traces on disk with a lever for the corridor flees, teleports and Revive Pet casts, all 34 phase 2s for the opening Chain Lightning.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795471607 | wipe 4:58, **hard mode** (62507 0:47.4, no 62565, `thorim.sifjoined`; phase 2 3:08.4 against 3:17.4) | phase 2: Thorim melee on a non-tank 10, Chain Lightning 7, Blizzard 6, Thorim melee on a tank 3, Frostbolt Volley 2, Lightning Charge 2, Frostbolt 1, Unbalancing Strike 1 |
| uld2 | 1795471611 | kill 6:10, normal (62565 3:30.0, phase 2 3:54.1) | phase 2: Chain Lightning 1 (a healer on a camp spot, P2 +27 s) |
| uld3 | 1795471614 | kill 6:04, normal (62565 3:18.1, phase 2 3:50.1) | phase 2: Chain Lightning 2 (melee, the opening cast at P2 +11.3 s) |

**Round 15 verdict (cannot-reach step): not triggered, no side effect.** `thorim.unreach` noted "0" in all three phase 2s and never named
anyone; no `thorim unreachable step action` move; the reader's held-without-losing-health stretches 0 in all three (w23 uld1 25.2 s). The
latch showed once in 31 phase 2s before, so one window cannot judge it; its checks stand for the next.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 169.9 / 169.8 / 169.6 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w24 uld1 | 0.15 | 12.5 | 41.8 | 13.0 | 18.3 | 4.3 | 47.3 | 23.9 | 160.9 | made by 8.9 |
| w24 uld2 | 0.16 | 21.6 | 39.3 | 29.7 | 20.2 | 4.6 | 55.7 | 23.0 | 194.0 | +24.2 |
| w24 uld3 | 0.37 | 15.0 | 62.7 | 9.8 | 32.5 | 5.6 | 54.0 | 22.4 | 201.8 | +32.2 |
| w23 uld1 / 2 / 3 | 0.12-0.25 | 12.6-14.2 | 36.2 / 51.2 / 52.5 | 11.2 / 10.5 / 7.0 | 20.2 / 37.8 / 33.3 | 3.5-5.2 | 44.5 / 62.0 / 51.0 | 20.6 / 24.4 / 21.0 | 148.9 / 205.3 / 184.2 | made by 21.0 / +35.6 / +14.4 |

**Why uld2 and uld3 ran late** (against uld1, which took 4 Runic Smash hits, no Runic Barrier and lost only its two healers to the
teleport below, which the leader's step hold ignores):
- **Corridor bots teleported to the arena (uld2 4 bots, uld3 5, uld1 2).** A ranged or healer `flee` from the lane waypoints at y −276 and
  −295 sinks under z 410 and `ThorimFallFromFloorTrigger` (`UldTriggers_Thorim.cpp:144`) `NearTeleportTo`s it onto the raid leader in the
  arena (`UldActions_Thorim.cpp:406`), 13-22 s from its squad. uld3 lost three of its four ranged and both healers at 0:58.5-1:04.0, mid
  pack 1: pack 1 took 24.9 s (uld1 16.3), and the squad dealt ~6k/s over pack 2's first 10 s, crossing lanes under the smash while they
  caught up; uld2 lost two ranged and both
  healers at 1:15.0-1:15.5, as pack 1 died: pack 2 opened 9.0 s after it (uld1 3.4 s). Cause below.
- **uld2's squad hunter recasting Revive Pet (~16.5 s).** Uldyau's pet never comes back: 982 completes (its 3 s aura lands) with no pet,
  and `PetIsDeadValue` (`StatsValues.cpp:45`) reads his `character_pet` row as a dead pet, so he recasts it all fight: 7 casts (63 s)
  before phase 2, 4 (30 s) in it; arena hunter Uldyaj 5 / 8. Roster B's two hunters have done this in all 12 uld2 Thorim pulls on disk
  (squad hunter 35-62 s of phase 1 in the pulls he lived through). His 0:36.1 cast, 40 yd off at the gate, held the leader's 30 yd step hold: first lead move 6.7 s after
  the lever (uld1 / uld3 0.2-0.3 s). His 1:56.2 cast, 32 yd off on the old last left waypoint, held the Colossus gather: the rest stood
  within 20 yd by ~1:57.5, the pull came at 2:07.3, with two Runic Smash lane flips of the leader in between.
- **uld3's Colossus +14.2 s:** Runic Barrier at +11.6 s, him at 64% (uld1, uld2: none).
- **Smash hits** 4 / 29 / 26, all with the latch held (`smashcost.py`); uld3's pack 2 opened in the smash lanes at 1:17.1 when the leader's
  walk from right waypoint 1 to 4 took him within 20 yd of its west guard, then a dodge carried him across both lanes with it on him.

**uld1's hard-mode phase 2** (`p2rank.py`): first tank death at P2 +47.7 s with Thorim at 84.7% (the five hard-mode pulls before: +57-131 s at
53-76%), DPS alive 19 / 17 / 8 / 8 / 1 at +0 / 30 / 60 / 90 / 120 s, Thorim losing 0.28 / 0.32 / 0.17 / 0.06 %/s. 17 non-tanks died first:
- **Chain Lightning 7.** The opening cast (3:19.8, +11.4 s), Thorim 12.6 yd off the tank spot and moving: corridor DK tank Uldxam took him
  off the balcony (+6.1 s), the main tank's swap taunt walked him to the tank spot (+7.4 s), and Uldxam took him back on threat (+10.4 s,
  no taunt row) from 17 yd south-east after channelling Army of the Dead (3:16.7, 4 s; w23 uld1 too), so the holder stood on the far side
  of him from the tank spot. 8 hops: three melee south, the holder, four melee east; Uldxax, Uldxah, Uldxay dead at 32.7k / 49.1k / 83.1k.
  Then two camp casts: +26.4 s seeded on a camp spot holding a ranged, a melee and a healer (Uldxaw, Uldxax dead), +41.5 s through three
  ranged on one camp spot (Uldxaq, Uldxas). The +11 s opening casts over the 34 phase 2s on disk: no death before window 24, then 3 (uld1)
  and 2 (uld3: eight melee strung between two slots during the drag, no tank in it).
- **Blizzard 6.** Slot 0's Uldxai and Uldxaf (3:39.2-3:45.3): its solved bearing swung 203 → 177 → 153 → 281° in 1.7 s as a zone came, the
  walk to 281° (15 yd round him) came back `wait` for ~5 s behind `avoid aoe`'s combat-priority bookings while both stood in two
  overlapping zones (10.4k/s); Uldxai's Reincarnation stood up in the zone and died 4 s later. Camp healer Uldxad and ranged Uldxak walked
  from home to their shelter (slot 5, orb 1) under the lit cone through two zones with a Volley (3:50.7-3:54.3), and Uldxad's Reincarnation
  died in the zone 0.9 s later. Melee 40 Blizzard ticks for 185k (w23 uld1 55 / 248k, w21 uld3 21 / 102k).
- Frostbolt Volley 2, Lightning Charge 2 (melee, 3:54.3).

**Stop rules:** not polished (no hard-mode kill). Not stuck: rounds 3-16 picked fourteen different causes.

**Failure ranking:**
1. **uld1's hard-mode phase 2 wipe, 32 deaths.** The damage race (rounds 6, 9, 15), lost early: 9 DPS dead by +60 s. Its leaks are the
   queued Blizzard tactic (re-check below), the camps stacked by construction (14 bots on 6 spots) and the opening chain (5 deaths over
   two pulls, new this window). No bug to fix here this round.
2. **uld2 and uld3 missed hard mode** (+24.2, +32.2 s): bugs, fixed below.
3. Chain Lightning in the two normal-mode kills, 3.

**Bug picked: corridor bots flee off the floor and the fall rescue sends them to the arena.**
- Trace (`flees.py`, `sinkport.py`, 36 pulls): 1072 accepted `flee` moves by gauntlet-squad bots in the corridor (~30 a pull, 680 by healers),
  174 dipping under z 411 within 3 s, 71 followed by a teleport into the arena; 47 bots ported from (2216-2218, −274..−296) and
  (2237-2238, −265..−295), 13-22 s each before they re-entered the corridor, in 14 of 36 pulls (w24 2 / 4 / 5 bots). Stationary players
  stand on the floor only at x 2216-2240 at y −276 and 2218-2238 at y −295 (`zgrid_top.py`); right waypoints 1-2 (2217.4, −275.9),
  (2217.9, −295.0) and left 1-2 (2237.2, −275.8), (2236.9, −294.6) sit 1-2 yd inside those edges. Uldzav (w24 uld3): `flee` 0:57.79 from
  (2218.1, −275.9) to (2212.4, −275.9), z 409.8 at 0:58.33, at (2139.9, −262.9) in the arena at 0:59.55, fighting arena adds, back in the
  corridor 13.5 s later.
- Code: `enemy too close for spell` (`RangeTriggers.cpp:14`) fires when the bot's target is within its melee reach and attacking someone
  else, which is every mob the leader tanks on the waypoint the squad shares; `FleeAction` (`MovementActions.cpp:2015`) moves
  `FleeDistance` straight away from it, off the edge. The rescue fires below z 410 within 110 yd of the arena centre, 2 yd under the
  corridor floor (412.1), set against the arena floor (419.5), and teleports to `GetRaidLeaderOnInstance`, the arena's group leader.
- **Classification: bug.** The squad is meant to hold its lane waypoint and walk with the leader; a generic step off the floor that ends 80
  yd back in the arena is no part of it. (Round 7 saw the flee sinks farther south and left them.)

**Second, independent and small: a gauntlet hunter's Revive Pet stalls the squad** (uld2 above). **Bug:** the step hold and the gather
are meant to wait for walkers on a 170 s clock, not for a 9 s cast. The petless roster B hunters are a harness fault (orchestrator: DC
should give them their pets back, or clear the stale `character_pet` row); the hold stands without it, since any hunter reviving between
packs stalls the squad the same way.

**Fix** (Thorim files only, no size, mode or player branch; rules run in bot engines only, so a real player is never held):
- `ThorimGauntletSquadOnClock` (`UldEncounter_Thorim.cpp:2170`): Thorim in combat on his balcony (`ThorimSplitActive`) and the bot in the
  gauntlet squad. `ThorimCorridorFleeHeld` (`:2175`) adds `PastThorimPortcullis`.
- `thorim corridor flee hold` (`UldDefinition_Thorim.cpp:185`): `Block` on `Family::Flee` while `ThorimCorridorFleeHeld`. Its triggers
  (`enemy too close for spell`, a hunter's `enemy too close for auto shot`, 63 of the 1072) fire on a mob attacking the bot itself only when
  it is rooted or frozen, so almost no escape from damage is lost; hunters keep Disengage, which already outranks their flee and in 58
  corridor casts sank no hunter without a flee after it.
- `thorim revive pet hold` (`:186`): `Block` on `revive pet` while `ThorimGauntletSquadOnClock`, from the pull to phase 2, gate included.
  Arena hunters and phase 2 unchanged.
- The rescue itself is unchanged: with the flee held nothing measured still reaches it in the corridor.

`pb-check` passes (syntax over 14 TUs, pblint, codestyle).

**Estimated gain on window 24:** uld2 ~16 s from the hold plus ~5 s at the pack 2 gap, ~173 s against 169.8; uld3 ~8-10 s (pack 1 and the
walk back), ~192 s, still ~22 s late on Runic Barrier and the smash. Hard mode on the pulls without barrier luck.

**Next window should show:**
- No `flee` move by a gauntlet-squad bot past the portcullis between the pull and phase 2 (w24: 28 / 11 / 33), `thorim corridor flee hold`
  veto rows instead; no squad bot teleported from the corridor into the arena (2 / 4 / 5); no corridor squad bot targeting an arena add.
- Roster B (uld2): no `revive pet` cast by its squad hunter before phase 2 (w24: 7, 63 s), `thorim revive pet hold` vetoes; the leader's first
  lead move within ~1 s of the lever; the Colossus pull within ~4 s of the leader reaching the pull line unless a smash flips him.
- Pack 2 opened within ~4-5 s of pack 1's last death where the leader fought pack 1 at waypoint 2 (uld2 9.0, uld3 8.8 s).
- Watch: Iron Ring Guard damage and deaths on corridor ranged and healers, who no longer step out of a tanked mob's reach (Whirling Trip,
  Impale), against window 24's none; a hunter stuck in melee reach of a tanked mob not shooting; a sink from a barrier bail.
- Round 15's checks again (`thorim.unreach`, step moves, held stretches).

**The queued Blizzard question still stands, recommendation yes.** Window 24 uld1 is the third hard-mode pull with it: the same solver swing
(203 → 281° in 1.7 s) and generic `avoid aoe` hops inside overlapping zones, 3 melee deaths, and the ring's escape walk refused `wait`
for ~5 s behind those hops' bookings, which holding `avoid aoe` off ring melee in phase 2 removes. Seen with it, not asked: a camp bot's
shelter walk under the lit cone crosses Blizzard by design, and here it crossed two overlapping zones (~11k/s) with a Volley, two deaths;
reincarnated and soulstoned bots stand up inside the zone that killed them.

**Seen, not picked:** the opening Chain Lightning (above; a candidate if it kills again); the corridor DK tank's Army of the Dead channel
while holding Thorim, the second pull running (shared DK class code); roster B's petless hunters in phase 2 (Uldyaj 8 casts, 65 s), which
the hold leaves to the harness fix.

**Questions for the user:** none new. The Blizzard question stays queued with the recommendation yes.

**User answer (2026-11-24) to the Blizzard question (round 15, re-asked in round 16):** yes. Melee covered by Sif's Blizzard
step straight out past the ring to a point 11 yd clear of every zone and walk back when it fades, and the generic dodge (`avoid
aoe`) is kept off ring melee in phase 2. Round 17 builds it.

## Round 17 (builds the user's Blizzard answer; round 16 merged, no pulls yet)

**Data:** window 24 (build baf47824b with round 15), read in round 16: `tr-20261123-220519-{1,2,3}`, traces
`env/dist/logs/botobs/603_{1,2,3}_thorim_{1795471607,1795471611,1795471614}.ndjson`; report `raidtest.py report --boss thorim
--raid uld --head baf47824b --pulls 10`. Stop rules, verdict and ranking skipped: round 16 has no pulls yet. For the Blizzard, the six
hard-mode phase 2s on disk: w14 uld1 `603_3_thorim_1795427707`, w15 uld1 `603_8_thorim_1795436805`, w19 uld3 `603_5_thorim_1795452388`,
w21 uld3 `603_4_thorim_1795459237`, w23 uld1 `603_1_thorim_1795467529`, w24 uld1 `603_1_thorim_1795471607`, through the new
`thorim.py --blizzard` and a per-slot replay in session scratchpad `thorim_r17/` (`stepsim2.py`: one body per slot at 7 yd/s, zones
from the snapshots' `hz` rows plus the bunny, floor from traced player positions, `westfloor.py`).

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795471607 | wipe 4:58, **hard mode** (phase 2 3:08.4) | phase 2: Thorim melee on a non-tank 10, Chain Lightning 7, Blizzard 6, Thorim melee on a tank 3, Frostbolt Volley 2, Lightning Charge 2, Frostbolt 1, Unbalancing Strike 1 |
| uld2 | 1795471611 | kill 6:10, normal (62565 3:30.0) | phase 2: Chain Lightning 1 |
| uld3 | 1795471614 | kill 6:04, normal (62565 3:18.1) | phase 2: Chain Lightning 2 |

**Ring melee under Blizzard before the change** (`--blizzard` "all" line; ring bot-seconds within the 9.8 yd damage reach, longest
stay, ticks, Blizzard deaths):

| Pull | in a zone | longest stay | ticks | deaths |
|---|---|---|---|---|
| w14 uld1 | 7.6 bot-s | 1.2 s | 0 | 0 |
| w15 uld1 | 19.9 | 5.6 | 13 (46k) | 0 |
| w19 uld3 | 17.9 | 3.3 | 6 (29k) | 0 |
| w21 uld3 | 19.7 | 6.0 | 21 (102k) | 2 |
| w23 uld1 | 50.5 | 10.0 | 55 (248k) | 3 |
| w24 uld1 | 32.3 | 8.7 | 40 (185k) | 3 |

**Change (the user's answer;** Thorim files only, no size, mode or player branch: a real player's melee is never moved, and the step
counts nobody's body):
- `SolveRingBearings` (`UldEncounter_Thorim.cpp`) no longer weighs Blizzard: relax 0 is cone plus 60° separation, relax 1 the cone
  only (`RingBearingClearOfBlizzard` deleted). That relax was the swing onto another slot or the tank side.
- `ThorimRingBlizzardCovered`: the slot point within 11 yd (`ULDUAR_THORIM_RING_BLIZZARD_CLEARANCE`) of a zone or the bunny, or, for
  a bot standing clear more than 3 yd off it, the straight walk there passing one. Each change flips the new probe `thorim.ringstep`
  (`ObsGuidSet`) and drops `ringArrived`, so the walk back takes the 3 yd tolerance (with the 5 yd one a bot 3-6 yd out would stay
  out of reach). The positioning trigger and action stand down for a ring bot while it holds.
- `ThorimRingBlizzardStep`, run by `ThorimSifBlizzardTrigger` / `ThorimSifBlizzardAction` for ring melee at `MOVEMENT_FORCED`: nothing
  while the bot stands clear of every zone and the lit cone (it holds there); else the nearest point 11 yd clear of every zone, out of
  the cone (ring margin), in the arena box, ties to the one nearest the slot point, from
  `FindNearestPositionClearOfHazards` (navmesh-checked): past the ring and 8 yd off both tank spots within 15 yd
  (`ULDUAR_THORIM_RING_BLIZZARD_STEP_RADIUS`), else past the ring within 15, else anywhere within 20
  (`ULDUAR_THORIM_RING_BLIZZARD_LAST_STEP_RADIUS`).
- Rules (`UldDefinition_Thorim.cpp`): `thorim ring aoe hold` blocks `AvoidAoe` for ring melee on the floor in phase 2 (the user's
  "generic dodge kept off"); `thorim ring blizzard step` blocks `Reach` and `Charge` while stepped (else `reach melee` walks the bot
  back into the zone); `thorim movement guard` counts a stepped bot as settled and no longer passes `AvoidAoe`.
- Reader: `thorim.py --blizzard` (and in every report), per Blizzard: each slot point's covered seconds; ring bots within the 9.8 yd
  reach with seconds, stays, longest stay, ticks and damage; deaths; step moves, stepped bot-seconds and those past 9.0 yd of him; the
  walk back from each step's end to within 9.0 yd and ticks on the way. Test `RingBlizzard` in `test_thorim.py`.

**Why the fallbacks.** The literal rule (past the ring and clear of the tank side) found no point for 14-79% of the covered time in the
replay: slot 0 sits south-west of him between the west wall (x ~2100, `westfloor.py`), the tank spots and the trail's corner, and
that replay left melee in zones 18-87 bot-s a pull against 7.6-50.5 as fought. Dropping the tank clearance, then the ring, closes
it. Replay of the built rule, per pull as the table above: in a zone 4 / 2 / 0 / 0 / 6 / 3 bot-s; melee in reach of him 86.1 /
81.0 / 81.3 / 85.6 / 90.5 / 81.6% against 87.5 / 88.3 / 84.4 / 88.3 / 92.2 / 80.1% as fought (up to 7 points less: the uptime the
question priced); walk back p50 0.7-2.5 s, max 4.5 s; 16-50 step orders a pull.

`pb-check` passes (syntax over 16 TUs, pblint, codestyle, botobs tests).

**Next window should show** (hard-mode pulls only; `--blizzard`, `--phase2`):
- `thorim.ringstep` flips for the ring bots of a covered slot within ~0.5 s of the cover, `thorim sif blizzard action` moves by ring
  melee, no `avoid aoe` move by a ring bot in phase 2 (`thorim ring aoe hold` vetoes instead).
- Ring melee in a zone well under 7.6-50.5 bot-s a pull (replay 0-6), longest stay ≤ ~2 s, Blizzard ticks on ring melee from 0-55 toward
  a handful, no ring melee Blizzard death (2-3 in the last three hard-mode wipes).
- Walk back p50 ~1-2.5 s, max ≤ ~5 s, ~0 ticks on the way; stepped bot-seconds past 9.0 yd about the slot's covered seconds.
- Damage: `melee ring` "on Thorim to +100 s" still ~100%, his health lost per second in hard mode no lower than 0.24-0.48 %/s.
- Watch: Chain Lightning on a stepped bot near a tank (the second and third passes drop the tank clearance); a stepped bot held past
  reach after its slot clears (the walk-under test); pets on a covered slot dying (not in the trace: Revive Pet casts in phase 2).
- Normal-mode pulls: no `thorim.ringstep` row, `--blizzard` reads "no Sif Blizzard in phase 2", the ring unchanged.

**Questions for the user:** none new.

**Review (round 17).** The cause holds. In w24 uld1 slot 0's solved bearing went 203 → 177 → 153 → 281° from 3:38.7 to 3:40.4;
from 3:40.5 every positioning walk of Uldxai and Uldxaf came back `wait` behind `avoid aoe` combat bookings while both took 5.0-5.3k
ticks, and Uldxai died at 3:45.3. `--blizzard` gives the before table and a rerun of `stepsim2.py` the built replay figures. The
replay's steps by pass: past the ring and off the tanks 17-44 bot-s a pull, past the ring 1.5-6.9, anywhere 0-1.6. The answer's
wording alone (the first two passes) leaves 10 and 21 bot-s in zones in w21 uld3 and w23 uld1, so the third pass is the one step
beyond the user's yes; it is logged under "Why the fallbacks". No size, mode or player branch; Thorim files only; no comments. Left:
a ring bot holding Thorim takes no step and no longer has `avoid aoe`, but ring melee held him inside a zone 0-0.2 bot-s over the
six pulls. Fixed: the Blizzard trigger ran `TryGetThorimPhase2Spot` (the slot pass over the group, the `thorim.ringspot` note, a
`RingPoint` raycast) every tick for every ring bot in phase 2, normal mode included, where it used to return at once.
`ThorimRingBlizzardStep` now asks whether the bot stands in a zone or the lit cone first; while it holds, the positioning trigger,
which reads the slot every tick anyway, keeps `thorim.ringstep` current. `pb-check` passes.

## Round 18 (window 25: build 3ce456519 with rounds 16 and 17)

**Data:** window 25, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261124-100512-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795514775,1795514771,1795514773}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head 3ce456519 --pulls 10` (its `thorim.py` lines), `postmortem.py --death`, round 7-17
scripts (`budget.py`, `corridor.py`, `leadtl.py`, `leadstop.py`, `pack2.py`, `flees.py`, `sinkport.py`, `revive.py`, `othertgt.py`,
`p2rank.py`, `p2heal.py`, `chain.py`, `sifclock.py`) and new ones in session scratchpad `thorim_r18/` (`vetoes.py`, `steppass.py`,
`mana.py`, `healcasts.py`, `opening.py`, `victims.py`, `swaps.py`, `drag.py`, `units.py`, `dealt.py`, `evadescan.py`) over `snap`,
`move`, `act`, `veto`, `cast`, `aura`, `dmg`, `heal` and `note` rows. For the opening trade: all 37 Thorim phase 2s on disk with a
tank-to-tank swap; for the corridor stall: all 39 Thorim traces with a lever.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795514775 | wipe 6:48, **hard mode** (62507 0:54.2, `thorim.sifjoined`; phase 2 3:14.2 against 3:24.2) | phase 2: Thorim melee on a non-tank 15, Lightning Charge 6, Chain Lightning 5, Thorim melee on a tank 3, Frostbolt Volley 2, Frostbolt 1, Unbalancing Strike 1 |
| uld2 | 1795514771 | wipe 5:13, **hard mode** (62507 0:44.7, `thorim.sifjoined`; phase 2 3:04.7 against 3:14.7) | phase 2: Thorim melee on a non-tank 23, on a tank 3, Frostbolt Volley 2, Unbalancing Strike 2, Lightning Charge 1 |
| uld3 | 1795514773 | kill 5:56, normal (62565 3:14.6, phase 2 3:41.4) | none |

**Round 16 verdict (corridor flee hold, Revive Pet hold): held.** No accepted `flee` by a gauntlet-squad bot between the lever and phase 2
(w24: 28 / 11 / 33), `thorim corridor flee hold` vetoes 25 / 13 / 23 instead; no squad bot teleported from the corridor to the arena (w24:
2 / 4 / 5); no corridor death at all. No Revive Pet cast in any pull (the harness gave roster B its pets back), so its hold never had to
fire. uld2's first lead move came 0.25 s after the lever (w24 6.7 s); the Colossus pull 1.8 / 1.4 / 2.2 s after the leader reached his stop;
pack 2 moved 1.8 / 3.3 / ~3 s after pack 1's last death (w24 uld2 / uld3 9.0 / 8.8 s). Corridor squad bots targeted arena adds only on the
balcony at the jump (uld2 3:00-3:01).

**Round 17 verdict (ring melee step out of Blizzard): the deaths stopped; the fallback never fired.**

| Pull | ring melee in a zone | stays p50 / max | ticks | Blizzard deaths | steps; stepped / out of reach | walk back p50 / max |
|---|---|---|---|---|---|---|
| w25 uld1 (5 Blizzards) | 29.3 bot-s | 2.4 / 3.7 s | 21 (97k) | 0 | 61; 250.5 / 203.1 bot-s | 1.2 / 12.5 s |
| w25 uld2 (3) | 11.4 | 1.2 / 3.9 | 5 (22k) | 0 | 25; 76.9 / 72.7 | 2.0 / 14.0 |
| before: w24 uld1, w23 uld1 | 32.3, 50.5 | max 8.7, 10.0 | 40 (185k), 55 (248k) | 3, 3 | - | - |

- Fallback: every one of the 86 distinct step destinations (`steppass.py`, classified by the bot's and Thorim's snapshot positions) lies
  past the ring, 8 yd or more off both tank spots and within 15 yd: the first pass. The second and third passes (past the ring near a
  tank spot, anywhere within 20 yd) never produced a step, so they cost nothing here.
- No accepted `avoid aoe` move by a ring melee in phase 2 (one `thorim ring aoe hold` veto, uld2). Melee on Thorim to +100 s 100%.
- In a zone 11-29 bot-s against the replay's 0-6: each bot still stands 1-4 s in the zone a passing bunny drops on it before it is clear.
  Ticks 5-21 a pull. The two 12.5 / 14.0 s walk backs are single outliers, not read further.

**Why both hard-mode phase 2s were lost: the healers ran dry and the tanks fell; Thorim was at 26.2% / 56.2%.**

| Pull | first tank death | Thorim then | healer mana then | non-tank deaths before it | Thorim %/s 0-30 / 30-60 / 60-90 / 90-120 / 120-150 s |
|---|---|---|---|---|---|
| uld1 | +195.9 s, Lightning Charge on the holder | 26.2% | 0 / 1 / 1 / 8 | 11: Chain Lightning 5, Lightning Charge 4, Frostbolt 1, Volley 1 | 0.20 / 0.51 / 0.45 / 0.37 / 0.39 |
| uld2 | +96.2 s, Volley on the holder | 56.2% | dead / 1 / 4 / 43 | 2: Thorim's landing swing 1, Volley 1 (the holy paladin) | 0.28 / 0.58 / 0.48 / 0.33 / - |

- **Tank deaths.** uld1: holder Uldxaa (prot paladin) went 100 → dead in 8 s under Thorim melee 35.7k, Blizzard 31.5k (9 ticks: both tank
  spots sat in Blizzard 5) and a 22.9k Lightning Charge, healed 35k; Uldxam (blood DK, struck) 0.7 s later, melee 75.9k and Blizzard 47.1k
  in its last 19 hits. uld2: holder Uldyab (bear) took Thorim melee 70k, Frost Nova 10k and a 7.2k Volley in its last 10 s, healed 46k;
  struck Uldyaa took him next and died 1 s later to two swings (33.3k, 17.3k). Both soulstones died within 2 s. Before the first
  tank death tank intake was 1.90 / 0.88 M: Thorim melee 52 / 43%, Blizzard 25 / 27%, Unbalancing Strike 11 / 12%.
- **The waiting tank's Blizzard.** Reader: holder / waiting 39 hits (124k) / 87 (349k) in uld1, 20 (77k) / 37 (155k) in uld2 (w15-w23
  waiting 45-49 hits, 160-197k). Before the first tank death the waiting tank took 345k / 155k of Blizzard, 82 / 65% of its intake. By
  design: `ThorimSifBlizzardTrigger` refuses both tank roles in phase 2 and the off-tank spot sits 1.0 yd off the bunny's track (round 8,
  the user's spot). Question 1.
- **Mana.** Healers entered phase 2 at 66 / 55% mean (uld1 39-97, uld2 44-67) and burned ~0.35-0.45 points a second each: uld1 34% at +94 s,
  12% at +140 s, 5% at +186 s; uld2 46% at +44 s, then the holy paladin (66% mana, 44.7% health) died at +77.7 s to Frostbolt 10.2k and a
  Volley 11.3k, and the other three stood at 4 / 4 / 46% by +89 s. Overheal ran 10-16k/s against 20-25k/s effective in uld1. Mana Tide
  at +2 s (uld1) and +63 s (uld2); both uld2 priests had spent Divine Hymn on the start pack (0:04.6, 0:06.8). Class healing code, shared.
- **Thorim's health per second against the clock.** Berserk is phase 2 + 5 min; the binding clock is the mana wall, +96 s (uld2) and
  +196 s (uld1). A kill before it needs 1.04 / 0.51 %/s on average; the raid managed 0.40 / 0.36, 0.46-0.59 at 119-154k/s of DPS output
  once every DPS was on him (+35 s on) and 0.20-0.28 in the first 30 s. Per point of damage the hard-mode Thorim is ~1.4x tougher than the
  normal one: uld3 lost 0.70-0.99 %/s at 128-181k/s of the same output (`opening.py`). uld1's 26.2% at the first tank death is the lowest
  since window 12's 15% (w14-w24: 53-85%); its first 30 s and its 11 early deaths are the margin.

**Why uld3 reached Thorim at 3:41: a 21 s corridor stall on two guards that evaded every hit.** Lever to phase 2 196.6 s against the
169.7 s budget (+26.9 s); corridor trash 71.2 s (uld1 / uld2 39.3 / 43.5 s). From 1:14.0 to 1:35.4 Iron Ring Guard 5cd stood 2.3 yd from
warlock Uldzav at (2242.1, −310.1), hitting him, at 91% then regenerating to 100% at 1:20.3, and guard 5cb on his pet regenerated 81 →
100% at 1:28.7; the nine squad non-healers attacked 5cd (Mortal Strike and Sunder Armor rows `OK` on its guid) and dealt 0-11k per 2 s
against 30-55k before (`dealt.py`). The Runic Smash lane dodge (`thorim runic smash action`, 1:10.5) had walked Uldzav onto the left lane's
waypoint `ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_10_YARDS_1` (2242.12, −310.15), arriving 1:15.7, and he stood there until the next dodge at 1:34.5;
5cd then followed and died in 14 s; his felguard Flaadhun held 5cb. That is the cannot-reach evade of round 15 on a corridor mob
(`ChaseMovementGenerator` → `SetCannotReachTarget`, hits evade, regen 5 s later), though bots stood on that waypoint in many pulls before.
Once in 39 traces (`evadescan.py`: no other corridor guard held 8 s or more without losing health). Not fixed; without it uld3 would still
have been ~7 s late (to-Colossus 14.5 s, Honor Guards + Giant 50.3 s).

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 170.0 / 169.8 / 169.7 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w25 uld1 | 0.0 | 13.1 | 39.3 | 11.2 | 19.7 | 4.6 | 52.5 | 19.7 | 160.0 | made by 10.0 |
| w25 uld2 | 0.15 | 14.6 | 43.5 | 11.4 | 22.0 | 3.0 | 42.0 | 23.2 | 159.8 | made by 10.1 |
| w25 uld3 | 0.25 | 14.2 | 71.2 | 14.5 | 21.7 | 3.5 | 50.3 | 21.2 | 196.6 | +26.9 |
| w24 uld1 / 2 / 3 | 0.15-0.37 | 12.5-21.6 | 41.8 / 39.3 / 62.7 | 13.0 / 29.7 / 9.8 | 18.3 / 20.2 / 32.5 | 4.3-5.6 | 47.3 / 55.7 / 54.0 | 22.4-23.9 | 160.9 / 194.0 / 201.8 | made by 8.9 / +24.2 / +32.2 |

**Phase 2 timelines.**
- uld1 (from 3:14.2): main tank Uldxaa picks him up at +0.3 s and has him on the tank spot by +5 s; the first Unbalancing Strike lands
  ~+8 s; corridor tank Uldxam, mid-jump 41 yd out, takes him with Dark Command at +10.4 s (below); Lightning Charge kills two corridor
  melee chasing him at the balcony foot at +15.9 s (54-59% after Sif's Frost Nova), a Frostbolt a ranged at +16.6; he is back on the
  spot at +23 s. Volley + Frostbolt kill a ranged at +58 s; a Chain Lightning at +87 s hops 8 times and its last three hops kill three
  melee on one slot point 8.0 yd from the holder (59k, 82k, 117k); Lightning Charge kills two ranged on a shelter walk slowed by the Volley
  at +136 s; a chain through a healer and a ranged stacked on one camp spot kills both at +163 s; the tanks fall at +196 s.
- uld2 (from 3:04.7): Thorim's landing swing kills ranged Uldyaj at +3.2 s; the main tank's pickup leaves him 24-27 yd off the tank spot
  to +6 s; corridor tank Uldyab Growls him from the balcony 43 yd out at +7.0 s and he is back at +15.6 s; the holy paladin dies at
  +77.7 s; the tanks at +96-97 s; the raid by 5:13.

**Stop rules:** not polished (no hard-mode kill). Not stuck: rounds 3-18 picked sixteen different causes; rounds 16 and 17 held.

**Failure ranking** (64 deaths, all in the two hard-mode phase 2s):
1. **The hard-mode race at the mana wall**, 2 wipes (51 of the deaths after the first tank death). Not a bug as a whole (rounds 6, 9,
   15, 16); its leaks: the waiting tank's Blizzard (question 1), the opening below, 11 early non-tank deaths in uld1.
2. **The opening swap drag** (bug, fixed below): in every pull of this window; 2 of uld1's early deaths, and 0.20-0.28 %/s over the
   first 30 s against 0.46-0.58 after.
3. **Chain Lightning** 5 (uld1): a slot point 8.0 yd from the holder (the ring anchor's angle-only gap the boss doc names) and two ranged
   on one camp spot. **Lightning Charge** on two shelter walkers under the Volley slow (the doc's uncapped shelter run). Not picked.
4. **uld3 missed hard mode** by 26.9 s: the one-off corridor evade above.

**Bug picked: the corridor tank answers the first Unbalancing Strike from the balcony and drags Thorim off the tank spot.**
- Trace (`victims.py`, `swaps.py`, `drag.py`): in all three pulls the first tank-to-tank trade came at +7.0 / +10.4 / +8.7 s from the
  corridor tank 41-43 yd off the tank spot at z 429-433 (on the balcony or mid-jump), and Thorim followed it to the balcony foot, 28.5-36.3 yd
  off the tank spot, until walked back at +15.1-23.0 s. Uldxam's rows: `thorim unbalancing strike swap action` `OK` at +8.1 s (z 435,
  `Attack`), +9.2 s and +10.4 s, the last casting Dark Command 56222 on Thorim. Over the 37 phase 2s on disk with a swap, **32** opened
  with this trade (+6.7 to +13.8 s, the taker 37-44 yd off the tank spot; Thorim 16-36 yd off it within 8 s, back at +11-28 s), losing
  0.10-0.39 %/s from the drop until back against 0.46-0.92 over the next 30 s (one untouchable pull aside); deaths during it: w25 uld1 2
  (Lightning Charge on melee chasing him), w24 uld3 2 (Chain Lightning through melee strung along the drag). Since round 8, of the 168
  other swaps 149 came from within 1 yd of the off-tank spot, 15 more from within 7.4 yd of the tank spot, and four from 13-23 yd (three
  corridor tanks still walking in at +13-20 s, one at +111 s).
- Code: `ThorimUnbalancingStrikeSwapTrigger::IsActive` (`UldTriggers_Thorim.cpp:254`) checked roles, the partner's strike and its own, never
  where the bot stood; `ThorimTakeBossAction::Execute` (`UldActions_Thorim.cpp:513`) then `Attack`s and taunts from there. The pickup trigger
  (`:293`) has the floor gate the swap lacked, and the boss doc's design is a trade between two fixed spots 3.5 yd apart that moves him
  inside the ring's 5 yd reposition tolerance.
- **Classification: bug.** The swap is meant to trade him at the tank spots; a taunt from the balcony is the drag the fixed spots exist to
  prevent.

**Fix** (Thorim files only, no size, mode or player branch): `ThorimUnbalancingStrikeSwapTrigger` fires only for a bot within
`ULDUAR_THORIM_SWAP_TANK_SPOT_RADIUS` (8 yd, exact 2D) of the tank spot (`UldTriggers_Thorim.cpp:284`, header `:129`). The struck holder keeps
him until the corridor tank lands and walks in (~25-33 yd from its landing, ~4-5 s), inside the strike's 15 s; the action is unchanged. The
radius keeps every swap since round 8 but the balcony and walk-in ones, including a main tank's taunt back toward the spots from 6.1-7.4 yd.
A real tank holding him is answered the same way; a human waiting tank is never moved. Reader: `thorim.py --phase2` prints a new `opening`
line: the first trade's time, the taker's distance off the tank spot, his farthest from it over the next 8 s, and health lost per second
over the first 30 s (w25: +10.5 s, 41.3 yd, 31.5 yd, 0.20 / +7.0 s, 43.4, 36.3, 0.28 / +8.8 s, 43.1, 28.5, 0.44). Test in `test_thorim.py`.
Not addressed: a corridor tank taking him on threat without a taunt (w24 uld1, +6.1 s, after Army of the Dead).

`pb-check` passes (syntax over 14 TUs, pblint, codestyle, botobs tests).

**Estimated gain:** the drag cost ~5-13 s at 0.10-0.39 %/s against ~0.45: about 2-4% of Thorim's health a hard-mode pull (5-9 s of the
race), plus the melee it killed. Alone it would not have saved uld1 (23.1% at the wipe).

**Next window should show:**
- `opening` line: the first trade's taker within 8 yd of the tank spot in every pull (w25 41-43 yd), Thorim no farther than ~8-10 yd off
  it in the 8 s after (28.5-36.3 yd), the first trade ~+13-18 s (+7-10.5 s now), health lost over the first 30 s up from 0.20-0.28 %/s in
  hard mode (0.44 normal).
- `trades`: strike to swap max up to ~8-10 s for the first strike only, 0 unanswered; no `thorim unbalancing strike swap action` row from a
  bot above z 429.6.
- No death in the first 25 s of phase 2 from Lightning Charge or Chain Lightning on melee chasing him.
- Watch: the first-strike holder's health between +8 s and the swap (no tank death before +47 s on record); a corridor tank that lands and
  never walks in (the strike then goes unanswered); a threat drag without a taunt (w24 uld1).
- Rounds 15-17's checks again (`thorim.unreach`, flee and Blizzard vetoes, `--blizzard`).

**Questions for the user** (tactic, not built):
1. **The waiting tank steps out of Sif's Blizzard while it still carries Unbalancing Strike.** It is excused from every Blizzard dodge in
   phase 2 and its spot sits 1.0 yd off the bunny's track, so it took 345k / 155k of Blizzard before the first tank death (82 / 65% of its
   intake; uld1's 87 hits for 349k). A struck tank cannot take him back for the strike's 15 s and the next strike comes 20 s after the last,
   so stepping 11 yd clear of a zone during those 15 s and walking back for the swap costs the hold nothing. Recommended: yes.

**Seen, not picked:** the corridor guards' cannot-reach evade (uld3, above; a candidate if it recurs: the bot a corridor mob cannot reach
steps so the chase re-paths, as round 15's Thorim step does); Chain Lightning through a ring slot point 8.0 yd from the holder (uld1 +87 s, 3
deaths); two healers and two ranged stacked on single camp spots (uld1 +163 s); priests spending Divine Hymn on the start pack (shared).

**Review (round 18).** The cause holds. The `opening` line reproduces the three w25 figures; Uldxam's swap action rows in uld1 are `OK` at
+8.1 / +9.2 / +10.4 s. Over the on-disk phase 2s, 33 of 37 opening trades had the taker past 8 yd (w24 uld1's threat take among them). Of the
280 `OK` swap action rows in phase 2, 223 came from within 8 yd of the tank spot (149 on the off-tank spot) and 57 from past 10, none from
8-10, so the radius has no near miss. The corridor tank landed at +5.6-13.2 s against the first strike at +6.4-8.0 s, leaving ~30 yd to walk
inside the strike's 15 s. One code path for every size, mode and raid: the waiting tank stands on the fixed off-tank spot, under a human holder
too. Fixed: the boss doc's "~1.4x less health per point of damage" in hard mode is 62565's −30% maximum health on the normal-mode Thorim
(1/0.7 = 1.43), already under "Hard mode changes what a trace means", so the clause is dropped. `pb-check` passes.

**User answer (2026-11-24) to round 18's question:** not approved. The user fears Chain Lightning hopping from the stepped-out waiting tank
onto other players and is unsure the step is worth it. Round 19 measures that risk instead and builds nothing for it.

## Round 19 (window 26: build e834a2708 with round 18)

**Data:** window 26, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261124-115845-1` (uld1), `-2` (uld2),
`-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795521579,1795521585,1795521588}.ndjson`, read through `raidtest.py report
--boss thorim --raid uld --head e834a2708 --pulls 10` (its `thorim.py` lines), round 7-18 scripts (`budget.py`, `leadstop.py`, `leadtl.py`,
`barrier.py`, `sifclock.py`, `p2rank.py`, `mana.py`, `chain.py`, `victims.py`, `vetoes.py`) and new ones in session scratchpad `thorim_r19/`
(`botrows.py`, `opencasts.py`, `taunts.py`, `strikes.py`, `loose.py`, `stacks.py`, `bridge.py`, `clstep.py`, `clspan.py`, `clfloor.py`,
`spellrow.py`) over `snap`, `act`, `cast`, `aura`, `dmg`, `move`, `veto` and `note` rows. For the taunts: all 40 Thorim phase 2s on disk. For
the waiting tank's step: the four hard-mode phase 2s of windows 25-26 (`603_1_thorim_1795514775`, `603_2_thorim_1795514771` and the two
above). Spell data from `mod-spell-tweaks/data/dbc-reference/spell.reference.csv` and the core.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795521579 | wipe 6:10, **hard mode** (62507 0:48.2, `thorim.sifjoined`; phase 2 3:05.8 against 3:18.2) | phase 2: Thorim melee on a non-tank 18, Chain Lightning 7, Thorim melee on a tank 3, Frostbolt Volley 2, Dark Rune Champion Whirlwind 1, Lightning Charge 1, Unbalancing Strike 1 |
| uld2 | 1795521585 | kill 5:50, normal (62565 3:27.3, phase 2 3:38.4) | phase 1: Runic Colossus Smash 62339 on a gauntlet healer (2:19.0, the Colossus at ~20%) |
| uld3 | 1795521588 | wipe 6:34, **hard mode** (62507 0:45.7, `thorim.sifjoined`; phase 2 3:06.2 against 3:15.7) | phase 2: Thorim melee on a non-tank 19, Chain Lightning 5, Thorim melee on a tank 4, Lightning Charge 2, Blizzard 1, Frostbolt Volley 1 |

**Round 18 verdict (the swap fires only within 8 yd of the tank spot): held for the swap; uld1's drag came from a class taunt.**
- No `thorim unbalancing strike swap action` taunt from past the gate in any pull (`taunts.py`). uld2 and uld3 opened with the swap from
  7.6 / 8.4 yd (snapshot lag on a walking taker) at +14.2 / +15.6 s, Thorim no farther than 5.9 / 5.7 yd off the tank spot (w25: 41-43 yd,
  28.5-36.3 yd). uld3's first strike (+6.9 s) was answered at +15.4 s by the corridor tank walking in from 45.8 yd, the holder 53 → 71%.
  No Lightning Charge or Chain Lightning death in the first 25 s of any phase 2. Health lost over the first 30 s: 0.26 / 0.37 %/s hard mode
  (w25 0.20 / 0.28), 0.58 normal (w25 0.44).
- **What took him 25.3 yd off in uld1:** at +6.2 s Thorim flicked onto the mage Uldxag for one snapshot. The holder Uldxaa answered with
  Righteous Defense from 2.6 yd off the tank spot (+6.30 s), but the corridor DK tank Uldxam, mid-jump at (2138, −283, z 427.6), 40.5 yd off
  it, had already cast Dark Command (+6.28 s) from its class `lose aggro` trigger (`BloodDKStrategy.cpp:134`, act `dark command` rel 23 =
  `ACTION_HIGH + 3`), no Thorim node involved. Thorim was on him from +7.8 s, 24.8 yd off the tank spot by +9.8 s, back at +14 s. The first
  Unbalancing Strike (+7.0 s) came after it. Not a threat take.
- Over the 40 phase 2s on disk, 5 opened this way: a corridor tank's class Dark Command or Growl from the balcony or mid-jump, 38-45 yd off the
  tank spot, while Thorim was on a non-tank (w18 uld1, w23 uld2, w24 uld1, w24 uld2, w26 uld1), dragging him 14-41 yd off it in the next 8 s.
- Code: `ThorimTauntWouldSteal` (`UldDefinition_Thorim.cpp:56` at e834a2708), the `thorim taunt guard` `Block` on `Family::Taunt`, held a
  class taunt only while Thorim's victim was another tank. The swap and pickup taunt through `DoSpecificAction` (`Engine::ExecuteAction` applies
  no multiplier), so the guard never touched them, and round 18's gate never touched the class taunt.

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 169.8 / 170.0 / 169.5 s):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w26 uld1 | 0.18 | 15.2 | 38.7 | 8.0 | 20.5 | 3.3 | 47.2 | 24.5 | 157.4 | made by 12.4 |
| w26 uld2 | 0.03 | 14.2 | 42.3 | 13.7 | 32.7 | 6.6 | 48.3 | 23.3 | 181.1 | +11.1 |
| w26 uld3 | 0.49 | 15.6 | 42.8 | 11.5 | 21.4 | 3.2 | 43.5 | 21.9 | 160.0 | made by 9.5 |
| w25 uld1 / 2 / 3 | 0.0-0.25 | 13.1-14.6 | 39.3 / 43.5 / 71.2 | 11.2 / 11.4 / 14.5 | 19.7 / 22.0 / 21.7 | 3.0-4.6 | 52.5 / 42.0 / 50.3 | 19.7 / 23.2 / 21.2 | 160.0 / 159.8 / 196.6 | made by 10.0 / 10.1 / +26.9 |

**Why uld2 reached Thorim at 3:38** (11.1 s past Sif's deadline, 23.7 s behind uld1's lever-to-phase-2): **Runic Barrier** at +10.1 s with the Colossus at 75% (`barrier.py`;
uld1 at 7%, uld3 at 41%), so he took 32.7 s against 20.5 / 21.4 (+11-12 s); a **Runic Smash lane flip** at 1:35.7 walked the leader from the
right lane's waypoint across ~26 yd to the left one and down it, so trash end to his Colossus stop took 13.2 s against 6.3 / 9.7 (+3.5-7 s); the
ramp 6.6 s against 3.2-3.3. Both are the luck rounds 15-18 named; uld2's pack also died at 0:37.2, 9.0-11.5 s later than the others, which Sif's
clock (62507 at pack death + 20 s) does not count. Its one death: the gauntlet healer Uldyaf to the Colossus' Smash 62339 (26.9k) at 2:19.0.

**Why both hard-mode phase 2s were lost: the tanks fell at +133.4 / +136.7 s with Thorim at 41.6 / 40.1%** (`p2rank.py`, `strikes.py`,
`mana.py`, `stacks.py`):

| Pull | first tank death | Thorim then | healer mana at P2 / then | non-tank deaths before it | Thorim %/s 0-30 / 30-60 / 60-90 / 90-120 / 120-150 s | DPS alive +0 / +60 / +120 |
|---|---|---|---|---|---|---|
| uld1 | +133.4 s, blood DK Uldxam, 5.6 s into its hold | 41.6% | 52 / 57 / 51 / 59 → 30 / 1 / 34 / 45 | 4: Champion Whirlwind, Lightning Charge, Volley, Chain Lightning | 0.26 / 0.51 / 0.47 / 0.47 / 0.48 | 19 / 19 / 18 |
| uld3 | +136.7 s, bear Uldzab, 9.0 s into its hold | 40.1% | 93 / 80 / 95 / 60 → 26 / 30 / 53 / 23 | 6: Chain Lightning 3, Volley, Blizzard, Lightning Charge | 0.36 / 0.50 / 0.47 / 0.42 / 0.46 | 19 / 19 / 17 |

- **Tank deaths.** Every later Unbalancing Strike up to the first death was answered by the swap within 0.1-0.3 s, the struck tank on the
  tank spot and the taker on the off-tank spot (the first: uld1 by the drag at +0.8 s, uld3 at +8.5 s by design). Thorim's landed swings on the tanks grew from 7-8 a 30 s at median
  7.8-9.0k (+0-30 s) to 23-24 at 14.3-17.8k (+120-150 s), 2 → 11-12k/s of melee alone. The dying tank took 108k / 145k in its last 10 s
  (Thorim melee 77k / 120k) against 57k / 84k healed. Tank intake from phase 2 to the first death 1.16 / 1.22 M: Thorim melee 54-55%,
  Blizzard 22-23% (the waiting tank 175k / 192k of it), Unbalancing Strike 8-13%, Volley 7-8%. Both soulstones died within 3-5 s; the other
  tank held 22 / 40 s more.
- **Mana** was not dry this time (w25: 0-8% at the first tank death): 28 / 33% mean, one priest at 1%. Healing throughput on the holder at
  Thorim's late stacks is the limit.
- **Thorim's health per second.** To finish him by the first tank death the raid needed 0.73-0.75 %/s from the landing; it dealt 0.44 on
  average and 0.42-0.51 per 30 s from +30 s on, with 19 DPS alive to +90 s in both. The raid lived longer than in window 25 (4 / 6 non-tank
  deaths before the tanks, w25 uld1 11) and the tanks fell later than uld2's +96 s, but earlier than uld1's +196 s.
- **Not a bug as a whole:** the hard-mode race of rounds 6, 9, 15, 16 and 18 on ilvl 226 rosters (the user's Q1 answer, stop rule waived).

**Phase 2 timelines.**
- uld1 (from 3:05.8): Uldxaa picks him up +0.3 s (Hand of Reckoning +3.2 s) and has him near the tank spot by +6 s; the flick and Uldxam's
  Dark Command above, Thorim dragged to 24.8 yd off and back by +14 s; swaps every ~20 s; a Champion's Whirlwind kills a ranged +22 s,
  Lightning Charge a melee +46 s, a Volley a ranged +78 s, a chain through two camp spots a ranged +102 s; Thorim 44% at the +127.8 s swap;
  Uldxam dies +133.4 s, its soulstone +138.6 s, Uldxaa +160.3 s; a chain seeded on slot melee runs into a camp spot of two ranged and a healer
  at +162.4 s (8 hits, 5 dead); Uldxaa's soulstone dies +167.9 s; the raid by 6:10.
- uld3 (from 3:06.2): Uldzaa picks him up +0.5 s; first strike +6.9 s, corridor tank Uldzab swaps from 8.4 yd at +15.4 s; Blizzard and a Volley
  kill a camp healer and a ranged at +44.9 s; one chain kills two melee at +101.8 s (below); Uldzab dies +136.7 s, its soulstone +139.7 s,
  Uldzaa +179.7 s and +194.4 s; the raid by 6:34.
- uld2 (normal, from 3:38.4): no death; Thorim 0.58 %/s over the first 30 s, 0.76 over the phase.

**Stop rules:** not polished (no hard-mode kill; uld2's kill is normal mode). Not stuck: round 18 and round 19 both pick the opening drag, by two
different code paths (the swap action, then the class taunt); round 18's half held.

**Failure ranking** (66 deaths, 65 in the two hard-mode phase 2s):
1. **The hard-mode race**, 2 wipes, 51 deaths after the first tank death. Not a bug (above).
2. **Chain Lightning**, 12: 4 before the tanks fell (uld1 1 through two camp spots; uld3 3, one cast killing two melee), the rest in the
   collapse, 5 of them one cast through a stacked camp spot (accepted by construction, boss doc). Not picked (below).
3. **The opening drag by a class taunt** (bug, fixed below): uld1, and 5 of 40 phase 2s on disk; 0.26 %/s over uld1's first 30 s against uld3's
   0.37, ~3% of Thorim, no death this window.
4. Lightning Charge 3, Volley 3, Blizzard 1 (a camp healer), Champion Whirlwind 1; uld2's Colossus Smash 1.

**Bug picked: a tank's class taunt drags Thorim off the tank spot from the balcony.**
- **Classification: bug.** The tanks trade him between two fixed spots (boss doc), round 18 gated the swap action on that, and the guard exists
  to stop class taunts fighting the encounter for him; a `lose aggro` Dark Command from 40 yd is the drag both meant to prevent.
- **Fix** (Thorim files only, no size, mode or player branch): `ThorimAtTankSpots` (`UldEncounter_Thorim.cpp`, header next to
  `ThorimTankSpotNeedsMove`): within `ULDUAR_THORIM_SWAP_TANK_SPOT_RADIUS` (8 yd, exact 2D) of the tank spot. The swap trigger uses it in place
  of its inline test (`UldTriggers_Thorim.cpp`). `ThorimTauntWouldSteal` still blocks every class taunt while another tank holds him, and now
  also one from a bot outside `ThorimAtTankSpots` while he is on a non-tank or on nobody. The holder and the waiting tank on their spots keep
  their class taunts; a far tank still takes him through Thorim's own pickup (the anchor tank whenever it stands on the floor, and a dead
  anchor's partner is re-elected anchor), which taunts through `DoSpecificAction` and no `Block` reaches. A human tank is never held (rules run in bot engines).
- Replayed on the 40 phase 2s (`taunts.py`): of the class taunts cast on Thorim, the rule holds the five balcony ones and one more, a main
  tank's Righteous Defense from 11.4 yd at +3.9 s with him on a melee (w13 uld1, where its pickup ran as well). A Death Grip from 31.3 yd with
  Thorim already on the caster (w12 uld1 +180.8 s) passes, as before. Every other class taunt came from within 3.5 yd of the tank spot.
- Boss doc: the taunt guard paragraph and the step measurement below (`/compact-docs-writer`, +166 words).

`pb-check` passes (syntax over 14 TUs, pblint, codestyle).

**Next window should show:**
- `opening` line: the first trade's taker within 8 yd of the tank spot in every pull, Thorim no farther than ~8-10 yd off it over the next 8 s.
- `thorim taunt guard` veto rows on a class taunt (`dark command`, `growl`, `taunt`, `hand of reckoning`, `righteous defense`, `death grip`) from a
  corridor tank in the first ~15 s; no class taunt cast on Thorim by a tank past 8 yd of the tank spot (`taunts.py`).
- Thorim on a non-tank with a tank up for no longer than ~1-2 s at a time (reader's "on a non-tank with a tank up": 3.6 / 7.2 s now, mostly the
  landing and the collapse), answered by the holder's class taunt or the pickup.
- Watch: a non-tank held past ~3 s while the only living floor tank stands past 8 yd of the tank spot and is not the anchor tank (the pickup's
  off-tank branch needs the group's main tank gone).
- Rounds 15-18's checks again: `thorim.unreach` (0 spans this window), corridor flee vetoes (24 / 27 / 19, no accepted flee), ring Blizzard
  (no ring melee Blizzard death; 9.8 / 14.6 bot-s in a zone, 3 / 10 ticks).

**The waiting tank's Blizzard step (the user's Chain Lightning concern), measured, not re-proposed.**
- **Spell data.** 64390 (25-man; 62131 at 10) `EffectChainTargets` 8: the target plus 7 hops, each the unhit body nearest the last victim, with
  LOS, at `EffectChainAmplitude` **×1.5** a hop (5k → ~85k by the eighth). Hop range: `spell_jump_distance` **5.0** (`2026_03_11_00`, over the
  core's magic-chain default of 10) tested by `IsWithinDist`, which adds both bodies' combat reach: **8.0 yd** between two players (1.5 each), **8.9 yd**
  when both carry Heroism or Bloodlust (+30% scale), pets by their own reach. The seed is `SelectTarget(Random, 0)` over his whole threat list,
  tanks included, every 15 s (`boss_thorim.cpp:737-740`).
- **When the step would fire.** Every Sif sweep in these four hard-mode phase 2s covered the off-tank spot (within 11 yd of a zone or the bunny):
  13 spans of 11.4-12.6 s, the waiting tank struck for 43-100% of each. 7 of the 23 Chain Lightning casts with a tank pair landed inside one.
- **At each of those 7 casts** (`clstep.py`, bodies at the landing, cast + 500 ms): the nearest point 11 yd clear of every zone and the bunny, on
  the floor and out of the lit cone, lay 8.5-9.0 yd east of the off-tank spot (once 0.5 yd), between the tank spot and Thorim. There the waiting
  tank would stand **3.5-6.4 yd from the holder, 6.1-7.4 from the nearest ring melee (11.9 once), 16.1-25.2 from the nearest camp player and
  2.5-4.7 from the nearest pet (9.3 once)**: inside the 8 yd hop of some body at all 7. A point also out of hop range of every player and pet
  existed at all 7, but **15.5-18.8 yd out** (4.9 once; at 8.9 yd 16.4-24.6, 5.8 once).
- **Over the whole span** (`clspan.py`, a fixed point that stays 11 yd clear of every zone and out of the cone the whole time): only **3 of 13**
  spans had one that also stayed out of 8.0 yd of every player and pet throughout (16.3-19.6 yd out), **1 of 13** at 8.9 yd; the best fixed
  point's smallest gap to a body over a span was 5.5-10.7 yd (p50 6.9).
- **Answer:** no step point stays out of hop range of everyone. The nearest clear point puts the tank 2.5-7.4 yd from a pet, ring melee or the
  holder at every cast; a far point exists at a cast instant, 15.5-18.8 yd out, but holds for a whole sweep in 3 of 13 (1 under Heroism). Not
  re-proposed. The tax stays: 175k / 192k of Blizzard on the waiting tank before the first tank death here (Blizzard 22-23% of all tank intake).

**Seen, not picked:**
- **A lit-orb cone pushing a ring slot into another's hop range.** uld3 +101.2 s: slot 1's solved bearing went 315 → 271° (relax 1, cone only,
  separation dropped), its three melee walked to (2113.3, −265.6), 6.7-7.1 yd from slot 0's bodies at (2107.2, −262.8), and the Chain Lightning
  that comes with each orb (+101.8 s) ran 6 hits across both slots, killing Uldzaj (38k) and Uldzag (62k). A candidate if ring chain deaths recur.
- Thorim flicking onto a non-tank in the first seconds of phase 2 (uld1 +6.2 s onto a mage): threat right after the pickup taunt (boss doc,
  "Thorim's threat table is empty at the phase change"); the holder answered it in 0.1 s.
- uld2's corridor: Runic Barrier at 75% and a lane flip, luck as in rounds 15-18.

**Questions for the user:** none new. The waiting tank's step is not re-asked (above).

**Shared code touched:** none (Thorim files only).

**Review (round 19).** The cause holds. Uldxam's uld1 rows: generic `dark command` `OK` at +6.28 s (rel 23, `BloodDKStrategy.cpp:134`),
56222 on Thorim, Thorim on the mage, no Thorim node; the other four balcony casts are class taunts too (w24 uld1's a generic `dark command`
0.24 s after a `thorim dps priority action` row). Fixed: **the anchor tank keeps its class taunts past 8 yd.** The pickup's
`DoSpecificAction("taunt spell")` runs no alternative, so with that spell on cooldown the class fallback is the anchor's only answer. w13
uld1 (`603_4_thorim_1795381228`): Thorim sat on two melee from the landing to +3.9 s; the pickup ran at +0.04 s and `FAILED` at +0.26 s and
not again ("where its pickup ran as well" above is not borne out); Hand of Reckoning and Righteous Defense were `IMPOSSIBLE` at +2.3 s; the
anchor's Righteous Defense at +3.87 s, target Thorim, 10.0-11.4 yd off the tank spot, took him back. Round 19's rule held that cast until the
anchor was inside 8 yd (+4.4 s); anchors walk in at ~4.4 yd/s (26.4 → 7.7 yd in 4.3 s there), so from a 20-31 yd pickup the hold could
last 3-5 s. The anchor is a bot on the floor and keeps the role while eligible, so the five balcony casters (corridor tanks, never anchor
there) stay held; replayed on the 40 phase 2s the rule now holds those five and nothing else. One code path for every size, mode and raid.
Next window: no `thorim taunt guard` veto row from the anchor tank. `pb-check` passes.

## Round 20 (window 27: build 0687fa6a4 with round 19)

**Data:** window 27, one pull per pool, all valid (`start: step`, no DC veto row inside a pull): `tr-20261124-133001-1` (uld1),
`-2` (uld2), `-3` (uld3); traces `env/dist/logs/botobs/603_{1,2,3}_thorim_{1795527054,1795527062,1795527064}.ndjson`, read through
`raidtest.py report --boss thorim --raid uld --head 0687fa6a4 --pulls 10` (its `thorim.py` lines), `postmortem.py --death`/`--bot`/`--probes`,
round 7-19 scripts (`budget.py`, `sifclock.py`, `barrier.py`, `p2rank.py`, `mana.py`, `healcasts.py`, `strikes.py`, `stacks.py`, `chain.py`,
`taunts.py`, `vetoes.py`, `leadtl.py`, `colpos.py`) and new ones in session scratchpad `thorim_r20/` (`hmall.py`, `opening.py`, `pickup.py`,
`landing.py`, `botacts.py`, `tguard.py`, `guardveto.py`, `lastheals.py`, `tankbuffs.py`, `tankcds.py`, `stepchain.py`, `bridgecause.py`,
`stepsim3.py`) over `snap`, `act`, `move`, `veto`, `cast`, `aura`, `dmg`, `heal` and `note` rows. For the race: all 15 hard-mode phase 2s on
disk (windows 12-27); for the landing pickup: all 43 phase 2s.

| Pool | Pull | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | 1795527054 | wipe 5:46, **hard mode** (62507 0:54.8, `thorim.sifjoined`; phase 2 3:16.0 against 3:24.8) | phase 2: Thorim melee on a non-tank 14, Chain Lightning 6, Frostbolt Volley 3, Lightning Charge 3, Blizzard 2, Thorim melee on a tank 2, Unbalancing Strike 2, Frost Nova 1 |
| uld2 | 1795527062 | wipe 6:04, **hard mode** (62507 0:44.9, `thorim.sifjoined`; phase 2 3:03.0 against 3:14.9) | phase 2: Thorim melee on a non-tank 17, Lightning Charge 6, Thorim melee on a tank 4, Frostbolt Volley 2, Chain Lightning 1, Unbalancing Strike 1 |
| uld3 | 1795527064 | kill 5:41, normal (62565 3:20.0, phase 2 3:27.1) | none |

**Round 19 verdict (a class taunt from past 8 yd of the tank spot held while he is on a non-tank or nobody, anchor exempt): held, and
nothing tried it.** No class taunt on Thorim from a tank past 8 yd in any pull (`taunts.py`; past 8 yd only the swap action from 8.3-8.9 yd,
snapshot lag on a walking taker, and uld3's pickup Hand of Reckoning from 20.6 yd). `opening`: first trade +15.5 / +12.6 / +12.5 s, Thorim no
farther than 4.1 / 8.1 / 8.2 yd off the tank spot over the next 8 s (w26 uld1 24.8). All 34 `thorim taunt guard` veto rows came from the
older branch (another tank holds him, or the swap in the same snapshot, `guardveto.py`); none from the new one and none from a corridor tank:
no flick onto a non-tank happened during the jump. Thorim on a non-tank with a tank up 4.2 / 2.1 / 1.0 s, nearly all of it the landing (below).
Health lost over the first 30 s 0.31 / 0.37 %/s hard mode (w26 0.26 / 0.37), 0.55 normal. Rounds 15-18: `thorim.unreach` 0 spans; corridor
flee vetoes 17 / 14 / 15, one accepted flee by an arena bot; no `avoid aoe` by ring melee in phase 2; no ring melee Blizzard death (6.3 / 20.7
bot-s in a zone, 5 / 14 ticks).

**Gauntlet timeline** (seconds per segment from the lever; budget lever → Sif's deadline 169.9 s in all three):

| Pull | lever after pack | walk to trash | corridor trash | to Colossus | Colossus | ramp | Honor Guards + Acolyte + Giant | balcony | lever to phase 2 | vs Sif |
|---|---|---|---|---|---|---|---|---|---|---|
| w27 uld1 | 0.06 | 12.9 | 39.4 | 11.3 | 19.8 | 3.7 | 51.8 | 22.2 | 161.1 | made by 8.9 |
| w27 uld2 | 0.09 | 14.4 | 33.5 | 17.3 | 21.5 | 3.2 | 45.5 | 22.6 | 158.0 | made by 11.9 |
| w27 uld3 | 0.14 | 18.4 | 41.2 | 10.0 | 32.3 | 7.5 | 47.0 | 20.6 | 177.0 | +7.2 |
| w26 uld1 / 2 / 3 | 0.03-0.49 | 14.2-15.6 | 38.7 / 42.3 / 42.8 | 8.0 / 13.7 / 11.5 | 20.5 / 32.7 / 21.4 | 3.2-6.6 | 47.2 / 48.3 / 43.5 | 21.9-24.5 | 157.4 / 181.1 / 160.0 | made by 12.4 / +11.1 / made by 9.5 |

**Why uld3 missed hard mode by 7.2 s:** Runic Barrier at +10.3 s with the Colossus at 60% (`barrier.py`; uld2's at +21.3 s at 1%, uld1 none),
so he took 32.3 s against 19.8 / 21.5 (+11-12 s); he was finished at (2234.1, −372.4), 24 yd north of his spawn, so the ramp took 7.5 s against
3.2-3.7 (+4 s); and the bear leader Uldzab, in caster form after the lever (0:30.07), cast Rejuvenation and Wild Growth on the party and made his
first lead move at 0:33.90 (walk to trash +4-5.5 s). The barrier alone decided it, the luck rounds 15-19 named; without it ~4-5 s early.

**Why both hard-mode phase 2s were lost: the race, again** (`p2rank.py`, `strikes.py`, `stacks.py`, `mana.py`, `lastheals.py`):

| Pull | first tank death | Thorim then | healer mana at P2 / then (mean) | non-tank deaths before it | Thorim %/s 0-30 / 30-60 / 60-90 / 90-120 / 120-150 s | DPS alive +0 / +60 / +120 |
|---|---|---|---|---|---|---|
| uld1 | +107.3 s, blood DK Uldxam, Unbalancing Strike 25.3k at 55% | 54.9% | 58 / 20 (a healer dead) | 5: Thorim's landing swing 1, Lightning Charge 1, Sif Frostbolts + Volley 1, Blizzard 2 | 0.30 / 0.47 / 0.45 / 0.41 / 0.21 | 19 / 17 / 11 |
| uld2 | +134.9 s, bear Uldyab, Thorim melee | 35.2% | 53 / 22 | 1: Chain Lightning 3 s before | 0.37 / 0.57 / 0.46 / 0.50 / 0.51 | 19 / 19 / 19 |

- **uld2 is the cleanest hard-mode phase 2 on record and still lost by 35%.** All 19 DPS and 4 healers alive to +131 s, every Unbalancing
  Strike swapped in 0.1-0.3 s with the struck tank on the tank spot and the taker on the off-tank spot, Thorim 0.46-0.57 %/s from +30 s. The bear
  took him at the +128.2 s swap and died at +134.9 s: Thorim's swings 9.7k, 9.5k, then 19.3k, 17.4k, 16.9k in 1.8 s from 76%, 22k healed on it
  in those 6.7 s while the healers topped up the struck warrior (61-89%). Swings on the tanks grew with the Lightning Charge stacks from a median
  7.1-8.9k (+0-30 s) to 17.4-17.7k (+120-150 s), max 37.6-39.3k. Tank intake to the first death 0.76 / 1.19 M: Thorim melee 46-47%, Blizzard
  26-27%, Unbalancing Strike 12-14%, Volley 7-9%. Healers at 20-22% mean mana then, one priest at 1-5% (w25 0-8%, w26 27-37%).
- **Every hard-mode phase 2 on disk (15, windows 12-27) wiped** (`hmall.py`): from +30 s the raid takes him 0.46-0.55 %/s (the same output
  that kills the normal-mode Thorim, whose health 62565 cuts by 30%, at 0.62-0.86 %/s), and the first tank falls at +82-196 s with him at
  26-76%. To kill him by +135 s the raid needs 0.74 %/s from the landing, ~1.5x today's damage; at today's damage the tanks would have to live
  ~200-215 s. No round since 6 moved either number. **Not a bug**: the hard-mode race at ilvl 226 (rounds 6, 9, 14-16, 18, 19; the user's Q1,
  stop rule waived). Plan options below.
- Defensives were spent mid-fight, not at the late holds: uld2's warrior Shield Wall and Last Stand at +84 s, the bear's Survival Instincts at
  +59 s, Pain Suppression and Hand of Sacrifice only at +156 s after the bear died; uld1's DK Icebound Fortitude +63 s, Vampiric Blood +93 s
  (`tankcds.py`). Bot tanks have only their class triggers here, by the user's choice (boss doc).

**Phase 2 timelines.**
- uld1 (from 3:15.97): the anchor Uldxaa reaches Thorim at the landing (2.7 yd) with Hand of Reckoning on cooldown (cast on an arena add
  1.9 s before) and Righteous Defense too (4.7 s before); its pickup `Attack`s, its taunt fails, and the positioning row walks it 26 yd to the
  tank spot. Thorim takes the mage Uldxag (dead at +2.1 s, 21.8k at 95%), the shadow priest and the ret paladin Uldxan (46%) until Righteous
  Defense from the tank spot at +4.0 s. +16.0 s hunter Uldxaj (a Dark Rune Champion's melee and Lightning Charge, walking to its camp spot);
  +24.3 s holy paladin Uldxab (two Sif Frostbolts and a Volley, 31k in 4 s), Rebirth at once; +44.7 / +44.8 s she and fire mage Uldxaq on a
  shelter walk through two Blizzard zones with a Volley. Swaps every ~20 s. +107.3 s Uldxam (Thorim 54.9%), its soulstone +117.1 s to Blizzard on
  the off-tank spot; +116.6 s a Chain Lightning ran 8 hits from slot 0, stepped out of a Blizzard to (2116, −264), 7.1 yd into slot 1, then on
  into slot 2 walking back from its own step: 6 melee dead. Uldxaa +132.4 s and +133.6 s (soulstone); the raid by 5:46, Thorim 44.3%.
- uld2 (from 3:03.04): a tank on him at +1.7 s (Uldyaa's Taunt cast 4.3 s before the landing; it took him by threat while walking off);
  first swap +12.6 s from 8.8 yd; no death until +131.6 s; the bear's death above at +134.9 s, its soulstone +136.4 s; Uldyaa holds to +148.3 s
  and +156.6 s (soulstone); one Lightning Charge kills three healers and a ranged at +166.0 s; the raid by 6:04, Thorim 19.6%.
- uld3 (normal, from 3:27.12): a tank on him at +1.3 s, first swap +12.5 s from 8.3 yd, no death, kill at 0.75 %/s.

**Stop rules:** not polished (no hard-mode kill; uld3's kill is normal mode). Not stuck by the letter: rounds 18-19's opening drag held, and
the bug picked below is new. In substance the race has topped the ranking since window 21 and no fix moved it; the user waived the stop rule
for it (round 7, Q1), so mechanics polish goes on and the options below are the user's to take.

**Failure ranking** (64 deaths, all in the two hard-mode phase 2s):
1. **The hard-mode race**, 2 wipes, 58 deaths after the first tank death. Not a bug.
2. **Chain Lightning through a Blizzard-stepped slot**, 6 (uld1 +116.6 s, after the first tank death). Measured below, not built.
3. **Thorim loose at the landing**, 1 death (uld1 +2.1 s) and a melee to 46%. Bug, fixed below; the one recurring leak (16 of 37 landings).
4. Blizzard on a camp shelter walk 2 (uld1; w24 uld1 2 too), Sif Frostbolts on a healer 1, a Champion and Lightning Charge on a walking ranged 1,
   a Lightning Charge through three healers and a ranged after both tanks fell 4.

**Bug picked: the anchor tank walks off a loose Thorim when its taunt is on cooldown.**
- Trace (`pickup.py`, all 43 phase 2s): the anchor spends its class taunt on arena adds, and in 37 the taunt was still cooling at the landing.
  Then the pickup (`ThorimTankPickupAction`) `Attack`s, its `taunt spell` fails, and `TryGetThorimPhase2Spot` hands the anchor the tank spot,
  26 yd from where he lands: a tank on him at a median 1.7 s, 2.2-5.6 s in 16 of the 37 with the anchor 14-39 yd off him, 366k of his melee on
  non-tanks and 3 deaths (w18 uld2 a warlock, w25 uld2 a hunter, w27 uld1 a mage). With the taunt ready (6 pulls): all within 0.74 s, no such
  melee. The fast ones with the taunt down are mostly the anchor taking him by threat before it had walked far.
- Code: `TryGetThorimPhase2Spot` (`UldEncounter_Thorim.cpp`) gives the anchor (`MainTank` role) the tank spot whenever no tank holds him; the
  positioning row (60) runs as soon as the pickup (62) fails, and Thorim's melee goes to whoever has threat while the anchor deals none.
- **Classification: bug.** The pickup exists so the anchor takes him at the landing; walking away from him with no taunt to bring him undoes it.

**Fix** (Thorim files only, no size, mode or player branch): in `TryGetThorimPhase2Spot`, the anchor gets no spot while Thorim is on a non-tank
or nobody, its class taunt is cooling (`ClassTauntReady`, shared, unchanged) and it carries no Unbalancing Strike. The positioning row and the
tank anchor guard then stand down for it, so `reach melee` closes on him and its rotation builds threat; the spot comes back with the taunt (the
pickup taunts first, at 62) or once he hits it, and the holder branch walks him in. A struck anchor keeps the old walk, so it never pulls him by
threat under the strike. A human holder counts as a tank as before; no human is moved. Reader: `thorim.py --phase2` prints a `pickup` line (when a
tank first held him, his melee on non-tanks before it); w27: +4.0 s 36k / +1.7 s 0k / +1.3 s 0k. Tests in `test_thorim.py`.

`pb-check` passes (syntax, pblint, codestyle, botobs tests).

**Next window should show:**
- `pickup`: a tank on him within ~1.5 s of the landing in every pull, also where the anchor's taunt was cooling (today 2.2-5.6 s in 16 of 37);
  his melee on non-tanks before it near 0 (0-52k a pull); no anchor positioning move to (2110.75, −252.65) while he is on a non-tank and its taunt
  is cooling, `reach melee` toward him instead.
- Watch: Thorim taken by threat where he lands and walked in after, so `opening` (his distance off the tank spot) and the ranged opening wait
  (ends by 12.5 s once he is within 8 yd of the spot) may run a few seconds later; mid-phase flicks onto a non-tank with the anchor's taunt
  cooling now draw the anchor off its spot toward him (waiting-tank `reach melee` moves).
- Rounds 15-19's checks again (`thorim.unreach`, flee and Blizzard vetoes, `--blizzard`, class taunts past 8 yd).

**Measured, not built: the Blizzard step bridging ring slots.** uld1's 6-death chain ran from slot 0, stepped out of a Blizzard to a point
7.1 yd from slot 1's bodies. `ThorimRingBlizzardStep`'s first pass keeps 8 yd off both tank spots but not off the other slots. Two slots' bodies
within 8 yd: 8.6-45.0% of settled hard-mode snapshots to the first tank death in the six pulls since round 17, 0-22.0% of them with a stepped
slot (w27 22.0 / 17.7%; `bridgecause.py`); 1 of the 5 slot-crossing casts in those pulls came through a stepped slot. Replayed (`stepsim3.py`, one
body per slot), a first pass also 8 yd off the other slots' bodies cuts stepped bridges from 62-143 to 0-21 bot-s a pull, but costs ring melee
0.8-5.6 points of time in melee reach (80.6-93.1% → 79.8-87.5%): about as much damage as one such chain a window costs. Not worth building on this
evidence; reread if stepped-slot chains recur.

**Seen, not picked:** a bear gauntlet leader healing in caster form after the lever (uld3, 3.8 s); healers on the struck tank while the holder
dies at the late stacks (uld2 +128-135 s; class healing code, shared); the camp's shelter walk through Blizzard (w24 uld1, w27 uld1: 2 deaths
each); Divine Hymn on the start pack (rounds 18-19).

**Questions for the user** (plan options for the hard-mode race, none built; my estimates, not measured):
1. **How should Thorim finish at ilvl 226?** (a) Close him on mechanics: polished once a window's hard-mode phase 2s lose nobody to a mechanic
   before the first tank death and its normal-mode pulls are kills with at most 3 deaths, then the 10-man check (as Hodir closed without the
   cache). (b) Pull Thorim on better-geared rosters (near 239-245) to chase the kill: it needs ~1.5x today's damage at today's tank survival, a
   harness gear decision, not strategy. (c) A 5th healer and/or a timed tank cooldown chain at the late holds (externals and long cooldowns from
   the 6th stack): perhaps 20-40 s more tank life, worth 10-20% of Thorim, short of the 35% gap alone; the cooldown chain reverses your earlier
   choice of class triggers only. (d) Keep polishing mechanics with no end condition (today). Recommended: (a).

**Shared code touched:** none (Thorim files and the Thorim reader; `ClassTauntReady` is called, not changed).

**Review (round 20).** The cause holds. w27 uld1's anchor Uldxaa cast Hand of Reckoning on a Commoner at −1.87 s; Thorim
landed 1.4 yd from it (+0.5 s); the pickup `Attack`ed at +0.12 s and `FAILED` at +0.34 s, and positioning moves to (2110.75, −252.65)
had it 28.8 yd off him at +4.0 s, when its Righteous Defense took him; `pickup.py` reproduces 37 of 43 cooling, median 1.7 s, 16 at
2.2-5.6 s, the 6 ready ones within 0.74 s, and the 3 deaths all came before the pickup (+1.1 / +3.2 / +2.1 s). Corrected above and in
the boss doc: the 366k is the 37 cooling pulls' melee on non-tanks over the first 10 s; before a tank had him it was 348k (292k in the
16 slow ones), the reader's `pickup` measure; the anchor stood 14-39 yd off in 14 of the 16 (3.2 yd in w14 uld2
`603_5_thorim_1795427695`, 10.7 in w24 uld2 `603_2_thorim_1795471611`). The race (`hmall.py` and a +30 s-to-first-tank-death rate over
the 15): the raid took him 0.41-0.55 %/s (0.39 in w24 uld1's collapsed raid), the first tank fell at +82-196 s with him at 26-65%, sooner
only in w19 uld3 (+57 s, 76%, a Chain Lightning since fixed) and w24 uld1 (+48 s, 85%); the "+82-196 s at 26-76%" and "0.46-0.55" above
mixed those in. Code: no bug. The branch fires only for the anchor while he is on a non-tank or nobody and its class taunt cools (8 s at
most); `ThorimTankOnAnchor` and the positioning trigger stand down with it, the arena anchor is off in phase 2, and the pickup (62)
still taunts before positioning (60) once the taunt is back. One path for 10/25, both modes and a raid with a human (a human holder
counts as a tank, a human is never anchor). `pb-check` passes.

## Round 21 (window 29: build 897faf0d8 with round 20)

**Data:** window 29, one valid pull per pool; traces
`603_{14,11,10,12,15,13}_thorim_{1795538542,1795538513,1795538450,1795538525,1795538867,1795538534}` (uld1-uld6), read
with `thorim.py` (`--chains` new), `postmortem.py --death` and session scratchpad `thorim_r21/` scripts. Chains also
over the ten hard-mode phase 2s since round 17 (w25 uld1/2, w26 uld1/3, w27 uld1/2, w29 uld1/4/5/6).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard (P2 3:11.4), 35.1% | CL 7 (+12 s 2, +27 s 3), Sif Volley/Frostbolt 4 by +46 s, then Thorim melee 18 after the tanks |
| uld4 (A) | wipe, hard (P2 2:58.7), 18.9% | Blizzard 2 (a healer, +80 s), then the tanks +118 s, CL 5 in the collapse, Thorim melee 19 |
| uld2 (B) | kill, normal (62565 3:14.4) | phase 1: Runic Smash, Colossus Smash, Honor Guard Cleave, Rune Detonation |
| uld5 (B) | wipe, hard (P2 3:12.0), 56% | CL 3 (+42 s), tank +47 s (Unbalancing Strike), then Thorim melee 23 |
| uld3 (C) | kill, normal (62565 3:22.3) | CL 1 (the opening, +12 s) |
| uld6 (C) | wipe, hard (P2 3:05.8), 57% | phase 1: Colossus Smash 2 (both gauntlet healers, 1:51), Rune Detonation 1; P2: Champion 1 (+6 s), Volley 1, tank +46 s (Lightning Charge), then Champion 5, Frostbolt 4, CL 4, Thorim melee 6 |

**Hard mode in the kills: none.** Both kills (uld2, uld3) read normal mode: Sif cast 62565 at 3:14.4 / 3:22.3, no
`thorim.sifjoined`. The four hard-mode pulls (uld1, uld4, uld5, uld6) all wiped.

**Stop rules:** not polished (no hard-mode kill in A, B or C). Not stuck: rounds 18-21 picked four different causes,
each fix held. Question 1 stays open; no new stop rule applied.

**Round 20 verdict (the anchor closes on a loose Thorim while its taunt cools): held in A, B and C.** A tank on him at
+0.6 / +1.8 s (A), +0.8 / +0.8 s (B), +3.7 / +3.0 s (C); his melee on non-tanks before it 0 / 7k, 8k / 0, 0 / 0 (w27
uld1 36k; 348k over 37 cooling pulls before). In uld4, uld3 and uld6 the anchor's first moves were `reach melee` toward
him (to x 2142-2156 in C, where he walked east after a melee) and the walk to the tank spot came only after it held
him (+1.8 / +3.9 / +3.1 s); no landing death. Rounds 15-19's checks hold: one cannot-reach span (uld6, 1.6 s, one
step); first trades from 7.9-9.4 yd, Thorim within 8.5 yd of the spot; no ring Blizzard death before a tank's.

**Failure picked: Chain Lightning crossing into another ring slot through a slot stepped out of Blizzard.** The race
(rank 1) is no bug; Chain Lightning is the top mechanic before the first tank death.
- Trace: uld5 +30.17 s slot 0 (Uldvan, Uldvam, Uldvar) stepped to (2117.83, −265.20), 1.9 yd from slot 1's three
  melee on their point (2118.7, −263.5), and held there to +42.3 s; the
  +42.0 s cast ran camp ×3 → 8.5 yd (Heroism) → slot 0 ×3 → 1.9 yd → slot 1 ×2, killing Uldvam (32.7k), Uldvax and
  Uldvag (36.8k, 66.0k); the first tank fell 5 s later. uld6 +83.2 s slot 2 stepped within 4.8 yd of slot 1; the +87.2 s
  cast killed two slot 1 melee. uld1 +162.6 s the same through a stepped slot 2 (2). Round 20 saw it in w27 uld1 (6).
- Over the ten hard-mode wipes since round 17 (`--chains`): 11 of 44 Chain Lightning deaths crossed slot to slot
  through a slot on its step point or within 3 s of leaving it (4 more tank or camp into one). Replayed at each of the
  452 step moves (`stepbodies.py`/`stepring.py`: zones
  from `hz` rows and the bunny, floor approximated, no navmesh), 125 destinations lay within 5.5 yd plus both reaches
  of another slot's bot or point.
- Code: `ThorimRingBlizzardStep` (`UldEncounter_Thorim.cpp:3131`) took the nearest point 11 yd clear of every zone,
  out of the cone, past the ring and 8 yd off both tank spots, and counted no other slot; once there the bot holds.
- **Classification: bug.** The ring keeps its slots out of each other's jump (solver separation, `RingBodyBridgesChain`),
  and the step already keeps the tank side clear by the jump; its points undid that.

**Fix** (`UldEncounter_Thorim.cpp`, Thorim only, no size, mode or player branch): `RingStepChainBodies` (`:646`) lists
every living floor ring bot of another slot where it stands and that slot's point (its `composed` bearing at r 8.8 round
Thorim), each with a clearance of `ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP` + `ULDUAR_THORIM_RING_CHAIN_MARGIN` + both live
combat reaches (8.5 yd, 9.4 under Heroism). The step tries a new pass that also clears all of them, within the same 15
yd, before the three old passes, which stay as the fallback. Where the replay found a point, the walk there was p50 0 /
p90 4 yd longer and the point 11.4 yd off Thorim at p50 against 9.7 (both out of melee reach), but in a camp body's
jump for 118 of those 295 steps against 59 for the old points. Review added a lead pass also clear of the camp (the
same list takes every other floor body but the tanks, a human melee included, so one code path): clear of both 229 of
452 steps, camp-bridged 66 of the 295, walk p90 6 yd longer than the old, Thorim 12.4 yd off at p50. Reader:
`--chains`, tested in `test_thorim.py`, its totals count each crossing kind into or out of a stepped slot; boss doc:
the pass order, the evidence, `--chains`.

`pb-check` passes (syntax, pblint, codestyle, botobs tests).

**Next window should show** (hard-mode pulls, `--chains`, `--blizzard`):
- "through a stepped slot: slot to slot" 0 in crossings and deaths in every pull (w29 deaths: 2 / 0 / 2 / 2 in uld1 /
  uld4 / uld5 / uld6), camp to slot through one no higher (w29 crossings 1 / 0 / 1 / 0); no `thorim sif blizzard action`
  destination within ~8.5 yd of another slot's bodies.
- Steps per pull about the same (17-56), walk back p50 within ~0.5 s of today's 0.2-1.4 s, no ring Blizzard death before
  the first tank death; melee on Thorim to +100 s still ~100%.
- Watch: a stepped bot standing past melee reach longer; chains still crossing slots by the cone relax or the camp
  under Heroism (ranked 2 in State, not fixed).

**Seen, not picked:** the Colossus' Smash 62339 on gauntlet healers (State rank 6); early tank deaths at +46-47 s (rank
5, the race plus Blizzard and Lightning Charge on the holder); pets crowd the ring (uld5's dead melee stood among Army
ghouls, a warlock pet and a Shadowfiend), so pets can still bridge what the step clears.

**Questions for the user:** none new; question 1 in State stands, recommended (a).

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 22 (window 31: build 9f0c9a4c7 with round 21)

**Data:** `window31-thorim.md` (session scratchpad), one valid pull per pool; traces
`603_{7,9,10,11,13,12}_thorim_{1795541779,1795542231,1795542272,1795542293,1795542387,1795542378}` (uld1, uld2, uld4,
uld3, uld5, uld6), read with `thorim.py --blizzard/--chains` and session scratchpad `thorim_r22/` scripts (a timeline,
a bunny-path check and a step replay over the fourteen hard-mode pulls since round 17, w25-w31).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard (P2 3:25.8), 44.2% | CL 4 (+72 s, 8 camp hits), Volley 1, Blizzard 3 (slot 2 at +78-81 s), then tanks +112 s, Thorim melee 17, Volley 4, CL 1 |
| uld4 (A) | wipe, hard (P2 3:06.9), 43.3% | phase 1 Honor Guard 1; Blizzard 2 (camp at +44 s), Lightning Charge 1, Volley 1, Frost Nova 1, then tanks +119 s, Thorim melee 17, CL 5 |
| uld2 (B) | kill, normal | phase 1 Rune Giant melee 1; CL 1 |
| uld5 (B) | wipe, hard (P2 3:16.0), 55.5% | CL 1 (opening +12 s), tank +79.7 s, Blizzard 3 (slot 2, +80 s), Thorim melee 23 |
| uld3 (C) | kill, normal | phase 1 Impale 1 |
| uld6 (C) | wipe, hard (P2 3:01.2), 37.1% | Blizzard 1 (healer +82 s), Lightning Charge 1, tanks +106 s, Thorim melee 15, Lightning Charge 6, Volley 3 |

**Hard mode in the kills: none.** uld2 and uld3 read normal mode; the four hard-mode pulls wiped.

**Stop rules:** not polished (no hard-mode kill in A, B or C). Not stuck: ring Blizzard deaths were picked in R17 and
now R22 (two rounds), R21's chain crossings are a different failure. Question 1 stays open; no stop rule applied.

**Round 21 verdict (step points clear of the camp and the other slots): held in A, B and C.** `--chains` through a
stepped slot: 0 crossings and 0 deaths in uld1, uld4, uld5, uld6 (w29 deaths 2 / 0 / 2 / 2; camp into one 0, w29
1 / 0 / 1 / 0); Chain Lightning deaths 21 → 12. Steps per pull 37 / 55 / 40 / 44 (w29 17-56). Its "no ring Blizzard
death before the first tank death" failed in uld1 (3): not its clearance but the step running ahead of the bunny,
which predates it (below).

**Failure picked: ring melee stepping out of Blizzard onto the bunny's path ahead.** Blizzard is the top mechanic at
or before the first tank death (9 against Chain Lightning's 5), and its ring deaths came back (0-1 a window since
R17, 6 in w31).
- Trace: uld1 +74.8 s, the bunny at (2109.2, −246.6) heading for (2117.9, −238.6); slot 2's three melee on
  (2117.2, −246.0) stepped to (2124.3, −238.9), 3.5 yd off its next leg; it caught them at +77.6 s and each later
  step went further along its way ((2131.4, −236.1), (2135.3, −234.3)): all three died +78.7-81.7 s, 2.9-5.8 s in
  zones. uld5 +74.8 s the same slot the same way (steps (2118.6, −245.0) → (2129.7, −233.8)), three dead at +80.0 s;
  in its first Blizzard (+33.8 s) Uldvay stood 10.1 s in zones running with it to 20.7 yd off Thorim.
- `--blizzard` (new counts): steps onto the bunny's path ahead 26/37, 37/55, 31/40, 18/44 in w31 (w29 29/46, 33/49,
  11/17, 35/56), under a zone within 8 s 16 / 18 / 25 / 11; ring melee in zones 46.9 / 11.1 / 42.0 / 21.3 bot-s
  (w29 2.7-35.2), longest stays 8.8 and 10.1 s.
- Code: `ThorimRingBlizzardStep` (`UldEncounter_Thorim.cpp:3171`) cleared the live zones and the bunny where it
  stands (`ThorimBlizzardSpots`), nothing of where it goes; the bunny walks the core's fixed path
  (`boss_thorim.cpp:968`) at a run's pace, so the nearest clear point is usually ahead of it.
- **Classification: bug.** The strategy intends the step to leave the Blizzard; its points walked into the next zones.

**Fix** (`UldEncounter_Thorim.cpp/.h`, Thorim only, no size, mode or player branch): the scan keeps the bunnies
apart (`blizzardBunnies`); `ThorimBlizzardPathAhead` builds the bunny's walk from where it stands to the end of
`ULDUAR_THORIM_SIF_BLIZZARD_PATH` (the core's spawn and eight waypoints). The step's four passes run first within 20 yd
and 11 yd clear of that walk, then as before within 15 yd, then anywhere within 20. With no bunny (normal mode) the
first round is skipped. Replay of 641 steps over fourteen hard-mode pulls (no navmesh, floor cut at x 2100 and
y −288): points a zone covered within 8 s 305 → 32, every step found a point, walk p50 6 → 12 yd, p90 14 → 20,
points in a camp body's jump 35 → 120 (173 at 15 yd), in another slot's 39 → 48. Reader: `--blizzard` counts step
points onto the path ahead and under a zone within 8 s, tested in `test_thorim.py`; boss doc: the bunny's walk, the
pass order, the evidence.

`pb-check` passes (compile, pblint, codestyle, botobs tests).

**Next window should show** (hard-mode pulls, `--blizzard`):
- steps onto the bunny's path ahead near 0 (w31 26 / 37 / 31 / 18), under a zone within 8 s near 0 (16 / 18 / 25 /
  11); ring melee in zones well under w31's 11-47 bot-s, longest stay ≤ ~3 s; no ring Blizzard death before the first
  tank death.
- Walk back p50 within ~1 s of w31's 0.3-2.6 s; `--chains` through a stepped slot still 0, camp into one at most 1 a
  pull; melee on Thorim to +100 s still ~100%.

**Seen, not picked:** camp bots walking to a cone shelter through the trail (uld4 2, rank 2); a stacked camp seeding
8 hits (uld1 +72 s, rank 3); the Colossus' Smash (rank 7); the waiting tank's Blizzard 22-49 ticks a pull (user: it
does not step).

**Questions for the user:** none new; question 1 in State stands, recommended (a).

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 23 (window 33: build 9ad197722 with round 22)

**Data:** `window33-thorim.md` (session scratchpad), one valid pull per pool; traces
`603_{7,9,11,10,8,12}_thorim_{1795546500,1795546545,1795546567,1795546559,1795546520,1795546576}` (uld1, uld2, uld5,
uld3, uld6, uld4), read with `thorim.py --blizzard/--chains/--shelters`, session scratchpad `thorim_r23/` scripts (a
walk timeline, a ring zone-entry read, a cone-step replay over 19 hard-mode pulls since w23).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard (P2 3:13.5), 36.5% | LC 2 (slot 5 walk +46 s), Blizzard 3 (Uldxap after a self-res, ring Uldxai +76 s twice), then tanks +119 s, Thorim melee 19, LC 5, CL 2, US 1 |
| uld4 (A) | wipe, hard (P2 2:57.5), 18.0% | pickup swing 1, CL 3 (+87, +132 s), Blizzard 1 (healer), LC 2 (slot 5 +121 s, row (2, 2) +136 s), then tanks +148 s, Thorim melee 19, Volley 3, US 2, LC 1, Nova 1 |
| uld2 (B) | wipe, hard (P2 2:56.4), 42.3% | LC 1 (slot 5, Evocation, +76 s), Volley 1 and Blizzard 1 (ring, self-res), tank +82 s (Blizzard), Thorim melee 23, US 2, LC 1 |
| uld5 (B) | wipe, hard (P2 3:08.9), 45.2% | phase 1 Smash 1; Frost Nova 1, Volley 1, Blizzard 1 (camp), tank +87 s (US), then Thorim melee 13, LC 3, US 2, CL 2, Frostbolt 2, Volley 1, Blizzard 1 |
| uld3 (C) | wipe, hard (P2 3:05.4), 33.1% | Frostbolt 1 (healer +17 s), LC 3 (slot 5 +61, +121 s ×2), Volley 1, Blizzard 3 (ring +78-81 s), CL 1, tanks +157 s, then Thorim melee 19, LC 1, Volley 1, US 1 |
| uld6 (C) | kill, normal | CL 1 |

**Hard mode in the kills: none** (uld6 read normal mode). **Stop rules:** waived for Thorim by the user's 2026-11-24
answer; not polished in any case (no hard-mode kill).

**Round 22 verdict (step points clear of the bunny's walk ahead): held on its points in A, B and C, not on the
deaths.** `--blizzard`: steps onto the path ahead 0/25, 0/35 (A), 0/28, 0/12 (B), 0/36 (C) against w31's 18-37 a
pull; under a zone within 8 s 0 everywhere (w31 11-25). Ring melee in zones 14.9 / 16.5 (A, w31 46.9 / 42.0), 29.1 /
29.3 (B, w31 uld5 21.3), 36.3 bot-s (C); longest stays 4.8-6.8 s against the hoped ≤ ~3; ring Blizzard deaths before
the first tank death 2 / 0, 1 / 0, 3 (w31 6 in all). Walk back p50 0.6-1.9 s (w31 0.3-2.6); `--chains` through a
stepped slot 1 crossing (uld4); melee on Thorim to +100 s 100%. Cause of what is left: 35 of 37 ring zone entries came
while stepped, walking at 2.4 yd/s (Blizzard or Frostbolt −65%) across the trail: uld3 Uldzay +30.6 s stepped 19.7 yd
west to (2092.6, −269.7) across the bunny's next leg, Frostbolt-slowed from the start, 4.5 s in zones; Uldzax +75.2 s
18 yd north to (2110.3, −229.4) back over the fresh trail, dead at +78.2 s. Rank 3 now.

**Failure picked: Lightning Charge on camp bots short of their shelter row** (8 of the 19, all before the first tank
death, against the ring's 6 Blizzard deaths).
- `--shelters`, w33 hard pulls: 62 walks before the first tank death, 11 hit, 8 dead (uld1 2, uld2 1, uld3 3, uld4 2);
  7 on slot 5 (rows (0, 5) (2113.0, −227.35) 25.6 yd, (1, 5) (2119.5, −226.85) 21.8 yd), 1 on row (2, 2) 23.6 yd.
- Trace: uld1 +41.1 s orb 1, Uldxau rooted by Frost Nova to +41.8 s, walks at 7.0 yd/s, enters a zone at +42.7 s and
  drops to 2.4 yd/s, 11.0 yd short at the cone (+46.1 s), dead with Uldxap (14.8 short). uld1 +131.1 s orb 0: Volley
  at +132.4 s, 3.5 yd/s, 7.3 / 11.7 yd short. uld2 +71.2 s: Uldyah channels Evocation; its move is accepted at +71.4 s
  but it stands until +75.8 s, dead at +75.9 s.
- 19 hard-mode pulls since w23: 146 walks before the first tank death (the opening left out), 51 short, 24 hit, 13
  dead, 11 of the 13 on slot 5's two rows. DBC: 62602 / 62576 aura 33 −65%, 62601 −65%, 62604 −50%, 62605 root.
- Code: `ThorimRangedSpot` (`UldEncounter_Thorim.cpp:870`) hands the row from `ULDUAR_THORIM_SHELTER_SPOTS`, whose
  budget (25.6 yd ≈ 3.7 s against 4.9 s, boss doc) assumed full speed and a prompt start.
- **Classification: bug.** The strategy intends the camp out of the cone before it lands; slowed or late, the long
  rows can't be reached.

**Fix** (`UldEncounter_Thorim.cpp/.h`, `UldActions_Thorim.cpp`, Thorim only, no size, mode or player branch):
`ThorimCampShelterInTime` compares the row's distance with run speed × time left (lit + 4.8 s − one scan), × 0.35 if
the walk crosses a zone not yet slowing the bot. Short and not rooted, `ThorimCampConeStep` (once per orb, latched in
`RangedShelter`) takes the nearest point within that reach (≤ 20 yd) 45° off the cone, 12-32 yd from him, 11 yd clear
of zones, its walk clear of them unless the bot stands in one, ties to the row; note `slot N orb M step`. The
positioning action breaks a ranged bot's channel while it stands in the lit cone. Replay over the 146 walks (no
navmesh, the floor cut at x 2100 and y −288, speed from the bot's slows, success = the bot moved the step's distance
by the cast, deaths within 1.5 s of it): 11 of 25 hit walkers and 6 of 16 dying ones out of the cone, of w33's 8
deaths 3 (+ the Evocation by the channel break); 5 currently safe walks modelled worse (2 bots that never moved, 2 a
yard or two short, 1 in the opening). Reader: `--shelters`,
tested in `test_thorim.py`; boss doc: Sif's slows, the step, the ring step's slowed walk, the section.

`pb-check` passes (compile, pblint, codestyle, botobs tests).

**Next window should show** (hard-mode pulls, `--shelters`):
- steps ≥ 1 a pull, nearly all "there"; camp cone deaths on walks before the first tank death well under w33's 8
  (≤ 4), hits on walks under 11; no walker standing through the warning on a channel.
- camp hit off a walk no higher than w33 (only in the opening's first two cones); `--chains` camp crossings no
  higher (w33: camp to slot 3, slot to camp 2).

**Seen, not picked:** the ring step's slowed walk across the trail (rank 3, next); casts delaying the walk 1-2.3 s (8
of 24 hits; the AI yields through a cast's preparing phase, so only a server spell script could interrupt it);
self-res back into the zone (rank 6, shared code); cones after the tanks fall with Thorim loose off the tank spot.

**Questions for the user:** none new; question 1 is answered (keep polishing, no end condition).

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 24 (window 35: build ce2ffa6be with round 23)

**Data:** `window35-thorim.md` (session scratchpad), one valid pull per pool, all hard mode; traces
`603_{9,10,12,7,8,11}_thorim_{1795551088,1795551098,1795551156,1795550986,1795551073,1795551124}` (uld1, uld4, uld2,
uld5, uld3, uld6), read with `thorim.py --shelters/--chains/--blizzard`, the new `--ringcone`, and session scratchpad
`thorim_r24/` scripts (a ring cone hit classifier, a camp chain batch and a cone-hold replay over the 37 hard-mode
pulls on disk). Filler 33c (round 22's build): six normal-mode pulls, kills on uld3, uld4, uld6.

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard, 3.1% | LC 2 (ring slot 2 stepped north, +46 s), CL 3 (camp orb 1 walkers +177.6 s), then tanks +183 s, Thorim melee 14, CL 4, Volley 3, LC 2, US 1, Blizzard 1, Frostbolt 1 |
| uld4 (A) | **kill, hard, 4** | Runic Smash 1, Volley 1, CL 1 (+26.9 s lust), LC 1 (camp, slowed) |
| uld2 (B) | wipe, hard, 1.5% | Frostbolt 1, CL 1 (tank to stepped slot 0), then tanks +180 s, Thorim melee 23, US 2, Blizzard 1, LC 1 |
| uld5 (B) | wipe, hard, 35.6% | Colossus Smash 1, LC 1 (camp, Chain Heal 2 s late), then tank +93.5 s, Thorim melee 25, US 1, Frostbolt 1, Nova 1 |
| uld3 (C) | wipe, hard, 14.9% | CL 2 (+11.8 s lust), Blizzard 1 (healer), LC 3 (ring: 1 rooted, 2 walking back), then US +167.8 s, Thorim melee 14, LC 3, CL 3, Frostbolt 2, Volley 1, US 1 |
| uld6 (C) | wipe, hard, 38.4% | Whirlwind 1, Nova 2, then waiting tank in Blizzard +117 s, Blizzard 2 more, Thorim melee 16, LC 4, CL 3, US 2 |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule: A has a hard-mode kill with 4 deaths on this build,
B and C none.

**Round 23 verdict (slowed camp ranged step out of the cone): held on its targets in A, B and C.** `--shelters`, before
the first tank death: walks 4 / 6 (A), 0 / 15 (B), 12 / 8 (C); steps 2 / 2, 0 / 4, 7 / 4, nearly all there; hits 0 /
1, 0 / 2, 0 / 1 (4 against w33's 11), deaths 0 / 1, 0 / 1, 0 / 0 (2 against 8). Slot 5's long rows killed none. The two
deaths: uld4 Ulduad on row (1, 4) 16.9 yd, Frostbolt and Volley slowing it after it set off, 5.5 short; uld5 Uldvae
in a Chain Heal from 0.1 s before the lit, set off 2 s late on row (2, 2) 23.6 yd (no step found), 5.7 short. Camp hits
off a walk only in the opening's first two cones (3). The windows compare unlike rosters (professions from w34).

**Failure picked: Lightning Charge on the melee ring before the first tank death** (5 of w35's 7 cone deaths there;
CL ties at 7, but its worst share is question 1, a plan change).
- uld1 +41.0 s orb 6: slot 2's three bots had stepped to (2109-2114, −228) at the north wall, 20-27 yd from him.
  `--ringcone`: Uldxay standing past reach, dead; Uldxat stood 3.2 s, stepped at +44.2 s, dead mid-walk; Uldxai hit.
  No `thorim sif blizzard action` move from +38.8 to +44.2 s: every pass of `ThorimRingBlizzardStep`
  (`UldEncounter_Thorim.cpp:3340`) wants 11 yd off every zone and the ring's 52.5° off the cone; west was wall
  (x ~2100) and zones (2108.4, −247.7), (2118.7, −238.0), east the cone. A replayed sweep (no navmesh) found such
  points only against the west wall, x 2098-2101.
- uld3 +161.1 s orb 0: Uldzax and Uldzag stepped out at the lit to (2131.1, −258.0); the ring point uncovered at
  +164.2 s, `thorim phase 2 positioning action` walked them back to (2113.3, −246.3) straight across the cone
  (16.4 → 6.6 yd from him), dead at +166.1 s. `ThorimRingWantsMove` (`:3066`) never looked at the walk.
- uld3 +116.3 s: Uldzaj rooted by Frost Nova at the lit, 4 `blocked` moves, dead. Not fixable here.
- 37 hard-mode pulls on disk, before the first tank death: 54 ring hits, 10 dead (blocked 3, walking back after a
  step 3, past 12.5 yd of him 2, rooted 1, other walks 1). Cone-hold replay (a walk issued while lit, from outside the ring's cone, crossing it):
  60 walks, 26 of them hit, 10 dead (4 before the first tank death); held time ~4 bot-s a pull.
- **Classification: bug.** The step and the ring solver both intend the ring out of the lit cone; neither the walk
  back nor a step with no zone-clear point honoured it.

**Fix** (`UldEncounter_Thorim.cpp/.h`, Thorim only, no size, mode or player branch): `ThorimRingWantsMove` answers
stay while the orb is lit, the bot stands outside the ring's cone and its straight walk to the point enters it
(sampled each yard); the stay sets the arrival latch, so the movement guard holds generic movers. Derived probe
`thorim.ringconehold` (`hold`/`none`). `ThorimRingBlizzardStep`, all passes failed and the bot within 45° of the lit
cone (`ULDUAR_THORIM_CONE_STEP_MARGIN`, renamed from the camp's): nearest point past 45° within 20 yd in the arena box,
first clear of the zones' 9.8 yd reach (`ULDUAR_THORIM_BLIZZARD_ZONE_REACH`), else inside one. Reader `--ringcone`,
tested in `test_thorim.py`; boss doc: both rules and the section. `pb-check` passes.

**Review fix:** the hold let any bot inside the ring's 52.5° line walk, so one 45-52.5° off, where the new step
leaves it, still walked straight through the cone: over 42 hard-mode pulls 14 of 20 such walks into 45° were hit, 7
dead (1 before the first tank death), while at the cast no bot 45-52.5° off was hit in any pull on disk (0 of 350).
There a walk now holds when it comes within 45°; only a bot within 45° always walks.

**Next window should show** (hard-mode pulls, `--ringcone`):
- ring cone deaths before the first tank death ≤ 1 (w35: 5, 1 rooted); no stepped bot hit "standing, past reach"; ring
  hits "walking (thorim phase 2 positioning action)" before the first tank death 0-1 a window.
- held walks ≥ 1 a pull, held and hit 0; `--phase2` melee on Thorim to +100 s still ≥ 99%; `--blizzard` ring melee in
  zones no higher than w35 (0.9-54.3 bot-s a pull, deaths 0).

**Seen, not picked:** camp chains through shelter walkers (question 1); opening chains under lust; the waiting tank
in Blizzard (user's rule); a cast-time spell holding a shelter walk (server-side only).

**Questions for the user:** question 1 (State).

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 25 (window 37: build ce636f992 with round 24)

**Data:** `window37-thorim.md` (session scratchpad), one valid pull per pool; traces
`603_{23,24,21,22,27,30}_thorim_{1795556848,1795556868,1795556724,1795556806,1795557202,1795557334}` (uld1, uld4,
uld2, uld5, uld3, uld6), read with `thorim.py --ringcone/--blizzard/--deaths`, the new `--colossus`, `postmortem.py
--death/--bot`, and session scratchpad `thorim_r25/` scripts (Thorim's health and the first tank death over the
75 pulls on disk since 11-23, phase 1 deaths, the Smash geometry and the healers' last moves, a stand-off replay).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard, 4.0% | P1 Stomp 1 (melee); none in phase 2 until the tanks at +152 s; Thorim melee 22, CL 3, Volley 2, LC 2, Frostbolt 1, US 1 |
| uld4 (A) | wipe, hard, 4.0% | CL 1, LC 1 (camp, +132-136 s), then tanks +141 s, Thorim melee 26, US 3, LC 1, Volley 1 |
| uld2 (B) | kill, normal, 3 | P1: Iron Ring Guard melee, Smash (melee within 2 yd), Cleave (healer) |
| uld5 (B) | wipe, hard, 45.2% | P1 Smash 1 (gauntlet healer); Whirlwind 1 (+46 s), tank +66.8 s (US), Thorim melee 19, CL 3, US 2, Champion 3, Volley 1 |
| uld3 (C) | wipe, hard, 60.7% | P1 Smash 2 (both gauntlet healers), Stomp 1 (one revived); Volley 1, tank +44.8 s (melee, 9 Blizzard ticks), Thorim melee 20, US 2, Volley 1, Blizzard 1, CL 1, LC 1 |
| uld6 (C) | wipe, hard, 32.1% | CL 2 (+26.9 s lust), Volley 2, Blizzard 3, LC 2 before the tanks at +123 s; Thorim melee 16, LC 2, CL 1, US 1, Volley 1, Frostbolt 1 |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule on this build: B has a kill, but in normal mode; A and C
none.

**Round 24 verdict (ring walks held across the lit cone): held in A, B and C.** `--ringcone`, before the first tank
death: hits 2 / 0 (A), 0 (uld5; uld2 normal 0), 0 / 2 (C); deaths 0 / 0, 0, 0 / 1 (uld6 Uldwaj `blocked`, +116.0 s),
1 against w35's 5. No stepped bot died standing past reach (uld1 +11.1 s one hit, alive). Held walks 3 / 2 / 0 / 0 / 4;
2 of the 9 were hit after the hold released (uld1 +11.1 s alive, uld6 +131.3 s dead after the tanks). Melee on Thorim to
+100 s 99.7-100%. Ring melee in Blizzard 11.3-32.9 bot-s a pull (w35 0.9-54.3); one ring Blizzard death before the first
tank death (uld6 Uldwat, 4.1 s in a zone, +79.6 s; w35 0).

**Failure picked: gauntlet healers standing on the leader in the Runic Colossus' Smash** (the race is no bug; this
loss set the two earliest collapses).
- uld3: at 1:31.9 Uldzaf and Uldzae took `thorim gauntlet positioning action` to (2229.28, −389.65), the leader
  Uldzab's own spot 4.4 yd south of the Colossus, and stood there 18 s; Smash at 1:49.9 hit both (24k, 29k), the tank
  and a melee within 1.9 yd; both healers dead. Phase 2 had 2 of 4 healers: first tank death +44.8 s, wipe at 60.7%.
  uld5 the same (1:22.9 walk, 1:47.0 Smash): Uldvaf dead, first tank death +66.8 s, wipe at 45.2%.
- `--colossus` over 53 pulls with a Smash (61 casts) since 11-23: in 10 both gauntlet healers stood on his target
  (4.4-4.5 yd, 0° off his facing), every time both hit, 12 dead; healers 7-13 yd behind him were never hit. Hard mode
  6 of them, first tank death +44.8-137.3 s (p50 77) against p50 119 in hard pulls without the loss. In all ten the
  healers' last move was the trail onto the leader from the y −360 pull line (28.9-31.3 yd).
- Code: the trail branch of `ThorimGauntletPositioningAction::Execute` (`UldActions_Thorim.cpp:232`) walked to the
  leader's exact spot; `ThorimTrailsGauntletLeader` (`UldEncounter_Thorim.cpp:1761`) only gates the start at 20 yd.
- **Classification: bug.** The 20 yd tether keeps healers in range of the leader; nothing intends them on the tank.

**Fix** (`UldEncounter_Thorim.cpp/.h`, `UldActions_Thorim.cpp`, Thorim only, no size, mode or player branch):
`ThorimGauntletTrailSpot` (`:1774`) gives a trailing healer the path to the leader cut 15 yd short
(`ULDUAR_THORIM_GAUNTLET_HEALER_STANDOFF`, asserted under the tether so the trail doesn't re-fire; core
`ShortenPathUntilDist`), the leader's spot when no normal path exists; non-healers still walk to him (the picker hands
them his target there). Replayed on the ten pulls: all twenty stops land 10.6 yd behind the Colossus (176-180° off his
facing). Reader `--colossus`, tested in `test_thorim.py`; boss doc: the Smash row, the rule and the evidence. `pb-check`
passes (syntax, pblint, codestyle, botobs).

**Next window should show** (`--colossus`, every pull):
- no healer within 6 yd of his target at a Smash, gauntlet healer Smash hits and deaths 0 (w37: 4 hit, 3 dead in 2 of 6).
- gauntlet healers 10-15 yd behind him; no healer death in the corridor or at the Giant from falling out of heal range,
  phase 2 still within Sif's clock in the hard-mode pulls (w37 5 of 6).
- Watch: Stomp and Rune Detonation on healers at the Giant hold (they now stop 15 yd short of the leader there too);
  first tank deaths no earlier than +100 s where no healer died in phase 1.
- Watch: corridor Runic Smash (62465) on gauntlet healers, who also stop 15 yd short of a leader walking between
  waypoint radii, where the dodge reaches them only inside a radius of their own (`ThorimResolveGauntletIndex`; w37 11
  hits, 0 dead; 160 hits, 1 dead over the 107 pulls on disk).

**Seen, not picked:** the A pulls losing the race by 4% with nothing dying before the tanks; the opening chain under
lust (uld6); uld6's healers in Blizzard; Smash on melee standing inside the Colossus (survived); question 1.

**Questions for the user:** none new; question 1 (State) stays open.

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 26 (window 39: build 6694fb83e with round 25)

**Data:** `window39-thorim.md` (session scratchpad), one valid pull per pool; traces
`603_{1,4,2,5,3,6}_thorim_{1795560092,1795560103,1795560093,1795560101,1795560098,1795560104}` (uld1, uld4, uld2,
uld5, uld3, uld6), read with `thorim.py --colossus/--chains/--shelters` and the new `--chainwait`, `postmortem.py
--death`, and session scratchpad `thorim_r26/` scripts (`replay.py`: the wait rule over the 95 Thorim pulls on disk,
53 of them hard mode; `healer_moves.py`).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard, 14.0% | CL 2 (tank to slot 2 +57.3 s; camp orb 2 walkers +87.2 s), LC 2 (camp walkers, Volley / Frost Nova), then tanks +155.6 s, Thorim melee 19, CL 5, LC 2, Blizzard 1, US 1 |
| uld4 (A) | **kill, hard, 0** | none |
| uld2 (B) | kill, normal, 1 | P1 Honor Guard melee (ranged) |
| uld5 (B) | wipe, hard, 39.0% | none before the tanks (+78.4 s, Volley then melee); Thorim melee 24, US 2, Blizzard 1, Frostbolt 1 |
| uld3 (C) | kill, normal, 2 | P1 gauntlet healer at the Giant hold (Cleave); CL 1 (opening under lust) |
| uld6 (C) | kill, normal, 4 | P1 gauntlet healer at the Giant hold (Cleave); CL 3 (slot 1, tanks, slot 0, +56.9 s) |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule on this build: A has a hard-mode kill (uld4, 0
deaths); B and C killed only in normal mode.

**Round 25 verdict (gauntlet healers 15 yd short of the leader): held on the Smash in A, B and C.** `--colossus`:
healers within 6 yd of his target 0, Smash hits on healers 0, deaths 0 (w37: 4 hit, 3 dead); healers 9.8 yd behind
him at 175-177° (uld3) or 17.4-17.8 yd off his flank (uld2, uld5), none out of heal range; no Smash cast in uld1,
uld4, uld6. Watch items: corridor Runic Smash killed no healer. The Giant hold did: uld3 Uldzae (at the Giant, 0.1 yd)
and uld6 Uldwae, whose `thorim gauntlet positioning action` moves ran from the ramp top (z 438) to the leader's exact
spot (2187.79, −432.78), the trail's fallback when the path is not normal; Rune Detonation, Stomp and Honor Guard
Cleave, both pulls then normal mode. Before R25 every trail took that spot, so the fallback is what is left
(failure 3). Hard-mode phase 2 3 of 6 (w37 5 of 6): uld3 and uld6 after the healer loss; uld2 (no loss, the Colossus
lived through two Smashes) unexplained.

**Failure built: the user's Q1 (a), camp Chain Lightning through shelter walkers** (failure 2's camp share).
- uld1 +87.2 s, orb 2: Uldxas, Uldxao, Uldxav (slot 1), Uldxap (slot 2), Uldxaw; Uldxaw dead at hop 5. Uldxap's walk
  to row (2, 2) passed 0.8 yd from another slot's body, Uldxav's 2.4 yd; the replayed chain with the held walkers standing
  stops after four hops, none on Uldxap or Uldxaw.
- 53 hard-mode pulls on disk, before the first tank death: camp chain deaths by orb 4, 6, 10, 0, 0, 0, 0 (orbs 0-6),
  16 of 20 under orbs 1 and 2; chains of 4+ camp hits 5 and 6 there.
- Timing over 395 hard-mode casts, from the lit stamp: cast start p50 506 ms, p90 995, max 1523; landing p50 1049,
  p90 1552, max 2095. 191 of 586 lit orbs had no cast: the trace's cast hook fires after `CheckCast`, and
  `boss_thorim.cpp:737` repeats the event in 15 s whether or not the cast goes out.
- **Classification: plan change, answered by the user** (Q1 (a)); built as answered.

**Fix** (`UldEncounter_Thorim.cpp/.h`, `UldMultipliers_Thorim.cpp/.h`, `UldDefinition_Thorim.cpp`, Thorim only, no
size, mode or player branch): `ThorimCampChainWait` decides once per orb on orbs 1 and 2
(`ULDUAR_THORIM_CHAIN_WAIT_ORBS`): a camp bot whose straight walk to its row passes within 5 yd plus both reaches of
any floor member outside its own ranged slot (a real player has no slot, so counts) stands, note `slot N orb M wait`,
until the Chain Lightning cast bar ends (`chainLightningEndMs` from Thorim's current spell, read in `TickThorim` and
on each call). No bar by lit + 1 s (`ULDUAR_THORIM_CHAIN_WAIT_CAP_MS`) releases it; a cast ended up to 5 s before the
lit counts as landed. It waits only if, setting off at the bar's end or the cap, the row or a cone step is in reach,
or it stands out of the lit cone (`ThorimCampShelterInTime` / `ThorimCampConeStep` take a set-off time).
`ThorimChainWaitCastHoldMultiplier` zeroes cast-time and channelled spells while it waits. Beyond the answer's text,
both from the replay: the cap and the reach guard. Reader `--chainwait`, tested in `test_thorim.py`; boss doc:
"A walk that passes another slot's body waits for the chain" and the section. `pb-check` passes (syntax, pblint,
codestyle, botobs).

**Replay** (`replay.py`, 53 hard-mode pulls, 1,251 orb 1 and 2 walks; set-off at the landing + 150 ms or the cap;
the chain re-run hop by hop to the nearest unhit body within 8 yd, pets included; cone hit ≤ 37.5° off its axis, the
widest decoded hit 37.2°; a delayed walk replayed as its own track shifted, or a straight walk to the step):
- 651 walks wait (453 before the first tank death), 548 set off later; the guard lets 63 walk (2 chain hits, 0 dead).
- Chain: all 14 walkers a chain killed (10 before the first tank death) stand at the landing; on the 80 chains the hop
  model reproduces, camp hits 143 → 118, at hop 5 or later 14 → 4.
- Cone: 11 delayed walks newly end in it, 11 leave it (5 / 5 before the first tank death). Normal mode (42 pulls):
  405 waits, 1 new cone hit, 3 chain deaths stand at the landing.

**Next window should show** (hard-mode pulls, `--chainwait`, `--shelters`):
- waits on orbs 1-2 with crossing walks, most released by the landing; waiters hit by the chain while walking ~0;
  camp chain deaths under orbs 1-2 before the first tank death 0-1 a window, chains of 4+ camp hits there ≤ 1.
- cone hits and deaths on waiters before the first tank death ≤ 1 a window; `--shelters` hits on walks no higher than
  w39 (uld1: 2 hit, 2 dead).
- Watch: Thorim %/s over the first 100 s not lower (the wait holds cast-time spells up to ~1 s an orb).

**Seen, not picked:** the Giant hold trail fallback (failure 3, next); tank to ring chains (uld1 +57.3 s, uld6 +56.9
s); the opening chain under lust (uld3); uld5's Volley on the holder.

**Questions for the user:** none.

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 27 (window 44: build 229335cd3 with round 26)

**Data:** `window44-thorim.md` and `filler43-thorim.md` (session scratchpad; filler 43 is six pulls of round 25's code
on the build before); traces `603_{1,4,2,5,3,6}_thorim_{1795598584,1795598581,1795598596,1795598597,1795598596,
1795598599}` (uld1, uld4, uld2, uld5, uld3, uld6), read with `thorim.py --chainwait/--chains/--blizzard`,
`postmortem.py --death`, and session scratchpad `thorim_r27/` scripts over the 49 hard-mode pulls since 11-24 18:00
(`step_walks.py`, `replay2.py`, `lookahead.py`).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | **kill, hard, 12** | Blizzard 1 (ring, crossing step, +114 s), CL 1 (tank to slot 0, +132 s), then tanks +147 s, Thorim melee 8, US 2 |
| uld4 (A) | wipe, hard, 2.1% | Blizzard 3 (ring, crossing steps, +45/+77/+79 s), LC 1 (camp +60 s), CL 1 (seed slot +117 s), then tanks +157 s, Thorim melee 21, LC 2, Blizzard 1, US 1, Frostbolt 1 |
| uld2 (B) | wipe, hard, 33.2% | LC 1 (ring +90 s), then tanks +114 s (Blizzard, melee), Thorim melee 23, LC 2, Blizzard 1, US 2 |
| uld5 (B) | wipe, hard, 19.1% | US 1 (ring +26 s), Blizzard 2 (Uldvak, crossing step, +115 s), then tanks +120 s, Thorim melee 25, US 1, LC 1, Frost Nova 1 |
| uld3 (C) | wipe, hard, 23.2% | pickup swing 1, CL 1 (seed slot +57 s), then tanks +67 s, Thorim melee 25, LC 3, US 2 |
| uld6 (C) | **kill, hard, 11** | pickup swing 1, Volley 1 (camp +24 s), CL 6 (camp ×2 +132 s, stepped slot 2 → slot 1 ×3 +162 s, slot 0 +177 s), then tanks +187.5 s, US 2, Thorim melee 1 |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule on this build: no composition has a hard-mode kill
with at most 5 deaths (uld1 12, uld6 11).

**Round 26 verdict (camp shelter walks wait for Chain Lightning): held in A, B and C.** `--chainwait`: 75 waits on
orbs 1-2 (A 24, B 29, C 22), released by the landing 32 and by the 1 s cap 43, wait p50 0.7-1.1 s, max 1.5; camp
chain deaths under orbs 1-2 0 (w39 2), chains of 4+ camp hits there 0 (filler 43 1); waiters hit by the chain 2
standing (uld5), 0 walking; cone on waiters 2 hit, 1 dead, none before the first tank death. Thorim %/s over the
first 30 s 0.32-0.44 (filler 43 hard 0.35-0.41), whole fight 0.42-0.52 (0.43-0.55): no loss. Filler 43 had no camp
chain death under orbs 1-2 either, so the gain is thin on one window. Watch: the cap releases more than the landing.

**Failure picked: ring melee dying to Blizzard after a step across the bunny's path** (6 of w44's 21 deaths before
the first tank death; failure 2's ring chains are larger but split over four crossing kinds with no one cause).
- uld4 Ulduat +74.27 s: on slot 2's point (2117.0, −246.4), 5.2 yd off the bunny's P3-P4 leg, the step fired with
  the bunny 9.0 yd away and ordered (2110.2, −229.8), across that leg; in zones from +74.4 s at 2.4 yd/s, the bunny
  1.9 yd off at +75.5 s, 3 ticks and a Volley, dead +77.4 s. Ulduay +34.22 s the same (order (2112.2, −229.2), bunny
  1.7 yd off at +35.5 s, 56% health), then a cone exit at +41.2 s back through the zones, dead +44.9 s.
- 49 hard-mode pulls, before the first tank death: 341 of 1,318 step orders crossed the bunny's path ahead (the
  bunny p50 ~8 yd short of the crossing, every order within 20 yd), taking 486 ticks and 11 deaths; 582 walks clear
  of it took 7 ticks; 16 of the 20 ring Blizzard deaths came within 10 s of a crossing step.
- Code: `ThorimRingBlizzardStep` and `ThorimRingBlizzardCovered` (`UldEncounter_Thorim.cpp`) act only within 11 yd
  of a zone or the bunny, ~1 s before it reaches the slot; pass 0 (clear of camp, slots, tanks and the path ahead)
  lies on the far side when the near side holds the camp or the next slot; the sweep checks the point, not the walk.
- **Classification: bug.** The step exists to get covered melee out of Blizzard (user, 2026-11-24); it starts too
  late for the walk its own passes choose. The boss doc listed the walk as unfixed.

**Fix** (`UldEncounter_Thorim.cpp/.h`, Thorim only, no size, mode or player branch; ring bots only, so a real
player is untouched): `ThorimRingBlizzardAhead` tests a spot against the bunny's next
`ULDUAR_THORIM_RING_BLIZZARD_LEAD` (8) yd of path at 11 yd; it covers a slot point in `ThorimRingBlizzardCovered`,
starts the step in `ThorimRingBlizzardStep`, and rules step points out in every pass. `ThorimBlizzardLegOf` factors
the leg lookup out of `ThorimBlizzardPathAhead`. Reader `--blizzard` counts steps whose walk crosses the bunny's path
ahead, the bunny's p50 path yards short of the crossing and ticks until the bot's next order (test in
`test_thorim.py`); boss doc: "Covered melee step out" and "A walk across the bunny's path leaves before the bunny
gets there". `pb-check` passes (syntax, pblint, codestyle, botobs).

**Replay** (`lookahead.py`: each ring bot's first step per bunny before the first tank death, 774 steps; departure
when the bunny's next N yd come within 11 yd of the bot, the same step point, 7 yd/s, 2.45 inside a zone's 9.8 yd
reach, against the zones the trace laid):

| Lead | zone bot-s, crossing steps (331) | zone bot-s, other steps (443) | more out of reach, bot-s |
|---|---|---|---|
| shipped (none) | 1,128 | 323 | - |
| 6 yd | 271 | 230 | 980 |
| **8 yd** | **147** | **229** | **1,281** (~26 a pull, ~1.7 s a step) |
| 10 yd | 110 | 229 | 1,666 |

Of the 147 left, 122 come from steps within 4 s of the bunny's spawn, which leaves no lead (196 such crossing steps,
545 bot-s shipped); the later crossings fall 583 → 25. Rejected alternatives in State (own-side step, 10 yd).

**Next window should show** (hard-mode pulls, `--blizzard`):
- crossing steps with the bunny p50 ≥ ~15 yd short of the crossing (w44 6.2-10.8) and their ticks well under w44's
  10 / 23 / 12 / 46 / 11 / 18 (uld1, uld4, uld2, uld5, uld3, uld6).
- ring melee in a zone under w44's 25.6 / 51.0 / 20.4 / 75.6 / 44.8 / 31.2 bot-s, ring Blizzard deaths before the
  first tank death ≤ 1 a window (w44 6).
- the cost: stepped out of reach up ~25 bot-s a pull (w44 165-325), melee on Thorim to +100 s still ≥ 99%, Thorim
  %/s not lower.

**Seen, not picked:** failure 2's ring chains (four crossing kinds); uld6's stepped slot 2 within 8.0 yd of slot 1
at +162 s; the cone exit walking back through live zones (uld4 Ulduay +41 s, 1 death in 49 pulls); R26's cap
releasing more waits than the landing.

**Questions for the user:** none.

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 28 (window 46: build 37cc72a94 with round 27)

**Data:** `window46-thorim.md` and `filler45-thorim.md` (session scratchpad; filler 45 holds window 44's six R26 pulls
plus three more on that build); traces `603_{13,16,14,17,15,18}_thorim_{1795603908,1795604060,1795603959,1795604071,
1795604041,1795604355}` (uld1, uld4, uld2, uld5, uld3, uld6) against R26's `603_{1,4,2,5,3,6}_thorim_17955985xx` and
`603_{28,30,29}_thorim_{1795601614,1795601936,1795601928}`, read with `thorim.py --blizzard/--chains` and session
scratchpad `thorim_r28/` scripts (`dps.py`: reach and %/s before the first tank death; `crossings.py`, `pair.py`,
`cone.py`: each chain crossing, who moved; `replay.py`: both triggers over the 58 hard-mode 25-man pulls since 11-24
18:00).

| Pool | Out | Deaths by mechanic |
|---|---|---|
| uld1 (A) | wipe, hard, 7.7% | CL 2 (tank to slot 2 +87 s, camp seed +132 s), then tanks from +147.5 s (US), Thorim melee 24, LC 2, US 1, Volley 1, Frost Nova 1 |
| uld4 (A) | wipe, hard, 0.5% | CL 3 (slot 2 to slot 1: +26.9 s under lust, +147.3 s at 5.8 yd ×2), Frostbolt 1 (ring +152 s), then tanks +191.3 s, Thorim melee 17, LC 9, CL 1, US 1, Volley 1 |
| uld2 (B) | wipe, hard, 35.8% | CL 1 (tank to slot 0 under lust +26.9 s), then tanks from +107.1 s (US), Thorim melee 21, LC 3, US 2, Volley 2, Blizzard 1 |
| uld5 (B) | wipe, hard, 32.0% | CL 2 (the opening, slot to tank to slot), then tanks +120.7 s, Thorim melee 20, LC 6, Volley 1, US 1 |
| uld3 (C) | wipe, hard, 8.8% | LC 1 (ranged +15 s, the opening), Volley 1 (+25 s), LC 2 (camp +135 s), CL 3 (stepped slot 2 into slot 1 at 2.5 yd, +162.2 s), then tanks +163.6 s, Thorim melee 17, LC 5, Volley 1, Blizzard 1 |
| uld6 (C) | wipe, hard, 30.4% | Blizzard 2 (a camp ranged, self-res into the zone, +81 s), CL 3 (camp cone steps meeting stepped slot 2's, +117.4 s), then tanks +118.4 s (Blizzard), Thorim melee 22, LC 4 |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule on this build: no kill in any composition.

**Round 27 verdict (the bunny's next 8 yd counts as Blizzard): held in A, B and C; kept.** `--blizzard`: crossing
steps with the bunny p50 13.4 / 15.6 / 12.1 / 12.0 / 18.2 / 14.7 yd short (R26 5.6-10.8); ring melee in a zone 3.9 /
12.2 / 12.8 / 6.6 / 12.5 / 13.1 bot-s (uld1, uld4, uld2, uld5, uld3, uld6; R26's 9 pulls 20.4-75.6); ring Blizzard
deaths 0 (w44 6). Cost, before the first tank death (`dps.py`): melee within 9.08 yd of him 75.8% mean against 79.9%,
melee damage −4%, raid %/s 0.484 against 0.494; stepped out of reach 268 bot-s a pull against 233 (forecast +25). Not
worse where the race is decided: first tank death p50 +134 s against +133.5, Thorim %/s over the fight 0.42-0.46
against 0.42-0.52, wipes at 0.5-35.8% against R26's 2.1-33.2% plus 2 kills of 9; 0 of 6 against 2 of 9 is within
noise on one build. Watch the reach cost.

**Failure picked: Chain Lightning crossing ring slots after a re-solve, through a body that holds** (failure 2's
largest bug share; 14 of w46's 21 deaths before the first tank death were chains).
- uld3 +162.2 s: slot 2 (Uldzai, Uldzaw, Uldzax) stepped at +150.9 s to (2123.0, −249.3), bearing 31°, clear of slot
  1 at 326°. The orb lit at +160.9 s, slot 1 re-solved to 14° and walked to (2123.9, −251.7), 2.5 yd from slot 2;
  the cast ran slot 2 ×3 into slot 1 ×3, 3 dead. A stepped bot clear of zones, the bunny's walk and the cone returned
  from `ThorimRingBlizzardStep` before any body check (`UldEncounter_Thorim.cpp:3491` before this round).
- w44 uld6 +162.5 s: slot 2 re-solved 56° → 20° on the +146.4 s orb and stepped in place at +151.4 s; it held 11 s
  8.0 yd from slot 1 on its point, 3 dead.
- uld4 +147.3 s: lit +146.03 s, slot 1 326° → 18°, slot 2 56° → 78°; slot 1 arrived in ~1.1 s, slot 2's bots, 3.4 yd
  off their point inside the 5 yd deadband, moved at +147.8 s, after the landing: `RingBodyBridgesChain` (`:619`)
  counted slot 1 only where its bots stood. Here slot 2's new point was 7.1 yd from the holder, so it stays
  (failure 5).
- Replay over 58 pulls, trigger true ≥ 0.8 s before the landing: the stepped one before 4 slot-to-slot casts (9
  dead), the deadband one before 2 (3 dead, 1 under lust).
- **Classification: bug.** The ring keeps slots out of each other's jump (R6 deadband break, R21 slot-clear step);
  both checks went stale once the slots moved.

**Fix** (`UldEncounter_Thorim.cpp`, Thorim only, no size, mode or player branch): `ThorimRingBlizzardStep` lets a
stepped bot clear of the hazards hold only while no other slot's bot or point (`RingStepChainBodies`, the camp aside)
lies in its jump; else it re-steps through the slot-clear passes only and holds when they find nothing.
`RingBodyBridgesChain` also counts another slot at its point (`RingSlotPoint`, shared with `RingStepChainBodies`).
Reader `--blizzard`: stepped bot-seconds in another living slot's jump (tested in `test_thorim.py`); boss doc: "It
breaks for a Chain Lightning bridge too", "Clear at the step is not clear for the stay". `pb-check` passes (syntax,
pblint, codestyle, botobs). Review: the re-step skips a point whose walk crosses the lit cone (R24's rule; it fires
on the lit orb), and the reader counts a slot's point only while that slot has a living floor bot (uld3 47.7 → 31.2).

**Next window should show** (hard-mode pulls):
- `--chains` "through a stepped slot: slot to slot" deaths 0 (w44-w46: 9 in 15 pulls).
- `--blizzard` "in another slot's jump" well under w46's 40.1 / 19.4 / 6.3 / 3.5 / 31.2 / 4.7; steps a few more,
  out of reach within ~10 bot-s of w46's 263 / 315 / 238 / 207 / 307 / 282.
- Ring chain deaths before the first tank death under w46's 11; R27 holding (ring in a zone ≤ ~13 bot-s, no ring
  Blizzard death); melee in reach and %/s before the first tank death not lower.

**Seen, not picked:** tank to slot chains (failure 5); camp and ring cone steps converging on one pocket (uld6 +117 s,
f45 uld5 +117 s: neither sees the other's destination); slots at 60° under lust (8.8 yd against the 8.9 jump); the
opening chain (uld5).

**Questions for the user:** Q1 in State. 27 of 38 ring-crossing chain deaths over 58 pulls came in casts whose bridge
closed in the 2.5 s before the landing, from moves on the lit orb (ring re-solve walks, re-steps, camp cone steps);
the chain lands ~1.05 s after the lit and the cone at ~4.9 s, so a ring walk can wait for the chain and still clear
the cone, as R26's camp wait does. Recommended (a).

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 29 (no new pulls; R28 merged after window 48's build)

**Data:** no pull on R28's code yet; window 46 (`window46-thorim.md`) was read in round 28. Replay of the user's Q1
over the 58 hard-mode 25-man pulls since 11-24 18:00 (73 Thorim traces on disk, 15 normal mode) with session
scratchpad `thorim_r29/replay.py` (`summary.py`, `deaths.py`, `delta.py`, `mismatch.py` read its output).

**Stop rules:** waived for Thorim (user, 2026-11-24). **Round 28 verdict:** pending, no pull on its code.

**Built: the user's Q1 (a) of round 28, ring moves on the lit orb wait for Chain Lightning** (failure 2's lit-orb
share and failure 5's lit-orb tank bridges). Classification: plan change, answered by the user.

**Found on the way: Chain Lightning never hits pets.** The replay's hop model (nearest unhit body within 8 yd)
reproduced the group order of 281 of 446 hard-mode chains with pets as bodies and 360 without, the model running on
through pets where the real chain stopped. The core says why: 62131/64390 carry AttributesEx3 0x100,
`SPELL_ATTR3_ONLY_ON_PLAYER` (`spell.reference.csv`), so `Spell::GetSearcherTypeMask` (`Spell.cpp:2161`) searches
players only and `SpellInfo::CheckTarget` (`SpellInfo.cpp:1813`) fails a non-player, including a seed
`SelectTarget(Random)` picks off the threat list (`boss_thorim.cpp:738`; `CheckCast`, `Spell.cpp:6115`). The boss
doc said pets chain ("totems and nothing else"); corrected there and in `docs/systems/observability.md`, whose
Thorim hypothesis (pets explain 7-8 hop chains) it refutes. R26's camp replay included pets.

**Replay** (per lit orb: a cast that starts by lit + 1 s holds until it lands, else the cap; a ring order from
`thorim phase 2 positioning action` or `thorim sif blizzard action` while due, ending within 8.5 yd of another
group's living floor player or another slot's point, holds; a bot inside the ring's cone line holds only if its
destination is in reach at its speed by lit + 4.3 s; a held bot stands where ordered, then walks straight; the chain
re-run hop by hop over players at the landing):

| Rule | Holds | Bot-s a pull | Hop 5+ hits | Group crossings | Chains grew / shrank | Deaths gone (reproduced chains) |
|---|---|---|---|---|---|---|
| as fought | - | - | 48 | 96 | - | - |
| destination only (the answer's text) | 996 | 13.9 | 38 | 71 | 7 / 27 | 15 of 44 (12 of 29 early) |
| **plus a clear spot (shipped)** | **703** | **10.3** | **31** | **74** | **1 / 20** | **12 of 44 (9 of 29 early)** |

Shipped rule: wait p50 0.86 s, p90 1.15, max 1.6; 591 holds before the first tank death; 587 ring walks, 77 steps, 39
walks back; bridged by a tank 314, another slot's body 301 or point 212, the camp 98; 71 start out of reach, 42 find the
bot already walking (not stopped in code); the cone test lets 16 walk; at the cone 2 held walks newly inside, 8
newly out; no held bot stands in a zone. Normal mode: 159 holds over 15 pulls. Early chains (before the first tank
death): hop 5+ hits 33 → 22.

**Fix** (`UldEncounter_Thorim.cpp/.h`, `UldTriggers_Thorim.cpp`, `UldActions_Thorim.cpp`, `UldMultipliers_Thorim.cpp`,
`UldDefinition_Thorim.cpp`; Thorim only, no size, mode or player branch, a human is a body): `ThorimRingChainWait`
gates the ring positioning walk (trigger and action, after `ThorimRingWantsMove`, no arrival latch) and the ring
Blizzard step; `RingSpotInOtherGroupJump` tests the destination (bodies and other slots' points) and the bot's spot
(bodies); `ThorimChainWaitSetOff` is shared with the camp wait; `ThorimCampConeReach` / `ThorimCampShelterInTime`
renamed `ThorimConeReach` / `ThorimWalkBeatsCone`. Per bot per lit stamp the hold releases once (`ringChainHolds`,
also in `TickThorim`), note `thorim.ringchainwait` `wait walk|step` / `none`. While waiting: the movement guard
counts the bot settled, new rule `thorim ring chain wait` blocks Reach and Charge, the chain-wait cast hold covers it.
Reader `--ringwait` (tested in `test_thorim.py`); boss doc "A ring move under the lit orb waits for the chain",
"Pets never chain". `pb-check` passes.

**Review fix:** nothing kept a held bot out of Blizzard. The replay checked zones only at the hold's start (0 of 703),
but a step fires on the bunny's 8 yd lead, which it walks in about a second, so a zone can land on a bot held for a
step. `ThorimRingChainWait` now releases a bot carrying a zone's aura (62576/62602), at the start or mid-wait; boss
doc bullet "outside Blizzard".

**Next window with R29 should show** (hard-mode pulls; R28's window comes first):
- `--ringwait`: ~12 waits a pull, p50 ~0.9 s, most released by the landing; waiters hit by the chain while walking
  ~0; cone hits on waiters ≤ 1 a window.
- `--chains`: ring-crossing chain deaths before the first tank death down about a third on R28's window, hop 5+ ring
  hits down; R27 and R28 holding.
- Watch: melee in reach and %/s before the first tank death not lower (most waits stand in reach).

**Seen, not picked:** `ThorimPetsOffRingSlot` now guards hops pets cannot take (harmless, no uptime cost; a cleanup
candidate); walks already under way at the lit are not stopped (6% of holds); the opening chain; `--phase2`'s
"bodies within 8 yd of the waiting tank" still counts pets.

**Questions for the user:** none.

**Shared code touched:** none (Thorim files and the Thorim reader); shared doc `docs/systems/observability.md`
(one bullet: Thorim's chain is player-only).

## Round 30 (window 49: build 06854755f with R28; window 50: build 0200b8827 with R29)

**Data:** `window49-thorim.md` (R28 alone) and `window50-thorim.md` (R29 on R28), session scratchpad. Traces w49
`603_{1,4,2,5,3,6}_thorim_{1795609812,1795609801,1795609807,1795609806,1795609812,1795609806}`, w50
`603_{12,7,8,10,11,9}_thorim_{1795613383,1795613189,1795613231,1795613250,1795613333,1795613241}` (uld1, uld4, uld2,
uld5, uld3, uld6), read with `thorim.py --chains/--blizzard/--ringwait/--shelters/--spree` and `postmortem.py`;
corpus figures over the 64 hard-mode pulls since 11-24 18:00 (79 valid traces) from session scratchpad `thorim_r30/`.

| Pool | w49 (R28) | w50 (R29) |
|---|---|---|
| uld1 (A) | kill, hard, 5: CL 2 (+27 s under lust; tank to stepped slot 0 +148 s), Frostbolt, US, Blizzard | wipe 36.7%: Stomp, CL 1 (+27 s under lust), LC 1 (healer +31 s), Volley 1 (same healer, rezzed), tanks from +107.5 s, melee 22 |
| uld4 (A) | wipe 34.9%: Smash, LC 5 at +76 s (both slot 1 healers) and 2 at +91 s, Volley/Blizzard 2, tanks +118 s, melee 15 | kill, hard, 6: Volley 2, LC 1, Frostbolt 1, US 1, Frost Nova 1 |
| uld2 (B) | kill, normal mode, 1 (Smash) | wipe 9.6%: LC 1 (ring +46 s), CL 1 (slot 1 seed), Frostbolt 1, tanks +161 s, melee 24 |
| uld5 (B) | wipe 33.4%: CL 1 (+102 s), tanks from +107 s (US, then Blizzard ×2), melee 23 | wipe 33.7%: tanks +114 s first, melee 22, LC 6 |
| uld3 (C) | wipe 13.3%: CL 2 (the +12 s opening chain under lust, Killing Spree), tanks +122 s, melee 21, LC 3, CL 2 | kill, normal mode, 0 |
| uld6 (C) | kill, hard, 7: Frost Nova 1, LC 2 (+121 s, slowed), tanks 4 at +171-185 s | wipe 1.2%: Frostbolt 1, CL 2 (+87 s Killing Spree; +102 s slot 0 of 4), Volley 1, tanks +107 s, melee 21 |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule: w49 has A (uld1, 5 deaths, hard mode), B only in
normal mode, C 7; w50 none.

**R28 verdict (re-step clear of another slot's jump): held in A, B and C.** Chain deaths through a stepped slot, slot
to slot, 0 in both windows (w44-w46: 9); w49 stepped bot-s in another slot's jump 9.0 / 6.3 / 4.8 / 2.7 / 0.5 (uld1,
uld4, uld5, uld3, uld6) against w46's 40.1 / 19.4 / 3.5 / 31.2 / 4.7; chain deaths 15 (w46) → 7; R27 holding.

**R29 verdict (ring moves on the lit orb wait for the chain): held in A, B and C.** `--ringwait`: 13-18 waits a pull,
p50 0.8-1.0 s, max 1.7, 47 of 78 released by the landing; waiters hit while walking 0, standing 7 (1 dead, uld6 +102 s,
its own slot of 4); cone hits on waiters 5 against the forecast ≤ 1 (1 dead, after the first tank death). Ring chain
hits per hard pull 13.0 → 7.8, hop 5+ ring hits 6 → 2 (w46 11), chain deaths 7 → 4 (A 2 → 1, B 1 → 1, C 4 → 2). No
cost: raid %/s from +30 s to the first tank death 0.47-0.55 (w49 0.43-0.57, w46 0.50-0.56), melee within 9.08 yd
66-80% (w49 69-81%, w46 71-79%).

**Failure picked: Killing Spree bridges Chain Lightning** (failure 3; chains are the top killer before the first tank
death over 64 pulls).
- w50 uld6 +87.1 s: Uldwag (slot 2) cast Killing Spree at +83.3 s, 12.3 s after the +71 s lit, landed at
  (2111.5, −260.6), 3.3 yd behind him (275°), and stood there until it ended (+86.4 s, its positioning moves `dup`);
  walking back at the landing 4.0 yd off its point, it took the chain from slot 2 ×3 on 5.5 yd to slot 1 ×3, 1 dead.
- w49 uld3 +12.0 s: Uldzag's spree at hop 3 of 7, 2 dead in slot 0 past it.
- Corpus: 143 sprees by ring bots; 53 of the 120 after a lit began within 2 s of it (burst release at the opening,
  then the 75 s glyphed cooldown, five orb cycles); 15 chains hit a spree rogue, 13 crossing through it, 8 dead past
  it (6 before the first tank death); all 9 opening-chain deaths came in casts that hit one; cone hits 10. The 18
  sprees that began 5.5-9.0 s after a lit: no chain, no cone.
- Cause: `CombatRogueStrategy`'s `killing spree` (energy ≤ 50, burst allowed) has no Thorim gate.
- **Classification: bug.** The ring's spacing is the strategy's intent; Algalon, Mimiron and Yogg-Saron already
  block it by name.

**Second (independent, small): shelter rows inside the live cone.** w49 uld4 +76.0 s: he sat west at
(2106.8, −250.5); Ulduak and Ulduaq on slot 0's orb 2 row (2116.5, −283.35) stood 37.1° off the live axis, Ulduaw on
slot 2's (2114.5, −274.35) 35.7°, all dead; +91.0 s Ulduag on slot 0's row dead. The table (`UldEncounter_Thorim.cpp`
`ULDUAR_THORIM_SHELTER_SPOTS`) puts those rows 42.5° and 43.3° off from the tank spot, and `ThorimRangedSpot` never
tested a row against the live cone. Corpus: west at 17% of cones before the first tank death; rows ≤ 37.2° off had
25 occupants, 7 hit, 4 dead; rows ≥ 39.2° off 38, none hit. **Classification: bug.**

**Fix** (`UldEncounter_Thorim.cpp/.h`, `UldDefinition_Thorim.cpp`; Thorim only, no size, mode or player branch):
- `thorim killing spree hold` blocks `killing spree` for a ring bot on the floor in phase 2 except 5.5-9.0 s after
  the last lit stamp (`ULDUAR_THORIM_KILLING_SPREE_OPEN_MS` / `_CLOSE_MS`; `lightningOrbLastLitMs`, set with the lit
  stamp and kept through the dark orb, reset with the encounter, as `lightningOrbLitMs` now is too); before the first
  lit it holds.
- `ThorimRangedSpot` takes the cone step when the row itself is in the live cone (`ThorimCampSpotInLitCone`), also
  for a bot already on it; `ThorimCampChainWait` no longer counts such a row as in reach.
- Reader `--spree` (tested in `test_thorim.py`); boss doc "Killing Spree waits for the dark orb", "The table's apex is
  the tank spot; the cone's is Thorim". `pb-check` passes.

**Next window should show** (hard-mode pulls):
- `--spree`: sprees begin 5.5-9.0 s after the lit; in a chain 0 and in the cone 0 (w49-w50: 4 chains, 3 dead past);
  opening-chain deaths 0 (w49-w50: 2).
- `--shelters`: no camp bot dying on a row; with him west, orb 2's slot 0 takes a `step`.
- R28 and R29 holding (`--chains`, `--ringwait`); watch rogue damage (a spree waits up to ~11 s).

**Seen, not picked:** slowed camp walkers short of their rows (28 of 43 camp cone deaths over 64 pulls); a cone step
he is dragged across after the lit (w50 uld1 +31 s healer, 36.7° on its step); slot 2's row with him west has no step
in reach, so it still walks into 35.8°; seeds inside a slot of 4 (w50 uld6 +102 s); the cone on the tanks
(0.25k/s); Blizzard on the tanks (failure 4).

**Questions for the user:** none.

**Shared code touched:** none (Thorim files and the Thorim reader).

## Round 31 (window 51: build c9b718c29 with R30; window 50: build 0200b8827 with R29)

**Data:** `window51-thorim.md` (R30 on R29) and `window50-thorim.md` (R29), session scratchpad. Traces w51
`603_{14,17,13,18,15,16}_thorim_{1795618428,1795618485,1795618398,1795618537,1795618445,1795618452}` (uld1, uld4,
uld2, uld5, uld3, uld6), read with `thorim.py --spree/--shelters/--chains/--ringwait/--blizzard/--stalled`; corpus
figures over the 73 hard-mode pulls since 11-24 18:00 (session scratchpad `thorim_r31/`).

| Pool | w51 (R30) |
|---|---|
| uld1 (A) | wipe 15.1%: Volley 1 (+77 s), then tanks from +102.6 s, melee 22, US 3, LC 2, Volley 1 |
| uld4 (A) | **kill, hard, 3**: LC 2 (+31 s cone step 3.0 yd short under Frostbolt; +106 s healer on a stalled walk), US 1 (+187 s) |
| uld2 (B) | **kill, hard, 3**: Volley 1 (+170 s), tank melee 2 (+177 s) |
| uld5 (B) | wipe 36.0%: Smash 1 (P1 healer), CL 3 (+11.9 s, the opening chain through the corridor bear), then tanks +119.8 s, melee 22, Blizzard 1, US 1 |
| uld3 (C) | kill, normal mode, 0 (phase 2 at 3:35) |
| uld6 (C) | kill, hard, 8: Blizzard 1 (ring +79 s), CL 3 (+117 s camp ×2 and +132 s slot 2, all low health), US 1, Blizzard 1 and melee 1 on tanks, CL 1 (+192 s) |

**Stop rules:** waived for Thorim (user, 2026-11-24). Done rule on R30's build: A (uld4, 3) and B (uld2, 3) in hard
mode; C only in normal mode (uld3) or with 8 (uld6). Not polished.

**R30 verdict.** Killing Spree hold: **held in A, B and C** (uld5 had no spree): 10 sprees from ring bots, all
5.6-8.4 s after the lit, in a chain 0, in the cone 0 (w49-w50: 4 chains, 3 dead past); the opening chain deaths this
window (uld5 3) hit no spree. Shelter rows in the live cone: **not exercised**, no cone with him on the west seat
(x ≤ 2108) in w51; no camp bot died on a row (w49 uld4 4). First tank death p50 +167 s (w49-w50 +120 s), raid %/s
0.38-0.54.

**Failure picked: walks stalled by the booking, and the waiting tank's charge** (failures 2 and 3).
- w51 uld5 +9.57 s: corridor bear Uldvab, walking from the jump landing to the off-tank spot (move issued +9.26 s),
  cast `feral charge - bear` (rel 18) and landed at (2119.1, −259.4), 6.1 yd south-east of him between slot 0
  (−120°) and slot 1 (16°). Its positioning moves then came back `dup` 17 times until +14.2 s, standing still 13.6 yd
  short. The +11.9 s chain ran slot 0 ×3, 8.6 yd (lust) to Uldvab, 6.7 yd to slot 1 ×2, 8.4 yd to slot 2 ×2: 3 dead,
  the wipe's early loss.
- w51 uld4 +101.9 s: healer Ulduae's shelter walk (25.6 yd) was issued while a cast pinned it (generator up, no
  spline), then refused `dup` at +102.9, +104.0, +105.1 s while it cast instants; the cone killed it at +106.1 s, not a
  yard walked.
- Cause: `MovementAction::IsDuplicateMove` (`MovementActions.cpp:1047`) refuses a repeat of the last destination for
  `MaxWaitForMove` (5 s) whether or not the bot moves (pitfalls: "A walk stopped short is never re-issued"), and
  Thorim's phase 2 movers had no release (Hodir, Algalon, Anub'arak each have one). The charge is a
  `CastReachTargetSpellAction` (`Charge` family); `thorim tank anchor guard` covers a tank only once on its spot, and
  the walking tank's positioning action returns false until it arrives (`UldActions_Thorim.cpp:470`), so lower
  actions run each tick.
- Corpus (73 hard-mode pulls, before the first tank death; `--stalled`): 373 stalls of 1 s or more (ranged 153,
  melee 143, tank 41, heal 36; 87 right after a Killing Spree, up to 6.5 s ~6 yd off the point), 1,250 bot-s; 31 of
  290 camp cone hits and 6 deaths on stalled bots; 12 chains through a stalled bot, 12 dead past it (10 in opening
  chains: the charged bear in 5 with 8 dead, a spree rogue in 2). Tank charges while the other tank held him: 49.
- **Classification: bug** (both). The walks are the strategy's own; the waiting tank's place is the off-tank spot
  (user, 2026-11-22).

**Fix** (Thorim files only, no size, mode or player branch):
- `ThorimReleaseStalledWalk` (`UldEncounter_Thorim.cpp`) clears `last movement` when the bot isn't moving and its
  booking is over `ULDUAR_THORIM_WALK_STALL_MS` (500) old; `ThorimPhase2PositioningAction` and
  `ThorimSifBlizzardAction` call it right before their `MoveTo` (after every wait and hold).
- `thorim waiting tank charge hold` (`UldDefinition_Thorim.cpp`): `Block` on `Family::Charge` for a tank while
  `ThorimTankBoundForOffTankSpot` (phase 2, on the floor, its phase 2 spot is the off-tank spot). The anchor with no
  spot (R20) still charges.
- Reader `--stalled` (tested in `test_thorim.py`); boss doc "A stalled walk re-issues after 0.5 s", "A tank bound
  for the off-tank spot holds its charges". `pb-check` passes.

**Next window should show** (hard-mode pulls):
- `--stalled`: refused repeats near 0 (w51 12-43 a pull), stalls of 1 s or more only cast pins (re-issued), well
  under w51's 3-9 a pull; cone hits and deaths while stalled 0; charges from a tank while the other held him 0
  (w51 3 of 5 hard pulls had one).
- `--chains` at +12 s: no tank group between two ring slots; `--spree` rogues back on their point ~1 s after the
  spree ends.
- R29 and R30 holding; melee in reach and %/s before the first tank death not lower.

**Seen, not picked:** cast-time spells pinning camp walkers in the lit cone (R23 breaks only channels; a candidate if
`--stalled` shows re-issued pins dying in the cone); low-health camp bots finished by a 2-hit chain (uld6); Volley on
the camp; slots at 60° under lust (8.8 yd against the 8.9 jump: uld5's slot 1 to slot 2 hop); Blizzard on the tanks.

**Questions for the user:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 32 (window 53b: build ed8522b9b with R31, uld1-uld30)

**Data:** `window53b-thorim.md` (session scratchpad `window53/window53b/`), regenerated with `raidtest.py report`;
`thorim.py --summary/--stalled/--shelters/--ringcone/--blizzard` on all 30 traces; corpus replays over the 94
hard-mode pulls since 11-24 18:00 (session scratchpad `thorim_r32/`).

**Per pull** (hard mode unless noted; before the first tank death, then the first tank death):
A: uld1 wipe 0.5% (Blizzard 2, Frostbolt 2; +188 s), uld4 wipe 28.8% (LC 2 on west-seat rows; +119 s), uld7 **kill 3**
(LC 3: a ring Blizzard step across the cone), uld10 normal kill 0, uld13 kill 19 (Volley 1, LC 2 ring; +193 s), uld16
wipe 0.1% (+161 s), uld19 normal kill 0, uld22 kill 11 (CL 3, LC 2 camp; +190 s), uld25 wipe 2.5% (Frostbolt,
Volley; +172 s), uld28 **kill 3** (LC 2 slowed camp; +187 s). B: uld2 normal kill 0, uld5 wipe 39.5% (+86 s), uld8
normal kill 1, uld11 normal kill 0, uld14 wipe 14.6% (LC 2 slowed slot 5; +123 s), uld17 wipe 8.4% (+139 s), uld20
wipe 21.7% (Volley; +116 s), uld23 **kill 5** (+179 s), uld26 wipe 15.3% (+106 s), uld29 wipe 17.0% (+137 s). C: uld3
normal kill 1, uld6 wipe 20.4% (LC 3 on west-seat rows; +159 s), uld9 wipe 6.1% (LC 1; +135 s), uld12 wipe 4.4%
(Volley, CL 3 in one chain, LC 2; +188 s), uld15 kill 7 (CL 1; +180 s), uld18 kill 8 (Volley, CL, LC; +173 s), uld21
wipe 28.3% (Frost Nova 2, LC 1 ring, CL 1; +115 s), uld24 wipe 1.0% (melee 2 at +25 s; +171 s), uld27 wipe 11.6%
(Frost Nova, LC 2; +120 s), uld30 wipe 9.8% (LC 3, Blizzard; +139 s).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 1, C 0 of 10. Not polished.

**R31 verdict: held in A, B and C.** Stalls of 1 s or more 0-5 a pull (w51 3-9), nearly all a ranged bot's first
walk at +1.3-1.9 s or a rogue after Killing Spree; refused repeats 0-16 a pull (w51 12-43); cone hits on a stalled
bot 0, deaths while stalled 1 (uld5); chains through a stalled bot 0; charges from a tank while the other held him 0
in 30 pulls (w51 3 of 5). No opening chain death at +12 s.

**Failure picked: Lightning Charge before the first tank death** (26, the top mechanic; failure 2 and part of 5).
- Rows inside the live cone: `--shelters` (new count) shows 50 camp bots whose row lay within 40° of the live axis
  in 9 pulls; R30's cone step took 34 (3 hit, 2 dead) and left 16 on the row in uld4, uld6, uld12, uld27 (west
  seat; 14 hit, 9 dead), as `ThorimRangedSpot` (`UldEncounter_Thorim.cpp:1073`) latched `stepSought` after one
  search: uld27 +101.4 s, Ulecan searched at +102.1 s from home under a Volley that lifted 70 ms later (reach
  3.5 yd/s × 3.6 s), then walked 25 yd to its row at 35.6° and died there at +105.8 s; uld6 +146.4 s, slot 2's
  45° point lay 22 yd from home against the 20 yd cap (`ThorimCampConeStep`, `:879`), three dead on the rows at
  +151.2 s. Replay (search each 0.5 s, full
  reach for a row in the cone; no navmesh, speed from the bot's slows, the chain wait not modelled) over the 94
  pulls: of 87 unstepped walks to rows in the cone (44 hit, 27 dead) a step reachable before the cast exists for 65,
  26 of the hit and 14 of the dead; w53b 8 of 13 hit, 5 of 8 dead. It overstates: it finds a first-search step for
  47 walks the live code left on the row.
- uld7 +150.2 s: slot 0's three melee in Blizzard 4, 51-54° off orb 2's cone, got a `thorim sif blizzard action` step
  to (2126.25, −249.49), 53° off its far side; the walk passed 5.8 yd in front of him and the cast at +151.2 s killed
  all three. `ThorimRingBlizzardStep` (`:3700`) tested `RingWalkCrossesLitCone` only when the bot stood clear; 5 such
  orders over 94 pulls, 4 dead.
- **Classification: bug** (both): the strategy already means the camp and ring out of the lit cone.

**Fix** (Thorim files only, no size, mode or player branch): `RangedShelter::stepSoughtMs` lets a failed camp cone
step search again each `ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS` until it finds a point; `ThorimCampConeStep` takes
`ThorimConeReach` uncapped when the row lies in the live cone. Every `ThorimRingBlizzardStep` pass rejects a point
whose walk `RingWalkCrossesLitCone`. Reader: `--phase2` healers line, `--shelters` rows in the live cone,
`--ringcone` Blizzard steps across the lit cone (tested); boss doc. `pb-check` passes. Review: `--shelters` takes
a walker's row from its slot and orb (`ULDUAR_THORIM_SHELTER_SPOTS`), so a bot stepped on its first search counts
too; it counted only bots first noted heading to the row.

**Next window should show** (hard-mode pulls):
- `--ringcone`: Blizzard steps across the lit cone 0; no ring cone death walking for `thorim sif blizzard action`.
- `--shelters`: rows in the live cone stepped in nearly all (w53b 34 of 50), hits well under 17, deaths ≤ 3
  (w53b 11); camp cone deaths before the first tank death under 20 in 24 pulls; `--chains` camp crossings not up.
- R31 holding; first tank death and %/s not lower.

**Seen, not picked:** ring bots stranded 20-26 yd out in the lit cone (failure 5, needs a probe on the ring step
search); slowed walkers on slot 5's long rows; the gauntlet's late tail (6 normal-mode pulls); Frost Nova deaths at
+13.5 s.

**Q1 for the user (plan change, a roster choice):** should Thorim 25-man hard mode take a fifth healer in place of
an arena DPS (the roster's italic one: A holy priest, B resto druid, C holy paladin; the gauntlet squad unchanged)?
Why: the race is lost on the tanks, and the tanks on healing: healer mana runs 68% → 39% → 16% at +0/+120/+180 s,
the first tank death falls at p50 +160 s against the ~+205 s a kill needs, and up to it the tanks take 6.8-9.7k/s
against 6.2-9.3k/s healed. One healer more is ~25% more healing and mana for ~5% less damage (1 of 19 DPS).
Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 33 (window 55b: build 2676bc65a with R32, uld1-uld30)

**Data:** `window55b-thorim.md` (session scratchpad `window55r/window55b/`); its 30
traces (`603_61`-`603_91`, epochs 1795692193-1795693147); `thorim.py --summary/--deaths/--shelters/--ringcone/--stalled/
--chains/--chainwait/--ringwait/--blizzard/--spree` and the new `--chaintiming` on all 30; w53b's 28 traces for
comparison; `batch.py --verify`; session scratchpad `thorim_r33/` (`gaunt.py`, `early.py`, `cltiming.py`,
`cldelay.py`, `predict.py`, `chainpos.py`).

**Refactor check** (first build after `2676bc65a`): `batch.py --boss thorim --since 2676bc65a --verify` 30/30 pass all
18 checks; per-pull note rates within ~30% of w53b except `thorim.petrecall` 15 → 46; gauntlet segment medians
unchanged (Colossus 22.7 / 22.4 s, Giant 30.7 / 30.6 s, Giant dead to phase 2 21.6 / 21.5 s). No regression found.

**Per pull** (hard mode unless noted; before the first tank death, then the first tank death):
A: uld1 wipe 24.3% (CL 1, Volley 1, LC 1; +136 s), uld4 kill 22 (none; +151 s), uld7 kill 8 (LC 2; +156 s), uld10
normal kill 2, uld13 wipe 5.3% (Volley, Blizzard; +141 s), uld16 **kill 4** (CL 3; +203 s), uld19 normal kill 0, uld22
**kill 5** (LC 2, Volley, Frostbolt; +148 s), uld25 kill 7 (Volley 2, LC 2; +189 s), uld28 kill 15 (CL 1; +137 s).
B: uld2 kill 18 (none; +124 s), uld5 wipe 43.1% (LC 1; +98 s), uld8 wipe 18.4% (CL 3 camp, LC 2; +168 s), uld11
**kill 4** (LC 1; +186 s), uld14 wipe 14.3% (CL 2; +160 s), uld17 normal kill 0, uld20 wipe 31.6% (CL, LC; +118 s),
uld23 wipe 4.3% (Champion at +9 s, Volley; +168 s), uld26 wipe 49.1% (pickup swing, LC, Volley; +100 s), uld29
wipe 24.8% (CL, LC, Frost Nova; +138 s). C: uld3 normal kill 2, uld6 wipe 4.1% (LC 1, CL 4; +194 s), uld9 normal
kill 2, uld12 normal kill 0, uld15 wipe 40.0% (CL, LC; +117 s), uld18 wipe 14.7% (CL 6, LC 1; +180 s), uld21 wipe 8.8%
(CL 4, LC 4; +179 s), uld24 wipe 16.9% (Volley 2, LC 3, CL 1; +166 s), uld27 normal kill 0, uld30 normal kill 4.

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 1, C 0 of 10. Not polished.

**R32 verdict: held in B and C, partly in A.** `--shelters` rows in the live cone: A 26 (stepped 18, hit 8, dead 4:
uld22's two unstepped, uld25's two), B 13 (12, 1, 0), C 8 (6, 2, 1); all 47 (36, 11, 5) against w53b's 50 (34, 17,
11). Camp cone deaths before the first tank death 17 in 22 pulls (w53b 20 in 24). `--ringcone` Blizzard steps across
the lit cone 1 (uld1 +145.6 s, after the first tank death, 1 dead). R31: stalls of 1 s+ 0-5 a pull, cone hits on a
stalled bot 0, charges off the off-tank spot 0.

**Failure picked: Chain Lightning before the first tank death** (28, the top mechanic; w53b 9).
- `--chaintiming` over 22 hard pulls: 182 casts on 277 lit orbs; start after the lit p50 0.85, p90 2.0, max 3.1 s
  (w53b p50 0.72, p90 1.1, max 1.5); 65 started past 1 s, 37 past 1.5 s (w53b 37, 1); 16 of the 28 chain deaths came
  in casts started past 1 s. Each cast starts p50 68 ms, p90 218 ms past a whole 15 s cycle after the one before (w53b
  51 / 125) while the cone cycle is 14.98 s, so the chain drifts later through the fight.
- The waits for the chain end at lit + 1 s when no bar has started (`ThorimChainWaitDue`, `ThorimLightning.cpp:82` on
  Custom), so walkers set off before late casts. `--chainwait`: 234 camp waits, 112 released by the cap, 6 hit walking,
  chains with 4+ camp hits 3, camp chain deaths under orbs 1-2 before the first tank death 7 (w53b 120 by the cap, 0,
  0, 0). `--ringwait`: 333 ring waits, 187 by the cap, 20 hit walking.
- uld8 +115.5 s, orb 2: slot 1's three waiters released at +116.5 walked toward (2118.4, −285.3); the cast started at
  +117.1 (1.65 s after the lit) and landed at +117.8 from slot 2's walker through them at (2122.1, −276.3) into
  slot 0's row: 7 camp hits, slot 0's three dead at hops 5-7. uld14 +130.7 s: slot 1's three ring waiters released by
  the cap walked at +131.8 to (2116.1, −263.2), 8.0 yd from slot 2; cast at +132.1 (1.39 s), slot 2's two dead.
- **Classification: bug.** The strategy means those walks to wait for the chain (R26, R29); the 1 s cap was set on
  casts that started by 1.5 s.

**Fix** (Thorim files only, no size, mode or player branch): the tick records the cast start
(`chainLightningStartMs`); `ThorimChainWaitEndMs` (State R33 line) feeds `ThorimChainWaitDue` and
`ThorimChainWaitSetOff`, so both waits and their reach guards follow it. Reader `--chaintiming` (tested); boss doc.
`pb-check` passes.

**Replay** (`predict.py`, w55's 22 hard pulls): 60 of the 65 casts past 1 s would start inside the wait (16 deaths
before the first tank death in them, the most it can save); the wait's end grows on 118 of 277 lit orbs, p50 0.5 s,
p90 1.4 s, 54 of them orbs with no cast. On w53b: 37 of 37 held, ends grown p50 0.2 s.

**Next window should show** (hard-mode pulls):
- `--chainwait` / `--ringwait`: released by the cap well under w55's 112 of 234 / 187 of 333; waiters hit walking
  ~0 (6 / 20); camp chain deaths under orbs 1-2 before the first tank death ≤ 1 (7), chains of 4+ camp hits ≤ 1 (3).
- `--chaintiming`: deaths in casts started past 1 s well under 16; Chain Lightning before the first tank death under
  15 (28).
- No new cone deaths on waiters (w55: camp 5, 2 before the first tank death; ring 2); Thorim %/s not lower.

**Seen, not picked:** ring slot-to-slot chains not from late casts (uld18 +27.1 s: slot 1 re-solved 14° toward slot 0's
bodies resting 4.7 yd off their point; 4 dead); phase 1 deaths 11 (uld30 Giant Stomp 3, Colossus Smash 3); C's five
normal-mode pulls (three after phase 1 deaths); Lightning Charge 24.

**Q1 for the user (asked again; plan change, a roster choice):** should Thorim 25-man hard mode take a fifth healer in
place of an arena DPS (the roster's italic one: A holy priest, B resto druid, C holy paladin; the gauntlet squad
unchanged)? Why: the refactor build shows the same race. Over 22 hard-mode pulls the first tank died at p50 +153 s
(98-203) against the ~+190-230 s a kill needs at 0.38-0.52 %/s; up to it the tanks took 6.1-10.1k/s against
5.6-9.8k/s healed, and the four healers' mean mana ran 65% → 55% → 38% → 8% at +0/60/120/180 s. One healer more is
~25% more healing and mana for ~5% less damage (1 of 19 DPS). Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 34 (window 56: build 6d49b57ea with R33, uld1-uld30)

**Data:** `window56-thorim.md` (session scratchpad `window56/window56/`); its 30 traces (`603_62`-`603_120`, epochs
1795707051-1795707748); `thorim.py --summary/--chaintiming/--chainwait/--ringwait/--chains/--shelters/--ringcone/
--blizzard/--stalled/--spree` on all 30, and the new `--drift`, `--gauntlet` and `--deaths` line; session scratchpad
`thorim_r34/` (`early.py`, `tanks.py`, `tankbreak.py`, `manacd.py`, `waiters.py`, `drift.py`, `reachmoves.py`,
`crossmovers.py`, `reachcone.py`, `gaunt2.py`, `at.py`).

**Per pull** (hard mode unless noted; deaths before the first tank death, then the first tank death):
A: uld1 **kill 4** (CL 1; +187 s), uld4 kill 6 (CL 2, LC 2; +200), uld7 **kill 3** (CL 1, LC 1; none), uld10 wipe
19.4% (CL 2, Volley 2, LC 1; +67), uld13 wipe 9.9% (CL 3, LC 2; +173), uld16 **kill 1** (none; none), uld19 **kill 5**
(CL 3, LC 1; none), uld22 kill 11 (CL 2, LC 1, Frostbolt; +176), uld25 **kill 3** (CL 2, Volley; none), uld28 **kill
4** (none; +121). B: uld2 wipe 18.0% (none; +147), uld5 wipe 15.6% (LC 1; +129), uld8 wipe 23.9% (CL, LC; +121),
uld11 normal kill 0, uld14 wipe 11.4% (none; +133), uld17 wipe 9.5% (CL 1; +156), uld20 **kill 5** (none; +137),
uld23 wipe 13.8% (LC 2, Frostbolt; +155), uld26 normal kill 0, uld29 wipe 27.4% (LC 1; +107). C: uld3 **kill 4** (LC,
Volley; +203), uld6 kill 17 (LC 1; +156), uld9 normal kill 0, uld12 normal kill 0, uld15 normal kill 1, uld18 wipe
22.2% (LC 4, CL 2, Blizzard; +123), uld21 wipe 0.6% (LC 1; +181), uld24 wipe 2.0% (CL 1; +148), uld27 **kill 5** (CL
2; +168), uld30 **kill 3** (none; +174). Phase 1: Runic Smash 5 (uld1, uld3, uld7, uld16, uld19).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 1, C 3 of 10 (counted from the
traces' hard-mode latch). Not polished.

**R33 verdict: partly held (deaths in casts past 1 s A 9, B 0, C 2).** Over 25 hard pulls (w55 22): camp
waits 304, released by the cap 143 (w55 112 of 234); waiters hit walking camp 0, ring 5 (6, 20); camp chain deaths
before the first tank death 4 (7); casts past 1 s 68 of 198, past 1.5 s 18 (65 of 182, 37); deaths in casts past
1 s 11 (A 9, C 2; w55 16); Chain Lightning before the first tank death 23, 0.92 a pull (A 16, B 2, C 5; w55 28,
1.27). Cost: camp waiters dead by the cone 9, 5 before the first tank death (w55 5, 2), about half under orbs that
cast nothing.

**Failure picked: Chain Lightning before the first tank death** (23, the top mechanic). By cause: in the seed's group
8, slot to slot 6, tank to slot 2, camp and ring 7. `crossmovers.py`: in two lethal crossings a body stood where
`reach melee` had walked it off its slot.
- `ReachTargetAction::isUseful` wants `IsWithinCombatRange(target, 0.75)`, 0.75 + 1.5 + his 6.25 = 8.5 yd, inside the
  8.8 ring (`ThorimCommon.h:120`), and the `thorim movement guard` passes `Family::Reach`
  (`ThorimDefinition.cpp:168`), so it walks ring bots straight at him from wherever they stand. Ring bots' reach
  walks over 25 hard pulls: 1091, 280 ending past 20° off the slot's solved bearing; 172 right after a step's end,
  p50 14°, p90 109° off.
- uld25 +87.1: Uldtaf's step ended at 4:21.004 4.3 yd off slot 1's point (278°), counted arrived (`GetDistance` nets
  his 1.5 reach: 2.8 < 3) though 9.4 yd from him; `reach melee` walked slot 1 to (2114.5, −264.03), 27° off, 5.5 yd
  from slot 2 walking to its relaxed 330°; the chain crossed slot 2 → slot 1, 2 dead. uld7 +26.9: reach walks at
  +19-20 s left slot 2 at 37-42° against its 77°; tank → slot 2 → slot 1, 1 dead.
- **Classification: bug.** The ring means bots to hold their slot bearing (solver ≥60° apart); a generic mover
  undoes it. Reach walks crossing the lit cone: 1 of 163 under a lit orb, so the cone is not the issue.

**Fix** (Thorim files only, no size, mode or player branch): `thorim ring reach hold` blocks `Reach` for a ring bot on
the floor with a slot whose target is Thorim (`ThorimRingOwnsReach`); `ThorimRingWantsMove` also walks a bot out of
his melee range (`IsWithinMeleeRange`) to its slot point when the point lies in range. Reader `--drift` (and
`--gauntlet`, `--deaths`' before-the-first-tank-death line), tested; boss doc (also its stale Sif Frostbolt kick line).

**Next window should show** (hard-mode pulls, `--drift` to the first tank death):
- reach melee moves ~0 (w56 759, 164 ending past 20° off); ring bots past 20° off the slot ≤ 10% (w56 12.2%, reach
  2.4 points of it); past 9.0 yd from him not above w56 (5.3%, per pull 3.6-11.0%).
- Chain Lightning slot to slot plus tank to slot before the first tank death under 8 (8); all of it under 20 (23).
- Thorim %/s not lower (p50 0.47).

**Seen, not picked:** the late gauntlet (5 normal-mode pulls, all B/C, Giant fights 34.5-37.5 s); B's race (7 of 8
hard wipes, mana +120 s p50 31%); camp Lightning Charge on slowed walkers (18); Blizzard-stepped melee out of reach
(geometry); Runic Smash 5 in phase 1; R33's camp waiters dead by the cone.

**Questions:** none (Q1 answered: four healers).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 35 (window 57: build 42db19dba with R34; window 56: build 6d49b57ea with R33)

**Data:** `window57-thorim.md` and `window56-thorim.md` (session scratchpad `window57/window57/`, `window56/window56/`);
w57's 30 traces (`603_61`-`603_98`, epochs 1795717942-1795718670) and w56's 30; `thorim.py --summary/--drift/
--gauntlet/--chains/--chaintiming/--shelters/--ringcone` and the new `--swings` on all 60; scratch scripts in the
session scratchpad `thorim_r35/`.

**Per pull** (hard mode unless noted; deaths before the first tank death, then the first tank death):
A: uld1 wipe 24.4% (LC 3, Volley 2; +111 s), uld4 kill 7 (LC 2, Blizzard; +121), uld7 wipe 3.7% (LC 6, Volley 2, CL;
+187), uld10 kill 7 (Frostbolt 2, Volley; +167), uld13 **kill 5** (none; +107), uld16 wipe 24.2% (LC; +139; phase 1
Honor Guard, Cleave), uld19 wipe 3.5% (LC 3, CL 2, Frostbolt; +188), uld22 **kill 0**, uld25 normal kill 0, uld28 kill
6 (CL; +163). B: uld2 wipe 12.4% (CL 4, Volley, LC; +164), uld5 wipe 26.9% (none; +123), uld8 wipe 35.9% (CL 2, Frost
Nova, melee; +119), uld11 normal kill 0, uld14 wipe 22.9% (none; +107), uld17 normal kill 0, uld20 wipe 20.8% (CL 2;
+131), uld23 wipe 13.9% (CL 2, LC; +147), uld26 wipe 15.7% (CL; +125), uld29 wipe 6.2% (none; +143). C: uld3 wipe 21.7%
(CL 3; +72), uld6 normal kill 0, uld9 wipe 21.6% (CL, LC; +137), uld12 wipe 2.1% (CL; +118), uld15 wipe 7.9% (LC 2, CL,
Volley; +170), uld18 normal kill 0, uld21 **kill 4** (none; +179), uld24 normal kill 0, uld27 **kill 2** (none; none),
uld30 wipe 1.4% (none; +94).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 0, C 2 (traces' hard-mode latch;
the report's raw 3/2/5 counts six normal kills). Not polished.

**R34 verdict: no effect on its target; backed out.** Over 24 hard pulls (w56 25): `reach melee` walks 0 (1091), but
ring time past 20° off the slot 13.2% (12.2%; A 13.0, B 12.6, C 14.0), past 9 yd 5.8% (5.3%); Chain Lightning before
the first tank death 21 (23; A 4, B 11, C 6 against 16, 2, 5); slot-to-slot chain deaths over phase 2 11 (11). Thorim
%/s to min(first tank death, +100 s) p50 0.487 (0.491). Against it: ring moves per bot-minute ~4.6 (3.6), and the
gaps between his swings on a tank with 3+ melee in his front half 57% of all (48%), landed swings on the tanks
0.46/s (0.44), his melee on the tanks 3.3k/s (3.0), first tank death p50 +138 s (+156), hard clean 4 of 24 (10 of 25).
Not called a regression on one build (w55 was 3 of 22), but it bought nothing and the walk to the boundary slot
points plausibly feeds the parry haste below.

**Failure picked: the race, Thorim's melee on the tanks.** Root cause (new): his swing is parry-hastened.
- `creature_template` 32865/33147: `BaseAttackTime` 1500, one weapon (`creature_equip_template` 45900 only),
  `flags_extra` 524289 | 0x80000000, no `NO_PARRY_HASTEN` (0x8); `Unit.cpp:2044-2075` cuts a parried creature's
  timer by 40% of its swing (to 20% when under 60%). Gaps under 1.2 s are therefore parries: 34.7-47.1% of the gaps on
  one tank (w56 n 1371, w57 n 1248).
- By melee within 9.6 yd in his front half over the gap: w56 0 / 1-2 / 3+ mean 2.11 / 2.42 / 1.80 s (under 1.2 s
  34.7 / 33.1 / 47.1%), w57 2.00 / 2.37 / 1.82 s (40.7 / 30.2 / 46.2%). uld30 w57 (tank dead +94 s): 3+ in 71% of
  gaps, mean 1.40 s against 2.82 with none; three swings in 1 s killed the holder (4:35.6-4:36.6).
- Front-half melee sit at 70-90° off his facing (80% of them in w57, 68% in w56): the side slots at anchor ±90°
  (`ThorimRing.cpp:51-54`, `SlotBearing`) are on the boundary by construction (boss doc kept 90° for chain margin).
- The waiting tank stands in his front half within 9.6 yd for ~100% of gaps and attacks (w57 first 8 traces: maul
  193, mangle 86, devastate 42 ... as often as the holder), so the 0-front bucket still runs 35-41% under 1.2 s.
- **Classification: plan change** (slot positions, the waiting tank's job): Q1.

**Fix** (Thorim files only): R34 backed out (`ThorimRing.cpp/.h`, `ThorimDefinition.cpp` match be3165c75). Reader
`--swings` (tested), boss doc: the reach paragraph, the parry-haste measurement, Frost Nova's real timing (5.1 s from
teleport to root, so escapable), the reader entry.

**Next window should show** (hard pulls; `--drift`, `--swings`):
- `reach melee` walks back to ~1000; drift past 20° about 12-13%.
- gaps with 3+ front-half melee back near 48%, landed swings on the tanks ~0.44/s, first tank death p50 ≥ +150 s.
- Chain Lightning before the first tank death not above 23. If the race does not recover, w57's drop was noise.

**Seen, not picked:** Frost Nova roots at the lit (Q2): she lands 5.1 s before the root (2.5 s wait + 2.5 s cast,
`ct` 2500), not 2.5 s as the boss doc had it; w57 12 of 20 camp Lightning Charge deaths before the first tank death
were rooted (w56 6 of 19), roots mostly +2.1-2.5 s after the lit, dispels at +2.7-4.7 s too late for a 17-27 yd row.
Healers dispel Sif's Magic slows ~0.34 casts/s. The late gauntlet (6 normal). B's race (8 of 8 hard wipes).

**Questions:**
- **Q1. Pull the ring's side slots behind his front half?** His swing is parry-hastened, and with 3+ melee in his
  front half it comes every 1.80 s against 2.0-2.1 s with none (~15% more of his melee, about half the tanks'
  intake, the race that kills every wipe). The side slots sit at anchor ±90°, exactly on the boundary. Moving them to
  ±105° keeps them behind with the facing jitter seen (front-half melee are 70-90° off), at the cost of the
  side-to-back gap: 10.7 yd instead of 12.4 against Chain Lightning's 8.5 yd reach. A second lever: the waiting tank
  stops meleeing from the off-tank spot (it takes him with the taunt anyway). Recommended: ±105° now, the waiting
  tank later if `--swings` still shows the 0-front gaps under 1.2 s near 40%.
- **Q2. Step ranged out of Sif's Frost Nova?** She teleports, then roots everyone within 15 yd 5.1 s later for 6 s.
  A rooted camp bot cannot leave a lit cone: 12 of 20 camp Lightning Charge deaths before the first tank death in
  w57. The 16 yd back-off was rejected for damage only (2-4% of incoming). Recommended: yes, camp and healers within
  16 yd of her landing spot walk to 16+ yd during the 5 s (ring melee and tanks stay).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 36 (window 58: build 20de5e95b, R33 code after R35's backout; window 56: build 6d49b57ea with R33)

**Data:** `window58-thorim.md`, `window56-thorim.md` (session scratchpad `window58/window58/`, `window56/window56/`);
w58's 30 traces (epochs 1795725361-1795725405), w57's and w56's 30; the reader's sections and the new `--reaction`
on all 90; scratch scripts in the session scratchpad `thorim_r36/`.

**Pace:** w58 unstarved (snapshot gap mean 250 ms in every pull, no 10 s stretch past 301 ms); w56 14-49% of each
pull in gaps past 350 ms, w57 up to 42%. Health p50 at +60/120/150/180 s w58 71.6/41.2/25.4/12.9%, w56
72.0/40.8/24.8/11.5%: the same race.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 9 (LC 5, Volley; +198), uld4 wipe 0.6% (Frostbolt, CL, LC; +180), uld7 **kill 5** (CL 2, LC; +157),
uld10 wipe 5.1% (LC, Volley; +151), uld13 normal kill 0, uld16 **kill 1** (none; +168), uld19 wipe 3.3% (none;
+120), uld22 **kill 1** (Volley; none), uld25 wipe 1.4% (none; +151), uld28 wipe 10.8% (LC 2; +137).
B: uld2 wipe 18.2% (Frost Nova, LC; +124), uld5 wipe 15.5% (none; +108), uld8 wipe 18.1% (none; +108), uld11 wipe
16.8% (none; +156), uld14 wipe 35.1% (CL; +107), uld17 wipe 5.8% (Blizzard 2, Volley; +173), uld20 wipe 12.9%
(Unbalancing; +116), uld23 wipe 16.4% (LC 4; +147), uld26 wipe 49.4% (LC 5, CL 3, Volley; +107), uld29 wipe 17.3%
(LC; +119).
C: uld3 wipe 1.2% (Volley, Frost Nova, CL; +171), uld6 wipe 15.4% (Volley 2, LC; +167), uld9 kill 6 (CL 2, Volley;
+152), uld12 wipe 19.1% (CL 6, Volley, Frostbolt, LC; +183), uld15 wipe 9.9% (LC; +153), uld18 wipe 3.7% (LC 2, CL,
Blizzard; +190), uld21 normal kill 0, uld24 wipe 17.6% (CL; +150), uld27 normal kill 1, uld30 wipe 3.2% (Volley;
+172).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 3, B 0, C 0 (traces' hard-mode latch;
the report's raw 4/0/2 counts three normal kills). Not polished.

**R35 verdict (R34 backed out): reach and drift back, the race did not recover.** Hard pulls, w58 (w57, w56):
`reach melee` walks to the first tank death 846 (0, 759); drift past 20° 11.6% (13.2, 12.2); swing gaps with 3+
front-half melee 57% (57, 48); landed swings on the tanks 0.46/s (0.47, 0.44); first tank death p50 +151 s (134,
155); Chain Lightning before it 18 (21, 23); hard clean 3 of 27 (4 of 24, 10 of 25). The front-half share stayed
57% without R34, so R34 did not cause it; w56's 10 clean on this code was the high end of the spread. Per
composition w58 / w56: A clean 3 of 9 / 6 of 10, first tank death +154 / +175; B 0 of 10 / 1 of 8, +117 / +135;
C 0 of 8 / 3 of 7, +169 / +168.

**Failure picked: Lightning Charge on the camp walkers** (26 before the first tank death, the worst after the race,
whose fix waits on Q1). w56-58 camp deaths to it before the first tank death: 60 (rooted 22, chain waiters 19,
refused re-targets 11; overlapping). Two root causes are bugs (the strategy means the bot to walk at the lit):
- **A cast in progress blocks the walk.** `PlayerbotAI::UpdateAI` (`PlayerbotAI.cpp:340-418`) waits out a
  preparing spell, running no strategy or tick for that bot; R23 broke channels only. `--reaction`, w56-58 before
  the first tank death: 276 of 720 sheltering camp bots called their shelter over 0.8 s after the lit (w58 98 of
  277), mostly after a Chain Heal, Shadow Bolt, Incinerate, Lightning Bolt or Fireball begun just before; the cone
  hit 27% (75) of them against 12% (53) of the rest, 25 dead against 32.
- **The bot's own walk refuses its re-target.** `IsWaitingForLastMove` (`MovementActions.cpp:1059-1071`) turns away a
  combat move while the previous combat walk's time runs: row to cone step, home to row, walk to chain wait. w58
  uld26 +101 s: Ulebau's step `wait ... held by combat 3.6s`, it and Ulebad dead 21 yd short. 63 bot-windows, 28
  hit, 7 dead.

**Fix** (Thorim files only):
- `ThorimTickCampCastBreaks` (`ThorimCamp.cpp`, from `TickThorim`): during the 4.8 s warning any bot's tick sends
  `RequestSpellInterrupt`, once per lit stamp, to a bot-run Ranged-role member on the floor, unrooted, in the lit
  cone, whose movement-pinning cast has over 0.5 s left and ends past its set-off (the chain wait's end when it
  holds a row walk still beating the cone, else now; review: the first cut took any bridging orb 1/2 walk as held,
  so a bot whose row walk was too late after the wait kept its cast); note `thorim.castbreak`. Players' casts
  untouched.
- `ThorimReleaseRetargetedCampWalk` (`ThorimStands.cpp`, positioning action, Ranged): while an orb is lit, clears a
  combat-or-lower booking for a point over 1 yd from the new one; forced Blizzard steps keep theirs.
- Reader `--reaction` and the banner's starved flag (tested); boss doc § Shelters and Chain Lightning, reader entries.

**Next window should show** (hard pulls; `--reaction`, `--shelters`): `thorim.castbreak` notes on the order of w58's
98 late calls; calls past 0.8 s well under w58's 35%; refused re-targets near 0; camp Lightning Charge deaths before
the first tank death down from 24 toward ~15 (rooted ones stay, Q2); healer mana and the race not worse.

**Seen, not picked:** a healthstone use stops a walking bot (`UseItemAction.cpp:337-341`, shared; w58 uld6 Uldwaq
stood 2.5 s, 20 yd short, dead; ~7 unrooted stand-stills a window). Chain waiters slowed by a Volley on the walk
after (19 deaths in three windows); the wait is the user's call (R26/R33).

**Questions** (from round 35, unanswered, not built):
- **Q1. Pull the ring's side slots behind his front half?** His swing is parry-hastened; with 3+ melee in his front
  half his swings come every 1.80 s against 2.0-2.1 s with none, about 15% more of his melee, which is half the
  tanks' intake and the race every wipe loses. The side slots sit at anchor ±90°, exactly on the boundary; w58
  without R34 still had 57% of the gaps with 3+ front-half melee. Moving them to ±105° keeps them behind with the
  facing jitter seen, at the cost of the side-to-back gap: 10.7 yd instead of 12.4 against Chain Lightning's 8.5 yd
  reach. A second lever: the waiting tank stops meleeing from the off-tank spot. Recommended: ±105° now, the waiting
  tank later if `--swings` still shows the 0-front gaps under 1.2 s near 40%.
- **Q2. Step ranged out of Sif's Frost Nova?** She teleports, then roots everyone within 15 yd 5.1 s later for 6 s;
  a rooted camp bot cannot leave a lit cone: 22 of w56-58's 60 camp Lightning Charge deaths before the first tank
  death were rooted. Recommended: yes, camp and healers within 16 yd of her landing spot walk to 16+ yd during those
  5 s (ring melee and tanks stay).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 37 (window 60: build 35c2d6b00 with R36; window 58: build 20de5e95b, R33 code)

**Data:** `window60-thorim.md`, `window58-thorim.md` (session scratchpad `window60/window60/`, `window58/window58/`);
w60's 30 traces (epochs 1795730763-1795730809) and w58's 30 with `--deaths`, `--reaction`, `--shelters`,
`--swings`, `--chains`, `--gauntlet` and the new `--frostnova`; scratch in the session scratchpad `thorim_r37/`.

**Pace:** w60 unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 1, C 0 (the report's raw 7/3/3
counts six normal-mode kills: A uld22, B uld2 and uld20, C uld3, uld18 and uld27, Touch of Dominion to phase 2
154-163 s). Not polished. The report's 10 wipes are 9 (uld5, uld6, uld8, uld10, uld11, uld17, uld19, uld23, uld26).

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 0 (no tank death), uld4 kill 3 (none; +197), uld7 kill 2 (no tank death: Thorim melee, LC), uld10
wipe (CL, LC; +181), uld13 kill 0 (no tank death), uld16 kill 2 (Volley; +190), uld19 wipe (CL 4, Blizzard 2, LC;
+149), uld22 normal kill 0, uld25 kill 25 (CL 3, Blizzard 2; +163), uld28 kill 3 (LC 2; +187).
B: uld2 normal kill 0, uld5 wipe (Frostbolt, LC, melee; +117), uld8 wipe (none; +152), uld11 wipe (Blizzard, CL,
Volley; +84), uld14 kill 6 (none; +173), uld17 wipe (LC 2; +136), uld20 normal kill 0, uld23 wipe (none; +134),
uld26 wipe (Volley; +104), uld29 kill 4 (Frost Nova, Volley; +173).
C: uld3 normal kill 1, uld6 wipe (Volley; +172), uld9 kill 9 (CL 4, Volley; +187), uld12 kill 7 (LC 2; +156), uld15
kill 12 (CL 4, LC; +188), uld18 normal kill 0, uld21 kill 20 (LC; +162), uld24 kill 9 (CL 2, Blizzard, Frost Nova;
+147), uld27 normal kill 0, uld30 kill 8 (Volley; +121).

**R36 verdict: held in every composition.** Hard pulls before the first tank death, w60 against w58 (the cone
windows now taken from the cone's cast row, so both windows re-read): shelter calls past 0.8 s A 21 of 319 (91 of
264), B 13 of 241 (75 of 262), C 11 of 201 (86 of 258); 246 `thorim.castbreak` notes; re-targets refused by the
bot's own walk 1 (47); cone hits on sheltering walkers 21 (45), 8 dead (22); camp Lightning Charge deaths 8 (24).
Lightning Charge deaths before the first tank death, pulls with one: A 4 (10), B 3 (11), C 4 (5).

**Failures picked: the two answered questions** (the race and the camp's rooted cone deaths; user 2026-11-27).
- **Side slots on his front/back boundary.** `SlotBearing` (`ThorimRing.cpp:50`) put the slots at anchor +90/+180/
  +270°; his facing runs p10 −23°, p50 −6.5°, p90 +17° off the anchor (six w60 hard pulls), so one side slot is in
  his front half most of the time: melee within 9.6 yd counted by 15° band put 18.9% at anchor ±75-90° and 23.5% at
  ±90-105°. `--swings` w60: 1,450 gaps on one tank, 42.0% under 1.2 s, 52.7% with 3+ front-half melee (w58 44.6%,
  57.3%).
- **Rooted camp under the cone.** `--frostnova` before the first tank death, w60 (w58): 148 (160) landings, camp
  within 16 yd 564 (613), none stepping, past 15 yd at the root 92 (85), rooted 456 (505); rooted camp hit by the
  cone up to 4.8 s past the root's end 12 (13), 4 dead (7); Frost Nova deaths 2 (2).

**Fix** (Thorim files only):
- `SlotBearing` places the slots at anchor +105/+180/+255° (`ULDUAR_THORIM_RING_SIDE_SLOT_BEARING`).
- New job `ThorimFrostNova.{h,cpp}`: `ScanThorimSifLanding` (tick, floor bots, every 250 ms, `FindNearestCreature`)
  stamps `sifSpot`/`sifLandedMs` on a move over 1 yd; `ThorimFrostNovaStep`, from `TryGetThorimPhase2Spot`'s Ranged
  branch (opening and the rest), for 6 s after the stamp replaces the point of an unrooted bot when it or the point
  lies within 16 yd of her: nearest point within 20 yd, 16 off her, 11 off zones, 45° off a lit cone, walk clear of
  zones, 18-32 yd from Thorim (else 12-32), ties to the old point, a still bot 16+ yd off her keeping its place if
  it passes (review); latched per landing, re-searched each scan while missing or covered; note `thorim.novastep`.
  `ThorimTickFrostNovaCastBreaks` breaks a pinning cast that would make the step late (`thorim.novabreak`); the
  positioning action breaks a channel while stepping; `ThorimReleaseRetargetedCampWalk` also runs in the window.
- Reader: `--frostnova` (tested); `cone_casts` takes the 62466 cast row (damage rows without one), so cones that hit
  nobody count in `--shelters`, `--ringcone` and `--reaction` (tested). Boss doc § Phase 2, Hard mode, What a trace
  answers.

**Next window should show** (hard pulls, before the first tank death): `--swings` gaps with 3+ front-half melee well
under 53% and gaps under 1.2 s under 42%, first tank death later than A +187 / B +136 / C +162; Chain Lightning
deaths not above 19 (`--chains`, slot to camp and camp to slot); `--frostnova` camp within 16 yd mostly stepping and
past 15 yd at the root (w60 0 and 92 of 564), near-rooted well under 456, rooted camp cone hits under 12; Frost Nova
deaths near 0; Lightning Charge and healer mana not worse.

**Seen, not picked:** the late gauntlet (6 of 30 normal mode, time lost over several segments); a healthstone use
stops a walking bot (`UseItemAction.cpp:337-341`, shared).

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 38 (window 61: build 26ff1522a with R37; window 60: build 35c2d6b00 with R36)

**Data:** `window61-thorim.md` (session scratchpad `window61/window61/`); w61's 30 traces (epochs
1795851323-1795851644) and w60's 30 with `--summary`, `--swings`, `--frostnova`, `--chains`, `--gauntlet`; scratch
in the session scratchpad `thorim_r38/` (a replay of `SolveRingBearings` on each lit orb matched 889 of 903 noted
slot answers within 4°).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 5, B 0, C 2 (the report's raw 5/4/4
counts six normal-mode kills: B uld11, uld17, uld23, uld26; C uld9, uld24). Not polished.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 6 (CL, LC; +167), uld4 kill 2 (no tank death), uld7 kill 7 (CL 2, Blizzard, LC; +167), uld10 kill 9
(CL 5, Frostbolt, melee; +184), uld13 kill 1 (none; +173), uld16 wipe (LC 3, Blizzard 2, CL; +122), uld19 kill 3
(no tank death), uld22 kill 5 (CL 2, Volley; +165), uld25 kill 3 (Frostbolt, LC; +122), uld28 kill 7 (CL 4, LC,
melee; +191).
B: uld2 wipe (CL 3, melee; +118), uld5 wipe (CL; +139), uld8 wipe (none; +139), uld11 normal kill 3, uld14 wipe (CL,
melee; +121), uld17 normal kill 0, uld20 wipe (none; +107), uld23 normal kill 0, uld26 normal kill 0, uld29 wipe
(CL 2; +136).
C: uld3 wipe (CL, LC; +160), uld6 wipe (CL 5; +118), uld9 normal kill 0, uld12 wipe (CL 5, LC; +175), uld15 kill 7
(LC 2, CL, Frostbolt, Volley; +187), uld18 wipe (CL 3, Volley 2; +155), uld21 kill 0 (no tank death), uld24 normal
kill 1, uld27 wipe (Volley, LC, melee; +185), uld30 kill 5 (CL, LC; +169).

**R37 verdict.** Side slots (hard pulls, +15 s to the first tank death, w61 against w60): gaps on one tank 1,318
(1,450), under 1.2 s 39.9% (42.0%), with 3+ front-half melee 33.5% (52.7%): A 17.3% (53.0), B 45.2 (50.2), C 44.8
(54.8); under 1.2 s A 39.4% (44.2), B 37.1 (40.9), C 41.8 (39.9); gaps with no front-half melee still 39.4% under
1.2 s in both windows; his landed swings on the tanks 0.442/s (0.472), 5.62k/s (6.00k). First tank death not later
(A +167, B +129, C +169). Held on its target in A, partly in B and C, no gain on the race yet. Frost Nova step: held
in every composition: camp within 16 yd 652, stepped 649, past 15 yd at the root 574 (w60 92), near-rooted 70 (456):
A 29 of 304, B 9 of 135, C 32 of 213; rooted camp cone hits 4 (12), 3 dead; Frost Nova deaths 0 (2).

**Failure picked: Chain Lightning, 38 before the first tank death (w60 19), two causes, both R37 side effects.**
- **Ring slots composed into each other's jump.** Crossings before the first tank death (156 casts; w60 158): slot to
  slot 13 (2) with 16 deaths (4), tank to slot 0 (6). The side slots now sit 75° off the back slot, so a lit cone
  over one leaves the greedy `SolveRingBearings` (`ThorimRing.cpp`, its per-slot loop with the relax pass) no
  separated answer, and the relax pass takes the nearest out-of-cone bearing next to a neighbour: e.g. A uld10
  +177.7 s slot 2 latched 43 solved 17, 49° off slot 1, 3 dead; B uld14 +12.0 s slot 2 solved 352, 27° off slot 1.
  Replayed on every hard-mode lit orb: the greedy breaks 60° in 152 of 301 (w60 149 of
  304) and leaves two slot points inside 8.5 yd in 95 (w60 42), a slot within 60° of the anchor in 16 (w60 67).
  Any single cone leaves 135° of the 240° the anchor allows, so three slots 60° apart always fit.
  Review: only 5 of the 13 (7 of 16 dead; w60 1 of 2) crossed slots solved under 60° apart; 8 (9 dead) crossed
  slots solved 61-113° apart through bodies 0.7-7.6 yd apart, off their points, 4 with a stepped slot.
- **Frost Nova steps stacked camp spots.** `ThorimFrostNovaClearSpot` took the nearest point 16 yd off Sif for each
  bot, blind to other bodies: camp-only chains of 4+ hits 11 (w60 2), 9 camp dead; uld6 +87.4 s slot 4's pair
  stepped from 3.4 to 13 yd off her onto (2142, −262), 8.1 yd from slot 2's pair, the chain ran 4 → 2 → 3, 2 dead;
  uld22 +87.2 s slots 1 and 0 stepped 6.7 yd apart, 6 hit, 2 dead.
  New reader count: 7 hops between camp spots through a stepper before the first tank death, 5 dead.

**Fix** (Thorim files only):
- `ComposeRingSeparated` (`ThorimRing.cpp`): when a per-slot answer breaks separation, the three slots are solved
  together on the 2° grid round the anchor, out of the cone, 60° off the anchor and each other, in latched order;
  the largest turn off the latched bearing smallest, then the total, then the move from the last composition.
  Replayed: 0 of 301 orbs with a pair inside 8.5 yd or a slot within 60° of the anchor, the largest turn the same
  (~38° on the orbs it re-solves), total turn 28° → 41° an orb. Review: both passes count only slots a living
  floor bot holds (10-man runs one or two ring melee; an empty slot pushed a held one aside); with three held the
  answers are unchanged (replica, 300 cones).
- `ThorimFrostNovaClearSpot`: passes 18 yd and 12 yd from Thorim first keep the step out of the chain jump (5.5 yd
  plus both reaches) of every floor body outside the bot's camp spot, a bot stepping for this landing counted at
  its step point, then the old two passes; a still bot keeps its place in the first passes only when clear of them.
- Reader: `--chains` counts casts with two slots' `solved` bearings under 60° apart (w61 67 of 201 hard-mode casts,
  w60 26 of 200) and the slot-to-slot crossings in them; `--frostnova` counts chain hops between camp spots through
  a stepper and the deaths past them (tests). Boss doc § Only the covered slot moves, Hard mode, What a trace answers.

**Next window should show** (hard pulls, before the first tank death): `--chains` casts with two slots solved under
60° near 0 and slot-to-slot crossings between slots solved under 60° near 0 (w61 5 of 13, 7 dead; not the 8
through bodies off their points), Chain Lightning deaths down about that much; tank-to-slot
crossings still near 0; `--frostnova` camp hops through a stepper near 0 (w61 7, 5 dead) with stepping and past
15 yd at the root not worse (649 and 574 of 652); ring front arc (summary, w61 hard mean 16.3%) and moves per ring
bot a minute not much higher; `--swings` 3+ front gaps near 33%.

**Seen, not picked:** the late gauntlet (6 of 30 normal mode, all B and C; lever to Colossus 71.5-80.0 s against a
hard median ~62, the Giant 32-41 s against ~27); the seed's-group chain deaths 15 (w60 5), mostly camp pairs.

**Questions:**
- **Q1. Should the waiting tank stop hitting Thorim while the other tank holds him?** Parked by the user until
  `--swings` still showed the gaps with no ring melee in his front half near 40% under 1.2 s: w61 39.4% (w60 39.4%).
  The fast gaps left come from the two tanks, both in his front half where he parries, each parry cutting his next
  swing on the holder by 0.6 s; the waiting tank needs no threat, since the swap is a taunt. Recommended: yes, it
  stops auto-attack and weapon strikes on him until its taunt lands, keeping buffs and defensives. Expected: fewer
  gaps under 1.2 s, slower damage on the holder, a later first tank death.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 39 (window 62: build 0241babb6 with R38; window 61: build 26ff1522a with R37)

**Data:** `window62-thorim.md` and `window61-thorim.md` (session scratchpad `window62/window62/`,
`window61/window61/`); w62's 30 traces (epochs 1795857473-1795857683) and w61's 30 with `--summary`, `--chains`,
`--frostnova`, `--swings`, `--gauntlet`; scratch in the session scratchpad `thorim_r39/` (swing gaps by Lightning
Charge stack, slowed pace, tank casts on him by holder and waiter, chains after Sif landings).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 5, B 1, C 1 (the report's raw 6/4/3
counts the six normal-mode kills). Not polished.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 6 (CL 3, Volley; +189), uld4 kill 1 (none; +190), uld7 kill 18 (CL 3, Blizzard 2, Volley, LC; +161),
uld10 kill 4 (no tank death), uld13 kill 0 (none), uld16 kill 3 (Volley; +180), uld19 normal kill 0, uld22 wipe
(LC; +166), uld25 kill 1 (none), uld28 wipe (CL 5, Volley 2, Frost Nova; +156).
B: uld2 wipe (none; +121), uld5 normal kill 0, uld8 wipe (CL, Frostbolt, Volley; +145), uld11 wipe (none; +86),
uld14 normal kill 1, uld17 kill 5 (none; +106), uld20 wipe (CL 4, Volley, melee; +136), uld23 wipe (none; +135),
uld26 normal kill 0, uld29 wipe (CL 2, LC 2, Volley; +154).
C: uld3 normal kill 0, uld6 kill 7 (none; +118), uld9 wipe (CL 2, LC 2, melee; +166), uld12 wipe (CL 4, Blizzard,
LC; +123), uld15 normal kill 0, uld18 wipe (none; +117), uld21 kill 1 (none), uld24 kill 15 (none; +158), uld27
wipe (CL 8, Blizzard; +134), uld30 wipe (none; +133).

**R38 verdict** (hard pulls, w62 against w61). Ring composition: casts with two slots solved under 60° apart 2 of
208 (67 of 201), slot-to-slot crossings 6 (14), slot-to-slot chain deaths before the first tank death 7 (18):
held in every composition. Its cost: ring front arc 23.1% (16.3%; A 21.1/10.5, B 27.6/23.8, C 21.3/17.8), gaps with
3+ front-half melee 48.5% (33.5%). Frost Nova step: camp within 16 yd 560, stepped 556, past 15 yd at the root 489,
near-rooted 61 (70); camp hops through a stepper 7 (7), dead past them 11 (5): not held. Chain Lightning deaths
before the first tank death 32 (38); in the seed's group 32 (21), mostly camp chains after a landing.

**Failure picked: the race (rank 1), through the user's R38 Q1 answer, and the measure that judges it.**
- **Parry haste comes only from white swings.** `Unit::DealMeleeDamage` (core `Unit.cpp:2044-2076`) is the only
  attack-timer cut; `AttackerStateUpdate` (`Unit.cpp:2834-2858`) casts an on-next-swing strike instead of the white
  swing; a parried spell strike changes no timer. So the waiting tank's weapon strikes never hastened him.
- **The "under 1.2 s" share was Lightning Charge haste.** 62279's effect 2 is aura 138 at 15 a stack (DBC). Over
  w62's hard pulls the modal gap per stack count ran 1.8 s (0), 1.4 (2), 1.1 (4), 0.9-1.0 (6), 0.7 (9+), i.e.
  1.8 / (1 + 0.15 n); one-swing gaps at the 1.2x slowed pace 90-98% in every composition. Parry-cut gaps (under
  0.8 of the hasted 1.5 s): w61 4.7% (0-front 2.2%, 3+ 9.1%), w62 7.2% (4.4%, 8.9%), against the 39-40% "under
  1.2 s" read R35-R38 judged by. The waiting tank's share is at most the 0-front 2-4%.
- uld7 (DK and paladin tanks), casts on him while waiting: Icy Touch 30, Death Coil 27, Judgement of Wisdom 12,
  Heart Strike 12, Shield of Righteousness 10, Hammer of the Righteous 10, Death Strike 7.

**Fix** (Thorim files only; the user's answer as given):
- `ThorimTankWaitingOnHolder` (`ThorimTanks.cpp`, probe `thorim.tankhold`): a bot tank in phase 2 while Thorim's
  victim is another tank, human or bot. `thorim waiting tank stop swing action` (`ACTION_RAID + 1`) runs
  `AttackStop` on a swing at him; `ThorimWaitingTankHoldMultiplier` (`Melee | Spell`) zeroes `melee` and every
  `DmgClass` MELEE spell aimed at him. Spells, slows, buffs and defensives stay; the swap's `DoSpecificAction`
  taunt and the take-boss action are untouched, and the taunt matches the holder's threat.
- Reader `--swings`: Lightning Charge stacks, parry-cut against the stacked swing, one-swing gaps at a slowed pace,
  and the hold line (time, melee starts, swings stopped, taunts, other casts and procs on him); tests. Boss doc
  § Only the covered slot moves, Somebody has to hold the boss, Known gaps, What a trace answers.

**Next window should show** (hard pulls): the hold line with melee started ~0, only spells among the other
casts and no melee procs (Seal of Vengeance, Infected Wounds); parry-cut gaps with no front-half melee below w62's
4.4% (toward ~2%); one-swing gaps at a slowed pace still 90%+; time on a non-tank with a tank up not higher (w62
mean 3.4 s, p50 1.5); strike to swap unchanged; health lost not slower than ~0.48 %/s; first tank death not earlier
(A +180, B +135, C +133). Expected gain small: at most ~2-4% of gaps.

**Seen, not picked:** the +117 s chain over the Frost Nova steppers (rank 2, 19 dead in 6 pulls; R38's step point
test misses bodies mid-walk); the late gauntlet (6 normal, one A); the front-arc cost of R38.

**Questions:**
- **Q1. Should the waiting tank use its weapon strikes on Thorim again, holding only its auto-attack?** R39 built
  your answer as given, but this core hastens him only on a parried white swing, so the held weapon strikes (Heart
  Strike, Shield of Righteousness, Hammer of the Righteous, Devastate, Mangle …) only cost damage in a race decided
  by kill speed. The measure behind the question was also wrong: parry-cut gaps are 4.7-7.2%, not ~40%, and the
  waiting tank can account for at most 2-4%. Recommended: yes, keep the auto-attack stop for one window to measure
  it, and let the strikes go out again.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 40 (window 63: build e976e0bd8 with R39; window 62: build 0241babb6 with R38)

**Data:** `window63-thorim.md` and `window62-thorim.md` (session scratchpad `window63/window63/`,
`window62/window62/`); w63's 30 traces (epochs 1795864720-1795864996) and w62's 30 with `--summary`, `--swings`,
`--chains`, `--frostnova`, `--shelters`, `--ringcone`, `--gauntlet`; scratch in the session scratchpad
`thorim_r40/` (aggregates of those sections per composition, Thorim's spans on a non-tank against the tank deaths).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 0, C 1 (the report's raw 7/3/4
counts the seven normal-mode kills). Not polished.

**Shared gate change (`e976e0bd8`, with `70379252c` in the same build):** Thorim's rows outside the between-pulls
four now run only from his `JustEngagedWith` `IN_PROGRESS` (`boss_thorim.cpp:505-508`) to the reset or kill, the
whole of phase 1 and 2. w63 against w62 medians: pull to lever 28.2 s (27.3), lever to Colossus 65.0 (62.2), Giant
30.6 (28.9), Touch of Dominion to phase 2 142.8 (138.9), within their spread (120-166 s); normal mode 7 (6);
phase 2 pickup +0.2-6.3 s as before. Nothing in w63 points at it; watch the gauntlet segments next window.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 19 (CL 2, LC; +191), uld4 kill 4 (CL 3; +183), uld7 kill 4 (no tank death), uld10 kill 6 (LC 3,
Frostbolt; +187), uld13 kill 5 (none), uld16 kill 3 (none), uld19 normal kill 0, uld22 kill 2 (none), uld25 kill
11 (CL 3, Frost Nova, Volley, LC; +184), uld28 kill 1 (none).
B: uld2 normal kill 0, uld5 wipe (none; +119), uld8 wipe (CL, Volley, LC; +178), uld11 wipe (Frost Nova 2,
Blizzard; +139), uld14 wipe (CL 2, Volley; +137), uld17 normal kill 0, uld20 wipe (melee 2, CL; +139), uld23
normal kill 0, uld26 wipe (CL 4; +187), uld29 wipe (none; +147).
C: uld3 wipe (CL 2; +181), uld6 wipe (Volley; +119), uld9 wipe (CL, Frost Nova, Volley, melee, Unbalancing Strike;
+134), uld12 normal kill 0, uld15 kill 7 (CL 3; +192), uld18 wipe (Blizzard 2; +156), uld21 normal kill 2, uld24
normal kill 4, uld27 kill 4 (LC; +168), uld30 wipe (LC 3, Frostbolt; +136).

**R39 verdict** (hard pulls, w63 against w62). The swing hold: in all 23 pulls `melee` started 0 times in a hold,
the stop-swing action ran 6-13 times a pull, and the other casts on him were spells only (Icy Touch, Death Coil,
Judgement of Wisdom, Avenger's Shield, Faerie Fire (Feral), Hammer of Wrath, Pestilence). Parry-cut gaps A 6.6 →
3.0%, B 7.0 → 6.1, C 8.1 → 3.3 (all 7.2 → 3.9); with no front-half melee A 3.8 → 1.6, B 5.3 → 4.8, C 4.6 → 1.3
(4.4 → 2.5); one-swing gaps at a slowed pace 92.1 → 95.7%: held. The strike hold: Thorim's health lost A 0.500 →
0.507 %/s, B 0.466 → 0.433, C 0.460 → 0.441, opening 30 s 0.385 → 0.366; B's warrior and bear had only Faerie
Fire left to cast in a hold, A's DK and paladin kept Icy Touch, Death Coil, Judgement and Avenger's Shield. One build,
but it fits a damage loss. First tank death not earlier (A 5 of 9 none, w62 3; B +139, +135; C +156, +134). Time on
a non-tank with a tank up mean 4.1 s (3.4), nearly all after the first tank death in both windows (before it ≤3 s a
pull but uld9 8.0 s from +23.7 and uld18 6.0 s from +0); strike to swap p50 0.2 s, 7 unanswered (7). Ring front
arc 16.0% (23.1).

**Failure picked: the race (rank 1), through the user's R39 Q1 answer.** The strike hold costs damage in a race
decided by kill speed, and buys nothing: a parried special attack changes no timer (R39, `Unit.cpp:2044-2076`).
An on-next-swing strike (Heroic Strike, Maul, Cleave, Rune Strike) is the exception: it lands only on a swing, so
with `melee` held it never fires, and `SpellCastUsefulValue` (`SpellCastUsefulValue.cpp:21-27`) only reads a queued
one as not useful while the bot is `UNIT_STATE_MELEE_ATTACKING`, so a held bot would re-cast it every tick.

**Fix** (Thorim files only): `ThorimWaitingTankHoldMultiplier` (`ThorimMultipliers.cpp`) zeroes `melee` and only
the spells with `SPELL_ATTR0_ON_NEXT_SWING` or `SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE` aimed at him while
`ThorimTankWaitingOnHolder`, instead of every `DmgClass` MELEE spell. The stop-swing action, the swap's taunt and
the take-boss action are untouched. Boss doc § Somebody has to hold the boss.

**Next window should show** (hard pulls): the hold line with melee started 0 and the weapon strikes among the other
casts (Heart Strike, Death Strike, Shield of Righteousness, Hammer of the Righteous, Mangle, Lacerate, Devastate,
Shield Slam, Revenge), no Heroic Strike, Maul, Cleave or Rune Strike; parry-cut gaps with no front-half melee near
w63's 2.5%; health lost per second in B and C back toward w62's 0.466 and 0.460 (w63 0.433, 0.441), A near 0.50;
first tank death not earlier (A 5 of 9 none, B +139, C +156); time on a non-tank before the first tank death not
higher.

**Seen, not picked:** Chain Lightning 24 (no cluster); uld30's Frost Nova landing among the camp (6 rooted, 3 dead
to the next cone); the late gauntlet (7 normal).

**Questions:** none.

**Shared code touched:** none (Thorim files and the boss doc).

## Round 41 (window 64: build 75bd5a0f4 with R40 on core 36aa5ea3b; window 63: build e976e0bd8 with R39)

**Data:** `window64-thorim.md` (session scratchpad `window64/window64/`); w64's 30 traces (epochs
1795880085-1795880892) and w63's 30 with `--summary`, `--swings`, `--gauntlet` and the new `--pettaunts`; scratch in
the session scratchpad `thorim_r41/` (per-composition aggregates, Thorim's stretches on non-tanks by victim, Twin
Howl takes, unanswered strikes, his health lost by +60/+100/+140 s).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 3, B 0, C 0 (the report's 4/0/1
counts uld25 and uld12, normal mode). Not polished.

**Build changes besides R40:** core 36aa5ea3b (upstream `0554bcdd6..69429067b`: nothing in `boss_thorim.cpp`, the
threat code or aura handling; `c3e629753` makes guardians autocast every autocastable spell); the module's upstream
merge `af193deec` (spell rank pick without mana save, ConserveMana removed, party dispel range, paladin Hand spells);
other lanes' Yogg-Saron, Hodir, Mimiron, Algalon and ToC files.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 7 (+160), uld4 wipe 32 (+166), uld7 kill 1 (none), uld10 wipe 32 (+199), uld13 wipe 32 (+166), uld16
wipe 33 (+167), uld19 wipe 33 (+169), uld22 kill 5 (+191), uld25 normal kill 0, uld28 kill 2 (+178).
B: uld2 wipe 30 (+168), uld5 wipe 29 (+107), uld8 wipe 31 (+168), uld11 wipe 29 (+178), uld14 wipe 30 (+137), uld17
wipe 31 (+153), uld20 wipe 31 (+160), uld23 wipe 30 (+106), uld26 wipe 30 (+157), uld29 wipe 30 (+122).
C: uld3 wipe 32 (+168), uld6 wipe 31 (+122), uld9 wipe 32 (+175), uld12 normal kill 0, uld15 wipe 31 (+188), uld18
kill 12 (+179), uld21 wipe 32 (+179), uld24 wipe 30 (+148), uld27 kill 12 (+152), uld30 wipe 32 (+119).

**R40 verdict** (hard pulls, w64 against w63): melee started 0 in all 28 holds, the weapon strikes among the other
casts on him (Heart Strike, Death Strike, Shield of Righteousness, Hammer of the Righteous, Mangle, Devastate), no
Heroic Strike, Maul, Cleave or Rune Strike in a hold; parry-cut gaps A 3.0 → 3.3%, B 6.1 → 4.5, C 3.3 → 3.0, with no
front-half melee A 1.6 → 1.7, B 4.8 → 1.1, C 1.3 → 2.2. Health lost by +140 s A 69.5 → 68.8 points, B 66.2 → 67.8,
C 65.2 → 66.5; first tank death B +139 → +157, C +156 → +168, A +187 → +169 (none 5 → 1). Held for B and C; A's
earlier tank deaths come with the wolves and the merge in the same build, one build.

**Failure picked: the race (rank 1), through its new contributor, guardian taunts (rank 2).** Every pool has an
enhancement shaman. w64 had 121 phase 2 Twin Howl casts (w63 0); 49 took Thorim, 93 stretches on a wolf in all, 32
before the first tank death (96 s). uld6 (`603_262`, C): Twin Howl +13.37, wolf his victim +13.48, Righteous
Defense back +13.68, wolf again +14.44 (its 6 s taunt still on him), the owner Uldwaj +15.93, ring melee Uldwai
+19.99; seven taunts (Hand of Reckoning +16.67, +22.84, +28.96; Growl +17.43, +25.52; Righteous Defense +21.66,
+29.92) did not take him back until Growl +33.53; three ring melee died to one Chain Lightning at +42.0. uld9 17.3 s
and uld24 23.1 s ran the same way. Unbalancing Strikes no living tank answered within 15 s rose 2 → 16, 12 with a
howl in the 12 s before. Cause: core `CharmInfo::InitCharmCreateSpells` (`CharmInfo.cpp:122-131`) now enables
every autocastable charm spell and `PetAI` casts it (`PetAI.cpp:247-300`); the module's
`TogglePetSpellAutoCastAction` (`PetsAction.cpp:342-405`), which turns pet taunts off when the group has a tank,
reads only `bot->GetPet()`, never a guardian. A bug: no strategy asks a pet to take him.

**Review:** the seven failed taunts are his taunt DR (`flags_extra` 0x80000, `creature_template.sql`; boss doc §
Somebody has to hold the boss). uld6: Hand of Reckoning +0.39 and +10.61, the +13.37 howl (aura to +15.9, 42%) and
Righteous Defense +13.50 (27%, so the wolf again +14.44) spent all four levels; every taunt to +30.9 landed immune
(Hand of Reckoning +16.67, +22.84, +28.96 without the 67485 rider the earlier ones drew); Growl +33.53 took him.
uld9 (`603_258`, Righteous Defense +39.14) and uld24 (`603_282`, +36.11) fit the same. The fix still holds: fewer
howls spend fewer levels; each summon's first howl and the tanks' own taunt-backs still spend them (uld6's Hand of
Reckonings at +183.94 and +190.08, him on non-tanks, landed immune).

**Fix** (Thorim files only): `ThorimTickGuardianTaunts` (`ThorimPets.cpp`), called from `TickThorim`: for each
living non-pet, non-totem unit the bot controls, every enabled charm spell with `SPELL_AURA_MOD_TAUNT` or
`SPELL_EFFECT_ATTACK_ME` goes off via `CharmInfo::ToggleCreatureAutocast`, noted as `thorim.guardiantaunt`. Both
phases, 10 and 25, normal and hard; a real player's own wolves are his. The first howl of a summon lands p50 79 ms
after Feral Spirit, before the owner's next tick, so it stays (9 of the 49 takes). Reader `--pettaunts` with tests;
boss doc § Pets.

**Next window should show** (hard pulls): `thorim.guardiantaunt` notes in every pull; phase 2 Twin Howl casts
down from 121 to one per summon (~2-3 a pull) and stretches on a wolf from 93 to under 20; no stretch over 5 s off the
tanks before the first tank death (w64 3); unanswered strikes back toward 2; A's first tank death back toward +187;
health by +140 s B and C not below w64's 67.8 and 66.5.

**Seen, not picked:** Lightning Charge 22 before the first tank death (13); A and C healer mana lower at +120 s;
Chain Lightning 25 (no cluster).

**Questions:**
- Q1 (shared code, every raid): since core `c3e629753` every bot enhancement shaman's Spirit Wolves taunt the
  boss they fight (Twin Howl, 10 yd), and only Thorim turns that off. Move the toggle into shared code, letting
  `TogglePetSpellAutoCastAction` also cover guardians, so every boss is fixed and pulled again? Recommended: yes,
  once w65 shows the Thorim version works.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc; the review added
Thorim and guardian taunts to the taunt DR lesson in `docs/engine/raid-mechanics-lessons.md`).

**Lane AT (Q1, user: shared now):** moved the fix into shared code. `ThorimTickGuardianTaunts` is gone;
`TogglePetSpellAutoCastAction::ToggleGuardianTaunts` runs as each bot guardian spawns, so a summon's first
howl is off too, and notes `raid.guardiantaunt` (`Twin Howl off`, `Spirit Wolf Leap off`); the group's
main tank counts however far away, for pets too, so the corridor's wolves are covered. Next window: those
notes in every pull instead of `thorim.guardiantaunt`, Twin Howl casts 0 in both phases.

## Round 42 (window 65: build 3309198bf with R41; window 64: build 75bd5a0f4 with R40)

**Data:** `window65-thorim.md` (session scratchpad `window65/window65/`); w65's 30 traces (epochs
1795887063-1795887332), w64's and w63's 30 each with `--summary`, `--pettaunts`, `--swings`, `--gauntlet`; scratch
in the session scratchpad `thorim_r42/` (per-composition aggregates, his health lost by +60/+100/+140 s from the
snapshots, unhurt mobs under attack, Thorim and the tanks through uld16's lockout).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 4, B 0, C 2 (the report's 4/2/4
counts uld2, uld17, uld6 and uld18, normal mode). Not polished.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 wipe 33 (+157), uld4 kill 1 (none), uld7 kill 21 (+197), uld10 wipe 33 (+107), uld13 kill 1 (none), uld16
wipe 32 (+173), uld19 wipe 32 (+196), uld22 kill 0 (none), uld25 wipe 32 (+172), uld28 kill 4 (+170).
B: uld2 normal kill 1, uld5 wipe 30 (+114), uld8 wipe 30 (+155), uld11 wipe 29 (+141), uld14 wipe 31 (+159), uld17
normal kill 0, uld20 wipe 31 (+146), uld23 wipe 30 (+159), uld26 wipe 30 (+154), uld29 wipe 30 (+135).
C: uld3 wipe 32 (+121), uld6 normal kill 0, uld9 wipe 32 (+136), uld12 wipe 32 (+168), uld15 wipe 31 (+107), uld18
normal kill 0, uld21 kill 5 (+168), uld24 wipe 32 (+115), uld27 kill 4 (+189), uld30 wipe 31 (+122).

**R41 verdict** (Twin Howl on Thorim; all 30 pulls, same reader on w64): `thorim.guardiantaunt` notes in every pull
(3-6); phase 2 Twin Howls 127 → 23 (0-3 a pull, one per summon), stretches on a pet or guardian 101 → 15, none over
5 s before the first tank death (w64 3; longest 4.7 s, uld1 +14.8, a summon's first howl, which lane AT now turns
off too); Thorim on a non-tank with a tank up, hard pulls, A 94 → 50 s, B 86 → 31, C 152 → 84; unanswered strikes
23 → 16. A's first tank death +169 → +184 (none 1 → 3); health by +140 s B 67.8 → 67.6, C 66.5 → 66.7, A 68.8 →
65.3 (67.9 without uld16). Held. C's earlier first tank death (+168 → +129) is one build.

**Failure picked: the race (rank 1), through its largest single loss this window, uld16's cannot-reach lockout.**
`603_150` (A, wipe at 27.6%): his health 97.0% at +17 s, 100% from +24 to +56.8 s, nothing landed on him for 39 s
(`--phase2`: held without losing health +17.2..+56.8 s; raid dealt 0.7 points by +60 s against 24.3-29.4 in A's
other pulls). Trace: 0.1 s after the paladin holder Uldkaa's pickup taunt (Hand of Reckoning 2:57.09; its damage
half 67485 fired, so he was off Uldkaa), the DK waiting tank Uldkam's swap taunt (`thorim unbalancing strike swap
action` OK 2:57.19) took him at 2:57.26 (Thorim moving, 3.9 yd); `thorim.unreach` = Uldkam at 2:57.49; by 2:58.00,
no taunt since, he was back on Uldkaa and stood at (2115.6, −256.7), 6.3 yd off Uldkaa on the tank spot, unmoving
to 3:37.2, while the flag still named Uldkam to 3:36.91, 130 ms after his next Chain Lightning cast (3:36.78, 500 ms
cast; none since 2:51.6, two skipped). Uldkam made 26 `thorim unreachable step action` moves, 0 by his victim.
Cause: core `ChaseMovementGenerator::SetNewTarget` (`TargetedMovementGenerator.cpp:75-80`) retargets his chase
without clearing the flag; `DoUpdate` clears it only on a root or stun, a lost target or a cast (`:230-237`), a
chase move ending (`:283-309`) or a dispatched path (`:194`), and Uldkaa stood inside his 8.25 yd stop distance, so
nothing re-pathed; `IsEvadingAttacks` (`Creature.h:138`) is any flag.
`ThorimUnreachableBy` (`ThorimTanks.cpp:206-226`) stepped only the bot the flag named. A bug: R15 meant the flag's
step to re-path his chase, which only his victim's move does.

**Fix** (Thorim files only): `ThorimUnreachableBy` returns him for the bot he is on, once any flag has stood
`ULDUAR_THORIM_UNREACH_GRACE_MS`, whoever it names; a named bot he is not on no longer steps. A fresh flag names
his victim anyway (`HasLostTarget` clears it otherwise), so R15's case is unchanged. The step (11.75 yd from his
centre) takes the holder past 8.25, his chase dispatches, the flag clears, and the positioning row walks it back.
10 and 25, normal and hard; a real player holding him steps himself. Reader: `untouchable` adds the seconds the
flag named someone he was not on and the step moves by his victim, with a test; boss doc § A failed chase path,
lesson in `docs/engine/raid-mechanics-lessons.md` § Range and reach.

**Next window should show** (hard pulls): no held-without-losing-health stretch over 5 s in phase 2; any span with
seconds naming someone he was not on followed within ~1.5 s by a step move by his victim and the flag back to 0
within ~2 s of it; no step moves except by his victim.

**Seen, not picked:** uld6's corridor guard on a felguard (rank 5; a pet's owner would have to move the pet);
Hand of Sacrifice deaths 2 (uld14, uld20; Yogg has its own fix, `94c3ef996`); parry-cut 16-21% in uld23, uld25,
uld30 with ring melee in his front arc 27-33% (rank 1, the cone-off slots); Volley 7 before the first tank death in C;
uld16's pickup and swap taunts 0.1 s apart (2:57.09, 2:57.19), two of his taunt DR steps for one swap.

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc, the reach lesson).

## Round 43 (window 66: build 8b01793b7 with R42 and lane AT; window 65: build 3309198bf with R41)

**Data:** `window66-thorim.md` (session scratchpad `window66/window66/`); w66's 30 traces (epochs
1795894621-1795895477) with `--summary`, `--pettaunts`, `--gauntlet`, `--chains`, `--frostnova` (w65's too), uld23's
`--swings`; scratch in the session scratchpad `thorim_r43/` (w63-w66 per-composition aggregates, first tank deaths,
holder health at each strike, healer casts a minute, per-bot DPS, chain hops through walk-backs).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 4, B 0, C 0. Not polished.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 wipe 33 (+119), uld4 wipe 31 (+107), uld7 wipe 33 (+127), uld10 wipe 33 (+177), uld13 kill 4 (+159), uld16
wipe 32 (+107), uld19 kill 15 (+193), uld22 kill 22 (+147), uld25 kill 9 (+147), uld28 wipe 33 (+107).
B: uld2 normal kill 2, uld5 normal kill 1, uld8 wipe 31 (+207), uld11 wipe 29 (+151), uld14 normal kill 1, uld17
wipe 28 (+113), uld20 normal kill 1, uld23 wipe 30 (+115), uld26 wipe 31 (+127), uld29 wipe 30 (+139).
C: uld3 normal kill 0, uld6 wipe 32 (+121), uld9 normal kill 0, uld12 wipe 32 (+179), uld15 wipe 32 (+165), uld18
wipe 32 (+107), uld21 wipe 31 (+120), uld24 wipe 31 (+119), uld27 wipe 32 (+116), uld30 wipe 31 (+108).

**R42 verdict:** no stretch held without losing health in any pull (w65 uld16 39 s); 0.0 s of any flag naming
someone he was not on; 4 flags (uld1 7.1 s, uld20 6.2, uld19 2.4, uld6 2.0), all on his victim at the pickup; step
moves 0. Held. **Lane AT:** `raid.guardiantaunt` toggles (Spirit Wolf Leap, Twin Howl off) 4-6 in all 30; Twin Howl
casts 0 in both phases (w65 23); stretches on a pet 2 (uld18 3.5 s, uld22 1.6 s). Held.

**The race** (hard pulls, w63 → w64 → w65 → w66): first tank death p50 A +185 → +168 → +172 → +137, B +139 → +155 →
+150 → +133, C +156 → +168 → +129 → +119; health by +140 s A 69.5 → 68.8 → 65.3 → 66.1, B 66.2 → 67.8 → 67.6 → 65.0,
C 65.2 → 66.5 → 66.7 → 64.9; heal casts on tanks a minute A 45.6 → 40.3, B 44.5 → 38.8 (w65 → w66), dispels flat.
Strike deaths: uld4 50%, uld16 55%, uld28 63% (A), uld18 36%, uld30 43% (C) at +107 s; uld7, uld22, uld25, uld26 at
+127-147 s; uld8 +207 s. uld16 (`603_132`): the DK at 77% took 17.9k at 4:52.50, his 7th charge 4:52.50, the strike
27.4k at 4:53.44 on 42.6%. Not a bug; Q1.

**Failure picked: Chain Lightning before the first tank death (24, the top mechanic there), through the Frost Nova
walk back.** 12 of the 24 at the +42 s chain in 5 pulls. The step's window ends 6 s after the landing scan
(`ThorimFrostNova.cpp:162-167`), so the +34 s landing's steppers set off home at ~+40.4 s; the chain's cast starts
at +41.4-41.7 s in 26 of 54 hard pulls (w65-w66), landing ~0.5 s later; walks back p50 1.65 s, p90 5.4 s.
`ThorimFrostNovaStep` (`:177-211`) returned `none` and nothing held the walk. uld16 +42.0 s: two R4 bots, then
Uldkad and Uldkap walking from their steps back to R6 between R4 and R5 (`none` 3:47.63, 3:47.94; chain 3:48.60),
then the two R5 bots, dead at hops 5-6 (26.8k, 26.9k); uld18 (`603_137`) 8 hops through bots walking back to R1 and
R2, 4 dead; uld11, uld7 alike. New `--frostnova` counts before the first tank death: w66 480 walks back, 13 chain
hits on bots still walking, 9 dead; w65 659, 3, 0 (the seed's luck; same exposure). A bug: R38 keeps the step out
of other groups' jumps and R26 holds camp walks past another slot's body for the chain (user); the walk back did
neither.

**Fix** (Thorim files only): `ThorimFrostNovaWalkBackHeld` (`ThorimFrostNova.cpp`): once the window ends, a bot
that stepped for this landing, within 3 yd of its step, still and unrooted, stays (`thorim.novastep` = `wait`) while
the chain would land before its walk ends (run speed + 0.5 s, at most 3 s), the walk passes within the jump of a
floor body outside its camp spot (`ThorimCampWalkBridgesChain`, now exported) and the step does not, and the step is
in no zone or lit cone; one decision per landing. `ThorimChainLightningLandsWithin` (`ThorimLightning.cpp`): a cast
bar, else the last cast start plus whole 15 s cycles (0.5 s slack) plus its cast time. 10 and 25, hard mode (no Sif
in normal); a real player walks his own way and counts as a body. Reader `--frostnova` walk-back counts with a test;
boss doc § Hard mode.

**Next window should show** (hard pulls, `--frostnova` before the first tank death): `wait` walk-backs at the +34 s
landing in most pulls; chain hits on bots still walking back down to the stacked-step cases (w66 13, 9 dead: a
replay of the fix holds uld16's 2, uld18's 1 and uld7's 5, with 8 of the 9 deaths, not uld11's 4 and uld12's 1,
whose steps stood in another camp spot's jump, uld11's slot 0 and 1 steps 1.8 yd apart); Chain Lightning deaths
there under 24; no new cone or Blizzard hits on held bots (`--shelters`, `--blizzard`).

**Seen, not picked:** B's late gauntlet (rank 4); late pickups (rank 5); uld1's +42 s chain through healers walking
to `slot 5 orb 0 step` (orb 0, outside R26's orbs); bears cast no Survival Instincts or Frenzied Regeneration in the
30 s before dying (class triggers, shared).

**Questions:**
- Q1 (plan, Thorim only): Unbalancing Strike lands every 20 s from +8 s, predictable to ~0.1 s, and 10 of 24 first
  tank deaths this window were the holder struck at 36-63%: the swing before (15-18k) plus the strike (27-37k) kill a
  52-66k tank below ~65%. Should healers put the holder first in the ~3 s before each predicted strike from the
  +88 s one on, the struck tank second? It moves healing they already cast, no new cooldowns, but it is a healing
  assignment. Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 44 (window 67: build e2c25d67a with R43; window 66: build 8b01793b7 with R42 and lane AT)

**Data:** `window67-thorim.md` (session scratchpad `window67/window67/`); w67's 30 traces (epochs
1795904674-1795904896) with `--summary`, `--frostnova`, `--deaths`, `--gauntlet` and the new `--strikes`; scratch in
the session scratchpad `thorim_r44/` (strike rows with holder health 3 s before, heal casts by target in the window,
per-composition strike totals, R43 walk-back totals, per-pull race figures).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 7, B 0, C 3 of 10. Not polished. Stuck: no failure
picked three rounds running (R42 cannot-reach, R43 walk-back chains, R44 strikes).

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 2 (+155), uld4 kill 3 (+181), uld7 kill 17 (+135), uld10 kill 25 (+155), uld13 wipe 32 (+137), uld16
kill 6 (+127), uld19 wipe 32 (+181), uld22 wipe 32 (+152), uld25 kill 3 (+154), uld28 kill 2 (+169).
B: uld2 wipe 31 (+127), uld5 wipe 31 (+116), uld8 wipe 31 (+122), uld11 wipe 31 (+127), uld14 wipe 31 (+121),
uld17 wipe 30 (+87), uld20 wipe 31 (+103), uld23 wipe 31 (+120), uld26 normal kill 1, uld29 wipe 30 (+167).
C: uld3 wipe 30 (+167), uld6 normal kill 0, uld9 kill 17 (+187), uld12 wipe 32 (+122), uld15 kill 11 (+191), uld18
wipe 32 (+167), uld21 kill 5 (+177), uld24 wipe 32 (+155, 0.6% left), uld27 wipe 32 (+151), uld30 wipe 32 (+110).

**R43 verdict** (`--frostnova`, hard pulls, before the first tank death): walks back 666, held for the chain 15 (4 at
the +34 s landing, C only), chain hits on bots still walking 4, dead 0 (w66 480, 13, 9; w65 659, 3, 0). Held: the
deaths it targeted stopped, though few walks needed the hold. Chain Lightning before the first tank death rose to 35
in 28 pulls (w66 24 in 24), none through a walk back.

**Failure picked: tank attrition at Unbalancing Strike (rank 1), the user's Q1.** 15 of w67's 121 strikes on tanks
from +85 s killed the holder (A 6 of 52, B 6 of 26, C 3 of 43), struck at 14-80% of 45-61k for 20-47k; 6 of the 28
first tank deaths. Healers were on others: of 2473 healer casts started in the 3 s before those strikes, 656 (27%)
aimed at the holder (scratch per strike: 603_181 +147.5 s Uldcab 82.6% three seconds out, 49.6% at the hit, 11 of 22
casts on him; 603_172 +187.5 s Uldmaa 72.9% to 35.9%, 0 of 20; 603_160 +107.2 s Uldoaa 100% to 50.0%, 7 of 21).
Before +85 s no strike killed (the struck at p50 90-100%). Plan change answered yes by the user (Q1, 2026-11-29).

**Fix** (Thorim files only): `ThorimTickUnbalancingStrike` (new `ThorimHealing.cpp`, from the tick) times the last
strike off its 15 s debuff on any group member (max duration less the remaining), a new strike once 5 s past the
last; the next is whole 20 s periods on, the window open from 3 s before to 1 s past, so a killing or missed strike
still predicts. `ThorimStrikeHealTarget`: a bot healer above critical health, the window open, the predicted strike
at +85 s or later on the phase 2 clock, Thorim's victim a tank under 95% within heal range and sight
(`thorim.strikeheal` holder/free). `thorim strike heal action` at `ACTION_CRITICAL_HEAL + 12` (above every class heal,
below `ACTION_RAID` movement): Power Word: Shield when he has none and no Weakened Soul, then the first
`CastRaidThroughputHeal` heal whose cast lands before the strike, then any; in a camp or ring chain wait only
instants, as `ThorimChainWaitCastHoldMultiplier` holds for cast actions. 10 and 25, normal and hard; a real player
holder is healed the same, a real player healer heals as he likes. The waiting tank ("struck tank second" in Q1)
keeps the generic lowest-health pick. Reader `--strikes` and a `strikes` line in `--phase2` (the summary), with
tests; boss doc § "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls, `--strikes` / the summary's `strikes` line, strikes on tanks from +85 s):
healer casts in the 3 s before aimed at the holder well above w67's 27% (656 of 2473), `strike heal on` 2-4 healers
p50; the struck at the hit above w67's p50 92% and kills under w67's 15 of 121; Unbalancing Strike first tank deaths
under 6 of 28 and the first tank death later than A +154, B +121, C +167. Watch Chain Lightning deaths before the
first tank death (35): w67's chains land at ~+87, 102, 117 … s, so the +88 and +148 s windows open as a chain lands
and the +108 and +168 s ones ~2 s after one (w67, all 30 pulls' strikes from +85 s: 20 within 0.5 s after a
landing, 30 ~5 s after one).

**Seen, not picked:** B's tanks fall first (+121 s p50; warrior + bear); Volley 10 before the first tank death in C;
uld24 wiped at 0.6%.

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).

## Round 45 (window 68: build 1c6935688 with R44; window 67: build e2c25d67a with R43)

**Data:** `window68-thorim.md` (session scratchpad `window68/window68/`); its 30 counted traces (epochs
1795936890-1795938109; the 18 voided by the 07:21:14 UTC freeze ignored) with `--summary`, `--strikes`,
`--shelters`, `--gauntlet` and the new `--holderheals`; scratch in the session scratchpad `thorim_r45/` (tank
intake by class, healer casts by spell and target, auras the dispels removed, roots against Blizzard ticks,
corridor packs).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 6, B 0, C 2 of 10. Not polished. Stuck: no failure
picked three rounds running (R43 walk-back chains, R44 strikes, R45 healer dispels); R44 and R45 both work the race,
so a third race round with tank attrition unchanged reads as stuck.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 2 (none), uld4 kill 0 (none), uld7 kill 0 (none), uld10 normal kill 0, uld13 kill 3 (+167), uld16 kill
2 (+170), uld19 kill 18 (+191), uld22 wipe 32 (+179), uld25 wipe 31 (+165), uld28 wipe 33 (+121).
B: uld2 wipe 30 (+154), uld5 wipe 30 (+67), uld8 wipe 30 (+138), uld11 normal kill 0, uld14 wipe 31 (+118), uld17
wipe 29 (+119), uld20 wipe 31 (+82), uld23 wipe 31 (+138), uld26 normal kill 1, uld29 wipe 29 (+118).
C: uld3 normal kill 0, uld6 wipe 32 (+116, 0.5% left), uld9 kill 3 (+196), uld12 wipe 32 (+122), uld15 normal kill
0, uld18 normal kill 3, uld21 wipe 31 (+120), uld24 normal kill 1, uld27 normal kill 1, uld30 kill 7 (+115).
Deaths: before the first tank death as in State; then the tanks (his melee 14 of 19 first deaths), then his melee on
the raid.

**R44 verdict** (`--strikes`, hard pulls, strikes on tanks from +85 s): 92, killed 5 (A 1 of 44, B 2 of 26, C 2 of
22; w67 6 of 52, 6 of 26, 3 of 43); the struck at the hit p50 100% (w67 92%); healer casts in the 3 s before aimed
at him 846 of 1933, 44% (w67 27%); strike heal on p50 4 healers; strike first tank deaths 2 of 19 (w67 6 of 28).
Held.

**Failure picked: the race, tanks dying to his melee (14 of 19 first tank deaths).** In the 6 s before each first
tank death healers cast 343 times: 71 dispels (the holy paladins 35 of their 70), 12 wand shots. From +15 s to the
first tank death with the holder under 50%, 854 healer casts: 407 on him (48%), 160 dispels (19%; B 26%), 12 wand;
the holy paladins 81 Cleanses of 185 casts against 58 on him. Root cause: the class dispel nodes outrank every heal
(`GenericPaladinStrategy.cpp:53-56` Cleanse at `ACTION_DISPEL` + 1/2, `GenericPriestStrategy.cpp:44-46` Dispel
Magic 40-41; critical heals 30, R44's strike heal 42), and Sif's Volley keeps a Magic debuff on someone: the 943
healer dispels (22 hard pulls, phase 2 to the first tank death) removed Volley 695, Frost Nova 159, Frostbolt 46
(aura removals within 0.7 s). Volley and Frostbolt are 4 s slows, Frost Nova a 6 s root; rooted ring melee took no
Blizzard tick in 293 roots, and the camp steps out of Nova (R37). uld29 (`603_30`, +117.7 s): bear Uleeab 88% →
38% → 22% → 4% over 6 s; holy paladin Uleeac cast Cleanse 5 times, holy priest Uleeaf a potion, two Dispel Magics,
Prayer of Healing and a shield on healers, disc Uleead 2 casts on him and a wand shot. A bug: the strategy puts the
healers on the holder (R44, the user's), and Cleanse beats even its strike heal.

**Fix** (Thorim files only): `thorim healer dispel hold`, a `Block` in `ThorimDefinition.cpp` on `cleanse`,
`cleanse magic on party`, `dispel magic` and `dispel magic on party` for the Heal role while `ThorimPhase2Active`.
Damage dealers and tanks still dispel (shadow priests 394, rets 317, prot paladins 83 casts in the 22 pulls), so a
walker can be freed. 10 and 25, both modes (normal mode has nothing to dispel in phase 2); a real player healer is
untouched, a real player holder healed the same. Reader `--holderheals` and a `holder casts` line in `--phase2`
(the summary), with tests; boss doc § "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls; `--holderheals`, the summary's `holder casts` line): healer dispels in
phase 2 near 0, `thorim healer dispel hold` veto rows in every hard pull; with the holder under 50%, casts on him
above w68's 48% (407 of 854); casts aimed at him before strikes above 44%; the first tank death later than A +179,
B +119, C +120. Watch Lightning Charge before the first tank death (11) and slowed shelter hits (15 of 22): healers
no longer clear walkers' slows.

**Seen, not picked:** the late gauntlet (8 normal, C 5; Touch of Dominion to phase 2 152-184 s; corridor pack 2
engaged to the Colossus engaged 30-50 s in C's normal pulls, 19-26 s in its hard ones, lever to pack 2 alike); the
bear's intake (Q1); priest wand shots while he is on a tank (262, 12 with the holder under 50%).

**Questions:**
- **Q1. Should Thorim take B's and C's third tank instead of the bear?** In B and C the bear is the first tank to die
  in 11 of 13 hard-mode pulls, at +115-122 s, while A's paladin and DK last to +165-191 s: with no parry or block it
  takes ~6k/s of his melee against the warrior's 3.9k and the paladin's 4.1-4.9k, and B has had no hard-mode kill
  in three builds. Taking the roster's third tank for this boss (B: prot paladin beside the warrior; C: blood DK
  beside the paladin) would likely bring B and C near A, but Thorim would stop being tested with a bear tank.
  Recommended: not yet. Keep the bear through window 69 to see what R45's healing does, and swap only if the bear
  still falls first by ~+120 s.

**Shared code touched:** none (Thorim definition, the Thorim reader and its test, the boss doc).

## Round 46 (window 69 job 1: build e682fdec3 with R45; window 68: build 1c6935688 with R44)

**Data:** `window69-thorim-25n-job1.md` (session scratchpad `window69/window69/`); its 30 counted traces (epochs
1795942521-1795942564) with `--summary`, `--chains`, `--frostnova`, `--holderheals`, `--shelters` and the new
`--takes`; scratch in the session scratchpad `thorim_r46/` (first tank death by class, tank casts, revivals and
re-takes, health at +140 s). Job 2 (extra pulls on this build) was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8, B 3, C 3 of 10: A meets it, not polished. Stuck:
the race is picked a third round running (R44 strikes, R45 dispels, R46 swaps), each a different defect and tank
attrition moved (B first tank death +119 → +154); R47 reads stuck if it picks the race with tank deaths unchanged.

**R45 Q1 judged:** the bear is the first tank to die in B 6 of 9 hard pulls (+136.1-190.8; the warrior in 3,
+121.7-192.7) and C 8 of 8 (+110.0-188.9, 3 by +120): 14 of 17, p50 +153 s, against w68's 11 of 13 at +115-122.
Not "by ~+120 s", so the bear stays. If job 2's pulls show it back near +120 s, the answer's swap applies.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 3 (none), uld4 kill 21 (+164), uld7 kill 3 (none), uld10 kill 3 (+187), uld13 kill 9 (none), uld16 kill
3 (+138), uld19 wipe 32 (+199, 3.2%), uld22 kill 2 (+119), uld25 wipe 33 (+136, 28.8%), uld28 kill 3 (+68, strike).
B: uld2 kill 9 (+191), uld5 wipe 30 (+154, 25.5%), uld8 wipe 31 (+152, 6.2%), uld11 wipe 30 (+157, 7.3%), uld14 kill
6 (+183), uld17 kill 3 (+136), uld20 wipe 30 (+138, 15.7%), uld23 wipe 31 (+193, 9.8%), uld26 normal kill 0, uld29
wipe 31 (+122, 10.2%).
C: uld3 wipe 32 (+179, 3.9%), uld6 wipe 32 (+118, 1.2%), uld9 kill 9 (+189), uld12 normal kill 1, uld15 wipe 32
(+146, 35.8%), uld18 normal kill 6, uld21 kill 23 (+154), uld24 wipe 32 (+110, 40.0%), uld27 wipe 31 (+137, 21.9%),
uld30 kill 5 (+117).
Deaths: before the first tank death as in State; then the tanks, then his melee on the raid (338 Thorim melee deaths
in all 30).

**R45 verdict** (hard pulls): healer Cleanse and Dispel Magic in phase 2 0 in all 27 (w68 943 in 22), `thorim healer
dispel hold` vetoes 16-72 a pull; damage dealers and tanks still dispel (31-78 a pull). From +15 s to the first tank
death with the holder under 50%, healer casts on him 565 of 961, 59% (w68 48%); aimed at him in the 3 s before
strikes from +85 s 1089 of 2310, 47% (44%). First tank death p50 A +138 (3 pulls none), B +154, C +142 (w68 +179,
+119, +120); hard kills A 6 → 8, B 0 → 3, C 2 → 3. Lightning Charge before the first tank death 12 (11); camp shelter
walkers hit 36, 26 slowed (22, 15), the cost of no slow cleanses. Held.

**Failure picked: the race, revived tanks swapped back in under 50%.** When a tank dies the other picks him up still
carrying its last Unbalancing Strike; the dead one loses its own, so once a soulstone (its own, 0.3-0.5 s after the
death) or Rebirth brings it back on the tank spot at 12-35%, `IsThorimStrikeSwapDue` (`ThorimTanks.cpp:292-329`: the
holder carries 62130, the bot doesn't, within 8 yd of the tank spot) is due at once and it taunts. `--takes` over
the 27 hard pulls: 246 strike swaps, 17 by a taker under 50% (A 3, B 8, C 6), 16 of them within 10 s of the taker's
own death and 14 on a strike 2+ s old; 13 of those takers died within 3 s (229 swaps at 50%+: 5). uld11 (`603_10`):
bear Uldfab dies +157.4, warrior Uldfaa (100%, struck 12.1 s before) picks him up +157.5, the bear soulstones +157.7
at 14%, `thorim unbalancing strike swap action` +158.2, Growl +159.0 at 19%, dead +159.3; the warrior then held alone
to +181.0 and the raid wiped at 7.3%. uld20 (`603_19`): the warrior soulstoned at 12% and swapped 0.6 s later off a
bear at 100%, dead +139.1. A bug: the swap exists to take him off a struck tank, not to hand him to one his next swing
kills; each case spends the res and a taunt and puts him back on the struck tank or the raid. Pickups off a non-tank
under 50% (22, 9 dead within 3 s) are left alone: the other choice is his swing on a non-tank.

**Fix** (Thorim files only): `ULDUAR_THORIM_STRIKE_SWAP_TAKER_MIN_PCT` 50 (`ThorimTanks.h`); `IsThorimStrikeSwapDue`
is false while the taker is under it and under the holder, so the struck holder keeps him until the taker is healed
past 50% or the holder, and the swap goes out then if the holder still carries the strike (review: a holder lower
than the taker, 2 of the 17, still swaps). Probe `thorim.swaphold` (`low` / `due`, `none` with no strike to answer,
so each held strike counts once; derived in that helper). 10 and 25, both modes (normal mode strikes too); the
trigger runs for bot tanks only, so a real player tank is never held and a bot taker behind a real player holder
waits the same. Reader `--takes` and a `tank takes` line in `--phase2` (the summary), with tests; boss doc
§ "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls; `--takes`, the summary's `tank takes` line): swaps by a taker under 50% near
0 (w69 17, 13 dead within 3 s) and `swaps held for the taker's health` in pulls with a revived tank; a revived tank's
next take at 50%+ and living past 3 s; tank deaths per pull lower and the wipes' health left lower (w69 B 6.2-25.5%,
C 1.2-40.0%); B and C hard kills above 3. Watch strikes on a holder kept through a held swap (`--strikes`): no more
strike kills than w69's 0 of 109 from +85 s.

**Seen, not picked:** Chain Lightning 30 before the first tank death (w68 16) and 38 of its 70 deaths inside the
seed's own group, camp chains of 4-8 hops (uld19 +192.6 s camp ×8, 4 dead; uld13 +132.5 s camp ×5, 3 dead); pickups
off a non-tank by a revived tank under 50%; slowed shelter hits up (above).

**Questions:** none.

**Shared code touched:** none (Thorim tanks job, the Thorim reader and its test, the boss doc).

## Round 47 (window 71 job 1: build 4011bd6f2 with R46; window 69: build e682fdec3 with R45)

**Data:** `window71-thorim-25n-job1.md` (session scratchpad `window71/window71/`); its 30 counted traces (epochs
1795947764-1795947807) with `--summary`, `--takes`, `--deaths`, `--chains`, `--frostnova`, `--shelters`,
`--chainwait`; scratch in the session scratchpad `thorim_r47/` (tank deaths by class, his health at +140 s, damage
by role, chain hops with each bot's notes, a bridge classifier, a cone-step replay, unheld orb 1-2 steps). Job 2
was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 10, B 3, C 4 of 10: A meets it, not polished. Stuck:
the race was picked R44-R46, each a different defect, and tank attrition moved again (first tank death p50 B +154 →
+165, C +142 → +182); this round picks Chain Lightning, so not stuck.

**R45 Q1 judged:** the bear dies first in B 6 of 8 hard pulls with a tank death (+117-187; the warrior in 2, +72 by
Chain Lightning, +174) and C 9 of 9 (+156-200); by ~+120 s only uld8 (+117, Blizzard). Not met: the bear stays.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 8 (none), uld4 kill 6 (none), uld7 kill 1 (+187, strike), uld10 kill 5 (none), uld13 kill 6 (+151),
uld16 kill 5 (none), uld19 kill 1 (none), uld22 kill 2 (+119), uld25 kill 3 (+188), uld28 kill 5 (+67, strike).
B: uld2 wipe 30 (+174, 14.3%), uld5 kill 13 (+165), uld8 wipe 30 (+117, 27.3%), uld11 wipe 31 (+187, 3.5%), uld14
wipe 31 (+171, 0.5%), uld17 wipe 31 (+72, 26.3%), uld20 kill 15 (+135), uld23 kill 0 (none), uld26 wipe 31 (+160,
4.1%), uld29 normal kill 1.
C: uld3 wipe 32 (+160, 2.2%), uld6 wipe 32 (+188, 7.5%), uld9 wipe 32 (+177, 22.4%), uld12 kill 7 (+187), uld15 kill
5 (+200), uld18 wipe 30 (+167, 16.2%), uld21 wipe 31 (+184, 1.8%), uld24 kill 2 (none), uld27 wipe 32 (+156, 5.7%),
uld30 kill 7 (+180).
Deaths (all 30): Thorim melee 290, Chain Lightning 75, Lightning Charge 31, Unbalancing Strike 20, Blizzard 14,
Volley 11, Frostbolt 8, Smash 5, Frost Nova 4; before the first tank death as in State. His health at +140 s: kills
23.7-37.1%, B wipes 27.5-40.6%, C wipes 32.6-44.9%.

**R46 verdict** (hard pulls, `--takes`): strike swaps by a taker under 50% 6 (A 1, B 1, C 4; w69 17), dead within
3 s 3 (13), each a taker above its holder, which the rule allows; 10 swaps held for the taker's health. Tank deaths
later (above), hard kills A 8 → 10, B 3 → 3, C 3 → 4. Held. Revived-tank pickups under 50% 12, 11 dead within 3 s.

**Failure picked: Chain Lightning, a camp walk to a cone step the chain wait never tests.** The largest pattern of
the 48 deaths in deadly casts before the first tank death is slot 5 (home (2131.5, −245.0), ~19 yd from him): its
rows for orbs 0 and 1 lie 25.6 and 21.8 yd off, so it steps 9-10 yd clockwise to 12.5-17 yd from Thorim, between
slot 3's home (2132.5, −257.5, 2 bodies) and the ring's east slot. 6 chains through it, 16 dead: uld14 (`603_13`)
+102.2 s orb 0, Ulegah at (2131.5, −248.9) on `slot 5 orb 0 step`, 7.0 yd to slot 3: 2 dead (Ulegaf 24.9k at hop
4); uld18 (`603_18`) +117.4 s orb 1, Uldmaf at (2129.3, −250.2) on `slot 5 orb 1 step`, 7.9 yd from slot 3's
waiting warlocks, 5.4 yd to ring slot 2 out of Blizzard: 4 dead (32-102k, hops 5-8); uld30 (`603_27`) +162.4 s:
4 dead. Code (before the fix): `ThorimCampChainWait` (`ThorimCamp.cpp:131-157`) tested the bridge on the row walk
only; the bot then walks to the cone step `ThorimRangedSpot` picks (`:329-341`), untested. Over w71's hard pulls
before the first tank death 98 of 253 orb 1-2 cone steps walked unheld, 67 past another slot's body at the lit
(review: slots as at the lit; 77 by each bot's last slot), 7 of those hit by the chain. In 30 of the 67 the row
walk passed one too, so the row test ran and the reach or due check let them go: the row-only test let 37 through,
5 hit. A bug: the user's 2026-11-25 rule holds orb 1-2 camp walks past another slot's body, and a cone-step walk
is one. Orb 0 (12 of the 16) is outside the rule: Q1.

**Fix** (Thorim files only): `ThorimCampWalkTarget` returns the walk the bot will take, its row, or the cone step
when it stands unrooted in the lit cone and the row lies in it or is out of reach in time (the same search the
positioning uses); `ThorimCampChainWait` tests that walk for the tolerance and the bridge, then the unchanged
affordability (row or step still in reach after the wait). Probe `thorim.campchainwait` (`wait row`, `wait step`,
`none` at the end); reader `--chainwait` counts waits guarding a cone step, with tests; boss doc § Lightning Charge
camp (the step's premise, the wait's walk, the probe). 10 and 25, both modes (orbs light without Sif); a real player
is a body the walk is tested against, its own walk untouched.

**Next window should show** (hard pulls, `--chainwait`, before the first tank death): waits guarding a cone step at
orbs 1-2 in most pulls (w71 replay: 37 unheld step walks the row test missed); chain hits on orb 1-2 steppers
walking unheld 12 → about 7 (the wait covers 5; 5 on walks past no other slot's body and 2 the reach or due check
let go stay), chain deaths through orb 1-2 steps 0 (w71 5: slot 5 orb 1 4, slot 1 orb 2 1);
waiters hit by the cone no higher than w71's 7 (3 dead) in 417 waits; Chain Lightning before the first tank death
under 47 by about those 5 (orb 0's 12 stay until Q1).

**Seen, not picked:** ring Blizzard steps crossing slots or camp homes (12 chain deaths); C's 4-melee ring slot (5
at hop 4); revived-tank pickups under 50%; Heroism spent +3.5-6.5 s into phase 2 while the tanks fall at +150-200 s
(a plan change, no estimate); his health at +140 s higher in wipes even with 2 early deaths (uld2 40.6%, uld6
37.1%), not traced to a cause.

**Questions:**
- Q1 (plan, Thorim only): the camp waits for Chain Lightning only under orbs 1 and 2 (your 2026-11-25 call). Under
  orb 0 slot 5's home lies deep in the cone and its row is 25.6 yd off, so it takes a cone step that ends 12.5-17 yd
  from Thorim between slot 3's two bodies and the ring's east slot; the chain, landing ~1.0-1.4 s after the orb
  lights, ran through those steppers in 5 casts in w71 and killed 12 before the first tank death. Should orb 0 join
  the wait, so slot 5 stands at home ~1 s until the chain lands and then steps (only when the step is still in reach
  after the wait)? It costs slot 5 that second and its cast on orb 0's cones. Recommended: yes.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).

## Round 48 (window 73 job 1: build 253ef11e8 with R47; window 71: build 4011bd6f2 with R46)

**Data:** `window73-thorim-25n-job1.md` (session scratchpad `window73/window73/`); its 30 counted traces (epochs
1795953145-1795953185) with `--summary`, `--deaths`, `--chainwait`, `--shelters`, `--chains`, `--gauntlet`,
`--takes`, `--pettaunts`; w71's 30 traces re-read for the per-composition verdict; scratch in the session scratchpad
`thorim_r48/` (Lightning Charge deaths by boss movement and victim, camp death timelines with slows and notes, chain
wait margins, a row/step/exit replay, taunt DR replay, loose spans). Job 2 was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8, B 3, C 4 of 10: A meets it, B and C do not.
Stuck: R47 picked Chain Lightning, this round Lightning Charge on the camp; not stuck.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 4 (+191), uld4 kill 0 (none), uld7 kill 2 (+187), uld10 kill 5 (none), uld13 wipe 33 (+188, 27.8%),
uld16 kill 1 (+171), uld19 wipe 31 (+161, 18.5%), uld22 kill 25 (+139), uld25 kill 4 (none), uld28 kill 15 (+193).
B: uld2 normal kill 0, uld5 wipe 31 (+113, 27.8%), uld8 wipe 30 (+184, 5.5%), uld11 wipe 30 (+154, 25.1%), uld14 wipe
31 (+122, 10.2%), uld17 wipe 30 (+156, 7.0%), uld20 kill 16 (+173), uld23 kill 19 (+182), uld26 normal kill 0, uld29
kill 22 (+165).
C: uld3 normal kill 1, uld6 wipe 32 (+111, 12.2%), uld9 kill 6 (+152), uld12 normal kill 0, uld15 kill 7 (+151),
uld18 wipe 32 (+175, 14.1%), uld21 kill 5 (+177), uld24 wipe 31 (+156, 7.8%), uld27 wipe 31 (+169, 2.9%), uld30 kill
13 (+136).
Deaths (all 30): Thorim melee 306, Lightning Charge 65, Chain Lightning 54, Unbalancing Strike 18, Blizzard 14,
Frostbolt 9, Volley 9; before the first tank death as in State.

**R47 verdict** (hard pulls, before the first tank death, w71 → w73): Chain Lightning A 7 → 9, B 9 → 3, C 31 → 11;
camp chain deaths at orbs 1-2 1; waits guarding a cone step 120 (A 47, B 25, C 48). Held for the chain. Waiters hit
by the cone 23, 20 dead (w71 7, 3): 4 in uld13's moving-boss cast; off a standing boss 12 of 331 waits (w71 7 of
376), all on walks taking over 55% of the time left at full speed, 10 slowed during or after the wait. Lightning
Charge A 13 → 14, B 0 → 10, C 5 → 5. One build, so watch, not a regression.

**Failure picked: Lightning Charge on the camp** (29 before the first tank death, the top mechanic, 12 → 18 → 29
over w69-w73). Classified against his movement from the lit to the cast: 21 camp deaths with him standing, 5 with
him walking 20 yd into the camp (uld13 `603_14` +45.9 s, State failure 4), 3 melee. Sif slowed or rooted 20 of the
21 before or during the walk (uld11 `603_10` +146.3 s, Uldfae, slot 5 orb 1, no wait: Frostbolt at −0.24 s, row 21.8
yd, 35.4° off the axis at the cast, 2° short of the edge), 10 after a chain wait. Healers have not dispelled since R45: Q1. The bug: when
the slowed bot's row is out of reach and no cone step lies in its reach, `ThorimRangedSpot`
(`ThorimCamp.cpp:357-374` before the fix) walks it to the row anyway, the longest way out, for slot 5 orb 0 across
the cone's axis. Replayed over w73's hard pulls (first shelter decision, zones ignored): 81 of 1073 shelter walks
took that fallback, the cone hit 24 (30%; row walks 27 of 819, steps 6 of 173) and killed 13 (8 before the first
tank death); walking the nearest point out of the cone within 20 yd and short of the row took 6 of the 24 out (4
dead), losing none.

**Fix** (Thorim files only): `ThorimCampConeStepOrExit` runs the cone step search in reach, else the same search out
to `min(20 yd, the row's distance)`, or 32 yd (`ULDUAR_THORIM_CAMP_CONE_EXIT_RADIUS`) when the row lies in the live
cone; `ThorimRangedSpot` and `ThorimCampWalkTarget` use it, the chain wait's affordability keeps the in-reach search;
the shelter note reads `slot N orb M exit`. Reader `--shelters` counts cone exits and their hits, with a test; boss
doc § Shelters and Chain Lightning. 10 and 25, both modes (normal mode rarely slows a walker); a real player's
own walk is untouched.

**Next window should show** (hard pulls, `--shelters`): cone exits in most pulls (w73 replay: 71 of the 81
fallbacks), exits hit well under 30%; camp Lightning Charge deaths with him standing before the first tank death
under 21 by a few; no rise in `--chainwait`'s camp chain deaths (exits end off the rows).

**Seen, not picked:** the opening's taunt DR (State failure 4: uld10 `603_11` +26.9 s strike, swaps at +27.3, 33.4
and 39.4 s immune, the DK held him to +48.2 s through the +46.9 s strike; double taunts 27, removing them cuts
modelled immune taunts 21 → 14); 4 normal pulls (late corridor); ring Blizzard steps in 9 of 13 lethal chains.

**Questions:**
- Q1 (plan, Thorim only): since R45 no bot healer dispels in phase 2, so Sif's Volley (−50%, every 13 s) and
  Frostbolt (−65%, her filler) stay on camp bots walking out of a lit cone: 36 of the 57 the cone hit on a shelter
  walk were slowed, most of the 21 camp deaths to it before the first tank death. Should bot healers who remove
  Magic (holy and disc priests, holy paladins) dispel Sif's slow off a camp bot standing in the lit cone during the
  5 s warning, one dispel per walker per orb, still after R44's strike heal? It costs a GCD or two per orb.
  Recommended: yes.

**Shared code touched:** none (Thorim camp and stands jobs, the Thorim state and constants, the Thorim reader and
its test, the boss doc).

## Round 49 (window 73 jobs 1 and 6: build 253ef11e8 with R47; R48 merged, not pulled)

**Data:** `window73-thorim-25n-job1.md` and `window73-thorim-25n-job6.md` (session scratchpad `window73/window73/`;
job 6 is a second pull per pool on the same build); their 60 traces (epochs 1795953145-1795955045), 51 in hard
mode, with `--chainwait` and `--chains`; scratch in the session scratchpad `thorim_r49/` (an orb 0 camp walk replay:
bridge test, reach after the wait, chain hops; chain deaths by orb; job 6 per composition and R47's waits).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8 + 6, B 3 + 1, C 4 + 3 of 10 + 10 on one build,
none at 80%. Stuck: R47 picked Chain Lightning, R48 Lightning Charge; this round builds the user's R47 Q1; not stuck.

**R48 verdict:** none, not pulled.

**Per pull, job 6** (hard unless noted; kill or wipe, deaths, first tank death; job 1's in history, Round 48):
A: uld1 wipe 31 (+188), uld4 kill 3 (+182), uld7 kill 2 (+187), uld10 normal kill 0, uld13 wipe 31 (+136), uld16
kill 3 (none), uld19 kill 24 (+188), uld22 wipe 33 (+158), uld25 kill 2 (+167), uld28 kill 0 (none).
B: uld2 wipe 31 (+156), uld5 wipe 30 (+150), uld8 kill 10 (+167), uld11 wipe 29 (+164), uld14 wipe 31 (+190), uld17
wipe 30 (+121), uld20 wipe 29 (+186), uld23 normal kill 2, uld26 wipe 30 (+136), uld29 wipe 30 (+171).
C: uld3 kill 26 (+179), uld6 wipe 32 (+137), uld9 normal kill 0, uld12 normal kill 0, uld15 kill 8 (+181), uld18
normal kill 0, uld21 kill 9 (+199), uld24 wipe 32 (+120), uld27 wipe 32 (+193), uld30 wipe 32 (+122).
Deaths (all 30): Thorim melee 378, Chain Lightning 56, Lightning Charge 45, Unbalancing Strike 20, Blizzard 15,
Volley 15, Frostbolt 12, Frost Nova 5; before the first tank death as in State. R47's orb 1-2 waits there: 330, 111
guarding a cone step; waiters 1 chain dead, 10 cone hit, 4 dead.

**Change: the user's R47 Q1 (yes, 2026-11-29).** Orb 0's cone covers slot 4 (home (2142.0, −250.5), row 4.9 yd
south) and slot 5 (home (2131.5, −245.0), row 25.6 yd off at (2113.0, −227.35), so it takes a ~10 yd cone step
when the row is out of reach). Before the change `ThorimCampChainWait` returned at once for orb 0
(`ULDUAR_THORIM_CHAIN_WAIT_ORBS = {1, 2}`, `ThorimCamp.cpp:64`, tested at `:188-191`), so those walks ran while the
chain landed.

Evidence (51 hard pulls, before the first tank death): 66 orb 0 lits; Chain Lightning deaths by orb: 0 10 (camp 5),
2 9, 5 6, 6 5, 1 4, 3 4, 4 2. Orb 0 camp walks: slot 5 62 steps and 61 row walks, slot 4 106 rows and 1 step.
Replayed (the straight walk within 8 yd of a floor player outside the slot at the lit; set-off at the landing, else
lit + 1 s; reach 7 yd/s × the strongest slow × the time left of 4.3 s; a row walker may count its nearest point 45°
off the cone): 52 of 62 slot 5 steps wait (5 more bridge but lose reach), 10 of 61 slot 5 row walks (they step
after), 18 of 106 slot 4 rows, about 1.6 waits a pull. The chain hit 7 walking slot 5 steppers in 4 casts; in 2,
home lay off every earlier hop's 8 yd (`603_157` uld2 job 6 +85.9 s, Uldyae at hop 5; `603_176` uld15 job 6
+40.9 s, Uldjar at hop 4): 4 dead from that hop on. The other 5 were seeds or hops off a slot 5 partner, 0 dead.
The cone hit none of the 62 slot 5 steps (row walks 13, 5 dead).

**Fix** (Thorim files only): `ULDUAR_THORIM_CHAIN_WAIT_ORBS` = {0, 1, 2}. The wait's tests are unchanged: the walk
the bot will take (`ThorimCampWalkTarget`), bridging another slot's body, a row or cone step still in reach from the
set-off; after it R48's step or exit runs. `ThorimCampSetOffMs` (cast breaks) follows the list: slot 4's bridging
row walk now keeps a cast ending before its wait does; slot 5's row cannot beat the cone from the set-off (25.6 yd
against ~23), so its cast still breaks at once. Reader `--chainwait` counts orb 0 and adds a line per orb (lit, camp
chain deaths, waits, waiters hit by the chain and the cone), with tests; boss doc § Shelters and Chain Lightning. 10
and 25, both modes (orbs light without Sif); a real player is a body the walk is tested against, its own walk
untouched.

**Next window should show** (hard pulls, before the first tank death, `--chainwait`'s orb 0 line): orb 0 waits in
most pulls (replay ~1.6 a pull), most guarding a cone step; orb 0 camp chain deaths under w73's 5 per 51 pulls;
orb 0 waiters hit by the cone no more than a few (none of w73's 62 slot 5 steps); R48's exits, if any, after a slow
lands in the wait.

**Seen, not picked:** orb 5 (no rows, its cone away from the camp) with 5 camp chain deaths, not traced; 9 of 60
normal pulls (job 6 5).

**Questions:** none new; R48 Q1 is still with the user.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).

## Round 50 (window 76 job 1: build dae5037c9 with R48 and R49; window 73 jobs 1 and 6: build 253ef11e8 with R47)

**Data:** `window76-thorim-25n-job1.md` (session scratchpad `window76/window76/`) and `window73-thorim-25n-job1.md`,
`-job6.md` (`window73/window73/`); their 90 traces (78 hard), read through the reader's `ShelterWalks`, `ChainWaits`,
`--chains`, `--phase2`, `--takes`; scratch in the session scratchpad `thorim_r50/` (per pull: deaths before the first
tank death by group, shelter kinds, orb lines, race marks; chain bridges through exits; the cone on the tanks; the
ring replay). No second job on `dae5037c9` was on disk.

**Stop rules:** hard-mode kills A 5, B 1, C 5 of 10, none at 80%. Stuck: R47 picked the camp chain, R48 the camp
cone, R49 the user's orb 0; this round the ring chain; not stuck.

**Did R48 or R49 cause A's and B's drop and the deaths' rise? Neither.** Before the first tank death the raid lost
less: 48 deaths in 27 hard pulls (w73 75 in 26, 55 in 25), camp Lightning Charge 6 (26, 10), camp Chain Lightning 12
(7, 12). The race did not move: his health at +120 / +150 s p50 A 43 / 25%, B 45 / 30, C 44 / 27 (w73 41-45 /
25-30), the tanks' healed against taken 0.96-0.97 (0.95-0.97). The kills sit inside R47's own spread: its job 6 gave
A 6 of 9, B 1 of 9, C 3 of 7. The median rose with the wipes (16, w73 job 1 11), every one after the first tank
death. A's first tank death p50 +167 (+189, +187): uld1 a strike at +108, uld22 the cone on the DK at +136, the rest
melee.

**R48 verdict: held.** 113 exits (81 before the first tank death: 7 hit, 2 dead); camp row walks hit 3 of 443 (w73
33 of 603, 27 of 633). Once an exit bridged a chain: uld10 `603_12` +160.9 s orb 1, Uldeaj's exit to (2128.67,
−266.74) ended 5.4 yd from slot 1's three bodies; slot 1 ×3 → 8.3 yd → Uldeaj → slots 3-4, 4 dead (2 healers), the
DK dead 4 s later. **R49 verdict: held.** 38 orb 0 lits before the first tank death, 41 waits (34 guarding a cone
step), none hit by the cone; orb 0 camp chain deaths 1 (w73 1 + 4).

**Per pull** (hard; kill or wipe, deaths, first tank death): A uld1 wipe 33 (+108), uld4 kill 0, uld7 kill 3, uld10
wipe 32 (+167), uld13 kill 2 (+165), uld16 kill 2 (+192), uld22 wipe 32 (+136), uld25 wipe 32 (+160), uld28 kill 1;
B uld2 wipe 30 (+119), uld5 wipe 31 (+136), uld8 wipe 31 (+164), uld11 wipe 31 (+155), uld14 wipe 30 (+160), uld17
kill 20 (+188), uld20 wipe 31 (+72), uld23 wipe 29 (+12), uld29 wipe 29 (+186); C uld6 wipe 32 (+167), uld9 wipe 32
(+141), uld12 kill 3, uld15 wipe 31 (+173), uld18 kill 6 (+175), uld21 kill 12 (+181), uld24 kill 7 (+183), uld27
wipe 32 (+117), uld30 kill 6 (+174); normal uld19, uld26, uld3. Deaths (all 30): Thorim melee 384, Lightning Charge
56, Chain Lightning 43, Strike 27, Blizzard 16, Volley 13, Frostbolt 10.

**Failure picked: Chain Lightning before the first tank death (20, the top mechanic there), ring walks under the lit
orb from another group's jump.** 13 of the 20 crossed ring slots, and two ended B pulls through the tanks. uld23
`603_24` +11.2 s lit: slot 0 re-solved 256 → 309; its bots, in tank Uldrab's jump after his `reach melee`, walked to
(2120.54, −261.32), 3.3 yd from slot 1's bodies; slot 1 ×3 → 4.8 yd → slot 0 ×3 → 5.4 yd → tanks, Uldraa dead.
uld20 `603_20` +71.3 s: slot 1 cone-held (`thorim.ringconehold hold`, solved 213, standing at its old 327), slot 2
re-solved to 319 walked onto it from the tanks' jump; slot 1 ×3 → slot 2 ×3 → both tanks dead. Cause:
`ThorimRingChainWait` (`ThorimRing.cpp:690-692` before the fix) let any bot already in another group's jump walk
(R29's clear-spot rule), even into a group it did not bridge. Over the 78 hard pulls: 97 such walks under a lit orb
into a new group's jump (86 not waited); chains hit those walkers 14 times, 33 dead from their hop on (13 before the
first tank death).

**Classification:** bug against the user's 2026-11-25 answer (walks ending in another group's jump wait); the
exemption was R29's own.

**Fix** (Thorim files only): `RingJumpGroups` returns the groups (each slot, the tanks, everyone else) whose floor
bodies, and for the destination other slots' points, lie within the jump; the wait holds unless every group at the
destination is already at the spot. Replay (player-only hop model: nearest unhit floor player within 8 yd, 8.9 both
lusted, 8 targets, 401 of 514 chains before the first tank death reproduced; a new waiter stands where it set off):
84 new waits over 78 pulls; before the first tank death, in the 25 chains they touch, hits at hop 4+ 27 → 14,
crossings 11 → 6, tanks at hop 4+ 4 → 2, 4 shrink (uld23's tank, w73 job 6 uld2 +85.9 s's 3 dead), none grow;
after it hop 4+ 24 → 25, 1 grows. uld20 stays: slot 2's Uldoag already stood in slot 1's jump after `reach melee`.
10 and 25, both modes; a player counts as a body and a slot member like a bot. Boss doc § "A ring move under the lit
orb waits for the chain".

**Next window should show** (hard pulls, before the first tank death): `--ringwait` waits up ~1 a pull, p50 under
1 s, few waiters hit by the cone; `--chains` ring-crossing chain deaths under w76's 13 in 27 pulls and no tank killed
through a slot-to-slot chain; R48's camp cone deaths near 6.

**Seen, not picked:** a cone-held ring slot recomposed onto (7 lits in 78 pulls, 2 chains, 9 dead; uld20); the cone
on the tanks (open failure 3; moving a tank is a plan change; uld22 w76 and w73 job 6's uld13 and uld26 lost their
first tank to it at +136 s); R48's exit bridge (uld10, once); Volley 9 before the first tank death.

**Questions:** none new; R48 Q1 is still with the user.

**Shared code touched:** none (Thorim ring job and the boss doc).

## Round 51 (no new window: the user's R48 Q1 built on window 76's data; R50 merged, not pulled)

**Data:** `window76-thorim-25n-job1.md` (session scratchpad `window76/window76/`; build `dae5037c9` with R48 and
R49), already read in R50; its 27 hard-mode traces through the new `--slowdispel` for a baseline; scratch in the
session scratchpad `thorim_r51/` (each trace's `--slowdispel` totals and their sum).

**Stop rules:** hard-mode kills A 5, B 1, C 5 of 10 on `dae5037c9`, none at 80%. Stuck: R48 picked the camp cone, R49
the user's orb 0, R50 the ring chain; this round builds the user's R48 Q1; not stuck.

**R50 verdict:** none, not pulled (window 76 ran R48 and R49, judged held in R50).

**Change: the user's R48 Q1 (yes, 2026-11-29).** Since R45 (`thorim healer dispel hold`) no bot healer dispels in
phase 2, so Sif's Volley (−50%, 4 s, every 13 s) and Frostbolt (−65%) stay on camp bots that must walk out of a lit
cone: in w73, 36 of the 57 shelter walkers the cone hit were slowed (R48). Baseline (w76, 27 hard pulls,
`--slowdispel`): 340 lit orbs with a cone; 342 camp members stood in the cone under Volley or Frostbolt, not rooted,
within the 4.8 s warning; the cone hit 23 and killed 14 (before the first tank death 258, 11 hit, 4 dead). Before
R45, healer dispels ran ~43 a pull (w68, 943 in 22 pulls).

**Fix** (Thorim files only): `ThorimSlowDispelTarget` (`ThorimHealing.cpp`): a Heal-role priest or paladin (holy and
disc priests, holy paladins), alive, in phase 2 and the 4.8 s after the lit (`state.lightningOrbLitMs`,
`ULDUAR_THORIM_LIGHTNING_CHARGE_WARNING_MS`), picks the nearest member within its spell's max range and in sight
that counts (`MemberCounts`), stands on the floor, `TakesRangedSpot`, is not rooted, carries Volley or Frostbolt
(62580/62604, 62583/62601), stands in the lit cone (`InLightningChargeConeRanged`) and has taken no dispel this orb
(`ThorimMine::slowDispelLitMs`); `CanCastSpell` gates it. `thorim slow dispel action` (`ACTION_CRITICAL_HEAL + 11`:
the strike heal at 42 first, class heals 30-37 after) casts Dispel Magic or Cleanse; `ThorimNoteSlowDispel` stamps
the walker's orb and writes `thorim.slowdispel` (healer, the walker as text). R45's block still vetoes the class
dispel actions; the new action is not on its list and is a plain `Action` (no `Spell` family), so the chain wait's
cast hold leaves it alone; the dispel is instant. 10 and 25 (both spell ids), both modes (normal mode has no Sif in
phase 2: nothing fires); a real player in the camp is dispelled like a bot, a real healer dispels as he likes.
Reader `--slowdispel` (per orb: the slowed in the cone, dispels with healer and delay, whether a slow fell within
0.5 s, cone hits and deaths dispelled apart) with tests; boss doc, the dispel hold paragraph and § What a trace
answers.

**Next window should show** (hard pulls, `--slowdispel`): dispels on most slowed camp members in the cone (w76
baseline 342 in 27 pulls, ~13 a pull), nearly all taking the slow, few `off the slowed`; cone hits and deaths on
those walkers under w76's 23 and 14 (11 and 4 before the first tank death); camp Lightning Charge deaths before the
first tank death at or under 6; healer mana at +180 s no lower than w76's (B 2-29%). R50's checks stand
(`--ringwait`, ring-crossing chain deaths under 13).

**Seen, not picked:** rooted walkers in the cone are left out (the answer names the slow; Frost Nova has its own
step); Volley 9 and Frostbolt 2 deaths before the first tank death (w76) are damage, not the slow.

**Questions:** none.

**Shared code touched:** none (Thorim healing job, state, triggers, actions and definition, the Thorim reader and its
test, the boss doc).

## Round 52 (window 78 job 3: build 1bab554cb with R50 and R51)

**Data:** `window78-thorim.md` (session scratchpad `window78/window78/`), its 30 traces; against them w76 jobs 1 and 3
(60, `dae5037c9`) and w73 jobs 1 and 6 (60, `253ef11e8`). Read through `--gauntlet`, `--slowdispel`, `--ringwait`,
`--chains` (`ChainBridges` split by ring crossing), `--deaths`, `--phase2`, the new `--giantsight`; scratch in the
session scratchpad `thorim_r52/` (corridor segments per pull, snapshot pace, mob regen, idle bots by bearing).

**Stop rules:** hard-mode kills A 7, B 0, C 2 of 10; not polished. Stuck: R49 orb 0, R50 ring chain, R51 slow
dispel, this round the gauntlet; not stuck.

**Per pull:** A every hard pull killed (deaths 1-9), normal uld1, uld13, uld25 (0-1); B hard pulls all wiped (30-31),
normal kills uld5, uld8, uld17, uld26 (0-1); C kills uld9 3, uld30 17, wipes uld6, uld15, uld21, uld24, normal uld3,
uld12, uld18, uld27 (0-3). Deaths: Thorim melee 222, Chain Lightning 43, Lightning Charge 33, Strike 16, Volley 15.

**Why hard mode is lost** (Touch → phase 2; hard up to 150.5 s, normal from 151.9): w78 p50 146.4 s (p75 156.8), w76
139.8 (149.3), w73 139.1 (147.6). Neither R50 nor R51 runs before phase 2: `RingJumpGroups` needs `ringLatched`,
`ThorimSlowDispelTarget` a lit orb and `ThorimPhase2Active`; no other shared or Ulduar code changed between
`dae5037c9` and `1bab554cb` (Anub'arak, Yogg-Saron, Algalon only). W78's server ran slower (snapshot gap mean 265 ms
in 28 of 30 pulls, 250 in w73 and w76), and every corridor segment with it (pack 1 16.0 → 17.6 s, pack 2 16.7 → 18.9,
Colossus 21.6 → 23.2). Normal against hard pulls (w78 p50): Colossus 26.6 / 21.3 s (Barrier in 11 of 11 / 13 of 19,
p50 +12.9 / +15.5 s), Giant 33.0 / 26.8, packs and gaps 1-2 s each.

**Failure picked: damage dealers idle beside the held Rune Giant.** `--giantsight` (w76 + w78, 90 pulls): 1473
bot-seconds without a target during the Giant fight (16 a pull; 25 in the 23 normal pulls, up to 100), in 56 pulls.
Melee idle by place: compass bearing 120° off him 2-4 yd 91% of their snapshots, 4-6 yd 100%, 150° 4-6 yd 53%, every
other bearing under 13%. 245 of 264 idle stretches began after an accepted `set behind`. uld26 `603_119` (normal,
Touch → phase 2 153.5 s): Ulebay, Ulebar, Ulebaw `set behind` to (2184.8, −430.5, 427.9), 4.3 yd from him at 150°,
then `thorim dps priority action` FAILED every 10 s and loot and chat actions ran: 25-26 s each, 80 bot-seconds.
Cause: there the bot's line of sight to him fails, so `AttackersValue::IsValidTarget` (LOS) fires `invalid target`
→ `drop target` (logged before 39 of 77 w78 stretches) and `Attack` refuses him (`AttackAction.cpp:149`); nothing
moves a bot out but a Stomp or his death. `SetBehindTargetAction` (`MovementActions.cpp:2927-2963`) never tests
sight. Also ranged that chased a guard onto his platform (2160-2165, −436, 438), up to 45 bot-seconds.

**Classification:** bug (the squad is meant to kill him; nothing intends idling).

**Fix** (Thorim files only): `ThorimGiantBehindBlind` (`ThorimGauntlet.cpp`): a gauntlet non-healer bot, not the
Giant's victim or the bot leader, phase 1, the Giant in combat within 30 yd and its current target, with the
`set behind` spot it would walk to (the nearer of `GetNearPoint` at his facing ±108° that passes
`CheckCollisionAndGetValidCoords`) failing the bot's own LOS test (`isInLineOfSight` from the spot's eye to his
hit-sphere point); `thorim giant sight hold` blocks `SetBehind` then (review: it first vetoed on either spot, also
for a bot whose nearer spot was in sight; w78's accepted set-behind spots sat 893 of 1255 at bearings 75-135° off
him, 62 at 225-315°). `ThorimGiantSightStep`: the same bot, not moving, victimless or on him, its noted pick the
Giant and no LOS to him, walks (`thorim giant sight step action`, `ACTION_RAID + 1`) to the first point on a ring round him (melee
his melee range − 1, ranged its own distance clamped to 30 yd; 15° steps out from its own bearing) on the ground,
reachable and in sight. Reader `--giantsight` with a test; boss doc § Giant hold and § What a trace answers. 10 and
25, both modes; a real player is never moved, a real leader changes nothing.

**Estimated gain** (an idle bot-second ~1/9 s): ~5 of the 23 normal pulls turn hard (w78 uld18, uld26; w76 uld1,
uld19, uld6).

**Next window should show** (`--giantsight`): idle bot-seconds in the Giant fight near 0 (w76 + w78: 16 a pull),
none starting after `set behind`, sight steps and holds where they would have; the Giant fight p50 under 29 s;
fewer normal-mode pulls than 11 of 30 on a server pace near w76's (check the snapshot gap); no new Stomp or Rune
Detonation deaths among stepped bots.

**R50 verdict** (19 hard pulls against w76's 27): ring waits 27.2 a pull (26.4), waiters hit by the cone 0.68 (0.63);
ring-crossing chain deaths before the first tank death 9 (0.47 a pull; 0.48); tanks killed through a slot chain 0
(3). Partly held: the tank kills stopped, the crossing deaths did not drop. A 2, B 0, C 0 waiter chain deaths before
the first tank death.

**R51 verdict:** slowed camp bots in the lit cone 195 (10.3 a pull; w76 12.7), dispelled 139, 138 taking the slow
(A 45 of 64, B 53 of 56, C 41 of 75); cone hits on them 11 (0.58 a pull; 0.85), deaths 3 (0.16; 0.52), before the
first tank death 9 and 1 (11 and 4 in 27). Held. Healer mana at +180 s: A p50 23% (w76 35), B 1-26% (2-27), C 18-40%.

**Seen, not picked:** the Giant's cannot-reach evade after a Stomp knocks his tank uphill (w76 and w78 uld8, both
normal; 2 of 150 pulls); corridor Acolyte heals on Iron Ring Guards (1-10 s a pull); B's race.

**Questions:**
- **Q1. Should the gauntlet squad spend its burst cooldowns on the Runic Colossus and the Rune Giant?** Today
  `HoldBurstUntilTankEngagedMultiplier` and `UlduarBurstWindowMultiplier` hold every burst until Thorim is on the
  floor, so the corridor runs at base damage while 15-37% of pulls lose hard mode by 1-20 s, and A's three misses
  this window were all that. Bursting the two big fights (trinkets, Icy Veins, Rapid Fire, Bestial Wrath and the
  like, not Heroism) would cut several seconds; the cost is those cooldowns are down for the phase 2 opening, back by
  ~+45 s (2 min) or ~+105 s (3 min), and the arena squad's are untouched. Recommended: yes, personal burst only, on
  those two units.

**Shared code touched:** none (Thorim gauntlet job, triggers, actions, definition, the Thorim reader and its test,
the boss doc).

## Round 53 (window 80 job 5: build 314ce38e2 with R52; window 79b job 1: build 3276e215c, R51)

**Data:** `window80-thorim.md` (session scratchpad `window80/window80/`) and `window79b-thorim.md`
(`window79b/window79b/`), their 60 traces, against w78's 30. Read through `--gauntlet`, `--giantsight`, `--blizzard`,
`--chains`, `--shelters`, `--ringcone`, `--frostnova`, `--swings`; scratch in the session scratchpad `thorim_r53/`
(corridor clock per pull, the race per hard pull, phase 2 damage-dealer idle by cause, chain and cone deaths before
the first tank death, nova steppers). Phase 2 code is the same on both builds (only Obsidian Sanctum, Anub'arak and
Yogg-Saron changed between them besides R52), and both ran at 250 ms, so the 54 hard pulls pool for phase 2.

**Stop rules:** hard-mode kills A 7, B 3, C 2 of 10 (`thorim.py` hard-mode latch); not polished. Stuck: R50 ring
chain, R51 slow dispel, R52 gauntlet, this round the Frost Nova step; not stuck.

**Per pull** (w80, hard unless noted; outcome, deaths, first tank death): A uld1 wipe 31 (+154), uld4 kill 3 (none),
uld7 wipe 32 (+176), uld10 kill 2 (+173), uld13 wipe 32 (+27, Chain Lightning on the DK), uld16 kill 20 (+193), uld19
kill 3 (+117), uld22 kill 1 (none), uld25 kill 12 (+179), uld28 kill 3 (+154). B uld2 kill 5 (+188), uld5 wipe 30
(+153), uld8 wipe 30 (+114), uld11 kill 10 (+189), uld14 wipe 30 (+183), uld17 kill 1 (none), uld20 wipe 30 (+138),
uld23 wipe 30 (+135), uld26 wipe 30 (+136), uld29 wipe 31 (+156). C uld3 wipe 30 (+134), uld6 wipe 32 (+119), uld9
wipe 32 (+158), uld12 normal kill 1, uld15 wipe 32 (+153), uld18 wipe 32 (+171), uld21 kill 13 (+170), uld24 normal
kill 1, uld27 wipe 32 (+137), uld30 kill 8 (+167). Deaths: Thorim melee 369, Lightning Charge 72, Chain Lightning 53,
Strike 28, Volley 22, Frostbolt 12, Blizzard 7; phase 1 Smash 3, Stomp 2 (a healer and a ranged, neither stepped),
Cleave 2, Runic Smash 2.

**R52 verdict** (gauntlet damage dealers without a target in the Giant fight, bot-seconds a pull): w78 14.5, w79b 6.4,
w80 0.7 (A 13.4 / 7.4 / 0, B 21.2 / 2.7 / 0, C 9.0 / 9.1 / 2.1); 34 sight steps and 55 holds. Held on its mechanic.
The Giant fight p50 w78 29.2, w79b 27.6, w80 28.3 s, and Touch → phase 2 p50 146.4, 138.9, 141.1: no gain past the
noise at one pace. Normal pulls 11 → 4 → 2: w79b's 4 on R51 code at 250 ms says the server pace, not R52, took w78's
count down; R52 is worth at most a pull or two.

**Failure picked: the race (rank 1).** No bug found in it this round: the losses above are the user's Blizzard step,
the corridor squad's walk, the deaths before the first tank death, and the stack ramp itself (R45 Q1's bear swap
waits on a first death by ~+120 s; p50 ~+155). **Second, independent and small: camp Frost Nova steps that never
walk.** `--frostnova` (new count), 54 hard pulls before the first tank death: 1326 steppers, 172 still 2.5 s after
their step note, 81 of them rooted, half of the 162 roots on camp bots within 16 yd of her (171 camp roots in
all); 20 cone hits on rooted camp bots, 10 dead.

**Root cause.** w79b uld2 (`603_61`), Sif lands at +111.9 at (2123, −264): Uldyah stands 15.3 yd off her, `thorim.novastep`
`step` at +112.2, then casts Arcane Power and Arcane Blast (+112.5, +115.0; the +114.4 one broken by `thorim.novabreak`),
walks only for the +116 orb's shelter at +116.5, is rooted at +116.8 14.9 yd off her and dies to the +121 cone.
`ThorimFrostNovaClearSpot` returns the nearest point 16 yd off her, 0.7 yd away; `IsThorimPhase2WalkDue`
(`ThorimStands.cpp:199`) takes `GetDistance(spot) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE` (1.0) as arrived, and
`WorldObject::GetDistance(Position)` subtracts the bot's 1.5 yd reach, so a step under 2.5 yd never walks. The root is
`WorldObjectSpellAreaTargetCheck`'s exact 3D 15 yd. Rooted non-walkers stood 13.5-15.7 yd off her at the landing
(p50 14.6, one at 11.5), the unrooted ones mostly 15-16 (69 of 91). Steppers 13.5+ yd off her stood still in 170
of 320, those under 13.5 in 2 of 1006. The +116 orb is the one Frost Nova overlaps: 10 of the 22 Lightning
Charge deaths before the first tank death came at its +121 cone.

**Classification:** bug (the user's 2026-11-27 rule walks the camp to 16+ yd before her Frost Nova).

**Fix** (Thorim files only): `ThorimFrostNovaStepShort` (`ThorimFrostNova.cpp`): an unrooted bot stepping for this
landing whose phase 2 point is its step, still inside 16 yd of her and more than 0.5 yd
(`ULDUAR_THORIM_FROST_NOVA_STEP_ARRIVE`) from the step; `IsThorimPhase2WalkDue` keeps its walk due then. Reader
`--frostnova` counts steppers still 2.5 s after their step note and those rooted, with a test; boss doc § Hard mode
and § What a trace answers. 10 and 25, hard mode only (no Sif in normal mode); a real player is never moved.

**Next window should show** (`--frostnova`, before the first tank death): steppers still 2.5 s on near 0 (172 in 54)
and their roots near 0 (81); camp roots under 1.6 a pull (3.2); cone hits on rooted camp bots under 0.2 a pull (0.37);
Lightning Charge deaths at the +121 cone and before the first tank death down (10 and 22 in 54).

**Seen, not picked:** the Blizzard step's uptime (above; the user's tactic, ring points ~12 s covered a Blizzard); the
corridor ranged's balcony hold (~5 s each past the walk) and Heroism at +5.7 s p50 before the corridor squad lands
(~0.7% of his health if it waited), both too small to ask; chains from a Blizzard-stepped melee into a still camp
body (pass 2 of the step drops the camp; 16 deaths before the first tank death); arcane mages' Evocation at +45-55 s.

**Questions:** none new; R52 Q1 stands.

**Shared code touched:** none (Thorim Frost Nova and stands jobs, the Thorim reader and its test, the boss doc).

## Round 54 (window 82 job 2: build cf8f4be34 with R53; window 81 job 3: build 67df0b13c, R52 code)

**Data:** `window82-thorim-25n-job2.md` (session scratchpad `window82/window82/`) and `window81-thorim.md`
(`window81/window81/`), with w80's 30 as a second R52 baseline: all 90 traces through every reader section. Scratch
in the session scratchpad `thorim_r54/`: the race by composition, tank cooldowns and externals, tank intake by 20 s,
first tank deaths' last 3 s, camp roots by cause, Frost Nova deaths. Between w81 and w82 only R53 changed Thorim.

**Stop rules:** hard-mode kills (`thorim.py` latch) w82 A 6, B 0, C 2, w81 A 8, B 2, C 4; not polished. Not stuck:
R53 and this round pick the race, a plan change, asked as Q1.

**Per pull** (w82, hard unless noted; outcome, deaths, first tank death, a wipe's end health): A uld1 kill 4 (none),
uld4 wipe 32 (+136, 1.1%), uld7 kill 2 (+155), uld10 kill 5 (none), uld13 wipe 33 (+168, under 0.1%), uld16 kill 3
(+167), uld19 wipe 33 (+167, 4.4%), uld22 wipe 32 (+182, 10.2%), uld25 kill 3 (+136), uld28 kill 0 (none). B uld2
wipe 30 (+119, 21.4%), uld5 wipe 30 (+122, 23.7%), uld8 wipe 27 (+169, 3.4%), uld11 wipe 31 (+178, 1.5%), uld14 wipe
31 (+136, 3.0%), uld17 wipe 30 (+173, 1.2%), uld20 wipe 30 (+156, 2.3%), uld23 wipe 30 (+175, 2.1%), uld26 wipe 30
(+180, 3.2%), uld29 wipe 30 (+151, 15.0%). C uld3 and uld6 normal kills 2 and 1, uld9 wipe 31 (+115, 25.2%), uld12
wipe 32 (+154, 28.2%), uld15 wipe 32 (+118, 28.1%), uld18 wipe 31 (+113, 4.5%), uld21 wipe 30 (+118, 26.8%), uld24
wipe 32 (+183, 4.5%), uld27 kill 8 (+198), uld30 kill 6 (+167). Deaths: Thorim melee 448, Chain Lightning 54,
Lightning Charge 49, Strike 29, Volley 20, Frostbolt 14, Frost Nova 10, Blizzard 10; phase 1 Runic Smash 3, Honor
Guard 3, Smash 2, Cleave 2. Before the first tank death: Chain Lightning 21, Lightning Charge 11, Frost Nova 7, his
melee on non-tanks 6, Frostbolt 6, Volley 5 (a pull: A 2.6, B 0.7, C 3.0; w80 and w81 1.1-1.7, 1.1-1.8, 2.5-2.8).

**R53 verdict** (`--frostnova`, before the first tank death, w80 / w81 → w82 over 28 / 27 → 28 hard pulls): steppers
still 2.5 s on 93 / 97 → 4, rooted 45 / 46 → 4; camp roots 86 / 84 → 41; cone hits on rooted camp bots 10 / 2 → 3;
nova cast breaks 85 / 92 → 10. Held. **No cost to B seen:** its raid damage over +0-60 / 60-120 / 120-150 s 138.8 /
132.4 / 150.7k/s against 132.9 / 129.0 / 144.5k (w80 + w81), his health at +180 s 10.1% against 16.3%, deaths before
the first tank death 0.7 a pull against 1.1 / 1.8, first tank death p50 +163 against +156 s, healer mana at +120 s
31% against 19%; its 0 kills are 7 wipes at 1.2-3.4%. Frost Nova deaths rose (3, 1 → 10: ring melee 4 and a tank,
whom the user's rule keeps in place, and 5 camp), none from a short step (below).

**Failure picked: the race (rank 1), a plan change (Q1).** Raid damage over the first 120 s is A 133, B 133-139, C
127k/s; his health at +180 s p50 A 9.5, B 10.1, C 14.6%; kills land at +185-216 s. Both tanks' intake and their
healing plus absorbs stay level up to the first tank death (+140-160 s: 11-12k/s each way); the 73 first tank deaths
(w80-82) took p50 59-63k in their last 3 s against 46-47k health, his melee 72-77%, the strike 9-12%, and had a long
cooldown up twice (Survival Instincts 1, Pain Suppression 1; Hand of Sacrifice or Divine Guardian 16). In 83 hard
pulls: Survival Instincts 52, p50 +73 s, 2 from +126 s; Shield Wall 34, p50 +102 s; Last Stand 29, p50 +135 s; Pain
Suppression on a tank 27, from `PartyMemberToProtect` (`PartyMemberToHeal.cpp:203`, a tank at 10% or less);
Guardian Spirit 11. B's healers reach +180 s at 7% mana (A 26, C 35). No bug: the class triggers spend them as
written, by the user's choice.

**Second, independent and small: the camp's Blizzard escape walks into Sif's Frost Nova**, after R53 the largest
cause of camp roots before the first tank death: 18 of w82's 41 (w80 18 of 86, w81 4 of 84). uld2 (`603_30`): Sif
lands +112.3 at (2133, −242); Uldyae, 3.4 yd off her, steps at +112.7 toward (2124.6, −228.4), 16.0 yd off; at
+113.9 a zone takes over (`thorim sif blizzard action`, forced) and walks her to points 8.2, 9.5, 10.2 and 3.9 yd off
Sif; the nova roots and kills her at +117.4, 7.9 yd off. uld9 (`603_38`) Ulddau the same from +113.7. Cause:
`ThorimCampBlizzardEscape` (`ThorimCamp.cpp:473`) searches only the zones (11 yd), the 32 yd cap and the lit cone.
The other camp nova deaths: uld16 Uldkap's step re-search found nothing when the +16 s orb lit (`none` at +11.5) and
she walked back in; uld9 Ulddac crossed her radius arriving from the balcony; uld27 Ulecad stepped from 4.3 yd under
a Frostbolt slow.

**Classification:** bug (the user's 2026-11-27 rule puts the camp 16+ yd off her before her Frost Nova).

**Fix** (Thorim files only): while her nova is pending and the bot is unrooted, `ThorimCampBlizzardEscape` searches
first with her 16 yd circle added, else the zones only. Reader `--frostnova` counts camp roots after an accepted
Blizzard step ending inside 16 yd of her between the landing and the root, with a test; boss doc § Hard mode,
§ Known gaps and § What a trace answers. 10 and 25, hard mode only (no Sif in normal); a real player is never moved.

**Next window should show** (`--frostnova`, before the first tank death): roots after a Blizzard step inside 16 yd
near 0 (18 in 28); camp roots near 1.0 a pull (1.5); camp Frost Nova deaths down (5); Blizzard deaths not up (10).

**Seen, not picked:** ring melee killed by the +8.4 s landing's nova at 29-54% health (uld4 two, uld19); the nova
step's re-search failing under a fresh lit cone (uld16); B's healer mana.

**Questions:** Q1 (State § Open questions): survival cooldowns on a schedule from the ~+126 s strike; recommended yes.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).

## Round 55 (window 84 job 2: build 75012ce89 with R54)

**Data:** `window84-thorim-25n-job2.md` (session scratchpad `window84/window84/`): all 30 traces through `--summary`,
`--frostnova`, `--gauntlet`, `--giantsight` and the new `--evade`; w80-82 (130 pulls) through `--evade` and the
gauntlet clock. Scratch in the session scratchpad `thorim_r55/`: corridor packs per pull, squad damage per segment,
the Giant's adds, mob and pet timelines.

**Stop rules:** hard-mode kills (`thorim.py` latch) A 8, B 2, C 1, plus four normal C kills: A meets the done rule on
this build, B and C do not; not polished. Not stuck: R53 and R54 picked the race, a plan change waiting on Q1; this
round picks the late gauntlet.

**Per pull** (hard unless noted; outcome, deaths, first tank death, a wipe's end health): A uld1 kill 4 (+157), uld4
kill 6 (+189), uld7 kill 14 (+196), uld10 kill 7 (+195), uld13 wipe 32 (+120, 26.1%), uld16 kill 1 (none), uld19
kill 2 (none), uld22 wipe 32 (+178, 0.6%), uld25 kill 7 (+168), uld28 kill 3 (none). B uld2 wipe 29 (+166, 10.0%),
uld5 wipe 31 (+137, 11.2%), uld8 wipe 29 (+121, 10.5%), uld11 wipe 30 (+181, 2.1%), uld14 wipe 31 (+161, 8.9%),
uld17 wipe 29 (+172, 5.1%), uld20 wipe 30 (+153, 20.3%), uld23 kill 5 (+188), uld26 wipe 31 (+187, 4.7%), uld29 kill
7 (+180). C uld3 wipe 32 (+172, 0.7%), uld6 wipe 32 (+135, 15.6%), uld9 normal kill 0, uld12 normal kill 0, uld15
wipe 31 (+188, 2.4%), uld18 wipe 33 (+154, 2.6%), uld21 wipe 31 (+125, under 0.1%), uld24 normal kill 1, uld27 normal
kill 3, uld30 kill 5 (+134). Deaths: Thorim melee 347, Chain Lightning 59, Lightning Charge 37, Strike 29, Volley 18,
Frostbolt 15, Blizzard 10, Frost Nova 3, Hand of Sacrifice 3; phase 1 Smash 2, Whirlwind 2, Runic Smash 1. Before the
first tank death (26 hard pulls): Chain Lightning 17, Volley 7, Lightning Charge 7, his melee on non-tanks 6,
Blizzard 2, Frost Nova 2, Champion Whirlwind 2, Strike 1, Frostbolt 1 (a pull: A 1.6, B 1.9, C 1.7; w82 2.6, 0.7,
3.0).

**R54 verdict** (`--frostnova`, before the first tank death, w82 → w84 over 28 → 26 hard pulls): camp roots after a
Blizzard step inside 16 yd of Sif 18 → 5 (A 0, B 5 in uld20 and uld23, C 0); camp roots 41 → 27 (1.5 → 1.0 a pull);
steppers still 2.5 s on 4 → 2; Frost Nova deaths 10 → 3, Blizzard deaths 10 → 10. Held.

**Why C went normal** (`--gauntlet`): Touch of Dominion to phase 2 176.5 / 169.2 / 152.5 / 164.4 s in uld9 / uld12 /
uld27 / uld24, against 123.7-149.4 in the 26 hard pulls; lever to the Colossus' engage 88.0 / 89.2 / 72.8 / 78.0 s
(hard p50 A 63.8, B 63.1, C 66.6), the Giant engaged to dead 37.0 / 21.1 / 37.3 / 36.2 s (hard p50 28).
- uld9 and uld12: an Iron Ring Guard back at full health on the demo warlock's Felguard (`--evade`) for 20.8 s
  (0:47.2-1:08.0, `603_37`) and 28.2 s (1:19.8-1:48.0, `603_38`), 2.5 yd off it, 11 and 10 bots within 40 yd
  targetless. In uld9 from 0:54 to 1:08 the bear spammed Maul and Growl, the warlock recast Immolate and Corruption
  every 1.1-1.3 s, and the guard stayed at 100% on the Felguard, which stood still losing health: the cannot-reach
  evade (`TargetedMovementGenerator.cpp:177`, `:335` set the flag on a failed path; `Creature::IsEvadingAttacks`;
  only a dispatched chase move clears it, which a victim standing in reach never gives). Without it uld12 lands
  ~141 s, uld9 ~156 s. No gauntlet mob held a pet 2 s in w80-82's 130 pulls; the last was R18's uld3 (21 s).
- uld27 (1 s late) and uld24 (13 s): no evade; pack 2 dead at +59 / +64 s (hard p50 54), and the Honor Guards
  outlived the Giant's engage by 16.6 / 17.4 s (hard A p50 10, B 12). C's squad (bear, resto druid, holy priest,
  cat, ret, rogue, two warriors, hunter, two warlocks, mage) deals 42.8k/s on the Colossus against A 50.2, B 46.0.

**Failure picked: the late gauntlet** (rank 2; the race, rank 1, waits on Q1). It cost C four of ten pulls, which no
phase 2 change gets back; the evade on a pet hit two of the four, but alone
lost only uld12 (uld9 ~156 s without it).

**Classification:** bug (the corridor squad is meant to clear the packs, and Thorim's own cannot-reach flag already
has an answer, R15 and R42).

**Fix** (Thorim files only): during the split, a bot whose pet a creature in combat is on with any cannot-reach flag
for `ULDUAR_THORIM_UNREACH_GRACE_MS` (1 s) recalls it (`ThorimUnreachablePets`, `ThorimRecallUnreachablePet` in
`ThorimPets.cpp`, on the pet leash row at the 2 s recall interval; `thorim.petunreach` notes the mob). The walk home
leaves the stop distance, so the chase dispatches and the flag clears. Reader `--evade` (any phase 1 mob back at
full health on a victim 2 s or more after damage) with tests; boss doc § Pets, § What a trace answers. 10 and 25,
both modes; only bots' own pets, so a real player's pet is never moved.

**Next window should show** (`--evade`): no gauntlet mob at full on a pet for long (w84 2, 49 s); `thorim.petunreach`
recalls only where a flag stood; Touch to phase 2 under 150 s for C in more pulls (w84 6 of 10); the corridor clock
(lever to the Colossus p50 63-67 s) and pet deaths not worse.

**Seen, not picked:** the Giant's Honor Guards outliving his engage (hard 0.6-20 s, normal C 17-28 s) and C's weaker
squad damage; a phase 1 flag on a bot (w82 an Honor Guard 13.8 s on a melee, the Giant 10.2 s, both hard kills);
Hand of Sacrifice killing its paladin (shared); B's healer mana at +180 s 1-18%.

**Questions:** R54 Q1 stands (State § Open questions).

**Shared code touched:** none (Thorim pets job and state, the pet leash trigger and action, the Thorim reader and its
test, the boss doc).

## Round 56 (window 86 jobs 1 and 2: build 02dde2f88 with R55)

**Data:** `window86-thorim-25n-job1.md` and `-job2.md` (session scratchpad `window86/window86/`): all 64 traces
through `--summary`, `--gauntlet`, `--evade` and the new `--runicsmash`, w82 and w84 (133) through `--runicsmash`.
Scratch in the session scratchpad `thorim_r56/` (victim tracks, Giant and tank positions, no-dodge lane classes).

**Stop rules:** hard-mode kills (`thorim.py` latch) A 8, B 2, C 6 in job 1, A 17 of 21, B 3 of 22, C 11 of 21 over
both: A meets the done rule, B and C do not; not polished. Not stuck: the late gauntlet is picked for the second
round (R55 the pet evade), the race (R53-R54) waits on Q1.

**Deaths** (64 pulls): Thorim melee 617, Chain Lightning 105, Lightning Charge 101, Strike 46, Volley 38, Blizzard 26,
Frostbolt 21, Runic Smash 9, Frost Nova 8; before the first tank death (the 47 hard pulls of job 1 and job 2's
first pull per pool, 56): Chain Lightning 43, Lightning Charge 20, Volley 18, Blizzard 6, his melee on non-tanks 6.
First tank death p50 A +187, B +162, C +173 s (w84 +178, +166, +145).

**R55 verdict** (`--evade`, C's Touch to phase 2): no gauntlet mob at full on a pet in 64 pulls (w84 2, 49 s; the one
pet stretch was an arena Evoker, 3.8 s); C made hard mode in 17 of 21 (w84 6 of 10), none of its 4 misses with an
evade; lever to the Colossus p50 (56 pulls) A 63.5, B 65.2, C 68.0 s (w84 hard 63.8, 63.1, 66.6). Held.

**The late gauntlet, B and C** (`--gauntlet`; Touch to phase 2, then the slow segment against p50 Colossus kill
21-26 s, Giant 26-28 s):
- B uld2 170.1 s: Colossus 37.6 s, Giant 32.7; Uldyas (Hurricane, then stunned) and Uldyax (Charge into the lane)
  dead to the smash at 1:16, a healer to the Colossus Smash at 2:11. B uld8 156.4: Colossus 32.8; Uldcax charged an
  Acolyte in the left lane 3.5 s before it fired. C uld6 167.0: the mage dead to it twice (a Blizzard channel, then a
  Fireball and a refused re-target); job 2's uld6 152.6: the same mage on Blizzard again.
- B uld11 (job 2) 195.6: the Giant's cannot-reach flag on the bear at the hold, 5.2 yd off, 23 s (3:08.9-3:31.9,
  after a Stomp at 3:07.2), he went 20.5 → 100%, 71.8 s on him. B uld20 151.8: the same 6.7 s, 0.3 s late.
- B uld17 188.1: the Giant stayed up the ramp (2160, −437, 438) on a healer then melee while the bear fought an Honor
  Guard at the hold, went to caster form and healed; five ranged 44 yd off and 20 yd below him without a target
  55 s (`--giantsight`), Giant 62.4 s. Not picked.
- C uld9 156.0, uld30 160.1: no death, Colossus 28.5 / 31.2 s, Giant 34.3 / 31.0. Not picked.

**Failure picked: the corridor Runic Smash dodge leaks** (`--runicsmash`, new; 4 of the 9 late pulls lost a damage
dealer to it, 7 pulls had a smash death and 4 of them went normal, against 5 of 57 without). Per window (w82 / w84 /
w86, 70 / 63 / 64 pulls): players hit 624 / 566 / 554, dead 4 / 6 / 8. First hold of the w86 victims: re-target
refused 182, no dodge 153, charge or leap 76, still walking 60, cast 31, repeat refused 28, stunned 16; deaths:
casts 4, charges 3, a refused re-target 1 (w82-86: casts 8, charges 6 of 18). Root causes (all against the doc's
"bots keep off the centre line the whole approach"):
- **Re-target refused:** uld2 0:39.1, the latch flipped while the squad walked in to the right lane's first
  waypoint; the left-lane dodge came back `wait ... hms 3555` (`IsWaitingForLastMove`, `MovementActions.cpp:1059`,
  the dodge's own earlier combat booking) and 8 bots walked on into the blast at 0:43.8.
- **Casts:** a channel blocks the issued walk (`Unit::IsMovementPreventedByCasting`, `Unit.cpp:4132`;
  `PointMovementGenerator` waits): uld2 Uldyas channelled Hurricane (snapshot cast 48467) through 2.3 s of his
  4.5 s, then a Whirling Trip stun, uld6 Uldwaq Blizzard; a preparing cast stops the bot's AI
  (`PlayerbotAI.cpp:340`), uld6's Fireball.
- **Charges:** uld8 Uldcax's Charge at 1:04.0 put him back by the left-lane Acolyte 1.3 s after his dodge; the
  repeat came back `blocked` during it, then `dup` (`IsDuplicateMove`, 5 s) until the hit at 1:07.5; uld23
  Uldrau's Disengage, uld8 Uldcau's too.
- **No dodge:** uld6 0:51.9, six melee and the bear at x 2225-2227 between the lanes: no lane index for bot or
  leader, so `ThorimResolveGauntletIndex` gives none and the trigger stays off. Not built (State § Tried).

Second, independent and small: **the Giant's cannot-reach flag on the gauntlet leader** (above; R42's step exists
for Thorim only, phase 2).

**Classification:** bugs (the strategy means the corridor squad to dodge every smash and the leader to hold the
Giant hitting him).

**Fix** (Thorim files only): `ThorimRunicSmashAction` breaks the bot's channel, then `ThorimReleaseStalledWalk` and
`ThorimReleaseRetargetedWalk` (the camp release's booking test, split out) before its walk; while the latch is armed
`thorim runic smash charge hold` blocks Charge, Blink, Disengage and Intercept's other actions for a corridor squad
bot past the portcullis below the floor (`ThorimRunicSmashArmed`); while its dodge is due `thorim runic smash cast
hold` zeroes cast-time and channelled spells and `ThorimTickRunicSmashCastBreaks` interrupts its cast with over
0.5 s left, at most every 3 s (`thorim.smashbreak`). The Giant: the leader's tick tracks his flag
(`thorim.giantunreach`); `ThorimUnreachableBy` returns him in phase 1 to the leader he is on once it has stood 1 s,
whoever it names, the step stays in the ramp box, `thorim giant hold` passes it. Reader `--runicsmash` and
`--evade`'s step count, with tests; boss doc § Runic Colossus, § Pets, the hold paragraph, § What a trace answers.
10 and 25, both modes; a real player's casts and moves are never touched.

**Next window should show** (`--runicsmash`): re-target refused, charge or leap, casting and repeat refused near zero
(w86 182, 76, 31, 28); smash deaths under w86's 8 in 64; `thorim.smashbreak` notes only in the approach; `--evade`:
no Giant stretch on the leader past ~3 s, `thorim unreachable step action` moves where one began; normal-mode pulls
fewer than 9 in 64; the corridor clock not worse (lever to Colossus p50 63-68 s).

**Seen, not picked:** the Giant left on a healer up the ramp (B uld17); C's slower Colossus; an arena Warbringer
85.5 s at full on the arena tank (C uld9 job 2); B's first tank death by +123 s in 5 of 13 hard pulls (p50 +162,
R45 Q1's condition unmet).

**Questions:** R54 Q1 stands (State § Open questions).

**Shared code touched:** none (Thorim jobs, actions, multipliers, definition and state, the Thorim reader and its
test, the boss doc).

## Round 57 (no new window: R54 Q1 built on window 86's data; R56 merged, not pulled)

**Data:** `window86-thorim-25n-job1.md` and `-job2.md` (session scratchpad `window86/window86/`): all 64 traces
through the new `--lateholds`. Scratch in the session scratchpad `thorim_r57/` (tank cooldowns and externals by phase
and target, holder deaths by time into the hold, the ten spells' DBC rows).

**Stop rules:** w86 is R56's data (hard-mode kills A 17 of 21, B 3 of 22, C 11 of 21): A meets the done rule, B and
C do not; not polished. Not stuck: R53-R54 picked the race and waited on Q1, answered; this round builds it. No
verdict on R56 (merged, not pulled).

**Deaths:** as R56 (history): Thorim melee 617, Chain Lightning 105, Lightning Charge 101, Strike 46, Volley 38;
first tank death p50 A +187, B +162, C +173 s.

**Failure picked: the race (rank 1), building the user's R54 Q1 answer.** Baseline (`--lateholds` over w86's 55
hard pulls; a late hold is a tank-to-tank take at 8+ stacks): late holds A 98, B 50, C 95; opened with one of the
six cooldowns 11, 3, 2; given an external 15, 13, 17; holder dead in its hold 30, 36, 45. Where the six went (phase
2, 64 pulls): Survival Instincts 35, p50 +62 s, 2 from +120 s; Shield Wall 20, p50 +122; Last Stand 16, +138;
Divine Protection 26, +154; Icebound Fortitude 38, +114; Vampiric Blood 21, +136; phase 1 only 3 (SI 2, IBF 1).
Healer externals before +120 s: Pain Suppression 22 (19 on non-tanks), Guardian Spirit 25 (23), the holy paladins'
Lay on Hands 31 (25). The 38 first tank deaths inside a late hold fell 5, 9, 8, 6, 5 at 0-4 … 16-20 s into it, 5
past 20 s (a missed strike leaves one 40 s hold: uld22 `603_23`, the paladin +127.7 to +167.4).

**Classification:** plan change, answered yes (R54 Q1).

**Fix** (Thorim files only; new job `Jobs/ThorimLateHolds.{h,cpp}`):
- `ThorimTickLateHolds` (tick, 250 ms): a hold per change of his victim to another tank (`holdTank`, `holdSerial`),
  late with 8+ of 62279 on him at the take (`ULDUAR_THORIM_LATE_HOLD_STACKS`); `holdPair` while two tanks live;
  elects the external: first of Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands a bot healer can
  put on the holder (known, off cooldown, paid, range, sight), lowest guid, kept while it can (`thorim.external`).
- `thorim late hold cooldown action` (`ACTION_RAID + 4`): in the first 5 s the taker casts its first ready of Survival
  Instincts, Shield Wall, Last Stand, Divine Protection, Icebound Fortitude, Vampiric Blood, the next on a failed cast;
  latch `ThorimMine::lateHoldOpened` (`ThorimNoteLateHoldOpened`); `thorim.holdcd` notes the pick, `none`, `idle`.
- `thorim late hold external action` (`ACTION_RAID + 4`): the electee casts once 2 s+ into the hold and the holder's
  own cooldown has under 1 s left or the next strike (`ThorimNextStrikeAheadMs`, split out of the strike heal) is
  within the external's duration; at once under 40%; Lay on Hands only then (`ThorimNoteLateHoldExternal`).
- `thorim late hold cooldown hold` (Tank) and `thorim late hold external hold` (Heal) block the class nodes for the
  six and the four (`pain suppression`, `… on party`, `guardian spirit on party`, `hand of sacrifice on party`,
  `lay on hands`, `… on party`) while `holdPair`.
- A human holder gets the external; his turn call moves from 6 stacks to the first 5 s of a turn of his begun at
  8+ stacks (keyed on the victim, never `IsTank`: review fix) and names the same pick (`ThorimLateHoldOpenerFor`),
  `ULDUAR_THORIM_HUMAN_CALL_STACKS` gone.
- Reader `--lateholds` (per late hold: taker, health, stacks, opener, external or electee, death; totals; the six and
  four spent outside them) with tests, its totals in `--phase2`/`--summary`; boss doc § Late holds (new), § Known
  gaps, § What a trace answers; `docs/raids/README.md` § Calls to human tanks.
10 and 25, both modes: same timer and stack aura; a real player's buttons are never pressed, only called.

**Next window should show** (`--lateholds` per composition): late holds opened with a cooldown in most holds
whose taker had one (w86 11/98, 3/50, 2/95), `none` mostly a tank's second late hold; an external on most (15, 13,
17); nothing of the six or four outside the late holds while two tanks live; holders dead in their hold down (30,
36, 45) and first tank death later than A +187, B +162, C +173 s; non-tank deaths before it not up (Chain Lightning
43, Lightning Charge 20, Volley 18 in 56). R56's checks as its round says.

**Seen, not picked:** a missed Unbalancing Strike doubles a hold (uld22 above).

**Questions:** R57 Q1 (State § Open questions): my readings of R54 Q1 (externals held from phase 2's start, the
external after the holder's own cooldown, Lay on Hands only under 40%); recommended keep.

**Shared code touched:** none (Thorim job, state, tick, tanks, healing, classes and definition, the Thorim reader and
its test, the boss doc, one line of `docs/raids/README.md`).

## Round 58 (window 90 job 4: build fea718ac9 with R56, R57 and Lay on Hands under 20%; window 88: R56 alone)

**Data:** `window90-thorim-25n-job4.md` and `window88-thorim.md` (session scratchpad `window9N/window9N/`), all 60
traces through `--summary`, `--lateholds`, `--runicsmash`, `--evade`, `--gauntlet`, w90 `--holderheals`, `--takes`,
`--strikes`; w86's 64 as the baseline. Scratch in `thorim_r58/` (first tank death by 20 s band and cover, healer to
holder distance, dips, strikes landed by time, holder intake).

**Stop rules:** hard-mode kills A 7, B 3, C 4 of 10: not polished. Not stuck: R53-R54 and R57 picked the race, each
another defect; its deaths moved.

**Deaths** (30 pulls): Thorim melee 311, Chain Lightning 57, Lightning Charge 54, Volley 23, Strike 20, Blizzard 16,
Frostbolt 8.

**R56 verdict: held.** w88 and w90 (60 pulls): smash deaths 0 (w86 8 in 64); first hold of the hit: re-target refused
0 (182), charge 0 (76), cast 3 (31), repeat refused 53 (28: not near zero), no dodge 58; normal mode 5 (9 in 64),
B uld11 188.6 s in w90 (Colossus engaged 104 s after the lever, no smash hit); lever to Colossus p50 A 64.7, B 65.2,
C 67.5 s; no Giant stretch on the leader.

**R57 verdict** (`--lateholds`, hard pulls, w86 → w90, takes as R57 counted them): opened with a cooldown A 11 of 98 →
27 of 43, B 3 of 50 → 20 of 29, C 2 of 95 → 14 of 37; an external 15 → 22, 13 → 20, 17 → 18; holder dead in it 30 →
10, 36 → 14, 45 → 14; outside them with two tanks up 5 spent (w86 nearly all). Of the pulls at +127 s with both tanks
up a tank still died first in A 2 of 8, B 3 of 4, C 3 of 6 (w86 and w88 19 of 30, 18 of 18, 19 of 22). But first tank
deaths before +127 s: A 2 of 10, B 5 of 9, C 3 of 9 (0 of 30, 8 of 26, 4 of 26), p50 A none, B +122, C +169. Non-tank
deaths before the first tank death 2.8 a hard pull (2.3).

**Lay on Hands under 20%:** no external came off cooldown while an elected Lay on Hands waited. The wait cost two
holders: A uld16's DK at +182.4 sat at 31-33% for 1.6 s with Lay on Hands elected, Hand of Sacrifice spent
and the priest dead (wiped at 5.9%); A uld22's DK at +167.0: the paladin stepped past 30 yd, Lay on Hands was elected
and stayed so for 31 s with Hand of Sacrifice ready again in range (killed anyway). Four more holds passed Hand of
Sacrifice over the same way (uld14 +167, uld7 +147 and +167). It went out late in uld4, uld10 and uld13 (kills).

**Failure picked: tanks dying uncovered** (a tank death began 12 of the 14 hard wipes).
- *The +106 s hold* (8 first tank deaths, all with every cooldown ready; each was under 40% for 1.2-5.9 s before):
  R54 Q1's "held back before then". Holder dips under 40% in 23 of 26 such holds, so a low-health valve would spend
  as much as an earlier start. Holds where the tank had used one of the six: 0 of 20 died (w86, w88), else 12 of 62.
  Plan change, R58 Q1.
- *Externals refused* (12 late holds in 7 pulls with Hand of Sacrifice ready and none given): the election measured 30
  yd centre to centre; the far camp spots are 31.3-31.8 yd off the tank spot, the core casts to 33 (class-trigger
  Hands of Sacrifice landed at 31.4-31.8 yd in w86): 8 holds, uld1, uld2, uld10, uld28. Sticky Lay on Hands: 4.
  Priests at 0-2% mana could not pay Pain Suppression (uld2 +156 to +195; uld5, uld8 for part of a hold).
- *The second 20 s of a hold after a missed strike*: no new window, so nothing again and the class nodes blocked: w90
  10 at +147 s, the five paladins lived, DK uld1, uld22, bear uld8, uld23, warrior uld5 all died in it.

**Classification:** the last two bugs (R54 Q1: an external on each hold, covered end to end), the first asked.

**Fix** (Thorim files only):
- `ExternalReady` and the slow dispel use `IsWithinCombatRange`; `ElectHoldExternal` picks anew every scan, an electee
  kept only against others of its own spell.
- `thorim external mana hold` (multiplier, `ThorimOverdrawsExternal`; the strike heal's picks too): no healer cast that
  leaves its unspent Pain Suppression, Guardian Spirit or Hand of Sacrifice unpayable while two tanks live.
- `ThorimTickLateHolds`: a strike due on the holder (20 s from the last landed, 1 s slack) that left no debuff starts
  a new hold (`ThorimStrikeMissedSince`, `thorim.holdextended`): its next ready cooldown and one more external; a
  human holder's call re-arms. My reading of R54 Q1's "each new holder".
- Reader `--lateholds`: those windows, holders dead in an earlier hold with what had been spent, the probe's count;
  tests; boss doc § Late holds, § What a trace answers.
10 and 25, both modes; nothing presses a real player's buttons.

**Next window should show** (`--lateholds`, new counting; w90 as baseline): externals in late holds above A 22 of 50,
B 20 of 32, C 18 of 38, and no hold with Hand of Sacrifice ready, the paladin alive and none given; missed-strike
holds (w90 A 7, B 3, C 1; dead in them 3, 3, 0) with an external each and fewer dead; `thorim.holdextended` matching
them; `thorim external mana hold` vetoes only at low mana; first tank deaths after +127 s under 8 of 18. The +106 s
hold stays (A 2, B 5, C 3 first tank deaths before +127 s) until R58 Q1.

**Seen, not picked:** C's two retribution paladins spend Hand of Sacrifice and Lay on Hands on class triggers by +60 s;
B uld17 and C uld6 fell from +79 s with healers dead early; Runic Smash repeats refused.

**Questions:** R58 Q1 (State). **Shared code touched:** none.

## Round 59 (window 90 job 7: build fea718ac9, R56 and R57; R58 not judged)

**Data:** `window90-thorim-25n-job7.md` (session scratchpad `window90/window90/`); the picked stall
`603_193_thorim_1796029512` (uld11, B) tick by tick; all 589 Thorim traces from 2026-11-29 12:00 on (windows 86, 88
and 90 among them, 92 pulls in 88 and 90) through `--startpack` and a pre-lever flee count; both w90 jobs through
`--summary`. Scratch `thorim_r59_*.py`.

**Stop rules:** hard-mode kills A 16 of 20, B 6 of 20, C 7 of 21: not polished. Not stuck: the stall was never picked.

**Deaths** (job 7, 32 pulls): Thorim melee 324, Chain Lightning 60, Lightning Charge 42, Volley 28, Strike 18, Blizzard
18. First tank deaths +106 to +126 s 6 of 29 hard pulls (2 killed), from +127 s in 17 of 22 (State).

**The stall.** Five of the six start-pack mobs died by 0:36; nobody could attack the sixth.
- 0:06-0:16 balance druid Uldfas (gauntlet squad) kites a Captured Mercenary Soldier with the generic `flee` (five 5 yd
  hops) to the floor's north-east edge, (2161.0, −229.4), 42.6 yd from the centre. 0:16.160 the next hop, (2166.0,
  −229.5), climbs the stands there, z 420.15 → 431.6, and comes to rest at (2167.05, −228.62, 428.91); the Soldier
  follows to (2165.25, −228.82, 425.92).
- Over z 425 off the balcony `NearThorimEncounter` is false, so the druid has no squad, no walk back (the gather walk was
  refused at 0:16.97 by its own flee booking); it casts alone, no heal reaches it from 0:27.9, it dies at 0:45.
- The Soldier takes Uldfav (gate) as victim and stays on the rim for 44 minutes at 73.08%: it moves and snaps back ~1 yd
  (the core's `ChaseMovementGenerator` re-dispatches every update while its victim is out of sight), reaches (2177.3,
  −242.9, 429.4) by 10:00, deals no damage, never evades (raids have no no-path evade).
- Waiting from 0:45: the eight living gauntlet damage dealers pick it every tick (`thorim.dpstarget`), `AttackAction::Attack`
  refuses it without line of sight (`thorim dps priority action` FAILED), `dps assist` gives them Thorim, `drop target`
  takes him off again; nobody walks to it. The twelve arena bots pick nothing (`ThorimInArenaBox` ends at z 425). The
  bear leader stands at the lever, still `GO_FLAG_NOT_SELECTABLE` (five of six deaths). Healers top up. The raid is in
  combat with the Soldier, and Thorim with the zone.
- DungeonClear did nothing wrong but has no pull timeout; the chase jitter is the core's. Neither is changed.

**Other pulls:** none of the other 588 had 2 s without a living pack mob losing health before the lever (pulled 22-41 s);
no other mob was on the rim. Bots: 9 of 1945 pre-lever flees aimed past 43 yd of the centre, eight at this slope; five
climbed. w90 uld11 (603_164, the same pool) mage Uldfat stood at z 428.9 from 0:14 to its death at 5:12, off the books.

**Classification:** bugs (the strategy means every bot on the floor, and the pack dead).

**Fix** (Thorim files only; new `Jobs/ThorimStartPack`):
- `thorim rim flee hold`: a split bot's `flee` whose hop ends past 43 yd of the centre.
- `NearThorimEncounter` counts the rim (`OnThorimArenaRim`; not a balcony side), and `thorim rim drop action` jumps a bot
  down to 30 yd from the centre (not a seeker).
- `ThorimTickStartPack`: 6 s without a living pack mob losing health latches the farthest-out one (`thorim.packseek`);
  the gauntlet squad's non-healers but its bot leader walk to it until they see it (`thorim pack seek action`), a floor
  point that sees it if the path ends short. Followers seeking do not gather.
- Reader `--startpack`, tests; boss doc § The arena adds, § Known gaps (Lever), § Phase 1 split, § What a trace answers.
10 and 25, both modes, with or without a real player (a real leader's followers seek the same way). Not navprobed (no
Docker in a lane): the seek and the drop take heights, paths and sight from the live map.

**Next window should show** (`--startpack`): no bot or mob on the rim 1 s or more, or a bot there with a rim drop within a
second; `thorim rim flee hold` vetoes in a few pulls; no `thorim.packseek` latch (a latch means a stall: its mob must die
after it); lever p50 unchanged (28.4 s). The stall was 1 in 589, so a clean window alone proves little.

**Questions:** R58 Q1 (State, w90's numbers updated). **Shared code touched:** none.

## Round 60 (window 91 jobs 4 and 8: build 59007f607, R56-R58; R59 not judged)

**Data:** `window91-thorim-25n-job4.md` and `-job8.md` (session scratchpad `window91/window91/`), all 66 traces through
`--summary`, `--lateholds`, `--gauntlet`, `--holderheals`, `--strikes`; w90's 61 as the baseline. Per-hold intake, healing
and dips became `--holds`; scratch `thorim_r60/` (healers by design, deaths before the first tank death, externals
ready and not given, Thorim's health by time).

**Stop rules:** hard-mode kills A 18 of 20, B 4 of 23, C 8 of 21: not polished. Not stuck: R58's defects are gone.

**Deaths** (66 pulls): Thorim melee 741, Chain Lightning 147, Lightning Charge 122, Strike 62, Volley 54, Blizzard 45.

**R58 verdict: held** (`--lateholds` to the first tank death, w90 → w91):
- Externals in late holds A 30 of 52 → 42 of 60, B 20 of 30 → 31 of 32, C 30 of 43 → 37 of 56. Late holds with Hand of
  Sacrifice ready, its paladin alive and none given A 13, B 8 → 0, 0; Pain Suppression or Guardian Spirit B 7, C 5 → 0, 0.
- Missed-strike holds: 24 (4 with an external, none with its own, 14 dead) → 22 (19, 7, 10 dead: A 1 of 7, B 7 of 8, C 2
  of 7); `thorim.holdextended` 23.
- `thorim external mana hold` 413 vetoes, all at 9% mana or less, p50 2%.
- Both tanks up at +127 s: first tank death before +185 s A 5 of 15 → 1 of 18, B 5 of 10 → 7 of 11, C 8 of 15 → 7 of 18;
  hard-mode kills 13 of 15 → 17 of 18, 6 of 10 → 4 of 11, 7 of 15 → 8 of 18. A gained all of it: its DK and paladin
  open again by +166 s, a bear has one cooldown. From +186 s C's eight holds had nothing, six died.
- The +106 s hold, unchanged: first tank deaths A 1, B 7, C 2.

**B against A** (w90 and w91, 81 hard pulls; State § What kills raids). First tank death of B's 31 wipes: before +106 s 7,
in the +106 s hold 13, later 11; of A's 6: 1, 2 (it killed after 4 more), 3. Without an early healer death A kills 32 of
35, B 10 of 31, C 14 of 29. A swing at +106 s: DK 16k, bear 15-16k, warrior 14k, paladin 13-14k.

**Classification:** plan change, answered yes (R58 Q1 option 1).

**Fix** (Thorim files only):
- `ULDUAR_THORIM_LATE_HOLD_STACKS` 8 → 6 (the 6th lands ~+91 s; 125 swaps at +104-110 s had 6-7, every +86 s one 5),
  `ThorimLateHoldOpenStacks` 10 for a paladin (9 at +147, 10-11 at +167). `holdLate` became
  `holdStacks`; the human tank's call uses the same thresholds.
- `ExternalDue`: 2 s into the hold, to a holder with none of the six running, begun in the hold (`holdCovered`, read off
  the aura, a human's too) or ready. Gone: the cast as its own cooldown ends or ahead of the next strike. Under 40% (Lay
  on Hands 20%) at once, as before.
- My readings: one cooldown a hold, so a tank that opened gets no second but under 40%; a ready one left unused 5 s into a
  hold that should open counts as none ready (a DK short of runes, a human who does not press); a paladin before ~+166 s
  has one ready, so a missed strike's new hold gives it nothing but the 40% rule.
- Reader: `--lateholds` from 6 stacks (a paladin's `its own saved`, the health an external went out at, lowest health,
  `neither`), `--holds`, `--deaths` names the healers dead before the first tank death; tests; boss doc § Late holds,
  § Known gaps, § What a trace answers.
10 and 25, both modes: stacks and auras only; nothing presses a real player's buttons.

**Next window should show** (`--lateholds` to the first tank death, w91 in brackets):
- +106 s holds of a bear, DK or warrior opened with a cooldown in nearly all (0 of 36), first tank deaths in the hold B 2 or
  fewer of 20 (7 of 23), A and C 0-1 (1, 2); paladins `its own saved` to +147 s, Divine Protection at +167 or +187 s.
- Late holds with neither A 25 of 79, B 16 of 52, C 39 of 83 → paladins' before +166 s only; at +186 s C's 8 of 8 → under
  half. Externals on a holder that opened only under 40% (`at N%`).
- First tank death p50 B after +160 s (+122), hard-mode kills B from 17% toward its 10 of 31 without early healer deaths
  and up; A still 9 of 10. If strikes ending a hold still kill as many (25 from +160 s), ask for the external at the strike.
- R59's checks as its round says.

**Seen, not picked:** early healer deaths (failure 2) are the next pick, B's other half; a bear's extra dip under 40% on top
of Survival Instincts (20 of 28 at +126 s) still takes an external; Hand of Sacrifice's healer died within 13 s of 8 of 63
casts; no cooldown before +106 s (9 tanks died of 42 that fell under 20%, most with healers already dead).

**Questions:** R60 Q1 (State). **Shared code touched:** none.

## Round 61 (window 93 jobs 2 and 5: build 59d5574f9, R58-R60)

**Data:** `window93-thorim-25n-job2.md` and `-job5.md` (session scratchpad `window93/window93/`), all 68 traces, with w91's
66 and w90's 62 as baselines, through `--startpack`, `--lateholds`, `--takes` and the new `--flips`. Scratch `thorim_r61/`
(holds by class and time, replayed bear holds, hit-by-hit holds, Divine Shields, Divine Plea, Hands ready, healer mana).

**Stop rules:** A 13 of 21, B 6 of 25, C 12 of 22 hard-mode kills: not polished. Not stuck: both picks are new.

**Deaths** (68 pulls): Thorim melee 789, Lightning Charge 133, Chain Lightning 107, Strike 58, Volley 46, Blizzard 39,
Frostbolt 34.

**R59 verdict: held.** 68 pulls: no mob or bot on the rim, no stall of 6 s, no `thorim.packseek`; `thorim rim flee hold` 19
vetoes in 5 pulls; lever p50 28.4 s (28.4), max 40.2.

**R60 verdict: the targeted hold held, the race did not gain** (`--lateholds` to the first tank death, w91 → w93):
- +106 s holds of a bear, DK or warrior opened with a cooldown 0 of 38 → 49 of 50; first tank deaths in that hold A 1 →
  1, B 7 → 3, C 2 → 1. Paladins opened at +167 s in 12 of 14. Late holds with neither A 27 of 81 → 20 of 96, B 16 of 52 →
  2 of 74, C 40 of 84 → 33 of 82 (not only paladins': bears at +146 s 5 of 12, +186 s 5 of 5).
- The deaths moved to the next holds: first tank deaths at +146-166 s A 7 → 9 of 17, B 9 → 17 of 23, C 9 → 10 of 19. Of 132
  externals 53 went at once to a tank under 40% with its own cooldown running (w91 16 of 122), 38 to paladins. At +106 and
  +126 s such a covered dip cost 3 of 36 tanks with the external and 0 of 16 without one.
- **A** 13 of 21 against 18 of 20: p 0.07 (13 of 20: 0.13), against w90 and w91 (34 of 40) 0.06; first tank death before
  +185 s 9 of 21 against 3 of 20, p 0.09: chance is not excluded, w91's A was the best of three. R60's part: the paladin's
  Divine Protection saved to 10 stacks leaves it at critical health more often, so its Divine Shield (below; w90 1, w91 5,
  w93 10 pulls of A and C), two of A's eight wipes; and its turns took 24 of A's 48 externals (w91 14 of 45), so a DK's
  +146 s hold had nothing in 3 of 13 and killed 4 (w91 1 of 10).
- **B** 6 of 24 hard pulls against 4 of 23 (p 0.7), but first tank death p50 +122 → +165 s, and wipes past 20% 6 of
  19 → 1 of 18. **C** 12 of 19 against 8 of 21 (p 0.2), first tank death p50 +186 → +167 s: its two externals are gone by
  +126 s.

**Picked 1: the bear's second late hold.** It opens with nothing. The class triggers spent its other two survival cooldowns:
Frenzied Regeneration 41 of 42 times by +80 s (`medium health`, 3 min), Barkskin on `almost full health` (40.0, 1 min): in
the opening of 9 of 35 such holds (23 dead: B 14 of 17, C 9 of 18). B uld23 (`603_144`) +167.8: eight swings in 5.5 s, 11-21k
each, Barkskin and Hand of Sacrifice on. Replaying w93's 20 deaths with nothing of its own (Barkskin's 20% for 12 s, 3% a
second for 10 s): 11 bears alive at the moment they died, at 2-64%. Frenzied Regeneration heals 18k a cast.

**Picked 2: the paladin tank's Divine Shield.** Class `critical health` (rel 90) casts it while it holds Thorim; he leaves an
immune victim: A uld10 (`603_145`) +115.0 at 24%, he goes to the DK struck 8 s before at 34%, three times by +123.0
(`--flips`); the DK opens Icebound Fortitude and Vampiric Blood in 8 s, has neither at +147.7, dies at +159.1: wiped. In
w93's 40 A and C pulls 9 such casts, 6 onto a struck tank: 3 kills, the other 31 pulls 22; w90-93 5 of 15 against 69 of
105 (p 0.02). Forbearance also ends its Divine Protection.

**Classification:** both bugs: R54 Q1 ("opens on its longest ready survival cooldown, saved till then") and R57 Q1 ("tank
big cooldowns blocked outside a late hold's opener") mean these three too; my reading.

**Fix** (Thorim files only):
- `HOLD_FALLBACKS`: a taker with none of the six ready opens on Barkskin and Frenzied Regeneration, both (latched when none
  is left); they are no cover for the external (`ThorimLateHoldOpenerFor`, `holdCovered` unchanged).
- `thorim late hold cooldown hold` also holds `frenzied regeneration` and `divine shield`; `thorim late hold barkskin hold`
  from 5 stacks (~+76 s), so it is back by +146 s.
- A human bear's call names the first of them ready (`ThorimLateHoldCallFor`).
- Reader: `--flips`; `--lateholds` and `--holds` show the two, and count Divine Shield and Frenzied Regeneration spent
  outside; tests; boss doc § Late holds, § What a trace answers.
10 and 25, both modes; nothing presses a real player's buttons.

**Next window should show** (`--lateholds`, `--flips`):
- Bears' second late holds opened on Barkskin and Frenzied Regeneration in nearly all (w93 Barkskin 9 of 35, the other 0),
  neither spent outside from +76 s; dead in that hold under 14 of 35 (23), first tank death p50 B after +175 s (+165), C
  after +180 (+167).
- `Divine Shield by a tank` 0 with two tanks up, no flip under a shield; no paladin first tank death before +146 s (0 in 40).
- Hard-mode kills: A back to 8 of 10, C over 7 of 10, B over 4 of 10. Barkskin off the +106 s hold: first deaths in it
  still A 1, B 3, C 1 or fewer.

**Seen, not picked:** gauntlet healers dead (six wipes); threat flips from +15 to +85 s onto the struck tank (38 in 64 pulls,
no death); boomkins Innervate themselves (B 17, A 11) while B's priests sit at 5%; Divine Sacrifice (Divine Guardian, 20%
for 6 s) spent on class triggers; warriors cast Enraged Regeneration 4 times in 24 pulls.

**Questions:** R61 Q1, R60 Q1 with w93's numbers (State). **Shared code touched:** none.

## Round 62 (no new pulls; window 93 jobs 2 and 5 as baseline, build 59d5574f9)

**Data:** the two w93 reports, its 64 hard-mode traces (w90-91 beside them) through `--lateholds` and the new `--hands`, core
source and Spell.dbc. Scratch `thorim_r62/` (bare holds, readiness, replays, class Hands, swap delay).

**Stop rules:** not polished (A 13, B 6, C 12 of 20+). R61 is merged and not pulled: no verdict.

**Task:** build R61 Q1's answer (option 1). **Bare hold** = a late hold of a bear, DK or warrior with none of the six in
its opening: w93 63 to the first tank death (A 13, B 18, C 32), holder dead in 38 (A 7, B 14, C 17), at p50 8 s. Class
triggers put 15 Hands on them, all but one by an unshielded damage dealer, at p50 8% health.

**What the question missed: Avenging Wrath locks the shield.** `spell_pal_immunities` refuses Divine Shield under 61987, the
30 s marker Avenging Wrath leaves; damage dealers cast their second at +120-140 s, so at +146 s both of B's and C's were
locked in nearly every pull. Of w93's 60 bare holds over 2.5 s one could shield in 31 (A 7 of 13, B 7 of 17, C 17 of 30),
but for the marker in 56 (10, 17, 29). Mana never the limit (36%+).

**Rules checked in the core:** the Hand moves 30% (DBC) of what is left after Pain Suppression and the rest, so it
multiplies with the healer's, for 12 s or until the caster's max health has moved, a shielded caster's share counted and
absorbed (28.5k damage dealer, 49k tank; broken early in 19 of 60). A second caster's Hand replaces the first. 64205 on the
target refuses it. The shield's immunity suppresses its wearer on Thorim's list (`ShouldBeSuppressed`), its cast gives a
buff's threat: it can't pull him. Both are on the GCD, so the Hand lands 1.5 s after the shield.

**Replay** of the 38 deaths with R61's two on the bears (Hand at +2.5 s, 28.5k): alive where they died A 4 of 7, B 12 of 14,
C 10 of 17, against 0, 7, 8 with R61 alone; at +1 s 6, 11, 12; the waiting tank's at +0.8 s 6, -, 12.

**Fix** (Thorim files only; `Jobs/ThorimHands.*`, doc § Late holds):
- Every 250 ms elect `thorim.hand`: shielded damage dealer (6 s left), one that can shield and pay both, else a waiting
  paladin tank at 60%+ (a 3 s spike moves 18k of its 49k) with the strike 12 s+ off, so it is healed before it takes him.
  Bot paladins that don't heal only; a human's own Hand counts as the one running, a human holder gets it. Nothing under
  Berserk, on a holder struck under 2 s ago (the swap is coming), under 64205; no shield 2 s before a strike.
- One at a time: waits for a running Hand; the healers' election skips Hand of Sacrifice while one runs or is on its way
  (first 5 s), then takes it; `thorim hand party hold` keeps class Hands off meanwhile.
- `thorim hand wrath hold`: with two tanks up, from 5 stacks, once a tank but a paladin has none ready, one damage dealer
  (`thorim.handreserve`) keeps Avenging Wrath and the class Hand until he has cast. Costs at most one Avenging Wrath (~0.1%
  of Thorim) of one paladin. My reading of "casts Divine Shield first": without it B has no shield at +146 s.
- Row at `ACTION_EMERGENCY + 4`, over the Flash of Light a shielded paladin under 80% casts at 89.
- Reader: `--hands`; `--lateholds` counts a non-healer's Hand no longer as an external; tests; boss doc.
10 and 25, both modes, the same code with a real player.

**Next window should show** (`--hands`, to the first tank death; R61 comes in the same window):
- A Hand on 8 of 10 bare holds (w93 15 of 63), from a shielded damage dealer in most (0), p50 under +3.5 s; waiting tanks'
  few, in A and C only. Casters dead within 13 s: 2 or fewer. Shields with no Hand: 1 in 10 or fewer.
- Holder dead in a bare hold with a Hand under 35% (w93 all bare holds 60%); DK's third hold in A included.
- `thorim.handreserve` in every pull with a bare hold; Avenging Wraths by damage dealers from 5 stacks down from A 19, B 40,
  C 35 by about one in a pull of B and C; Thorim's health per second to the first tank death not below w93's.
- Kills as R61's round says; B's over 6 of 20 first.

**Seen, not picked:** gauntlet healers dead; class `protect party member` Hands at under 10%, unshielded, outside bare holds
(of 64 in w90-93's 185 pulls from +76 s 18 were on a covered holder; 21 of the 64 holders died within 5 s).

**Questions:** none. **Shared code touched:** none.

## Round 63 (window 97 jobs 3 and 7: build a0e2d1def, R62; window 96 jobs 2 and 6: R61)

**Data:** `window97-thorim-25n-job3.md` and `-job7.md`, `window96-thorim-25n-job2.md` and `-job6.md` (the prompt's
window 96 path, `-job3.md`, doesn't exist), all 127 traces with w90, w91 and w93 as baselines. Scratch `thorim_r63/`
(per-pull dataset, hold replays, strikes, mana, cones, the opening by 5 s). Six pools were re-geared between w95 and
w96: every figure set against w93 below leaves them out in all three windows.

**Stop rules:** A passes (17 of 20), B and C don't. Not stuck: R61's and R62's targets are gone, the tail is new.

**R61 verdict: held** (w93 / w96 / w97). Bears' second late hold opened on Barkskin 6 of 28, 18 of 19, 27 of 28, on
Frenzied Regeneration 0, 19, 27; spent outside from 5 stacks 48, 0, 0; tank Divine Shields 9, 0, 0. Dead in that hold 19
of 28, 10 of 19, 14 of 28: the opening alone did not save it. Kept.

**R62 verdict: held, per design** (bare holds to the first tank death, w96 → w97, all pools):
- A Hand A 0 of 7 → 8 of 11, B 1 of 12 → 20 of 24, C 1 of 17 → 23 of 23; 47 of 51 from a shielded damage dealer, p50
  +2.3 s; casters dead within 13 s 2 of 51; shields without a Hand 3 of 50. Holder dead with one A 3 of 8, B 13 of 20, C
  9 of 23 (49%, target 35%), without one 23 of 34 in w96.
- w93 / w96 / w97: Avenging Wraths a pull from 5 stacks A 0.9, 0.9, 0.9, B 1.7, 1.5, 1.2, C 1.9, 1.9, 1.5; Thorim's health
  a second to the first tank death A .485, .486, .502, B .495, .462, .488, C .483, .474, .482: nothing lost. First tank
  death p50 A 191, 188, 194, B 163, 160, 182, C 167, 170, 187 s; in late holds p50 A 11, 17, 13, B 14, 14, 16, C 7, 17,
  18 s in. Nothing to back out.

**Deaths** (65 pulls): Thorim melee 676, Lightning Charge 101, Chain Lightning 99, Strike 61, Volley 43, Blizzard 26.

**Picked (B and C): the bare tail.** Barkskin, Frenzied Regeneration, the Hand and the external all go up in a hold's
first 3 s and last 8-12 s (the Hand p50 9: its caster's 28.5k runs out). The 34 such bear holds of B and C: 16 dead, all
13.6-20.6 s in, none before. Bug: R54 Q1 and R61 Q1 mean the tank covered through its hold. Replayed hit by hit on
w97's: a second Hand as the first breaks B 12 → 7 dead of 16, C 5 → 0 of 18, B's holds without those two 3 → 0 of 7; one
Hand later 0-3 better; the external after the Hand instead of with it B 14 → 12 of 17, w93 C 4 → 1 of 8, never worse.
The second damage dealer could shield in 16 of 41 holds at +12 s, 8 more but for Avenging Wrath's marker. It leaves the
+186 s bare hold without one: bears died there in 4 of 4 with it.
**Picked 2 (B): the healers' mana.** Two or more at 3% or less at 15 of 22 first tank deaths; B's balance druid casts
Innervate on itself at 40% (23 of 41 pulls) or never, though it sits at p50 52-74% to the end. A and C have a cat that
gives one.
**Picked 3 (C, A): Divine Protection locked.** Paladin tanks cast their second Avenging Wrath at +180-185 s; its 30 s
marker refused Divine Protection in 11 of 26 holds due to open (A 5, C 6), 4 died (C 3). R62 saw this for damage dealers
only.
**Picked 4 (all): Heroism at +6.2 s p50**, before the 9 corridor damage dealers reach him (melee +11.6 s, ranged land
+16.8 s): he loses 0.11 %/s to +10 s, 0.38 to +20, then 0.6. 11 s later is worth ~0.8% (regression over 303 pulls with
his health at +10 s: 0.05% a second, ± 0.05), and takes its wider chain hop off the +12 s chain. Nine wipes ended at
1.3% or less. All four bugs in my reading: the intent is in the answers above and the burst gate's. R61 Q1 says "one of
them casts it": the second paladin in the same hold, and kept off Avenging Wrath too, is my reading.

**Fix** (Thorim files only):
- `ThorimHands`: `handAgainDone`, a second Hand from a damage dealer only, `thorim.handreserve2` (a second damage dealer
  kept off Avenging Wrath: about 0.1% of Thorim more); `ThorimHandOnHolder` counts 5 s from the election, and
  `ExternalDue`'s bare branch waits for it (under 40% still at once).
- `thorim innervate action` (`ACTION_HIGH + 9`, the class node's rank), `thorim innervate hold`.
- `thorim late hold wrath hold` (Tank): from 5 stacks with two tanks up while Divine Protection is ready.
- `thorim lust hold`: while a corridor ranged damage dealer is alive above the floor line, 25 s at most.
- Reader: `--innervates`; second Hands, deaths past 12 s, paladins under their marker, Heroism against the landing;
  tests; boss doc § Late holds, § The opening, § Somebody has to hold the boss, § Known gaps, § What a trace answers.
10 and 25, both modes, the same code with a real player (a human healer gets the Innervate, a human holder the Hands; a
human shaman's Heroism is his own).

**Next window should show:**
- `--hands`: a second Hand in half of B's and C's bare holds (0), holder dead past 12 s B under 6 of 20 (12), C under 3
  of 23 (6); `--lateholds` deaths past 12 s falling, first tank death p50 B past +187, C past +195.
- `--innervates`: one on a healer by a ranged damage dealer in nearly every B and A pull at ~+90-120 s, none on itself;
  B's first tank deaths with two healers at 3% mana or less under half (15 of 22).
- paladins due under Avenging Wrath's marker 0 (11 of 26); Heroism p50 ~+18.5 s, as the last corridor ranged damage
  dealer lands (p50 +18.3), never past +26; his health at +60 s 0.5-0.8% lower, opening chain deaths under lust (10 in
  119) to 0.
- Kills: C 16 of 20, B 10+ of 20, A still 8 of 10.

**Seen, not picked:** a paladin tank's own Lay on Hands (Forbearance) cost its Divine Protection once; Chain Lightning
through the waiting ranged.

**Questions:** R63 Q1, Q2 (State). **Shared code touched:** none.

## Round 64 (the user's manual raid of 2026-12-01 on fork `5288814be`; w106 after the merge as baseline)

**Data:** `603_1_thorim_1796134889` (P1, wipe), `…1796137611` (P2, stopped in normal mode), `…1796137978` (P3, kill), a
real player (Deathsong, melee) in each; window 106's report (15 bot-only pulls, `891b80df7`). Scratch `thorim_r64/`.
**Deaths:** P1 31 (Thorim melee 20, Lightning Charge 8, Chain Lightning 2, Volley 1; first tank +188.6 s), P2 1, P3 3
(Lightning Charge 2, Frostbolt 1). **After the merge:** w106 (State, Compositions) shows nothing the merge broke.
**R63, where shown:** Innervates on a healer by a ranged damage dealer (P1, P3); Heroism +18.9 s with the corridor's
ranged down +18.4 (P3) — held. P1's one bare hold (+187.5 s): the elected paladin cast no Hand, the holder died 1.1 s
later; seen once.

**The notes, all built** (none left a real choice open):
1. *Off-tank didn't use the lever* (P2). A player at the gate leads (`HumanInGauntlet`), and the lever was the bot
   leader's (`ThorimLeverWaiting`, `IsThorimLeverDue`, `UpdateThorimGauntletLead`): no bot went. The player cast
   Opening 15.2 s after the last pack mob; Touch → phase 2 167.3 s, normal mode. Fix: `ThorimIsLeverBot` (the leader
   pick without players) waits, casts and latches; the pack seek skips it.
2. *Instant lever.* GO 194264 (lock 1845) opens with 68398 Opening: 10 s, 5 yd, broken by moving or damage; P2's
   player cast it (`cast` row, ct 10000). Bots sent `CMSG_GAMEOBJ_USE`: the gate opened 0.0-0.7 s after the last pack
   mob in all 17 bot-led pulls (P1, P3, w106). Fix: the lever bot stops and casts 68398 on it; the latch notes the open.
3. *Thorim on Mindflay* (P1). He took Mindflay (ranged, platform hold (2138, −296, 438.2)) at +2.8 s and walked to
   (2219, −290) in the corridor, 115 yd off the tank spot, for 24 s while `ThorimBalconyHoldSpot` kept the priest up.
   Fix: the hold releases Thorim's victim (`thorim.openingreleased`), which jumps down. His first victim up there was a
   melee or tank (no hold) in 70 of 72 bot pulls.
4. *Polymorph in phase 2.* P3: two mages cast 38 on one Dark Rune Warbringer from +7 to +54 s (P2 2). Fix:
   `thorim phase 2 cc hold` (Role::Any, the class `cc` casts). Phase 1's 9-24 a pull stay: the note names phase 2.
5. *Squad ready at the gate.* Its damage dealers reached 12 yd of the gate 2.8-8.1 s after it opened (P1, P3), 3.4-7.4
   in w106: the 10 s cast now covers that walk. Leaving the pack earlier would slow its last kills; nothing more built.
6. *Smash dodge across the room.* 62465: 10 yd round each bunny plus reach (11.3 yd 2D max over 605 hits). Innermost
   bunnies x 2222.06 (Left Hand) and 2234.95 (Right Hand): the centre line takes both, so the least step ends at x ≥
   2234.56 or ≤ 2222.45. The lanes sat at x 2237-2242 / 2212-2219 (swap 23-30 yd) and the dodge ran until a lane
   radius. Fix: `ThorimClearOfRunicSmash` (x past the row by 10 + reach + 1) gates the dodge; waypoints 0-5 move onto
   their own row's inner bunny column, x 2235.4 / 2221.6 (swap ~14 yd); the last pair stays.

**Cost:** the cast holds the gauntlet ~5-10 s (the leader used to move 0.1-1.9 s after the open, the squad 3-8 s
behind). w106's Touch → phase 2 margins: −7.5 to 29.1 s, p50 14.5; its 1.3, 6.9 and 8.3 s pulls would likely go normal.
The note asks for the use time, so it is built as asked.

**Fix** (Thorim files only): ThorimGauntlet.cpp/.h, ThorimActions.cpp, ThorimStartPack.cpp, ThorimOpening.cpp,
ThorimColossus.cpp, ThorimCommon.cpp/.h, ThorimState.cpp/.h (`ThorimNoteLeverPulled` gone), ThorimDefinition.cpp.
Reader: `--gauntlet` Opening casts and the squad at the gate, `--highvictim`, `--cc`; tests; boss doc. 10 and 25, both
modes, one code path with a real player (he only takes the lead; the lever stays a bot's).

**Points to navprobe** (lane waypoints 0-5; z 412.17548 for 0-1, 412.1348 for 2-5, right 2 at 412.13434; each on the x
of a hand bunny column, bunnies every ~14 yd of y):
- left: (2235.4, −265.08844), (2235.4, −275.81122), (2235.4, −294.62448), (2235.4, −310.15308), (2235.4, −318.66003),
  (2235.4, −329.0533)
- right: (2221.6, −264.77167), (2221.6, −275.85248), (2221.6, −295.01193), (2221.6, −307.44992), (2221.6, −318.20795),
  (2221.6, −328.0144)

**Next window should show:** `--gauntlet` an Opening by the gauntlet tank 0-5 s after the last pack mob, the gate ~10 s
later with 9 of 9 damage dealers within 12 yd; Touch → phase 2 p50 within ~10 s of w106's 135.5; `--runicsmash` hits
and deaths no higher than w106's; `--highvictim` longest under 5 s; `--cc` phase 2 at 0.

**Questions:** none new; R63 Q1 and Q2 stay agreed and unbuilt (State). **Shared code touched:** none.

## Round 65 (window 107: 30 pulls on R64, 10 a pool; w106 as baseline)

**Data:** `w107-thorim.md`, the per-pull reader output `v107/thorim/`, traces `603_208`-`603_237` (`--gauntlet`,
`--runicsmash`, `--highvictim`, `--cc`, the new `--corridor`), w106's 15 to compare. Scratch `thorim_r65/`.
**Deaths a pull:** Thorim melee 6.5, Chain Lightning 1.8, Lightning Charge 1.1, Unbalancing Strike 0.6, Volley 0.5,
Blizzard 0.4. Hard-mode clean kills A 6, B 1, C 1 of 10; 7 pulls went normal mode, all clean kills.

**R64 verdict, held:** Opening by the gauntlet tank 0.1-0.7 s after the last pack mob in 30 of 30, the gate 10.2-10.8 s
after it; damage dealers within 12 yd at the open p50 5 of 9 (expected 9), the rest in 0.4-1.7 s. `--runicsmash` 96
hits (3.2 a pull, w106 7.7), 1 death; `--highvictim` over 5 s in 2; `--cc` phase 2 0. The cost: Touch → phase 2 p50
149.3 s (135.5), normal mode 7 of 30 (1 of 15).

**Where the time went** (p50 from the gate's opening, w107 / w106): to pack 1 12.7 / 15.5, pack 1 16.1 / 16.0, to pack
2 6.7 / 5.1, pack 2 17.8 / 14.8, to the Colossus 10.9 / 12.0, Colossus 20.2 / 19.5, Giant 28.5 / ~27, Giant to phase 2
20.8 / 22.5; gate to phase 2 158.8 / 155.3. So ~10 s of the 14 is the cast (kept, the user's note) and the rest has to
come out of the corridor. The packs die at ~31-35k/s against the Colossus's 53-55k/s, damage dealers on the move 43% of
a pack fight against ~10% on him. Ruled out: Acolyte heals (0.3 landed a pull, kicks work); an earlier cast (the lever
unlocks only at the 6th pack death, core `_trashCounter >= 6`); walk speed; the balcony.

**Picked: melee ping-pong across the smash line in the pack fights.** `--corridor`: 109 short re-dodges (under 8 yd) a
pull, p50 88.5, 26-279, nearly all melee (w106 2.5). The move before them over the window: `set behind` 1,899,
`reach melee` 1,377, ending short of the line in 99.8%. 603_234: Uldmas, Uldmaw, Uldmat `reach melee` to (2224.34,
−284.68), 1.89 yd inside the line, at 0:49.8, 0:50.1, 0:50.3, each dodged back to x 2221.6 within 1.1 s, Uldmas again at
0:51.6. Root cause: R64 put waypoints 0-5 0.84 yd past the line (`ThorimCommon.cpp:26`); the tank holds its pack 0-1 yd
past it (82% of rows), the mobs 0-3 yd toward the centre, so 65% (p50, 33-97%) of the tank-held pack mob rows sit in
the band both smashes reach, and every melee walk to them crosses the line that `IsThorimRunicSmashDodgeDue`
(`ThorimColossus.cpp:229`) pulls them back over. Pulls with few re-dodges fight both packs in ~26 s, with many 37-52 s.

**Fix** (Thorim files only):
- `thorim runic smash behind hold` (any role, `Family::SetBehind`) while the latch is armed (`ThorimDefinition.cpp:252`).
- `thorim runic smash reach hold` (non-tanks, `Family::Reach`): a melee bot clear of the line keeps out of a reach whose
  stop (melee distance plus both reaches from its target) is short of it (`ThorimRunicSmashReachHeld`).
- A tank with a living gauntlet mob on it dodges only under 2 yd past the line, to 4 yd past it at the waypoint's y, cut at
  walls by `CheckCollisionAndGetValidCoords` from the waypoint, else the waypoint (`ThorimRunicSmashDodgeSpot`), so its
  mobs follow it out of the band. `MoveToLaneSpot` split from `MoveToGauntletWaypoint`, same move.
- Reader `--corridor` with tests; boss doc (Runic Colossus, What a trace answers). 10 and 25, both modes, one code path
  with or without a player in the squad.

**Points to navprobe** (the tank spot at reach 1.5, between R64's lanes and the old ones at 2237-2242 / 2212-2219): x
2238.56 left, 2218.45 right, at each lane waypoint 0-5's y. Navprobed (orchestrator): 11 of 12 on the mesh
(distToPoly 0.04-0.08); left 2 (y −294.62) is 1.04 yd off it, the mesh ending near x 2237.2 there (2.6 yd past the smash
line), where the dodge's raycast clips the spot.

**Next window should show:** `--corridor` melee short re-dodges under ~15 a pull (109), tank-held guard rows in the
band under ~25% (p50 64.5%; the review split the Acolyte out), damage dealers moving under ~25% (43%), both packs
~26-28 s together (33.9), both holds' vetoes above 0; `--runicsmash` hits at most ~3.2 a pull; Touch → phase 2 p50
~141-143 s, normal mode under 3 of 30.

**Seen, not picked:** the Rune Giant at ~38k/s for 28.5 s against the Colossus's 53k/s over 20 s; pulling pack 1 back
out of smash reach (~5 s, pack 1 only; a plan change, after this window's numbers).

**Review: the Acolyte stays in the band.** A caster, it doesn't follow the tank's deeper dodge: `--corridor` puts it
there p50 84.5% (24-100%) of its fight in w107 (603_234: pack 2's at x 2229-2231 for 20 s, healing itself 19 → 85%).
It is the gauntlet's first target (`ThorimTargets.cpp:196`), and melee spent p50 16% (4-33%) of their pack-fight
snapshots clear of the line with it as target and a reach stop inside the band, p50 16.5% more inside the band on it;
under R65's reach hold those become standing idle, the melee kicks on it included. If the packs don't speed up, the
question (a target order change): should melee take a guard the tank holds outside the band while the Acolyte stands
inside it? Recommended: yes, ranged keep it first.

**Questions:** none new; R63 Q1 and Q2 stay agreed and unbuilt (State); the review's Acolyte question above waits for
the window. **Shared code touched:** none.

## Round 66 (window 108: 30 pulls on R65, 10 a pool; w107 as baseline)

**Data:** `w108-thorim.md`, the per-pull reader output `v108/thorim/`, traces `603_184`-`603_215` (`--gauntlet`,
`--corridor`, `--runicsmash`, `--evade`, the new `--ramp`). Scratch `thorim_r66/`.
**Deaths a pull:** Thorim melee 3.5, Lightning Charge 0.8, Chain Lightning 0.7, Unbalancing Strike 0.2, Blizzard 0.2,
Volley 0.2. Hard-mode clean kills A 7, B 0, C 1 of 10; normal mode 14 of 30, C 8 of 10 (all deathless kills); B 4 wipes.

**R65 verdict: held for the guards, not the Acolyte.** Short re-dodges 109 → 7 a pull, `--runicsmash` hits 3.2 → 1.4, no
smash death, pack p50 15.4 / 16.7 s (16.1 / 17.8). But packs over 25 s rose to 8 of 60 (2): A 0, B 0, C 7 in 6 pulls
(the eighth is 603_192's evade below). In each C tail pack melee stood 81-139 bot-seconds past the Acolyte's reach under
the reach hold while it healed itself unkicked (603_196 pack 1: 30 → 66 → 92%, 36.1 s). Touch → phase 2 p50 148.7 s
(149.3), normal mode 14 (7).

**Where the 14 late pulls went** (0.5-43 s past ~151.5 s): mainly a fortified Honor Guard (Q1) in 202, 203, 205, 190,
194 (0.5-5.4 s late); a C Acolyte tail pack in 188, 191, 196, 204, 211, 215 (all but 188 with a fortified guard too);
a corridor guard's evade in 192 (29.1 s; 214 lost 9.3 s and held hard mode by 1 s); two fortified guards in 184 (Giant
44.4 s); a fortified guard and a 28.8 s Colossus in 200.

**Picked 1: melee held off the Acolyte.** It stands at its spawn x ~2227.5, short of both clearance lines, and is the
gauntlet's first target; `ThorimRunicSmashReachHeld` (`ThorimColossus.cpp`) holds melee clear of the line from any reach
ending short of it, and the latch is armed the whole pack fight, so melee never reach it and its kicks go with them.
New `--corridor` count, melee standing off the Acolyte: tail packs 81-139 bot-s, the rest p50 ~8.

**Picked 2: a corridor guard's cannot-reach flag on the gauntlet tank.** `--evade`: 603_192 an Iron Ring Guard at full
health 1.9 yd off Uldkam 0:52.6-1:21.7 (29.1 s) with 11 bots near it targetless, pack 1 39.6 s; 603_214 2.5 yd off
Uldtam, 9.3 s. Both tanks stood on the right lane's deep dodge spot by waypoint 1, (2218.5, −276). The chase sets the
flag on a failed path and clears it only on the next one, which a target standing still never prompts; only the Giant's
flag on the leader was answered (R56).

**Fix** (Thorim files only):
- `ThorimRunicSmashReachHeld` skips the Dark Rune Acolyte (`NPC_DARK_RUNE_ACOLYTE_G`): melee reach it over the line and
  the dodge brings them back, R64's behaviour for it alone.
- Any bot's unreachable step answers a gauntlet mob attacking him past the portcullis below the floor line whose flag
  names him, held 1 s per bot (`ThorimGauntletFlaggingMob`, `ThorimTanks.cpp`; note `thorim.gauntletunreach` per bot,
  was `thorim.giantunreach`); its point stays in the ramp box or the corridor and, with the latch armed, no nearer the
  centre than his dodge allows (`ThorimRunicSmashSpotClear`). The review keyed it on the bot the flag names instead
  of the leader: under a player's lead the bot tank still holds the packs.
- Reader `--ramp` (new) and the `--corridor` standoff count, with tests; boss doc (Runic Colossus, Pets, Known gaps'
  walk to the Giant, What a trace answers). 10 and 25, both modes, one code path with or without a player (a player
  is never moved). No new fixed point to navprobe: the step's point is computed and cut at walls as before.

**Next window should show:** `--corridor` melee standing off the Acolyte under ~10 bot-s a pack, packs over 25 s at most
2 of 60, short re-dodges under ~40 a pull, `--runicsmash` hits at most ~3 a pull; `--evade` no corridor mob on the tank
past ~3 s; Touch → phase 2 p50 ~145 s, hard mode 20+ of 30, C 5+ of 10; `--ramp` unchanged until Q1 is answered.

**Seen, not picked:** followers 2-4 s behind the leader's gather before the Colossus pull; the balcony (first melee
latch to the hit 3.2 s).

**Q1 (a plan change: the ramp adds before the Giant).** The leader takes the upper Iron Honor Guard and the Acolyte
first in all 30 pulls (~7 s after the Colossus dies) and walks on to the Giant with them. In 23 a guard still on him
stood 20-50 yd off the Giant at 52-100% when he engaged, inside Runic Fortification (+100% health, +50% haste): +233k
health p50; ramp adds dead +34.6 s and Giant +52.7 s after the Colossus (p50), against +23.5 / +44.3 s in the 7 where
the adds had turned to melee. Five late pulls missed by 0.5-5.4 s, mainly on that. **Option 1 (recommended):** the
leader stops at the hold spot while a ramp add targets him, the squad kills the adds on him first (the Acolyte, then
his guard), and he pulls the Giant once they are dead, at the latest ~12 s after the last Honor Guard engaged (the
Giant summons another 20 s after it): ~8 s in ~3 of 4 pulls, for a pull ~4 s later. Option 2: keep the walk.

**Questions:** Q1. R65's review question (melee off the Acolyte) is dropped: melee reach it again. **Shared code
touched:** none.

## Round 67 (window 109: 30 pulls on R66, 10 a pool; w108 as baseline)

**Data:** `w109-thorim.md`, the per-pull `--gauntlet --corridor` output `v109/thorim/` (and `v108/`), traces
`603_110`-`603_139` (`--evade`, `--runicsmash`, `--ramp`), `postmortem.py --bot` on each pull's lead. Scratch
`thorim_r67/`. **Deaths a pull:** Thorim melee 6.5, Chain Lightning 1.4, Lightning Charge 1.1, Unbalancing Strike 0.6,
Volley 0.6, Blizzard 0.5, Frostbolt 0.3. Hard-mode clean kills A 5, B 1, C 1; normal mode 10 of 30 (A 1, B 2, C 7), all
kills with 0-2 deaths. B wiped 6 of its 8 hard pulls (w108 4 of 6: the same rate, more of them reached hard mode); A's
two wipes lost two healers to Chain Lightning by +42 s (uld4) or melee and ranged at 3:53 (uld28).

**R66 verdict: held.** Melee standing off the Acolyte ≤ 10 bot-s in 59 of 60 packs (max 13.9); packs over 25 s 1 of
60 (8); pack p50 14.4 / 15.5 s (15.4 / 16.7); `--evade` no corridor mob, only arena Commoners; `--runicsmash` 3.5 hits a
pull (1.4), no death, 11 of them one landing in 603_115; Touch → phase 2 p50 144.4 s (148.7), hard mode 20 of 30 (16),
C 3 of 10 (5+ expected).
**The re-dodges are R66's.** Short re-dodges p50 31 a pull (7), max 165; the move before them is `reach melee` in
93% (1,111 of 1,194): melee reach the Acolyte inside the band and the dodge takes them back, as R66 meant.
603_115's cat: `reach melee` to (2224.7, −291.9), 2.3 yd inside the line, dodged to (2221.6, −295.0) every ~0.7 s from
1:03.8 to 1:09.8. Pulls with 30+ have both packs p50 32.1 s against 27.7, mostly C (five melee in its squad, A and B
four), but long packs also collect more of them.

**Where the 10 late pulls went** (3-58 s past 150 s): an early Runic Barrier on the Colossus in 6. Scratch
`colossus.py`: without it he dies in 16.4-19.2 s; landing +9.0-11.4 s in at 50-68% he takes 27.9-32.2 s (115, 118,
119, 126, 133, 134, 138; 119 still made hard mode); core `EVENT_RC_RUNIC_BARRIER` 10-24 s after the engage, -51%
damage, no dispel. Then a fortified guard at the Giant (17 of 30, Giant dead +53.7 s after the Colossus against +44.7; 131's
Giant 46.6 s), and 603_123 (below, 58.5 s late).

**Picked: the lead's Colossus walk against the smash dodge** (603_123, uld27 C). Pack 2 died at 1:35.0 and the lead
(Ulecab, bear) engaged the Colossus at 2:28.4, 53.4 s later (others 5.3-15.7 s): 19 lead walks and 17 smash dodges.
At 1:23.2, mid-pack, `ThorimGauntletLeaderFighting` read false for a moment and the lead step walked him to the pull
line (2237.2, −360.5), so `AdvanceThorimGauntletLead` (`ThorimGauntlet.cpp:374`) set `leadNext` 7; `reach melee`
took him back to the pack at y −324..−345. Once it died, `ThorimGauntletLeadColossus` (`:438`) walked him straight at
the 29 yd stop, (2232.07, −357.36), then (2224.06, −356.41) once the right lane turned safe: both inside the band.
Still within waypoint 5's 10 yd radius, `IsThorimRunicSmashDodgeDue` (`ThorimColossus.cpp:229`) sent him back to it,
(2235.4, −329.05) / (2221.6, −328.01): y −329 ↔ −338 every ~2.5 s until he slipped past y −338 at 2:22. The lead
planned a leg across the hazard the dodge owns. Seen once in 60 pulls (w108-w109); the others' leads dodged 0-3 times.

**Fix** (Thorim files only): `ThorimLeadShortOfPullLine` — while the smash latch is armed, a lead past the last
waypoint but north of its 2 yd radius walks the safe lane to that waypoint first (`ThorimGauntletLeadStep`), and
`ThorimGauntletLeadColossus` waits until he is there. Both lanes' pull-line waypoints stand clear of the band, so the
leg never crosses it. Reader: `--gauntlet` prints the Colossus engage after the last corridor pack with the bot lead's
walks and smash dodges (tests). Boss doc: the Walk paragraph, What a trace answers. 10 and 25, both modes; a player
leading is never moved (the lead step is the bot lead's only). No new coordinate.

**Next window should show:** `--gauntlet` the Colossus engaged ≤ ~16 s after the last corridor pack in every pull,
the lead's smash dodges ≤ 3; the rest as w109 (Barrier RNG and Q1 set the late pulls).

**Seen, not picked:** the Acolyte re-dodges (a dodge only during the cast for melee on it, or melee on a guard outside
the band, would be plan changes; packs are the fastest yet); the Giant → phase 2 walk, p50 21.1 s, is ~185 yd of
travel (doors +6-9 s, `BALCONY_4` ~+16-18 s, the first hit from 25-33 yd); only a plan change cuts it (fighting
him where he stands, against the user's walk-down, or leaving before he dies).

**Questions:** none new; R66 Q1 stays open (State). **Shared code touched:** none.

## Round 68 (window 110: 30 pulls on R66's second build, 10 a pool; R67 is in window 111)

**Data:** `w110-thorim.md`, the per-pull `--gauntlet --corridor` output `v110/thorim/`, traces `603_116`-`603_145`
(`--ramp` on all 30, the `cast` rows of Hamstring 48639); core `boss_thorim.cpp`. Scratch `thorim_r68/`.
**Deaths a pull:** Thorim melee 6.0, Chain Lightning 1.0, Lightning Charge 0.9, Unbalancing Strike 0.4, Volley 0.4,
Blizzard 0.4, Frostbolt 0.2. Hard-mode clean kills A 5, B 4, C 2; hard mode 22 (A 8, B 9, C 5); normal mode 8
(A 2, B 1, C 5), kills with 0-2 deaths; hard wipes B 4, C 3, A 1.

**R67 verdict:** none yet; window 111 tests it. Baseline on R66 code: the Colossus engaged 4.7-16.9 s (p50 10.2)
after the last corridor pack, the lead's smash dodges on that walk 0-2.
**R66, second build: held.** Pack p50 15.2 s (w109 14.4 / 15.5), packs over 25 s 4 of 60 (1; 603_125's first
51.4 s, 603_122's 33.0 s), short re-dodges p50 26 a pull (31), Touch → phase 2 p50 146.0 s (144.4), hard mode 22
(20).

**Where the 8 late pulls went** (0.3-43 s past ~151.5 s): a fortified Honor Guard in 6 (116, 121, 127, 130, 138,
139), the only cause in 127 (0.3 s) and 138 (two guards, 2.5 s); a 24.7-35.6 s Colossus in 116, 121, 122, 130; a
corridor pack over 25 s in 122, 125, 139.

**Built: the user's answer to R66 Q1, option 1.** The ramp now (`--ramp`, all 30): the upper guard and the Acolyte take
the leader together 6.1-12.9 s after the Colossus dies (the foot guard earlier, on a melee in 9); he crosses the
hold spot 2.9-3.7 s later and the Giant engages 4.7-5.4 s after that, with the leader ~21 yd off him
(his aggro), 8.2-9.0 s after the last guard engaged. Fortified in 20 of 30 (two guards in 6, +232k p50); the
Giant dead +52.3 s after the Colossus in those against +45.0 s in the other 10 (p50), ramp adds dead +33.3 s. Core:
each Iron Honor Guard's `JustEngagedWith` sends `ACTION_IRON_HONOR_DIED` (`boss_thorim.cpp:1285-1286`), which
reschedules the Giant's summon to 20 s (`:1488-1489`); it then summons every 10 s (`:1512-1516`), and only his
engage cancels it (`:1463-1466`). Hamstring 48639 (−60% speed, 5 s; the guard's `EVENT_IH_GUARD_HAMSTRING`, 9 s
after its engage, every 9 s) hit the walking leader at +8.7-9.0 s after the last guard engaged in 17 of 30.

**Fix** (Thorim files only): the bot leader's tick (`UpdateThorimRampHold`, `ThorimGauntlet.cpp`) records each Iron
Honor Guard's first sight in combat (grid scan every 250 ms from the Colossus approach) and, once the Colossus doors
are open and the Giant is idle, latches every ramp add (Iron Honor Guard or gauntlet Acolyte) whose victim is him;
the Giant's own summons, by summoner, count for neither. `thorim.ramphold`: 1 while one of them lives and the
last guard engaged under 11 s ago (`ULDUAR_THORIM_RAMP_HOLD_CAP_MS`), 2 once they are dead, 3 at the cap; 2 and 3
stick. While 1, `ThorimGauntletLeadRuneGiant` holds and `ThorimGauntletRampHold` walks him to
`ULDUAR_THORIM_RUNE_GIANT_HOLD_SPOT` (also when within 3 yd but still on the Giant walk, whose combat booking it
lowers as the Giant hold does); the squad's picker already takes Acolytes first, then the nearest guard. Cap:
11 + 5.4 s walk + ~1.8 s of a Hamstring landing at +9 s + tick lag ≈ 18.7 s, under the 20 s; a second guard's
Hamstring on the walk (both guards on him) can still reach ~20 s. Reader `--ramp`: the hold's span and end, and the
Giant's engage after the last guard's (tests). Boss doc: the Walk paragraph, What a trace answers. 10 and 25 (the
core spawns the same ramp in both), both modes; a player leading is never held (bot leader only). The hold spot is
the existing Giant hold spot: no new coordinate.

**Next window should show** (on R67 + R68): `--ramp` a hold in each pull where an add took the leader, ending
with its adds dead or at the cap; the Giant engaged ≤ ~18.5 s after the last guard engaged and summoned by the
Giant 0 in every pull (any summon: lower the cap to 9-10 s); Runic Fortification on at most one add, health
well under +232k; the Giant dead p50 ≤ ~47 s after the Colossus (51.2); fewer late pulls from the ramp.

**Questions:** none new. **Shared code touched:** none.
