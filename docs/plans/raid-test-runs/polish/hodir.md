# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--shed`, `--blocks`, `--churn`; `--summary`
prints the Rare Cache verdict and flags a starved server). Rounds 1-12: `history/hodir.md`. Boss doc:
`docs/raids/ulduar/hodir.md`.

## State

**Status: in the loop** (rejoined 2026-11-26): the done rule now needs the Rare Cache (user). Without it he was
polished at 25 in window 14 (R8) and passed the 10-man check in window 16 (R9: 10n kills 0/1/2 deaths), confirmed in
windows 55d and 57. R11 and R12 held their targets in window 57; the cache is still short.

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him, 180000 ms, its time left is the aura's duration), so
the cache needs ~234.6k boss dps over 0-3:00; the report's hard mode column reads `-`, the reader's banner says
`kept` / `shattered`. Flash Freeze every ~48.5 s (9 s cast, landings ~0:57.5, 1:46, 2:34.5; the third cast starts
2:24.7-2:26.7, its blocks 2:34.9-2:36.6 with 23-25 s left on the timer; shelter on a Snowpacked Icicle 33174; blocks
spawn at +10 s, trapping helpers and the unsheltered, and wipe the fires); Frozen Blows 20 s, 15 s after each freeze:
25-40k swings (`63511`) on his holder plus a 3,999 raid tick every 2 s (`64545`); Biting Cold stacks on bots standing
still (shed by moving on two ticks in a row, or a Toasty Fire); icicles (small 33169, drift 33173 that lands as the
shelter); Freeze 17-20 s in. Freed helpers give Toasty Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd),
Storm Cloud → Storm Power (shaman, ×1.7-1.9 on a damage dealer) and priest heals; freed mages also Melt Ice (64528),
but a block no bot shoots still loses only 3-5% a second (R13); breakers free them mage, shaman, druid, priest (R9).
On a wipe he evades, despawns 20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window; a ranged bot pulling him off a
tank (melee from Hodir at ~1:02, or a window swing); a bot idle since the pull dying to its own Biting Cold at ~0:28
(harness, R13). Before R1, Biting Cold plus the raid tick killed ranged and healers; before R2, tanks spent their
buttons outside the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350 ms.

