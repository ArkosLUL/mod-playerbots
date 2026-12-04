# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`, scenario `uld-hodir` (aggro start, drop (1998, -288) from DC `e8c3b0c`, 46 yd
from the nearest ice block, Winter Revenant pack despawned). Reader `tools/botobs/bosses/hodir.py` (`--pace`,
`--hold`, `--walk`, `--deaths`, `--tanks`, `--aggro`, `--buffs`, `--storm`, `--nitro`, `--rates`, `--shed`,
`--blocks`, `--churn`; `--summary` prints the Rare Cache verdict and flags a starved server). Rounds 1-18:
`history/hodir.md`. Boss doc: `docs/raids/ulduar/hodir.md`.

## State

**Status: done since window 64 (r18), reopened by the user's manual-raid note; R19 builds Nitro Boosts on the
Storm Cloud walks.** Window 64 (stack build `75bd5a0f4`, core `36aa5ea3b`): 25n Rare Cache kept and clean A 9,
B 9, C 9; 10n clean 10/10/10 (cache waived). Window 68 (`1c6935688`, done-boss recheck, 25n): clean 10/10/10,
cache kept 27 of 30, kills a median 2:39. The user's manual raid (2026-12-01, fork `5288814be`): one pull, kill
at 3:06, cache missed (224.9k of 234.6k over 0-3:00), one death.

**Done rule as it stands for Hodir** (user, 2026-11-28, R17 Q1 (a)): the 25-man needs 8 of 10 clean kills per
composition that keep the Rare Cache (reader banner `kept`). **The 10-man check waives the cache**: it passes on
clean kills alone (a kill with at most 5 deaths, one pull per pool, 10n with the hard-mode toggles); re-check it
only on a build that changes 10-man behaviour.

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
respawns with his helpers re-frozen. Storm Cloud walks: receivers walk in timed for pulse 4, the carrier back to its
rally; over 10 yd they run 1.7-2.5 s, and Nitro Boosts (3 min cooldown) gives each bot one boosted walk a pull (R19).

**What kills raids** (now): little. The off-tank under Frozen Blows swings inside a window (w64 ~0.1 a pull, w68
none; the manual pull's blood DK at 2:56.8), kills stay clean. Ranged threat pulls inside his melee range: R18's
step-out; none in the manual pull. At 10, pulls past 3:00 lose healers and dealers to the tick and Biting Cold.
Before R1, Biting Cold plus the raid tick killed ranged and healers; before R2, tanks spent their buttons outside
the windows.

**Judge pace only on an unstarved server.** The snapshot gap is the map update time once it passes 250 ms; window 57
ran 12 of 30 pulls at a 360-666 ms median beside Freya, Flame Leviathan and Auriaya jobs, and those paced 195k with 1
cache kept against 238k and 11 of 18 (boss doc § Pace). `--pace` prints the gap, the banner flags one over 350.

**Compositions** (build `1c6935688`, w68, 25n; 10n from w64 on `75bd5a0f4`):
- 25n: clean 10/10/10, cache kept 27 of 30 (w64 9/9/9 in clean kills). Storm walks before R19: gather walks over
  10 yd 39 a pull (median 15.2 yd, 2.0 s to arrive), carry 1.2; no bot fired Nitro Boosts.
- 10n: clean 10/10/10 (passes, cache waived). Gather walks over 10 yd 11.7 a pull (17.6 yd, 2.5 s), carry 1.4.

**Open failures, ranked:**
1. None against the done rule. The manual pull missed the cache by 9.6k on the user's own roster (ten ranged, a
   player on a melee DK); R19's boosts are worth ~1k of that.
2. Frozen Blows swings on the off-tank: rare since w64. Option (b), alternating taunts, is unbuilt (user: only if
   off-tanks still die after (c)), and taunt DR caps it at four taunts a stretch.
3. Bots idle since the pull: none since w59. Not Hodir code; `--deaths` tags them.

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
  Starlight stands and Storm Cloud rallies there, a carrier's rally pushed out (R17 Q3 (b)) — held: w64 cache 9/9/9
  (C 5 → 9), done; w68 27 of 30.
