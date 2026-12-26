# Text for agents

A rule helps only if it reaches the agent and changes what it does. Most prose fails one of the two: raid lanes rarely
open the shared docs, and an agent that reads the code avoids most traps without them. So a rule goes to the first of
these homes that can hold it.

## 1. A check

| Tool | Finds | Runs in |
|---|---|---|
| `tools/pblint` | names, ids, spells and core calls that compile and never work; new code against AzerothCore's include order and private member names | `pb-check` (upstream branches: only those two), `merge-lane.sh` |
| `tools/doclint` | dead links, gone names, options and numbers in the docs; `--message`: commit messages | `pb-check` |
| `tools/botobs/suspects.py` | bots under the floor, two movers against each other, flickering notes | the window report ([raid test runs](raid-test-runs.md)) |
| `static_assert`, `tools/nativetest` | geometry and decisions that need no server | the compiler, `pb-check` |

- **A new check needs a proof**: it fails on the parent of a commit that fixed the mistake, or finds a real one in
  today's code. Without one, drop the check and keep the text.
- It fails only on findings `--base` doesn't have, so old code never blocks a change.
- Its message says why and what to write instead. Then delete the text it replaces.
- What pblint and doclint stop is added to `~/.claude/pb-check-log.tsv` (time, check, file). Remove a check that logs
  only false alarms.

About two thirds of 160 past fixes had a cause no check can see: a tactic, a wrong idea of a mechanic, two rules that
are each right and fight each other. Traces and test pulls find those.

## 2. A tested warning in `.claude/rules`

`.claude/rules/<area>.md` loads by itself once an agent reads or edits a file that its `paths:` header names (Read,
Edit, Write and `cat`, not Grep). doclint keeps each file under 8,000 characters. Leave these files out of upstream PR
branches.

A warning goes in only after `tools/doceval` showed that it changes what agents write:

| Mistakes without it | With it | Verdict |
|---|---|---|
| 4 or more of 6 runs | 0 of 6 | it goes in |
| 0 of 12 | not run | not needed; the user decides on deleting it |
| many | many | reword it, or build a check |
| anything else | | 12 runs each; still unclear: no change |

`tools/doceval/run.py` gives a headless agent a slice of the tree and a task, with or without the text, and a second
model judges the change without knowing which it was. For a task:

- Tempt the mistake and never mention it, in the prompt or in a name.
- Write the check so that code avoiding the mistake another way passes, and verify it against the core first. Read the
  change behind every first MISTAKE: a wrong key looks the same, and so does a wrong claim in the doc (runs without
  `pitfalls.md` were right about `MoveInside`). `rejudge` repairs the key without new runs.
- Include the core files an agent would open: with them in reach, agents found the cone rule themselves.
- A run that writes code costs $2.5-4, one that only answers proposals $0.5-1.

## 3. A doc

Holds what neither the code nor a check says: reasons, rejected ideas with their numbers, user calls, measured facts,
known gaps. How a duty works is in its code, what a trace reader's section prints in its `--help`.

## What the tests said

Opus 5.6, picked to tempt mistakes; 0 of 12 still allows a true rate of up to 22%.

| Text | Mistakes without it | With it | |
|---|---|---|---|
| a pick keeps the bot's target | 9 of 9 | 0 of 6 | in `raid.md` |
| a cone hits round its caster's centre | 4 of 6 | 0 of 6 | in `raid.md` |
| state shared between bots in a burst window, 5 rules | 0 of 12 | | not needed |
| dodges, shields, interrupt and dispel duty, the other rules on adds and cones, 25 rules | 0 of 3 to 0 of 6 | | not settled |

- **22 boss docs cut from 2.5 to 1.0 MB lost nothing the test can see**: agents judging 30 to 39 proposals a run went
  wrong in 0 of 1,364 decisions with either version, in 18 of 480 without any doc, so only a large loss would show.
- **`pitfalls.md`, `raid-mechanics-lessons.md` and `observability.md` cut from 241 to 111 KB**, tested the same way: 0
  of 348 with either version, 4 of 232 without any doc.
- **All shared docs before and after the cuts**, eight coding tasks, three runs each: the target rule was broken in 3 of
  3 runs before and 0 of 3 after. A crash whose text gave way to a pblint check was written once after and never before,
  and pblint stops it. Nothing else differed. Test agents opened the shared docs in nearly every run, which raid lanes
  don't, so this says nothing about how often a doc is read.
