# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--shed`, `--blocks`, `--churn`; `--summary`
prints the Rare Cache verdict). Rounds 1-11: `history/hodir.md`. Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: in the loop** (rejoined 2026-11-26): the done rule now needs the Rare Cache (user). Without it he was
polished at 25 in window 14 (R8) and passed the 10-man check in window 16 (R9: 10n kills 0/1/2 deaths), confirmed in
window 55d after the boss folder refactor (`2676bc65a`). R11 and R12 both wait for their first window.

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him, 180000 ms, its time left is the aura's duration), so
the cache needs ~234.6k boss dps over 0-3:00; the report's hard mode column reads `-`, the reader's banner says
`kept` / `shattered`. Flash Freeze every ~48.5 s (9 s cast, landings ~0:57.5, 1:46, 2:34.5; the third cast starts
2:24.7-2:26.7, its blocks 2:34.9-2:36.6 with 23-25 s left on the timer; shelter on a Snowpacked Icicle 33174; blocks
spawn at +10 s, trapping helpers and the unsheltered, and wipe the fires); Frozen Blows 20 s, 15 s after each freeze:
25-40k swings (`63511`) on his holder plus a 3,999 raid tick every 2 s (`64545`); Biting Cold stacks on bots standing
still (shed by moving on two ticks in a row, or a Toasty Fire); icicles (small 33169, drift 33173 that lands as the
shelter); Freeze 17-20 s in. Freed helpers give Toasty Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd),
Storm Cloud → Storm Power (shaman, ×1.7-1.9 on a damage dealer) and priest heals; freed mages also Melt Ice (64528)
every other block; breakers free them, mage, shaman, druid, priest (R9). On a wipe he evades, despawns 20 s
(`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window; a ranged bot pulling him off a
tank (melee from Hodir at ~1:02, or a window swing). Before R1, Biting Cold plus the raid tick killed ranged and
healers; before R2, tanks spent their buttons outside the windows.

**Compositions** (w55d, build `82c682723`, one pull per pool, 30 valid; uld3's first pull void, the server froze):
A 10/10, B 10/10, C 10/10 kills within 5 deaths (2:35-3:39, median 2:58), but clean with the cache only A 6, B 4, C 6
of 10, needs 8. Misses at 3:00 (health left): A uld25 2.2%, uld28 2.4%, uld7 10.9%, uld1 12.3%; B uld2 3.0%, uld17
7.2%, uld11 9.5%, uld29 10.1%, uld5 15.3%, uld26 22.0%; C uld27 2.1%, uld24 2.4%, uld3 7.8%, uld15 10.3%. So A and C
need ~+6k dps over 0-3:00, B ~+24k. Six kept kills had under 4.5 s to spare. Deaths 8 in 30 pulls: Frozen Blows swing
4 (tanks uld20, uld9; ranged uld20; melee uld30), melee from Hodir 2 (ranged uld18, uld24, both C, 1:02-1:03), raid
tick 1, Ice Shards 1 (uld20's four came 2:06-2:17).

**Open failures, ranked** (w55d):
1. The cache on 226 (16 of 30 kept). Where 0-3:00 loses it is in the boss doc § Pace ("Where 0-3:00 loses it"):
   helper ice (~490 ranged bot-seconds, 75 of them on druid and priest blocks Melt Ice frees anyway, 32-162 on the
   last wave before 3:00 in every miss), melee out of his reach 28% (11 points him walking), Storm Power missed by 14
   leash dealers a pull. R11 fixed the re-aim thrash (part of his walking), R12 the last wave (user's R11 Q1); R11 Q2
   (late druid and priest breakers) is deferred to R13.
2. Frozen Blows swings, 4 deaths in 3 pulls; off-tank deaths stay ~1 in 10 windows, Barkskin often up. Option (b),
   deliberate alternating taunts, is unbuilt (user: only if off-tanks still die after (c), which they rarely do).
3. Ranged threat pulls at ~1:02 (C 2): both fire mages, just before the first Frozen Blows window; in uld24 his
   target flickered between both tanks and the mage from the landing on, the mage having walked to a Storm Power
   carrier (R12). R6 saw the same on a fire mage shooting its block in a window. No threat column in the trace; not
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
  Starlight's inner edge at his melee range — held for the breakers; he still stands 5+ yd off the hold.
- R7: Storm Power gather timed to pulse 4, cast hold, gather hold on reach / set behind — timing held, leash
  did not (R8).
- R9: block order mage, shaman, druid, priest, shaman blocks 3 breakers, budget 8 while a mage or shaman block is
  up; receivers latched at landing on the nearest carrier — w16 shattered 3 of 3; w55d kept 16 of 30.
- R10: the tick drops the whole `HodirState` on a wipe — not testable (the test pulls never wipe).
- R11: `_HOLD_REAIM_GAP` 5 → 9; the hold bearing aims the tank he is on (off-tank: a quarter turn) — pending.
- R12: no helper block gets breakers while `65272` has under 30 s left (`_LAST_WAVE_CACHE_MS`), the 12% rule
  alone once it has expired — pending.

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 (R6 Q2): user kept 15.
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12; the last wave is skipped on the cache timer instead (R12).
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.
- 2026-11-26 (R11 Q1): no helper block gets breakers while Shatter Chest's timer has under 30 s left; once it has
  expired, the 12% rule as before. Built in R12.
- 2026-11-26 (R11 Q2): no for now, the late breakers on druid and priest blocks stay; check again next round.

**Open questions:** R11 Q2 comes back in R13 with window 56's numbers (`--blocks` "after the last mage and shaman").
If B still misses after R11, R12 and Q2, R6's option (d), more gear on the Hodir rosters, is what is left.

## Round 12 (2026-11-26, on Custom 616c370a8)

**Data.** No new window: the newest report is still window 55d (`window55d-hodir.md`, session scratchpad
`window55r/window55d/`), build `82c682723`, 30 of 30 valid, no wipe. R11 is merged (`6b4dff7bb`) but no window ran
on it. Deaths per pull as in R11 (uld20 4, uld9, uld30, uld18, uld24 1 each, the rest 0). Re-read all 30 traces'
`--blocks` and `--pace` for the last wave, and uld18's and uld24's threat deaths (scratch).

**Stop rules.** Not polished: cache kills A 6, B 4, C 6 of 10. Not stuck: R11 is untested and this round builds the
user's answer to R11 Q1.

**R11 verdict.** Not testable: no window on `6b4dff7bb`. Its checks stand (R11 in history): re-aims ≤2 a pull, his
walking after re-aims ≤20 yd a pull, off-tank new holds settling ~5.5 yd off, melee out of reach from him walking
under ~9%.

**Picked: the last wave on the cache timer** (a plan change, approved as R11 Q1). The third cast starts
2:24.7-2:26.7 and its blocks spawn 2:34.9-2:36.6, 23-25 s before the cache shatters, so its fire comes ~2:50 at best.
Ranged bot-seconds on those blocks before 3:00 (`--blocks`, new): every miss was over 12% at the landing and spent
32-162 (uld25 90, uld1 91, uld7 149, uld28 32; uld2 56, uld17 110, uld11 117, uld29 138, uld5 145, uld26 162; uld27
33, uld24 46, uld3 102, uld15 111). Kept pulls: 9 under 12% at the landing (0), 6 over it at 12.2-13.9% (3-30), uld30
killed him before it. Sized at each pull's ranged rate on him (`--blocks`, 11.0-14.8k a bot-second, so a ceiling) over
0-3:00, against its gap (`--pace`): uld25 +6.6k against 5.2k converts; uld27 +2.4/4.9k, uld28 +2.2/5.6k, uld24
+3.3/5.7k, uld2 +4.6/6.9k close about half, which R11's +3-5k may finish; the other nine stay 8-42k short.

**Fix** (Hodir files only): `CollectHodirBreakers` (`Jobs/HodirTargets.cpp`) seats no helper-block breaker while
`65272` on him has under `ULDUAR_HODIR_LAST_WAVE_CACHE_MS` 30000 left (`Aura::GetDuration`, DBC duration index 25 =
180000); once it has expired (aura gone), the 12% rule alone, as before. Trapped raiders keep their breakers
(`IsHodirTrappedAllyBreaker` untouched), and `blockRank` is left alone during the skip, as under 12%. Same timer at 10
and 25, both modes; with a player it only changes the bots' targets. Reader: `--blocks` prints, for a wave alive in
2:30-3:00, its bot-seconds on ice there (`cache_closing_ms`, tested). Boss doc: the helper-block paragraph, § Pace,
"What a trace answers".

**Next window should show** (`--blocks`): "0s in the cache's last 30s" in every pull (misses 32-162 now); no
ranged on helper ice from the third landing to 3:00 unless it is a trapped raider; cache kills A 7-8 (uld25, maybe
uld28), C 7-8 (uld27, uld24), B ~5 (uld2), with R11; no new deaths. If he is over 12% at 3:00, breakers resume on
that wave then. Watch boss dps over 2:45-3:00 in pulls over 12% at the third landing: the misses ran 114-164k at
117-162 s of last-wave ice and 215-230k at 32-56 s (between, mixed: uld25 291k at 90 s; four of the five worst are
B), so nothing seen says that wave's fire and clouds paid back, though gear confounds it.

**Second failure looked at, not fixed:** the ranged threat pulls (uld18, uld24). Both victims are fire mages, dead
1:02.9 / 1:03.1, just before the first Frozen Blows window. In uld24 his target went tank → mage (0:57.3) → tank →
off-tank → tank → mage (1:01.3-1:03.5), the mage having walked to a Storm Power carrier at 0:59.8 (`hodir collect
storm power`); uld18 shows only a 0.2 s target gap at the death. The trace has no threat column, so the cause is open
and the fix not small.

**Questions (user).** None new; R11 Q2 returns in R13 with window 56's figures.

**Shared code touched:** none.
