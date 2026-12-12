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
taunts at once. Boiling Blood on 3 players every 15-20 s. Blood Nova every
20-25 s hits everyone within 12 yd of a ranged victim: 10 slots 13.5 yd
apart. Blood Beasts from 30 s after the pull, every 40 s, 5 at 25, 8 yd/s,
-95% area damage, each opening on a random player and drawn by heal threat;
on heroic Scent of Blood 10 s after each wave slows the raid 80% and gives
the beasts +300% damage. Frenzy at 30%. Berserk 8 min (6 min heroic). 25H
kills land 4:43-5:11, so one marked death (+20%) there can still turn a
kill into the berserk.

**Status.** `5d8570dba` (60 pulls): both sizes pass the done rule, 30 of 30
clean. 25N kills 3:38-4:00 after the pull, no deaths. 25H kills 4:43-5:11,
one death (icch17, a warrior tank holding him in Frenzy with no button
ready). Not polished: five `--guide` lines fail somewhere. Round 5 (the
kite cast break) is not pulled yet.

**Open failures** (pulls failing a `--guide` line on `5d8570dba`; 25N
A/B/C, 25H A/B/C):

1. Nobody hit by a beast, 57 (7/10/10, 10/10/10). By rule (25N / 25H):
   rogue stun 121 / 188, melee on him 60 / 68 (all but 3 at the spawn),
   stack kill 40 / 74, melee reach 19 / 51, slot kill 13 / 52 (kites),
   melee beast 5 / 18. Reach hits are feral druids, rogues and enhancement
   shamans on a held beast, 5-10 s into a wave. Questions 1-3.
2. Beasts die at once, 48 (9/4/6, 10/10/9), from 10 and 38 on the two
   builds before: of 340 beasts alive past 10 s, 213 stood within 9 yd of
   his spot at 6 s. Question 3.
3. Kite a chasing beast, 21 (1/2/3, 4/3/8): 47 of 163 kites caught. Kites
   begun mid-cast moved after 0.88 s on average (round 5 fix); kites begun
   with every slot behind the beast, mostly slots 8 and 6, were caught in 45
   of 96, those begun with a lead in 2 of 67. Question 5.
4. Blood Nova spread, 21 (4/6/4, 3/3/1): of 38 shared Novas, 16 trap walks
   (6 of them walking back), 11 kites or kite walks back, 11 melee off the
   stack near a slot holder. Questions 2, 4 and 5.
5. Covers over 50 in Frenzy, 7 (25H 1/5/1): capacity, not a bug.

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, every stand parked in all 240.
- R1 Army of the Dead 10 to 4.5 s before the pull (decision 102,
  `dbs.army`): works in all 240; ghouls drew the first wave in 0.2 s on
  `f094c7a60`.
- R1 Demonic Circle on each slot warlock's slot from the intro on (decision
  69, `dbs.circle`): works in all 240.
- R1 Frost Trap per side 9 to 2 s before every wave (decision 68,
  `dbs.trap`): works, every wave in all 240; trap walks share Novas.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): a kite caught in 10, 14, 24, then 21
  pulls; Nitro only inside kites.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon, n/a.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works in all 240; the rogue draws its beast.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes, so lust casts in Frenzy: works in all 180 since.
- R3 slot 11 dropped, its holder stacks (decision 138): works, every slot
  in sight and Shadowfury pass in all 120.
- R3 hunters on slots 4 and 5 (decision 140): Nova spread still fails 18,
  then 21; the shares moved to the melee and trap walks.
- R3 stack ranged on the melee beast, melee only on a held beast
  (decision 139, `dbs.held`): works, melee wait passes in all 120; held
  front beasts die slower (beasts die at once 10, 38, 48).
- R3 beast taunt keeps the swap reserve in Scent windows; Righteous
  Defense, Death Grip or Mocking Blow for the rest (decision 147): works,
  rune swap passes in all 120.
- R3 Mark plan by spell range (40 yd, Beacon 60), never a healer's own
  Mark: works, passes in all 120.
- R4 DPS bots pick nothing on him while the opener holds them
  (`IccDbsTargetAction`): works, his first swing on a tank in all 60, no
  death at 0:00.
- R4 Starfall blocked under the area hold (`icc dbs starfall hold`): works,
  no Starfall cast in 60.
- R5 setting a kite slot breaks the kiter's cast (`SetKite`): not yet
  pulled.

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
ready for the swap in Scent windows too, a second taunt for the rest).

**Done call.** 25N done on `f094c7a60`, `f6aff54e5`, `f12edcb70` and
`5d8570dba`; 25H passes the done rule on `f12edcb70` and `5d8570dba` (30 of
30 clean). Neither polished.

**Open questions** (recommendations in round 4 for 1-4, round 5 for 5): 1
the stun rogue draws its beast (Tricks of the Trade on the free tank), 2 the
stack and melee at the back spawns, 3 melee and stack on the held front
beast, 4 trap walks under the Blood Nova count, 5 kites from the corner
slots start behind the beast. Earlier rounds' questions are all answered
(history; decisions 125, 138, 139, 140, 147).

## Round 5 (build `5d8570dba`)

