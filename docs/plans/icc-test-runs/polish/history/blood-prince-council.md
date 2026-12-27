# Polish history: Blood Prince Council

Older rounds of [the polish log](../blood-prince-council.md), oldest first.

## Round 1 (build `71cd04ca2`)

Read: `w124-blood-prince-council-25n-job9.md`, `w124-…-25h-job10.md`; traces
`631_6` (25N C), `631_15` (25N A kill), `631_18` (25N B), `631_17` (25H A),
`631_13` (25H B), `631_14` (25H C), `_1796…` epochs. Two 25N traces fail
`--verify` on an unnamed pet guid in aura rows (recorder bug, fixed in v18):
ignored. `631_14` `--verify` 18/18; `--coverage "icc bpc"`: soak and flame
defensive never true there.

Deaths per pull (ESL = Empowered Shadow Lance, melee = Valanar and Taldaram):
25N C 31 (ESL 19, melee 10; Keleseth's tank Icndab first, ESL at 1:14 with
0 stacks); 25N A kill 23 (melee 15, ESL 7; two ranged to melee at 1:41/1:46,
the V+T tank at 3:12); 25N B 31 (ESL 14, melee 14, Flames 2; ESL on a ranged
at 0:49); 25H A 31 (melee 21, ESL 7, Prison 2; the V+T tank's lethal hit at
0:07, then healers to Taldaram); 25H B 30 (Flames 15 at 1:07, melee 9, ESL 4);
25H C 30 (ESL 13 from 1:47, Keleseth's tank first; melee 14, Prison 2).

**Picked: Empowered Shadow Lance (64).** `--lances` (new) on every pull:
Keleseth's owner at median 0 stacks (max 1, a stand-in once 2) for every
empowered lance, 16-18 lances on the tank in his first 25N phase at 40-55k. Root cause: the owner taunted
nuclei (`IccBpcNucleusAction` → `IccCastClassTaunt`). A taunt only matches the
top threat (`ThreatManager::MatchUnitThreatToHighestThreat`,
`ThreatManager.cpp:532`) for its 3 s aura; on a fresh nucleus that is a
healer's threat from healing the tank it now attacks, so the nucleus drifts to
a healer as the aura fades. Only a direct hit holds one: core
`npc_dark_nucleus::DamageTaken` (`boss_blood_prince_council.cpp:1226`) clears
its table and gives the hitter 500M. Evidence: 25N C Growl at 0:26.17,
nucleus on Icndab 0:26.26, on healer Icndad 0:29.29, Icndab's 71822 gone at
0:29.19; 25N A Dark Command 0:33.14, nucleus to healer Icnbac 0:36.26.
`--threat 38369`: nuclei sat on a tank 3-16% of their lives, on nobody
68-84%. Second, same failure: the warlock stand-in's felhunter (25N C
1:38-1:53) took nucleus 67999 from it six times and the two killed it in 15 s,
the pet sent by `GetBpcPetTarget` returning the bot's nucleus pick.

**Fix** (bug): `BloodPrincesNuclei.cpp` `GetBpcNucleusToHit` picks the first
ready damaging spell in reach (Faerie Fire (Feral) in bear form, Avenger's
Shield, Death Coil, Heroic Throw, a Judgement, Icy Touch, Exorcism) for a
tank, DK or paladin owner; the walk waits for one to be ready; probe value
`cast N` replaces `taunt N`. `GetBpcPetTarget` returns no nucleus. Same code
at 10/25, normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--lances` with the owner at 4+ stacks for most
lances and lance deaths gone outside tank deaths; `--nucleus` `cast` spans and
`full` before Keleseth's phases; `--threat 38369` mostly on a tank. Then judge
whether the Valanar+Taldaram tank still dies in his phase (Q1).

Previous fix verdict: none (first round).

## Round 2 (build `6fb528b18`)

Read: `w125-blood-prince-council-25n-job3.md`, `w125-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_179664*` by scratch scans, then
`--climb`/`--thefts` (new) on `631_140` (25N A kill), `631_100`, `631_118`
(resets), `631_62` (25H A).

Deaths by mechanic: 25N ESL 167 (19/30 pulls, median first 1:44), Taldaram
melee 65, Valanar melee 39, Flames 35, Shadow Lance 11; resets iccn2, 12, 16,
17, 23, 30. 25H ESL 273 (29/30, 1:17), Taldaram melee 244 (30/30, 0:30),
Valanar melee 207, Prison 116, Shadow Lance 25, Flames 25, Kinetic Bomb 19.
ESL per design: 25N A 9, B 82, C 76; 25H A 78, B 98, C 97. Lances landed on
the owner at median 0 stacks (3+ on at most 4% of them) in every design.

**Picked: Empowered Shadow Lance (440), r1 verdict failed.** Snapshot victim
column on every nucleus (38369): 671 changes to the owner, 409 off it to
someone else (`--thefts`). Thieves by class over a scan that counts any
one-time owner (454), with their casts at a nucleus in the 1.5 s before:
healer priests 158 (wand Shoot 5019 on 127), warlocks 61 (Immolate 47811 on
58) and their pets 61, DPS DKs 51 (Death and Decay 52212 on 48), shamans 32,
Shadowfiends 24, paladins 25 (Judgements, Consecration), rogues 8 (Blade
Flurry). Causes: the
resolver's pick never covered a bot's current target, wand or pet that stayed
on a nucleus, and DnD ticks are direct hits. Second, nuclei held only by the
owner lived a median 38-45 s (DK tank 39.5, bear 40.4) against 75 s untouched;
the review found that is any holder's rate, not the owner's own hits (see
Tried and rejected), and dropped the owner's area hold. Third,
`NearestLooseNucleus` kept a 55 yd circle round the room (`BloodPrincesNuclei.cpp`): 227 of 746 nuclei
spawned past it, all inside x > 4585, y 2716-2822.

**Bomb climb** (asked this round): 25N peaks median 39 yd, max 77; 2236 of
5927 casts at a bomb landed above the 10 yd window (25H 608 of 3831 over
15 yd). Hitters above 15 yd: priest wands 341, hunters 337 (Auto Shot), druid
Starfall 212, warlocks 202 (Corruption), pets. Causes: `GetBpcPetTarget`
returned the duty bomb at any height; shooters kept the bomb as target after
`ShotFor` dropped it; healer wands and Starfall hit any bomb.
`631_100`: Shadowfiend 38.7 yd up at 2:24, 25 units teleported at 2:32.
`631_118`: a ranged bot 23.5 yd up (gallery) at 1:28, then the wipe.

**Fix** (bugs, BPC files only): `IccBpcHandsOffMultiplier` (Spell, Attack,
Reach, PetAttack) zeroes any action whose target is a bomb that isn't the
bot's `ShotFor` or a nucleus for a non-owner; `IccBpcHandsOff` node
(ACTION_RAID + 2) clears victim, current target and Auto Shot/wand off one
and moves minions on one to the pet pick or the empowered prince, else stops
them (totems skipped). Pets hit their duty bomb only within the 5 s window
(`PetShotFor`) and never a bomb pick. `BombHeight` measures from z 361.17.
`InNucleusRoom` replaces the circle. Blocks: Starfall all, Death and Decay
for non-tanks. Reader: `--thefts`, `--climb` (bomb peaks, casts above the
window, units over 20 yd, teleports), tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--thefts` near zero; `--lances` owner at 3+
stacks for most lances; `--climb` peaks near 20 yd, nobody over 20 yd, no
teleport, no resets; ESL deaths well down in B and C. Then pick prince melee (25H V+T tank at 0:02-0:04).

Known gaps left: bear glyphed Maul and DK Heart Strike still hit a nucleus by
Keleseth; Blade Flurry and Consecration not held; Searing Totem not steered;
a DK owner walks to a nucleus only with 40 runic power.

## Round 3 (build `3a80eba9f`)

Read: `w127-blood-prince-council-25n-job3.md`, `w127-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_179665…` and, for the landing
trend, the 60 of `6fb528b18` (`_179664…`), by scratch scans; `--landings`
(new) on `631_100` and `631_113`.

Deaths: 25N Taldaram melee 76 (17/30 pulls, median first 1:41), ESL 56,
Valanar melee 55, Flames 49, Shock Vortex 3, Kinetic Bomb 3, Shadow Lance 2;
wipes iccn3, 6, 16, 23, 30. 25H Taldaram melee 272 (median first 0:20),
Valanar melee 234, ESL 143, Shadow Prison 131, Flames 49, Kinetic Bomb 35,
Shadow Lance 34; kill icch3 only.

**r2 verdict, per design.** ESL deaths 25N A 9→10, B 82→23, C 76→23; 25H
A 78→41, B 98→51, C 97→51. Owner stacks per lance: 25N median 3, 3+ on
A 50%, B 51%, C 62%; 25H median 2, 41/32/44%. Thefts 297 at 25N (Felguard
17252 197, shaman pets 28, hunter pets 23, Searing Totem 17, Blade Flurry 15)
and 135 at 25H, against 409 in all 60 before: not down. Climb fixed: no
teleport or reset, peaks over 25 yd on 4 of 303 25N and 9 of 178 25H bombs.
Side effect: landings 121 at 25N (4.0 a pull, 146 tank throws) and 89 at 25H
(3.0, 61) against 123 (64) in 60 pulls before: wands, Starfall and other
Auto Shots no longer keep a bomb up for a far duty bot.

**Picked: prince melee (637).** 25N: the Valanar and Taldaram tank dies within
about 5 s of a landing's knockback (72052) on 9-10 of his 17 deaths: `631_141`
thrown 1:30.4 and 1:37.0, dead 1:41.2; `631_102` 2:17.2/2:20.9; `631_133`
1:41.5/1:45.1; `631_98` 2:57.5/3:00.9; `631_73` 2:12.2/2:17.6; `631_130`
2:12.7/2:16.7. Healers then stand out of range of where he landed.

Why bombs land (`--landings` over all traces): the duty bot out of reach as
its window opened, 66 of 121 25N (median 47 yd, 45 hunters) and 56 of 89
25H. `AssignBombs` ranked hunters first anywhere within 60 yd
(`BloodPrincesBombs.cpp`, the shooter loop), and nothing walked a bot closer
before its window: `BombAway` only let it off its node, and generic reach
moved it once the window opened. `631_71`: hunter at (4643, 2756), bomb at
(4692, 2741) 51 yd off, walked from 2:15.2, exploded 2:17.6. In reach on the
dais, 27 (25H 12): `BombHeight` measured from z 361.17, the dais floor is
364.1, so the window opened 1.5 s late. In reach on the floor, 25 (25H 20):
see Known gaps.

25H also: the double swing, `631_87` 30.7k + 32k at 0:01.7, `631_68` 35k +
25.8k, `631_88` a paladin through Ardent Defender; a plan change, Q1.

**Second (small, independent):** CastDebuffSpellOnAttackerAction (Curse of
Agony, Corruption, Immolate …) and Blade Flurry hit non-empowered princes,
whose damage becomes threat. `631_71`: warlock CoA on Taldaram 0:17.6,
Corruption 0:23.2, Taldaram on it 0:29.2, dead 0:31.2; warlocks also on
iccn1/7/25/4 at 0:26-0:48, icch10 and icch3 at 0:25; the C rogue at 0:14 on
icch9/18/24.

