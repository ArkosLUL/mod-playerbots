# Polish history: Yogg-Saron

## Round 1 (2026-11-22, window 7 build 61011f323 + DC 5443dbc; window 6)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 61011f323 --pulls 10`: one valid pull per pool
in window 7, plus window 6's one pull (the baseline). All 0 humans.

| Window | Pool | Run | Trace | Out | Deaths (31 each) |
|---|---|---|---|---|---|
| 6 | uld2 | `tr-20261121-221348-2` | `603_1_yogg-saron_1795299352` | wipe 3:08, phase 1 | Dark Volley 28, Guardian melee 3 |
| 7 | uld3 | `tr-20261122-102849-36` | `603_36_yogg-saron_1795343390` | wipe 3:03, phase 1 | Dark Volley 29, Guardian melee 2 |
| 7 | uld1 | `tr-20261122-103813-40` | `603_40_yogg-saron_1795343955` | wipe 3:24, phase 1 | Dark Volley 24, Guardian melee 7 |
| 7 | uld2 | `tr-20261122-104055-41` | `603_41_yogg-saron_1795344116` | wipe 4:15, phase 2 from 3:48 | Dark Volley 19, Shadow Nova 8 (one through Hand of Sacrifice), Sara's Blessing 2 (both tanks), Guardian melee 2 |

Not counted: uld1 `tr-20261122-103251-37` (`603_37_…`), same picture (raid at 84 yd for ~2:20, 32 deaths to
Dark Volley), flagged `no-combat` because the combat engine never ran.

**Stop rules.** No kill; first round.

**Picked: nothing walks the raid into the room** (all 124 deaths). The raid stood at DC's start, 84 yd out, for
the first ~2 minutes of every pull (`raidpos`: every healer, ranged and melee at 84 yd from 0:10 to 1:55-2:09).
No healer, ranged or melee bot issued a single move before 1:55-2:09 (first accepted move rows: heal
`reach party member to heal` at 1:55-2:07, ranged `reach spell` 1:57-2:09); only the tanks stepped, `tank face`
toward Guardians at 75-81 yd. Meanwhile Sara's timer kept spawning (7 Guardians by 2:00), each walking to a tank
at 72-80 yd and losing ~0.4%/s; no Guardian died before the raid entered (0 in uld1 and uld3 all phase 1, 2 in
window 6). In uld1 84 of 92 taunt attempts failed, nearly all aimed past their 30 yd. Around 1:50 a tank chased a Guardian into
the room (`reach melee` to 38 yd at 1:47.6), died to the pile, the healers followed it in to heal, ranged
followed on `reach spell`, and 7-9 Guardians casting Dark Volley (35 yd, every 8 s) wiped the raid in 30-60 s.
uld2 entered at 2:10, killed 12 Guardians, reached phase 2 and still wiped.

Root cause: phase 1 positioning waits for the room (`YoggSaronInPhase1Room`, 69.3 yd) because a human leads the
raid in. Under the DC driver (master, not in the group, parked) nobody does. The station trigger returned false
past 69.3 yd (`UldTriggers_YoggSaron.cpp:246` before the fix), the leash likewise and also waited for a
Guardian in sight (`:146-147`), the walk guard stood down outside the room (`UldMultipliers_YoggSaron.cpp:371`),
and the phase 1 focus is only picked inside it (`UldEncounter_YoggSaron.cpp:3521`), so dps had no target. Lane L's research assumed "bots walk in from 72-96 yd themselves";
they do not.

Bug, not a plan change: the strategy's phase 1 positions are unchanged, only who starts the walk. Fix
(`UldEncounter_YoggSaron.h/.cpp`, `UldTriggers_YoggSaron.cpp`, `UldMultipliers_YoggSaron.cpp`):
`YoggSaronBotLedRaid` is true while no real player is in the raid group on the instance (as Thorim's bot-led
gauntlet). `YoggSaronInPhase1Approach` is the room, or for a bot-led raid anything out to
`ULDUAR_YOGG_SARON_P1_DOOR_RADIUS` 90 yd (Sara's start radius; DC's drop and wipe revive sit at 114). The station
trigger, the leash and the phase 1 walk guard use it, and a bot-led raid's leash skips the Guardian test, so
ranged and healers walk to the station and melee and tanks to the middle at the pull, with the existing cloud
walk guard holding a line a cloud will cross. A player-led raid is unchanged. Probes: `yogg.p1station` and
`yogg.p1leash` read `door` for a walk begun outside the room. Holds for 10 and 25 and any Keeper count: same room,
same start.

**Next window should show:** in `--phases`, `inside the room after the pull` with every role's median under
~0:20 and nobody `never inside`; `station re-issues` and `yogg.p1leash` with `door` rows; `moves begun outside the
room` marked as the bot-led walk in; Guardian deaths starting before 1:00 and Dark Volley no longer the bulk of
deaths. Then the real phase 1 shows: nova deaths, Guardians woken on the walk in (`CLOUD SPAWNS`, orbits 3-6
with a raider at the mark), taunts out of reach.

**Seen, not picked.** `batch.py` without `--strict` crashes on a `no-combat` trace (`KeyError: 'no-combat'` in
`show_rows`, `FLAG` lacks the key): shared tool. In uld2 both tanks died to Sara's Blessing ticks (2:03, 3:52).

## Round 2 (2026-11-22, window 9 build 1b45df985 + DC 2ce3824)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 1b45df985 --pulls 10`: one pull per pool, 0 humans,
binary 13:10 UTC (holds round 1). Read with `postmortem.py`, `yogg_saron.py --phases --portals --brain --tentacles
--sanity` and scratch scripts over the snapshots (per-wave room clear, per-bot moves and casts after the door).

| Pool | Run | Trace | Out | Phase 1 | Phase 2 | Deaths |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261122-134059-16` | `603_16_yogg-saron_1795354916` | wipe 14:42 | 162 s | 685 s, 8 waves, Brain 100 → 37.1% | 33 |
| uld2 | `tr-20261122-134601-17` | `603_17_yogg-saron_1795355217` | wipe 13:33 | 151 s | 673 s, 8 waves, Brain 100 → 46.6% | 32 |
| uld3 | `tr-20261122-135323-18` | `603_18_yogg-saron_1795355660` | wipe 12:44 | 148 s | 628 s, 7 waves, Brain 100 → 58.9% | 32 |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 1, Sara's Blessing 1; phase 2 Corruptor (Draining Poison, Curse of Doom) 15, Squeeze 8,
  Crusher 3, Insane caught below 3, Laughing Skull 1, Psychosis 1.
- uld2: phase 1 Shadow Nova 3 (one through Hand of Sacrifice); phase 2 Corruptor 11, Squeeze 9, Death Ray 3,
  Crusher 2, Insane 2, Brain Link 1, Psychosis 1.
- uld3: phase 1 Shadow Nova 3; phase 2 Corruptor 10, Squeeze 6, Insane 5, Laughing Skull 2, charmed raider 2,
  Crusher 1, Death Ray 1, Deathsworn Zealot 1, Psychosis 1.

Phase 2 cost one death a pull up to 8:17-9:43; the rest died from there to 14:06, waves 5-8.

**Verdict on round 1: fixed.** Every role was inside the room at a median 0:02.1-0:02.8 (`--phases` `inside the room
after the pull`), nobody `never inside`; 75 phase 1 moves a pull begun outside the room, all the station and leash
walk in. Dark Volley deaths 19-29 a pull → 0, phase 1 deaths 31 → 2/3/3, and Sara fell at 2:28-2:42 with 11-12 Guardian
kills on her, where every window 6/7 pull wiped in phase 1.

**Stop rules.** No kill; the walk-in is not picked again.

**Picked: melee on the Brain stand out of reach half the time** (the phase 2 collapse, 86 deaths). Phase 2 runs
on a clock: `AddPortals` cuts `_summonSpeed` 0.1 a wave, and the platform stock (`--tentacles`) went from 3.2-6.4M
at the first three waves to 13-33M by waves 5-7, when the platform raid fell under it. The Brain lost a median
10.5% a wave over waves 1-4 (4.6-16.8%; it has 8.91M at 25, scaled), so phase 3 needed ~7 waves. Per wave the
room clear takes 21-49 s, the walk from the door to the Brain a median 6-19 s (Chamber 160-170 yd), the exit lead
3-6 s, leaving 6-26 s on the Brain.

The bug inside that window: melee at the Brain spent 44-46% of their time out of a swing (`--brain`, new line
`melee at the Brain`: 56% / 55% / 54% within 29.83 yd 3D of 1839 / 1736 / 1543 samples) and hardly stood still
(scratch: from the door to their exit 19-31 s moving, 0-6 s still a wave). The brain spot walk and `reach melee`
traded them 365 / 329 / 317 times a pull. Uldxal, uld1 wave 3: `reach melee` to (1972.92, −25.41, 236.9) at
6:57.5, `yogg-saron brain spot action` back to (1969.0, −25.4, 237.474) at 6:58.0, and so every ~1.05 s until the
exit at 7:17.7.

Root cause: core `2026_11_06_01` re-sniffed `creature_model_info` (`data/sql/updates/db_world/2026_11_06_01.sql:2524`,
display 28951 `CombatReach` 30 → 27). The spot (`UldEncounter_YoggSaron.cpp:80`, returned to every non-healer melee
by `YoggSaronBrainSpot`, `:739-742`) is 30.15 yd 3D from the Brain at (1981.3, −25.43, 265.0): it was inside the
old 32.8 yd swing and is 0.3 yd outside the new 29.83 (`Unit::GetMeleeRange`, 27 + 1.5 + 4/3). `reach melee`
(`ReachTargetActions.cpp:31`, `IsWithinCombatRange(target, 0.75)`: 29.25; its trigger `enemy out of melee range`
fires past 29.75, `RangeTriggers.cpp:159`) walks the bot in to ~29.3, 3.9 yd off
the spot, past the 3 yd `…_BRAIN_SPOT_ARRIVED_RADIUS` (`UldTriggers_YoggSaron.cpp:578`), so the spot walk
(`ACTION_RAID`, forced) takes it back. In uld1 untriggered melee strikes on the Brain went off almost only inside
30.1 yd (Sinister Strike 28 in, 4 at the spot; Heroic Strike 20 / 4; Shred 8 / 3).

Bug, not a plan change: the strategy already means melee to stand on the Brain behind it; only the spot is wrong.
Fix: `ULDUAR_YOGG_SARON_BRAIN_MELEE_SPOT` (1977.0, −25.43, 236.30), 4.3 yd west of the Brain and behind it, 29.0 yd
3D. The floor under the Brain is a bowl (scratch `floor.py`, every player sample within 8 yd over the three
traces): 29.0-29.2 yd 3D out to 7.5 yd, so the whole 3 yd arrival circle is inside reach melee's 29.25 and no
floor is nearer. The z comes from bots that crossed the spot (z 236.24-236.43 within 1 yd); **navprobe was not run**
(the lane may not use Docker), so the orchestrator may want `point 1977.0 -25.43 236.3` on map 603. Healer spots
stay within 31.7 yd of it (was 36.3). Same room and display at 10 and 25, normal and hard mode. Reader: `--brain`
prints `melee at the Brain` (share within a swing, spot ↔ reach trades); `BRAIN_MELEE_SPOT` moved with the code.

**Next window should show:** `melee at the Brain` within a swing in ≥ 90% of samples and trades near 0 (were
365 / 329 / 317); melee mostly still at the Brain. Then the Brain's loss a wave over waves 1-4 above the 10.5%
median, the Brain lower at the wipe than 37-59%, or phase 3. The DK re-spec lands in the same window, so read the
fix on the reach share and the trades, not on Brain %.

**Seen, not picked.**

- Even fixed, ~15% a wave still needs ~5 waves. The next lever is the room clear (21-49 s of the 60): the first hit
  lands 5-10 s after the team arrives at +0.2 s, Stormwind's last tentacle is first hit at +17-24 s, and in the
  Chamber the far ring at +14-28 s; at door-open only 0-6 of 9 were staged (Stormwind 0-3), so the team stood
  85-170 yd from the melee spot.
- The re-sniff moved other Yogg reaches the code still assumes: Yogg-Saron 30 → 20 (`ULDUAR_YOGG_SARON_COMBAT_REACH`
  30, `UldEncounter_YoggSaron.h:441`, the phase 3 area count at `UldMultipliers_YoggSaron.cpp:312`; the doc's
  ≈34 yd melee range is now ≈22.8, the phase 3 melee spot at 18.9 yd 3D still inside it), Crusher 8 → 4.5 (the
  10.83 yd reach behind `…_CRUSHER_REACH_TRIGGER/CLEAR_RADIUS` 11/13 and `…_PHASE_3_RANGED_CRUSHER_CLEARANCE` 18 is
  now 7.33), Guardian 0 → 4. Phase 3 was never reached; audit these with it.
- The Brain's 8.91M is mod-dungeon-scale's, so phase 2 is longer here than on a stock server.

## Round 3 (2026-11-22, window head 697052475, binary 16:21 UTC)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 697052475 --pulls 10`: one valid pull per pool, 0
humans, holds round 2. Read with the report's `yogg_saron.py` views and scratch scripts over the snapshots (per
Guardian victims and taunts, Guardian health lost and regained, Crusher facing and victim per bot).

**Keepers: one, Freya.** Her passive 62670 was on the raid in all three pulls (`--phases` `Keepers freed`), as DC's
`uld-yogg` row writes it. Not zero, whatever the window's label says.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per descent | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261122-172108-24` | `603_26_yogg-saron_1795368118` | wipe 13:23, 34 deaths | 139 s | 438 s, 5 waves: 17.3, 9.6, 22.0, 18.2, 2.9 | 237 s, Yogg 30 → 13.2% |
| uld2 | `tr-20261122-174354-29` | `603_31_yogg-saron_1795369500` | wipe 8:07, 29 deaths | 159 s | 291 s, 3 waves: 16.1, 0.5, 0.4 (Brain at 82.9%) | never |
| uld3 | `tr-20261122-172909-26` | `603_28_yogg-saron_1795368595` | wipe 12:50, 32 deaths | 145 s | 522 s, 6 waves: 13.0, 13.2, 22.4, 1.5, 14.7, 5.3 | 118 s, Yogg 30 → 28.5% |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 1; phase 2 none; phase 3 Immortal Guardian 33 (one by Drain Life). Before the tanks fell,
  7: six fresh Guardians that left their first taunt for a healer or ranged (11:02-12:20) and one that spawned 11 yd
  from the ranged spot and was woken by their damage. Both tanks at 12:29 / 12:33 under beacon-healed Guardians at
  77-100%, then the loose pile killed the rest.
- uld2: phase 1 Shadow Nova 6 (four melee at 2:28.09, two Guardians dying in one tick by splash during the handover);
  phase 2 Crush 5, Corruptor 4, Squeeze 3, Constrictor 1; at 7:29.97 the ten left alive, the wave 3 Stormwind team
  out too late, went Insane together under Induce Madness, Sara evaded and the script killed them (10).
- uld3: phase 1 Shadow Nova 3 (one melee three times); phase 2 Grim Reprisal 2, Laughing Skull 1, Crush 1, Corruptor
  1; phase 3 Immortal Guardian 20, Corruptor 2, Squeeze 1, Lunatic Gaze 1. Phase 3 opened with 13 leftover tentacles
  (13.9M; waves 4 and 6 lost the Brain 1.5% and 5.3%), the ranged spent 84% of theirs on them, Guardians stayed at
  90%+ and both tanks died at 12:08-12:09.

**Verdict on round 2: fixed.** `melee at the Brain` within a swing 94% / 89% / 95% of samples (round 2: 56 / 55 / 54%),
brain spot ↔ reach melee trades 0 / 0 / 0 (were 365 / 329 / 317). The Brain lost a median 17.8% (uld1) and 13.1%
(uld3) a wave over waves 1-4 against 10.5%, and phase 3 came for the first time, in uld1 and uld3. The DK re-spec
landed in the same window, so the Brain rate is not the fix's alone.

**Stop rules.** No kill. Rounds 1-3 picked three different failures.

**Ranking** across pools: phase 3 Immortal Guardians 53, uld2's Insane wipe 10 (the end of its phase 2 collapse),
Shadow Nova 10 (four separate situations), Corruptor 7, Crush 6, Squeeze 4.

**Top: phase 3 is lost on throughput, a plan question.** uld1 is the clean case (4 leftovers, Heroism at +5.6 s).
Over its phase 3 the Guardians lost 15.4M and regained 14.0M (snapshot health, 91%). 10.75M of the raid's damage went
into Guardians while Empowering Shadows healed them (3.68M / 3.23M / 3.26M / 0.58M across the four beacons), and they
still came out at 25-93%. The ranged put all their 82k/s into Guardians over the 30% floor and nothing into Yogg
(`--phase3` damage split), so Yogg fell ~0.09%/s (~49k/s) on melee alone, 30 → 15.2% by the tank deaths at +172 s. The bots do
what the rules say (floor at 30%, beacon-healed ones fair game, both the user's choices), so this is not a bug.

Question for the user: in phase 3 without Thorim, should the raid leave a Guardian alone while it carries Empowering
Shadows (64486 / 64468) and hit Yogg instead, resuming once the heal ends? **Recommended: yes, for one window.**
Bringing three healed Guardians from full to 30% after the heal costs ~1.2M (3 × 70% of 571,518) against the 3.2-3.7M
spent during it, so ~2M a beacon moves to Yogg (57.2M here, scaled, so 3.5%); over uld1's three beacons before the
tank deaths that is ~10.5% of Yogg, where 15.2% was left. The risk is the one the current rule answered: three full-power healed
Guardians on the tanks and draggers for up to 20 s. In uld1 the tanks took 88-171k and were healed 86-180k in those
windows with the raid on the healed ones; at full power expect roughly a quarter more, against the healed-pile
defensives that exist now.

**Picked second, independent and small: melee area damage makes the bot a Crusher's victim** (6 deaths, and the start
of uld2's collapse: four of its platform raid dead 30 s into phase 2). uld2 3:01-3:12: both tanks and three melee on a
Corruptor 5.2-5.3 yd from a live Crusher. The Crusher was channelling Diminish Power (64145 in its snapshot cast
slot to 3:03.44), its victim flipping between ranged and a pet 14-45 yd out on threat, since the cast zeroes its threat list. The
bear's Swipe (Bear) and glyphed Maul hit it (Infected Wounds on it at 3:02.66, 3:04.48, 3:06.30): their threat made
the bear its victim at 3:03.44 (facing 354°, the bear on its axis) and, melee-class, broke the channel (cast slot 0 by
3:03.95), so it swung at once; his re-hits kept the threat. Not `DamageTaken`: spell damage is
`SPELL_DIRECT_DAMAGE` and its grab fires on white swings only. The bear took 16 Crushes (221k) and lived; the melee `set behind` the
Corruptor onto the bear's spot (off-axis 0-1° at 5.2 yd) and the warrior tank's `tank face` did the same, so the cone
killed Uldyak, Uldyam, Uldyaw (3:08.1-3:09.0) and Uldyaa twice (3:11.0, 3:12.2). The spacing node fired `wedge` at
3:07.7-3:08.3, too late. uld3 9:00: Uldzay's Whirlwind put Deep Wounds on a channelling Crusher 3.3 yd away, it turned
to him at 9:00.46-9:00.67, the channel broken, and Crushed him three times where he stood (9:04.1). Melee get no reach circle on a swinging Crusher
(`GetYoggSaronCrusherReaches`, `UldEncounter_YoggSaron.cpp:4054`) and its victim is exempt from the wedge, so nothing
moved either. Area casts by a bot within a live Crusher's reach + 2 yd in phases 2-3: 28 / 89 / 138 of 477 / 164 /
386, mostly tanks (Maul, Swipe, Hammer of the Righteous, Consecration).

Bug: the strategy already keeps melee off Crushers (`IsAllowedTarget`), area damage goes round it. Fix
(`UldMultipliers_YoggSaron.h/.cpp`, `UldEncounter_YoggSaron.h/.cpp`, `UldDefinition_YoggSaron.cpp`):
`yogg-saron crusher area hold multiplier` (`Family::Spell`) zeroes a harmful `IsRaidAreaDamage` action (not a heal,
not a positive spell such as Heroism or a shout), plus `maul`, `hammer of the righteous`, `heart strike` and `avenger's
shield` (they also hit enemies next to their target), in phases 2 and 3 on the platform while
`YoggSaronInSwingingCrusherReach`: a live Crusher within its live `GetMeleeRange` (4.5 + 1.5 + 4/3 = 7.33) +
`ULDUAR_YOGG_SARON_CRUSHER_AREA_HOLD_SLACK` (2 yd) whose stun does not hold. Same room and reach at 10 and 25, normal
and hard mode, with or without a player. Reader: `--crush` prints the multiplier's vetoes by action.

**Next window should show:** `--crush` `area held in a swinging Crusher's reach` with Swipe (Bear), Maul, Cleave,
Hammer of the Righteous, Consecration, Heart Strike; Crush hits with a tank or melee victim near 0 (uld2 21 on the tanks, uld3 3 on
a melee) and no Crush deaths (were 5 / 1); platform tentacle damage (`--tentacles` live / stunned) no lower than this
window's 43.1 / 67.9k, 20.9 / 11.0k, 40.9 / 56.1k a second.

**Reach audit row (Crusher 8 → 4.5): no cost seen, left.** No phase 3 station shift (`yogg.station` has no `shifted`
in uld1 or uld3), and both Crush deaths' victims stood at 3.3-5.3 yd, inside the live 7.33 reach, where melee never
get the 11 / 13 yd circle. The new hold reads the live reach.

**Seen, not picked.**

- Fresh phase 3 Guardians: the first taunt lands at stasis end (+4 s), mostly a Righteous Defense from 40-65 yd, and
  its 3 s run out mid-walk (Guardians cover ~36 yd in that time), so heal threat takes it to a healer or ranged: six
  of uld1's seven early deaths. A taunt cast during stasis did not hold either (12:14.0 Hand of Reckoning at +3.8 s,
  a healer its victim a second later). Before the tank deaths, tank taunts from beyond 30 yd lost the Guardian
  within 3.5 s 4 times of 14, from inside 30 yd 3 of 30: too thin to build on yet.
- Chamber waves are the weak ones: Brain −0.5 to −9.6% against −13 to −22% for Stormwind and Icecrown, nobody
  staged at door open and the team 149-166 yd from the melee spot.
- uld2's 2:28.09 double nova, during the handover: two Guardians at 0.1% and 2.8%, 5.5 yd apart, the second killed
  in the same tick by the first's nova chain, the simultaneous pair the nova gap cannot cover.

## Round 4 (2026-11-22, window head ebe746ad1)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head ebe746ad1 --pulls 10`: one valid pull per pool, 0
humans, holds round 3; Freya's 62670 on the raid in all three. Read with the report's `yogg_saron.py` views and scratch
scripts over snapshots, `act` and `cast` rows (per phase 3 Guardian: victims from spawn, taunts at it by source node and
range, each tank's taunts cooling when it came within 30 yd).

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per descent | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261122-201901-18` | `603_18_yogg-saron_1795378786` | wipe 13:01, 34 deaths | 138 s | 443 s, 5 waves: 22.3, 15.6, 4.5, 21.8, 5.8 | from 9:41, 213 s, Yogg 30 → 16.7% |
| uld2 | `tr-20261122-201159-16` | `603_16_yogg-saron_1795378365` | wipe 8:25, 29 deaths | 156 s | 312 s, 3 waves: 4.1, 13.4, 0.6 (Brain at 81.9%) | never |
| uld3 | `tr-20261122-201459-17` | `603_17_yogg-saron_1795378545` | wipe 11:30, 31 deaths | 155 s | 434 s, 5 waves: 16.6, 21.9, 9.1, 15.9, 6.5 | from 9:49, 112 s, Yogg 30 → 25.5% |

Against window 10 (8:07-13:23) the same shape, neither shorter nor worse: uld1 reached phase 3 at 9:41 (9:37) and left
Yogg at 16.7% (13.2%); uld3 one descent sooner, 9:49 (11:07), at 25.5% (28.5%); uld2 again an Induce Madness wipe in
phase 2. Deaths 34 / 29 / 31 against 34 / 29 / 32.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 2 (Uldxai twice); phase 2 none; phase 3 Immortal Guardian 32 (one by Drain Life). Before
  the first tank death (11:48.6, +128 s), 7, every one a fresh Guardian 4.6-10.7 s old swinging at a ranged or healer
  before a tank held it; then the tanks and the pile.
- uld2: phase 1 Shadow Nova 7 (four melee at 1:45.24 with nothing raid-wide left, the one paladin's Aura Mastery and
  Divine Sacrifice spent at 1:02.7; novas caught the back line three times), Dark Volley 2 (melee, 2:18.3); phase 2
  Insane 11 (one in wave 1, ten of the wave 3 Stormwind team, out late after a 49.4 s clear with 2 melee on the team),
  charmed raiders 4, Squeeze 3, Corruptor 2.
- uld3: phase 1 Shadow Nova 1; phase 2 Grim Reprisal 1; phase 3 Immortal Guardian 29. Before the first tank death
  (10:32.5, +43 s), 5: the first Guardian spawned 66 yd from the melee spot among the brain team walking back from
  (1924.7, −25.4), out of every taunt, and killed four there (9:53.9-10:03.1); a fresh one took a healer at 10:29.1.

**Verdict on round 3: fixed.** Crush deaths 5 / 1 → 0 / 0 / 0, Crush hits 0 / 0 / 2 (uld3, the cone past its victim
onto a melee, 10.8k; were 21 on uld2's tanks and 3 on a melee). `--crush` `area held in a swinging Crusher's reach` 14 /
15 / 2 (Avenger's Shield, Hammer of the Righteous, Heart Strike, Consecration, Death and Decay; Thunder Clap, Shockwave,
Cleave, Bladestorm, Sweeping Strikes). Platform tentacle damage live / stunned 50.6 / 65.2k and 42.3 / 65.3k, not under
43.1 / 67.9k and 40.9 / 56.1k; uld2 12.6 / 15.1k against 20.9 / 11.0k with 7 melee dead in phase 1.

**Stop rules.** No kill. Phase 3 is picked a second time (round 3 asked its throughput question).

**Ranking** across pools: phase 3 Immortal Guardians 61; uld2's phase 2 collapse 20, downstream of its phase 1 (a brain
team of 4 healers, 10 ranged and 2 melee took the Brain 4.1 / 13.4 / 0.6%); Shadow Nova 10 and Dark Volley 2 (9 in
uld2); Grim Reprisal 1.

**Top: phase 3, still the throughput race the pending question covers** (not built). Its numbers here: uld1's three
beacons before the wipe (10:36, 11:24, 12:09) drew 3.93M / 3.67M / 0.91M of raid damage into the healed Guardians during
the heal, which still ended them at 13-100%, 28-93% and 72-100%; Yogg −0.13 /
−1.11 / −0.98% over each 20 s. Ranged 80.2k/s, 76% into Guardians over 30%, 19% tentacles, none on Yogg; Yogg fell
0.077%/s on melee (29.7 → 16.7% in 170 s). uld3 had one beacon (10:44) with both tanks dead within 3 s, and its ranged
spent 94% on the 6 leftovers (5.52M at phase 3). By round 3's sum (three healed Guardians back to the floor cost ~1.2M),
leaving the first two heals alone would have moved ~5.2M, ~9% of Yogg's 57.2M, against 16.7% left: not a kill alone.

**Picked inside it, a bug: the class taunts spend the guardian control's cooldowns.** The deaths before each collapse
are fresh Guardians, and each loose one met tanks with no taunt ready: two tanks hold two or three taunts per 8 s
against a spawn every 10 s, and uld1 swapped 12 times (the taker's taunt plus the holder's 8 s shed). The `lose aggro` nodes
(`TankPaladinStrategy.cpp:125` hand of reckoning → righteous defense → avenger's shield, `BearDruidStrategy.cpp:139`
growl, `BloodDKStrategy.cpp:134` dark command, `TankWarriorStrategy.cpp:219` taunt) ran on the tank's current target
whenever `yogg-saron guardian control` had nothing to do. Over this window's and round 3's phase 3s, before the first tank
death, they cast 26 taunts (4 / 7 / 8 / 7; plus two Death Grips in uld1, dark command's fallback, that moved no Guardian:
grip-immune), none taking a Guardian off a non-tank: 9 on rooted tentacles (uld3 9:52-10:01:
Hand of Reckoning twice on a Corruptor, Growl twice on a Crusher, Righteous Defense on Uldzab taunting two Corruptors and
a Crusher), 14 on Guardians the other tank held (uld1 11:07.7: Righteous Defense on the DK took three, 9 s after the
10:58.5 swap had given them to him), 3 on the caster's own. Round 3's uld1 paladin met the 11:38.2 and 12:10.2 spawns
with Hand of Reckoning spent by the class node 2.7 / 2.3 s earlier; both swung at a non-tank first.

Bug, not a plan change: the strategy gives phase 3 taunting to the control (loose Guardians first, one pile moved only by
the swap rule, never a dragged mark). Fix (`UldDefinition_YoggSaron.cpp`): `yogg-saron phase 3 taunt hold`, a `Block` on
`Family::Taunt` for bot tanks while `YoggSaronInPhase3`. The control, swap and drag cast through `PlayerbotAI::CastSpell`
and are untouched; a held node's fallbacks (Heroic Throw, Avenger's Shield) are pushed at relevance 0.003, so they
almost never win a tick. Same at 10 and 25, normal and hard mode, with or without a player. Reader: `--phase3` prints
`tank taunts by aim` and `class taunts held`.

**Next window should show:** `class taunts held` rows (hand of reckoning, righteous defense, growl, dark command, taunt);
`tank taunts by aim` with no `tentacle` or `own` (here uld1 {loose 27, another tank 23}, uld3 {tentacle 10, loose 7,
another tank 9}); fewer fresh Guardians swinging at a non-tank before the first tank death than 4 of 13 / 2 of 4 (round 3:
4 / 1); the first tank death later than +128 s / +43 s. Phase 3 still ends on the pile until the user answers.

**Seen, not picked.**

- Righteous Defense at stasis end from 56-68 yd, on the zero-threat first victim: its 3 s end mid-walk, and 2 of 4 such
  Guardians in uld1 (10:45.5, 11:15.7) reached a non-tank. The doc means it to reach one still walking in.
- The brain team surfaces at (1924.7, −25.4), 74 yd from the melee spot just outside the Guardian spawn ring, and walks
  through the ring for ~40 s (uld3: 4 of 10 never reached their station).
- uld2's nova cluster: roster B has one paladin with Aura Mastery and Divine Sacrifice, and 6 of 12 Guardian deaths fell
  over 6.5 yd out, catching the back line.

**User answer (2026-11-22) to the Empowering Shadows question:** no, the risk is too great. Instead, ranged
DPS keep their DoTs up on Yogg-Saron in phase 3: today they mostly use area damage and do little to Yogg.

## Round 5 (2026-11-22, no pulls on round 4: merged, not built)

**Data.** Builds the user's answer above on the four phase 3s already logged (deaths by mechanic under rounds 3
and 4): window 12 (`--head ebe746ad1`) uld1 `603_18_yogg-saron_1795378786`, uld3 `603_17_yogg-saron_1795378545`;
window 10 uld1 `603_26_yogg-saron_1795368118`, uld3 `603_28_yogg-saron_1795368595`. Read with the new `--phase3`
`ranged DoTs on Yogg` and scratch scripts over cast rows and snapshots. Stop rules, verdict and ranking skipped:
nothing ran on round 4.

**Measured.** Uptime over each bot's living time, from its casts at Yogg at base durations (a floor: creature
auras have no row). Cast share counts each ranged bot's casts at area / Guardian / tentacle / Yogg, buffs and
heals left out.

| Pull | Phase 3 | Ranged | Casts | DoT uptime on Yogg, % |
|---|---|---|---|---|
| w12 uld1 | 182 s, Yogg 30 → 16.7% | 80.2k/s, 0 on Yogg | 25 / 33 / 33 / 7% | affliction Corruption 69, UA 32, CoA 17; destruction Corruption 23, Immolate 0; demonology (alive 40 s) 100 / 75; shadow SW:P 85, VT 71, DP 0; balance IS 21, MF 7; hunters Serpent Sting 18, 38; fire Living Bomb 14; arcane, elemental none |
| w10 uld1 | 207 s, 30 → 13.1% | 82.2k/s, 0.1k on Yogg | 32 / 45 / 12 / 10% | affliction 90 / 45 / 48; destruction 26 / 0; demonology 100 / 36; shadow 83 / 62 / 0; balance 33 / 13; hunters 29, 16; fire 13 |
| w12 uld3 | 82 s, 30 → 25.5% | 38.3k/s, 0 on Yogg | 1 / 1 / 89 / 7% | shadow 96 / 73; one warlock Corruption 100, Immolate 70; hunter 69; two warlocks, fire, arcane, elemental none |
| w10 uld3 | 87 s, 30 → 29.3% | 9.5k/s, 0 on Yogg | 0 / 0 / 98 / 1% | one warlock Corruption 27; hunter 96 (alive 31 s); the rest none |

Instead, in uld1 the area casts (Volley, Blizzard, Flamestrike, Hurricane, Seed of Corruption, Mind Sear, Chain
Lightning) and Guardian single target took 58-77% of ranged casts, tentacles the rest; in uld3 the leftovers took
89-98%. Yogg only got a DoT from the class "on attacker" nodes, which take any attacker without one: uld1 w12's
affliction warlock put Corruption on Guardians 15 times and on Yogg 6. Ranged damage by target was 0-0.1k/s on
Yogg. A DoT tick is credited to the bot's current target (`dealt` is cumulative), so the trace cannot isolate it:
Yogg's loss minus the melee's target-credited damage leaves −6.2 to +2.6k/s, so DoTs, pets and splash on Yogg came
to a few k/s at most.

**Change (user's answer, so not a bug fix).** `yogg-saron phase 3 yogg dot` (`UldEncounter_YoggSaron.h/.cpp`
`YoggSaronPhase3YoggDot`, `UldTriggers_YoggSaron.h/.cpp`, `UldActions_YoggSaron.h/.cpp`, `UldDefinition_YoggSaron.cpp`,
`ACTION_HIGH + 5`): a ranged non-healer bot in phase 3, off the brain level, casts its first DoT missing on Yogg or
ending within its cast time + 1 s, by `CastSpell` on Yogg, so its target stays with the resolver, guardian control
and the 30% floor. Warlock Corruption, then Unstable Affliction or, without it, Immolate; shadow priest Vampiric
Touch, Shadow Word: Pain, Devouring Plague; balance druid Insect Swarm, Moonfire; hunter Serpent Sting; fire mage
Living Bomb. Only in range and sight and never during a Lunatic Gaze (the cast faces Yogg). Left out: curses (the
class curse choice owns them) and Flame Shock (it shares the shock cooldown the main target's Lava Burst crit
needs). Same at 10 and 25, normal and hard mode, with or without a player. Reader: `--phase3` `ranged DoTs on
Yogg` and `yogg.p3dot` by spell.

**Gain, estimated.** Per-DoT rates at ~3,000 spell power with the usual talents (affliction Corruption and UA
~0.6k/s each, Immolate ~0.45k, VT and SW:P ~0.5k, DP ~0.35k, IS and MF ~0.35-0.4k, Serpent Sting ~0.2k, Living
Bomb ~0.5k). Raising w12 uld1's uptimes to ~90% adds ~2.8k/s on Yogg (2.5-4k/s) beside the melee's 42k/s: ~0.5M over
its 182 s phase 3, 0.8-1.3% of Yogg's 57.2M where 16.7% was left. Each DoT user moves ~5% of its GCDs off Guardians
and tentacles. Not a kill by itself: phase 3 still ends on the tank deaths.

**Next window should show:** `ranged DoTs on Yogg` at 85%+ for each listed DoT of a living ranged bot (here 0-48%
for most); `yogg.p3dot` rows for every listed spell; Lunatic Gaze sanity on ranged no higher; ranged damage by
target otherwise unchanged. Yogg's phase 3 loss rate rises too little to read in one window. Round 4's checks
(`class taunts held`, `tank taunts by aim`, fresh Guardians on non-tanks, first tank death) land in the same window.

**Review fixes.** Living Bomb and Devouring Plague now wait for their own to run out. A refresh never explodes the
bomb (`spell_mage_living_bomb` fires only on expiry or dispel), so the 1 s lead cost a third of each bomb's
damage; refreshing a leech restarts its tick timer (`AuraEffect::CalculatePeriodic` keeps it only for periodic
damage). The node moved to `ACTION_HIGH + 4.1`, under the shadow priest's Shadowform (24.2: a DoT keeps the crit
it was cast with) and low-mana Dispersion (25, a tie before).

## Round 6 (2026-11-23, no pulls on round 5: window 14 in flight)

**Data.** No trace since window 12. Round 5 and the shared `PickDefensive` fix (`a797da29f`) are first pulled in
window 14, so no trace shows this bug yet. Measured on all nine pulls of windows 9, 10 and 12 (rounds 2-4) with
scratch scripts over snapshots, `cast` and `dmg` rows: each Guardian's first read under 10% against its nova, and
each phase 1 ladder cast against the next nova on the caster. Stop rules, verdict and ranking skipped.

**Picked (the orchestrator's bug): the nova defensive stacks a second button on a running one.** `PickDefensive`
(`RaidTankDefensive.cpp:134-169`) counts a running row as cover only while its aura lasts `CoverMs(needMs)`
(`:122-130`): `needMs` for a cut row, 3 s more for a health row. Yogg-Saron's callers, before the fix:

| Caller | `needMs` | After `a797da29f` | Change |
|---|---|---|---|
| `YoggSaronNovaDefensiveTrigger::IsActive` (`UldTriggers_YoggSaron.cpp:893`), `YoggSaronNovaDefensiveAction::Execute` (`UldActions_YoggSaron.cpp:2076`, `yogg.novadef`) | `YoggSaronNovaNeedMs(bot, true)` → `YoggSaronNovaNeedFrom` (`UldEncounter_YoggSaron.cpp:2853`): always 5000 (`…_NOVA_NOW_WINDOW_MS`), its list holding only Guardians under 10% in reach | a 5 s Anti-Magic Shell or Cloak of Shadows reads as no cover the tick after its cast, and a DK casts Vampiric Blood or Icebound Fortitude on top; a Barkskin from the last nova with under 5 s left gets Frenzied Regeneration or Survival Instincts | countdown |
| `YoggSaronNovaAfterOwnButton` (`UldEncounter_YoggSaron.cpp:2865`, under `YoggSaronNovaVictim`) via `BestMagicDefensiveCut` | `YoggSaronNovaNeedFrom(low, member)`: 5000 | a DK under Anti-Magic Shell reads as the next row's cut (Icebound 30, Vampiric Blood 0), so a healer spends an external on him | countdown |
| `YoggSaronCallHumanNova` (`UldEncounter_YoggSaron.cpp:4957`) via `ReadyTankDefensiveSpell` | `YoggSaronNovaNeedMs(human, …)`: 5000, or 12000 off the 10% gate | none: `FindReadyTankDefensive` has no running test | countdown at the 10% gate, same pick (every tank row runs 5 s or more); 12000 kept |
| `YoggSaronBeaconDefensiveTrigger::IsActive` (`UldTriggers_YoggSaron.cpp:931`), `YoggSaronBeaconDefensiveAction::Execute` (`UldActions_YoggSaron.cpp:2167`, `yogg.dragdef`) | 0 | none: healed Guardians hit now and keep hitting, so a running cut row covers to its end and a health row to 3 s before, the shared rule | none |
| `YoggSaronBeaconExternalVictim` (`RunningTankDefensive`, `ReadyTankDefensive`), `YoggSaronTankWrathHeld`, `YoggSaronCallHumanPile`, the `yogg-saron nova defensive hold` Block | none | not `PickDefensive` | none |

**Evidence.** Under 10% to the nova: 135 novas, median 1.2 s, 90% within 3.8 s, 16 past 3.7 s (the findings doc
said never), 5 past 5 s (longest 9.8 s, window 9 uld1 at 1:52.97). Phase 1 ladder casts over the nine pulls (156,
17 a pull): Barkskin 33, Cloak of Shadows 33, Anti-Magic Shell 24, Shamanistic Rage 18, Divine Protection 16,
Icebound Fortitude 10, Last Stand 2, Shield Wall 1; the nova hit the caster a median 1.8 s after the cast, 9 of 81
past 4 s, 3 past 5 s. Each of the 24 Anti-Magic Shells would draw a second DK row under the shared fix. Under the
old rule (any running row covers) no bot put a ladder row over a running one in phase 1 in any of the nine (`--novas`,
new line); the stacks seen fall in phases 2-3 on tanks (bears, a DK), outside the nova node, not looked at.

**Fix** (`UldEncounter_YoggSaron.h/.cpp`). `YoggSaronNovaNeedFrom` returns the time left to the soonest nova in
reach: `…_NOVA_NOW_DUE_MS` (4000) from the Guardian's first read under 10%, then `…_NOVA_OVERDUE_NEED_MS` (1) once
due, so a running button covers while it outlasts the nova and, overdue, until it fades. The first read is kept per
Guardian in the encounter state (`novaGates`), stamped room-wide each tick by `YoggSaronNovaVictim`'s scan (healers
and paladins) and on any need read. Due at 4 s, not 5: a 5 s button cast on the stamping tick reads a few ms short
once its aura first updates (the bot AI runs in `OnPlayerAfterUpdate`, after an aura tick whose diff starts before
the cast), and the next row goes on top; 4 s still covers 90% of novas. The trigger, action and
`BestMagicDefensiveCut` read it unchanged through `YoggSaronNovaNeedMs` / `YoggSaronNovaNeedFrom`; the human call's
pick is unchanged. Nothing reads a player; same room, Guardians and gates at 10 and 25, normal and hard mode. No
shared code. Reader: `--novas` prints `ladder row put up over another still running on the same bot, in phase 1`
(`ladder_stacks`, tested).

**Next window should show:** window 14 (round 5 plus the shared fix, before this one) a DK's Anti-Magic Shell
followed within a second by Vampiric Blood or Icebound Fortitude, so that `--novas` line above 0. On this fix no
row on that line within a second of the one it lands on; a row over one with under 4 s left at the next Guardian's
10% read (7 s for a health row) is the countdown working. Phase 1 ladder casts no more than 17 a pull, and nova
deaths no higher than 1-9 a pull.

**Review fixes.** The reader reads Last Stand by its aura 12976 (`NOVA_DEFENSIVE_AURAS`; the cast id 12975 never
shows as an aura), so `--novas` covers, the stack line and `--phase3` covers see a running Last Stand, and the stack
line leaves humans out. Re-read over the nine pulls, the line stays 0. `yogg.novadef` `covered` dropped from the
checks: the trigger stands down while a row covers, so the action seldom runs to note it.

## Round 7 (2026-11-23, window 14 build 1fa3c332c: round 5 + shared `PickDefensive` fix; round 6 merged, not built)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 1fa3c332c --pulls 10`: one valid pull per pool, 0
humans, Freya's 62670 on the raid in all three. The report's boss reader crashed in `--threat` on every trace (two
functions named `taunt_aim`, the phase 3 one shadowing the phase 1 one); fixed in this round, then read with the full
`yogg_saron.py` and scratch scripts over snapshots and `dmg` rows (each phase 1 nova's Guardian position against the
middle, the ranged spot and its holding tank; the same over all twelve pulls of windows 9, 10, 12 and 14).

| Pool | Run | Trace | Out | Phase 1 | Phase 2 | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261123-104610-25` | `603_25_yogg-saron_1795430816` | wipe 11:21, 32 deaths | 136.8 s, 0 deaths | 434.6 s, 5 waves: Brain −20.7, −19.9, 0.0 (Chamber, nobody reached it), −15.9, −13.6 | from 9:31, 120.6 s, Yogg 29.8 → 26.3% |
| uld2 | `tr-20261123-105112-26` | `603_26_yogg-saron_1795431118` | wipe 5:00, 30 deaths | 161.2 s, 13 deaths | 150.8 s, 1 wave, Brain untouched | never |
| uld3 | `tr-20261123-105152-27` | `603_27_yogg-saron_1795431158` | wipe 13:08, 31 deaths | 142.0 s, 6 deaths | 608.3 s, 7 waves: −17.2, −10.5, −18.4, −19.3, −3.1, −0.6; Brain at 30.9% when Induce Madness took the wave 7 team | never |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 2 Laughing Skull 3 (wave 3 Chamber); phase 3 Immortal Guardian 28, Lunatic Gaze 1 (a fire mage at 25%,
  finished by the gaze ticks). First phase 3 death at +39.7 s, both tanks dead by +81 s.
- uld2: phase 1 Shadow Nova 13: 1:05 one melee; **1:14 eight** (four ranged, two healers, a Fervor holder, a melee
  through Hand of Sacrifice) from a Guardian 9.3 yd out toward the station; 1:22 three melee left low by it with two
  healers dead; 2:22 one melee. Phase 2 Dark Volley 6 (five phase 1 leftovers), Squeeze 2, Corruptor 2, Death Ray 1,
  Induce Madness script kills 6.
- uld3: phase 1 Shadow Nova 6: 1:05 a healer, from a Guardian 7.4 yd out toward the station; 1:40 a Fervor holder
  that never left; 1:45 two melee (two novas 5.4 s apart); 1:54 and 2:13 one melee twice. Phase 2 Corruptor 10,
  Squeeze 6, Malady 1, Death Ray 1, Induce Madness script kills 7.

**Verdict on round 5 (ranged DoTs on Yogg): working on its own check.** Only uld1 reached phase 3. `ranged DoTs on
Yogg`: hunters Serpent Sting 100 / 86%; shadow SW:P 98, VT 86, DP 85; destruction Corruption 99, Immolate 99;
demonology Corruption 100, Immolate 52; balance IS 89, MF 71; fire Living Bomb 77; affliction Corruption 53, UA 44
(window 12 uld1: 0-48% for most). `yogg.p3dot` wrote every listed spell (corruption 16, immolate 9, serpent sting 7,
vampiric touch 6, insect swarm 5, shadow word: pain 5, living bomb 4, moonfire 4, devouring plague 4, unstable
affliction 2). The two ranged with none are the arcane mage and the elemental shaman (Flame Shock, the user's open
question). No gaze cost seen: the one ranged gaze death was a bot at 25% after Guardian hits, its Living Bomb 7 s
earlier. Yogg's rate is not readable: ranged put 98% into six phase 2 leftover tentacles (below).

**Round 6 confirmed needed (not judged).** `--novas` `ladder row put up over another still running`: 2 / 2 / 2, every
one Icebound Fortitude over Anti-Magic Shell within 0.1-0.2 s (uld1 1:09.2, 2:03.2; uld2 1:00.8 twice; uld3 0:59.3,
0:59.4). Phase 1 ladder casts ran 41 / 20 / 41 a pull (Barkskin 20 / 5 / 16) against 17 in windows 9-12: window 14
also built the shared `PickDefensive` fix, so that is the baseline round 6 is read against.

**Stop rules.** No kill. **Phase 3 is stuck**: picked in rounds 3 (question, declined), 4 (class taunt hold) and 5
(the user's DoTs) and still the bulk of uld1's deaths, so it is not picked again; question below. The nova pick
below is a new root cause (round 6 was the defensive picker).

**Ranking** across pools: phase 3 Immortal Guardians 28 (stuck); phase 1 Shadow Nova 19, plus uld2's collapse
downstream of its 1:14 nova (17 more); Corruptor 12; Induce Madness script kills 13; Squeeze 8; Dark Volley 6
(uld2's leftovers); Laughing Skull 3; Death Ray 2.

**Picked: Guardians die off the stack and catch the back line.** uld2's 0:36.7, 0:57.1 and 1:14.2 novas came from
Guardians 8.2, 9.4 and 9.3 yd from the middle at bearing 174-176° (the station is due west, 180°), 12.1-13.3 yd from
the back line: 13, 13 and 11 back-line hits, six back-line deaths at 1:14. Each stood on the tank Uldyaa, 2.9-3.8 yd
out, and the raid kept hitting it under 35% (the focus, the whole raid on it every frame at 0:36), the floor it would have parked at
off the stack. uld3's 0:54.4 and 1:05.0 the same
at 8.4 and 7.4 yd. Over the twelve pulls of windows 9-14, 151 phase 1 novas: every one that died within 15 yd of the
ranged spot caught the back line (11 novas, 137 hits, 9 deaths), none at 15.1-15.9 yd (8); by distance from the middle,
7 of 10 at 8-10 yd caught it, 5 of 18 at 6.5-8, 2 of 73 inside 5.5.

Root cause: core `2026_11_06_01` gave the Guardian's display 28465 a combat reach of 4 (was 0,
`data/sql/updates/db_world/2026_11_06_01.sql:2140`), the reach audit's "no stale site" missing two effects:

1. `YoggSaronDistanceFromMiddle` read `GetDistance2d` (`UldEncounter_YoggSaron.cpp:3218`), which subtracts it, so
   `YoggSaronGuardianOnTheStack` (≤ 6.5) took Guardians out to 10.5 yd: killable below the 35% park floor
   (`YoggSaronPhase1GuardianKillable`) and ignored by the back line's nova dodge (`GetYoggSaronNovaThreats`). The
   taunt pick (its own `GetDistance2d`, `:3267`) and `YoggSaronGuardianCountsForSara` (≤ 15) read the same 4 yd short.
2. A standing Guardian waits 2-6.2 yd off its tank (stationary samples: p50 3.7-4.7, p90 6.2), on the side it came
   from, so a tank inside its 6.5 / 2.8 leash (holding tanks sat a median 0.8-4.2 yd out) held Guardians to ~12 yd.

Bug, not a plan change: the doc's leash and stack are about where the Guardian dies, 6.5 yd from the middle by
centre. Fix (`UldEncounter_YoggSaron.h/.cpp`, `UldTriggers_YoggSaron.h/.cpp`, `UldActions_YoggSaron.cpp`):

- `YoggSaronDistanceFromMiddle` reads the centre (`GetExactDist2d`), so the stack, Sara-count and taunt tests (the
  taunt now through `YoggSaronGuardianOnTheStack`) mean what the doc says. The phase 1 AoE hold keeps the edge read
  (`GetDistance2d`, inline), since a player's area spell adds the target's reach. On the station's side 6.5 leaves
  the spot 15.0 yd off, the measured line.
- `YoggSaronPhase1TankPullSpot`: a bot tank in phase 1, in the room, outside the handover, holding a Guardian off
  the stack (its victim, the lowest such) walks to `…_P1_TANK_PULL_OFFSET` (1.5 yd) past the middle opposite it,
  until within `…_P1_TANK_PULL_ARRIVED` (1 yd). The Guardian follows to 6.2 − 1.5 + 1 = 5.7 yd at most, on the
  stack, and the tank never leaves the 2.8 yd cloud-free radius, so the control's walk (beyond 2.8) never fights it.
  The guardian positioning node carries it (trigger fires on the pull too; the action walks to the pull spot,
  else the middle), probe `yogg.p1pull` (`pull` / `held`).

Same room, Guardians and reach at 10 and 25, normal and hard mode; a human tank's Guardians park as before, only the
bot tanks pull. No shared code. Reader: `--phases` prints Guardian deaths within 15 yd of the ranged spot and the
tank pulls.

**Next window should show:** `--phases` `within 15 yd of the ranged spot` at 0 (here 0 / 3 / 2) and `reaching the
21.5 yd station (over 6.5 yd out)` under 5 / 5 / 4 of 13; `tank pulls onto the stack` above 0; `--novas` `back line
caught by a nova in phase 1` near 0 (here 2 / 14 / 13 bots); nova deaths no higher than 0 / 13 / 6; phase 1 no
longer than 137-161 s (parks cost time if the pull lags). Round 6's checks land in the same window.

**Seen, not picked.**

- Phase 3 in uld1 opened with six phase 2 leftovers (6.08M: three Crushers at 30-65%, two Corruptors at 100%);
  ranged put 98% into them (leftover Crusher first by design), 0% into Immortal Guardians, one Crusher died at
  +42.5 s; every Guardian left a tank within a median +4.0 s and ran at 90%+ for 79% of samples.
- `YoggSaronLowGuardians` and `GetYoggSaronNovaThreats` sweep by `GetCreatureListWithEntryInGrid`, which adds both
  sizes, so their 17 / 20 yd radii now reach Guardian centres at 22.5 / 25.5 yd: the nova ladder reads Guardians
  out of the nova's reach as a threat. Left while round 6 (the ladder) is judged.
- uld3 missed phase 3 by 0.9% of the Brain: wave 6 took 0.6%, and the wave 7 team was taken by Induce Madness
  before a door opened. Corruptor and Squeeze took 16 of its 18 phase 2 deaths before the script kills, from 10:19.
- `--novas` `resurrected straight back into it` matches deaths to any Rebirth or Reincarnation within 5 s, so one
  cast 0.3 s after uld2's 1:14 nova marked 11 deaths as rezzed: read it per target, not as a count.

**Question for the user (phase 3, stop rule).** Tried: the Empowering Shadows question (round 3, declined), the
class taunt hold (round 4), ranged DoTs on Yogg (round 5). With three leftover Crushers at phase 3, the leftover
Crusher rule kept every ranged on them for the whole phase while the Guardians stayed at full power. Should phase 3
ranged take only the lowest leftover Crusher first and the others after the Immortal Guardians? **Recommended: yes**:
one Crusher's Diminish Power is what the rule answers, and a phase spent on three leaves the tanks alone.

**User answers (2026-11-23).** Flame Shock: yes, elemental shamans keep it on Yogg in phase 3 like the other
ranged DoTs (built in round 8). Round 7's phase 3 Crusher question: not as asked, because the goal is to start
phase 3 with at most one Crusher alive; the user asked how many brain room cycles the bots need to bring the
Brain to 30%, and moved the next round to phase 2.

## Round 8 (2026-11-23, window 15a build c350347ff: round 6 built, round 7 not; window 14 for phase 2)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head c350347ff --pulls 10`: one valid pull per pool,
0 humans, Freya's 62670 on the raid. Phase 2 read over these three and window 14's (round 7's data) with
`yogg_saron.py --portals --tentacles --brain` and scratch scripts over snapshots, `cast`, `move`, `act` and
`note` rows: per wave the entries and clicks, the room's time split, the team's damage rate in the room and on
the Brain, the Brain's health.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261123-114441-12` | `603_12_yogg-saron_1795434326` | wipe 12:10, 32 deaths | 143.2 s | 602 s, 7 cycles: 10.0, 14.3, 7.1, 1.9, 5.2, 8.3, 0 (Brain at 53.2%) | never |
| uld2 | `tr-20261123-114420-11` | `603_11_yogg-saron_1795434306` | wipe 11:45, 31 deaths | 142.1 s | 452.5 s, 5 cycles: 18.4, 17.2, 8.3, 14.0, 12.2 | from 9:54.7, 122 s, Yogg 30 → 28.9% |
| uld3 | `tr-20261123-114320-10` | `603_10_yogg-saron_1795434245` | wipe 9:03, 31 deaths | 147.0 s | 364 s, 4 cycles: 10.1, 7.2, 5.4, 0 (77.2%; Induce Madness took cycle 4's team) | never |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 4, Sara's Blessing 1; phase 2 Corruptor 11, Squeeze 8, Grim Reprisal 3 (cycle 3, no
  healer below), Death Ray 1, Laughing Skull 1, Brain Link 1, Insane 1, Constrictor 1.
- uld2: phase 1 Shadow Nova 3; phase 2 Laughing Skull 2, Death Ray 1, Insane 1; phase 3 Immortal Guardian 19,
  Corruptor 4, Lunatic Gaze 1 (both tanks dead by +16 s of the first beacon).
- uld3: phase 1 Shadow Nova 10 (six at 1:48.68), Sara's Blessing 1; phase 2 Squeeze 6, Corruptor 4, Constrictor
  1, Malady 1, Brain Link 1, drained Insane below 1, Induce Madness script kills 6.

**Verdict on round 6 (nova countdown): working on its own check.** `--novas` `ladder row put up over another
still running on the same bot, in phase 1`: 0 / 0 / 0 (window 14: 2 / 2 / 2, every one Icebound Fortitude over
Anti-Magic Shell). Ladder casts 39 / 37 / 36 a pull (window 14: 41 / 20 / 41). Nova deaths 4 / 3 / 10, none
with a button up; round 7 (Guardians pulled onto the stack, the nova fix) was not in this build, and window 15
is pulling it now, so it is not judged here.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked; phase 2 is the user's new
direction and a new pick.

**Cycles to 30%, the user's question.** Five where phase 3 came (window 14 uld1, window 15a uld2); the other
three that left phase 1 never got there (window 14 uld3 30.9% after seven, window 15a uld1 53.2% after seven,
uld3 77.2% after four). Over the 25 cycles whose room cleared the Brain lost a median 10.5% (2-21%; Stormwind
15.9, Icecrown 13.6, Chamber 8.3). The platform stock went from 3.0-5.0M at cycle 1 to 7.5-25.2M by cycle 5-6.

**Why a cycle does so little.** The team on the Brain deals ~50k/s (nine damage dealers at ~6k/s), 0.57% of its
8.91M a second, and only from its first hit after the door until the 60 s cast ends. Medians per cycle: room
clear 30.8 s (Stormwind 29.0, Icecrown 28.5, Chamber 31.3), first Brain hit 2-4 s after the door from
Stormwind and Icecrown and 9-13 s from the Chamber, melee at the Brain 10-12 s after it (Chamber 18 s), exit
decided 6.1 s before the end, surfacing with 2.1-4.1 s spare. Inside, the team dealt 15-24k/s to the tentacles,
a third of its Brain rate, on ~430-480k of tentacles (53,790 each): melee walked 23-52% of the clear between
tentacles on 30-43 yd rings, fresh openers (an assassination rogue 3.5k/s on its first tentacle, ~6k/s on the
Brain), and Grim Reprisal's 40% hold after ~50k dealt. Ranked by Brain per cycle at 0.57%/s:

| Cause | Measure | Brain per cycle | Kind |
|---|---|---|---|
| Room clear | 30.8 s against ~15 s if the team cleared at its Brain rate after the walk in | ~9% | plan (Q1, Q2) |
| Stormwind/Icecrown stage tail, inside the clear | first staged bot to the door: median 10.3 / 10.5 s, 3-6 of 9 damage dealers waiting at the stage spot while 1-3 tentacles die to one bot each | ~2-3% net of the shorter walk, on two cycles in three | plan (Q1) |
| Melee walk to and from the Brain | ranged hit 2-4 s after the door and leave 3 s before the end by their exit portal; melee arrive 10-12 s after it and leave ~6.6 s before the end (31-34 yd to the exit at the 1.5× lead) | ~5% with 7-9 melee on the team | plan (Q2) |
| Chamber far end | team ends 147-166 yd from the melee spot, Brain hit 7 s later than from the other rooms | ~4% a Chamber cycle | layout (Q2 helps) |
| Exit margin | surfacing with 2.1-4.1 s spare | ~1.5% | user-set lead, left |
| **Portal entries (bug, picked)** | 135 of 395 clicks on a spent portal; 41 bot-waves in late (median 3.8 s, up to 18 s), 7 never; 75 of 260 entries over 2 s after the open; 26 bots holding their spot (18 in window 15a) re-assigned 11-40 yd away by the open's rebuild; 2 cycles without their healer | ~0.5% direct, plus deaths below: window 15a uld1's healerless cycle 3 lost 4 bots for cycles 4-7, which took 1.9 / 5.2 / 8.3 / 0% | bug |

**Why the platform loses the race.** At `_summonSpeed` 1 the spawns bring ~78k health a second (Crusher 2.69M every
50-60 s, Corruptor 0.81M every 30-40, Constrictor 0.1M every 15-20), ~130k after cycle 4 and ~190k after cycle 6,
held only during the stun (25-35 s of each 80). The platform dealt 17-45k/s live and 14-67k/s on stunned tentacles
(window 15a uld1 25.3 / 30.3, uld2 42.8 / 43.1, uld3 16.9 / 14.3; window 14 uld1 44.8 / 67.1, uld3 32.5 / 41.0),
under Diminish Power 63% of the Crusher-alive time in window 15a uld1. So the stock only grows, and faster each
cycle: the cycle count decides what phase 3 opens on. In cycle 4 it was already 6.1-10.7M with 2-4
Crushers, so even three cycles leave one or two Crushers for the last stun and the brain hold to take.

**Picked: bots click a portal that is not theirs, or one already used.** Root cause, three parts:

1. `YoggSaronUsePortalTrigger` / `YoggSaronUsePortalAction` (`UldTriggers_YoggSaron.cpp:443`,
   `UldActions_YoggSaron.cpp:1242` before the fix) clicked whatever portal stood within 2 yd, so a bot walking or
   dodging past another's spot took that portal.
2. A used portal stays 1 s: `boss_yoggsaron_descend_portal::OnSpellClick` (core `boss_yoggsaron.cpp:1900-1923`)
   teleports only while its npcflags are set, then clears them and despawns it after 1 s, and the spellclick row
   `(34072, 51347)` casts the visual either way. `YoggSaronPortalPlan` read any live portal as the bot's own or as
   the fallback (`UldEncounter_YoggSaron.cpp:1142-1153`), so the owner held and clicked a spent one, then walked to
   the nearest live portal, often spent or another's too.
3. The rebuild on the tick the portals appear re-picked every spot greedily in team order (`:1091`), moving bots
   already standing on their portal.

Evidence, window 15a uld1 cycle 3: Uldxac, the disc priest and the cycle's one healer, clicked at +0.4, +0.6 and
+0.9 s (51347 each, no Illusion Room) and never got in; Uldxag, off the plan, took a portal at +9.5 s; the room ran
without a healer and Grim Reprisal killed Uldxai twice and Uldxar, a skull's gaze Uldxaj, and Uldxav went Insane below in
cycle 4: four corpses for the rest of phase 2. Uldxap clicked a spent portal at +0.8 and +1.0 s, then the Death Ray dodge and the walk to the
nearest portal traded until `enter gaveup` at +11.9 s; in at +18.8 s.

Bug, not a plan change: the plan already gives each bot a spot and means `holding` to be clickable. Fix
(`UldEncounter_YoggSaron.h/.cpp`, `UldTriggers_YoggSaron.cpp`, `UldActions_YoggSaron.cpp`): `YoggSaronPortalOpen`
counts a portal only while it carries `UNIT_NPC_FLAG_SPELLCLICK`; `YoggSaronPlannedPortal` returns the open portal on
the bot's planned spot when its intent is `holding`, and the use trigger and action click only that; a bot whose own
portal is gone falls back to the nearest open portal whose spot no living teammate still on the platform holds
(`YoggSaronPortalClaimedByOther`); the portals-up rebuild keeps the spot of every team member within the click
radius of it. Same spots and portals at 10 (four) and 25, normal and hard mode; a human takes a portal as before and
the bot whose spot he took falls back. No shared code. Reader: `--portals` per wave prints entries over 2 s after the
open, clicks on a spent portal with each bot's delay, and portals taken by a bot off the plan (`spent_clicks`,
tested).

**Also built: Flame Shock** (the user's answer): `YoggSaronDotSpells` gives a ranged non-healer shaman Flame
Shock, refreshed like the other damage DoTs; the reader's `ranged DoTs on Yogg` already knows it.

**Next window should show:** `--portals` `clicked a spent portal` 0 every cycle (here 135 clicks by 48 bot-waves
over 28 cycles), `in over 2 s after the open` well under 2.7 a cycle (75 of 260), `assigned, walked and never got
one` near 0 (7), every cycle with its healer, no `taken by a bot off the plan`. Then Brain per cycle no lower than
the 10.5% median, and no cycle that loses a healerless team below. In phase 3, `ranged DoTs on Yogg` with Flame
Shock for the elemental shaman near 85% and `yogg.p3dot` `flame shock` rows. Round 7's checks land in window 15.

**Questions for the user** (plan changes, not built):

- **Q1, kill order inside.** In Stormwind and Icecrown a bot that cleared its share waits at the stage spot, so
  the last 1-3 tentacles die to one bot each while 3-6 of 9 damage dealers wait: a median 10.3-10.5 s from the
  first staged bot to the door. Should a done bot instead join the live tentacle with the fewest attackers, staying
  near the stage when it can? **Recommended: yes**: ~2-3% of the Brain on two cycles in three, against 2-4 s more
  walk from the far tentacles.
- **Q2, who goes in.** The brain team is melee first, so most of it reaches the Brain 10-12 s after the door
  (Chamber 18 s) and leaves ~6.6 s before the end, while ranged hit from the door side within 2-4 s and leave
  3 s before the end. Ranged first would add ~5% of the Brain a cycle, but leave melee on the platform, which may not
  hit a live Crusher (Crush re-aims on whoever swings at it), so the Crushers would die only in the stun or to the
  few ranged left. **Recommended: no, keep melee first**: the platform is already losing the Crusher race, and Q1
  plus this fix come first. Worth asking again if cycles stay at ~10%.
- **Answer to the user's question, for the goal.** At ~0.57% a second the team needs ~44 s on the Brain for 25% a
  cycle, out of 60 s whose room alone takes ~31 s; a 15 s room would still give ~20%. Expect four cycles at best on
  these rosters, not three, and one or two Crushers at the last stun.

**Seen, not picked.**

- uld2's phase 3 (the first in window 15a): ranged spent 99-100% on nine phase 2 leftovers (10.24M, three Crushers)
  for the whole phase; round 7's leftover Crusher question still stands.
- uld3's 1:48.68 nova killed six (four ranged, a healer, a melee): round 7's pull fix was not in this build.
- Chamber cycles took a median 8.3% against 13.6-15.9%: the team ends at the far ring; no inside order found that
  shortens the out-and-back walk overall.

**Review fixes.** The use-portal trigger now reads the plan, and a bot keeps `"diamond"` underground until its
room node renames it, so `YoggSaronPlannedPortal` returns nothing off the platform (`YoggSaronRoomOf` not
`ARENA`), like the enter-portal trigger: the arrivals sit 91-98 yd from the nearest portal, and a plan read past
the 100 yd portal search sees the portals down, rebuilds the next wave's slots mid-wave, and the platform's next
read rebuilds again without the held spots. The holder count above was re-measured: slot notes at each open
against each bot's last snapshot within 2 yd of its old spot.

**User answers (2026-11-23) to round 8's questions.** Q1 yes: in Stormwind and Icecrown a brain team bot that
has finished its share of tentacles joins the live tentacle with the fewest attackers, staying near the stage
spot when it can, instead of waiting at the stage spot (round 9 builds it, and checks the Chamber for the same
idle wait). Q2 yes, keep melee first in the brain team: no change.

## Round 9 (2026-11-23, window 15 build 523b2f60f: round 7 built, round 8 not)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 523b2f60f --pulls 10`: one valid pull per pool,
0 humans, Freya's 62670 on the raid in all three. Read with the full `yogg_saron.py` and scratch scripts over
snapshots, `act`, `cast`, `heal` and `note` rows (per wave the team's time split below by room state and target,
every Induce Madness charm with the bot's last action and long casts, reprisal holds against the heals they got).
Window 16 (build `2d7853f0e`, round 8) pulls Yogg-Saron last and had not reached it when this round closed, so
round 8 is not judged.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261123-125914-19` | `603_19_yogg-saron_1795438800` | wipe 11:33, 33 deaths | 137.9 s, 0 deaths | 361.9 s, 4 cycles: Stormwind 15.2, Icecrown 22.1, Chamber 13.2, Stormwind 19.4 | from 8:20 with one Corruptor left (0.66M), 205 s, Yogg 29.3 → 11.3% |
| uld2 | `tr-20261123-130035-20` | `603_20_yogg-saron_1795438881` | wipe 10:26, 30 deaths | 139.6 s | 449 s: Chamber 8.6, Stormwind 11.2, Icecrown 10.4, Chamber 0.2 (team charmed), Stormwind never cleared; Brain at 69.2% | never |
| uld3 | `tr-20261123-130215-21` | `603_21_yogg-saron_1795438981` | wipe 12:46, 33 deaths | 140.5 s | 519.7 s, 6 cycles: Stormwind 14.8, Chamber 7.7, Icecrown 18.3, Stormwind 11.4, Chamber 6.1, Icecrown 11.8 | from 11:00 with 8 tentacles (9.4M), 118.5 s |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 none; phase 2 none; phase 3 Immortal Guardian 33 (first +7.1 s, the first tank at +101.8 s).
- uld2: phase 1 Shadow Nova 1; phase 2 Death Ray 1, then Induce Madness: wave 3's hunter Uldyaj charmed in the
  brain room (killed by the script 8:05), wave 4's Chamber team of 9 charmed at 8:22 (script kills 9), the
  charmed raiders killed 9 on the platform (both tanks among them), Psychosis 2, Squeeze 1, and wave 5's
  Stormwind team, 7 bots under a collapsing platform, never cleared and was charmed (script kills 6).
- uld3: phase 1 Shadow Nova 3 (0:38, 1:14, 2:08); phase 2 Death Ray 1; phase 3 Immortal Guardian 27, Lunatic
  Gaze 1, Corruptor 1.

**Verdict on round 7 (Guardians pulled onto the stack, read from the centre): fixed.** `--phases` `within 15 yd of
the ranged spot` 0 / 0 / 0 (window 14: 0 / 3 / 2); `reaching the 21.5 yd station (over 6.5 yd out)` 1 of 12, 1 of
12, 2 of 13 (5 / 5 / 4 of 13); `tank pulls onto the stack` 17 / 15 / 12 (none before); `--novas` `back line caught
by a nova in phase 1` 0 / 0 / 0 bots (2 / 14 / 13); nova deaths 0 / 1 / 3 (0 / 13 / 6), Guardian deaths a median
3.0-4.6 yd from the middle; phase 1 137.9-140.5 s (137-161). Round 6's stack line 1 / 0 / 0 (uld1: an
Anti-Magic Shell over Icebound Fortitude at 1:57).

**Round 8 baseline from this window** (its portals built after it): clicks on a spent portal 13 / 7 / 14, entries
over 2 s after the open 13 / 14 / 22 of 143 taken, assigned and never got one 2 / 3 / 2, one portal taken off the
plan.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5), not picked. uld1 met the user's phase 2 goal: four
cycles, phase 3 with one tentacle up, and Yogg still went only 29.3 → 11.3% over 160 s with the ranged on
Guardians 68-100% of every 10 s.

**Ranking** across pools: phase 3 Immortal Guardians 60 (stuck); uld2's Induce Madness chain 28; Shadow Nova 4;
Death Ray 2; Lunatic Gaze 1; Corruptor 1. Brain per cycle over the 13 cycles whose team reached it: median 11.8%
(round 8: 10.5%), Stormwind 14.8, Icecrown 15.1, Chamber 8.2.

**Built first: Q1, the user's answer.** Team time below per wave (scratch, snapshots by `yogg.roomstate` and target):
`staged` took 8-21% of Stormwind teams' time and 5-18% of Icecrown's (uld2 wave 3: 49 s, three bots 16 s each),
while the last tentacles died to one bot each. `YoggSaronTickIllusionShare` (`UldEncounter_YoggSaron.cpp`): when a
bot's share leaves nothing allowed in a live room, `YoggSaronTentacleToJoin` allows the live tentacle with the
fewest attackers (room members, healers out, by `GetTarget`, `YoggSaronTentacleAttackers`), ties to the one
nearest the room's stage spot, keeping the bot's current one while no other has fewer; share note `joined`. Nothing
stages any more, so the `staged` room state, `yogg-saron illusion stage hold`, the stage walk (trigger and action)
and `…_STAGE_ARRIVED_RADIUS` are gone; the stage spots stay as the tie-break. **The Chamber has no such wait**:
it keeps plain spread (no share), and its teams spent no time staged; their still time without a target was the
reprisal hold (3-16%) and 1-2 s of gaps, so nothing was applied there. Same rooms at 10 and 25, normal and hard
mode, with or without a player (a human's target counts as an attacker). Reader: `--brain`'s door line prints
`joined a tentacle`.

**Picked: a cast that outlasts the exit (inside uld2's Induce Madness chain).** Over every phase 2 trace since
window 9 (18 pulls), each Induce Madness charm with the bot's last action and long casts: uld2's hunter Uldyaj
began Revive Pet (982, 8.8-9.2 s) in the brain room at 6.9 s (window 9), 7.8 s (15a) and 5.8 s (15)
before the end and was charmed every time, with no `yogg.exit` verdict: no node runs while the bot casts (uld2
window 15: `revive pet` OK at 6:56.83, its next row at 7:05.75, teleported). `YoggSaronExitHoldCastMultiplier`
held cast-time spells only once the bot was latched leaving, and the latch comes at the lead (3 s here, 9 yd from a
portal). The rest of the chain is not a bug of this kind: wave 4's Chamber cleared at 45.9 s (two of eight damage
dealers sat 26-28 s in reprisal holds the healer never ended, a tenth bot never got a portal), and the other team
charms since window 9 came from clears that opened the door 1.7-13.8 s before the end, or never, leaving no
reachable portal.

Bug: the strategy means a brain room bot to leave on its lead. Fix (`UldEncounter_YoggSaron.h/.cpp`,
`UldMultipliers_YoggSaron.cpp`): the exit read keeps the lead it computes per bot (`exitLeadMs`,
`YoggSaronExitLeadMs`); `YoggSaronInduceMadnessLeftMs` reads the cast. In the brain room before the latch, the
multiplier zeroes a cast-time spell, channel or ability lock whose cast time (channels and locks: duration) plus the
lead exceeds the time left; latched, it holds them all as before. Instants are never held. Same room at 10 and 25,
normal and hard mode, with or without a player. Reader: `--brain`'s `caught by it` prints the cast a bot that never
decided was still in (`cast_at_end`, tested); here `casting Revive Pet 982 from 5.5 s left`.

**Next window should show:** `--brain` door lines in Stormwind and Icecrown with `0/N staged` and `joined a
tentacle` above 0, share `joined` rows; Stormwind and Icecrown room clears under this window's (Stormwind 24.1-32.7
s, median 28.9; Icecrown 18.6-32.0, median 23.6); Brain per cycle above 11.8%. No `caught by it` bot `casting …`
and uld2's Uldyaj never charmed. Round 8's portal checks against the baseline above, and Flame Shock on Yogg in
phase 3.

**Seen, not picked.**

- Reprisal holds the one room healer cannot end: 20 / 177 / 122 s held a pull here, 25 holds over 10 s in windows
  14-15; uld2 wave 4's two ended only at the 15 s Induce Madness release. During such holds the healer's casts
  went mostly to others (Renew, Prayer of Mending, Circle of Healing on bots at 28-90%), 0-3 to the held bot.
  Question below.
- uld1's phase 3 (the first opened as the user wants): ranged on Guardians over the 30% floor 90-100% of the phase,
  every fresh Guardian off its tank at +4 s (13 of 17 to melee), Yogg −0.11%/s; still the stuck item.
- Chamber cycles lose a median 7.7% against 14.8-15.1%: the team ends 161-169 yd from the melee spot and the room
  clear runs 22.6-45.9 s.

**Question for the user.** In an illusion room, should the room's healer heal a reprisal-held bot first, since it
deals nothing until 70%? **Recommended: yes**: uld2's wave 4 lost two of eight damage dealers for 26-28 s of a 46 s
clear, and the charm that followed wiped the pull; the risk is a mate under Grim Reprisal waiting a heal longer.

**Review fixes.** `YoggSaronTentacleToJoin` also keeps the bot's current tentacle while no lower GUID room member is
on it, the spread's settle rule. A joined bot's share allows only the one tentacle it returns, so `SpreadTarget`'s
own keep never applies, and two joiners on one tentacle that both read another with fewer attackers before either
switched would leave together and come back together. The Icecrown orphans, whose cluster's last tentacle dies
under all of them at once, are the likely case.

## Round 10 (2026-11-23, window 16 build 2d7853f0e: round 8; window 17 build 8bc2a82d3: rounds 8 and 9)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 2d7853f0e --pulls 10` and `--head 8bc2a82d3`: one
valid pull per pool per window, 0 humans, Freya's 62670 on the raid. Read with the full `yogg_saron.py` and scratch
scripts (`scratchpad/yogg-r10/`) over snapshots, `note`, `cast`, `act` and `move` rows: per wave the team by role,
its damage on tentacles and on the Brain, where each bot stood when the door opened and when it reached the Brain,
where joiners went, late portal entries against the hazards at their spot, phase 1 raid damage per window.

| Window | Pool | Run | Trace | Out | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| 16 | uld1 | `tr-20261123-141451-20` | `603_20_yogg-saron_1795443342` | wipe 12:02, 32 deaths | 5: Icecrown 21.0, Chamber 9.5, Stormwind 9.6, Icecrown 19.2, Chamber 10.7 | from 9:45.9 with 3 tentacles (Crushers 4.7, 94.0%; Corruptor 92.4%), Yogg 30 → 19.7% |
| 16 | uld2 | `tr-20261123-141451-21` | `603_21_yogg-saron_1795443347` | wipe 11:32, 31 | 5: I 18.3, C 7.0, S 12.9, I 23.0, C 8.8 | from 9:42.7 with 6 (Crushers 42.2, 25.3, 88.7%; Corruptors 14.8, 74.4, 83.4%), 30 → 24.8% |
| 16 | uld3 | `tr-20261123-141411-19` | `603_19_yogg-saron_1795443297` | wipe 11:28, 31 | 5: C 13.6, S 17.1, I 17.3, C 9.8, S 12.2 | from 9:38.9 with 5 (Crushers 92.3, 98.0%; Corruptors 21.8, 68.2, 96.0%), 30 → 24.7% |
| 17 | uld1 | `tr-20261123-145333-8` | `603_8_yogg-saron_1795445659` | wipe 11:49, 32 | I 14.3, C 8.1, S 11.5, I 6.6, C 0.8, S never cleared; Brain 58.8% | never |
| 17 | uld2 | `tr-20261123-145233-7` | `603_7_yogg-saron_1795445599` | wipe 10:24, 30 | S 10.8, I 5.1, C 1.3, S 2.3, I never cleared (three healers); 80.5% | never |
| 17 | uld3 | `tr-20261123-145554-9` | `603_9_yogg-saron_1795445800` | wipe 14:10, 33 | C 9.6, S 15.0, I 13.7, C 4.9, S 3.6, I 12.2, C 1.5, S never cleared; 39.6% | never |

**Cycles to 30%:** window 16 five in every pull, the first window where all three reached phase 3; window 17 none
(six, five and eight cycles, the Brain at 58.8 / 80.5 / 39.6%). Phase 3 opened with 3 / 6 / 5 tentacles, two,
three and two of them Crushers (uld1's 4.7% one died at +4.1 s), against the user's goal of at most one.

Deaths by mechanic (a rezzed bot dying again counts twice):

- w16 uld1: phase 1 Shadow Nova 2 (Uldxai twice); phase 2 Death Ray 1; phase 3 Immortal Guardian 29.
- w16 uld2: phase 2 Death Ray 1, Induce Madness script kill 1 (Uldyaj); phase 3 Immortal Guardian 29.
- w16 uld3: phase 1 Shadow Nova 2 (Uldzaj twice); phase 2 Corruptor 1; phase 3 Immortal Guardian 28.
- w17 uld1: phase 1 Shadow Nova 6 (three ranged at 1:10.9); phase 2 Laughing Skull 1, Death Ray 1, Squeeze 8,
  Corruptor 7, Psychosis 1, Induce Madness script kills 8 (cycle 6's team, room never cleared).
- w17 uld2: phase 1 Shadow Nova 6 (four melee at 1:51.75); phase 2 Grim Reprisal 1, Laughing Skull 2, Squeeze 5,
  Corruptor 6, Malady 1, Psychosis 2, Brain Link 1, Induce Madness script kills 6.
- w17 uld3: phase 1 Shadow Nova 4; phase 2 Laughing Skull 4, Death Ray 3, Squeeze 8, Corruptor 8, Brain Link 2,
  Psychosis 1, Induce Madness script kills 3.

**Verdict on round 8 (own-portal clicks, Flame Shock): spent clicks fixed, the rest not.** Clicks on a spent portal
0 in every cycle of both windows (window 15: 13 / 7 / 14). Entries over 2 s after the open 26 / 23 / 20 of 50
(w16) and 22 / 18 / 28 of 58 / 41 / 74 (w17) against 13 / 14 / 22 of ~48 a pull in window 15: no better. Never got
one 0 / 0 / 0 (w16), 2 / 3 / 7 (w17, most in collapse waves). A cycle without its healer: w16 uld3 cycle 1 (ten
melee, the bug picked below), w17 uld3 cycle 5 (Uldzac assigned, walked, never got a portal) and cycle 8.
Flame Shock on Yogg 88 / 92 / 87% (w16; w17 had no phase 3), `yogg.p3dot` `flame shock` rows.

**Verdict on round 9: the join made cycles worse; the exit cast hold works.** `joined` rows 15-29 a pull, 4-6 bots a
Stormwind or Icecrown wave. Room clears against window 15 (Stormwind 28.9, Icecrown 23.6) and window 16, the same
build staged: Stormwind 31.6 (24.5-39.8) and Icecrown 29.7 (26.0-37.1), w16 28.6 and 22.1. At the door nobody
stood within 10 yd of the stage spot (w16: 12 bot-waves over its 9 such waves), melee reached the
Brain a median 11.7 s after the door (w16 9.8 s), the first Brain hit came 7.1 s after it (w16 4.4 s), and
Stormwind / Icecrown cycles took a median 11.2% (w16 17.3%). All 30 joins that took a tentacle took one
53-85 yd from the stage, 26 of them with none inside 40 yd alive: the last tentacles are the far ones, so a joiner
ends the clear
there instead of walking back to the door. Joiners dealt 30k / 64k in all (uld1 / uld3), mostly walking 22-35 yd
to their tentacle. The Chamber, untouched by it, also slowed (median 27.2 → 36.0 s), so not all of it is the join:
w17's teams were weaker (16 phase 1 deaths left 1-4 melee dead, uld2's cycles 1-4 went down with 1-5 melee).
Exit hold: no `caught by it` bot casting; 40 holds in uld1 (Army of the Dead 8, Slam 6, Frostbolt 5). uld2's
Revive Pet hunter Uldyaj was charmed again at 7:05, casting nothing: the Chamber cleared at +38.5 s and he
reached the brain room with 3.9 s left, 37 yd from the portal he walked to.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5). Rounds 8-10 picked three different phase 2 failures.

**Ranking** across the six: phase 3 Immortal Guardians 86 (w16, stuck); w17's phase 2 collapse 59 (Corruptor 21,
Squeeze 21, Induce Madness 17, all from cycle 4-5 on with 10-22M of tentacles on the platform); Shadow Nova 20
(16 in w17); Laughing Skull 7; Death Ray 6; Psychosis 4; Brain Link 3; Malady, Grim Reprisal 1 each.

**Top: the collapse is slow cycles, and its plain cause is round 9's join, a plan question** (below, not built).
The rest of w17's loss: phase 1 raid damage was the same in all three windows (80-104k/s), so the bots were not
weaker; the teams were (dead and benched melee), and with the per-second Brain rate unchanged once the team hits
(0.80 against 0.86%/s, uld1 cycle 1), the cycle lost its seconds to the clear and the walk.

**Picked, a bug: the brain team drops its healer when the melee fill it.** `GetYoggSaronBrainTeam`
(`UldEncounter_YoggSaron.cpp:1014-1022` before the fix) built melee, the first healer, ranged, other healers, then
cut to the spot count, so ten living unbenched melee at 25 (roster C has exactly ten) or four at 10 pushed the
healer off. w16 uld3 cycle 1: ten melee went down, no healer (w15 and w17 uld3 each lost a melee in phase 1, so it
did not show). The doc's rule is "melee first, then exactly one healer". Fix: with a healer available the melee band
stops one slot short. Same at 10 and 25, normal and hard mode, with or without a player (a human non-tank master
already takes one slot off the size). No shared code. Reader: `--portals` wave lines print the team by role and
`NO HEALER` (`room_team_roles`, tested).

**Next window should show:** every `--portals` wave line with `heal 1` unless its healer missed the portal, and a
uld3 cycle with ten melee alive going down as nine melee and a healer. Round 9's join is still built, so cycles
should read as w17's unless the user answers the question first.

**Question for the user (round 9's join, a plan change).** Finished brain team bots that join a tentacle end the
clear 53-85 yd from the door instead of at it, and the clear got no shorter. Should a finished bot go back to
waiting at the stage spot when no live tentacle is within 40 yd of it (`…_STORMWIND_HELPER_RADIUS`, the strategy's
"near the stage"), joining only one inside that? **Recommended: yes**: melee reached the Brain ~2 s sooner and the
first hit ~3 s sooner when staged, about 2% of the Brain on two cycles in three; nothing measured paid for the join.

**Seen, not picked.**

- Late portal entries: of 18-28 a pull, 43% had a Death Ray within its 14 yd clear radius of the bot's spot at the
  open, most trading the phase 2 spacing node against the portal walk; 2-5 a pull were moved to a farther spot
  by the portals-up rebuild, which keeps only bots within 2 yd of theirs.
- Phase 1 double novas: w17 uld2 1:47.86 / 1:51.75 (3.9 s apart, four melee dead) and uld3 1:00.57 / 1:05.33: the
  raid took a second Guardian under 30% while the first waited out the gap, then Death and Decay ticks, Deep
  Wounds, running DoTs and 0-5 `… on attacker` DoT casts a pull on parked Guardians (uld2: Curse of Agony at 1:50.3
  and Corruption at 1:51.3 on a 3% one) finished it inside the gap.
- w17 uld1 1:10.92: a Guardian dying 2.6 yd from the middle hit 20 raiders: cloud dodges had left the back line at
  18.2-19.5 yd from the middle, 16.1-17.4 yd from it; three ranged died.

**Review fixes.** A non-tank healer human master already counts as the team's one healer, so with him no bot
healer goes and the melee fill the bot slots: the fix as built sent a bot healer beside him and one melee fewer,
two healers in a room whose rule is exactly one.

## Round 11 (2026-11-23, window 19 build 99188e0f1: round 10 built, round 9's join still in)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 99188e0f1 --pulls 10`: one valid pull per pool, 0
humans, Freya's 62670 on the raid. Read with the full `yogg_saron.py` and scratch scripts (`scratchpad/yogg-r11/`)
over `note`, `move`, `cast` and snapshot rows: per late portal entry the bot's intents and accepted walks from
25 s before the open, slot changes at the open's rebuild, the corridor trash's path, exit walk times.

| Pool | Run | Trace | Out | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|
| uld1 | `tr-20261123-171514-15` | `603_15_yogg-saron_1795454160` | wipe 12:25, 33 deaths | 6: I 20.0, C 2.3, S 16.8, I 13.6, C 5.1, S 12.2 (held from 36.0%, phase 3 4.4 s before the end) | from 10:53.6 with 11 tentacles (9.47M; Crushers 8.7, 78.7, 96.7%), Yogg 30 → 27.2% |
| uld2 | `tr-20261123-170952-13` | `603_13_yogg-saron_1795453838` | wipe 13:50, 31 | 7: S 13.8, I 14.6, C 9.3, S 13.0, I 12.0, C 5.8 (held from 36.1% at 10.2 s left, survived at 31.5%), S 1.6 (held, phase 3 2.7 s before the end) | from 12:22.7 with 15 (17.50M; six Crushers 30-100%), 30 → 28.2% |
| uld3 | `tr-20261123-171333-14` | `603_14_yogg-saron_1795454059` | wipe 11:38, 30 | 5: S 18.0, C 9.4, I 18.9, S 13.8, C 9.9 (held from 36.0% at 9.5 s left, survived at 30.0%, phase 3 7 s after the end) | from 9:56.5 with 7 (6.70M; Crushers 72.5, 99.5%), 30 → 25.5% |

**Cycles to 30%:** six, seven and five; window 16 five in all three, window 17 none. Phase 3 opened with 11 / 15 / 7
tentacles, three, six and two of them Crushers: the user's goal of at most one was not met. Brain per cycle, held
cycles left out: Stormwind / Icecrown median 14.2% (window 17 11.2%, window 16 17.3%), Chamber 7.2% (2.3-9.4). Room
clears: Stormwind 24.6 s, Icecrown 23.1, Chamber 31.4 (window 17 31.6 / 29.7). From Stormwind and Icecrown the first
Brain hit came a median 8.8 s after the door (window 16 4.4, window 17 7.1), melee on the Brain at 13.8 s (9.8 / 11.7),
4-6 joiners a wave ending at the far tentacles.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 5 (Uldxai twice; 1:10.6 a Guardian at the middle caught 8 of the back line, Uldxau
  finished by Sara's Blessing; 2:04.9 a leftover killed by splash 5.9 s after the last nova, Uldxas and Uldxau);
  phase 2 none; phase 3 Immortal Guardian 23, Corruptor 2, Faceless Horror 2, Lunatic Gaze 1.
- uld2: phase 1 Shadow Nova 1; phase 2 Death Ray 1, Corruptor 1; phase 3 Immortal Guardian 22, Corruptor 5 (four
  inside the collapse at 13:09-13:13), Lunatic Gaze 1.
- uld3: phase 1 none; phase 2 Corruptor 1; phase 3 Immortal Guardian 23, Faceless Horror 2, Void Beast 2, Brain Link
  1, Deafening Roar 1.

**Verdict on round 10 (one healer per brain team): fixed.** Every `--portals` wave line reads `heal 1`, 18 of 18
(window 16 uld3 cycle 1 went down with ten melee). uld3 (roster C, ten melee, no death before 9:19) sent cycles 1 and
2 down as nine melee and a healer. Phase 2 deaths 0 / 2 / 1 (window 17: 59 in all).

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked. Rounds 8-11 picked four different phase 2
failures (round 8's portal clicks fixed the spent clicks; this is the late entries it left).

**Ranking** across pools: phase 3 Immortal Guardians 68 (stuck); Corruptor 9 (7 in phase 3, from the leftovers);
corridor trash 6 (harness, below); Shadow Nova 6; Lunatic Gaze 2; Death Ray, Brain Link, Deafening Roar 1 each. Phase 2
is nearly deathless now, so the pick is the user's direction: cycles to 30%.

**Picked: brain team bots are off their portal spot when the portals open.** 83 of 180 entries came over 2 s after
the open (21 / 38 / 24), 9 of 18 waves with their healer 2-15 s late. 55 bot-waves had stood on their spot
(`holding`) and were off it at the open: 28 walked off by `yogg-saron body detour`, 22 by the phase 2 spacing dodge
(meant), the rest by the portal walk's own re-route or nothing recorded. An entry whose walk carried a detour walk
came a median 2.8 s late (21 of 32 over 2 s), the rest 0.7 s (62 of 148); windows 16-17 4.4 against 0.2 s (73 of 96).
And the open's rebuild then handed 6 bots that stood 2.7-7.4 yd off their spot a farther one (7.7-16.2 yd); a
seventh reads so only because a Constrictor's Lunge moved it at the open.

uld1 wave 2, the window's worst cycle (Chamber, 37.1 s clear, Brain −2.3%): Uldxac, the disc priest and the room's
healer, reached slot 8 at 4:36.37 (`holding`); at 4:36.67 the detour walked it toward (1996.2, −44.1), after a
Constrictor across the body; at the open (4:37.77) it stood 7.2 yd off, the rebuild gave slot 8 to Uldxan (melee,
detoured off its own slot 9 the same way) and Uldxac slot 2, 16 yd off; in at +15.2 s, and the room ran with its
healer 33.7 yd from the middle. uld2 wave 5: Uldyap holding at 8:38.98, detoured at 8:39.24 toward a Crusher across
the body, grabbed by a Constrictor 18 yd off its spot at 8:41.9, in at +19.3 s.

Root cause, two parts:

1. `YoggSaronBodyDetourTrigger::IsActive` (`UldTriggers_YoggSaron.cpp:665-688`) has no portal gate. The detour walks
   toward the bot's target the way reach does, but it is its own node (`ACTION_RAID − 1`), not a `Family::Reach`, so
   `yogg-saron portal spot hold` (`UldDefinition_YoggSaron.cpp:151`) never blocks it, and under `holding` the portal
   walk (`ACTION_RAID`, `UldTriggers_YoggSaron.cpp:394-407`: spreading and late only) does not run to outrank it.
   Window 19: 32 detour walks under a pending intent (30 `holding`, 2 `late`); windows 16-17: 86.
2. The plan's assignment loop (`UldEncounter_YoggSaron.cpp:1132-1158` before the fix) gave the free spots in team
   order, so at the open's rebuild an earlier off-spot bot took the spot of a later one standing a few yards from it.

Bug, not a plan change: the plan already means a bot to stand on its spot until its portal appears. Fix
(`UldTriggers_YoggSaron.cpp`, `UldEncounter_YoggSaron.cpp`): the body detour stands down while
`YoggSaronPortalWalkPending` (spreading, holding, late); the plan gives free spots by nearest pair, the closest free
bot and spot first, repeatedly, holders within the click radius still kept first. Same spots at 10 (four) and 25,
normal and hard mode; a human takes his own portal as before. No shared code. Reader: `--portals` prints `body detour
walks while holding a portal spot`, and per wave `left a held spot before the open` by the walks that took them
off and `moved off a near spot by the open's rebuild` (`walks_while_holding`, `left_held_spot`, `rebuild_losses`,
tested).

**Next window should show:** `body detour walks while holding a portal spot: 0` (here 9 / 13 / 8); no `yogg-saron
body detour action` in any `left a held spot` line (here 8 / 12 / 8 bot-waves); `moved off a near spot` near 0 (here 1
/ 3 / 3, one a Constrictor's Lunge at the open); `in over 2 s after the open` under 21 / 38 / 24; no healer in over 5 s
late (here 6 waves). Brain per cycle no lower than 14.2% (Stormwind, Icecrown) and 7.2% (Chamber); round 9's join is
still built, so read the fix on the entries.

**Harness, for the orchestrator (DC, by analogy with the Freya, XT-002 and Kologarn trash).** The Descent into Madness
still holds two Faceless Horrors (33772, 2.36M each) at (1880, 78, 342) and (1821, 77, 342), ~100 yd north-west of
Sara, which a real raid has cleared. An enhancement shaman's Feral Spirit wolves, left on the platform while the shaman
is in the Stormwind room below, path toward its x/y and out the corridor: uld3 3:52 pulled one onto the platform, a
warlock pet held it through phase 2, it summoned a Void Beast (33806) at 6:21, and the two killed 4 in phase 3; uld1
10:23 the same, 2 deaths. Recommended: despawn both on `uld-yogg`.

**Question for the user (exit lead, the user's 1.5×).** Over six pulls (windows 16 and 19), 241 melee exits from the
Brain: decided 6.6 s before the end, surfaced a median 3.1 s later (p90 3.3, max 6.0), 3.6 s to spare (p10 3.3). At 1.2×
the lead for the usual 31 yd is 5.3 s: 1.3 s more for every melee on the Brain, ~0.8% of it a cycle, ~5% over six;
the one 6.0 s exit would have been charmed. **Recommended: yes, 1.2× for one window.**

**Still open with the user, not built:** a finished bot goes back to the stage wait unless a live tentacle is within
40 yd (yes); an illusion room's healer heals a reprisal-held bot first (yes).

**Seen, not picked.**

- The brain hold cannot finish a late start: held from 36.0-36.1% with 9.5-10.7 s left, the Brain survived at
  30.0-31.5% (uld2 here, cost a seventh cycle and 10 → 15 tentacles; uld3 here; window 16 uld1; window 14 uld3 at
  34.6% with 12.6 s left). The hold took nothing from those teams (they never reached 32%); they were too slow.
- uld1's 1:10.6 nova: a Guardian dying at the middle caught 8 of the back line, as window 17 uld1's at 1:10.9 did (cloud
  dodges leave the back line 16-19 yd out).
- Chamber cycles 2.3-9.9%: clears 27.9-37.1 s with melee walking 52-65% of them, then 146-169 yd to the melee spot.

**Review fixes.** The detour stands down only under `yogg-saron portal spot hold` (`YoggSaronHoldingPortalSpot`),
where reach does too. Spreading or late, a portal walk that gave up (17-64 `enter gaveup` notes a pull) hands the
tick to reach, and only the detour keeps reach off the body: uld1's two late detours (Uldxai 4:43.4 and 4:44.3, walk
given up) stood in for a `reach melee` whose line passed 13.2 and 14.4 yd from the middle (8.2 yd a few ticks
before), at the 13.3 yd knockback's edge. The 30 holding detours stay gated. `left_held_spot` no longer raises when a hold and the next intent share a millisecond.
Nearest pair re-run on this window's positions at each open keeps 4 of the 6 near bots; Uldxac and Uldzam lose their
spot to a nearer bot either way, so `moved off a near spot` falls only as far as the gate keeps bots on their spot.

**User answers (2026-11-23) to the two open questions.** (1) Yes: an illusion room's healer heals a bot held by
Grim Reprisal first. (2) Yes: a brain team bot that finished its share goes back to the stage wait unless a live
tentacle is within 40 yd of the stage spot, and joins only a tentacle inside that 40 yd (narrows round 9's join).
Round 12 builds both. The exit lead question (1.5× to 1.2×) stays open and is not built.

## Round 12 (2026-11-23, window 21 build 90400b39c + DC 66174c7: round 11 built, the Faceless Horrors despawned)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 90400b39c --pulls 10`: one valid pull per pool, 0
humans, Freya's 62670 on the raid, no DC veto inside a pull. Read with the full `yogg_saron.py` and scratch scripts
(`scratchpad/yogg-r12/`: portal entries per role, Horror and Void Beast units, rezzes) over `cast`, `note` and
snapshot rows. Window 19's report (`scratchpad/window19/window19-yogg-saron.md`) is the baseline.

| Pool | Run | Trace | Out | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|
| uld1 | `tr-20261123-190822-14` | `603_14_yogg-saron_1795460948` | wipe 11:39, 32 deaths | 5: I 20.6, S 11.7, C 12.9, I 11.8, S 13.0 (held from 36.2% at 12.2 s left, phase 3 0.5 s after the end) | from 9:44.8 with 6 tentacles (4.18M; Crushers 7.0, 6.4, 95.4%), 128 s, Yogg 30 → 25.7% |
| uld2 | `tr-20261123-191123-15` | `603_15_yogg-saron_1795461129` | wipe 14:25, 30 | 7: I 15.7, S 12.8, C 8.8, I 13.9, S 11.5, C 4.2, I 1.8 (held from 33.1% at 16.7 s left with 26 tentacles up, survived at 31.3%); wave 8's six bots never opened a door | never |
| uld3 | `tr-20261123-190742-13` | `603_13_yogg-saron_1795460907` | wipe 13:38, 32 | 5: I 21.9, S 11.7, C 8.3, I 15.1, S 12.9 (held from 36.1% at 14.0 s left, phase 3 4.4 s before the end) | from 9:39.1 with 3 (1.44M; one Crusher at 12.3%, dead at +7.1 s), 253 s, Yogg 30 → 7.5% |

**Cycles to 30%:** five, none (seven cycles, Brain at 31.3%) and five; window 19 six, seven and five. Phase 3 opened
with 6 / – / 3 tentacles (window 19: 11 / 15 / 7). uld3 met the user's goal of at most one Crusher, and its phase 3
took Yogg to 7.5%, the lowest yet (11.3% in window 15); uld1 opened with three, two of them under 7.1%. Brain per
cycle, held cycles left out: Stormwind / Icecrown median 13.4% (window 19 14.2%), Chamber 8.6% (7.2%). Room clears
Stormwind 26.1 s, Icecrown 25.1, Chamber 28.1 (24.6 / 23.1 / 31.4). From Stormwind and Icecrown the first Brain hit
came a median 8.5 s after the door and melee were on the Brain at 14.0 s (8.8 / 13.8), with 5-7 joiners a wave.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 3 (Uldxai, the enhancement shaman, three times: Reincarnation stood him up on the stack
  0.2 s after the 2:04.5 nova, and he was back up 1.5 s and 3.2 s after the next two); phase 2 Crush 1 (Uldxat,
  2:37.6); phase 3 Immortal Guardian 28 (first at +47.3 s, both tanks by +80 s).
- uld2: phase 1 Shadow Nova 4 (one nova at 1:16.5, two melee and two ranged); phase 2, all from 11:32 (cycle 7 on,
  26 tentacles up): Corruptor 13 (Curse of Doom 8, Draining Poison 5), Squeeze 6, Crush 1, Psychosis 1, Induce
  Madness script kills 5.
- uld3: phase 3 Immortal Guardian 32 (two finished by Drain Life; first at +78.3 s, both tanks at 13:01-13:02). No
  death in phases 1-2.

**Verdict on round 11 (body detour held on a held portal spot, nearest-pair spots): fixed.** `body detour walks while
holding a portal spot` 0 / 0 / 0 (window 19: 9 / 13 / 8), and no `left a held spot` line names the detour (8 / 12 / 8
bot-waves): what is left is the phase 2 spacing dodge (meant), Malady and the portal walk. `moved off a near spot by
the open's rebuild` 0 in all 18 waves (1 / 3 / 3). Entries over 2 s after the open 15 / 20 / 18 of 50 / 72 / 50 (21 /
38 / 24 of 60 / 70 / 50), median entry 0.2-0.3 s (0.2 / 2.4 / 1.8). Healers: over 5 s late in 4 waves (6), median
entry 0.2 s (1.75 s). Brain per cycle did not rise: round 9's join is still in this build.

**Verdict on the Horror despawn (DC `66174c7`): fixed.** No Faceless Horror (33772) or Void Beast (33806) unit in any
of the three traces, and no death to either (window 19: Faceless Horror 4, Void Beast 2).

**Reader fix.** `--portals` read one plan rebuild whose `yogg.portalslot` rows straddled a millisecond as two plans,
and named bots on their own spot as `taken by a bot off the plan` (uld1 wave 2: six, uld3 wave 5: three). It now folds
rows within 50 ms into one plan (`plan_rounds`, tested); re-read, every wave has 10 assigned and none off the plan.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked. This round builds the user's two answers.

**Ranking** across pools: phase 3 Immortal Guardians 60 (stuck); uld2's phase 2 collapse 26; Shadow Nova 7; Crush 1.

**Built: the user's two answers** (`UldEncounter_YoggSaron.h/.cpp`, `UldTriggers_YoggSaron.h/.cpp`,
`UldActions_YoggSaron.h/.cpp`, `UldDefinition_YoggSaron.cpp`):

1. **Stage wait, join only near the stage.** `YoggSaronTentacleToJoin` takes only live tentacles within
   `…_STAGE_JOIN_RADIUS` (40 yd) of the room's stage spot, by the same key as round 9 (fewest attackers, then nearest
   the spot, current one kept). With none, the share latches `staged`: the room state reads `staged`, the illusion
   room node's stage walk (`StageRequired` / `WalkToStage`, arrival `…_STAGE_ARRIVED_RADIUS` 1.5 yd) and `yogg-saron
   illusion stage hold` come back as round 9 removed them. For the measure: in window 17 all 30 joins that took a
   tentacle took one 53-85 yd from the stage, and window 16 (staged) had melee on the Brain at 9.8 s and Stormwind /
   Icecrown cycles at 17.3%.
2. **Reprisal heal first.** `yogg-saron reprisal heal` (`ACTION_RAID − 1`, under the healer station walk, above every
   class heal band and Nature's Swiftness): a bot healer in an illusion room casts a direct heal on the lowest held
   room mate under 70% in heal range and sight (`YoggSaronReprisalHealTarget`), while its own health is 40% or more.
   Spells by class (`YoggSaronReprisalHealSpell`): Penance, Flash Heal, Renew if missing; Riptide, Healing Wave,
   Lesser Healing Wave; Holy Shock, Holy Light, Flash of Light; Rejuvenation if missing, Swiftmend, Nourish. Probe
   `yogg.reprisalheal` (spell). Baseline here: `--brain` `heals in a hold` (new, tested) 14 / 16 / 12 heals on a held
   bot against 21 / 23 / 17 on others in its room (window 19: 41 / 53, 35 / 75, 7 / 28); holds 11 / 10 / 9, median 6.6
   / 3.8 / 3.5 s.

Same rooms at 10 and 25, normal and hard mode. With a player: his target counts as an attacker in the join, and he
is never held (the hold latches in each bot's own tick), so a bot healer puts only held bots first; a human healer
heals as he chooses. No shared code.

**Next window should show:** `--brain` door lines in Stormwind and Icecrown with `staged` above 0 and fewer than 5-7
`joined a tentacle` (0 in Icecrown, see the review note); `room shares` and `room states` with `staged`; melee on the Brain sooner than 14.0 s and the
first hit sooner than 8.5 s after the door; Stormwind / Icecrown Brain per cycle above 13.4%. `heals in a hold` mostly
on the held bot, `reprisal heal` rows by spell, hold medians under 6.6 / 3.8 / 3.5 s. Round 11's entry numbers no
worse.

**Seen, not picked.**

- uld2's collapse: cycle 6 (Chamber) took 4.2% and cycle 7 started its hold from 33.1% with 16.7 s left and 26
  tentacles up, survived at 31.3%, and the next team never opened a door; the brain hold cannot finish a slow cycle
  (round 11's note again).
- Healers still entered over 5 s late in 4 waves (uld1 6.1 and 12.2 s, uld2 8.2, uld3 6.8); not traced yet.
- Uldxai's Reincarnation stood him up inside the phase 1 stack 0.2 s after a nova, and he died to the next one: three
  deaths in uld1, the same bot as window 16's and window 19's two.

**Review notes.** In all three window 21 pulls no Icecrown tentacle or Deathsworn Zealot stood within 40 yd of
`…_ICECROWN_STAGE_SPOT` (nearest 56.2 yd; the clusters' centres sit 61-74 yd off), so in Icecrown the join never fires
and a finished bot always waits, as in round 8; Stormwind had 4-6 units 31-40 yd from its spot. `heals in a hold`
counted heals on bots outside the healer's room (2 / 1 / 0 here) as `on others in its room`; it now counts only room
mates, and the baseline above is re-read with it.

## Round 13 (2026-11-23, window 22 build a88ea2ade: round 12 built)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head a88ea2ade --pulls 10`: one valid pull per pool, 0
humans, Freya's 62670 on the raid, no DC veto inside a pull. Read with the full `yogg_saron.py` and scratch scripts
(`scratchpad/yogg-r13/`) over `cast`, `heal`, `act`, `note` and snapshot rows: each reprisal hold against the room
healer's casts and positions, every Death Ray hit against the victim's casts, each healer's mana at every wave.
Window 21's three pulls (round 12's data) are the baseline.

| Pool | Run | Trace | Out | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|
| uld1 | `tr-20261123-202316-9` | `603_9_yogg-saron_1795465442` | wipe 12:20, 33 deaths | 5: C 14.6, I 21.1, S 16.1, C 7.2, I 11.0 (held from 36.1% at 23.6 s left, phase 3 7.7 s before the end) | from 9:30.3 with 4 tentacles (2.18M; one Crusher at 10.4%, dead at +5.6 s; Corruptors 37.3, 100, 98.2%), 183 s, Yogg 30 → 17.4% |
| uld2 | `tr-20261123-202256-8` | `603_8_yogg-saron_1795465421` | wipe 13:02, 31 | 6: S 11.4, I 21.7, C 8.8, S 11.9, I 8.2, C 0.7; wave 7's Stormwind team of six never opened its door; Brain at 37.3% | never |
| uld3 | `tr-20261123-201954-7` | `603_7_yogg-saron_1795465240` | wipe 11:53, 32 | 5: S 15.9, C 11.3, I 25.4, S 6.2, C 11.2 (held from 36.1% at 10.7 s left, survived at 30.0%, phase 3 3 s after the end) | from 9:57.6 with 6 (5.30M; Crushers 26.4, 96.3%; three Corruptors 78-80%; a Constrictor), 129 s, Yogg 30 → 25.1% |

**Cycles to 30%:** five, none (six, and a seventh whose team never cleared) and five; window 21 the same. Phase 3
opened with 4 / – / 6 tentacles (window 21: 6 / – / 3). uld1 met the user's goal: one Crusher, at 10.4%, dead in 5.6 s.
uld3 opened with two (26.4%, 96.3%) and ranged spent 95% of phase 3 on tentacles under Diminish Power (on the raid 81% of
the phase). Over windows 21-22, two pulls of six opened phase 3 with at most one Crusher: **not reliable yet**.

**Phase 3 numbers for the stuck item** (rounds 3-5). With the goal met, phase 3 still ends on the Immortal Guardian
pile: window 22 uld1 Yogg 30 → 17.4% in 183 s (149k/s raid damage, 27% on Yogg: melee 61% on Yogg, ranged 2% on Yogg,
60% on Guardians over 30%, 29% on the Corruptors); 13 of 14 fresh Guardians off their tank at a median +4.1 s, 11 of
them onto melee; 35% of Guardian samples at 90% or more; first death +60.3 s. Window 21 uld3 (one Crusher at 12.3%):
30 → 7.5% in 253 s. With two Crushers (uld3 here) 30 → 25.1%. So fewer Crushers buys 8-18% of Yogg, not the kill.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 3 (Uldxai, the enhancement shaman, stood up by Reincarnation 0.2 s after the 1:05.4 nova
  and killed by the next; Uldxad, the resto shaman, at 1:12.4); phase 2 none; phase 3 Immortal Guardian 30 (one by Drain
  Life; first +60.3 s).
- uld2: phase 1 Shadow Nova 2 (2:01.9: Uldyaw through Hand of Sacrifice, Uldyax finished by Sara's Blessing); phase 2
  Death Ray 5 (3:19.5 a hunter mid Revive Pet; 8:45.9 a warlock mid Incinerate, a wave 5 team member; 10:22.6 twice
  and 11:30.5), Corruptor 10 (Curse of Doom 5, Draining Poison 5), Squeeze 8, Psychosis 1, Induce Madness script kills 5
  (12:30, wave 7's team). All but the first Death Ray from 8:45 on.
- uld3: phase 1 Shadow Nova 1; phase 2 Death Ray 1 (6:21.0, in a Constrictor's grab); phase 3 Immortal Guardian 30
  (first +49.5 s).

**Verdict on round 12, stage wait: fixed.** `staged` room states 17 / 17 / 23; at the door 4-6 of 8-9 staged in every
Stormwind and Icecrown wave but uld3's wave 4 (0 of 7, 5 joined: its tentacles stood inside 40 yd); joined at a door 0 /
1 / 5 in all (window 21: 5-7 a wave). From Stormwind and Icecrown the first Brain hit came a median 4.1 s after the door
(8.5) and melee were on the Brain at 11.5 s (14.0); Brain per cycle there 15.9% over the nine cycles cleared without a
brain hold (13.4%), Icecrown 21.4, Stormwind 11.9. Clears: Stormwind 29.1 s, Icecrown 19.1, Chamber 28.2 (26.1 / 25.1 /
28.1); Chamber cycles 8.8% (8.6%).

**Verdict on round 12, reprisal heal: fires, not mostly on the held bot.** `reprisal heal` 13 / 18 / 14 casts; `heals
in a hold` 30 / 23 / 24 on a held bot against 50 / 95 / 29 on others in its room (14 / 16 / 12 against 21 / 23 / 17);
holds 12 / 17 / 17, median 4.6 / 4.5 / 5.4 s (6.6 / 3.8 / 3.5), no shorter. The cause is the pick below, plus uld2's dry
healer (question). Round 11's entries: over 2 s after the open 21 of 50 / 19 of 65 / 16 of 48 (15 / 20 / 18 of 50 / 72 /
50), body detour walks while holding 0 / 1 / 0.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked. Rounds 8-12 picked five different phase 2
failures; this is the reprisal heal's own check.

**Ranking** across pools: phase 3 Immortal Guardians 60 (stuck); uld2's phase 2 collapse 28 from 8:45 (Corruptor 10,
Squeeze 8, Death Ray 4, Induce Madness 5, Psychosis 1); Shadow Nova 6; Death Ray 2 outside it.

**Picked: a held bot out of the room healer's sight is never healed.** uld2's collapse came out of its sixth cycle
(Chamber, 40.7 s clear, Brain −0.7%), where three of nine damage dealers sat held 9-27 s. Uldyag, held at 40% from
10:18.7, walked in by the regroup to 15.0 yd of the healer at 10:26.7 and waited there 12 s: from 10:25.7 to 10:38.0
the healer cast seven times on mates at 74-89% (PW:S, Prayer of Mending, Renew) and never on him, and no `yogg-saron
reprisal heal` row exists from 10:25 to 10:37. Its trigger was false with the healer at 100% and standing still, the
held bot in the same room, at 40% and 15 yd: of `YoggSaronReprisalHealTarget`'s tests only sight is left. The same in
all three pulls, from the same healer spot, (2133.3, −26.3, 242.0), the Chamber station on its last tentacles at the
raised floor's ramp: uld1 7:34.2-7:36.6 the druid cast three heals on held mates at 31-37% past Uldxaf at 27% and
15.2 yd, and reached him at 7:40.9 only after the station walk had moved her ~10 yd; uld3 5:14.8-5:18.7 four casts went
past Uldzag (37-40%, 15.2 yd) and Uldzai (38%, 15.8 yd), one of them the reprisal heal itself on Uldzaw at 41%. Every
skipped bot stood on the low floor (z 239.7-242.7) toward the room's middle; mates on the raised floor in the same
direction were healed.

Root cause: both heal picks need sight. `YoggSaronReprisalHealTarget` (`UldEncounter_YoggSaron.cpp:4420`) and
`PartyMemberToHeal::Check` (`PartyMemberToHeal.cpp:145`) skip a mate failing `IsWithinLOSInMap`, so neither the reprisal
heal nor any class heal picks it, and `reach party member to heal` never walks to it. `YoggSaronReprisalRegroupTrigger`
(`UldTriggers_YoggSaron.cpp:507`) walks a held bot only past 25 yd and stops it at 15 yd on the straight line, which in
the Chamber lands it below the ramp's lip. Measured: held bots under 70% within 25 yd of the room healer and unhealed
for 3 s, Chamber 72 bot-seconds over the three pulls (healed 50), Stormwind 35 (32 of them uld2's wave 7 under a 1.3%
mana healer). `--brain` `passed over` (new): 7 of 13 / 12 of 34 / 7 of 14 heal casts in a hold went past a lower held
mate in heal distance.

Bug: the regroup exists to bring a held bot where the healer can heal it. Fix (`UldEncounter_YoggSaron.h`,
`UldTriggers_YoggSaron.cpp`, `UldActions_YoggSaron.cpp`): the regroup also fires while the room healer has no line of
sight to the held bot, at any distance, and then walks it to `…_REPRISAL_REGROUP_SIGHT_STOP` (4 yd) of the healer
instead of 15; probe `yogg.regroup` (`range` / `sight`). Same rooms at 10 and 25, normal and hard mode; a human healer
counts as the room's healer as before. No shared code.

**Picked second, independent and small: a bot mid-cast cannot dodge a Death Ray.** The AI yields while a cast-time spell
prepares, so the phase 2 spacing node never runs for it. Over windows 16-22 (15 pulls) four ray hits landed on a bot
casting from before the ray crossed the 9 yd trigger, three of them lethal: uld2 here, hunter Uldyau's Revive Pet (982,
8.9 s) begun 6.3 s before the hit, the ray inside 9 yd for the last 1.3 s; warlock Uldyap's Incinerate (1.85 s) at
8:43.8, two rays stacked inside 9 yd for 1.4 s before 2 × 19,400 at 8:45.9; window 17 uld1's Starfire. A ray walks its
9 yd legs at ~5.5 yd/s, so the dodge has about 1.3 s. Fix (`UldEncounter_YoggSaron.h/.cpp`, Mimiron's
`CutMimironCastsInFire` shape): `YoggSaronCutCastsInDeathRays` in the encounter tick, on a 250 ms instance scan,
requests the interrupt for every bot on the platform that can move, casts with over
`…_DEATH_RAY_CAST_FINISH_MS` (500) left and has a live ray within the 9 yd trigger; probe `yogg.castcut` (spell). Same at
10 and 25, normal and hard mode; real players are never touched. No shared code. Reader: `--crush` Death Ray hit lines
name the cast running in the 1.5 s before (`cut` once cut) and print `casts cut for a ray`.

**Next window should show:** `--brain` `regroup walks` with `sight` rows; `passed over` well under 7 of 13 / 12 of 34 /
7 of 14; `heals in a hold` mostly on the held bot; Chamber hold medians and clears under this window's (28.2 s median)
and Chamber cycles above 8.8%. `--crush` `casts cut for a ray` rows and no Death Ray death on a bot `casting` (here 2).
Round 12's door numbers no worse (first hit ~4 s, melee on the Brain ~11.5 s, Stormwind / Icecrown 15.9%).

**Question for the user (brain team healer, an assignment).** The room healer is the first by Val'anyr, then priest,
druid, shaman, paladin, then GUID, so the same priest goes down in 4-5 of every 5-7 waves and loses 20-40% mana a
trip. uld2 sent its disc priest to wave 6 at 17% (paladin 70%, shaman 42%, holy priest 37%): out at 1.8%, the room
took 40.7 s and the Brain 0.7%; then the holy priest to wave 7 at 2% (paladin 59%), and that room never cleared.
Window 19 uld3 sent priests at 41%, 49% and 5% to waves 3-5. Should a healer under 30% mana when the plan picks the
next team go after every healer above it, latched per wave like the Sanity bench? **Recommended: yes, for one
window**: the cost is a less mobile paladin or shaman on some trips; a dry healer stalls the room's reprisal holds,
which is what ends a pull's phase 2.

**Still open with the user, not built:** the exit lead from the Brain 1.5× to 1.2× (round 11).

**Seen, not picked.**

- Constrictor grabs in uld2: 38, longest 21.5 s, 8 Squeeze deaths and two Death Ray deaths of grabbed bots (uld3 one
  more); 5 rescues cast.
- Uldxai, the enhancement shaman, Reincarnated onto the phase 1 stack and died to the next nova again (fourth window
  running).
- The brain hold again could not finish a late start: uld3 held from 36.1% at 10.7 s left, survived at 30.0%, and
  phase 3 came 3 s after the end anyway.

**Review.** Both fixes hold. uld2 10:18.7-10:45.3 reread: Uldyag stood at (2118.4, −24.3, 242.7), 15.0 yd from
Uldyad at (2133.3, −26.3, 242.0), at 40% for 12 s while Uldyad, at 100% health and 9-16% mana, put PW:S, Prayer of
Mending and Renew on mates at 74-89%; `PartyMemberToHeal::Check` tests only map, charm, twice heal distance and sight,
so sight is the one test left, as the log says. That is inferred, not navprobed, and the findings doc now says so;
Uldyag stood level with the healer (uld1's Uldxaf at z 239.7 was below). A grabbed bot rides the Constrictor's seat,
where `CanMove` is false (`IsInVehicle(true)`), so the cut never touches it; the hold ends once the room's tentacles
are dead, so the sight regroup never pulls a bot back off the brain walk. No size, mode or player branch: a human
room healer is walked to like a bot one, and only bots' casts are cut.

- Review fix: `--crush` read uld2's two grabbed ray deaths (Uldyax's 0.5 s Slam at 10:05.9, Uldyae's Chain Heal at
  10:22.6) as `casting`, four in all against this log's 2; a victim inside a Squeeze aura now reads `grabbed`, and
  uld2 reads 2. Its `Death Ray 5` counts Uldyae twice (death rows at 10:22.57 and 10:23.07), not a rez.
- Review fix: `regroup walks` counted `yogg.regroup` notes, which as a derived note are written only when a bot's
  value changes; it now counts bots per reason.
- Review fix: the reader's new constants and the tests' fixtures carried description comments; removed, with
  `REGROUP_SIGHT_STOP` (only a label used it). `REPRISAL_RESUME_PCT` keeps a one-line note to change it with the
  module's.
- Left: a cut bot whose dodge finds no spot casts again and is cut again every 250 ms while the ray stays within
  9 yd; the dodge's fallback spots make that rare, and no window has run the cut yet.
- Left: a sight regroup is one move, so the bot walks the whole way to 4 yd even when sight comes back sooner, and a
  melee bot walks back once at 70%.
- Left, older than this round: the reader's `SPELL_SQUEEZE` is the 25-man 64126, so at 10-man `--phase2`'s grabs
  and `--crush`'s `grabbed` read nothing (10-man's aura is 64125).

**User answer (2026-11-23) to round 11's exit lead question:** yes, lower the exit lead from the Brain from 1.5× to
1.2× for one window (round 14 builds it). Round 13's healer mana question stays open, not built.

## Round 14 (2026-11-23, no pulls on round 13: merged, not built)

**Data.** No Yogg-Saron trace since window 22 (`--head a88ea2ade`). The baseline for this change is the new `--brain`
`melee exits from the Brain` over window 22's three pulls and windows 16, 17, 19 and 21 (15 pulls in all). Stop rules,
verdict and ranking skipped: nothing ran on round 13.

**Built: the user's answer.** `ULDUAR_YOGG_SARON_EXIT_LEAD_SAFETY` (`UldEncounter_YoggSaron.h`) 1.5 → 1.2, the
multiplier on the walk time in the exit read's lead (`YoggSaronLeaveBrainLevelNow`): `max(…_EXIT_LEAD_FLOOR_MS` 3 s,
2D distance to the nearest Flee portal / 7 yd/s × 1.2`)`. For melee at the Brain, 31 yd from their portal, 6.6 → 5.3 s.
Round 9's exit cast hold reads the same lead (`YoggSaronExitLeadMs`, stored per bot by the exit read), so before the
latch a cast now runs when its cast time plus 5.3 s fits in what is left. Ranged and healers by their portal keep the
3 s floor, which now holds out to 17.5 yd (was 14). Same at 10 and 25, normal and hard mode, with or without a player:
the lead is per bot and reads no player. No shared code.

**Reader** (`--brain`). `melee exits from the Brain`: per wave, tightest first, each melee decision in the brain room
as seconds of Induce Madness left at the decision (the bot's lead) / on surfacing, `charmed` for one the charm's
teleport brought up; then median, p10, p90 and range of both and of decision to surfacing, `under 1 s`, and `charmed
after deciding` by name and seconds left; waves phase 3 cut short left out (`exit_timing`, `spread_line`, tested).
`caught by it` also prints a decided bot's distance from the nearest clean exit at its decision.

**Baseline at 1.5×.** Window 22: 105 melee exits, decided at 6.6 s left (p10 6.5, p90 6.8), surfaced 3.1 s later (p90
3.3, max 3.4) with 3.6 s to spare (p10 3.4, min 2.9), none charmed. Windows 16-22: 499 exits, one walk over 3.5 s, the
6.0 s of round 11's question: window 16 uld3 (`603_19_yogg-saron_1795443297`) wave 1, Uldzam decided at 4:13.1 with
6.5 s left inside an Army of the Dead (4 s) begun 1.1 s before, walked from 4:16.2 and surfaced with 0.5 s left.
Round 9's cast hold, built from window 17, now holds that cast (4 + 5.3 s over the 7.7 s left). Replayed at 1.2× (lead
× 0.8, the same walks), window 22's melee surface with 2.3 s to spare (p10 2.1, min 1.8).

**Next window should show:** `melee exits` left at the decision a median ~5.3 s (6.6 here), `on surfacing` ~2.2 s
(3.6), p10 ~2.0, `under 1 s` 0 or near it, decision to up unchanged (median 3.1, p90 3.3); `charmed after deciding: 0`,
and no melee with `decided with` in `caught by it`. The gain is 1.3 s more on the Brain for every melee, ~0.8% of the
Brain a cycle (round 11): Brain per cycle above round 12's 15.9% (Stormwind / Icecrown, unheld) and 8.8% (Chamber),
too noisy to read in one window. A melee charmed after deciding, or `under 1 s` more than once or twice a pull, means
back to 1.5×. Round 13's checks (`regroup walks` `sight`, `passed over`, `casts cut for a ray`) land in the same window.

**Still open with the user, not built:** round 13's healer mana question (a healer under 30% mana goes after every
healer above it).

**Review.** Built as the user answered, nothing else in C++. The constant feeds only the exit read and, through
`YoggSaronExitLeadMs`, the exit cast hold; no size, mode or player branch. `--brain` on window 22 reread 38/35/32 melee
exits (105), decided at a median 6.6 s left, surfaced with 3.6 s to spare, 26 yd walked in 3.1 s; window 16 uld3's
wave 1 shows the one 6.5/0.5 walk (6.0 s). Window 22's ranged and healers at the Brain all decided at 2.8-3.1 s left
(the floor, `late`) and surfaced with 2.1-2.8 s to spare, so 1.2× leaves them as they were.

- Review fix: `caught by it` lost the comma after `s left` when a decided bot had no row or the pull no clean exit.
- Left: at 1.2× the lead budgets 5.8 yd/s from the Brain; melee now make ~8.4, but the findings doc's older 4-6 yd/s
  walks would be charmed. The revert rule above covers it.

## Round 15 (2026-11-24, window 24 build baf47824b: rounds 13 and 14)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head baf47824b --pulls 10` (window report
`scratchpad/window24/window24-yogg-saron.md`): one valid pull per pool, 0 humans, Freya's 62670 on the raid, no DC veto
inside a pull. Read with the full `yogg_saron.py` and scratch scripts (`scratchpad/yogg-r15/`: Diminish Power stacks per
bot and wave, channel drops against Judgements and seal hits, area casts beside live Crushers over every pull since
window 12, phase 3 positions, team damage dealt per bot) over `aura`, `cast`, `death`, `act` and snapshot rows. Window 22
(round 12's build) is the baseline.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261123-222828-13` | `603_13_yogg-saron_1795472953` | wipe 11:54, 32 deaths | 131.6 s, 0 deaths | 439.3 s, 5: C 9.5, S 19.0, I 23.4, C 8.5, S 9.6 (held from 36.1% at 19.6 s left, finished at 8.0 s, phase 3 7.2 s before the end) | from 9:30.8 with 4 tentacles (3.95M; Crushers 9.8% and 100%, the second spawned 31.8 s before; Corruptors 23.6, 100%), 143 s, Yogg 29.6 → 20.8% |
| uld2 | `tr-20261123-222908-14` | `603_14_yogg-saron_1795472994` | wipe 8:56, 29 | 143.4 s, 5 deaths | 392.1 s: S 17.6, I 11.1, C 0.9, S never cleared (7 Insane), wave 5 never went down; Brain at 70.5% | never |
| uld3 | `tr-20261123-223008-15` | `603_15_yogg-saron_1795473055` | wipe 13:05, 32 | 154.5 s, 0 deaths | 511.5 s, 6: C 8.8, S 18.9, I 14.1, C 8.6, S 12.3, I 7.3 (held from 36.2% at 30.3 s left, the Brain still reached 30% 13.8 s before the end) | from 11:05.9 with 9 (9.41M; four Crushers 7-96%, five Corruptors), 119 s, Yogg 29.9 → 26.4% |

**Cycles to 30%:** five, none and six (window 22: five, none, five). Phase 3 opened with 4 / – / 9 tentacles, two and four
of them Crushers; uld1's goal-like start (one Crusher at 9.8%, dead at +10.9 s) still carried a fresh 2.69M Crusher.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 2 Death Ray 1 (Uldxai 3:09, two death rows 0.5 s apart; every walk refused for the 2 s before); phase 3
  Immortal Guardian 30 (first +38.8 s, the tanks at +83 s and +97 s, rezzed and dead again by +110 s).
- uld2: phase 1 Shadow Nova 5 (1:07 Uldyak, low before it, Reincarnated 0.3 s later and dead again at 1:36; 1:48
  Uldyaw, two novas 3.6 s apart, the second Guardian finished inside the gap by Death and Decay, Deep Wounds, Blood Plague
  and a Corruption; 2:13 Uldyag and Uldyat, a handover leftover). Phase 2 Death Ray 3 (Uldyam 3:20 walking for its
  portal; Uldyae twice inside a Constrictor's grab), self-inflicted 2 (Uldyao's Shadow Word: Death backlash 4:45, Uldyav
  7:44), Laughing Skull 1 (Uldyay, held below), Squeeze 6, Curse of Doom 4, Psychosis 1, Insane 7 (Uldyau from the wave 3
  Chamber, six of the wave 4 Stormwind team at 8:55).
- uld3: phase 2 Crush 2 (Uldzax and Uldzaj 6:27, the Bladestorm below), Laughing Skull 1 (held below), Curse of Doom 1;
  phase 3 Immortal Guardian 24 (first +13.1 s, six ranged dead by +43 s, the tanks at +68 s and +71 s), Corruptor 3,
  Lunatic Gaze 1.

**Verdict on round 13, regroup into the healer's sight: works on its own check, the holds no shorter.** `regroup walks`
`sight` 7 / 6 / 8 bots (range 6 / 2 / 7); `passed over` 8 of 19 / 3 of 29 / 5 of 17 heal casts (window 22: 7 of 13 / 12
of 34 / 7 of 14), 16 of 65 against 26 of 61. `heals in a hold` 21 / 13 / 33 on a held bot against 36 / 59 / 58 on
others, still mostly others; holds 13 / 8 / 21, median 5.0 / 5.5 / 4.6 s (4.6 / 4.5 / 5.4). Chamber clears median 30.2 s
(28.2) and Chamber cycles 8.6% (8.8%), not readable: those teams carried Diminish Power (below).

**Verdict on round 13, casts cut under a Death Ray: fixed.** `casts cut for a ray` 14 / 13 / 15 (Lightning Bolt, Revive
Pet twice, Incinerate, Chain Heal ...); no Death Ray death on a casting bot (window 22: 2): Uldxai's and Uldyam's were
walking, Uldyae's two in a grab, which the cut leaves alone.

**Verdict on round 14, exit lead 1.2×: keep it.** 74 melee exits (30 / 8 / 36): decided a median 5.3 s before the end
(p10 5.1-5.2; window 22 6.6), surfaced with 2.2 / 2.3 / 2.1 s to spare (p10 2.0 / 2.1 / 1.9, min 1.9 / 2.1 / 1.8; window
22 3.6, min 2.9), 0 under 1 s, 0 charmed after deciding; decision to surfacing median 3.0 / 3.0 / 3.1 s (p90 3.2 / 3.1 /
3.3), unchanged, so the replay held (2.3 s, p10 2.1, min 1.8). No `caught by it` bot had decided: uld2's seven never
did, in a room that never opened. Brain per unheld Stormwind / Icecrown cycle median 17.6% (window 22 15.9%), Chamber
8.6% (8.8%): no worse, too noisy for the ~0.8% a cycle the change buys. The revert rule (a charmed melee, or `under 1 s`
more than once or twice a pull) did not fire.

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked; its loss is read below. Rounds 8-14 picked
phase 2 failures, none twice.

**Ranking** across pools: phase 3 Immortal Guardians 54 (stuck); uld2's phase 2 collapse 21 from 6:25 (Squeeze 6, Insane
7, Curse of Doom 4, grabbed Death Rays 2, Psychosis 1, self 1); Shadow Nova 5; phase 3 Corruptor and gaze 4; Crush 2;
Death Ray 2 outside a grab; Laughing Skull 2; self-inflicted 1; phase 2 Curse of Doom 1.

**Why uld2 wiped in phase 2: Diminish Power taken below.** Phase 1 cost three melee and a ranged, so the platform killed
Crushers slowly (one lived 3:28-8:55) and four were channelling by 7:13. Each Crusher's 64145 is −20% damage, multiplied
across Crushers, and a bot carries it below until that channel breaks (the re-cast skips Illusion Room 63988 carriers).
New `--brain` line `Diminish Power carried below`, damage dealers' median multiplier until the door: wave 3 (Chamber)
went down under two stacks, ×0.64, cleared in 39.7 s and took 0.9% of the Brain; wave 4 (Stormwind, six bots) under
four, ×0.41: its four damage dealers made 1.1-2.7k/s each over the room (snapshot `dealt`) and the room never opened, Induce Madness
took the team, and the platform, alone under five Crushers, died to Squeeze and Curse of Doom. Window 22's uld2, which
round 13 read as a dry healer and out-of-sight holds, went the same way: waves 6 and 7 at ×0.46 and ×0.41. Across window
24, 14 of 15 waves carried some (×0.41-1.00, ×0.80 typical).

Only three things end the channel. The stun: at each room clear every Crusher's 64145 drops from everybody, the team below
included (uld2 6:44.58, three channels, 36 rows), so a team pays until its door, not at the Brain. A Crusher's death. And a
melee-class hit, which the strategy keeps off live Crushers by design (melee and tanks off them, the pet guard), with
`yogg-saron diminish power judgement` as the stated replacement. **It no longer breaks anything**: core `fe0e00d8e`
(upstream #28297, 2026-11-04, on Custom since 2026-11-09) makes `spell_yogg_saron_diminish_power_aura` return for a
paladin Judgement damage spell (`SpellFamilyFlags[0] & 0x800000`). Over window 24, 33 plain Judgements (54158) mid-channel
dropped none; a prot paladin's Judgement of Vengeance dropped it 2 of 2 times its Seal of Vengeance hit (42463, from
Judgements of the Just) landed with it, a ret's 0 of 2. The channel was up 52 / 78 / 60% of Crusher-alive time. A plan
question, not a bug: the only breaker left is a melee hit on a live Crusher (question below).

**Why both phase 3s were lost to the Guardians: what phase 2 handed over, and Diminish Power.** The tried fixes still do
their part (class taunts held 24 / 7; tank taunts by aim mostly `loose` and `another tank`; ranged DoTs on Yogg 66-100%
in uld1). uld1: the ranged put 83% of 55.8k/s into the four leftovers and 90-95% of their targets for 90 s, the fresh
Crusher dying at +95.3 s; every one of 11 Guardians left stasis on a non-tank (+4.0 s, 8 onto melee), 44% of Guardian
samples sat at 90%+, up to five over 30% stood on one tank from +70 s, and the 11:11 beacon healed six more; Yogg lost
8.8%, melee 72% on him and ranged 1%. uld3: the brain team surfaced 56 yd west, the station released the ranged onto the nine
leftovers from there, 43-80 yd west of Yogg inside the Guardian spawn ring (38-48 yd), so two of nine Guardians spawned
on them and took a ranged at +0.0-0.2 s; ranged 92-100% on tentacles all phase, never at the station, Diminish Power on
the average raider 40% of phase 3, 84% of Guardian samples at 90%+, Yogg 3.5%. Same mechanism as rounds 3-7 with the
user's goal (at most one Crusher) not met; Diminish Power, unbroken, slows the cycles that decide it.

**Picked second, independent and small, a bug: the Crusher area hold never held Bladestorm.** uld3 6:21.2: Uldzax's
Bladestorm 7.7 yd from a channelling Crusher (inside the hold's 9.33), its whirls broke the channel and took the threat,
and the Crush at 6:27.2 killed him and Uldzaj beside him. `YoggSaronCrusherAreaHoldMultiplier` exempted a positive
spell, meant for Heroism and shouts, and Bladestorm 46924 (a self-aura whose periodic Whirlwind hits enemies), Sweeping
Strikes and Blade Flurry read positive. Since window 12 the hold vetoed Bladestorm 12 times and Sweeping Strikes 14, all
for prot warrior tanks, whose missing spell skips the positivity test, and never for the arms and fury warriors and
combat rogues who cast them 150 / 80 / 71 times. Fix (`UldMultipliers_YoggSaron.cpp`): a positive spell is exempt only
when it is no named multi-target action (`facts.multiTarget`) and no periodic trigger of it hits enemies. Same at 10 and
25, normal and hard mode, with or without a player. No shared code.

**Reader.** `--brain` per wave: `Diminish Power carried below`, each team bot's stacks at its first sample below and the
damage dealers' median multiplier until the door (`source_windows`, `stacks_at`, `diminished_damage`, tested).

**Next window should show:** `--crush` `area buffs held by role` with `bladestorm`, `sweeping strikes` or `blade
flurry` on `melee` rows, not only `tank`; no Crush death after a Bladestorm in a Crusher's reach (here 2). `Diminish
Power carried below` as the baseline for the question: here ×0.41-1.00 until the door, 14 of 15 waves. Rounds 13 and 14
checks as above.

**Question for the user (who breaks Diminish Power).** Judgement stopped breaking it with core `fe0e00d8e`, and the
strategy keeps melee, tanks and pets off live Crushers, so outside the stun nothing but a prot paladin's seal hit does: the
brain team takes the stacks below, and both phase 2 collapses (window 22 uld2, window 24 uld2) were rooms fought at
×0.46-0.41. Options: (a)
the off-tank holds one live Crusher in phase 2, so it swings at him and never channels (Crushes on him, others stay off
it); (b) once the brain team has clicked, a bot tank hits each channelling Crusher once and steps out of its reach, so
the re-cast skips the team below (one or two Crushes on the tank per Crusher, the platform debuffed as before); (c)
leave it. **Recommended: (b) for one window**: it ends the collapse mechanism at the cost of a few Crushes on a tank;
(a) does more (platform and phase 3 damage too) but puts a tank under a Crusher for whole waves.

**Round 14's queued question (a healer under 30% mana goes after every healer above it).** No case in window 24: the
lowest healer at a team pick was 41% (uld3 wave 3), the room healers left at 25-38% and were back at 41-94% by the next
pick. Window 22's two cases came in waves already at ×0.46 / ×0.41, so the dry healer was not what stalled them. It no
longer stands as asked; recommended: drop it unless a later window shows a dry healer in a clean room.

**Seen, not picked.**

- uld3 wave 6's brain hold latched at 36.2% with 30.3 s left and nine tentacles up, and the Brain still reached 30% 13.8 s
  before the end with no finish note (DoTs started before 36% and pets keep going).
- uld2 phase 1: a nova-gap double (1:44.8 / 1:48.5) finished by Death and Decay, Deep Wounds, Blood Plague and a
  Corruption on the parked Guardian, and the tank's own Heroic Strike and Cleave on another (0:52.5 / 0:55.1).
- The judgement node still costs a holy paladin a GCD on a channelling Crusher for nothing; left until the question is
  answered, since a prot paladin's still breaks it.

**Review.** The fix holds. Bladestorm 46924's one periodic trigger, Whirlwind 50622, targets an enemy area, which
`SpellInfo::_IsPositiveEffect` never counts against the caster's own aura, so Bladestorm read positive, as Sweeping
Strikes and Blade Flurry do; uld3 reread: Bladestorm at 6:21.174, 64145 off the whole raid at 6:21.181, and again at
6:23.17 and 6:25.18, each re-cast broken by the next whirl. `facts.multiTarget` alone now holds all three; the periodic test
holds an unnamed positive aura whose trigger hits enemies. Window 24's Bladestorm and Sweeping Strikes vetoes were all
uld2's warrior tank. No size, mode or player branch; other phases and bosses untouched.

- Review fix: Diminish Power is −20% a copy, not −21% (64145 effect 2, aura 79, base points −21 + 1 from DieSides 1).
  The reader's `DIMINISH_POWER_DAMAGE` is now 0.80, and this round's multipliers above, reread, and the findings doc's
  stacked figures follow; the reread also gives 14 of 15 waves carrying some, not 13.
- Review fix: `--crush` printed only the 8 commonest held actions, which cut uld2's `bladestorm` and `sweeping
  strikes` (13 kinds); it now prints all, and `area buffs held by role` splits the three buffs by role for the check
  above.
- Review fix: the two new reader helpers carried docstrings; removed. The findings doc and the question said nothing
  breaks the channel outside the stun, right after the prot paladin's seal hit that does.
- Left: the hold gates the cast only, so a Sweeping Strikes or Blade Flurry cast outside the reach still splashes a
  Crusher once the bot walks in beside one.

**User answer (2026-11-24) to round 15's question (who breaks Diminish Power):** yes, (b), for one window: after the
brain team clicks its portals, a bot tank hits each channelling Crusher Tentacle once and steps out of its reach, so
the channel restarts without the brain team in it (round 16 builds it). The healer-mana question stays withdrawn:
not built.

## Round 16 (2026-11-24, no pulls on round 15: merged, not built)

**Data.** No Yogg-Saron trace since window 24 (`--head baf47824b`). Stop rules, verdict and ranking skipped: round 15
has no pulls yet. Window 24's three pulls (`603_13_yogg-saron_1795472953`, `603_14_…_1795472994`,
`603_15_…_1795473055`) reread with the new `--brain` line below and `scratchpad/yogg-r16/entries.py` (each team's
Illusion Room entries, the Crushers whose stack each bot carried in, the tanks' distance to each Crusher at the
team's last entry) are the baseline.

**Built: the user's answer** (`UldEncounter_YoggSaron.h/.cpp`, `UldTriggers_YoggSaron.h/.cpp`,
`UldActions_YoggSaron.h/.cpp`, `UldDefinition_YoggSaron.cpp`). `yogg-saron diminish power break` at `ACTION_RAID +
1.75` (over the resolver and Brain Link, under the pet guard and phase 2 spacing; review moved it from 2.5), all
through `YoggSaronPowerBreakPlan`:

- **When:** phase 2, the team down (no portal still open, or every live, uncharmed member of `brainTeam` under
  Illusion Room 63988, the aura the re-cast skips), and a Crusher channelling 64145 (`SPELL_STATE_CASTING`) whose
  stack a group member under Illusion Room carries (aura caster = that Crusher). A late entrant who caught the
  re-cast makes it fire again for that Crusher.
- **Who:** per Crusher, the nearest bot tank (headless) with no claim, on the platform, alive, not in a seat, not
  charmed, stunned, feared or confused; ties by GUID. Claims sit in `state.powerBreaks` by tank; a claim whose
  owner stops qualifying stops counting, so the other tank takes the Crusher.
- **Walk:** to `GetMeleeRange − 2.5` (8.3 yd) from the Crusher on whichever of 16 bearings has the fewest raiders
  in the Crush cone (±14°, 25 yd), then the shortest walk; spot and exit both 15-55 yd from the middle; routed by
  `YoggSaronBodyRoute`, released by `YoggSaronWalkMakingProgress` (`powerbreak`).
- **Hit:** in melee range, `Attack` plus the first castable of Shield Slam / Revenge / Devastate, Shield of
  Righteousness, Plague / Death / Blood Strike, Mangle (Bear) / Lacerate, all melee-class (64148's 0x28). A strike
  alone does not make the tank the victim (only a white swing does, `DamageTaken`), so a strike that lands first can
  cost no Crush at all.
- **Out:** once no one below carries that Crusher's stack, `AttackStop`, drop the target, walk to 14.5 yd from it on
  the tank's own bearing (turned up to 90° to stay 15-55 yd out), at most 5 s.
- The claim drops on the Crusher's death, Shattered Illusion on it, or phase 2's end. Probe `yogg.powerbreak`
  (`none` / `walk` / `hit` / `out`, then the Crusher's key). `GetYoggSaronChannellingCrushers` now shares
  `YoggSaronPowerChannelling`.

Same at 10 and 25, normal and hard mode. A real player changes only who goes below and who carries a stack, read
off auras on any group member; a human tank never claims, so with human tanks only nobody breaks. No shared code;
no code comments.

**Reader.** `--brain` `Diminish Power carried below` now gives stacks `entering` (first sample below) and `leaving`
(last), and `carried a median / max` s until the bot's last stack dropped (`carried_ms`, tested). `--crush`
`Diminish Power breaks` (`power_break_episodes`, tested; `show_power_breaks`): claims by tank, how many dropped the
channel off the team and a median how long after the claim, Crushes that Crusher landed on the claiming tank per
claim (to 3 s after) with median, max and total, and how often its re-cast caught someone below again (to 10 s
after); then one line per claim.

**Baseline (window 24, no break).** `carried a median` per wave: uld1 13.5 / 6.5 / – / 15.0 / 25.5 s; uld2 17.5 / 30.2
/ 39.5 / 58.5 (wave 4 never opened its door, leaving at 4 stacks); uld3 24.5 / 23.0 / 2.5 / 30.8 / 31.5 / 19.5;
`leaving` 0 everywhere else, the stun having dropped them; damage dealers ×0.80-1.00 until the door under one stack,
×0.64 under two, ×0.41 under four. At the team's last entry the nearest tank stood a median 45 yd from each Crusher
carried down (5-89 yd, 23 Crushers), about 6 s at run speed; both tanks usually stood together.

**Next window should show:** `--crush` `Diminish Power breaks` with a claim in most waves that carried a stack down,
most of them dropping the channel off the team within ~10 s of the claim; Crushes on the claiming tank a median 1-2
per Crusher and no tank death to Crush; `caught someone below` 0 or near it. `--brain` `carried a median` well under
the 20-30 s above (the team's entry spread plus a walk and a swing, ~10-15 s) and damage dealers ×0.90 or better until
the door; room clears and Brain per cycle are too noisy to read in one window. Back it out if a claiming tank dies to
Crush, a Crush cone kills a bot after a break, or claims never drop the channel. Round 15's checks (`area buffs held
by role` with melee rows, no Crush death after a Bladestorm) land in the same window.

**Left:** the judgement node still costs a holy paladin a GCD on a channelling Crusher for nothing (round 15); a prot
paladin's seal hit still breaks the channel, harmlessly now.

**Review.** The root cause holds: window 24 reread with the new `--brain` line gives the baseline above wave for wave,
every carried stack dropping only at the room clear (`leaving` 0) or never (uld2 wave 4). The fix builds the user's
(b) as asked, with no size, mode or player branch: a human tank only never claims, and anyone below counts, bot or
not. Other phases and bosses untouched; `GetYoggSaronChannellingCrushers` reads the same.

- Review fix: the node sat at `ACTION_RAID + 2.5`, over `yogg-saron pet guard` (+2), which returns false so the next
  action still runs. A claiming tank's tick never reached it, so a DK tank's Risen Ghoul or Army ghouls would follow
  it onto the Crusher unhushed, take the victim with a white swing and aim the Crushes at whoever stands behind them.
  Now `ACTION_RAID + 1.75`: the guard runs first every tick, the break still wins over Brain Link and the resolver.
  Window 24's blood DK tank (uld1) raised his ghoul only in phase 3, so no pull showed it.
- Review fix: the claim scan tested who carries a stack below only after the portal grid search, which ran every
  tick per tank whenever a Crusher channelled (52-78% of phase 2); the carried test now filters first.
- Left: a claim has no timeout, so a claimant whose walk keeps stalling holds the Crusher from the other tank until
  `YoggSaronWalkMakingProgress` retries (6 s give up, 4 s retry).

## Round 17 (2026-11-24, window 25 build 3ce456519: rounds 15 and 16)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 3ce456519 --pulls 10` (window report
`scratchpad/window25/window25-yogg-saron.md`): one valid pull per pool, 0 humans, Freya's 62670 on the raid, no DC veto
inside a pull. Read with the full `yogg_saron.py` and scratch scripts (`scratchpad/yogg-r17/`: per Guardian its victims,
taunts and hits from spawn, ranged and tank targets every 5-10 s with the tentacles' lanes, burst casts and vetoes in
phase 3, tank intake against heals, the Crush deaths' last 10 s) over `snap`, `cast`, `act`, `veto`, `dmg` and `note`
rows. Window 24 is the baseline.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261124-103120-12` | `603_12_yogg-saron_1795516326` | wipe 11:57, 33 deaths | 139.2 s | 435.0 s, 5: C 13.0, S 18.6, I 19.2, C 10.8, S 8.5 (held from 36.0% at 18.6 s left, phase 3 6.0 s before the end) | from 9:34.2 with 5 tentacles (5.86M; Crushers 59.5, 95.9%; Corruptors 30.3, 88.6, 89.7%), 143 s, Yogg 29.7 → 21.7% |
| uld2 | `tr-20261124-102839-10` | `603_10_yogg-saron_1795516165` | wipe 11:32, 31 | 143.6 s | 440.1 s, 5: I 21.0, C 6.2, S 20.3, I 21.4, C 1.2 (held from 31.2% at 14.9 s left, phase 3 3.7 s before the end) | from 9:43.7 with 9 (8.95M; Crushers 31.2, 88.9, 90.7%; six Corruptors), 109 s, 30 → 28.4% |
| uld3 | `tr-20261124-102939-11` | `603_11_yogg-saron_1795516225` | wipe 10:54, 32 | 134.1 s | 355.5 s, 4: S 17.2, I 24.5, C 12.0, S 16.2 (held from 36.0% at 12.6 s left, phase 3 5.3 s before the end) | from 8:09.6 with 3 (1.47M; one Crusher at 13.6%, dead at +6.9 s; Corruptors 37.1, 100%), 165 s, 30 → 18.7% |

**Cycles to 30%:** five, five and four, all three reaching phase 3 (window 24: five, none, six). Phase 3 opened with
two, three and one Crusher: the user's goal (at most one) met in uld3 only.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 1 (Uldxai, the enhancement shaman, 2:09.3, nothing up); phase 2 Crush 2 (5:42.6, Uldxal and
  the hunter Uldxau, a cone aimed at Uldxau's pet, below), Death Ray 1 (Uldxab, healer, 6:00.2); phase 3 Immortal
  Guardian 28 (first +18.3 s, the tanks at +93 / +95 s), Lunatic Gaze 1.
- uld2: phase 1 Shadow Nova 4 (1:01.8 Uldyak; 1:08.1 Uldyay and Uldyar in one nova; 2:13.4 Uldyak again); phase 2
  Laughing Skull 1, Crush 1 (Uldyam 8:51.4, below); phase 3 Lunatic Gaze 1, Curse of Doom 3 (leftover Corruptors,
  10:14-10:31), Immortal Guardian 21 (the tanks at 10:37.5, 10:42.9 rezzed, and 10:44.7, around the 10:38.8 beacon
  heal).
- uld3: phase 1 Shadow Nova 1, Sara's Blessing 1; phase 2 Death Ray 1 (Uldzae, healer, 6:19.1, no dodge); phase 3
  Immortal Guardian 29 (first +7.1 s, the tanks at +105 / +110 s after the 9:52.4 beacon heal).

**Verdict on round 15 (Bladestorm, Sweeping Strikes, Blade Flurry held as area damage): not exercised.** Melee cast the
three 33 times; one within a Crusher's hold reach, uld2 8:20.0 Uldyax's Bladestorm 2.8 yd from a stunned one with 7.3 s
of stun left, which the hold rightly passes. `area buffs held by role`: uld2's prot warrior only. No Crush death after a
Bladestorm (window 24: 2); this window's three Crush deaths are other mechanisms (below). Kept.

**Verdict on round 16 (a bot tank breaks Diminish Power once the team is below): keep it.** Claims 3 / 5 / 1, Crushes on
a claiming tank 0 in all nine, no tank death to Crush, no Crush death within 10 s of a break, `caught someone below` 0.
The channel left the team a median 5.8 / 8.4 / 2.5 s after the claim, but the tank's own strike broke it in three claims
(uld1 3:36.4, uld2 ~9:19.9, uld3 3:24.05 Shield of Righteousness, which `--crush` lists as `walk/out`, no `hit` row);
most others ended at the room-clear stun. Waves carrying a stack below 7 of 14 (window 24: 14 of 15, chance: Crushers
channelling at the opens), carried a median 13.8 s over those (window 24: 23.8), damage dealers ×0.80-0.98 to the door
(×0.41-1.00). The long carries are late claims: the break waits for the whole team, so uld2 wave 5's claim came
at +19.0 s with its last entrant (+18.9 s) and uld1 wave 5's at +25.2 s, Uldxay never getting a portal; uld2's Uldyaa
sat in a Constrictor until 9:12.0.

**Stop rules.** No kill. Phase 3 was picked in rounds 3-5 and stays stuck as the throughput race; this round's pick is a
new root cause inside it (as round 7's nova was), not a retry of those.

**Ranking** across pools: phase 3 Immortal Guardians 78 (non-tanks dead before the first tank death 3 / 1 / 7: nine to
fresh Guardians, 3 / 0 / 6, and two beacon draggers); Shadow Nova 6; Crush 3; Curse of Doom 3 (phase 3 leftovers); Death Ray 2; Lunatic Gaze 2;
Laughing Skull 1; Sara's Blessing 1.

**Why the three phase 3s were lost.** The same race as rounds 3-7: nothing kills a Guardian without Thorim, one spawns
every 10 s, and the tanks fall once the pile is 6-8 at high health or a beacon heal lands on it. What decided each:

- uld1: ranged spent 95% of 57.9k/s on the five leftovers all phase: the 59.5% Crusher (tier 0, dead +33.5 s, 66 yd from
  the ranged spot), then Corruptor 284, 3 yd from the north-east drag spot and so tier 0 as a beacon-heal reach, at 9.2%
  when the 10:31 mark dragged to that lane healed it back to 40% (dead +85.7 s), then the 95.9% Crusher. Guardians
  stayed at 90%+ 44% of samples, seven on the tanks at 43-89% by 11:04; Yogg 0.08%/s on melee.
- uld2: nine leftovers, three Crushers channelling (Diminish Power on the average raider 59% of phase 3): ranged 96% on
  tentacles at 1-7k/s each, Guardians at 90%+ 90% of samples, Curse of Doom took three ranged, the bear Uldyab kept a
  leftover Corruptor as its target for the first ~20 s, and the 10:38.8 beacon's three marks ended on Uldyab undragged.
- uld3, the goal met: ranged on Guardians over 30% 86% from +10 s, four reached Weakened, Yogg 0.09%/s, the window's
  best. Lost to six non-tanks killed by fresh Guardians (below) and the 9:52.4 beacon: its healed Guardians ended at
  99-100% and both tanks died within 7 s.

**Why tentacles were still up at phase 3.** The platform dealt 41-43k/s live and 51-75k/s stunned against a stock that
grows every cycle (`AddPortals` speeds spawns 0.1 a wave): the last cycle's stock went 7.28 → 5.86M (uld1), 9.59 → 8.95M
(uld2: 30.3k/s, both tanks grabbed in turn, three Crushers channelling) and 3.84 → 1.47M (uld3). The brain hold finishes
at 8 s left whatever the platform holds, so phase 3 opens mid-stun with what is up: all five of uld1's leftovers and
seven of uld2's nine spawned in the last two cycles, and Corruptors, ranked last on the platform, are what remains
(uld1's three spawned 7:41.7, 8:34.2, 8:58.4).

**Picked: a taunt from the pile runs out short of the tank.** At stasis end (+4.0 s) the holding tank taunts the fresh
Guardian from 43-62 yd (mostly Righteous Defense, which reaches it). Guardians walk ~11 yd/s, so at the 3 s fade they
are still 15-27 yd off; the taunt only matched the top threat, ~0 on a fresh Guardian, so
`ThreatManager::ReselectVictim` hands it to the first raider in its melee range above 110% of that, and its first swing
is ready: uld1 9:52.55 Uldxaf (41.9k, Guardian spawned 9:45.47, RD +4.1 s at 54 yd, hit +7.08 s), 10:13.85 Uldxan (RD
+4.2 s at 57 yd, hit +7.15 s), uld3 8:16.68 Uldzay (RD +4.0 s at 54 yd, hit +6.99 s), all dead on the hit. The other
tank taunts it 0.1-0.3 s after the fade (uld3 Growl at +7.2 / +7.3 s on the next two spawns), one swing late. `--phase3`
(new line): taunts run out over 10 yd short 4 / 1 / 5, chained by the other tank before the fade 1 / 0 / 2 (by chance:
uld1 10:47 Dark Command during the RD), a non-tank swung at within 2 s of the fade 2 / 0 / 1, all died. Root cause:
`ControlPhaseThree` skips any Guardian whose victim is a tank, and any carrying a tank's taunt
(`UldActions_YoggSaron.cpp:1905-1941` before the fix), so nobody may re-taunt until the fade has already handed it on.

Bug: the strategy means the stasis-end taunt to bring the Guardian to the tank. Fix (`UldEncounter_YoggSaron.h/.cpp`,
`UldTriggers_YoggSaron.cpp`, `UldActions_YoggSaron.cpp`): `YoggSaronTauntFadesShort` is true for a holdable Guardian
whose victim is another tank, held by that tank's own taunt with `…_TAUNT_CHAIN_LEAD_MS` (1000) or less left, still
outside its melee range, the bot no farther from it than the holder + 5 yd. Such a Guardian fires guardian control and
joins the loose loop as a chain: taunt only (Righteous Defense on the holder would take its pile), past the taunt skip;
probe `yogg.tankhold` `chain taunt`. The latest taunt wins (`ThreatManager::TauntUpdate`), so it walks on to the second
tank, both at the melee spot. The budget is the same taunt the other tank spends today 0.1-0.3 s after the fade. Same at
10 and 25, normal and hard mode; a human holder is chained the same way, only bot tanks chain.

**Picked second, independent and small: no ranged burst cooldown in any phase 3.** `UlduarBurstWindowMultiplier`'s Yogg
branch opens every burst cooldown in phase 3, but the shared `hold burst until tank engaged` zeroes one whose target is
not boss-flagged (`BurstOnBossOnly`), and phase 3 ranged are on Guardians and tentacles all phase: no ranged cast in
any of the three but Shadowfiend, the gate's veto rows on ranged 327 / 154 / 251 (Icy Veins, Mirror Image, Arcane Power,
Combustion, Metamorphosis, Elemental Mastery, Fire Elemental Totem, Force of Nature, Rapid Fire, Bestial Wrath,
Readiness, trinkets, tinkers), not even under the lust node's Heroism. Fix, **shared code** (`BurstCooldowns.h/.cpp`,
`BurstWindowStrategy.cpp`), the entry-keyed release `docs/systems/consumables-and-burst.md` prescribes:
`BurstAllowedOnAdd` lists 33988, 36064 (Immortal Guardians) and 33966, 33985, 33983 (platform tentacles), and the base
gate passes a DPS bot's burst on one. Those entries exist only in this fight, and the Ulduar window still holds phase 2
to the Brain, so no other boss and no other phase changes. Tanks and healers keep the gate (a DK tank's Army of the Dead
is a 4 s channel). Reader: `--phase3` `burst cooldowns` (casts and the gate's veto rows by role).

**Next window should show:** `--phase3` `taunts run out short of the tank` with nearly all chained and `a non-tank swung
at within 2 s of the fade` 0 (here 2 / 0 / 1, all dead); `yogg.tankhold` `chain taunt` rows; non-tanks killed by fresh
Guardians before the first tank death under 3 / 0 / 6 (the swap-starved ones, question below, stay). `burst cooldowns`
with ranged casts in phase 3 and the gate's ranged veto rows near 0 (here 327 / 154 / 251). Round 16 again with 0
Crushes on a claiming tank. Yogg's phase 3 rate is too noisy for one window.

**Question for the user (the swap spends the taunts fresh Guardians need).** uld3 swapped the pile six times in 64 s
(8:46.7-9:50.7, each a Righteous Defense or taunt at under 50%), and the spawns at 9:15.7 and 9:25.7 went 16-17 s
without a taunt and killed four (Uldzad, Uldzak, Uldzax, Uldzaf); uld1's 10:54.2 spawn, untaunted until +10.9 s, killed
its healer Uldxad at +7.1 s between swaps at 10:49.4 and 10:56.7. Should a fresh Guardian on a non-tank be taunted before
the swap while the holder is still over 35%? **Recommended: yes, for one window**: a full-power Guardian one-shots a
healer or a ranged, while a holder at 35-50% under a pile usually lives the 8 s until the swap's next chance; tank
deaths at 35-50% are the risk to watch.

**Seen, not picked.**

- uld1 5:42.6, two Crush deaths: wave 2's stun was ending, the pet guard pulled Uldxau's Serpent off the Crusher at
  5:37.05 and `YoggSaronPetFallbackTarget` sent it to the nearest add, a Corruptor 5.7 yd from that Crusher, still
  inside its reach, so the Crusher kept the pet as victim and coned Uldxal and the hunter himself 24 yd behind it when
  the stun lifted. The fallback takes the nearest add without testing a swinging Crusher's reach (the phase 3 leftover
  pick skips any within 25 yd). Small, Yogg-only: next candidate.
- uld2 8:51.4: Uldyam's Death and Decay went down at 8:40.06 and a Crusher spawned inside it at 8:40.25; its ticks made
  him the victim and he died in place (window 21's Uldyam death has the same shape). The hold gates casts only.
- Uldxai, the enhancement shaman, died to a phase 1 nova again with nothing up, as in windows 16-22.
- Brain team portal entries over 2 s after the open 19 / 16 / 11 a pull, and uld1 wave 5's Uldxay never got a portal.

**Review.** A tank claimed for a beacon drag no longer chains (`YoggSaronTauntFadesShort`): when its drag taunt fails,
guardian control runs, and a chain would spend the taunt the drag needs. A chain lands only inside taunt range (30 yd):
of the 10 short taunts here the other tank was within 30 yd of the Guardian (centre to centre) in 5 at 1 s before the
fade, 8 at 0.5 s and 9 at 0.25 s, so expect most chained, not all.

**User answer (2026-11-24) to round 17's question (the swap spends the taunts fresh Guardians need):** yes, for one
window: a bot tank taunts a fresh Immortal Guardian that is hitting a non-tank before doing a tank swap, as long as the
holding tank is above 35% health (round 18 builds it).

## Round 18 (2026-11-24, window 26 build e834a2708: round 17)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head e834a2708 --pulls 10` (window report
`scratchpad/window26/window26-yogg-saron.md`): one valid pull per pool, 0 humans, Freya's 62670 on the raid, no DC veto
inside a pull. Read with the full `yogg_saron.py` and scratch scripts (`scratchpad/yogg-r18/`: each phase 3 death with
its killer's age, time loose and distance to each tank and their taunt cooldowns, the tanks' notes and casts, who woke
each Guardian, where the melee and ranged stood) over `snap`, `cast`, `dmg`, `note`, `move` and `death` rows. Window 25
(round 16's build) is the baseline, reread with the new `--phase3` lines.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261124-121450-8` | `603_8_yogg-saron_1795522535` | wipe 11:55, 33 deaths | 135.2 s | 436.4 s, 5: S 19.5, C 8.0, I 18.8, S 19.0, C 4.7 | from 9:31.7 with 4 tentacles (Crushers 47.0, 85.0%; Corruptors 46.2, 75.1%), 144 s, Yogg 29.8 → 22.5% |
| uld2 | `tr-20261124-121349-7` | `603_7_yogg-saron_1795522475` | wipe 11:40, 31 | 139.5 s | 433.3 s, 5: S 15.5, I 22.3, C 4.5, S 16.6, I 11.1 | from 9:32.8 with 5 (Crushers 22.3, 85.8%; Corruptors 10.0, 95.5, 100%), 127 s, 30 → 26.1% |
| uld3 | `tr-20261124-121550-9` | `603_9_yogg-saron_1795522596` | wipe 10:57, 32 | 142.9 s | 378.7 s, 4: S 21.4, I 18.5, C 10.9, S 19.3 | from 8:41.6 with 5 (Crushers 16.4, 99.5%; Corruptors 61.4, 83.6, 100%), 136 s, 30 → 21.8% |

**Cycles to 30%:** five, five and four, all three in phase 3 again (window 25: five, five, four). Phase 3 opened with
two Crushers in every pull: the user's goal (at most one) not met.

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 2 (Uldxai, the enhancement shaman, 1:24.4 and 1:48.4); phase 2 Death Ray 2 (Uldxag 3:16.5,
  Uldxai 4:33.3, both walking for a portal), Laughing Skull 1 (Uldxai 8:52.5); phase 3 Immortal Guardian 28 (first +57.5
  s, the tanks at +72.0 s, 16 s after the 10:27.7 beacon heal, and +95.3 s).
- uld2: phase 1 Shadow Nova 1 (Uldyan 1:45.4); phase 2 none; phase 3 Immortal Guardian 29 (first +7.3 s, the first tank
  at +42.0 s), Lunatic Gaze 1 (Uldyas 10:52.4).
- uld3: phase 1 Sara's Blessing 2 (Uldzax 1:29.6, Uldzat 1:58.5), Shadow Nova 1 (Uldzai 2:14.3); phase 2 none; phase 3
  Immortal Guardian 29 (first +52.7 s, a beacon dragger; the tanks at +68.8 / +73.5 s, 11.4 / 16.2 s after the 9:38.95
  beacon heal).

**Verdict on round 17, chain taunt: fixed on its own check.** `--phase3` `taunts run out short of the tank` 1 / 0 / 3
(window 25: 4 / 1 / 5), chained by the other tank before the fade 1 / 0 / 1 (1 / 0 / 2), a non-tank swung at within 2 s
of the fade 0 / 0 / 0 (2 / 0 / 1, all died); `yogg.tankhold` `chain taunt` 0 / 2 / 3 rows.

**Verdict on round 17, burst on phase 3 adds (shared `BurstCooldowns`): fixed on its own check.** `burst cooldowns`:
ranged casts 12 / 13 / 7 (window 25: none but Shadowfiend), the gate's ranged veto rows 0 / 0 / 0 (327 / 154 / 251);
healer and tank rows stay, as built. Not readable on Yogg: ranged put 92 / 96 / 96% of 54.4 / 35.0 / 45.7k/s into the
leftovers all phase.

**Stop rules.** No kill. Phase 3 was picked in rounds 3-5 and stays stuck as the throughput race; this round builds the
user's answer to round 17's question, and the second pick is a new root cause inside it (as rounds 7 and 17 were), not a
retry.

**Ranking** across pools: phase 3 Immortal Guardians 86 (raiders killed by a fresh Guardian before the first tank death 2
/ 5 / 0, every one out of the tanks' reach; then the pile and the beacon heals); Shadow Nova 4; Death Ray 2; Sara's
Blessing 2; Lunatic Gaze 2. Phase 2 cost 3 / 0 / 0, the lowest yet.

**Baseline for the user's answer** (new `--phase3` lines, up to the first tank death; fresh means no tank has held it
yet). `fresh on a raider`: 5 of 7 Guardians, median 4.7 s, max 12.7 s, 30.3 s in all / 4 of 4, 4.8, 7.7, 18.3 s / 1 of 7,
0.3 s (window 25: 7 of 8, 1.5, 6.3, 14.8 s / 2 of 5, 1.4, 2.0, 2.8 s / 7 of 10, 1.7, 10.1, 26.3 s); `raiders killed by a
fresh Guardian` 2 / 5 / 0 (window 25: 1 / 1 / 4, uld1's Uldxad and uld3's four being round 17's swap-starved cases). In
this window no fresh Guardian met a swap: uld1 swapped three times from 10:43.2, after its last fresh kill, uld2 twice
and uld3 once, after their first tank death. Every one of the seven fresh kills was out of reach: the killer 37-62 yd
from both tanks, whose taunts reach 30.

**Built: the user's answer** (`UldEncounter_YoggSaron.h/.cpp`, `UldActions_YoggSaron.cpp`). `YoggSaronTankSwapTake`
splits into `YoggSaronTankSwapHolder` (whom this bot would take from, a live swap's or a new one's, starting nothing) and
`YoggSaronTankSwapTake(botAI, holder)` (starts it). In guardian control, while the holder is over
`ULDUAR_YOGG_SARON_TANK_SWAP_DEFER_PCT` (35), the taker first runs the loose loop over Guardians whose victim is a
non-tank player at tier 1 (never a drag return or a hunter's Distracting Shot hold): taunt, else Righteous Defense on
the victim; a cast notes `yogg.swapdefer` (`<holder> <health %>`) and ends the tick. Otherwise it takes as before. The
code reads the victim, not the age: before a tank death, a Guardian on a raider is a fresh one or one that slipped,
and both one-shot a healer. The swap now starts on its first take that lands, not when it falls due, so a deferral
never leaves the holder shedding through the 8 s the taker's taunt cools (before, a taker with its taunt spent started
the shed too). A warrior, druid or death knight taker has one taunt, so a deferral waits out its cooldown; a paladin
takes with Righteous Defense next tick. Same at 10 and 25, normal and hard mode; a human holder is read the same way and
only bot tanks defer.

**Picked second, independent and small, a bug: phase 3 melee on Yogg are never held at the melee spot.** Melee samples
on Yogg from +15 s to the first tank death (new `--phase3` `melee on Yogg`): over 30 yd from the melee spot 87 / 87 / 45%
(window 25: 57 / 97 / 54%), within its 15 yd 6 / 12 / 25%, on Yogg's west side, his front, 12-22 yd from him and
within reach of the Guardian spawn ring (38-48 yd from him). The tanks hold the melee spot and taunt 30 yd, so a fresh
Guardian no tank took at stasis end walks away from them after the first player in the map's list, a fixed melee
standing out there (uld1 Uldxay, uld2 Uldyay; `first victim` melee at +3.9-4.1 s 5 / 4 / 0 of 11 / 10 / 11, uld3's
tanks taking theirs at stasis end): uld1 10:15-10:31 Uldxan and Uldxay stood 38-40 yd from the spot on Yogg when G371,
woken at +0.3 s by Uldxal's Army of the Dead ghouls and held by them 34-56 yd out for 21 s, turned on them (both dead,
the tanks 37-62 yd off); uld2's Uldyan (9:40.1) and Uldyaw (10:00.4) died the same way, 39-48 yd from the spot. Root
cause:
`YoggSaronTrigger::PhaseThreeStationReaches` (`UldTriggers_YoggSaron.cpp:71-79`) gave melee a reach of `MeleeDistance`
(0.75) from Yogg's centre: 18.4 yd from the spot minus the 15 yd radius is 3.4, so it read Yogg out of the melee spot's
reach and released them (`yogg.station` `released` as each picks Yogg, e.g. uld1 Uldxar 9:31.8, then `reach melee` to
(1980.4, −47.1), 31 yd from the spot). Yogg's combat reach is 20, so the spot is 18.9 yd 3D inside his 22.25 `reach
melee` range.

Bug: the doc's station claims a bot while standing there costs nothing, and melee wait at the spot for guardian control.
Fix (`UldTriggers_YoggSaron.cpp`): melee reach is `reach melee`'s, `MeleeDistance` plus both combat reaches; the station
then walks melee on Yogg to the spot round the body and parks them. A Guardian counts likewise by its live reach (display
29024: 1, grown by Empowered's scale): released past 17.25 yd plus that reach, was 15.75. Ranged keep `SpellDistance`; the resolver's station test reads only phase 3 ranged, unchanged.
Same at 10 and 25, normal and hard mode, with or without a player. No shared code.

**Next window should show:** for the swap, `swaps deferred for a Guardian on a raider` above 0 wherever a swap meets
one, and `tank deaths within 10 s of one on them` 0 (one or two a pull at 35-50% means back to the old order);
`fresh on a raider` time and `raiders killed by a fresh Guardian` under 30.3 / 18.3 / 0.3 s and 2 / 5 / 0. For the
melee, `melee on Yogg` within 15 yd 80%+ and beyond 30 near 0; melee damage on Yogg no lower than 29.5 / 26.4 / 33.5k/s
(the `damage split` melee rate times its Yogg share); `first off a tank` to melee fewer. Phase 3 still ends on the pile
and the beacon heals.

**Seen, not picked.**

- The first beacon heal ended both tanks in two pulls: uld1's 10:27.7 heal (tank Uldxaa held up to 3 healed, took 256k,
  healed 241k, died +16.0 s), uld3's 9:38.95 (+11.4 / +16.2 s). The stuck throughput race again.
- Ranged on leftovers stand out of the tanks' reach too: ranged samples over 30 yd from the melee spot 17 / 87 / 90%,
  and uld2's three ranged kills (Uldyau, Uldyaj, Uldyao, 9:56-9:59, 48-51 yd from both tanks) came from there, G363
  on a ranged 0.2 s after it spawned, before its stasis ended. The far leftover walk is the user's choice; worth a
  question if fresh kills of ranged persist once melee stand at the spot.
- Army of the Dead in phase 3 (uld1 9:52.9; window 24 uld3 once): its ghouls woke two fresh Guardians in the spawn ring
  (+3.2 s, +0.3 s) and held one out of every taunt for 21 s.
- uld1's Uldxai, the enhancement shaman, died to a phase 1 nova twice again.

**Review.** Both root causes hold. The reader reread gives the log's `melee on Yogg`, `fresh on a raider` and
fresh-kill lines for all three pulls. uld1's melee went `yogg.station` `released` at 9:31.6-9:35.5 and `reach melee`
walked them in on Yogg's west side, Uldxar stopping at (1980.4, −47.1), 22.0 yd from him in 3D: Yogg's reach is 20
(display 28817 since core `2026_11_06_01`), so the findings doc's 30 (melee range ≈ 34 yd) and the reader's
`COMBAT_REACH` entry now read 20. The Guardian reach above is the Immortal Guardian's (display 29024), not the phase 1
Guardian's 4. A paladin taker in a live swap defers its second button too: Righteous Defense takes up to 3, then Hand
of Reckoning goes to a Guardian on a raider before the holder's fourth. Left: the reader and the doc give a Crusher
reach of 8, where `2026_11_06_01` sets display 28814 to 4.5 unscaled; not checked at runtime.

**Question for the user (the deferral's scope).** The answer was for a fresh Guardian; the build defers for any
Guardian on a raider, fresh or one a tank already held that slipped. Over the 17 swaps of windows 25-26, at the moment
a swap fell due 2 met a fresh Guardian on a raider and 3 a slipped one, and over the next 8 s slipped ones sat on
raiders about as often as fresh ones (177 against 161 snapshot rows), so the build defers about twice as often as the
answer asked. **Recommended: keep it for this window**: the reason given, a full-power Guardian one-shots a healer,
holds for a slipped one too, and `tank deaths within 10 s of one on them` counts the cost either way.

## Round 19 (2026-11-24, window 27 build 0687fa6a4: round 18)

**Data.** `raidtest.py report --boss yogg-saron --raid uld --head 0687fa6a4 --pulls 10` (window report
`scratchpad/window27/window27-yogg-saron.md`): one valid pull per pool, 0 humans, Freya's 62670 on the raid, no DC veto
inside a pull. Read with the full `yogg_saron.py` and scratch scripts (`scratchpad/yogg-r19/`: the uld1 handover's
Guardians, raid and back-line moves every snapshot, each back-line phase 1 dodge's destination against the low Guardians
on the stack over all 21 pulls of windows 19-27, cloud radii and speed per pull, the uld2 Death Ray hit) over `snap`,
`move`, `note`, `dmg` and `death` rows. Windows 25-26 are the baseline.

| Pool | Run | Trace | Out | Phase 1 | Phase 2: Brain lost per cycle | Phase 3 |
|---|---|---|---|---|---|---|
| uld1 | `tr-20261124-134846-9` | `603_9_yogg-saron_1795528172` | wipe 8:42, 33 deaths | 141.2 s, 12 deaths | 380.7 s, 4: C 2.3, I 0.9, S 0.0, C never cleared; Brain at 96.8% | never |
| uld2 | `tr-20261124-134826-8` | `603_8_yogg-saron_1795528151` | wipe 12:42, 30 | 130.9 s | 602.0 s, 6: C 13.3, I 21.8, S 16.2, C 3.4, I 10.5, S 2.9 (held from 34.6% at 13.2 s left, survived at 31.8%); wave 7's team never opened its door | never |
| uld3 | `tr-20261124-134704-7` | `603_7_yogg-saron_1795528070` | wipe 11:55, 32 | 141.4 s | 434.0 s, 5: I 25.8, S 18.3, C 11.6, I 6.3, S 8.0 (held from 36.2% at 18.9 s left, phase 3 7.6 s before the end) | from 9:35.4 with 6 tentacles (7.79M; Crushers 41.9, 83.2, 95.1%), 140 s, Yogg 30 → 25.9% |

Deaths by mechanic (a rezzed bot dying again counts twice):

- uld1: phase 1 Shadow Nova 12 (1:00.8 two melee; **2:06.0 eight**: three melee, two ranged, three healers; 2:15.8 two
  melee); phase 2 Insane and script kills 6, Squeeze 5, Corruptor 4, Psychosis 2, Laughing Skull 2, Brain Link 1, a
  charmed raider's Living Bomb 1. A brain team of 15 took the Brain 3.2% in four cycles.
- uld2: phase 1 Shadow Nova 3 (melee, one each); phase 2 Squeeze 7, Corruptor 6, Death Ray 4 (**8:00.9 three ranged**,
  11:18 one grabbed), Insane and script kills 4, Grim Reprisal 3, Laughing Skull 2, a charmed raider's Malady 1.
- uld3: phase 1 Shadow Nova 4 (1:52.5 two melee, one through Hand of Sacrifice; 2:12.3 a melee and a Fervor holder);
  phase 2 Laughing Skull, Squeeze, Grim Reprisal, Death Ray (grabbed) 1 each; phase 3 Immortal Guardian 20 (the first
  tank at 10:30.6, +55.2 s), Lunatic Gaze 3 (ranged), Corruptor 1.

**Rounds 17 and 18 did not cause the 2:06 multi-kill or the long phase 2s: their code runs in phase 3 only.**
`git diff e834a2708 0687fa6a4` touches Yogg in `ControlPhaseThree` and `PhaseThreeStationReaches` (called only by the
phase 3 station, positioning and target pick), and round 17's `BurstAllowedOnAdd` passes the base gate on tentacles
while the Ulduar window still holds phase 2 burst to the Brain (`phase 2 burst` on the platform 0 / 0 / 0). The 2:06
multi-kill is an older bug, picked below. uld2's 602 s phase 2 is chance plus known mechanisms: the random illusion
order gave it two Chamber cycles in its first five (window 26's uld2 one), Diminish Power was carried below a median 26.0
/ 31.5 / 40.2 s in cycles 4-6 (×0.85 / ×0.64 / ×0.51 to the door) because the breaks waited for portal entries at +18.8 /
+23.3 / +19.4 s (question below), and the 8:00.9 Death Ray took three ranged (seen, below); it missed phase 3 by 1.8%.
uld1's phase 2 is downstream of its phase 1.

**Verdict on round 18, swap deferral: not exercised.** `swaps deferred for a Guardian on a raider` 0, `yogg.swapdefer`
never written: only uld3 reached phase 3, and before its first tank death no tank held 3 Guardians, the swap's floor
(one swap, 10:41.4, after it). `tank deaths within 10 s of one on them` 0. Kept, per the user's answer for this window.

**Verdict on round 18, phase 3 melee at the spot: fixed on its own check.** uld3 `melee on Yogg` within 15 yd of the
spot 90%, beyond 30 yd 2% (window 26: 6 / 12 / 25% and 87 / 87 / 45%); `first off a tank` to melee 2 of 11 (window
26 `first victim` melee 5 / 4 / 0 of 11 / 10 / 11). Melee damage on Yogg 20.9k/s (61% of 34.2k/s; window 26 29.5 / 26.4 /
33.5k/s): melee near the tanks now take healed and gaze-safe Guardians (30% of their damage), and five of the ten brain
team melee never reached the station. One pull; read again. Round 17's chain taunt did not fire here (2 short taunts, 0
chained, one non-tank swung at and killed).

**Stop rules.** No kill. Phase 3 stays stuck (rounds 3-5) and is not picked. The phase 1 nova was picked in round 7
(Guardians dying off the stack); this is a different root cause, the back line's own walk into the stack.

**Ranking** across pools: phase 2 collapse 47 (uld1 21 after its phase 1, uld2 27 from 8:00), downstream of uld1's
phase 1 and uld2's slow cycles; Shadow Nova 19 (12 in uld1); phase 3 Immortal Guardians 20 (stuck); Death Ray 5;
Lunatic Gaze 3.

**Picked: the back line dodges into the stack.** uld1 2:01.99-2:02.14: nine ranged and healers at the station, 21.5 yd
west, stepped off an orbit-1 cloud (15.3 yd out, passing 6.2 yd inside them) with `yogg-saron phase 1 spacing action`
to (12.8 yd, bearing 163°), 11.3 yd from G869 at 9% on the stack. From 2:02.66 they dodged G867 (8%, dragged off the
stack to 25 yd by the Fervor tank Uldxam) through the middle: destinations 2.0-4.9 yd out, accepted at 2:03.5. G869
died at 2:02.97 (15 raiders, 8 of the back line), G867 at 2:06.03 at 10.4 yd (14 raiders, 6 of the back line, eight
dead). Root cause: `GetYoggSaronNovaThreats` leaves out low Guardians on the stack for ranged and healers, rightly for
the trigger since the station is outside their blast, so the action's hazard set does not have them either, and
`FindNearestPositionClearOfHazards` with its middle bias lands the dodge inward (`UldActions_YoggSaron.cpp`,
`YoggSaronPhase1SpacingAction::Collect`, no `clear` for the back line). Over windows 19-27 (21 pulls), 1003 of 2025
back-line phase 1 dodges ended inside 20.5 yd (887 cloud steps), and 40 of 83 back-line nova hits, 7 of 12 back-line
nova deaths, fell on a bot still standing where one left it (`scratchpad/yogg-r19/inside.py`). Noted as seen in rounds
10 and 11 (window 17 uld1 1:10.9, window 19 uld1 1:10.6), never picked.

Bug: the doc's back line stands outside the stack's blast. Fix (`UldEncounter_YoggSaron.h`, `UldActions_YoggSaron.cpp`):
`ULDUAR_YOGG_SARON_P1_BACK_LINE_INNER_EDGE` (the band's inner edge, 21.5 − 1.0) as `set.clear` and `set.fallbackClear`
for ranged and healers, so a phase 1 dodge, cloud or nova, never lands closer to the middle; a bot already inside is
moved out when the node fires. The trigger is unchanged; the station node walks a bot back from inside the band as
before. Same room and station at 10 and 25, normal and hard mode, with or without a player (bots' dodges only). No
shared code. Reader: `--novas` `back-line phase 1 dodges landing inside the band` and `nova hits on one still standing
there` (`inside_dodge_hits`, tested); here 36 of 83, 12 (3 died) / 35 of 190, 1 / 33 of 52, 1; windows 25-26: 22-76 a
pull, 0-1 hits.

**Found on the way, a stale model: the cloud orbits.** Every trace on disk (windows 6-27) measures the clouds at 15.3 /
20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd from `ULDUAR_YOGG_SARON_MIDDLE` at 2.0 yd/s (Sara's `creature_summon_groups` group 0,
core DB `2026_09_30_00`), while `ULDUAR_YOGG_SARON_CLOUD_ORBITS`, the reader and the findings doc hold the old script's
11.6 / 21.4 / 31.2 / 41.0 / 50.9 / 60.8 at 3.0. So the 21.5 yd station sits in reach of orbits 1, 2 and 3, the
cloud-free core is 6.8 yd (the code uses 2.8, the pile leash 3.1), and `--clouds` labels most spawns `no cloud`. The
findings doc now says so; the constants are a question (positions).

**Next window should show:** `--novas` `back-line phase 1 dodges landing inside the band` 0 and `nova hits on one still
standing there` 0 (here 36 / 35 / 33 and 12 / 1 / 1); `back line caught by a nova in phase 1` under 9 / 1 / 2 bots;
phase 1 nova deaths under 12 / 3 / 4 and no back-line death to one; `CLOUD SPAWNS` `the raid's own feet` no higher than
6 / 5 / 5 (the dodge now steps along the band or out); phase 1 no longer than 131-141 s. Round 18's deferral again
wherever a swap meets a Guardian on a raider, judged by tank deaths within 10 s of one.

**Questions for the user** (plan changes, not built):

- **Q1, the cloud orbits.** The phase 1 positions were derived from cloud orbits the core no longer uses (above): the
  station is reached by three orbits, not one, and melee could stand out to ~6.8 yd without waking orbit 1. Should a
  round re-derive the phase 1 cloud geometry from the measured orbits? **Recommended: yes, in two steps**: first the
  reader's orbit labels and a measurement of what each orbit costs at the station (back-line wakes and steps per pass),
  then one position change at a time with navprobed spots, the melee core first; the only single-orbit band near the
  back line, 29.4-32.9 yd, is past spell range from the stack, as the doc judged for 31.2.
- **Q2, the Diminish Power break waits for the last portal.** Round 16's break fires once every team member is below
  (the user's (b): after the brain team clicks), so a straggler holds it: uld2 cycles 4-6 claimed at +19.1 / +25.2 /
  +19.4 s, and the team below carried ×0.85 / ×0.64 / ×0.51 for 26-40 s. Should the break fire once the members
  carrying that Crusher's stack are below, a straggler still on the platform taking the re-cast down with him?
  **Recommended: yes, for one window**: it frees the rest ~15-20 s sooner, and the straggler carries what he would
  have carried anyway.

**Seen, not picked.**

- uld2 8:00.4: a Death Ray hit seven ranged and healers, three died. Four were on a `yogg-saron body detour action`
  walk and issued no dodge for ~1 s while the ray closed from 13.5 to 3.3 yd (Uldyap: `yogg.deathray` `inside` at
  7:59.41, its next move a spacing walk at 8:00.46, after the first hit); no action row in the gap, cause not found.
  Next candidate.
- uld1 1:48.4: the tank Uldxam took Sara's Fervor holding G867 (26-39%) and ran to 34 yd, dragging it off the stack to
  the handover anchor, where it turned on a ranged at 2:00.5: a Fervor tank's run drags its Guardians.
- The station trigger's band test reads `GetDistance2d` (centre − 1.5), so a bot on the spot reads 20.0, off the 21.5 ±
  1.0 band: `p1station` re-issues `band` at the spot (`ok=0 there`) and `parked` never latches.
- `YoggSaronCloudLead` projects at `GetSpeed(MOVE_RUN)`; the clouds move at 2.0 yd/s, so if their run speed is higher
  the lead overshoots (not checked).
- uld3's phase 3 opened with three Crushers; ranged 96% on tentacles all phase, Yogg 0.04%/s.

**Review.** The root cause holds: uld1's nine dodges to 12.8 yd at 2:01.99-2:02.14 and the walks to 2.0-7.1 yd
through the middle, accepted at 2:03.43-2:03.55, are in the `move` rows; `inside.py` reproduces 1003 of 2025 (887
cloud), 40 of 83 and 7 of 12; every window 27 cloud measures 15.3-54.1 yd at 2.00 yd/s. The fix also takes a cloud
step's inward option, which the middle bias chose 887 times: where nothing past 20.5 yd clears a cloud and its lead
within the 25 yd search, the bot now stays for the station walk, so `the raid's own feet` (6 / 5 / 5 here) judges
that cost. Doc corrected: `InformCloud` reads `GetDistance`, net of Sara's 1.5 and the cloud's 1.0 reach, so orbit 2
(21.4 yd 3D, 18.9) is contact-only too: window 27's 15 summons on orbits 1-2 each had a raider within 8.7 yd, while
orbit 3 fired twice with nobody near. The reader's `--clouds` `inner` list (`CLOUD_ORBITS` under 20) still holds
orbit 1 alone; that is Q1's reader step.

## Round 20 (2026-11-24, window 29 build 897faf0d8: rounds 17-19)

**Data.** Window report `scratchpad/window29/window29/window29-yogg-saron.md` (`raidtest.py report --boss yogg-saron
--raid uld --head 897faf0d8`): six valid pulls, one per pool, 0 humans, Freya on the raid. Traces
`603_{4,5,6,7,8,9}_yogg-saron_17955377{74,59,54,64,70,70}` (uld1, uld2, uld3, uld4, uld5, uld6), read with
`yogg_saron.py --novas --phases --brain --portals --tentacles --phase2 --phase3 --crush --clouds`, `postmortem.py`
and scratch scripts (`scratchpad/yogg-r20/`: each phase 1 Guardian pair under 6 s with who targeted and cast on
the second, and over the 27 pulls of windows 19-29 every gap window's loss, aimed damage and area actions).

Deaths by mechanic:

- uld1 (A): nova 3 (Uldxai 1:35 and 2:17, Uldxat 2:09); phase 3 Immortal Guardian 29, Yogg 23.6%.
- uld2 (B): Sara's Blessing 1, nova 1 (2:11); phase 3 Immortal Guardian 29, Yogg 10.8%.
- uld3 (C): nova 9 (0:58.3 five melee, a pair 2.2 s apart; Uldzaj 0:42 and 1:22; 2:28 two); phase 2 from 6:32
  Corruptor 8, Squeeze 5, Induce Madness 7, Death Ray, Crush, Brain Link 1 each.
- uld4 (A): nova 2 (2:12), Death Ray 1; phase 3 Immortal Guardian 30, Yogg 10.6%.
- uld5 (B): nova 4 (1:09; 2:12 two, a 2.2 s pair; 2:17); healer to a Death Ray 3:08; phase 2 Corruptor 13, Squeeze 7,
  Induce Madness 4, Death Ray 1, Sara 1 (17:01).
- uld6 (C): nova 1, Lunatic Gaze 1; phase 3 Immortal Guardian 30, Yogg 13.5%.

**Verdict on round 19 (back-line dodges stay outside the band): fixed.** Dodges inside 20.5 yd 0 of 93 / 83 / 107 /
133 / 159 / 93 (window 27: 36 / 35 / 33), hits on one standing there 0 (12 / 1 / 1), back line caught in phase 1 0 in
all six (9 / 1 / 2), every nova death a melee. `the raid's own feet` 5-8 (6 / 5 / 5), phase 1 137-158 s (131-141; uld3's
158 s lost seven melee). Round 18: swaps deferred 1 / 2 / 0 / 0, no tank death within 10 s; phase 3 melee within 15 yd
of the spot 82 / 88 / 86 / 86%. Round 17's chain: 10 of 20 short taunts chained, 3 non-tanks swung at (uld4).

**Stop rules.** No kill. Phase 3 stays stuck. Phase 1 novas were picked in rounds 6, 7 and 19 for other root causes,
each fixed on its own check (ladder stacks, Guardians off the stack, back-line walks); this one is the gap leak.

**Ranking.** Phase 3 118 (stuck); phase 2 collapse 49, both behind phase 1 melee losses; phase 1 nova 20; Death Ray
2 outside the collapses.

**Picked: the second Guardian of a pair dies inside the nova gap.** uld3 0:56.140: a Guardian died 5.3 yd out and its
nova chain took 8862 (1.8 yd out, 3.5 yd from it) from 11.3% to 4.8%; 8862 lost the last 50.6k in 2.0 s with no
non-tank targeting it.
Both tanks had it as their target (Uldzaa's Judgement of Vengeance and Vindication on it), Uldzay's Whirlwind at
0:56.179 put Deep Wounds on it, Uldzam's Death and Decay ticked on it; its nova at 0:58.347 killed Uldzao, Uldzax,
Uldzay, Uldzaw and Uldzai. uld5 2:10.106: the second sat at 7.5% → 3.6% with Uldvaa (Cleave, Heroic Strike, Shield
Slam) and Uldvab on it, and died 2.2 s later on Uldvax and Uldvay.

Over windows 19-29 (27 pulls, 202 gap windows, the new `--phases` line): a low Guardian within 10 yd of the middle
lost 3.0-3.9%/s inside the gap, 34k/s, so one under ~20% at the first death never outlasts it. Bots aimed 9.6k/s at
it (ranged still on it 5.1k, tanks 3.8k, melee 0.6k), the rest was splash. Two causes in the strategy's own
guards:

1. `YoggSaronPhase1StackTarget` (`UldEncounter_YoggSaron.cpp:3719-3737` before the fix, called from
   `ControlPhaseOne`, `UldActions_YoggSaron.cpp:2063`) gave the tank the lowest Guardian in melee reach, which inside
   a gap is the one held back: a tank on it in 64-100% of gap samples, 1.23 tanks a sample. Review: the node
   runs only while a Guardian waits to be fetched, and over 30 pulls (windows 19-29) it made the switch in
   13% of those tank samples (the switch traced to `yogg-saron guardian control action`); 36% were targets
   kept from before the gap, 24% `tank assist` (the generic picker: aggro, melee reach, lowest threat), the
   rest other switches. This fix covers the 13% only.
2. `YoggSaronPhase1AoeHoldMultiplier` (`UldMultipliers_YoggSaron.cpp:171-184` before) held only `Aoe`-typed
   actions, so in the same windows it vetoed Seed, Chain Lightning, Volley and Blizzard while Maul 334, Swipe (Bear)
   208, Consecration 169, Multi-Shot 139, Divine Storm 85, Whirlwind 71, Thunder Clap 46, Hammer of the Righteous
   37 and Magma Totem 31 ran. The doc names Consecration and Explosive Trap among its reaches; neither is typed `Aoe`.

Bug: the gap and the hold exist to keep that Guardian alive for 6 s. Fix (`UldMultipliers_YoggSaron.h/.cpp`,
`UldEncounter_YoggSaron.cpp`): `HitsNeighbours`, the Crusher hold's test made shared in the file (`IsRaidAreaDamage`
plus Maul, Hammer of the Righteous, Heart Strike, Avenger's Shield; heals and a positive spell exempt unless it is a
named multi-target action, a summon or periodically triggers on enemies), now keys the phase 1 and leftover AoE
hold too; summons were missing from the Crusher hold's exemption test, so Magma Totem and Explosive Trap now count
there as well. The tank's stack attack takes the lowest killable Guardian in reach, else the healthiest. Same at 10
and 25, normal and hard mode, with or without a player (a human's area spells and target are his own). No shared
code changed (`IsRaidAreaDamage` and `RaidSplashCache` only read). Reader: `--phases` `low Guardians in the gap`
(`gap_leak`, `actions_in_windows`, tested).

**Next window should show:** `low Guardians in the gap` under 3.0-3.9%/s, `a tank on one` down by at most the
control node's share (about an eighth of 64-100%: the generic picker is untouched), `area run` without Maul,
Swipe, Consecration, Divine Storm, Whirlwind, Thunder Clap or Multi-Shot; fewer pairs under the 6 s gap than 1-3
a pull and fewer nova deaths on a pair than 9 (uld3 5, uld5 3, uld1 1). Back it out if phase 1 runs past ~165 s or
Guardians start swinging at non-tanks in phase 1 (the tanks lose area threat during holds).

**Seen, not picked.**

- The handover's first seconds took 11 of the 20 nova deaths, mostly single novas on melee walking to the anchor;
  the doc's open item (the pile is one blast).
- Ranged finish cast-time spells on a Guardian gone unkillable (the AI yields while casting), 5.1k/s of the gap
  loss, and 1.35 pets a sample sat on low Guardians.
- uld5's healer Uldvae rode one Constrictor for 54 s (6:44-7:38) and died to Squeeze.

## Round 21 (2026-11-24, window 31 build 9f0c9a4c7: round 20)

**Data.** Window report `scratchpad/window31/window31/window31-yogg-saron.md`: six valid pulls, one per pool, 0
humans, Freya on the raid. Traces `603_{1,2,3,4,5,6}_yogg-saron_17955415{23,33,19,29,34,40}` (uld1-uld6), read with
`yogg_saron.py --phases --threat --clouds --fervor --novas --phase3 --brain` and `postmortem.py`; scratch scripts
(`scratchpad/yogg-r21/`) over the 48 traces of windows 19-31: Guardian targets on the stack, tank hold vetoes,
swings on non-tanks inside and outside the gap, spawns, each nova death with the victim's bar.

Deaths by mechanic:

- uld1 (A): nova 7 (Uldxai 0:51 and 1:34, Uldxar 1:24, four at 2:12.6 in the handover at 37-63% after Dark Volleys),
  Dark Volley 21 (2:04, then 2:23-2:45), Sara's Blessing 1; wiped 24 s into phase 2.
- uld2 (B): nova 3 (Fervor Uldyar 1:40, the shaman Uldyak 2:01 and 2:17), Sara's Blessing 1; phase 3 Immortal
  Guardian 27, Yogg 5.9%.
- uld3 (C): nova 8 (Fervor Uldzat 0:44 and Uldzay 1:24, a pair at 0:58.3 / 0:59.6 five, Uldzaj 1:16); phase 2 from
  8:16 Curse of Doom 7, Draining Poison 5, Squeeze 4, Induce Madness 3, Psychosis 2, Death Ray 1; Brain 51.7%.
- uld4 (A): nova 4 (the shaman Ulduai 0:44 and 1:24, two at 2:29.8 in the handover); phase 3 Immortal Guardian 29,
  Yogg 3.9%.
- uld5 (B): nova 4 (Fervor Uldvak 1:08, Uldvak 1:52, two on a leftover at 2:39.8), Squeeze 5, Curse of Doom 8,
  Induce Madness 8, Draining Poison 4, Wandering Plague 1; phase 2 over 607 s, Brain 30.9%.
- uld6 (C): nova 2 (the shaman Uldwaj 0:25 and 0:52); phase 3 Immortal Guardian 30, Drain Life 1, Yogg 12.0%.

**Verdict on round 20.** Its target, the second nova of a pair inside the gap: fixed. A: no pair death (uld1 one
pair 4.7 s apart, uld4 two, no deaths). B: no pair. C: uld3 lost five to a pair 1.28 s apart whose second Guardian
was at 4.5% when the first died, out of any gap's reach; uld6 one pair, no deaths. Gap loss 2.1-2.6%/s (3.0-3.9), a
tank on a held one 29-85% (64-100%), each area action 2-6 a pull in the gap (Maul 16-22). Back-out condition: phase
1 ran 141.6-157.3 s, under 165, but **Guardians turned on non-tanks**: within 10 yd of the middle, a Guardian left a
tank for a non-tank 17 / 19 / 17 / 8 / 19 / 5 times (uld1-uld6), 5.7 a minute, against 2.7 over windows 19-28 (36
pulls, none over 13) and 3.4 in window 29; warlocks took 37 of 85 (7 of 49). The turns follow the tanks' holds: 8.0
a minute in the 5 s after a tank's hold veto, 4.0 otherwise. Tanks were held 43-100 s of phase 1 (no tank veto in
window 29): Consecration, Death and Decay, Blood Boil, Pestilence, Swipe, Maul, Thunder Clap.

**Stop rules.** No kill. Phase 3 stays stuck. Not stuck: this round backs out round 20's tank side.

**Picked: round 20's hold on tanks turns Guardians off the stack**, the cause of uld1's wipe with Q1's cloud
touches. The warlock Uldxak took stack Guardians off the tanks 11 times (Guardian 68869 at 1:36 and 1:46, 68872 at
1:52 and 2:00, 68874 at 1:58 and 2:05); each walked to the 21.5 yd station and parked there (not killable off the
stack under 35%). With six more spawned by cloud touches at the station (0:46 twice, 1:34 twice, 1:46, 1:56; the
raid's own feet 12 of 20, 5-9 in the other pulls), phase 1 ended with 8 Guardians alive, one leftover died in 24 s,
and Dark Volley (each Guardian every 8 s, `boss_yoggsaron.cpp:1113-1116`) killed 21; Uldxak died at the station at
2:23 under two Guardians. `YoggSaronPhase1AoeHoldMultiplier::GetValue` (`UldMultipliers_YoggSaron.cpp:186-193`),
keyed on `HitsNeighbours`, held the tanks' area threat whenever a non-focus Guardian under 30% stood within 10 yd of
the middle or the focus (`YoggSaronPhase1AoeHold`, `UldEncounter_YoggSaron.cpp:3897-3922`), far longer than the
6 s gap, and the warlocks' DoTs on attackers out-threatened the tanks on the Guardians nobody aims at.

**Fix (round 20 backed out for tanks).** The multiplier returns 1 for `PlayerbotAI::IsTank(bot)`, so tanks run as
before round 20: none of their area actions is `Aoe`-typed, and window 29 has no tank veto. Non-tanks keep the
`HitsNeighbours` hold (leftover hold too), and the tank's stack attack stays killable first. Same at 10 and 25,
normal and hard mode; a human tank's area spells were always his own. No shared code. Reader: `--threat`
`Guardians within 10 yd of the middle turning off a tank` (`stack_turns`, tested), by the new target's class.

**Next window should show:** turns off a tank at or under ~3.4 a minute and no phase 1 hold veto on a tank; gap
loss between 2.1-2.6 and 3.0-3.9%/s with Maul, Swipe, Consecration and Thunder Clap back in `area run`; pair nova
deaths no worse than window 29's 9; Guardians alive at the ring 1-3.

**Seen, not picked.**

- The enhancement shaman died to one nova from full 10 times (window 29: 6 shaman nova deaths): bar 20.6-23.0k
  against unresisted 20.9-23.8k. uld1's melee started 1.7k short (no Blood Pact at the pull), uld2's 2.3k
  (Commanding Shout up at 11 s); a buff gap at the pull, not round 20.
- Fervor holders still walking out on the spacing node took a doubled nova (37.9-40.8k): 4 (window 29: 1).
- uld1's DK tank aimed Dark Command at back-line Guardians 36-45 yd away: 24 of 31 taunts failed.
- Yogg reached 3.9% (uld4) and 5.9% (uld2), the lowest yet.

## Round 22 (2026-11-24, window 33 build 9ad197722: round 21)

**Data.** Window report `scratchpad/window33/window33/window33-yogg-saron.md`: six valid pulls, one per pool, 0
humans. Traces `603_1_yogg-saron_1795545779`, `603_2_…1795545789`, `603_3_…1795545789`, `603_4_…1795545789`,
`603_5_…1795545794`, `603_6_…1795545780` (uld1-uld6), read with `--threat --clouds --novas --crush --brain
--tentacles --phase3`; a scratch count of `yogg-saron phase 1 aoe hold multiplier` vetoes by role.

Deaths by mechanic (phase 1 / 2 / 3), all six wiped in phase 3:

- uld1 (A): — / Curse of Doom 3, Draining Poison 1, Squeeze 2, Death Ray 1 / Immortal Guardian 20, Draining Poison 2,
  Roar 1; Yogg 27.9%.
- uld2 (B): — / Death Ray 2 / Immortal Guardian 29; Yogg 22.6%.
- uld3 (C): nova 4 (a chain at 2:02.7 / 2:06.6 / 2:08.65 killed three, the later two Guardians at 9.3% and 9.6%; a
  Fervor-doubled 40.0k at 2:17.4) / Death Ray 1 / Immortal Guardian 25, Roar 1, Gaze 1; Yogg 26.0%.
- uld4 (A): nova 2 (the shaman Ulduai) / skull Gaze 1, Death Ray 1 / Immortal Guardian 27, Drain Life 1, Gaze 1;
  Yogg 11.7%.
- uld5 (B): — / Brain Link 1 / Immortal Guardian 30; Yogg 25.5%.
- uld6 (C): nova 3 (the shaman Uldwaj, rezzed twice) / Death Ray 1, Curse of Doom 1 / Immortal Guardian 24, Draining
  Poison 1, Gaze 2; Yogg 24.9%.

**Verdict on round 21 (tanks keep their area threat): fixed**, per composition. Turns off a tank within 10 yd of the
middle: A 3 / 1, B 12 / 10, C 5 / 6, 2.5 a minute in all (window 31: 5.7; windows 19-28: 2.7). No hold veto on a tank:
1078 vetoes, all ranged and melee. Gap loss 2.2-3.1%/s with Maul, Swipe, Consecration and Thunder Clap back in `area
run`. Pair nova deaths: one chain in uld3 (3), as round 21's uld3 pair, its later Guardians under 10% and beyond any
gap. Guardians alive at the ring 4 / 3 / 1 / 2 / 1 / 3. Dark Volley 0 (21). B's turns stay above 3.4 a minute (a
lead).

**Stop rules.** No kill. Phase 3 stays stuck: every Guardian leaves its tank at stasis end (+4.0 s), known since
rounds 7 and 17; no new root cause. Yogg's end tracks the phase 2 leftover stock (uld4: 3 tentacles, 1.8M, 11.7%;
the rest 5-10, 4.7-8.3M, 22.6-27.9%), which the phase 2 cycle rate sets.

**Picked: the user's answers Q1 (step 1) and Q2.**

**Q1 step 1, the reader on the measured orbits.** `CLOUD_ORBITS` 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 with
`CLOUD_SPEED` 2.0 (`yogg_saron.py:122-123`). Every spawn now gets an orbit (uld1 had 12 of 17 `no cloud`); `--clouds`
labels phase 1 samples from snapshots, not the code's `yogg.cloudreach`; `PILE_LEASH` reads 6.8; Sara's-timer
orbits are those under 20 yd net of 2.5 reach (orbits 1 and 2); `P1_ROOM_RADIUS` stays the code's 69.3. New `the
station's cost by orbit` (passes of a cloud within 8.5 yd of a back-line bot within 5 yd of the station spot,
Guardians it woke with one at the mark, cloud dodges by bots there). Window 33:

| Pull | orbit 1 woke / passes | orbit 2 | orbit 3 | station of all | cloud steps there |
|---|---|---|---|---|---|
| uld1 | 2 / 3 | 2 / 2 | 1 / 1 | 5 of 17 | 12 (11 orbit 1) |
| uld2 | 2 / 3 | 2 / 3 | 1 / 1 | 5 of 16 | 14 (orbit 2) |
| uld3 | 2 / 3 | 2 / 2 | 1 / 1 | 5 of 14 | 15 (13 orbit 2) |
| uld4 | 2 / 3 | 2 / 2 | 1 / 1 | 5 of 15 | 14 (orbit 2) |
| uld5 | 2 / 4 | 2 / 2 | 1 / 1 | 5 of 14 | 17 (14 orbit 2) |
| uld6 | 2 / 3 | 1 / 3 | 1 / 1 | 4 of 16 | 3 |

So the station's three orbits each wake about one Guardian a pass, orbit 3 included; one pass a pull sends the whole
back line stepping. Next round (Q1 step 2) makes the first navprobed position change, the melee core first.

**Q2, the break per carrier.** `YoggSaronPowerBreakClaim` (`UldEncounter_YoggSaron.cpp:3026-3036`) no longer calls
`YoggSaronBrainTeamDown` (deleted): a Crusher channelling with its `64145` carried under Illusion Room is claimable
at once. Baseline from the new `--crush` column `carried below N s before` (`carrier_wait`): 27 claims, medians per
pull 7.6 / 2.0 / 1.7 / 9.5 / 0.3 / 10.4 s, 11 of 27 waited 9.5-16.9 s (stragglers); Crushes on a breaking tank 0.
`--brain` carried below where carried: medians 0.5-26.5 s, damage dealers ×0.73-1.00 to the door. Same code at 10 and
25, normal and hard mode; breakers stay bot tanks, carriers any group member, so a real player in the team changes
nothing. No shared code.

**Next window should show:** `--clouds` station cost 4-5 a pull again, no `no cloud` spawn. `--crush` every claim
`carried below` under ~1 s; `--brain` carried medians mostly under ~10 s; more claims per wave where a straggler
takes the re-cast down; Crushes on a breaking tank 0 and no Crush death within 10 s of a break; Brain per cycle up
and fewer tentacles at phase 3. Back out if breaking tanks take Crushes or die, or claims pull a tank off its job
more than ~3 times a wave.

**Seen, not picked.**

- Some claims walk 13-26 s and the channel drops only at the stun (uld2 8:54.1 +18.9 s, uld6 7:31.7 +26.0 s).
- uld3's chain: the later two Guardians were under 10% when the first died, as round 21's pair.
- The enhancement shaman died to one nova from full 5 times (uld4, uld6).

## Round 23 (2026-11-24, window 35 build ce2ffa6be: round 22)

**Data.** Window report `scratchpad/window35/window35/window35-yogg-saron.md`: six valid pulls, one per pool, 0
humans, the first on the professions rosters; baseline window 33 plus filler 33c (12 pulls of 9ad197722). Traces
`603_1_yogg-saron_1795550325`, `603_2_…1795550330`, `603_3_…1795550321`, `603_4_…1795550332`, `603_5_…1795550337`,
`603_6_…1795550338` (uld1-uld6), read with `--crush --brain --tentacles --phase3 --novas --clouds`; scratch counts of
nova deaths by bar and of gap-held Guardians' loss by who was on them; the new `--phases` line over windows 33-35.

Deaths by mechanic (phase 1 / 2 / 3), all six wiped in phase 3:

- uld1 (A): nova 1 (shaman, 21.5k bar, from full) / Death Ray 3, Brain Link 2, script kill 1, Squeeze 1 / Immortal
  Guardian 22, Gaze 2, Draining Poison 1; Yogg 26.6%, 6 tentacles at phase 3.
- uld2 (B): Sara's Blessing 1 / leftover nova 1 / Immortal Guardian 26, Drain Life 3; Yogg 11.0%, 2.
- uld3 (C): nova 4 (shaman from full twice, again at 37% after Reincarnation; a warrior at 62%) / — / Immortal
  Guardian 28; Yogg 16.9%, 2.
- uld4 (A): nova 4 (shaman twice, rogues 23.1k and 23.9k, all from full) / Death Ray 2 / Immortal Guardian 27; Yogg
  13.1%, 3.
- uld5 (B): nova 6 (five at 2:04.80 in one tick; the shaman again at 2:22) / Death Ray 2, Reprisal 1 / Immortal
  Guardian 16, Gaze 2, Draining Poison 2, Curse of Doom 2; Yogg 27.1%, 10.
- uld6 (C): nova 1 / — / Immortal Guardian 31; Yogg 6.5%, 2.

**Verdict on round 22 (Q2, break per carrier): kept**, on its own targets. First carrier below a median 0.2 / 0.1 s
before the claim in A (uld1 15 claims, max 0.2; uld4 6, max 3.0), 0.1 / 0.1 in B (uld2 6, max 2.7; uld5 10, max
8.6), 0.0 / 0.2 in C (uld3 4, max 0.2; uld6 4, max 2.1); the channel left the team a median 2.1-12.2 s after the
claim (the walk). Carried below, per wave median 1.0-24.0 s, 10 of 18 under 10 s (window 33 0.5-26.5). Crushes on a
breaking tank: uld1 2 on Uldxam (24.8k, no death), 0 elsewhere; no Crush death. Claims stay ~3 a wave (uld1 4 on one
Crusher's re-casts twice). Brain per Stormwind / Icecrown cycle 15.0-24.9%, Chamber 2.2-22.5%; tentacles at phase 3
6 / 2 / 2 / 3 / 10 / 2 (window 33 10 / 5 / 7 / 3 / 6 / 7, unlike rosters). Q1 step 1's reader holds: the station woke
4 / 5 / 5 / 5 / 5 / 6 Guardians, no `no cloud` spawn.

**Stop rules.** No kill. Phase 3 stays stuck: every Guardian still leaves its tank at stasis end (+4.0 s), and the
longer phases 3 (211-265 s with 2-3 leftovers) end on the same throughput race; no new root cause, a question (Q3).
Q1 step 2 does not rank first: no death mechanic traces to the melee core's position.

**Picked: a free low Guardian bleeds out while the focus works a healthier one** (the nova, 17, top outside phase 3;
the double nova cost uld5 its pull). uld5 1:52.2-1:56.9: the gap after 1:46.2 was over and G8948 sat free at 6.0-0.1%
on the stack, while the held focus kept every non-tank on G8962 from 75.0% to 27.2%. G8948 died to splash at 1:56.85,
leaving G8962 (27.2%) and G8956 (15.7%) both held in the gap; the warrior tank's Cleave and Revenge, area damage and
a pet took them to 3.8% and 3.5%, and the kill of G8956 at 2:04.800 took G8962 with it: two novas in one tick, five
melee dead, the platform at 23-33k/s after. Root cause: `YoggSaronPhase1Focus` (`UldEncounter_YoggSaron.cpp:3844-3846`)
keeps a killable held focus outside the handover unless it stops counting for Sara; `YoggSaronLowGuardianTakesOver`
gave a free low one the focus back in the handover only. New `--phases` line `focus past a free low one on the stack` (half the bot non-tanks on a healthier
Guardian while the lowest under 30% on the stack is out of its gap, before the handover): 12.5-19.6 s a pull here,
6.2-23.8 over windows 33 / 33c, and 12 runs over 18 pulls ended in a pair under the gap, against 13 pairs in all
(window 33's uld3 chain of three, 33c's 2:02.18 pair included).

Bug: the strategy kills the lowest killable Guardian first and spaces deaths on its own schedule. Fix
(`UldEncounter_YoggSaron.cpp:3844-3846`): `lower` no longer needs the handover, so a killable Guardian under 30% and
lower than the held one takes the focus in all of phase 1 (`yogg.p1focus` `lower`). Gap and chain rules unchanged, so
the raid still works the next Guardian while a low one waits out its gap. Same code at 10 and 25, normal and hard mode;
the focus is the bots', a real player only adds splash. No shared code. Reader: `unparked_rows`, `runs_into_pairs`
and `show_free_low`, tested.

**Next window should show:** `focus past a free low one on the stack` near 0 s (12.5-19.6 here), `yogg.p1focus`
`lower` before the handover; `under the 6 s gap` under 5 in six pulls and no nova killing three or more in one tick;
phase 1 nova deaths from pairs 0 (5 here); phase 1 no longer than 133-152 s and `counting for Sara` still enough.
Back out if phase 1 runs longer or the focus flips between two Guardians more than once a death.

**Seen, not picked.**

- 7 nova deaths from full on 21.5-23.9k bars: the ladder fired (Shamanistic Rage, Cloak of Shadows) and the cooldowns
  ran out; uld4's first nova went from 10% to dead in 0.2 s, before any button.
- Death Ray: 5 of 7 victims were on a `phase 2 spacing action` walk when it hit.
- uld1's phase 2 lost seven (Death Ray 3, Brain Link 2) and reached phase 3 at 9:30 with 6 tentacles.

## Round 24 (2026-11-25, window 37 build ce636f992: round 23)

**Data.** Window report `scratchpad/window37/window37/window37-yogg-saron.md` (six pulls, one per pool), widened to
22 pulls since ce2ffa6be with `raidtest.py report --head ce2ffa6be --pulls 8` (A 6, B 8, C 8). Traces
`603_15…1795556061`, `603_16…1795556067`, `603_20…1795556557`, `603_17…1795556068`, `603_18…1795556073`,
`603_19…1795556506` (uld1-uld6) with `--phases --novas --phase3`, the other 16 with `--phase3`; scratch counts of
melee health before each nova, healing after it, pets on gap-held Guardians, focus changes per death, taunt readiness
at Guardian swings on non-tanks and Vigilance procs.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A) kill: nova 1 / Death Ray 1 / Immortal Guardian 27, Drain Life 2; Yogg 1.56% 2 s before the kill.
- uld4 (A) kill: nova 3 (shaman twice, rogue, from full) / Death Ray 1 / Immortal Guardian 1.
- uld2 (B): nova 5, Sara's Blessing 1 (2:14-2:15) / — / Immortal Guardian 24, Gaze 1; Yogg 26.2%.
- uld5 (B): nova 3 (2:11, one nova) / — / Immortal Guardian 25, Roar 1, Hand of Sacrifice 1, Drain Life 1; 14.3%.
- uld3 (C): nova 4 (1:25) / Death Ray 2 / Immortal Guardian 26; 27.1%.
- uld6 (C): nova 1 / Death Ray 1, Gaze 1 / Immortal Guardian 28, Roar 1; 1.65% at 12:26.

**Verdict on round 23 (a free low Guardian takes the focus all phase 1): kept**, on its own target in every design:
`focus past a free low one on the stack` A 1.1 / 1.4 s, B 0.8 / 0.5, C 3.4 / 0.7 (window 35 12.5-19.6); `lower` 4-8
before the handover, `chain` 0 (window 35 4-6); pairs under the gap A 1 / 0, B 1 / 1, C 1 / 0; phase 1 129-149 s;
focus changes 1.6-2.6 a death (1.8). Not met: three ticks killed three or more, and pairs killed 9 (5; target 0).
Both pairs came from two held low Guardians side by side, not a free one. uld2 2:13.7 (handover, lowest first): the
raid killed G68977 at 2.2% while G68976 stood ~5 yd off at 5.5%, tank-held; the nova took 3.2% off it and splash the
rest in 1.4 s, five melee dead (they sat at 23-57% for 4 s from 2:08). uld3 1:19.2-1:22.9: G68961 (23.7%, on the
stack) waited on the chain rule for G68940 (19.4%, 14 yd out, parked under the 35% floor); both bled ~2.5%/s with
nobody on them, G68940 died on reaching the stack and G68961 (13.6%, 6.6% after the nova) 2.7 s later, four melee
dead. uld5's 2:11 triple was one nova on a rogue, the shaman and a rogue at 68-70%, 8 s after a nova followed by 61k
of healing on the melee (others 67-238k).

**Stop rules.** Not polished: B and C have no kill. Phase 3 stays stuck as a race, but B's taunt starvation is a new
root cause. Nova pairs were picked in r20 and r23, so not a third time. Q1 step 2 does not rank first.

**Picked: B's tanks run out of taunts in phase 3** (Immortal Guardian, 131, and the design gap the brief asks for).
uld5 (B) phase 3: 9 of 17 Guardians opened on a melee at +4.0 s, 9 of 15 sat on a raider before a tank held them
(median 1.1 s, max 6.5), three raiders killed by fresh Guardians before the first tank death, when 17 of 36 swings on
non-tanks came with no bot tank's taunt off cooldown (A's uld4 1 of 55 counting Death Grip, 18 without). Root cause:
the warrior's Taunt and the bear's Growl are B's only phase 3 taunts (the control owns all of them,
`UldActions_YoggSaron.cpp:88-103`), and the warrior's Vigilance, whose every hit resets Taunt (50725,
`spell_warr_vigilance_trigger`), sits where `CastVigilanceAction::GetTarget` (`WarriorActions.cpp:101-139`) puts it:
the highest-gear dps. uld5 kept it on hunter Uldvau all pull (29 resets in phase 3), uld2 on a melee warrior then a
rogue (16). A bug: the control intends every loose Guardian taunted, and the warrior holds a reset it never aims at
the tank being hit.

**Fix.** `yogg-saron vigilance` (`ACTION_RAID + 2.5`, `YoggSaronVigilanceTarget`): in phase 3 a bot warrior tank
casts Vigilance on the living tank with the most attackers within 30 yd, unless its own Vigilance is already on
a tank or that tank carries another warrior's; `yogg.vigilance` names the tank. Only B fields a warrior tank at 25 and
10; a human tank is a valid target, a human warrior runs nothing. Same code at 10 and 25, normal and hard mode. No
shared code: the generic picker stays as is and stands down once the bot's Vigilance is on a group member. Reader:
`--phase3`'s per-tank line reads each class's taunts (`every taunt it has cooling`, was Hand of Reckoning only, 0 for
non-paladins) with Vigilance resets, plus `no bot tank with a taunt ready` before the first tank death; tested.

**Next window should show** in B (uld2, uld5): `yogg.vigilance` on the bear early in phase 3; the warrior's `every
taunt it has cooling` far under the bear's, `no bot tank with a taunt ready` under 20% of swings (25-50%); fresh
Guardians on a raider a median under 1 s (1.1-2.7) and raiders killed by a fresh one before the first tank death under
1 a pull (2.25). A and C unchanged. Back out if B's tanks die sooner or `first off a tank` turns onto the warrior
or the raid more often: Vigilance moves 10% of the bear's threat to the warrior (59665).

**Seen, not picked.** A's DK tank had Death Grip ready at every swing on a non-tank while the control never casts it;
B's warrior and bear hold Challenging Shout and Roar all phase 3; uld6 lost its paladin tank to Deafening Roar at
11:50 with Yogg near 5% and wiped at 1.65%.

## Round 25 (2026-11-25, window 39 build 6694fb83e: round 24)

**Data.** Window report `scratchpad/window39/window39/window39-yogg-saron.md` (six pulls, one per pool). Traces
`603_12…1795560525`, `603_7…1795560485`, `603_8…1795560495`, `603_11…1795560520`, `603_10…1795560514`,
`603_9…1795560500` (uld1-uld6) with `--phase3` and the new `--burn`; Vigilance resets (50725 cast rows on the warrior)
counted per phase 3 in B.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A): nova 2 / Death Ray 1 / Immortal Guardian 27, Roar 1, Hand of Sacrifice 1, Drain Life 1; Yogg 3.63%.
- uld4 (A): — / — / Immortal Guardian 31, Drain Life 1; Yogg 4.75%.
- uld2 (B): nova 2 (one melee twice) / — / Immortal Guardian 29; Yogg 12.31%.
- uld5 (B): nova 2 (one melee twice) / Death Ray 1 / Immortal Guardian 26, Gaze 2; Yogg 9.41%.
- uld3 (C): nova 1 / Death Ray 1 / Immortal Guardian 29, Drain Life 1; Yogg 9.70%.
- uld6 (C) kill: — / Crush 1 / Immortal Guardian 2.

**Verdict on round 24 (Vigilance on the other tank): kept**, on its own target in B. `yogg.vigilance` named the bear
in both B pulls; the warrior's Taunt reset 86 (uld2) and 57 (uld5) times in phase 3 (window 37 16 and 29), and it
taunted 36 / 34 times against the bear's 21 / 18. Raiders killed by a fresh Guardian before the first tank death 0 /
0 (2.25 a pull). Not met: `no bot tank with a taunt ready` 1 of 12 in uld2 (8%) but 24 of 35 in uld5 (69%, was
25-50%); fresh Guardians on a raider a median 1.3 / 1.8 s (target under 1). B's first tank death: uld5 +161 s, uld2's
warrior +65 s (back by a rez, again at 11:03); `first off a tank` went to melee 13 / 14, ranged 3 / 2. A and C
unchanged.

**Stop rules.** Not polished: only C has a kill on this build. Not stuck: Q3 is the user's answer, built as asked.

**Picked: the user's Q3 burn** against phase 3's Immortal Guardian deaths (144, every pull). Evidence, `--burn` on
window 39: five pulls crossed 12% at +129-154 s into phase 3; Yogg fell 0.11-0.13%/s in the 60 s before and
0.07-0.15%/s after up to the first tank death; tanks died after the crossing at +11-20 s (uld3), +27-30 (uld5),
+41-43 (uld4), +83-93 (uld1), and uld6 killed at +88 s with both tanks up. `--phase3`'s damage split: ranged
77-112k/s, 54-86% on Guardians over 30% (uld2 32% on tentacles), Yogg 1-9%; after the crossing the ranged bots aimed at Guardians 74-98% of
samples. Cause: `IsAllowedTarget` (`UldActions_YoggSaron.cpp:660-697`) keeps a Guardian over 30% allowed for phase 3
ranged at tier 2, ahead of Yogg's tier 7, to the end. The last 12% is 5.3M; ranged on him make it ~40 s.

**Fix.** `YoggSaronPhase3Burn` (`UldEncounter_YoggSaron.cpp:2106`): a ranged non-healer on the platform in phase 3
sees Yogg alive under `ULDUAR_YOGG_SARON_PHASE_3_BURN_PCT` (12); `yogg.burn` writes `guardians` / `burn` on change.
`ResolveTarget` sets `brain.burn` (`:739`) and the Guardian case (`:675`) then allows one only as a gaze target, any
Keepers. Tentacle tiers stay above Yogg, the gaze exception stays (no cast on Yogg in a gaze), DoTs, pets, drags and
melee unchanged; switching off a Guardian already stops pets on it. Same code at 10 and 25, normal and hard mode; a
human ranged does its own thing. No shared code. Reader: `--burn` (in `--summary`): the crossing, Yogg's fall before
and after, each tank's death from it, the roster's last life, ranged targets and Guardian power after, `yogg.burn`;
`burn_crossing` and `fall_rate` tested. The room gate left `--phases` for `--room` to keep the summary near size.

**Next window should show** `yogg.burn` on every ranged bot within a second of the crossing; ranged bots after it
on Yogg 0.8+ of samples (0.01-0.25), Yogg falling 0.25%/s or more after it (0.07-0.15); a kill where the tanks
live ~40 s past 12% (uld1, uld4, uld6 here), and Yogg's end lower where they don't. Judge the risk by the first tank
death after the crossing against window 39's +11 to +83 s and `Guardians at 90%+ after` (13-48%); back out if the
tanks fall sooner and Yogg ends no lower.

**Seen, not picked.** Phase 1 cost 7 nova deaths, no tick killing two; phase 3 leftovers 1-3 everywhere. Hunters
cast Misdirection 10-15 times a phase 3, all onto one tank (Q4). uld2 bottomed at 12.31% and never crossed.

## Round 26 (2026-11-25, window 44 build 229335cd3: round 25)

**Data.** Window report `scratchpad/window44/window44/window44-yogg-saron.md` (six pulls, one per pool). Traces
`603_8…1795599012`, `603_7…1795599001`, `603_10…1795599031`, `603_11…1795599039`, `603_9…1795599021`,
`603_12…1795599050` (uld1-uld6) with `--phase3 --burn --tentacles --brain`, uld1-4 `--novas`; window 39's six with
`--burn`; scratch reads of leftover targets and ranged damage per target, beacon claims over the 77 Yogg
traces on disk with drag notes.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A): nova 2 (one melee twice) / — / Immortal Guardian 30; Yogg 7.74%.
- uld4 (A): nova 3 / Death Ray 1 / Immortal Guardian 27, Gaze 1; Yogg 21.64%.
- uld2 (B): nova 1 / Death Ray 1 / Immortal Guardian 26, Mercenary Soldier 2, Gaze 1; Yogg 23.72%.
- uld5 (B): — / — / Immortal Guardian 31; Yogg 3.31%.
- uld3 (C): nova 1 / — / Immortal Guardian 31; Yogg 2.80%.
- uld6 (C): — / Curse of Doom 1, skull Gaze 1, Death Ray 1 / Immortal Guardian 28, Drain Life 1; Yogg 11.30%.

**Verdict on round 25 (the burn under 12%): kept**, on Q3's measures. Ranged on Yogg after the crossing 0.98-0.99
(0.01-0.25), `yogg.burn` on 6-10 bots within 3 s; his fall 0.14 / 0.15 / 0.19%/s (uld1 / uld5 / uld3; window 39
0.07-0.15). B (uld5) ended at 3.31% (9.41), tanks +20.6 / +45.5 s after it (+26.7); C (uld3) 2.80% (9.70), +28-30
(+11-20). A's uld1 ended higher, 7.74% (3.63), its first tank dying +7.5 s, 6.7 s after both tanks' beacon drag
(below); uld6 crossed only at +198 s behind three leftovers and lost both tanks +3.8 / +6.5 s into a collapse
already running. Not met: 0.25%/s, a kill. uld2 and uld4 never crossed (leftovers). Guardians at 90%+ after 21-40%
(14-25% before).

**Stop rules.** Not polished: no kill. Phase 3 stays stuck as a race; the both-tank drag is a new root cause.

**Picked: both tanks leave on a beacon drag** (inside phase 3's 173). `YoggSaronBeaconDraggerOrder`
(`UldEncounter_YoggSaron.cpp:1583`) admitted every bot tank while `tanksAlive > 1`, and a tank is free when only
marked Guardians hit it, so with the pile all marked both tanks claimed, the stagers too (uld1 10:31.8, uld5
10:08.2 picked both). The rule's intent, from its commit: "a bot tank only while another tank is left holding the
pile". Window 44: both tanks dragged in uld1 10:36.9, uld2 8:58.5, uld3 10:27.9, uld5 10:13.1. uld2: fresh G2334
(8:57.2) killed Uldyaq, Uldyas, Uldyaw, Uldyak, Uldyan, Uldyam 8:59.4-9:09.6 at 94-99%, 33-38 yd from both tanks;
8 raiders died in the 10.7 s drag, the tanks at 9:12.8 and 9:22.0. uld5: 7 raiders died inside 15 s of the claims, both tanks
+2.2 / +3.4 s after the heal. uld1: Uldxaa died 6.7 s after the release, the pull's first tank death. uld3: tanks
+20-22 s. The 71 older traces had 4 such drags; all 8 had a tank dead +1.9 to +21.9 s after the release. Drags by
one tank or none with no death in the 20 s before: a tank dead within 25 s in 38 of 120, raiders dead inside them
51 (0.4 a mark); inside a running collapse they cost more (uld4's 9:52 heal 7, uld3's 11:27 heal 13).

**Fix.** `YoggSaronBeaconDraggerOrder` counts living tanks and those already dragging, and keeps at most
`alive − dragging − 1` bot tanks (by GUID) at the head of the order, so the next marks go to non-heal paladins and
DKs, then hunters, then bears; the stage picks follow. A human tank counts as a living tank that never drags, so a
bot tank still drags beside one. 10-man (one mark) unchanged; same at normal and hard mode. No shared code. Reader:
`--phase3`'s beacons gain `dragged by` (claimers, tanks dragging of tanks up, raiders dead to the last release) and
`every tank dragging`; `drag_wave` tested.

**Next window should show** `dragged by` with at most one tank on every mark and `every tank dragging: 0`, raiders
dead inside a drag 0-1 a mark (uld2 8, uld5 4 here), and no tank death within 20 s of a release where both had dragged.
Back out if marks go undragged or healed marks reach the pile (`marked pairs`, `other Guardians it reached`).

**Seen, not picked.** Leftovers and the phase 3 opener (open failures 2-3). uld4's ranged stood 34.5 yd from the
Crusher, in reach (30 + its 4.5), dealing ~6.5k/s a bot against ~11k/s on Guardians elsewhere. uld2's two
Mercenary Soldier deaths came in phase 3.

## Round 27 (2026-11-25, filler 45 on build 229335cd3: round 25; builds Q4)

**Data.** Reports `scratchpad/filler45/filler45-yogg-saron.md` (window 44's six pulls and six more on the same build)
and `scratchpad/window44/window44/window44-yogg-saron.md`. New traces `603_22…1795600849`, `603_27…1795601345`,
`603_25…1795601264`, `603_23…1795601183`, `603_24…1795601193`, `603_26…1795601325` (uld1, uld4, uld2, uld5, uld3,
uld6); all twelve with `--phase3`; a scratch read of every phase 3 spawn against the bot hunters' positions. No
pull on r26's code yet.

Deaths by mechanic, the six new pulls (phase 1 / 2 / 3):

- uld1 (A): — / Death Ray 1 / Immortal Guardian 31; Yogg 2.17%.
- uld4 (A): nova 1, Sara's Blessing 1 / — / Immortal Guardian 30; Yogg 3.03%.
- uld2 (B): — / — / Immortal Guardian 29, Hand of Sacrifice 1; Yogg 11.81%.
- uld5 (B): nova 1 / — / Immortal Guardian 29, Gaze 1; Yogg 13.54%.
- uld3 (C): nova 4 (Uldzaj three times) / Death Ray 1 / Immortal Guardian 27; Yogg 15.69%.
- uld6 (C): nova 1 / — / Immortal Guardian 31; Yogg 1.83%.

**Verdicts.** r26 (at most living tanks − 1 bot tanks drag a mark): pending, no pull. Its baseline on r25's code,
12 pulls: `every tank dragging` 4 of 38 marks (uld1, uld2, uld3, uld5 of window 44, none in the six new), raiders
dead inside them 12 (uld2 8, uld5 4). r25 (burn under 12%), six more pulls: uld1, uld4, uld6 crossed, his fall
0.12-0.14 → 0.17-0.18%/s, ends 2.17 / 3.03 / 1.83% with the tanks dead +40-58 s after; uld2 crossed only once both
tanks were dead, uld3 and uld5 never (2 leftovers each). Kept; no kill.

**Stop rules.** Not polished: no kill. Phase 3 is still the stuck race; this round builds the user's Q4.

**Picked: Q4, a hunter Misdirects each fresh Guardian onto a tank.** Baseline over the 12 pulls (`--phase3`), up to
each first tank death: 111 of 179 Guardians sat on a raider before a tank first held them (median a pull A 0.7-1.6
s, B 1.2-2.2, C 0.3-0.4), first victim a tank 67 of 179, raiders killed by a fresh Guardian 15 (7 in uld2's
both-tank drag); `first off a tank` a median +4.0-4.3 s, 5-17 of them to melee a pull. The generic `misdirection on
main tank` cast 5-13 a phase 3, all on one tank, proccing on whatever the hunter hit.

Mechanics read. `boss_yoggsaron_immortal_guardian::Reset` (`boss_yoggsaron.cpp:1978`) casts Recently Spawned 64497
(DBC duration 8: 15 s) and roots it for 4 s; `JustEngagedWith` ends the stasis with `SetInCombatWithZone`.
`ThreatManager::AddThreat` (`ThreatManager.cpp:456-482`) books the redirect share through a nested `AddThreat`
before the attacker's own, so the tank's reference is created first, `UpdateVictim` picks it and
`JustStartedThreateningMe` engages the Guardian on it; a spell hit's `SetInCombatWith` (`Spell.cpp:2698`) is combat
without a threat reference. 34477: 30 s cooldown, 1.5 s GCD; its proc 35079 lasts 4 s (duration 35). Arcane Shot
instant (cast index 18 plus the ranged 500 ms stays under 0), 6 s cooldown, 40 yd/s.

**Fix.** `yogg-saron guardian misdirect` (`ACTION_RAID + 2`, `YoggSaronMisdirectGuardian` in
`UldEncounter_YoggSaron.cpp` after `YoggSaronVigilanceTarget`): a bot hunter not dragging, staged or returning claims the oldest fresh Guardian
(64497 up, unmarked, holdable, on no tank or on one leading by 1.5× at most) within 34 yd in sight, one hunter a
Guardian (`yogg.misdirect`, 8 s at most); with Misdirection ready it casts it on the tank with the most Guardians,
then the healthiest, never one shedding a swap or under `YoggSaronTankLowHold`, then shoots (Arcane, Chimera, Aimed,
Multi-Shot, Steady) only where the shot lands inside the redirect (`YoggSaronMisdirectShotLands`: 34477 unspent, or
35079's time left over cast + flight + 0.5 s), else the Guardian would open on the hunter. It keeps shooting while
35079 lasts, not under the burn. During a gaze it acts only on a Guardian already inside its 120° cast arc
(`yogg.mdshot` `gaze` otherwise; review fix: a shot turns the bot to its target, possibly into Yogg).
`yogg-saron misdirection hold` blocks `misdirection on main tank` in phase 3.
`…_DISTRACTING_SHOT_RANGE` renamed `…_HUNTER_SHOT_RANGE`. Any tank, humans included; 10 and 25, normal and hard
mode alike. No shared code. Reader: `--phase3` tags `misdirected +s` per Guardian and prints `misdirected` (claims,
shots, inside the stasis, first victim a tank; time on a raider and deaths, misdirected against the rest);
`misdirected_openers` tested.

**Reach.** The two bot hunters stood within 35 yd of 57 of 179 spawns at the spawn, 68 inside the stasis, 84 before
a tank first held them: expect a third to a half of spawns opened, under the 4 of 6 the cooldown allows.

**Next window must show, each judged apart** (r26 acts only between a beacon claim and its release, r27 only on
Guardians under 15 s old):

- r27: `misdirected` shots near the in-reach spawns, first victim a tank on nearly every shot, inside-stasis shots
  opening at the shot rather than +4.0 s; misdirected Guardians' time on a raider near 0 against the rest; `raiders
  killed by a misdirected one` 0; `first off a tank` to ranged not rising. Back out if a misdirected Guardian's first
  victim is the hunter or it flips to ranged within seconds of the opener.
- r26: `dragged by` at most one tank a mark, `every tank dragging` 0 (baseline 4 of 38), raiders dead inside a drag
  0-1 a mark. Deaths inside a drag window are r26's; deaths to a Guardian no tank had held yet are r27's.

**Seen, not picked.** Hunters all stand east, so reach caps r27; stationing them apart is a position change, after
this window. The control still spends a taunt on a Guardian a hunter has claimed.

## Round 28 (2026-11-25, window 48 on build d9964f052: rounds 26 and 27)

**Data.** Reports `scratchpad/window48/window48/window48-yogg-saron.md` (six pulls, r26 and r27 together) and
`scratchpad/filler45/filler45-yogg-saron.md` (r25's twelve). Traces `603_1…1795607074`, `603_4…1795607080`,
`603_2…1795607074`, `603_5…1795607066`, `603_3…1795607080`, `603_6…1795607067` (uld1, uld4, uld2, uld5, uld3, uld6),
all eighteen with `--phase3`; scratch reads of each heal's marks, holders and lanes, and of Army of the Dead casts
with the Guardians on ghouls per 5 s.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A): nova 1 / Squeeze 1 / Immortal Guardian 31; Yogg 9.72%.
- uld4 (A): nova 1 / Squeeze 1 / Immortal Guardian 31; Yogg 10.00%.
- uld2 (B): nova 1 / — / Immortal Guardian 30; Yogg 8.32%.
- uld5 (B): nova 2 / — / Immortal Guardian 29; Yogg 15.30% (tank dead at +106 s, 3 leftovers).
- uld3 (C): nova 2, Sara's Blessing 1 / Psychosis 1 / Immortal Guardian 25, Drain Life 1, script 1; Yogg 14.28%.
- uld6 (C): — / — / Immortal Guardian 32; Yogg 7.25%.

**Verdicts, each judged on its own measures.**

- r26 (at most living tanks − 1 bot tanks drag): fixed. `every tank dragging` 0 of 19 marks (r25 4 of 38); raiders
  dead inside a drag 0-1 a mark while both tanks stood (uld2's 18 and uld5's 4 came after a tank death). Kept.
- r27 (hunters Misdirect fresh Guardians, Q4 for one window): missed every measure it named. Shots 43 of 105 spawns,
  10 inside the stasis, median +8.3 s after the spawn; first victim a tank 20 of 43 (33 shots came after the
  stasis). On a raider before a tank held them, misdirected against the rest: A 4/8 1.6 s, 3/7 2.4 s against 4/9 1.4 s,
  4/10 1.4 s; B 4/6 1.0 s, 3/6 1.7 s against 7/11 2.0 s, 2/3 3.1 s; C 3/6 1.0 s, 4/8 1.6 s against 6/10 0.9 s, 3/8
  0.3 s. Raiders killed by a misdirected one 4 (target 0). `first off a tank` to ranged 14 of 104, not rising (r25
  29 of 202). Fresh-Guardian medians rose for A (1.6, 2.4 s; r25 0.7-1.6) and C (1.0, 0.3 s; r25 0.3-0.4), raiders
  killed by a fresh Guardian 8 in 6 pulls (r25 8 in 11 besides its both-tank drag). Backed out: Q4's window is spent
  and it bought nothing.

**Stop rules.** Not polished: no kill. Not stuck: r28 picks a new mechanism.

**Picked: the beacon after Army of the Dead heals the ghouls' pile.** In window 48 that mark spread its heal to 12,
10, 6, 0 and 10 other Guardians (uld1, uld4, uld2, uld3, uld6; uld5's came after a tank death), with 9-14 Guardians
on the ghouls at the mark. The tanks died 12-23 s after the heal in uld1, uld4 and uld6 (uld1 10:43 → 11:04, 11:06;
uld6 10:46 → 10:58, 11:00), near Yogg's 12% crossing.

Root cause. A DK casts its second Army of the Dead +111-127 s into phase 3 (all six pulls; r25 9 of 12, one at
+170 s) and the ghouls take the pile off the tanks (the tanks held 0-5 at the heal). That DK is a backup dragger
and a stager: in 11 of the 12 marks with 9+ Guardians on ghouls it staged and dragged (r25 too: 603_22, 603_27,
603_25, 603_23, 603_24, 603_10; only 603_8's DK did not, heal reach 0). Its ghouls reached its lane and took the
mark back 4-9 s after its taunt (uld1 Uldxal: taunt +0.2 s, ghoul holds the mark at the north-east lane +4.1 s, `missed`), the pile
with them; heal reach a median 6 (0-12) over those 11. `YoggSaronBeaconDraggerOrder`
(`UldEncounter_YoggSaron.cpp:1594`) excludes a bot an unmarked Guardian is hitting, but read the ghoul as the
victim, never its owner.

**Fix.** The dragger order also skips a bot whose pet or summon an unmarked Guardian is hitting (the victim's
`GetCharmerOrOwnerGUID`), for claims and stage picks alike; hunter pets and an unholy ghoul are covered the same way.
10 and 25, normal and hard mode, humans as victims or owners alike. r27's code is reverted in full (action, trigger,
node, `misdirection on main tank` hold, ids and constants, reader section and tests); `…_HUNTER_SHOT_RANGE` is
`…_DISTRACTING_SHOT_RANGE` again. No shared code. Reader: `--phase3`'s `dragged by` adds `on their pets at the mark`
and the beacon block `a dragger's pets held Guardians` (`pet_piles`, tested); on window 48 it reads uld1 Uldxal 9,
uld6 Uldwam 11.

**Next window must show:**

- r28: `on their pets at the mark` none on every mark, `a dragger's pets held Guardians` 0; the beacon after a phase 3
  Army of the Dead reaching 0-2 other Guardians (was a median 6 over 11 drags); the tanks living past +20 s from the
  12% crossing (window 48 +10-23 s; r25's best +28-58 s). Back out if a mark goes undragged for want of draggers.
- r27's back-out: `fresh on a raider` medians back near r25's (A 0.7-1.6, B 1.2-2.2, C 0.3-0.4 s) and raiders
  killed by a fresh Guardian at most 1 a pull.

**Seen, not picked.** The ghouls still hold 9-14 Guardians for 40 s and drop them at once near the 12% crossing
(lead). uld5 lost a tank at the second heal with Diminish Power on 23% of phase 3 (open failure 2).

## Round 29 (2026-11-25, window 49 on build 06854755f: round 28)

**Data.** Report `scratchpad/window49/window49/window49-yogg-saron.md` (six pulls). Traces `603_11…1795610260`,
`603_9…1795610228`, `603_7…1795610208`, `603_8…1795610218`, `603_12…1795610273`, `603_10…1795610238` (uld1, uld4,
uld2, uld5, uld3, uld6), all with `--phase3` and the new `--facing`; scratch reads of phase 3 Army of the Dead casts
and a replay of tank headings over the snapshots.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A): nova 1 / Death Ray 1, Squeeze 1 / Immortal Guardian 28, Drain Life 1; Yogg 1.78%.
- uld4 (A): nova 3 (one enhancement shaman) / — / Immortal Guardian 29, Drain Life 1; Yogg 7.90%.
- uld2 (B): — / — / Immortal Guardian 29, Drain Life 1; Yogg 5.78%.
- uld5 (B): nova 2 / Death Ray 1 / Immortal Guardian 28; Yogg 20.63% (both tanks dead at the second beacon).
- uld3 (C): — / — / Immortal Guardian 1; kill.
- uld6 (C): — / Death Ray 1 / Immortal Guardian 6 (both tanks at 10:02, kill at 10:17).

**Verdicts.**

- r28 (no dragger whose pets hold Guardians): fixed. `on their pets at the mark` none on all 20 marks, `a dragger's
  pets held Guardians` 0. Phase 3 Army of the Dead at +107-118 s in four pulls (uld6 +180 s, uld5 none); the beacon
  after it reached 0 other Guardians in uld1, uld4, uld3 and uld6 and 1 (100 → 94%) in uld2, was a median 6. No mark
  undragged. First tank death after 12%: +19-56 s (uld3 none), window 48 +10-23 s. Kept.
- r27's back-out: fresh on a raider medians A 0.5, 1.1 s; B 1.9, 2.1; C 0.3, 0.3, back in r25's range. Raiders
  killed by a fresh Guardian 2 in uld1 (11:20-11:22, in the collapse) and 2 in uld5, 0 elsewhere.

**Stop rules.** Not polished: C has its kill (uld3, 1 death; Freya-only mask), A and B none. Not stuck: phase 3
Guardians stay the top failure, but r29 picks a new mechanism.

**Picked: Guardians behind the tanks.** `Unit::RollMeleeOutcomeAgainst` (core `Unit.cpp:3068-3106`) rolls no
dodge for a player hit from behind and no parry or block for anyone. `--facing`, six pulls to the first tank death,
live (sampled 10%+, not Weakened, as the code counts them) Guardians within 12 yd of their tank:

| | behind, share of Guardian-s | landed a second behind / front | damage a Guardian-second behind / front |
|---|---|---|---|
| out of gazes | 38% (995 of 2624 s) | 0.32 / 0.17 | 3.9k / 2.0k |
| gazes | 45% (396 of 887 s) | 0.35 / 0.19 | 4.5k / 2.1k |

Every bot tank of every pull shows it (behind 24-54%); 0.32-0.35 a second sits near the 0.41 swing ceiling
(Guardians swing every 2.4 s). Cause: a tank faces only its target (`set facing` at ±45°, `AttackAction` at
±60°), control step 3 (`UldActions_YoggSaron.cpp` `ControlPhaseThree`) targets the thinnest lead, mostly the
newest Guardian from wherever it walked in, and in a gaze a tank with its target under 65° from Yogg faces straight
away (`away` / `tankfree`), which covers 39-41% of its pile. A replay of headings: keeping the target inside ±40°
covers 73% out of gazes (now 62%) and, with Yogg behind, 67% in gazes (now 55%); any target 87% / 75%; any
heading 89% / 76%. A bug: the strategy holds the pile on the tank and the tank throws its avoidance away.

**Fix.**

- `YoggSaronPile::Best` (`Util/UldYoggSaronPile.h`, native test `tools/nativetest/yogg_pile_test.cpp`): the heading
  putting the most bearings inside ±80°, target inside ±40°, Yogg at least 100° off when given, ties to a preferred
  heading.
- `yogg-saron tank pile facing` (`ACTION_RAID + 2.75`, returns false): a still phase 3 bot tank, not dragging,
  outside a gaze, turns there when it covers more live Guardians swinging at it (`yogg.pileface` before, after).
- Gaze: such a tank takes `pile` (target kept, Yogg behind) where a heading exists, turning again once its target
  sits past ±40° (review: the 0.1 rad tolerance alone let `set facing` turn it to the target, Yogg in front), else
  `tankfree` / `away` turn it to the pile's best heading with Yogg behind instead of straight away.
- Control step 3: while every Guardian in reach and the current one lead past 1.5, attack the one letting the tank
  face most of its pile (`yogg.tankhold` `pile attack`); a thin lead keeps the old rule.
- Reader `--facing` (tests `in_front`, `facing_split`), live at 10%+ like the code (review; was 1%+, 41% / 47%
  behind); boss doc: tanks in phase 3, gaze `pile`, probe table.

Same code at 10 and 25, normal and hard mode; a human tank is never turned. No shared code.

**Next window must show:**

- `--facing` per composition: behind under 28% out of gazes (now 38%) and under 38% in gazes (now 45%);
  `yogg.pileface` on every bot tank, `yogg.gaze` `pile` rows, some `pile attack`.
- Landed a second per side near window 49's (0.32 / 0.17): front rising toward behind means the turn bought nothing.
- First tank death after 12% later than window 49 per composition (A +19-56 s, B +22, C +48 or none).
- No threat cost: `first off a tank` with a cause other than `none` at most window 49's 3-5 a pull, fresh-on-raider
  medians as above. Back `pile attack` out if those rise.

**Seen, not picked.** uld5's second beacon marked two Guardians 17-18 yd from Yogg on the tank's pile; Uldvai's
Dark Command didn't take, the heal reached 7 others and both tanks died +8-10 s. uld4 lost both tanks within 10 s
of a swap deferral (holder at 74% and 48%), in the collapse after 12%. uld2's healers were at 2-17% mana (three of
four) by +180 s. A and B reach 12% 10-50 s after C (leftovers 1-3).

## Round 30 (2026-11-25, window 51 on build c9b718c29: round 29)

**Data.** Reports `scratchpad/window51/window51/window51-yogg-saron.md`, `scratchpad/window49/.../window49-yogg-saron.md`.
Traces `603_8…1795617686`, `603_12…1795617808`, `603_7…1795617615`, `603_11…1795617768`, `603_10…1795617706`,
`603_9…1795617692` (uld1, uld4, uld2, uld5, uld3, uld6) with `--facing` and `--phase3`, window 49's six for the drag
reads; `postmortem.py --death` on uld3's draggers; scratch reads of phase 3 deaths by killer age, `missed` verdicts
and dragger damage before and after the heal.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A) kill: Sara's Blessing 1 (handover) / — / Guardian 1 (in the burn).
- uld4 (A) kill: nova 2 (one enhancement shaman) / — / Guardian 2 (fresh, +85-91 s).
- uld2 (B) kill: — / — / Guardian 6 (ranged 3, two fresh; a tank twice and a melee in the last 12 s).
- uld5 (B) wipe 10.55%: nova 1 (handover) / Death Ray 1 / Guardian 29 (3 before, tanks 11:13-11:17 at the 12%
  crossing, then 23).
- uld3 (C) wipe 16.41%: nova 3 (one tick at the handover, three melee at 62-64%) / — / Guardian 29 (fresh 1,
  draggers 4, then beacon 3 and 24).
- uld6 (C) kill: Sara's Blessing 1 (handover) / — / Guardian 10 (fresh 3, draggers 3, both tanks +69 s past 12%).

**Verdict on r29 (tanks face their pile): kept.** `--facing` to the first tank death, behind share out of gazes A 27%,
B 35%, C 28% (all 30%, was 38%), in gazes A 27%, B 36%, C 31% (32%, was 45%): A and C met the targets, B the gaze
one only. Landed a second front 0.11-0.22, behind 0.23-0.53, front no higher than window 49's 0.17. `yogg.pileface`
7-28 turns on every bot tank, gaze `pile` 7-14 a pull, `pile attack` 2-16. First tank death after 12%: A none (was
+19-56 s), uld2 +65 s (was +22), uld6 +69 s (was +48); uld5 +2 s crossing at +184 s with both tanks under 9-12. No
threat cost: `first off a tank` with a cause 2-4 a pull, fresh-on-raider medians A 0.3, B 1.5-1.7, C 0.5-0.8 s.
Guardian deaths 121 → 77, kills 2 → 4, median deaths 30.5 → 8.5.

**Stop rules.** Not polished: A has its kill (uld1, 2 deaths, Freya-only mask), B's best is 6 (uld2), C's 11 (uld6).
Not stuck: phase 3 Guardians stay first, but r30 picks a new mechanism (beacon drags were r26 and r28, each fixed).

**Picked: a false `missed` verdict at a Drain Life's end.** uld3's wipe came at beacon 3 (10:36): `beaconstage` picked
two (Uldzak, Uldzas) for three marks, the bear's Growl missed, one mark had no claim, and the heal at 10:46.3 reached
11 other Guardians on the pile; both tanks died +6.0/+6.4 s. Every paladin and DK was dead by then: Uldzao in the
handover nova, Uldzaw on its beacon 1 return (+5.6 s, its DP spent 8 s before the heal), Uldzai on its beacon 2
return (+7.0 s, IBF spent at beacon 1), and Uldzam to his mark's first swing, just after a verdict that was wrong:

- 9:49.06 Guardian …633 (a mark) starts Drain Life on Uldzaj; 9:49.40 Uldzam's Dark Command on it; 9:51.381 a kick
  cuts the channel; 9:51.390 `yogg.beacondrag missed`; the claim goes to the hunter Uldzau; 9:51.601 …633 one-shots
  Uldzam (33.8k at 100%, the taunt had taken); 9:54.35 Uldzau's Distracting Shot takes …633, which kills Uldzau at
  9:58.8. The verdict cost neither death (review): Uldzam's death 0.21 s later would have freed the mark for
  Uldzau all the same, and the shot waits on the mark's time left, not the claim.
- uld5 10:26.887: the same, Uldvan's Hand of Reckoning, the channel cut 10:26.9, the mark on Uldvan 0.14 s later
  (absorbed, he lived); the claim went to a second paladin, Uldvaw, whose taunt then took it off him.

Cause: `YoggSaronBeaconDragGuardian` (`UldEncounter_YoggSaron.cpp:1708-1720`) waits out a channel that hides the
victim switch (`channelMs` elapsed, `…_TAUNT_LAND_MS`), but the tick the channel ends `channelMs` reads −1 and the
check runs at once; the Guardian picks its victim on its next update, 0.1-0.2 s later. A bug: the doc already says a
running channel defers the verdict. On windows 49-51, 13 verdicts: 2 of these (the reader's new line), 5 taunts that
took and lost the mark at the 3 s fade, 6 that never took.

**Fix.** `BeaconDrag::hiddenMs` stamps each check that sees a channel begun no later than `…_TAUNT_LAND_MS` after the
taunt; the verdict waits until 1 s (`…_TAUNT_LAND_MS`) past the last such check; a new taunt clears it. Unchanged: no
channel, or one begun later (the taunt had its second), checks at 1.5 s. Reader `--phase3`: `missed taunts` (verdicts,
the mark on its dragger within 1 s after, at a Drain Life's end), `missed_verdicts`, tested; window 51 reads uld3
2/1/1, uld5 1/1/1, uld4 2/0/0. Boss doc: the bullet and the trace note. Same code at 10 and 25, normal and hard mode,
human draggers or not. No shared code.

**Next window must show:**

- `missed taunts`: the mark on its dragger within 1 s after 0 and at a Drain Life's end 0 (window 51: 2 of 6).
- No second dragger claiming a mark already on its first; the hand-off on a real miss at most 1 s later than before
  (`missed` to the next `claim`). A dragger one-shot by its mark's first swing after a kick is open failure 2, not
  a verdict on r30: the fix saves a spare dragger's taunt, not the first dragger.
- r29 held: behind under 30% / 32% per composition, first tank death after 12% no earlier than window 51.

**Question.** Q5 in State (a mark with no free dragger; recommended: the tank with fewer Guardians drags it).

**Seen, not picked.** uld3's handover nova at 2:10.3 came 6.6 s after the previous one: three melee at 62-64% had
drawn ~12k of healing between, the healers on phase 1 station and spacing walks. A single-taunt swap taker (uld5's
bear) spent Growl on a deferral at holder 45% and the holder died 6.9 s later, before the take. Draggers press
their defensive at the taunt, ~10 s before the heal; 12 of 26 presses on windows 49-51.

## Round 31 (2026-11-25, window 52 on build f306fd18b: round 30)

**Data.** Reports `window52-yogg-saron.md`, `window51-yogg-saron.md`. Window 52 traces `603_7…1795621931`,
`603_10…1795622295`, `603_8…1795621963`, `603_11…1795622377`, `603_9…1795622163`, `603_12…1795622417` (uld1, uld4,
uld2, uld5, uld3, uld6) with `--phase3`, `--burn`, `--facing`; window 51's six with `--phase3`, `--burn`;
`postmortem.py --death` on every healer death; scratch reads of Guardians on ghouls and each pre-collapse killer's
victims.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A) wipe 6.53%: — / Death Ray 1 / Guardian 30 (2 healers to fresh ones first), script kill 1.
- uld4 (A) wipe 7.55%: nova 1 / Death Ray 1, Grim Reprisal 1 / Guardian 30.
- uld2 (B) kill: — / Death Ray 1 / Guardian 16, gaze 1 (tanks 11:15-11:18, the kill 11:24).
- uld5 (B) wipe 8.92%: — / — / Guardian 27, Captured Mercenary Soldier 3.
- uld3 (C) wipe 10.42%: nova 3 (one enhancement shaman, rezzed twice) / Brain Link 1, Squeeze 1 / Guardian 26,
  gaze 1.
- uld6 (C) wipe 10.09%: nova 1 / skull gaze 1 / Guardian 30.

**Verdict on r30 (a `missed` verdict waits out a hidden Drain Life): fixed, kept, not the cause of the drop.**
`missed taunts` (verdicts / mark on its dragger within 1 s / at a Drain Life's end): A uld1 2/0/0, uld4 0; B uld2
2/0/0, uld5 1/0/0; C uld3 5/0/1, uld6 2/0/0; window 51 had 2 of 6 on the dragger. The new condition is the old one
(`UldEncounter_YoggSaron.cpp:1711-1720`) plus a ≤1 s wait after a hidden channel, so it only delays a verdict, never
adds one: the misses' rise (6 → 12) is taunts that didn't take. Every mark had a claim. The drop sits in the tanks'
life after 12% (first tank death A +24-27 s, was none; uld2 +54, was +65; C +6-7, uld6 was +69), outside the drag
code; window 51's four kills are the top of a 0 / 2 / 4 / 1 series. r29 held: behind share out of / in gazes A
31/32%, B 33/29%, C 28/29%.

**Stop rules.** Not polished: no composition has a clean kill on f306fd18b (uld2 B 18 deaths). Not stuck: phase 3
Guardians lead, but r31 picks a mechanism no round picked (the ghoul drop, a lead since r28).

**Picked: Army of the Dead's ghouls drop their Guardians on the tanks together.** A DK casts its first Army in
phase 2 (3:41-5:10 into the pull) and the second ~6 min later, +108-121 s into phase 3 in 9 of 11 phase 3s on
windows 51-52 (+195-203 s in the other two). New `--phase3` line `Army of the Dead` (all 11):

| Pull | Cast | On ghouls up to | Last off them | Beacon 3 heal | 12% | Tanks after, 10 s | First tank death |
|---|---|---|---|---|---|---|---|
| w52 uld1 A | +121 s | 12 | 10:51.4 | 10:38.2 | 10:29.4 | 1 → 14 | 10:55.9 |
| w52 uld4 A | +108 | 11 | 10:37.0 | 10:39.6 | 10:32.4 | 1 → 14 | 10:56.3 |
| w52 uld2 B | +117 | 8 | 10:41.4 | 10:28.6 | 10:21.5 | 3 → 12 | 11:15.3 |
| w52 uld5 B | +115 | 8 | 10:45.5 | 10:35.7 | 11:05.2 | 4 → 12 | 10:59.1 |
| w52 uld3 C | +113 | 11 | 10:53.4 | 10:44.1 | 11:19.7 | 4 → 14 | 11:27.1 |
| w52 uld6 C | +110 | 7 | 10:37.5 | 10:36.6 | 10:35.7 | 6 → 16 | 10:41.3 |
| w51 uld1 A | +113 | 8 | 10:35.5 | 10:35.2 | 10:25.0 | 1 → 12 | none (kill) |
| w51 uld5 B | +115 | 8 | 10:30.7 | 10:35.3 | 11:11.7 | 0 → 10 | 11:13.8 |
| w51 uld6 C | +121 | 7 | 10:43.6 | 10:40.9 | 10:23.7 | 3 → 13 | 11:33.1 |

w51 uld2 (+195 s) dropped 13 at 11:43.8 and lost Uldyaa at 11:49 (kill 12:01); w51 uld4 (+203 s) was a kill 1 s
after its drop. In the nine early drops the release falls within 14 s of beacon 3's heal and from 41 s before to
22 s after the 12% crossing; 4 of 9 lost their first tank within 25 s of it (5 of 11 with the late two). How it
kills:

- uld4: the ghouls held the pile, so the paladin tank Ulduaa held nothing, claimed the north mark (Hand of
  Reckoning 10:29.1, its Drain Life ran 5 s uncut); the drop at 10:37.0 put Guardians back on him at the lane, the
  heal at 10:39.6 reached 5 of them (9-31% → 40-71%), both tanks died 10:56-10:58.
- uld6: the drop (10:32.7-10:37.5) and beacon 3 together; the first dragger's Dark Command didn't take
  (10:26.3), the hunter who shot it 5 s later died at 10:33.6, the second hunter took it 2.4 s before the heal
  13 yd from the pile: 11 Guardians healed, tanks dead +4.8 / +12.4 s.
- uld1: with the pile on ghouls, Uldxam walked to a Sanity Well (10:21.4) and Uldxaa to the north drag stage
  (10:23.2); a fresh Guardian from (1942.7, −15.3), 53 yd from the nearer tank, went Uldxay → Uldxad → Uldxae and
  one-shot Uldxae at 100% (40.4k, 10:28.0) with no tank taunt; the drop at 10:51.4 put 14 on the tanks and
  Uldxaa died 4.5 s later.

Cause: the strategy keeps every Guardian on the two tanks and works them there; the ghouls are an untracked third
holder whose 40 s ends, by the cooldown's arithmetic, on top of beacon 3 and the burn. A bug of the same kind as
r28 (a summon taking Guardians off the pile) and the Crusher pet-spell hold, not a plan change: no tank, target,
position or assignment moves.

**Fix.** `UldDefinition_YoggSaron.cpp`: `yogg-saron phase 3 army hold`, `Role::Any`, `YoggSaronInPhase3`, blocks
`army of the dead`. Phase 2's cast and every other summon stay. Reader `--phase3`: `Army of the Dead` (casts, peak
on the ghouls by `ghoul_hold`, tested, the tanks' count at the last sample and their most in 10 s, tank deaths in 25
s, the hold's veto count). Boss doc: the hold's bullet, the claims sentence, the trace note. Same code at 10 and
25, normal and hard mode; a human DK keeps his own button. No shared code.

**Next window must show:**

- `Army of the Dead : none, held N` on every pull with a living DK in phase 3 (N > 0 where one's cooldown came
  back), and no jump of 8+ Guardians onto the tanks inside 10 s in `Guardians per tank`.
- Beacon 3 without a tank dragging in A (window 52: uld1 and uld4 had one), and its heal reaching fewer of the
  pile than window 52's 11 / 5.
- First tank death after 12% later than window 52's per composition (A +24-27 s, B +54 s, C +6-7 s), judged per
  composition over the ten pulls each; Guardian deaths under window 52's 26.5 a pull. Back the hold out if the
  tanks die earlier between +110 and +160 s with the pile they now keep.

**Question.** Q5 stands (State).

**Seen, not picked.** Five of window 52's six pre-collapse healer deaths: fresh Guardians spawned 39-56 yd from the
tanks, first victim a fixed melee (Uldxay, Uldvay, Uldzax, Uldway), then a healer by heal threat, one swing at
100% (25-75k) before any tank taunt reached it (open failure 2). uld5's Captured Mercenary Soldiers (State).

## Round 32 (2026-11-25, window 54 on build 90d00fe28: round 31)

**Data.** Report `window54-yogg-saron.md` (30 pulls, `uld1`-`uld30`). On all 30 traces: `--phase3`, `--burn`,
`--novas --phases`, `postmortem.py` death lists; scratch reads of each raider killed before the first tank death
(the killer's age, tanked before or not, each tank's taunt state as it came in) and of each swap's shed against
Guardians on raiders, the last now the reader's `swap sheds`.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 wipe 18.75%, 33 (nova 4, ray, Squeeze / 1); uld4 kill 3 (nova / 2); uld7 wipe 7.89%, 32 (nova 3, ray,
  Brain Link / 3); uld10 kill 2 (— / 2); uld13 wipe 17.28%, 33 (nova 3, ray 3 / 6); uld16 wipe 1.85%, 33 (nova,
  ray 2 / 3); uld19 wipe 22.63%, 33 (nova 6 / 0, a tank dead +59 s); uld22 kill 21 (— / 9); uld25 wipe 4.25%, 33
  (nova 2, ray / 3); uld28 kill 14 (nova 4 / 4).
- B: uld2 wipe 7.86%, 30 (ray / 4); uld5 wipe 22.96%, 30 (Hand of Sacrifice, ray, Corruptor / 0, tank +83 s); uld8
  wipe 26.13%, 31 (nova, Sara's Blessing, skull 3, Zealot / 7, 3 to a Corruptor; phase 3 at 9:24); uld11 7.39%, 31
  (nova / 4); uld14 8.22%, 30 (nova, ray 2 / 2); uld17 4.25%, 30 (— / 3); uld20 2.68%, 31 (nova, ray / 3); uld23
  9.41%, 30 (nova / 3); uld26 13.07%, 30 (ray 2 / 2); uld29 kill 17 (— / 5).
- C: uld3 6.49%, 32 (Sara's Blessing / 5); uld6 13.04%, 32 (— / 8); uld9 8.45%, 32 (— / 3); uld12 3.76%, 32 (ray /
  1); uld15 4.63%, 31 (nova / 3); uld18 kill 2 (ray 2); uld21 kill 12 (nova 2 / 3); uld24 3.51%, 32 (— / 4); uld27
  11.39%, 30 (Sara's Blessing, nova 2 / 7); uld30 3.34%, 32 (Grim Reprisal / 3).

**Verdict on r31 (Army of the Dead held in phase 3): fixed, kept.** Every pull reads `Army of the Dead : none, held
10-31`. No 8+ jump onto the tanks came from ghouls (three of 7-9, uld7 / uld13 / uld24, are beacon returns and
collapses). Beacon 3 had no tank dragging in any of 26 pulls that reached it. First tank death after 12%: A +34-59 s
with two kills untouched (window 52 +24-27), C median +37 (was +6-7), B median +24 (window 52's one crossing +54,
the other pull lost a tank before 12%; B was +2 on window 51): no regression shown. Guardian deaths 23.8 a pull
(26.5). Tank deaths at +110-160 s: 4 of 30, none near a ghoul drop.

**Stop rules.** Not polished: clean A 2, B 0, C 1 of 10. Not stuck: r29-r31 picked facing, a drag verdict and the
ghouls; this round picks the swap shed, a mechanism no round picked.

**Picked: a shedding swap holder leaves Guardians on raiders untaunted.** 103 raiders died before the first tank
death, 75 to a Guardian under 16 s old: 37 never tanked (23 healers), 38 after a tank's taunt faded. A swap
(holder under 50% with 3+ Guardians) spends the taker's taunt on the take and sheds the holder for 8 s, in which
`ControlPhaseThree` skips the holder's whole loose loop (`UldActions_YoggSaron.cpp:2029-2037` before the fix). The
holder is healed back within a second or two (uld28: 31% at the 10:38.37 swap, 89% at 10:38.77), its taunt ready.
uld28 10:36.3: a spawn 65 yd out left stasis at 10:40.3 onto Uleday, took Uledae on heal threat at 10:41.3, walked
in and killed her at 10:45.2; Uledaa had spent Hand of Reckoning and Righteous Defense on the take, and Uledam
(DK) held Dark Command through its shed at 87-100% once the spawn was in reach. Same in uld21 9:18.6 and uld22
9:50.9. New `--phase3` `swap sheds`: 67 sheds before a tank death, 46 with a Guardian on a raider, outside a beacon
drag or its return, inside the healed holder's reach (70%+, taunt off cooldown), those Guardians then killing 26
raiders within 12 s of the swap (A 10, B 6, C 10; 13 healers, 8 melee, 5 ranged).

Bug, not a plan change: the deferral rule (user) puts a Guardian on a raider before the pile while the holder can
take it, and the shed was there to let a low holder drop the pile, not to leave a raider to a full-power swing.

**Fix.** `ControlPhaseThree`: a shedding holder at `ULDUAR_YOGG_SARON_TANK_SWAP_TAKER_PCT` (70) or over runs the loose
loop over Guardians on a non-tank player at tier 1 only (the deferral's set: never a drag return or a Distracting
Shot hold); a cast notes `yogg.tankhold` `shed taunt` / `shed defense`. Its area spells stay blocked, so the pile
stays with the taker. Same at 10 and 25, normal and hard mode; only a bot holder sheds, so a player changes nothing.
Reader: `swap sheds` (`shed_openings`, `drag_spans`, tested). Boss doc: the swap paragraph, the notes table, the trace note.

**Next window must show:** `shed taunt` / `shed defense` in `yogg.tankhold` on most pulls with sheds; `swap sheds`
raiders killed under half of window 54's 26 over 30 pulls, per composition (A 10, B 6, C 10); healers killed before
the first tank death under 28; no shedding holder dead within 10 s of a shed taunt more than once a window. Back it
out if holders start dying in their shed.

**Question.** Q6 (State): 22 of the 29 young-Guardian kills with every taunt cooling (11 healers, 14 pulls) came
within ~5 s of return taunts. Each heal lands 10 s after its mark and the marks come every 45 s, in step with the 10 s
spawns, so the spawn leaving stasis with the heal arrives while both tanks' taunts cool on the returns (uld30
10:04.0: Growl and Righteous Defense on returns, Hand of Reckoning on another; the 10:01.6 spawn killed Ulefad at
10:08.5). Returns first is a target order (draggers waited ~8 s and died before tier 0), so the user picks.

**Seen, not picked.** A's phase 1 nova deaths (State, difference 1). The other tank's chain missed 14 taunt fades
with its taunt ready (`YoggSaronTauntFadesShort` asks for the chainer within the holder's distance + 5 yd; uld22
7:52.9's DK stood 33.6 yd off against 20.5 + 5).

## Round 33 (2026-11-26, window 55 on build 2676bc65a: round 32, first build after the boss folder refactor)

**Data.** Report `window55-yogg-saron.md` (30 pulls, `uld1`-`uld30`). On all 30 traces: `--phase3`, `--burn`,
`--novas --fervor`, `--phases`, `postmortem.py` death lists; `batch.py --split-at 2676bc65a` over windows 54-55;
`yogg.*` note counts per pull against window 54; scratch reads of each beacon's drag taunts, the draggers' deaths
before the heal and the hunters' Deterrence, now the reader's `draggers killed before the heal`.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 wipe 3.81%, 32 (nova / 2); uld4 kill 5 (nova 2 / 2); uld7 kill 7 (nova 2 / 5); uld10 wipe 5.43%, 33
  (nova 3, Crush, ray / 2); uld13 kill 2 (nova / 1); uld16 wipe 17.38%, 33 (nova 5, Squeeze, ray / 2); uld19 wipe
  3.34%, 30 (— / 0); uld22 kill 1 (— / 1); uld25 wipe 5.00%, 30 (nova, Brain Link / 7); uld28 wipe 4.31%, 29 (nova
  / 2).
- B: uld2 kill 4 (— / 2); uld5 wipe 14.28%, 30 (— / 11); uld8 kill 5 (ray / 3); uld11 wipe 14.45%, 30 (Crush, ray
  3, skull / 3); uld14 wipe 11.88%, 31 (Sara's Blessing / 3); uld17 wipe 5.02%, 30 (— / 1); uld20 kill 24 (nova /
  1); uld23 wipe 3.61%, 29 (nova 2 / 3); uld26 wipe 14.83%, 30 (ray 3 / 1); uld29 wipe 28.56%, 30 (nova 5, Squeeze
  2, ray 2, Corruptor 2 / 2).
- C: uld3 wipe in phase 2 at 7:14, 31 (nova 9, then Squeeze 6, Dark Volley 4, Corruptor 5, illusion rooms);
  uld6 wipe 21.74%, 32 (nova 2, Crush 2, Corruptor / 4); uld9 kill 7 (skull 2 / 0); uld12 wipe 2.83%, 32 (— / 2);
  uld15 kill 2 (nova / 1); uld18 wipe 12.13%, 30 (nova 3, ray / 4); uld21 kill 7 (nova 2, ray / 3); uld24 wipe
  1.80%, 32 (— / 3); uld27 wipe 5.11%, 32 (nova 3 / 4); uld30 wipe 2.14%, 30 (nova, ray / 1).

**Refactor.** No regression read: `batch.py --split-at 2676bc65a` moved no metric (every range overlaps), every
`yogg.*` key still fires at window 54's rate within noise (`brainteam` / `portalslot` notes 237 → 171 a pull, the
widest drop), nova cooldowns press as before (`novadef` 8.3 → 8.7, `novaext` 2.9 → 3.0,
`novaraid` 2.1 → 2.2). Kills 7 → 10, clean 3 → 6, Guardian deaths 23.8 → 18.9 a pull.

**Verdict on r32 (a shedding holder taunts a Guardian on a raider): fixed, kept.** `swap sheds` raiders killed:
5 (A 0, B 1, C 4) against window 54's 26 (A 10, B 6, C 10); 35 shed casts (A 14, B 14, C 7) over 18 pulls. Two
holders died within 10 s of one (uld20 Uldoaa 10:08.6, uld10 Uldeaa 11:25.5), both inside a beacon collapse, not
in the shed. Raiders killed before the first tank death 103 → 76, healers 28 → 15.

**Stop rules.** Not polished: clean A 3, B 2, C 1 of 10. Not stuck: r30-r32 picked a drag verdict, the ghouls and
the swap shed; this round picks the hunters' drag deaths, a mechanism no round picked.

**Picked: hunter draggers dead before their mark's heal.** 8 of 20 wipes opened with a beacon heal reaching
5-11 pile Guardians and both tanks dead within 18 s; in 7 a dragger had died first, and in 5 of those
(uld6, uld16, uld18, uld25, uld29) a hunter. Hunters were killed before the heal on 9 of 22 Distracting Shots,
0.3-3.5 s after the shot, with Deterrence ready on 19 of the 22 and pressed on none.

uld6 10:05.810: Uldwak shoots the mark (…707) from its north-east spot (2017.0, 5.3) with 5.2 s left; the mark
leaves the pile at 10:06.76 and covers 26 yd in 2.2 s (~12 yd/s), Uldwak goes 83% → 60% → dead at 10:09.17; the
mark is back on Uldwaa at the pile by 10:11.5 and the heal at 10:11.05 reaches 7 others; Uldwab dies +6.2 s,
Uldwaa +8.3 s. uld16 9:53.889: Uldkaj's shot, Uldkaj dead 9:57.270, Uldkah (DK, at the pile after a missed taunt)
claims and taunts the freed mark 2.0 s before the heal: 7 reached, tanks dead +11.2 / +17.7 s. uld29 9:02.341:
Uleeau's shot, Uleeau dead 9:05.219, the tank Uleeaa's Taunt takes it 47 ms later: tanks dead +5.6 / +6.6 s.

Cause: `yogg-saron beacon hunter hold` blocks Deterrence for the whole drag (`YoggSaronDefinition.cpp:217-218`), on
the reading that it "undoes the pull". It doesn't: 19263's pacify (aura 25) only sets `UNIT_FLAG_PACIFIED`
(`AttackStop` commented out, `HandleAuraModPacify`), so the Guardian's Distracting Shot taunt holds; it only blocks
casting the shot (20736 `PreventionType` 2). Deterrence is 100% parry from the front (`RollMeleeOutcomeAgainst`
needs `HasInArc(M_PI)` and no cast) and 100% deflect for 5 s, which covers a mark that arrives ~2.5 s after a shot
made with ≤5 s left. `NextPhysicalDefensive` has no hunter row, so `yogg.dragdef` never fires for one. A bug: the
drag intends the hunter to hold the mark through the heal.

**Fix.** `YoggSaronHunterDeterrenceMark` (Beacon job): a hunter whose claimed mark carries its Distracting Shot,
targets it and stands within 10 yd (`…_BEACON_DETERRENCE_REACH`), Deterrence castable. `yogg-saron beacon defensive`
turns it to the mark and casts 19263 by id (`yogg.dragdef` `deterrence`); `HunterDrag` then holds it in place facing
the mark instead of walking. The class `deterrence` stays held, so it still can't go up before the shot. Same at 10
and 25, normal and hard mode; only bot hunters drag, a player changes nothing. No shared code. Reader `--phase3`:
`draggers killed before the heal` (`dragger_deaths`, tested; window 55 23 of 331, hunters 9 of 22, Deterrence 0).
Boss doc: the hunter bullet, the trace note. Review: facing the mark puts Yogg in the gaze arc at every hunter
spot (pile 17-32° off Yogg; window 55's dragging hunters took 64164 ticks of 4.5-5.3k), so during a gaze
`YoggSaronHunterDeterrenceHeading` keeps the mark within 80° and Yogg 100°+ off where a heading allows.

**Next window must show:** `yogg.dragdef` `deterrence` on most hunter shots; hunters killed before the heal at most
3 of the window's shots (window 55: 9 of 22), per composition (A 4, B 2, C 3); fewer beacon heals reaching 5+ pile
Guardians after a hunter shot (window 55: 5). Back it out if hunters die anyway under Deterrence (parried swings
absent, i.e. facing fails).

**Seen, not picked.** Paladin and DK draggers killed before the heal (14), then a late re-claim pulling the freed
mark to a bot at the pile (Leads). uld11 10:32: two marks' Drain Life ran 4.8 and 5.0 s uncut and one healed 9.3
yd from the pile (11 reached). uld3's phase 1: novas at 1:24.7, 1:33.4 and 1:39.7 killed five melee at 58-60%.

## Round 34 (2026-11-26, window 55d on build 82c682723: round 33, 60 raids at once)

**Data.** Reports `window55d-yogg-saron.md` (60 pulls, 30 valid) and `window55-yogg-saron.md`. On the 30 valid traces:
`--phase3`, `--summary`, `--brain`; `postmortem.py --death` on first tank deaths; scratch reads of each hunter shot
(Deterrence press and the mark's distance, earlier presses, first swing, death), the tanks' Guardian counts before the
first tank death, swap outcomes by taker class, and healer mana. The reader's `draggers killed before the heal` now
also prints `cooling at`.

**The stall.** Window 55d's world ticks reached 5.4 s from 14:27 to 14:31 local while its first batch was in phase 2-3;
the runner voided pulls 1-30 (frozen 2.4-11.5 s) and re-pulled them as 31-60. The `a script kill` deaths sit in the
voided pulls (254 of 260; valid pulls hold one each in uld2, uld3, uld14, uld24, uld25, uld29), and so do the raiders
killed by raiders' spells (83 of 85): insanity. In void uld25 (603_25) bots acted at a third of their rate with 1-6
snapshots per 10 s instead of 40, and its 18 script kills fall inside the stall. Everything below reads pulls 31-60.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 kill 1 (— / 1); uld4 kill 9 (nova 2 / 1); uld7 kill 5 (nova 2, ray / 1); uld10 wipe 7.12%, 33 (ray / 9);
  uld13 kill 5 (Crush, ray / 3); uld16 wipe 1.52%, 32 (— / 6); uld19 kill 4 (— / 4); uld22 wipe 6.72%, 32 (nova,
  ray, Brain Link / 1); uld25 wipe 7.30%, 31 (— / 5); uld28 kill 8 (— / 3).
- B: uld2 wipe 24.24%, 31 (nova 2, skull, Brain Link 2 / 1); uld5 wipe 15.88%, 31 (nova 3, ray / 2); uld8 wipe 5.97%,
  30 (skull / 2); uld11 wipe 12.94%, 31 (nova 2, ray / 2); uld14 wipe 14.39%, 31 (nova 2, a pet / 1); uld17 wipe
  9.42%, 31 (nova / 3); uld20 wipe 21.34%, 31 (ray 2, skull 2 / 5); uld23 kill 7 (— / 1); uld26 wipe 12.24%, 31 (nova
  2, Brain Link / 2); uld29 wipe 23.55%, 31 (nova 3, ray 2, Brain Link 2 / 2).
- C: uld3 wipe in phase 2, 31 (nova 7, Corruptor 5, Suit of Armor 4, ray 3); uld6 wipe 15.01%, 32 (nova 3, ray 2,
  skull / 1); uld9 wipe 5.70%, 31 (— / 0); uld12 wipe 2.11%, 32 (nova / 3); uld15 wipe 7.98%, 32 (nova, skull / 3);
  uld18 wipe 13.76%, 32 (Sara, nova 2 / 4); uld21 kill 29 (ray / 4); uld24 wipe 15.36%, 31 (Influence, skull / 8);
  uld27 wipe 14.76%, 32 (nova / 2); uld30 kill 7 (— / 0).

**Verdict on r33 (hunter draggers press Deterrence): working, kept.** Hunters killed before the heal: 4 of 27 shots
(A 1 of 14, B 2 of 4, C 1 of 9) against window 55's 9 of 22 (A 4, B 2, C 3); Deterrence on 16 of 27 shots, no hunter
killed under it. No collapse opened on a hunter's death (window 55: 5); 9 heals reaching 5+ had a hunter's shot among
their drags, 6 of them after the first tank death. The four deaths: three shot with Deterrence cooling, spent 34-43 s
earlier (uld2 Uldyaj 11:13.957 and uld10 Uldeaj 9:40.344 outside a drag, uld18 Uldmak 9:25.447 on the beacon before),
each dead 2.7-3.0 s after the shot to a 36-42k swing. uld29 Uleeaj shot 9:54.892 into a Drain Life on another raider
(9:53.640, uncut 5 s): the mark turned at the channel's end, ran in and struck once at 9:59.516 from ~10 yd, 24.4k on
the hunter at 85%, before the 10 yd gate had opened for a tick (it turned at ~14 yd, 9:58.98). uld4 (+1.4 s, 16.6k)
and uld10 Uldeau 11:10.566 (+4.1 s, absorbed; pressed 0.9 s after the gate opened) took the first swing before their
press too; uld24 Uldsau's (+2.2 s, 12.4k) came after its mark's heal at +0.7 s, outside the drag. Valid draggers killed
before the heal 18 of 319 (window 55: 23 of 331).

**Stop rules.** Not polished: clean A 4, B 0, C 0 of 10. Not stuck: r32 picked the swap shed, r33 and r34 the hunter
drag.

**Picked: the phase 3 collapse, a plan question (Q7).** In window 55 a beacon heal opened 8 of 20 collapses; here 2
of 21. The first tank death now follows attrition on the pile (State, phase 3): uld15 C 10:55-11:04, the paladin
Uldjaa under 10 Guardians went 87% → 27% → 63% → dead while the bear Uldjab stood at 96-100% with one, its Growls
spent on loose and chained Guardians, and no swap came: the paladin crossed 50% for under a second. uld5, uld12, uld18
and uld26's holders fell from 76-94% to dead in 2.4-2.7 s. Swaps, by taker:
paladin 27, druid 29, DK 17 (the pile moved in 2), warrior 8. The pile is one by the user's choice, so splitting it is
Q7, not a fix.

**Second, small: hunter Deterrence timing and readiness** (bug: r33 intends the hunter to hold the mark through the
heal). `YoggSaronHunterDeterrenceMark` gated on 10 yd, the mark's own swing reach (`IsWithinMeleeRange`: both combat
reaches + 4/3 + leeway), so the press raced the first swing; it now gates on `mark->GetMeleeRange(bot)` +
`ULDUAR_YOGG_SARON_BEACON_DETERRENCE_LEAD` (10 yd, ~0.8 s of the run), still after the victim switch. Pressed at the
switch at worst, it lasts past a heal that comes ≤5 s after the shot. `YoggSaronBeaconDraggerOrder` puts a hunter
whose Deterrence is cooling at the mark (`GetSpellCooldownDelay` past the order's taunt window) after the ready
hunters, bears still last: 9 of 27 shots went out cooling. Same at 10 and 25, normal and hard mode; only bot hunters
drag. No shared code. Reader: `cooling at` on `draggers killed before the heal`, tested.

**Next window must show:** `yogg.dragdef` `deterrence` before the mark's first swing (hits on a hunter dragger
between the shot and the press: 2 of 16 here); `cooling at` under 9 of the shots where another hunter was ready;
hunters killed before the heal at most 2. Q7 open: phase 3 still ends on the pile.

**Seen, not picked.** Healer mana by +180 s and B's slow Yogg (State, differences 2-3). uld3 wiped in phase 2 again.

## Round 35 (2026-11-26, window 56 on build 6d49b57ea: round 34, 60 raids, no freeze)

**Data.** Report `window56-yogg-saron.md` (30 pulls, all valid). On all 30 traces: `--phase3`, `--burn`, `--phases`;
a scratch read of each pull's first tank death. The reader's `--phase3` now prints `pile split` (each tank's
median distance to its pile spot, mean Guardians on each to the first tank death, first takes by the lighter tank,
tied, heavier) and `struck before the press` on `draggers killed before the heal`, both tested.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 7.15%, 33 (5 / 3, +195); uld4 kill 2 (0 / 2, none); uld7 wipe 6.35%, 31 (4 / 3, +201); uld10 kill 5
  (3 / 2, none); uld13 kill 3 (1 / 2, none); uld16 wipe 5.45%, 30 (4 / 1, +216); uld19 wipe 6.32%, 31 (4 / 0, +206);
  uld22 wipe 25.88%, 29 (4 / 4, +74, phase 2 439 s); uld25 wipe 6.50%, 31 (4 / 7, +212); uld28 wipe 11.96%, 30
  (1 / 3, +164).
- B: uld2 wipe 11.39%, 29 (2 / 3, +157); uld5 wipe 16.74%, 28 (1 / 3, +143); uld8 wipe 14.44%, 29 (2 / 3, +157);
  uld11 wipe 26.92%, 29 (6 / 7, +59, phase 2 436 s); uld14 wipe 10.02%, 28 (1 / 2, +171); uld17 wipe 21.68%, 29
  (3 / 0, +73); uld20 kill 3 (0 / 0, +155); uld23 wipe 25.89%, 29 (8 / 4, +63); uld26 wipe 25.85%, 29 (5 / 3, +62,
  phase 2 434 s); uld29 wipe 12.38%, 28 (2 / 3, +163).
- C: uld3 wipe 3.80%, 30 (2 / 3, +212); uld6 kill 1 (0 / 1, none); uld9 wipe 25.51%, 30 (8 / 2, +61); uld12 wipe
  3.14%, 30 (2 / 3, +205); uld15 wipe 10.50%, 30 (0 / 3, +166); uld18 wipe 13.18%, 30 (3 / 4, +183); uld21 wipe
  14.69%, 30 (5 / 8, +154); uld24 wipe 12.33%, 26 (0 / 10, +189); uld27 wipe 26.06%, 30 (5 / 5, +79, phase 2 438 s);
  uld30 wipe 3.88%, 30 (2 / 5, +208).

By mechanic: Guardian melee 635, Shadow Nova 45, Death Ray 15, Lunatic Gaze 15, Drain Life 11, Grim Reprisal 8.

**Verdict on r34 (Deterrence at the mark's reach + 10 yd, cooling hunters drag later): working, kept.** Hunters
killed before the heal 2 of 29 shots (A 0 of 6, B 1 of 13, C 1 of 10) against window 55d's 4 of 27; Deterrence
pressed on 23 of 29 (16 of 27); no pressed shot struck before its press, 0 of 23 (2 of 16); shots made with
Deterrence cooling 7 of 29 (9 of 27). The two deaths (uld5, uld15) come from pulls with one cooling shot each; the
five shots struck before any press all went unpressed. Draggers of other classes killed before the heal rose to 26
of 259 (window 55d 14 of 292), outside r34's scope (Seen, not picked).

**Stop rules.** Not polished: clean A 3, B 1, C 1 of 10. Not stuck: r33 and r34 picked the hunter drag, r35 the
pile on the user's answer.

**Picked: the phase 3 collapse, built as the user's answer to Q7 (yes, 2026-11-26).** On one pile in window 56 the
heavier tank held a median mean of 3.3 Guardians to the first tank death against the other's 1.4, and of 442 first
takes by a tank 151 went to the tank holding fewer, 81 tied, 210 to the one holding more (`pile split`).

**The change** (Yogg-Saron files only, no shared code):

- `ULDUAR_YOGG_SARON_PHASE_3_PILE_SPOTS` (`YoggSaronCommon.cpp`): north (1998.17, −15.41, 325.11) and south
  (1998.10, −30.39, 324.97), each 7.5 yd from the melee spot (1998.54, −22.90) on the line to a portal spot the code
  already uses, 9 (1998.07, −13.36) and 8 (1997.69, −37.46); 14.98 yd apart, 20.6 and 18.5 yd from Yogg's middle,
  in his melee reach; z interpolated. Nearest lanes: north pile 13.2 yd from the north stage and 28.0 yd from the
  north-east drag spot (melee spot: 20, 33.7), south pile 12.5 yd from the south stage. **Not navprobed: the
  orchestrator must navprobe both before the window.**
- `YoggSaronPileSpot` (`YoggSaronTanks.cpp`): a tank's place among the group's tanks in group order (dead ones
  counted), mod 2; `yogg.pilespot`. `YoggSaronPhaseThreeSpot`, the 30 yd positioning leash, the control's 5 yd leash
  and its near-the-spot set use it.
- `YoggSaronLighterPile`: in the loose loop (not chain, swap-defer or shed taunts), a tank skips a loose Guardian
  while another tank holds fewer (a tie to the lower guid) and is at 50%+, on the platform, not dragging, returning
  or shedding, not stunned, charmed or silenced, with its taunt (`YoggSaronTauntSpellId`, now shared from
  `YoggSaronBeacon.cpp`) or Righteous Defense off cooldown; the deferral ends once the Guardian is within 15 yd of
  its victim (`…_PILE_SHARE_LAST_YD`): a human holding fewer has the job, and if no taunt comes the other tank
  still has ~1.4 s of the Guardian's run to take it.
- `YoggSaronPileHolds`: the hold target, the current-target check and the trigger's near-the-spot set skip
  Guardians on another tank; a tank whose target sits on the other tank and that holds none attacks Yogg in place
  (`yogg.tankhold` `yogg`), and the trigger fires on that target so the tank never walks into the other pile.

Same at 10 and 25, normal and hard mode; a human tank takes its slot in group order. Doc: `yogg-saron.md` "The
tanks in phase 3".

**Review fixes.** A tank dragger's `return` walked to the melee spot while its leash walked it to its pile, each
tick undoing the other (tanks returned 22 marks in window 56): `ReturnHealed` now walks to
`YoggSaronPhaseThreeSpot` (`YoggSaronActions.cpp`). `YoggSaronLighterPile` waited on a tank staged for a drag,
which holds none and never taunts while its stage node outranks the control (8 of 107 stage picks held a tank):
it now skips one (`YoggSaronTanks.cpp`).

**Next window must show:** `pile split` spots each tank within ~3 yd of its own (north and south); the means to the
first tank death closer than 3.3 / 1.4; first takes by the lighter tank over 60% (151 of 442); the first tank death
later (B median +149, C +183); fewer Guardian melee deaths than 21.2 a pull. Guards: fresh Guardians on a raider
before a tank held them no more than 278 of 452, raiders killed by a fresh Guardian no more than 25, and
`yogg.tankhold` `yogg` rare. If tanks stand off their spots or fall at the spot, check the navprobe first.

**Seen, not picked.** Non-hunter draggers killed before the heal 26 of 259 (window 55d 14 of 292). The collapses by
+80 s after a 434-439 s phase 2 (uld11, 22, 26, 27). Healer mana by +180 s and B's slow Yogg (State, differences
2-3).

## Round 36 (2026-11-26, window 57 on build 42db19dba: round 35, no freeze)

**Data.** Reports `window57-yogg-saron.md` (30 pulls, all valid) and `window56-yogg-saron.md`. On all 60 traces:
`--phase3`; on window 57's 28 phase 3s `--burn`, the new `pile split`, scratch reads of each first tank death (piles
in its last 20 s, Guardians at 70%+ on the dead tank by origin, each first take's taker and the other tank's taunt,
health and drag state); `--phases` and `--brain` on uld26 and uld27.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 kill 7 (0 / 2, +194); uld4 wipe 7.33%, 29 (1 / 0, +183); uld7 kill 8 (1 / 0, +202); uld10 wipe 6.16%, 31
  (4 / 1, +201); uld13 wipe 2.18%, 30 (0 / 3, +197); uld16 wipe 6.06%, 32 (0 / 1, +174); uld19 wipe 7.13%, 33 (4 / 3,
  +164); uld22 wipe 2.70%, 32 (5 / 6, +200); uld25 kill 4 (1 / 3, none); uld28 wipe 4.32%, 31 (2 / 2, +205).
- B: uld2 wipe 19.12%, 27 (2 / 0, +62); uld5 wipe 16.23%, 29 (3 / 4, +148); uld8 wipe 15.27%, 28 (0 / 1, +153);
  uld11 wipe 3.81%, 29 (1 / 1, +165); uld14 wipe 5.18%, 31 (1 / 3, +193); uld17 wipe 2.54%, 31 (1 / 0, +181); uld20
  kill 21 (1 / 1, +208); uld23 wipe 5.48%, 31 (3 / 0, +207); uld26 phase 2 wipe after 444 s, 29; uld29 wipe 19.37%,
  31 (2 / 0, +38).
- C: uld3 wipe 5.60%, 30 (1 / 3, +201); uld6 wipe 4.20%, 30 (2 / 2, +187); uld9 kill 2 (1 / 0, +201); uld12 wipe
  5.18%, 31 (1 / 1, +184); uld15 kill 10 (2 / 1, +207); uld18 wipe 10.06%, 32 (2 / 2, +163); uld21 wipe 14.70%, 32
  (3 / 2, +128); uld24 wipe 15.82%, 30 (1 / 1, +78); uld27 phase 2 wipe after 546 s, 32; uld30 wipe 1.54%, 32 (0 / 0,
  +194).

By mechanic: Guardian melee 662, Shadow Nova 32, Death Ray 14, script kills 13 (brain room), Drain Life 10, Draining
Poison 10, Lunatic Gaze (skull) 9.

**Verdict on r35 (two piles): working in part, kept.** Against its checks: spots within ~3 yd, median 2.9 (28 of 56
within 3, 53 within 6; uld29's warrior 28.4 off, dead at +38). Means 3.3 / 2.1 (3.3 / 1.4). First takes by the
lighter tank 218 of 457, 48% (34%), short of 60%. First tank death: A median +197 (+201), B +165 (+149), C +187
(+183); collapses by +80 s 3 (7). Guardian melee deaths 22.1 a pull (21.2): not fewer. Guards held: fresh on a
raider 287 of 464 (278 of 452), raiders killed by a fresh Guardian 7 (25), `yogg.tankhold` `yogg` 48 in 28 pulls.
Kills 6 (5), clean 2 (5), but A's 7 wipes ended at 2.2-7.3% and 20 of 28 phase 3s crossed 12%.

**Stop rules.** Not polished: clean A 1, B 0, C 1. Not stuck: r35 and r36 pick the phase 3 collapse through the
split the user chose, each a different mechanism.

**Picked: the phase 3 collapse, why the split underperforms.** The split balances head count, but damage follows the
Guardians' Empowered stacks: in the 10 s before each first tank death the two tanks held 5.3 and 5.0 Guardians not
Weakened on average, the dead tank more in 13 of 27, while it held the heavier pile by weight in 21 of 27 (median
1.32×; uld18 88 vs 18, uld10 85 vs 51, uld20 87 vs 53). Every first tank death came 0.5-17 s after a beacon heal; of
the 84 Guardians at 70%+ on the dead tank 1 s before it died, 40 were fresh (taken within 25 s), 22 returned marks,
15 held, 5 healed in place, 2 swapped. The share sent them to the tank holding fewer: uld19's north tank, lighter by
count, took two returned marks at −10 and −6 s and died holding 98, 97, 90, 65 and 46% while the south held ten,
five of them under 15%. Weighed, the count rule's first takes
went 281 lighter, 35 tied, 141 heavier (457). Heavier takes on the count rule (105): the lighter tank's taunt cooling
73, dragging or off its spot 19, eligible 13 (Seen, not picked).

**The change** (Yogg-Saron files only, no shared code):

- `YoggSaronPile::Weight` (`YoggSaronPile.h`, native test): 10 + 18 per Empowered stack, clamped 0-9, in tenths of an
  unstacked swing (integers, so ties are exact).
- `YoggSaronPileWeight` (`YoggSaronTanks.cpp`): the sum over holdable Guardians on the tank, stacks from 65294
  (`SPELL_EMPOWERED`, `YoggSaronCommon.h`).
- `YoggSaronLighterPile` compares weights (tie to the lower guid). `YoggSaronTankSwapHolder` keeps the 3+ Guardian
  floor but takes the holder whose weight beats the taker's (and the heaviest of several) instead of its count.
- Reader: `pile split` now prints the first tank death, mean Guardians and mean weight on each tank to it, the weight
  in its last 10 s, and first takes by weight, then by count (`guardian_weight`, `pile_weight`, `lighter_split`,
  tested). Doc: `yogg-saron.md` "The tanks in phase 3".

Same at 10 and 25, normal and hard mode; a human tank's pile is weighed the same, its slot unchanged.

**Next window must show:** `first takes` by weight lighter over 70% (61%) and heavier under 100 (141); `weight in
its last 10 s` the dead tank heavier in fewer than 21 of 27, its ratio nearer 1 (median 1.32); the first tank death
later (A +197, B +165, C +187) and more of the wipes under 8% turned into kills; Guardian melee deaths under 22.1 a
pull. Guards: raiders killed by a fresh Guardian about 7, fresh on a raider about 62%, swaps not more frequent.

**Seen, not picked.** A heavier tank takes a loose Guardian mostly because the lighter one's taunt is cooling (73 of
105). Beacon heals reaching a pile at 9 of 27 first-death beacons. Phase 2 wipes after a 444-546 s phase 2 (uld26,
uld27). Healer mana by +180 s and B's slow Yogg (State, differences 2-3).

## Round 37 (2026-11-27, window 59 on build 9dcd80ed2: round 36, no freeze)

**Data.** Report `window59-yogg-saron.md` (30 pulls, all valid). On all 30 traces: `--phase3`, `--burn`; scratch reads
of every switch of a Guardian onto a tank before the first tank death (both piles' weight, the other tank's taunt
state, the Guardian's source and distance to its raider), every Guardian leaving a tank for a raider, the tanks'
taunts by aim, Guardian run speed, bear tanks' time out of bear form. An earlier lead of this round left uncommitted
edits (a taunt-cooldown wait, a reader line, the form hold): kept the form hold, rewrote the reader line, dropped
the wait.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 7.92%, 33 (5 / 4, +202); uld4 wipe 11.90%, 32 (3 / 6, +162); uld7 wipe 9.75%, 32 (0 / 5, +157); uld10
  kill 6 (0 / 2, +192); uld13 kill 3 (0 / 2, +172); uld16 kill 19 (3 / 1, +202); uld19 wipe 4.04%, 33 (4 / 3, +203);
  uld22 kill 4 (0 / 3, +188); uld25 wipe 7.63%, 33 (4 / 1, +198); uld28 wipe 5.56%, 33 (0 / 2, +173).
- B: uld2 wipe 3.32%, 31 (2 / 2, +212); uld5 wipe 4.72%, 31 (2 / 2, +180); uld8 wipe 7.12%, 31 (2 / 3, +182); uld11
  wipe 12.79%, 30 (0 / 2, +160); uld14 wipe 14.24%, 31 (1 / 7, +165); uld17 wipe 6.10%, 31 (4 / 0, +227); uld20 wipe
  15.41%, 31 (3 / 3, +153); uld23 wipe 1.70%, 31 (2 / 1, +205); uld26 wipe 10.88%, 31 (1 / 0, +124); uld29 kill 1
  (0 / 1, none).
- C: uld3 wipe 7.39%, 31 (2 / 1, +209); uld6 kill 2 (1 / 1, none); uld9 kill 9 (0 / 1, +206); uld12 wipe 18.74%, 32
  (5 / 2, +112); uld15 wipe 4.90%, 32 (2 / 3, +174); uld18 kill 3 (1 / 2, none); uld21 wipe 15.50%, 32 (5 / 3,
  +157); uld24 wipe 13.91%, 32 (2 / 4, +140); uld27 wipe 10.38%, 32 (4 / 4, +158); uld30 kill 24 (0 / 0, +153).

By mechanic: Guardian melee 656, Shadow Nova 32, Death Ray 15, Drain Life 10, Lunatic Gaze 7, Curse of Doom 3.

**Verdict on r36 (piles weighed by Empowered stacks): not working, kept.** Against its checks: first takes by the
lighter pile by weight 324 of 510, 64% (61%, wanted over 70%), heavier 139 (141, wanted under 100); the dead tank
heavier in its last 10 s in 20 of 27 (21), median ratio 1.57 (1.32); first tank death A +190 (+197), B +181 (+165),
C +166 (+187); Guardian melee 21.9 a pull (22.1). Kills 9 (6), clean 5 (2), 11 wipes under 8%. Guards:
fresh on a raider 324 of 515, 63% (62%); raiders killed by a fresh Guardian 17 (7; window 56 25, noisy, no trend
call). The weight is the right measure but rarely gets to decide (below).

**Stop rules.** Not polished: clean A 2, B 1, C 2. Not stuck: the user's Q7 answer has the split fixed rather than
dropped until there is evidence it cannot work; this round brings that evidence and asks (Q8) instead of a third
routing change.

**Picked: the phase 3 collapse, why the piles stay uneven.** The paladin (A, C) or warrior (B) held the heavier mean
weight in 30 of 30 pulls. Every switch onto a tank of a Guardian on no tank (778 off a raider, 168 untargeted, 12
off a pet) before the first tank death: by the lighter pile 517, tied 91, heavier 350. Of the heavier ones the
paladin or warrior made 292, and in 247 every taunt of the lighter tank was cooling (paladin kit Hand of
Reckoning + Righteous Defense, DK Dark Command, Growl, Taunt with Vigilance resets); the DK or bear made 58 (24
cooling). `YoggSaronLighterPile` (`YoggSaronTanks.cpp:271`) only
defers to a lighter tank whose taunt is ready, so the tank with the second taunt (Righteous Defense; for the warrior,
Vigilance resets: 271 taunts against the bear's 165 in B) absorbs the overflow. To the first tank death the DK or
bear taunted once per ~11 s against an 8 s cooldown, 34% / 28% / 33% (A / B / C) of those on the other tank's
Guardians (swap and chain taunts). Demand: of 326 Guardians leaving a tank for a raider, ~120 followed a beacon
dragger's Hand of Reckoning, Dark Command or Distracting Shot, ~115 ranged threat, 33 heal threat, ~50 melee procs.
Ties went to the lower guid 65 against 26; a lighter tank with its taunt ready still lost the take 72 times (35
inside the 15 yd ring).

The earlier lead's fix (defer while the lighter tank's cooldown ends before the Guardian reaches the 15 yd ring)
cannot act: Guardians run 11.9 yd/s (median of 23,432 moving samples), so at the measured distances it would have
moved 9 of the 214 cooling takes off a raider (21 even at 8 yd/s; 33 more had no target). Routing is at its supply
ceiling: a plan change, Q8.

**Picked second, independent and small, a bug: bear tanks leave bear form.** The druid class nodes shifted a bear
tank to caster form 127 times in 20 pulls (22-80 s a pull, 834 s of it in phases 1-2) for Rejuvenation 156,
Regrowth 60, Mark of the Wild 12, Thorns 9, Remove Curse on the party, losing armor, threat and Growl; in uld12,
uld5, uld30, uld29, uld18 and uld8 for 3.5-12.9 s early in phase 3, and uld29's caster-form bear took a 37k
Guardian swing at +13.5 s.

**The change** (Yogg-Saron files only, no shared code): `yogg-saron tank form hold` (`YoggSaronDefinition.cpp`):
`caster form` blocked for bot tanks while the encounter runs (both engines carry the raid strategy). Reader:
`loose_takes` (every switch onto a tank of a Guardian on no tank: taker, its weight, the lightest other tank and
its weight) and `heavier_takes` (per taker, heavier takes with the lighter tank's taunt kit cooling,
`PILE_SHARE_KITS`), printed as `--phase3` `every take`, tested; review added `--forms` (each bot tank's time out
of its tank form by phase, `caster form` shifts, the hold's vetoes), tested. Doc: `yogg-saron.md` "Threat" (tank
form) and "The tanks in phase 3" (taunt supply). Same at 10 and 25, normal and hard mode; a human tank is
untouched.

**Next window must show:** `--forms`: no bot bear tank out of bear form while alive in the encounter (127 windows,
22-80 s a pull, P2 664 of 888 s); `yogg-saron tank form hold` vetoes on bear tanks; the bear's Growl count to the
first tank death not lower (B 165, C 158 in 10 pulls). `every take` should read as here (heavier takes mostly the
paladin's or warrior's, lighter tank cooling) until Q8 is answered.

**Seen, not picked.** Raiders killed by a fresh Guardian 17 (7). Phase 3 deaths before the first tank death 71 (43).
Deaths before phase 3 58 (45). Healer mana by +180 s and B's and C's slow Yogg (State, differences 2-3).

## Round 38 (2026-11-28, no new window: window 59 on build 9dcd80ed2 is still the newest)

**Data.** No Yogg-Saron pull since r37: window 59 ran r36's build, and r37 (bear tanks held in tank form, merge
`b928c3a87`) has not run. The user answered Q8 (a) on 2026-11-28; this round builds it and nothing else. Read: the
new `--phase3` `ranged by pile` line on all 30 window 59 traces, for its baseline. Deaths by mechanic stay r37's
(Guardian melee 656, Shadow Nova 32, Death Ray 15; history, round 37).

**Verdict on r37 (bot tanks held in their tank form): pending**, not run yet.

**Stop rules.** Not polished: clean A 2, B 1, C 2 on window 59. Not stuck: the phase 3 collapse was picked in r35,
r36 and r37, but the user's Q7 answer keeps the split until there is evidence it cannot work, and this round builds
his Q8 answer to r37's evidence instead of a fourth routing change.

**Picked: Q8 (a) against open failure 1, the phase 3 collapse.** r37's root cause: the tank with a second taunt
takes what comes loose while the other's single 8 s taunt cools, so the paladin or warrior held the heavier mean
weight in 30 of 30 pulls. The ranged ignored the piles: `ResolveTarget` (`YoggSaronTargets.cpp`) took every focused
Guardian tier lowest health first (`better = unit->GetHealth() < target->GetHealth()`). Baseline on window 59,
ranged damage into Guardians to the first tank death by the pile each step's target sat on: heavier 65.9% pooled
(393M; per pull 50-82%, median 65.5%), lighter 32.5%, the rest tied or off a pile. Lowest-first already favours the
heavier pile because it holds more Guardians over the floor.

**The change** (Yogg-Saron files only, no shared code). `ResolveTarget`, phase 3 ranged without Thorim, Immortal
Guardian tier: the next pick goes to the Guardian whose tank's pile weighs most (`YoggSaronPileWeight`, cached per
tank for the call, 0 for a Guardian on no tank), lower health within a pile (`YoggSaronPile::HitsFirst`, native
test `HeavierPileIsHitFirst`). Unchanged: the hold outright, the 30% floor, the threat gate, the gaze exception and
the burn; with Thorim lowest-first stays, since Titanic Storm kills each one reaching Weakened. Probe `yogg.p3pile`
on each new pick: `heavier` where the order moved it off the lowest allowed Guardian, else `lowest`, with the
Guardian's guid counter. Reader: `--phase3` `ranged by pile` (`pile_side`, `ranged_pile_damage`, tested). Doc:
`yogg-saron.md` "Targeting is direct", "The tanks in phase 3", "Reading a trace". Same at 10 and 25, normal and hard
mode; a human ranged player picks his own target, a human tank's pile is weighed like a bot's.

**Next window must show**, beside r37's `--forms` checks:

- `ranged by pile`: the heavier share over window 59's 65.9% pooled, `yogg.p3pile` `heavier` picks in every pull
  with two tanks up.
- `pile split` `to it`: the paladin or warrior no longer the heavier mean weight in 30 of 30, median ratio under
  1.5×.
- First tank death later (medians A +190, B +181, C +166 s); Guardian melee deaths under 21.9 a pull.
- Guards: ranged damage into Guardians to the first tank death not lower (13.1M a pull on window 59), Yogg crossing
  12% no later (A 130-182 s), phase 3 deaths before the first tank death not over 71.

If the heavier share stays near 66%, the order rarely decides (the hold and the floor leave few picks): read how
often each ranged bot picks, from `yogg.p3pile`, before anything else.

## Round 39 (2026-11-28, window 61 on build 26ff1522a: rounds 37 and 38, no freeze)

**Data.** Report `window61-yogg-saron.md` (30 pulls, all valid). On all 30: `--forms`, `--phase3`, `--burn`, the
last two also on window 59's 30 as a same-reader baseline; `--tentacles --brain` on uld2, 11, 20, 26; `--crush` on
uld1, 3, 18, 29. Scratch (both windows): bear Growls and deaths to the first tank death, pile balance and the 12%
crossing against the outcome.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 3.96%, 32 (2 / 4, +195); uld4 wipe 9.91%, 32 (1 / 6, +173); uld7 kill 2 (0 / 0, +170); uld10 wipe
  8.26%, 32 (1 / 4, +168); uld13 wipe 6.88%, 32 (4 / 1, +176); uld16 wipe 4.56%, 31 (3 / 0, +208); uld19 wipe
  17.62%, 33 (5 / 4, +144); uld22 wipe 3.46%, 32 (0 / 2, +189); uld25 kill 2 (0 / 2, none); uld28 wipe 5.67%, 32
  (3 / 3, +182).
- B: uld2 wipe 8.31%, 30 (0 / 1, +200); uld5 wipe 12.26%, 30 (3 / 0, +188); uld8 wipe 22.58%, 31 (3 / 4, +108);
  uld11 wipe 27.87%, 30 (4 / 10, +65); uld14 wipe 3.86%, 31 (3 / 2, +201); uld17 wipe 8.67%, 31 (1 / 1, +132); uld20
  wipe 19.12%, 30 (1 / 1, +108); uld23 wipe 7.27%, 30 (0 / 2, +192); uld26 wipe 26.76%, 30 (6 / 3, +62); uld29 wipe
  7.18%, 31 (1 / 1, +160).
- C: uld3 wipe 9.51%, 32 (4 / 4, +200); uld6 wipe 7.10%, 32 (1 / 2, +158); uld9 kill 4 (1 / 3, none); uld12 wipe
  6.39%, 32 (0 / 2, +201); uld15 kill 20 (0 / 2, +198); uld18 wipe 11.39%, 32 (3 / 1, +147); uld21 kill 11 (3 / 2,
  +202); uld24 wipe 3.56%, 32 (0 / 3, +154); uld27 wipe 20.81%, 32 (5 / 0, +89); uld30 wipe 12.22%, 32 (4 / 4,
  +159).

By mechanic: Guardian melee 732, Shadow Nova 30, Death Ray 14, Drain Life 12, Lunatic Gaze 15, Crush 5.

**Verdict on r37 (bot tanks held in their tank form): fixed, kept.** `--forms`: every bot bear 0 s out of Dire Bear
Form in all 20 B and C pulls (window 59: 127 windows, 22-80 s a pull), 2-9 hold vetoes a pull; warriors and
paladins 0 s. Bear Growls to the first tank death B 129, C 154 (165, 158), one per ~11 s both times (B's first
tank deaths came earlier).

**Verdict on r38 (phase 3 ranged hit the heavier pile first, Q8 (a)): not working, kept as the user's answer.** The
order acts: `yogg.p3pile` `heavier` picks in all 27 pulls with the line (5-54 each); ranged damage into Guardians to
the first tank death on the heavier pile 72.5% pooled (65.9%, same reader), per pull 57-88%. The piles did not move:
the paladin or warrior heavier by mean weight in 29 of 30 (30), median ratio 1.50 (1.49); first tank death A +176
(+190), B +146 (+180), C +159 (+157); Guardian melee 24.4 a pull (21.9; one build, no regression call). Guards:
ranged into Guardians 11.5M a pull (13.1M), 12.8M over the 27 with any (the fifth-wave pulls had none); phase 3
deaths before the first tank death 74 (71); raiders killed by a fresh Guardian 20 (21); A crossed 12% at +133-172 s
(130-182), uld19 never.

**Why damage cannot even the piles.** The gap is head count: to the first tank death the heavier pile held 3.4
Guardians against 1.8 (window 59 3.5 / 2.0), at 8.65 weight each against 9.96 (7.96 / 9.45): already lower, still
over the floor as spawns and returned marks outrun the ranged, and even at the floor (6.4) 3.4 weigh 21.8 against
the lighter pile's mean 18.2. Without Thorim none dies, so only taunts move the count (r37: at their supply).

**Stop rules.** Not polished: clean A 2, B 0, C 1. The phase 3 collapse was picked r35-r38 and stays; Q7 waives the
stuck rule for the split until there is evidence it cannot work. This round brings that evidence and asks Q9.

**Picked: open failure 1, what decides the phase 3 collapse.** Not evenness: kills had less even piles (median
weight ratio 1.80 against 1.38 for wipes; window 59 1.56 / 1.47), and the ratio does not track the first tank death
(rank correlation +0.20; window 59 −0.04). The clock does: all 14 kills of windows 59 and 61 crossed 12% by +150.3 s;
none of the 36 crossing later or never killed; the 10 wipes that crossed in time lost the first tank at +132-195 s.
Yogg's pace goes with melee damage (phase 3 median 95k/s, 83-117, in the 13 pulls crossing by +140 s; 69k/s, 12-90,
in the 27 after +165 s or never; over the whole phase, so a collapse lowers it too). B crosses in time least (4 of 20;
A 9, C 11). B's worst: uld11, 26 and 20 needed a fifth portal wave (window 59 none), the platform's tentacle stock
climbing from 4.2 / 2.6 / 2.0M at wave 1 to 10.6 / 9.1 / 7.4M at wave 5, and opened phase 3 with 11, 8 and 5
tentacles; the ranged spent phase 3 91, 94 and 87% on tentacles, the first tank died at +65, +62 and +108 s.

A plan question: Q7 asks for this evidence before the split's goal changes.

**Q9. The two piles cannot be evened, and evening them does not win: what should phase 3 work target?** Taunts
(r37) and ranged damage (r38) both failed, because the paladin or warrior's second taunt keeps putting more
Guardians on its pile and none can die without Thorim. Kills came with less even piles, while every kill of the last
60 pulls had Yogg under 12% by +150 s into phase 3 and no later pull killed. The choice sets what the next rounds
change.

- (a) Close the pile work: keep both piles, the weight routing and r38's order as they are, and point the next
  rounds at Yogg's pace to 12%: bugs first (melee lost before phase 3, B's phase 2 tentacle build-up, Death Rays on
  phase 2 spacing walks, the brain team's 13-21 s return), a question when one needs a new tactic.
- (b) Keep evening by taunts: the lighter tank spends a ready taunt with nothing loose on the other pile's heaviest
  Guardian, and a blood DK adds Death Grip (A only). Neither gives B's or C's bear a second taunt.
- (c) Back to one pile (Q7's fallback): one pile had kills 10, 9, 5 and clean 6, 4, 5 (windows 55, 55d, 56), two
  piles 6, 9, 5 and 2, 5, 3 (57, 59, 61), no clear difference.

Recommended: (a), since it works on the one condition every kill met.

**Seen, not picked.** Death Ray 14: of 8 hits listed in uld1, 3, 18, 29, 7 came on a bot walking `yogg-saron phase 2
spacing action`, 4 of them deaths, the eighth a grabbed bot. B's priest at 2-36% mana at phase 3 in 5 of 10. The
brain team reaches the station a median 13-21 s into phase 3.

**Next window.** No change: a window on this build adds samples to the r38 verdict and the 12% gate; the next round
starts from Q9's answer.

## Round 40 (2026-11-28, no new window: window 61 on build 26ff1522a is still the newest)

**Data.** Report `window61-yogg-saron.md` (30 pulls, all valid). On all 30: `--novas`, `--crush` (with this round's
Death Ray causes); `--phase3` and `--brain` on uld7 and uld19. Scratch over all 30: the melee alive at phase 3
against the 12% crossing, who was dead at phase 3 and why, each nova death's own button, each Death Ray hit's walk
in, the walk guard replayed on every phase 2 walk, the brain team melee's return split.

Deaths per pull as in round 39 (history). By mechanic: Guardian melee 732, Shadow Nova 30, Death Ray 14, Lunatic
Gaze 15 (64164 10, the skulls' 64168 5), Drain Life 12, Crush 5.

**Verdict on round 39.** No change was made; r38's verdict stands on the same build.

**Stop rules.** Not polished: clean A 2, B 0, C 1. Nothing picked three times: the pile work is closed (Q9 (a)).

**Melee at phase 3 decide the pace.** Full melee: 20 pulls, 12 crossed 12% by +150 s, all 5 kills among them. One
melee short: 6 pulls (crossings 152.7, 157.3, 168.3 s, three never). Two or more: uld5, 11, 19, 26, never. The 17
melee dead at phase 3 (B 11): Shadow Nova 7 (uld5 2, 11 2, 26 2, 30), the brain room 6 (skull gaze after Grim
Reprisal 5: uld11, 14, 16, 19 2; Grim Reprisal uld20), Death Ray uld18, Crush uld27, Squeeze and Draining Poison
uld26.

**Nova deaths are supply, not timing.** Of 30, the victim's own button was cooling in 18 (used 7-88 s before), cast
under 1 s before in 3, ready and unused in 4 (shamans 3, a rogue), never cast all pull in 5 (dps warriors 2, which
have no row, a ret paladin, a rogue, a ranged). The 10% gate gave 0.3-0.8 s on most lethal ones. No bug to fix
here this round.

**Picked: Death Rays on phase 2 walks (Q9 (a) item 3), the top killer that is a plain bug.** 38 bursts, 12
deaths. Causes (this round's `--crush`): walked in by the portal walk 18 (3 died), the body detour 5 (1), reach
spell 4 (2), reach melee 1; grabbed by a Constrictor 5 (4); channelling 1 (1); dodge too late 2 (1); casting 1;
standing 1.

- **Walking in.** uld19 Uldnax, 3:16-3:21: the dodge took it off at 3:18.7, then `move to enter portal` re-walked
  to its spot (1998.1, −37.2) with ray12 0.5 yd from it; 19,400 at 3:21.3, dead. uld8 Uldcap 7:51.1: `reach
  spell`, a ray 13.6 yd off, walked it to an end two rays converged on; both hit at 7:53.58, dead. No walk tests a
  ray (`YoggSaronMoveToEnterPortalAction::Execute`, `YoggSaronBodyDetourAction::Execute`, the generic reach), and
  the dodge fires only inside 9 yd (`YoggSaronPhase2SpacingTrigger`).
- **Channels.** uld18 Uldmap channelled Mind Sear 3:39.7-3:42.3 while the dodge issued a walk every 0.25 s from
  3:40.45; `YoggSaronCutCastsInDeathRays` read only `CURRENT_GENERIC_SPELL` while preparing.

**Fix.**

- `YoggSaronWalkMeetsDeathRay` (`YoggSaronCommon.cpp`): a straight walk passing a live ray closer than 9 yd, or than
  the bot stands now if less, meets it. The portal walk and the body detour hold the tick standing while theirs
  does, stopping an in-flight walk that meets one (`YoggSaronHoldWalkForDeathRay`); the movement guard zeroes reach
  melee, reach spell and heal reach whose walk to range does. Notes `yogg.rayportal`, `yogg.raydetour`,
  `yogg.raymelee`, `yogg.rayspell`, `yogg.rayheal` (`held` / `clear`).
- The cast cut also cuts a channel with over 0.5 s left.
- Replayed on window 61, the guard refuses 28 of the 31 walks that took a bot in, and 26% of the portal walk's
  issued moves, 19% of the detour's, 2% of reach's (hold spells a median 0.8 s for the portal walk).

**Second, small: the brain team's first step.** Melee surface at +3.2 s and first move 0.8 s later: uld7 Uldbax's
station walk read `wait` (432 → 106 ms left) on the exit walk's forced booking from below. The tick now drops a
running booking on the other level in phases 2 and 3 (`YoggSaronDropWalkBookedOnOtherLevel`, `yogg.levelwalk`).

**Shared code touched.** None: Yogg files and the reader only.

**Next window.** `--crush`'s `by cause`: walked in by portal walk, detour and reach from 28 of 38 hits to a few;
channelling 0; Death Ray deaths from 14 toward the grabbed 4; `walks held for a ray` nonzero. Brain team melee's
first step after surfacing under 0.3 s, `yogg.levelwalk` in phase 3's first 30 s. Guards: portal entries late
after the open (`--portals`) not up, the brain team's door-to-Brain time not up, melee alive at phase 3 not down.

## Round 41 (2026-11-28, window 63 on build e976e0bd8: round 40 and the shared gate change, no freeze)

**Data.** Reports `window63-yogg-saron.md` (30 pulls, all valid) and `window61-yogg-saron.md`. On all 30 of window
63: `--burn`, `--phase3`, `--crush`, `--phases`; `--brain` on uld18; postmortem on the four skull gaze deaths
(uld4, 18, 27, 30). Scratch over windows 63 and 61: the crossing, melee dead at phase 3 and first tank death per
pull; melee damage by gaze and beacon heal; pet targets in phase 3; leftover positions and health; pet-seconds on
lane-healed leftovers after the first mark.

Deaths by mechanic: Guardian melee 754, Shadow Nova 30, Lunatic Gaze 64164 8, Drain Life 5, the skulls' 64168 4,
Death Ray 3, Squeeze 2, Hand of Sacrifice 2, Crush 2. Per pull: report table.

**Verdict on round 40: fixed.** Death Ray deaths 14 → 3 (uld5 B, uld6 C, uld9 C), hits 38 → 23; walked in by the
portal walk 18 → 2 (1 died), the detour 5 → 0, reach 5 → 0; the rest grabbed 7 (3 died), Brain Link walk 3,
Malady walk 2, late dodge 1. Walks held for a ray: portal 313, detour 243, reach 771. `yogg.levelwalk` drops ~10
walks a pull. Melee dead at phase 3 17 → 10.

**Shared change `e976e0bd8`.** It closes Yogg's definition gate until `IN_PROGRESS`. Every Yogg phase read already
sat behind `BossStateGateLive`: the gate opened at the pull in all 30, 13-16 phase 1 Guardians with none before it,
30 nova deaths as in window 61. No effect seen.

**Stop rules.** Not polished: clean A 1, B 0, C 2. Not stuck: Death Rays closed, this pick is new.

**Picked: proper pets spending phase 3 on a leftover a lane heal resets** (Q9 (a): B's tentacle build-up costs
the pace through them). uld11 (B): a Corruptor at (1984.8, 14.2), 1.5 yd from the north lane, 47 yd from the
ranged spot; pets alone took it 97% → 54% by 9:08 (~6.4k/s, ~0.9% a second), the 9:13 heal put it back to 100%,
10:08 again, 99.4% at the end; all 7 proper pets on it ~170 s each (hunter, warlock pets, ghoul, Water
Elemental). Same in uld2, 10, 13, 20, 22 (south or north lane, 6.5-13.4 yd) and uld27; window 61 in 9 pulls.
Pet-seconds on such leftovers after the first mark: 5140 (window 63), 6000 (window 61), ~14% of all pet time to
12%, 40-80% of it in those pulls. Full-melee pulls with one crossed 12% at a median ~160 s, without ~146 s.

Root cause: without Thorim `YoggSaronPhase3PetLeftover` ranks a leftover the heal reaches first
(`YoggSaronPhase3.cpp`, `rank`), the ranged join it only where their station reaches
(`YoggSaronTargets.cpp`, `IsAllowedTarget`'s tentacle branch), and PetAI never leaves a live victim, so the pets
stay on it until it dies, which it never does. A bug: the strategy means pets to kill it.

**Fix.** `YoggSaronPetLeftoverSpent`: without Thorim, a Corruptor or Constrictor holding nobody, a heal reaches,
the ranged spot's station doesn't, over 40% (`ULDUAR_YOGG_SARON_PET_LEFTOVER_SPENT_PCT`). The leftover pick skips
it; a proper pet on one goes to its owner's target, else stops and follows (`yogg.petguard` `spent`); the
Crusher pull-off no longer keeps it as `elsewhere`. Lane leftovers killed before the first heal stay pet targets
(window 63 uld15 31% at +22 s, uld10 38% at +30 s, uld3 18%); a heal lifting one over 40% sends the pets off.
Reader: `--phase3` leftovers print `pet-s on it` before the first mark and from it, and `yogg.petguard` spent rows.
Review: the heal counts only from staged lanes (`YoggSaronStagedBeaconHealReaches`: 10-man stages its one drag
north, so a south leftover there is never reset and stays a pet target), and `YoggSaronPetFallbackTarget` skips
a spent leftover, which it re-picked for a pet already on one while the owner shot a Crusher.

**Next window.** On lane Corruptors over 40%, `pet-s on it ... from it` near 0 and `spent` rows in those pulls;
their crossings toward the full-melee median. Guards: lane leftovers under 40% still die before the first heal;
beacon drag claims and draggers' pets hit by Guardians (`--phase3` `on their pets at the mark`) not up.

**Q10.** Freed pets now go to their owner's target: a Guardian over 30% for hunters and warlocks, Yogg for a
ghoul. Proper pets do ~6k/s together, about a tenth of what Yogg takes before 12%, and the user aims at Yogg's
pace; on Guardians it lowers their power instead, which the ranged already spend 65-80% of their damage on.
Should proper pets with no killable leftover attack Yogg? (a) Yogg (recommended: a direct ~10% on the pace that
decides 12% by +150 s), (b) the owner's target, as now.

## Round 42 (2026-11-28, no new window: window 63 on build e976e0bd8 is still the newest)

**Data.** Report `window63-yogg-saron.md` (30 pulls, all valid, r40 code); r41 merged since, never pulled.
Scratch over all 30: proper pets' phase 3 targets up to Yogg's 12% (now `--phase3` `proper pets to 12%`),
the leftover Crushers' distance from Yogg's back point at phase 3. Deaths by mechanic as round 41.

**Verdict on round 41: unread** (no pulls on it).

**Stop rules.** Not polished: clean A 1, B 0, C 2. Not stuck: this round builds the user's Q10 answer.

**Picked: Q10 (a), proper pets with no killable leftover attack Yogg.** Window 63's proper pets (trace pet
guids, tag 2) to 12%: Corruptor 52.4%, Yogg 27.1%, Guardian 17.5%, none 3.0% of pet-seconds. Yogg share per
pull 0% (uld2, 11, 13, 20, 22, 27: all on a lane Corruptor) to 92% (uld21); Guardians up to 58% (uld9), 38-39%
in uld6, 12, 18. PetAI keeps a live victim and no Guardian dies without Thorim, so a pet stays on whatever it
latched onto; r41 alone would hand the spent pets to their owner's Guardian.

**Fix.** `YoggSaronPhase3PetYogg` (`YoggSaronPhase3.cpp`): a proper pet, its owner off the brain level, phase 3,
no Thorim, Yogg alive, valid and without Shadow Barrier, and no swinging Crusher within 25 yd of Yogg's back
point (orientation + π at both combat reaches, where `PetAI::StartChase`'s π ± 45° angle sends a melee pet) or,
for a pet already in his melee range, of the pet. The pet guard (`YoggSaronActions.cpp`) unhushed: leftover
first, then Yogg, then the r41 spent handling; hushed by a Crusher: `elsewhere` is the leftover, then Yogg,
then the old chain. Its trigger also fires while such a pet's victim is not Yogg. `yogg.petguard` `yogg` ranks
after `leftover`, before `held`. With Thorim nothing changes: Guardians can die there and Q10 asked about the
fight without him. Window 63's leftover Crushers stood 23-68 yd from the back point, 2 of 26 within 25 yd
(uld14, uld19), both dead by +19 s. Reader: `--phase3` `proper pets to 12%` (pet-seconds by target and
`yogg.petguard` counts), tests `pet_target_kind`, `pet_seconds`.

**Next window.** `proper pets to 12%`: Yogg from 27% toward 90%+, Guardians near 0, Corruptor only on lane
leftovers under 40% before the first heal (r41); `yogg.petguard` `yogg` rows in every pull with a proper pet;
12% crossed earlier than window 63's full-melee median (~146 s without a lane leftover, ~160 s with). Guards:
Crush cones aimed at pets (`--crush`) not up, beacon draggers' pets hit (`--phase3` `on their pets at the
mark`) not up, lane leftovers under 40% still killed before the first heal.

**Review fix.** `AttackStart` with `IsCommandAttack` set never moves a non-passive pet off a live victim to a
unit its owner hasn't selected (`PetAI::CanAttack`), so the Yogg send failed for every pet on a Guardian or
Corruptor under a ranged owner, and so did the older leftover send (window 63: 62 pet-s on the owner's
Guardian while its `yogg.petguard` read `leftover` and a Corruptor lived). Both sends
now go through `CommandPetAttack`, which stops the pet first; `leftover` and `yogg` note only a pet that
took the target.

## Round 43 (2026-11-28, window 64 on build 75bd5a0f4: round 42 on core 36aa5ea3b, DC keeper key 815, no freeze)

**Data.** Report `window64-yogg-saron.md` (29 pulls in its table; uld1 is `603_13_yogg-saron_1795877569`, a phase
1 wipe, also counted). All 30 traces read with `--phase3`, `--burn`, `--tentacles`, `--novas`, `--fervor`;
`--brain` on uld3, 14, 17, 19, 24. Scratch over all 30: the roster dead at phase 3 with each death's rewind,
phase 1 nova deaths by kind, Hand of Sacrifice casts by caster role with the transfer and the caster's death
(now `--novas`), Curse of Doom applications, Yogg's health at fixed phase 3 offsets.

**Deaths.** Guardian melee 622 (the wipes), phase 1 Shadow Nova 41 in 19 pulls, Lunatic Gaze 7, Drain Life 5, Curse
of Doom 3, Hand of Sacrifice 3, Roar 2, skull gaze 2, Sara's Blessing 2, Squeeze 2, Death Ray 1, Brain Link 1. Per
pull: the report.

**Verdicts.** r42 fixed: proper pets to 12% on Guardians 17.5% → 0-2%; on Yogg 89-99% in 9 pulls, 16-86%
elsewhere, the rest on a Corruptor no lane resets (uld2 83%, uld27 68%, uld9 67%, uld18 64%, uld4 61%, uld30
52%). r41 fixed: Corruptors in a lane at 98-100% all phase drew 0-1% (uld7, 11, 16). 12% in time 15 of 29 (window
63: 12 of 30), kills 9 (5).

**Stop rules.** Not polished: kills A 3, B 3, C 3. Not stuck: rounds 40-42 picked Death Rays and the pets;
melee lost before phase 3 is a first pick.

**Picked: melee lost before phase 3** (13 in 10 pulls; 0 of those 10 killed, 1 crossed in time). Of the 13, phase 1
novas took 7, 5 of them retribution paladins (2 of ~9 melee per roster). Five of the nine retribution paladin
deaths in phase 1 (uld1's wipe aside) took their own Hand of Sacrifice's transfer: uld2 Uldyan 1:39.9 (nova
22.3k + 8.3k transfer, cast 0.7 s before on Uldyaw, who took 27.7k and lived), uld5 Uldvan 2:14.5 (12.6k moved
over two novas, stayed dead), uld7 Uldban 1:10.2 (the transfer was the killing blow), uld3 Uldzaw, uld25 Uldtan.
Over the window retribution paladins cast it 40 times in phase 1 and 6 died inside the hand (uld17 Uldlan too, a
Fervor holder, nothing moved); protection 15 and holy 15 casts, no caster lost.

**Root cause.** `YoggSaronNovaExternalTrigger` (`YoggSaronTriggers.cpp:932`) lets any paladin cast the nova
external, and `PickExternal` (`YoggSaronActions.cpp:1974`) never weighed the caster's own hit. A retribution
paladin stands in the same stack and eats the same nova: 25.7-28.6k planned against its 30.8k bar, plus 30% of the
victim's 25.7-28.6k. A holy paladin at the 21.5 yd station takes only the transfer.

**Fix.** `YoggSaronSacrificeAffordable` (`YoggSaronNova.cpp:406`): Hand of Sacrifice only while the caster's health
beats its own planned nova (`YoggSaronNovaDamageFrom` over the Guardians under 10% in the room, Fervor doubled,
two at most) plus `ULDUAR_YOGG_SARON_SACRIFICE_TRANSFER_PCT` (30) of the victim's; held, it notes `yogg.sachold`
with the victim and the claim stays free for another healer. No Guardian under 10% (phase 3's beacon external)
plans 0 and nothing changes. Same at 10 and 25, normal and hard mode, with or without a player. Reader: `--novas`
`Hand of Sacrifice in phase 1` (casts by caster role, transfer, casters dead inside their hand) and the
`yogg.sachold` count; test `sacrifice_outcomes`.

**Next window.** `--novas`: Hand of Sacrifice by `melee` casters near 0, `yogg.sachold` rows on the retribution
paladins, casters dead inside their hand 0; retribution paladins dead at phase 3 down from 5; holy and protection
casts no fewer than 15 / 15 unless held. Guard: phase 1 nova deaths other than the enhancement shaman's not up
from 24.

**Q11. Pets and a full Corruptor in phase 3.** r42 moved the pets off Guardians, but a Corruptor that spawns
7:40-8:00 and opens phase 3 at 90-100% off the lanes is a killable leftover, so the pets put 40-83% of their time
to 12% on it in 7 pulls: about six pets at ~1k/s each take 90-155 s to kill its 807k, nearly the whole run to 12%
(uld2: 154 s, 985 pet-s). Should phase 3 pets skip a Corruptor over 50% and hit Yogg? (a) Yes (recommended): about
6k/s more on Yogg, a tenth of his pace in those pulls (uld2 188 → ~171 s, uld27 156 → ~147, uld4 149 → ~142); its
curses are dispelled (990 applications, 9 landed all window) and uld7 and uld16 killed with one at 100% all phase.
(b) Keep killing it, as now.

## Round 44 (2026-11-28, window 65 on build 3309198bf: round 43, no freeze)

**Data.** Report `window65-yogg-saron.md` (30 valid pulls). All 30 traces read with `--phases`, `--novas`,
`--tentacles`, `--phase3`, `--burn`, `--brain`, window 64's 30 the same way for the verdict; postmortems on uld5, 11,
19, 22, 26, 30. Scratch over windows 63-65 (90 traces): deaths before phase 3 and in phase 3 before the first tank
death by role, class and killer age; each drag's mark health at the taunt, the dragger's Divine Protection,
Icebound Fortitude or Deterrence by cast history and Avenging Wrath's marker; phase 3 Hand of Sacrifice by caster
state.

**Deaths.** Guardian melee 727 (the wipes), phase 1 Shadow Nova 41 in 17 pulls, skull gaze 9, Death Ray 8, Curse of
Doom 7, Grim Reprisal 6, Lunatic Gaze 5, Crush 3, script kill 3, Drain Life 3, Hand of Sacrifice 2. Per pull: the
report. Phase 3 before the first tank death: 67, fresh Guardians 33, drags 24, other 10.

**Verdict on r43: fixed, A, B and C alike.** Phase 1 Hand of Sacrifice by melee casters 40 → 5, casters dead inside
their hand 6 → 1 (uld17 Uldlaw); `yogg.sachold` in all 30 pulls on 1-3 bots; holy 17 and protection 15 casts (15 /
15); retribution paladins dead to novas 6 → 4; nova deaths besides the enhancement shaman 24 → 26 (guard held). The
kill drop (9 → 5) is not r43's: it reads only Guardians of Yogg-Saron (33136), none in phase 3; crossings by
+150.3 s 14 (15); the losses came after crossing, 9 of 14 (6 of 15). Beacon draggers killed before the heal 25 of
298 taunts (window 64: 13 of 318); paladin and DK drag deaths by one scratch, windows 63-65: 19, 10, 25, so window
64 was the low one.

**Stop rules.** Not polished: kills A 3, B 0, C 2. Not stuck: rounds 41-43 picked pets and phase 1 Hand of
Sacrifice; drags are a first pick.

**Picked: beacon draggers killed before the heal** (24 deaths, paladins 13, DKs 10). The mark's health at the
taunt decides: paladin and DK draggers died in 16 of 52 drags at 70%+, 13 of 99 at 40-70%, 3 of 364 under 40%
(windows 64-65). A death sends the mark back to the pile: uld30 (C), the window's earliest crossing (+126.4 s),
Ulefao (paladin) took a 63% mark at 8:34.4 ten seconds after his Avenging Wrath, had no Divine Protection and died
8:43.1; on the third beacon (9:21.5, 66%) one 29.9k swing killed him from 95% at 9:25.2 under Divine Protection, the
9:31.7 heal reached 11 pile Guardians, both tanks dead +8.8 / +12.7 s, wipe at 6.29%.

**Root cause.** Three gaps, one failure. `YoggSaronBeaconDragGuardian` (`YoggSaronBeacon.cpp:317-321` before this
round) handed the marks to the order by GUID, so mark power and the dragger's button never met: uld25 10:27.8
Uldtan (paladin, DP cooling) on 71% died +2.0 s while a DK with Icebound Fortitude ready took a mark at 0%; uld26
9:58.8 Uleban (DP cooling) on 73% died +8.9 s beside DKs with IBF on 35% and 61%; uld5 11:19.4 Uldvan on 64% died
+5.1 s, a DK with IBF on 16%. Bare draggers on 40%+ marks: 27 in window 65 (10 dead), 18 in window 64 (6). Second,
nothing held a retribution paladin's Avenging Wrath, whose 30 s marker locks Divine Protection: on 40%+ marks a
paladin with DP free died 5 of 66 times, cooling or locked 17 of 44, the marker locking 13 (windows 63-65), some
pressed at the taunt (uld23 Uldraw 1.0 s after it, uld11 Uldfaw 3.3 s before). Third, the beacon external let a
dragging paladin give Hand of Sacrifice: uld11 (B) Uldfan, dragging, → Uldfaw 10:36.8, both dead 10:43.0, the
10:43.4 heal reached 11, tanks +7.9 / +11.3 s; window 65 had 19 such casts by dragging or returning paladins
(window 64: 14). Uldfaw's own to Uldfan (10:33.9) came before he took the mark Uldfam's missed taunt freed
(10:36.6), so the guard below misses such casts: 5 in window 65 0-15 s before the caster's claim, 2 casters dead.

**Fix.** `YoggSaronDraggerCover`: tank; covered (a physical button ready or running by `ReadyTankDefensive` /
`RunningTankDefensive`, which count the Avenging Wrath lock, or a hunter's Deterrence ready or up); bare.
`YoggSaronBeaconDraggerOrder` puts covered paladins and DKs before bare ones, tiers unchanged; the claim takes the
first draggers as before, ranks them by cover (stable) and gives them the marks highest health first, noting
`yogg.dragcover` `<cover> <mark health>`. `yogg-saron dragger wrath hold` (`Role::NonTank`): a paladin that may drag
keeps Avenging Wrath in phase 3 without Thorim while Divine Protection is ready within 30 s. The beacon external
skips a paladin caster that is dragging, returning or under a healed Guardian. Same at 10 man (one mark: a covered
backup claims first) and 25, normal and hard mode; humans never drag and their buttons read the same. Reader:
`--phase3` `yogg.dragcover` (killed before the heal / claims by cover and mark band), test
`drag_cover_deaths`. Re-mapping alone would have moved 12 of window 65's 27 bare draggers on 40%+ marks to
covered ones (window 64: 8 of 18).

**Next window.** `yogg.dragcover`: bare claims on 40%+ marks about half of 18-27, their deaths down from 6-10;
draggers killed before the heal under 13-25 taunts; no paladin dragger dead with its Avenging Wrath marker up; no
beacon Hand of Sacrifice from a dragging or returning paladin (19). Guards: 12% by +150.3 s at least 14; covered
claims on 40%+ marks dying no more often than 11 of 56.

**Q12. A covered hunter before a bare paladin or DK?** Claims go tanks, paladins and DKs, then hunters, so a
paladin or DK with no button ready drags while a hunter with Deterrence ready stands by. Bare draggers on 40%+
marks died before the heal in 16 of 45 drags (windows 64-65), hunters 0 of 16 at 40-70% and, with Deterrence
ready, 0 of 7 at 70%+; each dead dragger returns its mark to the pile for the heal, and a dragging paladin or DK
is melee off Yogg ~20 s per beacon. (a) Yes (recommended): a hunter whose Deterrence is ready claims before a
bare paladin or DK; the cost is one hunter's ranged damage on the Guardians for ~15 s per beacon. (b) Keep the
class order.

## Round 45 (2026-11-28, window 66 on build 8b01793b7: round 44, 12 pulls voided by a freeze)

**Data.** Report `window66-yogg-saron.md` (42 pulls; the first 12 voided by a 12.8 s freeze 22 s in and
re-pulled, 30 counted). All 30 counted traces read with `--phase3` and `--burn`, then again with the new
`--phase3` lines. Scratch over the 30: deaths by mechanic on counted pulls only; paladin draggers' Avenging Wrath
before their deaths; phase 3 Hand of Sacrifice by caster drag state and the action that cast it; bare paladin and
DK claims on 40%+ marks against each hunter's Deterrence casts.

**Deaths (counted pulls).** Guardian melee 645 (the wipes), phase 1 Shadow Nova 52 in 20 pulls, Draining Poison 9
(uld23, uld24), Squeeze 8 (uld24 6), script kill 7, Lunatic Gaze 8, Curse of Doom 3, Psychosis 3, Drain Life 3,
Death Ray 2, Deafening Roar 2, Sara's Blessing 2, Grim Reprisal 1, Divine Sacrifice 1. Per pull: the report. Phase 3
before the first tank death: fresh Guardians 20, draggers before the heal 17.

**Verdict on r44: working, A, B and C alike; the guards hold.** Bare claims on 40%+ marks 27 → 15 (A 8, B 3, C 4),
dead before the heal 10 → 6 (A 5, B 0, C 1); covered claims on 40%+ 4 of 58 dead (guard: 11 of 56); draggers
killed before the heal 25 of 298 → 17 of 317 taunts (A 7 of 122, B 3 of 97, C 7 of 98). Paladin draggers dead
before the heal 5, none with Avenging Wrath cast in the 30 s before. Beacon externals by a dragging paladin 0 (19
dragging or returning in window 65); 6 came within 8 s of the caster's release, which the code's returning test
(the Guardian still on it) allows. Its class `hand of sacrifice on party` (relevance 93) still fired 3 times
(below). 12% by +150.3 s 13 (14); kills 5 → 8.

**Stop rules.** Not polished: kills A 3, B 2, C 3. Not stuck: drags picked in r44 and now r45 (the user's Q12).

**Picked: the user's Q12 (a), built.** The new `--phase3` `hunters passed` line: at 68 of 78 bare paladin and DK
claims a bot hunter stood alive, unclaimed, unheld, shot ready, Deterrence uncast for 90 s (A 29 of 37, B 18 of 20,
C 21 of 21), 10 of them on 40%+ marks (A 4, B 2, C 4). uld7 (A) 11:25.6: DK Uldbah on a 77% mark died +6.1 s,
paladin Uldban on 61% +7.9 s, both bare, with Uldbau's Deterrence ready; the pull wiped at 4.24%. uld22 (A)
10:29.5: DK Uldqah on 65% died +3.2 s, Uldqaj's Deterrence ready. Hunter claims this window: 27, covered 0 of 23
dead, cooling 1 of 4. Root cause: `YoggSaronBeaconDraggerOrder` (`YoggSaronBeacon.cpp:211-214` before this round)
appended bare paladins and DKs before every hunter.

**Second, small and independent: a busy paladin's class Hand of Sacrifice.** r44 held only the beacon external;
`hand of sacrifice on party` from the paladin class strategy has no such guard: uld20 (B) Uldoan, dragging, cast it
on Uldoas 11:36.7 on arrival at his lane and died 11:38.2 before the heal; uld6 (C) Uldwao 10:33.8 mid-walk; uld29
(B) Uleeaw 0.5 s after his release, dead within 12 s.

**Fix.** The order is now tanks, covered paladins and DKs, hunters with Deterrence ready, bare paladins and DKs,
cooling hunters, bears; the claim still ranks the first draggers by cover (a ready hunter is covered) and gives
marks highest health first, so a ready hunter takes the mark a bare paladin or DK would have. Staging uses the same
order, Deterrence ready by the beacon. `YoggSaronPaladinSacrificeHeld` (paladin dragging, returning or under a
healed Guardian) feeds both the beacon external's skip and `yogg-saron dragger sacrifice hold` (`Role::NonTank`,
`hand of sacrifice on party`). Same at 10 man (one mark, the tank slot first) and 25, normal and hard mode; humans
never drag. Reader: `--phase3` `hunters passed`, `hunter claims` (`hunters_passed`, test
`test_hunters_passed_lists_free_ready_hunters_at_each_bare_paladin_or_dk_claim`).

**Next window.** `hunters passed`: a free ready hunter at few of the bare claims (68 of 78), bare paladin and DK
claims well under 78, bare 40%+ deaths under 6; `hunter claims` up from 27 with at most 2 dead; no `hand of
sacrifice on party` by a dragging or returning paladin (3). Guards: draggers killed before the heal at most 17 of
~317; 12% by +150.3 s at least 13.

## Round 46 (2026-11-29, window 67 on build e2c25d67a: round 45, 30 valid pulls, no freeze)

**Data.** Report `window67-yogg-saron.md`. All 30 traces read with `--phase3`, `--burn`, `--novas`, `--brain`, and
`--facing` on six; postmortems on uld6's bear. Scratch over the 30: the burn table per composition; damage by role
and target band; per-class bot damage; Yogg's fall in the first 110 s against bot damage aimed at him; bots dead
at phase 3; tank defensive casts; pet targets, distances and cast rates, then each pet's first snapshot against its
casts and its owner's `toggle pet spell` act rows; a Corruptor's health beside the ranged station (uld2).

**Deaths (counted pulls).** Guardian melee 677 (the wipes), phase 1 Shadow Nova 52 in 22 pulls, Drain Life 9, Death
Ray 5, Lunatic Gaze 64164 5 and 64168 4, Squeeze 4, Draining Poison 3, Sara's Blessing 3, Deafening Roar 2, Grim
Reprisal 1, Brain Link 1, 3 more. Per pull: the report. Phase 3 before the first tank death: fresh Guardians 11,
draggers before the heal 21 of 322 taunts.

**Verdict on r45: working as built, A, B and C alike; the bare deaths it targeted did not drop.** At bare paladin and
DK claims a free hunter with Deterrence ready stood 0 times (68 of 78); bare claims 78 → 44 (A 12, B 17, C 15);
hunter claims 27 → 62, 5 dead before the heal. Bare claims on 40%+ marks 15 → 19, dead 6 → 12 (A 5 of 8, B 5 of 6,
C 2 of 5), none with a hunter free. Covered 40%+ 59 claims, 10 dead (4 of 58). Draggers killed before the heal 17 of
317 → 21 of 322 (guard broken by 4). 12% by +150.3 s 13 → 17; kills 8 → 10 (A 3 → 8). Kept.

**Stop rules.** Not polished: kills A 8, B 1, C 1 (A alone meets the done rule). Not stuck: r44-r45 drags, r46 pets.

**What B and C lose that A doesn't.** State, items 1-8. In short: with equal bot melee on Yogg (54k/s in all three)
B's Yogg falls 16k/s slower in the first 110 s, nearly all of it in non-bot damage (A 21.7, B 9.0, C 16.3k/s); in B
and C a third of the Guardian samples sit at 90%+ (A a fifth), the first tank falls ~20 s sooner (C's bear on the
lighter pile, B's warrior on the heavier), and in-time crossings convert 1 of 4 and 1 of 5 against A's 8 of 8.

**Picked: idle pets, a bug behind B's pace.** A warlock or hunter pet summoned during the fight casts no attack of
its own until its owner drops out of combat: of 24 imps and felhunters summoned in phase 3 none cast Firebolt or
Shadow Bite to 12% (pre-pull ones 24-38 a minute, 32 of 32 casting), nor 4 felhunters summoned in phase 2 at
6:57-7:03; B uld8's, summoned 5:41, cast only after its owner's out-of-combat toggle at 7:18. Revived hunter pets
made 0-4 attacks a minute (pre-pull 12-37). A uld19 Uldnak's felhunter (guid 8589934609): summoned 8:23.17, chasing Yogg at 11.6 yd to
10:04 with its only cast Exhaustion; the imp beside it followed its owner 40.9 yd out with Yogg as target. B uld14:
both summoned at 8:05.99 and 8:06.72, the felhunter chasing Yogg at 20.6 yd for 2 minutes, 0 casts. By design B
loses most: felhunter resummoned 10 of 10, imp 7 of 10 (A 5 and 1, C 5 and 0).

**Root cause.** A pet summoned in combat comes without autocast, and `toggle pet spell`
(`TogglePetSpellAutoCastAction`, `PetsAction.cpp:359`) runs for warlocks and hunters only from their non-combat
strategies (`GenericWarlockNonCombatStrategy.cpp:82`, `GenericHunterNonCombatStrategy.cpp:30`); frost mages and unholy
DKs run it in combat (`FrostMageStrategy.cpp:45`, `UnholyDKStrategy.cpp:94`), and ghouls raised mid-fight cast
12-15 a minute (B uld14 6:47, C uld6 7:01). Owners' act rows: uld19 Uldnak's last `toggle pet spell` OK at 7:29,
right after its 7:28.7 summon, none after the 8:23 one; uld14 Ulegal and Ulegap the same at 7:12, none after 8:06.

**Fix.** `yogg-saron pet autocast` (`YoggSaronPetAutocastTrigger`, `ACTION_RAID + 2`) runs the shared `toggle pet
spell` while the encounter is live and the bot's pet has an autocastable spell that deals damage and is no taunt
off (`YoggSaronPetAutocastOff`, `YoggSaronPhase3.cpp:201`), retrying a pet every 10 s; every such spell is one the
shared action turns on, so the node goes quiet once it ran. Shared code untouched; the root cause stays in the
warlock and hunter non-combat strategies for every other boss. Same at 10 and 25, normal and hard mode; a human's
pet is never touched. Probe `yogg.petautocast` (the spell off, `on`, or `none` with no live pet); reader `--pets`
(each pet's casts on enemies, and on Yogg, to 12% by summon time, `summon_split`, test
`test_summon_split_counts_idle_pets_by_summon_time`).

**Next window.** `--pets`: pets summoned in the fight idle 0 (window 67 by `--pets`: warlock pets 33 of 34, hunter
pets 11 of 25, ghouls and water elementals 0 of 34, pre-pull 0 of 97), at 20+ a minute for imps and felhunters;
`yogg.petautocast` back to `on` within ~1 s of each summon.
B's Yogg fall in the first 110 s up from 63.6k/s, 12% by +150.3 s up from 4 of 10. Guards: draggers killed before the
heal at most 21 of ~322; no pet on a swinging Crusher's reach more often than window 67 (`yogg.petguard` `pulled`).

## Round 47 (2026-11-29, window 68 on build 1c6935688: round 46, 30 valid pulls, no freeze)

**Data.** Report `window68-yogg-saron.md`. All 30 traces read with `--pets`, `--burn`, `--phase3`, `--novas`.
Scratch over the 30: Yogg's fall and damage split per composition; per-spec bot damage in phase 3's first 110 s;
phase 1 nova deaths off each death record's `hplast` and `rewind`; bots dead at phase 3 and their causes; every
`rebirth` act verdict with the caster's mana and Moonkin Form aura rows. The last became `--rez`.

**Deaths (counted pulls).** Guardian melee 527 (the wipes), phase 1 Shadow Nova 47 in 22 pulls, Drain Life 9,
Lunatic Gaze 64164 7, Grim Reprisal 5, Squeeze 3, Death Ray 3, Deafening Roar 3, Hand of Sacrifice 2, Brain Link 2,
Sara's Blessing 1, Crush 1, 5 more. Per pull: the report. Phase 3 before the first tank death: fresh Guardians 22,
draggers before the heal 11 of 298 taunts.

**Verdict on r46: fixed, A, B and C alike.** `--pets`: pets summoned in the fight idle 2 of 96 (window 67: 44 of
93), medians 12.8-27.1 a minute; `yogg.petautocast` flipped to `on` 0.1-2 s after each summon. The two idle ones
were summoned at uld23 8:29 and uld26 9:39. B's Yogg fall from +10 to +120 s did not rise (60.6k/s against window
67's 63.6 over the first 110 s), and its 12% by +150.3 s fell 4 → 1, three of the misses being leftover wipes;
draggers killed before the heal 21 of 322 → 11 of 298. Kept.

**Stop rules.** Not polished: kills A 8, B 0, C 4. Not stuck: r44-r45 drags, r46 pets, r47 battle rez.

**Picked: B's melee lost before phase 3, a bug.** B started phase 3 with 77 of 90 melee (A 90 of 90, C 94 of 100);
before it B rezzed 4 times by Rebirth in 10 pulls, A 15, C 11. B's druids are its bear tank, which the shared
strategy never gives `rebirth`, and its balance druid. That druid's `rebirth` went `PREREQ` then `FAILED` 2-76
times a pull in 8 of 10 B pulls (A's balance druid in 4 of 10), and every fail but 3 of 320 came at or under 65%
mana, every moonkin success over it. uld2 Uldyas: in Moonkin Form from 1:30.5 to 10:22, `rebirth` held by the
battle rez hold at 2:16.1, then `PREREQ` / `FAILED` 42 times from 2:25.2 with `caster form` `USELESS`, casting
Moonfire and Starfire meanwhile, while Uldyak and Uldyay (2:15.5 novas) stayed dead through phase 3. uld23
Uldras, over 65%: `caster form` `OK` 2:23.0, back into Moonkin 2:27.0, out again and Rebirth 2:28.7.

**Root cause.** `CastRebirthAction::getPrerequisites` is `caster form` (`DruidActions.cpp:205`), whose `isUseful`
wants mana over `Playerbots.MediumHealth`, 65 with no override (`DruidShapeshiftActions.cpp:40-45`); Rebirth then
fails in Moonkin Form (`CanCastSpell` passes `SPELL_FAILED_NOT_SHAPESHIFT`, `PlayerbotAI.cpp:3617`). A moonkin is
under 65% by the handover in most pulls. Resto druids, out of form, rezzed at any mana; cats stay over 65.

**Fix.** `yogg-saron rebirth form` (`YoggSaronRebirthFormTrigger`, `ACTION_MOVE − 0.5`, over `rebirth`'s 29) for a
non-tank druid in Moonkin or Cat Form with a `party member to battle resurrect` in spell reach, Rebirth castable
and its mana in hand, not under `yogg-saron battle rez hold` nor a staged or dragging bear
(`YoggSaronFormBlockedRebirth`, `YoggSaronNova.cpp`): it leaves the form and casts Rebirth in one action, as the
beacon bear node does, so no re-shift slips in between. Review: as a plain `Action` it applies the exit cast hold
itself (`YoggSaronExitHoldsCast`, shared with the multiplier) and wants line of sight. Yogg-only; the shared
prerequisite keeps its floor for every other boss. Same at 10 and 25, normal and hard mode; a human's corpse is a
target like any, and a human druid is never driven. Probe `yogg.rebirthform` (the form left); reader `--rez`
(`fails_under_floor`, test `test_fails_under_floor_reads_the_last_mana_before_each_fail`).

**Next window.** `--rez`: no non-tank druid's Rebirth `FAILED` at or under 65% mana while a corpse is in reach
(window 68: 12 druids, 1-76 fails each); `yogg.rebirthform` rows from the handover on, none before; B's Rebirths
before phase 3 up from 4 in 10 pulls and its melee alive at phase 3 up from 77 of 90; B's Yogg fall from +10 to
+120 s up from 60.6k/s. Guards: no bot tank leaving its form; fresh Guardian kills no worse than 22.

## Round 48 (2026-11-29, window 69 on build e682fdec3: round 47, 30 valid pulls, no freeze)

**Data.** Report `window69-yogg-saron-25n-job3.md` (a second job on this build was not in). All 30 traces read with
`--rez`, `--burn`, `--phase3`, `--tentacles`, `--brain`, `--portals`, `--novas`, `--phases`; `--room` over windows
67-69 (90 pulls). Scratch: Yogg's fall off the `--phase3` Yogg hp line; waves per pull in windows 67-69; each
Rebirth target's next death; the dead at phase 3 with their last death; illusion room deaths against the healer's
`yogg.room` entry (now `--brain` `before the healer`).

**Deaths (counted pulls).** Guardian melee 612 (the wipes), Shadow Nova 39 in 18 pulls, Dark Volley 14 (uld29's
phase 1 wipe 12), Lunatic Gaze 64164 8, Death Ray 7, Lunatic Gaze 64168 6, Sara's Blessing 4, Guardian of
Yogg-Saron melee 3, Deafening Roar 2, Grim Reprisal 2, Draining Poison 2, 4 more.

**Verdict on r47: fixed, kept.** `--rez`: no non-tank druid's Rebirth failed before phase 3 (window 68: 12 druids,
1-76 fails each); `yogg.rebirthform` 1-2 rows per druid, all from the handover on. B's Rebirths before phase 3 4 in
10 pulls → 8 in 9, but B's dead at phase 3 12 in 9 pulls (window 68 13 in 10): one Rebirth against 2-5 deaths. B's
Yogg fall 60.6 → 64.9k/s (another method). Cost to A: none found; A's kills 8 → 5 come with A's 12% by +150.3 s
10 → 7 (two misses five-wave pulls, uld16, 19) and two burn wipes after crossing (uld1, 25); no A druid died in or
after a form exit. Over four builds A's kills read 3, 8, 8, 5: no trend yet. Two moonkins still failed late in
phase 3 (uld10 9 fails, uld28 39), outside what r47 covers (a lead).

**Stop rules.** Not polished: kills A 5, B 0, C 4. Not stuck: r43 and r47 took melee lost before phase 3 through the
nova external and Rebirth; the brain room's deaths are a first pick.

**What lost the 21 wipes.** Crossed 12% by +150.3 s and lost the burn 9 (A uld1, 25; B uld11, 17, 2; C uld12, 24, 3,
6); five-wave phase 2 5 (A uld16, 19; B uld20, 26; C uld27); slow without a fifth wave 6 (A uld7; B uld5, 8, 14, 23;
C uld15); phase 1 1 (B uld29: both tanks and all 9 melee stayed out of combat at (1877, −24) outside the room).
Every pull with nobody dead at phase 3 but uld15 crossed in time, one of the 11 with a corpse did.

**Picked: damage dealers dying below before their healer comes in, a bug.** 9 of the 21 dead at phase 3 died in an
illusion room, 7 of them having fallen under 40% with no healer in that room yet (A uld16 Uldkax, Uldkar, Uldkat,
uld19 Uldnaf; B uld8 Uldcay, uld23 Uldrar, uld26 Ulebar); window 69's reprisal deaths 8 (windows 67, 68: 4, 6).
`--brain` `before the healer` over the 30: 118 visits, 32 with the healer in over 5 s after the first bot (or
never), 38 damage dealers under 40% before it, 7 died. uld16 wave 2 (Icecrown, open 4:43.5): the healer Uldkac
had stopped for a Death Ray on its walk (`yogg.rayportal` held 4:34.3) and the open's replan gave it slot 7 on the
far side, 90 yd off; it came in at 4:59.9. Uldkax fought on from 39% at 4:52.9 (Execute, Mortal Strike) under a
skull gaze tick every second and Grim Reprisal 1.6-4.3k a hit, with no `yogg.reprisal` row, and died at 4:57.6;
Uldkar 4:58.6, Uldkat 5:00.5. uld23 Uldrar: no heal from 4:39.8, under 40% at 4:47.7, held only at 4:50.2 as its
healer came in, died at 4:53.9 on the 48 yd regroup walk.

**Root cause.** `YoggSaronTickReprisal` (`YoggSaronIllusions.cpp:480-500`) holds a damage dealer under 40% only
while `YoggSaronRoomHealer` finds a living healer in its own room. Before the healer is in, the melee keep hitting:
Grim Reprisal returns 60% of each hit and a skull in arc gazes for 1.0-1.5k a second, 40% to dead in 4-8 s.

**Fix.** The hold also stands while a healer is on its way down: `YoggSaronHealerOnTheWayDown`
(`YoggSaronPortals.cpp`), a living healer of the group with this wave's portal slot, or the bot's master (who takes
a portal of its own), still on the platform with an open portal within 100 yd. The held bot stops hitting, so the
reflect stops; standing without a target, the skull turn faces it off the skulls; the regroup still waits for a
healer in the room. When the portals despawn (25 s) without one, the hold drops as before. Probe
`yogg.reprisalwait` (`coming` / `none`, in an illusion room); reader `--brain` `before the healer` (visits with
the healer over 5 s late, damage dealers under 40% before it, died, bots held for a coming healer), test
`test_before_the_healer_counts_damage_dealers_low_before_any_healer_came`. Yogg-only, same at 10 and 25 and normal
or hard mode; a human master healer counts as on its way like a bot healer with a slot.

**Next window.** `--brain` `before the healer`: of the damage dealers under 40% before their healer (38 here),
deaths down from 7, and `yogg.reprisalwait` `coming` on bots in the late visits; reprisal deaths down from 8; dead
at phase 3 down from 21 (brain room 9). Guards: Brain per wave 1-3 not under ~19.8%, room clears not longer
(medians Chamber 26.1, Icecrown 22.8, Stormwind 25.1 s).

## Round 49 (2026-11-29, window 71 on build 4011bd6f2: round 48, 30 valid pulls, no freeze)

**Data.** Report `window71-yogg-saron-25n-job2.md` (a second job on this build was not in). All 30 traces read with
`--brain`, `--rez`, `--burn`, `--phase3`, `--tentacles`, `--phases`, `--novas`; scratch: deaths before phase 3 by
phase, class and mechanic; melee bars at each late phase 1 nova; the nova after Sara's against healing on melee by
healer class, healer casts, moves and `yogg.p1dodge` between; front-line spacing moves into the middle; each cloud's
last sample; uld5 and uld24 second by second (now `--phases` `front line stepped back to the middle`, `the nova after
Sara's`).

**Deaths (counted pulls).** Guardian melee 591 (the wipes), Shadow Nova 48 in 19 pulls (phase 1: A 7, B 23, C 18),
Dark Volley 19 (uld21's phase 1 wipe), Lunatic Gaze 64164 10, Death Ray 7, Draining Poison 4, Sara's Blessing 3,
Curse of Doom 3, Drain Life 3, Guardian of Yogg-Saron melee 2, Lunatic Gaze 64168 2, Grim Reprisal 2.

**Verdict on r48: fixed.** `--brain` `before the healer`: damage dealers under 40% before their healer 27 (window
69: 38), 3 died (7: A uld10, B uld2 two); `yogg.reprisalwait` `coming` on 18 bots in 6 pulls; Grim Reprisal 2 (2),
skull gaze 64168 2 (6). Guards (Brain per wave, room clears) not re-read.

**Stop rules.** Not polished: kills A 6, B 0, C 3. Not stuck: the handover's nova is a first pick (seen, not picked
in r30).

**What differs in B.** B's six non-crossings (A none, C two) carried 4-12 leftovers into phase 3; uld2, 11 and 20
had lost 2-5 melee to phase 1 novas, and B's dead at phase 3 were 19 in 6 pulls (A 1, C 5). B's phase 1 nova deaths
23 (A 7, C 18), 10 at the nova after Sara's. Its melee met that nova at 34-72% (uld20, uld5): healing on melee
between the two, median B 11.7k/s, A 15.4 (its resto druid alone 7.1), C 13.9; B is the one roster with no HoT
healer, and the healers walk in that window.

**Picked: the front line stepping back to the middle in the handover, a bug.** uld5: Sara's nova 2:07.48 left the
melee at 32-77%; the tanks reached the anchor 2:10.6. The healer Uldvad dodged the dragged 19% Guardian at 2:10.159,
walked 19 yd north to (1955.8, −6.9) and back by 2:16.1 between two clouds closing on the station from the south (16
→ 9 yd), casting nothing but Guardian Spirit. An orbit 2 cloud reached the anchor (13 → 5 yd); the tank Uldvaa's
`yogg.p1dodge` `cloud` at 2:12.883 sent it to (1979.6, −23.6), `yogg.knockback` `inside` 2:14.56, the melee along,
back at the anchor by 2:18.6. The 3% Guardian died at 2:15.84 on melee at 60-72%: three dead. Over 29 pulls the front
line stepped back in 14 (both tanks in 10); those held 18 of the 20 deaths at the nova after Sara's, the other 15
pulls 2; healer `yogg.p1dodge` rows in the handover median 7.5 against 4.

**Root cause.** `boss_yoggsaron.cpp:855-866`: 4 s after Sara's death `ACTION_UNSUMMON_CLOUDS` strips the clouds'
auras, at 9 s they despawn (last cloud sample 8.8-9.1 s in, all pulls), and 63031 summons 10 s after the touch, so
no cloud touched in the handover can wake a Guardian. The phase still reads 1, so `YoggSaronPhase1SpacingTrigger`
(`YoggSaronTriggers.cpp:221`) still cites a cloud within 9.5 yd, the spacing action steers every dodge around clouds
and sends a melee or tank's step to the middle core (`YoggSaronActions.cpp:244-289`), and the walk guard holds walks
that cross one.

**Fix.** `YoggSaronCloudsCanWake` (`YoggSaronSara.cpp`), false while `YoggSaronHandoverState(botAI).active`: the
spacing trigger cites no cloud, its action collects none (hazard, lead or route), the walk guard's cloud-crossing hold
is off. Nova and Fervor dodges are unchanged. Yogg-only, the same at 10 and 25 and normal or hard mode; a player's
own moves are his. Reader: `--phases` `front line stepped back to the middle` (tanks and melee with a spacing move
into 6.5 yd of the middle, beside the healers' `yogg.p1dodge` reasons) and `the nova after Sara's` (melee bars, dead,
healing on melee between), tests `test_handover_nova_pair_takes_the_kill_that_ended_sara_and_the_next`,
`test_stepped_to_keeps_bots_whose_move_ends_near_the_spot`.

**Next window.** `front line stepped back to the middle` tanks 0, melee 0 in every pull (14 of 29 here) and no
`cloud` among the healers' handover dodges; at `the nova after Sara's`, deaths down from 20 (A 2, B 10, C 8) and
healing on melee up from medians A 15.4, B 11.7, C 13.9k/s; dead at phase 3 down from B 19 (A 1, C 5), B's
leftovers at phase 3 under 4. Guard: `Guardians from a cloud marked inside the window` stays 0.

**Seen, not picked.** C uld21 wiped in phase 1 to Dark Volley with both tanks and Uldpaj never inside the room
(`--room`), as B uld29 did in window 69. Healers still dodge the dragged pile's low Guardians by nova, most with it
within 15 yd of where they stood: the anchor's 25 yd is from the station spot, not the healers' near edge, and a
Guardian trails 2-6 yd short of its tank.

## Round 50 (2026-11-29, window 73 on build 253ef11e8: round 49, 30 valid pulls, no freeze)

**Data.** Report `window73-yogg-saron.md`. All 30 traces read with `--phases`, `--rez`, `--burn`, `--tentacles`,
`--novas`, `--brain`, `--phase3`, `--threat`; scratch: a per-pull table, nova deaths by class, Guardian health and
bot targets per snapshot across each multi-kill pair, tank distance from the middle, burst and Heroism casts in phase
3, Heroism auras per cast (the held-Guardian split is now `--threat`).

**Deaths (counted pulls).** Guardian melee 678 (the wipes), Shadow Nova 39 in 16 pulls (`--novas` lists 31 in phase
1: A 10, B 10, C 11), Drain Life 14, Death Ray 8, Deafening Roar 6, Lunatic Gaze 64164 5, 64168 2, Sara's Blessing
2, Brain Link 2, Squeeze 2, Draining Poison 1, Crush 1.

**Verdict on r49: fixed.** `front line stepped back to the middle` tanks 0, melee 0 in all 30 (window 71: 14 of
29), no `cloud` among the healers' handover dodges; deaths at the nova after Sara's 5 (B uld11, 20, 26 one each, C
uld9 2; was A 2, B 10, C 8); healing on melee between, medians A 14.5, B 15.8, C 15.1k/s (15.4, 11.7, 13.9); dead at
phase 3 A 3, B 10, C 9 (1, 19, 5). Guard: `Guardians from a cloud marked inside the window` 0 in all 30.

**Stop rules.** Not polished: kills A 5, B 1, C 1. Not stuck: the pick is new; the burn goes to Q13.

**Where the 30 went.** Kills 7, crossed 12% at +124.4-145.8 s. Crossed in time and wiped 10: tanks dead in the 20 s
after the third beacon (A uld13, B uld29, C uld24, 27) or the fourth (A uld4 +5.9 / +7.2 s, B uld5 +4.9 / +6.7, C
uld12 +2.0). Crossed late 5 (A uld16 +183.4, B uld2 +166.0, uld17 +159.4, uld23 +154.6, uld26 +180.3). Never 8: A
uld1 (five waves), B uld8, 11, 20, C uld3, 9, 21, 30; B uld8, 11 and C uld9, 21, 30 lost 5-6 before phase 3.

**Picked: a bot tank grinds a Guardian the gap or chain holds, a bug.** Four novas killed 19 melee (B uld8 1:54.7
five, uld11 1:53.2 four, C uld21 2:08.6 four, uld30 2:06.7 six), all in pulls that never crossed. Three were the
second of a pair, at 9.0-13.3% when the first died. Bot targets per snapshot: uld11 G1665 had only the tank Uldfaa
on it from 1:47.7 (15.4%, chained to G1663 at 12.8%, dead at 1:49.2) to its death at 1:53.2; uld21 G1686 only
Uldpaa from 2:02.7 (18.9%) to 2:08.6; uld30 G1679 only Ulefaa from 2:03.0 (17.3%) to 2:05.5, the raid's focus
gone. Each is its roster's first tank. `--threat` over the 30: held Guardians as a bot tank's target 351 s at
3.9%/s (A 81 s, B 119, C 132; 4.2, 4.2, 3.5%/s), as nobody's 211 s at 2.7%/s (B 141 s 2.5, C 64 s 3.3).

**Root cause.** `YoggSaronGuardianControlTrigger::IsActive` (`YoggSaronTriggers.cpp:862`) runs the phase 1 control
node only while `YoggSaronPhase1TauntTarget` has a Guardian to fetch, so `ControlPhaseOne`'s stack attack (lowest
killable in reach, else the healthiest; `YoggSaronActions.cpp:1860`) never moves a tank off a Guardian that turns
held while all stand on the stack, and `tank assist` keeps an explicit main tank on its current target
(`FindTankTargetSmartStrategy::IsBetter`, `TankTargetValue.cpp`; `TankAssistTrigger`, `GenericTriggers.cpp:566`).

**Fix.** `YoggSaronPhase1TankHeldTarget` (`YoggSaronSara.cpp`): the bot tank's target is a Guardian waiting out
the gap or on a lower neighbour and `YoggSaronPhase1StackTarget` offers a killable or healthier one in reach
(review: never a lower held one); only inside the 2.8 yd circle or in the handover, so `ControlPhaseOne` adds no
walk. The trigger fires on it too and the action notes `yogg.p1leave` (the left one's health). Area attacks
unchanged (r21). Yogg-only, the same at 10 and 25 and normal or hard mode; a human tank's target is his own
(`IsDesignatedBotTank`). Reader: `--threat` `held low Guardians (gap or lower neighbour) as a bot tank's target`,
tests `test_held_rows_take_a_gap_or_a_lower_neighbour_on_the_stack`, `test_held_leak_splits_the_loss_by_a_tank_on_it`.

**Next window.** Held as a bot tank's target down from A 81, B 119, C 132 s, `yogg.p1leave` rows in every pull;
pairs under the gap fewer than B 7, C 3, A 2, pair nova deaths under 15 (uld11 4, uld21 4, uld30 6, uld20 1), phase
1 nova deaths under A 10, B 10, C 11. Guards: `turning off a tank` no higher than here (A 0.4-1.7, B 1.2-3.9, C
0.4-4.5 a minute), phase 1 still 130-145 s. Back out if Guardians walk off the stack to the back line.

**Review.** Borne out in uld11 and uld21 (the tank's own hits); in uld30 Ulefaa left G1679 at 2:05.7 and its
last 9% fell in 1.5 s to a Death and Decay and a Bladestorm cast at 2:00 on the 39% focus, so that pair may recur.
Only the designated tank runs the node: the first tank was on 312 of the 328 s a bot tank held.

**Q13. Phase 3: what should change so Yogg dies before the fourth Shadow Beacon?** Crossing 12% by +150 s no longer
decides the pull: 10 of 17 in-time crossings wiped, the tanks dying in the 20 s after the third or fourth beacon heal
(~+137 / ~+183 s), and 8 of 15 crossing wipes ended with Yogg at 1.8-3.4%, about 10-20 s short; five of seven kills
had him dead before the fourth beacon's heal. r50 can turn some phase 1 losses into crossings, not these near misses.

- (a) Hold Heroism for the burn: cast it when Yogg crosses 12% instead of +4-30 s into phase 3. Its 40 s then land
  with every ranged on Yogg (before 12% they put 83% into Guardians, 96% into tentacles in the first 20 s) and the
  healers hasted through the fourth beacon. Rough gain ~1.3% of Yogg (~8 s) plus the tank heals; cost: slower
  tentacle and Guardian work in the opening 40 s. Yogg-only (`YoggSaronPhase3LustTrigger`).
- (b) Start the burn earlier: raise the 12% line (e.g. to 18%), the ranged on Yogg ~45 s sooner. More damage on
  him, but Guardians at 90%+ already rise from ~16% to 19-43% of samples after the switch, so the tanks risk the
  third beacon instead.
- (c) Both.

Recommended: (a): it moves the haste to where the damage and the tank deaths are without leaving the Guardians.

**Seen, not picked.** uld8's five-melee nova came 7.5 s after the previous one on bars not yet refilled (B, no HoT
healer). Fervor-doubled novas killed 5 (A uld13, 16, 22, C uld9). Burst cooldowns: ~25 of ~105 a pull in phase 3's
first 30 s, 21-33 after 12%. A second Heroism near the end reached 3-4 bots.

## Round 51 (2026-11-29, window 75 on build c05038f7a: round 50, 60 valid pulls)

**Data.** Reports `window75-yogg-saron-25n-job3.md` (30 pulls) and `window75-yogg-saron-25n-job5.md` (30 more on
the same build, on disk though the prompt named job3 only). All 60 traces read with `--phases`, `--threat`,
`--novas`, `--burn`, `--phase3`, `--rez`; scratch: a per-pull table of those lines, burn medians by outcome.

**Deaths (counted pulls, job3 + job5).** Guardian melee 656 + 616, Shadow Nova 45 + 35, Drain Life 7 + 7,
Draining Poison 10 + 0, Squeeze 7 + 3, Death Ray 5 + 3, Lunatic Gaze 64164 3 + 5, Sara's Blessing 2 + 3, Curse of
Doom 4 + 0, Brain Link 3 + 0 (C uld3's phase 2 wipe holds the poison, curse and link deaths), script kills 2 + 2.

**Verdict on r50: fixed in B and C, working in A.** Held low Guardians as a bot tank's target per ten pulls (job3 /
job5): A 81 → 73 / 51 s, B 119 → 49 / 38, C 132 → 52 / 48; as nobody's target up (A 151 / 113, B 196 / 210, C 165 /
168 s, ~3%/s from area damage), as the leave intends. `yogg.p1leave` in 59 of 60 (not A uld16 job5). Pairs under
the gap A 2 → 4 / 4, B 7 → 0 / 2, C 3 → 2 / 3. Multi-kill phase 1 novas: window 73's four killed 19 (B 9, C 10);
here seven in 60 pulls killed 16, max 3 (A 2, B 1, C 4). Dead at phase 3 A 3 → 1 / 2, B 10 → 8 / 4, C 9 → 0 / 4.
Guards: `turning off a tank` A 0.0-2.3, B 0.8-5.5, C 0.4-4.3 a minute (was 0.4-1.7, 1.2-3.9, 0.4-4.5); phase 1
medians 143.8, 143.2, 145.6 s (C uld3 161-166); back-line Guardian deaths 6 in 60 (B 3, C 3). Nova deaths overall
flat (39 → 45, 35): the multi-kill share fell, single deaths did not.

**Stop rules.** Not polished: kills A 8, B 4, C 7 of 20 (clean 4, 1, 5). Not stuck: the pick is the user's Q13 (a).

**Where the 60 went.** Kills 19, crossing 12% at +117.6-149.4 s (median 131.9). Crossed in time and wiped 20: 11
ended within 3.4% (A uld7, 22 ×2, 25 ×2; B uld11, 20, 26; C uld9, 18, 27); first tank death after 12% median +31.3
s (kills +58.5 where one died). Crossed late 11 (A 1, B 7, C 3). Never 10: five-wave phase 2s A uld1, B uld5; C
uld3 a phase 2 wipe; A uld7, 16, C uld3 stalled at 12.1-12.9%; B uld2, 14 ×2, C uld6 wiped at 15-21%. Yogg's fall
after 12%: kills median 0.17%/s (0.14-0.20), crossing wipes 0.15 (0.01-0.18); before it 0.12-0.13.

**Picked: Q13 (a), the user's answer.** Every phase 3 (59) had Heroism at +4.5-31.0 s (median 16.9; A 16.9, B
17.3, C 16.8), on the whole raid (uld30: 25), gone by ~+57 s, ~80 s before the median crossing (+138 s): no burn
had it. `YoggSaronPhase3LustReady` (`YoggSaronPhase3.cpp:366`) opened on 80% of the living raid placed at its
station or in reach, or 30 s into phase 3.

**Change.** `YoggSaronPhase3LustReady` opens only with Yogg alive under `ULDUAR_YOGG_SARON_PHASE_3_BURN_PCT`,
read by the new `YoggSaronPhase3UnderBurnLine`, which `YoggSaronPhase3Burn` uses too (`yogg.lustready` `burn`);
the position gate, its 30 s fallback and both constants are gone. `YoggSaronPhase3LustWanted` is unchanged (a
shaman, not Sated or Exhausted, nobody under Heroism or Bloodlust), so `phase3StartMs` (the Roar clock) is still
stamped at phase 3's start, and the burst multiplier still holds stock lust all fight. Yogg-only, the same at 10
and 25, normal or hard mode; a human shaman's own Heroism blocks the bots' as before. A pull that never crosses
now gets none. Reader: `--burn` `lust` (the burn's cast from 2 s before the first sample under 12%, its offset and
reach against the living), `--phase3` `lust` (every cast, its reach, the crossing); the 80% position helper and
its test dropped; tests `test_burn_lust_is_the_first_cast_from_just_before_the_crossing`,
`test_lust_reach_counts_roster_auras_from_the_cast_within_a_second`. Docs: boss doc's lust bullet, the Ulduar
README burst row.

**Next window.** `--burn` `lust` at about +0 s from 12% on nearly all living in every crossing pull, none before it
(`--phase3`). Yogg's fall after 12% above the kills' 0.17%/s median; in-time crossing wipes within 3.4% fewer than
11 in 60 pulls; first tank death after 12% later than +31 s median; kills up from A 8, B 4, C 7 of 20. Guards:
crossings by +150.3 s no rarer than 39 of 60 (median crossing +138 s), no more phase 3 deaths before 12%. If the
crossings fall by more than the near misses gain, report it with the numbers rather than tuning the line (the
user kept 12%).

**Seen, not picked.** Four never-crossed pulls stalled at 12.1-12.9% (A uld1, 7, 16, C uld3); with Heroism held
they now get none, the cost the user accepted. Held Guardians the tank left lose ~3%/s as nobody's target, so A's
pairs under the gap held at 4 a window, none killing two.

**Review.** Borne out in all 59 phase 3s: the first Heroism at +4.5-31.0 s on 16-25 bots (`yogg.lustready`
`position` / `timeout`), any later one on 1-9. The boss doc's bullet had the healers hasted through the fourth
beacon (~+183 s), past 40 s from a +118-150 s crossing; it now names the crossing wipes' median first tank death
(+31 s). The reader's new docstring and `YoggSaronPhase3.cpp`'s unused `Timer.h` went.

## Round 52 (2026-11-29, window 78 on build 1bab554cb: round 51, 60 valid pulls)

**Data.** Report `window78-yogg-saron-25n-job1.md` (30 pulls) and a second job on the same build (30 more, on disk,
report regenerated with `--pulls 2`). All 60 read with `--burn` and `--phase3`; job 1 also with `--phases`,
`--novas`, `--threat`, `--rez`, `--tentacles`, `--fervor` (uld10), `--portals` (uld11). Scratch: a burn and lust
table; nova deaths with pools and blessings at death; each mark's holder, Drain Life and tank targets from the mark
to its heal; hunter shots against the lane spots; melee damage by Guardian state.

**Deaths (60 counted pulls).** Guardian melee 1030, Shadow Nova 88, Lunatic Gaze 64164 15, Death Ray 13, Draining
Poison 10, Deafening Roar 9, Drain Life 8, Curse of Doom 7, script kills 7, Sara's Blessing 6, Squeeze 6, Lunatic
Gaze 64168 5 (job 1's uld19 phase 2 wipe holds most poison, curse and reprisal deaths).

**Verdict on r51 (Q13): working.** `--burn` `lust` in all 50 crossings: Heroism −0.2 to +1.6 s from 12%, on every
living bot; `--phase3` shows none before it (one late second cast, uld21 job 1, 4 bots). After 12% Yogg fell
0.16-0.22%/s in kills (median 0.20, was 0.17). Late crossings now kill: 9 of 26 after +150.3 s (to +167.8 s; was 0
of 11), in-time ones 16 of 24 (was 19 of 39). Near-miss wipes (within 3.4%) 8 of 60 (was 12), first tank death after
12% in crossing wipes median +28 s (was +31). Kills 25 of 60 (A 13, B 3, C 9 of 20) against 19 (A 8, B 4, C 7), A
and C up, B flat. The guard missed: crossings by +150.3 s 24 of 60 (was 39), median +151.4 s (was +138), since the
early cast's 40 s no longer speed the first minute; 50 of 60 still crossed (50). Job 1's three phase 3s at 27-28%
(uld5, 10, 20) followed 4-9 phase 1 deaths, not the missing Heroism.

**Stop rules.** Not polished: kills A 13, B 3, C 9 of 20 (clean 10, 2, 8). Not stuck: this round's pick is new.

**Where job 1's 30 went.** Kills 11. Crossing wipes 12: in time C uld21, 24, 6 and B uld17; late A uld22, B uld11, 14,
29, 23, 26, C uld15, 27. Never 7: uld19 phase 2 wipe (9 nova deaths, the 1:00.5 one at the back line killing 5 after
an 11% Guardian left Uldnam for a hunter and the ranged killed it 14 yd out); uld5, 10, 20 at 27-28%; uld1, 12, 18
stalled at 13-15% after heals reaching 9, 8 and 6 pile Guardians.

**Picked: phase 3's end, the bug inside it: bot tanks pull dragged marks back.** With both tanks up 22 of 255 marks
healed 2+ other Guardians (103 in all). By cause: dragger died 5 marks (23), Drain Life during the hunter's run 6
(22), a bot tank pulled it back 3 (8), other 8 (21). The pull-back is the one where bots do against the strategy's
intent; a bot tank targeted 16 of 288 dragged marks, pulling 4 back, 3 of them bears (job 2: 7 of 321, 1).

uld17 (B) beacon 3 (mark 10:42.6, heal 10:53.0): mark …614 sat on the bear Uldlab when marked; Uldlam's Dark Command
took it at +0.1 s and dragged it 34-36 yd out, but Uldlab kept it as target: Faerie Fire (Feral) +0.6, Maul +1.6,
Feral Charge +4.6, Maul +6.5 and +8.1; back on the bear at +7.3 (`missed`), Uldlaj's shot at +9.5 too late; the heal
reached 3 others, both tanks dead +46 s after the crossing, wipe at 3.77%. uld12 (C) beacon 2: Uldgab on …669
after Uldgam's Dark Command (Faerie Fire +1.2, Maul +2.0, Mangle +4.0, Maul +4.3, +6.0), `missed` +4.0, shot +5.2,
4 others reached. uld6 9:50 (Uldwab, Maul) 3 others; uld7 9:10 (a prot paladin's Holy
Vengeance) 1.

Cause: in phase 3 the target resolver skips tanks (`YoggSaronSetDpsPriorityTrigger`, `YoggSaronTriggers.cpp:309`),
so a bot tank's target is guardian control's alone. `ControlPhaseThree` never picks a claimed mark
(`IsYoggSaronHoldableGuardian` excludes `beaconDrags`), but it retargets only at its last step, after taunts and the
leash, and its no-pile branch returns false; the trigger never fires on the mark. So the Guardian the tank held when
it was marked stays its target, and the class rotation (Maul, Mangle, Faerie Fire, Feral Charge) keeps hitting it.

**Fix.** `YoggSaronTankLeavesDraggedMark` (`YoggSaronTanks.cpp`): a tank not dragging whose target is a claimed
Guardian. Guardian control's trigger fires on it, and `ControlPhaseThree` first runs `LeaveDraggedMark`: its nearest
own holdable Guardian, else Yogg in melee reach, else no target (`yogg.tankhold` `leave mark` / `leave mark idle`).
Claims exist only without Thorim; the same at 10 and 25, normal or hard mode; a human tank is untouched and never
claims. Reader: `--phase3` beacons `a bot tank on a dragged mark: N of M marks, pulled back by it K`
(`tank_on_drag`, test `test_tank_on_drag_counts_fresh_living_tank_targets_while_a_dragger_holds_and_the_pull_back`).
Docs: the boss doc's claims bullet, and its lust bullet with Q13's numbers.

**Next window.** `a bot tank on a dragged mark` near 0 per ~300 marks, pulled back 0 (was 23 of 609, 5), with `leave
mark` rows where it fired. Guards: `back on a tank` handback times, `fresh on a raider` and the median first tank
death after 12% (+28 s) no worse.

**Seen, not picked.** Kings missing on rogues, warriors and DKs in some pulls (State, shared code). Enhancement
shamans were 19 of the 48 nova deaths. Hunter shots from inside the pile on a late claim (uld24 7:51.2, from 10 yd,
Deterrence then held the mark 4.6 yd off the hunter at the pile). Melee damage outside gazes on Guardians that were
not beacon-healed: 1-2%.

## Round 53 (2026-11-29, windows 80 and 81 on builds 314ce38e2 and 67df0b13c: round 52, 60 valid pulls)

**Data.** Reports `window80-yogg-saron.md` and `window81-yogg-saron.md` (30 pulls each, one per pool). All 60 read
with `--phase3`, `--burn`, `--rez` and `--novas`. Scratch: phase 3 damage before 12% by target kind (Guardians under
a heal or not) and the healed Guardians' health over each heal; leftovers against outcome; rogue nova hits against a
10 s Feint; DBC rows for Feint 48659, Cloak 31224 and Shadow Nova 62714 / 65209.

**Deaths (60 pulls).** Guardian melee 1272, Shadow Nova 67, Lunatic Gaze 64164 15, Death Ray 10, Drain Life 8, Sara's
Blessing 7, Deafening Roar 6, Squeeze 5, Lunatic Gaze 64168 4, Draining Poison 2, Brain Link 2, Curse of Doom,
Crush, a script kill and Consecration 1 each.

**Verdict on r52: fixed.** `a bot tank on a dragged mark` 16 of 604 marks (w80 7 of 283, w81 9 of 321; was 23 of
609), pulled back by it 1 (w80 uld23; was 5). `yogg.tankhold` `leave mark` 93 rows and `leave mark idle` 2, in 49
of 60 pulls. Guards: the crossing wipes' first tank death after 12% median +25.7 s (was +28); handbacks to a tank
+0.1 s, a hunter's +1.6-2.3 s. Kills 20 of 60 (A 12, B 2, C 6) against window 78's 25 (13, 3, 9): inside the
ten-build band, so no regression call.

**Stop rules.** Not polished (table in State). Not stuck: the wall is a question, and the rogue nova is a new pick.

**Picked: phase 3's end, a plan change (Q14).** Crossing wipes lose their first tank at +154-212 s into phase 3
whatever the crossing (+137 to +188 s), so Yogg must cross by ~+150 s, which needs ≥0.13%/s before 12%. B falls
0.103, C 0.122, A 0.126. The damage goes where the user's rules send it (State: ranged to the 30% floor and the
heaviest pile, melee on healed Guardians); no bot is off its intent there, so no bug fix closes B's 25%.

**Q14 for the user.** Freya-only Yogg has stayed at A 4-8, B 0-2, C 1-4.5 kills per 10 for ten builds, and the
phase 3 wall above is why: nothing kills an Immortal Guardian without Thorim, so the pile grows until the fourth
Shadow Beacon kills the tanks around +154-212 s, and only A makes Yogg fast enough. Which plan?

- (a) **Free Thorim as well** (DC `uld-yogg` keeper mask Freya + Thorim). Titanic Storm kills each Guardian that
  reaches Weakened every 2 s against one spawn per 10 s, so the pile stops growing and the wall goes; Thorim also
  adds 20% health and 10% damage. The strategy's Thorim paths key on his own bit (`YoggThorimKeeperActive`: the
  10% rule, no drags), so they run as written. Cost: a lighter hard mode (two Keepers instead of one) and a
  mod-dungeon-clear change.
- (b) **Keep Freya only and lower Yogg's done rule**, e.g. 5 of 10 per composition, or close Yogg at this plateau.
- (c) **Keep Freya only and keep the melee on Yogg through beacon heals** (the r3 leave-alone, declined then). About
  25k/s more on Yogg, B's fall to ~0.14%/s; the healed Guardians would end each heal ~30 points higher on the tanks.
- Recommended: (a). It is the only one that removes the wall rather than racing it; (c) trades tank deaths for
  Yogg damage with no evidence which wins, and (b) stops polishing B and C.

**Picked second, independent and small: rogues never Feint the nova.** 22 rogue phase 1 nova deaths (A 5, B 9,
C 8) in 1214 rogue nova hits, none under Feint; no rogue cast Feint in 60 pulls (`yogg.novadef` picked Cloak 119
times). Each death was one nova on a 19.5-24.7k bar (hits 23.1-23.8k, 30.9-47.9k under Fervor or a chain), and half
the hit leaves all 20 overkill-counted ones standing; a Feint every 10 s at the first ready nova covers 792 of 1214
hits and 17 of 20 lethal ones. Cause: `NextMagicDefensive`'s table (`RaidTankDefensive.cpp:59-74`) gives a rogue
only Cloak (90 s), and the class `low health` Feint comes after an instant nova. Feint 48659 is aura 229, −50% on
every school for 6 s, 10 s cooldown, 20 energy, at an enemy in melee range; `Spell.cpp:8761` applies
`CalculateAOEDamageReduction` to the nova's area effect.

**Fix.** `YoggSaronNovaFeintFor` (`YoggSaronNova.cpp`): a rogue bot with a nova due, Feint known, ready, paid for and
lasting the need, at its victim or a low Guardian in melee range, never over a running Cloak. `yogg-saron nova
defensive` casts it while half the hit leaves the bot standing, else the table's button (Cloak), else Feint anyway,
and stands down while a Feint already covers that case; the external gate counts a ready or running Feint as the
rogue's own 50%. Yogg-only; phase 1 Guardians only, so the same at 10 and 25 and any Keeper count; a human rogue
is untouched. Reader: `--novas` `rogues in phase 1` and Feint in `ladder rows a bot cast` (`feint_hits`, test
`test_feint_hits_counts_hits_and_deaths_inside_a_feint_span_only`). Docs: the boss doc's ladder (Feint) and burn
(the wall) paragraphs, and its trace notes.

**Next window.** `--novas` `rogues in phase 1`: deaths near 0 (was 22 in 60 pulls), most hits under Feint,
`yogg.novadef` `feint` rows. Guards: Cloak picks no higher than 119, nova deaths under 67, deaths before phase 3
down; never-crossing pulls fewer than B 9, C 5 of 20 if the rogues were what started those collapses.

**Seen, not picked.** Enhancement shamans 31 of the 73 listed nova deaths, Reincarnation repeats included (left
alone by choice). B's ranged deal 82k/s over phase 3 against A's 100k/s. Melee damage before 12% on Guardians not
under a heal: 2%.

## Round 54 (2026-11-30, window 88 on build d4ef8aa94: round 53, 60 valid pulls)

**Data.** Reports `window88-yogg-saron-25n-job2.md` and `window88-yogg-saron-25n-job6.md` (30 pulls each, one per
pool). All 60 read with `--novas`, `--burn` and `--phase3`, job2's with `--phases`, uld4 with `--rez`. Scratch:
healer mana through phase 3 (job2); beacon drag sequences (taunts, the mark's victim and position) on uld12 and
uld28; each stager's walk start against the gazes and its gap at the mark, joined per beacon with how many other
Guardians its heals reached; nova deaths by class.

**Deaths (60 pulls).** Guardian melee 958, Shadow Nova 68 (State), Dark Volley 14 (job6 uld30, a phase 1 wipe at
3:14), Lunatic Gaze 64164 11, Drain Life 9, Sara's Blessing 9, Death Ray 7, Crush 5, Guardian of Yogg-Saron melee 5,
Squeeze 3, Lunatic Gaze 64168 2, Brain Link 2, Curse of Doom, Hand of Sacrifice, Deafening Roar, Draining Poison,
Consecration and a script kill 1 each.

**Verdict on r53: fixed in C, working in B, not in A.** `--novas` `rogues in phase 1`: 798 of 1343 rogue nova hits
under Feint, 12 deaths (A 5, B 6, C 1), 3 of them under Feint; windows 80-81 had 22 in 60 (A 5, B 9, C 8).
`yogg.novadef` `feint` 3-7 a pull, Cloak 1-4. Guards: all nova deaths 68 against 67 in 60; never-crossing pulls B 5,
C 3 of 20 (were 9 and 5); kills 29 of 60 (A 14, B 7, C 8) against 20 (12, 2, 6), no regression call either way.

**Stop rules.** Not polished (kills A 14, B 7, C 8 of 20). Not stuck: phase 3's end was picked in r52 (a bug, fixed)
and r53 (Q14, answered); this round picks a different bug inside it, which the Q14 answer leaves to solve.

**Picked: failed beacon drags, a bug.** 19 of 200 beacon heals reached 5+ other Guardians, taking the pile from
0-20% to 30-50% in 6 s; 11 of 31 wipes had one first (job2 uld5's, 8 Guardians, killed a tank +10.3 s; uld28's, 11,
one +18.7 s, wipe at Yogg 11.5%). 9 of the 19 followed a Lunatic Gaze in the 5 s staging lead that left a stager
over 5 yd off its spot (job2 uld5 10:39, uld12 10:28, uld23 11:15, uld28 10:40, uld27 9:50 and 11:21, uld25 11:12;
job6 uld13 10:37, uld24 10:40), 6 had every stager on its spot, 4 a stager off with no gaze.

Root cause: `YoggSaronLunaticGazeAction`'s `away` branch (`YoggSaronActions.cpp:1404-1409`) turns every bot not
dragging, moving or not, and claims the tick; `Unit::SetFacingTo` lays its own spline, which ends a walk
([pitfalls](../../../engine/pitfalls.md#arc-and-geometry-defaults)). Only draggers were exempt (`:1381`). uld26
(603_55) Uleban: stage walk south at 10:36.93 (~8 yd/s), gaze `away` 10:37.99, stood at (1995.7, −31.9) from
10:38.18 to 10:42.0, 10.8 yd short when the mark landed at 10:42.2. With a gaze up the walk began a median 2.1 s
(job2) and 1.6 s (job6) after the pick, 75 of 129 over 1.5 s, against 0.1 s without (0 of 417). `--phase3`: stagers
over 5 yd off at the mark 132 of 320 with a gaze in the staging, 42 of 277 without. Beacons with a stager off: 105,
13 of them reaching 5+ others (12%); with none off: 95, 6 (6%). A late stager loses the mark two ways:

- It taunts from inside the pile and a 70-80% mark one-shots it: uld28 (603_56) Uledal 10:41.10, 32.8k from full,
  20.4 yd off north; Uledan 10:45.94, 34.9k at the melee spot; the two bot tanks then took the loose mark, six
  taunts in all, and its heal landed 4.0 yd from the melee spot.
- Its walk from near the pile outlasts the 3 s taunt and the pile tank's threat takes the mark back: uld12
  (603_39) Uldgai 22.7 yd off, mark 2432 back on the bear at 10:31.39 and 10:34.44, the heal 15.5 yd from the melee
  spot on 6 others.

**Fix.** `YoggSaronBeaconStageWalking` (`YoggSaronBeacon.cpp`): a bot with a stage spot, over the 3 yd arrival radius
from it. The gaze action leaves its tick free like a dragger's (`yogg.gaze` `stage`, turned away only while
standing). Cost: a north or south stage walk faces Yogg, up to three 64164 ticks (5.7k and 4 Sanity each).
Yogg-only; stagers exist only without Thorim (`RAID_MODE(1, 3)`, so 10 and 25 alike), and only bots are picked, so
a player in the raid changes nothing. Reader: `--phase3` `stagers over 5 yd off their spot at the mark`
(`stage_gaze_split`, test `test_stage_gaze_split_counts_a_gaze_overlapping_the_staging_window_only`). Boss doc:
the gaze branch list (`stage`) and the staging bullet.

**Next window.** `stagers over 5 yd off ... with a gaze` near the without share (was 132 of 320 against 42 of 277);
`yogg.gaze` `stage` rows; heals reaching 5+ other Guardians under 19 per ~200 beacons, the 9 gaze cases gone. The
6 on-spot failures stay (another cause). Guards: Lunatic Gaze 64164 deaths no higher than 11 per 60, no stager
Insane, `draggers killed before the heal` no higher.

**Seen, not picked.** Hunter marks held in the pile by an uncut Drain Life (job2 uld5 10:49, Uldvaj's mark at 13.2
yd, 8 others; uld19 10:45, 3.1 s uncut, 7). Stagers late with no gaze (42 of 277, some 20-54 yd off). Drain Life
full channels with a ready kicker: 14 in job2 uld26, 0-3 elsewhere. Healer mana at +180 s a mean 5-52% per pull
(job2), no clean split between kills and wipes. Rogue deaths under Feint: 3 (a 50% cut still short).

## Round 55 (2026-11-30, window 90 on build fea718ac9: round 54, 30 valid pulls)

**Data.** Report `window90-yogg-saron-25n-job2.md`, all 30 read with `--phase3`, `--burn`, `--novas`, `--phases`.
Scratch over windows 88 and 90 (90 traces): first tank deaths (pile weight, hits, cooldowns ready), every mark's
taunts and the others its heal reached, hunter shots against the pile, roars. Snapshot gaps 250 ms, no server lag.

**Deaths (30 pulls).** Guardian melee 648, Shadow Nova 26, Lunatic Gaze 64164 10 (7 after the first tank death, one on
a staging hunter), Drain Life 10, Death Ray 6, Deafening Roar 4, Crush 2, Squeeze 2, 64168 2, script kill 2, others 1
each.

**Verdict on r54: fixed in A, B and C.** Stagers over 5 yd off with a gaze: A 7 of 60, B 5 of 69, C 7 of 54 (132 of
320 before), 15 of 117 without one; 140 `stage` rows. Guards: one stager killed in a gaze walk (uld16 9:53), draggers
killed before the heal 23 of 323. Drags still failed (18 of 270 marks before a tank death reached 3+ others, 21 of 555
in window 88), for the cause below. Kills 9 of 30 (29 of 60 before), no regression call from one build.

**Stop rules.** Not polished (A 4, B 3, C 2 of 10). Not stuck: the drags were picked in r54 (gaze, fixed) and before
with other causes; this one is new.

**Picked: a hunter shoots its mark into the pile, a bug.** `HunterDrag` (`YoggSaronActions.cpp`) cast Distracting Shot
as soon as the mark had 5 s left, wherever the hunter stood. A staged hunter stands on its lane spot by then. A hunter
that takes a mark over (the first dragger's taunt missed, its 3 s ran out, or it died) is at the ranged station, 20 yd
from the piles, or on the walk to the north or south spot (42-44 yd, 6 s), which passes them. Once the shot lands
Deterrence stands it there and the mark stops 3-6 yd short of it. Hunter's distance to the nearest unmarked Guardian
at the shot, windows 88 and 90: under 18 yd 61 shots, 25 heals reached 3+ others; farther 101 shots, 7. Window 90: 11
of the 18 failed marks (uld4, 7, 9, 14, 15, 19, 23, 24, 25, 26, 30). uld14 (603_43): Ulegai's Dark Command missed
9:51.31, hunter Ulegaj claimed 9:52.81, shot 9:56.22 from (2006, -16), the mark stood at (1999, -17) to its heal at
10:01.50, 4 others reached. A first dps taunt that had not taken 1.6 s on is common: 22 of 206 in window 90, 45 of 423
in window 88 (magic hit, dps at the melee cap), each found only after 1.5 s.

**Fix.** `YoggSaronBeaconHunterStand`: with 5 s or less left the hunter shoots on its lane spot, or 26 yd from every
unmarked Guardian under 90% (the heal's 20 yd plus the mark's stop), else only when the mark's run out (1 s + 12 yd/s)
needs all the time left. With no time for its lane it walks to the nearest such point in shot range (collision-checked
sweep, latched, searched at most every 0.5 s, ties toward its lane), and once the shot holds it stops where it is
clear, where it used to walk on past the pile. From the station that point is 8-12 yd outward, on floor bots walk in
every trace (x 2022-2037); 52 of the 61 near shots had the time for it from their claim. A class taunt whose aura is
not on the mark after 0.3 s counts as `missed` at once (`...BEACON_TAUNT_BOUNCE_MS`), hunters excepted. Yogg-only;
without Thorim only, 10 and 25 alike; only bots claim marks, so a player changes nothing. Reader: `--phase3` `hunter
shots by the nearest Guardian under 90%` (`shot_bands`, `test_shot_bands_...`). pb-check green (58 TUs).

**Second fix: the paladin covering Deafening Roar dropped its aura in the cast, a bug.** Pressing Aura Mastery puts it
on cooldown, so `YoggSaronRoarPaladin` named the next paladin and `YoggSaronRoarAuraHeld` let the presser go: a ret
put Shadow Resistance or Retribution back 0.5-1.2 s into the 2.3 s cast, 64364 ended and the roar silenced the raid 4
s (uld1 603_32: press 9:50.81, Concentration off 9:51.28, 25 silenced 9:53.00, its three beacon taunts 3.7-4.0 s
late). Every holy paladin's press held, its class aura being Concentration. 49 of 280 roars (15 of 96 in window 90, in
15 pulls; 34 of 184 in window 88), the +30 and +90 s ones most, the second on the second beacon's claims. Now the
presser holds while its own Aura Mastery runs and nobody else switches once the roar is claimed. 25-man only, as the
roar.

**Next window.** `hunter shots ... under 18 yd` under 5 per 30 pulls (was 61 in 89), `yogg.beaconshot` mostly `spot`
and `clear`; marks reaching 3+ others before a tank death under 3% (7% in window 90, 4% in 88); `missed` 0.3-0.5 s
after a bounced taunt; no `Deafening Roar` line with a press and 12+ silenced (was 15 of 96). Guards: hunters killed
before the heal no higher than 5 of 62, ranged killed by a healed mark near the station none, no hunter back and forth
between two spots.

**Question Q15 (to the user): when should the tanks' big cooldowns and the raid's saves be used in phase 3?** Today
each bot presses them when its class rules see somebody low, mostly in the first minute with 1-3 Guardians on a tank
(window 90's bears: Frenzied Regeneration at a median +36 s, Survival Instincts +54 s), and the healed-pile rule adds
one. Over 51 wipes (windows 88 and 90) 16 ended with Yogg at 5% or less, about 25 s short. Where a bear died first
both of those were still cooling in 14 of 15; where a paladin died first he had not pressed Divine Protection in the
phase in 4 of 17; Hand of Sacrifice was ready on a living paladin in 42. The last hits come inside 2.5 s, so no
low-health rule is in time. (a) Hold the bot tanks' long buttons (Survival Instincts, Frenzied Regeneration, Shield
Wall, Last Stand, Divine Protection, Icebound Fortitude), Hand of Sacrifice, Pain Suppression and Guardian Spirit
until Yogg is under 13%, except on a pile a failed drag healed or a tank under 25%; from there a tank with 2+
Guardians at 70%+ on it always has one running, its own first, then the raid's in turn. (b) No hold, only the chain
under 13% with whatever is ready. (c) Leave it. Recommended: (a), for one window.

**Seen, not picked.** uld3's ranged spent all of phase 3 on two Crushers and a Corruptor. Nothing walks a dragger
toward a mark out of taunt reach (uld10 9:47, 2.3 s late; 7 marks in 90 pulls).

## Round 56 (2026-11-30, window 90 on build fea718ac9: round 54, 59 valid pulls; builds Q15 (a))

**Data.** Both window 90 reports (`window90-yogg-saron-25n-job2.md`, `-job8.md`), all 59 traces with the new `--saves`,
`--burn` and `--phase3`; scratch over the same traces for the externals' targets, Hand of Sacrifice's cost and healer
mana. Round 55 runs in window 91 and was not judged.

**Verdict on r54: fixed**, as round 55 read it: in the 29 pulls it had not read stagers were over 5 yd off their spot
in 11 of 152 stagings with a gaze (26 of 146 without).

**Deaths (job 8, 30 pulls).** Guardian melee 626, Shadow Nova 41, Drain Life 11, Lunatic Gaze 64164 9, Death Ray 9,
Sara's Blessing 4, Curse of Doom 4, Deafening Roar 3, others 2 each or fewer.

**Stop rules.** Not polished (kills A 10 of 20, B 5 of 19, C 3 of 20 on one build). Not stuck: Q15 is a new tactic.

**Baseline for the chain (59 pulls).**

| | Before 13% | From 13% |
|---|---|---|
| Own buttons | 158: tank 64, after a heal 36, dragging 40, under 25% 17 | 62: 16, 27, 2, 16 |
| Raid saves on a tank | 69: after a heal 57, under 25% 9, else 3 | 31: 21, 4, 6 |
| Raid saves on a dragger / other non-tank | 54 / 29 | 18 / 12 |

(`after a heal` is any beacon heal in the 20 s before, failed drag or not; `--saves` cannot see Guardian auras.) From
13% the tanks spent 2020 tank-seconds with 2+ Guardians at 70%+ on them and had a button or save running for 557 (28%:
wipes 22%, kills 33%). At the first tank death under 13% (27 pulls) no own button was ready in 25, 19 had nothing
running, and Hand of Sacrifice was ready on a living paladin in 12. Nine wipes lost their first tank at 3.3-4.9%
of Yogg.

**Built (Yogg-only; 10 and 25, without Thorim, as the beacon work).** `Jobs/YoggSaronTankSaves` with the pure
`Jobs/YoggSaronSaveTurn` (native test):

- Hold: `yogg-saron tank button hold` (the six) and `yogg-saron raid save hold` (the three, every role). Lifted for a
  tank's own on a pile a failed drag healed (2+ Guardians with another's heal, the old rule's press) and under 25%
  with a Guardian in reach, where it gets an own button and a save whether or not class rules act. A save goes to a
  failed-drag pile under 50%, as before. From 13% class rules press a tank's button only while none runs; the raid's
  stay with the chain.
- Chain from 13%: 2+ Guardians at 70%+ within 8 yd, one running at a time, own first at 0.5 s left, the raid's at 1.5 s
  left, a ready own button unpressed for 2 s no longer blocks the raid's.
- The shape is Thorim's, not its code: his election serves one holder in named windows, this one several tanks at once
  on a running condition, so sharing would have rewritten his file while his own lane edits it. His bugs avoided:
  range by `IsWithinCombatRange`, election over every ready caster each 250 ms (free ones before mid-cast), a caster
  that has not cast in 2 s passed over for 3 s, power in the readiness check and `yogg-saron save mana hold` (19 of 67
  healing priests under 10% mana at +180 s).
- Hand of Sacrifice only from a paladin at 60%+, not staged, dragging, returning or under a healed Guardian: 70 of 74
  casts on tanks in window 90 were from 80%+ and ran a median 8.9 s; 9 casters died inside 14 s.
- A player: a human tank is called for his own button (`yogg.humancall`) and gets the raid's 2 s later if he stays
  bare; humans are never elected. The raid's election is the same code either way.
- Two things follow from the answer's wording, taken literally: draggers get no save any more (`yogg-saron beacon
  external` is off without Thorim) and a dragging bot tank keeps its long button for the end. 28 of the 213 saves had
  gone to a dragger before its heal (24 lived 12 s), about half a save per pull.

Reader: `--saves` (`save_cover`, `save_reason`, `ready_saves`, tests), not in `SUMMARY`. pb-check green.

Review: a human tank's swap-line call (3+ Guardians under 50%) skips a button the hold keeps for a bot tank
(`YoggSaronHoldsTankButton` on the human), so a player gets the same rule.

**Next window** (`--saves`). A tank's cover from 13% well over 28% (aim 70%+); long buttons before 13% under 40 in 60
pulls (was 158) and saves under 40 (was 152), each `tank under 25%` or `after a heal`; `yogg.saveturn` `nobody` only
once the three saves are spent; wipes with Yogg at 5% or less under 13 of 59, C above all (7). Guards: first tank deaths
before 13% no more than 21 of 59 pulls; draggers killed before the heal no higher than 39 of 633 (6%; if it is, propose the
pre-heal dragger as an exception); a paladin tank's threat with Avenging Wrath held longer. Window 91 runs r55 alone, so
the hunters' change can be told apart.

**Seen, not picked.** Bears press Frenzied Regeneration at `medium health`, so any one Guardian spent it (31 of its 37
presses before 13% on no heal). `ReadyTankDefensive` keeps Avenging Wrath held while Divine Protection is ready, now
most of the phase.

## Round 57 (2026-11-30, windows 91 on 59007f607 (r55) and 93 on 59d5574f9 (r56), 120 valid pulls; the user's direction: three cycles)

**Data.** All four reports, all 120 traces with `--brain`, `--portals`, `--crush`, `--phase3`, `--burn`, `--saves` and the
new `--cycles`; scratch: where each late entry lost its time, a simulation of the portal walks on the recorded Death
Rays, and of the room clears on the recorded entries (doors 25.0 / 23.3 / 26.5 s against a real 25.0 / 21.6 / 25.9).

**Verdict on r55.** Hunter shots under 18 yd of the pile: working (12 and 13 in 60 pulls, were 61 in 90; wanted under 10).
Marks reaching 3+ others before a tank death: not better, 25 of 544 and 29 of 582 (4.8%, was 4.7%). Aura Mastery kept
through the roar: fixed (3 of 381 silenced, were 49 of 280). Draggers killed before the heal 36 of 628.

**Verdict on r56 (the saves held to 13%): not a clear gain.** It does what it was built for: from 13% a tank with 2+ full
Guardians has a save running 65% of the time (29% in window 91; A 52, B 81, C 69), the first tank death came at Yogg
4.2% (6.7%), 11 before 13% (14). But kills are 28 of 60 in both (A 9 to 11, B 7 to 9, C 12 to 8), wipes at 5% or less 13
(8), 12% was crossed at +152 s (148), by +150 in 24 pulls (31), and draggers killed before the heal 47 of 657 (7.2%,
was 5.7%; the guard was 6%). Given the crossing it helped: by +150 s 21 of 24 killed (25 of 31), later 7 of 28 (3 of 20).
Buttons before 13% 85 own and 33 of the raid's (131 and 101): over the 40 wanted, all but 21 after a heal or under 25%.

**What keeps raids from three cycles.** Brain lost per wave (A 21.9, 18.9, 19.8; B 21.7, 17.8, 19.2; C 21.8, 20.4, 20.9 in
four-cycle pulls) against 23.3 needed; short after wave 3 by A 6.7, B 9.8, C 4.1. The same pace all along (~1% a second
with nine on it; burst already on the Brain, 6186 of 6302 melee casts), so it is seconds: door +24.0, walk 10.9, exit
5.3, 20 s of hitting. Three-cycle pulls (A 3, C 7, B none) had doors 2 s earlier (22 against 24), 222 damage seconds a
wave against 206, 8.3 melee in wave 3 against 6.3-7.7.

1. **Portal entries, 2.9 s late on average, the last 10 s** (1756 of 4699 over 2 s). Late ones by cause, overlapping: a
   walk held for a ray 89% (standing 3.2 s, dodging away 2.0 s each); a Sanity walk booked just before kept for up to
   5 s (325); sent to a spot over 3 yd farther by the open's re-pairing (395, median 8.9 s late); on its spot and dodging
   from the open portal (117; uld4 603_166 10.5 s); dodging into reach of its target, 27 yd off; feared 166.
2. **The last tentacle**, first hit at +17 s though a bot kills one in 8-9 s: nearest first left the farthest to the last
   bot in. With all in by 3 s the doors were 22.8 / 18.9 / 23.3 (Stormwind, Icecrown, Chamber).
3. Melee benched at Sanity under 60: 2.1 in wave 3. Not changed (Tried and rejected).
4. The hold: no pull reached it before wave 3; there 9 of 13 finished and 4 (uld4, 29, 30, 15) held DoTs from 36% with
   8-10 s left and ended at 30.5-31.6%.
5. The exit (Q17). Deaths in the team: 13 in 356 waves; three-cycle pulls had no fewer in phase 1 (0.8 against 1.0).

**What a 4th cycle costs phase 3**: State, Fight model (leftovers, the ranged's first 40 s, the 12% crossing). What the
platform gives up for the team: tentacles take 49k/s with the team up, 35k/s with it below, 69k/s stunned; the team does
85k/s on the Brain.

**Built.**

- Portal walk (`YoggSaronPortals`, pure `YoggSaronPortalRun`): a blocked walk takes a clear 10 yd leg round the ray; with
  the portal open a run no ray can reach goes ahead of the dodge; the click outranks the dodge and works under `rti`
  `skull`; dodges stay by the spot; the walk takes over other booked walks, stays on once begun, and its hold on reach and
  the body detour covers the walk too. At the open spots are traded only while the longer of two walks gets shorter; the
  first wave's plan is remade 16 s ahead. Simulated: mean 1.55 to 0.63 s, last 6.0 to 2.9 s, no bot in a ray.
- Rooms: the first tentacle is the farthest free one in Stormwind and the Chamber. Simulated on real entries: doors 25.0
  to 21.2 and 26.5 to 23.2, damage seconds 164 to 196 and 150 to 200.
- Brain hold (pure `YoggSaronBrainPace`): held only while the team's own pace still finishes in time. The accepted hold at
  32%, the stage wait, one healer and the exit lead are as they were. A player: his target counts as taken, his portal
  leaves the bots' spots, a mark of his is always allowed; the code is one path.

Yogg-only. The Death Ray test itself is unchanged for every other walk. pb-check green.

**Next window** (`--cycles`). Raids in three cycles: C most, A half, B some (was 8 of 60). Entries: mean under 1.5 s, last
under 5; `yogg.rayportal` `side` and `dash` seen, `held` far down. Doors Stormwind 21, Chamber 23, Icecrown 20; Brain per
wave 23%+. Guards: Death Ray deaths no more than 23 in 120 pulls; deaths in the rooms (13 in 356 waves), reprisal holds;
no bot pacing between two legs; nobody charmed.

**Q16 (the saves held to 13%, one window done).** Today the tanks keep their big cooldowns, and the raid keeps Hand of
Sacrifice, Pain Suppression and Guardian Spirit, until Yogg is under 13%. Result: tanks were protected more than twice
as long at the end (65% of the dangerous time, before 29%) and died later (Yogg at 4.2%, before 6.7%). But the kills did
not change (28 of 60 both times), and the raiders who drag marked Guardians now get no save: 47 of 657 died before the
heal, before 36 of 628. (a) Keep it, but let a dragger get a save again before the heal. (b) Keep it as it is. (c) Drop
it. Recommended: (a), for one more window: of the raids that reached 12% late, 7 of 28 killed him, before 3 of 20.

**Q17 (when the brain team leaves).** Each bot leaves the Brain early enough to walk out at 1.2 times the time its walk
needs. In 119 pulls melee came out with 2.3 s to spare (worst single case 0.3 s, every other pull at least 1.5 s).
Nobody who decided to leave was caught. (a) Cut it to 1.0: each bot hits the Brain 0.9 s longer, about 0.8% of the Brain
a wave, 2.3% over three, and B is missing 9.8%. The cost: about 1.4 s to spare, and being late is a certain death.
(b) Keep 1.2. Recommended: (a).

## Round 58 (2026-11-30, builds the user's answers to Q16 and Q17; round 57 is merged and not pulled, so not judged)

**Data.** All reports of windows 91 and 93, their 120 traces with `--brain`, `--saves` and `--cycles`; scratch over each
drag's saves and each melee exit. The six re-geared pools are out of every figure below (48 pulls a window), as told.

**Stop rules.** Not polished (window 93: A 9 of 16, B 7 of 14, C 8 of 18). Not stuck: user answers.

**Q17 (a) built.** `ULDUAR_YOGG_SARON_EXIT_LEAD_SAFETY` 1.2 to 1.0: 5.3 to 4.4 s for the melee's usual 31 yd. Leaving
still latches, the exit hold reads the same lead, ranged and healers keep their 3 s.

- **No 5 s floor is in force.** It belonged to 2× (2026-09-16); the user cut both to 1.5× and 3 s (2026-10-07,
  `084777152`), then the factor to 1.2× (2026-11-23). 4.4 s breaks no floor in force. Were 5 s meant to hold, 1.0×
  would gain 0.3 s a melee, not 0.9.
- Replayed on 2227 melee exits (the same walks, 0.9 s less lead): to spare A 1.4 s (p10 1.1, worst 0.6), B 1.4 (1.1,
  0.9), C 1.4 (1.1, 0.7). Walks median 3.0 s, p90 3.2, max 4.0; nobody was charmed after deciding.
- The one exit with 0.3 s to spare (uld5 603_34, wave 3) was a rogue's 3 s `instant poison` begun 6.7 s before the end:
  an item action, outside the cast hold's `Spell` family. At 1.0× the starts that charm a rogue double (1.7 s of them,
  were 0.8), so `yogg-saron exit poison hold` names the four poison actions under the exit hold's own rule.

**Q16 (a) built.** The chain from 13%, the tanks' button hold and the raid save hold stay; a dragger before its heal is
the exception, at any health of Yogg's (`YoggSaronDraggerSaveOpen`).

- A dragger is a raider pulling a mark: a bot from claim to release (the heal), a human with a mark on him, a human tank
  only with no unmarked Guardian on him too. One code path with or without a player.
- As before r56, two ways: the drag node (a healer or paladin, a bare dragger under a 40%+ mark) and the class saves at
  30%, which `yogg-saron raid save hold` now lets through when their target is such a dragger.
- Window 91 without the hold: 34 saves on 25 of 536 drags, 20 of them by class rules on covered DKs and paladins (the
  node alone would have restored 14), 4 of the 25 killed. Five were on top of a running one (uld23 603_255: three within
  1 s), so one at a time, as the chain does.
- A dragging bot tank keeps its held button and reads as having one: 0 of 27 killed before the heal in window 93 with
  neither (under 25% it still gets both). No dragging or returning paladin gives Hand of Sacrifice.
- The chain outranks the drag node: from 13% a due tank still gets the caster first.

**Draggers killed before the heal** (`--saves`, `drags to the heal`, new): window 91 A 14 of 169, B 11 of 175, C 9 of 192,
all 34 of 536 (6.3%); window 93 17 of 191, 7 of 150, 13 of 192, all 37 of 533 (6.9%). 70%+ marks killed 17 of 24 bare
draggers, 31 of 87 covered. Saves reach 5% of drags, so expect half a point.

**Yogg-only.** Reader: `--saves` `drags to the heal`, the dragger reason split at the heal, tests. pb-check green.

**Not touched, as asked:** round 57's portal walk, tentacle order and Brain hold. Its hold still reads a 5.5 s exit
(`ULDUAR_YOGG_SARON_BRAIN_FINISH_LEAD_MS`), so finishes start about a second earlier than needed. The reviewer flagged r57's
farthest-first tentacle order as needing the user's agreement; they were told and are being asked.

**Next window.** With all pools it reads against window 98 only if that ran r57 alone; against 91 and 93 without the six.
Per design (pulls without the six: A 16, B 14, C 18):

| | A | B | C |
|---|---|---|---|
| Melee left at the decision / to spare | 4.4 / 1.4 s | 4.4 / 1.4 s | 4.4 / 1.4 s |
| Short of 30% after wave 3, r58's 2.3% alone (91, 93: 7.8, 9.4, 4.5) | 5.5 | 7.1 | 2.2 |
| Three-wave pulls, r57 and r58 (91, 93: 2 of 32, 0 of 28, 7 of 36) | half | some | most |
| Saves on draggers before the heal (none in 93) | 8-10 | 8-10 | 5-8 |
| Draggers killed, of drags (93: 8.9, 4.7, 6.8%) | under 8.3% | under 6.3% | under 5.5% |
| Tank cover from 13% (93: 52, 85, 71%) | 45%+ | 75%+ | 60%+ |

`--brain` `melee exits`: left 4.4 (5.3), surfacing 1.4 (2.3), p10 over 1.0, charmed after deciding 0. `on a running one` 0.
Wipes with Yogg at 5% or less under 13 of 60. Revert to 1.2× on a melee charmed after deciding or over two exits under
0.5 s in a window; drop the dragger saves if they cost a design's tank cover its floor above.

## Round 59 (2026-11-30, window 98 on build b59b5c059: rounds 57 and 58 together, 60 valid pulls)

**Data.** Both window 98 reports, the 60 traces with `--cycles`, `--brain`, `--phase3`, `--burn`, `--saves`; scratch
over windows 91, 93 and 98 (180 pulls): every mark's holder, walk and Drain Life to its heal, the walk booked after
each drag taunt, hunter shots, dragger deaths, pile weight against tank deaths, what hit the healed Guardians.

**Deaths (60 pulls).** Guardian melee 949, Shadow Nova 57, Squeeze 11, Drain Life 10, Crush 9 (8 in one pull), Lunatic
Gaze 64164 8, Death Ray 7, Curse of Doom 4, Draining Poison 4, Brain Link 5, others 3 or fewer each.

**Stop rules.** Not polished (A 11, B 6, C 14 of 20). Not stuck: failed drags were picked before for other causes.

**Verdict on r57: fixed in A and C, working in B.** Entries mean A 0.9, B 1.0, C 0.8 s (2.9), last 4.5, 4.5, 4.3 s
(10); doors Stormwind 20.3, 21.9, 19.1, Chamber 22.8, 24.5, 21.6, Icecrown 19.6, 19.6, 18.1; three waves in 16, 12 and
19 of 20 (the rest four; B one five, one reset). Guards: 7 Death Ray deaths in 60 pulls (23 in 120), none charmed.

**Verdict on r58.** Exit lead 1.0×: fixed, kept: left 4.4 s, surfacing 1.4 (p10 1.0-1.1), 1109 exits, 0 charmed, 0
under 0.5 s; the closest 0.6 (uld1, whose four-wave pull has most of the 24 under 1 s). Dragger saves: 11, 9 and 9 of
them, 3 of those 29 raiders killed; draggers killed to the heal 5.0, 5.9, 5.9%, before the first tank death 11 of 592
claims (54 of 1220 before). Cover from 13% A 47 (floor 45), B 84 (75), C 56 (60): C misses by 4 points, its 9 dragger
saves being worth at most 8, but C lost no tank before 13% and kills 14 of 20, so they stay. Wipes at 5% or less 13 of 60,
as before. **Q16: kept**; what is left of it is Q19.

**The clock on three-wave pulls**: State. It still holds (24 of 29 against 4 of 18), and a failed mark splits what it
leaves.

**Picked: marks left in the pile, four bugs and one tuning.** 20 of 567 marks before the first tank death healed 3+
other Guardians under 90% (w91 26 of 544, w93 27 of 582); 18 pulls, 3 killed. A lost 6 of its 6 three-wave wipes to
one.

1. **The dragger walked back to the melee spot after its taunt** (`YoggSaronBeaconDragAction`): the mark's victim
   changes a tick later, or at a Drain Life's end, and until then the action cast again, failed, and fell through to
   the phase 3 positioning, a booked 3 s walk. 200 of 1512 taunts, 135 into a Drain Life. uld24 603_21 b3: Dark
   Command +144.1, positioning +144.3, lane walk refused (`wait`) to +147.1, 11 yd short at the heal, 6 healed.
2. **Nobody out of reach walks in, and bots on a well trip were staged.** uld26 603_25 b3: the paladin's 4.7 s well
   walk held its stage walk, it claimed 48 yd from the mark and traded steps between the well and `reach melee` for 9
   s, 10 healed.
3. **Hunter spots 26 yd from the piles**, set for one pile at the melee spot (r35 split it): 27 of 56 arrived north
   and south marks reached the pile's edge, 7 of them 3+; paladins and DKs on the drag spots 14 and 3 of 790.
4. **A hunter at its shot's range waited for the last moment.** With its lane beyond it, the shot stood held to 3.9 s
   left (`late`) though it could get no better: 25 of 58 such shots failed. uld10 603_10, uld13 603_17, uld7 603_155.
5. **Pairing** (tuning): the covered ranked alike, a covered DK had a 70%+ mark in 57 of 73 cases where a covered
   paladin or hunter had a lower one (killed 23 of 76, 1 of 19, 0 of 17), and hunters got the far pile's mark (35+ yd:
   17 of 51 failed).

**Built** (Yogg-only; 10 and 25; no Thorim, as all beacon work; only bots claim marks, so a player changes nothing).

- The taunt sent, the dragger walks its lane at once; out of reach it walks to the lane's stage spot (`reach`); lane
  and stage walks take over booked ones; a bot over 30 yd from the melee spot and not staged comes last.
- Hunters drag from the drag spots (355 casts from the melee spot at units there show the sight), shoot at 5.5 s left
  (the taunt still covers the heal), at their shot's range at once (`lane`), and walk on as soon as it flew.
- `YoggSaronDragPairs` (pure, native test): fullest mark first to the best cover, hunter before paladin before DK, a
  hunter only where its shot reaches from its lane. The first hunter of three stagers takes north-east.

Replayed: arrived hunters' shots with 3+ healed 31 of 158 to 9; expected dragger deaths 45 to 26. Not reached: claims
handed on in the last 4 s (dead dragger, missed taunt), marks whose dragger died with nobody left (15 in 180 pulls).
Reader: `--phase3` `failed marks`, `first walk after a drag taunt`, tests. pb-check green (59 TUs).

**Next window** (all 60 pulls of 98 are the base; `--phase3`).

| | A | B | C |
|---|---|---|---|
| Pulls with a failed mark (9, 6, 3 of 20) | under 5 | under 4 | under 3 |
| Three-wave pulls killed without one (9 of 9, 5 of 9, 11 of 16) | as now | as now | as now |

`failed marks` under 10 in 60 pulls; `first walk after a drag taunt` `another node's` near 0 (66 of 484);
`yogg.beaconshot` `late` only on handed-on claims; hunters failing under 5% (13 of 98); draggers killed before the
first tank death under 11. Guards: hunters killed before the heal (1 of 99), no dragger walking off a mark that stays
in the pile for a whole Drain Life, stagers' distance at the mark.

## Round 60 (2026-11-30, builds the user's answers to Q18 and Q19; round 59 is merged and not pulled, so not judged)

**Data.** No new pulls. Both window 98 reports and its 60 traces (build b59b5c059: 58 phase 3s, 52 crossings of 12%),
read through this round's reader sections; scratch replays of Q19's presses on their piles.

**Stop rules.** Not polished (A 11, B 6, C 14 of 20), not stuck. **Verdict on r59: none yet.** Its table and guards are in
the history file's round 59 and are read on the same window: pulls with a failed mark A 9, B 6, C 3 of 20 → under 5, 4, 3;
under 10 failed marks in 60 pulls; hunters failing under 5%.

**Built** (Yogg-only; 10 and 25; any Keepers but Thorim, as the rules they change; a player in the raid changes nothing).

- **Q18 (a)** (`IsAllowedTarget`): for phase 3 melee dps a beacon-healed Guardian counts only while Yogg is over 12% or
  gazes. Tanks never pick by this rule; the warrior's Mortal Strike on a healed Guardian (one global, the user's) stays.
  `yogg.meleeburn` `yogg` / `free`.
- **Q19 (a)** (`YoggSaronSaveTurn` need `danger`, native test): before 13%, 2+ Guardians at 70%+ within 8 yd and
  `YoggSaronPileWeight` 450+ (it counts tenths) run 13%'s chain: one at a time, own first, then the raid's. Class rules
  stay held; a human tank is called for his own button and gets the raid's saves; with both, `danger` outranks a failed
  drag's `healed`, so the save no longer waits for 50%. The chain's hands are quick enough: from its turn, own presses a
  median 0.02 s, raid saves 0.2 s (window 98).
- Reader, tests: `--burnmelee` (Q18); `--saves` `before it`, `cooling at it`, reason `tank in danger`, and on each death
  line `spent in danger` and the time since a heal (Q19).

**What the base says they are worth**, less than the questions did:

- Q18: the melee's dealt column counts cleave, so the 1.9M a pull aimed at healed Guardians is not 3.4% of Yogg. He falls
  0.168%/s in a heal's 20 s and 0.245 outside: +0.077 over 14.1 s a pull is **1.1% of Yogg by the first tank death**.
  Wipes past 12% ended at 2% or less in B 3 and C 1 (A's nearest 2.8).
- Q19, replayed: 2.0 saves a pull, a danger second covered 26% → 86%. The first tank lost before 13% had one running in
  **B 4 of 5, A 0 of 4** (it ran out, or no danger showed), C loses none. The end pays: the replayed chain's cover from 13% drops A
  16, B 9, C 18 points.

**How the two stay apart.** Q19 acts only over 13%, Q18 only under 12%, so each has figures the other cannot move: before
13% everything is Q19's (or r59's); in `--burnmelee` the `heal` row's targets, Yogg's %/s and the weight on the tanks
are Q18's, as no save changes them. They meet only in the tank deaths from 12% to the end, split by the death line of
`--saves`: `spent in danger` with `running none` is Q19's, any other within 30 s of a heal is Q18's, the rest neither's.
r59 is kept out by reading both in pulls without a failed mark as well. The ten base phase 3s with no replayed press (A 5,
B 1, C 4; 9 killed) are easy pulls, no control.

**Next window** (base: all 60 pulls of window 98; `--burnmelee`, `--saves`).

| | A | B | C |
|---|---|---|---|
| Q18: melee on Guardians in the `heal` row (89, 89, 87%) | under 10% | under 10% | under 10% |
| Yogg's fall there (0.178, 0.165, 0.161%/s) | 0.25 | 0.23 | 0.24 |
| Weight on the tanks there (98, 107, 94; +17% at most) | under 115 | under 125 | under 110 |
| Pulls losing a tank from 12% to the end (11 of 17, 13 of 15, 11 of 20) | as now | as now | as now |
| Yogg at that first death (4.7, 4.5, 5.6%) | 3.7 | 3.5 | 4.5 |
| Q19: danger seconds with a save running (24, 32, 28%) | 70% | 90% | 85% |
| Saves spent in danger a phase 3 (none) | 2.0 | 2.2 | 2.0 |
| First tank lost before 13% (4 of 20, 5 of 18, 0 of 20) | 3-4 | 1-2 | 0 |
| Cooling at 13% (0.9, 1.3, 1.7) | 2.7 | 3.1 | 3.7 |
| Cover from 13% (47, 84, 56%) | 31+ | 75+ | 38+ |

Kills from r60 alone: Q18 one or two in B, one in C; Q19 two or three in B, none in A or C. A hangs on r59.

**Back out Q18** if the `heal` row gains under half (under 0.21%/s over all three designs), or if its tank deaths eat it:
Yogg at the first tank death from 12% (Q19's deaths left out) is not lower than 4.7% at the median while the crossings
losing a tank there rise above 35 of 52, or the first death comes before +30 s (+36). Its gain in Yogg's health is the
`heal` row's %/s over 0.168 times its seconds, per pull.

**Back out Q19** if B still loses its first tank before 13% in 3 or more of 18, or over 3 saves a phase 3 go in danger, or
the deaths it causes (from 12%, `spent in danger`, `running none`) outnumber the first tanks it keeps (9 of 58 lost before
13% now), or the cover from 13% ends under A 25, B 70, C 32%. If B gains and A or C pay, the step in between is a
question: the tank's own buttons only (replayed: danger covered A 49, B 84, C 68%; the end pays 7, 5, 12 points; B's
gain is mostly its warrior's Shield Wall and Last Stand).

**Not touched.** r59; before 12% melee still take healed Guardians. No bug besides showed in what these two rules read.

## Round 61 (2026-11-30, window 101 on build bbdbd8b0e: round 59, 63 valid pulls; round 60 merged and not pulled, not judged)

**Data.** Both window 101 reports, window 98's, all 123 traces through the reader; scratch over them: who was dead at each
wave and at phase 3, each wave's damage seconds, Reprisal holds, entries and Sanity, every nova and its gap, bars against
each bot's best.

**Deaths (63 pulls).** Guardian melee 665, Shadow Nova 66, Death Ray 19, Dark Volley 16 (one pull), Drain Life 14, Lunatic
Gaze 64164 10 and 64168 6, Sara's Blessing 8, Draining Poison 2, Deafening Roar 2, others 3 or fewer.

**Stop rules.** Not polished: A 16, B 8, C 15 of 20. Not stuck: r57 took the four waves on, these are other causes.

**Verdict on r59: fixed in A and B, working in C, kept.** Failed marks 9 of 599 (20 of 567; wanted under 10), in 2, 2 and 4
pulls (9, 6, 3; wanted under 5, 4, 3), 8 of the 9 at beacon 4. Marks whose dragger lived: 7 of 592 failed (20 of 549).
Hunters 5 of 106 shots (13 of 98; wanted under 5%), their shots reaching 3+ others 12 of 105 (27 of 119), `late` 8 (32),
first walk after the taunt another node's 0 of 555 (66 of 483). Missed: draggers killed before the first tank death 17 of
637 claims (11 of 592; DKs on 70%+ marks 7 of 12). Three-wave pulls without a failed mark: A 13 of 14, B 9 of 13, C 14 of 17.

**What decides: the dead at phase 3** (State), and behind them the four waves.

**The four-wave pulls** (A uld10 twice, uld25 twice, uld19; B uld5, 14, 17, 20, 23, 29; C none; 2 killed). The Brain stood at
30.2, 30.8, 31.6, 32.7, 32.8, 32.8, 33.0, 34.4, 36.1, 36.6 and 41.6 after wave 3. Six of the 11 had a door 5 s or more late
(4-10% of the Brain each), the other five few melee or a low pace (6.9-8.9% per 100 damage seconds against 9.5).

1. **Reprisal holds**: 5 of the 10 doors 4 s or more late had 34-99 s of them (10 s in a wave on time). The room healer
   spent 44% of the time a held mate stood in its reach walking to its station, which moves with every tentacle's death; the walk cut its
   Penance and failed 189 of 530 reprisal heals (uld5 603_5 w3: healer walking +6.6 to +12.8, again +13.9; a warrior held
   at 37% from +14.2 to the door at +30.8).
2. **A ranged trading steps with itself**: the facing walk put it beside its tentacle, `flee` walked it 5 yd off, every
   0.5 s for 9-18 s without a hit (uld19 603_20 w3: the priest's tentacle first hit at +21.7; uld10 603_57 w2; uld8 603_48).
3. **Melee missing from wave 3**: in 5.3-5.6 of nine in these pulls (6.5-7.8). 81 of the 152 left up stood at 50-59 Sanity;
   a trip now costs a median 10-12, 50 or more in 8 of 2810. Dead 22. r57 left the line for the well trips it adds in phase
   3: 9 s a melee, 0.1% of Yogg.
4. **Bots left at the door**: `YoggSaronInPhase1Approach` ended at 90 yd, bots walking back as Sara started (something before
   the pull, not recorded) stood at 103 yd until the handover: eight melee and a tank (uld5 603_53, the 3:28 wipe), six
   (uld25 603_59, four waves).

Kings missing on melee classes (State, shared) and the dead are the rest of B's.

**Built** (Yogg-only; 10 and 25; any Keepers; the same with a player, who only takes a portal or a tentacle).

- Door radius 120 yd. `flee` off below for all but hunters; ranged facing spots 3 yd (hunters 8) off the tentacle.
- The healer station waits while `YoggSaronReprisalHealTarget` answers, and the reprisal heal stops a walk to cast.
- Bench line 50 (60 before) once the Brain is at 60% or less; earlier waves keep 60, or who is sent sits out the last one.
- Reader, tests: `--cycles` `melee left up`, `--brain` `healer on foot` and `flee below`, `--room` `blessings cast after the
  pull`. Left as they are: the hold lines (40 and 70%), the stage wait, the handover's 6 s nova gap (Tried).

pb-check green.

**Next window** (it runs r60 too, which acts in phase 3 only; r61 only before it. Base: window 101's 62 phase 3s).

| | A | B | C |
|---|---|---|---|
| Pulls in four waves (5, 6, 0) | under 3 | under 4 | 0 |
| Melee in wave 3 (6.8, 5.5, 7.4) | 8.0 | 6.7 | 8.3 |
| Reprisal hold seconds a wave (10.9, 13.7, 11.8) | 8 | 10 | 9 |
| `healer on foot` (46, 38, 48%) | 15% | 15% | 15% |
| Pulls with 5+ `flee` trades (3, 2, 0) | 0 | 0 | 0 |
| Pulls with a role's last bot inside after 0:30, or never (`--room`; 1, 1, 0) | 0 | 0 | 0 |

Guards: raiders Insane before phase 3 (0 in 62), melee on a `low` well walk in phase 3 (5.0, 4.0, 6.1 a pull, +1.5 at most),
deaths below to Grim Reprisal or a skull's gaze (6; 4 in window 98), hunters' tentacles unhit. **Back out the bench line** if two raiders go Insane below or
the well walks rise by 2 or more; **the healer's part** if those deaths pass 10.

**Q20.** A pull is mostly won or lost by how many raiders are alive when phase 3 starts. In window 101, 37 of 44 pulls with
nobody dead at that moment were kills, 5 of 18 with somebody dead. Design B has dead raiders there in 9 of 21 pulls, A in 3
of 20, C in 6 of 21. Two changes to the plan would keep more of them:

- (a) **The bear tank battle rezzes.** In B and C one of the two tanks is a bear druid. It can battle rez, but our rule
  keeps a tank in its form, so its Rebirth is never used. In phase 2, when no Guardian or Crusher is on it, it would leave
  its form once, rez a dead raider and go back (about 5 s). A has three druids who rez, C two, B one.
- (b) **The melee stay away from the Guardians after Sara dies.** For 18 s after her death, Yogg is not there yet and a
  killed Guardian counts for nothing. The melee damage dealers still stand with the tanks' Guardians, and every dying
  Guardian's explosion hits them all: 29 melee died that way in window 101 (A 6, B 11, C 12), 17 in window 98. They would
  walk to the ranged group's spot, 25 yd from the tanks, until phase 2 starts. The tanks and the ranged finish the
  Guardians. The cost is 24 s without melee damage on them, and a Guardian that runs after a melee would explode there.
- (c) Both. (d) Neither.

Recommended: (c). Each gives a dead raider back or keeps one alive at little cost, and each has its own count to read.

## Round 62 (2026-11-30, window 103 on build a0cdbd3fe: round 60, 63 valid pulls; round 61 merged and not pulled, not judged)

**Data.** Both window 103 reports, window 101's and 98's, all 186 traces through `--saves`, `--burnmelee`, `--burn`,
`--phase3`, `--cycles`, `--rez`; scratch over 101 and 103: every Guardian from Sara's death on, its victim and where it
died, the roster's damage in that window, each body to phase 3 against the bear's free seconds, Fervor on tanks.

**Deaths (63 pulls).** Guardian melee 792, Shadow Nova 64, Sara's Blessing 5, Death Ray 5, Lunatic Gaze 64164 5, 64168 3,
Drain Life 2, Brain Link 2, Squeeze 2, others 1.

**Stop rules.** Not polished: A 16, B 10, C 13 of 20. Not stuck.

**Verdict on Q18: stays** (no back-out met). Read in pulls without a failed mark too: 0.271%/s, first deaths +32.6 s.

| | A | B | C | back-out |
|---|---|---|---|---|
| Melee on Guardians in a heal (89, 89, 87%) | 1 | 1 | 1 | |
| Yogg's fall there (0.178, 0.165, 0.161%/s) | 0.268 | 0.261 | 0.271 | under 0.21: no |
| Weight on the tanks there (98, 107, 94) | 99 | 96 | 97 | |
| Crossings losing a tank (11 of 17, 13 of 15, 11 of 20) | 7 of 21 | 14 of 19 | 10 of 21 | over 35 of 52: no, 31 of 61 |
| First death without Q19's: after 12% (33, 36, 42 s) | 40 (3) | 33 (7) | 29 (3) | before +30 s: no, 32.6 |
| Yogg then (4.7, 4.5, 5.6%) | 3.0 | 4.9 | 5.7 | 4.9, over 4.7, so it only counts with one of the two above |

Worth 1.3% of Yogg a pull (1.1 expected). It stands 2.6 s from its line: if the first tank still dies before +30 s with Q19
out, it is a question. Window 101, without it, reads +47 s and 3.2%.

**Verdict on Q19: out** (two of its four back-outs met).

| | A | B | C | back-out |
|---|---|---|---|---|
| First tank lost before 13% (98: 4 of 20, 5 of 18, 0 of 20; 101: 1, 9, 1) | 0 of 21 | 4 of 21 | 2 of 21 | B 3 of 18: met |
| Saves in danger a phase 3 | 1.0 | 2.5 | 1.7 | over 3: no |
| First deaths from 12% bare with one spent | 4 | 7 | 7 | 18 against 4-5 first tanks kept: met |
| Danger seconds under a save (24, 32, 28%) | 65 | 78 | 79 | |
| Cover from 13% (47, 84, 56%) | 47 | 76 | 68 | under 25, 70, 32: no |

B's fewer losses before 13% are its fewer bodies (7, 23 in 101): with nobody dead 2 of 15 against 2 of 12, all designs 4 of
54 against 7 of 84. Pulls with 3+ danger presses: 5 of 17 killed, with none 17 of 19. Own buttons only would not help: 14
of the 18 had one spent. C paid: 12 of 17 clean pulls killed against 12 of 13. No question.

**Built** (Yogg-only; 10 and 25; any Keepers; the same with a player, who only counts as a raider to rez or a tank to
leave to the tanks' rules).

- Q19's code out (r58's and r59's rules as before).
- **Q20 (b)**: from Sara's death to 6 s past the ring a melee's walk goes to the ranged spot (25.0 yd from the tanks, 21.5
  from the stack, the walk 3 s, the first nova at +3.6 s or later); it drops a booked walk. Chased (a Guardian on it
  within 20 yd): to the tanks' anchor until a tank has it (taunts reach 30 yd). On the band it dodges a low loose
  Guardian like the back line. Back: released as before 6 s past the ring; the chord to the anchor clears the ring.
- **Q20 (a)**: `YoggSaronTankRebirthCorpse`, `ACTION_RAID + 0.5`. Free: no Guardian or Crusher has it as victim, none
  within 11 yd; it can pay Rebirth and the form. First a tank, then a healer, melee, ranged; nearest. Two bears: one out
  of form at a time, the second goes on to the next body. A feral in the raid keeps r47's rule; a rez on the way is
  skipped by both. 2 s cast, then Dire Bear Form at `ACTION_RAID + 4.5`; a cut cast again after 15 s, three tries a
  pull (review: they had counted per instance).
- **Bug**: all 4 of 239 handover novas within 17 yd of the ranged spot went off behind a tank running with Sara's Fervor
  (uld20 603_20, uld29 603_31, uld4 603_1: 23 back-line hits); its run in the window now ends 25 yd off the spot, and
  (review) so does a chased melee's, which r62 sends to the anchor.
- Reader, tests: `--phases` `novas on the melee`, `Guardians on a melee`, tanks and melee against their own spots;
  `--rez` `bear tank`. `yogg.handover` `away` / `lead`, `yogg.tankrez`.

pb-check green.

**Next window** (r61 and r62 together; r61's own figures are in its table. Base: 101 and 103, 21 pulls each).

| | A | B | C |
|---|---|---|---|
| Pulls with bodies at phase 3 (3 and 1, 9 and 6, 6 and 2) | 2 | 4 | 2 |
| Bodies (6 and 1, 23 and 7, 8 and 2) | 2 | 7 | 3 |
| (b) Melee killed by novas to the ring, the reader's `to the ring` (base 6 and 9, 11 and 7, 12 and 8 counts Sara's own nova too, about 7 and 5 a window, out of reach) | 1 | 1 | 1 |
| (b) Melee at the ring from the ranged spot, median | under 3 yd | under 3 yd | under 3 yd |
| (b) Guardians alive at the ring (0.6 and 0.2, 0.4 and 0.2, 0.9 each) | 1.0 | 0.9 | 1.4 |
| (a) Pulls with a bear Rebirth (none; a chance in -, 14 and 10, 10 and 6, handover dead among them) | - | 4 | 2 |
| (a) Out of form per Rebirth | - | 3 s | 3 s |
| Kills | 16 | 12 | 14 |

Simulated on 101 and 103 with both, bodies left: B 12 and 2, C 4 and 1, A 5 and 1, without the Rebirths the handover's dead
no longer cost (A 10, B 12, C 15).

**Back out (b)** if 13 or more melee die to novas from Sara's death to the ring (24, 29), the back line loses 4 or more in
that window (0, 2), a bot tank dies in it or within 15 s of the ring twice (0), or leftovers after the ring kill 5 melee (0).
**Back out (a)** if a bear dies within 10 s of leaving its form twice, is out of it a median over 5 s, or a Rebirth comes
in under half the pulls whose `--rez` line reads 10 s or more. Guards: `--forms` time out of form in phases 1 and 3 (0),
Dark Volley hits in the window (0), the first wave's entries, first tank deaths from 12% (Q18).

## Round 63 (2026-12-05, window 107 on build 4d5cf030b: rounds 61 and 62 after the upstream merge, 60 valid pulls)

**Data.** `w107-yogg-saron.md`, `yoggphases107.txt`; the 60 traces and window 105's 61 (r61 alone, before the
merge) through `--phases`, `--rez`, `--burn`, `--burnmelee`, `--saves`, `--cycles`, `--forms`, `--phase3`,
`--brain`, `--room`, `--sanity`. Scratch over both: the pets' time on Yogg against his fall, each Corruptor at phase
3, curse uptime, Brain Link ticks below by pair and room, the Insane raiders' Sanity.

**Deaths (60 pulls).** Guardian melee 900 (the wipes), Shadow Nova 61, Lunatic Gaze 64164 15, Drain Life 8, Hand of
Sacrifice 6, others fewer. Insane below 5 in 2 pulls (0 in 105).

**Stop rules.** Not polished: clean A 8, B 9, C 9 of 20. Not stuck: the end's picks were the saves (r56) and melee
under 12% (r60); the far Corruptor was only Q11 (r43).

**Verdict on r62: fixed in all three** (105 is the base: r61 without r62).

| | A | B | C | wanted |
|---|---|---|---|---|
| (b) Melee killed by novas, Sara's death to the ring (Sara's own apart; 105: 5, 4, 11) | 0 | 2 | 0 | 1, 1, 1 |
| (b) Melee from the ranged spot at the ring, median (105: 25 yd) | 0.0 | 0.0 | 0.0 | under 3 yd |
| (b) Guardians alive at the ring (105: 0.75, 1.4, 1.5) | 1.55 | 1.1 | 1.9 | 1.0, 0.9, 1.4 |
| (a) Pulls with a bear Rebirth | - | 5 | 2 | -, 4, 2 |
| (a) Out of form per Rebirth | - | 1.6-1.9 s | 1.6-1.9 s | 3 s |
| Pulls with bodies at phase 3 (bodies) | 1 (3) | 5 (11) | 3 (3) | 2 (2), 4 (7), 2 (3) |

No back-out met: back line lost 1 in the window, no bot tank, melee dead within 60 s of the ring 1, 0, 1; Dark Volley
hits 0, no form exits in phases 1 and 3. B's bodies are uld26's two pulls (7; one four-wave, one 286 s phase 2). Q18
stays: first tank death from 12% at +30.7 s, over its +30 line. Q19 stays out: crossings killed 60% (103 67%, 105
81%, 106 64%), the drop at the merge build.

**Verdict on r61** (105 / 107; base window 101).

| | A | B | C | wanted |
|---|---|---|---|---|
| Pulls in four waves (5, 6, 0) | 5 / 4 | 5 / 5 | 1 / 2 | under 3, 4, 0 |
| Melee in wave 3 (6.8, 5.5, 7.4) | 7.8 / 7.5 | 7.1 / 6.6 | 8.4 / 8.5 | 8.0, 6.7, 8.3 |
| Reprisal hold seconds a wave (10.9, 13.7, 11.8) | 11.1 / 7.6 | 10.6 / 12.5 | 10.4 / 11.4 | 8, 10, 9 |
| `healer on foot` (46, 38, 48%) | 10 / 13% | 18 / 16% | 10 / 10% | 15% |
| Pulls with 5+ `flee` trades | 0 / 0 | 0 / 0 | 0 / 0 | 0 |
| Pulls with a role's last bot inside after 0:30 | 4 / 3 | 3 / 3 | 1 / 3 | 0 |

Healer and flee fixed; the bench line working; four waves and the walk-in not (a ranged bot enters at 0:46-0:49).
Guards: melee `low` well walks 6.2, 5.5, 6.9 (5.0, 4.0, 6.1; out at +2: no); deaths below to Reprisal or a gaze 3
(out over 10: no); Insane below 5 in 2 four-wave pulls: **the bench line's back-out is met**. Four were Brain Link
pairs drained to 0 below (Sanity before the trip: Ulecah 50, Ulecay 62 in uld27 603_28; Uldtaf 54, Uldtax 57 in
uld25 603_29), the fifth caught by Induce Madness 6.6 yd from the way out. Ulecay passed the old line 60 too and 105
ran the same line with none, so the drain is the cause: **kept with r63's fix**, re-armed below.

**Picked: the end** (22 of 27 wipes died after 12%; 17 of those in three waves). By +150 s 22 of 28 crossings were
killed, later 11 of 27. The one cause found that a bot rule decides: the pets on a full leftover Corruptor. Of the
three-wave pulls with nobody dead in 105 and 107, 9 had the pets on Yogg under 60% of the time to 12% (90%+: 12% at
+145 s, 51 of 59 killed); each opened phase 3 with a Corruptor at 79-100% holding the pets 58-89% of it, Yogg falling
0.106%/s (0.128). Seven stood 74-85 yd from the ranged spot (station reach 43.5) and lived 86-205 s: 12% at +171 to
+181 s, 2 killed (uld3 603_4: 81%, 84 yd, dead at +162 s, pets on Yogg 7%). The two within reach (20-24 yd): +153
and +156 s, both killed. Its curses barely land (Apathy on 0.05 raiders). The pets' ~6k/s is 0.010%/s of Yogg, half
the slower fall. Moving them is Q11 again: a question.

**Second, a bug: Brain Link pairs below** (independent, small). A pair linked before the click goes down together
and keeps the link; `YoggSaronBrainLinkTarget` walks no bot under z 300 and `YoggSaronTickIllusionShare` gave each
end its own tentacle or group. uld27 603_28: Ulecah and Ulecay in Icecrown 23-38 yd apart from 7:46 to 8:11, 24
ticks each, Sanity 46 → 0. Window 107: 454 ticks below (103: 126, 105: 296), Icecrown 167, Stormwind 165, Chamber
102, Brain 20; ten pairs with 10+ ticks, two with a healer.

**Built** (Yogg-only; 10 and 25; any Keepers; a player partner leads).

- `YoggSaronLinkedTentacle` (`YoggSaronIllusions.cpp`, share tick): a bot whose Brain Link partner is alive in its
  room takes only the partner's target (a healer partner: the tentacle nearest it); of two bots the lower GUID
  leads. Share `linked`; its own tentacle or group stays latched. `YoggSaronBrainLinkPartner` split out.
  Review: a leader with nothing left takes the partner's target too; `staged`, it sent the partner back to
  its own group.
- Reader `--phase2` `Brain Link below`; test `link_ticks_below`.

pb-check green.

**Next window.**

| | A | B | C |
|---|---|---|---|
| `Brain Link below` ticks (107: 454, 7.6 a pull) | under 2.5 a pull | under 2.5 | under 2.5 |
| Raiders with 10+ ticks below (20) | 0-2 | 0-2 | 0-2 |
| Insane below (5) | 0 | 0 | 0 |
| `linked` shares | 3+ | 3+ | 3+ |

**Back out r63** if waves with a `linked` share open their door 2 s or more later than the rest (`--cycles`) or
four-wave pulls pass 13. **Back out the bench line** if two raiders go Insane below in pulls without a link below.

**Q21. Pets and a far leftover Corruptor (Q11 asked again, now with kill counts).** Recommended: (a). Sometimes phase
3 starts with a nearly full Corruptor Tentacle from phase 2 standing 74-85 yd from the raid. The pets (about six, ~1k
damage a second each) then spend 86-205 s killing it, because Q11 (b) keeps them on it. In those pulls Yogg reaches
12% about 30 s later, and that time decides most wipes: 2 of 7 such pulls were kills, against 51 of 59 with the pets
on Yogg. The Corruptor itself costs little: its curses get dispelled.

- (a) Pets skip a Corruptor over 50% that stands outside the ranged station's reach (43.5 yd from the ranged spot)
  and hit Yogg; one in reach or under 50% they still kill. About 6k a second more on Yogg, half of his slower fall in
  those pulls.
- (b) Keep Q11 (b): pets kill any leftover Corruptor first.

## Round 64 (2026-12-05, window 108: round 63, 60 valid pulls)

**Data.** `w108-yogg-saron.md`; the 60 traces through `--phases`, `--cycles`, `--sanity`, `--burn`, `--rez`,
`--phase2`, `--phase3`, `--burnmelee`, `--saves`, window 107's 60 as the base. Scratch: Brain Link ticks below by
pair, door times of `linked` waves, the end by crossing time and pets on Yogg, each phase 3 Guardian's first victim
against its spawn and the casts before it, Starfall's casts and stars by target.

**Deaths (60 pulls).** Guardian melee 639 (the wipes), Shadow Nova 40 in 23 pulls, Death Ray 9, Curse of Doom 7,
Lunatic Gaze 7, Squeeze 5, Drain Life 5, Hand of Sacrifice 3. Insane below 0.

**Stop rules.** Not polished: clean A 14, B 10, C 10 of 20. Not stuck: a new root cause, not the end's saves (r56),
melee under 12% (r60) or the far Corruptor (Q21).

**Verdict on r63: fixed in B and C, working in A.**

| | A | B | C | wanted |
|---|---|---|---|---|
| `Brain Link below` ticks a pull (107) | 3.7 (6.3) | 0.9 (9.8) | 1.0 (6.6) | under 2.5 |
| Raiders with 10+ ticks below (107) | 4 (6) | 0 (8) | 0 (6) | 0-2 |
| Insane below (107: 5 in all) | 0 | 0 | 0 | 0 |
| `linked` shares | 19 | 8 | 15 | 3+ |

A's ticks: ranged pairs on one target 21-28 yd apart at cast range (uld25 Stormwind, uld7 Icecrown), a follower before
its leader has a target (uld25 Chamber 7:28), a healer partner walking off (uld1 Chamber), melee 28-31 yd apart round
the Brain (uld13). No back-out met: `linked` waves opened their door a median +20.1 s against +19.7 (A 21.3 / 19.6,
B 20.0 / 19.7, C 19.9 / 19.6); four-wave pulls 6 (A 3, B 2, C 1; 107: 11); no Insane below, so the bench line stays.

**The end, not picked.** 15 wipes, 13 past 12%. Pets under 60% on Yogg (Q21): uld1 A, uld5 B, uld20 B, uld29 B, uld3
C. Crossed by +150 s, tanks dead at +22-39 s: uld25 A, uld12 C twice, uld15 C, uld21 C. Others: uld16 A, uld2 B (a
tank before 12%), uld23 B. Its bot-rule cause is Q21, still with the user; nothing built for it.

**Picked: stasis releases** (independent, small). A fresh Guardian is rooted 4 s; a hit ends that
(`JustEngagedWith` → `EngageFromStasis`, `boss_yoggsaron.cpp:2018`, `SetInCombatWithZone`) and it swings at the
hitter, a non-tank dying in one swing. 108: 1039 phase 3 Guardians seen from their spawn, 29 woken onto a non-tank (A
12, B 10, C 7) killing 14 (A 1, B 8, C 5); 107: 34, killing 22. By the cast: Starfall 7, a Felguard's Cleave 6,
Thunderstorm 4, Deep Wounds 2, one each of Heroic Strike, Blade Twisting, Sinister Strike, Explosive Shot, Holy
Vengeance, Fire Shield, Thunderstomp, none 3. uld9 C 603_11 9:53: Ulddan's Thunderstorm woke one, 3 died; uld17 B
603_18 +156.8 s: Uldlas's Starfall, Uldlas and Uldlav died.

Root cause: `YoggSaronPhase3AreaMultiplier` (`YoggSaronMultipliers.cpp`) held only its named list, and measured only
round the target. Thunderstorm, Divine Storm, Whirlwind and Bladestorm centre on the caster, and Starfall passed
nothing: its spell is a self aura whose trigger 53198 hits 2 random enemies within 30 yd of the caster each second for
10 s, from a ranged spot on the spawn ring. Of 106 Starfalls in phase 3 only 4 had an untanked Guardian within 34 yd at
the cast, so a cast-time test misses the next spawn; its stars hit Guardians 1711 times and Yogg 312 (~5 a pull).

**Built** (Yogg-only; 10 and 25; any Keepers; a player is never held).

- `YoggSaronPhase3AreaMultiplier`, before the worth count: a non-tank's `HitsNeighbours` action, named-list action or
  periodic trigger hitting enemies holds while a Guardian the threat gate refuses stands within its reach (largest
  effect radius, the trigger's included, else 8 yd, plus the Guardian's 4; round the caster for caster and cone
  targets, else the target). A lasting area also holds while that reach touches the spawn ring
  (`…_GUARDIAN_SPAWN_MIN_RANGE` 38): Starfall is off at the ranged spot, Bladestorm at the melee spot is not.
  `yogg.p3reach` `<action> fresh <guid>` / `<action> spawn`. Pets are not covered. Review: a periodic trigger
  counts only if its spell has a radius, so Arcane Missiles' single-target one is not held.
- Reader `--phase3` `stasis releases`; test `stasis_release`. Boss doc: the hold, Starfall's targeting corrected.

pb-check green.

**Next window.**

| | A | B | C |
|---|---|---|---|
| `stasis releases` (108: 12, 10, 7) | under 8 | under 7 | under 5 |
| Raiders those killed (1, 8, 5) | 0-1 | under 4 | under 3 |
| Starfall and Thunderstorm among the causes (11) | 0-1 in all | | |
| `yogg.p3reach` | `starfall spawn` with a balance druid | | |
| r63: Brain Link ticks a pull, Insane below | under 2.5, 0 | under 2.5, 0 | under 2.5, 0 |

**Back out r64** if the median crossing with pets on Yogg comes 5 s or more later in a design (145.9, 154.0, 143.4)
or kills fall under 40 (45).

## Round 65 (2026-12-05, builds the user's Q21 answer; r64 merged, window 109 runs it, not judged)

**Data.** `w108-yogg-saron.md` (r63, judged in r64); its 60 traces through `--phase3` with the widened
`phase 2 leftovers`.

**Stop rules.** Not checked: the newest report is window 108's, already judged in r64. **Verdict on r64: unread.**

**Picked: Q21 (a)** (user, 2026-12-05): pets skip a leftover Corruptor over 50% outside the ranged station's reach
(43.5 yd from the ranged spot) and hit Yogg; one in reach or under 50% they still kill first.

**Window 108 by that rule.** 17 pulls opened phase 3 with such a Corruptor. 11 change: the pets spent 53-99% of their
time to 12% on it, 69-81 yd out, and it died at +99 to +160 s; 12% came at a median +162 s (A 176, B 158, C 160)
against +147 for the other 47 (A 146, B 153.5, C 143), 6 of 11 killed against 39 of 47. They are A uld13 603_16, uld1
603_4 1796473644 (wipe); B uld8 603_9, uld5 603_8 1796474319 (wipe), uld29 603_30 1796473685 (wipe), uld20 603_21
1796473674 (wipe); C uld3 603_3, uld21 603_23 1796474351, uld3 603_159 (wipe), uld9 603_169, uld24 603_177. The other
6 do not: r41's lane rule already sent the pets off (uld13 603_158, uld26 603_170, uld19 603_173: Yogg 98-100%), the
pets never took it (uld12 603_14 1796474357: Yogg 98%), or in-reach Corruptors held them and 12% never came (uld5
603_8 1796473645, uld20 603_21 1796474408). Still killed by the answer: full ones in reach (uld4 603_5 100% at 25 yd,
dead +51.5 s; uld2 603_165 99.5% at 24 yd, +47.1 s) and far ones under 50% (uld4 603_156 48.5% at 76 yd, pets 35%,
+57.6 s; uld18 603_20 46.4%; uld21 1796474351's second, 36.3%).

**Reader miss found and fixed.** `phase 2 leftovers` needed a sample before phase 3 opened, so uld20 1796473674's far
full Corruptor (first sampled +0.1 s, pets 99% on it) was missing: the lead in State.

**Built** (Yogg-only; 10 and 25; normal and hard mode; any Keepers but Thorim; a player's pets are never commanded).

- `PetLeftoverSpent` (`YoggSaronPhase3.cpp`): a leftover the ranged station does not reach (15 + `SpellDistance`)
  and holding nobody is spent when it is a Corruptor over `ULDUAR_YOGG_SARON_PET_FAR_CORRUPTOR_PCT` (50), beside
  r41's lane rule (over 40%, a staged heal reaches it). So `YoggSaronPhase3PetLeftover` skips it, the guard sends a
  pet on it to Yogg (`yogg.petguard` `yogg`; with a swinging Crusher at his back, the owner's target or follow,
  `spent`), and `YoggSaronPetFallbackTarget` skips it. Pushed under 50% by anyone else, it is a pet target again.
  Owners never take it (phase 3 ranged only in station reach, melee none). With Thorim nothing changes: the spent
  rule and the Yogg send are both off there.
- Reader `--phase3` `phase 2 leftovers`: keeps a tentacle first sampled after phase 3 opens, and prints each one's
  distance from the ranged spot and `out of reach over 50%: pets skip it`. Tests `phase3_leftovers_…`,
  `pet_skips_far_…`.
- Boss doc: the spent rule's two cases.

pb-check green.

**Next window** (r64 and r65 together; r64's table in history stands).

| | A | B | C |
|---|---|---|---|
| Pulls with `pets skip it` in `phase 2 leftovers` (108: 2, 4, 5 changed) | read | read | read |
| `pet-s on it` in those, both columns | under 15 | under 15 | under 15 |
| Proper pets on Yogg to 12% in those (108: 1-47%) | 90%+ | 90%+ | 90%+ |
| 12% in those, median, pooled (108: +162 s; the rest +147) | within 5 s of the rest | | |
| Kills in those, pooled (108: 6 of 11; the rest 39 of 47) | near the rest's share | | |

**Back out r65** if the Corruptor's spells (Curse of Doom 64157, Black Plague 64153, Draining Poison 64152, Apathy
64156; one every 2 s on a random raider within 200 yd) kill 3 or more raiders after phase 3 opens across the window.

## Round 66 (2026-12-05, window 110 on build 925622771: r65, 60 valid pulls; window 109 on 8098ec469: r64, 60)

**Data.** `w110-yogg-saron.md`, `w109-yogg-saron.md`; all 120 traces through `--phase3`, `--burn`, `--phases`,
`--phase2`, `--sanity`, `--saves` on uld2 B; scratch per-bot damage to Yogg, taunt targets around fresh kills.

**Deaths** (110 / 109). Phase 1 46 / 29 (Shadow Nova 44 / 24); phase 2 21 / 21 (Death Ray 11); phase 3 before the
first tank death 96 / 86 (Guardian melee 87; ranged 44, melee 36, healers 16), after it 569 / 610 (B 304). First
deaths and per pull in the reports.

**Stop rules.** Not polished: clean 13/6/13 of 20, needs 16. Not stuck: no failure picked three rounds running.

**Verdict on r64: working in all.** `stasis releases` A/B/C 109 8/12/5, 110 4/7/6 (108: 12/10/7; wanted under
8/7/5); raiders those killed 0/0/1, 2/1/3 (1/8/5; wanted 0-1/under 4/under 3); Starfall and Thunderstorm among the
causes 1, 3 (11); `starfall spawn` notes present. r63's row: Brain Link ticks below a pull 109 2.1/1.0/3.4, 110
0.8/2.8/0.4 (pooled under 2.5), one Insane (109 uld12 C, drained). Back-out not met: kills 41, 49 (floor 40); median
crossing with pets on Yogg 109 142.2/150.3/144.5, 110 145.1/158.4/142.8 against 145.9/154.0/143.4 (B +4.4 under 5).

**Verdict on r65: fixed in A and B, C one pull.** 8 pulls opened phase 3 with a Corruptor over 50% out of reach
(68-84 yd), all `pets skip it`, `pet-s on it` 0-7 from proper pets (the 91-175 readings are treants, mirror images,
shadowfiends). A p16 uld22, p23 uld25, p44 uld1: 12% at +159.6, 144.1, 144.8, all killed. B p7 uld8, p29 uld20, p51
uld26: +158.4, 161.6, 169.4 (B's median 158.4), killed; p28 uld20 wiped short of 12%. C p36 uld9: the pets 99% on an
in-reach Corruptor a beacon healed (Q11 (b)), wiped. Proper pets 90-100% on Yogg to 12% in the six that crossed (109:
9 pulls under 60%, 5-61%; 110: 1, B p35 51%). 12% median +159.0 against +146.5 for the rest (109: 173.4 held; 108:
162); kills 6 of 8 against 43 of 52. **Back-out numerically met**: Corruptor spells killed 7 after phase 3 opened,
all in p28 (603_19_1796485855): 10 dead and 12 leftovers at 8:07, 6 Corruptors, the pets on an in-reach 91% one (the
old rule had them on a 58% one 80 yd out); neither rule clears those spells by +65 s, so r65 is kept.

**Top failure, not picked: the end** (569). Tanks die +33-44 s after 12%, saves fire as built (`--saves` uld2), and
B's late crossing is its roster's thinner pet and DoT damage, no idle bot: no bug to fix; Q9 (a) asks a new tactic
as a question, and none is ready that keeps Q13 (a)'s 12% line.

**Picked: fresh spawns killing during beacon returns** (a target order, so Q22). Of 168 phase 3 Guardian kills on
non-tanks before the first tank death, 116 came from Guardians 12 s old or younger, 55 of them 10-20 s after a beacon
cast. New `--phase3` line `spawns at returns`, both windows: 310 spawns woke −1 to +6 s from a tank's return taunt and
53 of them killed 56 raiders within 12 s (17%; A 22 of 108, B 10 of 112, C 21 of 90; healers 18, melee 21, ranged
17); the other 1733 spawns 57 (3.3%), 60 raiders. Draggers a Guardian killed within 12 s of their release, up to the
first tank death: 13 of 1148 (A 7, B 6, C 0). Window 110: of 66 fresh kills, 52 came after a tank's taunt on the
killer, 14 with none. At those killers' swings no bot tank had a taunt ready in 53 of 59 (other spawns 34 of 59);
each bot tank's last taunt in the 8 s before the kill was a return in 79 of 112 (6 of 120). Root cause:
`ControlPhaseThree`'s loose sort (`YoggSaronActions.cpp` ~1745) orders by `YoggSaronLooseGuardianTier`
(`YoggSaronBeacon.cpp` 716): tier 0 a released mark on its dragger for `ULDUAR_YOGG_SARON_BEACON_RETURN_MS` (8 s),
tier 1 the rest, chain taunts included. The spawn's first taunt (often Righteous Defense at +4.0 s, 15-27 yd) fades
in 3 s short of the tank while both tanks' taunts went to returns. uld16 A 603_95_1796487070: Uldkaj died at +155 s
to a spawn no tank taunted while Uldkaa (Righteous Defense, Hand of Reckoning) and Uldkam (Dark Command) took back
66-128 s old marks from melee draggers.

**Q22 (Q6 again, dropped in r34 until a window showed it).** When both tanks' taunts are wanted at once, which goes
first: a healed mark coming back off its dragger, or a fresh Guardian just out of stasis? Since r34 every return goes
first for 8 s after the release; before it, sorted by health, fresh spawns won and paladin and DK draggers waited
~8 s for a tank and died to their healed mark. Now spawns waking at a return kill in 17% against 3.3%, about one
raider a pull before the tanks fall, while draggers die after 1.1% of releases.
- (a) Leave it: returns first.
- (b) Return a healed mark only while the other tank keeps a taunt ready, or a paladin returns with Righteous Defense
  on the dragger and keeps Hand of Reckoning; the second return waits for a taunt (8 s at most).
- (c) A fresh Guardian on a raider ranks with the returns (tier 0), nearest first.
- **Recommended: (b).** One taunt stays free for the spawn, returns stay first when a taunt is spare, and only a
  second return waits, its dragger keeping Q16 (a)'s save.

**Built.** Reader `--phase3` `spawns at returns` (`return_taunt_times`, `spawns_at_returns`, `draggers_killed`;
tests), boss doc reader paragraph. No bot change.

**Next window.** On this build, r64's and r65's tables hold. Once Q22 (b) is built:

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers among those spawns (109-110: 20%, 9%, 23%) | under 8% | under 6% | under 8% |
| Draggers killed within 12 s of release (7, 6, 0 of 390, 396, 362) | under 2% | under 2% | under 2% |
| Phase 3 deaths before the first tank death, a pull (110: 1.65, 1.75, 1.4; 109: 2.05, 1.0, 1.25) | under 1.4 | under 1.4 | under 1.2 |

**Back out Q22 (b)** if draggers killed within 12 s of release pass 3% in a design or kills fall under 41.

## Round 67 (2026-12-05, builds the user's Q22 answer; no pulls since window 110, r66 changed only the reader)

**Data.** No new pulls; `w110-yogg-saron.md`. Windows 109-110's 120 traces through a scratch replay of each
release-matched return taunt and each beacon wave's first release against the tanks' class taunt casts (Taunt, Hand of
Reckoning, Dark Command, Growl and Righteous Defense all cool 8 s in the DBC).

**Stop rules.** Not polished (window 110: clean 13/6/13 of 20). Not stuck: a user answer. **Verdicts:** none due;
r64 and r65 stand as judged in r66.

**Q22 (b) built.**

- `ReturnMark` (`YoggSaronActions.cpp`), from `ControlPhaseThree`'s loose loop for a tier 0 mark off a tank, asks
  `YoggSaronReturnWait::WayOf` (new pure header, native test `yogg_return_wait_test.cpp`): `Any` while another tank in
  the room, not staged or dragging, has its class taunt ready (`YoggSaronOtherTankTauntReady`;
  `YoggSaronClassTauntReady` split out of `YoggSaronTankTauntReady`) or once the wait is over; `Defense` for a paladin
  whose Hand of Reckoning is ready; else `Hold`. A paladin tries Righteous Defense on the dragger first either way,
  keeping Hand of Reckoning. `Hold` (and a failed `Defense`) stamps `BeaconReturn::heldMs` once
  (`HoldYoggSaronBeaconReturn`, `yogg.returnhold` `wait` on the dragger).
- The wait is 8 s from that stamp, then any taunt returns it; the return stays tier 0 (`Open`) 8 s from the release
  or 16 s from the stamp, so it is still first after the wait. A spent taunt is back within the cap unless its tank
  died, is controlled, or spent it again on a spawn meanwhile.
- The waiting dragger keeps Q16 (a)'s save: `YoggSaronPullsMark` counts a bot with a held return whose mark is still
  on it, so `YoggSaronDraggerSaveOpen` passes class saves and the drag node. `YoggSaronBeaconReturning` (bear form,
  Hand of Sacrifice and roar holds, the return walk) covers the wait too.
- Unchanged: tiers 1 and 2, the swap deferral and shed passes (they skip tier 0), the lighter-pile hand-off, human
  draggers (no return entry, tier 1 as before). `ULDUAR_YOGG_SARON_BEACON_RETURN_MS` became `RETURN_MS` in the header.
- Reader: `return_wait` / `return_end`; `return_taunt_times`, `drag_spans` (swap sheds) and `drag_stage` (`--saves`
  `dragger after its heal`) run a held return to 16 s past its wait; new `--phase3` `held returns` (`held_returns`):
  waits, median and max to the first tank taunt off the dragger, those at the 8 s cap, never taken, draggers dead
  first. Tests; boss doc paragraph, probe table and reader text.

**What the replay expects (r65 code, up to the first tank death).** The other tank's class taunt was cooling at 210 of
274 return taunts in A, 273 of 327 in B, 203 of 272 in C (paladin returns by Righteous Defense with Hand of Reckoning
ready A 11, C 11; with Righteous Defense first, 28 and 26 more pass). At a wave's first release both tanks had theirs
ready in 32, 35, 34 of 139, 138, 126 waves, one in 81, 66, 68, none in 26, 37, 24; the cooling tank's last taunt was
mostly off a raider (59, 67, 48) or a tank (38, 36, 30). So most returns wait, not only a second one: a median ~5 s
until the other's taunt is back, longer when a tank spends its free one on a spawn, capped at 8 s. B (warrior and
bear, no paladin) waits most.

**Next window** (on r67's build).

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers among those spawns (109-110: 20%, 9%, 23%) | under 8% | under 6% | under 8% |
| Draggers killed within 12 s of release (109-110: 7, 6, 0 of 390, 396, 362) | under 2% | under 2% | under 2% |
| Phase 3 deaths before the first tank death, a pull (110: 1.65, 1.75, 1.4; 109: 2.05, 1.0, 1.25) | under 1.4 | under 1.4 | under 1.2 |
| `held returns`, share of return taunts (replay 77%, 83%, 75%), median wait | read | read | read |
| `held returns` draggers dead before their return | under 2% of waits | under 2% | under 2% |

**Back out Q22 (b)** if draggers killed within 12 s of release pass 3% in a design or kills fall under 41 (109: 41,
110: 49).

## Round 68 (2026-12-05, window 118 on build 4bb675a19: r67, 60 valid pulls)

**Data.** `w118-yogg-saron.md`; all 60 traces through `--phase3`, `--saves` on the early collapses (uld2 p60, uld17
p54, uld21 p58). Scratch: per-pull return figures, phase 3 deaths before the first tank death by cause, tank taunts
inside held waits by their `yogg.tankhold` note, Guardian flips tank → raider after a taunt, ranged `dealt` steps.

**Deaths** (653): Guardian melee 592, Shadow Nova 28, Drain Life 9, Death Ray 8, Lunatic Gaze 7, Crush 3, Squeeze 2,
other 4. Before phase 3 46; phase 3 before the first tank death 86 (A 36, B 27, C 23); after it 521. 15 wipes, all the
end race but three early tank collapses (B +39 s with every save ready, +66 s; C +102 s).

**Stop rules.** Not polished (clean 14/11/13 of 20, 16 needed). Not stuck: a new failure.

**Verdict on r67, Q22 (b)** (targets in brackets):

| | A | B | C |
|---|---|---|---|
| `spawns at returns` killers (109-110: 20, 9, 23%) | 10 of 69, 14.5% [8] | 3 of 63, 4.8% [6] | 5 of 58, 8.6% [8] |
| Draggers killed within 12 s of release [2%] | 3 of 199, 1.5% | 3 of 183, 1.6% | 4 of 180, 2.2% |
| Phase 3 deaths before the first tank death a pull | 1.80 [1.4] | 1.35 [1.4] | 1.15 [1.2] |
| `held returns` of releases / of return taunts; median wait | 46 / 65%; 4.3 s | 55 / 73%; 5.4 s | 48 / 68%; 4.4 s |
| at the 8 s cap; never taken | 11; 19 | 29; 9 | 16; 18 |
| Draggers dead before their return [2% of waits] | 5 of 91, 5.5% | 3 of 101, 3.0% | 5 of 87, 5.7% |

No back-out condition (worst 2.2% under 3%; kills 45, 41+): kept, nothing reverted. By its mechanic working in A,
fixed in B, working in C. Its cost runs over target: of the 13 waiting draggers dead, 10 died within 7 s of the
stamp; uld19 A p55 lost two DK draggers 9.1 and 10.9 s in while both tanks (6-10 Guardians, 28-42%)
traded swap taunts (`tankswap take` +4.8, +8.1 s). Tank taunts inside waits: loose 186, other returns 90, swaps 76,
chains 34; past the cap swaps 24 (9, 2, 13), the swap pass running before the loose loop: a lead, 1 death.

**Picked: taunt takeovers.** A Guardian that left a tank for a raider within 6 s of a tank's taunt on it killed 31
raiders within 4 s, 23 of them (A 10, B 9, C 4) after non-tanks had hit it since the taunt, most victims ranged. The
taunts came from a median 36, 30, 36 yd and the taunting tank cast nothing at it before the flip in 64 of 98, 48 of
112, 57 of 78 flips. uld29 B `603_79_…1796505392`: a Guardian born +35.3 s, Growl by Uleeab at 0.1 s, Taunt by Uleeaa
at 2.1 s (rooted 7.5 yd off him, his first hit 7.0 s); nine ranged open at 5.1-6.9 s (Lightning Bolt, Frostbolt,
Arcane Blast, Corruption, Explosive Shot); Uleeaq dies at 7.1 s. uld28 A `603_29_…1796504682`: Hand of Reckoning from
26.4 yd at 1.7 s, Uledaw's Wrath at 2.0, 3.1, 4.2 s, Fire Blast, Lightning Bolt; flip to Uledaw at 4.7 s, dead at 4.8;
Uledaa never hit it.

Root cause: `YoggSaronGuardianThreatAllows` (`YoggSaronTanks.cpp` ~491) let a non-tank start while its threat was
under 0.8 of the tank's. A taunt sets the taunter to the top threat (`MatchUnitThreatToHighestThreat`,
`ThreatManager.cpp:532`), near nil on a fresh Guardian, so every bot at 0 passed, and one landing (ranged `dealt` steps
on Guardians in 4 pulls: p50 2.9k, p90 15.4k, p99 43k) cleared `ReselectVictim`'s takeover (110% in the Guardian's
melee reach, 130% beyond; `ThreatManager.cpp:665-715`) as the 3 s taunt ended. The keep line (0.95) sits within one
landing of 130% for any tank under ~57k. A bug: the doc's rule is that nobody hits a Guardian a tank does not lead on.

**Fix.** `YoggSaronThreatGate.h` (pure; native test `yogg_threat_gate_test.cpp`): `Allows(own, tank, holding,
inMeleeReach)` keeps the 0.8 / 0.95 shares and adds own + `LANDING_MARGIN` (20k) under the takeover (1.1 × tank in the
Guardian's melee reach, else 1.3; the review made a melee bot count as in reach anywhere, since the picker sends it up
to 20 yd from the melee spot and its first swing lands under 1.1); the shares left `YoggSaronCommon.h`. Every caller
takes it: the ranged resolver, the cast multiplier, the phase 3 area multiplier, the melee picker. A zero-threat ranged
now starts once the tank holds 15.4k, melee 18.2k. Same at 10 and 25, normal and hard mode; a human tank's threat reads the same; pets unchanged.
Reader `--phase3` `taunt takeovers` (`taunt_takeovers`, tested); boss doc gate paragraph and reader text.

**Next window** (on r68's build).

| | A | B | C |
|---|---|---|---|
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4) | under 4 | under 3 | under 2 |
| `taunt takeovers` hit by non-tanks (118: 65 of 98, 96 of 112, 58 of 78) | under half | under half | under half |
| Phase 3 deaths before the first tank death a pull (118: 1.80, 1.35, 1.15) | under 1.4 | under 1.1 | under 1.0 |
| Median 12% crossing (118: 145.8, 150.0, 137.3 s) | +5 s at most | +5 s at most | +5 s at most |
| Guardians at 90%+ health, median `power` share (118: 23, 23, 21%) | under 28% | under 28% | under 26% |

r67's rows carry on. **Back out r68** if kills fall under 41 or a design's median crossing comes 8 s later than 118's.

## Round 69 (2026-12-06, window 119 on build fcca13af9: r68, 60 valid pulls)

**Data.** `w119-yogg-saron.md`; all 60 traces through `--phase3` and `--saves --burn`, uld2 p13 through `--crush`.
Scratch over windows 118-119 (120 pulls): leftover tentacles at phase 3 against kills, ranged time on tentacles in
phase 3's first 60 s, Yogg's fall rate by window, each leftover Crusher's age, tanks' `tank assist` and charges onto
Crushers, failed marks.

**Deaths** (868): Guardian melee 764, Shadow Nova 52, Dark Volley 15, Lunatic Gaze 11, Drain Life 9, Death Ray 6,
Crush 2, Psychosis 2, Squeeze 2, Deafening Roar 2, other 3. Before phase 3 81 (A 22, B 45, C 14), 30 of them in uld20
p22's phase 1 wipe; phase 3 before the first tank death 49 (16, 16, 17); from it on 738. 19 wipes: the end race but
that one; six early tank collapses (State).

**Stop rules.** Not polished (clean 15/5/9 of 20, 16 needed). Not stuck: a new failure.

**Verdict on r68** (targets in brackets):

| | A | B | C |
|---|---|---|---|
| `taunt takeovers` raiders killed after non-tank hits (118: 10, 9, 4) | 1 [under 4] | 3 [under 3] | 0 [under 2] |
| `taunt takeovers` hit by non-tanks (118: 65 of 98, 96 of 112, 58 of 78) | 10 of 60 | 22 of 49 | 12 of 57 |
| Phase 3 deaths before the first tank death a pull | 0.80 [1.4] | 0.84 [1.1] | 0.85 [1.0] |
| Median 12% crossing (118: 145.8, 150.0, 137.3 s) | 140.0 | 156.9 [155.0] | 141.6 [142.3] |
| Guardians at 90%+ health, median `power` share (118: 23, 23, 21%) | 27 [28] | 28 [28] | 27.5 [26] |

No back-out (kills 41, B's crossing +6.9 s, under 8): kept. Fixed in A and C, working in B (one kill and 1.9 s over).
Its cost, Guardians left fuller, is 4-7 points over 118, at or past target in B and C. r67 rows: in State; C's 3.3%
is over r67's back-out line on this one build.

**Picked: the end race; in it a tank charging a leftover Crusher.**

The end is first again (738 deaths). The leftover tentacles phase 3 opens with were checked for a bug first. Pulls with
a Crusher left over killed 38 of 63, without 48 of 56 (B 8 of 21, 14 of 18). Where the ranged spent 10 s or more of
phase 3's first 60 s on tentacles, kills were A 10 of 13, B 4 of 17, C 10 of 17, against 24 of 27, 18 of 22, 20 of 23.
Yogg fell 0.118%/s at +10-40 s with a Crusher alive 30 s or more, 0.160 without (−26%; Diminish Power is 20%). The
Crushers left at 20%+ were mostly 28-54 s old at phase 3, one 2 s (uld5 p23, 98.9%). No bug: resolver, pet rules and
the Diminish Power break act as the doc says; it is the price of three waves (the user's direction). Not a question:
four waves measured worse, and nothing can hold a Crusher.

The bug, uld2 B p13 `603_3_…1796543142`: phase 3 opened at 432.788 with a Crusher at 54.9%, 42 yd from the ranged
spot. No holdable Guardian was within 70 yd, so `YoggSaronTankTargetOwned` was false and Uldyaa's stock `tank
assist` took the Crusher at 433.753; `charge` OK at 435.869, Crush at 436.281, 436.903, 438.741 (health 90, 69, 27%
at the hits), dead at +6.0 s with Shield Wall, Last Stand and four externals ready; the Crusher died at +22.6 s. Over
120 pulls `tank assist` took a Crusher at phase 3's start in 7 pulls; B's warrior tank charged it in 3 (w118 uld11
+1.1 s, three Crushes to 41%; uld14 +3.2 s; this one); the four that did not charge took no Crush.

Root cause: `YoggSaronMovementGuardMultiplier::GetValue` (`YoggSaronMultipliers.cpp:283`) zeroes only a
`ReachTargetAction` (`CrusherReachIsWrong`, :241). Charge, Intercept and Feral Charge are `CastReachTargetSpellAction`
(Family::Charge), which the displacement guard blocked only in phase 1 and onto the Brain (`YoggSaronDefinition.cpp`
159-162). A bug: the doc bars melee from a live Crusher whose stun does not hold.

**Fix.** `YoggSaronDefinition.cpp`: one more `yogg-saron displacement guard multiplier` block of Family::Charge and
`killing spree` while the current target is a live Crusher whose stun does not hold (`YoggSaronCrusherIsTarget`,
already the pet spell hold's predicate). The tank's target is unchanged: with `reach melee` vetoed it does not walk in
either. Same at 10 and 25, normal and hard mode, with or without a player. Reader `--phase3`: a `charges onto it` line
under each leftover (`charges_onto`, tested). Boss doc: the displacement bullet and the leftover Crusher's cost.
Shared code: none.

**Next window** (on r69's build).

| | A | B | C |
|---|---|---|---|
| `charges onto it` that ran | 0 | 0 | 0 |
| Tanks dead before +20 s into phase 3 (119: 0, 1, 0) | 0 | 0 | 0 |
| r68: takeover kills after non-tank hits (119: 1, 3, 0) | under 4 | under 3 | under 2 |
| r67: draggers killed within 12 s of release (119: 0.55, 0, 3.3%) | under 3% | under 3% | under 3% |

r67's and r68's other rows carry on. No back-out line: r69 only stops moves the doc already bars.
