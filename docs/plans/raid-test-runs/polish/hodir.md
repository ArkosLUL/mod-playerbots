# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--aggro`, `--buffs`, `--storm`, `--rates`, `--shed`, `--blocks`,
`--churn`; `--summary` prints the Rare Cache verdict and flags a starved server). Rounds 1-17: `history/hodir.md`.
Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: not polished; 25n C keeps the cache 5 of 10, R18 built the user's R17 Q2 (b) and Q3 (b).** Newest
build `e976e0bd8` (R16, plus the shared change that opens a boss's default gate only while it is in progress):
window 63 (25n and 10n, quiet, 214-218 ms), 60 of 60 clean kills. Rare Cache kept 25n A 9, B 9, C 5 of 10 (w61:
8, 9, 8); 10n A 5, B 4, C 4 (w61b: 1, 0, 1).

**Done rule as it stands for Hodir** (user, 2026-11-28, R17 Q1 (a)): the 25-man needs 8 of 10 clean kills per
composition that keep the Rare Cache (reader banner `kept`). **The 10-man check waives the cache**: it passes on
clean kills alone (a kill with at most 5 deaths, one pull per pool, 10n with the hard-mode toggles), so window
63's 10n (clean 10/10/10) passes it; re-check it only on a build that changes 10-man behaviour.

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him, 180000 ms, its time left is the aura's duration), so
the cache needs ~234.6k boss dps over 0-3:00 at 25 (42.22 M) and 58.6k at 10 (10.55 M); the report's hard mode
column reads `-`, the reader's banner says `kept` / `shattered`. Flash Freeze every ~48.5 s (9 s cast, landings
~0:57.5, 1:46, 2:34.5; the third cast starts 2:24.7-2:26.7, its blocks 2:34.9-2:36.6 with 23-25 s left on the
timer; shelter on a Snowpacked Icicle 33174; blocks spawn at +10 s, trapping helpers and the unsheltered, and wipe
the fires); Frozen Blows 20 s, 15 s after each freeze: 25-40k swings (`63511`) on his holder plus a 3,999 raid tick
every 2 s (`64545`); Biting Cold stacks on bots standing still (shed by moving on two ticks in a row, or a Toasty
Fire); icicles (small 33169, drift 33173 that lands as the shelter); Freeze 17-20 s in. Freed helpers give Toasty
Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd), Storm Cloud → Storm Power (shaman, on a random player in
35 yd, tanks included; ×1.7-1.9 on a damage dealer at both sizes; 6 charges at 25, 4 at 10) and priest heals; freed
mages also Melt Ice (64528), but a block no bot shoots still loses only 3-5% a second (R13); breakers free them
mage, shaman, druid, priest (R9), late only druids (R14), every ranged while a mage or shaman block is up (R16). A
10-man has one helper of each kind, four 44,270 hp blocks and three ranged; at 25 A and B bring 10 ranged dealers,
C 9. Inside his 10.33 yd melee range 110% of his victim's threat takes him (130% outside); bots on him set `neglect
threat`, each taunt only matches top threat, and taunts on him diminish (`flags_extra` 0x80000: 100/65/42/27%, then
immune until 15 s after the last fades). On a wipe he evades, despawns 20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`) and
respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window (w63 6 in 60 pulls: C's bear 4,
A's blood DK 2), kills stay clean; a ranged inside his melee range pulling him at ~1:00-1:15 (w63 3 deaths, all in
cache misses; ranged turns 25n A 4, B 3, C 3, 10n A 2, B 0, C 4); at 10, pulls past 3:00 lose healers and dealers
to the tick and Biting Cold. Before R1, Biting Cold plus the raid tick killed ranged and healers; before R2, tanks
spent their buttons outside the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350.

**Compositions** (build `e976e0bd8`, w63):
- 25n: clean 10/10/10; cache A 9, B 9, C 5. Pace (0-3:00, or to the kill) mean A 257.8k, B 254.6k, C 240.9k (w61
  248.2, 248.9, 240.6). Misses: A uld19 224.9k; B uld26 232.1k; C uld9 215.7k and uld18 218.2k (a ranged lost to a
  threat pull at 0:59 / 1:08), uld27 220.2k (bear 2:03), uld12 226.9k, uld24 233.5k. Deaths 6 in 30. Ranged inside
  his melee range a mean 161 / 156 / 181 bot-seconds a pull.
