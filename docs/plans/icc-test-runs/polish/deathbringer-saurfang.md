# Polish log: Deathbringer Saurfang (25N, 25H)

Trace slug `deathbringer-saurfang`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-deathbringer-saurfang` (stage B): preDone 0, 1, 2, the event
NPC (Muradin 37200, the pools are all Alliance) un-hidden, each pull started
from its gossip with the raid in the room, never an engage. Reader
`tools/botobs/bosses/deathbringer_saurfang.py` (`--guide` judges the guide
tactics, `--opening` the intro and his first swing, `--kites` the kites and
how each started, `--sight` each slot's sight, `--beasthits` beast hits on
non-tanks, `--taunts` tank taunts at beasts and the Scent windows), tests in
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
taunts at once. Boiling Blood on 3 players every 15-20 s. Blood Nova (1 s
cast, the first at 17 s, then every 20.0-25.2 s) hits everyone within 12 yd
of a ranged victim: 10 slots 13.5 yd apart. Blood Beasts from 30 s after
the pull, every 40 s, 5 at 25, 8 yd/s, -95% area damage, each opening on a
random player and drawn by threat; on heroic Scent of Blood 10 s after each
wave slows the raid 80% and gives the beasts +300% damage. Frenzy at 30%.
Berserk 8 min (6 min heroic). 25H kills land 4:42-5:12, so two marked
deaths (+40%) there turn a kill into the berserk.

**Status.** `852104884` (60 pulls): both sizes pass the done rule. 25N 30
of 30 clean, kills 3:35-3:55 after the pull, no deaths. 25H 29 of 30
clean, kills 4:42-5:12; icch12 (C) wiped at the berserk after two marked
healers died in Frenzy, and icch17 (B) lost one marked healer. Not
polished: six old `--guide` lines fail somewhere, and the two lines round 6
adds fail on every pull of this build, which predates them. Round 6
(decisions 166, 168, 169, 175) is not pulled yet.

**Open failures** (pulls failing a `--guide` line on `852104884`; 25N
A/B/C, 25H A/B/C):

1. Nobody hit by a beast, 59 (10/10/9, 10/10/10): the rogue stun rule 315
   hits, its own hits drawing its beast; melee on him at the spawn (death
   knights 74); the stack's kill duty; melee reach on a held beast. Each hit
   feeds him 3 Blood Power, so Marks come early (icch12: 75 hits, three
   Marks by 3:22). Decision 166 built; 167 (back spawns) waits.
2. Beasts die at once, 42 (4/3/5, 10/10/10): of 323 beasts alive past
   10 s, 223 stood within 9 yd of his spot, each still alive about 7 s
   after the melee beast died. Decision 168 built.
3. Kite a chasing beast, 21 (2/1/1, 6/6/5): 44 of 165 kites caught, slot 8
   33 of 71. Decision 175 built.
4. Blood Nova spread, 17 (4/4/3, 2/1/3): of 41 shared Novas, trap walks 14,
   kites 12, melee off the stack 9, other 6. Decision 169 built for the
   trap walks.
5. Covers over 50 in Frenzy, 14 (25H 3/7/4): a long Frenzy outlasts the
   three covers; capacity.
6. Stuns and slows, 1 (25H A, icch25): a death knight's Chains of Ice duty
   cast 5 of 7; not root-caused.
7. Tricks each wave 60, Frost Trap each wave 59: round 6's reader lines on
   a build without them; the baseline.

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, every stand parked in all 300.
- R1 Army of the Dead 10 to 4.5 s before the pull (decision 102,
  `dbs.army`): works in all 300; ghouls drew the first wave in 0.2 s on
  `f094c7a60`.
- R1 Demonic Circle on each slot warlock's slot from the intro on (decision
  69, `dbs.circle`): works in all 300.
- R1 Frost Trap per side before every wave (decision 68, `dbs.trap`): laid
  every wave in all 300; walks 9 to 2 s before the wave shared 14 Novas on
  `852104884`, retimed in R6.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): a kite caught in 10, 14, 24, 21, then
  21 pulls; Nitro only inside kites.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon, n/a.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works in all 300; the rogue draws its beast.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes, so lust casts in Frenzy: works in all 240 since.
- R3 slot 11 dropped, its holder stacks (decision 138): works, every slot
  in sight and Shadowfury pass in all 180.
- R3 hunters on slots 4 and 5 (decision 140): Nova spread fails 18, 21,
  then 17; the shares moved to trap walks, kites and the melee.
- R3 stack ranged on the melee beast, melee only on a held beast
  (decision 139, `dbs.held`): works, melee wait passes in all 180; held
  front beasts die slower (beasts die at once 10, 38, 48, 42).
- R3 beast taunt keeps the swap reserve in Scent windows; Righteous
  Defense, Death Grip or Mocking Blow for the rest (decision 147): works,
  rune swap passes in all 180.
- R3 Mark plan by spell range (40 yd, Beacon 60), never a healer's own
  Mark: works, passes in all 180.
- R4 DPS bots pick nothing on him while the opener holds them
  (`IccDbsTargetAction`): works, his first swing on a tank in all 120.
- R4 Starfall blocked under the area hold (`icc dbs starfall hold`): works,
  no Starfall cast in 120.
- R5 setting a kite slot breaks the kiter's cast (`SetKite`): works, kites
  begun casting move after 0.44 s (0.88 s before, 0.33 s free).
- R6 the stun rogue's Tricks of the Trade on the free tank in each wave's
  first 5 s, its class Tricks blocked while he is live (decision 166,
  `dbs.tricks`): not yet pulled.
- R6 melee and stack ranged on the front beast once the melee beast dies
  (decision 168, `dbs.target` `front`): not yet pulled.
- R6 Frost Trap right after the last Blood Nova before each wave (decision
  169): not yet pulled.
- R6 a kite starts within 22 yd once the best slot's lead on foot drops
  under 0.75 s, the same rule on arrival (decision 175): not yet pulled.

**Rejected.**

- Frost Trap before the pull (decision 68's first trap): an untriggered trap
  lasts the spell's 30 s and the first wave comes 30 s after the pull, so it
  is gone by then; the first trap goes down before the first wave instead.
- Earthbind Totem at the spawn: it drops at the shaman's feet, inside his
  Blood Nova spread for its whole life.
- Divine Intervention on marks 4 and 5: kept out by decision 63.
- Slot 11 west of the door: 9.2 yd of causeway lie between the door
  (x -469.62) and slot 10, short of the 13.5 yd spacing.
- The beast taunt free of its swap reserve in Scent windows: on `f6aff54e5`
  tanks took 7 of 50 scented beasts loose on a player, and swaps came late.
- Blocking the first pick in the shared opener (`RaidOpener.cpp:279-280`):
  that pick lets melee walk in on every boss using it.

**User answers in force.** 30 (every difficulty unless the mechanic is
heroic only), 61 (guide comps, five healers at 25), 63 (no Divine
Intervention on marks), 68 (Frost Trap at the spawn), 69 (kiting with Blink
and Demonic Circle), 70 (spread spots before the pull), 102 (Army about 10 s
before the pull, from the intro's timers), 103 (rogue Kidney Shot backup to
Hammer of Justice), 114 (Nitro Boosts only where the run decides a death),
121 (balance druid Typhoon on a chasing beast), 125 (premade talents stay),
131 (every mechanic in every pull: a passing size's misses get fixed too),
138 (drop slot 11), 139 (stack ranged on the melee beast, melee once it is
stunned or tanked), 140 (hunters on slots 4 and 5; trap stands 12.75 yd
clear of slots 2 and 3 only if shares remain), 147 (the main taunt stays
ready for the swap in Scent windows too, a second taunt for the rest), 166
(the stun rogue's Tricks on the free tank at each wave, its stun kept), 168
(melee and stack ranged on a held beast within 9 yd of his spot once the
melee beast dies), 169 (each Frost Trap right after the last Blood Nova
before the wave), 175 (a kite starts once the best slot's lead drops under
0.75 s with the beast within 22 yd). 167 (back spawns accepted) is built
only once 166 and 168 have pulled.

**Done call.** 25N done on `f094c7a60`, `f6aff54e5`, `f12edcb70`,
`5d8570dba` and `852104884`; 25H passes the done rule on `f12edcb70`,
`5d8570dba` (30 of 30 clean) and `852104884` (29 of 30). Neither polished.

**Open questions.** None. Earlier rounds' questions are all answered
(history; decisions 125, 138, 139, 140, 147, 166-169, 175).

## Round 6 (build `852104884`)

**Read.** `w150-deathbringer-saurfang-25n-job11.md` and
`w150-deathbringer-saurfang-25h-job12.md` (30 pulls each); all 60 traces
through `--guide` (old and round 6 reader), `--beasthits` and `--kites`;
the icch12 and icch17 deaths; scratch scripts for kite starts (cast or
free, first move, caught, by slot), slow beasts by spot and by the melee
beast's death, Nova shares by cause, Nova cast gaps, the first Nova before
each wave, Tricks casts' targets, Starfall casts.

**Deaths by mechanic.** 25N none. 25H: Mark of the Fallen Champion 3 and
the berserk. icch12 (C): Marks at 1:28, 2:37, 3:22, 4:40 and 5:52 (75
beast hits fed his Blood Power); marked healers Ichmba (paladin, Divine
Protection at 4:18, healthstone at 4:33) and Ichmaf died at 4:35-4:36 in
Frenzy, healing him 40%; berserk at 6:00, wipe at 6:30, 31 deaths. icch17
(B): marked healer Ichrae at 4:57, the kill the same second. Capacity in a
long heroic Frenzy plus early Marks.

**Guide fails** (25N A/B/C, 25H A/B/C): nobody hit by a beast 10/10/9,
10/10/10; beasts die at once 4/3/5, 10/10/10; kite a chasing beast 2/1/1,
6/6/5; Blood Nova spread 4/4/3, 2/1/3; covers over 50 in Frenzy 0/0/0,
3/7/4; stuns and slows 0/0/0, 1/0/0. Round 6's reader adds Tricks each
wave (fails 60) and a Nova-timed Frost Trap each wave (fails 59).

**Root causes.**

- Stun rogue hits (315, the top rule): its own hits make it its beast's
  target until the Kidney Shot lands and again after. Its Tricks went
  mostly to the strongest melee damage dealer (the generic rogue strategy
  on cooldown) or the tank holding him; only 65 of 362 waves got one on
  the free tank in their first 5 s, by chance, and those waves took 0.31
  stun rule hits each against 0.99 in the rest.
- Melee on him at the spawn (death knights 74): back spawns, decision 167.
- Slow beasts: 323 of 1810 lived past 10 s; 223 stood within 9 yd of his
  spot at 6 s, all still alive when the melee beast died (3.5 s into the
  wave, median) and for 7.3 s after. Melee then hit only a beast in their
  reach, the stack ranged
  the beast nearest them, leaving the front beast to the slot ranged.
- Nova shares (41 of 649 Novas): trap walks out 7 and back 7, the walk
  9-2 s before the wave falling on a Nova; kites 12; melee off the stack 9;
  other 6. Nova cast gaps 20.0-25.2 s, so a walk right after a landing
  shares none.
- Kites from the corners: slot 8 71 kites, 33 caught; slot 6 24, 8; the
  hunters on 4 21, 1 and on 5 32, 2. The 12 yd start leaves every slot
  past a beast coming from his side.
- Covers: capacity, as before. Stuns and slows (icch25): one death knight
  Chains of Ice duty cast 5 of 7, not root-caused.

**Changes.**

- Tricks (166): `UpdateTricks` holds `dbs.tricks` (stun rogue → nearest
  tank within 20 yd not his victim) in each wave's first 5 s while Tricks
  is ready; `IccDbsTricksAction` on `RaidRedirectThreatAction` at
  `ACTION_RAID + 5.25`; `icc dbs tricks hold` blocks the class Tricks
  nodes for that rogue while he is live.
- Front beast (168): `SaurfangTargets.cpp`: once the melee beast of this
  wave is dead, melee and stack ranged take the held beast within 9 yd of
  his spot lowest in health (`front`).
- Traps (169): the tick tracks his Nova cast (`TrackNova`); the trap window
  opens when a Nova lands 28 s or less before the wave is due and closes
  15 s later or 2 s before the wave.
- Kites (175): `SaurfangKite.cpp` starts a kite within 22 yd once the best
  slot's lead on foot drops under 0.75 s, and applies the same rule on
  arrival. The lead counts no Blink: a ready one keeps every lead over 2 s
  (review fix, else no mage kites).
- Reader: `--guide` gains Tricks each wave (the stun holder's Tricks on a
  tank not holding him within 5 s of the wave); Frost Trap each wave needs
  the trap within 16 s after a Nova landing (his cast plus its 1 s); two
  tests. Shared code: none.

**Next window should show** (25N and 25H, every pool):

- Tricks each wave passing in every pull with a bot rogue; stun rule beast
  hits well under 315.
- Frost Trap each wave passing in every pull; no trap walk among the Nova
  shares (14 now).
- Beasts die at once failing fewer than 42 pulls, with `front` in
  `dbs.target`; watch reach hits from melee on the front beast.
- Kites starting at 12-22 yd, more kites than 165, fewer caught than 44,
  slot 8 under 33; mages still kiting (24 kites, 4 Blinks now).
- Clean 30 of 30 at both sizes; kill times no slower than 3:35-3:55 (25N)
  and 4:42-5:12 (25H); every line passing now still passing.

**Previous fix verdict** (round 5, the kite cast break; 25N A/B/C, 25H
A/B/C): works. Kites begun casting moved after 0.44 s on average (0.88 s
before) against 0.33 s free; 25N 2 of 9 caught, 25H 17 of 37 (26 of 56
before). Kite a chasing beast still fails 2/1/1, 6/6/5 (1/2/3, 4/3/8
before): the corner kites, decision 175.
