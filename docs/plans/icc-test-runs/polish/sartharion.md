# Polish log: Sartharion (25N)

Trace slug `sartharion`, raid `os`: 25-man normal on pools `os1`-`os30`
(ilvl 213, design A/B/C by (n-1) mod 3), DC scenario `os-sartharion`: dropped
at (3236, 500), engaged on the main tank with all three drakes up. Tanks (main
/ off / second off): A prot paladin / prot warrior / blood DK, B prot warrior /
prot paladin / bear, C prot paladin / blood DK / bear; five healers, a hunter
or two. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--across
<trace>...` judges a window, `--finishes`, `--overlap`, `--drag` one pull;
`--ahead --window <reports or traces>` the heals ahead),
tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and
decisions: `docs/raids/obsidian-sanctum/sartharion.md`, the drakes alone
`drakes.md`. Older rounds: `history/sartharion.md`.

## State

**Fight model.** The main tank drags him south to (3221, 485); he settles
about (3230, 504) facing the main tank's left hold (3221.4, 513). The raid line
stands east at X 3248.6, melee on his north flank (about (3243, 517)).
Tsunamis every 25 s from 0:20, left and right patterns anti-phased: everyone
takes a wave-clear Y (melee 513 or 535.5, raid 551 or 535.5). The off-tank
holds each newest drake on its spot. On `f77e72c6e` Tenebron lands at 0:30 and
dies at 1:04, Shadron at 1:10 and 1:42, Vesperon at 2:09 and 2:47; Shadron's
Gift comes at 1:27, Vesperon's Torment at 2:41; then he goes down in 72 s, the
last 9-10 s under 10% with blazes every 1.4-2 s. What kills raids: a Flame
Breath while he faces the raid, a drake loose off the off-tank, Shadow Breath
on the raid, the main tank under Gift and Torment breaths.

**Status on `e6b08333b`** (window 208): clean A/B/C 10/10/10, median 4:00 (A
4:00, B 4:01, C 3:58; 3:58 on `f77e72c6e`), median 0 deaths; every r5 aim met,
no back-out. The user polishes on for kill time and against two drakes alive at
once (decisions 381, 387, 389, 391), so the Polished stop is waived. r6 is
untested; it is for raids in lower gear (decisions 415, 421).

**Open failures, by pulls**:

1. Melee out of a landed drake's reach 22% of its time (on `910f38ce5`).
2. Tenebron and Shadron alive together over 2 s: 1 pull (B), 4.0 s.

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
  (387a). Works.
- r4: big cooldowns open on Tenebron at 25 too, Heroism still at Shadron's
  landing (387b, `sartharion.lustwindow`). Works.
- r4: a rogue's Tricks goes only onto a tank until no drake lives, the main
  tank inside the pull window (`TricksKeptForTanks`). Works.
- r4: the main tank stands still in his lane while Sartharion is on a damage
  dealer or walks back (`MainTankAwaitsBoss`). Works.
- r5: a threat brake on each landed drake until it is under 80% (389,
  `sartharion.drakebrake`). Works.
- r5: no redirect cast on his platform before the pull or after his death, a
  waiting one dropped, none on the main tank between drakes (391). Works.
- r5: in the first 20 s off the main tank, he taunts or walks into taunt reach,
  damage dealers hold (`sartharion.pullhold`), the raid leaves his front (391).
  Works.
- r5: the off-tank takes a drake out of his front (`sartharion.haul`), melee
  never follow one in there (391). Not needed once in window 208.
- r6: one healer heals the main tank ahead of his swings and Flame Breath, all
  answer a hit that would kill a tank (`SartharionPredict.cpp`). Untested.

**Ideas tried and rejected**:

- Ranged and healers spread over the raid band in X slots (369c): rejected by
  the user.
- Counting the breath alone, without his swings, for the heals ahead (r6
  replay): one tank saved of 27.
- `TENEBRON_BURST_PCT` 95 to 90 (r4's back-out, met: his swings killed in 8
  pulls): not done, the drake brake answers the same deaths (389).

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
- Decision 389: damage dealers stop at 90% of the off-tank's threat on a landed
  drake until it is under 80%; the Tenebron burst stays at 95%.
- Decision 391: redirects kept for the pull; when they fail, the main tank
  taunts and nobody stands in his front; a drake that turned on the main tank
  goes back to its place. The damage dealers' hold (`sartharion.pullhold`) is
  r5's own addition, open question 2.
- No healer moves for the main tank's aura at 10.

**Open questions**:

1. Bring him back to his place if he ends west of it (X 3224 or less)? Neither
   the drag nor a hold does: it takes a main tank stand near (3249, 497)
   between waves, over 5 yd off his lane. One pull in 60 (`os11` on
   `18506d3c4`). Recommended: only if it shows again.
2. Keep the damage dealers' hold at the pull? r5 added it past decision 391:
   nobody without a redirect hits him until the main tank has 20,000 threat
   (10,000 with one off-tank), at most 20 s, in good pulls too. Without it a
   taunt alone lost him again in 3 s. Recommended: yes, if the next window
   shows it ending by 0:06 in the pulls that had their Misdirections.
3. In lower gear, spend a main tank button on a Flame Breath whose forecast is
   over his whole health? With r6 in place the replay has him dead in 2 pulls of
   60 instead of 4 at 200, 14 instead of 16 at 183. In our gear it would
   press one 18 times in 60 pulls and so have fewer left for Torment.
   Recommended: no, unless a raid in lower gear asks for it.

## Round 6 (2026-12-25, on `e6b08333b`)

**Read**: `g-predict.PLAN.md` part 3; no new window. The 60 valid traces of
`e6b08333b` and `f77e72c6e`, replayed second by second on the main tank.

**Replay** (scratch `dragons/`: `extract.py`, `sim.py`, `run1.py`). The recorded
hits land on a tank with less health and armor, the recorded heals come as they
did, and the healers also do what bots do for a tank lower than the recorded
one was: a cast under 65%, instants under 45%, his 25% button, Ardent Defender.
The second arm adds a port of the shared forecast, spikes and heals ahead.

- **Scaled** by our own tanks: paladin and warrior main tanks have 44.1k at item
  level 213, 50.1k at 226, 54k at 245, 58.2k at 256, so 0.9% of the 213 pool a
  level: 88% at 200, 73% at 183. Armor by the items' own: 97% and 92%, against
  the level 83 constant. Breaths take no armor. Healing stays as recorded.
- **Check**: unscaled it gives the recorded tank deaths.

| Main tank dead, of 60 pulls | 213 | 200 | 183 |
|---|---|---|---|
| without / with | 2 / 1 | 6 / 4 | 19 / 16 |
| healing 20% weaker too | 3 / 2 | 8 / 5 | 25 / 17 |
| healers slow to answer (recorded casts only) | 2 / 1 | 7 / 4 | 28 / 16 |

Five of the six saves are his swings after a breath. 14 of the last 16 at 183 are
one breath of 24-31k at 1:29-1:42 (Shadron's power and the Gift) into 20-26k: not
a heal's to stop. Floors 25, 40 and 60% and 1, 2 or 3 healers ahead save the same; 25% and
one cost least: 4.1 heals ahead a minute at 213, 1.6 of them let go, one answer
to a killing hit a minute.

**Built** (Fixes, r6). The breath counts from its cast's start (2 s) at its top
roll through the tank's auras (the Gift is on him, Shadron's power on the tank)
and resistance, only inside its 82 degrees and 60 yd. Healers: the beacon's
paladin first, on the lowest raider he reaches, then shaman, druid, priest; one
ahead with two or more healers on the platform; none while dodging or in the
realm. A dying raider comes before a heal ahead unless the tank is about to die.
Rows over the class heals, under Guardian Spirit, beacon and walks. Same code at
10 and 25.

**Reader**: `--ahead`, `--ahead --window`: tank deaths, the health a breath left,
the breath against its forecast; `raidobs/hits.py`.

**Next window should show** (30 pulls at 213, `--ahead --window`):

| | `e6b08333b` | aim |
|---|---|---|
| kills | 30 | 30, back out under 28 |
| a tank dead within 4 s from 60% or more | 0 | 0 |
| a cast heal under way at his hits of 8k or more | 36% | 45% or more |
| healer mana at +60 / +120 / +180 s | 73 / 65 / 58% | back out under 50% at +180 s |
| raid deaths before the first tank death | 0 | back out over 0.50 a pull |
| health a Flame Breath left a tank, lowest tenth / lowest | 39 / 6% | no lower |
| a breath over its forecast | - | none, else its size is read wrong |
| heals ahead a minute, let go | - | about 4, under half |
| median kill | 4:00 | no slower |

**Back out**: the ahead row only (answers to killing hits stay) if mana or raid
deaths trip; both rows if kills do.
