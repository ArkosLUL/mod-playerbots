# Polish log: Auriaya (25-man normal, no hard mode)

Trace slug `auriaya`, raid `uld`, DC scenario `uld-auriaya`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226, 2 tanks and 4 healers at 25. Reader `tools/botobs/bosses/auriaya.py` (`--help`; for this round `--opening`),
tests in `tools/botobs/tests/test_auriaya.py`. Mechanics and decisions: `docs/raids/ulduar/auriaya.md`. Rounds 1-2:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/auriaya.md`.

## State

**Fight model.** The harness engages her alone, wherever her patrol has her. Her four Sanctum Sentries (two at 10) trail in and
reach the off-tank 13.0-14.5 s after the engage. Stacked, each gives the others +30% damage. They are dead by ~33 s.
Then the Feral Defender, up to 9 lives, each leaving a permanent pool. Sonic Screech is shared by standing in it,
Terrifying Screech every 35 s. Sentinel Blast ticks 5.8K, 11.6K, 17.5K: a third tick in a row kills.

**Status on `9c5770c57`** (window 212, 30 pulls): 30 kills, median 3:07 (same), slowest 3:30 (5:11), 7 deaths (45). A
bear in form and a defensive up at contact in all 29 pulls measured, no off-tank dead in the opening: failure 1 is
settled. Failure 3 came again: `603_122`, Uldfab under the floor from 0:08.

**Before round 3, on `9aed8c1b4`** (30 pulls): 29 kills, A 10, B 10, C 9 of 10; median kill 3:08. The wipe is `603_1084` (uld9),
the slowest kill `603_1077` (uld6, 5:11). Sentry melee: 16 deaths in 9 pulls.

**Open failures, ranked**

1. The off-tank meets the pack out of form and with nothing up (this round's fix). His death at 0:14 led to the wipe
   and to the 5:11 kill.
2. The Sentry left without a target after his death holds the whole raid: 241 s in 1084, 154 s in 1077, 0 s in the
   other 28. Why the revived off-tank does not taunt it (`auriaya.sentry` says `none`) is not established.
3. A Death Knight off-tank fell under the floor at ~8 s and stood at z −27.71 all fight: `603_1078` (uld1), `603_1103`
   (uld19). Those two pulls have 5 of the 16 Sentry deaths. His taunt walk goes through
   `MovementAction::MoveTo(WorldObject*, distance)` (`MovementActions.cpp:701`), which asks `UpdateAllowedPositionZ` at
   points where the room's raised middle gives −27.71 (1077 has such move rows too: (1951.3, 63.9), (1955.5, 60.6),
   (1967.4, 54.8)). `auriaya fall from floor trigger` never fired for them; why is not established.
4. Sentry melee on non-tanks, half of it turned onto them by AoE and splash.
5. A bear casts Nature's Grasp in form too, off the generic `being attacked` row (16 of 20 pulls).

**Fixes in place**

| Round | Fix | Verdict |
|---|---|---|
| 1 | DPS wait for the pack to be engaged; the off-tank walks to the nearest loose Sentry | Held: Sentry deaths 15 in 3 pulls, then 4 |
| 2 (`61011f323`) | DPS take the off-tank's Sentry; he keeps one until it dies; the main tank takes two when he is dead | Holds: 4 Sentry deaths in 3 pulls, then 16 in 30 |
| 3 | Bear form before the pull, a big defensive before the pack arrives | Holds on `9c5770c57` (window 212) |

**User answers in force.** If the off-tank dies, the main tank takes up to two loose Sentries; no third tank. DPS take
the off-tank's Sentry. The harness keeps engaging her, not a Sentry. Proposal 4 of the Ulduar speedrun study
(2026-12-23): the off-tank has a big defensive up before the Sentries reach him, and a bear is in Dire Bear Form before
the pull with no Nature's Grasp ahead of the shift, in Auriaya's own code. **Not agreed: a limit on how long the raid
waits for an idle Sentry.**

**Done** by the 8 of 10 rule since `61011f323`; reopened for the wipe.

**Agreed, for the next round** (ICC plan decision 404): fix the fall under the floor; those two pulls have 5 of the 16 Sentry
deaths, and it takes a floor-checked walk point in Auriaya's own taunt walk.

## Round 3 (base 6239f6846)

**Data.** The 30 baseline pulls on `9aed8c1b4`, traces `603_*_auriaya_17977720*` and `_1797772[123]*.ndjson`, all 30 read
by script, 1077, 1078, 1084 and 1103 also singly.

**What the study said, checked.** It holds.

| Off-tank | Pulls | Form when the pack arrives | First hits | Dead at 0:14 |
|---|---|---|---|---|
| Bear, Nature's Grasp before the shift | 4 (1077, 1084, 1090, 1094) | none | 19-26K | 2 |
| Bear, shift first | 16 | bear for under 2 s | 12-17K | 0 |
| Death Knight | 10, two under the floor | - | 9-14K | 0 |

**Root causes.**

1. None of the 20 bears was in form at the engage. Outside combat nothing shifts a bear, and in combat his taunt walk
   (relevance 63) won every tick over the class shift (28), so it came at 12.3-15.6 s, in the middle of the first hits.
   In four pulls Nature's Grasp (39) also went first and its global cooldown delayed it.
2. No off-tank had a defensive up at contact, 28 of 28. The class nodes fire on lost health, so Barkskin or Icebound
   Fortitude came 0.04-2.2 s after the first hit or not at all.

**The fix** (Auriaya files only).

- `auriaya pre pull bear form trigger` → the shared `dire bear form`, between pulls within 100 yd of her first tank spot,
  standing, unmounted, over the high mana mark. Relevance 9, under the druid buff rows (10 and up), which need caster
  form, so it comes after the buffs. For any bear tank, main or off.
- `auriaya bear form trigger` at `ACTION_RAID + 5` for a bear who is out of form in the fight.
- Rules: `caster form` is held off a tank in form, `nature's grasp` off a bear out of form.
- `auriaya off tank brace` at `ACTION_RAID + 4`, over his taunt: a Sentry within 35 yd (~2 s out), none on him within 8
  yd, no tank defensive with 3 s left on it. Order: Shield Wall, Last Stand, Divine Protection, Survival Instincts, Barkskin,
  Icebound Fortitude, Vampiric Blood. A Death Knight has 0-15 runic power then, so Icebound Fortitude (20) is mostly
  out and Vampiric Blood goes. Probe `auriaya.brace`: the button, or `none`.

Same code at 10 and 25 and with a human off-tank (then no bot braces). No wait limit was added.

Review: the brace took Vampiric Blood as payable with no blood rune up (`CanCastSpell` skips the power check), so
`auriaya.brace` would have named a button that never went off; it reads the runes now. A defensive with under 3 s left
no longer counts as cover: a Sentry at 35 yd hits 1.7-2.6 s later, 28 of 28 pulls.

**Next window should show** (`--opening`, `--sentries`): in every pull the bear in form at the pull and at contact, a
defensive up at contact (0 of 28 now), no Nature's Grasp before the shift (4 of 20), no off-tank death in the opening
(2 of 30), 0 s with an idle Sentry. A Death Knight whose brace reads `none` had no blood rune. **Back out** the
pre-pull form if druids shift back and forth before the pull, and the brace if off-tanks die more after ~0:30 for want
of the button.
