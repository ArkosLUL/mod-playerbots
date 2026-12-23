# Polish log: General Vezax (25-man, hard mode)

Trace slug `vezax`, traces filed as `general-vezax`, raid `uld`, DC scenario `uld-vezax`, pools `uld1`-`uld30` (design
A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/general_vezax.py` (`--help`; for this round `--lead`
and `--line`), tests in `tools/botobs/tests/test_general_vezax.py`. Mechanics and decisions:
`docs/raids/ulduar/vezax.md`. Rounds 1-17: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/vezax.md`; the windows
they and the boss doc number are that log's.

## State

**Fight model.** A vapor every 30 s, never killed. The sixth comes at 3:00 and 8 s later all of them merge into the
Saronite Animus, which spawns by the main tank's anchor. Vezax takes 1% damage behind his Barrier until it dies.
It can't be taunted, so threat alone holds it. Its Profound Darkness stacks every 2 s and outruns four healers by about
+80 s, so its phase is a race. What is left of Vezax then has to die under 40+ stacks. Two things decide a pull: who
holds the Animus, and whether the main tank lives with both bosses on him (Surge of Darkness at +16 and +79 s, a mark
and crashes between). Mana comes only from casting in Shadow Crash fields.

**Status on `9aed8c1b4`** (30 pulls, before this round's changes): 26 kills, clean A 9, B 8, C 9 of 10, so the 8 of 10
rule passes. Median kill 5:09. Animus phase 70 s in the kills (61.8-79.5), Vezax at 15.8% (13.2-23.3) as it spawns and
22.8% (18.4-31.5) as it dies. The 35 pulls on the three builds before it had no loss.

**Open failures, ranked**

1. A shadow priest takes the Animus off a warrior main tank at +18 s: `603_511` (uld2, B) and `603_546` (uld14, B),
   both lost. Fix this round.
2. A DK main tank dies with both bosses on him: `603_547` (uld1, A) at +47.6 s, a 29.5K crash and a mark's leech inside
   6 s; `603_552` (uld18, C) at +62.0 s, 57K healed against 90K taken in 12 s, 16K of it leech. Both lost. The study's
   answer is proposal 25, which is put off (below).
3. One melee dead to the Animus as it spawns (3:08-3:10) in 4 kills: uld3, uld5, uld11, uld29. Not looked into.
4. Dead and raised again, the main tank got no external in the late surge (`603_547`, `603_552`): `vezax late surge
   external action` never ran, though the other 28 pulls had one or two on him. Not looked into; both were lost already.

**Fixes in place.** Rounds 1-15 stand as their own logs judged them: no death in the baseline points at one, but only
the rows with figures were measured again.

| Round | Fix | Verdict |
|---|---|---|
| 1, 6 | Damage dealers hold at 90% of the threat of the tank that holds the boss | Holds, but a priest's running DoTs pass it (failure 1) |
| 2 | No cast hold outside fields for a bot on the Animus | Holds |
| 3 | A marked main tank stays put | Holds |
| 4 | Camp rows 30.5-39.5 yd out, healers in front; every spot checked against the floor | Holds |
| 5, 8 | Ranged slots move into the Animus's reach, across the Mark floor if they must | Holds |
| 7 | The main tank does not chase a loose Animus off the anchor | Holds |
| 8, 11 | Walks wait for a crash in flight; a dodge too slow for its strafe takes the search | Holds: 5 crash deaths in 30 pulls, 4 of them in lost ones |
| 9, 10 | The camp stays on past 45 yd once joined; mark spots are checked from him | Holds |
| 12 | Beacon and Sacred Shield on the main tank | Holds |
| 13 | A crash after the Animus phase's mark: the group turns away from the marked bot | Holds |
| 14, 15 | No healthstone mid-escape, stalled walks sent again; kick duty only to a bot that can kick | Holds; the healthstone hold was removed on 2026-12-23, since using one no longer stops a walk |
| 16 | Vampiric Blood and the priests' externals for the late surge | Works: no main tank died in 30 late surges (8 of 24 before); 43 externals on him in them |
| 17 | Burst cooldowns wait for the Animus | Works: 1,589 of 1,941 were ready at the spawn, 3 first uses went on Vezax; the Animus loses 1.37 %/s in its first 30 s (1.08-1.35 before) |
| 18 | The tank gets 6 s alone on the Animus, 10 s at most | Holds (verdict below) |
| 18 | Damage dealers stop on Vezax at 10%, not 15% | Holds (verdict below) |

**Tried or rejected**

- Holding healers' walks toward the Animus (round 6, out in round 7): the main tank lost a third of his healing.
- Stopping ranged at row 0's radius on the way to the Animus: the slot stays out of its reach in a north settle.
- Turning the group for a crash after a mark in every phase: 0-7 ticks at stake outside the Animus phase.
- Moving the camp out for Surge of Darkness: row 0 leaves heal reach of the main tank while he is hit twice as hard.
- Icebound Fortitude or Shield Wall kept for the late surge: the first surge is then about as deadly.

**User answers in force**

- Item level 226 rosters stay; marks only reach ranged and healers; ranged may cross the Mark floor for the Animus.
- Burst cooldowns are used before the spawn only if they are back by it.
- 2026-12-23, speedrun study: proposal 7 as proposed (about 6 s alone for the tank); proposal 8 with a **10%** stop
  line, the user's number and no lane's to move. He must never die before the Animus.
- Put off until the user says so: proposal 25, the main tank about 10 yd toward the camp, for when he still wipes after
  proposal 7.

**Done** by the 8 of 10 rule since `82c682723`; reopened for these two proposals only.

**Open questions.** None.

## Round 18 (base 9c5770c57)

**Data.** The 30 baseline pulls on `9aed8c1b4`, traces `603_511` to `603_567_general-vezax_17977*.ndjson`, all read by
script; `603_511`, `603_513`, `603_546`, `603_547`, `603_552`, `603_559` also singly.

**What the study said, checked.** It holds: phase, the four lost pulls and their causes, lust at +0.0 s, spawn health,
14 pulls at the stop line.

| The opening today, by `--lead` | Median | Range |
|---|---|---|
| A tank has it | +0.7 s | 0.0-2.3 |
| First waiting damage dealer joins | +2.7 s | 2.1-4.3 |
| First lust | 0.0 s | −0.2 to +0.7 |
| Its time off the tanks from then on, 26 pulls | 0 s | the other four 12.7 (`603_511`), 13.6 (`603_546`), 1.1, 0.4 |
| Damage in its first 17 s: main tank / top damage dealer | 45K / 296K | the two lost to a priest: 28K and 33K |

At the stop line: 14 of 30 pulls waited 0.4-21.7 s (120 s in all). He fell 0.2-1.9 points past it on DoTs and tanks, and
loses 0.31-0.56 %/s before it.

**Proposal 7** (`b276c148b`; Vezax files only).

- One clock for the raid, run by the tick: a tank has held it 6 s without a break, or 10 s have passed since the summon.
  Tanks, hunters and rogues still go at once. The redirect window no longer shares the cap and stays 6 s: every Misdirection
  and Tricks went out by +2.8 s.
- Lust goes at 5 s of tank hold, a second before the raid, because the shared burst gate needs 3 s of a tank on the
  shaman's own target. On Vezax that is already there; once on the Animus it starts over.
- Beyond the wording, for "alone" to be true: a bot not yet on the Animus uses no area damage while it lives. In the
  baseline Starfall and Death and Decay hit it for bots still on Vezax.
- Side effect: personal burst moves about 4 s later too, since the shared 5 s dwell starts at each bot's switch.

**Proposal 8** (`5378de74d`; Vezax files only). The line is 10%; tanks still go on to 2%. In the baseline's worst wait he
fell 1.9 points past the line, so he should stay above 8%. From 12% down every roster hit on him is logged until the pull
ends.

**Retunes and back-outs**

| Constant | Old | New | Take it out when |
|---|---|---|---|
| `ULDUAR_VEZAX_ANIMUS_TANK_LEAD_MS` | 2000 | 6000 | the kills' median Animus phase passes 75 s |
| `ULDUAR_VEZAX_ANIMUS_HOLD_CAP_MS` | 6000 | 10000 | with it |
| `ULDUAR_VEZAX_ANIMUS_LUST_LEAD_MS` | none | 5000 | with it |
| `ULDUAR_VEZAX_ANIMUS_REDIRECT_MS` | shared the cap, 6000 | 6000 | with it |
| `ULDUAR_VEZAX_HOLD_HEALTH_PCT` | 15 | 10 | the first kill without an Animus |

Each commit reverts alone, checked with `git merge-tree`.

**The next window should show**

- `--lead`: the raid joins at about +7 s and never past +11 s, on `lead` and seldom on `cap`; lust at about +6 s; at the
  join the tank well ahead of the next bot (the videos: 19K against 84K at +7 s); no damage dealer with the Animus for
  over 2 s; the phase under 80 s in every kill, its median at most 75.
- `--line`: the hold starts at 10%, lowest before the spawn 8% or more, health at the spawn under today's 15.8%, never
  `KILLED WITHOUT AN ANIMUS`.
- `--burst`: Feral Spirit's first use on the Animus (review fix below).
- `--burst` will read a later first use (median +8.9 s today) and a lower first 30 s: the raid joins later, so judge the
  phase's length instead.
- No loss with a non-tank holding the Animus; the DK deaths (failure 2) are not addressed.

**10/25, normal, a real player.** No size or player branch; only hard mode has an Animus or a stop line. A real tank
counts as the holder by spec.

**Review fixes.** Feral Spirit is not in the shared burst list, so nothing held it: in the baseline the enhancement shaman
sent it at Vezax in the 5 s before the spawn in 10 pulls and behind the Barrier in 10 more, and the longer lead would
have added 5. Vezax's burst hold now covers it (`VezaxMultipliers.cpp`; out with the burst hold). The option's text in
`playerbots.conf.dist` still said 15%.

**Left alone.** The upstream PR texts (`docs/plans/ulduar-upstream-pr/`, `docs/plans/raid-pr-reexport/`) still say 15%.
`ULDUAR_VEZAX_BURST_ANIMUS_GRACE_MS` (5 s) assumes the old join, so it is now on the safe side.

**Verdict** (window 213 on `d7cf9fb65`, 55 pulls; 30 of `9aed8c1b4` in brackets): 52 kills, all clean (26 of 30), A 17 of
17, B 18 and C 17 of 19, median 5:08 (5:09), 106 deaths (129 in 30). `--lead`: the raid joins at +6.6 s (2.7), lust at
+5.7, no damage dealer held the Animus for 2 s, its phase 73.9 s (70.3; out over 75), over 80 s in 5 of 52. `--line`:
lowest before the spawn 8.7%, no kill without an Animus. **Both hold.** Shadow Crash killed 16 (5) and Searing Flames 5
(0), not looked into.