**Read.** `w149-deathbringer-saurfang-25n-job11.md` and
`w149-deathbringer-saurfang-25h-job12.md` (30 pulls each); all 60 traces
through `--guide`, `--beasthits` and `--kites`, icch17 through `--swaps`,
`--defensives` and `postmortem.py --death`; scratch scripts for each kite's
start (cast, first move, the picked slot's lead), the lead over the 4 s
before each kite, the kite start rule replayed at other distances, reach
hits by class, slow beasts by spot, Nova shares by stand, Starfall casts.

**Deaths by mechanic.** 25N none. 25H one: icch17 Ichraa (warrior tank,
B), his melee at 3:43, 11 s into Frenzy, holding him since the 3:32 swap
with Last Stand (0:51) and Shield Wall (2:28) spent, the ladder offering
nothing; the known gap that keeps no major for Frenzy.

**Guide fails** (25N A/B/C, 25H A/B/C): nobody hit by a beast 7/10/10,
10/10/10; beasts die at once 9/4/6, 10/10/9; kite a chasing beast 1/2/3,
4/3/8; Blood Nova spread 4/6/4, 3/3/1; covers over 50 in Frenzy 0/0/0,
1/5/1. Every other line passes in all 60.

**Root causes.**

- Kites begun mid-cast: the tick sets `dbs.kite`, but a bot mid-cast runs no
  action (`UpdateAIInternal` yields while its spell prepares,
  `PlayerbotAI.cpp:336-419`), so `IccDbsStandAction`'s cast break
  (`SaurfangActions.cpp:244-245`) waited out the cast. 56 of 163 kites began
  in a cast (Lightning Bolt 21, Arcane Blast 12, Steady Shot 11, Lava Burst
  4, Mind Blast 3, others 5): first move after 0.88 s on average against
  0.24 s free and 0.32 s in a channel, which the stand action breaks; 26 of
  56 caught, often the moment the cast ended. icch16 Ichqag: kite 2:39.286,
  Arcane Blast from 2:39.152, first move 2:40.740, hit 2:40.755 (12.9k,
  Scent).
- Kites from the corners: slot 8 had 83 kites, 35 caught; slot 6 15, 9;
  hunters on 4 and 5 53, 2 (both mid-cast). At the 12 yd start every slot's
  lead (the beast's time to it at 8 yd/s minus the kiter's at 7) was -0.1 to
  -0.4 s: from slot 8 every slot lies past a beast coming from his side. The
  lead crossed 0 at 15-19 yd (icch16 Ichqao 1:58.182: +0.23 s at 22 yd,
  -0.39 s at 11 yd, hit 0.49 s in). Of 51 kites begun free with a lead, none
  was caught. A start at 20-24 yd once the lead drops under 0.5-0.75 s,
  replayed on these traces, gives 300-390 kites instead of 162, the extra
  ones on beasts that never came within 12 yd: a tactic trade, question 5.
- Beasts dying slowly: 340 lived past 10 s, 213 within 9 yd of his spot at
  6 s, where only ranged reach them. Question 3.
- Reach hits (70): feral druids 30, rogues 18, enhancement shamans 11, 46
  of them 5-10 s into a wave: melee on a held beast in reach draw it onto
  themselves. Part of question 3 (who hits held front beasts).
- Nova shares (38): trap walks 10 on the duty and 6 walking back past slot 2
  or the stack at 8-12 yd from him; kites 5 and kite walks back 6; melee off
  the stack near a slot holder 11 (the rogue on its beast, melee on a back
  beast). Questions 2, 4, 5.
- Covers: `raid covers` passes in all 60; a long Frenzy above 50 outlasts
  the three covers' runs. Capacity.

**Changes.** `SaurfangKite.cpp`: `SetKite` sets the kite slot and, when the
kiter's cast pins it (`IsMovementPreventedByCasting`), requests a spell
interrupt on its AI, for a new kite and each repick. Reader: `--kites`
appends each kite's start (the kiter's stand, a beast on it, the spell it
was casting, its first move); one test. Shared code: none.

**Next window should show** (25N and 25H, every pool):

- In `--kites`, a kite begun casting moves within 0.5 s, like a free one.
- Fewer than 47 of about 160 kites caught, none begun with a lead; `kite a
  chasing beast` failing fewer than 21 pulls (the corner kites stay,
  question 5).
- Clean 30 of 30 at both sizes; kill times no slower than 3:38-4:00 (25N)
  and 4:43-5:11 (25H); every line passing now still passing.

**Previous fix verdict** (round 4, per composition 25N A/B/C, 25H A/B/C):
the opener pick hold works: his first swing lands on a tank in 10/10/10,
10/10/10 (20 failing pulls and 3 deaths at 0:00 before). The Starfall hold
works: no Starfall cast in 60 (1828 hits on beasts in 40 pulls before); 56
beast hits on non-tank druids in all. Mark plan, Hand of Protection and raid
covers pass in all 60 with the round 4 reader.

**Question 5** (plan change; recommended answer first): slot 8, a corner,
draws the far beast across the room (decision: ranged on the furthest beast)
and starts its kite at 12 yd, when every slot it can run to lies past the
beast, so 35 of its 83 kites were caught, against 2 of 53 for the hunters on
4 and 5. Recommend starting a kite once the best slot's lead drops under
0.75 s with the beast within 22 yd: kites start ahead, but about twice as
many run, mostly from slots 6 and 8, each a few seconds off the slot's
casts. Else the corner slots' kill duty takes the nearest beast, or accept
(no deaths, 1-3 hits a caught kite).
