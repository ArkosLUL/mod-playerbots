# Auriaya: older rounds

Rounds 1-2: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/auriaya.md`.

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
