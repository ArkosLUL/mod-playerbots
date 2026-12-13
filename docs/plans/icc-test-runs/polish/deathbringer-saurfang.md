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
the pull, every 40 s, 5 at 25, 7 yd out at 0°, ±90° and ±135° of his
facing, rooted 1.5 s, 8 yd/s, -95% area damage, each opening on a random
player (swinging at once if in reach) and drawn by threat; on heroic Scent
of Blood 10 s after each wave slows the raid 80% and gives the beasts +300%
damage. Frenzy at 30%. Berserk 8 min (6 min heroic). 25H kills land
4:42-5:29, so two marked deaths (+40%) there turn a kill into the berserk.

**Status.** `347e9b710` (60 pulls): both sizes pass the done rule, 30 of 30
clean each, no deaths. 25N kills 3:39-4:02, 25H 4:47-5:29 (medians 3:48 and
5:04, against 3:42-3:44 and 4:55-4:56 on the two builds before; one build,
no regression call). Not polished: eight `--guide` lines fail somewhere.
Round 7 is not pulled yet.

**Open failures** (pulls failing a `--guide` line on `347e9b710`; 25N
A/B/C, 25H A/B/C):

1. Nobody hit by a beast, 30 (4/5/3, 8/6/4; 59 before): 343 non-tank hits
   (748 before), 235 within 2.5 s of the spawn, all before the wave's
   Shadowfury, which landed 1.5 s in. 160 came from the two back spawns, 65
   of them within 0.25 s (the opener on a player in reach). R7 fix.
2. Beasts die at once, 27 (1/0/0, 8/8/10; 42 before): the 25H front beast
   dies last, out of reach of slots 6-9, melee killing held beasts one by
   one, rogues and ferals on him. Question 1.
3. Blood Nova spread, 17 (2/3/4, 1/4/3): 43 shared of 647; kiters on
   another slot 10, kiters walking back 19, melee within 12 yd of the
   victim 14, trap walks 0. Not yet root-caused to a fix.
4. Covers over 50 in Frenzy, 10 (25H 2/6/2): a long Frenzy outlasts the
   three covers; capacity.
5. Kite a chasing beast, 2 (iccn10 A, icch5 B): 13 of about 294 kites
   caught; mage kites from slot 6 caught after Blink, not root-caused.
6. Shadowfury each wave (iccn11 B), Tricks each wave (icch22 A), Frost Trap
   each wave (icch21 C), one pull each: R7 fixes.

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, every stand parked in all 360.
- R1 Army of the Dead 10 to 4.5 s before the pull (decision 102,
  `dbs.army`): works in all 360.
- R1 Demonic Circle on each slot warlock's slot from the intro on (decision
  69, `dbs.circle`): works in all 360.
- R1 Frost Trap per side before every wave (decision 68, `dbs.trap`): laid
  every wave in 359 of the last 360; timed by R6, window widened by R7.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): a kite caught in 10, 14, 24, 21, 21,
  then 2 pulls; Nitro only inside kites.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon, n/a.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works in all 360.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes, so lust casts in Frenzy: works in all 300 since.
- R3 slot 11 dropped, its holder stacks (decision 138): works, every slot
  in sight in all 240.
- R3 hunters on slots 4 and 5 (decision 140): Nova spread fails 18, 21, 17,
  17; the shares moved to kiters and the melee.
- R3 stack ranged on the melee beast, melee only on a held beast
  (decision 139, `dbs.held`): works, melee wait passes in all 240.
- R3 beast taunt keeps the swap reserve in Scent windows; Righteous
  Defense, Death Grip or Mocking Blow for the rest (decision 147): works,
  rune swap passes in all 240.
- R3 Mark plan by spell range (40 yd, Beacon 60), never a healer's own
  Mark: works in all 240.
- R4 DPS bots pick nothing on him while the opener holds them
  (`IccDbsTargetAction`): works, his first swing on a tank in all 180.
- R4 Starfall blocked under the area hold (`icc dbs starfall hold`): works,
  no Starfall cast in 120.
- R5 setting a kite slot breaks the kiter's cast (`SetKite`): works, kites
  begun casting move after 0.44 s (0.88 s before, 0.33 s free).