**Fix** (bugs, BPC files only): Scan keeps Kinetic Bomb Target 38458
positions; `BombGround` measures a bomb over its own target (1.5 yd), else the
floor. `AssignBombs` ranks a ranged bot that reaches the bomb from where it
stands as the window opens (`WindowAcross`: 30 yd, hunters 35, less 2, with
the window height) before the class tiers. `BombApproach` replaces `BombAway`:
a ranged duty bot whose node won't reach the bomb (full reach) as the window
opens holds a node-kind stand on the line to the bomb at that reach less 2
(floor from `GetMapHeight`) until the window opens, never in an Empowered
Shock Vortex cast (review: the scatter counts it on its node) or into a
vortex; `bpc.juggle` `walk`. Block `icc bpc second target hold`:
`Family::DebuffOnAttacker` and `blade flurry`, non-tanks. Reader `--landings`
(in `--summary`, at most 2.0 KB on these pulls), tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--landings` under 1.5 a 25N pull, `out of reach
as the window opened` near 0, `walked` before most far windows, tanks thrown
far under 146/61; fewer Valanar and Taldaram tank deaths and prince melee at
25N; no warlock or rogue killed by a non-empowered prince in the first
minute; ESL and `--climb` no worse.

Known gaps left: a mid-cast duty bot sees its window only when the cast ends
(`WaitForSpellCast`, `PlayerbotAI.cpp:4525`), then casts a 2 s Fireball plus
flight (`631_100` 0:53.2: window seen at 5.8 yd, casts 0:50.4 and 0:52.5);
Felguard thefts; Searing Totem; priest wand Shoot hits non-empowered princes
(3531 at 25N).

## Round 4 (build `d98c29b4a`)

Read: `w129-blood-prince-council-25n-job3.md`, `w129-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_17966…` by `--landings`,
`--swings` and `--tanks` (both new this round) and scratch scans of tank
deaths and early prince kills; healer distances around the throws on
`631_69`, `631_64`, `631_71`, `631_61`, `631_118`.

Deaths: 25N Taldaram melee 70 (9/30 pulls, median first 1:46), Valanar melee
52, ESL 34, Flames 19, Kinetic Bomb 5, Shadow Lance 5, Sparks 1, Empowered
Shock Vortex 1; wipes iccn5, 14, 20, 26, 29 (all B). 25H Taldaram melee 288,
Valanar melee 213, Shadow Prison 153, ESL 104, Flames 80, Shadow Lance 39,
Kinetic Bomb 24, Shock Vortex 10, Empowered Shock Vortex 9, Sparks 5,
Empowered Flare 4; no kill.

**r3 verdict, per design** (`--landings`: landings / out of reach as the
window opened / tanks thrown): 25N A 22/8/29, B 35/11/29, C 14/6/15, total
71/25/73 against 121/66/146 on `3a80eba9f`. 25H A 28/9/16, B 29/9/15, C
32/14/20, total 89/32/51 against 89/56/61, over longer pulls (median 2:58
against 2:25). The Valanar and Taldaram tank died at 25N on 9 pulls (r3
counted 17 deaths), 6 within 6.5 s of a throw (5 of them B). In-reach
landings remain:
`631_64` 1:25.651, hunter Icofau at 33 yd after its walk, Auto Shot cast
+0.6 s, its first shot on the ranged timer at +2.6 s, too late; bombs carry
no `dmg` rows, so a hit on one can't be read. Second fix: no warlock or rogue
killed by a prince in the first minute at 25N or 25H; the only early prince
kills are healers at 0:05-0:08 to Taldaram (healing threat), 1 at 25N and 5
at 25H. Verdict: held at 25N, flat at 25H.

**Picked: prince melee (623).** 25H, `--swings` (new): Valanar's and
Taldaram's melee within 0.3 s killed the tank holding both 18 times on 14 of
30 pulls (A 3, B 6, C 5), 7 by 0:15. `631_88` (icch17) 0:02.437 42.9k +
35.6k against a 58.6k pool; `631_62` (icch10) 0:06.911 65.0k against 58.4k;
`631_79` (icch28) 0:03.086 60.8k against 58.2k. Healers then hold Taldaram
(`--tanks` on `631_88`: on healers 43% of the pull). Over all 25H pulls the
princes sat on their owners 73-79% of the time (25N 92-95%). Root cause: the
plan, one tank on both at heroic; decision 18 answers r3's Q1.

25N, the throws: `631_69` Icnoaa (B warrior) thrown 36 yd at 1:36.8, healers
36/36/47/59 yd off before, 80-108 after; he walked back taking 26.9k + 21.7k,
got Lay on Hands, then 27.7k + 30.6k at 1:41.65 against 61.0k, dead. The same
on `631_64`, `631_71`, `631_61`, `631_118` (healers 41-95 yd after the
throw): a plan change, Q2.

**Fix** (decision 18): `AssignTanks` (`BloodPrincesTanks.cpp`) takes the
difficulty. Two bot tanks on heroic: the first holds Valanar, the second
Taldaram, and Keleseth goes to the stand-in (`PickStandIn`: warlock, else DK
or paladin DPS, else ranged DPS) when no other tank is in the raid, the rule
one bot tank already had. The rest existed for three tanks and the one-tank
stand-in: Taldaram's own spot (node 1 off the lattice, healers covering it),
the recovery taunt, the stand-in's nucleus picks, threat dump block and
`icc.personal`. A tank death falls back to one tank on both, the same
stand-in kept. A human tank takes what the bots leave: beside one bot tank
on heroic, Taldaram (the bot holds Valanar alone, the stand-in Keleseth;
review fix, r4 first held both on the bot); as a third tank, Keleseth (no
stand-in). Normal unchanged. Reader: `--swings` (in `--summary`, which stays at 1.9 KB on
`631_101`) and `--tanks` each prince's time on its owner, with tests. Same
code at 10/25 heroic, with or without a player. Shared code: none.

**Next window should show:** 25H `--swings` no killing pair while both tanks
live; `--tanks` Valanar and Taldaram on their owners well above 73-79% and
Keleseth on the warlock from the first seconds; fewer prince melee deaths and
later first deaths at 25H; the warlock's lances by `--lances` (a 25H warlock
has about 28k health; no class taunt, so it takes Keleseth by damage turned
into threat); 25N unchanged.

## Round 5 (build `4f95646ef`)

Read: `w131-blood-prince-council-25n-job1.md`, `w131-…-25h-job2.md`; all 60
traces `631_<1-60>_blood-prince-council_17966665…/66…` by `--tanks`,
`--swings`, `--lances`, `--landings` and the new `--offspot`; scratch scans
of the first 25H stand-in's fate, walks and Shadow Prison, and of nucleus
spawn distances; `631_33`, `631_35`, `631_38`, `631_40`, `631_32` row by row.

Deaths: 25N Flames 26 (3 pulls), ESL 23, Valanar melee 18, Taldaram melee
14, Shadow Lance 2, Empowered Shock Vortex 2; wipe iccn19 (A). 25H ESL 375
(median first 0:50), Shadow Prison 176, Taldaram melee 105, Valanar melee
88, Shadow Lance 73, Kinetic Bomb 51, Flames 38, Shock Vortex 13, Sparks 9,
Empowered Flare 7, Empowered Shock Vortex 1, Divine Sacrifice 1; no kill.

**r4 verdict** (heroic split), per design over `--swings` and `--tanks`:
held at A, B and C. One killing double swing in 30 pulls (`631_54`, icch19,
A) against 18 on 14 pulls; Valanar and Taldaram on their owners median
A 90/89%, B 90/86%, C 90/90% against 73-79%. The 25H prince melee left
(193) mostly follows the Keleseth chain. 25N unchanged by r4 (normal code
untouched): clean A 8, B 8, C 10, melee 122→32.

**Picked: 25H Empowered Shadow Lance (375).** The first stand-in, a warlock
every pull, died before or at Keleseth's first phase on all 30: 11 to plain
lances, 10 to Shadow Prison, 9 to the first empowered lance (1-3 stacks:
`631_32` 0:52.479 49.1k + 12.3k resisted at 1 stack; `631_35` 0:49.500
28.9k + 3.8k absorbed + 8.2k resisted at 2, from full). Keleseth then sat
on healers (on his owner median 45%), 303 of 413 empowered lances on others.

Root cause, the walk loop: before 0:46 the first stand-in moved 11-33 s
and switched between `icc bpc nucleus` and `icc bpc stand` walks up to 63
times (`631_47`; `631_38` 59), Shadow Prison ticks peaking 4-15k. A nucleus
28-30 yd off is both in `NucleusGrab` reach (3D 30 yd) and past
`NucleusToWalkTo`'s 28 yd (`BloodPrincesNuclei.cpp`), and once the walk ends
`GetBpcStandWalk` (`BloodPrincesStands.cpp`) takes it back to its spot
before its Shadow Bolt lands: `631_38` 0:15.2-0:19.2 `bpc.nucleus` `hit 0`
and `walk` alternate every 0.14 s, moves to (4657.14, 2791.31) and back to
(4655, 2789.5). `631_33` Ichbak walked 41 yd to a nucleus at Valanar's
spot at 0:15; its prison ticks grew 756→14.7k and an 11.8k tick killed it
at 0:43.985. Nuclei before 0:46 spawned 13-71 yd from Keleseth's spot
(median 45, 17 of 89 within 30). A bug: the strategy means one walk out,
one hit, one walk back. The lance's damage against a 26-31k warlock at 3
stacks or fewer is the plan: Q3.

**Fix 1:** `InGrabReach` (30 yd and sight): `NucleusToWalkTo` walks a
non-spell owner (a stand-in) only to a nucleus out of it, and
`GetBpcStandWalk` skips a tank stand while `NucleusGrab` has one in reach.
Tanks grab by spell and keep their path, so 25N's Keleseth tank is
unchanged (it loops too: `631_9` 72 switches, 146 s moving of 311, no
prison at normal; left alone, as 25N meets the done rule).

**Fix 2 (decision 23):** `PairTankReach` (`BloodPrincesStands.cpp`): on
normal, once the tank holding Valanar and Taldaram has stood within 20 yd
of Valanar's spot (`pairTankSettled`), while he is over 20 yd off it, a
healer whose node reaches that spot within 36 yd and him not takes a node
stand 34 yd from him on the line to its node (floor from `GetMapHeight`),
re-aimed past 2 yd, never in a scatter or into a vortex; back to its node
once he is within 20 yd. Baseline (`--offspot`, 25N): 71 spans over 20 yd,
24 with no healer within 38 yd for a while, 74 s in all; he died in 7, 5
of those.

Reader: `--offspot` (new) and the owner walk line in `--nucleus` (walks,
flips, time moving, prison peak), with tests; not in `--summary`. Same code
at 10/25 and with or without a player: a human tank takes what the bots
leave, Keleseth at normal, so the pair's tank is a bot. Shared code: none.

**Next window should show:** 25H `--nucleus` the stand-in's flips near 0,
far less moving before 0:46 and prison peaks well under 4-15k; fewer first
stand-in deaths to Shadow Prison (10) and plain lances (11) before his
phase; `--lances` the owner at 2-3 stacks at his first phase. The first
empowered lance may still kill it (Q3). 25N: `--offspot` far fewer spans
with time alone than 24 of 71 and under 74 s, fewer tank deaths in them
(7), and clean A 8, B 8, C 10 kept.

## Round 6 (build `a0320f695`)

Read: `w134-blood-prince-council-25n-job1.md`, `w134-…-25h-job2.md` (r5 on a
server with core crash fix `d1a1b5463`, nothing else changed); traces
`631_<1-30>_blood-prince-council_17966772…/73…` (25N) and `631_<31-57>_…`
(25H), against `4f95646ef`'s 60, by `--tanks`, `--lances`, `--nucleus`,
`--offspot`, `--balls`, `--landings` and the new `--flicks`; scratch scans of
Keleseth's distance to his spot and his owner, his victim changes against the
brake, lance deaths by victim, the first 25H stand-in's fate and walks;
`631_85_…_1796673657` row by row for the totem ball.

Deaths: 25N Taldaram melee 77, ESL 68 (15 pulls), Valanar melee 54, Flames
42 (6 pulls), Shadow Lance 5, Kinetic Bomb 1, Sparks 1; six wipes. 25H ESL
331, Shadow Prison 186, Taldaram melee 100, Valanar melee 67, Kinetic Bomb
50, Shadow Lance 49, Flames 23, Sparks 10, Empowered Shock Vortex 7, Shock
Vortex 6, Empowered Flare 5, Shadow Resonance 2; no kill.

**What r5 cost at 25N:** nothing traceable to r5. Fix 1 runs only for an
owner that grabs nuclei by damage: `NucleusGrab` returns none for a tank
(`GrabsBySpell`), so 25N's Keleseth tank walks as before; fix 2 moves only
healers. The drop came with Keleseth leaving his owner more in every design:
flicks A 7→16, B 6→19, C 11→20, 12→33 killed, the owner within 5 yd of him
53/48/49%→42/45/36% of his hold. Its cause predates r5 (below), and 25N
clean has moved 5-10 per design over four builds: one build is no trend.

**r5 verdict.** Fix 1 (stand-in walk loop), by the 25H stand-in's walks:
held at A, B and C. Flips between nucleus and stand walks before 0:46
13.6→2.6, 9.5→2.3, 6.5→2.2 a pull; moving 20.1→14.2 s; first stand-in
deaths to Shadow Prison 10→2, plain lances 11→5, so it reaches his phase and
his first empowered lance kills it, 17 of 27 against 9 of 30 (Q3). Shadow
Prison overall 5.9→6.9 a pull, with pulls 37 s longer. Fix 2 (healer walk),
by `--offspot` at 25N: flat. Spans with no healer within 38 yd 24 of 71→36
of 86, 74→80 s alone, tank deaths in them 7→12; by design A 41.5→21.3 s,
B 16.9→21.9, C 15.8→37.0. Landings rose 2.4→3.0 a pull, hence more spans.

**Picked: Empowered Shadow Lance on members other than a living owner (25N
34 of 68, 25H 171 of 331).** At 25N his melee owner seldom melees him.
Keleseth's AI casts from 10 yd (`AttackStartCaster(who, 10.0f)`), so he
stops about 13 yd off his victim (10 yd plus both combat reaches). With his
tank on its spot he stood 12.5-14.5 yd off the spot 84% of the time it
parked there, past `KELESETH_PARKED` (12 yd): `kelesethParked` stayed false,
the tank kept its stand and held him by Faerie Fire and taunts alone, within
5 yd of him 41% of his hold (pull median about 50% with no flick, 23% with
one). The brake holds DPS at 90% of the owner's threat and frees them at
80%, but their DoTs, bleeds and procs keep landing (Ignite, Explosive Shot,
Wandering Plague, Deep Wounds) past the 110% melee pull: 55 flicks in his
phase, 45 onto braked bots, 33 of them killed. A bug: the strategy means a
melee owner fights him at his spot.

**Fix 1:** `KELESETH_PARKED` 12→15 yd, `KELESETH_DRIFTED` 16→19
(`BloodPrincesTick.cpp`): parked 13 yd off, the melee owner is let go, walks
into melee and holds him by its full rotation; dragged back past 19 yd. A
ranged stand-in keeps the spot, so 25H is unchanged while a warlock holds
him. Same at 10 and 25; a human tank holds him as he likes.

**Fix 2 (asked):** a ball whose victim is a bot's totem or minion chases
that bot (`ChasedPlayer` through `GetCharmerOrOwnerPlayerOrPlayerItself`,
`BloodPrincesFlames.cpp`). Taldaram picks a player, but the ball follows
threat: on `631_85` a Ball of Inferno Flame chased shaman Icidaj's Healing
Stream Totem and its Flames killed him. The owner now walks clear, the totem
counted as a player to clear (`bpc.ball` `… minion …`); soakers line up on
the path to the ball's victim, the owner left out. A pet fighting a prince is
not called back (Known gaps). Review: the Inferno catch button keys on where
the ball lands, so an owner 16.5 yd clear of its totem or minion keeps its
cooldown (`BloodPrincesDefensives.cpp`).

Not picked: Felguard nucleus thefts (150 at 25N after the first phase,
`--thefts`); Flames from Inferno victims near the pair tank (25N 42 on 6
pulls); the brake's margin itself, which at 25H takes Keleseth off the
warlock (Q3 first).

Reader: `--flicks` (new): each time Keleseth's victim leaves a living owner
in his phase, to whom, braked or not, the owner's distance, Empowered Shadow
Lances on that member until he left it, kills; the owner's time within 5 yd
of him; with tests, not in `--summary`. Shared code: none.

**Next window should show:** 25N `--flicks` far fewer than 55 (45 braked)
and the owner within 5 yd of Keleseth most of his hold (41%); lance deaths on
others with an owner alive far under 34 of 68; clean back toward A 8, B 8,
C 10. 25H as on `a0320f695` (ranged stand-in). `--balls` `minion` spans with
the totem's owner stepping clear, and no Flames death to a totem's ball.

## Round 7 (build `ba0a7ffd7`)

Read: `w137-blood-prince-council-25n-job3.md`, `w137-…-25h-job4.md` (r6);
all 60 traces `631_<61-121>_blood-prince-council_179668…` by `--flicks`,
`--lances`, `--tanks`, `--nucleus`, `--balls` and the new `--standins`;
`bpc.ball` notes across the 60; scratch scans of the Keleseth owners'
movement by mover on four 25N pulls (`631_120`, `631_97`, `631_89`,
`631_79`) and of max health by class at 25H.

Deaths: 25N Flames 40 (4 pulls), Taldaram melee 24, Valanar melee 20, ESL 13
(4 pulls), Empowered Shock Vortex 1, Kinetic Bomb 1, Shadow Lance 1; wipes
iccn4, iccn25 (A). 25H ESL 356, Shadow Prison 175, Taldaram melee 114,
Valanar melee 94, Shadow Lance 58, Kinetic Bomb 40, Flames 39, Empowered
Shock Vortex 15, Shock Vortex 10, Empowered Flare 7, Sparks 4; one kill.

Stop rules: 25N meets the done rule (clean A 8, B 9, C 10), 25H 0 of 30, so
not polished. Not stuck: r5 and r6 lance fixes held for what they targeted
(the stand-in's walk loop, 25N flicks); this round builds decision 32.

**r6 verdict.** Fix 1 (melee owner let go at 15 yd), by `--flicks` and
`--lances` at 25N: held at A, B and C. Flicks 16→4, 19→1, 20→0 (braked
3, 1, 0); owner within 5 yd of Keleseth 42→56%, 45→65%, 36→66% of his hold;
ESL deaths 68→13, 10 of 619 lances on others. 25H as expected (ranged
stand-in): ESL 12.3→11.9 a pull. Fix 2 (ball on a totem or minion):
untested, no `bpc.ball` `minion` in the 60 pulls; 25N Flames 42 on 6 pulls
→ 40 on 4.

**Picked: 25H Empowered Shadow Lance (356), decision 32.** The first
stand-in was a warlock on all 30 25H pulls (lowest guid of three), 26-31k
health against 34-36k for the DK DPS and 32-35k for the ret on the same
pulls. `--standins`: it died holding him on all 30, 16 to his empowered
lance, 5 to plain lances (0:16-0:43), 4 to Empowered Shock Vortex
(0:19-0:22), 4 to Shadow Prison, 1 to Shadow Resonance. The 10 that met his
phase at 0:46 died within 14 s at 0-3 stacks (`631_82` Ichral: lances at 3
then 2 stacks, 18.3k then 29.0k, dead at 0:51.155); one that reached 4-5
stacks before his phase held up to 30 lances (`631_74`). Then he flicks: 206
flicks, 132 onto braked bots, 168 killed; owner within 5 yd 11% of his hold;
296 of 605 lances on others. The 35 later DK and paladin holds took him
mid-fight, mostly inside his phase with no stacks, so they say little of a
DK from the pull.

**Change:** `StandInTier` (`BloodPrincesTanks.cpp`): DK DPS 0, paladin DPS
1, warlock 2, other ranged 3 (was warlock 0, DK and paladin 1, ranged 2);
the holder still keeps him while it lives. The rest of the path already
serves a DK: nuclei by Death Coil or Icy Touch (`GrabsBySpell`), Dark Command
to take him back (`GetBpcPrinceToTaunt`), Anti-Magic Shell then Icebound
Fortitude on a lance that would leave it under 25% (`GetBpcLanceHit`,
`NextMagicDefensive`), let go to melee him once he parks within 15 yd (r6),
area damage held near him while he is not empowered. Same code at 10 and 25
and with a player (a human never stands in). 25N: a stand-in exists only
after a tank dies; on `ba0a7ffd7` 8 of 30 pulls had one (warlocks, a hunter,
mages, a shaman, 0.3-18 s each), now a DK. Shared code: none.

Risk: a spell-grabbing owner loops between nucleus and spot walks (Known
gaps). The 25N A DK tank moved 75-149 s of 176-287 s on 8 of 10 pulls,
nucleus walks the largest share (`631_89` 57.6 of 103.8 s); on heroic each
moving second stacks Shadow Prison. If the DK dies to Shadow Prison, hold a
heroic stand-in's nucleus walks next.

Reader: `--standins` (new): per non-tank holding Keleseth, its class, from
when and how long, empowered lances on it with its stacks as each landed, its
death while holding him; with tests, not in `--summary`.

**Next window should show:** 25H `--standins` a DK first on every pull,
alive at 0:46 on more than the warlock's 21 of 30, and where his phase opens
at 0:46 alive past 14 s; `--flicks` far under 206 with Dark Command taking
him back, owner within 5 yd far over 11%; lances on others far under 296 of
605; ESL deaths under 356; the DK's `--nucleus` prison peak not above the
warlock's 2-23k. 25N clean A 8, B 9, C 10 kept.

## Round 8 (build `42a171ef9`)

Read: `w139-blood-prince-council-25n-job9.md`, `w139-…-25h-job10.md` (r7);
all 60 traces `631_<405-536>_blood-prince-council_17967…` by `--standins`,
`--flicks`, `--lances`, `--nucleus`, `--thefts`; scratch scans of the DK grab
casts against facing (the nucleus's angle off the caster's orientation at the
cast), immunity auras on owners, thefts by thief role.

Deaths: 25N Taldaram melee 41, Valanar melee 32, ESL 33 (8 pulls), Flames
20 (4 pulls), Shadow Lance 2, Kinetic Bomb 1; wipes iccn17 (bear tank to ESL
at 1:32, the main tank at 2:18, then prince melee) and iccn29 (Flames from
1:06), both B. 25H ESL 359, Shadow Prison 177, Taldaram melee 142, Valanar
melee 106, Shadow Lance 54, Kinetic Bomb 38, Flames 35; no kill.

Stop rules: 25N A 9, B 7, C 8, 25H 0 of 30: not polished. Stuck rule
borderline: ESL is the pick for the fourth round running (r5-r8). Each round
fixed a different cause and r5-r7 held for theirs; r8's causes are new bugs
with direct evidence, so this round changes code and asks Q8.

**r7 verdict** (25H `--standins`, `--flicks`, `--lances`): partial at A, B,
C. A DK DPS stood in first on 30 of 30 and was alive at his first phase on
26 (warlock 21); where it opened at 0:46 the DK lived past 14 s on 6 of 16
(warlock 0 of 10). Flicks 206→170 (braked 132→106), owner within 5 yd of him
11→53% of his hold, lances on others 296 of 605→262 of 632. ESL deaths flat
356→359: the first DK died holding him on 28 of 30, 22 to his lance, 6 to
Shadow Prison (its prison peak median 7.6k, max 23k; the warlock's 2-23k).
25N: a stand-in only after a tank died, a DK where one lived.

**Picked: 25H ESL (359), the stand-in's stacks.** It holds too few nuclei
when his phase opens. Three causes, all bugs:

1. Death Coil fails on a nucleus behind the DK. `--nucleus` grab cast spans
   at 25H: DK stand-ins OK 313, FAILED 205; the 25N A DK tank OK 169, FAILED
   197; bear tanks (Faerie Fire) OK 324, FAILED 6. Of 62 failed DK casts at
   25H read against facing, 57 had the nucleus behind (over 90° off); of 49
   OK, 37 in front. The core's Death Coil check wants the target in front
   and `CastSpell` does not turn the bot (`631_420` Icidai: OK 1, FAILED 6).
2. Hand of Protection on the stand-in. `hand of protection on party` takes
   `party member to protect no tank`, the stand-in under a lance; immune to
   melee, it loses Keleseth and its nuclei to the healers (`631_406` Ichcai,
   DK, HoP at 1:02.252, dead to his lance at 1:04.538; three more stand-ins
   dead in the next 28 s).
3. Pets' splash: of 158 nuclei taken off a living owner at 25H, 82 by pets.
   A felguard's Cleave on Keleseth takes the nucleus beside him with no cast
   at it (`631_418` Haadhun 7 thefts every 6 s, `--thefts` casts `-`); hands
   off holds a pet's attacks on a nucleus, not a cleave off its target.

**Change** (all in `src/Ai/Raid/ICC/BloodPrinces/`):

- `IccBpcNucleusAction::Execute` (`Classes/BloodPrincesActions.cpp`) faces
  the nucleus (`ServerFacade::SetFacingTo`) before the grab cast.
- `icc bpc owner protection hold` (`BloodPrincesDefinition.cpp`) blocks
  `hand of protection on party` while its pick owns a prince
  (`IsBpcProtectOnOwner`, `Jobs/BloodPrincesDefensives.cpp`).
- `HoldPetSplash` (`Jobs/BloodPrincesTargets.cpp`, from the tick): a bot's
  pet within 12 yd of a nucleus other than its victim, or with its victim
  within 12 yd of one, has its splash autocasts (area or chained: Cleave,
  Swipe) switched off, and back once clear and at fight end
  (`ReleasePetSplash`). Algalon's star hold, same core call. `bpc.petsplash`
  `held`, `free`, `none`.

Same code at 10 and 25, normal and heroic; a human's pet is never touched.
Shared code: none.

Reader: `--nucleus` grab cast spans by the action's verdict; `--standins`
Hand of Protection, Divine Shield or Ice Block on a holder; `--thefts` pet
splash holds. Tests added; not in `--summary`.

Left: tanks' area hits (67 thefts at 25H); a mage stand-in's own Ice Block
(`631_406` 3:26.472).

**Q8 (stuck rule).** ESL has been the pick four rounds running, each time
for a newly found cause, and r5-r7 each held for theirs. Strictly read, the
rule stops the loop on it now. Recommend: waive it for 25H Keleseth while
each round's fix holds for what it targeted, and stop once a round's fix
fails.

**Next window should show:** 25H `--nucleus` DK grab casts FAILED near 0
(was 205 of 534 spans), `--lances` the stand-in at 3 stacks or more for most
of his first phase, `--standins` no Hand of Protection on a holder and the
DK alive past 14 s of a 0:46 phase on more than 6 of 16, `--thefts` pet
thefts near 0 with `bpc.petsplash` `held` in his phases, ESL deaths under
359. 25N: the A DK tank's FAILED near 0 (was 197 of 366), clean A 9 and C 8
kept, B back to 8.

## Round 9 (build `6e62e1cd2`)

Read: `w142-blood-prince-council-25n-job12.md`, `w142-…-25h-job13.md` (r8);
all 60 traces `631_<313-390>_blood-prince-council_17967…` by `--standins`,
`--nucleus`, `--thefts`, `--lances`, `--flicks` and the new `--beams`;
scratch scans of the first DK stand-in's health, stacks, Shadow Prison and
heals at each lance, its Shadow Prison by the move before each tick, and the
nuclei spawned in his phase against the owner's distance.

Deaths: 25N Flames 39 (5 pulls), Taldaram melee 21, ESL 14 (3 pulls), Valanar
melee 11, Empowered Shock Vortex 2, Kinetic Bomb 1; wipe iccn10 (A: Flames
from 1:51, ESL 8 after both tanks fell); unclean A iccn1 (Flames 11), iccn22
(tank to Taldaram at 2:16, Flames 10), B iccn26 (tank to a double swing at
0:59). 25H ESL 236, Shadow Prison 182, Taldaram melee 124, Valanar melee 112,
Flames 57, Shadow Lance 48, Kinetic Bomb 41, Empowered Shock Vortex 14;
kills icch13 (A, 1), icch25 (A, 13), icch2 (B, 3), icch18 (C, 2).

Stop rules: 25N A 7, B 9, C 10, 25H 1, 1, 1 of 10: not polished. Stuck rule
waived by decision 51: r8 held for each of its causes (below), so this round
goes on with ESL.

**r8 verdict** (by mechanic, `--nucleus`, `--thefts`, `--standins`): held.
DK grab casts FAILED 205 of 534 spans→15 of 461 (A 1, B 8, C 6); the 25N A
DK tank 197 of 366→4 of 189. Pet thefts 82→30 (A 6, B 15, C 9; this count
also takes nuclei drifting off a dead owner). Hand of Protection on a holder
0 (a mage stand-in's own Ice Block 6, a paladin's Divine Shield 1). ESL
deaths 359→236 (A 86, B 91, C 59); the first DK died holding him 28→26 of
30, alive at his first phase 26→28.

**Picked: 25H ESL (236), the first DK stand-in's stacks in his phase.** It
starts his phase at 3-4 stacks and ends at 0-2: lance rows like `631_350`
Ichvai 4, 4, 3 … 2, 1 (died at 1 stack, 39k), `631_370` Icigai down to 0.
Root cause, a bug: `NucleusToWalkTo` (`Jobs/BloodPrincesNuclei.cpp`, the
`EmpoweredPrince` check) returned no walk while Keleseth is empowered, so the
owner only held. A nucleus lives 75 s and spawns 35-60 yd off him, out of
the 30 yd grab: of 172 nuclei spawned in his 25H phases, 20 spawned within
30 yd of the owner, owners took 21 (25N 19 of 130). `--beams` over the 30
25H traces: in his phases a living owner lost 123 beams, 70 aged out (median
75.0 s), 27 taken, 14 out of 15 yd, 12 other (25N: 98 aged out). 10 of the
first DK's 13 lance deaths came after one aged out in that phase, 7 within
3 s (`631_352` 1:44.2→1:44.5, `631_373` 1:53.2→1:55.7, `631_374`
1:53.5→1:56.2, `631_370` 2:17.1→2:18.4, `631_389` 1:28.7→1:29.2, `631_387`
3:08.7→3:09.6, `631_390` 1:58.8→2:00.4); the other 3 at 2-3 stacks, low on
health (Shadow Prison in `631_342`, no heal in 3 s in `631_341`). A walk
costs no held beam (nuclei follow at about 10 yd/s against 7). Its threat
cost is untested: it takes a melee owner off him (r6's cause), and none
walked in his phase before.

**Change:** `NucleusToWalkTo` drops the empowered-Keleseth check: the owner
walks to 28 yd of a loose nucleus in his phase too, with a 30 yd hit ready
(spell grabbers) and under 6 stacks, as outside it. Same code at 10 and 25,
normal and heroic (decision 30: nuclei age out at every difficulty), tanks
and stand-ins; a human owner is never walked. Shared code: none.

Reader: `--beams` (per Keleseth phase, then outside them: beams that left a
holder of his bit by cause, gone with the median age, taken, out of 15 yd,
owner died; nuclei spawned in his phase and how many a holder took), with
tests; not in `--summary`.

Left: Shadow Prison on the stand-in (Q9); tanks' and totems' thefts (25H 27
in his phases, 25 outside); a mage stand-in's own Ice Block.

**Q9 (heroic stand-in walks).** The first DK stand-in took a median 255k of
Shadow Prison a pull on `6e62e1cd2` (33-534k, ticks up to 16k against 34-36k
health), 42% after nucleus walks, 27% after its melee reach to Keleseth, 13%
after walks back to his spot, and 9 of its 26 deaths were to it; it is
rarely still the 10 s that clears the stacks. The choice: on heroic, the
stand-in stays where its last grab left it and lets Keleseth come to it
(he stops 10 yd off), walking only for nuclei and back into healer reach,
instead of walking back to his spot and into melee; or keep his spot. It
matters because walking is what both kills it outright and leaves it under
75% for a lance at 3 stacks; the cost is its melee on him, so its threat
lead over healers' healing threat grows slower (no flick off it on
`6e62e1cd2`). Recommend: stay put on heroic (Shadow Prison is heroic-only,
decision 30), walking back only once no healer reaches it.

**Next window should show:** 25H `--beams` owners taking most nuclei spawned
in his phase (was 21 of 172) and far fewer beams aged out on a living owner
there (was 70 of 123); `--lances` the first DK's stacks holding through his
phase instead of falling 2-3; fewer first-DK lance deaths (13) and none just
after an age-out; `--flicks` still none off the first DK; ESL deaths under
236. 25N `--beams` likewise (19 of 130 taken), `--flicks` near 5 (owner
within 5 yd of him 61% of his hold), clean B 9 and C 10 kept; A hinges on
Flames.

## Round guide (build `6e62e1cd2`, no window)

Read: `_guides/text/blood-prince-council.video.md` (video walkthrough, sheet,
"On our server"), its sheet maps, its section of
`_guides/review/video-guides-review.md`; baseline `--guide` on `631_371`,
`631_372` (25N) and `631_389`, `631_390` (25H), the newest pulls. r9 has had
no window, so no verdict.

**Changed** (same code at 10 and 25, normal and heroic, bots only):

- Lance externals (walkthrough step 4): Pain Suppression, Guardian Spirit or
  Hand of Sacrifice from the nearest ready healer bot in that spell's range
  on an Empowered Shadow Lance that would leave its victim under 25% after
  resists and Shadow Resonance, only an external that keeps the victim alive
  (`GetBpcLanceExternal`).
- Raid covers (sheet, healer tips): the Fire Resistance Aura paladin casts
  Aura Mastery 1.5 s before an Inferno ball lands (fire now goes to a paladin
  with it, `IccBloodPrincesFireWantsMastery`, the one shared line in
  `Shared/ICCSeams.cpp`); the Divine Guardian paladin covering the most
  vortex targets casts Divine Sacrifice in the last 2.5 s of each Empowered
  Shock Vortex; the class nodes for both are blocked all fight.
- Tank nucleus hold (tank tips): tanks other than Keleseth's hold area hits,
  Hammer of the Righteous and Avenger's Shield within 12 yd of a nucleus.
- Inferno victim (walkthrough step 5): steps straight away from the ball
  first (`bpc.ball` `away`), keeping the soak path straight.
- Shadow Prison (DPS tips, heroic only): a moving bot whose next 3 ticks
  would leave it under 25% presses its personal button (`bpc.prison`).

As the guide already: vortex spread and return, Shock Vortex dodge, lust in
Keleseth's phase (sheet), pets and ranged on bombs, nuclei only on Keleseth's
owner, Sparks dispels, plain ball victim walking clear, tank buttons when
thrown, heroic split with a DK stand-in, healers in tank reach. Answers
replaced: none. Dead code: none in the boss's files; the r14 leftovers in
`ICCData.h` and `ICCScripts.h` are shared. Skipped: pre-pull spread (no
opening stands), weekly quest, voice-chat bomb calls, healers watching
Keleseth's tank early (shared heal pick, decision 45), Divine Hymn after a
landing (healer engine).

**Baseline `--guide`** (25N 371, 372; 25H 389, 390; F fails):

| line | 371 | 372 | 389 | 390 |
|---|---|---|---|---|
| vortex spread | 11.7 F | 13.7 F | 7.3 F | 7.4 F |
| vortex dodge | 11.4 F | 2.4 F | 1.6 F | 1.6 F |
| divine guardian | 0/3 F | 0/3 F | 0/3 F | 0/5 F |
| kinetic bombs | 3 F | 0 | 6 F | 9 F |
| prince holds, Keleseth | 99% | 99% | 78% F | 74% F |
| nucleus stacks | 4 | 4 | 2 F | 2 F |
| thefts by tanks | 0 | 0 | 2 F | 8 F |
| lance externals | 1/2 | 0/5 F | 4/23 F | 3/22 F |
| sparks dispels | 0.9 s | 0.9 s | 0.5 s | 1.2 s |
| inferno away | 0/2 F | 1/2 F | 2/2 | 0/2 F |
| aura mastery | 0/1 F | 0/1 F | 0/2 F | 0/3 F |
| inferno soak | 1.0x | 1.0x | 3.7x F | 1.0x |
| heroism | Keleseth | Keleseth | none | none |
| shadow prison | n/a | n/a | 5 F | 6 F |

**Next window should show:** `--guide` passing `divine guardian` (most
landings), `aura mastery` (every Taldaram phase with an explosion), `lance
externals` (half or more of the under-3-stack lances), `inferno away` and,
at 25H, `nucleus thefts` none by a tank; `shadow prison` deaths under 5-6 a
25H pull with `bpc.prison` buttons above 0; the other lines no worse.

**Questions** (each keeps the current tactic until answered):

- Qa-Qc answered, to build as the sheet: stacking (decision 77), stair-top
  tanks (78), a tank on Keleseth and a fury warrior on Taldaram on heroic
  (79, revisit later). Qd lapsed: 79 leaves Keleseth no stand-in.
- Qe answered: 79's jobs at normal too (decision 80), backed out at 25N if
  a window puts it under its done rule.

## Round 10 (build `f1cd37a61`)

Read: window reports `w144-blood-prince-council-25n-job11.md` and
`-25h-job12.md` (60 pulls), every trace in them through `--guide` and
`--beams`, the pools' rosters (`dc_roster_iccn*`, `icch*`), snapshots of the
princes' and the raid's positions on the stairs and stage, prince melee
hits by victim role, and Nitro Boosts auras (54861).

**Deaths by mechanic a pull** (25H, 30 pulls): Empowered Shadow Lance 6.1
(20 pulls), Shadow Prison 5.8 (26), Taldaram melee 2.0, Valanar melee 1.6,
Flames 1.5, Shadow Lance 1.4, Kinetic Bomb 0.9 (16). 25N: 0.9 a pull, Flames
11 on one pull, Valanar melee 7, Taldaram melee 6, Empowered Shock Vortex 2.

**Picked:** the user's change set, decisions 77-80 and 111-114, all built
at every difficulty and size. Findings before building:

- 111: the boss doc's "pre-pull stands would catch bots walking through"
  came from the r9 rebuild plan without a trace behind it; it means a stand
  opened before the engage would walk bots inside the princes' 23 yd aggro
  (detection 20 plus three levels) and pull them. Built as Festergut's:
  only nodes, and straight walks, 26 yd (aggro, combat distance, 3 yd) off
  every idle prince. Of the 28 yd ranged nodes round the new Valanar spot
  only 13, 20 and 42 clear, so most open where the raid stood.
- 79/80: no 25 design brings a fury warrior (the pools carry arms and fury;
  the 25 drop the fury) and no 10 design a DPS warrior. Built per decision
  30: the arms warrior takes the job; none, Valanar's tank holds both.
  Risk, the source of Q10: prince melee hit non-tanks for a median 37.7k
  (Taldaram) and 44.6k (Valanar) at 25N against a DPS warrior's 35.3k
  health (36.8k at 25H); at 25H a DPS warrior took 45.8k and 58.6k single
  swings; on tanks the medians are 20.5k (25N) and 29-31k (25H).
- 114: at 25H 45 of 137 landings found the duty bot out of reach as its
  window opened (median walk 32 yd), tanks were thrown 202 times, Valanar's
  tank was 125 spans over 20 yd off his spot, 127 s with no healer near,
  dying in 18. No Nitro was spent in the council.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):

- Stacks (77): in Keleseth's and Taldaram's phases healers and ranged take
  the node nearest their stack; ball victims search 22 yd, crowd node 28.
- Stair-top tanks (78): Valanar's spot is node 9, Taldaram's node 5; the
  melee field is the stage behind them (new nodes 43-47); the old Valanar
  spot stays as node 42.
- Tank jobs (79/80): `AssignTanks` as the State roster; a warrior taunts
  only in Defensive Stance.
- Opening (111): `TickBpcOpening` deals tanks and Valanar-phase slots
  before the pull; stands open once the group is alive, past its buff grace
  and blessed, on clear nodes only; `icc bpc opening still` holds the rest.
- Keleseth heals (112): `icc bpc keleseth heal` (`bpc.kheal`).
- Divine Hymn (113): the priest raid cover after a bomb goes unselectable.
- Nitro (114): `icc bpc nitro` on a thrown owner walking back and a far
  bomb walk (`bpc.nitro`).
- Reader: seven `--guide` lines, `tank jobs`, `stair-top tanks`, `stacks`,
  `opening`, `keleseth heals`, `hymn on landing`, `nitro boosts`, with
  tests. Baselines on `f1cd37a61`: the first three fail everywhere;
  `opening` 25N 30, 25H 10 6 10; `keleseth heals` 25H 2 3 3; `hymn on
  landing` 25H 1 6 0; `nitro boosts` n/a.

**New coordinates** (not navprobed here): Valanar's spot (4678.38,
2762.50, 364.086) and Taldaram's (4678.38, 2749.00, 363.798), lattice nodes
9 and 5; stacks (4666.69, 2782.75, 362.267) node 21 and (4655.00, 2762.50,
361.189) node 13; node 42 (4655.00, 2749.00, 361.187), the old Valanar spot;
stage nodes 43-46 (4690.07, 2742.25 / 2755.75 / 2769.25 / 2782.75,
364.086) and 47 (4701.76, 2762.50, 364.086), from trace positions there.

**Next window should show:** 25N still at 8 of 10 clean per design (else
decision 80 backs out); `--guide` passing `tank jobs`, `stair-top tanks`,
`stacks`, `opening` everywhere, `keleseth heals` on most 25H pulls, `hymn
on landing` on most pulls with a landing, `nitro boosts` with every use
`thrown` or `bomb`; 25H ESL deaths under 182 and Kinetic Bomb under 28;
`--offspot` shorter spans; the arms warrior's deaths to Taldaram's melee
(Q10).

**Questions** (each keeps the current tactic until answered):

- Q10: Taldaram on the arms warrior or back on Valanar's tank? His melee
  out-hits a DPS warrior's health on non-tanks (above), so the warrior may
  die in the first seconds he holds Taldaram, and Taldaram then walks into
  the raid. Recommend: keep it for one window and back it out to Valanar's
  tank at both sizes if the warrior dies to Taldaram's melee in most pulls;
  the split's point, no double swing on one tank, comes back only with a
  second real tank.

## Round 11 (build `f094c7a60`)

Read: window reports `w145-blood-prince-council-25n-job11.md` and
`-25h-job12.md` (60 pulls), every trace through `--guide`, `--tanks` and
`--swings`; Taldaram's swings on his holder; Shock Vortex 38422 spawns
against the stack and tank spots; Divine Hymn priests' movement round each
landing; the Flames mass deaths.

**Deaths** (25N/25H, 30 pulls each): Taldaram melee 167/306 (every pull),
Shadow Prison -/236, Valanar melee 44/133, Empowered Shadow Lance -/99,
Flames 60 (7 pulls)/73, Kinetic Bomb -/61.

**Verdict on r10** (per composition): failed. 25N clean A 10→7, B 10→6,
C 8→9; 25H kills A 4→0, B 4→0, C 5→0. `tank jobs` failed in all 60 pulls:
the DPS warrior held Taldaram 1-13% of the time.

**Picked:**

1. Tank jobs and opening (30/30, 29/29). Taldaram one-shots the DPS
   warrior: 45.8k at 1.7 s (25N, 12k overkill), 48.6k at 5.2 s (25H),
   against 35-37k. A revived warrior is dealt him again. Loose, he one-shots
   healers (54-74k): all four 25N wipes start with 2-3 healers dead by 0:14.
   Fix: backed out to Valanar's tank at normal (decision 80). Heroic keeps
   decision 79's warrior until the user answers Q11 (the review reverted a
   heroic back-out resting on Q10's unanswered recommendation). Paired
   swings that killed on `f094c7a60`: 4 of 145 at 25N, 10 of 76 at 25H.
2. Stair-top tanks. A vortex on Valanar's spot left his tank no stand: on
   iccn20 one 1.9 yd off it (51-82 s) matched 56-89 s off the spot, up to
   37 yd; on iccn27 two such vortices matched 17 s and 7 s off-spot spans.
   Fix: `TankStandClear` stands a Valanar or Taldaram owner 14.75 yd from
   the covering vortex, toward the spot, else toward itself. The reader
   also measured Taldaram against his own spot while Valanar's tank holds
   him at Valanar's, and counted samples with the prince off its owner.
3. Divine Hymn after landings (32 pulls). A landing knocks the stacked
   priests, who walk back; `CanCastSpell` refuses a channel while moving.
   At 74 of 142 priest-landings with Hymn ready the priest moved through
   80% of the 4 s window; Hymn followed 27 of 104 landings. Fix: the trigger
   counts a moving priest and the action stops it before the channel. Left
   out (review): a priest still in a knockback's flight (a stop cuts the
   spline mid-air) and a ball victim or soaker (stopped, it stays in the
   ball's way, and its next ball walk cuts the channel, wasting the cooldown).
4. Stacks (reader). A Shock Vortex lands on a random player, so on the
   stack (15 of 25 there), and lives 30 s: the stack node sat under one for
   28-66% of phases and the bots rightly took the next node. The check now
   measures them against their median while a vortex covers the spot.

Not root-caused this round: `vortex spread` (failed 7-14 knockbacks a cast
already on `6e62e1cd2`), `kinetic bombs`, `aura mastery`, the Flames stack
deaths (one loose Taldaram, one after a landing).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesTanks.cpp` and `BloodPrincesTick.cpp` (warrior pick heroic
only), `BloodPrincesStands.cpp` (`TankStandClear`),
`BloodPrincesDefensives.cpp` and `BloodPrincesActions.cpp` (Hymn while
moving). Reader: `tank jobs` each prince on a tank (Taldaram on a DPS
warrior on heroic), `stair-top tanks` per owner, `stacks` vortex-aware, with
tests. Corrected rules on `f094c7a60` (pass 25N/25H): `stair-top tanks`
20/11, `stacks` 29/19, `tank jobs` 24/0.

