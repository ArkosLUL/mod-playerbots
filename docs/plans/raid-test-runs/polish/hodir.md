# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--rates`, `--shed`, `--blocks`, `--churn`;
`--summary` prints the Rare Cache verdict and flags a starved server). Rounds 1-15: `history/hodir.md`. Boss doc:
`docs/raids/ulduar/hodir.md`.

## State

**Status: 25-man polished with the Rare Cache; the 10-man check fails on the cache alone.** Build `26ff1522a`
(R14): window 61 (25n, quiet) kept the cache A 8, B 9, C 8 of 10, all 30 clean kills. Window 61b (10n, one pull
per pool, quiet) cleared the kill rule (clean A 10, B 8, C 10) but kept the cache A 1, B 0, C 1. R16 builds the
user's R15 Q1 (b) and Q2 (b) for the 10-man cache; the next window judges them at 10n and must keep the 25n
cache at 8 of 10 per composition.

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
10-man has one helper of each kind, four 44,270 hp blocks and three ranged: all three break the mage and shaman
blocks, one a druid block (`_HELPER_BLOCK_MIN_FREE` 2 once both are free). On a wipe he evades, despawns 20 s
(`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window; at 10, long pulls past 3:00
lose healers and then the raid to Biting Cold, the Frozen Blows tick and Freeze (w61b uld20 wipe, uld14 6 deaths);
a bot idle since the pull dying to its own Biting Cold at ~0:28 (harness, R13; none in w59-w61). Before R1, Biting
Cold plus the raid tick killed ranged and healers; before R2, tanks spent their buttons outside the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350 ms.
Windows 61 and 61b ran quiet (215-234 ms).

**Compositions** (build `26ff1522a`):
- 25n (w61): A, B, C 10/10 clean kills; cache kept A 8, B 9, C 8. Pace 0-3:00 A 222-264k, B 233-280k, C 184-269k.
  Misses: A uld13 232.9k (0.7% left at 3:00), uld16 221.7k; B uld2 232.8k (0.8%); C uld12 207.6k, uld27 183.8k.
  Deaths 6 in 30, all Frozen Blows swings (4 tanks, a melee, a ranged).
- 10n (w61b): clean A 10, B 8 (uld14 6 deaths, uld20 wipe), C 10; cache kept A 1 (uld19), B 0, C 1 (uld18). Pace
  A 46.7-58.5k (mean 51.3k), B 39.6-52.9k (49.5k), C 44.6-60.2k (51.4k), median 50.8k against 58.6k.

**Open failures, ranked:**
1. The 10-man cache (R15). Not time use (bots spend it as at 25), not deaths: Storm Power. Damage dealers hold it
   21% of their time against 45% at 25: one breaker frees the shaman a median 25 / 17 / 21 s into cycles 1-3, too
   late for a second cloud, so 3.6 clouds a pull; and a 10-man cloud's 15 yd leash holds a mean 2.2 dealers
   against 4 charges, so 58 of 111 clouds timed out with charges left. Both levers built in R16 (user R15 Q1 (b),
   Q2 (b)). The rest is roster: the same characters deal 55-70% of their 25-man rate, the arcane mage runs dry
   before 3:00 in 17 of 30 pulls; R15 Q3 decides after the window that judges R16.
2. Frozen Blows swings: w61 4 tank deaths in 30 pulls; w61b 10 swing deaths (8 pulls). Option (b), deliberate
   alternating taunts, is unbuilt (user: only if off-tanks still die after (c)).
3. 10-man pulls past 3:00 (B uld14, uld20): healers die and the raid follows. B sits at exactly 8 of 10 clean.
4. Ranged threat pulls at ~1:00 (w59 3; none in w61): not root-caused (R12).
5. Bots idle since the pull: none in w59-w61. Not Hodir code; `--deaths` tags them.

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
  alone once it has expired — held: last-wave ice 0 in w57-w61.
- R13: reader only — `--pace` map update gap, banner starved flag, `--deaths` idle tag — held.
- R14: a tank's Storm Cloud latches no receivers; late breakers on druid blocks only (user, R13 Q1 (c)),
  `_LATE_BLOCK_BREAKERS` 2 — held: w61 `tank 0` in all 30, priest ice after the last mage and shaman 0-2 s a wave
  (w59 2-22), cache A 6 → 8, B 8 → 9, C 9 → 8.
- R15: reader only — `--rates` (dealers' rate on him by buff state, Storm Power bot-seconds) — to use.
- R16: every ranged breaks while a mage or shaman block is up (`_HELPER_BLOCK_MIN_FREE` only after); a cloud's
  15 yd leash short of its charges is filled from 30 yd (`_STORM_CLOUD_COLLECT_FILL_LEASH`); `--storm` fill
  columns — to judge.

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
- 2026-11-28 (R15 Q3): decided after the window that judges Q1/Q2; the 10-man cache is waived if it then stays
  under about 5 of 10 per composition.

**Open questions:** R15 Q3 is applied after the next window (above). For the user: R15 Q2 (b) was sized as
touching ~20% of 25-man clouds; as built it fills about half (~11 latches a pull, two thirds across groups) beside
a 25n cache at 8 / 9 / 8 of 10. Recommended: keep, judged by the next 25n window (R16 "Next window").

## Round 16 (2026-11-28, on Custom c6a6c3b46)

**Data.** No new Hodir pulls: `window61-hodir.md` (25n) and `window61b-hodir.md` (10n), both on `26ff1522a`, as
read in R15 (deaths per pull there). This round builds the user's R15 answers. Scratch: the fill sized on both
windows' traces (per non-tank cloud before 3:00, dealers lacking Storm Power within 15 yd of the carrier at
landing against its landing charges, and those 15-30 yd out).

**Stop rules.** As R15: 25n polished (cache A 8, B 9, C 8 of 10, every pool valid); the 10n check fails on the
cache (A 1, B 0, C 1). Not stuck: the 10-man cache is picked for the second round, the first with a fix.

**Verdict on R15:** reader only, no build to judge; `--rates` gave the R15 sizing.

**Failure picked: the 10-man cache** (root cause in R15: Storm Power held 21% of dealers' time against 45% at
25, from one breaker at a time and a leash short of the charges).

**Fix** (user R15 Q1 (b), Q2 (b)):
- `HodirTargets.cpp` `GetHodirAssignedHelperBlock`: the `_HELPER_BLOCK_MIN_FREE` floor applies only when no mage
  or shaman block is up, or when the breakers are melee (a raid with no ranged); otherwise the budget is
  min(8, seats). A 10-man's three ranged go mage, then shaman, then one on the druid block; at 25 only C (9
  ranged) changes, 8 early breakers instead of 7.
- `HodirStorm.cpp` `LatchHodirStormReceivers`: each non-tank cloud new in the pass keeps `open`, its stack
  amount at landing less the dealers lacking Storm Power the 15 yd pass latched on it (holders latched within
  15 do not count); then the nearest dealers lacking Storm Power that no live cloud holds and no landed cloud's
  15 yd took are latched while within `_STORM_CLOUD_COLLECT_FILL_LEASH` 30 of its rally, until `open` is 0. They
  walk in for the shared pulse as every receiver does. `HodirCommon.h` gains the constant.
- Reader `--storm`: per cloud `fill N/M` (dealers lacking it 15-30 yd from the carrier at landing whose
  `hodir.receiver` named it within 2 s, and of them buffed by it), and a fill line with their fates. `latched_on`
  with a test in `tests/test_botobs.py`. Boss doc: the breaker and receiver paragraphs, § Pace 10-man,
  "What a trace answers".

**The fill at 25 is wider than R15 said.** On these traces it fires on 70 of 81 non-tank 10n clouds before 3:00
(~3.7 latches a pull) and on 150 of 285 at 25 (~11.2 a pull), not only the ~20% that time out (R15 Q2's figure).
A 25-man cloud can still be spent by healers or the last pulse, so some fill walks there may come back empty.
Replayed in landing order with latches kept: ~80% of the fill's latches at 10 and ~2/3 at 25 cross groups (a ranged
bot to a melee carrier, a melee one to a ranged or healer carrier), and 35 of 353 at 25 (~1.2 a pull) take a dealer
within 15 yd of a second cloud's carrier landing within 3 s; that cloud's leash then comes up short.

**Next window should show** (10n judges R16, 25n must hold):
- 10n `--blocks`: mage blocks free ~5 s and shaman ~9 s into a cycle (R15: 16 / 11 / 12 and 25 / 17 / 21 s).
  `--storm`: two clouds in cycles whose shaman freed by ~12 s, ~5+ clouds before 3:00 (3.6); fill ~4+ latches a
  pull, most buffed; clouds timed out with charges left well under 58 of 111; Storm Power a cloud to dealers over
  2.1. `--rates`: dealers' Storm Power share over 21%. Pace median over 50.8k (R15 sized +5-9k). Then R15 Q3.
- 25n: cache 8+ of 10 per composition. `--storm` fill ~11 a pull with fates mostly buffed, not `none`; `--walk`
  melee out of reach not over 28-31%. If the cache drops with the fill's fates mostly `none`, the fill at 25 is
  the first suspect.

**10/25, modes, player.** Both read who is present (ranged count, the cloud's charges at landing), not the raid
size; hard mode is only the timer. A player dealer is latched and counted like a bot, and block seats stay as
before.

**Shared code touched:** none (`tests/test_botobs.py` gains a Hodir test only).