- 10n: clean 10/10/10 (passes, cache waived); cache A 5, B 4, C 4, kills a median 3:02 (3:30); pace mean
  57.7-58.4k (w61b 49.5-51.4k); the 17 misses 1.1-7.7k short, median 3.1k. Deaths 7 in 30. Ranged in his melee
  range 49 / 66 / 73 bot-seconds.

**Open failures, ranked:**
1. 25n C's cache, 8 → 5: the eighth early breaker R16 gave C (~3-4k, R17) and two ranged lost to threat pulls. R18
   builds R17 Q2 (b) and Q3 (b); a window judges both.
2. Frozen Blows swings on the off-tank: w61 4 tank deaths at 25, w63 4 at 25 and 2 at 10, all in clean kills.
   Option (b), alternating taunts, is unbuilt (user: only if off-tanks still die after (c)), and taunt DR caps it at
   four taunts a stretch.
3. Ranged threat pulls inside his melee range (R17 root cause; R18 step-out). Shelter turns (8 of 30 over w61-w63)
   stay out of its reach.
4. Bots idle since the pull: none since w59. Not Hodir code; `--deaths` tags them.

**Fixes in place** (round: fix — verdict):
- R1: Biting Cold shed arms one stack sooner under Frozen Blows; redirect threat stands down while it is armed —
  held (no ranged or healer Biting Cold death at 25 since w7).
- R2: `hodir tank defensive`, one button per tank per Frozen Blows window once he has held it 1 s; class buttons
  held above 25% — held.
- R3: fire latch dropped after 3 s of band reject; Storm Cloud carrier and receivers walk to the rally point itself;
  position node stands down for the carrier and parked receivers — held (storm part in part).
- R4: Biting Cold shed hops on the spot (user), fallback walking legs; shared `JumpTo` takes `speedXY` /
  `speedZ` — held (off the spot p50 0.5 yd, ticks used 95%+).
- R5: position node stands down for ranged shooting a block; tanks stand the live chase stop (9.5) off the hold;
  Starlight's inner edge at his melee range — held for the breakers; he still stands 5+ yd off the hold.
- R7: Storm Power gather timed to pulse 4, cast hold, gather hold on reach / set behind — timing held, leash
  did not (R8).
- R9: block order mage, shaman, druid, priest, shaman blocks 3 breakers, budget 8 while a mage or shaman block is
  up; receivers latched at landing on the nearest carrier — w55d kept 16 of 30, w57 unstarved 11 of 18.
- R10: the tick drops the whole `HodirState` on a wipe — not testable (the test pulls never wipe).
- R11: `_HOLD_REAIM_GAP` 5 → 9; the hold bearing aims the tank he is on (off-tank: a quarter turn) — held: re-aims
  8.5 → 2.4-2.7 a pull (w59), his walking 244-275 yd; melee out of reach unchanged at 28-31%.
- R12: no helper block gets breakers while `65272` has under 30 s left (`_LAST_WAVE_CACHE_MS`), the 12% rule
  alone once it has expired — held: last-wave ice 0 in w57-w63.
- R13: reader only — `--pace` map update gap, banner starved flag, `--deaths` idle tag — held.
- R14: a tank's Storm Cloud latches no receivers; late breakers on druid blocks only (user, R13 Q1 (c)),
  `_LATE_BLOCK_BREAKERS` 2 — held: `tank 0` in all 30 (w61).
- R15: reader only — `--rates` — used in R16-R17.
- R16: every ranged breaks while a mage or shaman block is up; a cloud's 15 yd leash short of its charges is filled
  from 30 yd (`_STORM_CLOUD_COLLECT_FILL_LEASH`) — held at 10 (cache 2 → 13 of 30); at 25 the fill held (A, B
  +6-10k) and C's eighth breaker cost ~3-4k (R17).
