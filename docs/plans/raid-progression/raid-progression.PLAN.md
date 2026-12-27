# Raid progression loop: replacing the polish loop

The user's ask (2026-12-25): improve the raid polish loop, and maybe stop calling it polish, because the goal is wider: a
strategy that clears the thresholds the user sets and then kills faster, so the most damage on the boss with the raid
alive. Maybe with agents for new jobs, and with a workflow that is less rigid.

**Scope** (the user, 2026-12-25): this plan improves how the loop runs. Boss layouts, tactics and questions about rulings
belong to the session that runs the loop; a trial here tests an agent or a script, and its boss findings are only input for
the loop.

**Status:** built on `rt/score` (worktree `build-toc-wt/rt-score`) and merged into `Custom` as `4f05c7836` on 2026-12-25 by
the session that runs the loop, which reported the user's order to merge and switch:

- the scoreboard with the next step, the walk script with danger areas learned for every boss, the one-page summary, the
  loop's new section in `docs/systems/raid-test-runs.md`;
- outside the repo: `build-toc-wt/raid-progression-lane.js` and the agents `raid-strategist`, `raid-builder`,
  `raid-reviewer`, `raid-positions` in `~/.claude/agents/`.

**First ten lanes on the new script** (2026-12-25, five `fix`, five `build`), against the 46 old lanes since 2026-12-23:

- Cost at list price: median $12.11 against $16.50 (quartiles 10.63 to 14.70 against 14.02 to 21.50); the reviewer about
  $2.25, was $3.99. All ten changed code and had their review; none failed.
- No `positions` or `tactics` lane ran, so `raid-positions` in a lane and `raid-strategist` are still unproven. Window 223b's
  scoreboard asked for `positions` on Valithria 25H and 25N and Lady Deathwhisper 25H and for `tactics` on Sartharion and
  Malygos. The loop's session forgot all but Malygos (closed by the user) as its chat was summarized.
- Two causes in the scoreboard itself: a boss at 8 of 10 was asked for ten more pulls first, and every merge started that
  count again, so the steps after it almost never showed; and `positions` after a `fix` waited behind each new `fix`
  (Sindragosa and the Lich King, windows 224 to 227).
- The loop overruled `pull` for Halion r2 and r3 by hand: with 0 of 5 and 0 of 22 kills more pulls could not help.
- The builder's context filled up (355 to 366k) and was summarized in 8 of 10 lanes, mostly from whole source files read with
  `cat` although the page names line ranges. Open: whether a tighter page or a split of the work helps.

**Built for that, merged into `Custom` as `6ac6e6c72` on 2026-12-26 on the user's yes:** the board (step 4; `board.py`, rows in
`.wave-loop/board/`), `fix` before ten pulls once 8 of 10 is out of reach, kill time from 8 of 10 on with the ten extra pulls
only before `done`, a plan-only `positions` lane beside a `fix`. The board starts with 71 rows out of the reports of windows
220 to 228. Malygos has two: the speed kill on is open, the speed kill off is closed by the user. No row yet, because no report of theirs is in
the cache: the Ruby Sanctum's mini-bosses and trash, and whatever was last pulled before window 220.