**Next window should show:** 25N back at 8 of 10 clean per design;
Taldaram melee at 25N near `f1cd37a61`'s 6; `--guide` passing `tank jobs`
and `opening` every 25N pull, `stair-top tanks` and `stacks` most, `hymn on
landing` every pull with a landing; `--swings` killing pairs at 25N near 0.
25H stays on the warrior until Q11.

**Questions** (each keeps the current tactic until answered):

- Q11: heroic still puts a DPS warrior on Taldaram (decision 79). It died
  to his melee in all 30 25H pulls on `f094c7a60`, one swing (45.8-48.6k)
  out-hitting its 35-37k, then Taldaram one-shot healers: 25H kills went
  from 13 to 0. Back it out at heroic too, and who holds Taldaram then? (a)
  Valanar's tank holds both, as normal now does; (b) decision 18's split
  back, a tank each on Valanar and Taldaram and a DK DPS stand-in on
  Keleseth (13 kills on `f1cd37a61`, but 182 Empowered Shadow Lance
  deaths); (c) Keleseth's tank also takes Taldaram. Recommend (a) for one
  window, judged by `--swings`: ask again with (b) if paired swings kill
  the tank in over a quarter of 25H pulls (18 in 14 of 30 on `d98c29b4a`).

## Round 12 (build `f6aff54e5`)

