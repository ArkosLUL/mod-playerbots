# Polish log: Hodir (25-man hard mode)

Trace slug `hodir`, raid `uld`: 25-man normal on pools `uld1`-`uld30` (ilvl 226,
design A/B/C by (n-1) mod 3), DC scenario `uld-hodir` (aggro start, drop
(1998, -288), 46 yd from the nearest ice block, room trash despawned). Reader
`tools/botobs/bosses/hodir.py` (`--summary`; `--opening` judges this round;
tests: `HodirReader` in `tools/botobs/tests/test_botobs.py`). Mechanics and
decisions: `docs/raids/ulduar/hodir.md`. Rounds 1-19 and their evidence:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/hodir.md` and
`history/hodir.md` beside it.

## State

**Fight model.** One phase. Hard mode is a timer: the Rare Cache is kept only if
he never casts Shatter Chest `62501` (`65272` on him runs 180 s from the
engage), which needs ~234.6k boss damage a second over 0-3:00 at 25 (42.22 M).
Eight helpers stand iced at the pull (priest, druid, shaman, mage twice each at
25, once at 10; a block has 110,675 hp at 25, 44,270 at 10). Freed, a mage drops
Toasty Fire ~9 s later (Singed), a shaman a Storm Cloud 3-4 s later (Storm Power
×1.7-1.9 on a dealer), a druid Starlight ~10 s later (+50% haste, 3 yd). Flash
Freeze every ~48.5 s (9 s cast, first one at 48-49 s, blocks at +10 s) ices the
helpers and everyone outside a Snowpacked Icicle's shelter, kills whoever is
still iced from the last one, and wipes the fires. Frozen Blows 20 s, 15 s after
each freeze. Biting Cold stacks on bots standing still; small icicles every 2 s.
Little kills raids: a dealer he turns on inside his melee range, a tank under
Frozen Blows.

**Status on `9aed8c1b4`** (25n, 34 pulls, 30 counting): clean A/B/C 10/10/10,
the cache kept in 8/9/10, a median 2:46, a median 0 deaths. `4d5cf030b`:
10/10/10, cache 29 of 30. 10n (`75bd5a0f4`): 10/10/10, cache waived. Done since
`75bd5a0f4`; round 20 works on kill time by the user's order.

**Open failures, ranked:**

1. The cache is missed in 3 of 30 (A twice, B once: kills at 3:04-3:24).
2. He turns on a dealer and kills it: 4 in 34 pulls, three of them ranged at
   0:40-1:02.
3. A bot that never gets a target or moves from the pull (test start, not
   tactics): two melee and a tank in `603_453`, dead to Biting Cold 0:27-0:31.
4. A tank in a Frozen Blows window: 1 in 34 pulls.

**Fixes in place** (round: fix, verdict):

- R1: the Biting Cold shed arms a stack sooner under Frozen Blows. Held.
- R2: one tank button per Frozen Blows window. Held.
- R3, R7, R9, R16: Storm Cloud carrier back to its rally, receivers latched and
  timed to pulse 4, a short cloud filled from 30 yd. Held.
- R4: the shed hops on the spot. Held.
- R5: ranged shooting a block don't walk to a stand; tanks stand 9.5 yd off the
  hold. Held.
- R9, R14, R16, R18: later ice: mage 5, shaman 3, druid 1, priests left to Melt
  Ice, every ranged on it while a mage or shaman is iced, two on him after. Held.
- R11: re-aim gap 9. Held.
- R12: no ice from 30 s before the cache timer ends. Held.
- R18: a ranged in his melee range at 90% of the top tank's threat steps out.
  Held at `4d5cf030b` (at most 1 such death in 30), three ranged since (above).
- R19: Nitro Boosts on Storm Cloud walks over 10 yd. Held: 11-20 a pull,
  boosted walks ~0.9 s against ~2.1 s (`4d5cf030b`).
- R20: melee and area spells on the first eight ice blocks. No gain, no harm on
  `9c5770c57` (window 212): 30 kills, median 2:50 (2:46), cache 24 of 30, health
  at 1:00 66.9% (67.5; aim 64), so its back-out is just not met. Druids free by
  0:15 (0:31), first Starlight 0:25 (0:33), melee ~130 bot-seconds on the ice
  (expected 50-90), later ice 0. No follow-up planned.

**Tried and rejected:**

- Ranged in one group ~13 yd out so one Storm Cloud reaches all (study proposal
  9): the user kept the 15 yd pick-up.
- Collect leash 15 to 20 yd for every cloud: the user kept 15 plus the fill.
- `_LAST_WAVE_HEALTH_PCT` 12 to 17: the cache timer decides instead.
- Fire hold leash 25 to 35 yd: worth ~1.2k a second.
- Second shaman block ahead of the second mage's last two breakers: delays the
  second fire.
- Receivers gathering on a tank carrier: puts melee in front of him.
- A stricter step-out for every ranged in his reach: the user took the 90% rule.
- Melee on later ice: ~21 yd round trip off him.

**User answers in force:**

- Done rule: at 25 a clean kill must keep the Rare Cache; the 10-man check waives
  it and never changes its roster for it.
- One tank button per window; alternating taunts only if off-tanks still die.
- Biting Cold is shed with ~1 yd hops on the fork's jump code.
- No ice breakers with under 30 s on the cache timer; late breakers take druid
  blocks only.
- Nitro Boosts on Storm Cloud walks.
- 2026-12-23: melee and area spells break the first eight ice blocks, mages, then
  shamans, then druids, then everyone is back on him; later ice stays as it is.
  Proposal 9 declined.

**Open questions:** none.

## Round 20 (proposal 10 of `ulduar-speedrun-study.PLAN.md`, on `6239f6846`)

**Read:** the 34 traces `603_*_hodir_17977*.ndjson` of `9aed8c1b4` with the new
`--opening` (all of them), window report `w198-hodir.md`, the study's
`facts/hodir.md`, `boss_hodir.cpp`.

**Verdict on R19:** held, no sign of harm on `9aed8c1b4`.

**Deaths, 34 pulls:** own Biting Cold 6 (4 pulls, 3 of them the idle bots of
`603_453`), his melee 4, Frozen Blows 1.

**Why the opening is slow** (medians of the 34): the ranged alone shoot the ice,
162 bot-seconds, the last one off it at 0:30.6; melee spend 0 s on it. Mages come
free at 9.9 / 11.5 s, shamans 16.1 / 20.8, druids 20.8 / 30.6, priests 22.1 /
33.0; first fire 19.9 s, first cloud 20.1, first Starlight 32.7. He stands at
67.5% at 1:00 (62.5-76.8). The study's +37 s for the first Starlight is the
first time a bot stood in one, the rest of its figures hold. Until ~11 s he is
walked to the middle, so the melee have little of him to lose.

**Fix:** `AssignHodirOpeningBlock` (`Jobs/HodirTargets.cpp`, from the tick)
latches the blocks up on the first engaged tick and gives every dealer bot one
of its own until it breaks: mages 5 a block, then shamans 3, then druids 3
(`_OPENING_DRUID_BREAKERS`), the nearest with room, the emptiest once all are
full. `HodirBreakerAoeHoldMultiplier` lets area spells through on those blocks
only. Later waves leave the opening's blocks out of their ranking and seats.
Both sizes and every roster run it; tanks stay on him; a player's own target is
untouched. Priests are not in the agreed order and get nobody: Melt Ice alone
frees them ~30-45 s in, before the first freeze lands at ~57 s and would kill
them.

A replay of the walk and the seats over 30 random rosters put the mages free at
9.0 / 10.2 s, shamans 11.0 / 12.0, druids 13.5 / 14.6; no seat count between 3
and 9 a block changed that by more than ~1 s.

**Reader:** `--opening` (helpers freed by kind, first fire, cloud and Starlight,
his health at 1:00, melee and ranged on the opening's and on later ice), with
tests for the two pieces it computes.

**The next window should show** (`--opening`): druids free by 0:15, the first
Starlight by 0:26, him under 64% at 1:00, melee ~50-90 bot-seconds on the
opening's ice and 0 on later ice, clean kills and the cache no worse than
10/10/10 and 27 of 30.

**Back out if** his health at 1:00 is not lower than 67.5%. Watch too: a priest
(`?`) still iced near 0:57, and Biting Cold or icicle deaths among melee in the
first 20 s.

**For the coordinator, not fixed here:** `603_453`: Uldcai and Uldcam (melee)
and a tank never moved or got a target from the pull.

**Coordinates for navprobe:** none, no stand was added.
