# Replace agent-facing text with checks, and prove what text is still needed

On approval, save this first as `docs/plans/text-to-checks/text-to-checks.PLAN.md`.

## Context

Agents working on mod-playerbots are steered by about 3.6 MB of prose: 0.6 MB of shared docs and 3 MB of boss docs. Almost nothing checks it, and agents rarely open the shared part. The goal is **fewer agent mistakes**; fewer tokens comes second. Rules that a machine can check become checks, the text they replace goes, and test runs show which of the remaining text changes what an agent does.

**Measured while planning**

| Fact | Consequence |
|---|---|
| Of what 48 recent lane runs kept re-reading: source 48%, boss docs 12%, plans 10%, shared docs 1% | cutting shared docs saves almost no tokens; checks matter more |
| Last 14 days: 342 lane runs edited `src/Ai`, 249 loaded the recipe skill, 38 opened `pitfalls.md`, 20 `raid-mechanics-lessons.md` | a warning in those files mostly never arrives |
| `CLAUDE.md` no longer imports `AGENTS.md`; the planning session loaded neither `AGENTS.md` | its rules need checks, not wording |
| 1,172 fix commits touch `src` since August. Rough word counts: cone or facing 95, stale state 56, floor or navmesh 38 | the lint ideas taken from the docs miss the most common causes |
| 237 code names in the docs match nothing in module, core or sibling modules; some are shortened names, others are gone (`IccRotfaceAvoidVileGasAction`) | doc check plus triage |
| `cpp-guidelines.md` calls itself a verbatim copy of the core's and differs from it; 1 of 1,028 doc links is broken | cheap doc checks |
| The window report runs neither `postmortem.py --coverage` nor `--stalls` | agents must remember to |

## Decisions (user, 2026-12-25)

- **Scope:** shared docs (`docs/engine`, `docs/systems`, `docs/classes`, `docs/raids/README.md`, `docs/README.md`, `CLAUDE.md`, the `raid-boss-strategy-recipe` skill) and boss docs. Not `docs/plans`.
- **Checks:** keep a check only if it catches a past mistake or one in today's code. The same bar holds for `static_assert`s and safer return types.
- **Trace checks** join the window report and may run while raids fight, at most two processes at once.
- **Bugs found in today's code** are listed per boss with a suggested fix, never fixed here.
- **Cuts:** delete text once a proven check replaces it. If only test runs call it unneeded, the user decides from one list.
- **Useful warnings no check can hold** go into short `.claude/rules` files that load by source path.
- **Boss docs:** Anub'arak as a trial, then ICC by how often each doc is opened, then the Ulduar, ToC and EoE docs over 50 KB, most-read first, until the $250 limit. Shorter docs stay as they are.
- **Proof:** a final comparison plus a local log of what each check stops. At most $250 of headless runs.
- **Upstream files** (`AGENTS.md`, `.agents/`, `apps/codestyle/`, `.github/`) keep their text.

## Ground rules

- Small commits on `Custom`, staging only own files. No branch, push, amend or AI attribution. `pb-check` green before each commit.
- No change to bot behaviour. No Docker or server action beyond what `pb-check` does.
- Every new check fails only on findings absent at `--base`, so it never blocks a lane for old code.
- Invoke `compact-docs-writer` before doc edits, `compact-skill-creator` before the skill, `use-conversational-language` for commit messages.
- `~/.claude` is not under git: copy `pb-check` and the skill to the scratchpad before editing them.
- A boss is free only if no `rt-polish-*` worktree holding its round is ahead of `Custom` or dirty, and `icc-test-runs.PLAN.md` § Status shows no lane for it. Check right before each boss.

## Step 1: Evidence

