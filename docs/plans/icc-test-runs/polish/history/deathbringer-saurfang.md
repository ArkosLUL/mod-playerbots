# Polish history: Deathbringer Saurfang

Older rounds of [the polish log](../deathbringer-saurfang.md), oldest first.

## Round 1 (no pulls, code `258403f19`)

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
  hit, every Nitro Boosts inside a kite, Typhoon n/a, a rogue
  on a beast of every wave; every older line still passes or reads n/a.
- No bot killed by a beast while kiting from a slot; no beast pulled before
  its wave by ghouls; slot 11 healing and hit by Blood Novas like the others.

**Previous fix verdict.** None: round 1.
