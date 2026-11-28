# Unattended raid test runs on mod-dungeon-clear

Lane briefs sit beside this file as `<lane>.PLAN.md`, written when their wave is prepared.

## Resume here

The polish loop runs on the user's standing go ("Polish loop" below), scheduled by `u-loop-speedup.PLAN.md` section D since 2026-11-24: two boss groups take turns, a report file per job; since 2026-11-25 (section E) 30 pools per raid (ten copies of each roster design), done at 8 of 10 clean pulls per design, and each restart onto a build made while the previous window finished. Window history, merges and past question batches: `windows.md` (append a few lines per window). Each boss's state: `polish/<slug>.md` (`## State` and the newest round; older rounds in `polish/history/<slug>.md` once its first lane under the new brief migrated it).

**Done** (polished at 25 plus the 10-man check): Jaraxxus, Twin Val'kyr, Northrend Beasts, Faction Champions, Kologarn, Ignis, Razorscale, Auriaya, Iron Assembly, XT-002, Vezax, Freya (again, window 58 on r20: 10/8/8, all 28 kills with 3 of 3 Elders), Flame Leviathan (2026-11-26, window 58 on r6: 25n clean 9/10/10, 10n 8/8/8, every kill with all four towers, mhp 268914656 and 88392336) ("Bosses" below).

**Bosses in the loop** (one window per build, every lane starts from it): Yogg-Saron (r32), Anub'arak (r7), Thorim (r32), Algalon (r20), Flame Leviathan (r4; polish log `polish/flame-leviathan.md`), Hodir (rejoined 2026-11-26, the user: his done rule now needs the Rare Cache, a kill before the 3:00 Shatter Chest timer, read by `tools/botobs/bosses/hodir.py --summary`; window 55d: cache kills A 6, B 4, C 6 of 10, every miss shattered at 3:00 with him nearly dead; r10 fixes the hold not reset after a wipe, r11 the cache pace once r10 merges), Faction Champions (rejoined, window 55d B 6), Freya (rejoined, window 55d B 6), Mimiron (rejoined: window 54's re-check A 7, B 8, C 8 clean of 10; its r26 lane starts from window 55's report). Every boss's code changed in the boss folder refactor (`2676bc65a`, contract `docs/raids/README.md` § "Boss folder shape"), so window 55 retests all of them, the done bosses included (user, 2026-11-26): a done boss at 8 of 10 clean per composition stays done, one short rejoins the loop. ICC has no harness and stays out.