Read: window reports `w147-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls), every trace through `--guide`, `--tanks` and
`--swings`; the casts and heals before Taldaram left his owner in the
opening; every Inferno ball's birth, chase, mark, its distance then and the
redirect auras live on the mark; the walks of ball victims mid-chase.

**Deaths** (25N/25H, 30 pulls each): Flames 108 (7 pulls)/95, Taldaram
melee 31 (10)/288 (30), Shadow Prison -/243, Valanar melee 15/131,
Empowered Shadow Lance 2/96, Kinetic Bomb 2/53, Shadow Lance -/17, Shock
Vortex 1/14, Glittering Sparks -/11.

**Verdict on r11** (per composition): held for its mechanic at 25N. `tank
jobs` 0 to 30 of 30, Taldaram melee 167 to 31; clean A 7 to 7, B 6 to 9, C
9 to 7, kills A 10 to 8, B 7 to 9, C 9 to 9: Flames, not the roster, made
every unclean pull. 25H unchanged (the warrior kept): `tank jobs` 0/30, no
kill.

**Stuck check:** prince melee was picked in r10, r11 and r12, each a user
roster decision (79, 80, 137); this round builds 137, so not stuck.

**Picked:**

1. Tank jobs at 25H (30/30): decision 137, the warrior pick removed.
2. Opening at 25N (8/30). Taldaram left Valanar's tank for a healer
   0.7-3.5 s in, the owner having cast nothing on him in any failing pull
   (3 casts on iccn3 and iccn6, where he stayed). In design A the owner's
   Hand of Reckoning went on Valanar at about 1 s, so it was on cooldown
   when Taldaram left at about 3 s; on
   iccn13 the owner dealt 6.2k, all to Valanar, against healers' 13.7k and
   6.9k of healing. `OwnedPick` sent an owner to an idle prince only once he
   was off it. Fix: an owner of two takes the idle one whose threat lead
   over anyone else is under 1.5, until 2 (`lead`), before the empowered
   one (`BloodPrincesTanks.cpp` `OwnedPick`, `ThreatLead`).
3. Flames (every unclean 25N pull). `--infernos`, new, on all 60 pulls:
   97 25N Inferno balls, 9 deadly. (a) 4 turned at once to a tank in the
   melee, the target of a Misdirection or Tricks of the Trade live on the
   mark (iccn19: MD 75.5 s, 35079 until 79.93, chase 79.8, 9 dead; 25H 2
   more, 25 dead): the core honours a redirect on the ball's 1000 threat.
   Fix: `icc bpc ball redirects` blocks them all fight (the opener's ends by 0:13 in every pull;
   the first ball comes at 0:20). (b) 15 balls (10/5) went off on a mark that walked
   in during the 3 s wait, 97 deaths (75 at 25N): iccn25 Keleseth's tank on
   a nucleus walk 20.1 to 2.7 yd, 22 dead; iccn5 and iccn12 melee reach, 22
   and 9; iccn22 a ranged stand walk, 20. Fix: `icc bpc ball keep out`
   holds bots 16.5 yd or more off a waiting Inferno ball to vortex dodges,
   and `icc bpc ball wait` stops their walk already ending inside
   (`BloodPrincesFlames.cpp`, `bpc.wait`). (c) 559 of 1011 victim chases had
   another walk between ball steps (reach spell, reach melee, stand),
   iccn27's victim alternating its ball walk and reach melee each tick. Fix:
   `icc bpc ball victim hold`. Left open: 77 of 156 Inferno and 130 of 344
   plain balls switched victims, mostly to healers by healing threat
   (iccn27, 13 dead in the stack); no lever short of moving the stack.

Not root-caused this round: `vortex spread`, `kinetic bombs`, `vortex
dodge`, `aura mastery`, `lance externals`, `keleseth heals`, `shadow
prison`, nucleus thefts and stacks.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesTanks.cpp`/`.h` and `BloodPrincesTick.cpp` (warrior pick gone,
`lead`), `BloodPrincesTargets.cpp` (`bpc.target` from the pick),
`BloodPrincesFlames.cpp`/`.h`, `BloodPrincesTriggers.cpp`/`.h`,
`BloodPrincesActions.cpp`/`.h` (`icc bpc ball wait`),
`BloodPrincesDefinition.cpp` (victim hold, keep-out, redirect block).
Reader: `--infernos` (out of `--summary`, already up to 3.3 KB), `lead`,
`tank jobs` on a tank at heroic too, with tests.

