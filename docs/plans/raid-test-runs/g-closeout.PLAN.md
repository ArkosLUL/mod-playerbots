# Lanes S, U1, U2, T: close out the raid test polish loop

The unattended polish loop for Ulduar, Trial of the Crusader (ToC) and Obsidian Sanctum (OS) on
mod-dungeon-clear (DC) test windows is finished: the user called every boss done, Yogg-Saron last on
2026-12-06. Its plan directory `docs/plans/raid-test-runs/` must fold into permanent docs; the
orchestrator deletes it after your lanes merge. The Icecrown Citadel (ICC) polish loop comes later
and reuses this loop's tools, lane brief and method.

You are one lane. Work only in your worktree on your branch (table below), branched from `Custom`
after this file was committed; read every source from your worktree's copy. Before editing, read
`docs/README.md` (what a permanent doc keeps and leaves out, where each kind of fact lives) and
`CLAUDE.md`, then each doc you will edit.

| Lane | Worktree (under `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/`) | Branch | Owns |
|---|---|---|---|
| S | `rt-closeout-s` | `rt/closeout-s` | everything outside `docs/raids/` (below) |
| U1 | `rt-closeout-u1` | `rt/closeout-u1` | `docs/raids/ulduar/`: `yogg-saron`, `thorim`, `algalon`, `xt002`, `razorscale`, `kologarn`, `auriaya` |
| U2 | `rt-closeout-u2` | `rt/closeout-u2` | `docs/raids/ulduar/`: `mimiron`, `hodir`, `freya`, `vezax`, `flame-leviathan`, `ignis`, `iron-assembly`, `README` |
| T | `rt-closeout-t` | `rt/closeout-t` | `docs/raids/README.md`, `docs/raids/trial-of-the-crusader/`, `docs/raids/obsidian-sanctum/`, `docs/plans/os-rebuild/` |

Edit only files your lane owns. A fact that belongs in a file you don't own goes into your report
instead.

## Boss lanes (U1, U2, T)

Per boss, fold what the loop established into its doc. Polish logs are
`docs/plans/raid-test-runs/polish/<slug>.md`; their names differ from the docs for `xt-002`
(`xt002.md`), `ignis-the-furnace-master` (`ignis.md`), `anub-arak` (`anubarak.md`), `val-kyr-twins`
(`twin-valkyr.md`); the OS drakes `tenebron`, `shadron`, `vesperon` share `obsidian-sanctum/drakes.md`;
Lord Jaraxxus has no log, so use his rows in the plan.

Sources, in order:

- the log's `## State` section; `## Round` sections and `polish/history/<slug>.md` only to verify a
  fact or recover a rule's rationale;
- the user's answers and done calls in `raid-test-runs.PLAN.md` (`## Resume here`, `## Bosses`,
  `## Status`), their full wording in `windows.md`;
