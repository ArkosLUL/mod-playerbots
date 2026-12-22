# Polish log: Sartharion (25N)

Trace slug `sartharion`, raid `os`: 25-man normal on pools `os1`-`os30`
(ilvl 213, design A/B/C by (n-1) mod 3), DC scenario `os-sartharion`: dropped
at (3236, 500), engaged on the main tank with all three drakes up. Tanks (main
/ off / second off): A prot paladin / prot warrior / blood DK, B prot warrior /
prot paladin / bear, C prot paladin / blood DK / bear; five healers, a hunter
or two. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--across
<trace>...` judges r3 over a window, `--finishes` one pull), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`, the drakes alone `drakes.md`.
Older rounds: `history/sartharion.md`.

## State

**Fight model.** The main tank drags him south to (3221, 485); he settles
about (3230, 504) facing the main tank's left hold (3221.4, 513). The raid line
stands east at X 3248.6, melee on his north flank (about (3243, 517)).
Tsunamis every 25 s from 0:20, left and right patterns anti-phased: everyone
takes a wave-clear Y (melee 513 or 535.5, raid 551 or 535.5). The off-tank
holds each newest drake on its spot (Tenebron lands 0:31, Shadron 1:10,
Vesperon 2:09). Shadron's Gift comes at 1:27, Vesperon's Torment at 2:41. On
`910f38ce5` the drakes die about 1:08, 1:51 and 3:03, then he goes from 70% to
the kill at 4:16-5:06, the last 14-16 s under 10% with blazes every 1.4-2 s.
What kills raids: a Flame Breath while he faces the raid, a drake loose off
the off-tank, Shadow Breath on the raid, the main tank under Gift and Torment
breaths, realm deaths.

**Status on `910f38ce5`**: clean A/B/C 10/10/10, kill at a median 4:33 (A 4:38,
B 4:45, C 4:24), 20 dead in 12 pulls. Done by the rule; the user polishes on
for kill time (decision 381, aim about 4:00), so the Polished stop is waived.

**Where the kill time goes** (`910f38ce5`): Shadron's trip 0.9M missed, 10 s;
Vesperon's 1.8M, 21 s; after the drakes 91 s, with the ranged on blazes 40% of
it, 69% under 10%.

**Open failures, by pulls** (on `910f38ce5`):

1. A landing drake: Shadron killed 6 (1:13-1:17), Vesperon 5 (2:08-2:13),
   Tenebron 5 (0:31-0:40), in 11 pulls, all but one by melee. Not root-caused.
2. A Flame Breath off the main tank at 1:09 killed 3 melee (`os20`, once).
3. Melee out of a landed drake's reach 22% of its time: walking to it 10.5%,
   within 10 s of a realm exit 5.7%, under a wave 4.5%, fissure 1.0%.
4. He walked onto the main tank at the left hold after the drag latched (once,
   `os17` on `9aed8c1b4`, a wipe; not since). Not root-caused.

**Fixes in place**:

- r1: both off-tanks hold the blazes at the melee pile once no drake lives
  (decision 353), r2: 1 yd past the melee's stand (`OFFTANK_PILE_BACK` 1.0,
  decision 370a). Works: within 8 yd 96%, him 19.8 yd, never on an off-tank.
- r1: after the drakes Misdirection only onto the off-tank on the blaze the
  hunter shoots. Works.
- r1: a braked bot's Auto Shot or wand on him is interrupted. Works.
- r2: `os opener redirect` zeroed for Sartharion. Works: no stretch on the bear
  or a hunter at 0:06-0:15.
- r2: `MeleeWaveStand`, `FissureHarmless`, the nearest own-side fissure step
  and `sartharion realm reengage` (decision 369). Partial: in reach 78%.
- r3: at 25 the squad finishes Shadron and Vesperon instead of entering (381a,
  b). Untested.
- r3: after the drakes ranged stay on him, off a blaze unless it has been on a
  healer or ranged for 2 s (381c). Untested.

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
- No healer moves for the main tank's aura at 10.

**Open questions** (figures on `910f38ce5`, the next window decides):

1. Let burst through under Gift at 25 while a drake is landed, as at 10? Gift
   shuts the burst window; 2-3 long cooldowns a pull waited out its 6.7 s and
   went off at 1:35-1:51. With 381b it runs until Shadron dies, about 15 s.
   Recommended: yes.
2. Open the burst window on Tenebron at 25, as at 10? It opens at Shadron's
   landing, 1:10, so a 3 min cooldown is back at 4:10, past a 4:00 kill;
   from about 0:35 its second use falls at 3:35, on him. Recommended: yes if
   the median comes under 4:10.
3. Let a paladin main tank (A, C) spend Divine Protection on the Gift wave?
   The 1:35.1-1:35.5 wave came after Gift in 30 of 30, now it falls under it,
   and he keeps the button for the first Torment wave (11 of 20 used it at
   2:50), which a finished Vesperon leaves without Torment. Recommended: only
   if he dies or falls under 20% in that wave in 2 or more pulls.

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