- R17: reader only — `--aggro` (who else he turned on, ranged in his melee range by stand) — used in R18.
- R18: once both mages are free, breakers past the two-on-him floor take only shaman seats (R17 Q2 (b)); a ranged
  bot within his melee range + 2 at 90%+ of the top tank's threat steps out to his melee range + 3, kept off
  Starlight stands and Storm Cloud rallies there, a carrier's rally pushed out (R17 Q3 (b)) — pending.

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 for every cloud (R6 Q2): user kept 15; only clouds the 15 leaves short are filled (R16).
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12; the last wave is skipped on the cache timer instead (R12).
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.
- Backing out R11 or R12 for window 57's cache drop (R13): the drop came from the starved server.
- Gathering receivers on a tank carrier's live spot (R14): not proposed; the tank moves with him, melee would stand
  in front of him through Frozen Blows windows, and parry haste on Hodir is unchecked.
- Fire hold leash 25 → 35 at 10 (R15): not proposed; ~+24 s held fire a pull, ~+1.2k.
- Starlight stands rejected from melee range plus their 1 yd tolerance (R17): not proposed; only 20-28% of ranged
  Starlight time in his reach sits at that edge, the rest 3-9 yd where he walked onto them.
- Changing the 10-man DPS pick for its cache (R17 Q1 (b)): user waived the 10-man cache instead.
- Stepping out every ranged in his reach whatever its threat (R17 Q3 (c)): user took the 90% rule.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.
- 2026-11-26 (R11 Q1): no helper block gets breakers while Shatter Chest's timer has under 30 s left; once it has
  expired, the 12% rule as before. Built in R12.
