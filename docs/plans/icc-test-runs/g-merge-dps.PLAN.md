# Research lane: what slowed ICC kills between two builds

Bot raid kills on Icecrown Citadel ran 1-2% longer on build `f094c7a60` than on `f1cd37a61`, enough to tip bosses with a berserk timer (Blood-Queen 25n, Festergut 25h). Between the two builds Custom took the upstream merge `111b14abc` (class strategies, `PartyMemberToHeal`, `MovementActions`, `Formations` and more: `git log f1cd37a61..f094c7a60 -- src`) and every ICC boss but Marrowgar got a polish round of its own. Find which classes lost damage and which change in that span caused it.

You work in the worktree and branch the workflow prompt names, branched from Custom. Your whole deliverable is a findings file, `docs/plans/icc-test-runs/merge-dps-findings.md`, committed on your branch: change no code, even for a clear bug (write the fix you recommend instead).

Traces are `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs/631_<instance>_<slug>_<epoch>.ndjson`: build `f1cd37a61`'s ICC window has epochs 1796829660 to 1796833920, build `f094c7a60`'s starts at 1797068000. Each is one pull of 25 bots from a pool (`iccn1`-`iccn30` normal, `icch1`-`icch30` heroic, the same characters in both windows: confirm from the header `roster`, whose entries carry guid `g`, name `n`, role `r` and class `c`). Damage rows are `"e": "dmg"` with source `s`, target `d`, spell `sp`, amount `a`; `docs/systems/observability.md` documents the record types.

1. Measure each damage dealer's damage per second on the boss (and its adds where the fight has them), per class and spec, per difficulty, pairing the same pools across the two builds. Lord Marrowgar is the clean comparison (no round of its own between the builds); use Festergut, Rotface and Blood-Queen 25n kills as a second check, minding the round each got (`git log f1cd37a61..f094c7a60 -- src/Ai/Raid/ICC/<Boss>`). Give the spread, not just a mean, and say whether a loss is beyond pull-to-pull noise.
2. For each class or spec that lost damage, find how: casts per spell, time spent moving, time with no cast, uptime of its own buffs and debuffs, target swaps.
3. Tie each loss to a commit in `f1cd37a61..f094c7a60` with `file:line` evidence on both sides (what the code did before, what it does now, and the trace rows showing the effect). An upstream change that meant to do this is not a bug: say what it trades.
4. Check what is not a class change too: healing that now keeps damage dealers busy, a movement or formation change that makes everyone walk more, a shared raid helper an ICC round touched.

The findings file: a table of damage per second per class and spec on both builds with the change, then each cause with its commit, evidence and the fix you recommend, then questions for the user, each standing on its own with what the choice is, why it matters and your recommended answer. Put scratch scripts in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/merge-dps/`, never in the repo. Commit only the findings file, the message in that scratchpad as `commit-msg-merge-dps-<n>.txt`, with `git commit -F`; skip the closing cycle's doc folding and plan deletion.

Boundaries: no Docker, SOAP or server; never run the runner's `cycle` or `window`; no merge, push, amend, rebase or branch.

Return status `done` or `blocked`, your commit hash, a summary of at most 1500 characters (the classes that lost damage and by how much, the causing commits, your recommendations), and as report the findings file's text.
