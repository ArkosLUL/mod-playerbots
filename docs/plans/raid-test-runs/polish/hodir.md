# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--buffs`, `--storm`, `--shed`, `--blocks`, `--churn`; `--summary`
prints the Rare Cache verdict). Rounds 1-10: `history/hodir.md`. Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: in the loop** (rejoined 2026-11-26): the done rule now needs the Rare Cache (user). Without it he was
polished at 25 in window 14 (R8) and passed the 10-man check in window 16 (R9: 10n kills 0/1/2 deaths), confirmed in
window 55d after the boss folder refactor (`2676bc65a`).

**Fight model.** One phase. Hard mode is a timer, not a toggle: a kill counts only if Hodir never cast Shatter Chest
`62501`, which goes out ~180 s after the engage (`65272` on him), so the cache needs ~234.6k boss dps over 0-3:00;
the report's hard mode column reads `-`, the reader's banner says `kept` / `shattered`. Flash Freeze every ~48.5 s
(9 s cast, landings ~0:57.5, 1:46, 2:34.5; shelter on a Snowpacked Icicle 33174; blocks spawn at +10 s, trapping
helpers and the unsheltered, and wipe the fires); Frozen Blows 20 s, 15 s after each freeze: 25-40k swings
(`63511`) on his holder plus a 3,999 raid tick every 2 s (`64545`); Biting Cold stacks on bots standing still (shed
by moving on two ticks in a row, or a Toasty Fire); icicles (small 33169, drift 33173 that lands as the shelter);
Freeze 17-20 s in. Freed helpers give Toasty Fire (mage; Singed), Starlight (druid, +50% haste, 3 yd), Storm Cloud
→ Storm Power (shaman, ×1.7-1.9 on a damage dealer) and priest heals; freed mages also Melt Ice (64528) every
other block; breakers free them, mage, shaman, druid, priest (R9). On a wipe he evades, despawns 20 s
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
   helper ice (~490 ranged bot-seconds, 75 of them on druid and priest blocks Melt Ice frees anyway, 30-150 on the
   last wave before 3:00), melee out of his reach 28% (11 points him walking), Storm Power missed by 14 leash
   dealers a pull. R11 fixed the re-aim thrash (part of his walking); Q1 and Q2 below are the plan levers.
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
  Starlight's inner edge at his melee range — held for the breakers; he still stands 5+ yd off the hold.
- R7: Storm Power gather timed to pulse 4, cast hold, gather hold on reach / set behind — timing held, leash
  did not (R8).
- R9: block order mage, shaman, druid, priest, shaman blocks 3 breakers, budget 8 while a mage or shaman block is
  up; receivers latched at landing on the nearest carrier — w16 shattered 3 of 3; w55d kept 16 of 30.
- R10: the tick drops the whole `HodirState` on a wipe — not testable (the test pulls never wipe).
- R11: `_HOLD_REAIM_GAP` 5 → 9; the hold bearing aims the tank he is on (off-tank: a quarter turn) — pending.

**Tried and rejected:**
- Closing the cache gap at 226 with strategy levers (R6): sized ~18-21k against 20-27k, not reliable; user (a)/(c),
  reopened by the 2026-11-26 done rule.
- Collect leash 15 → 20 (R6 Q2): user kept 15.
- `_LAST_WAVE_HEALTH_PCT` 12 → 17 (R8): user kept 12 (cache not wanted then; Q1 asks again on the timer).
- A facing fix for the outbound melee hop (R4/R5): worth at most half of 0.3-1.6k dps.
- Moving the drop back north (R3 Q1): kept south, as a real raid enters there.
- Second shaman block ahead of the second mage's last two breakers (R9): not proposed; it delays the second fire.

**User answers in force:**
- 2026-11-22: tank defensives option (c), one button per window; (b) alternating taunts only if off-tanks still die.
- 2026-11-22: shed Biting Cold with short hops (~1 yd) on the fork's jump code, not upstream PR #3014.
- 2026-11-26: the done rule includes the Rare Cache (a kill before the 3:00 Shatter Chest), reversing 2026-11-22/23's
  "polished at 25 without the cache"; Hodir rejoins the loop.

**Open questions:** R11 Q1 (last wave on the cache timer, recommended yes) and Q2 (no late breakers on druid and
priest blocks, recommended yes). If both are built and B still misses, R6's option (d), more gear on the Hodir
rosters, is what is left.

## Round 11 (2026-11-26, on Custom 866140543)

**Data.** Window 55d's report (`window55d-hodir.md`, session scratchpad `window55r/window55d/`) and `hodir-hm.txt`
(the cache per pull), build `82c682723`, 30 of 30 valid, no wipe; R10 changed nothing these pulls exercise. Deaths
per pull as in R10 (uld20 4, uld9, uld30, uld18, uld24 1 each, the rest 0). Every trace re-read: `--pace`,
`--blocks`, `--storm`, `--hold`, `--churn`, scratch splits by freeze cycle, then `--walk` (new).

**Stop rules.** Not polished: cache kills A 6, B 4, C 6 of 10. Pace is picked again on the user's reopening of the
cache (2026-11-26), so the R6 stop does not apply.

**R10 verdict.** Not testable: no pull wiped, and nothing else changed.