**Merged as `e91763ea1` on 2026-12-26 on the user's yes:** a boss pulled with another raid's rosters (a gear test) and
a job with `"trial": true` (a changed setting, such as Malygos' speed kill off) no longer change the boss's row. The rows
of Festergut and Putricide 25N show window 222's pulls at item level 226 until window 230, which pulls both with `iccn`.

**`pb-check` runs the tests in `tools/raidtest/tests` since 2026-12-26** (the user's yes), when `tools/raidtest`,
`tools/botobs` or a raid's source changes; a branch without `cb20ec574` skips them, since older copies hold failing ones.

Not ordered yet: steps 2 and 5 below, and step 4's rename.

The loop today: [raid-test-runs.md](../../systems/raid-test-runs.md) `## The loop`, lane brief
[g-polish.PLAN.md](../icc-test-runs/g-polish.PLAN.md), lane script `build-toc-wt/raid-polish-lane.js`.

## What the investigation found (2026-12-25)

1. **The loop does not measure damage.** Each trace holds every bot's damage about four times a second (`snap.u`, field
   `dealt`), but `tools/raidtest/report.py` never reads it. The brief ranks work by the number of pulls with a missed
   mechanic (steps 3 and 4) and says never to judge by kill rate. That order is the user's, decisions 127 and 131 of
   2026-12-12. Kill time became a goal only boss by boss, on the user's word (381, 394-398).
2. **The large jumps came from new tactics, not from fixing missed mechanics.** About 310 polish rounds merged since
   2026-12-05, at a median $16.60 list price a lane.

   | Boss | Before | What changed | After |
   |---|---|---|---|
   | Sindragosa 25N | r2-r27: no kill, median 16-38% health left | the user's layout and places (334-340 r24, 382-385 r28); r24 alone changed little | r28 15 of 30, then 22, 27, 30 |
   | Putricide 25H | r29-r35: 0-3 kills of 30 | the user's "too much walking" (360-365, r36), then the video study's seven changes (422, r39) and r40 | r36 8 clean of 30, r40 25 kills |
   | Council 25H | median kill 4:10 | the video study's changes (427, r22) | 3:19, on 13 valid pulls |

   Nobody in the loop has the job of proposing a new tactic. A lane may only ask for one; the user and the study sessions
   they start have done it.
3. **Nobody checks whether a plan can win in time.** Lich King 25H, window 217: in phase two he loses 2.3% in the first
   minute, with 14-17 damage dealers alive. From 70% to 40% that is 13 minutes, and phase two starts after about 4, so it
   would end past his Berserk at 15:00 with nobody dead. After 45 rounds and about 2,980 recorded pulls at both sizes he has
   no kill, and the State section of his log does not mention the Berserk. Sindragosa's round after window 206 did make
   this comparison (time to the sixth death against time to take 35%), and her kills went from 15 to 22.
4. **Tests are fast, lanes are slow.** One boss, 60 pulls: 9-13 minutes from the first pull to the last end in most
   windows of 2026-12-19 to 22 (Lich King 11-16). A lane: lead median 51 minutes, reviewer 23 (last 5 days). A window of
   250-300 raids takes about an hour, so each result waits for the whole window.
5. **Chance decides many verdicts.** A boss whose true clean rate is 85% fails "8 of 10 in each design" in 45% of windows,
   one at 80% in 69%. Telling 60% kills from 80% takes about 80 pulls a side. Kill time needs far fewer: 30 pulls showed an
   8 s difference on Faction Champions (5:09). Chance of passing in all three designs, by the true clean rate:

   | True rate | 8 of 10 each | 8 of 10 each, second try allowed | 16 of 20 each |
   |---|---|---|---|
   | 75% | 15% | 27% | 7% |
   | 80% | 31% | 53% | 25% |
   | 90% | 80% | 96% | 88% |
6. **Old and new are compared across windows**, with several changes in one round and different loads. Load alone took
   Putricide 25N from 20 kills to 13. `a2aea4f09` already compares inside one window: predictive healing is on in every
   second raid, and the trace header says which.
7. **The plan file is 4,565 lines**, about 1,470 of them a Status section in prose. No table says where each boss stands.

**Damage per living damage dealer, 25H,** the newest 5 finished pulls each, `facts/damage_probe.py`. Festergut is the
nearest to standing still. Short fights read high, because Bloodlust covers more of them: his third minute alone is about
13k. A bot walking deals 37-78% of what it deals standing.

| Boss | Kills | Length | Damage a second | Walking | No damage for 3 s or more | Damage on boss units |
|---|---|---|---|---|---|---|
| Festergut | 5 | 3:50 | 15.6k | 11% | 2% | 100% |
| Lich King (only up to about 3:40) | 0 | 3:40 | 14.8k | 21% | 10% | 87% |
| Putricide | 5 | 7:18 | 11.0k | 32% | 10% | 64% |
| Council | 5 | 3:44 | 10.6k | 15% | 11% | 96% |
| Sindragosa | 1 | 6:15 | 10.0k | 18% | 13% | 78% |
| Deathwhisper (older build) | 5 | 9:05 | 8.7k | 34% | 19% | 54% |

## The design

**Goal per boss and difficulty, in this order:** the clear threshold, then kill time. Every result is stated as kills won or
seconds saved.

**Stages.** *Progress*: no reliable kill. *Secure*: kills, but short of the threshold. *Speed*: threshold met, kill time
goes down. *Done*: pulled again only after an upstream merge.

**The scoreboard, a script** (`tools/raidtest/score.py`, run as each job ends, its result in the report):

- first line: the weakest design and what costs it the most kills or seconds;
- clear: kills, clean kills and median kill time per design, never pooled;
- the race, per phase: his health lost a minute, the projected kill time, against the Berserk and the time of the sixth
  death. The smaller gap to close says whether the boss needs damage or survival;
- damage per living damage dealer per phase, and where the rest went: dead, walking, no target, on adds, held back by a
  threat brake or a cooldown hold;
- old against new, when the window compared two versions.

**The next step comes from the scoreboard, not from a fixed lane:**

| The scoreboard shows | Next step | Who does it |
|---|---|---|
| every roster design at 8 of 10, or one at 7 | 10 more pulls a design, then judged on all 20 (16 of 20 each); never pulled until it passes | script |
| a design clearly under the threshold | that design's own cause, even if the others pass | the row below that fits |
| a tactic's number was only estimated (28 yd for the Lich King's Ice Spheres, 414 c) | 3-4 values in one window | script |
| bots not doing what the strategy says, and it costs kills or seconds | a fix | today's lane: analyst, lead, reviewer |
| the race cannot be won with the current plan, or two rounds without a gain in kills, health left or seconds | new tactics | strategist, then a lane |
| the cause is unknown | a trace question, or a recording | `raidobs-analyst` |
| threshold met | Speed: the largest loss of damage first | strategist, then lanes |
| two Speed tests in a row under the user's limit | Done | script |