**Compositions** (w57, build `42db19dba`, one pull per pool, 30 valid, no freeze): A 10/10, B 10/10, C 10/10 kills
within 5 deaths, cache kept A 2, B 6, C 4. Unstarved pulls only: A 2 of 4, B 5 of 7, C 4 of 7 (61%; w55d's unstarved
15 of 27). Unstarved misses at 3:00 (health left): A uld25 0.4%, uld19 13.7% (an idle bot); B uld26 2.3%, uld11 4.0%;
C uld27 1.1%, uld18 2.4%, uld6 12.0% (starved from 2:30). Deaths 16 in 30 pulls, 3 in the 18 unstarved: Biting Cold 5
(all idle bots), Ice Shards 6 (all starved), Frozen Blows swing 4 (3 starved; uld11's tank at 2:54), melee from Hodir
1 (uld15's ranged at 2:38).

**Open failures, ranked** (w57):
1. The cache on 226 (unstarved 11 of 18 kept, 4 of the 7 misses within 2.5% of his health). Where 0-3:00 loses it
   is in the boss doc § Pace: late druid and priest breakers 74 ranged bot-seconds a pull (R13 Q1), melee out of his
   reach 28% (10 points him walking), Storm Power missed by 14 leash dealers a pull. If B and A still miss after Q1,
   R6's option (d), more gear on the Hodir rosters, is what is left.
2. Bots idle since the pull (uld3, uld7, uld8, uld19, uld28 in w57; 8 Auriaya pulls of the same hours): no target,
   never move, AI acting every few seconds, dead at 0:25-0:32 to their own Biting Cold. Not Hodir code; handed to the
   orchestrator. `--deaths` tags them.
3. Frozen Blows swings: off-tank deaths stay ~1 in 10 pulls. Option (b), deliberate alternating taunts, is unbuilt
   (user: only if off-tanks still die after (c), which they rarely do).
4. Ranged threat pulls at ~1:02 (w55d C 2, w57 uld15 at 2:38): fire mages, his target flickering between both tanks
   and the mage; no threat column in the trace; not root-caused (R12).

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
  8.5 → 2.6 a pull, his walking 282 → 258 yd (re-aims ~80 → 32); melee out of reach unchanged at 28%.
- R12: no helper block gets breakers while `65272` has under 30 s left (`_LAST_WAVE_CACHE_MS`), the 12% rule
  alone once it has expired — held: last-wave ice 45 → 0 bot-seconds a pull, boss dps third landing to 3:00
  226k → 261k.
- R13: reader only — `--pace` map update gap, banner starved flag, `--deaths` idle tag.

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 (R6 Q2): user kept 15.
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12; the last wave is skipped on the cache timer instead (R12).
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.
- Backing out R11 or R12 for window 57's cache drop (R13): the drop came from the starved server.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.
- 2026-11-26 (R11 Q1): no helper block gets breakers while Shatter Chest's timer has under 30 s left; once it has
  expired, the 12% rule as before. Built in R12.
- 2026-11-26 (R11 Q2): no for now, the late breakers on druid and priest blocks stay; check again next round (R13 Q1
  re-asks with window 57's numbers).

**Open questions:** R13 Q1 (late breakers, with a druid-only option).

## Round 13 (2026-11-26, on Custom 709f739bb)

**Data.** `window57-hodir.md` (session scratchpad `window57/window57/`, build `42db19dba`, 30 of 30 valid, no
freeze) and `hodir-hm-57.txt` (the cache per pull), against `window55d-hodir.md` (`82c682723`). All 60 traces re-read
(scratch): pace per freeze cycle, `--walk`, `--blocks`, snapshot gaps, helper block health against breaker seats.
Deaths per pull: uld3 3, uld7 3, uld8 2, uld24 2, uld1, uld13, uld28, uld19, uld11, uld15 1 each, the rest 0.

**Stop rules.** Not polished: cache kept A 2, B 6, C 4 of 10. Not stuck: R11 and R12 each held their target.

**Which of R11 and R12 cost the cache: neither; a starved server did.** A RaidObs snapshot goes out on the first map
update past 250 ms (`RaidObsLifecycle.cpp:492-511`), so its gap is the map update time once that runs longer. Pulls
3-14 by start (uld2, uld14, uld9, uld4, uld1, uld3, uld7, uld8, uld13, uld10, uld28, uld24; runs 19:26-19:31) ran at
a 360-666 ms median gap (p90 770-998), the other 18 at 261-288, w55d at 238-291; the Hodir job overlapped Freya 25n
(job 8), Flame Leviathan 10n (job 7) and the Auriaya filler (job 10). Starved: 0-3:00 pace 195k, 1 kept, misses
3.6-26.1%, 13 deaths. Unstarved: 238k (w55d's unstarved 233k), 11 of 18 kept (15 of 27), 3 deaths.

**R11 verdict** (unstarved, A / B / C, w55d in brackets): re-aims 2.5 / 2.6 / 2.6 a pull (7.9 / 9.7 / 7.8); his
walking 254 / 275 / 243 yd (271 / 295 / 278), 32 yd of it after re-aims (~80); melee out of reach 25.9 / 30.2 / 26.6%
(25.0 / 30.0 / 26.5), him walking 9.4 / 10.3 / 9.5 points (8.9 / 11.9 / 9.8). Held on the re-aims; the walking target
(≤20 yd) is missed, and melee uptime did not move. No new tank death from it.

**R12 verdict:** ranged on last-wave ice 0 in all 30 pulls (w55d 28 / 74 / 30 a pull); boss dps from the third
landing to 3:00 225k / 274k / 267k (242k / 201k / 242k). Held; B, which spent most there, gained most (4 → 5 of 7).
A's 4 unstarved pulls ran slower throughout (234k / 232k / 225k a freeze cycle), uld19 with an idle melee.

**Idle bots** (all 5 Biting Cold deaths): uld3 Uldzat, uld7 Uldbar, uld8 Uldcar, uld19 Uldnar, uld28 Uledam (rogues,
feral druids, a death knight tank), dead 0:25-0:32 at 6-7 stacks. Each kept target 0 and never left its drop spot; in
uld19 Uldnar logged 16 actions from 40 s before the pull to its death against 121 for a neighbour, `hodir set dps
priority action` OK every
~12 s, then `loot roll`, `avoid aoe`. The same start shows in 8 Auriaya pulls of the same hours (1-4 melee each, often
roster slot `ar`, the feral druid) and in no w55d Hodir pull. Not Hodir code (the bot never reaches the encounter's
movers): the orchestrator's call (DC refresh or bot AI under load).

**Q1 numbers** (the user's R11 Q2, unstarved pulls): late breakers spent 74 ranged bot-seconds a pull before 3:00
(33-106; w55d 73), druid blocks 32, priest 34. At 14.1k a second on him (11.1-16.3) that is ~1.0 M, +5.8k over
0-3:00, 2.5% of his health. Melt Ice does not free those blocks soon: unseated druid and priest blocks lose 3.0-5.2% a
second after the first mage is free (seated ones 7-10). Those still up when the last mage or shaman is freed hold a
median 77% (druid) / 70% (priest) and die 6.8 / 6.7 s later; at 4% a second they would take a median ~10 / ~9 s more
(p90 ~15). At R9's Starlight sizing (−0.5k for 2.8 s later) that costs ~1.5-2k.

**Change:** reader only. `--pace` prints the 0-3:00 map update gap; the banner flags one over 350 ms
(`STARVED_GAP_MS`); `--deaths` tags a victim that never had a target nor moved 1 yd since the pull (`idle_since_pull`).
Tests in `tests/test_botobs.py`. Boss doc: § Pace (starved server, R11/R12 figures, late blocks), Melt Ice paragraph,
the re-aim bullet, "What a trace answers".

**Next window should show:** no strategy change, so judge R11 + R12 on a Hodir run whose banners carry no starved
flag: about the unstarved 11 of 18 (A ~5, B ~7, C ~6 of 10), still short of 8 each; no Biting Cold death unless
`--deaths` tags it idle.

**Questions (user).**
1. *Late breakers, again (your R11 Q2).* Once both mages and shamans are free, 3 ranged still break druid and priest
   blocks: 74 ranged bot-seconds a pull before 3:00, ~+5.8k over 0-3:00 if they shot Hodir instead (2.5% of his
   health; the unstarved misses were 0.4, 1.1, 2.3, 2.4, 4.0, 12.0 and 13.7%). R11 said Melt Ice frees those blocks
   anyway; window 57 says it does not: without breakers they would stay up a median ~9-10 s longer. Options: (a)
   keep as is; (b) no late breakers, net ~+4k, druids and their Starlight ~10 s later each cycle; (c) late breakers on
   druid blocks only, priest blocks left to Melt Ice, net ~+2.5-3k, Starlight untouched, priest heals ~9 s later.
   *Recommended: (c)*; it converts uld25 and maybe uld27 without betting on Starlight.

**Shared code touched:** none (`tests/test_botobs.py` gains Hodir tests only).
