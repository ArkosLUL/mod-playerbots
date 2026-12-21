# Polish log: Sartharion (25N)

Trace slug `sartharion`, raid `os`: 25-man normal on pools `os1`-`os30`
(ilvl 213, design A/B/C by (n-1) mod 3), DC scenario `os-sartharion`: dropped
at (3236, 500), engaged on the main tank with all three drakes up. Tanks (main
/ off / second off): A prot paladin / prot warrior / blood DK, B prot warrior /
prot paladin / bear, C prot paladin / blood DK / bear; five healers, a hunter
or two. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--pile`
judges r1), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`, the drakes alone
`drakes.md`. Older rounds: `history/sartharion.md`.

## State

**Fight model.** The main tank drags him south to (3221, 485); he settles
about (3230, 504) facing the main tank's left hold (3221.4, 513). The raid line
stands east at X 3248.6, melee on his north flank (about (3243, 517)).
Tsunamis every 25 s from 0:20, left and right patterns anti-phased: everyone
takes a wave-clear Y (melee 513 or 535.5, raid 551 or 535.5). The off-tank
holds each newest drake on its spot (Tenebron lands about 0:30, Shadron
1:15-1:25, Vesperon 2:35-2:45); a realm squad kills the acolytes at about 1:26
and 2:40. Drakes die about 1:10, 2:00 and 3:05, then he goes from 60-70% to
the kill at 4:20-5:30, the last 16-17 s under 10% with blazes every 1.4-2 s.
What kills raids: a Flame Breath while he faces the raid (a drag gone wrong,
an aggro loss), a drake loose off the off-tank, Shadow Breath on the raid, the
main tank under Gift and Torment breaths, realm deaths.

**Status on `9aed8c1b4`**: A 10/10 clean, B 9/10 (`os17` wipe, 33 dead), C
10/10; median 0 deaths, kill at 4:53. Passes the done rule; the boss was
already called done at 25 by the rule (2026-12-05). Round 1 builds decision
353 on top.

**Open failures, by pulls** (on `9aed8c1b4`):

1. Tenebron off every tank at his ~0:30 landing for 3-5 s: melee from
   Tenebron killed 8 in 7 pulls. Not root-caused.
2. Sartharion on a hunter at 0:10-0:15 for 3-5 s (4 pulls), leaving him at
   (3239, 518) facing west all fight. Root-caused and fixed in r1.
3. He walked onto the main tank at the left hold after the drag latched
   (`os17`, 1 pull): (3222, 512) facing 95°, so the 1:50 breath on the main
   tank crossed Shadron's spot and killed 12, a wipe. No aggro loss shows; not
   root-caused (suspect: the core chase following a moving target to contact
   while its chase move is still flagged).
4. Shadow Breath on the raid with the off-tank on a spot (`os21` 23 hit, 3
   dead at 1:15; `os3` 22 hit).
5. Melee from Vesperon at 2:09-2:11 (3 pulls, 4 dead).
6. Sartharion on the bear second off-tank for 3.6-4.7 s at 0:07-0:12
   (`os15`, `os26`, `os29`), before any drake lands; no deaths. Not
   root-caused: it cast nothing at him in the first 12 s of any of the
   three. The r1 back-out on an off-tank counts only stretches after the
   last drake's death for this reason.

**Fixes in place** (verdicts pending):

- r1: both off-tanks hold the Lava Blazes 4.5 yd behind the melee pile once
  no drake lives (decision 353).
- r1: after the drakes, Misdirection only onto the off-tank on the blaze the
  hunter shoots, only while it shoots one.
- r1: a bot held by the threat brake has its Auto Shot or wand on him
  interrupted.

**Ideas tried and rejected**: none yet.

**User's answers in force**:

- Done at 25 by the rule, 10 short of it (2026-12-05: 25 on `da72b9f32`, again
  on `f33624de4`; the 10-man stop on `4bb675a19`).
- Decision 353 (2026-12-21): off-tanks bring the blazes to the melee pile to
  be cleaved and never taunt or aggro him; both stand 4.5 yd behind the pile,
  23.3 yd from his centre, under the damage dealers' 90/80% threat brake;
  after the drakes Misdirection goes onto the off-tank holding the blaze the
  hunter shoots, only while it shoots one, never the main tank.
- Once no drake lives melee stay on him and ranged take the nearest blaze in
  range, under 10% too; no healer moves for the main tank's aura at 10.