- R6 the stun rogue's Tricks on the free tank in each wave's first 5 s, its
  class Tricks blocked while he is live (decision 166, `dbs.tricks`):
  works, 59 of 60; stun rule hits 315 to 60.
- R6 melee and stack ranged on the front beast once the melee beast dies
  (decision 168, `dbs.target` `front`): works partly, beasts die at once
  fails 42 to 27, still 26 of 30 at 25H.
- R6 Frost Trap right after the last Blood Nova before each wave (decision
  169): works, trap walk Nova shares 14 to 0.
- R6 a kite starts within 22 yd once the best slot's lead on foot drops
  under 0.75 s, the same rule on arrival (decision 175): works, kite fails
  21 to 2 pulls.
- R7 Shadowfury duty open from the wave's start to 4 s, the holder's cast
  in progress broken (`dbs.shadowfury`): not yet pulled.
- R7 Tricks only on a tank not holding him at the cast: not yet pulled.
- R7 the trap window opens on a Nova landing 29.7 s or less before the
  wave (28 s before): not yet pulled.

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
(the stun rogue's Tricks on the free tank at each wave, its stun kept), 167
(the stack and the melee on him stay within reach of the back spawns), 168
(melee and stack ranged on a held beast within 9 yd of his spot once the
melee beast dies), 169 (each Frost Trap right after the last Blood Nova
before the wave), 175 (a kite starts once the best slot's lead drops under
0.75 s with the beast within 22 yd). 167 revisited in R7: no position
change built, since the back-spawn beasts cost few kites and their hits
come mostly before the late Shadowfury R7 fixes; reopen it if spawn hits
after the Shadowfury still fail nobody hit by a beast.

**Done call.** 25N done on `f094c7a60`, `f6aff54e5`, `f12edcb70`,
`5d8570dba`, `852104884` and `347e9b710`; 25H passes the done rule on
`f12edcb70`, `5d8570dba`, `852104884` (29 of 30) and `347e9b710` (30 of
30). Neither polished.

**Open questions.** Question 1 of round 7 (beasts die at once on heroic).

## Round 7 (build `347e9b710`)

**Read.** `w151-deathbringer-saurfang-25n-job11.md` and
`w151-deathbringer-saurfang-25h-job12.md` (30 pulls each); all 60 traces
through `--guide`, `--beasthits` and `--kites`, the 60 `852104884` traces
again for comparison; scratch scripts for spawn hits against the wave's
Shadowfury and by spawn point (now in `--beasthits`), slow and front
beasts, wave timelines of melee targets, Nova shares by cause, and the
misses in iccn11, icch21 and icch22.

**Deaths by mechanic.** None: 30 kills of 30 at each size, no deaths.

**Guide fails** (25N A/B/C, 25H A/B/C): nobody hit by a beast 4/5/3,
8/6/4; beasts die at once 1/0/0, 8/8/10; Blood Nova spread 2/3/4, 1/4/3;
covers over 50 in Frenzy 0/0/0, 2/6/2; kite a chasing beast 1/0/0, 0/1/0;
Shadowfury each wave iccn11 (5 of 6 waves); Tricks each wave icch22 (6 of
7); Frost Trap each wave icch21 (6 of 7).

**Root causes.**

- Spawn hits, 235 of 343 non-tank hits within 2.5 s of the spawn (25N 124
  in 161 waves, 25H 219 in 215): every one before the wave's Shadowfury,
  none in the 3 s after it. The duty opened 1 s into the wave
  (`SHADOWFURY_FROM_MS`) and the warlock finished its cast in progress
  first, so the stun landed 1.5 s in (median; p10 1.1, p90 2.1 s), after
  the rooted beasts had swung at whoever stood in reach. At the spawn all
  five beasts stand 7 yd from him, inside one Shadowfury on him. Stack kill
  duty hits (69) land 0.6-0.95 s in: the stack's ranged nuke the rooted
  back beast within its reach.
- Decision 167: the back spawns gave 160 of the 343 hits, 65 within 0.25 s
  (no stun stops the opener), 34 at 0.25-0.6 s, 61 later; their beasts
  cost few kites (back right 76 kites, 0 caught; back left 8, 1 caught).
  Not built (State).
- Beasts die at once (25H): slow beasts 25N 71 to 28, 25H 252 to 158 from
  `852104884`; the 25H front beast 148 to 80 and still the last to die,
  out of reach of slots 6-9, about one ranged on it on its kill duty, melee
  killing held beasts one by one (about 2 s each, 0.5 s switches) while
  rogues and ferals stay on him (2103 bot-seconds in 25H waves). Wave
  clear 25H 11.1 to 10.6 s, 25N 9.7 to 9.0 s. Capacity under the plan.
- Nova shares (43 of 647; 25N 11 of 280, 25H 32 of 367): kiters on another
  slot 10, kiters walking back to theirs 19, melee within 12 yd of the
  victim 14, trap walks 0. Kites nearly doubled with decision 175. No fix
  this round.
- iccn11 (wave 3): no Shadowfury duty set. Control duty stuns were the
  suspected cause, but the cast rows show only Bash and Hammer of Justice
  by 1 s, three beasts unstunned 7 yd from him, and both bot warlocks had
  Shadowfury ready (area-hold vetoes): unconfirmed. Either way the duty
  is now set on the wave's first duty tick, before any control duty.
- icch22: a rune swap 0.09 s before the Tricks cast made the duty's tank
  his holder; duties refresh every 200 ms.
- icch21: a Nova landed 29.3-29.5 s before the wave was due on the bots'
  clock (cast end 240.84 s; the wave before seen at 230.23-230.38 s),
  outside the 28 s window, the next 5 s before it, 3 s before the 2 s
  cutoff; the hunters missed it.
- Kites caught (iccn10, icch5): mages from slot 6 after Blink, not
  root-caused. Covers: capacity, as before.
- Kill times: melee idle in waves 6% to 9%, more kites; one build.

**Changes.**

- `SaurfangControl.cpp`: the Shadowfury duty opens at the wave's start
  (`SHADOWFURY_FROM_MS` gone) and setting it calls the holder's
  `RequestSpellInterrupt()`, breaking its cast at its next update.
- `GetDbsTricksTank`: no Tricks on the tank holding him at the cast.
- `SaurfangTraps.cpp`: `TRAP_AFTER_NOVA_MS` 28000 to 29700 (29000 left
  icch21's Nova out; raised in review); a trap laid after a walk of at
  least 11 yd still stands 1.8 s past the wave's due time, and the beasts
  spawn 2.7 yd from it.
- Reader: `--beasthits` splits spawn hits before or after the wave's
  Shadowfury, gives its median lag, and counts them by spawn point
  (behind, beside, front); one test. Shared code: none.

**Next window should show** (25N and 25H, every pool):

- The Shadowfury within about 0.5 s of the wave (1.5 s now); Shadowfury
  each wave passing in all 60.
- Spawn hits well under 235, few after the Shadowfury; nobody hit by a
  beast failing well under 30. Watch later hits and kites: the stun ends
  about 1 s sooner.
- Tricks each wave and Frost Trap each wave passing in all 60.
- Beasts die at once failing no more than 27; clean 30 of 30 at both
  sizes; kills no slower than 3:39-4:02 (25N) and 4:47-5:29 (25H).

**Previous fix verdict** (round 6; 25N A/B/C, 25H A/B/C):

- Tricks (166) works: passes 10/10/10, 9/10/10; stun rule hits 315 to 60.
- Front beast (168) works partly: beasts die at once fails 1/0/0, 8/8/10
  (4/3/5, 10/10/10 before); melee wave time on beasts 44% to 65%.
- Trap timing (169) works: passes 10/10/10, 10/10/9; trap walk Nova shares
  14 to 0.
- Kite start (175) works: kite fails 1/0/0, 0/1/0 (2/1/1, 6/6/5 before);
  13 of about 294 kites caught (44 of 165).
- Kills came slower than round 6 asked (3:35-3:55, 4:42-5:12).

**Questions** (plan changes; recommended answer first):

Answered: plan decision 191 (Saurfang done, no more rounds; closed unbuilt).

1. On heroic the front beast, held by the off-tank in front of him, dies
   last: 26 of 30 pulls fail beasts die at once (about 85% of beasts dead
   within 10 s). Recommend rogues (the stun rogue excepted) and feral
   druids also take that beast once the melee beast dies, for one window,
   kept only if nobody hit by a beast does not worsen: their threat can
   pull held beasts off the tank (as on `5d8570dba`). Else accept.