**Next window should show:** `--infernos` no `redirect` or `walked in`
ball and `bpc.wait` stops on balls that had a walker; 25N back at 8 of 10
clean per design; `--guide` `opening` every 25N pull, `tank jobs` every
pull at both; `--targets` `lead` spans on Valanar's tank; `--swings`
killing pairs in under a quarter of 25H pulls (else the split question,
decision 137); `inferno away` up with victims moving only for their ball.

## Round 13 (build `f12edcb70`)

Read: window reports `w148-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls), every trace through `--guide`, `--infernos`,
`--swings`, `--spread`, `--nucleus`, `--landings` and the new `--prison`;
the postmortem of every 25H pull; each Shadow Prison tick against the walk
or knockback before it; each Shock Vortex hit against its victim's mover;
slot changes by cause; the opening casts of iccn2 and iccn25.

**Deaths** (25N/25H, 30 pulls each): Shadow Prison -/272 (29 pulls),
Taldaram melee 24 (11)/223, Valanar melee 11/135, Flames 14 (4)/89,
Empowered Shadow Lance 7/82, Kinetic Bomb 7/57, Shadow Lance -/26, Shock
Vortex 2/18, Glittering Sparks 1/13, Empowered Flare -/9.

**Verdict on r12** (by mechanic): redirect block held (0 redirect balls,
6 before); keep-out and wait held (walked-in balls 15 to 1, iccn28 the one:
its mark's melee reach 16.7 to 4.3 yd, 9 dead; 25N Flames 108 to 14);
victim hold no change (`inferno away` 18/29, 13/23 failing); `lead`
partial (`opening` 25N 8 to 6, A 3, B 3, C 0); decision 137 moved `tank
jobs` 25H 30 to 16 failing (A 6, B 6, C 4) but paired swings killed
Valanar's tank in 14 of 30 25H pulls (icch1-6, 16, 20, 21, 23-26, 28),
over the quarter: Q13. 25N clean A 8, B 10, C 10.

**Stuck check:** Prison and vortex dodge were not picked in r11-r12;
opening picked r12 and r13 for different causes (threat lead, then taunt
order); prince melee is the roster question (Q13). Not stuck.

**Picked:**

1. Shadow Prison (25H 29/30, 272 deaths, first at a median 1:41). 224
   deaths took half or more of their damage from it; mover at death:
   ranged stand walk 78, healer stand walk 54, melee reach 47. Prison by
   what moved the member: ranged 61% stand walks, healers 56%, melee 53%
   reach melee; stand walks were slot changes outside a phase change
   36.5% (returns to the stack node as a vortex ends, opening churn),
   phase relocations 31%, returns after a bomb 9%. Non-owners took 40-45%
   of it from walks at 6 stacks or more that no duty forced: `icc bpc
   prison hold` passes reach and every encounter mover at any stack. Fix:
   `icc bpc prison rest` (`IsBpcPrisonResting`, `BloodPrincesStands.cpp`):
   a heroic duty bot owning no prince, at 6 stacks, with no Empowered
   Shock Vortex cast, ball, soak, bomb or nucleus walk due and outside
   12.5 yd of every vortex, moves only by the dodge (spell movers held
   too); `bpc.rest`. Owners left out (Q9, Q15).
2. Vortex dodge (24/22). First hits: 25N ranged and healers standing 346,
   melee after a dodge 136, stand walks 78, melee reach 29; 25H melee after
   a dodge 132, standing 127. After about 90% of melee hits the dodge was
   followed by reach melee (25N also set behind) back in: the dodge took
   spots to the target's reach plus 4 yd (5.75 yd from a prince's centre,
   `MELEE_KEEP`, `BloodPrincesVortex.cpp`) while reach melee fires past
   both reaches plus 0.75 (4 yd). Fix: the melee dodge keeps to melee reach
   less 0.5 yd; `icc bpc melee vortex hold` blocks reach, set behind, rear
   flank, formation moves and charge for a non-tank melee bot owning no
   prince whose prince stands within 12.5 yd plus melee reach of a vortex;
   the dodge node walks such a bot out of range straight to the nearest
   clear spot in range whose path keeps 12.5 yd off every vortex
   (`rejoin`). Standing ranged hits (a bomb landing knocking the stack in,
   iccn1 94.6 s) left open.
3. Opening at 25N (6/30). iccn2: all three on a healer at 0.46 s, the
   warrior owner's Heroic Throw, Charge and Taunt on Valanar (0.6-0.9 s),
   Taldaram on healers until a taunt at 6.24 s; iccn25: Hand of Reckoning
   on Valanar at about 1 s, Taldaram to a healer at 3.02 s, the taunt on
   cooldown. `GetBpcPrinceToTaunt` took the first prince off the owner in
   V, T, K order, Valanar, whom the resolver's `recover` damage brings back
   anyway. Fix: princes without the Invocation first
   (`BloodPrincesTanks.cpp`). Review: this covers iccn2, iccn17 and
   iccn23, where Taldaram was off the owner too when it taunted Valanar.
   In iccn13, iccn25 and iccn28 Taldaram was on the owner then (iccn25
   1.13 s) and turned on a healer 2-3 s later with the taunt on cooldown:
   the thin `lead` of r12, still open.

Not root-caused: `kinetic bombs` (164 landings, mixed: 64 with the duty
bot out of reach as the window opened, in-reach late or missing casts),
`lance externals`, `aura mastery`, `inferno away`, `hymn on landing`,
`keleseth heals`, nucleus stacks and thefts. `vortex spread` is capacity
(Q14).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesStands.cpp`/`.h` (rest), `BloodPrincesVortex.cpp`/`.h`
(dodge reach, hold, `rejoin`), `BloodPrincesTriggers.cpp`,
`BloodPrincesActions.cpp`, `BloodPrincesTanks.cpp` (taunt order),
`BloodPrincesDefinition.cpp` (two rows). Reader: `--prison` (out of
`--summary`), `bpc.dodge` `rejoin`, `bpc.rest`, with tests.

**Next window should show:** `--prison` `rest` time on non-owners, their
Prison mostly knockbacks and duty walks, and 25H Prison deaths far under
272; `--guide` `vortex dodge` passing most pulls and `--spread` `rejoin`
dodges with no melee hit right after a dodge; `opening` failing at most 3
25N pulls, none with Taldaram on a healer as the owner's taunt goes out;
25N at the done rule; 25H prince damage not lower (melee held off a
vortex).

**Questions:**

- Q13: paired swings killed Valanar's tank in 14 of 30 25H pulls,
  decision 137's trigger. Back to decision 18's split (a tank each on
  Valanar and Taldaram, a DK DPS stand-in on Keleseth; 13 kills on
  `f1cd37a61`, 0 since)? Recommend the split at 25H.
- Q14: at 25 only stage nodes 44-46 are free within 28 yd of the melee
  west of Valanar, so 5 of 8 melee runners share ranged nodes in an
  Empowered Shock Vortex. (a) Runners without a free node run past his
  30 yd, (b) more stage nodes once navprobed, (c) ranged farther out in his
  phase. Recommend (a).
- Q15: should a prince's owner rest too? Keleseth's took 33.2M of Prison
  over 30 25H pulls, 73% from walks at 6 stacks or more. Recommend resting
  at 6 stacks outside his phase, nucleus walks included, decided with Q9.

## Round 14 (build `5d8570dba`)

Read: window reports `w149-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide` against
`f12edcb70`'s, `--landings`, `--prison`, `--standins`; prince victims,
positions and taunt casts over the first 15 s of every failing `opening`
pull (now `--opening`).

**Deaths** (25N/25H, 30 pulls each): Taldaram melee 16 (6 pulls, first at a
median 0:04: the opening)/294 (28),
Valanar melee 13 (1, the iccn14 wipe)/237 (29), Shadow Prison -/96 (29),
Empowered Shadow Lance 8/90, Flames 7 (3)/50, Kinetic Bomb -/34, Shadow
Lance -/30, Empowered Shock Vortex 3/10, Glittering Sparks -/9, Shock
Vortex -/7.

