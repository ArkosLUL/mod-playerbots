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

- Only your bosses' folders, `NaxxDefinitions.h`, `NaxxStrategy.cpp`, the umbrella headers (`NaxxActions.h`, `NaxxTriggers.h`,
  `NaxxMultipliers.h`), contexts and the raid-wide multipliers where a deleted name forces it, your readers and
  their tests, `NAXX_PREFIXES`, your docs. A helper that several Naxx bosses need goes into `Naxx/Shared/`; look there first:
  `NaxxFight` (tanks, reach, keeping a target), `NaxxTanks`, `NaxxHold` and `NaxxSupport` (cures, Cleansing Totem, saves on a tank, raid
  cooldowns, Frost Nova) exist. **No code shared with other raids and no class code**: what one boss needs lives in its folder, for
  example as a rule or multiplier that blocks a class action. What you miss in shared code goes into the report. Other bosses' readers
  and tests stay as they are.
- Raid-wide burst holds: a new hold is a rule in your own definition, never a new case in `NaxxBurstWindowMultiplier`.
- No talent or gear changes. No new code comments but a one-line hazard warning; an old comment you would have to reword goes, the
  merge refuses the new wording. Old trace rows keep their names where the behaviour stays.
- Coordinates come from the "Places" tables or a fresh navprobe run, never from a drawing. Give each its own z.
- Traces: single pulls of `env/dist/logs/botobs/533_*.ndjson` through `tools/botobs/` are fine, no bulk reads.

## Lessons of the first lanes

- **Never ask for a bot's master.** The test runner parks him outside the instance, and the rule then never fires: that was why the raid
  never split up at Thaddius. Ask for the raid leader in the instance, else decide without one.
- **A veto stops actions, not a running attack.** Swings, auto shots, chat commands and direct calls go past it. Where nobody may hit, stop
  the attack as well, on every bot, also on a player's character that plays itself.
- **Read the 40-player script of each ability on its own.** It may look for another unit: Sapphiron's cover there is the frozen player, not
  the ice block.
- **Area damage goes where it is not wanted.** Where only some units may be hit, block area spells while the others stand near.
- **A controlled or mind-controlled bot still acts** unless a rule stops it.
- **Check your boss's `AddMultipliers` line in `NaxxStrategy.cpp`.** Without it the definition's rules never run and nothing reports it.
- **A stand needs its own floor height.** Row `rear flank` gives a point at the boss's height, and on a slope the bot drops through the
  floor: that was the cause of every fall at Maexxna. `set behind` is probably the same. Block both where the floor is not flat, and
  probe every place of a spread, not only its middle: the outer ones may stand on another level.
- **Let the first bot of each world tick write the shared state.** With `IsMechanicTrackerBot` as the only writer the state waits while
  that bot casts.
- **A tank button has to last through the hit** it is for. A shorter one that is running must not block the next, nor a save from outside.
- **A duty that needs mana or reach moves on** when its owner has neither.
- A class cure already outranks heals, so a cure row changes the order only if it blocks the class's own (`CLASS_POISON_CURES`).
- `RaidOpener` is not wired for Naxxramas, and wiring it is not your job.

## Checks and close

- `python tools/pblint/contract.py --base HEAD src/Ai/Raid/Naxx/<Boss>` before the commit: read the list of differences
  and make sure that each one is intended.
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

### b-frostwyrm: Sapphiron, Kel'Thuzad

- **Sapphiron first; Frost Breath decides him.** The causes are known: [window 231](first-pulls.md#window-231-item-level-200). So:
  - From the last block's landing until he has landed nobody is in the attack state: swings, auto shot and pets off, for tanks too, and
    nothing in the raid's or the class's rows may start the attack again.
  - The place to hide is worked out from the block (game object 181247), never from the frozen player. A bot counts as hidden when **its own**
    distance to the line from him through the block is 1 yd or less, centre to centre.
  - The order to hide ends every cast and channel.
  - No bot interrupts, stuns or silences him in the air, at either size. All blocks are needed.
  - The reader names, per flight: blocks landed, who was not on the line or still attacking when the breath landed, and who died.
- **On the ground** places are fixed (row 3), Chill wins over the place, and one row walks a bot. Heals and tank buttons matter only once
  nobody dies to the breath: do not tune them before.
- **Kel'Thuzad** wins today at both sizes; his folder is the largest of the wing (1,800 lines). At 10 phases 2 and 3 take
  5 minutes because three rows walk the melee in turn; at 25 four players died to the splash of mind-controlled friends, and the one druid never
  cast Cyclone. For the control duties read `src/Ai/Raid/ICC/Deathwhisper/`.

### b-construct: Patchwerk, Grobbulus, Gluth, Thaddius

- **Thaddius first: the raid loses phase 1.** At item level 213 he died in 2 of 6 pulls, both at 25, and 10N never left phase 1. Start with
  finding 2 of the first pulls (why the split before the pull never fires) and prove its cause in a trace before you write the new phase 1.
  Done means: each tank keeps his own add on its own platform, each half in range of its add, both adds down within 5 s.
- **Thaddius' own phase:** nobody may flee once he is awake. Name in the report every shared row that could move a bot there and what
  blocks it.
- **Patchwerk** has only a definition file: all of his play is new. Off-tanks stand at him before the first melee does. His third tank
  and fifth healer exist only if the raid brings them: with fewer, the play of row 15 runs from the start.
- **Gluth:** no zombie kiter on 10, but the reader reports how much he healed from zombies, as a share of his health. That number decides
  whether a kiter comes back.
- **Grobbulus** died in every pull without a death: the smallest change that gives the tactic table's rows wins.

### b-military: Instructor Razuvious, Gothik, Four Horsemen

- **Four Horsemen first.** Pulls on the full marks: [window 231](first-pulls.md#window-231-item-level-200). At 25 the last two bosses are the
  only problem (Holy Wrath, two chains among the melee at about 1:46 and 2:03). At 10 the rear is: a baiter dies to Holy Bolt or Shadow
  Bolt at about 1:30, nobody replaces him, and the punishing spells (57377 Condemnation, 57381 Unyielding Pain) kill the raid from there; in one
  wipe nobody stood at the rear bosses at 0:09. Rows 7 and 8 answer that, so they matter more at 10 than row 10.
- **The progression play is the user's own word** (decision 7). Never pull three of them into one corner.
- **The front stays Thane, then Baron.** The reader reports when each one dies, so that the 75 s limit in the plan can be judged.
- **Razuvious:** no damage before an Understudy holds him; auto shots, pets and swings count as damage.
- **Gothik:** the time is lost in phase 2. The gate opens at 2:00 by the server's state, never by the clock. A probe says which side
  each bot stands on and which side he is on. Check in the first trace whether he stays where he lands; the tactic rests on it.

### b-plague: Noth, Heigan, Loatheb

- All three died in every pull without a death. What the user tuned at Noth stays. The gain is shorter code and the rows of the tactic
  tables, so do not trade a working dance or balcony for a new one without a row that asks for it.
- **Loatheb first.** His spores reach nobody at 10 and hardly anybody at 25: the reader reports, per spore, who hit it, where it died and
  how many got the buff.
- **Noth's balcony** was never seen in a pull. Pulls at item level 200 may reach it: probe the clock, the guardians' kicks and who
  holds which add.
- **Heigan:** today's places are 9.7 yd under the floor (z 264.0). Take them from the tactic's table.