- `manual-observations.PLAN.md` (follow-ups to the user's own manual raid) and every sub-plan or
  `*.FINDINGS.md` in the directory that names the boss (start paths, gossip and menu ids, drop
  points, comps).

The boss doc may already carry much of it: lanes updated docs round by round. Add what it lacks,
correct what the log's State contradicts (the State is newer), restate nothing. Fold:

- the fight as the bots now play it, and every decision as a rule with its rationale, including
  back-outs ("tried X, removed: Y");
- the user's done call as a decision: the done rule that boss was held to and any exception the user
  granted (kills counted instead of clean pulls, hard-mode kills, a cache required), and the final
  measured result with the build commit it was measured on, so it stays true as a baseline;
- traps and open gaps: watch items, unfixed failures, suspected core bugs (core edits are off
  limits, so record them as gaps). Known items: XT-002 walking home after the main tank dies (U1);
  Flame Leviathan's repeat loads (U2); the Thorim Giant's summon repeating, a possible core bug (U1).

Leave every `What it costs` section untouched: a performance pass edits those concurrently
(`yogg-saron.md`'s among them).

Lane T also folds `docs/plans/os-rebuild/os-rebuild.PLAN.md` into the OS docs (its own status says to
once the done rule holds, and it now does) and removes it with `git rm -r docs/plans/os-rebuild/`.

## Lane S

1. **`docs/systems/raid-test-runs.md`**, new, plus its entry in `docs/README.md`'s `systems/` row.
   It carries what a fresh session needs to run the next loop (ICC) and to judge a test result:
   - DC: the clone `modules/mod-dungeon-clear` on branch `local/wrath-raid-tests`, each local patch
     and why we need it, scenario rows, wipe reset and re-pull, config the runs depend on;
   - roster pools: per-raid pools, comps, gear and tier rules, what re-gears;
   - the runner `tools/raidtest/`: window, cycle, report, what counts as a valid pull, the done rule
     with its per-boss exceptions (`u-loop-speedup.PLAN.md` section E), load limits measured in the
     windows (`windows.md`);
   - the loop method: lead plus one fresh reviewer per round, back-out rules, rules the user set
     (one code path with or without a real player, gear set once, …), and the local orchestration
     scripts outside the repo, `build-toc-wt/raid-polish-lane.js` (lane workflow) and
     `build-toc-wt/raid-review-runner.mjs` (reviews on the user's platform credits, started only by
     the user);
   - traps.

   Sources: `raid-test-runs.PLAN.md` (every section), `u-loop-speedup.PLAN.md`, the lettered
   sub-plans, `c-research.FINDINGS.md`, `l-wave5-research.FINDINGS.md`, `reach-audit.FINDINGS.md`,
   `manual-observations.PLAN.md`, `windows.md`. Boss-specific facts are the boss lanes'; fold only
   the rest. Cross-cutting open items (soulstone action failures, Roar of Sacrifice autocast, and any
   other non-boss item you find) go into the matching `systems/`, `engine/` or `classes/` doc.
2. **Scripts:** `git mv` the ones still in use into `tools/raidtest/`: `window.sh`, `build.sh`,
   `merge-lane.sh`, `watch-reports.sh`, `freezestacks.sh`, `freezewatch.py`, `freeze_survey.py`,
   `gear_audit.py`, `gear_group_audit.py`, `compose.stack-build.yml`. Read each first: one that is
   obsolete stays where it is (the folder's deletion removes it) and your report says why; so does
   `window14-jobs.json`. Fix every path inside the moved files and every reference in the repo
   (`grep -rn raid-test-runs` outside the plan directory). Behaviour must not change.
3. **ICC:** `git mv` `g-polish.PLAN.md` to `docs/plans/icc-test-runs/g-polish.PLAN.md` and the ICC
   logs (`blood-prince-council`, `blood-queen-lana-thel`, `festergut`, `lady-deathwhisper`,
   `lord-marrowgar`, `professor-putricide`, `rotface`, `the-lich-king`, `valithria-dreamwalker`) to
   `docs/plans/icc-test-runs/polish/`. Move the ICC rows of `raid-test-runs.PLAN.md` `## Bosses`, and
   any in-flight ICC state from that plan, into `icc-test-runs.PLAN.md`. Repoint every path in the
   moved files and in `icc-test-runs.PLAN.md` (it cites `raid-test-runs.PLAN.md` at lines 3, 173 and
   177): the loop's mechanics now live in the systems doc, the user's ICC answers get recorded in
   `icc-test-runs.PLAN.md`, the ICC logs live under `docs/plans/icc-test-runs/polish/`.

## Every lane

- Edit docs through the `compact-docs-writer` skill (invoke it with the Skill tool). Its approval is
  granted in advance: apply after its self-review and put the measured word delta in your report.
- Delete no plan file, except lane T's `os-rebuild` and lane S's moves.
- Check with `PB_REPO=<your worktree> ~/.claude/scripts/pb-check <every changed path>` (without
  `PB_REPO` it checks the main checkout); lane S also runs the tests under `tools/raidtest/tests`.
- Commit on your branch only, staging only your paths. Messages follow `git log` style
  (`docs(Raid/Ulduar): …`), are worded through the `use-conversational-language` skill, carry no AI
  attribution or co-author trailer, and go through a file:
  `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-closeout-<lane>-<n>.txt`
  with `git commit -F`. No amend, push, merge, rebase, or other branches.
- Python only from a script file run with `python -I <file>` (a hook blocks heredoc, stdin and `-c`);
  put scripts in the scratchpad above.
- Never read or print credentials (`tools/raidtest/.env`, passwords in `configurationOverrides/`).
- No Docker, SOAP or server access beyond what `pb-check` starts. Leave the main checkout
  (`modules/mod-playerbots`), other worktrees and `docs/plans/raid-file-layout/` alone.

Report back: commits (hash and subject); for lane S the old-to-new path of every moved file and each
script left behind with the reason; every fact you could not place in a file you own, with its
source and the doc it belongs in; anything you were unsure of; lessons that would help a future loop.
