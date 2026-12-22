# Polish history: Sartharion

Older rounds of [the polish log](../sartharion.md), oldest first.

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

## Round 3 (2026-12-22, on `910f38ce5`)

**Read**: `w204-sartharion.md` (30/30 valid, `os1`-`os30`); decision 381;
`boss_sartharion.cpp` and `instance_obsidian_sanctum.cpp` (portal, Gift,
Torment, `JustDied`); all 30 traces through scratch scripts, `--loose`,
`--reach`, `--pile` and the new `--across`.

**Deaths by mechanic**: melee from Shadron 6 (4 pulls), Vesperon 5 (5),
Tenebron 4 (4), Sartharion 1 (`os5`, 0:02); Flame Breath 3 (`os20`, 1:09);
Shadow Breath 1. None in the realm or after the drakes, no main tank.

**(a) Vesperon.** As Torment came (2:41) he was at 19% (7-34), 24 of 30 at 25%
or less, the other six at 25.5-33.9%. Finishing him takes 2-12 s, those six
8-12 s against the 12-24 s their trip cost, and Torment lasts 10 s with a trip
too. Built at `VESPERON_FINISH_PCT` 35 (the user's "about 25%", lane may
tune), read as Torment reaches the main tank with Tenebron and Shadron dead
(`UpdateVesperonTrip`, `sartharion.finishvesperon`); else the squad goes in.

**(b) Shadron.** `EntersForShadron` (one off-tank only) gates the entry. The
only way in at 25 is then Torment, which Vesperon's death strips from everyone,
so nobody enters for a dead drake's acolyte, and `RealmAddsWorthKilling` names
only Vesperon's: a squad inside leaves Shadron's orphan and walks out when his
dies. The second off-tank is in the squad, so he stays out too. Unchanged and
checked: the burst window opens at Shadron's landing (1:09.6-1:09.8), 17 s
before Gift, and Heroism goes at 1:11.5.

**(c) Ranged.** `UpdateLooseBlazes` (tracker bot, once no drake lives) stamps
each blaze on a healer or ranged; `LooseBlazeFor` gives a ranged the nearest
one stamped 2 s ago (`LOOSE_BLAZE_MS`), else him. The wait leaves the off-tanks
the first go: a blaze there reaches a tank in a median 0.5 s, 9 of 10 in 1.9 s.
Threat: every brake came before 0:34, none under 2.0 times the main tank's
damage; with all their damage on him after the drakes a ranged projects at
most 1.63 times it (a melee reaches 1.54 unbraked), so none is expected. From
the left-wave hold, 48 yd off, they deal him 5.1k a second a bot, 5.5k from the
home hold.

**Next window should show** (`--across`; `910f38ce5` first, then the aim):

| | `910f38ce5` | aim |
|---|---|---|
| kill, median (A / B / C) | 4:33 (4:38 / 4:45 / 4:24) | about 4:00, 30 clean |
| Shadron's trips; dead after Gift | 30; 23.8 s | 0; 15 s |
| Gift; main tank's lowest; dead under it | 6.7 s; 48% (19%); 0 | 15 s; over 30%; 0-1 |
| Vesperon's trips; dead after Torment | 30; 22.4 s | 0-2; 6 s |
| Torment; lowest; dead under it | 10.0 s; 58% (18%); 0 | 6 s; 58%; 0 |
| realm entries for nobody | 0 | 0 |
| after the drakes | 91 s | 65-75 s |
| ranged on him, over / under 10% | 49% / 27% | 85% / 65% |
| ranged on a blaze not loose | 39% / 58% | 3% / 10% |
| blazes on tanks; one loose | 82% / 62%; 2% / 22% | 80% / 60%; 5% / 35% |
| dead after the drakes | 0 | 0 |

`--reach`: realm exits 5.7% of melee's time to about 0. `--loose`: none after
the drakes, as now.

**Back-outs**:

- (b), the user's: the trip returns if the main tank dies under Gift in 2 or
  more of 30 pulls.
- (a): `VESPERON_FINISH_PCT` back to 25 if a Vesperon at 25-35% takes over 15 s
  in 2 or more pulls; the trip returns if the main tank dies under Torment in
  2 or more of 30 with it skipped.
- (c): ranged back on the nearest blaze if raiders die to blazes after the last
  drake in 2 or more of 30 pulls, or he turns on a damage dealer there in 2 or
  more. `LOOSE_BLAZE_MS` to 1000 first if a blaze is loose over 10% of the time
  over 10%.

**Reader**: `--finishes` and `--across`, not in `--summary`. No new
coordinates. Review: "longest stay without one" counted the whole visit of a
bot that left before the aura fell (21.0 s for 7.9 on 10-man `615_50`), fixed;
no pull on `910f38ce5` had one, so its figures stand.

**Verdict on the previous fix** (r2, clean A/B/C 10/10/10, median 4:40 to
4:33): the opener's Tricks works (0 stretches on the bear or a hunter, 8 and 2
before; one of 1.2 s on a melee at 0:09, `os20`). Decision 369 partial: in
reach 78% (71 before, aim 80), realm exit 5.7% (8.9, aim 3), crossings 9 of 922
dodges (28% before). Decision 370a works: within 8 yd 96% (55, aim 70), him
19.8 yd, no turn on an off-tank; blazes with 3+ melee 38% (34, aim 50).