**One new agent, `raid-strategist`** (`~/.claude/agents/`, reads only, writes no code): the studies the user started by hand
([Council](../council-video-study/council-video-study.PLAN.md)), as a standing job. It never invents a tactic without research. Sources, in order:

1. how real raids do it: guides ([guide-sources.md](../../systems/guide-sources.md)) and kill videos. A boss without a study
   gets one first; the strategist names the video it misses and the orchestrator fetches it;
2. what the boss does on this server: core script and spell data (`fightmodel.py`);
3. our own pulls: where time and players are lost, per roster design;
4. the log's rejected ideas and the user's rulings, so that neither comes back.

Output: at most five changes, ordered by expected kills or seconds. Each names its source (the guide, or the video and its
time), what our pulls show, its arithmetic, a replay on recorded pulls where possible, its risk, the cheapest test and the
result that would prove it wrong. An idea of its own is marked as one, needs the replay, and ranks after those with a source.
It checks first that the whole plan fits the Berserk.

**A second new agent, `raid-positions`** (`~/.claude/agents/raid-positions.md`), on its own and not part of the strategist:
where each role stands in each phase so that the fewest walks are needed. It starts from where real raids stand and how far
each ability reaches here, and replays its plan on recorded pulls before a lane builds it. It runs when the scoreboard's
walking table shows a rule costing much casting time, and once for every new strategy. Its plan goes to the loop's
orchestrator, which gives it to a lane; a clash with a ruling joins the questions of that window's message to the user.

No other new agent: counting, tuning and verdicts are script work, and damage questions go to `raidobs-analyst`.

**What an agent starts with.** Measured on our own runs of the last 6 days:

| Agent | Tokens at the start | Its share of all input | Largest context |
|---|---|---|---|
| `raid-lane` (187 runs) | 33-34k | 16-18% | 320-364k |
| `raidobs-analyst` (35 runs) | 9k | 10-11% | 139-164k |

What fills a lane's context afterwards, by share of the re-reading cost: strategy code 37% (a median 232k characters), trace
tools' output 16%, docs 11%, scratch scripts 7%, everything else under 7% each. So the reading list matters more than the
start. Rules for every raid agent:

- **Clean start:** `omitClaudeMd: true` and a short tool list. Its own file then carries every rule it needs; for a lane that
  is the comment rule, the commit rules, the shell traps and which convention docs to read for which change.
- **One page instead of whole files:** the prompt gives the path of `pack.py`'s page (about 8k tokens for the Lich King), which
  lists every doc section and function with its lines. The agent reads line ranges, never a whole raid doc or source file.
- **One job:** what a second agent needs goes into a file, not into a longer prompt.

**First trial** (2026-12-25, Lich King 25H, phase one, run through `raidobs-analyst` on Opus with the new instructions): 19
minutes, 9.9k tokens at the start (6% of its input), largest context 261k, 62k characters of source code read. Its plan saves
about 9 s of walking a ranged or healer bot in a phase of 182 s, replayed on 28 pulls; I reran the replay and got the same
numbers. It also found that the walk script counted a Shadow Trap's 10 yd blast where only 3 yd set it off, which hid that
71% of the ranged and 79% of the healer walking over the whole pull is not needed. Lesson: check the script's areas against
the facts sheet before trusting its shares.

