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

## Round 2 (build `f094c7a60`)

**Read.** `w146-deathbringer-saurfang-25n-job1.md` (25N, 30 pulls) and
`w146-deathbringer-saurfang-25h-job2.md` (25H, 30 pulls); all 60 traces
through `--guide`, then scratch scripts per failing line (now `--sight`,
`--beasthits` and the guide rules below); `--marks` on every pull with a
death.

**Deaths by pull.** 25N, slot 11's holder: iccn2 (3:26), iccn4 (1:56,
marked), iccn8 (4:10), iccn14 (3:57), iccn17 (4:06), iccn20 (1:22, then the
next holder marked at 3:12), iccn23 (1:41), iccn26 (1:54), iccn29 (3:56);
iccn15 the slot 7 paladin, marked (3:19). 25H wipes, each the berserk after
a marked death on slot 11: icch2 (B, 4:25, an unmarked one at 3:54 first),
icch3 (C, 2:53), icch13 (A, 3:44), icch17 (B, 2:23), icch23 (B, 3:14),
icch26 (B, 5:33, an unmarked one at 1:12 first). 25H kills with a death,
slot 11 unmarked: icch5 (1:01), icch11 (2:32), icch14 (4:20).

**Slot 11 is blind.** By slot, casts aimed at another unit a minute held:
slot 11 0-0.4 in every pull, the others 16.8 or more; heals taken from
others: slot 11 median 0.7 a minute, the others 28.6. The door (GO 201825,
x -469.62) shuts when he reaches his spot, between slot 11 (x -465.35) and
the raid. A new spot is a plan change and navprobe needs the server:
question 5.

**Lust never cast (60/60).** Heroism and Bloodlust read as area spells
(`IsRaidAreaDamage`), so `icc dbs area damage` zeroed them on every non-tank
shaman. Other ICC bosses lust fine, so the hold is Saurfang's own. Fix: a
`CastBuffSpellAction` passes unless it summons or hits several targets, so
Magma Totem, Blade Flurry and Sweeping Strikes stay held; Army stays held by
its own block.

**Reader rules that were wrong.**

- Demonic Circle: slot warlocks had theirs 80 of 80; stack warlocks never
  do, since only slot holders kite. The rule now judges slot warlocks only.
- Control: casts land within 0.45 s of a duty (399 of 402 in 0.3 s); the
  misses were duties released inside 0.5 s with their need (beast held, on a
  tank, a ghoul or a pet). Only duties held 0.5 s or cast are judged: 52
  FAILs to 1.
- Rune swap: in 10 swaps he was already on the other tank with no taunt.
  A swap now counts once his target is another tank within 2 s.

**Beast hits, Nova shares, swaps.** Counted and traced to their stands
(open failures 3, 4, 9); each needs a new assignment or position, so they
are questions 6-8. Kites, slow beast kills, covers and the single misses
are not root-caused yet.

**Changes.** `SaurfangMultipliers.cpp` (lust). Reader: `--sight` and
`--beasthits` sections, an `every slot in sight` guide line, the Circle,
control and swap rules above, `--summary` as `--marks`; five tests. Shared
code: none (read `RaidSplash`, `RaidCombatHelpers`).

**Next window should show** (25N and 25H, every pool):

- `lust in Frenzy` passing: Heroism or Bloodlust once he is in Frenzy with
  no beast up, every pull.
- `Demonic Circle down`, `stuns and slows on beasts` and `rune swap at
  once` passing but for the Scent-window swaps; `every slot in sight` still
  FAIL on slot 11 until question 5 is answered.
- 25H faster kills than 5:08-5:48, and still every older line passing.

**Previous fix verdict.** Round 1 worked where it could be judged: opening
25 of 25 parked, Army leads 9.5-10.2 s, Frost Trap and the rogue on every
wave of all 60, circles down on every slot warlock, Nitro only on kites.
Kites caught in 10 pulls; Typhoon idle as decided.

## Round 3 (build `f6aff54e5`)

**Read.** `w147-deathbringer-saurfang-25n-job11.md` (25N, 30 pulls) and
`w147-deathbringer-saurfang-25h-job12.md` (25H, 30 pulls); all 60 traces
through `--guide` with the old and new reader, `--beasthits`, `--marks`,
`--taunts`; scratch scripts for death stands, Mark positions and heals,
Nova shares, Shadowfury waves and Scent windows.