- R19: Nitro Boosts on the carrier's and a receiver's Storm Cloud walk over 10 yd, the timed gather counting the
  boost (user's manual-raid note); reader `--nitro` — pending.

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
- 2026-12-01 (manual raid note): bots use Nitro Boosts to spread a Storm Cloud and to get into position to receive
  it. Built in R19 for walks over 10 yd.

**Open questions:** none.

## Round 19 (2026-12-05, on Custom 891b80df7; the user's manual-raid note)

**Data.** The manual-raid trace `603_1_hodir_1796134042.ndjson` (2026-12-01, the user's alt bots and the user on a
melee DK, fork `5288814be`, core `25ab67131`, R18 in): `--summary`, `--pace`, `--deaths`, `--aggro`,
`--storm`, `--nitro`. Window 106 had no Hodir report when this round started. For walk sizes, `--nitro` over
window 68's 30 25n traces (`1c6935688`) and window 64's 30 10n traces; `--summary` over window 68 for the cache.

**Manual pull.** Kill at 3:06.2, cache shattered at 2:59.985 (224.9k over 0-3:00, needs 234.6k), map gap 205 ms.
One death: Gravewarden (off-tank) to a Frozen Blows swing at 2:56.8, inside a window. 9 clouds (m6 r1 t2), 58
Storm Power; 27 of 47 dealers in a leash at landing buffed by that cloud.

**Stop rules.** Waived this round (manual-observations). Hodir has been done since window 64.

**Verdict on R18:** held. Window 64 kept the cache in clean kills A 9, B 9, C 9 (C from 5) and Hodir was called done;
window 68 clean 10/10/10, cache kept 27 of 30. In the manual pull he turned on no raider after 0:05 and nobody
stepped out (ranged in his melee range 124 bot-seconds, 52% of it breaking blocks); that roster's 10 ranged never
reach C's shaman-seat cap.

**The note** ("Do bots use nitro boosts to spread and to get into position to recieve Storm Cloud?"): **no**.
Nothing under `src/Ai/Raid/Uld/Hodir` called `UseNitroBoosts` or `NitroBoostsReady`. The manual pull's only
Nitro Boosts (55004) was the player's at 0:50.3; bots fired none in windows 64 and 68. They do wear the boots: the
same alt bots fired 12 at Iron Assembly that day (`603_1_runemaster-molgeim_1796133295`), test-pool bots fire
them at Yogg-Saron and Algalon. A requested tactic, built.

Walks before the change (`--nitro`; a walk is one mover's run of moves aimed within 2 yd, its length from where the
bot stood, arrival within 2.5 yd):
- manual: gather 29 (median 13.6 yd), 22 over 10 yd (m13 r9), 19 arrived, median 1.7 s for 14.8 yd; carry 4, 2
  over 10 yd.
- w68 25n: gather over 10 yd 39 a pull (1,170), median 15.2 yd, 2.0 s, 941 arrived within 10 s; carry 1.2 a pull
  (37), 13.7 yd, 1.7 s.
- w64 10n: gather over 10 yd 11.7 a pull, 17.6 yd, 2.5 s; carry 1.4 a pull, 14.5 yd, 2.0 s.

**Fix.**
- `UseHodirStormNitroBoosts` (`Jobs/HodirStorm.cpp`): the boots fire for a walk whose distance to the rally is over
  `ULDUAR_HODIR_NITRO_MIN_WALK` 10 (Iron Assembly's and Algalon's figure), unless rooted, already boosted or not
  ready; `hodir.nitro` notes `cloud` / `gather`. `HodirSpreadStormCloudAction` (carrier back to its rally) and
  `HodirCollectStormPowerAction` (receiver in) call it before their `MoveTo`.
- `GetHodirStormGather`'s walk time (`HodirStormWalkMs`) counts the boost when it will fire (×2.5 for 5 s), so a
  receiver casts ~1.2 s longer and still arrives `_GATHER_LEAD_MS` before pulse 4; the cast hold gets that slack.
  A late receiver walks at once, boosted.
- 55004 has a 180 s cooldown and no GCD against ~2:40-3:00 kills: one boost per bot a pull, on its first walk over
  10 yd. Size: ~18 boosted walks a 25-man pull × ~1.2 s ≈ 20 bot-seconds back (~+1k boss dps over 0-3:00); a melee
  receiver at a ranged rally walks back to him on the boost's last ~3.5 s; a late receiver may make pulse 4.
- Reader `--nitro` (`walk_starts`, `arrival_ms` tested in `tests/test_botobs.py`); boss doc: Storm Cloud bullet,
  reader paragraph.

**Next window should show** (`--nitro`, `--storm`):
- `hodir.nitro` `gather` on about one walk per damage dealer a pull (25n ~15-18, 10n ~5-6), `cloud` 0-2; boosted
  walks over 10 yd arriving in ~0.7-1.0 s against 1.7-2.5 s. None fired: check the boots and a cooldown carried in
  from an earlier pull.
- `--storm`: Storm Power on pulse 4 and the leash's buffed share not below w68's; more on pulses 1-3 means boosted
  receivers arrive early.
- The done rule still holds (25n cache kept and clean 8+ of 10 per composition).

**10/25, modes, player.** One path at both sizes and modes; it reads only the bot's own boots and walk. A real player
is never boosted or moved; bots walking to a player's rally boost as to any other.

**Points to navprobe:** none (no new coordinate).

**Shared code touched:** none (`EncounterHelpers` `UseNitroBoosts` / `NitroBoostsReady` used as they are).
