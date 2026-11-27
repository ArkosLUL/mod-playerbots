# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--shed`, `--blocks`, `--churn`; `--summary`
prints the Rare Cache verdict and flags a starved server). Rounds 1-13: `history/hodir.md`. Boss doc:
`docs/raids/ulduar/hodir.md`.

## State

**Status: in the loop** (rejoined 2026-11-26): the done rule now needs the Rare Cache (user). Without it he was
polished at 25 in window 14 (R8) and passed the 10-man check in window 16 (R9: 10n kills 0/1/2 deaths), confirmed in
windows 55d, 57 and 59. Window 59: B and C pass with the cache, A is short (6 of 10).

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him, 180000 ms, its time left is the aura's duration), so
the cache needs ~234.6k boss dps over 0-3:00; the report's hard mode column reads `-`, the reader's banner says
`kept` / `shattered`. Flash Freeze every ~48.5 s (9 s cast, landings ~0:57.5, 1:46, 2:34.5; the third cast starts
2:24.7-2:26.7, its blocks 2:34.9-2:36.6 with 23-25 s left on the timer; shelter on a Snowpacked Icicle 33174; blocks
spawn at +10 s, trapping helpers and the unsheltered, and wipe the fires); Frozen Blows 20 s, 15 s after each freeze:
25-40k swings (`63511`) on his holder plus a 3,999 raid tick every 2 s (`64545`); Biting Cold stacks on bots standing
still (shed by moving on two ticks in a row, or a Toasty Fire); icicles (small 33169, drift 33173 that lands as the
shelter); Freeze 17-20 s in. Freed helpers give Toasty Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd),
Storm Cloud → Storm Power (shaman, on a random player in 35 yd, tanks included; ×1.7-1.9 on a damage dealer) and
priest heals; freed mages also Melt Ice (64528), but a block no bot shoots still loses only 3-5% a second (R13);
breakers free them mage, shaman, druid, priest (R9), late only druids (R14). On a wipe he evades, despawns 20 s
(`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window; a ranged bot pulling him off a
tank (melee from Hodir at ~1:00, or a window swing); a bot idle since the pull dying to its own Biting Cold at ~0:28
(harness, R13; none in w59). Before R1, Biting Cold plus the raid tick killed ranged and healers; before R2, tanks
spent their buttons outside the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350 ms.
Window 59 ran quiet (218-234 ms).

**Compositions** (w59, build `9dcd80ed2`, one pull per pool, 30 valid, quiet): A, B, C 10/10 kills within 5 deaths,
cache kept A 6, B 8, C 9. Pace to the kill or 3:00: A 197-274k (mean 236k), B 223-264k (247k), C 232-262k (247k).
Misses at 3:00 (health left): A uld10 16.0%, uld19 12.6%, uld16 4.0%, uld25 3.9%; B uld26 5.0%, uld20 2.2%; C uld12
1.3%. Deaths 9 in 30: Frozen Blows swing 4 (tanks, 2:08-2:54), melee from Hodir 3 (ranged, 0:59, 1:02, 2:13), Ice
Shards 1, Frozen Blows tick 1.

**Open failures, ranked** (w59):
1. The cache on A. Not the roster: in kept pulls A's slots dealt 238k on Hodir, B's 240k, C's 238k. A's misses:
   uld25 lost 1.55 M to nine melee latched 30 s on the main tank's cloud (R14 fix); uld10 and uld19 are slow starts
   (first cloud on a tank or late shaman blocks, 7-8 clouds against ~11; uld10's second mage blocks 8-11 s against
   4-5, its ranged 10.3k a second on him against 14-17k; uld19's first mage blocks 12 s); uld16 melee carried 6 of
   11 clouds. Levers left: shaman blocks in cycles 2-3 (clouds per cycle), R6's option (d), more gear.
2. Frozen Blows swings: w59 4 tank deaths in 30 pulls, all in B and C (3 bear off-tanks, 1 warrior main tank).
   Option (b), deliberate alternating taunts, is unbuilt (user: only if off-tanks still die after (c)).
3. Ranged threat pulls at ~1:00 (w59 uld5, uld9, uld6 at 2:13): fire mages, his target flickering between both
   tanks and the mage; no threat column in the trace; not root-caused (R12).
4. Bots idle since the pull: none in w59 (5 in w57). Not Hodir code; `--deaths` tags them.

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
  Starlight's inner edge at his melee range — held for the breakers; he still stands 5+ yd off the hold.
- R7: Storm Power gather timed to pulse 4, cast hold, gather hold on reach / set behind — timing held, leash
  did not (R8).
- R9: block order mage, shaman, druid, priest, shaman blocks 3 breakers, budget 8 while a mage or shaman block is
  up; receivers latched at landing on the nearest carrier — w55d kept 16 of 30, w57 unstarved 11 of 18.
- R10: the tick drops the whole `HodirState` on a wipe — not testable (the test pulls never wipe).
- R11: `_HOLD_REAIM_GAP` 5 → 9; the hold bearing aims the tank he is on (off-tank: a quarter turn) — held: re-aims
  8.5 → 2.4-2.7 a pull (w59), his walking 244-275 yd; melee out of reach unchanged at 28-31%.
- R12: no helper block gets breakers while `65272` has under 30 s left (`_LAST_WAVE_CACHE_MS`), the 12% rule
  alone once it has expired — held: last-wave ice 0 in w57 and w59.
- R13: reader only — `--pace` map update gap, banner starved flag, `--deaths` idle tag — held (w59 cache 23 of 30
  on a quiet server against w57's unstarved 11 of 18).
- R14: a tank's Storm Cloud latches no receivers; late breakers on druid blocks only (user, R13 Q1 (c)),
  `_LATE_BLOCK_BREAKERS` 2 — to judge in the next window.

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 (R6 Q2): user kept 15.
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12; the last wave is skipped on the cache timer instead (R12).
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.
- Backing out R11 or R12 for window 57's cache drop (R13): the drop came from the starved server.
- Gathering receivers on a tank carrier's live spot (R14): not proposed; the tank moves with him, melee would stand
  in front of him through Frozen Blows windows, and parry haste on Hodir is unchecked.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.
- 2026-11-26 (R11 Q1): no helper block gets breakers while Shatter Chest's timer has under 30 s left; once it has
  expired, the 12% rule as before. Built in R12.
- 2026-11-27 (R13 Q1, replacing R11 Q2's "keep"): option (c), late breakers break druid blocks only, priest blocks
  are left to Melt Ice. Built in R14.

**Open questions:** none.

## Round 14 (2026-11-27, on Custom 5ffd42f1c)

**Data.** `window59-hodir.md` (session scratchpad `window59/window59/`, build `9dcd80ed2`, 30 of 30 valid, map update
218-234 ms median) and `hodir-hm-59.txt` (the cache per pull). All 30 traces read with `--pace --hold --buffs
--storm --blocks --walk --tanks --deaths`, plus scratch: boss damage per roster slot, receiver latches by carrier
role (now in `--storm`), per-cycle block health and breakers. Deaths per pull: uld19 2 (Ice Shards 2:19, Frozen
Blows tick 2:43, melee), uld6 2 (swing on the tank 2:11, melee from Hodir 2:13), uld2, uld20, uld17 1 each (swing on
the tank 2:50 / 2:54 / 2:08), uld5, uld9 1 each (melee from Hodir, ranged, 0:59 / 1:02), the rest 0.

**Stop rules.** Not polished: cache kept A 6, B 8, C 9 (every pull a kill within 5 deaths). Not stuck: no failure
picked three rounds.

**Verdict** (R13 reader only; R11 and R12 on a quiet window): cache 23 of 30 (w57 unstarved 11 of 18, w55d 16 of
30). R12: ranged on ice in the cache's last 30 s 0 in every pull. R11: re-aims 2.7 / 2.5 / 2.4 a pull (A / B / C),
his walking 275 / 244 / 265 yd, melee out of reach 30.8 / 29.9 / 27.6%: re-aims held, reach unchanged. No Biting
Cold death, no idle bot.

**What holds A back.** Not the roster (slot sums above). Per miss: uld25 below; uld10 had three melee latched on the
off-tank's first cloud (0.5 M), cycle 2's first mage block untouched ~4 s with its five breakers on it, 7 clouds
(cycle 2 2, cycle 3 1), ranged Storm Power 18%, 550 ranged bot-seconds on ice; uld19's first mage blocks 12.0 / 12.5
s (first fire 0:22.7), shaman blocks 19-24 s in cycles 1-2, 8 clouds, a DK and the ret at 6-7k; uld16's ranged held
Storm Power 27% (melee carried 6 of 11 clouds) and spent 47 s on late priest ice.

**Failure picked: receivers latched on a tank's cloud (bug).** `LatchHodirStormReceivers`
(`Jobs/HodirStorm.cpp:94-155`) latched dealers on every cloud that landed, a tank carrier's too, but a tank never
holds a rally: `HodirTick.cpp:33-34` seeds none for a tank and `IsHodirStormCloudSpreadDue`
(`HodirStorm.cpp:208-217`) is false for one, as the boss doc says ("tanks never carry"). Receivers walk to where the
tank stood at landing while it holds him elsewhere; once pulse 4 has passed, `msToWalk` stays negative, so
`reach melee` or the position node pulls them out and `hodir collect storm power` walks them back, for the cloud's
30 s. uld10 Uldeaf (rogue): rally (2006.4, -235.1), melee spot (2002.5, -243.1), a round trip every ~1.1 s from
0:22 to 0:48, 2.5k a second against its own 8.8k. uld25: nine melee on the main tank's cloud 0:19.8-0:49.9,
through the first fire window and lust, 2.4-6.7k a second against 7-16k: 1.55 M, the whole 1.65 M miss. Window 59:
132 latches on tank clouds (A 43, B 44, C 45) drew 28 Storm Power from those clouds; latched 78 / 55 / 77
bot-seconds a pull at 5.3 / 6.9 / 6.9k a second against the same bots' 11.2 / 12.7 / 10.7k: 0.46 / 0.32 / 0.29 M a
pull, 1.1-1.55 M in uld25, uld20, uld13, uld21, uld9. It alone covers the misses uld25 (A) and uld20 (B, 0.93 M
short), and nearly cost uld9 and uld21 (kept by 1.6 / 1.8 s).

**Fix.** `LatchHodirStormReceivers` skips a tank carrier (`PlayerbotAI::IsTank`, by spec for a player); its pulse
still buffs whoever stands within 3 yd. Cost: at most the 28 gathered Storm Power (~0.15 M each), net ~+2.0 / +0.7 /
+0.9k over 0-3:00 a pull, lumpy.

**Also built: the user's R13 Q1 (c).** `GetHodirAssignedHelperBlock` (`Jobs/HodirTargets.cpp`) seats no priest block
once no mage or shaman block is up, `_LATE_BLOCK_BREAKERS` 3 → 2 (one a druid block). The early phase is unchanged:
a priest block still takes a spare seat while a mage or shaman block is up. Window 59's late priest ice was 34 ranged
bot-seconds a pull (A 33, B 30, C 40, 2-22 s a wave): ~+2.6k over 0-3:00 on him.

**Reader.** `--storm` adds receivers latched by carrier role (latches, bot-seconds, damage a second then against
their own); `--blocks` splits the ice after the last mage and shaman by block kind. Tests in `tests/test_botobs.py`.

**10/25, modes, player.** Neither change depends on size or mode (hard mode is only the timer); 10-man keeps its one
late seat, on the druid. A player tank's cloud is skipped the same way (spec), a player dealer is latched as before,
block seats stay bots only.

**Next window should show:** `--storm` `tank 0` in every pull, ~1 tank cloud a pull still landing; `--blocks` priest
0 s after the last mage and shaman (w59 2-22 s a wave), druid unchanged; no healer-side deaths from priest heals ~9 s
later; cache A 7+, B 9, C 9-10 at w59's spread (uld25, uld20, uld12 convert). A's eighth needs no uld10 / uld19-type
slow start.

**Shared code touched:** none.
