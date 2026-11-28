# Polish history: Twin Val'kyr

## Round 1 (2026-11-21, build 1a95e2554, DC 9d5e1b2)

**Data.** Window 4, one run per pool, all `no_progress` at 600 s, no trace (a ToC trace opens at the
engage): toc1 `tr-20261121-200302-9` (instance 9), toc2 `tr-20261121-200342-10` (11), toc3
`tr-20261121-200342-11` (10). Each logged `pull 1/1 started (gossip)`. The chronicle logs
`instance_649_{9,10,11}_*.log` were already gone from `env/dist/logs/chronicle_logs`; the run records
in `env/dist/logs/dc/dc_testruns.jsonl` (lines 58-60) carry a teardown snapshot of every member.

**Stop rules.** Not polished: no kill. First round.

**Deaths by mechanic.** None: no pull engaged, 25/25 alive in every run.

**Picked: the twins are never pulled (harness, not a fork bug).** In all three teardown snapshots
every member stands exactly on its fork-dealt door stand, out of combat: Fjola's tank on (560.5, 88.2)
(Tocxaa, Tocyaa, Toczaa: slot 0, `MEMBER_FLAG_MAINTANK`), Eydis's on (565.5, 88.2), the rest on the
melee/heal/ranged rows (`ToCHelpers_TwinValkyr.cpp:65-77`). So staging and the door deal ran as
designed and the raid waited for the pull. By design nothing in the fork starts it:

- A bot tank's hold walks to its door spot until a twin is in combat or a pull was called
  (`TwinValkyrTankHoldAction::HoldTwin`, `ToCActions_TwinValkyr.cpp:315-317`);
  `TwinValkyrFetchDue` before the pull needs a tank's `pull target` on a twin (`PullCalled`,
  `ToCHelpers_TwinValkyr.cpp:1628-1644, 1698-1699`), which only the `attack` / `tank attack` command
  sets, and that reads `master->GetTarget()` (`AttackAction.cpp:32-51`): under DC the master is the
  headless driver off the map.
- Staging blocks tank and dps assist (`ToCDefinition_Staging.cpp`), `twin valkyr tank target guard`
  zeroes tank assist while a twin is attackable.
- The twins turn aggressive at (585.5, 170) / (545.5, 170), ~85 yd from the door, far outside their
  23 yd proximity aggro (`instance_trial_of_the_crusader.cpp:777-785`).

Beasts and Jaraxxus engage because their scripts attack on their own; the twins need a puller.

