# Polish log: Deathbringer Saurfang (25N, 25H)

Trace slug `deathbringer-saurfang`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-deathbringer-saurfang` (stage B, not built): preDone 0, 1, 2,
the event NPC (Muradin 37200, the pools are all Alliance) un-hidden, each
pull started from its gossip with the raid in the room, never an engage.
Reader `tools/botobs/bosses/deathbringer_saurfang.py` (`--guide` judges the
guide tactics, `--opening` the intro, `--kites` the kites), tests in
`tools/botobs/tests/test_deathbringer_saurfang.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/deathbringer-saurfang.md`. Older rounds:
`history/deathbringer-saurfang.md`.

## State

**Fight model.** Each pull replays his intro: the gossip starts fixed core
timers, the NPC reaches its first step about 30.4 s later (Horde 27.3 s),
and he attacks the nearest player 15.6 s after that (Horde 66.2 s), so the
pull lands about 46.0 s after the gossip (Horde 93.5 s). Until then he is
immune, can't attack and drops any combat. Blood Power (0-100) rises with
his spell damage and +3 per beast hit; at 100 he Marks a random non-tank,
permanently: each of his swings then hits every marked player for 6.2-6.8k
(25), armor ignored, and a marked death heals him 5% (20% heroic). Rune of
Blood on his victim every 20-25 s leeches and heals him: the other tank
taunts at once. Boiling Blood on 3 players every 15-20 s. Blood Nova every
20-25 s hits everyone within 12 yd of a ranged victim: 11 slots 13.5 yd
apart. Blood Beasts from 30 s after the pull, every 40 s, 5 at 25, 8 yd/s,
-95% area damage; on heroic Scent of Blood 10 s after each wave slows the
raid 80% and gives the beasts +300% damage. Frenzy at 30%. Berserk 8 min
(6 min heroic). Expected killers before any trace: Marks (deaths heal him),
beasts reaching cloth, Blood Nova on a broken spread.

**Status.** No pull yet: the DC row doesn't exist. No baseline.

**Open failures.** None measured.

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): not yet pulled.
- R1 Army of the Dead 10 to 4.5 s before the pull, timed from the NPC's
  first step (decision 102, `dbs.army`): not yet pulled.
- R1 Demonic Circle on each warlock's slot from the intro on (decision 69,
  `dbs.circle`): not yet pulled.
- R1 Frost Trap per side 9 to 2 s before every wave (decision 68,
  `dbs.trap`): not yet pulled.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): not yet pulled.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon (open question 4).
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): not yet pulled.

**Rejected.**

- Frost Trap before the pull (decision 68's first trap): an untriggered trap
  lasts the spell's 30 s and the first wave comes 30 s after the pull, so it
  is gone by then; the first trap goes down before the first wave instead.
- Earthbind Totem at the spawn: it drops at the shaman's feet, inside his
  Blood Nova spread for its whole life.
- Divine Intervention on marks 4 and 5: kept out by decision 63.

**User answers in force.** 30 (every difficulty unless the mechanic is
heroic only), 61 (guide comps, five healers at 25), 63 (no Divine
Intervention on marks), 68 (Frost Trap at the spawn), 69 (kiting with Blink
and Demonic Circle), 70 (spread spots before the pull), 102 (Army about 10 s
before the pull, from the intro's timers), 103 (rogue Kidney Shot backup to
Hammer of Justice), 114 (Nitro Boosts only where the run decides a death),
121 (balance druid Typhoon on a chasing beast).

**Open questions.**

1. Slot 11 lies 4.3 yd east of his door (GO 201825), which shuts when he
   reaches his spot and stays shut all fight; `CheckGameObjectLoS` is on by
   default, so the door may block its sight. Recommendation: read slot 11's
   heals and Blood Novas in the first window, then move it west if blind.
2. Army ghouls live 34-39.5 s past the pull (cast 10 to 4.5 s before it),
   4-9.5 s into the first wave, and may pull beasts. Recommendation: read
   the first wave's beast targets.
3. The DC row must start the intro through the NPC's gossip; an engage
   breaks the opening and Army timing.
4. Decision 121 can't run on the pools: their `balance pve` druids take the
   premade `Playerbots.PremadeSpecLink.11.0.80`, which spends no point in
   Typhoon (Talent.dbc tab 283, 24th by row and column), so the Typhoon
   duty never finds a caster. Its glyphs (`PremadeSpecGlyph.11.0`) also
   carry Glyph of Typhoon (item 44922, spell 62135), which drops the
   knockback (`spell_druid.cpp:1142-1146`) and leaves a 50% daze for 6 s;
   the duty casts from any side for a glyphed druid. The choice: move a
   point into Typhoon and swap that glyph in the shared premade (every
   balance bot, every fight), or drop decision 121. Recommendation: the
   talent and glyph swap, since a dazed or knocked beast is what lets a
   kite outrun it.

## Round 1

**Read.** No window reports or traces: the boss has never been pulled.
Implemented the approved decisions 68, 69, 70, 102, 103, 114, 121 from the
core script `boss_deathbringer_saurfang.cpp`.

**Intro timing (decision 102).** Gossip removes the NPC's gossip flag
(:1008, Horde :664); the walk to the first step starts at 24.5 s (:1014;
Horde 21.4 s, :668), 14.7 yd at 2.5 yd/s; `EVENT_INTRO_FINISH` comes 15.6 s
after the NPC arrives (:1094; Horde 66.2 s, :746) and attacks the nearest
player within 100 yd (:1160-1167; Horde :844-852). Army casts between 10 and
4.5 s before that, so its 4 s channel ends before the pull; bots key on the
first-step arrival (within 0.5 yd of (-541.32, 2211.37)).

**Opening spots (decision 70).** Before the intro ends he is immune to all
(:347), `CanAIAttack` is false (:414-417) and an engage only stops combat
(:368-372), so every stand qualifies and nobody walks in at the pull but the
melee, who wait on the stack. `Reset` clears `_introDone` (:350): every pull
runs the intro. The hold lasts only while the intro runs (at most 120 s).

**Changes.** Opening stands, Army and Circle (`SaurfangOpening`); Frost Trap
duty with six trap stands (`SaurfangTraps`); kite, Typhoon and escape duties
(`SaurfangKite`); rogue stun (`UpdateStun`, a `stun` target rule); Typhoon
out of the control duty, Kidney Shot in it once the rogue holds combo points
on that beast; Nitro on kites only (8 yd chaser, 10 yd walk); class Freezing
Trap blocked while he is live. Eight new `--guide` lines with tests.

**New coordinates (need navprobe; z is the stack's 540.64).** Hunter trap
stands per tank spot, north then south: 1 (-500.39, 2218.77),
(-498.75, 2203.21); 2 (-503.83, 2215.29), (-493.86, 2203.24); 3
(-495.01, 2219.69), (-503.21, 2206.37). Each faces him and drops the trap
2 yd ahead, 6.47 yd from his spot.

**Next window should show** (25N and 25H, every pool):

- `--opening`: every stand holder parked at the pull; each bot DK's Army
  lead 8-12 s by the reader; every bot warlock's circle down.
- `--guide`: Frost Trap within 10 s before every wave, at most 25% of kites
  hit, every Nitro Boosts inside a kite, 75% of Typhoon duties cast, a rogue
  on a beast of every wave; every older line still passes or reads n/a.
- No bot killed by a beast while kiting from a slot; no beast pulled before
  its wave by ghouls; slot 11 healing and hit by Blood Novas like the others.

**Previous fix verdict.** None: round 1.
