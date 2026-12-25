# Research lanes: audit today's Naxxramas strategies and draft the tactic tables

Your prompt names your bosses. For each one you write two files the user and the boss lanes work from.
[naxx-rebuild.PLAN.md](naxx-rebuild.PLAN.md) binds you: facts, decisions, lane rules. You write no code and run no git write.

| Lane | Bosses |
|---|---|
| `r-spider-plague` | Anub'Rekhan, Faerlina, Maexxna, Noth, Heigan, Loatheb |
| `r-military-construct` | Razuvious, Gothik, Four Horsemen, Patchwerk, Grobbulus, Gluth |
| `r-thaddius-frostwyrm` | Thaddius, Sapphiron, Kel'Thuzad |

## Read, per boss

1. `facts/<slug>.md`, the generated fight sheet, then the core script itself wherever the sheet lists a raw line or a tactic
   depends on it. Instance script: the copy the plan names.
2. The guides: `text/<slug>.wt25.md` and `.wt10.md` in the guide cache, and the raid overviews `naxxramas.*.md`. Fetch more pages
   only through the guide tool, and add them to `tools/guides/sources/naxx.json`.
3. Today's code (definition, triggers, actions, multipliers, helper) and its section in `docs/raids/naxxramas.md`.
4. `docs/raids/README.md` for what the shared parts can do, `docs/engine/pitfalls.md` where your boss meets one, and
   `docs/plans/rs-rebuild/tactics/baltharus-the-warborn.md` for the form of a tactic table.

## Write, per boss

**`audit/<slug>.md`**, at most 100 lines: every behaviour the code has, one row each: what it does, whether it can work on this
server (`file:line` in the code against the script), keep, change or drop, and why. Then what the script does that no code
answers. Then what `naxxramas.md` claims that the script or the sheet contradicts. Look for: spell ids that differ
between 10N and 25N, a cast watched that is never cast, a lookup that finds nothing, a radius taken without the target's
size, a choice that flips from tick to tick, state no wipe resets, a branch that depends on a real player, a behaviour
that does its job only by keeping bots walking.

**`tactics/<slug>.md`**, at most 80 lines: the fight in three lines (health with the server's x1.3, berserk, phases), then the
table with these columns: mechanic; guides; what our server does; what our bots do today; proposed play. Rows: every position by role,
tank count and swaps, pull, kill and target order, interrupts, dispels, soaks, raid and tank cooldowns, Heroism, class
jobs, what a wipe leaves behind. Then:

- **Questions for the user:** only rows with a real choice, each with two to four options, what each one changes in the
  fight, your recommendation first and why. At most four a boss; most bosses need none or one.
- **Assumptions:** the rows every source agrees on, one line each, which the user may veto.
- **Places:** each new coordinate with who stands there. Check floor, path and sight with navprobe
  (`docs/engine/pitfalls.md`), and give the result. A spot from a model of the room is marked unchecked, never proposed as good.
- **Numbers a lane may tune.**

Standing still is the default: a walk in the proposed play names what it avoids or reaches. Do not propose what
`naxxramas.md` records as tried and reverted, unless you can show why the reason no longer holds. Compare what a mechanic
costs with what dodging it costs in casting time.

## Report

Per boss, at most eight lines: the worst defect in today's play, the questions, what stays uncertain until a pull, and any
video you would need, with the seconds. Then what you found wrong in the shared code or docs.