`raid-lane` still starts the old way, because the running loop uses it; `raid-builder` and `raid-reviewer` replace it for a
boss's rounds. Expected: the start falls from 34k to about 10k tokens; how much the page saves is measured in the first lanes
that use it.

**Comparisons inside one window.** `a2aea4f09` made general: a setting names a change and its versions, the raid's instance
picks one, the trace header records it, and the runner fills both sides on the same roster pools. A number marked
`(lane may tune)` can be read the same way, so trying values needs a restart but no build. The losing version is deleted in
the next round, and no switch goes upstream.

**Short windows.** A restart takes whatever is merged, and a window ends after about 15-20 minutes. Untested: whether
restarts, logins and the pre-pull refresh eat the gain at 120 raids. Thresholds are judged at 60 raids at most, since more
makes bots play worse.

**One board** (`board.json`, one row per boss and difficulty: stage, newest build, scoreboard line, step under way, next
step) replaces the plan's Status prose. Decisions stay, the old windows go to a history file.

**Unchanged:** one code path with or without a real player, no cheats, the reviewer on every lane, the analyst on in polish
lanes, agents off Docker, back-outs in numbers, the user's rulings per boss.

## Build order

1. `score.py` with tests, in the report: damage, race, stage. Built. Open: only `melee flank` has a measured cost
   (`check_costs` in `sindragosa.py`); each other boss reader needs its own.
   1b. `raidobs/walks.py` and `walks.py` (which walks were needed, healers too, on the scoreboard), `pack.py`. Built. Checked
   against the hand-made walk studies: on a Council pull it agrees with the hand verdict on 254 of 292 walks where the
   question was reach or no need. The danger areas come from the pulls themselves (`learn_grounds.py`), since a list by hand
   for each boss would have left every other boss without one ("What's the good from position script if it only works for one
   boss?", the user, 2026-12-25).
2. The version switch, and the runner's count of pulls per version.
3. `raid-strategist`, the lane instructions rewritten around the table above (as the agents' own files, so no brief to read),
   the lane script taking the step as an argument. Built, part two above. Tested with stand-in agents only: no round has run
   through it.
4. The board (built, see Status); the rename in `raid-test-runs.md` and the brief.
5. Trial on two bosses: the Lich King 25H (Progress, strategist first) and Deathwhisper 25H (Speed, after her video study,
   already under way). Judge after four rounds each: health left or kills, and seconds, per lane, against the rounds before.

## Decided (the user, 2026-12-25)

- **Threshold:** 8 of 10 for each roster design stays the first bar. A boss counts as stable at 16 of 20 in every design, on one
  build; the second 10 pulls run once every design is at 8, or one is at 7. "I want strategies to be stable and clear the
  fight 8/10 times for each roster type." The kill-only exceptions stay.
- **Kill time is judged per design:** the slowest design decides whether a boss is fast enough.
- **The dashboard opens with the weakest design and its main problem,** then each design's kills, kill time, time left before
  the Berserk and where its damage is lost.
- **The strategist never makes tactics up without research.**
- **A researched tactic may be built and tested against the old one before asking;** the user decides whether it stays.
  Rulings already made stay off limits.
- **Speed target:** the kill time of a real raid in similar gear times 1.3 for our boss health; without a comparable kill,
  speed work stops after two tests in a row that save under 3% each.
- **Decision 131 ("every mechanic in every pull") is replaced:** every failing check gets its cost measured (deaths, damage,
  seconds), the costliest is fixed first, and only one measured to cost nothing waits. No check is called harmless
  unmeasured. The case behind it: `melee flank` on Sindragosa was first offered to the user as harmless, and it is not.
  She can parry (no flag in `creature_template`), and in her last phase a melee bot standing in front of her deals under
  half of what it deals from behind. Not measured: how much her parries speed up her swings at the tank.
- **The scoreboard is built first.**
- **Walking is judged by the loop** ("when the bot is walking, he doesn't cast, he doesn't heal"): a walk script with healers
  included, and an agent of its own for positions, tried first on the Lich King 25H.
- **Every walk needs a reason.** A new strategy stands still and casts by default.
- **Specialized agents get their own context,** cleaned of what they do not need.