**What DC must do (no fork change).** Keep the Barrett gossip start and add an engage after it, every
pull (the retry gossip replays scenes 301-304): once Fjola Lightbane 34497 (the row's first focus) is
alive and `!HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE)` (cleared with `REACT_AGGRESSIVE` by
`EVENT_VALKYRIES_ATTACK`, ~25.5 s after the gossip: 13 + 3 + 6.25 + 3.25 s) and neither twin is in
combat, run the existing `EngageFocus(tank)` once, `tank` being slot 0 (the gossip's clicker, the
`MEMBER_FLAG_MAINTANK` member the fork deals Fjola to, `ResolveTwinTanks` :272-285). Fjola's
`JustEngagedWith` then zone-combats the raid and sends Eydis at her nearest player
(`boss_twin_valkyr.cpp:218-226`); Eydis's bot tank taunts her in at 30 yd (`HoldTwin` :323-328).
Not earlier: before the flag clears they are passive and mid scripted flight. Not the `attack` chat
command (master off map), not DC's own pull logic (DC stays held).

The same gap will meet Faction Champions ("nobody in aggro range, so a player starts it",
`ToCHelpers_Staging.cpp:573`) and Anub'arak (stands kept out of his proximity aggro, :674-675) in Wave
4 batch 3.

**Question for the user.** Should the harness pull (DC engages Fjola on the main tank, recommended:
keeps "no strategy starts an encounter" and matches the doc's player-pull path), or should the fork's
tanks pull by themselves when no real player is in the raid (a plan change)?

**Next window should show.** A DC log line for the engage ~25 s after the gossip, a
`val-kyr-twins` trace per pool, Fjola's first victim the slot-0 tank (`val_kyr_twins.py --tanks`),
Eydis taken by her own tank within a few seconds of reaching the tunnel. Deaths then become the
round-2 data.

## The door plan's known gaps, as the boss doc held them when round 2 retired it

Every pull below ran the door plan: the raid in the entrance tunnel, no soakers.

- 25N 2026-10-28 (trace `649_3_fjola-lightbane_1793222782`): 2:22, 0 deaths, the raid in the tunnel
  87% of living time, 2 Unleashed hits there. Its Light Vortex swap took Light 2.3-5.1 s into the 8 s
  cast and kept bots off their stands 17.8-23.5 s from the cast (77-108 yd); nobody used Nitro then.
- 25H 2026-10-29 (trace `649_2_val-kyr-twins_1793302950`, 4 bot healers): 3:21, 11 deaths. Against
  the old centre stack (2026-10-25, 2:43, 56 Unleashed hits, 3 Eydis Touches per Light Vortex): 0
  Unleashed in the tunnel, one Eydis Touch, tanks alive through each Vortex, no bot Vortex tick (13
  Nitro uses), lust inside Eydis's Pact; the kill missed the 3:00-3:15 target and DPS cooldowns
  against the lust window went unchecked. 8 died at 3:14, after the Light Vortex: that Touch's 3
  ticks, then the ~55 yd walk Light 1, Dark 1, stand with healers moving at the raid's low point
  (32% average), and one Light orb going off where bots still walking out on Light crossed bots
  walking home on Dark, its blast killing 4. The raid still takes Light 1 and Dark 1 around the
  channel, by the user's choice.
- 25H 2026-11-02 (traces `649_54_val-kyr-twins_1793657909` and `_1793658373`): a wipe with the twins
  at 3%, then a 3:21 kill with 1 death. The wipe: Eydis's Touch, picked on Assasin while Light after a
  Fjola Touch, landed after his swap back to Dark and was never re-taken (16 s, 1.09M) before the
  Light Vortex walk. Hunters did 5-8k against 10-16k: Fjola, fetched and walked in, stopped over her
  tank, 10-11 yd 3D from every hunter stand.
- 25H 2026-11-04/08/10 (traces `649_3_fjola-lightbane_1793819637`, `649_1_val-kyr-twins_1794146392`,
  `649_2_val-kyr-twins_1794263217`): kills at 2:59.9, 3:16.8 and 3:11.1 with 0, 3 and 2 deaths, every
  one on the Light Vortex walk (11-04 had none). 11-10: the column ran out through a 36-orb wave
  spawned 1 s before the cast, the dodge off, and two Light blasts (8, 6 hit) killed two healers.
  11-08: 14 bots swapped to Dark at one spot by Dark 1 beside a Light orb (14 hit); no direct heal on
  the 6 s walk home; Tree and Assasin flipped between dodge and door stand into an 8-hit blast.
- 25H 2026-11-16 (trace `649_1_val-kyr-twins_1794829396`, orb waits live): 2:45.8, 0 deaths, no
  unabsorbed blast. Bots stood a median 8.1 s at Light 1 through the channel with 1-3 orbs up, then
  walked to Dark 1 through the 36-orb wave spawned at its end: Dark 4.6 s and the tunnel 7.0 s after
  it (11-10, no wave: 2.7 and 5.6 s). Both twins first took Deathsong's ghoul, in 11-10 too.
- The door no longer keeps orbs off. 9 of the 88 stalkers sit among the stands: Light (560.1, 79.6),
  (563.6, 79.6), (567.0, 79.6), (555.7, 86.0), (570.8, 86.3); Dark (556.1, 84.7), (560.9, 80.2),
  (566.2, 80.1), (571.0, 84.9). The ranged rows stand 0.4-1.5 yd from one, the healer rows
  2.4-4.4 yd, so an orb spawned there pops on them at its first pulse; a hop ends there one time in
  ten, every orb leaving the back five (y 79.6-80.2) walks out through the stack, and a 25-man burst
  puts a Light orb within 6 yd of a stand 79-90% of the time, against a raid holding Dark. None of
  40 traces from before the change (to 2026-11-26) had an orb within 3 yd of a stand. Open: leave
  the tunnel, or hold Light on 25-man, where every burst is Light.
- A Touch on a holder of its colour can't be cleared: the bot keeps that colour until it drops
  (20 s), and a Vortex of the other colour meanwhile makes it eat the ticks.
- A tank's pull from ~85 yd backs up facing her the whole way in, ~13 s at backpedal speed with her
  in melee, the first ~4.5 s past healer range.
- The dodge clears 5 yd against a 6 yd blast, and stacked bots all pick the same nearest clear spot.
- A twin a heal-threat pull parks deep in the tunnel stays there: re-parking her needs ~10 yd into
  the arena.
- Each Fjola Touch ticks once: the 25-27 yd walk to Light 1's reach takes 3.2-4.0 s, the first
  tick lands at 2 s.
- 25H Surges dealt 33k/s after resists (6.66M over 3:21); 4 healers held the raid at 76-81% between
  specials, so any Touch tick eats into it.
- A human paladin on Fire Resistance Aura leaves no bot fire holder (`ResistAura` skips his school),
  so the normal raid hold through a Light Vortex never latches and the raid swaps (25N 2026-10-28).
- Humans hold no stand and no interrupt duty: there is no `PlayerbotAI` to ask. A human Eydis tank
  who keeps her in the arena leaves melee on Fjola only.
- A tank with no defensive ready holds through a Vortex anyway, on heals.
- The heroic Light Vortex walk to Light 1 barely fits the 6 s cast; a late bot without Nitro Boosts
  eats a tick or two.
- A lone tank can't truly hold both (**Targets**): Light bots deal half on Fjola, and an Eydis
  Pact still pulls her off.
- Deferred cleanup: each essence and orb trigger re-derives `GetWantedEssence` every tick. A
  per-bot, per-ms `thread_local` memo must match its `tv.essence` probe and the peer loop in
  `IsTwinPactInterrupter`, which reads other bots' wants.