**Open questions**: none.

## Round 1 (2026-12-21, on `9aed8c1b4`)

**Read**: window 198's report (30/30 valid, `os1`-`os30`) and its six
summaries; `--drag` on all 30; `--loose` on the five pulls where he stood off
his place; `--flamebreath` and the boss path on `os17`; the investigation
behind decision 353 (windows 197-198); the new `--pile` on all 30.

**Deaths by mechanic**: Flame Breath 21 (`os17` 20, `os23` the main tank);
melee from Sartharion 9 (4 pulls, `os17` 5 after the main tank died); melee
from Tenebron 8 (7 pulls, 0:30-0:36); melee from Vesperon 4 (3 pulls); own
Twilight Shift 4 and Torment 2 (`os17`); Shadow Breath 3 (`os21`).

**1. Decision 353, the off-tanks at the pile.** `--pile` over the 29 pulls
with the drakes dead (medians per pull): the off-tank 47 yd from the pile and
62 from him, within 8 yd of the pile 10% of the time; the second off-tank 26
and 40 yd, 14%; blazes on the off-tank 32%, the second 27%, ranged 30%. After
the drakes 66 Misdirections went onto the main tank and 133 onto the off-tank.
Root: `OffTankAnchor` falls back to `OFFTANK_IDLE_SPOT` once no drake is
landed; the second off-tank has no hold and chases by `rear flank`;
`RedirectTarget` names the off-tank whenever a blaze or whelp is up, else the
main tank. Fix: `OffTankAtPile` (an assist tank on the platform once
`DrakesGone`) runs `sartharion offtank hold` under the off-tank movement rule
and the tank charge hold; its anchor is `OffTankPileStand`, the melee flank
stand 4.5 yd further out (`OFFTANK_PILE_BACK`), pushed east along a wave's
corridor Y to stay 23.3 yd from him; `CorridorGroupFor` gives assist tanks the
melee corridors after the drakes; `PileAddFor` picks the nearest blaze or
whelp within 30 yd not on the other off-tank, loose first, and the hold
class-taunts it; its tank target drops the other off-tank's adds and him; the
threat brake covers assist tanks; `BlazeTankFor` and `RedirectDumpTarget` give
Misdirection its tank and dump shot.

**2. Hunters taking him at 0:10-0:15** (`os6` 0:12.5-0:15.3, `os8`
0:10.2-0:15.2, `os24` 0:10.7-0:15.5, `os30` 0:12.7-0:15.2, each a hunter). On
`os8` Obsiau's brake held at 0:08.546, an Explosive Shot tick (0:09.553) and an
Auto Shot (0:09.611) still landed, and he was on the hunter at 0:10.201. A
bug: the
brake means to keep every damage dealer under the main tank. Fix:
`UpdateSartharionThreatBrake` interrupts a held bot's auto-repeat spell aimed
at him; the `auto shot` action stays zeroed by the brake multiplier.

**Not picked**: Tenebron's landing (first by pulls) and the `os17` walk, left
for the next round: `--landings` and `--drakes` on `os10`, `os12`, `os14`,
`os21`, `os22`, `os26`.

**Next window should show**: in `--pile`, each off-tank within 8 yd of the
pile at least 70% of the time with the pile 7 yd or less and him 22-25 yd
(medians), blazes on the off-tanks 70% or more, no Misdirection onto the main
tank after the drakes and its shots mostly on blazes; in `--loose`, no stretch
on a hunter at 0:10-0:15 (was 4 of 30) and none on an off-tank after the last
drake's death (before it, the bear already held him at 0:07-0:12 in 3 pulls).

**Back-outs**: the pile goes if `--loose` shows him on an off-tank after the
last drake's death in 2 or more pulls; the Auto Shot interrupt goes if
hunters still take him at 0:10-0:15 in 2 or more of 30 or the kill's median
comes 10 s later with no fewer such stretches. No number retuned.

**New coordinates to navprobe (map 615)**, the pile stand for him at (3230,
504) and (3228.5, 504.7): no wave (3246.85, 520.15), (3246.20, 519.90); left
wave (3251.53, 513.00), (3250.31, 513.00); right wave (3246.85, 535.50),
(3246.20, 535.50). For him at (3238.8, 518): (3232.36, 540.43), (3232.36,
551.00), (3227.00, 535.50).

**Verdict on the previous fix**: none, round 1.
