# Polish log: Deathbringer Saurfang (25N, 25H)

Trace slug `deathbringer-saurfang`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-deathbringer-saurfang` (stage B): preDone 0, 1, 2, the event
NPC (Muradin 37200, the pools are all Alliance) un-hidden, each pull started
from its gossip with the raid in the room, never an engage. Reader
`tools/botobs/bosses/deathbringer_saurfang.py` (`--guide` judges the guide
tactics, `--opening` the intro and his first swing, `--kites` the kites,
`--sight` each slot's sight, `--beasthits` beast hits on non-tanks,
`--taunts` tank taunts at beasts and the Scent windows), tests in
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
kills land 4:39-5:07, so one marked death (+20%) there can still turn a
kill into the berserk.

**Status.** `f12edcb70` (60 pulls): both sizes pass the done rule, 30 of 30
clean. 25N kills 3:36-4:02 after the pull, no deaths. 25H kills 4:39-5:07,
three deaths, each his first swing at the pull on a melee damage dealer
(icch8, icch10, icch16). Not polished: six `--guide` lines fail somewhere.
Round 4 (the opener pick hold, the Starfall hold) is not pulled yet.

**Open failures** (pulls failing a `--guide` line on `f12edcb70`, round 4
reader; 25N A/B/C, 25H A/B/C):

1. Nobody hit by a beast, 60. By rule (25N / 25H): rogue stun 114 / 213,
   melee on him 81 / 84, stack kill 57 / 79, melee reach 24 / 55, slot kill
   7 / 58, melee beast 2 / 16. The stun rogue takes 41% (its hits draw its
   beast); of 160 spawn hits on melee on him, 93 were heal threat (death
   knights 40 of 46 never cast at that beast) and 67 the beast's opener.
   Questions 1 and 2.
2. Beasts die at once, 38 (5/1/3, 10/9/10), up from 10. Once the melee
   beast dies (about 3.6 s), a beast held in front of him gets only ranged:
   the melee on him can't reach it, stack ranged take the beast nearest
   them. Of 284 beasts alive at 6 s, 118 sat on a tank within 9 yd of his
   spot. Question 3.
3. Kite a chasing beast, 24 (2/3/1, 7/6/5): 45 of 145 kites caught, most
   5-10 s into the wave, often with Nitro Boosts. Not root-caused.
4. First swing on a tank, 20 (4/5/2, 3/3/3): always a melee damage dealer.
   Round 4.
5. Blood Nova spread, 18 (4/3/4, 2/2/3): of 37 shared Novas, 23 melee or
   the rogue 8-13 yd from him near a slot holder, 8 the stack (7 in trap
   windows), 3 kites, 3 trap walks. Question 4.
6. Covers over 50 in Frenzy, 10 (25H 1/7/2): capacity, not a bug.

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, every stand parked in all 180.
- R1 Army of the Dead 10 to 4.5 s before the pull (decision 102,
  `dbs.army`): works in all 180; ghouls drew the first wave in 0.2 s on
  `f094c7a60`.
- R1 Demonic Circle on each slot warlock's slot from the intro on (decision
  69, `dbs.circle`): works in all 180.
- R1 Frost Trap per side 9 to 2 s before every wave (decision 68,
  `dbs.trap`): works, every wave in all 180; trap walks share Novas.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): a kite caught in 10, 14, then 24 pulls;
  Nitro only inside kites.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon, n/a.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works in all 180; the rogue draws its beast.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes, so lust casts in Frenzy: works in all 120 since.
- R3 slot 11 dropped, its holder stacks (decision 138): works, every slot
  in sight and Shadowfury pass in all 60, 25H clean 10 of 10 per pool.
- R3 hunters on slots 4 and 5 (decision 140): Nova spread still fails 18;
  the shares moved to the melee and trap walks.
- R3 stack ranged on the melee beast, melee only on a held beast
  (decision 139, `dbs.held`): works, beast hits 587 to 285 (25N) and 1103
  to 508 (25H), melee wait passes in all 60; held front beasts die slower.
- R3 beast taunt keeps the swap reserve in Scent windows; Righteous
  Defense, Death Grip or Mocking Blow for the rest (decision 147): works,
  rune swap passes in all 60; 25H scented beasts taken 20 of 112.
- R3 Mark plan by spell range (40 yd, Beacon 60), never a healer's own
  Mark: works, passes in all 60 with the round 4 reader.
- R4 DPS bots pick nothing on him while the opener holds them
  (`IccDbsTargetAction`): not yet pulled.
- R4 Starfall blocked under the area hold (`icc dbs starfall hold`): not
  yet pulled.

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

**Done call.** 25N done on `f094c7a60`, `f6aff54e5` and `f12edcb70`; 25H
passes the done rule on `f12edcb70` (30 of 30 clean). Neither polished.

**Open questions** (round 4, recommendations there): 1 the stun rogue
draws its beast, 2 the stack and melee at the back spawns, 3 melee and
stack on the held front beast, 4 trap walks under the Blood Nova count.
Earlier rounds' questions are all answered (history; decisions 125, 138,
139, 140, 147).

## Round 4 (build `f12edcb70`)

**Read.** `w148-deathbringer-saurfang-25n-job11.md` and
`w148-deathbringer-saurfang-25h-job12.md` (30 pulls each); all 60 traces
through `--guide` (old and new reader), `--beasthits`, `--taunts`,
`--kites`, `--novas`, `--kills`, `--marks`; scratch scripts for his first
swing, beast life, spawn and drawn beast hits, hits by class, Starfall
hits, Nova shares, kite timing, Blood Power at hands and covers.

**Deaths by mechanic.** 25N none. 25H: his melee at 0:00, 3, each a melee
damage dealer on a kill: icch8 (Ichiax, 60.7k), icch10 (Ichkax, 49.2k),
icch16 (Ichqar, 34.4k).

**Root causes.**

- First swing: in all 20 failing pulls his swing (0:00.089-0:00.158) hit a
  melee damage dealer parked on the stack 3.5 yd behind him, after melee
  hits on him from 27-66 ms; in all 20 a tank stood nearest (2.09 yd), so
  he opened on it and the hits took him off it. In icch8
  Ichiax's Flurry and Trauma land on him at t=29 ms, its death row at
  t=110 (60712 from him). The opener zeroes a pick of a held unit only when
  it is already the current target (`RaidOpener.cpp:279-280`), so the boss
  pick (about t=16 ms) passed and the swing landed before
  `RaidOpenerStopSwingAction` could stop it.
- Starfall: a self aura, so the area test (`IsRaidAreaDamage`) passes it;
  1828 Starfall hits on beasts in 40 pulls, and Starfall was the first
  touch in 25 of 69 drawn-beast hits on druids.
- Reader false FAILs: Mark plan in iccn7, iccn11 (the top healer marked
  itself and carries none) and icch4 (Mark 3 on slot 10, 47 yd from the
  bait on slot 7); Hand of Protection in iccn12, icch8 (the Mark reset
  Blood Power to 0 within 1 s of a hand cast at 100); raid covers in
  iccn12 (Blood Power crossed 50 at 3:43.198, kill at 3:43.333).
- Not fixed (plan changes, questions below): the stun rogue's 327 of 793
  beast hits; 93 heal-threat spawn hits on melee on him; held front beasts
  without melee; Novas during trap walks; kites caught (not root-caused).

**Changes.** `SaurfangActions.h/.cpp` (`IccDbsTargetAction::Execute`
returns false while the opener holds its pick), `SaurfangDefinition.cpp`
(`icc dbs starfall hold`, as `icc bpc starfall hold`). Reader: a
`first swing on a tank` guide line and `--opening`'s first swing; Mark plan
exempts the top healer's own Mark and a Mark out of its reach (40 yd,
Beacon 60 for a paladin carrying no earlier Mark); Hand of Protection reads
peak Blood Power within the snapshot slack; covers leave out the last 3 s
and need a Frenzy cast only when Blood Power passed 50 in Frenzy before
that. Five tests. Shared code: none.

**Next window should show** (25N and 25H, every pool):

- `first swing on a tank` passing in all 60, no death at 0:00.
- No Starfall hit on a beast; fewer druid beast hits than 69 drawn.
- `opening spots` still passing; kill times no slower than 3:36-4:02
  (25N) and 4:39-5:07 (25H); clean 30 of 30 at both sizes.
- Mark plan, Hand of Protection and raid covers passing in all 60.

**Previous fix verdict** (round 3, per pool 25N A/B/C, 25H A/B/C): slot
11 drop works, clean 10/10/10 at both sizes. Melee wait works, 60 of 60;
beast hits 89/111/85, 137/184/187, about half of round 3. Mark plan works,
60 of 60. Rune swap works, 60 of 60 (Righteous Defense 206, Death Grip 73,
Mocking Blow 40). Hunters on 4 and 5 don't fix Nova spread: 4/3/4, 2/2/3.

**Questions** (plan changes; recommended answer first):

1. The stun rogue is 41% of beast hits on non-tanks: its own hits make it
   its beast's target until the Kidney Shot lands and after it ends.
   Recommend Tricks of the Trade on the free tank at each wave (30 s
   cooldown, a wave every 40 s), keeping decision 103's stun. Else: the
   rogue only on a held beast, Kidney Shot backup only; or accept.
2. The stack and the melee on him sit within reach of the back spawns;
   only about 4.2 yd straight behind him is out of it. Recommend accept,
   and revisit once 1 and 3 have pulled.
3. Once the melee beast dies, melee and stack ranged take a held beast
   within 9 yd of his spot (the front beast on the off-tank). Recommend
   yes: it is where 118 of 284 slow beasts sat.
4. Trap walks bring both hunters inside 15 yd, leaving fewer than ten out,
   so a Nova lands on the trapper or the stack (7 of 8 stack Novas).
   Recommend laying each Frost Trap right after the last Blood Nova before
   the wave (an untriggered trap lasts 30 s, a Nova comes every 20-25 s).
   Else one trap a wave, sides alternating.
