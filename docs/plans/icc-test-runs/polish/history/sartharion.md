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

## Round 5 (2026-12-22, on `f77e72c6e`)

**Read**: `w207-sartharion.md` (30/30 valid); decisions 389, 391; all 30 traces
through `--across`, `--flamebreath`, `--loose`, `--drag` and scratch scripts,
the 30 before them for what hunters and rogues carried over; the core's aura
save and cooldown code.

**Deaths by mechanic**: Flame Breath 64 (4 pulls), Sartharion's melee 13 (4),
Tenebron's 12 (8), Shadron's 9 (5), Vesperon's 8 (6), Twilight Shift 8 (2),
Torment 3, blaze 2, four others 1 each.

**(391) No Misdirection at the pull.** Every one of the 9 that failed was a
hunter who had cast one, unspent, as the pool's previous pull ended; so had the
4 failed rogues, no other hunter had. At his death the encounter's block opens
and the class nodes `low tank threat` and `misdirection on main tank` fire. The
aura is saved at logout and does not run down offline
(`Player::_LoadAuras`), its target is lost, and the 30 s cooldown starts
only when it ends, about 3 s before the pull: next cast at 0:26.5-0:31. Now
`OsRedirectsKeptForPull` zeroes the class casts on the platform outside a live
fight, and one still waiting on arrival is dropped, so it is back 0-3 s in.
**For the orchestrator**: DC's `DcTestRunJob::ClearCarriedAuras` keeps positive
auras; dropping 34477 and 57934 there, before its cooldown reset, would close
those seconds too. Real raids have the same case after a relog.

**(391) The pull without them.** `os26`, `os27`: 0 and 4k redirected by 0:05,
against 18-50k in the kills. Taunted back, he left for the next hit in 3 s, and
the main tank dragged on. `os15`: a pet held him at home to 0:05.7, then he
turned to the main tank through the raid line, 10-33 degrees off his front.
Fix: `MainTankMustRegain` before the drag and `MainTankAwaitsBoss`;
`PullHoldsDealer` until 20,000 threat, 10,000 with one off-tank (10-man: half the
redirecters, total damage on him 12-45k by 0:05, never lost for 2 s in 30 pulls
on `4bb675a19`); `SartharionPullFrontAction` from 0:05.

**(391) `os6`.** Both rogues put Tricks on the main tank between the drakes
(1:06, 1:08); it went off on Shadron as he landed, the off-tank's Dark Command
spent at 1:09.7. He walked to (3226, 529), 34 degrees off Sartharion's front,
melee at 38-42. 18 of 30 pulls spent such a redirect on a drake. Fix: none goes
onto the main tank from 0:20 until no drake lives; `UpdateOffTankHaul` (existing
pickup spot, no new coordinate); `DrakeLeadsIntoHisFront`, `DrakeFrontExit`.

**(389) Drake brake.** `UpdateDrakeThreatBrake`. 13 of the 16 fell in the first
2 s, before the off-tank had threat to take 90% of, so nobody but a redirecting
bot hits a drake until he has 8,000. Pets go on: they held a landing drake
0.2-0.6 s and nobody died of it. A braked bot keeps the drake as target and
its big cooldowns. No brake without a living off-tank: the main tank never
builds threat on a drake. With two landed (10-man, every pull) the one the bot
is on counts first.

**Reader**: `--pull` (in `--summary`), `--landings` with pace, dead and brake,
both in `--across`. No code shared with other raids changed. The redirect rule
sits in OS's `RaidWide/` and `Shared/`, which the solo drakes use too: it acts
only inside his room with no OS fight live, so never in theirs.

**Next window should show** (30 pulls, `--across` unless named):

| | `f77e72c6e` | aim |
|---|---|---|
| no Misdirection on the main tank at the pull | 3 | 0 |
| he off the main tank over 2 s before 0:20 | 5, longest 7.6 s | 2, none lost |
| breaths on the raid that kill | 4 pulls, 50 dead | 0 |
| dead to a drake within 12 s of landing | 16 in 13 pulls | under 5 pulls |
| landing to 80%, Tenebron / Shadron / Vesperon | 10.5 / 9.5 / 11.2 s | no more than 3 s over |
| landing to death | 33.5 / 32.4 / 38.2 s | the same |
| seconds braked on a drake, a damage dealer | 0 | under 4 |
| damage dealers held at the pull until | no hold | 5-6 s, never past 8 |
| Tenebron and Shadron both alive | 3, all lost | 0 |
| redirects on the main tank with a drake alive | 58 in 24 pulls | 0 |
| hauls (`--landings`) | 2 by place (`os6`, `os11`) | 3 pulls at most |
| kills, clean (A / B / C) | 27, 26 (10 / 9 / 7) | 30, 29 |
| median kill | 3:58 | no slower |

**Back-outs**: `DRAKE_THREAT_FLOOR` 8,000 to 4,000 if any drake's median time
to 80% is over 3 s longer; the drake brake out if the median kill passes 4:05
or healers die at landings in 3 or more pulls, unless landing deaths fall under
5 pulls. `PULL_THREAT_FLOOR` 20,000 to 12,000 if holds run past 0:08 in 2 or
more pulls that had their Misdirections. `PULL_FRONT_FROM_MS` 5 to 7 s if more
than 3 bots step in a pull that had him at once. The haul out if it starts in
more than 3 pulls with no drake on the main tank.

**Verdict on the previous fix** (r4): works in every composition. Two drakes
together 13 pulls to 3, all three lost already; big cooldowns 1:09.7 to 0:35,
Heroism 1:09.6; pull redirects on a melee 8 to 0; off his place 1 to 1 (`os27`,
4 yd). 387b's back-out not met: Shadron outlived Vesperon's first damage in one
pull, `os15`, lost. `MainTankAwaitsBoss`: off the main tank after the latch once,
2.7 s (`os27`), not met. Missed: Tenebron's swings killed in 8 pulls (aim 4), and
the kill is no faster, 3:55 to 3:58 (A 3:56, B 3:57, C 4:02).