- 2026-11-27 (R13 Q1, replacing R11 Q2's "keep"): option (c), late breakers break druid blocks only, priest blocks
  are left to Melt Ice. Built in R14.
- 2026-11-28 (R15 Q1, Q2): (b) both, in one round: every ranged breaks while a mage or shaman block is up, the
  two-on-Hodir floor only once both are free; a leash holding fewer dealers lacking Storm Power than the cloud's
  charges also latches the nearest others within 30 yd of the rally until it does. Built in R16.
- 2026-11-28 (R16): keep the 30 yd fill as built.
- 2026-11-28 (R17 Q1 (a)): the 10-man check waives the Rare Cache and passes on clean kills; the 25-man keeps it.
- 2026-11-28 (R17 Q2 (b)): once both mages are free, breakers past the two-on-Hodir floor take only shaman seats.
  Built in R18.
- 2026-11-28 (R17 Q3 (b)): a ranged bot in his melee range with 90%+ of the top tank's threat steps out; shelter
  turns are out of its reach. Built in R18.

**Open questions:** none.

## Round 18 (2026-11-28, on Custom 7e71dc4d5)

**Data.** No new pulls since round 17: `window63-hodir-25n-job1.md` and `window63-hodir-10n-job2.md` (session
scratchpad `window63/window63/`, build `e976e0bd8`, 30 of 30 valid each). Re-read for this round: their done rule
and deaths, `--aggro` on all 60 traces for per-composition baselines (ranged turns after 0:05, ranged bot-seconds
in his melee range), and the code paths below. Deaths per pull as in round 17: 25n six (four bear / blood DK
Frozen Blows swings, a destro warlock to his melee at 0:59.7 walking its cloud rally, a fire mage breaking a block
at 1:08.3); 10n seven (two bear swings, a warlock pulled in the shelter at 0:53-0:56 and hit at 1:04.9, late raid
ticks and Biting Cold after 2:57).

**Stop rules.** Not polished: 25n C kept the cache 5 of 10 (A 9, B 9). The 10-man check passes under the user's new
rule (clean 10/10/10 in window 63; State). Not stuck: no failure has been picked three rounds running.

**Verdict on R17:** reader only (`--aggro`), used here for the baselines; no strategy change to judge.

**Picked:** the user's R17 answers, built together: Q2 (b) for C's cache, Q3 (b) for the ranged threat pulls (3 of
w63's 13 deaths, all in cache misses). Root causes are round 17's: C's eighth breaker sits on the second druid block
after both mages are free (helper ice after the last mage 56 → 70 bot-seconds a cycle, no shaman freed sooner), and
110% of the victim's threat takes him from a raider inside his melee range (`ThreatManager::ReselectVictim`,
core `ThreatManager.cpp:690-697`), where breakers (position node stands down), Starlight stands he walked onto,
cloud rallies and the shelter put ranged 156-181 bot-seconds a pull at 25.

**Fix.**
- *Q2 (b)*, `GetHodirAssignedHelperBlock` (`Jobs/HodirTargets.cpp`): with no mage block up, the early budget is
  capped at `max(floor, shaman seats)`, the floor being candidates − `_HELPER_BLOCK_MIN_FREE`. Seats sort mage,
  shaman, druid, priest, so that is exactly "past the floor, shaman seats only". C (9 ranged, floor 7): two shaman
  blocks give 6 seats, so 7 breakers (S×6 + first druid) instead of 8; A and B (floor 8) and the 10-man (3 ranged,
  3 shaman seats) are unchanged.
- *Q3 (b)*, new job `Jobs/HodirThreat.{h,cpp}`: `GetHodirThreatShare` (own threat on him over the highest living
  tank's, a real tank included); a bot is hot when ranged (healers too), not a tank, not his victim, share ≥
  `_THREAT_STEP_OUT_SHARE` 0.9. `IsHodirThreatStepOutDue`: engaged, no Flash Freeze cast, not trapped, hot, within
  `GetMeleeRange` + `_THREAT_STEP_OUT_MARGIN` 2. Row `HodirThreatStepOutTrigger` / `HodirThreatStepOutAction` at
  `ACTION_RAID + 4`, Mover (below the icicle dodge, above targeting, the storm walks and the position node). The
  action waits out a cast, interrupts a channel, cuts a shed hop, and walks (MOVEMENT_COMBAT, releasing a walk
  elsewhere) to `FindHodirThreatStepOut`: nearest ring spot clear of icicles and of his melee range +
  `_THREAT_STEP_OUT_CLEAR` 3, preferring the spot nearest its target and only spots that still reach it (spell
  range + contact + both reaches); the spot is held like the dodge's while it stays clear of the 2 yd ring.
- Keep-out (`IsHodirThreatKeptOut`: a spot inside that ring, for a hot bot), so nothing walks it back: Starlight
  `standRejects` returns `threat`; a receiver whose rally is kept out skips the cloud (`hodir.gather` `threat`) and
  `GetHodirStormGatherCastSlackMs` lifts its cast hold; the tick's `PushHodirStormRallyOutOfReach` moves a hot
  carrier's own rally straight out from him to melee range + 3, its receivers following. Without these the step-out
  and the stand, collect or spread walk would trade places at the ring's edge.
- Probe `hodir.stepout` (tick: the share while due, else `none`). Reader `--aggro`: step-out runs (`hodir threat step
  out` acts within 2 s) by the stand they left, median share, rallies and Starlight stands kept off, and a turn
  line tags a step-out within 12 s before it; `step_out_runs`, `stepped_out_before` tested.
- Boss doc: the step-out paragraph, the breaker paragraph, Still open, reader paragraph.

**Next window should show:**
- 25n C, `--blocks`: helper ice after both mages are free back near A and B (w63 C 70 against 56 a cycle), last
  shaman free times unchanged (15-18 s); C's cache back toward A and B (w63 5 of 10, w61 8).
- `--aggro` at both sizes: step-outs present (median share ≥ 90%), ranged turns after 0:05 down from w63's 25n 4 / 3
  / 3 and 10n 2 / 0 / 4, with any left in the shelter or tagged `stepped out` (then the 90% line or the 2 yd margin
  is short); no ranged death to his melee outside the shelter; ranged in his reach below 161 / 156 / 181 (25n) and
  49 / 66 / 73 (10n) bot-seconds, shelter share aside.
- No cost elsewhere: pace and Storm Power share (`--rates`, `--storm`) not lower; rallies kept off rare.
- If the step-outs are many but the turns stay, the threat test is late, not the walk.

**10/25, modes, player.** Both rules read who is present (candidates, seats, threat) and run the same at 10 and 25,
normal and hard mode. A real player is never moved; a real tank's threat counts toward the top tank, and a real
carrier's rally is left where the player put it.

**Shared code touched:** none (`tests/test_botobs.py` gains Hodir reader tests only).
