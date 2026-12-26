# Boss lanes: Naxxramas to the settled play

One brief for all five `b-*` lanes; your prompt names yours, [Lanes](#lanes) says what is special about it. The lane rebuilds each of its bosses
to the settled play in the short form of the Obsidian Sanctum, and deletes the old code of that boss.
[naxx-rebuild.PLAN.md](naxx-rebuild.PLAN.md) binds you: decisions, facts, naming contract, lane rules.

## Read first

- For each boss `tactics/<slug>.md` (what to build), its section in [first-pulls.md](first-pulls.md) (what today's play really
  does; it wins over the other files), `audit/<slug>.md` (old code against the script), `facts/<slug>.md` (numbers).
- "Bugs the split left alone" in the plan: the rows of your bosses.
- `docs/raids/README.md`, sections "Encounter definitions" to "Encounter rules", "Defensive windows and threat brakes" and
  "Per-instance state"; `docs/engine/pitfalls.md`; `docs/engine/raid-mechanics-lessons.md`; `.claude/rules/raid.md`.
- `src/Ai/Raid/RaidRows.{h,cpp}`, `RaidFight.{h,cpp}`, `RaidGeometry.h`, and the worked example `src/Ai/Raid/OS/Sartharion/`: its
  definition, `State/`, `Jobs/SartharionTanks.cpp`, `Jobs/SartharionTargets.cpp`. Other shared parts: `RaidDefensive.h`,
  `RaidTankDefensive.h`, `RaidOpener.h`, `RaidSplash.h`, `RaidBurstWindow.h`, `RaidRedirectThreat.h`.
- The old code of your boss, and the spell scripts in `modules/mod-individual-progression/src/naxx40Scripts/` that replace the
  core's.

## What to build

1. **Every row of the tactic table** marked as a change, plus the "Settled" section. Rows marked "keep" play as today, in the new
   form. A row you cannot build or that the server contradicts: build what works, say so in the report and in the boss doc.
2. **One decision per behaviour**: a job function returns a stand, a target, a button or nothing and drives both halves of its row. One
   view of the fight per bot and world tick, one creature list per instance, the tick as the only writer of shared state,
   dropped on a wipe. No helper copies in triggers, actions and multipliers, no static maps, no `Unit*` kept over ticks.
3. **One owner per question.** One resolver picks the target for the whole fight (`OwnTargeting`), ending in the boss. One row
   walks a bot at a time (`OwnMovement` with the narrowest `keep`). Standing still is the default.
4. **Both versions of the raid.** 10 and 25 players on one path. The 40-player raid has its own creature entries (351000 and up) and keeps
   the play it has today: a lookup by entry lists both, a spell test all ids.
5. **A player's skull** wins over the resolver, and a player who does a job takes it from the bots. No other branch asks for one.
6. **Raid damage counts.** Every hold, spread or walk has to earn more than it costs. A target pick keeps its current target by the
   margin in `.claude/rules/raid.md`.
7. **Probes** for every new decision: who has which duty, the clock, why a hold is on. Extend the boss's reader so that its
   summary answers "did the new play happen, and on time" for each settled row, with a test on a synthetic pull.
8. **The boss doc** `docs/raids/naxxramas/<slug>.md`: mechanics as the server has them, decisions with their reason, what was tried and reverted
   (taken over from `docs/raids/naxxramas.md`, whose section on the boss you delete, with its table rows), and "What a trace
   answers". Load the `compact-docs-writer` skill before; its approval step is already given.

## Boundaries

- Only your bosses' folders, `NaxxDefinitions.h`, contexts and the raid-wide multipliers where a deleted name forces it, your readers and
  their tests, `NAXX_PREFIXES`, your docs. **No shared or class code**: what one boss needs lives in its folder, for
  example as a rule or multiplier that blocks a class action. What you miss in shared code goes into the report.
- Raid-wide burst holds: a new hold is a rule in your own definition, never a new case in `NaxxBurstWindowMultiplier`.
- No talent or gear changes. No new code comments but a one-line hazard warning. Old trace rows keep their names where the
  behaviour stays.
- Coordinates come from the "Places" tables or a fresh navprobe run, never from a drawing. Give each its own z.
- Traces: single pulls of `env/dist/logs/botobs/533_*.ndjson` through `tools/botobs/` are fine, no bulk reads.

## Checks and close

- `python tools/pblint/contract.py src/Ai/Raid/Naxx/<Boss>`: read the list of differences and make sure that each one is intended.
- `pb-check` as in the plan's lane rules, over every changed and deleted path, once per batch of edits. Python tests of the readers run
  in it.
- Read your own diff once, whole, before the last commit: dead code, a name that resolves to nothing, state a wipe leaves behind.
- One commit per boss on `nx/<lane>`, staged by explicit path, `git commit -F <file>`, the file outside the repo with the lane's
  name in its own; message by the `use-conversational-language` skill, subject at most 72 characters, at most three body lines, no AI
  trailer.

## Report

Per boss: what plays differently now, row by row of the tactic table (built, partly, not and why); code lines before and after; numbers you
chose; what a real player changes; what you miss in shared code. Then the pb-check result and, per boss, **what the
test pulls must show**: the probe or reader line, the value that means it works, the value that means it doesn't.

## Lanes

### b-spider: Anub'Rekhan, Grand Widow Faerlina, Maexxna

- **Anub'Rekhan.** The first pulls saw one swarm in six, so the swarm play is new ground: the pulls at item level 200 last longer and
  will have one or two. Check how a bot hunter keeps an aspect: the class's own aspect nodes will switch Aspect of the Pack back at
  once unless your rule blocks them, and it dazes whoever is hit while it is on, so it covers the tank's lead only.
- **Faerlina.** The core's Embrace bug on 25 is fixed in the build that carries your lane: write for a script that knows both sizes'
  auras, and correct the audit's statements about it in the boss doc. Bots controlling a creature exist at
  Razuvious (`Razuvious/`); read how they cast the creature's spell and how the priest is kept still. On 10
  the four worshippers die to splash within 15 s today, so the splash hold decides whether row 6 can work at all.
- **Maexxna.** Three findings: cocoons hang about 18 yd above the victim's place and not at the wall, the ranged flip between cocoon and
  boss, bots fall below the floor (cause open; look for it first, in the traces of the slow pulls). The cocoon's place
  came from a fault in the shared knockback code: since the fix (`f7be4cbe4`, `nx/knockback`) a bot's cocoon hangs in the air about
  20 yd up, most of the way to the wall, a real player's at the wall at the same height. Until `nx/knockback` is in the build, three
  bots in four are not thrown and their cocoon stands at their own place. The cocoon crew must work with all three. No stop below 30%.
