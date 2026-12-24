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

## Round 4 (decision 404, on `2615b5376`)

**Read.** `w212-auriaya.md` and its 30 traces `603_*_auriaya_1798021*.ndjson` (`9c5770c57`), and round 3's 30 on
`9aed8c1b4`, all by script. Deaths on `9c5770c57`: 7 in 30 pulls, Sentry melee 6 in 5 pulls (first at a median 0:22),
Auriaya melee 1.

**Verdict on round 3:** holds, see State.

**Root causes.**

1. **The walk.** `AuriayaSentryTauntAction` used `MoveTo(WorldObject*, distance)`: a point on the straight line to the
   Sentry, its floor looked up from 2 yd over a height between tank (412.4) and Sentry (416-417). On that line lie
   (1951-1956, 60-64), where no bot stood in 60 pulls, and the slope at (1966, 54), floor 417.0, lookup from ~416.8.
   There it finds nothing and falls to the raw terrain, z −27.71. 264 of 1,092 of his walk rows (24%) were aimed there, in
   nearly every pull.
2. **The fall.** Most such walks do nothing. But a walk of ~440 yd is over `ReactDistance`, and `DispatchMovement`
   (`MovementActions.cpp:4089`) then teleports a bot of low activity to its end, as he can be before the fight reaches
   him. 1078, 1103 and 122: 27 yd in under 0.3 s, from the walk onto (1951.3, 64.1), (1952.0, 63.5) and (1951.9, 63.5).
3. **Nobody fetches him.** The fall trigger asks `GetAuriaya`, which searches within `SightDistance` in 3D; she is ~440
   yd above him, so he reads as not in her fight.
4. **The Sentry nobody could taunt** (failure 3): in 1077 and 1084 it loses its target as the off-tank dies at 0:14, at
   (1964, 51) and (1966, 48), and sinks at 8 yd/s through the floor, back at 2:46 and 4:13. 45 of the 264 low walk rows
   were the off-tank walking after it.

**The fix** (Auriaya files only). `GetAuriayaSentryTauntSpot` (`AuriayaTanks.cpp`): the navmesh path to the Sentry, cut 20
yd short of it, and an ordinary walk to that point. No whole path (the Sentry under the floor, or in the air): no walk
that tick. Same stand-off, taunt reach and relevance; at 10 and with a human off-tank nothing differs. The review's
addition: inside 25 yd without a line of sight he walks on to the Sentry, where a stop at 20 yd left him standing. `603_127` had
it at 0:28: he stood on the slope at (1965, 54), the Sentry 22-24 yd off at (1943, 64), 5 yd lower.

**Her other walks:** pool dodge and raid position go to fixed stations or raycast spots, no low row in 60 pulls; the fall
teleport too. Clean. Of the generic ones, `reach spell` (2 of 4,402) and `reach melee` (1 of 30,605) aim under the floor
now and then, nobody fell by one; shared code, left alone.

**For the navprobe.** No fixed new coordinate; the point is on the navmesh. Points of the old walk worth a look, all
expected to be off the mesh or on the slope: (1951, 64), (1954, 62), (1956, 60), (1966, 54), (1968, 53).

**Next window should show** (`--floor`, last line): 0 bots under the floor and 0 walks to a Sentry aimed there in 30
pulls (1 bot, 24% before). At 3 falls in 60 pulls a clean window can be luck, so the walk rows are the proof. **Back
out** if the Sentries reach the off-tank later than 15 s at the median (13.0-14.5), or Sentry melee kills over 10 (6).

**Question.** Should the fall trigger look for her without the height, so a fallen bot is fetched? Recommended: yes, it
is the net under every other walk. One read in Auriaya's files; not built, since only the walk was agreed.
