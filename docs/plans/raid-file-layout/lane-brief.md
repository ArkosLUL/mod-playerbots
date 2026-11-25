Refactor one boss folder `src/Ai/Raid/<Raid>/<Folder>/` into the boss folder shape, in the worktree and on the
branch your prompt names. Read `docs/raids/README.md` § "Boss folder shape" first: it is the contract (files, write-path
classes, tick rules, read accessor, face re-exports, pblint checks). The finished reference is ICC Marrowgar,
`src/Ai/Raid/ICC/Marrowgar/`: commit `80e94bc79` is its split, `fa2c1d1a7` its write move; read both with `git show`.

Two commits, in this order:

- **Split, no behaviour change.** Carve the folder's brain (`UldEncounter_<Stem>`, `ToCHelpers_<Stem>`,
  `ICCHelpers_<Stem>`) and the decision logic in its action and trigger files into `<Stem>State.{h,cpp}`,
  `<Stem>Tick.cpp`, one `<Stem><Job>.{h,cpp}` per job, `<Stem>Common.{h,cpp}` if several jobs share helpers, and the
  face `<Folder>.h`; delete the brain. Marrowgar's commits predate these names (`ICCMarrowgarState.h` is now
  `MarrowgarState.h`). Move bodies verbatim: generate the files by copying line
  ranges out of `git show <base>:<file>`, as `docs/plans/raid-file-layout/split-example-marrowgar.py` does. Lazy writes
  stay where they are in this commit. Everything with external linkage goes in one namespace per folder, `Icc<Folder>`,
  `Uld<Folder>` or `ToC<Folder>` (pick another containing the folder name if that one is already a type), except names
  that carry the folder's or a stem's name themselves, such as the definition accessor. Code outside the folder stays
  unchanged: the face re-exports what it calls with `using` declarations. Row classes stay in the `.h` files. Proof:
  `python -I docs/plans/raid-file-layout/movecheck.py <base> src/Ai/Raid/<Raid>/<Folder>` must list only declarations,
  new function signatures and returns, and lines you can justify one by one in your report.
- **Writes.** Switch every reader to a const accessor that `Find`s, never `For`s (the compile errors are your write
  inventory), classify each write per the README's table, and move it: elections into the tick behind exactly their
  consumers' guards and memo, claims into named setters in `State.cpp`, the store into `<Stem>StateWrite.h`. A ToC
  definition gains `e.Tick(&…)`; its gate's first read then moves earlier in the pass, so read the "A memo call is a
  side effect" bullet of `docs/engine/raid-mechanics-lessons.md` and check that order. Update the boss doc under
  `docs/raids/<raid>/` wherever it says a moved write happens in a query.

Check each commit with `PB_REPO=<worktree> ~/.claude/scripts/pb-check` over every file in the folder plus every file
outside it that includes one of its headers; without `PB_REPO` it checks the main checkout and passes on the wrong tree.
`docs/plans/raid-test-runs/merge-lane.sh` later refuses comment lines you add (moved ones pass) and pblint errors.
Lanes share the scratchpad, so every scratch file name carries your folder name.

Edit only the folder and its boss doc(s). Never edit `docs/raids/README.md`, `tools/`, `docs/plans/`, other folders or
shared raid files; when the work needs such a change or the contract is silent or wrong, stop at that point and report it.
Never start, stop, build or exec into a Docker container other than pb-check's own, never call SOAP, never run live pulls,
never merge, push, amend, rebase, branch or force.

Report: status `done` or `blocked`; both commit hashes; the files created with line counts; every write path as
`old location → class → new location`; any behaviour difference step 2 introduces, however small; each reader outside the
folder and what it does on stale or missing state; contract gaps and questions.
