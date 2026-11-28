# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--rates`, `--shed`, `--blocks`, `--churn`;
`--summary` prints the Rare Cache verdict and flags a starved server). Rounds 1-14: `history/hodir.md`. Boss doc:
`docs/raids/ulduar/hodir.md`.

## State

**Status: 25-man polished with the Rare Cache; the 10-man check fails on the cache alone.** Build `26ff1522a`
(R14): window 61 (25n, quiet) kept the cache A 8, B 9, C 8 of 10, all 30 clean kills. Window 61b (10n, one pull
per pool, quiet) cleared the kill rule (clean A 10, B 8, C 10) but kept the cache A 1, B 0, C 1. Waiting on the
user's R15 questions; no strategy change is queued.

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
mage, shaman, druid, priest (R9), late only druids (R14). A 10-man has one helper of each kind, four 44,270 hp
blocks and three ranged, so one breaker at a time (`_HELPER_BLOCK_MIN_FREE` 2). On a wipe he evades, despawns 20 s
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
   21% of their time against 45% at 25: one breaker frees the shaman a median 23 / 16 / 20 s into cycles 1-3, too
   late for a second cloud, so 3.7 clouds a pull; and a 10-man cloud's 15 yd leash holds a mean 2.2 dealers
   against 4 charges, so 58 of 111 clouds timed out with charges left. Levers are plan changes: R15 Q1, Q2. The
   rest is roster: the same characters deal 55-70% of their 25-man rate, the arcane mage runs dry before 3:00 in
   17 of 30 pulls.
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

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 for every cloud (R6 Q2): user kept 15. R15 Q2 asks only about clouds the 15 leaves short.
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

**Open questions:** R15 Q1 (10-man breakers), Q2 (cloud receivers when the leash is thin), Q3 (if both fall short).

## Round 15 (2026-11-28, on Custom 0e27a9932)

**Data.** `window61-hodir.md` (25n, session scratchpad `window61/window61/`) and `window61b-hodir.md` (10n,
`window61b/window61b/`), both on `26ff1522a`, 30 of 30 valid each, map update 227-234 / 215-218 ms. All 60 traces
read with `--pace --storm --blocks --walk --deaths --tanks`, the 10n ones also `--hold --singed --buffs`; scratch:
per-bot damage on him and on ice by class, time budget by mover at 10 against 25, fires by distance from the centre,
dealers' rate by buff state (now `--rates`), mana. Deaths per pull: w61 uld6, uld20, uld27, uld12 1 each (tank,
Frozen Blows swing 2:07 / 2:01 / 2:59 / 2:11), uld7 (melee, swing 1:07), uld26 (ranged, swing 1:15), the rest 0.
w61b uld20 wipe 11 (healers first: Freeze 1:25, tick 2:09), uld14 6 (tick 2:11, Ice Shards 2:18, then Biting Cold
×3 and a tick 3:47-4:04), uld7 5 (swing 1:17, Biting Cold 2:13, then 2:59-3:53), uld21 3, uld12 2, uld27 2, one
each in uld3, uld6, uld19, uld24, uld13, uld29, uld11, the rest 0.

**Stop rules.** 25n polished: every pool valid, at least 8 of 10 clean kills with the cache kept per composition
(A 8, B 9, C 8). The 10n check fails on the cache (A 1, B 0, C 1), its kills clean A 10, B 8, C 10. Not stuck: the
10-man cache is picked for the first time.

**Verdict on R14** (w61 against w59): `--storm` `tank 0` in all 30 pulls; priest ice after the last mage and
shaman 0-2 s a wave (w59 2-22), druid 35 bot-seconds a pull; cache A 6 → 8, B 8 → 9, C 9 → 8 (C's misses are
uld27, a 4:02 kill, and uld12): held.

**Failure picked: the 10-man cache.** Median 50.8k against 58.6k (A 51.3, B 49.5, C 51.4k means); uld18 60.2k and
uld19 58.5k kept. Root cause, with what was ruled out:
- *Not time use.* Ranged at 10 cast 55% of their time standing (25: 52%), move by the position node 11% (10%),
  shed 8% (5%), dodge 7% (7%); melee likewise, out of his reach 16-21% at both sizes.
- *Roster, not Hodir:* the same characters deal 55-70% of their 25-man rate (uld9 DK 16.4 → 8.9k, rogue 14.0 →
  9.6k, lock 12.9 → 8.3k); the 10-man pick (lock, hunter, enh, DK, arcane mage, rogue) has no Replenishment and its
  mage, 4.7k on him, is under 5% mana before 3:00 in 17 of 30 pulls (median 2:42).
