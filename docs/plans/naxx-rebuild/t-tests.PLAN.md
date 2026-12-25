# Lane t-tests: unattended pulls for the Naxxramas bosses

Lets the runner in `tools/raidtest/` pull all 15 Naxxramas bosses through mod-dungeon-clear (DC, `modules/mod-dungeon-clear`, its own
repo, whose `CLAUDE.md` binds you there). How rows, pools and windows work: `docs/systems/raid-test-runs.md`. Closest
example, both repos: the Ruby Sanctum rows (`git show 452e44e` in DC, `git show aa213e39a` here) and
`docs/plans/rs-rebuild/rs-tests.PLAN.md`. [naxx-rebuild.PLAN.md](naxx-rebuild.PLAN.md) binds you: facts, naming contract, lane rules.

## Build

1. **A parent row** `naxx` (map 533) and one scenario row a boss, `naxx-<boss>`, for 10N and 25N, in
   `src/TestRun/DcTestDungeonRegistry.cpp`. The test there that expects no `naxxramas` row stays true.
2. **Per row**, each with its evidence:
   - the drop point, which is also the revive point: outside the boss's pull range, inside his closed door where he has
     one, on the floor and with a direct path, checked with navprobe;
   - what has to be true before he can be pulled: doors, earlier bosses (`preDone`), trash that would join
     (`preDespawn`), an intro (Kel'Thuzad), Thaddius's Stalagg and Feugen, the Four Horsemen's four targets, Gothik's gate,
     Razuvious's Understudies and Obedience Crystals (10N and 25N differ), Sapphiron's arrival;
   - the start step: who gets pulled and by whom;
   - what a wipe leaves behind that the next pull would meet, and what the server clears by itself;
   - the comp per size: tanks, healers, classes a tactic cannot do without. 25N Razuvious needs two priests.
3. **The runner:** raid key `naxx` in `tools/raidtest/` (`dc.py`, `pools.py`, `DEFAULT_DIFF` 25n), using the pools the plan's decisions
   name, and its tests. Existing pools of another raid need a mapping, since pool names start with the raid's key.
4. **First window:** `docs/plans/naxx-rebuild/first-window.jobs.json`: every boss at 25N and at 10N on three rosters, one of each
   design, `cap` 2.

Read what the instance script does from the copy in `modules/mod-individual-progression/src/naxx40Scripts/`, for the reason under
"Facts" in the plan. The boss scripts are the core's.

## Where and how

DC work in `build-toc-wt/nx-dc-tests` on `nx/dc-tests`, branched from DC's `Custom`; work here in `build-toc-wt/nx-t-tests` on
`nx/t-tests`. DC cannot be compiled whole outside the server build: run its scenario row tests on their own, as the Ruby
Sanctum lane did, and list what only the build can show. Python tests and `pb-check` here.

Commits as in `s-split.PLAN.md` § Close, one set per repo.

Report: the table of rows with evidence, what could not be checked before a pull, and the steps the orchestrator runs
(build, pools, window).

## The rows

`M/` is `modules/mod-individual-progression/src/naxx40Scripts/`, `C/` the core's `src/server/scripts/Northrend/Naxxramas/`. Every
drop is on the mesh, the floor 2 yd round it is even, and a direct path (`PATHFIND_NORMAL`) leads to the boss, by navprobe.
Thaddius's path ends at the catwalks where the raid waits for Stalagg and Feugen. Distances are to the boss's spawn, or to his
patrol where he has one. Every start but Gluth's is aggro, which sets the boss on the main tank.

| Row | Drop | Distance | Pre-steps and start | Tanks/healers 25, 10, needs |
|---|---|---|---|---|
| `naxx-patchwerk` | 3336, -3231, 293.1 | 42 yd, patrol | trash of his wing gone: he calls it in (`M/instance_naxxramas.cpp:530`) | 3/5, 2/3 |
| `naxx-grobbulus` | 3310, -3285, 292.6 | 63 yd, patrol, no sight | Patchwerk done (gate) and gone; Stitched Giants gone, he calls all within 300 yd (`C/boss_grobbulus.cpp:114`) | 2/5, 2/2 |
| `naxx-gluth` | 3331, -3110, 297.8 | 67 yd | teleport: raid to 3322, -3118 (55 yd), tank to 3308, -3130 (37 yd) | 3/5, 3/2, hunter |
| `naxx-noth` | 2715, -3490, 262.1 | 39 yd, patrol | the gargoyle patrol 14 yd from the drop gone | 2/5, 2/2, mage |
| `naxx-heigan` | 2800, -3665, 273.7 | 43 yd | Noth done (door); bats, beasts, maggots, grubs gone | 2/5, 2/2 |
| `naxx-loatheb` | 2909.5, -3958, 273.6 | 39 yd | Heigan done (gate) | 2/5, 2/3 |
| `naxx-anub-rekhan` | 3260, -3476, 287.1 | 49 yd | none | 3/5, 2/2 |
| `naxx-faerlina` | 3353.25, -3668, 259.1 | 48 yd | her 32 cultists and acolytes gone, they are her formation and join the pull | 3/5 + 2 priests, 2/2 |
| `naxx-maexxna` | 3478, -3888, 293.3 | 48 yd | Faerlina done (gate) | 2/5, 2/3 |
| `naxx-thaddius` | 3434, -3005, 295.6 | 77 yd to both adds, no sight | Gluth done (gate); aggro on Stalagg or Feugen | 2/5, 2/2 |
| `naxx-razuvious` | 2712, -3099, 267.7 | 47 yd, patrol | the patrols and packs near him gone, the Understudies stay | 2/5 + 2 priests, 2/3 |
| `naxx-gothik` | 2715, -3395, 267.7 | living side, 37 yd inside the gate | none, he waits passive on his balcony | 3/5, 2/2 |
| `naxx-four-horsemen` | 2568, -2996, 241.4 | 62 yd | Gothik done (gate); the three packs outside the gate gone | 2/5, 2/3 |
| `naxx-sapphiron` | 3515, -5271.5, 138.0 | 36 yd | start waits until he is visible and attackable | 2/5, 2/3, paladin and mage |
| `naxx-kelthuzad` | 3688, -5104, 142.0 | 63 yd | none | 3/5, 2/3 |

- **Doors** follow `doorData` (`M/instance_naxxramas.cpp:104`). Every drop is on the boss's side of the door that shuts on the pull.
  Anub'Rekhan's, Faerlina's, Noth's, Gothik's and Kel'Thuzad's stand open before a pull, so their rows need no `preDone`.
- **Gluth** attacks the first living player he finds within 50 yd and evades when there is none (`C/boss_gluth.cpp:145`), so
  nobody but the tank may land in that range.
- **Loatheb** evades 50 yd from his spawn (`C/boss_loatheb.cpp:157`).
- **Razuvious** has two Obedience Crystals (29912, `spawnMask` 1) at 10 and none at 25, where only priests control the Understudies.
- **Faerlina at 25:** a mind-controlled Worshipper casts Widow's Embrace and dies of it (`C/boss_faerlina.cpp:146-157`).
- **Four Horsemen:** credited by spell 59450, so DC's roster gets them from `NaxxramasEvents.cpp` on DungeonEncounter bit 8,
  at 10N and 25N only: the 40-man raid has creatures of its own. The success is their boss state 12.
- **Trash taken away before the first pull** comes back after an hour (`spawntimesecs` 3600), and a run takes it away once. The
  runner asks for one pull a run; only a run started by hand with a high `pulls=N` can meet it again.
- **Sapphiron** arrives 21.5 s after a player comes within 40 yd of object 181356, once per instance; after a wipe he is there.
- **Kel'Thuzad** attacks within 50 yd (`C/boss_kelthuzad.cpp:267`). Never put Sapphiron into his `preDone`: that shuts his gate
  and starts a minute of dialogue (`M/instance_naxxramas.cpp:666`).
- **After a wipe** the core clears everything found, so no row needs reset code. Gothik, Thaddius and Kel'Thuzad despawn and come back
  after 20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`), Thaddius with new adds and coils and without polarity on anyone; dead Horsemen
  respawn, Sapphiron's ice blocks go, Razuvious gets his Understudies back.
- **Comps:** the three `os` designs field every row at both sizes, by DC's own picker.

### Only a build or a pull can show

- DC's whole build and its other tests; only the row, pick, repull, difficulty and gear tier tests and the roster patch ran alone.
- Whether Mind Control lands in time at 25-man Razuvious: he reaches the tank about 5 s after the pull.
- Patchwerk may be up to 230 yd off on his patrol when he is pulled, so the first seconds differ from pull to pull.
- Whether both halves stand on Thaddius's catwalk when Stalagg is set on the tank. His coil breaks 28 yd from his spawn.
- Trash far from the drops is left standing; whether any of it joins a long fight.
