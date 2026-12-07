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