**Where the damage goes missing (0-3:00).** Kept and missed pulls run level to the second landing (1:46): boss dps
249k / 245k from the first landing to the second. After it they split, 269k against 214k to the third landing and
243k against 198k after it; there the misses had dealers on Storm Power 32% against 52% (ranged) and ranged on ice
31% / 37% against 22% / 2%. Per pull, sized at ~14k a ranged bot-second on him and ~160k for the melee in reach:
- Helper ice ~490 ranged bot-seconds; 75 of them go to druid and priest blocks after both mages and shamans are free
  (~1.0 M), which Melt Ice frees a median 9.5 s after the first mage anyway (Q2).
- The last wave (third landing ~2:34.5, over 12% in all 14 misses at 14.8-29.8%) took 30-150 ranged bot-seconds
  before 3:00, ~0.3-1.6 M; alone that converts uld25 and halves the gap on uld27, uld28, uld24, uld2 (Q1).
- Melee bots out of his reach (10.33 yd) 27.9% of alive time: him walking off them 11.0, freeze casts 4.0, the
  pull 3.7, Storm Power collect 2.8, dodges 2.8, set behind 1.3, avoid aoe 0.7. He walked 285 yd a pull: after a
  landing 72, re-aims ~80 (the tanks' anchor moves), new holds 49, the pull 46.
- Storm Power: 14.2 leash dealers a pull got nothing from a cloud (4.8 with a Flash Freeze inside the carry, 3.7
  walked but not inside when it emptied, 2.2 cloud timed out); at pulse 4 only 39% of due receivers were parked;
  melee carriers stood off their rally 55% of the carry (walking back 22, dodge 11, reach melee 10).

**Picked: the hold re-aim (a bug).** `UpdateHodirHold` (`Jobs/HodirTanks.cpp`) re-takes the bearing once he has
stood over `_HOLD_REAIM_GAP` 5 off the point for 2 s, and the boss doc said he then stops within 1-2 yd. He does not:
the hold settles a median 5.4 yd off its point after a new hold with the main tank on him (re-aims 4.8, p90 ~8),
7.9 with the off-tank (re-aims 5.9), so the re-aim fires inside its own noise, 8.1 a pull, each walking him 6-12 yd
and leaving him 5-6 yd off again. Second cause, same function: the bearing is always taken for the main tank's spot
(`HodirTankSpot`, off-tank at bearing − 90°), but the off-tank holds him in the Frozen Blows windows, where a quarter
of new holds (43 of 170) and half the re-aims (105 of 218) are taken: he trails toward the off-tank's square spot,
not onto the point. He stood >5 yd off it 41% of the time outside Frozen Blows, 63% inside.

*Review:* the lane's figures came from `--walk` labelling the main tank as the busier `hodir.tankhold` writer,
which ties (each tank writes on change only) and swapped the tanks in 6 of 30 pulls (uld29's and uld30's
"off-tank" new holds were the main tank's, outside a window). The reader now takes the tank on him most outside
Frozen Blows; the figures above are re-measured over the 30 counted pulls. The fix stands, at a smaller share.

**Fix** (Hodir files only): `_HOLD_REAIM_GAP` 5 → 9, above the settle spread, so a re-aim answers a real shove (a
knockback, a shelter run) and not the hold's own slop. `HodirHoldBearing` takes the bearing for whichever tank he
is on: with the assist tank 0 holding, a quarter turn more, so its spot (bearing − 90°) lies past the point; the
main tank's falls square to it and a Frozen Blows taunt either way still finds him inside its chase stop. A
non-tank on him keeps the main tank's geometry. Same code at 10 and 25, both modes, and with a player tank (the
bearing reads his victim, not who is a bot). Reader: `--walk` (walking by cause, where each new hold or re-aim left
him by the tank on him, off-point share in and out of Frozen Blows, melee out of reach by cause), with tests. Boss
doc: the hold bullets and § Pace.

**Next window should show** (`--walk`): re-aims ≤2 a pull (8.1), his walking after re-aims ≤20 yd a pull (~80),
new holds with the off-tank on him settling ~5.5 yd off like the main tank's (7.9), melee out of reach from him
walking under ~9% (11.0); no new tank or Frozen Blows death. Pace +3-5k, too little for B alone.

**Questions (user).**
1. *The last wave on the cache timer.* The third landing is always ~2:34.5, 25.5 s before the cache shatters, and
   its helpers pay back almost nothing before 3:00 (a fire at ~2:49 at best, clouds 2:49-2:53, Starlight ~2:55).
   Today it is skipped only when he is under 12% (`_LAST_WAVE_HEALTH_PCT`, which you kept in R8 when the cache was
   not wanted); in all 14 misses he was over it and ranged spent 30-150 bot-seconds there. Option: no helper block
   gets breakers while Shatter Chest's timer (`65272` on him) has under 30 s left; once it has expired, the 12% rule
   as now. *Recommended: yes.*
2. *Late breakers.* Once both mages and shamans are free, 3 ranged still break druid and priest blocks (your R8
   plan); freed mages Melt Ice every block anyway (dead a median 9.5 s after the first mage is free). That is ~75
   ranged bot-seconds a pull (~1.0 M, ~6k dps over 0-3:00) for Starlight a few seconds sooner and priest heals.
   Option: 0 late breakers. *Recommended: yes*; together with Q1 and R11 that is ~+12-16k on the slow pulls, enough
   for A and C, not yet for B.

**Shared code touched:** none.