**Verdict on r13** (by mechanic): Prison rest held (25H deaths 272 to 96,
non-owners resting 50-71 s each); what is left lands on owners (tanks,
Keleseth's bear up to 51 stacks, 55% of it after nucleus walks: Q15) and
stand-ins. Dodge into melee range partial: hits a vortex 25N 4.06 to 2.54
(`vortex dodge` failing 24 to 21), 25H 2.83 to 2.67 (22 to 25). Taunt
order not enough: `opening` 6 to 5 at 25N, 8 to 9 at 25H. 25N clean A 10,
B 9, C 10; 25H 4 kills, one clean.

**Stuck check:** `opening` is now picked a third round (r12 `lead`, r13
order, r14 reach and cooldown): still failing next round means stuck.
Prison was picked once (r13) and fell by two thirds.

**Picked:**

1. Opening (5/9). Two modes. (a) Design B (iccn17, 23, 29, icch2): healing
   threat (iccn17 Empowered Renew at 0.28 s) turns all three or Valanar and
   Taldaram on a healer at 0.4-0.8 s; the warrior's taunt at about 0.9 s
   goes to Valanar, as Taldaram stands 30.3-33 yd off, 5 yd behind him,
   outside `GetBpcPrinceToTaunt`'s exact 30 yd; Taldaram stays on healers
   until the next taunt at 6-7 s (iccn17: one 51k swing). (b) Design A
   (iccn19, 28; icch1, 4, 10, 13, 16, 19, 28): Valanar turns on the
   enhancement shaman (every 25H A pull) or a felguard at about 1 s, the
   paladin's Hand of Reckoning goes to him, Taldaram leaves for a healer
   1.8-3.8 s in with the taunt on cooldown and stays until 6.2-8.3 s. Fix
   (`BloodPrincesTanks.cpp`): the taunt reads its spell's reach with both
   combat reaches; while an idle prince on the empowered one's victim is
   still moving within 5 yd past that reach, the taunt waits for it;
   with the class taunt on cooldown a paladin owner casts Righteous
   Defense (31789, 8 s, 40 yd) on the member its prince is on, idle first,
   only while every attacker of that member is its own prince (it taunts
   all of them). Warriors' Mocking Blow stays unused (Known gaps).
2. Decision 154 (the user's answer to Q9). 25H stand-ins held Keleseth 63
   times (median 10.8 s); 37 died holding him, 8 to Shadow Prison (icch18
   71.8 s, icch25 162.1 s at 4-6 stacks), 11 to Empowered Shadow Lance.
   Fix (`BloodPrincesStands.cpp`, `BloodPrincesDefinition.cpp`): on heroic
   a non-tank holding Keleseth skips the walk to his spot while a healer
   stands within 36 yd (38 once staying), and `icc bpc stand-in stay`
   blocks its reach and charge; nucleus walks unchanged.

Not root-caused: `kinetic bombs` (landings 25N 67: duty bot in reach and
cast within 2 s 21, out of reach and cast within 2 s 16, out and late 8,
out and no cast 7; 25H 118: out and no cast 32, in reach and no cast 26,
in reach and cast within 2 s 24), `hymn on landing` 25N 11 to 19 (one
build), `lance externals`, `aura mastery`, `inferno away`, `keleseth
heals`, nucleus stacks and thefts. `vortex spread` is capacity (Q14);
25H `tank jobs` and `prince holds` read tank deaths (Q13).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h` (reach, wait, `GetBpcDefenseTarget`),
`Jobs/BloodPrincesCommon.h` (the spell id), `Classes/BloodPrincesActions.cpp`
and `BloodPrincesTriggers.cpp` (Righteous Defense through `icc bpc prince
taunt`), `Jobs/BloodPrincesStands.cpp`/`.h` and `BloodPrincesDefinition.cpp`
(decision 154). Reader: `--opening` (out of `--summary`), with tests.

**Next window should show:** `--opening` Taldaram off a tank about 1 s at
most, Righteous Defense casts in A and C openings, `opening` failing at
most 2 pulls a difficulty; `--standins` heroic stand-ins holding longer,
Shadow Prison deaths on them under 8 and `--prison` their walks mostly
nucleus walks; `--flicks` Keleseth not leaving a staying stand-in for a
healer; 25N at the done rule; 25H Prison deaths at most 96.

**Questions** (open since round 13, not built):

- Q13: paired swings killed Valanar's tank in 14 of 30 25H pulls on
  `f12edcb70`, decision 137's trigger; on `5d8570dba` prince melee killed
  531 at 25H. Back to decision 18's split (a tank each on Valanar and
  Taldaram, a DK DPS stand-in on Keleseth)? Recommend the split at 25H.
- Q14: 5 of 8 25-man melee runners share ranged nodes in an Empowered
  Shock Vortex. (a) Runners without a free node run past his 30 yd, (b)
  more stage nodes once navprobed, (c) ranged farther out in his phase.
  Recommend (a).
- Q15: should a prince's owner rest at 6 Shadow Prison stacks too?
  Recommend resting outside his phase, nucleus walks included.

## Round 15 (build `852104884`)

Read: window reports `w150-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--swings`,
`--standins`, the new `--scatter`; `--opening` on the 5 failing pulls;
scratch scans of 25H Prison damage and deaths by owner, lattice holes near
the melee stand and bot ground samples at each.

**Deaths a pull** (25N/25H): Taldaram melee 0.17/9.6, Valanar melee
0.27/8.7, Shadow Prison -/3.6, Empowered Shadow Lance 0.03/3.3, Shadow Lance
-/1.0, Flames -/0.8, Kinetic Bomb -/0.7, Empowered Shock Vortex 0.03/0.5,
Shock Vortex -/0.4. 25H: 26 wipes at 29-33 deaths, kills with 8-13.

**Verdict on r14:** `opening` partial: 25N 5 to 2 (B iccn23 a paired
swing at 0:04; C iccn27 Righteous Defense at 1.3 s, Taldaram on healers
4.5-8.2 s), 25H 9 to 3 (B icch26, icch29 paired swings at 0:03; C icch12
the tank under both princes at 0:04.5); design A clean at both. Decision
154 held: 6 stand-in Prison deaths. 25N clean A 10, B 10, C 10.

**Stuck check:** `opening` picked r12-r14 and still failing: stuck, not
picked; 4 of its 5 are Valanar's tank dying under both princes, the 3 at
25H now split by 161.

**Built** (the user's answers):

1. Decision 161. `--swings`: pairs killed Valanar's tank in 14 of 30 25H
   pulls (A 5, B 5, C 4; icch26 0:03.558 39.2k + 38.7k against 60.7k),
   over the quarter. `AssignTanks` (`Jobs/BloodPrincesTanks.cpp`) takes
   `SplitsPrincePair` (heroic and 25-man): with two living tanks the first
   holds Valanar, the second Taldaram, `PickStandIn` Keleseth unless a third
   tank lives; a lone bot beside a human holds Valanar, the human Taldaram.
   One living tank falls back to both plus the stand-in. 10H keeps one tank
   on both (the decision names 25H). Review: a bot holding Valanar alone
   also keeps node 5 free and in healer reach (`TaldaramOwnSpot`), so a
   human on Taldaram gets the spot a bot would.
2. Decision 162. Holes at least 13.5 yd from every node within 32 yd of
   the melee stand (4675.5, 2762): only (4678.38, 2735.50) and (4701.76,
   2776.00) are lattice points within 28 yd of Valanar's spot; (4701.76,
   2749.00) has no ground sample within 1.5 yd (dais edge), the rest lie
   35.7 yd off. Ground: (4678.67, 2735.52, 362.43) held 2 s on iccn27
   `631_91`, (4678.48, 2735.51, 362.40) on `631_111`; (4702.01, 2776.08,
   364.09) held 1.8 s on icch2 `631_62`, (4701.77, 2776.39, 364.09) on
   `631_86`. In reach at cast start: 48 for 283 of 698 25N and 80 of 607
   25H melee runners, 49 for 205 and 76. Nodes 48 (4678.38, 2735.50,
   362.40) and 49 (4701.76, 2776.00, 364.086) appended to `ICC_BPC_NODES`
   (`Jobs/BloodPrincesCommon.h`); the stage is now every node from
   `BPC_STAGE_FIRST_NODE` 43 (`InMeleeField`, `Jobs/BloodPrincesStands.cpp`),
   so 48 is melee only though not behind his spot.
3. Decision 163. Owners took 20.1M (30%) of 25H Prison damage and 30 of 107
   Prison deaths. `OwnerMayRest` (`Jobs/BloodPrincesStands.cpp`): an owner
   rests outside Keleseth's phase while every prince it owns is on it and a
   healer stands within 38 yd (else 10 s still costs the prince or the
   owner); the rest no longer exempts nucleus walks, which only Keleseth's
   owner has; a resting owner spends no `thrown` Nitro Boosts. Review: the
   rest passes `icc bpc nucleus` with its walk held (`GetBpcNucleusWalk`),
   so a resting spell grabber still casts at a nucleus in reach.
4. Reader: `tank jobs` counts Keleseth on his stand-in (the guide's warlock;
   under 161 it would fail every 25H pull by design); `--scatter` (per
   landing: runners by role, sharing, stage nodes), with tests. Baseline:
   melee runners sharing 367 of 698 (25N), 338 of 607 (25H).

Not root-caused: `kinetic bombs`, `vortex dodge`, `aura mastery`, `inferno
away`, `lance externals`, `hymn on landing`, `keleseth heals`, nucleus
thefts and stacks, 25H `stacks` (8).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h`, `State/BloodPrincesTick.cpp`,
`Jobs/BloodPrincesCommon.h`, `Jobs/BloodPrincesStands.cpp`. Reader and
tests as above.

**Next window should show:** 25H `--tanks` Valanar on the main tank,
Taldaram on the second, Keleseth on a DK stand-in from the opening;
`--swings` no killing pair while both tanks live; `tank jobs` and `prince
holds` passing most 25H pulls; more 25H kills than 4. `--scatter` 48 and 49
taken, fewer runners sharing; `vortex spread` still failing (Q16).
`--prison` `rest` on owners outside Keleseth's phase, owner Prison deaths
under 30, 25H Prison deaths under 107. 25N at the done rule.

**Question:**

- Q16: nodes 48-49 are all the lattice fits within reach, so many melee
  runners will still share a node in an Empowered Shock Vortex (53-56% on
  `852104884`); decision 162's aim, none sharing, is out of reach this way.
  The nodes 13.5 yd round Valanar's spot (5, 8, 14, 15; 5 is Taldaram's
  spot at 25H) are ranged nodes and the ones runners share most. (a)
  Runners without a free node run past his 30 yd (only normal's 4.5 s cast
  leaves time), (c) ranged leave those to the melee in his phase, taking
  nodes 20-28 yd off him, or (d) accept the sharing. Recommend (c): 8
  melee then fit on them plus stage nodes 43-49. Answered: plan decision
  185, (c).

## Round 16 (build `347e9b710`)

Read: window reports `w151-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--standins`,
`--scatter`; `--opening` and `--flicks` on the 25H pulls and on iccn12,
iccn16; scratch scans of the first 15 s (prince victims, owner hits and
walks), Empowered Shadow Lance deaths against stand-in lives, stand-in
damage dealt, flicks by class, Prison deaths by role, node distances from
Valanar's spot.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.07/9.0, Taldaram
melee 0.53/5.0, Shadow Prison -/4.6, Valanar melee 0.53/3.2, Flames
0.47/1.8, Kinetic Bomb 0.07/1.8, Shadow Lance 0.03/1.3, Empowered Shock
Vortex 0.1/0.7, Shock Vortex -/0.5. 25N: one wipe (iccn23, B). 25H: 26
wipes at 29-34 deaths; kills icch2 and icch6 clean, icch25 10, icch26 13.

**Verdict on r15** (25H, A/B/C):

- 161 held for its cause: `tank jobs` and `prince holds` failed 4/7/3
  (25 and 20 of 30 on `852104884`), each Keleseth's stand-in at 41-80%;
  pairs killed a tank in 7 of 30 (14), each after the other fell;
  Taldaram melee deaths 287 to 149, Valanar's 261 to 97. Kills 1/2/1 (4
  again). Empowered Shadow Lance deaths 98 to 270: Q17.
- 162 partial: node 48 taken by 39 (25N) and 20 (25H) runners, 49 by 30
  and 15; melee runners sharing 367 of 698 to 336 of 711 (25N), 338 of 607
  to 290 of 584 (25H); `vortex spread` 30/30 both.
- 163 partial: owner Prison deaths 30 to 26; 25H Prison deaths 107 to 138
  (healers 50, ranged 45, melee 17, owners 26), pulls longer (median 3:40
  to 4:29).

**Stuck check:** `opening` was stuck after r12-r14 on Valanar's tank dying
under both princes. At 25H it now fails 10 of 30 (3 on `852104884`) from a
cause 161 brought: the second tank taunts Taldaram and walks to node 5.
Fixed as part of 161, not a fourth try at the old causes. Empowered Shadow
Lance: stuck rule waived (51); its cause is plan-level (Q17).

**Picked:**

1. The owner's first walk. 25H Taldaram turned on healers at 4.0-5.0 s for
   3.1-5.3 s in 10 pulls (B 3, C 7), a healer dead in 9: the bear Growled
   him at about 1.3 s, walked for node 5 landing one Maul, and the lend
   ran out with healing threat ahead; design A's DK Icy Touched on the way
   (2.3 s at most). 25N iccn12 (Taldaram after Righteous Defense) and
   iccn16 (Keleseth) the same. Cause: `UpdateStand` walks an owner to its
   spot as soon as every prince it owns is on it, a taunt's lend included.
   Fix: `LeadsOwnPrinces` (`Jobs/BloodPrincesTanks.cpp`, `ThreatLead` 1.5
   on an idle prince, 1.1 on the empowered one, as a melee bot needs 110% to
   take him); until an owner first parks on its spot with its current set, it
   walks only on that lead or 6 s after it got them all, and fights where
   it stands short of that (`Stand::arrived`, `holdingMs`, probe
   `bpc.lead`). Every difficulty (decision 30). Review: the 25H stand-in
   never waits (`StandInStays`): its stand is the walk back into healer
   reach, which mostly ends short of its spot, so each flick would restart
   the hold; `--opening` lists a `go` only after a `wait`.
2. Decision 185. `AssignSlots`: in Valanar's phase a ranged bot takes the
   nearest node 20-28 yd (hunters 32) off him and keeps one down to 18;
   stage nodes cost 1000, so a ranged bot takes one only with no other
   free. `UpdateScatter`: a ranged runner takes no node under 20 yd off
   him. Capacity: the band holds 4, 13, 21 (23.4 yd) and 20, 22, 42 (27 yd)
   off the stage against 10 ranged (A, B) or 9 (C), so 3-4 take stage
   nodes 43, 46, 47 (23.4 yd) or 48, 49 (27 yd); 5, 8, 14, 15, 44 and 45
   are then the runners'. Node 47 lies about 54 yd from healer node 3.