- *What the strategy sets: Storm Power.* `--rates` over the 30 pulls: melee 7.1k a second unbuffed, 13.1k with
  Storm Power alone; ranged 5.2k / 9.4k (Starlight 7.8k, fire 6.9k). Dealers hold it 228 bot-seconds a pull, 21% of
  their time, against 45% at 25 (1,452); across the 30 pulls it tracks pace at r = +0.68 (fire time +0.33).
- *Why so little:* (1) one breaker (`HodirTargets.cpp` `GetHodirAssignedHelperBlock`, three ranged less
  `_HELPER_BLOCK_MIN_FREE` 2) frees the mage a median 15 / 10 / 12 s and the shaman 23 / 16 / 20 s into cycles 1-3;
  a cloud lands ~3.5 s after its shaman and repeats 30 s later only if the shaman was free by ~12 s, so 71 of
  the first 90 cycles had one cloud, 18 two: 3.7 clouds a pull before 3:00 against 6 possible.
  (2) `LatchHodirStormReceivers` latches dealers within 15 yd of the rally: a mean 2.2 at landing against a
  10-man cloud's 4 charges (under 4 in 91 of 113), so 58 of 111 clouds ran out their 30 s with charges left (w61:
  60 of 300) and dealers took 2.1 Storm Power a cloud (healers and tanks 0.9). 27 clouds (24%) went to tanks,
  which latch nobody (R14).
- *Also measured, not picked:* fire alive 88 s a pull, 60 s of it within the 25 yd hold leash (all held), 84 s
  within 35; held-fire boss dps ~57k against ~48k otherwise, so a 35 yd leash is worth ~+1.2k. Singed means 3.4-17.0
  stacks; ranged prefer Starlight over a fire even when no fire is held.

**Classification: plan changes** (breaker counts and who a cloud latches are assignments), so no strategy code.

**Questions (user).**
1. *10-man breakers.* A 10-man's three ranged keep two on Hodir, so one bot breaks four 44k blocks in turn and the
   shaman comes free too late for its cloud to repeat inside the freeze cycle (above). Options: (a) keep; (b) while a
   mage or shaman block is up every ranged breaks, the two-on-him floor applying only once both are free; three
   breakers should free the mage ~5 s and the shaman ~9 s in, for ~2 more clouds a pull and the fire ~5-8 s sooner
   a wave: ~+3-5k at 10. At 25 only C changes (9 ranged: 8 early breakers instead of 7); A and B already field 8.
   *Recommended: (b).*
2. *Cloud receivers when the leash is thin.* (a) keep the 15 yd latch (your R6 Q2); (b) when the leash holds fewer
   dealers lacking Storm Power than the cloud has charges, also latch the nearest others within 30 yd of the rally
   until it does; they walk in for the shared pulse as now. A melee bot walking out to a ranged or healer carrier
   gives up ~8 s of swings for 30 s at ×1.8: ~+2-4k at 10 (more with Q1's extra clouds); at 25 it touches only the
   ~20% of clouds that time out today. *Recommended: (b), built with Q1 (b) in one round*: separate lines judge
   each (`--blocks` block lives and `--storm` clouds per cycle; `--storm` Storm Power a cloud and clouds timed out).
3. *If both still leave the 10-man short.* Dealers at the 25-man's 45% would be worth ~6-9k, about the whole gap,
   but Q1 and Q2 together size ~+5-9k against a 7.8k median gap, so 8 of 10 per composition is not assured.
   Options then: (a) waive the cache for the 10-man check (it passes on clean kills today); (b) change the 10-man
   DPS pick (outside Hodir: Replenishment, a mage that holds mana). *Recommended: decide after the window that
   judges Q1/Q2; (a) if the cache stays under ~5 of 10 per composition.*

**Reader.** `--rates`: per role the damage dealers' rate on Hodir by the buffs held (Storm Power, fire, Starlight,
alone or together, states under 5 s dropped), and their Storm Power bot-seconds and share of time alive over 0-3:00.
Tests in `tests/test_botobs.py` (`buff_state`, `rate_table`; the renderer smoke test runs it). Boss doc: § Pace,
the 10-man paragraph; the reader paragraph.

**10/25, modes, player** (for Q1/Q2 if built): both read who is present (ranged count, cloud charges), not the raid
size; hard mode is only the timer. Block seats stay bots only; a player dealer is latched like a bot and a player
carrier's rally works as now.

**Next window should show:** no strategy change; nothing to judge for Hodir until the user answers.

**Shared code touched:** none (`tests/test_botobs.py` gains Hodir tests only).
