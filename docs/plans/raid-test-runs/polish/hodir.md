# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--aggro`, `--buffs`, `--storm`, `--rates`, `--shed`, `--blocks`,
`--churn`; `--summary` prints the Rare Cache verdict and flags a starved server). Rounds 1-16: `history/hodir.md`.
Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: not polished; both sizes wait on the user (R17 Q1-Q3).** Build `e976e0bd8` (R16, plus the shared change
that opens a boss's default gate only while it is in progress): window 63 (25n and 10n, quiet, 214-218 ms), 60 of
60 clean kills. Rare Cache kept 25n A 9, B 9, C 5 of 10 (w61: 8, 9, 8); 10n A 5, B 4, C 4 (w61b: 1, 0, 1).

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
10-man has one helper of each kind, four 44,270 hp blocks and three ranged. Inside his 10.33 yd melee range 110% of
his victim's threat takes him (130% outside); bots on him set `neglect threat`, each taunt only matches top threat,
and taunts on him diminish (`flags_extra` 0x80000: 100/65/42/27%, then immune until 15 s after the last fades). On a
wipe he evades, despawns 20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers re-frozen.

**What kills raids** (now): the off-tank under Frozen Blows swings inside a window (w63 6 in 60 pulls: C's bear 4,
A's blood DK 2), kills stay clean; a ranged inside his melee range pulling him at ~1:00-1:15 (w63 3 deaths, all in
cache misses, R17); at 10, pulls past 3:00 lose healers and dealers to the tick and Biting Cold. Before R1, Biting
Cold plus the raid tick killed ranged and healers; before R2, tanks spent their buttons outside the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350.

**Compositions** (build `e976e0bd8`, w63):
- 25n: clean 10/10/10; cache A 9, B 9, C 5. Pace (0-3:00, or to the kill) mean A 257.8k, B 254.6k, C 240.9k (w61
  248.2, 248.9, 240.6). Misses: A uld19 224.9k; B uld26 232.1k; C uld9 215.7k and uld18 218.2k (a ranged lost to a
  threat pull at 0:59 / 1:08), uld27 220.2k (bear 2:03), uld12 226.9k, uld24 233.5k. Deaths 6 in 30.
- 10n: clean 10/10/10; cache A 5, B 4, C 4, kills a median 3:02 (3:30); pace mean 57.7-58.4k (w61b 49.5-51.4k);
  the 17 misses 1.1-7.7k short, median 3.1k. Deaths 7 in 30.

**Open failures, ranked:**
1. The 10-man cache (R15-R16). R16 held its mechanics (R17 verdict); what is left is roster-bound (R15: the same
   characters deal 55-70% of their 25-man rate, the arcane mage dry before 3:00). R17 Q1.
2. 25n C's cache, 8 → 5: not the fill; the eighth early breaker R16 gave C costs ~3-4k (R17 Q2), two misses lost a
   ranged to a threat pull, the rest spread.
3. Frozen Blows swings on the off-tank: w61 4 tank deaths at 25, w63 4 at 25 and 2 at 10. Option (b), alternating
   taunts, is unbuilt (user: only if off-tanks still die after (c)), and taunt DR caps it at four taunts a stretch.
4. Ranged threat pulls inside his melee range (R17, root-caused; R17 Q3).
5. Bots idle since the pull: none since w59. Not Hodir code; `--deaths` tags them.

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
- R17: reader only — `--aggro` (who else he turned on, ranged in his melee range by stand).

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
- 2026-11-28 (R16): keep the 30 yd fill as built and judge it on window 63's 25n; judge whether the fill or Q1 (b)
  cost C its cache; R15 Q3 (waive the 10-man cache under about 5 of 10) goes to the user as a question, not applied.

**Open questions:** R17 Q1 (the 10-man cache), Q2 (C's eighth breaker), Q3 (ranged in his melee range), below.

## Round 17 (2026-11-28, on Custom 1843b6881)

**Data.** `window63-hodir-25n-job1.md` and `window63-hodir-10n-job2.md` (session scratchpad `window63/window63/`),
both after `e976e0bd8`, 30 of 30 valid each, map update 214-218 ms. All 60 traces and window 61 / 61b's 60 read with
`--summary --pace --storm --blocks --rates`; `--aggro` (new) on all 120; `--deaths --tanks --hold --walk` on the
death pulls. Deaths per pull, 25n: uld6 1 (bear swing 1:13), uld9 1 (destro warlock, his melee 0:59.7), uld28 2
(blood DK swings 1:18, 2:04), uld18 1 (fire mage swing 1:08.3), uld27 1 (bear swing 2:03), the rest 0. 10n: uld6 1
(bear swing 1:15), uld9 2 (affliction warlock swing 1:04.9, hunter tick 2:59), uld27 3 (bear swing 2:57, healer
tick 2:59, warlock melee 3:06 after it), uld13 1 (melee Biting Cold 3:01), the rest 0.

**Stop rules.** Not polished: 25n C kept the cache 5 of 10, the 10n check A 5, B 4, C 4 (every pool valid, all 60
clean kills). Not stuck: the 10-man cache had R15 and R16 and goes to the user (Q1), not a third pick.

**Verdict on R16** (w63 against w61 / w61b, per composition):
- 10n breakers (medians A/B/C): last mage free in cycle 1 14.5/15.8/15.9 → 9.5/9.4/8.6 s, cycles 2-3 9-13 → 5-7;
  last shaman 23.9/22.1/25.0 → 14.6/14.4/14.2, then 16-24 → 9-13 (sized ~5 / ~9); clouds before 3:00 3.5-3.7 →
  5.1-5.6. Held.
- 10n fill: 4.1/6.0/4.5 latches a pull, 3.0/5.0/3.9 buffed; timed out with charges left 58 of 113 → 56 of 163;
  dealers' Storm Power 2.2 → 2.75 a cloud, 20-22% → 36-46% of their time. Held. Pace mean +7k (sized +5-9k).
- 25n fill: 12.7/11.6/13.4 latches a pull, 69/66/75% buffed (not `none`); timed out 60 of 314 → 31 of 301; Storm
  Power share 46.3/47.3/42.3 → 51.0/48.4/45.1%. Held; A and B, where only the fill changed, paced +9.6k / +5.7k.
- 25n C breakers (7 → 8 early): helper ice 125 → 142 bot-seconds a cycle (A 132 → 130, B 123 → 125), all of it
  after both mages were free (56 → 70) while shaman blocks were up, i.e. on the second druid block; last shaman
  free 19.0/14.3/15.8 → 18.2/15.0/16.2 s, unchanged. ~51 ranged bot-seconds a pull at ~15k on him: ~0.75 M, ~3-4k
  over 0-3:00 less an earlier second Starlight.

**What cost C its cache** (the user's question): not the fill; the eighth breaker ~3-4k, enough for uld24 (1.1k
short) only. C's mean pace held (240.6 → 240.9k), its median fell 248.0 → 238.2k: w61's two misses were outliers
(207.6k, 183.8k), w63's five sit 1.1-18.9k short. uld9 (18.9k) and uld18 (16.4k) each lost a ranged at ~1:00 to a
threat pull (~10k each, plus his walk off the hold), uld27 its bear at 2:03. One build, so no regression called.

**Failures ranked** (all 60 pulls): Frozen Blows swings on the off-tank 6, ranged threat pulls 3, the late 10-man
tick 2, Biting Cold 1, melee after a tank death 1. The off-tank deaths came in clean kills, 3 of their 5 pulls kept
the cache, and their remaining lever is option (b), which taunt DR caps (fight model): not re-proposed. Picked: the
ranged threat pulls, every one in a cache miss.

**Root cause: ranged stand inside his 10.33 yd melee range, where 110% pulls him** (`ThreatManager::ReselectVictim`,
`ThreatManager.cpp:690-697`). `--aggro` over w61-w63: ranged in his reach 127-165 bot-seconds a pull at 25 (w61),
156-181 (w63, C highest with its eighth breaker), 36-44 / 49-72 at 10; by stand at 25 block 36-38% (the position
node stands down for breakers, R5), Starlight 21-23% (mostly 3-9 yd from him: he walked onto them), shelter 15%,
cloud or gather walks 11-13%; at 10 shelter 24-33%, block 15-31%, Starlight 16-25%. 24 of the 27 times he turned on a
ranged after 0:05 with both tanks up began inside 10.5 yd, 21 on warlocks; 8 of all 30 ranged turns began in the
shelter during the cast. Deaths:
- 25n uld9 (`603_9_hodir_1795863201`): destro warlock carrying a cloud walked its rally (`hodir spread storm cloud`
  0:59.09) to 8.6 yd of him; one 27,354 melee hit at 0:59.726, between two snapshots on the paladin.
- 25n uld18 (`603_18_hodir_1795863213`): fire mage breaking a block, still while he came 27.7 → 1.4 yd (0:58-1:01);
  turned on at 1:08.07 at 3.4 yd, swing 1:08.28.
- 10n uld9 (`603_82_hodir_1795863445`): affliction warlock in the shelter through the first cast (0:48.7-0:57.7,
  `hodir move snowpacked icicle` 0:52.6), 10.2-10.4 yd off, turned on at 0:53.2 and 0:56.25 (Storm Power 0:56.26),
  held 8.8 s; taunts at 1:01.4-1:02.9, after three at 0:53.3-0:53.9, never took him off; swing 1:04.91. Taunt
  DR: his `flags_extra` 524289 carries 0x80000 (`data/sql/base/db_world/creature_template.sql:26403`; no update
  clears it).

**Classification: plan changes** (where ranged stand, a threat rule), so no strategy code. Reader: `--aggro`
(`turned_on`, `mark_at`, `placed_by`, `stand_shares`, tested). Boss doc: breaker and fill paragraphs, § Pace 10-man,
reader paragraph, Still open (threat pulls, taunt DR); `raid-mechanics-lessons.md` names Hodir among the taunt-DR
bosses.

**Questions (user).**
1. *The 10-man cache (your R15 Q3).* R16 nearly doubled the 10-man's Storm Power, and kills now keep the cache
   5 / 4 / 4 of 10, at the line you set. The 17 misses are a median 3.1k short, and what is left sits in the
   roster, not in Hodir's code. (a) waive the cache for the 10-man check (it passes on clean kills, 30 of 30);
   (b) change the 10-man DPS pick (outside Hodir: Replenishment, a mage that keeps mana). *Recommended: (a).*
2. *C's eighth breaker.* At 25 R16 changed only C (9 ranged: 8 early breakers, not 7). The eighth breaks the second
   druid block while shaman blocks are up and frees no shaman sooner, ~3-4k. (a) keep; (b) once both mages are free,
   breakers past the two-on-him floor take only shaman seats: C goes back to 7 there, nothing changes at 10 or in A
   and B. *Recommended: (b).*
3. *Ranged inside his melee range.* 110% of the tank's threat pulls him there, and rescue taunts can meet his taunt
   DR; three deaths in w63, all in cache misses. (a) keep; (b) a ranged bot inside his melee range + 2 yd holding
   90%+ of the top tank's threat on him steps out to the nearest spot outside it that still reaches its target,
   breakers and Starlight stands included; (c) the same for every ranged, whatever its threat. Neither reaches the
   shelter, where a bot that steps out during the cast is frozen: 8 of the 30 ranged turns over w61-w63 began
   there, w63's 10-man death among them. *Recommended: (b)*: only the dealers near the top pay the walk, and
   warlocks were 21 of 27 turns.

**Next window should show:** no Hodir strategy change; a window on this code re-reads C's 25n cache on a second
build sample and tests nothing new.

**10/25, modes, player.** Nothing built; Q2 and Q3 read who is present (seats, threat), and a player's own
position and threat stay the player's.

**Shared code touched:** none (`tests/test_botobs.py` gains Hodir tests; `raid-mechanics-lessons.md` one name).