Not root-caused: `kinetic bombs`, `aura mastery`, `vortex dodge`, `inferno
away`, `lance externals`, `hymn on landing`, nucleus thefts and stacks,
`stair-top tanks`, 25H `stacks`.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h`, `Jobs/BloodPrincesStands.cpp`,
`State/BloodPrincesState.h`. Reader: `--opening` lists `bpc.lead` changes,
with a test. No new fixed coordinates.

**Next window should show:** `--opening` `bpc.lead` `wait` on owners from
their taunt, then `go` within 6 s; 25H Taldaram off a tank about 1 s at
most and `opening` failing well under 10; no healer dead to a prince in the
first 15 s. `--scatter` no ranged runner under 20 yd off Valanar, fewer
melee runners sharing than 336 of 711 and 290 of 584; ranged on stage
nodes only as overflow, no ranged deaths out of healer reach there. 25N at
the done rule.

**Question:**

- Q17: at 25H Keleseth's DK stand-in stays where its last grab left it
  (154) while he casts from 13 yd, so it lands one or two Icy Touches a
  phase (median about 50k dealt) and holds him on Dark Command alone; each
  time a taunt's 3 s ends, braked DoTs and pets pass it (193 flicks on
  `347e9b710`). Empowered Shadow Lance killed 270 there: 71 stand-ins, 80
  others while a stand-in lived, 103 others within 15 s of one dying; the
  first DK stand-in died to it in about 19 of 30 pulls, to Prison in 6.
  (a) In his phase the stand-in walks into his melee reach once per hold
  and fights him there (154 kept outside his phase), (b) it fights from
  its spot in Frost Presence (threat +45%, damage taken -10%), little
  damage to multiply, or (c) leave it. Recommend (a): its full damage is
  threat no braked bot passes, for one walk of about 10 yd. Answered: plan
  decision 195, (a).

## Round 17 (build `ab30657c7`)

Read: window reports `w152-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--opening`,
`--scatter`, `--standins`, `--flicks`, `--swings`; scratch scans of the
stand-in in Keleseth's phases (hold share, distance to him, walks by
action) and of ranged nodes' distance off Valanar at each Empowered Shock
Vortex landing.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.13/7.2, Taldaram
melee 0.17/5.1, Valanar melee 0.07/4.6, Shadow Prison -/3.6, Kinetic Bomb
-/2.7, Flames -/2.2, Shadow Lance 0.03/1.3, Shock Vortex -/0.6, Empowered
Shock Vortex 0.03/0.47, Glittering Sparks -/0.43. 25N: no wipe, iccn6 (C)
a kill with 7 (Keleseth's tank to Empowered Shadow Lance at 3:43). 25H: 27
wipes at 29-33 deaths; kills icch4 4, icch7 5 (A), icch27 7 (C); icch11 (B)
wiped at 7%.

**Verdict on r16:**

- `bpc.lead` held: `opening` failed 0 of 30 at 25N and 25H (3 and 10 on
  `347e9b710`); 25H Taldaram off a tank 0-1.2 s in the first 15 s (3.1-5.3
  s in 10 pulls), no death in the first 15 s. Keleseth still leaves the 25H
  stand-in for a healer about 4 s between its taunts there, no deaths.
- 185 built as meant: no ranged runner on a node under 20 yd off Valanar;
  ranged on held nodes at the landings 20-28 yd off him 649 of 766 (25N),
  614 of 837 (25H; 46 under 18 yd with Valanar dragged off his spot since
  the deal); ranged on stage nodes 325 and 274 times. Melee runners sharing
  336 of 711 to 391 of 733 (25N), 290 of 584 to 240 of 549 (25H): partial;
  `vortex spread` 30/30 both.

**Stuck check:** `vortex spread` was picked in r15 (162) and r16 (185),
both plan decisions, not this round. Empowered Shadow Lance: waived (51).

**Picked: decision 195.** On `ab30657c7` (54 Keleseth phases at 25H)
Keleseth sat on a stand-in 76% of his phase, a median 13.2 yd off it, within
5 yd 10% of that (per pull a median 6%; the 25N tank 53%); 153 flicks, 134
onto braked bots; `tank jobs` and `prince holds` failed 17 and 19 of 30,
each on Keleseth. The stand-in's walks in his phase: nucleus 451, dodge 92,
stand 87. Cause: `icc bpc stand-in stay` holds its reach and charge, so it
casts Icy Touch and Death Coil from where his chase stops; his
`AttackStartCaster(who, 10.0f)` chase has no minimum range, so he never
backs off a victim that closes in.

Change (`Jobs/BloodPrincesStands.cpp` `KelesethWalkIn`,
`State/BloodPrincesState.h`): while Keleseth is empowered and on a heroic
melee stand-in (DK, paladin) that has not stood in his melee reach since he
turned on it, its stand is the point at its melee range less 1.5 yd off him
on its side, at the floor's height there, held while a Shock Vortex covers
it; reaching melee range ends the walk for that hold (`bpc.walkin` `walk`,
`wait`, `in`, `none`), and a new hold or phase starts it again. The walk
back into healer reach keeps precedence, and the walk-in counts as staying
for its 36/38 yd hysteresis. A ranged stand-in keeps staying: its damage is
full from range. Nucleus walks outrank the stand (priority 7 against 4), so
a cut walk-in resumes; once in, a nucleus walk leaves it 13 yd off until the
next hold (once per hold, as decided). Heroic only: 154's stay is, and the
normal stand-in already fights in melee. Reader: `--flicks` adds the
owner's melee share in his phase, `--standins` `walked in N of M`, tests.

Not root-caused: `kinetic bombs`, `inferno away`, `aura mastery`, `vortex
dodge`, `lance externals`, `keleseth heals`, `hymn on landing`, nucleus
thefts and stacks, `stair-top tanks`, `stacks`, `shadow prison`, 25H
Keleseth on healers in the opening.

**Next window should show:** `--standins` `walked in` for most walks the
25H DK stand-in starts; `--flicks` it within 5 yd of him well over 6% of
his phase per pull, under 153 flicks; 25H Empowered Shadow Lance deaths
under 217, `tank jobs` and `prince holds` failing under 17 and 19; no rise
in stand-in Prison deaths (`--prison`). If nucleus walks keep it off him
most of his phase, the next question is a walk-in after each grab. 25N at
the done rule (its path unchanged).

Shared code: none.

## Round 18 (build `eb505e4c1`)

Read: window reports `w153-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--standins`,
`--flicks`, `--beams`, `--landings`; scratch scans of Shock Vortex hits
against each member's last walk, of Inferno Flames sizes, of the Inferno
victim's step up to the ball's switch, of bomb duty bots' reach at their
window, and of the beams the first stand-in lost before its death.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.4/7.4, Taldaram
melee 0.7/4.9, Shadow Prison -/3.9, Valanar melee 0.6/3.7, Flames
0.93/1.9, Kinetic Bomb 0.07/1.5, Shadow Lance 0.03/0.87, Empowered Shock
Vortex -/0.57, Shock Vortex -/0.2. 25N: wipes iccn1 (A, Flames at 4:14,
then the raid) and iccn18 (C, Taldaram's tank dead at 1:57); iccn21 (C) a
kill with 12. 25H: 23 wipes at 30-34 deaths; kills icch13, 19, 25 (A),
icch29 and three clean (B); closest icch6 (C) 4%.

**Verdict on r17 (decision 195):** held for its cause. `--standins` walked
in for nearly every walk started (a replacement stand-in now and then 0 of
1). Stand-in within 5 yd of Keleseth in his phase, per-pull median 23% (6%):
A 36.5%, B 14%, C 30.5%. Flicks 137 (153), 102 onto braked bots, 91
killed; `prince holds` fails 19 to 11, `tank jobs` 17 to 9. Lance deaths
222 (217), Prison 117 (109): the stand-in dies of its stacks, not its hold.
The first DK stand-in died to the lance in 21 of 30 (Prison 6, alive 3);
245 of 893 lances on stand-ins came under 3 stacks; beams lost in his
phases: aged out 134, holder died 123, out of 15 yd 49, taken 41. A landing
threw the first stand-in out of its nuclei's 15 yd before 9 of its 21
deaths (icch23: 49 yd at 1:59.5, 5 beams lost, dead at 0 stacks at 2:02).
Replacements start at 0 stacks and die to one lance. 25N held the done rule.

**Stuck check:** `vortex spread` was picked in r15 and r16 (plan
decisions), not this round; Empowered Shadow Lance waived (51); nothing else
picked three rounds running.

**Picked: `vortex dodge`** (51 of 60 failed). Shock Vortex hits on members:
637 at 25N (ranged 297, healers 163, melee 127, owners 50), 508 at 25H. On
slotted ranged and healers that were no ball victim, 315 and 177: 314 and
173 while moving, the last walk `icc bpc stand` in 305 and 172; 253 and 130
of those started outside the vortex and walked in (226 and 129 after it was
up), 62 and 47 started inside; spread over the phases. No node was within
14.25 yd of a vortex: the pick is right, the walk to it takes the straight
line through a live vortex (a phase change to the shared stack node, a node
re-dealt off a new vortex).

Change (`Jobs/BloodPrincesVortex.cpp` `FindBpcVortexDetour`,
`Classes/BloodPrincesActions.cpp` `IccBpcStandAction`): a stand walk whose
straight line cuts deeper into a vortex's 14.25 yd than either end walks via
the cheapest of 16 points 15.75 yd (then 19.25) off the nearest such vortex,
both legs clear of every vortex by the same rule, on floor within 2.5 yd of
the ends' heights and in sight of both; re-picked each tick, so it rounds
the vortex point by point and goes straight once clear; with no point it
walks straight (`bpc.detour` `around`, `blocked`, `none`). A walk starting
inside leaves outward first, since no leg may go deeper than where it
starts. Every mode: Shock Vortex is in all four. Reader: `--spread` counts
detours per bot; tests.

Review fix: no one point rounds a vortex from its edge to its far side, so
that walk went `blocked` and straight in. A 2D replay of 168 stand-walk
hits on 12 traces (5 25H, 7 25N): one point left 45 of the 156 starting
outside walking in. Now, with no such point, the walk hops to the ring
point whose clear first leg opens the line to the stand most, at least
0.5 yd over the straight line, its second leg clear of every other vortex
(`hop`): 23 walked in, each with a second vortex up, every walk arrived (a
hop past other vortices too looped in 15).

**Reader rules fixed:**

- `aura mastery` judged every Inferno explosion, but the bots cast it only
  for a stacked ball, and a soaked one hits for the plain base (largest raw
  hit 8.3-10.0k at 25N against a 10k base, 8.1-12.4k at 25H against 12k;
  stacked ones 15.5k up). Now only explosions over the base plus half a
  stack: fails 15 to 2 (25 n/a) and 25 to 9 (16 n/a).
- `inferno away` read the first victim's step to the ball's last sample,
  after the ball had switched and the victim walked back. Now up to the
  first sample on another victim: fails 17 to 14 and 22 to 17. The rest
  (tanks already clear, melee victims, steps at right angles) not
  root-caused.

Not root-caused: `kinetic bombs` (the last window to the explosion a median
3.3-4.3 s, under the 5 s meant, partly the explosion's reach above the bomb
target; another free ranged bot looked in reach in about 30 of 55 far cases,
but only in 2D), `lance externals`, `keleseth heals`, nucleus thefts and
stacks, `hymn on landing`, `stair-top tanks`, `shadow prison`.

**Next window should show:** `--spread` `detours around` and `hop` on
ranged and healers, few `blocked`; Shock Vortex hits on slotted ranged and healers well
under 315 (25N) and 177 (25H), `vortex dodge` passing well over 4 and 5 of
30; no more Empowered Shock Vortex sharing or late runners (`--scatter`);
`aura mastery` and `inferno away` near 2/9 and 14/17 fails on the new
reader. 25N at the done rule.

Shared code: none.

## Round 19 (build `72e8bfe59`)

Read: window reports `w154-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`; scratch scans
(now the reader's `--vhits` and `--infernos` soak columns) of each Shock
Vortex hit's way in, of each Inferno ball's soakers, Flare hits and stacks
left, of dealt soakers' reach to the path, of `blocked` detour spans, and of
Divine Hymn casts after landings.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.03/2.57, Flames
-/1.23, Shadow Prison -/0.63, Empowered Shock Vortex -/0.43, Taldaram melee
0.1/0.33, Valanar melee 0.07/0.1, Glittering Sparks -/0.1. 25N: 30 kills,
all clean. 25H: wipes icch10 (A, one Inferno killing 12 at 2:11, then the
raid) and icch27 (C, Empowered Shadow Lances from 0:51); kills over 5 deaths icch19, 25
(A), icch11, 23 (B), icch9, 12, 18, 24 (C); icch18 lost 15 to one Inferno,
icch12 8 to three.

**Verdict on r18 (stand walk detours):** held. `vortex dodge` passing per
composition, 25N A 9, B 4, C 7 of 10, 25H A 9, B 6, C 8 (4 and 5 of 30 on
`eb505e4c1`); Shock Vortex hits on members 637 to 199 (25N), 508 to 234
(25H); no hit left on an `around` or `hop` walk. 25N held the done rule.

**Stuck check:** `vortex dodge` picked r18 and r19; Empowered Shadow Lance
waived (51); nothing picked three rounds running.

**Picked: `vortex dodge`'s rest.** `--vhits` (25N/25H): a stand walk in 51/64,
46/36 on a `blocked` detour (5/28 on `none`); melee reach walking in 59/38,
80 of the 97 with the prince over 17.5 yd off the vortex, so the line, not
the end, crossed it (Taldaram 39, Keleseth 36, Valanar 16); knocked in by
a bomb 37/50, an empowered vortex 15/25, a vortex 6/24; nucleus walks in
10/9; dodges 10/9. `blocked` spans: 225, median 0.66 s, 193 with two
vortices up, 142 with the bot clear of every vortex, 5 scattering. Causes:
`FindBpcVortexDetour` (`Jobs/BloodPrincesVortex.cpp:276`) walks straight on
`blocked` (305); nucleus walks never asked it; `NearVortex` (58) held melee
only for a prince near a vortex, so reach took the straight line past one.

Change: `FindBpcVortexDetour` returns `Straight`, `Via` or `Wait`; with no
detour, a bot 12.5 yd clear of every vortex outside a scatter stops
(`IccBpcWalkAction::HoldForVortex`, `bpc.detour` `wait`), else walks
straight (`blocked`). `IccBpcNucleusAction` detours and waits too.
`NearVortex` also holds a melee bot whose line to its prince cuts deeper
into a vortex; `RejoinSpot` takes the nearest clear spot in range straight,
else via the detour (`PlanDetour`, shared with the stand walk).

**Picked: Flames (25H).** `--infernos`: 134 explosions, 106 switched
victim; of 117 balls with 3 of 3 soakers hit, one left stacks (icch10:
Taldaram dragged within 16.9 yd of the stacked victim, 5 Flares, 20 left, 12
dead); of 16 with fewer, 7 did, 24 deaths (icch18 4:26: 1 of 3, 7 Flares,
18 left, 15 dead, two soakers about 22 yd off the path with no soak point in
reach; icch12: 0, 2 and 1 of 3, 14, 10 and 13 left). Cause: `AssignSoak`
(`Jobs/BloodPrincesFlames.cpp:118`) ranked bots by distance to the line
(142) whether or not any soak point was in reach, and dealt once per ball
(129), never on its victim switch.

Change: `AssignSoak` deals only bots `PlaceOnPath` finds on the path or able
to reach a point in time, by walk, melee first, and deals again when the
ball's victim changes (`BpcState::soakVictim`). Stack distance (27 yd off
Taldaram's spot, about 10 yd of soak path) not asked: 116 of 117 fully
soaked balls left no stacks.

Every mode: Shock Vortex and Inferno balls are in all four. Reader:
`--vhits` (new section), `--infernos` soakers hit, Flares, stacks left;
tests.

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, `inferno
away`, the lance and nucleus checks, `hymn on landing` (the hymn's
conditions met, no cast), `stair-top tanks`, `shadow prison`, the 28 25H
stand walks in on `none`.

**Next window should show:** `--vhits` no stand walk in on `blocked`
(46/36), `bpc.detour` `wait` rows, melee walking in far under 59/38,
nucleus walks in under 10/9; `vortex dodge` passing over 20 and 23 of 30;
`--infernos` 3 of 3 soakers hit on nearly every ball, under 8 left with
stacks, 25H Flames deaths under 37; no rise in Shadow Prison or prince
melee deaths. 25N at the done rule.

Shared code: none.

## Round 20 (build `490b0daf0`)

Read: window reports `w155-blood-prince-council-25n-job1.md` and
`-25h-job2.md` (60 pulls), `w154` for `72e8bfe59`; every trace through
`--guide`, `--vhits`, `--infernos`, `--standins`; scratch scans (now the
reader's `--hymns` and `--refused`) of each landing's priests, casts and
actions, of soak and ball walks the movement lock refused, of stacked
balls' soakers and victims, of tank deaths after a `bpc.detour` `wait`.

**Deaths** (25N/25H, pulls): Flames 27 (3)/35 (8), Taldaram melee 20
(7)/20 (6), Empowered Shadow Lance 10 (4)/105 (12), Valanar melee 7
(3)/14 (6); 25H also Shadow Prison 33 (12), Shadow Lance 19 (7),
Empowered Shock Vortex 13 (9), Kinetic Bomb 11 (4). 25N: kills 29, clean
26; iccn5 wipe (one Inferno switched to a healer 14.7 yd off, 14 dead,
then the raid), iccn25 10 to one Inferno whose victim walked through it
on the phase stand walk (birth 14.3 yd, chase 4.0). 25H wipes icch16, 19,
20, 27, 28, 30 (icch30: Keleseth on healers from 0:06, stand-in 44-59 yd
off, 13 lance deaths from 1:33).

**Verdict on r19:** vortex part held, per composition: `--vhits` stand
walks in on `blocked` 46/36 to 1/0 (266/98 `wait` notes), melee reach
walking in 59/38 to 12/0, nucleus walks in 10/9 to 3/2, `vortex dodge`
fails 10/7 to 9/3. Waits did not kill tanks: 1 of 12 25N and 0 of 21 25H
tank deaths had a `wait` before them; 25N's are Valanar and Taldaram
swings on the normal main tank (iccn17 1:40, 23.4k + 25.5k from 80%).
Soak part partial: dealt soakers hit nearly always (hit under dealt 1/11
balls), but balls with nobody dealt 12 of 104 and 19 of 135 (0/88, 1/132),
with stacks left 5/104 and 14/135 (1/88, 9/132). The stacked ones had no
bot that could reach the path (iccn5 3:28.987, icch30 3:07.555, icch2
2:03.108) or the victim within 16.5 yd of the ball at the chase (iccn25,
17, 19), so reach-dealing lost none; melee-first dealing did put soakers
on reach walks the lock refused (below).

**Stuck check:** Flames picked r19 and r20; nothing three rounds running.

**Picked: `hymn on landing` (17/16).** `--hymns` on the scan: a Hymn
after 20 of 94 (25N) and 21 of 129 (25H) landings hitting 3 or more.
Every pull has two heal priests. icch4 0:52.240: Icheba in a Prayer of
Healing 0:55.0-0:57.2, Icheac walking with about the same hurt count,
no `icc bpc cast raid cover` from either. Cause: `HymnCoverDue`
(`Jobs/BloodPrincesDefensives.cpp:237` on `fca4e5815`) let each priest
defer to another free one with more hurt or a lower guid, which a priest
mid-cast never answers: `UpdateAI` returns while a cast is preparing
(`src/Bot/PlayerbotAI.cpp:342`), so no trigger runs until it ends.

Change: `AssignHymn` in the duty tick (`State/BloodPrincesTick.cpp`) deals
the landing's Hymn to one priest (`bpc.hymn`, same pick: free, most hurt
in 40 yd, at least 3, lower guid), kept while it stays free, released
when the 4 s window closes; `BreakHealForHymn` requests a spell interrupt
on that priest's preparing cast once Hymn is off its global cooldown;
`HymnCoverDue` fires only for the dealt priest.

**Picked: soak and ball walks refused (Flames).** `--refused` (25N/25H):
soak walks refused while turning over 45 degrees 3/62 (0/21 on
`72e8bfe59`), under reach melee 28 and stand walks 25 at 25H; soak moves
ok to refused 5/31 and 33/118 (10/1, 27/40). Ball-victim walks refused
turning 154/226 (139/250), under stand walks 83/119, ball 38/66, dodges
19/25: icch2 2:07 victim Ichcas got `fewest`, then `away` refused (`r`
`wait`), 7 dead. Cause: ball and soak walks go at `MOVEMENT_COMBAT`
(`Classes/BloodPrincesActions.cpp:266`, `345`), as stand walks and reach,
and `IsWaitingForLastMove` (`src/Ai/Base/Actions/MovementActions.cpp:1061`)
refuses a move not above the last one's priority while it runs.

Change: `IccBpcWalkAction::ClaimWalk` clears the last movement before a
ball or soak walk unless the walk in flight heads within 45 degrees of
the new point.

Every mode: landings and Inferno balls are in all four. Reader: `--hymns`,
`--refused` (sections, tests); the synthetic pull carries `bpc.hymn`.

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, `inferno
away`, the keep-out reading only a walk's end (iccn25), the lance and
nucleus checks (`lance externals` fails mostly on flicked non-owners at
0 stacks and owner lances at 2 stacks and full health, which the
strategy skips by its 25% floor: a reader rule to check next),
`stair-top tanks`, `shadow prison`, icch30 (question).

**Next window should show:** `--hymns` a dealt priest on nearly every
landing and a Hymn after most, `hymn on landing` failing far under 17/16;
`--refused` turned ball walks far under 154/226 and turned soak walks
next to none, soak moves mostly ok; 25H Flames under 35, 25N none or near;
no rise in vortex hits (193/146), Shadow Prison or prince melee deaths.
25N at the done rule.

Shared code: none.

**Review.** The Hymn cause holds for few misses. icch4 0:52: Icheac and
Icheba stood 0.4 yd apart with equal hurt counts (6 to 14) all window, so
the old pick was Icheac (lower guid), not casting; Icheba's Prayer of
Healing doesn't explain it. Over `490b0daf0`, of 113 landings with a
priest's Hymn ready and 3 hurt in reach, that priest was mid-cast in 5;
iccn3 1:44 and 3:23 had it walking or idle on many trigger checks (953
checks, 0 fires all pull). So most misses sit in another gate the deal
keeps (window, knockback, cast check): `bpc.hymncast` (`knocked`, `cast`,
`channel`, `due`) on the dealt priest says which. icch2 2:07 (Ichcas):
the pick flips `fewest`/`away`/`fewest` within 0.5 s, so `ClaimWalk`
follows it back east as before; 4 of 104 refusals turning off the bot's
own ball walk flipped back so within 1.5 s (watch `bpc.ball` flips).
Review fixes: `HymnReady` checks Hymn's mana (an OOM dealt priest kept the
deal and had every heal broken for 4 s); `HymnChanneling` reads any
member's channel, a player's Hymn included.

## Round 21 (build `50b75b0cb`)

Read: window reports `w156-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--hymns`,
`--refused`, `--standins`, `--idle` (new); `--flicks` and `--infernos` on
the wipes and lance pulls; scratch scans of each landing's bomb life
against its deal, of Hymn cooldowns at landings, of casts on idle princes.

**Deaths** (25N/25H, pulls): Flames 21 (1)/6 (2), Empowered Shadow Lance
5 (2)/48 (14), Taldaram melee 4/2 (1), Valanar melee 2/0; 25H also Shadow
Prison 7 (5), Empowered Shock Vortex 6 (6), Shadow Lance 1. iccn1 wipe:
two Inferno balls (3:06.9, 3:21.9) with no soaker dealt, 23 stacks left,
21 dead. 25H A not clean in icch4 (6), 16 (8), 19 (14), 22 (14), 28 (7).

**Verdict on r20**, per composition: walk part held at both: `--refused`
turned ball refusals 154/226 to 0/0, turned soak 3/62 to 0/0; Flames
27 (3)/35 (8) to 21 (1)/6 (2). Hymn part partial at both: `hymn on
landing` 17/16 to 19/16. A dealt priest casts (`bpc.hymncast` `due`), but
only 15 of 71 and 15 of 81 landings hitting 3 or more got a deal.

**Stuck check:** `hymn on landing` picked r20 and r21, a new cause each
time; nothing three rounds running.

**Picked: `hymn on landing` (19/16).** Bombs whose snapshots ran about
5 s past the blast were dealt 9 of 9 (25H) and 7 of 10 (25N); bombs gone
at the blast 5 of 68 and 3 of 39, those 5 from a neighbouring landing
(icch4 1:08.75 vanished, no deal until the 1:13.5 bomb that lived). Cause:
`Scan` (`State/BloodPrincesTick.cpp`) read a landing only off an alive
bomb going `UNIT_FLAG_NOT_SELECTABLE`, 1 s after the blast; the blast
strips the absorb, shots kill the bomb, and `collect` drops the dead.
Second cause, not the lane's: Hymn on cooldown from the pool's Putricide
pull at 20/16 of the no-deal landings (iccn29: both priests at Putricide
2:12; Q r21).

Change: `Scan` keeps each live bomb's height over its target
(`BombRise`); one missing from the next scan, last seen under 6 yd, counts
as landed. Also opens Nitro's `thrown` window at the blast.

**Picked: Empowered Shadow Lance at 25H, stand-in far off (decision
256).** `--flicks`: icch19 DK Ichtal 54-59 yd off Keleseth, 10 killed;
icch16 Ichqal 44-58 yd, 6; icch22 paladin Ichxan, 4. `UpdateStand` gave
the heroic stand-in no stand once he left it, and reach is blocked
(`icc bpc stand-in stay`). Change: `KelesethRegain`
(`Jobs/BloodPrincesStands.cpp`): 5 s after he leaves it, a Tank stand
25 yd off him on its side until its taunt reaches him in sight (30 yd
without one), once per loss, waiting while a vortex covers the point
(`bpc.regain`). Heroic only, as 154 is. icch28 (stand-in 13-20 yd off,
flicks onto braked ranged) is the r17 walk-in gap, not this.

**Picked: `idle princes` (decision 265).** `--idle`: a median 113 casts a
pull at both (54-304), Shoot by healers most, then pets (Claw, Shadow
Bite, Fire Blast, Mirror Image Frostbolt), executes. Cause: `HandsOff`
(`Jobs/BloodPrincesTargets.cpp`) covered bombs and nuclei only. Change:
a prince without his Invocation is hands off to all but his owners, to
every minion; an owner's pet pick is the empowered prince; a skull counts
only on the empowered prince.

**Built: decision 266.** `AssignMassDispel` (`Jobs/BloodPrincesDispels.cpp`):
one priest, not on Hymn, soak, scatter, ball or bomb, covering 3 or more
carriers within 15 yd of one it reaches, kept while it does; it stops its
walk and casts; covered carriers get no single dispel.

Every mode for all but the regain walk. Reader: `--idle` and `--guide`
`idle princes` (at most 10 a pull, 1.5 s grace after a `bpc.phase` step),
`--standins` regain walks, `--dispels` Mass Dispels; tests and the
synthetic pull carry `bpc.regain` and `bpc.massdispel`.

Retunes: none. New numbers: 25 yd regain point (5 yd inside a 30 yd
taunt; back out to 22 yd if `--standins` shows under half its regain
walks reaching taunt reach), 6 yd landing height (the reader's).

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, nucleus
checks, `inferno away`, iccn1's unsoaked balls, `stair-top tanks`.

**Next window should show:** `--hymns` a deal on nearly every landing
hitting 3 or more with a priest's Hymn ready, `hymn on landing` far under
19/16; `idle princes` passing nearly every pull; `--standins` `back in
taunt reach` on 25H stand-ins, 25H Empowered Shadow Lance under 48 and A
clean 8 or more; `--dispels` Mass Dispels cast, `sparks dispels` passing;
`--refused` no turned refusal; no rise in kill time, Flames, Shadow
Prison or prince melee deaths. 25N at the done rule.

Shared code: none.

**Review.** `Scan` skips a bomb gone 59 s after it was first seen: an
unexploded bomb despawns at 60 s with no blast, under 6 yd in 7 of the 60
pulls, which read as a landing. `--idle` and `idle princes` count Searing
Totem attacks apart (the totem takes the nearest enemy itself; hands off
leaves totems out): alone over 10 in 27 of the 60 pulls.

## Round 22 (on `9aed8c1b4`'s code and pulls, no new ones)

Read: the study's Results, `facts/ours.md` and `facts/walks.md`; its cache of the
30 25H pulls (window 199, 28 kills), replayed again with this build's numbers.
Steps 2 to 4 and the stop rules waived by the task; one commit per proposal.

**1, `293d9d87e`: falls through the floor.** `GetBpcNucleusWalk`
(`Jobs/BloodPrincesNuclei.cpp`) kept the walker's height for its goal; the dais
is up to 3 yd higher, and of 117 walks ending over 2 yd under it 12 sank. The
goal now takes the room floor's height (`OnRoomFloor`), as do soak, bomb and own
place goals. No floor there: no walk.

**4, `2401585e9`: Bloodlust with Valanar or Taldaram empowered.** One line in
`Jobs/BloodPrincesCommon.cpp`; the shared burst code is untouched.

**6, `c8a3cf63e`: Beacon of Light and Sacred Shield on Keleseth's owner** while he
is empowered (`icc bpc holder buff`), the class picks blocked meanwhile. In every
mode; at normal his owner is a tank and mostly had one of the two.

**3, first half, `de23ecf54`:** Frost Presence for a DK dealer holding him, the
rotation's presences blocked; the opener's Misdirection from the nearest hunter
to the holder. Two things the study didn't say: that hunter must shoot Keleseth
while it runs, idle or not (hands off exempts it), and one left unspent is taken
off at 0:15, before the first ball at 0:20. No hunter in the raid: none.

**2, `f0040a154`: own places** (`Jobs/BloodPrincesPlaces.cpp`, `bpc.place`): the
rules are in the boss doc's Layout. Gone: both stacks, the live node deal, the
runner nodes, the healers' walk to a thrown tank at normal (their reach rule
covers him in every mode). Kept: opening nodes before the pull. The review made a
called-off walk stop (`IsBpcPlaceWalkOver`): it ran on into the vortex cast.

Replay, 30 pulls, played against this build's rules:

| | played | own places |
|---|---|---|
| healers' and ranged's yards a pull | 4,466 | 1,612 |
| ranged out of reach V/K/T | 8/27/17% | 9/8/11% |
| two healers on the empowered owner V/K/T | - | 93/93/94% |
| shared vortex hits a cast, healers and ranged | 4.3 | 1.2 |
| the same, melee | - | 4.5 |
| Flames hits a pull | 50 | 13 |
| Inferno balls going off with stacks | 0 of 94 | 1 of 73 |
| Shadow Prison on them a pull | 2,074k | 716k |
| bomb shots out of reach | 6% | 12% |

With a 1.0 s reaction instead of 0.25 s nearly the same (shared 1.0, melee 6.5).
Not in the replay: totems, auras and group heals over a spread raid, and whether
the walked seconds turn into damage.

**Reader.** `--changes` (one row per change, value, was, aim, back-out) and
`--window`; `--climb` sees falls; `--guide` `heroism` fails when never cast, `in
reach` replaces `stacks`, `vortex spread` names the first cast of Valanar's second
phase; `idle princes` says what it can't see; `bpc.ball` goes back to `none`.

**Next window should show** (25N and 25H; `--window <report>`, 25H numbers), with
the back-out over 30 pulls:

| Row | was | aim | back out |
|---|---|---|---|
| `nucleus floor` | 6 pulls, 3 holders dead | none | any fall |
| `bloodlust` | 2 pulls | every pull, 5-10 s in | a dealer killed by Valanar's melee in the first phase |
| `keleseth threat`, on a member not holding him | 19 of 28 kills | 9 | over 19 |
| `own places`, yards a pull | 4,322 | 1,560 | over 2,500 |
| ranged out of reach V/K/T | 8/27/18% | 9/7/10% | over 12% in one |
| owner short of two healers V/K/T | 6/17/5% | 7/6/7% | over 10% in one |
| shared hits a cast, healers and ranged | 4.1 | 1.0 | over 2.5 |
| Inferno balls with stacks | 5 of 108 | - | over 1 in 10 |
| bombs landing a pull | 2.9 | - | over 3.5 |
| `holder buffs`, Beacon and Sacred Shield | neither | 90%, 60% | holder dead in his phase in over 5 pulls, or over 5 other tanks |

The last row's back-out and "over 3.5" are not in the study's Results: mine, and
`facts/walks.md`'s. "Was" is the reader's own method, a few off the replay's.

Retunes: none. New numbers (lane may tune): 8 s to cast and 15 s to drop the
Misdirection, 5 s left to refresh a buff, 2 s inside a vortex before a walk turns
urgent, 8 yd round a lattice node.

**To navprobe:** no fixed coordinate is new. Own places are points of the live
floor within 8 yd of a lattice node or Keleseth's spot, height and sight checked
in the game, the path not. Nodes 43 (4690.07, 2742.25), 44 (4690.07, 2755.75), 45
(4690.07, 2769.25), 46 (4690.07, 2782.75) and 47 (4701.76, 2762.50), z 364.09,
were never probed: probe them with an 8 yd ring each.

Shared code: none. Verdict: changed.