**Window 63 done; start no new window until the user says so** (the user, 2026-11-28). **The next rebuild rebuilds the whole stack** (the user, 2026-11-28), not `window.sh`'s worldserver alone: from the core root, `docker compose -f docker-compose.yml -f docker-compose.override.yml -f .agents/plans/worldserver-build/compose.build.yml -f modules/mod-playerbots/docs/plans/raid-test-runs/compose.stack-build.yml build --progress plain ac-worldserver ac-authserver ac-db-import ac-client-data-init` (the last file points the other three at the -j 8 Dockerfile, so the shared compile stage runs once, capped), then `up -d --force-recreate` with the same files, which also applies ac-database's `cpu_shares`; then the window with `raidtest.py window --skip-rebuild`. Window 63 (rebuild of `e976e0bd8`, 7 jobs, p95 322 ms; reports `scratchpad/window63/window63/`): Hodir r16 cache kept 25n A 9, B 9, C 5, 10n A 5, B 4, C 4 (kills at a 3:02 median); Yogg-Saron r40 clean A 1, B 0, C 2 (Death Ray deaths 14 to 3); Algalon r26 A 8, B 4, C 3; Thorim r39 hard-mode clean A 6, B 0, C 1 (7 normal-mode pulls); Mimiron (r30 code) A 6, B 8, C 5; Anub'arak (r11 code) A 0, B 0, C 0, three submerges 19 of 30. The lanes found `e976e0bd8`'s gate change did not touch Anub'arak, Algalon, Thorim, Yogg-Saron or Mimiron. Merged from window 63: Hodir r17 (`24dcfb7a7`, reader `--aggro`), Anub'arak r14 (`f5dcead0d`, reader `--p1budget`), Thorim r40 (`7071a43f4`, the user's R39 Q1), Yogg-Saron r41 (`41dc7739c`, pets skip a beacon-healed Corruptor nobody can reach), Algalon r27 (`49bab23fd`, the under-star plan uses the whole cycle's bulk speed), Mimiron r32 (`7ca3bcdaa`, the user's Q16). **Window 63's questions, all answered yes as recommended** (the user, 2026-11-28; lanes Hodir r18 and Yogg-Saron r42 build them, Algalon's waits for a window on r27, Anub'arak's stays held): Hodir R17 Q1 (waive the 10-man cache, recommended, or change the 10-man DPS pick), Q2 (C's eighth breaker takes only shaman seats once both mages are free), Q3 (a ranged bot in his melee range at 90%+ of the top tank's threat steps out); Anub'arak Q10 (leave each phase 1's late wave to the side tanks and kill it in the submerge; held until a window on the new core, whose Anub'arak timers changed); Yogg-Saron Q10 (pets with no killable leftover attack Yogg); Algalon Q9 (waive the stuck rule once for a second finisher on hand-offs in Big Bang 2's last 15 s, after one window on r27). Core sync (the user, 2026-11-28), done: lanes AR merged Twin Val'kyr `0effda08f`, Anub'arak `75bd5a0f4`, ICC `a54ea5a4d`, the rest of ToC and the Yogg-Saron doc `1c18334ee`; DC `b0288de` moves the keeper key to 815. The whole stack was rebuilt on core `36aa5ea3b` (ac-database now `cpu_shares` 4096) and 13 check pulls ran (`scratchpad/coresync/coresync/`): Twin Val'kyr 3 wipes (Unleashed Light 46, Light Surge 24 deaths; essence clicks all land, no Touch re-take; orbs within 3 yd of a door stand 13-15 a minute, against 0 before), so the door plan no longer holds and the Twins are not done (question to the user); Anub'arak A kill, B and C wipes, phases 80 / 66.4 / 74.5 s as the new script, the fight started in 3 of 3 bot-only pulls, patch reach max 11.3 yd under the 11.5 test; Northrend Beasts 3 kills (post-daze breath 0.2-1.0 s after the daze, the 5 s spread lead unsettled); Jaraxxus 3 clean kills; Yogg-Saron 1 pull, Freya freed (the DC fix works) but a phase 1 wipe at 3:28 (Dark Volley 20 deaths). Every boss pulled on the next window runs on the new core. **Window 62** ( 2026-11-28, rebuild of `0241babb6`, 4 jobs on 30 pools, p95 323 ms; reports `scratchpad/window62/window62/`): Algalon r25 clean A 4, B 5, C 3; Mimiron r30 A 6, B 7, C 7; Thorim r38 hard-mode clean A 5, B 1, C 1 (6 normal-mode pulls); Anub'arak on r11's code A 3, B 0, C 0, three submerges 15 of 30. Merged since (strategy): Hodir r16 (`d9579e7d1`, the user's R15 Q1 (b) and Q2 (b)), Yogg-Saron r40 (`4fe995793`, walks held clear of live Death Rays), Algalon r26 (`d6d1b61b5`, a late under-star release drops the stars with most health left), Thorim r39 (`9a9ed2fb5`, the user's R38 Q1: the waiting tank holds its melee until its taunt); readers and docs: Mimiron r31 (`01bc6ca83`, stuck), Anub'arak r13 (`f7b75916d`, stuck: the 4 s settle hold runs to design). Window 63 pulls every loop boss, Hodir at 25n and 10n (the window that judges R15 Q1 and Q2, then R15 Q3 applies); running on a rebuild of `e976e0bd8`, which also carries another session's shared gate change (default boss gate open only while its boss is in progress), so read every boss's window 63 against it. ac-database still has CPU shares 0 (a restart doesn't apply the compose file, only a recreate). **Window 62's questions, all answered yes as recommended** (the user, 2026-11-28; each boss's lane starts from its window 63 report): Anub'arak Q9 (leave phase 3 for failure 2, his phase 1 damage), Mimiron Q16 (waive the stuck rule for r32: each melee clump's Frost Bomb escape kept on its own side, 60° apart), Thorim R39 Q1 (give the waiting tank its weapon strikes back, hold only auto-attack), Hodir R16 (keep R15 Q2 (b), which fills about half the 25-man clouds instead of the ~20% it was sized at, judged on the next 25n window).

**Next:**
- Server cap 30 raids again from window 55 (user, 2026-11-26: the random bot population was cut sharply), 60 from window 55b (user: run both raids' pools at once); drop back if the load line or DC spawn failures say so. Window 55 at 30: snapshot gap p95 ~320 ms with 30 fighting, ~395 while runs start; roster logins 0-7 s for a run started alone, 20-40 s when ~30 start together (DC's spawn timeout is 60 s + 3 s per slot: 90 s at 10-man, 135 s at 25-man). Lane AI (`ai-dc-roster-login.PLAN.md`, merged as DC `7c36d1e`): DC issued a run's 25 logins at once and the fork finished loaded logins about one per world tick, newest first, so every run in a burst waited for the whole burst; DC now logs runs in oldest first, at most `DungeonClear.TestRun.LoginWindow` (50) members at a time, starts the spawn clock when a run's logins are issued, and logs out a member whose login lands after its run gave up. Left (lane AI's report): with 20-30 raids fighting the character database returns ~2.5 logins/s (`CharacterDatabase.WorkerThreads = 1`, cause unmeasured: measure it in the database during window 55d, then ask the user), and the pre-pull refresh may use 25% of the world thread, ~one 25-man raid per 10 s server-wide (285 s wait for the last of 30 raids started together); both cap replacing finished runs at ~60 raids of ~10 min. Traces and combat logs grow ~10 GB an hour at 60 raids (G: 337 GB free). Measured in window 55d's login burst: ~3,930 inserts/s into `acore_characters`, ~2,500/s of them mod-shared-professions' per-recipe `INSERT IGNORE` on every login (~900 statements a login, nearly all changing nothing); lane AK (`ak-shared-professions-writes.PLAN.md`, worktree `build-toc-wt/rt-shared-prof`, branch `rt/shared-prof-writes` of the module's own repo, merge `--no-ff` into its `master`) makes it write only what changes. `AC_CHARACTER_DATABASE_WORKER_THREADS: "4"` added to `configurationOverrides/ServerPerformance.env`, live from the next restart (the async workers share one queue, so a save and the next login's reads may run in parallel). `AC_PLAYER_SAVE_INTERVAL` there goes from 60000 to 900000 at the next restart (user, 2026-11-26: at 60 raids the 60 s interval meant ~25 full character saves a second). At 30 before the cut (window 53b) load p95 was 429 ms, p99 627, and one DC spawn failure: roster logins took up to 88 s against DC's 90 s limit, worst while `build.sh` compiled beside 30 raids; at 20 (window 54) p95 ~313 while fights ran. A spawn failure leaves that pool's members online, so DC refuses the pool until a restart, and the runner fails a whole job on one refused start. Run no `build.sh` beside 30 raids until a window shows it is safe.
- Server freezes (window 55d: 2-12 s whole-server stalls at 14:19, 14:27-14:31, 15:14, 15:20, 15:37-15:39, 16:20, 16:25, 16:37-16:38, voiding dozens of pulls): the worldserver writes RaidObs traces from its map threads and mod-chronicle combat logs into `env/dist/logs`, a Windows folder mounted into the container over 9p; mod-chronicle's upload thread read its 3 GB backlog (132 logs) back over the same mount nonstop (~2 MB/s, 9 GB in 1.5 h), and during the freezes it and several map threads sat in `p9_client_rpc` (sampler `scratchpad/dstate-sampler.sh`, samples `scratchpad/window55r/dstate-55d.txt`). Not the hourly `ac-mem-compact` run (no freeze at 15:05) and not CPU. Fix (user, 2026-11-26): `chronicle_logs` moves to the named volume `azerothcore-wotlk-pb_chronicle-logs` (`docker-compose.override.yml`, gitignored); its orphan sweep runs only at startup, so between window 55d and 56: `build.sh`, then `scratchpad/migrate-chronicle.sh` (stops the worldserver, creates the volume, copies the backlog, chowns it to uid 1000), then `window.sh ... prebuilt`. The Windows copies stay until the user decides. Window 56 shows whether the freezes stop.
- Window 55 lanes: one polish lane per loop boss from its window 55 report, and one for each done boss short of 8 of 10. Also from their reports, whatever the count, bugs that predate the refactor (refactor reviewers, unverified): Faction Champions' `EndPull` is never called, so `liveSinceMs` and `packAnchor` carry over between pulls; Faction Champions' dispel and peel check Repentance 20066 while the champions may cast 66008; Hodir's hold is not reset after a wipe. Merged: Yogg-Saron r33 (`82c682723`, a hunter dragger casts Deterrence facing away from Yogg in a gaze), Anub'arak r8 (`8a878b0ef`, reader `--p3open` only; its Q6 waits for the window report: heroic phase 3 melee kill their side's leftover phase 1 burrowers first, recommend yes). Coding: Thorim r33, Algalon r21, runner AJ.
- Behaviour the refactor changed, to read window 55's reports against (and to name in that boss's lane note): shared fight state no tick refreshed for 1 s (2 s for Yogg-Saron, Thorim, Northrend Beasts) reads as missing; Algalon: kite holes are freed and shelter latched up to 250 ms later; Thorim: corridor ranged bots get their balcony slot when phase 2 starts; Anub'arak: the pickup tank searches its submerge spot every tick, the settle clock starts for every held burrower, the drag latch is per bot; Northrend Beasts: each bot builds its worm move once per update, staging sees the last slime pools up to 2 s after the gate closes; XT-002: the buff tank and bomb healers are elected once per healer tick; Flame Leviathan: the seat deal no longer waits on the boarding query's hookshot, motion and hulls-nearby guards; Vezax: slots can be assigned while a rule blocks the move there, the late-surge external hold is off out of combat; Twin Val'kyr: door stands are dealt only while a twin lives; Ignis and Razorscale: their new ticks also run in minimal engine passes.
- The question batch sent after window 54 was dropped (user, 2026-11-26: the refactor overtook it). Done-rule counts restart at window 55; the pre-refactor ones are in `windows.md` (windows 53b, 54).
- Mimiron r25 left open: a healer stranded at the east edge by a detour leg needs navprobed bounds (orchestrator's job if it recurs).
- DC lane AE (`ae-dc-mimiron-10n-spawn.PLAN.md`) stopped unneeded: Mimiron's 10n spawn was missing from the live world DB (see Mimiron's row). DC lane AC (`rt/dc-ac`, the boss kept passive until each start) stays unmerged: it would hide the ritual-walk bug the tests should catch.
- Merges: `merge-lane.sh <branch> "<subject>"` prepends `Merge <branch>: ` itself, so pass only the description. It refuses DC branches for argument-name and edited comments, DC's own style: merge DC lanes by hand (`git merge-tree`, then `git merge --no-ff -F`) after reading the added comment lines. During a window the server lock's owner is the window, which `merge-lane.sh` allows.
**Answers in force** (2026-11-24, full text in `windows.md`): Yogg-Saron Q1 (step 1 built in r22; step 2, one navprobed position change per round, melee core first) and Q2 (r22); Thorim keeps polishing with no end condition, stop rules waived; Mimiron Q10 in r22; Mimiron Q11 dropped (Mimiron met the done rule first); Algalon under the normal done rule (no hard mode to check), the earlier "no kill expected, stop rule waived" ends; Iron Assembly stays as it is (self Lay on Hands closed); tank druids' bear form kept as is. Nitro Boosts need no gearing change: maintenance's enchant routine picks it by score now that the rosters have Engineering. 2026-11-25: Mimiron Q12, only his 10-man group gets a third ranged DPS (a warlock, DC `d8859c6`), and Q13, fire bots alive at phase 4's start are culled (r24); Anub'arak Q1, 4 healers for now, r3 checks the side tanks' avoidance against Felesta's and Bulwark's and keeps both burrowers in front of each side tank; Thorim Q1 (r28) yes, ring moves started under a lit orb wait for Chain Lightning when they'd end within 8 yd of another group (replayed first, r29); Flame Leviathan riders kill all his turrets, ranged DPS only, hunters probably not (check their minimum range against the turrets), 2 riders at 25 and 1 at 10 so other demolisher gunners shoot down Pyrite carriers; riders can turn on his seats (the user's Death Knight killed all four turrets from a front seat), so a bot rider must turn like a client does; the catapult throw stays capped at 70 yd (Q1 yes); 10-man throws one gunner at a time, not both (Q2 no); a gunner still loaded in the catapult when the stun starts gets back on its gun, so its demolisher keeps throwing barrels (Q4 no); Yogg-Saron Q4 yes for one window (a hunter Misdirects each fresh Immortal Guardian onto a tank), built in r27, ran in window 48, backed out in r28 after missing every measure; Algalon Q6 yes (25-man star team plus two ranged from wave 3's spawn to Big Bang 2's cast); Anub'arak r1's defensive hold from the pull kept. Anub'arak Q2 yes (heroic: bots pick side tanks paladin, DK, warrior, bear, the tank left over takes him; a human tank keeps the flag's job) and Q3 no (no hold walk re-issue on a back-up flip; the stuck rule stands). 2026-11-26: the pre-pull refresh stays the full maintenance (a lighter refresh for roster characters declined); the window runner retries a pool after a failed spawn instead of failing the boss's whole job (lane AJ, `aj-runner-pool-retry.PLAN.md`, branch `rt/runner-pool-retry`). The user approved (2026-11-26) a local commit in mod-shared-professions (lane AK, writes only when they change the stored data) and more character database workers. 2026-11-26: Hodir's done rule includes the Rare Cache (kill before the 3:00 timer), reversing the earlier "polished at 25 without the cache"; Hodir rejoins the loop. 2026-11-26 window 55 batch: Anub'arak Q6 yes (heroic phase 3 melee kill their side's burrowers left from phase 1 first, r9); Thorim Q1 no again (keep 4 healers and keep polishing); Yogg-Saron Q7 yes (two phase 3 piles 15 yd apart at the melee spot, fresh Guardians to the tank holding fewer, swap kept under 50%); Faction Champions Q7 not yet (kite hops stay in heal reach; ask again if closing hops still precede kited deaths); Mimiron Q14 yes (phase 2 melee in two clumps 90 degrees apart behind VX-001); Flame Leviathan Q2 yes after window 56's fl.gunseat reading (ranged DPS ferried to guns first, a non-ranged gunner yields its gun, a rear-seat passenger with nowhere to go gets off when someone on foot has no pickup); Freya Q19 yes as a one-window trial (the DK whose turn it is casts Army within 8 yd of the ranged camp during the submerge); Hodir R11 Q1 yes (no helper block gets breakers while Shatter Chest has under 30 s left, r12), Q2 no for now (late breakers stay; check again next round). 2026-11-26 scaling: the window cap goes to 120 raids (`RT_MAX_RAIDS=120`) with no new pools for now (30 per raid; other raids will add pools later); a job keeps 30 pulls, 10 per roster design, and with more pools several jobs of one raid run side by side (runner lane AO, after AL); the pre-pull refresh stays the full maintenance but may use more than a quarter of the world thread, other angles welcome (lane AM, `am-dc-refresh-share.PLAN.md`); the trace cap stays (it is 200 GB, `AC_PLAYERBOTS_OBS_MAX_DIR_MB=204800`, not the 50 GB once quoted) and RaidObs gets an audit for bytes nothing reads (lane AN, `an-raidobs-trace-audit.PLAN.md`). 2026-11-26 window 56 batch: Mimiron Q15 yes (under Firefighter priests hold Hymn of Hope and the second Shadowfiend for phase 4); Algalon Q7 yes (before each Big Bang the star team kills one star within 35 yd of the tank slot as the swap tanks' hole) and Q8 yes (the stuck rule is waived once to hold a due star kill while anyone is under the health line, where the drain death is clear); RaidObs Q1/Q2 yes (drop untargeted proc casts outside a reader keep-list and duration-only aura refreshes; lane AP, `ap-raidobs-drop.PLAN.md`); RaidObs Q3/Q4 (fully overhealed heals, IMPOSSIBLE act rows) kept. CPU for the raids: `docker-compose.override.yml` gives `ac-worldserver` `cpu_shares: 8192` and `ac-database` 4096 (live from the next restart), so compile checks, builds and chronicle ingest yield under contention; lanes run pb-check with `PB_JOBS=4`; the `scratchpad/cap-pbchk.sh` watcher was a stopgap (the user restarts the PC daily). 2026-11-27 window 60 batch, all yes as recommended: Anub'arak Q7 (stuck rule waived one round: a burrower counts as settled within the core's melee range of its side tank instead of 5 yd, r11); Thorim Q1 (ring side slots at anchor ±105°, the waiting tank's melee left for later) and Q2 (camp and healers within 16 yd of Sif's landing spot walk out before her Frost Nova), r37; Hodir R13 (c) (late breakers on druid blocks only, priest blocks left to Melt Ice), r14; RaidObs untargeted procs filtered by a drop-list of catalogued procs no reader matches, so uncatalogued procs are recorded (lane AQ); Yogg-Saron Q8 (a) (phase 3 ranged without Thorim hit the Guardians on the heaviest pile first), r38. 2026-11-28 window 61 batch, all yes as recommended: Anub'arak Q8 (stuck rule waived for r13 only: why the 4 s settle hold runs long under the second phase 3 wave, fixed if a bug); Yogg-Saron Q9 (a) (pile work closed, next rounds aim at Yogg's pace to 12% by +150 s into phase 3); Hodir R15 Q1 (b) (every ranged breaks while a mage or shaman block is up) and Q2 (b) (cloud receivers latched out to 30 yd when the 15 yd leash holds fewer dealers than charges), one round; R15 Q3 decided after the window that judges them, the 10-man cache waived if under about 5 of 10 per composition; Thorim R38 Q1 (the waiting tank stops auto-attack and weapon strikes on Thorim until its taunt, keeping buffs and defensives). 2026-11-28 window 62 batch, all yes as recommended: Anub'arak Q9 (phase 3 left, next rounds on his phase 1 damage, failure 2); Mimiron Q16 (stuck rule waived for r32 only: each melee clump's second Frost Bomb escape kept 30-90° off VX-001's back on its own side, 60° apart, instead of dropping the clump screen); Thorim R39 Q1 (the waiting tank gets its weapon strikes back and holds only auto-attack, narrowing R38 Q1); Hodir R16 (R15 Q2 (b)'s 30 yd fill kept as built, judged on window 63's 25n). 2026-11-28 window 63 batch, all yes as recommended: Hodir R17 Q1 (a) (the Rare Cache is waived for the 10-man check, which passes on clean kills; the 25-man keeps it), Q2 (b) (once both mages are free, breakers past the two-on-Hodir floor take only shaman seats), Q3 (b) (a ranged bot in his melee range with 90%+ of the top tank's threat steps out); Yogg-Saron Q10 (pets with no killable leftover attack Yogg); Algalon Q9 (stuck rule waived once for a second finisher on hand-offs in Big Bang 2's last 15 s, built after one window on r27); Anub'arak Q10 held until a window on the new core. 2026-11-28, the user: Anub'arak, Yogg-Saron and Algalon are polished at 8 of 10 kills per composition on one build, with no death limit (the report's done rule still counts clean kills, so read their kills from the trend row); recorded in the Yogg-Saron and Algalon polish logs, and in Anub'arak's once its core sync lane merges.

**Mechanics:**
- Lanes: create the branch (`git -C build-toc-wt/rt-polish-<slug> switch -q -c rt/polish-<slug>-r<n> Custom`), then `Workflow({scriptPath: "G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/raid-polish-lane.js", args: {kind: "polish", tag, wt, branch, boss, slug, raid, round, reports: [<report file>], note, agentType: "raid-lane"}})` (`~/.claude/agents/raid-lane.md`; a session started before 2026-11-24 23:25 can't see that type and leaves it out). The note ends: "<Boss> only; every change must run the same with or without a real player in the raid. Raid code comments were stripped on Custom (c163ec11a): write no code comments. New or moved boss files go where `docs/raids/README.md` § "Boss folder shape" puts them (pblint `boss-layout`); if pb-check's pblint step fails with "Argument list too long", run `python -I tools/pblint/pblint.py src/Ai/Raid` instead." A lane returns `{status, commits, summary, review: {commits, summary}}`. Other kinds (`dc`, `strategy`, `research`, `runner`) take a `brief`; the old script is `raid-polish-lane.prev.js`.
- Windows: with a restart `RT_MAX_RAIDS=30 bash docs/plans/raid-test-runs/window.sh <jobs.json> <head> <out> <label> [prebuilt]` (it rebuilds, or with `prebuilt` restarts onto `build.sh`'s build ahead, `u-loop-speedup.PLAN.md` section E; a failed build keeps the server lock); without one `python tools/raidtest/raidtest.py window --jobs <file> --head <sha> --max-raids 30 --skip-rebuild --report-dir <out>/<label> --owner "raid polish loop orchestrator: <label>"`. Every window takes `--stop-file <out>/<label>.stop` (`window.sh` passes it; `touch` it to start no new run; running ones finish). Monitor runs `bash docs/plans/raid-test-runs/watch-reports.sh <out>/<label> <window log> [count]`: a line per report, exit 0 at count or the window's end, 1 on a traceback or refusal. Every window gets a new label (a report folder already holding reports is refused). Jobs leave `pools` out (all 30). `--head` is never newer than the commit the running binary was built from: a pull counts only if its binary was built after the head's commit time, so a newer head fails every job as a stale build. A rebuild after a commit that changed no built source (docs, `tools/`) keeps the cached binary and its old build time: pass the head that binary was built from (`build-<label>.head`, or the trace header's `bin` time), never the newer docs commit (window 53 lost 8 minutes of 30 raids to this). A job's `pulls` (default 1) counts valid pulls per pool since its head, so extra pulls on the same build need `"pulls": 2` or more, and `"cap"` (default 2, pulls a pool may make in this window) at least `pulls`. A job may name `pools` to pull only the compositions still short. A try that fails before a pull (DC refuses the start, the run ends with no pull, or it leaves `.dc test status` with no record) no longer fails the job: no job starts on that pool for 60 s (120 s after its second such failure), then the same job retries it; after 2 failed retries the job skips the pool and ends `done` once every other pool met its pulls, so read the window table's `skipped pools` column and the reports' `<pool> skipped:` notes before calling a job done. A job still fails as a whole when each of the first 3 pools it tried failed before a pull and none of its runs reached one, or when every pool is skipped (`RETRIES`, `BACKOFF_S`, `FIRST_POOLS` in `tools/raidtest/window.py`). Two runner bugs open (lane AL): a job counts any trace of its boss from another job's run on the same pool after its head (window 55d's Auriaya never ran on uld1, uld4, uld7, uld30, whose stray `reset` traces satisfied those pools), and `pulls.py` `read_facts` takes the outcome from the trace's end record, which reads a Freya hard-mode kill as `reset` when DC's teardown resets her before RaidObs reads DONE (the Freya reader now overrules it with the kill chest, r19). Since lane AO (`95ffff8d0`): a job without `pools` needs 10 pools per roster design (`POOLS_PER_DESIGN`), taken from whichever pools of its raid and design are free, so with more than 30 pools per raid (raise `POOLS_PER_RAID` in `tools/raidtest/pools.py`) several jobs of one raid run side by side; at 30 pools nothing changes; the done rule, verdict and reports count 10 pools per design; `report` takes `--per-design N`. Before the first run the window reads only traces that can count (runs after the job's head, trace header built after it), so a reader change no longer costs a long start-up; job reports still read older builds for their trend. `window.sh` defaults to `RT_MAX_RAIDS` 120.
- Merges: `bash docs/plans/raid-test-runs/merge-lane.sh <branch> "<subject>" [repo]` merges `--no-ff` as "Merge <branch>: <subject>" into the checked-out branch of repo (default this module); it refuses while a rebuild holds the server lock or `build.sh` runs (DC hand merges wait for it too), and on no commits, a conflict, comment lines added under `src/` that the lane did not move from another file, or a pblint error in the lane's changed sources (read from its worktree, which must be clean under `src/`; `file-size` against the merge-base). A lane appending to a polish log the orchestrator also changed conflicts at the file's end: merge Custom into the lane branch and keep both.
- Any view of past pulls: `raidtest.py report --boss <slug> --raid <raid> --head <sha> --pulls <n>`. Combat reach audit: `reach-audit.FINDINGS.md`.

## Bosses

Earlier per-boss detail: the old table in `windows.md`.

| Boss | State |
|---|---|
| Jaraxxus | done: 25h kills with 0/0/1 deaths, 10h kills with 0 |
| Twin Val'kyr | done: 25h kills with 0 deaths (window 6), 10h kills with 0 (window 7) |
| Northrend Beasts | done: 25h kills with 1/3/3 (window 7, r3), 10h kills with 0 (window 8, r4) |
| Faction Champions | done: 25h kills with 2/0/3 (window 24), 10h kills with 0/1/0 (window 24b) |
| Kologarn, Ignis | done: polished at 25n on r1, 10n checks in window 7 (kills, 0 deaths) |
| Razorscale | done: 25n kills with 0 deaths (window 7, r1), 10n kills with 0 (window 8) |
| Auriaya | done: 25n kills with 0/0/1 (window 8, r2), 10n kills with 0 (window 9) |
| Iron Assembly | done: 25n hard-mode kills with 2/3/3 (window 14), 10n 1/1/2 (window 13b) |
| XT-002 | done: 25n hard-mode kills with 0/1/1 (window 14, r11), 10n 0/1/0 (window 13b) |
| Hodir | done: polished at 25 without the cache (the user's call), window 16 on r9: kills with 0/1/0; 10n kills with 0/1/2 |
| Freya | done: 25n hard-mode kills with 1/2/2 (window 25, r17-r18), 10n hard-mode kills with 0/0/0 (window 25b) |
| Yogg-Saron | r28 merged (a DK whose ghouls hold Guardians doesn't drag the beacon; r27's Misdirection backed out), window 49; window 48 on r26+r27: six wipes, lowest 7.25%; r25 (ranged burn under 12%) in windows 44-45: 12 wipes, under 12% in 7, lowest 1.83%; kills within 5 deaths for A (uld1 4, uld4 5 on r22-r23) and C (uld6 3, window 39 on r24), none for B; not all three on one build yet |
| Thorim | r28 merged (`eac32fc81`: a melee group re-steps clear of another group's chain jump), next build; window 46 on r27 (ring melee treat Blizzard's next 8 yd as unsafe): six hard-mode wipes, kept (ring Blizzard deaths 0, the wipes noise on one build); Q1 open; window 44 on r26: hard-mode kills uld1 (A, 12), uld6 (C, 11); hard-mode kills for A (4, 3, 0 deaths) and C (16, 7), none for B; B and C kill only after losing hard mode to a late phase 2; the user: keep polishing, no end condition, stop rules waived |
| Mimiron | **done 2026-11-25 at 25n and 10n on r25** (window 52, build `f306fd18b`): 25n hard-mode kills A 1, B 2, C 5; 10n (with the user's Q12 warlock) A 1, B 0, C 1. Earlier: polished at 25n: hard-mode kills with 2/2/3 deaths (window 36, r22). 10n never started (windows 37, 44): the live world DB had the user's hand-placed Mimiron (guid 8000473, spawn mask 2 = 25-man only, at 2748.17, 2577.3) instead of the stock spawn. Restored 2026-11-25 to the base row (guid 137630, mask 3, 2742.53, 2560.99, o 1.39626, respawn 604800; backup `scratchpad/mimiron-spawn-backup.sql`). Window 46 on the stock spawn: 25n hard-mode kills with 1 (A), 10 (B), 6 (C) deaths, so no longer done; 10n pulls in hard mode, three wipes. Group 2, r23 coding |
| Vezax | done: 25n hard-mode kills with 0/0/0/0/1 and one wipe (window 30, r17), 10n hard-mode kills with 0/0/0/0/0/1 (window 31) |
| Algalon | group 2, round 13 in window 38: C killed (uld3, 2 deaths), A and B wiped; window 36-37 on r12 had A (4) and B (3); r14 changed no code and asked Q6; r15 merged (Q6: five-member 25-man star team from wave 3 to Big Bang 2); window 46: kill on uld1 (A, 2 deaths), five wipes; r16 coding; under the normal done rule since 2026-11-24 |
| Anub'arak | group 2; scenario `totc-anubarak` (DC `ab1bab7`), 25h. The re-pull works (check42): 18 valid pulls on build `f863bb8b6`, all wipes, Nerubian Burrower melee 420 deaths; digest `raidtest.py report --boss anub-arak --raid toc --head f863bb8b6 --pulls 18`. r1 merged (`e7c4988e2`, heroic side tanks hold 120 s+ defensives at 50%+ from the pull); the early engage on re-pulls was bots walking to a Ritual of Souls portal through his aggro range, fixed in the fork by lane AD (`21376d9f9`), confirmed in window 46 (all six re-pulls started on the aggro step); window 46: 12 wipes, Burrower melee 337 deaths, re-pulls shorter; r2 coding |
| Flame Leviathan | unparked by the user 2026-11-25, hard mode with all four towers. First run boarded nobody: from the drop only choppers are in sight, and the fork refuses a chopper until every siege engine and demolisher has a driver. DC lane AA (`ba08cea`) sends riders to a board point (108.0, -37.0, 409.8), navprobed: floor, sight to all 10 driver slots, normal paths. Four-tower kills on uld1 (A, 0 deaths), uld5 (B, 2), uld3 (C, 4), uld2 (B, 9), wipes on uld4 and uld6 (windows 44, 45, build of `229335cd3`; the report's hard-mode column stays empty, the reader's `--fury`, `--inferno`, `--adds` show the towers). **Not done (user, 2026-11-25):** the strategy lets a bot grab a Pyrite barrel someone else already grabbed, and skips the catapult, turret and chopper mechanics; lane AF (`af-fl-mechanics.PLAN.md`, merged `d9964f052`) built them. Window 48, the first full-fight pulls: kill on uld2 (B, 12 deaths), five wipes; throws land 12/22 and 18/21, 3-4 stuns a pull at 2.4-3x damage, chopper pickups work. 10n: DC boards and stages (window 46). r1 coding the user's rider answers |

## Status

| Step | State |
|---|---|
| Wave 1: env changes (`Playerbot.env`: `+dungeon clear` dropped, Obs retention 60 d / 51200 MB, `AccountInstancesPerHour` 100) | done 2026-11-21, live at next restart |
| Wave 1: `tools/raidtest/.env` gitignored | done 2026-11-21 |
| Wave 1: DC clone + local branch | done: `modules/mod-dungeon-clear`, `local/wrath-raid-tests` at `142732c` |
| Wave 1: SOAP account | done: `RAIDTEST` (GM 3, all realms), login in gitignored `tools/raidtest/.env` |
| Wave 1: DC conf | none needed: the container entrypoint installs `mod_dungeon_clear.conf.dist` into the bind-mounted `env/dist/etc/modules`; settings go through `AC_DUNGEON_CLEAR_*` env vars |
| Wave 1: DC compat | done: `ea7f427` (local `RollUniqueCheck`; the only one of 207 DC TUs that failed), `d7605fe` (driver account read-back race latched a refusal) |
| Wave 1: restart | done; env confirmed (Obs 60 d / 51200 MB, instances 100, `+worldbuff` only) |
| Wave 1: 5-man headless smoke | `tr-20261121-101742-1` (uk) failed at spawning_bots and crashed the worldserver. (1) Fork `9c8bdbf1d`: `PlayerbotHolder::FindMasterByAccount` finds a self-mastered bot master, so driver-run bots log in under the driver's PlayerbotMgr. (2) DC `1d44289`: `UnbindFromMap` unbinds only binds the core has loaded (`playerBindStorage[guid]` is null otherwise and `PlayerUnbindInstance` segfaults); verified by `tr-20261121-130527-3`, whose teardown no longer crashes |
| Smoke after wave 2 | random-draw runs `tr-20261121-130020-1`, `-130317-2` still fail at spawning_bots: the driver's PlayerbotMgr is only serviced from `OnSessionUpdate`, which a headless master never gets, so its bots' teleport acks and packets are never drained. Fixed: fork `a664c7951` (`PlayerbotsMgr::UpdateHeadlessMasterSessions` in the world `OnUpdate`), DC `0714513` (spawn timeout names each missing slot). **Smoke passed** `tr-20261121-133435-1`: headless random-draw uk run, 5/6 bosses then a wipe on Ingvar, clean teardown, record on the host. The masterless `party=` path, which `roster=` runs use, also passes spawning (`tr-20261121-130527-3`; level-1 characters then fail teleporting) |
| User review 2026-11-21 | answered; recorded in the decisions table (Rosters, Comps, Difficulty, No-player logout, DC pre-boss muster). Open: the three roster drafts (identical or varied), then Wave 3 go. Parallel runs need a one-time load check (one 25-man fight alone vs next to a second) |
| Game port | done 2026-11-21: Windows had reserved TCP 8043-8142 (Hyper-V/WinNAT; the dynamic range starts at 1024). Fixed as admin: stop winnat, `netsh int ipv4 add excludedportrange protocol=tcp startport=8085 numberofports=1` (persistent), start winnat. `.env` `DOCKER_WORLD_EXTERNAL_PORT` back to empty (8085) and `acore_auth.realmlist` port back to 8085. 3724 and 7878 reserved the same way (servers stopped first, since a bound port may not take the exclusion); 8085, 3724 and 7878 answer |
| DC result files | done: `Playerbot.env` sets `DC_TESTRUNS_FILE`, `DC_TESTRUN_LIVE_FILE`, `DC_TESTPLANS_FILE`, `DC_LAB_TRACE_DIR` and `AC_DUNGEON_CLEAR_TEST_RUN_ROSTER_DIR` under `/azerothcore/env/dist/logs/dc` (host `env/dist/logs/dc`), plus `AC_DUNGEON_CLEAR_TEST_RUNS_ONLY=1`. The runner's default `--dc-runs-file` (`/azerothcore/dc_testruns.jsonl`) must move there in wave 3 |
| Wave 2 (lanes A1-A3, B, C) | done 2026-11-21. DC `bcece6a`+`b4aa733` (A1), `a67164f`+`09cef94` (A2), `2e80368`+`ea39b4f` (A3); fork `rt/b` merged as `df7986351`; findings in `c-research.FINDINGS.md`. The capped build compiled all of it; DC's gtests have not run (they need a full `BUILD_TESTING` build) |
| Wave 3 (pilots) | go 2026-11-21: three different rosters. XT-002 drop (815.0, -10.0, 409.803, o 0.0) navprobe-clean, ~37 yd from his patrol (path 1360540) and ~55 yd from scrapyard trash; Beasts drop at Barrett (559.15, 90.56, 395.27). Lanes D and E done (workflow `wf_85538f2e-272`). DC `88b1e68` (scenarios `uld-xt002`, `totc-beasts`: boss-state success predicate, re-pull gated on "success is the kill", multi-NPC gossip with `clickerAchievements` 3916, `summonsFocus` keeps DC held through Beasts pulls so the fork's ToC staging positions the raid and DC's muster does not run there, a map-649 roster anchor on Icehowl), `d25d9ec` + `a0a97bc` (parties of five in slot order for every raid run; Icehowl's early kill credit is not a kill). Templates `dc_roster_{uld,toc}{1,2,3}.conf` in `env/dist/logs/dc` (prefixes Uldx/y/z, Tocx/y/z). Fork `580a1e13a` merges `rt/e`: `raidtest.py cycle --raid uld|toc` runs pools `<raid>1-3` in parallel, 1 valid pull per pool, cap 2, pairs baseline per pool, matches traces by instance id, reads the run log from the host. Pools created 2026-11-21 (6 x 27, tanks read as tanks incl. bear and blood DK); one member in four pools came out naked: DC `RestoreGear` gated the best roll's re-equip on the core `CanEquipNewItem`, which refuses while the bot casts or is stunned; fixed in DC `4c6866f` (equip the snapshot directly, fail the member if the restore comes back short), pools re-geared. Pilot single pulls: `tr-20261121-154253-1` XT-002 25n hard mode on `uld2`, harness clean end to end, wipe at 5.5 min (first death Heart at 3:17, then XT 4:16-5:00); `tr-20261121-154933-2` Beasts 25h on `toc2`, gossip start with achievement 3916 granted, **kill, 0 deaths**, 8 min. Load baseline (solo XT pull, RaidObs snapshot gaps, target 250 ms): mean 250, p95 318, p99 330, max 445. First runner cycle (XT-002 25n, `uld1` + `uld3` in parallel; `uld2` reused the pilot pull): harness and report end to end, but both pulls carried DC veto rows inside the fight (`dungeon clear zeroed xt002 set dps priority action` x19, `dps assist` x19) and scrapyard trash joined: an aggro start released DC, whose pull logic and multipliers then ran alongside the strategy (the Beasts pilot, DC held throughout, had zero vetoes). Fixed: DC now stays held through every pull of every re-pulled row, an aggro start sets the focus boss on the tank (`EngageWithTarget`), and DC's pre-boss muster no longer runs (supersedes the "DC pre-boss muster" decision); the runner never counts a pull with a DC veto inside the fight. Load check passed: two parallel 25-man fights read the same as one (snapshot gaps p95 322 / 323 ms, max 342, none over 400), and three read the same again (p95 322-323, max 348). DC `d47634c` (hold through every pull, aggro start = `EngageWithTarget` on the tank), `e9f488e` (only a boss-state DONE predicate re-pulls: with DC held its all-cleared never fires, so a kill on `uld3` ran into `no_progress`; XT-002 row now `BossStateEquals(3, DONE)`); fork `937240174` (runner drops a pull with a DC veto inside the fight). **XT-002 25n hard mode pilot done:** 6 clean pulls, no DC vetoes, kill ends the run: uld1 wipe 4:31 / kill 3:28 (0 deaths); uld2 wipe 3:13 / wipe 6:04; uld3 kill 2:44 (0 deaths) / wipe 7:53. **Northrend Beasts 25h pilot done:** 3/3 kills, no DC vetoes: toc2 0 deaths 8:01; toc1 2 deaths (ranged, Slime Pool at 5:42) 8:09; toc3 6 deaths (4 melee to Dreadscale's Molten Spew at 4:20, 1 Slime Pool, a tank to Icehowl at 5:27) 8:40. Wave 3 complete; the cycle works for both pilots (`raidtest.py cycle --boss xt-002 --scenario uld-xt002 --raid uld`, `--boss northrend-beasts --scenario totc-beasts --raid toc`) |
| Polish loop | go 2026-11-21 (standing, see "Polish loop"). DC rule 2 "never use worktrees" removed on our branch (`4aa501b`). Round 1: lane F (runner `window`), polish XT-002 r1, polish Northrend Beasts r1, lane H (Wave 4 batch 1) |
| One code path (user, 2026-11-22) | a strategy runs the same code with or without a real player in the raid, so the unattended tests exercise what real raids run; a real player only changes who does a job that player is doing. Done: lane T merged (`b40af8aab`): Yogg-Saron's walk-in from 90 yd runs in every raid; Thorim's gauntlet is led by the first real player in the gauntlet squad (at the gate or past the portcullis), else the bot tank, and no bot touches the lever while a player leads; review fixed the gauntlet tether staying on in phase 2 and a mid-corridor takeover walking back. Mimiron r3 merged (`8f7957811`): the handover hold runs in every Firefighter raid, with `follow` held only until phase 2. Lane reviewers now flag a bot-only branch. A player-led check of all three needs the user in the raid |
| Wave 4 (remaining bosses) | in batches inside the polish loop; batch 1 = lane H, merged as DC `8ef511f` (rows `totc-jaraxxus`, `totc-twins`, `uld-ignis`, `uld-kologarn`; new row fields `preDespawn`, `firstPullAfterS`); Ignis and Kologarn drops navprobe-clean |
| Window 1 (2026-11-21) | build `d8078b2bf` (Beasts r1 fix), six raids at once: Beasts 25h 4 kills / 2 wipes (toc3), XT-002 25n 4 kills / 2 wipes. Load p95 336 ms, but every DC run start and wipe reset froze the whole server ~6.5 s (`RefreshParty` runs `maintenance` on 25 bots in one tick), hitting the other raids mid-fight. Runner `dfa51a8b7` voids a pull with a freeze over 2 s; lane I (`i-dc-refresh-spread.PLAN.md`) spreads the refresh |
| Window 2 (smoke, build `14318f5fe` + DC `2b846f6`) | the new rows compile. XT-002 with the trash despawned (16 removed): kill, 0 deaths. Kologarn: wipe 2:56. Ignis: wipe 3:17 (8 trash removed; a 10 s freeze voided it). Beasts toc3: kill. **Jaraxxus and Twins never started**: stuck in "preparing pull 1" until no_progress, no start line; lane J (`j-dc-toc-stage-start.PLAN.md`) after lane I. Until lane I lands, windows run `--max-raids 1` |
| Window 3 (one raid at a time, same build) | clean (max gap 448 ms). XT-002 trash-free kills on uld1 (1 death) and uld2 (0); Ignis kills on all three (11, 0, 0); Kologarn a kill with 27 deaths and a wipe |
| DC lanes I, J, K | I (`c074c2b`): pre-pull refresh one member per tick, spaced 3x its cost realm-wide, so a 25-man refresh takes ~30 s and never freezes the server. J (`9d5e1b2`): `preDone` moved a boss straight from TO_BE_DECIDED to DONE, which the core takes as loading, so ToC never ran its DONE scene or summoned the next Barrett; now NOT_STARTED first. Plus a "start held" log naming what a stalled start waits for. K (`7495350`): rows `uld-razorscale` (Expedition Commander gossip), `uld-assembly`, `uld-auriaya` (Storm Tempered Keepers despawned), `uld-hodir`, and Ulduar roster anchors for the spell-credited Assembly and Hodir; all four drops navprobe-clean |
| Polish rounds merged | Beasts r2 `a038bba60` (no tank drag or taunt while a worm spews; Spew reach 56.5 yd); Kologarn r1 `f762e83f3` (eyebeam escape steps cut at the walkway's navmesh edge); Ignis r1 `1c7577271` (drag in 5 yd legs, movement block only while Ignis is on the main tank). DC `65be7ab`: Kologarn's antechamber trash despawned, by analogy with the XT-002 answer |
| Window 4 (build `1a95e2554` + DC lanes I, J; six raids) | **Jaraxxus 25h polished on first data**: kills on all three pools with 0/0/1 deaths; 10h check next. Twins: the gossip start fires and both Val'kyr are summoned and turn hostile (combat log), but no bot engages them and the runs end no_progress; Twins lane r1 investigates. Beasts r2: kills with 1/3/3/1/1 deaths and one toc1 wipe at 10:02, so not yet polished; r3 running. XT-002 (r1 code): kills 0 and 9 deaths, uld3 one void (2.5 s gap) then a kill with 2. Kologarn (pre-r1): kill 7, two wipes. Ignis (pre-r1): kills 22/0/0. Load p95 354, p99 496, max 2.5 s: the refresh's ~0.6 s ticks are the new p99 |
| Wave 5 research | lane L merged (`270e3f037`, `l-wave5-research.FINDINGS.md`): Algalon and Yogg-Saron need DC work only (medium), Thorim and Flame Leviathan also need strategy changes (large); seven questions to the user open. XT-002 r2 (hunter arc 37 yd out, all nine spots navprobe-clean) held for the user's answer on new positions |
| User answers on Wave 5 and XT-002 r2 (2026-11-21) | Build Algalon and Yogg-Saron now (lane M, with Thorim's DC row); Thorim gets a bot-led gauntlet and lever (lane N); Flame Leviathan not now, and if ever with all 4 towers; Yogg-Saron with Freya only, the Keeper mask written as instance data; no second shadow priest. XT-002 hunter arc merged (`37f380d03`); lust goes on the Heart in hard mode (`9938bd2f0`). Wave 4 batch 3 = Freya, Vezax (lane O); Mimiron after lane M's GameObject-use feature; FC and Anub'arak after the Twins lane |
| Lanes M, N, O merged | DC `3380889` (M): rows `uld-algalon` (console use with a lent key, attackable-focus readiness), `uld-yogg` (Keeper mask Freya-only as persistent data, teleport start inside Sara's 90 yd), `uld-thorim` (aggro start on the Jormungar Behemoth); `9609f86` puts Yogg's drop and start on the navprobed floor (start was 1.3 yd under it). DC `f731ac1` (O): `uld-freya`, `uld-vezax`; `4d71175` lets a comp list fallback main tanks (Vezax: DK, else warrior, else bear, since roster B has no DK tank); `022a1e1` Freya's drop z onto the floor. Fork `9266e2398` (N): with no real player on the instance the gauntlet squad's tank leads the corridor and a squad bot pulls the lever. Twins: harness must pull them (lane P, `p-dc-engage-after-gossip.PLAN.md`) |
| Window 5 (build `0c08a0922` + DC `7495350`) | **Kologarn polished at 25n** (r1: 7 kills, 0 deaths), **Ignis polished at 25n** (r1: 6 kills, at most 2 deaths), **Jaraxxus done** (10h: 3 kills, 0 deaths). First data: Razorscale kills 14/1/0, Iron Assembly 3 wipes, Auriaya kills 10/2/3, Hodir kills 1 (2:58)/13/5; polish r1 lanes for all four. Beasts on r2 code: kills 2/3/12. Load p95 385, p99 547, max 1.7 s. Lane P (`0498f87`): a gossip row can engage its focus on the main tank once it turns attackable (Twins); lane Q (FC, Mimiron) running |
| XT-002 user answers 2026-11-21 | Scrapyard trash despawned before the pulls (DC `2b846f6`: Pummellers spawned at the west piles pulled the packs in 7 of 9 wipes); an Ulduar kill counts toward "polished" only when its hard mode triggered |
| Wave 5 (FL/Thorim/Algalon/Yogg research, close-out) | open |

## Roster drafts (user-reviewed 2026-11-21)

27 per roster: a normal 25-man pull takes 2 tanks, 4 healers, all 19 DPS; *italic* members (third tank,
fifth healer) replace a DPS only when a comp asks. Every normal pull carries 3 paladins, a feral druid
(Improved Leader of the Pack), a disc priest and a resto shaman (user: disc buffs and Mana Tide matter;
a missing Blessing of Sanctuary is fine). Same three designs for `uld` (ilvl 226) and `toc` (ilvl 245); pools 1 and 4 are A, 2 and 5 B, 3 and 6 C.
Order DPS DKs before a DK tank; give each party a Draenei; order the first 6 DPS for 10-man interrupts.
At pool creation confirm the premade `bear pve` / `cat pve` specs take Improved Leader of the Pack.

| | A | B | C |
|---|---|---|---|
| Tanks | prot paladin, blood DK, *prot warrior* | prot warrior, bear druid, *prot paladin* | prot paladin, bear druid, *blood DK* |
| Healers | holy paladin, disc priest, resto shaman, resto druid, *holy priest* | holy paladin, disc priest, resto shaman, holy priest, *resto druid* | disc priest, resto shaman, holy priest, resto druid, *holy paladin* |
| DPS (19) | ret; affli, demo, destro; shadow; arcane, fire; balance, cat; ele, enh; surv, bm; as, combat; arms, fury; frost DK, unholy DK | ret, ret; affli, demo, destro; shadow; arcane, frost mage; balance; ele, enh; mm, surv; as, combat; arms, fury; frost DK, unholy DK | ret, ret; affli, demo, destro; shadow; arcane, fire; cat; ele, enh; bm, mm; as, combat; arms, fury; frost DK, unholy DK |

## Context

Testing an Ulduar or ToC strategy change today needs the user in game leading the bot raid: walk it to
the boss, start the pull, reset after a wipe, repeat. That is the bottleneck. Goal: after a committed
change, the agent rebuilds and restarts the worldserver, gets **a valid pull on each roster pool** of the boss under test
with no human client logged in, and reports from the RaidObs traces.

## Decisions (grilled with the user, 2026-11-21)

| # | Decision |
|---|---|
| Driver | **Extend mod-dungeon-clear** (`jrad7/mod-dungeon-clear`, "DC"), patches as local commits on our clone, written generic so they could go upstream later (publishing only on the user's go) |
| Rebuild | The agent rebuilds (capped) and restarts the worldserver every cycle; a restart disconnects anyone online |
| DC outside tests | **Off everywhere** outside a `.dc test` run; remove `+dungeon clear` from `AC_PLAYERBOTS_NON_COMBAT_STRATEGIES` in `configurationOverrides/Playerbot.env` (keep `+worldbuff`) |
| Rosters | **30 pools per raid** (`<raid>1`-`<raid>3` from the 2026-11-21 review, `<raid>4`-`<raid>6` copies of them since 2026-11-24 with name prefixes Uldu/Uldv/Uldw and Tocu/Tocv/Tocw, `<raid>7`-`<raid>30` copies since 2026-11-25, prefixes in `u-loop-speedup.PLAN.md` section E), **all Alliance**, on dedicated accounts, never used for normal play. Each is a balanced roster like the user's own: every raid-wide buff and debuff covered, ~3 paladins (auras), ~3 warlocks (a soulstone per tank), no class stacked. Strategies must work for many rosters, so templates do not lock tanks or specs beyond that. Three different balanced designs, A, B and C ("Roster drafts"). Lane C's pool tables (`c-research.FINDINGS.md` section 2) are superseded |
| Comps | Each boss scenario declares tanks, healers and only the classes/specs its strategy strictly needs; the same members are picked every run. Healers **4 at 25, 2 at 10** by default, at most 5 / 3 where a fight needs it. A scenario may name its main tank (Vezax: a manaless tank). DPS death knights are created before a DK tank, so the tank never casts Freya's Army. 10-man third tank only on Anub'arak. The roster table is **reviewed by the user** before any pool is created |
| Gear | The fork's sim-weighted gearing, pool average **ilvl 226 (Ulduar)** and **245 (ToC)**; previous-tier BiS cannot beat hard modes / heroics. Gear set once; re-gear only on demand |
| Pulls | A run stays in one instance and **re-pulls after a wipe**; a kill ends the run (next pull gets a fresh instance) |
| Wipe reset | Revive everyone at the drop point (no Resurrection Sickness), full health and mana, pets revived, all spell cooldowns cleared including Sated/Exhaustion, **full `maintenance` before every pull** (as the user does manually), wait until the boss is back at spawn, out of combat, encounter not in progress; **no `rebuff`** (bots buff after resurrection) |
| Difficulty | One pull per pool (6 per boss per round) at one difficulty: the one the change targets. Defaults: **ToC 25-man heroic, Ulduar 25-man hard mode** from the start (the strategies work; the hard versions show the rough edges). ICC later starts on normal. Heroic Beasts' first-pull gossip needs achievement 3916 or 3917 on the clicker, so pool members get it |
| Ulduar hard mode | Follows the `Ulduar*HardMode` toggles in `Playerbot.env` (all on today); every report states it |
| No-player logout | `DisabledWithoutRealPlayer` stays on. Its logout runs once per absence and spares bots whose master is a self-mastered bot (the DC driver); before, the driver kept it repeating and every later masterless roster login was dropped |
| DC during a pull | DC stays held through every pull (logistics only: spawn, gear, group, teleport, reset); the fork's raid strategies run the whole fight, an aggro start sets the boss on the tank. Replaces the earlier "keep DC's pre-boss muster" answer, which let DC's multipliers veto strategy actions inside the fight |
| Scope | A cycle tests the boss the change touches; a **sweep** (3 pulls of every automated boss of a raid) only when the user says "sweep" |
| When | A cycle runs **automatically** after every committed change under `src/Ai/Raid/Uld` or `src/Ai/Raid/ToC`, unless the user says skip. While the polish loop runs, such a change goes into the next window instead |
| Baseline | A pool with no valid pull of that boss and difficulty from the build before the change gets one on the live build before the rebuild. In the polish loop a pool's pulls from earlier builds are the baseline; no separate phase |
| Limits | No wall-clock cap. A pull ends at kill, wipe, enrage, or DC's stall checks (`stalled` 120 s, `no_progress` 600 s, which counts the boss's health moving). A pool stops after **2 pulls** (`cap`) without a valid one. DC's run timeout 2 h → 6 h. A failed build, a crash or a driver that never logs in stops the cycle with a report, no retry around it |
| Traces | `Playerbots.Obs.RetentionDays` 7 → 60, `MaxDirMB` 5120 → 51200 in `Playerbot.env` (no override exists today; G: has 391 GB free, biggest trace 28 MB). `MaxFileMB` 256 stays |
| Instance limit | `AccountInstancesPerHour` raised to 100 server-wide |
| SOAP | The user creates a dedicated GM account and fills gitignored `tools/raidtest/.env`; no other credentials are read |
| Test Deck | Skipped; DC is driven over SOAP and its result files read directly |
| Reports | In chat only; traces and DC's run log are the record; durable conclusions go to `docs/raids/` |
| Pilot | XT-002 (aggro start) and Northrend Beasts (Barrett gossip start) |
| Master fix | Committed on Custom only, not ported into the upstream PR stacks unless asked |
| Orchestration | The agent orchestrates; the work runs as Workflow waves, each launched only on the user's "go"; the polish loop runs on one standing go |
| Git authority | mod-playerbots: lane branches and worktrees, `--no-ff` merges into Custom without waiting. DC clone: lane branches and worktrees from `local/wrath-raid-tests`, `--no-ff` merges into it. Never push, amend, rebase or force |

## Facts the work rests on

**DC** (paths in `jrad7/mod-dungeon-clear`):
- `.dc test start|status|stop|plan …` are `Console::Yes`, so SOAP drives them
  (`src/DungeonClearCommand.cpp:303-375`); in-game `.dc on/go/…` are not.
- Headless driver `src/TestRun/DcTestDriver.cpp`: auto-creates `Dcdriver` (Human Warrior, account
  `dcdriver`), logs it in with no socket via `sRandomPlayerbotMgr.AddPlayerBot(guid, 0)`, makes it its
  own master with GM security, parked `+stay +passive`. It is master of every bot but **not in the
  group**; slot 0 leads; `ReassertMaster` re-sets it every tick. The first console call may answer
  "logging in, retry".
- `party=Name,...` logs existing characters in masterless and never regears them; only slot 0 is
  marked tank and slot 1 healer.
- Raid maps hard-coded to `RAID_DIFFICULTY_10MAN_NORMAL` (`src/TestRun/DcTestRunJob.cpp:1142-1146`);
  `MaxPlayers` reads difficulty 0 only (`DcTestDungeonRegistry.h:185-192`); heroic refused for raid
  rows (`DcTestRunManager.cpp:70-74`); registry has no 603/649 (`DcTestDungeonRegistry.cpp:128-165`).
- Scenario rows (`DcTestDungeonRegistry.h:96-130`): drop point + `focusEntries`, other bosses skipped,
  success = focus boss dead. Stale-instance check refuses completed encounters (`DcTestRunJob.cpp:1502`).
  `DungeonClear.ClearRoomBeforeBoss` (default 1) must be 0 for us. Gossip step precedents:
  `KarazhanEvents.cpp:80-124`, the Trial of the Champion driver. Raid wipe recovery lives in
  `DcRezRecovery.cpp:429-435, 793-911` (revives at the entrance today).
- Once an encounter is live DC stands down (`DcBossStandDown.h`) except encounter events, hold-fire and
  a relevance-35 LOS assist; its multiplier still suppresses stock follow/grind/travel/pull for bots in
  a run.
- `DcStrategyGate` (`src/DcStrategyGate.cpp:67-151`) adds `dungeon clear`, `food`, `worldbuff` to
  every bot on any dungeon or raid map while the module is enabled.
- Watchdog progress counts entering/leaving combat, a new victim, or the victim's health moving
  (`DcTestRunJob.cpp:~2100`); limits from `TestRun.NoProgressS` / `TestRun.OverallTimeoutS` or the row.
- Results in the worldserver's working directory: `dc_testruns.jsonl`, `dc_testrun_live.json`,
  `dc_testplans.jsonl`; `trace=1` adds `lab_traces/<runId>.jsonl`; `tools/dc_test_run.py <id>` reads a
  run. Logs (`DungeonClear.log`) truncate on restart.
- Signatures it uses match our fork (spot-checked, not compiled). C++20, static module build. Its own
  `CLAUDE.md` forbids worktrees in its repo and asks for feature branches and commit discipline; follow
  it there. Its "the user always builds" line is superseded by the user's rebuild authorization.

**Fork and server**:
- Bots read the master in 12 raid files: `ToC/RaidWide/ToCStagingHelpers.cpp` (`StagingLeader`
  :1027-1040: master, else group leader only when there is no master; a master off the instance gives
  `nullptr`), `FactionChampionsDefenceActions.cpp`, `Uld/FlameLeviathan/FlameLeviathanTriggers.cpp`
  (`master->GetVehicle()`), `ThorimTriggers.cpp`, `ThorimActions.cpp`, `UldEncounter_Thorim.cpp`,
  `YoggSaronTriggers.cpp`, `UldEncounter_YoggSaron.cpp`, `AuriayaActions.cpp` (all under
  `src/Ai/Raid/`).
- No strategy starts an encounter. ToC: every stage is Barrett's gossip (core
  `instance_trial_of_the_crusader.cpp:223-252`; `docs/raids/trial-of-the-crusader/README.md:251-290`).
  Ulduar: Razorscale = Expedition Commander gossip, Yogg = Keeper gossip, Algalon = console + key,
  Mimiron hard mode = button, Thorim = lever after 6 gauntlet deaths, Flame Leviathan = vehicles; the
  rest start on tank aggro.
- `maintenance` (`src/Ai/Base/Actions/TrainerAction.cpp:188-287`) never regears. Roster bots count as
  alt bots under the DC driver (`IsAltBot`: master is a SelfBot), so the `AltMaintenance*` flags apply;
  shipped defaults re-init talents, glyphs, gems and enchants too.
- mod-individual-progression stomps bot-account level-80 characters to tier 13 at login; Ulduar needs
  14, ToC 15 (`docs/systems/itemization.md:380-411`). Check how its gate treats the pool accounts and set
  each pool's tier.
- `+worldbuff` and a world buff matrix are already on for all bots via `Playerbot.env`.
- SOAP on via `configurationOverrides/Soap.env`, port 7878, also `127.0.0.1:7878`; commands run on
  the world thread. Traces: `G:\DevStuff\GitHub\azerothcore-wotlk-pb\env\dist\logs\botobs\`; readers
  `tools/botobs/batch.py` (`--strict`, `--since`, `--split-at`, `--baseline`, `--probes`),
  `postmortem.py`, `bosses/<boss>.py`.
- Capped rebuild: memory `worldserver-rebuild`. Server lock: `mkdir
  G:/DevStuff/GitHub/.wave-loop/locks/server` plus an owner file. Effective config:
  `docker exec ac-worldserver env | grep ^AC_`.
- The live world DB is not the repo's base data: the user's GM edits change spawns (`.npc add` saves
  only the current difficulty in `spawnMask`; hand-placed rows have guid 8000000 and up; the live
  `creature` table keys the entry as `id`, the repo's SQL as `id1`). When a boss is missing at one size
  or behaves unlike its core script, compare `acore_world.creature` with
  `data/sql/base/db_world/creature.sql` first. A spawn change loads at the next worldserver start.

## Orchestration rules

- Load `workflow-authoring` before writing the wave script; the script sits in
  `G:\DevStuff\GitHub\azerothcore-wotlk-pb\build-toc-wt\` (an added directory the Workflow tool reads).
  Each wave under 10 agents. Launch a wave only on the user's "go"; report after each.
- **Agents never touch Docker** (no build, restart, navprobe, SOAP, live run): the orchestrator does all
  of it. Every brief says so.
- One fresh reviewer per lane between its commits and the merge, never shown the lead's report; it fixes
  bugs and minors on the lane branch.
- Unique commit-message file names per lane in the shared scratchpad.
- mod-playerbots lanes: worktrees under `G:\DevStuff\GitHub\azerothcore-wotlk-pb\build-toc-wt\rt-<lane>`
  (two levels under the core root, and `build-toc-wt` is an added directory), branch `rt/<lane>`; closing cycle per `CLAUDE.local.md`
  (`pb-check`, docs, commit). DC lanes: worktree `build-toc-wt/rt-dc-<lane>`, branch `rt/dc-<lane>` from
  `local/wrath-raid-tests`, one lane at a time; the capped rebuild after the merge is their compile check.

## Waves

### Wave 1 (orchestrator only)
- **Stop and ask the user** for the clone into `modules/mod-dungeon-clear` and the local branch
  `local/wrath-raid-tests` on a pinned master commit; record it in the plan.
- DC conf: `DungeonClear.Enable=1`, appender/logger lines (`conf/mod_dungeon_clear.conf.dist:677-699`).
- `Playerbot.env`: drop `+dungeon clear`; `Obs.RetentionDays` 60, `Obs.MaxDirMB` 51200; raise
  `AccountInstancesPerHour` to 100 in the matching override file. Confirm `ApplyInstanceStrategies=1`.
- The user fills `tools/raidtest/.env`.
- Capped rebuild in the background (first build compiles all of DC), restart, confirm the new env
  values, smoke-test a headless 5-man `.dc test` over SOAP, and record where the worldserver's working
  directory lives.

### Wave 2 (three lanes)
- **A, DC clone, sequential, reviewer after each:**
  - A1: `DungeonClear.TestRunsOnly` (gate installs nothing outside a test run); `diff=10n|10h|25n|25h`
    on `test start` / `test plan start`; `MaxPlayers` per difficulty; heroic for raid rows; Ulduar (603)
    and ToC (649) registry rows.
  - A2: scenario `preDone` (boss ids set `DONE` after instance creation, excluded from the stale check)
    and a start step (gossip on an NPC entry, or tank aggro); in-place wipe reset per the decisions
    table, re-pull until kill or cap; full `maintenance` before every pull; run timeout 6 h.
  - A3: `.dc test roster create <raid>` (pool from a template on `dcroster<raid><n>` accounts, 10
    characters each; `TryProvision`'s creation path or `RandomPlayerbotFactory::CreateRandomBot`), level
    80, gear once to the pool's ilvl with the fork's gearing, set the mod-individual-progression tier;
    `.dc test roster gear <raid> <ilvl>`; scenario comps per size and deterministic member picking;
    roles from `IsTank`/`IsHeal`; `roster=<raid>` on runs; run record carries pool, ilvl, members.
- **B, mod-playerbots worktree:** a helper beside `StagingLeader` (master when on this instance, else
  the group leader when on this instance, else `nullptr`) used at the 12 sites where the master stands
  for the raid's leader; read each site's use first; leave Flame Leviathan's vehicle check alone. Runner
  `tools/raidtest/`: `soap.py` (stdlib), `raidtest.py` implementing the cycle below, unit tests for its
  parsing and pull counting.
- **C, read-only research:** the comp table (every Ulduar and ToC boss, 10 and 25: tanks, healers,
  classes/specs the strategy assigns, with source citations and guesses marked) and the pool templates
  as its union; start path for XT-002 and Northrend Beasts (boss states, data, gossip menu/option ids
  from the instance scripts) and drop-point candidates. Ends with **the user's review of the comp
  table**.

### Wave 3 (orchestrator only)
Merge, rebuild, deploy; navprobe the drop points; create both pools after the comp table is approved;
pilot cycles for XT-002 25N and Northrend Beasts 25N; fix what the pilots expose.

### Wave 4 (DC batches inside the polish loop)
Scenario rows for the remaining bosses, one DC lane per batch (brief per batch beside this plan):
1. ToC Jaraxxus, Twin Val'kyr; Ulduar Ignis, Kologarn (lane H).
2. Ulduar Razorscale (commander gossip), Iron Assembly, Auriaya, Hodir (lane K).
3. ToC Faction Champions (its opener reads the sender's selected healer: check what DC can supply) and
   Anub'arak, once lane J makes the later Barrett stages start; Ulduar Freya, Mimiron, Vezax.

The orchestrator navprobes each drop, merges, and the next window gives each new boss one pull per
pool; a boss with a pull on every pool joins the polish loop.

## Polish loop (go 2026-11-21)

A rebuild restarts the only worldserver and kills every pull in flight, so polish and new-boss work
share one build schedule. Scheduling since 2026-11-24 is `u-loop-speedup.PLAN.md` section D.

- **Server (orchestrator only):** two boss groups take turns. Group 1's window runs on build *n* while
  group 2's lanes code; once all of group 2's lanes have merged, one rebuild and group 2's window while
  group 1's lanes code; and so on. A boss whose lane changed nothing stays in its group's window. A
  window pulls each of its bosses once per pool (`<raid>1`-`<raid>30`, 30 pulls), at most 30 raids at once.
  Never restart with runs in flight. **Filler** while the server waits for the other group's lanes:
  pending 10-man checks, then done bosses whose shared code changed or not yet checked on all 30 pools,
  then extra pulls of the group that just ran on the same build, longest runs first; running filler
  finishes before the restart, and none starts once the next build is ready (`u-loop-speedup.PLAN.md`
  section E).
- **Polish lanes:** one Workflow run per boss per round (lead + fresh reviewer), brief
  `g-polish.PLAN.md`, worktree `build-toc-wt/rt-polish-<slug>`, branch `rt/polish-<slug>-r<n>` from
  Custom per round, launched as soon as its boss's report file appears. The lane's memory between
  rounds is `polish/<slug>.md` (`## State` and the newest round) and `polish/history/<slug>.md`.
- **Fix authority:** a lane fixes bugs (bots not doing what the strategy intends) directly; a plan change
  (new tactic, different tank, kill or target order, new positions or assignments) goes to the user as
  a question.
- **Judging a fix:** by the mechanic it targets (did those deaths stop), per composition across its
  pulls and the trend table, not by kill rate; a regression needs the trend over several builds.
- **Done:** on one build, every pool has a valid pull and at least 80% of each composition's pulls (8 of
  10; pool n is A, B or C by (n-1) mod 3) are clean: a kill with at most 5 deaths. An Ulduar kill counts
  as clean only when its hard mode actually triggered
  (the boss reader), not because the server toggle is on. Then the 10-man check, one pull per pool (10h,
  or 10n with hard mode), by the same rule; failures go back into polish. A lane that picks the same
  failure three rounds running and still sees it stops and reports.
- **Shared code:** a lane changes only its boss's files; a shared change is named in its summary and
  every boss using it is pulled again (filler).
- **Reports:** in chat after each window: pulls, kills, deaths by mechanic, what changed. Questions go to
  the user as one numbered batch per full cycle (after both groups reported), never per lane.
- **No code comments:** raid code comments were stripped on Custom (`c163ec11a`, knowledge in the
  boss docs). A lane branched before it runs `python -I tools/commentstrip/commentstrip.py strip
  --keep-from c163ec11a src/Ai/Raid/<Raid>` on its branch and commits that before merging; `file:line`
  refs written before it point at `c163ec11a^`.
- **Boss folders:** Uld, ToC and ICC moved to one folder per boss on 2026-11-25
  (`docs/raids/README.md` § Boss folder shape), then boss files dropped the raid prefix in `1094670f2`
  (`ICCActions_Marrowgar.h` → `MarrowgarActions.h`), so a `file:line` ref written before points at
  `1094670f2^`, where `git ls-files '*/<name>'` finds its file; the stem and role subfolders
  (`76bd10838`) only moved paths, names and lines held. A lane branches after the rename,
  and a boss whose refactor lane is open there gets no polish lane until it merges.

### Wave 5
Research only: Flame Leviathan (vehicle driving), Thorim (gauntlet walk), Algalon (console + key),
Yogg-Saron (Keeper gossip, master's room); findings and questions to the user before building any.
Close-out: fold durable facts into `docs/systems/raid-test-runs.md` (cycle, DC patches and why, traps)
and delete the plan; one `CLAUDE.md` line pointing at the runner and doc; in `CLAUDE.local.md` the
standing rebuild authorization and the automatic cycle after Uld/ToC commits (both through
`/compact-docs-writer`); update the `botobs-trace-retention` memory and save a project memory. Close-out material also sits in the
old boss table's harness rows (`windows.md`) and `u-loop-speedup.PLAN.md`'s close-out list.

## The cycle (what the runner does)

1. Take the server lock. Refuse, and report, if the core or module trees carry dirty files this cycle
   didn't make (they would ship in the build).
2. Baseline: each pool with no valid pull of the boss and difficulty from the previous build gets one
   on the live build first.
3. The change is already committed (closing cycle), so the binary will be newer than HEAD. Capped
   rebuild, restart, wait for ready, retry until the DC driver is online.
4. `.dc test plan start <scenario> roster=<raid> diff=<d>` over SOAP on every pool at once, until each
   pool has a valid pull built after HEAD or ran 2 (`--pulls 1`, `--cap 2`).
5. Report: a digest per boss (pulls with pool and composition, the done rule per composition, deaths by
   mechanic, each pull's first deaths (fewer in full the more pulls), the trend over the last four
   builds, the boss reader's `--summary` of each composition's pulls with the fewest and the most
   deaths); `--full` gives the old per-pool dump. Pulls with a DC veto inside the fight never
   count. Release the lock.

## Verification

- Wave 1: env shows the new `AC_PLAYERBOTS_OBS_*` and instance values; a headless 5-man `.dc test`
  over SOAP ends `success` with no client logged in.
- Wave 2: with `TestRunsOnly=1` a bot in a manual instance carries no `dungeon clear` strategy
  (`.playerbots inspect <bot> strategy`); a `diff=25n` trace header reads 25-man normal; a roster run
  logs in the scenario's comp, tanks marked from talents, the same members twice; after a wipe the raid
  re-pulls in the same instance with cooldowns and Sated cleared; `pb-check` passes on lane B.
- Wave 3: each pilot cycle, with nobody online, yields 3 traces `batch.py --strict --since HEAD` counts
  valid, the encounter's own nodes reach `--coverage`, and no DC-multiplier `veto` row falls inside a
  pull. A manual pull with the user leading reads the same as before lane B (staging probes unchanged).
