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
