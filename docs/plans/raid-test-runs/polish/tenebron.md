# Polish log: Tenebron alone (25N)

Trace slug `tenebron`, raid `os`, DC scenario `os-tenebron`: dropped on the outer walkway at
(3282.5, 668.9, 86.3), 45 yd east of his perch; DC engages him on the main tank and he walks to it; every
trash entry despawned. A wipe sends him back to his perch. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/tenebron.py` (`--summary`; `--targets`, `--opener`, `--defensives`,
`--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/drakes.md#tenebron`.

## State

**Fight model.** A 25n kill takes 17-21 s on the walkway. His portal (15 s) and eggs (17 s) appear,
but the eggs hatch 25 s later, after he is dead, so no whelp has spawned in any pull and every
`tenebron.target` pick is `drake`. Shadow Breath and Shadow Fissure are his only damage; nothing has
killed a raider in 31 pulls (window 80 smoke 3, window 81 28).

**Compositions on `67df0b13c` (window 81, 25n).**
- A: 9 of 9 clean; os28 has no valid pull (both kills voided `no-combat`).
- B: 10 of 10 clean, every pool valid: done at 25n.
- C: 9 of 9 clean; os15 never reached a pull (`setup_failed` three times: the pool records Obspaf
  as heal but its talents read dps).

**Open failures, ranked.**
1. Real kills voided `no-combat` (3 of 31: os6 w80, os28 twice w81). Recorder bug, fixed r1.
2. os15 roster: a provisioning fault for the orchestrator; no strategy change can reach it.

**Fixes in place.**
- r1: RaidObs drains a recorded bot's engine coverage when it teleports off the map or logs out.
  Verdict due next window.

**Rejected ideas.** None.

**User answers in force.** None.

**Open questions.** None.

**Done.** 8 of 10 clean kills per roster design at 25n with every pool valid on one build, then the
10n check (one pull per pool). The strategy already meets 25n; it waits only on os28 and os15
producing a valid kill.

## Round 1 (window 81, `67df0b13c`)

**Read.** `window81-tenebron.md`; `615_96_tenebron_1795976390`, `615_127_tenebron_1795976537`
(os28, voided), `615_4_tenebron_1795973119` (os6, w80, voided), `615_95_tenebron_1795976390` and
`615_152_tenebron_1795976711` (clean, counted); `Playerbots.log` of the window 81 server run.

**Deaths.** None in any pull.

**Picked: kills voided `no-combat`.** `validity.py:118` `combat_engine_ran` is false when no
`covdef` row carries engine `c`. The voided traces hold ~1800 `act` rows, but:
- `615_96`: covdef only `n` (375 nodes), `cov` rows for 16 of 25 bots, no `c` and no
  reaction-engine `?` rows. `615_127`: only `n` (392), 21 bots. `615_4`: only `n`, 17 bots. A
  counted kill (`615_95`) has `c` 586, `n` 391, `?` 141, 25 bots.
- The `?` rows come from the close's drain (`PlayerbotAI::ObsDrainCoverage`), so in the voided
  traces that drain recorded nothing for anyone; the `n` rows are bots whose non-combat engine was
  re-inited when they left combat after the kill (`Engine::Init` drains first).
- Log order decides it: in both voided runs `TESTRUN END` (DC teardown) logged before
  `RaidObs: closed`; in all 28 counted runs the close came first. Same on Vesperon (2 of 31,
  `615_110`, `615_129`, both missing `c`).

**Root cause.** Coverage counters live in each `Engine::coverage` until drained
(`Engine.cpp:546`): at `Engine::Init` and at `CloseSession` (`RaidObsLifecycle.cpp:250`), which
`ProcessPendingBossState` runs one map update after `DONE` (`RaidObsLifecycle.cpp:315`). DC's success
predicate reads `DONE` on the world thread with 0 s grace and tears down at once
(`DcTestRunJob.cpp` `ReviveAndSendHome`: `TeleportTo` home, then `LogoutBots`). The close then finds
no roster member (`FindPlayer` misses the logged-out bots), and the combat engines' counts died
with their AIs.

**Fix (shared RaidObs recorder, one defect).** `RaidObsScripts.cpp` `RaidObsPlayerScript`:
`OnPlayerBeforeTeleport` to another map id and `OnPlayerBeforeLogout` call
`RaidObs::OnPlayerLeavingMap` (`RaidObsLifecycle.cpp`), which drains a covered bot's engines while
its probes still resolve the session. The DC teardown runs on the world thread, which only runs
scripts after `MapMgr::Update` has waited out every map thread (`World.cpp:1256`/`1357`,
`MapMgr.cpp:280`), so the unlocked session state stays single-threaded; `observability.md` §
Constraints and § Node coverage say so now. Also: `tenebron.py --help` printed a dict for
`--defensives` (`40%` unescaped in its argparse help).

**Next window should show.** Every kill trace carries `c` and `?` covdef rows for all 25 bots, also
where `TESTRUN END` logs before `RaidObs: closed`; no kill voided `no-combat`; os28 counts. Vesperon's
next pulls show the same.

**Previous fix.** None (first round).
