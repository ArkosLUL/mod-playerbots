# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--deaths`,
`--tanks`, `--buffs`, `--storm`, `--shed`, `--blocks`, `--hold`, `--pace`, `--churn`; `--summary` prints the
Rare Cache verdict). Rounds 1-9: `history/hodir.md`. Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: in the loop** (rejoined 2026-11-26): the done rule now needs the Rare Cache (user). Without it he was
polished at 25 in window 14 (R8) and passed the 10-man check in window 16 (R9: 10n kills 0/1/2 deaths), confirmed in
window 55d after the boss folder refactor (`2676bc65a`).

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him), so the cache needs ~234.6k boss dps over 0-3:00;
the report's hard mode column reads `-`, the reader's banner says `kept` / `shattered`. Flash Freeze every ~48 s
(9 s cast; shelter on a Snowpacked Icicle 33174; blocks spawn at +10 s, trapping helpers and the unsheltered, and
wipe the fires); Frozen Blows 20 s, 15 s after each freeze: 25-40k swings (`63511`) on his holder plus a 3,999 raid
tick every 2 s (`64545`); Biting Cold stacks on bots standing still (shed by moving on two ticks in a row, or a
Toasty Fire); icicles (small 33169, drift 33173 that lands as the shelter); Freeze 17-20 s in. Freed helpers give
Toasty Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd), Storm Cloud → Storm Power (shaman, ×1.7-1.9 on a
damage dealer) and priest heals; breakers free them, mage, shaman, druid, priest (R9). On a wipe he evades, despawns
20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window; a ranged bot pulling him off a
tank (melee from Hodir at ~1:02, or a window swing). Before R1, Biting Cold plus the raid tick killed ranged and
healers; before R2, tanks spent their buttons outside the windows.