- `causes.tsv` (plan folder): read about 150 of the fork's own fix commits, spread over raids, classes and shared code. Per commit: root cause, files, and what could have caught it (lint, compile time, native test, trace check, text, nothing).
- `ledger.tsv`: one row per rule in the shared docs (about 1,300 list items, table rows and paragraphs), with class `enforced`, `checkable`, `derivable`, `knowledge` or `stale`, its check and the proof.
- `tools/doceval/usage.py`: per doc section, how often the last 14 days of transcripts opened it (Read and shell) and how many calls it stayed in context. Stream in parallel, filter lines before parsing, finish in about a minute.

## Step 2: Source checks

Build order comes from `causes.tsv`, most common cause first. Each check needs a failing and a passing fixture, and a proof: it fails on the parent of a real fix commit, or finds a real problem today. No proof: drop the check, keep the text.

Candidates in `tools/pblint/`, as sibling modules (`pblint.py` is already 1,330 lines; it runs under `python -I`, so add its folder to `sys.path`). Reuse `Source`, `Finding`, `registry`, `call_arguments`, `spell_difficulty_table`. Tests as `tools/botobs/tests/test_pblint_*.py`.

| Candidate | Rule it would replace | Raw matches today |
|---|---|---|
| `unresolved-value` | value names fail silently | 2,016 reads |
| `spell-name` | a name not in the 3.3.5 DBC never casts | 283 calls |
| `instant-cast-read`, `aura-without-effect`, `difficulty-entry` | reads that can never be true | 1,147 calls |
| `gate-enum-sync` | boss ids copied from the core's headers | `ulduar.h` and its peers |
| `autorepeat-cast-gate` | `IsNonMeleeSpellCast(false)` counts Auto Shot | 89 |
| `raw-unit-member` | no `Unit*` kept across ticks | 99 |
| `path-type-equality`, `same-map-teleport`, `set-speed` | silent movement traps | 8, 1, 2 |
| `sync-db-query`, `config-read`, `strategy-name-branch` | `AGENTS.md` constraints | 12, 4, 75 |
| `conf-*`, `bot-text`, `sql-*` | options in `conf.dist` with the same default; text keys have SQL; file names, locales, no edits to `base/` | 455 reads, 269 calls, 12 of 65 names off |
| cone, stale-state and floor checks | shaped by what `causes.tsv` shows | not designed yet |

- Compile time, fork-owned code only: geometry stated in prose becomes a `static_assert` beside its constants, as `HodirCommon.h` does. A `std::optional` variant of `FindNearestPositionClearOfHazards` only if a past fix shows the (0, 0) trap.
- `tools/doclint/doclint.py`, with tests: links and anchors, code names, constants against code (unit-aware), config keys and defaults, skill stub, routes, verbatim copies, size limits. Upstream files only warn.
- `pb-check` runs `doclint` on changed `.md` files and the SQL and conf checks on theirs; `--message <file>` checks commit subjects (17 of the last 300 are off format). Whole-tree lint stays under 15 s (8 s today).
- A finding's message says why it matters, so the text can go.

## Step 3: Trace checks in the window report

`tools/raidtest/report.py` gains one short section per boss: triggers that never fired, bots standing still despite accepted moves, bots with a target that cast nothing, bots below the floor. Reuse `raidobs/coverage.py` and `raidobs/stuck.py`; the floor check is new, proven on Sindragosa pulls from before `485befdb2`, where falls caused 329 deaths. At most two processes at once, also while raids fight (about 0.5 CPU seconds and 130 MB a pull). Test on stored traces; list what the newest windows show.

## Step 4: Cut the replaced text

Delete `enforced`, proven `checkable`, `derivable` and `stale` rows; the ledger names check and proof for each. Order: `pitfalls.md`, `raids/README.md`, `raid-mechanics-lessons.md`, `action-selection.md`, `systems/`, `classes/`, `CLAUDE.md`, the skill.

## Step 5: Test the text that is left

`tools/doceval/run.py` starts headless `claude -p` runs in a fresh folder with a slice of `src` and no docs. Copy the isolation and void-run proof from `agent-toolkit/test/cheap-model-test/run.py` (`build_command`, `child_env`, `check_startup`). Opus 5.6 at `xhigh`, file tools only, 4 at a time. Pause near the account's usage limit; stop at the budget.

