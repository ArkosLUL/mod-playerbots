# Lane s-split: Naxxramas on boss folders, same play

Moves `src/Ai/Raid/Naxx/` out of its flat files so that five later lanes can each rewrite their bosses without touching a
shared file, and so that the first test pulls leave traces a reader understands. The bots must play exactly as before.
Those lanes rewrite the code, so spend nothing on making it shorter or nicer. [naxx-rebuild.PLAN.md](naxx-rebuild.PLAN.md)
binds you: naming contract, facts, lane rules.

## Build

1. **Folders** as in the naming contract, each with its definition, its classes and its boss helper; shape in
   `docs/raids/README.md` § Boss folder shape, as far as moving code gives it. Shared state may keep its present writers: the
   boss lanes give it to the tick. `Shared/` takes what several bosses use (spell ids used by more than one, role groups,
   `GenericBossHelper`), `RaidWide/` what spans bosses. The raid root keeps the strategy, the contexts, `NaxxDefinitions.h`
   and thin umbrella headers. Nothing remains in `Action/`, `Definition/` or `NaxxBossHelper.h`.
2. **Helpers** split into a `.h` and a `.cpp` per boss.
3. **The two raid-wide multipliers**, `NaxxThreatRedirectMultiplier` and `NaxxBurstWindowMultiplier`: each boss's part becomes
   a function in that boss's folder that the multiplier calls, in today's order, `loatheb.UpdateBossAI()` first (why:
   `docs/raids/naxxramas.md` § Burst windows). A boss lane then changes only its own function.
4. **Patchwerk** gets a definition with no rows, so his pull is named and gated like the others. Delete his commented-out
   nodes and the action code nothing registers, after a search proves nothing calls it.
5. **Traces.** `NOTE_PREFIXES` rows, the row prefixes in `encounter.py` with the test that every registered trigger has an
   owner, and probes for each boss's phase and for who holds the boss, under the contract's note prefixes. Probe where the
   value is already computed and add no search.
6. **Readers** `tools/botobs/bosses/<slug>.py` for the 15 bosses, each with a short `SUMMARY`: what killed the raid and when,
   and the phases. Bosses that need the same few sections share one module. Berserk times go into
   `tools/raidtest/targets.json` from the fight sheets in `facts/`. Test on synthetic pulls, as the other readers' tests do.

The play changes nowhere. A bug you see in moved code goes into your report, not into the code; only a
crash or a read of freed memory you fix, in a commit of its own.

## Checks

- `python tools/pblint/contract.py src/Ai/Raid/Naxx` from the worktree: no difference but Patchwerk's new definition and the new
  note keys. Give every hint a reason.
- `pb-check` as in the plan's lane rules, with every changed and deleted path.

## Close

Commit on `nx/s-split`, staged by explicit path, with `git commit -F <file>`, the file outside the repo with the lane's name in its
own; message by the `use-conversational-language` skill, subject at most 72 characters, at most three body lines, no AI
trailer. Update the code paths `docs/raids/naxxramas.md` names, nothing else in it.

Report: files before and after, the contract check's result, bugs found in moved code (file:line, what it does, what it
costs), what the boss lanes should know, the pb-check result.