**Deaths by mechanic.** 25N: Boiling Blood 11 (9 pulls), Mark 5 (3), Blood
Nova 2. 25H: his swings after the berserk 141, Mark 54, Boiling Blood 14,
Blood Nova 7, Rune of Blood 2.

**Deaths by pull.** 25N, all on slot 11: one unmarked in iccn2, iccn5,
iccn8, iccn11, iccn14, iccn17, iccn23, iccn26, iccn29 (0:49-2:14); marked
in iccn13 (3:16), iccn19 (2:45, then the next holder), iccn9 (four, two
marked). 25H wipes: icch1 (A, the bait paladin on its own Mark, 5:07),
icch13, icch19, icch28 (A, marked on slot 11 at 2:47-3:41), icch5, icch14,
icch26 (B, unmarked on slot 11 first, then marked at 2:54-4:53). 25H kills
with a death: slot 11 in icch11, icch20, icch23, icch29, icch21 (marked);
icch6 the bait paladin on its own Mark (5:04); icch7 a melee at 0:00.

**Root causes.**

- Slot 11: blind behind the door (round 2). Dropped (`SaurfangCommon.h`
  slots); the stack keeps stand id 12, which the reader reads.
- Mark plan: `PlannedHealer` and `LeastLoadedHealer` used the 38.5 yd
  `HealDistance`, but heals reach 40 yd and Beacon 60, so the bait on slot 7
  lost Marks on slots 4 and 8 (38.8-39.2 yd) and 10. The plan also gave
  the bait its own Mark (iccn23, icch1, icch6, icch9, icch18, icch21); in
  icch1 and icch6 it died healing itself through the Frenzy splash.
- Beast hits: stack ranged ran their kill duty on far beasts, drawing them
  onto the stack beside the back spawns; melee hit the rooted back beast
  before a stun or tank had it, so its first threat went to them.
- Nova shares: the north trap hunter came from slot 6, past 1 and 2.
- Scent windows (25H): 50 beasts loose on a player, 7 taken by a tank, 43
  never; 16 hits on non-tanks there, about 128k. Tank pairs: A paladin and
  death knight, B warrior and bear druid, C paladin and bear druid.
- Reader rules that were wrong: Shadowfury, melee beast and rogue stun
  judged waves in the last 5 s of a pull (6 of 9 Shadowfury FAILs, icch15);
  bait judged waves after the bait paladin died (icch1); the Mark plan's top
  healer is now the lowest-guid holy paladin, and a healer's own Mark is
  exempt from the share check.

**Changes.** `SaurfangCommon.h` (10 slots, stack id 12), `SaurfangTick.cpp`
(healer slots 1, 3, 2, 10; hunters 4 and 5), `SaurfangState.h` and
`SaurfangTargets.cpp` (`dbs.held` latch, stack ranged on the melee beast or
the nearest within 32 yd, melee only on held beasts), `SaurfangTanks.h/.cpp`,
`SaurfangActions.cpp`, `SaurfangTriggers.cpp` (`GetDbsBeastTaunt`: swap
reserve always, else Righteous Defense on the victim, Death Grip or Mocking
Blow, reach by `IsInSpellReach`, since `CanCastSpell` passes an
out-of-range target), `SaurfangMarks.cpp` (reach 40 / Beacon 60 with sight,
never its own Mark, direct heals within 40). Reader: the rules above, a
`melee wait for held beasts` guide line read off melee casts (`dmg` rows log
only damage players take), `--taunts`; five tests.
Shared code: none.

**Next window should show** (25N and 25H, every pool):

- `every slot in sight` and `Shadowfury each wave` passing in all 60; no
  death on a dropped slot; 25H clean 8 or more of 10 in A and B.
- `nobody hit by a beast` far below the stack kill counts above, and
  `melee wait for held beasts` passing.
- `Mark healing plan` failing far under 28, no healer on its own Mark.
- `rune swap at once` passing on 25H; `--taunts` showing Righteous Defense,
  Death Grip or Mocking Blow and more scented beasts taken than 7 of 50.
- `Blood Nova spread` failing under 18; `beasts die at once` no worse
  than 10.

**Previous fix verdict.** Round 2's lust works: `lust in Frenzy` passes
10 of 10 in every composition at 25N and 25H.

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
(no deaths, 1-3 hits a caught kite). Answered: plan decision 175, to build.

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
