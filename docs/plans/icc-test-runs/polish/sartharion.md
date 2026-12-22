# Polish log: Sartharion (25N)

Trace slug `sartharion`, raid `os`: 25-man normal on pools `os1`-`os30`
(ilvl 213, design A/B/C by (n-1) mod 3), DC scenario `os-sartharion`: dropped
at (3236, 500), engaged on the main tank with all three drakes up. Tanks (main
/ off / second off): A prot paladin / prot warrior / blood DK, B prot warrior /
prot paladin / bear, C prot paladin / blood DK / bear; five healers, a hunter
or two. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--across
<trace>...` judges a window, `--finishes`, `--overlap`, `--drag` one pull),
tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and
decisions: `docs/raids/obsidian-sanctum/sartharion.md`, the drakes alone
`drakes.md`. Older rounds: `history/sartharion.md`.

## State

**Fight model.** The main tank drags him south to (3221, 485); he settles
about (3230, 504) facing the main tank's left hold (3221.4, 513). The raid line
stands east at X 3248.6, melee on his north flank (about (3243, 517)).
Tsunamis every 25 s from 0:20, left and right patterns anti-phased: everyone
takes a wave-clear Y (melee 513 or 535.5, raid 551 or 535.5). The off-tank
holds each newest drake on its spot. On `18506d3c4` Tenebron is hit at 0:31 and
dies at 1:10, Shadron at 1:10 and 1:38, Vesperon at 2:09 and 2:46; Shadron's
Gift comes at 1:27, Vesperon's Torment at 2:41; then he goes down in 69 s, the
last 14-16 s under 10% with blazes every 1.4-2 s. What kills raids: a Flame
Breath while he faces the raid, a drake loose off the off-tank, Shadow Breath
on the raid, the main tank under Gift and Torment breaths.

**Status on `18506d3c4`**: clean A/B/C 10/8/10, 29 kills of 30, median 3:55 (A
3:53, B 4:02, C 3:59). Both misses are B's: `os2` a kill with 6 dead, `os11` the
wipe. Done by the rule before; the user polishes on for kill time and against
two drakes alive at once (decisions 381, 387), so the Polished stop is waived.

**Open failures, by pulls** (on `18506d3c4`):

1. A drake just down turns on the raid: 16 dead to its swings in 12 pulls,
   within 12 s of touchdown, 10 seen as its target. Damage dealers top the
   off-tank's threat at once; nothing brakes them on a drake (question 1).
2. Tenebron alive as Shadron is hit: 13 pulls, over 2 s in 7. r4, untested.
3. A Flame Breath on the raid: `os2`, `os11`. r4, untested.
4. Melee out of a landed drake's reach 22% of its time (on `910f38ce5`).

**Fixes in place**:

- r1: both off-tanks hold the blazes at the melee pile once no drake lives
  (decision 353), r2: 1 yd past the melee's stand (`OFFTANK_PILE_BACK` 1.0,
  decision 370a). Works.
- r1: after the drakes Misdirection only onto the off-tank on the blaze the
  hunter shoots. Works.
- r1: a braked bot's Auto Shot or wand on him is interrupted. Works.
- r2: `os opener redirect` zeroed for Sartharion. Works.
- r2: `MeleeWaveStand`, `FissureHarmless`, the nearest own-side fissure step
  and `sartharion realm reengage` (decision 369). Partial: in reach 78%.
- r3: at 25 the squad finishes Shadron and Vesperon instead of entering (381a,
  b). Works.
- r3: after the drakes ranged stay on him, off a blaze unless it has been on a
  healer or ranged for 2 s (381c). Works.
- r4: Gift holds the big cooldowns only with no drake landed, at every size
  (387a). Untested.
- r4: big cooldowns open on Tenebron at 25 too, Heroism still at Shadron's
  landing (387b, `sartharion.lustwindow`). Untested.
- r4: a rogue's Tricks goes only onto a tank until no drake lives, the main
  tank inside the pull window (`TricksKeptForTanks`). Untested.
- r4: the main tank stands still in his lane while Sartharion is on a damage
  dealer or walks back (`MainTankAwaitsBoss`). Untested.

**Ideas tried and rejected**:

- Ranged and healers spread over the raid band in X slots (369c): rejected by
  the user.

**User's answers in force**:

- Done at 25 by the rule, 10 short of it (2026-12-05); again at 25 on
  `910f38ce5`, polish goes on for kill time.
- Decision 353 (amended by 370a): off-tanks bring the blazes to the melee pile
  to be cleaved and never taunt or aggro him, under the damage dealers' 90/80%
  threat brake; after the drakes Misdirection goes onto the off-tank holding
  the blaze the hunter shoots, only while it shoots one, never the main tank.
- Decision 369 (a, b, d; not c): damage dealers keep hitting a drake through a
  wave or a fissure, at both sizes.
- Decision 381: (a) at 25 the squad finishes a low Vesperon instead of
  entering, the threshold the lane's; (b) it never enters for Shadron, undone
  if the main tank dies under Gift in 2 or more of 30 pulls; (c) once no drake
  lives every damage dealer stays on him, under 10% too; a ranged takes only a
  blaze on a healer or a ranged. 10 keeps its own portal choices.
- Decision 387: (a) no burst hold under Gift while a drake is down; (b) big
  cooldowns on Tenebron at 25, undone if Shadron outlives Vesperon's first
  damage in 2 or more of 30 pulls; (c) Divine Protection stays off the Gift
  wave, and the wave dodge stays as it is.
- No healer moves for the main tank's aura at 10.

**Open questions** (figures on `18506d3c4`):

1. Brake damage dealers on a landed drake as on him: over 90% of the
   off-tank's threat they stop until under 80%? It answers open failure 1, at
   the price of some damage in a drake's first 3-4 s. Recommended: yes.
2. Bring him back to his place if he ends west of it (X 3224 or less)? Neither
   the drag nor a hold does: it takes a main tank stand near (3249, 497)
   between waves, over 5 yd off his lane. Recommended: only if it shows again.

## Round 4 (2026-12-22, on `18506d3c4`)

**Read**: `w205-sartharion.md` (30/30 valid, `os1`-`os30`); decision 387; all 30
traces through `--across`, `--drag`, `--landings` and scratch scripts; the
core's `ChaseMovementGenerator` and the rogue's Tricks value.

**Deaths by mechanic**: Flame Breath 29 (`os2` 5, `os11` the rest); melee from
Shadron 9 (6 pulls), Tenebron 6 (4), Vesperon 5 (5); Shadow Breath 2, whelp 2,
Void Blast 1. After the drakes nobody.

**(387a, b) Burst.** `SartharionBurstWindow` called him the target at 25
whatever was down, and the latch opened at Shadron's landing, 1:09.7. Now Gift
holds both only with no drake down, and the latch opens at 25 as at 10, on the
off-tank's Tenebron at 95% (35.0 s, 34.4-36.5). Heroism has its own latch
(`sartharion.lustwindow`), at 25 still Shadron's landing and still held through
Gift; 10 is unchanged. A 3 min cooldown first went at 1:10-1:25 and mostly got
no second use before 3:55; from 0:35 it is back at 3:35, on him. The burst adds
about 50k a second over 10 s, so Tenebron should die 5-7 s sooner, which covers
every overlap but the two broken pulls'. The figures give no reason to move
Heroism too.

**(3) Both breaths, one origin.** The rogue's class `tricks of the trade` picks
the melee with the most attack power once the main tank has twice the rogue's
threat. A warrior main tank often has it at 0:00.4, before the redirect node,
which read the rogue's victim, already dropped by the opener. All 20 pulls of A
and C put every pull redirect on the main tank; 8 of B's 10 put at least one on
a melee, both on one in `os2`, `os11`, `os23`.

- `os2`: the death knight held him at 7.8-8.0 s as the 5.9 s breath landed: 7
  hit, 5 dead.
- `os11`: the death knight held him at 2.0-2.5, 6.7-7.0 and 9.8-13.2 s. The
  drag latched at 9.4, so the main tank walked on to his left hold, taunted at
  13.1, and the boss, which follows a moving target to contact, came back to
  (3223, 511), not (3230, 504). Each walk between the holds passed through him;
  from the left hold he faced 87 degrees, up the raid line: breaths at 0:38 (17
  hit, 10 dead), 0:48, 1:09.

All 30 checked: no other pull stood over 3.5 yd off his place after the latch,
and none but these two had a breath on the raid.

**Fix**: inside the pull window the redirect node names the main tank within 20
yd, and `TricksKeptForTanks` zeroes the class node there and while a drake
lives; that also ends the Tricks a melee got on a drake (10 pulls).
`MainTankAwaitsBoss` stops the main tank in his lane and keeps `reach melee` and
the platform return off him; the wave and fissure dodges still move him. From
(3238.5, 514) to a still tank at Y 488 he stops about (3232, 505), 2 yd off his
place. Review: he now also waits while Sartharion, back on him, is out of melee
range: a breath on the way back stops the boss for 2 s, and the main tank would
have walked on.

**Reader**: `--overlap` (and in `--across`), `--drag` adds the time off his
place and the pull's redirects, `--windows` Heroism's latch; none in
`--summary`. No new coordinates.

**Next window should show**:

| | `18506d3c4` | aim |
|---|---|---|
| clean; kill, median (A / B / C) | 28; 3:55 (3:53 / 4:02 / 3:59) | 30; under 3:55 |
| Tenebron and Shadron both alive; over 2 s | 13; 7 | under 7; 0 |
| Shadron and Vesperon both alive | 0, 30.5 s apart | 0 |
| big cooldowns; Heroism (`--windows`) | 1:09.7; 1:09.7 | 0:35; 1:09.7 |
| pulls with a pull redirect on a melee (`--drag`) | 8 | 0 |
| pulls with him off his place (`--drag`) | 1 | 0 |
| breaths on the raid that kill | 2 pulls | 0 |
| dead to Tenebron's swings | 4 pulls | no more than 4 |

**Back-outs**: 387b, the user's: undone if Shadron outlives Vesperon's first
damage in 2 or more of 30 pulls. `TENEBRON_BURST_PCT` 95 to 90 at 25 if
Tenebron's swings kill in 7 or more pulls. `MainTankAwaitsBoss` out if
`--loose` shows him off the main tank over 5 s after the latch in 2 or more.

**Verdict on the previous fix** (r3, `--across`; `910f38ce5` to `18506d3c4`):
works in every composition. Kill A 4:38 to 3:53, B 4:45 to 4:02, C 4:24 to 3:59.
Trips 60 to 0; Shadron dead 11.8 s after Gift (aim 15), Vesperon 5.6 s after
Torment (6); after the drakes 91 to 69 s; ranged on him 96% / 88% over and under
10% (aim 85 / 65); a blaze loose 3% / 14% of the time; nobody dead there. The
main tank's lowest under Gift 34% (9% in C), one death under it, `os11`, already
lost. No back-out met: one Vesperon at 25-35% took over 15 s (`os2`, 15.1).
