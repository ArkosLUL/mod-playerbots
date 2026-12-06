# x5-toc

Branch `trial-of-the-crusader` (#3064), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-tocpr-wt/trial-of-the-crusader`. Starts after
`review-base`. The overview's Decisions, "Every lane", "Export adaptations" and the export base
bind you.

1. Merge `raid-shared-helpers` (it carries upstream and the framework) into the branch.
2. Re-export `src/Ai/Raid/ToC` per "Export adaptations". Big lane: you may split it into at most 2
   implementers by encounter folders with disjoint files; the raid-wide files, wiring and SQL stay
   with the finisher.
3. ToC's own adaptations, from the ToC plan (Decisions, the Wave 3 list, "PR text notes"), wherever
   Custom's code still has the shape they apply to: the four root files stay `ToCRaid*`
   (case-insensitive clash with the dungeon's `TOC*`); the self-res guard helpers
   (`FactionChampionsCorpseCrowded`, `CorpseInSlimePool`) stay out; `ResolveAlive` keeps
   `boost::container::small_vector`. Multipliers stay `LiveMultiplier` and gates stay Custom's
   struct now that #2876 has both (the old sync 5 rename no longer applies).
4. Chat texts: the branch carries ToC's lines in
   `data/sql/playerbots/updates/2026_11_18_00_ai_playerbot_toc_texts.sql` with upstream ids, Custom
   in `2026_11_18_99_...` with fork-only ids from 30001. A line Custom added since goes into the
   branch file with the next free upstream id, translated like its neighbours.
5. Commits per "Export adaptations" 7, one per encounter folder, `refactor(Raid/ToC): ...` or
   `feat(Raid/ToC): ...`.

prTextNotes also: the behaviour changes since the last push from
`git log 83683770f..727851556 -- src/Ai/Raid/ToC`, at most three lines per encounter.

## Task list

## Decisions for review

## Blocked
