# Polish log: Sartharion (25N)

Trace slug `sartharion`, raid `os`: 25-man normal on pools `os1`-`os30`
(ilvl 213, design A/B/C by (n-1) mod 3), DC scenario `os-sartharion`: dropped
at (3236, 500), engaged on the main tank with all three drakes up. Tanks (main
/ off / second off): A prot paladin / prot warrior / blood DK, B prot warrior /
prot paladin / bear, C prot paladin / blood DK / bear; five healers, a hunter
or two. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--pile`,
`--reach` and `--loose` judge r2), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`, the drakes alone `drakes.md`.
Older rounds: `history/sartharion.md`.

## State

**Fight model.** The main tank drags him south to (3221, 485); he settles
about (3230, 504) facing the main tank's left hold (3221.4, 513). The raid line
stands east at X 3248.6, melee on his north flank (about (3243, 517)).
Tsunamis every 25 s from 0:20, left and right patterns anti-phased: everyone
takes a wave-clear Y (melee 513 or 535.5, raid 551 or 535.5). The off-tank
holds each newest drake on its spot (Tenebron lands about 0:30, Shadron
1:15-1:25, Vesperon 2:35-2:45); a realm squad kills the acolytes at about 1:26
and 2:40. Drakes die about 1:10, 2:00 and 3:05, then he goes from 60-70% to
the kill at 4:15-5:30, the last 16-17 s under 10% with blazes every 1.4-2 s.
What kills raids: a Flame Breath while he faces the raid (a drag gone wrong,
an aggro loss), a drake loose off the off-tank, Shadow Breath on the raid, the
main tank under Gift and Torment breaths, realm deaths.

**Status on `d8e1b007f`**: A 10/10 clean, B 10/10, C 9/10 (`os21` wipe at
2:47, 32 dead); median 0 deaths, kill at 4:44 (4:53 on `9aed8c1b4`). Passes
the done rule; round 2 builds the user's decisions 369 and 370 on top.

**Open failures, by pulls** (on `d8e1b007f`):

1. The opener's Tricks on B's and C's bear second off-tank (20 pulls): he went
   back to the bear for 2.8-5.3 s at 0:06-0:15 in 8, and Flame Breaths from
   0:18 on killed 22 in 3 (`os21` wipe, `os30`, `os9`). Root-caused, fixed in
   r2.
2. Tenebron off every tank at his ~0:31 landing: melee from Tenebron killed 10
   in 6 pulls (8 in 7 on `9aed8c1b4`). Not root-caused.
