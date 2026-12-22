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
holds each newest drake on its spot. On `f77e72c6e` Tenebron lands at 0:30 and
dies at 1:04, Shadron at 1:10 and 1:42, Vesperon at 2:09 and 2:47; Shadron's
Gift comes at 1:27, Vesperon's Torment at 2:41; then he goes down in 72 s, the
last 9-10 s under 10% with blazes every 1.4-2 s. What kills raids: a Flame
Breath while he faces the raid, a drake loose off the off-tank, Shadow Breath
on the raid, the main tank under Gift and Torment breaths.

**Status on `f77e72c6e`**: clean A/B/C 10/9/7, 27 kills of 30, median 3:58 (A
3:56, B 3:57, C 4:02). Not clean: `os26` (B), `os15` and `os27` (C) wipes, `os6`
(C) a kill with 12 dead. The user polishes on for kill time and against two
drakes alive at once (decisions 381, 387, 389, 391), so the Polished stop is
waived.

**Open failures, by pulls** (on `f77e72c6e`, all three with a fix in r5,
untested):

1. A drake just down turns on the raid: 16 dead to it within 12 s of touchdown
   in 13 pulls.
2. No Misdirection on the main tank at the pull: 3 pulls, all lost to Flame
   Breaths at 0:07-0:18.
3. A drake on the main tank, melee behind it in his front: `os6`, 8 dead.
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
  (387a). Works.
- r4: big cooldowns open on Tenebron at 25 too, Heroism still at Shadron's
  landing (387b, `sartharion.lustwindow`). Works.
- r4: a rogue's Tricks goes only onto a tank until no drake lives, the main
  tank inside the pull window (`TricksKeptForTanks`). Works.
- r4: the main tank stands still in his lane while Sartharion is on a damage
  dealer or walks back (`MainTankAwaitsBoss`). Works.
- r5: a threat brake on each landed drake until it is under 80% (389,
  `sartharion.drakebrake`). Untested.
- r5: no redirect cast on his platform before the pull or after his death, a
  waiting one dropped, none on the main tank between drakes (391). Untested.
- r5: in the first 20 s off the main tank, he taunts or walks into taunt reach,
  damage dealers hold (`sartharion.pullhold`), the raid leaves his front (391).
  Untested.
- r5: the off-tank takes a drake out of his front (`sartharion.haul`), melee
  never follow one in there (391). Untested.

**Ideas tried and rejected**:

- Ranged and healers spread over the raid band in X slots (369c): rejected by
  the user.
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