- **Task:** one per group of related rules. It tempts the mistake and never mentions the rule. A `grade.py` judges the result; a blinded Sonnet judge only where a script cannot, after it agrees with 20 hand-graded answers.
- **Arms:** with the text as a loaded project rule, and without it.
- **Pilot ($15):** real cost per run, plus three controls. A made-up rule must show a clear effect; the same arm twice must show none; unrelated text of equal length must show none. Otherwise fix the method first.
- **Budget:** pilot $15, shared docs $125, boss docs $60, final comparison $25, reserve $25. Groups go by cost of the mistake first, tokens second. Untested groups are reported and stay.

| Mistakes without the text | Mistakes with it | Verdict |
|---|---|---|
| 4 or more of 6 | 0 of 6 | earns its place (Fisher one-sided p ≤ 0.03) |
| 0 of 6, then 0 of 12 | not run | user's cut list; the true rate can still be up to 22% |
| many | many | text does not work: reword it or build a check, then test again |
| anything else | | extend both arms to 12; still unclear means it stays |

**Delivery:** text that earns its place goes into `.claude/rules/<area>.md` with a `paths:` header (for example `src/Ai/Raid/**`), at most about 2,000 tokens per area, enforced by `doclint`. First confirm with a logging hook that such a file loads when a matching file is opened. Longer explanations stay in `docs/engine`. Leave these files out of upstream PR branches.

## Step 6: Boss docs

Trial on `trial-of-the-crusader/anubarak.md` (254 KB):

1. "What a trace answers" (58 KB) moves into the reader's `--help`, with a test that every section flag has help text.
2. Timers and spell tables that `fightmodel.py static` prints go; the command stays.
3. "How the bots play it" (148 KB) shrinks to reasons and invariants. Invariants become a `static_assert` or a `tools/nativetest` case where they meet the bar.
4. Decisions, rejected ideas and known gaps stay.
5. Compare old and new doc on tasks that tempt an agent to rebuild a rejected idea or break an invariant. **More mistakes with the new doc: stop and ask the user.**

Then the ICC docs while free: Sindragosa, the Lich King, Putricide, Deathwhisper, Blood-Queen, Council, Valithria, then the rest. After ICC the twelve Ulduar, ToC and EoE docs over 50 KB, most-read first: Iron Assembly, Yogg-Saron, Thorim, Algalon, Northrend Beasts, EoE, Hodir, Freya, Faction Champions, Flame Leviathan, Mimiron, Vezax.

## Step 7: Proof and close

- Final comparison: 8 realistic tasks (add a boss node, a config option, a bot text; retune a stand), 3 runs each with old and new docs, `pblint` available in both. Report mistakes and cost, and that 24 runs per side only show a large difference.
- `pb-check` and `merge-lane.sh` append date, check and file to `~/.claude/pb-check-log.tsv` whenever a check stops a change. After 30 days, checks with only false alarms go on a list for the user.
- `docs/systems/agent-text.md`: how to add a rule (check first, else a tested warning), the verdict table, the results. `docs/README.md` and `CLAUDE.md` point to it.
- Give the user: checks with proofs, bugs per boss, the cut list, results per group, untested groups, and the upstream rules a check now covers.
- Delete the plan folder once its content is in the permanent docs.

## Verification

- `python -m unittest discover` over `tools/botobs/tests` and `tools/doclint/tests`; each check fails on its proof commit.
- `pblint` and `doclint` on the whole tree: no new errors against the starting commit.
- Before each doc commit, a script confirms every deleted ledger row names a check with a proof.
- `run.py selfcheck` against a stub CLI, then the pilot's three controls.
- The report section on stored traces: known falls are found, a clean kill shows none.
- `pb-check` on all changed paths per batch. Spend read from the CLI's own figures.