3. Melee out of a landed drake's reach 29% of its time: walking to it 11.6%,
   within 10 s of a realm exit 8.9%, under a wave 7.1% (3.1% with the drake in
   the wave's safe lane), in a fissure dodge 1.4%. Decision 369, built in r2.
4. Off-tanks within 8 yd of the pile a median 55% (target 70%), the pile 7.5-8
   yd off; a blaze has 3+ melee within 8 yd 34% of its life. Decision 370,
   built in r2.
5. Melee from Vesperon 3, whelps 3, Shadron 2 dead, one or two a pull.
6. He walked onto the main tank at the left hold after the drag latched (once,
   `os17` on `9aed8c1b4`, a wipe); no wipe from it on `d8e1b007f`. Not
   root-caused (suspect: the core chase following a moving target to contact
   while its chase move is still flagged).

**Fixes in place**:

- r1: both off-tanks hold the blazes at the melee pile once no drake lives
  (decision 353). Partial: within 8 yd 55% (10% before), blazes on them 79%,
  no stretch on an off-tank after the drakes; retuned in r2.
- r1: after the drakes Misdirection only onto the off-tank on the blaze the
  hunter shoots. Works: none onto the main tank, shots 231 on blazes, 85 on him.
- r1: a bot held by the threat brake has its Auto Shot or wand on him
  interrupted. Hunters still took him at 0:10-0:15 (`os9`, `os3`), each right
  after the bear's Tricks stretch, so the back-out is not counted; kept.
- r2: `os opener redirect` zeroed for Sartharion (Tricks onto the bear).
- r2: `MeleeWaveStand` and `FissureHarmless` at both sizes (369a).
- r2: non-tanks dodge a fissure by the nearest step on their own side outside
  his breath, his tail and the drakes' breaths (any step if none), attacks
  passed by `sartharion fissure first` (369b); `sartharion raid hold` refuses
  a fissure-covered corridor return.
- r2: `sartharion realm reengage` selects the pick for 10 s after a damage
  dealer's shift ends (369d).
- r2: the off-tank pile stand 1 yd past the melee's stand, 19.8 yd from him
  (`OFFTANK_PILE_BACK` 4.5 to 1.0, decision 370a).

**Ideas tried and rejected**:

- Ranged and healers spread over the raid band in X slots (369c): rejected by
  the user.

**User's answers in force**:

- Done at 25 by the rule, 10 short of it (2026-12-05: 25 on `da72b9f32`, again
  on `f33624de4`; the 10-man stop on `4bb675a19`).
- Decision 353 (amended by 370a): off-tanks bring the blazes to the melee pile
  to be cleaved and never taunt or aggro him; they stand on the melee's stand
  or 1-2 yd past it, inside his melee range, under the damage dealers' 90/80%
  threat brake; after the drakes Misdirection goes onto the off-tank holding
  the blaze the hunter shoots, only while it shoots one, never the main tank.
- Decision 369 (a, b, d; not c): damage dealers keep hitting a drake through a
  wave or a fissure, at both sizes.
- Once no drake lives melee stay on him and ranged take the nearest blaze in
  range, under 10% too; no healer moves for the main tank's aura at 10.

**Open questions**: none.

## Round 2 (2026-12-21, on `d8e1b007f`)

**Read**: `w202-sartharion.md` (30/30 valid, `os1`-`os30`); `--loose`,
`--pile` and the opener act rows on all 30; the overhead recording's trace
`615_124`; decisions 369-370; `RaidOpener.cpp:219` (the redirect names
`GroupTankHolding`, `:56`); the new `--reach` on all 30.

**Deaths by mechanic**: Flame Breath 22 (`os21` 19 of its 32 from 0:18 on,
two breaths off the main tank killing 13; `os30` 2 and `os9` 1 at 0:18);
melee from Tenebron 10 (6 pulls, ~0:31); melee from Sartharion 6 (4 pulls,
0:17); whelps 3, Vesperon 3, Shadron 2, Lava Blaze 1, Torment 1. Every other
pull 0-2 dead.

**1. The opener's Tricks on the bear.** Both rogues' Tricks went onto B's and
C's bear in all 20 of their pulls, 0.2-0.3 s in: the raid-wide `os opener
redirect` (`ACTION_RAID + 0.5`) names `GroupTankHolding(Sartharion)`, and
before the main tank's taunt that is the bear, his first victim;
`sartharion redirect threat` failed then (no victim on the rogue's target).
He went back to the bear 2.8-5.3 s at 0:06-0:15 in 8 (`os3`, `os9`, `os12`,
`os14`, `os15`, `os21`, `os27`, `os30`), then to a hunter or melee; Flame
Breaths from 0:18 on killed 22 in 3. Also root-causes r1's open failure 6
and the hunter stretches (`os9` 0:13.4, `os3` 0:12.7, both after the
bear's). Fix: the
Sartharion redirect owner rule zeroes `os opener redirect` too
(`SartharionDefinition.cpp:111`).

**2. Decision 369.** `--reach` baseline (melee, a drake landed, 861 s a pull):
in reach 71%; walking 11.6%, realm exit 8.9%, wave 4.0% plus 3.1% in its
safe lane, fissure 1.4%. 1191 fissure dodges, 336 (28%) crossing their
fissure, a median 14.5 bots moved per fissure; 993 damage dealer realm exits,
none re-engaged. Root: the dodge sent every non-tank to fissure X + 10; the
`sartharion fissure first` Exclusive vetoed attacks; leaving the realm the
acolyte target went invalid, `drop target` (99) put the bot in the
non-combat engine (1-3 s ticks). Fix: (a) the `LoneOffTankRaid` gates left
`ComputeMeleeWaveStand` and `FissureHarmless`; (b) non-tanks take the nearest
of X ±10 and Y ±10 whose walk leads away from the fissure centre, the nearest
clearing one else the clearest, and the Exclusive passes `melee` and
`sartharion attack target`; tanks keep their axis orders. Review: own side
alone, replayed on window 202's 628 non-tank dodges, put 36 steps under his
breath margin or tail and 69 under a drake's breath (X first: 2 and 42), so
a step there is skipped while another exists, and with no own-side safe step
any step the wave allows is taken (2 of 628); (d) new
`sartharion realm reengage` (`ACTION_EMERGENCY + 9.5`, above `drop target`):
for `REALM_REENGAGE_MS` 10 s after the tick last saw the bot shifted, a damage
dealer on the platform out of combat engine or with an invalid target gets
`EncounterHelpers::SelectTarget` on its pick, note `sartharion.reengage`.
Tanks leaving the realm (17 of 312 exits in an 8-pull sample) are not covered.

**3. Decision 370a.** `--pile` (29 pulls): off-tanks within 8 yd 55%, him
23.3 yd. Fix: `OFFTANK_PILE_BACK` 4.5 to 1.0, 19.8 yd from him, inside his
20.83 yd melee range (110% of the main tank's threat to turn him).

**Reader**: `--reach` (melee reach of a landed drake by cause, fissure dodges
and crossings, realm exits and re-engages); `--pile` adds blaze time with 1+
and 3+ melee within 8 yd. Neither in `--summary`.

**Next window should show**: in `--loose`, no stretch on the bear or a hunter
at 0:06-0:15 (8 and 2 of 30) and no 0:18 Flame Breath deaths; in `--reach`,
in reach 80% or more, realm exit 3% or less, fissure crossings near 0,
re-engages near the exits; in `--pile`, off-tanks within 8 yd 70% or more,
him 19-21 yd, 3+ melee on a blaze 50% or more.

**Back-outs**: `OFFTANK_PILE_BACK` back to 4.5 if `--loose` shows him on an
off-tank after the last drake's death in 2 or more of 30 pulls.

**New coordinates to navprobe (map 615)**, the pile stand for him at (3230,
504): no wave (3244.32, 517.72), left (3247.67, 513.00), right (3244.32,
535.50); at (3228.5, 504.7): (3243.55, 517.62), (3246.51, 513.00), (3243.55,
535.50); at (3238.8, 518): (3233.33, 537.06) no wave and right, (3233.33,
551.00) left.

**Verdict on the previous fix** (r1, per composition): A and B clean 10/10,
C 9/10 (the `os21` wipe is the Tricks bug). Pile: partial, retuned.
Misdirection after the drakes: works. Auto Shot interrupt: hunter stretches
still came, after the bear's; kept.