**Compositions** (w55d, build `82c682723`, one pull per pool, 30 valid; uld3's first pull void, the server froze):
A 10/10, B 10/10, C 10/10 kills within 5 deaths (2:35-3:39, median 2:58), but clean with the cache only A 6, B 4, C 6
of 10, needs 8 (w16 0 of 3, w14 1 of 3). Deaths 8 in 30 pulls: Frozen Blows swing 4 (tanks uld20, uld9; ranged uld20; melee uld30), melee from
Hodir 2 (ranged uld18, uld24, both C, 1:02-1:03), raid tick 1, Ice Shards 1 (uld20's four came 2:06-2:17).

**Open failures, ranked** (w55d):
1. The cache on 226 (16 of 30 kept), the done rule's gap: R11 takes his pace once R10 merges.
2. Frozen Blows swings, 4 deaths in 3 pulls; off-tank deaths stay ~1 in 10 windows, Barkskin often up. Option (b),
   deliberate alternating taunts, is unbuilt (user: only if off-tanks still die after (c), which they rarely do).
3. Ranged threat pulls at ~1:02 (C 2); R6 saw the same on a fire mage shooting its block in a window. Not
   root-caused.

**Fixes in place** (round: fix — verdict):
- R1: Biting Cold shed arms one stack sooner under Frozen Blows; redirect threat stands down while it is armed —
  held (no ranged or healer Biting Cold death since w7).
- R2: `hodir tank defensive`, one button per tank per Frozen Blows window once he has held it 1 s; class buttons
  held above 25% — held.
- R3: fire latch dropped after 3 s of band reject; Storm Cloud carrier and receivers walk to the rally point itself;
  position node stands down for the carrier and parked receivers — held (storm part in part).
- R4: Biting Cold shed hops on the spot (user), fallback walking legs; shared `JumpTo` takes `speedXY` /
  `speedZ` — held (off the spot p50 0.5 yd, ticks used 95%+).
- R5: position node stands down for ranged shooting a block; tanks stand the live chase stop (9.5) off the hold;
  Starlight's inner edge at his melee range — held for the breakers; he still stands 5+ yd off the hold 29-65 s.
- R7: Storm Power gather timed to pulse 4, cast hold, gather hold on reach / set behind — timing held, leash
  did not (R8).
- R9: block order mage, shaman, druid, priest, shaman blocks 3 breakers, budget 8 while a mage or shaman block is
  up; receivers latched at landing on the nearest carrier — w16 shattered 3 of 3; w55d kept 16 of 30.
- R10: the tick drops the whole `HodirState` on a wipe — not testable (the test pulls never wipe).

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 (R6 Q2): user kept 15.
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12.
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.

**Open questions:** none.

## Round 10 (2026-11-26, on Custom a405442e0)

**Data.** Window 55d's report (`window55d-hodir.md`, session scratchpad `window55r/window55d/`), build `82c682723`,
the retest after the boss folder refactor: 30 of 30 valid, A/B/C 10/10/10 clean, no wipe. `hodir.py --summary`
on all 30 for the cache (State). Deaths per pull: uld20 4 (off-tank and a ranged to Frozen Blows swings, raid
tick, Ice Shards, 2:06-2:17), uld9 1 (tank swing 2:07), uld30 1 (melee swing 1:21), uld18 and uld24 1 each
(ranged, melee from Hodir 1:02-1:03), the rest 0.

**Stop rules.** Not polished: the 2026-11-26 done rule needs the cache (A 6, B 4, C 6 of 10). This round has one job,
a refactor reviewer's report: Hodir's hold is not reset after a wipe; the cache pace is R11's. No pull wipes, so the
fix is argued from the code.

**R9 verdict.** Held: w55d keeps the cache on 16 of 30 (w14 1 of 3, w16 0 of 3), no mechanic regressed.

**Root cause, confirmed.** `hodirStates` (`State/HodirState.cpp:17`) is a `RaidInstanceState`, dropped only on map
destruction (`docs/raids/README.md` § Per-instance state), and nothing in Hodir called `Reset`. The tick returned
while he was out of combat (`State/HodirTick.cpp:31` at `a405442e0`) before `UpdateHodirHold` (`:35`) and
`RankHodirBreakers` (`:38`), so the hold's own reset, `!engaged` in `Jobs/HodirTanks.cpp:127-130`, was dead code.
On a re-pull in the same instance:
- the hold keeps `set`, the fire, the point and the bearing. If the last pull held the centre (common after a
  Flash Freeze, which wipes the fires) and no fire burns at the re-pull, the first engaged tick re-takes nothing:
  the main tank's spot is the point plus the last pull's bearing × 9.5, possibly on his side, parking him up to
  ~19 yd off it until the 2 s re-aim (`_HOLD_REAIM_GAP` 5, `_REAIM_MS` 2000). A last-pull fire still alive
  within 25 yd is kept with the old bearing.
- `blockRank` (`Jobs/HodirTargets.cpp:186-193`) clears only when an engaged breaker sees no block, so a wipe
  with blocks up ranks the opening wave's breakers on where they stood in the last pull (`try_emplace` keeps them).
- Storm Cloud latches key on aura apply times and the per-bot latches re-validate, so those only linger.

**Fix** (Hodir files only): the Algalon pattern. `HodirState::engagedSeen`, set by the tick while he is engaged;
the first tick to find him alive and out of combat with it set calls `hodirStates.Reset` before `For`, so a re-pull
starts like the instance's first. It keys on his combat state, never on `GetHodir` null, which a bot over 100 yd
away gets mid-fight. He despawns for 20 s on evade, so the reset lands once he respawns. `UpdateHodirHold` loses its
dead `!engaged` branch (`hold.set = true`). After a kill the gate is closed (`DONE` is set before he turns
friendly), so nothing resets. 10 and 25, both modes and a player in the raid run the same code. Boss doc: hold
bullet and a Traps bullet.

**Next window should show:** nothing new on pulls that never wipe: same deaths, kill times and probes. A re-pull
after a wipe in one instance would show `hodir.tankhold` / `hodir.hold` re-taken from his position at the engage.

**Shared code touched:** none.
