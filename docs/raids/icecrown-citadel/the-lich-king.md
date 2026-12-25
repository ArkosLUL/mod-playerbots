# The Lich King

Boss id 12, trace slug `the-lich-king`, prefix `lk.` ([README](README.md)). Code:
`src/Ai/Raid/ICC/LichKing/`, one definition, stem `LichKing`: `LkState` for phase one, the winters,
tanks, healers and targeting, `LateState` for phases two and three and Frostmourne, whose rows sit
in the `LichKingLate` class files. Mechanics: `boss_the_lich_king.cpp`.

## Mechanics

The intro ends about 60 s after Tirion's gossip: he stops at (465.07, -2123.47) and pulls the zone,
which puts him `IN_PROGRESS`; Berserk at 15 min. Combat reach 5.5, so his melee reaches about 8.3
yd; taunt diminishing returns (`flags_extra` 0x80000). His melee victims carry Boss Hittin' Ya 73879
for 60 s, which keeps tanks out of Necrotic Plague, the Val'kyrs and Harvest Soul. He and his adds
attack only units within 90 yd of the centre C (503.63, -2124.66, 840.857) between Z 840 and 875 and
off vehicles, and every 5 s the script kills any player under Z 700. Ids are 10N/25N/10H/25H, one id
when no spelldifficulty row exists (the world DB adds none). A creature's area spell adds no target
size. A `spell_cone` row names only the 10N id of Soul Shriek and Shockwave, so the other three
difficulties fall back to 104°; Pain and Suffering's row goes unread, its hit a strip
(`spell_custom_attr` CONE_LINE). Guides: the 25H video guide and its assignment sheet (VG), the main
source; an animated 25H video (AG); a 25H video of phase one's walk round the ring (RG); Warcraft
Tavern (WT), Wowhead (WH), instant-carry (IC).

The Frozen Throne is Arthas Platform GO 202161 and the Frostmourne room belongs to Arthas Precipice
GO 202078 (display 9256), with no navmesh, vmap or terrain under either: the floors exist only as
live GO collision, which navprobe reads only placed ([pitfalls](../../engine/pitfalls.md)). Intact
(display 9276), the platform reaches 66-74 yd, 46 at 165-195° and 50-62 at 155-160° and 200-205° (θ
from +x, north, toward +y, west). Quake's shatter (`DAMAGED`, 9257) drops the ring past the crack
triggers at 47-51 yd: the floor ends at 46-58 yd, mostly 46-50. The second winter's cast restores
it: `DESTROYED`, no collision at all, then `REBUILDING` 1.5 s later, the intact floor; both show
9258. Four ice shards (GO 202141-202144, display 9227) stand 41 yd out at 43°, 137°, 223° and 317°,
shut, each hiding from C what lies past 38-40 yd within 5° of its bearing, until the first
Remorseless Winter opens them for the rest of the fight. The Val'kyr drop triggers (22515, Z 845.9)
stand 64-68 yd out.

| Ability | Script | Guide | Bot |
|---|---|---|---|
| Infest 70541/73779/73780/73781 | 2 s cast, 5 s then 22.5 s; after the first Quake 14 s then 22.5 s; none in phase three. Raid-wide hit, then 1k/1k/1.5k/2k shadow per s growing 15% a tick from the 2nd, removed above 90% health | heal everyone above 90%, shields; VG: a raid cooldown on each, in turn | healer engine, Infested members first; priest bots shield first; one raid cooldown per Infest, in turn; DPS hold him at 71% for one |
| Necrotic Plague 70337/73912/73913/73914, jump 70338/73785/73786/73787 | phase one, 30-31 s then 30-31 s (5 s retry); a random player but his victim. Disease, 15 s, 50k/100k/75k/150k shadow every 5 s. Dispel, expiry or death jumps it to the nearest unit within 10 yd (an add's 10 yd from its combat reach, in 2D), adds included, not him; expiry or death adds a stack, a dispel's stack is lost. Each removal gives him Plague Siphon 74074: +2% physical damage a stack, up to 500, 30 s refreshed by each new stack, so it holds while plagues keep ending (25H on `50b75b0cb`: peaks of 47-81 in 8 of 10 pulls, median tank swing 45k at 0-9 stacks, 84k at 40-49) | the carrier runs to the add pile and is dispelled there before the first tick; in a winter the carrier stands 10 yd off everyone, then is dispelled; AG: the first two grow on the add pile to kill the adds, later ones end away from everyone | phase one: the carrier walks to the camps' side of the held Shambling, one without the plague first, and an elected curer dispels once that is its nearest unit; one that can't reach it before the first tick, with no add alive, and after phase one, it isolates first, near a curer; any: under 1 s to the tick or under 35% health; class disease cures held all fight, combined cures off carriers, a Cleansing Totem replaced |
| Shambling Horror 37698 (70372) | phase one, 1 s cast, 15 s then 60 s; spawns in front of him, among the raid (pulls: 2-18 yd from C), in zone combat, passive 5 s, then attacks its top threat (healing threat counts), else a random non-tank. Shockwave 72149/73794/73795/73796: 1.25 s cast, 20-25 s, 20 yd cone at its victim wherever it stands, 90° on 10N, plus anyone within 2 yd of its centre. Enrage 72143/72146/72147/72148: 1 s cast, 11-14 s then 20-25 s, +200% damage for 6 s, enrage dispel. Heroic Frenzy 28747 at 20%: +100% damage, +50% haste for 10 min, no dispel type. Stun and grip land; a stun cancels a cast; snare, root and interrupt don't | off-tank faces Shockwave away; VG: beside him at the throne side, faced off the raid; RG: melee, ranged and the Shamblings form a triangle, every Shambling faced away from both camps, a hunter's Distracting Shot pulling the second and third in until the off-tank taunts; stun the Enrage cast; Tranquilizing Shot or Anesthetic Poison on Enrage; stunned through Frenzy, tank cooldowns; the plague kills it, DPS ignore it | the free tank taunts it as it emerges, hunters and rogues redirect onto it, and it holds it on the inner line, faced away from both camps, with an external and its button under two or more; two stuns on each Enrage cast and on a Shockwave cast into the raid, hunters Tranquilize an Enrage that lands; stuns chained on one no hunter answers, the add tank's button while no stun holds or is called on it; DPS stay on him, ranged helping on a weak one before the third, melee 3 yd or more off its centre and out of its cone; heroic Frenzy: stun rotation, its tank's button, melee finish it |
| Drudge Ghoul 37695 (70358) | phase one, 0.5 s cast, 10 s then 30 s; three over 3 s by him, passive 5 s, negligible damage | off-tank; WT, WH: keep them alive as plague fodder; VG: cleave them; RG: one DPS death knight holds them in the melee | a DPS death knight holds them in the melee by him, else the free tank picks them up |
| Shadow Trap, heroic, 73539 → 39137 | phase one, 15.5 s then 15.5 s; 0.5 s cast at a random player within 100 yd in sight. Arms after 5 s (73530); then any unit within 3 yd, a pet or totem too, fires 73529 at everyone within 10 yd: 23.6-26.4k and a 30/40 knockback off the platform. Lives 60 s; the first winter's opening hit despawns them | run out, never step on one; drag him off one; RG: one on the main tank is passed on one agreed side, never crossed | one at a group's place moves the whole raid a step round the ring, straight to the next place while it still arms; else anyone within 5 yd of a trap walks, forced, interrupting, 7 yd off every trap, a bot with no stand to the spot nearest him, preferring one no Shambling fouls (Shockwave boundary); a stand within 6 yd of one re-latches; a walk one blocks goes round it, the rim side first; walks starting outside 5 yd of a trap stay outside it, others keep 3.5 yd off; in phase one no set-behind or rear-flank step within 12 yd of one; melee reach round a trap |
| Remorseless Winter 68981/74270/74271/74272, second 72259/74273/74274/74275 | at 70% and 40%, on the first hit at or under while he isn't casting: passive, walks to C, 2.5 s cast, 60 s aura; 68983/73791/73792/73793 deal 7.1-7.9k/9.4-10.6k/9.4-10.6k/14.1-15.9k frost per s within 45 yd | everyone on the ice past 45 yd; AG: the second on the broken ring's spurs at its edge | three groups on the ring while the platform isn't `DAMAGED`, else on the spurs at 46; DPS in reach hit him on his walk to C |
| Pain and Suffering 72133/73788/73789/73790 | 0.5 s cast from 3.5 s into each winter, every 1.75-2.25 s (heroic 1.25-1.75 s), at a random target: everyone within 7 yd (his combat reach 5.5 plus theirs 1.5) of the 100 yd line from him through it, at every size; 2.8-3.2k/4.7-5.3k/4.7-5.3k/7.5-8.5k shadow, then 0.5k/0.8k/0.8k/1.2k per s for 3 s | spread; WH: ranged and healers apart from tanks and melee; AG: three groups about 20 yd apart on the edge | the three groups sit 24 yd apart, so a cast takes one |
| Ice Sphere 36633 (69104) | 8 s into each winter, then every 7.5 s; spawns within 10 yd of him and follows a random player at about 3 yd/s. Ice Pulse 69099/73776/73777/73778 every 3 s: 2.8-3.2k/4.7-5.3k/4.7-5.3k/7.5-8.5k frost within 5 yd of its target. A player within 4 yd sets off Ice Burst 69108/73773/73774/73775: 10 yd, 20/35 knockback. Immune to stun, snare and taunt; drops a target beyond 75 yd of C or outside Z 830-855 | ranged kill them at once, hunters first; AG: its target runs out of its group | sphere guards, one or more a group, and in the second winter every ranged DPS kill the sphere within 30 yd closest to its target first; any other ranged DPS one within 18 yd (25H 28) of its target; the target steps along the ring off the others once it is within 10 yd, where there is room |
| Raging Spirit 36701 (69200) | 4 s into each winter, then every 20 s (15 s at 40% and under): three in the first winter, four in the second. Copies a random player within 100 yd, rooted 3 s, then attacks its source or threat. Stun, snare and interrupt don't land; taunt does. Soul Shriek 69242/73800/73801/73802: 0.5 s cast, 12-15 s, 15 yd cone at its victim, 60° on 10N; 18.8-21.2k/28.3-31.7k/28.3-31.7k/42.4-47.6k shadow and a 5 s magic silence | a tank takes each at once and faces it away; burn it before the phase ends; dispel the silence. Leftovers: tanked on him and cleaved in phase two, first priority in phase three; AG: Misdirection or Tricks onto its tank | tanks taunt each as it unroots, a winter hunter or rogue on it redirects onto its tank, never off a human tank, and hold it between two groups, facing out; DPS burn it once it has stood 3 s at its tank, melee behind it; phase two's leftovers held north, off the stack; priests and paladins dispel silenced healers first, paladins never a plague carrier |
| Quake 72262 | 62.5 s after he reaches C: 1.5 s cast; the ring shatters 5 s after it lands, and he turns aggressive 5.25 s after | back onto the platform before the shatter | from the cast, everyone past 40 yd walks, forced, interrupting, to 38 yd on its bearing and holds until he turns aggressive |
| Soul Reaper 69409/73797/73798/73799 | after each Quake 40 s, then 30.5 s (1 s retry out of melee); instant on his victim: 50% weapon damage, 50k/60k/60k/70k shadow 5 s later, then +100% haste on him for 5 s (69410) | VG: an outside cooldown and the tank's own on each, the tanks taking turns | the free tank taunts at once; phase two: a save only where the delayed hit or a hasted swing would kill; phase three: the victim's button and one external, both kept for it |
| Defile 72762, puddle 38757 | after each Quake 38 s, then 32.5 s (1 s retry), kept 4 s (10-man) or 5 s (25-man) off a Val'kyr summon; heroic: at once on the return from Frostmourne. 2 s cast at a random player within 100 yd in sight whom no Val'kyr has searched or carries. The puddle lands where the target stands at cast end and ticks every 1 s for 45 s on everyone within 10 × its scale (2D, not vehicle riders or Harvest Soul victims): 72754/73708/73709/73710 deal 3k/5k/6.5k/10k shadow × scale, and each hit adds 72756/74162/74163/74164, +10%/+5%/+10%/+5% scale | spread before it; the target runs out of the raid with Nitro Boosts; never stand in one | the target runs off the stack, the rest spread; others within 13 yd step away; everyone keeps 10 × scale + 2 yd off a puddle; walks never cross one |
| Summon Val'kyr 69037 (25-man 74361) | after the first Quake 20 s, then 45 s; one (10-man) or three (25-man) 15 yd up by him. Each charges a random player 2.5 s later, not a tank, a searched or carried player or the Defile target, and carries it to the drop trigger nearest the grab at about 4.9 yd/s (3 slowed); Wings of the Damned 74352 floors slows at 50%. Stun lands, root doesn't, taunt not while carrying. Normal: drops it there to its death and despawns. Heroic: at 50% drops it where it is, flies 5-15 yd off C at Z 855-859, turns tauntable and casts Life Siphon 73488/73782/73783/73784 (2 s, every 2.5 s) on its last taunter, else a random non-tank, healing 10× | him in the centre, the raid stacked tight behind him; kill it (heroic: to 50%) before the edge, stuns and slows; heroic: kill siphoners before the next grab; VG: melee on the first, ranged on the second, all on the third; drag him to them to cleave; warlocks and hunters at the edge, back with Demonic Circle: Teleport or Disengage; near 40% ignore them and push him; AG: reach 40% with none up, as one still carrying then flies past its drop point | every DPS on one carrier until she lets go, one with a healer first, then the next, none from 41%; he and the stack follow her, warlocks and hunters from 36 yd out once she is 25 yd off; a stun rotation over the raid's kits, Inferno as a backup in waves 1-3, one slow; melee walk round a puddle; heroic: the free tank taunts siphoners, ranged kill them |
| Vile Spirits 70498 (37799) | after the second Quake 20 s, then 30 s (heroic: delayed 52.5 s by Harvest Souls); 0.5 s cast, 10 (25-man) or 8 (10-man) spirits within 13 yd of him, 13 yd up. They wander 15 s, then each chases a random player, descending; a player within 5 yd (search 70534 takes players only, no pet or Army of the Dead ghoul) sets off Spirit Burst 70503/73806/73807/73808: 18.8-21.2k/23.6-26.4k/28.3-31.7k/35.1-36.9k shadow within 5 yd. Stun and snare land | the raid runs to the far side; a tank with cooldowns, Divine Shield or Dispersion pops them; Frost Trap between; VG: stuns, knockbacks and Army of the Dead on them; Divine Sacrifice when one reaches the raid | the holder drags him to the other side spot and the raid follows; one elected soaker, an immunity first, stands between; hunters trap; a paladin casts Divine Sacrifice |
| Harvest Soul, normal, 68980/74325 | after the second Quake 14 s, then 75 s (10 s retry); instant on a random non-tank within 55 yd in sight: 6 s stun, 7.5k/15k shadow per s. At 6.25 s the victim enters Frostmourne, the 40 yd round F (495.71, -2523.76, 1049.95). Terenas 36823 at half health (Light's Favor 69382: 5k per s, damage up by his health %) fights the Spirit Warden 36824 (taunt-immune, interruptible; Soul Rip 69397, an 8 s magic channel on its victim, 5k × tick number, 12-15 s then 23-27 s; Dark Hunger 69383 heals it for half its damage). The warden's death sends the victim back (Restore Soul 72595). At 60 s, or with Terenas dead, Destroy Soul 74086 kills the victim and gives him Harvested Soul 72679/74318 (+100%/+200% damage, 15 s) | heal the victim through the drain; inside, DPS kill the warden and kick Soul Rip, healers keep Terenas up and dispel it | healers heal the victim; inside, DPS kill the warden and kick, healers heal Terenas and dispel |
| Harvest Souls, heroic, 73654/74296/74297 | after the second Quake 14 s, then 100-110 s: the whole raid stunned 6 s for 2.5k/4k shadow per s (the aura has no duration and ends with his channel), then sent 2-20 yd off F at 6.25 s, taking 2k per s inside (73655). He stays passive until 1 s after the return; until then only attackers within 40 yd of F damage him, so the raid's DoTs on him tick in full (AG: he takes 99% less). Terenas 39217 (immune) channels Restore Souls 73650 for 40 s from 8 s. Spirit Bombs 39189: one a second within 25 yd of F, one every 2 s 30 yd above a random player, falling about 3.5 yd/s and exploding 1 s after landing (73804/73805: 18.8-21.2k/23.6-26.4k within 10 yd). 23 Wicked Spirits 39190 hang at Z 1069.6; one wakes every 3 s from 9 s, 13 in all, and chases a random player to Spirit Burst within 5 yd; immune to taunt, stun and snare. Each death inside gives him Harvested Soul 74319/74320 (+100%/+500%, 15 s) | group up and move together off the bombs; ranged kill the Wicked Spirits early; nobody dies in the last 15 s; spread at once on the return for Defile; VG: Divine Sacrifice on the return; AG: shields before the cast, a raid cooldown inside | priest bots shield before each cast; a raid cooldown on the landing; the raid stacks on one leader who steps off falling bombs, reach held; ranged kill the woken spirit nearest the group within 30 yd; Defile handling and a raid cooldown on the return |
| Fury of Frostmourne 72350 | at 10%: combat is disallowed and a 2.6 s cast kills the raid; Terenas raises it about 2:40 later; he takes damage only while levitating, once Frostmourne breaks | finish him | the resolver hands everyone the levitating Lich King, out of combat, since he can't be pulled |

## Phase

`IccLichKingPhase(bot, boss)` (`LichKingCommon`) reads his script's state and publishes
`lk.phase`; duties read the raid's phase, harvested if any member is:

| Value | When |
|---|---|
| `one` | above 70%, or aggressive under it until the first winter |
| `winter1`, `winter2` | the winter's aura or cast row; else passive above 40% (`winter1`) or at it and under (`winter2`): the walk to C and the wait after the Quake |
| `two`, `three` | aggressive after the first winter, above 40% or after the second winter at it and under |
| `frostmourne` | heroic, passive at 40% and under while harvested, or once phase three has run (the second after the return) |
| `outro` | combat disallowed at 10% |

He comes from guid slot 12; every predicate is false unless he is alive and the bot within 120 yd of
C or 50 yd of F. A unit other than entry 36597 reads `one`: the Lich King voice in Valithria's room
shares his name. The winters seen are latched per pull, since his transition waits for a hit he takes
while not casting, so a cast in flight keeps the phase before it for up to 2 s; bots that arrive
mid-pull take them from his health, and the lust window reads the same phase. A wipe, a kill or an
intro that evades resets both states; opening stands run only while he walks the intro: out of
combat, immune, and no longer under the sit aura 73220, which he carries until Tirion stands him up
and again after a wipe.

## Layout

Polar from C (θ from +x, north, toward +y, west; r in yd). Spots stay within 44 yd of C, ring slots
(49-62) only while the platform is whole, the spurs at 46 otherwise, Frostmourne spots within 20 yd
of F. Every sweep refuses a point off those floors or, once the bot's own spot reads
the gameobject floor, more than 2 yd off its Z. On their phase's placed floor (shards shut in phase
one), navprobe settles the ring's stops, each with 5 yd to its four sides, and the spurs (3×3, 1 yd)
on 840.857, each outer stop in sight of its middle one, the spurs of C. Walks are straight lines at
the floor's Z (`exact_waypoint`), arrival judged in 2D, since the path search refuses off-mesh
spots. A blocked sweep (trap dodge, trap reach, plague walk) waits 1 s before the next. Frostmourne
is judged in 2D: its creatures hang up to 20 yd above the floor.

| Stand | θ, r | Who |
|---|---|---|
| outer line | O1 (139, 33), O2 (106, 32), O3 (77, 30), O4 (47, 31), O5 (15, 33), O6 (345, 30), O7 (313, 32), O8 (284, 32), O9 (264, 43) | him, the holder and the melee (`holder <n>`). The holder backs 7 yd past the place on the line from him (Ring walk) until he is 2.5 yd from it, again once he is 4.5 off: he chases only past 8.3 yd and stops 7.5 yd short, so a holder at the place would leave him short of it. Then it stands 3 yd from him toward the inner place, so his Shamblings spawn on the pile's side and the melee stand behind him. Its trap dodge first takes a spot no nearer the inner place than its own less 3 yd (one at 25H on `6bfeb8f2b` took him 14 yd from the free tank's Shamblings). (180, 30) during the intro, in taunt range of his stop |
| middle line | M1 (175, 38), M2 (150, 27), M3 (114, 22), M4 (70, 18), M5 (22, 20), M6 (337, 19), M7 (289, 19), M8 (250, 24), M9 (239, 32) | ranged and healers (`middle <n>`), each on its own seat of a spiral round the place for the whole pull, all within 4.2 yd of it. While he engages (the intro, then up to 10 s until his victim is a tank), with the place within 12 yd of his intro stop (465.07, -2123.47), at M2 (`engage`): his first victim within reach of the stop dies at 0:00 (the healers' paladin in 26 of 30 25N and 17 of 30 25H pulls on `69c58383e`, healers 6.6 yd off) |
| inner line | I1 (147, 16), I2 (75, 8), I3 (26, 14), I4 (344, 15), I5 (302, 16), I6 (272, 19), I7 (250, 24), I8 (239, 32), I9 (234, 42), I10 (230, 50) | the free tank and its Shamblings, 5-12 yd from the middle line and 14-22 yd from the outer, so a carrier from either camp reaches them before the first tick. It stands on `away`, the bearing from the place away from both camps: 4 yd past the place, or with Shamblings held at it (within 8 yd, or past it along `away` by up to 14 yd and 8 yd to the side; 2 yd more once it faces them, since that spot walks them on) 4 yd past the one foremost along `away` on the line from their centre, on the floor, so every Shockwave points off both camps (`addtank face`), re-latched once that spot moves 0.5 yd while its Shambling faces over 15° off `away`, else 2 yd; with its taunt's Shambling, else the nearest emerging one, past 27 yd, within 27 yd of it, unless it holds one and that walk passes 35 yd (`addtank reach`, walked forced and never rested): holding none, 27 yd from it toward its stand; else, of that spot and those 27 and 21 yd from it every 15°, on the floor and 7 yd off traps, the one putting the fewest members in its held Shamblings' 22 yd, 60° cones or 3.5 yd boundary (each turning to it from where it walks, and chasing it to 3 yd short), then with every one facing within 20° of `away`, then the shortest walk, kept while those cones stay empty (at 25H on `6bfeb8f2b` one waiting there killed a priest 6 yd off its Shambling); else, with its own Shambling over 8 yd off and no other of its own within 8 yd (walking off one drags its cone over the raid), 2.5 yd past that one along `away` (within 10 yd of him, toward the inner place, so its cone doesn't cross the melee behind him) while that spot stays within 27 yd of the taunt's Shambling, latched until within 5 yd of it and it isn't stunned or rooted, then back with it (`addtank fetch`); a trap fouling its spot re-latches it within 27 yd of that Shambling, else anywhere clear, retried each second; while a Shambling is on it, its trap dodge and re-latch first take a spot within 20° of `away` from that Shambling, and a re-latch spot past 30° off it is retried each second |
| ring steps | 0 to 9: O1 M1 I1, O2 M2 I1, O3 M3 I2, O4 M4 I3, O5 M5 I4, O6 M6 I5, O7 M6 I6, O8 M7 I7, O9 M8 I9, O9 M9 I10 | the places each step gives the three lines (Duties: Ring walk) |
| cover | own seat, else 16, 20, 24 or 27 yd from a Shambling on the seat's bearing, up to 60° off | phase one: the hunter bot nearest each Shambling, kept while both live. It keeps its seat while 12-30 yd from it, 7 yd off traps and outside every Shambling's 3.5 yd and, within 22 yd, 70° of its victim; else the nearest such spot to the seat (`cover`), within 15 yd of it |
| winter groups 1-3 | first winter 240.5, 215, 266, by the walk's end; second 0, 25.5, -25.5; r 54 | everyone but the spirit tanks, on a 0.8 yd spiral within 3 yd of the group's centre: 1 the middle, 2 past the free tank's gap, 3 past the holder's. Healers and ranged split evenly, the first tank healers in 1, then 2; melee and other tanks in 1 |
| winter gaps | free tank 227.75, holder 253.25; second winter 12.75, -12.75 | a spirit tank, in the same gap all winter (alone, the last tank keeps its own): its pile at r 57, 12 yd from both groups, itself 4 yd past the outermost unit it holds there (62 with none), facing it out. The free tank's first gap lies beside I10, where its Shamblings end up. Melee DPS 3 yd inward of a held spirit or leftover, further (to 0.5 yd inside their reach) until 4 yd off every Shambling, laid anew once that spot moves 1 yd |
| sphere step | own bearing ± 3-20°, own r held to 50-61 | an Ice Sphere's target once it is within 10 yd, ring standing: the nearest spot 11 yd off every other member, latched while that sphere chases it. Only a side group has one, on its far side |
| spurs | stand's bearing, 46 | every winter stand while the ring is down or the floor gone |
| Quake hold | own bearing, 38 | anyone past 40 yd |
| phase two | him at C | the holder (0, 3), the free tank (20, 4), while a Raging Spirit or Shambling lives on the leftover spot: B beside him at (90, 5), else (-90, 5), the tank 2.5 yd past the leftovers within 8 yd of B and not on its stack side (none: B) on the line from the stack centre through their centroid, so Soul Shriek points off the stack and the holder, the holder there too while one is on it and another tank, bot or player, can act, the rest on 19 nodes 2 yd apart within 4 yd of K2 (180, 5), melee nearest him |
| drag | called carrier's bearing, up to 32 | him while a Val'kyr carries: the phase two set turned to point 0° at it |
| edge | 0, 34 | him from 43% to 40%, from when no Val'kyr lives until one carries: the phase two set |
| edge casters | called carrier's bearing, 36, 10° apart | warlock and hunter DPS once she is over 25 yd from them, until another is called |
| ledge | carrier's bearing, up to 43 | a chaser out of reach of a carrier past the broken ring |
| Defile spread | 37 spots 8 yd apart within 24 yd of the stack centre, 5 yd or more off the holder and free tank spots | one each, dealt once per spread (prespread through landing), melee nearest him then the rest, by guid; 14 yd or more off the landing; a DPS bot in reach of the called carrier takes its spot pulled into that reach (ranged 27 yd, melee its reach less 1) |
| phase three | east (270, 32), west (90, 32) | the phase two set rotated so 0° points out along the side: spots 23-36 yd from C, up to 44 after a puddle slide |
| soak spot | 10 yd from the stack toward the old side | the Vile Spirit soaker; Frost Trap at the midpoint |

Ground stands latch (park 1 yd, walk back past 2.5), latching again once what they hang off moves 2
yd; one unparked for 15 s lets go for 3 s. A stand walk re-aims mid-walk once its spot moves over
0.5 yd. A puddle fouling him, the holder spot or K2 slides the phase two or three set up to 20 yd,
within 40 yd of C, and back once the spot clears; one fouling B takes the other side, one fouling
the leftover spot slides it up to 4 yd.

## Duties

Two `RaidInstanceState`s, each a 200 ms scan and 250 ms duty passes, then per bot one walk, highest
first: quake, trap, plague, boundary, trap reach, stand (`LkState`); Defile, Vile Spirits, the
Val'kyr chase round a puddle, stack (`LateState`). The walk round a puddle and the stack yield to a
plague walk; the boundary step and trap reach go on the stand row, since they dodge nothing. A move
waits out one booked at its priority (up to 5 s), but a trap walk replaces any booked move. A query
reads either state as missing 1 s after its last scan (`LateState`: platform or Frostmourne).

- **Tanks** (`lk.tank`): the holder is his victim when a group tank, else the last holder alive,
  else a tank that isn't a paladin, the group's main tank first, then by guid; the free tank is the
  next bot tank by guid. In phase one a free tank left with a Shambling as the holder dies takes him
  where it stands and holds both duties; the first one dead, up again, stands at the outer place
  (`holder return`), healed by the first tank healer, takes him back (`return`) from 70% health, and
  the Shamblings stay. No tank taunts a
  Shambling casting Shockwave, nor one on another tank from where its turn would put three non-tanks
  in the cone: it walks round first (`addtank reach`). Elected taunts (`lk.taunt`), reaper before
  back before spirit before add, his taunt DR read first: the holder takes him back off a non-tank;
  every Soul Reaper on the holder sends the free tank to taunt at once, its node (`icc lich king
  reaper taunt`) above the Defile run, and the roles flip; from 8 s before a due Soul Reaper its
  taker takes no spirit or siphon taunt, and a free tank taker's stack spot past 25 yd from him
  moves to 25 yd on that line, also steering its Defile and puddle exits, unless off the platform or
  in a puddle (`lk.stack` adds `reaper`): 4 of 6 25N swap misses on `69c58383e` were takers past the
  30 yd taunt range after a Defile run or a drag walk, the other 2 a resisted Hand of Reckoning.
  Generic taunts are blocked. A spirit on a human tank stays there. From the intro, bot tanks take
  Defensive Stance, else Dire Bear or Bear Form, above the class stance node, which the raid rows
  outrank.
- **Predicted hits**, phases one and two (`PredictsHits`; plan decisions 413, 414): `LichKingPredict`
  runs the shared [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh) for every
  tank, a player too, holder and free tank first, on the next swing of him and of each held Shambling,
  and on every Shockwave being cast, for its victim and any tank in its cone.
  - *Heals ahead* (`lk.ahead`): as many healers as there are tank healers (`lk.healsahead`), by
    `lk.healer` rank but discipline priests last, since they shield. A paladin with its Beacon on the
    tank casts on an Infested member or the lowest other tank. Beacon refreshes and Infest shields go
    first; so does a non-tank at critical health (low if Infested), while the healer's own tank is
    healed.
  - *Spikes* (`lk.spike`): every healer, above the shield blanket, but one on a Shadow Trap or Defile
    run, which outranks the heal every tick. A plague carrier gives only instants, so its walk goes on.
  - *Saves* (`lk.save`): one at a time on a tank, 1.5 s apart, for a death the heals don't stop, a
    Frenzied Shambling on it, or 15 Plague Siphon stacks on the holder; only for a death in the
    first 10 s, and in phase two. Its weakest own button that covers the shortfall, else Pain
    Suppression, Hand of Sacrifice, Guardian Spirit, Divine Sacrifice (`lk.external`), and for a death
    Lay on Hands. Nothing else presses one of them (`save hold`) but the last resort under 25% with no
    save on.
  - *Phase two* adds each Raging Spirit fighting and Soul Reaper's delayed hit, sized off its aura
    (less 75%, at most half the tank's health, under an Anti-Magic Shell that lasts till then, the one
    button pressed only for that hit), and counts his swings after the next at 55% while his haste
    runs. The healers not in `lk.healsahead` answer spikes but heal nobody ahead: Infest comes first
    for them.
- **Externals** (`lk.external`), in the winters and phase three: one bot per Soul Reaper victim, else per
  holder under 60%, kept while able, casts Pain Suppression, else Hand of Sacrifice, else Guardian
  Spirit on it, else Divine Sacrifice from a paladin in its party within 30 yd; the best spell
  first, then a non-tank, then the nearest; none while one is on it. Pain Suppression and Guardian
  Spirit are held for Soul Reaper, Frostmourne included, so a holder without it gets only Hand of
  Sacrifice, which stays free.
- **Ring walk** (`lk.step`; plan decision 386): phase one is one walk round the ring from the stairs
  to its south-west side, three lines of stops (Layout) moving together: him with the holder and the
  melee outside, ranged and healers in the middle, the free tank with the Shamblings inside. They
  step at once as a Shadow Trap lands within 10.5 yd of any line's place (`lk.stepfor` the trap),
  else stand and cast. His health catches them up: from 85% to 71.5% each of the 9 steps comes due
  in turn, one taken no sooner than 5.5 s after the last (`lk.stepfor` 0), so all stand at the end
  by 70%; off heroic, with no traps, that is the whole walk. A place still within 10.5 yd of a trap
  slides (`slid`) to the spot nearest where it is, its stop or up to 14 yd from it, that far off
  every trap, on floor reaching 4 yd farther out, 10 yd or more off the other two places, in sight
  of them and 7.5 yd off the ice shards; with none, and a trap within 7 yd, to one 7 yd off.
  `lk.outer`, `lk.middle` and `lk.inner` are the places in force. A warlock bot lays Demonic Circle:
  Summon at M9 during the intro. At M8, with it up, it waits at its M7 seat (`wait`) until every
  Shambling on the free tank is at the inner place and none fouls its M9 seat, then stands there (on
  `f77e72c6e` the ones still walking in killed warlocks there in 7 pulls); through phase one and the
  first winter it Teleports on a stand walk the circle, within 40 yd, shortens by 12 yd or more.
- **The holder's steps** (plan decision 390): while he is on it and more than 120° off its way (then
  110°), the holder's stand walk goes backwards, so it blocks, parries and dodges on the move. A
  player backs up at 4.5 yd/s, not 7, and no speed buff counts, so a step's 21-25 yd take 5-6 s; its
  trap dodge stays a run. Every healer stands and heals (`wait`) until he is at his new place, 8 s
  at most, at the spot nearest its last middle seat, on its way or within 14 yd round it, that is 7
  yd off traps, on floor, and in sight and 3 yd inside heal range of the walk's end (the free tank's
  healer: of the free tank's place). With none it walks on for the rest of the step.
- **Adds**: the free tank taunts each emerged add on someone else, the nearest Shambling first, then
  a Shambling in the last 1.5 s of its 5 s emerge (`emerge`), so the 3 s taunt aura still holds when
  it picks a victim, and no ghoul while one emerges (Challenging Shout or Roar on two within 10 yd,
  never with him within its reach plus 2 yd); winters: Spirit tanks; phase two: a leftover Shambling,
  loose or rising, before any Raging Spirit (plan decision 414), but not while the reaper taunt is
  kept. In phase one the
  ghoul holder (`lk.tank` 3), a DPS death knight, unholy first, kept while able, holds the ghouls by
  him, off the plague's way to the Shamblings: its class taunt on each loose one, its pick one loose
  within 15 yd of him, else a DPS bot's, so it stays in the melee. The free tank then leaves ghouls
  alone; with no such death knight it is their holder, or, with no tank player but the holder, a DPS
  paladin. The holder picks up each ghoul wave once the oldest ghoul not on it is 2.5 s out
  (`lk.pickup`), a free tank only with no taunt due on him or a Shambling: a DK Death and Decay at
  their centre, else Blood Boil within 7 yd, else Death Grip; a paladin Avenger's Shield on the one
  nearest their centre, else Righteous Defense on the member most of them attack, never his victim
  (it would taunt him too); a warrior Thunder Clap within 7 yd, else Heroic Throw; a druid Swipe
  (Bear) within 7 yd, else Faerie Fire (Feral); the first one ready, runes included, and in reach.
  Its rotation leaves Avenger's Shield and Death and Decay to the pickup all phase one (`icc lich
  king pickup hold`): on `0da797d16` a paladin's shield, recast every 31 s from 0:03, was on
  cooldown at 157 of 184 waves. With none in reach, holding no Shambling and none due or emerging, a
  free tank walks to 4 yd inside the longest reach of the ready ones but Righteous Defense from
  their centre (`addtank pickup`). From 1.5 s before each emerge to 10 s after, hunter and rogue
  bots cast Misdirection or Tricks of the Trade (rogue: within 20 yd) on the free tank, a hunter's
  charges shot at that Shambling. In phase one a free tank holding ghouls also spares them its taunt
  from 55.5 s to 63 s after the last Shambling appeared, so the 8 s cooldown is up for the next
  one's emerge. Only a tank's or a duty's threat lands on an add (the holds in Rules). Enrage
  (`lk.stun`, `lk.enrage`): the duties rerun on the scan that first sees the cast; during its 1 s
  cast two stunners with an instant stun ready (no Holy Wrath or Intimidation), not the holder,
  whose global cooldown ends before the cast does, drop what they cast and stun it, non-healers,
  then non-casters, then the shortest global cooldown first. The nearest hunter outside its melee
  range of it (the shot fails too close) takes each Shambling casting or holding an Enrage whatever
  its global cooldown, kept while able and for 1.5 s after its shot, which flies meanwhile, and
  drops its cast for one that holds it. An Enrage no hunter answers, and heroic Frenzy, get one stun
  in flight, the next stunner at 0.5 s left; a stunner that hasn't landed in 1.5 s sits out 2 s.
  Kept stun (`lk.stunkeep`, plan decision 423): in phase one, the winters and the 14 s after a
  Quake's cast one melee bot but the holder keeps a Hammer of Justice, Concussion Blow, Bash or
  Kidney Shot that is ready and in reach of a Shambling: the keeper so far, else that Shambling's
  victim, else the nearest. A Shockwave cast in those spans that would land on anyone but its
  victim, everyone led along their walk, draws two stunners as an Enrage does, the keeper with
  them, by a row above the Quake and trap walks, which a stun doesn't stop; later ones draw none,
  leaving the stuns to the Val'kyrs. The Shockwave comes first: the kept stun goes on an Enrage or
  Frenzy only with no hunter or other stunner for it and nobody crossing that Shambling's front
  within 5 s.
  Heroic melee DPS kill a Frenzied Shambling. Every other DPS stays on him all phase one but for the
  ranged help: the plagues kill the Shamblings, and the free tank keeps a leftover through the first
  winter.
- **Ranged help** (`lk.help`, plan decision 403): from 20 s before the third Shambling is due, or
  while three are up, ranged DPS within 30 yd and in sight kill the weakest one held at 50% or less
  until it is dead, with nothing of theirs that hits an area near any (Splash), the add brake kept.
  Not when the delay, 0.25 s per 1% the Shambling has left, puts his 70% under 4 s (2 s once
  helping) before the next summon's cast (`LichKingClock`: casts 15 s after the pull, then 60 s
  apart; his pace since 45 s in).
- **Control**: stuns (only below the immune DR) Hammer of Justice, Concussion Blow, Bash, Kidney Shot,
  Shockwave, Holy Wrath, Shadowfury, War Stomp, Intimidation and Gnaw with the pet in melee
  (Intimidation's DR read off its pet's stun 24394); slows
  Chains of Ice, Slow, Concussive Shot, Frost Shock, Curse of Exhaustion, Hamstring, Wing Clip,
  Frostbolt, Piercing Howl.
- **Necrotic Plague** (`lk.plague`, `lk.cure`): every phase one plague goes to the Shamblings: a
  non-tank carrier's goal is one the free tank holds, else one out of the ground, else a ghoul on
  the free tank, else any add. It walks, forced, interrupting, to 3 yd off the nearest goal without
  the plague, or the nearest with it if none, on the camps' side (opposite `away`), else up to 90°
  either way in 30° steps: the first spot clear of traps with no other member within 4.5 yd, else
  the first clear of traps, a line one blocks walked round it (Shadow Traps), re-picked at most each
  second while another member stands within 2.5 yd of it or its goal has caught the plague with one
  free of it up. Any with no add alive, every one after
  phase one, and one whose carrier, at its landing, can't run into jump reach of such an add 1.5 s
  before the first tick (`far`) or finds no such walk (`stranded`), either kept till it ends: it
  walks 12 yd off every member and add's combat reach (winters: outside 49 yd), within 27 yd and in
  sight of a curer while any spot is, picked anew once the floor under it is gone. One curer
  per carrier, healers then guid, kept while it can
  cure, dispels a phase one plague once the nearest unit in jump reach is a goal (`delivered`; the
  free tank's own `addtank`), one already plagued only with no goal free of it or under 2 s to the
  tick, any other at once with no unit in reach (`isolated`), and either with under 1 s to the tick
  or the carrier under 35% (`emergency`), the rule re-checked on live positions at the cast. Class
  disease cures and Cleansing Totem wait all fight (the plague is its only disease, and a carrier
  lands before the state tick lists it), cures that also strip a disease (Cleanse, Purify, Cleanse
  Spirit, Cure Toxins, Stoneform) only off a carrier; a shaman bot's Cleansing Totem already down is
  replaced by Mana Spring, else Healing Stream (`lk.cure` `totem`).
- **Infest shields** (`lk.infest`): in phases one and two, from 8 s before each Infest lands (the
  first 7 s after the pull, phase two's first 16 s after the first Quake, the next 24.5 s after the
  last cast began) until it lands, 5 s past a late one at most (`1`), and in heroic phase three from
  8 s before each Harvest Souls is due (14 s after the second Quake, then 100 s after the last cast)
  to 10 s past it or its cast (`2`), every priest bot, shadow too, shields the member lowest in
  health points, in range and sight, without Weakened Soul, ahead of its heals and below the plague
  cure and walk. Above the shields, with the aura not yet up: DK bots cast Anti-Magic Shell during
  each Infest cast in phases one and two (tank DKs in phase one only, keeping it for Soul Reaper),
  warlock bots Shadow Ward in phase one's window and during the cast in phase two.
- **Raid cooldowns** (`lk.cover`): one per Infest in phases one and two, per heroic landing in
  Frostmourne (dealt among those inside, not stunned or on a vehicle, from the landing), and per
  heroic return from Frostmourne, in turn over Aura Mastery (1), Divine Sacrifice (2), Anti-Magic
  Zone (3), Divine Hymn (4) and Tranquility (5), each going to the lowest-guid bot with it ready, a
  healer first for the two channels; a kind nobody has ready is skipped. Aura Mastery needs Shadow
  Resistance Aura up, Divine Sacrifice the Divine Guardian talent and 50% health, Anti-Magic Zone
  three members within its radius; Divine Hymn waits for phase two. Cast on self from 1 s before the
  hit (channels from the hit) to 1.5 s after, breaking the bot's own cast, a channel standing still.
  In phases one and two the class nodes of all five are blocked (`cover hold`).
- **Infest before the winter** (`lk.infeststop`, plan decision 402): in phase one with him at 71% or
  under, DPS bots are braked on him while a member has Infest, it is cast or it is due within 5 s:
  once a pull, 10 s at most, and only while `LichKingClock` still puts 70% 4 s before the next
  summon. While anyone has Infest, raid and free healers heal the lowest Infested member in reach
  first, unless six in reach have it and the group heal trigger fires. Nobody casts Divine Hymn or
  Hymn of Hope in phase one's shield window or with Infest up until the first winter ends (`hymn
  hold`).
- **Healers** (`lk.healer`): healer bots ranked paladin, discipline priest, druid, shaman, holy
  priest, then guid; the first two (one with two or three healers, none alone) heal the tanks, the
  next, from five, is free, the rest heal the raid. In phase one with two tank healers and both
  tanks named, the first heals only the free tank, the second only the holder, each under the
  almost-full threshold. Ahead of the healer engine a tank healer heals
  the reaper taker (the free tank, else a human tank not holding him) first from 5 s before each
  due Soul Reaper (40 s after a Quake, 30.5 s after the last one, 7 s after a heroic return; up to
  10 s late) until it lands, else the lowest tank, either under the almost-full threshold, and a
  raid healer the lowest other member under the medium one, in heal range and sight, off vehicles
  and Frostmourne; the free one, anyone with nobody
  under, and a raid healer while the engine's group heal trigger fires keep the engine. Paladin
  healer bots keep their Beacon of Light on the holder, recast under 5 s left, in heal range and
  sight, outside Frostmourne and the outro, the class beacon nodes held while live (`beacon hold`);
  a paladin tank healer whose Beacon is on the holder first heals that taker, else
  the lowest of the free tank under the almost-full threshold and any Infested member, so Beacon
  copies each heal to the holder. In
  phase two but the edge set, a healer with a spike to answer holds its plain stack walk (`lk.stack`
  ending `heal`), its heal stopping one in flight; so does a tank healer with such a tank to heal, or
  one of `lk.healsahead` with a heal ahead under way or hits coming on a tank 8 yd inside its reach,
  except from 5 s before a
  Val'kyr wave to 6 s after (one grabbed off the stack starts 17-27 yd out, near the edge). Defile
  walks still run.
- **Soulstones**: warlock bots by guid stone the main tank (the holder, else the one the holder pick
  would choose), then the first two healers by that rank, from 30 yd in sight, whenever the target
  has none and the stone is off cooldown, between pulls too.
- **Shadow Traps**, heroic (`lk.trap`): see the table. Dodges and walks key on the trap's 3 yd
  trigger, not its 10 yd throw (plan decision 371); the ring's places on the throw. A melee DPS bot
  whose straight approach to its pick passes within 5 yd of a trap walks to the clear spot in its
  melee reach nearest it (`reach`), else holds (`hold`). Stands, sweeps, plague and boundary walks
  that start outside a trap's 5 yd stay outside it, and in phase one nobody within 12 yd of a trap
  takes the generic set-behind or rear-flank step, so no walk leads a bot back into a dodge. A
  stand, plague walk or `reach` whose line a trap blocks goes by the waypoint within 20 yd, 7 yd off
  traps, that makes the shortest walk with both legs clear, again from each one reached: a stand and
  `reach` first one no nearer C than any trap on the line, so the melee and the holder pass a trap
  on the main tank on the one side, the rim's. The trap a step is for (`lk.stepfor`) is walked off
  towards the next place (plan decision 402): no dodge while the bot's plague or stand walk leaves
  its 5 yd, at 4.5 yd/s, 0.7 s before it arms; else the first clear spot on that walk, or on a
  melee DPS bot's to the outer place (`step`), before any other. A healer in a trap's reach first
  finishes a cast that leaves it the time to walk out.
- **Ice shards** (plan decision 402): the four block sight until the first winter opens them; a bot
  without sight of its target drops it, leaves the combat engine and stands idle, unseen by the
  healers. In phase one trap dodges (falling back to a blind spot), `reach`, boundary and cover
  spots are taken in sight of him or the pick and of the middle place, checked from the spot and
  1 yd to its sides; a camp seat blind to the outer place, or a healer's to the free tank's, moves
  onto the middle place. A melee DPS bot blind to its pick takes a boundary spot with sight
  (`sight`), and no set-behind or rear-flank step ends in a blind spot (`shard guard`).
- **Shockwave boundary** (`lk.boundary`): in phase one a Shambling with a victim fouls a melee DPS
  bot with no stand that isn't that victim within 3 yd of its centre (`step`), or within 22 yd of it
  (Shockwave's 20 plus 2) and 60° of its bearing to the victim (`cone`: the 104° cone plus 8°), or,
  while the free tank holds it at the inner place (Layout), of `away`, where the face spot turns it
  (trap dodges preferring a spot no Shambling fouls use this test too); a fouled bot stays so
  until 3.5 yd and 70°. It walks round its pick (with no pick, braked, the nearest Shambling),
  unless that is a Shambling with no victim or on the bot: to the nearest of 16 spots round the
  pick, on the floor and clear of traps, preferring spots no Shambling fouls and taking a fouled one
  only when its own Shambling pick fouls it. Rings in turn, the first with a clean spot winning,
  else the nearest fouled one of all: 4 yd from a Shambling (its melee reach less 2 yd from him),
  then its melee reach less 0.5 yd, each 90° or more off the bearing to its victim, then both at
  75°, then 8 yd at 90° and 75°. With none, it sweeps rings 2-16 yd round itself, 2 yd apart, at 16
  bearings, for a spot on the floor, clear of traps and fouled by no Shambling even at 3.5 yd and
  70° (so arriving ends the step), taking the one nearest the pick in the first ring with any. Reach
  melee parks a bot inside the boundary of a target that moves, and in front of one whenever the
  trap guard drops set-behind. Fouled by no Shambling, a melee DPS bot with no stand on him, not his
  victim, within its melee reach plus 3 yd of him and 60° of his bearing to his victim (until 70°)
  takes the first clean spot of those rings round him (`front`; at 25H on `6bfeb8f2b` 39% of phase
  one melee samples within 10 yd of him stood in front of him or in a Shambling's cone).
- **Channelled area spells** (plan decision 349): in phase one nobody casts Blizzard, Hurricane,
  Volley, Mind Sear or Rain of Fire (`icc lich king channel hold`): the ghouls are left to the
  plague, DPS stay on him. Phases two and three keep them.
- **Splash**: in phase one and the winters, area damage within 12 yd of a Shambling is held, a spell
  triggering an enemy area one (Mind Sear) counted: a non-tank's near one not yet held 3 s at its
  tank or one the bot is braked on, a ranged helper's near any, and its running enemy area channel
  stops once the area plus 3 yd reaches one (`splash stop`; never a friendly one, so Tranquility
  still covers Infest); the holder's, while a free tank is named, near one not on it that isn't held
  yet or whose victim leads the holder's threat by under 40k.
- **Nitro Boosts**: only on a walk past 8 yd that is late without them: the plague walk over the
  time to its next tick less 1.5 s, the Quake hold over the cast's time left (any length with no
  cast), the Defile run over its 2 s cast, a winter stand where the time outside 45 yd after
  Remorseless Winter lands (his walk to C and 2.5 s cast, else the cast's time left), at
  7.9k/10.6k/10.6k/15.9k a second (10N/25N/10H/25H), costs 75% of the bot's health.
- **Winters** (plan decision 410): groups laid out at his turn to passive (Layout), a member keeping
  its seat all winter. Winter stands are walked forced, racing Remorseless Winter's first ticks;
  phase one stands walk at combat priority. Three ranged DPS bots, four of seven or more, are sphere
  guards (`winter guard <n>`), hunters first, one a group before the middle's second; a dead one is
  replaced from its group. An Ice Sphere's target outside the Quake takes the sphere step (`winter
  sphere`). Priests and paladins dispel Soul Shriek, silenced healers first, paladins never a plague
  carrier, whose plague Cleanse takes too (`lk.silence`).
- **Spirit tanks** (plan decision 410), in their gaps: each Raging Spirit goes to the one with less
  to hold, a Shambling counting two, a tie to the nearer, and is taunted once unrooted and off its
  tank, which first walks to 27 yd of it (`gap reach`), with a Shambling on it too: a lone tank
  can't reach the third group from its gap. The free tank, or with it dead the last bot tank, puts
  Shamblings before spirits: it taunts a loose one and one in its emerge's last 1.5 s, keeps the
  taunt while one is loose, coming or emerging, walks to 3 yd of one until it holds one
  (`gap fetch`), and taunts ghouls only with none alive. What a human tank holds counts for no bot
  tank and is never taunted off it; melee DPS join it there. A pile not yet within 2 yd of its place
  (once there, 5) is led in from 6.5 yd past it (`gap lead`). A hunter or rogue bot whose pick is a
  Raging Spirit on its spirit tank casts Misdirection or Tricks of the Trade (rogue: within 20 yd)
  on that tank. Later phases leave every spirit to the free tank.
- **Floor gap** (plan decision 405): while the platform is `DESTROYED`, no bot on it gets a new walk,
  charge, Blink or Disengage from anything (`floor gap`, `floor gap spells`). A walk ordered then is
  laid on whatever lies below, so it sinks its bot from the first step (25N on `d7cf9fb65`: 174 of 218
  sank, none of the 163 still waiting for theirs); a bot that stands, or finishes a walk ordered
  before, stays up.
- **Broken ring** (plan decision 405): while it is down, reach walks, tank facing, set-behind and
  rear-flank steps, charges and Intervene to a unit past 44 yd of C (3 yd ahead of a moving one) or
  under the floor are held, and a Blink or Disengage that would land there (`floor guard`, `floor
  guard spells`, `floor guard intervene`). Their path aims at the unit, so it is laid on whatever lies
  below: on `d7cf9fb65` bots sank 2,322 times in phase two, 2,270 of them on `reach melee` or `reach
  spell` (60 pulls).
- **Winter pets** (`lk.pet`, plan decision 403): through both winters pets and guardians are passive
  (`pet hold`, their stances back after) and go only onto a Raging Spirit, ghoul or Shambling (that
  one held 3 s) a tank holds past 46 yd of C, by a way that stays past it or starts inside: their
  owner's pick, else their current one, else the nearest, spirits first, then Shamblings, from under
  80% of the tank's threat until 90%. Else they come back to their owner. No bot casts Mirror Image
  in a winter (`image hold`), nor, with no such target for it, Force of Nature, Feral Spirit, Summon
  Water Elemental, Summon Gargoyle or Shadowfiend (`summon hold`).
- **Brake** (`lk.brake`): in phases one to three, non-holders at 90% of the holder's threat until
  80%: nothing of theirs lands on him, nor area damage within 15 yd, the swap taunt and the spirit
  redirect excepted, and auto attack and shot stop. A DPS bot at 90% of its tank's threat on a held
  Shambling until 80%, in any phase, is braked on that Shambling the same way, area damage left to
  Splash (`lk.addbrake`), and in any phase on a Raging Spirit a tank holds (`lk.spiritbrake`). A DPS bot is
  also braked on a spirit until it settles, a tank player its victim in its melee reach (then within
  8 yd) for 3 s, a new victim restarting the count, while a bot tank can take it: in a winter either
  spirit tank, else the free tank (`lk.spiritwait`). A hunter's open Misdirection window lifts the
  brake on the unit it is for (Winter Misdirection). Outside winters a braked bot's pets and
  guardians leave a unit it is braked on, cast dropped, for its pick, else follow it.
- **Winter Misdirection** (`LichKingRedirects`): each emerged Shambling its tank hasn't held 3 s, then
  each spirit its spirit tank hasn't settled, rooted ones included (threat built during the root picks
  its first victim), gets one hunter: Misdirection ready, unit in sight, within 30 yd and past melee
  range; no sphere guard if another can, then the nearest to the tank. It casts on that tank and shoots
  the unit (`lk.target` `redirect`) until 1 s before the 4 s window closes, its pet staying off. A unit
  gets no second window for 15 s. Rogues use Tricks of the Trade within 20 yd once the tank holds their
  spirit or Shambling.
- **Tank buttons** (`lk.defensive`, `lk.humancall`), in phases one and two the saves above, a human
  tank called for the same; else: the holder at 15 Plague Siphon stacks and each Soul Reaper,
  the free tank on an Enrage on it no hunter, stun or called stun answers, heroic: any tank with an
  unstunned Frenzied Shambling on it, the holder under 70%, any other tank under 40%, the free tank
  while its reaper taunt is elected (every button but Frenzied Regeneration and every taunt is off
  the global cooldown, so the taunt still lands at once); from 15 s before a due Soul Reaper its
  taker spends none on anything else unless under 40%; Anti-Magic Shell only on Soul Reaper (Plague
  Siphon is physical); class buttons held to 25%; a human tank is called on the same windows, as
  reaper taker while the holder has Soul Reaper.
- **Defile** (`lk.defilerun`), from the listener's cast start: the target runs, forced,
  interrupting, to a spot 14 yd off every other member, 12 yd past live puddles, within 40 yd of C,
  on its side of the stack, else 16, 12 or 8 yd straight out. Every other bot but the tanks, edge
  casters, the wave's soaker and trapper, and a chaser out of its carrier's reach walks to its
  spread spot on the floor, clear of puddles on the way (`spread`); the rest, and those with no
  spread spot, within 13 yd of the target or its spot step 13 yd off both. The same bots walk to
  their spread spots from 3 s before each due cast until it starts, or 2.5 s past due
  (`prespread`). Due: 38 s after the phase's Quake, then
  32.5 s after the last cast, at once on a heroic return from Frostmourne; a Val'kyr wave due 0-3.5
  s after it, or due under 5 s (10-man: 4 s) before it, moves it to 5 s (4 s) after the wave. Waves:
  20 s after the first Quake, then every 45 s, one due within 5 s after a cast moved to 5 s after
  it. Anyone within 10 × scale + 2 yd of a puddle steps out; spots keep 10 × scale + 3, walks 10 ×
  scale + 1.5.
- **Val'kyrs** (`lk.valkyr`): while one carries (heroic: above 50%), every DPS bot is on the one called
  (`lk.focus`, plan decision 416): inside 47 yd of C before one past it, then with a healer aboard,
  then the one whose way to 47 yd at 3 yd/s and health to take off at 10k a DPS bot a second come out
  nearest each other. She stays called until she lets go, unless she passes 47 yd or a healer is
  grabbed after. The phase two set follows her (`lk.stack` `p2 drag`), and from 43% to 40% goes to
  the edge once no Val'kyr lives (heroic siphoners too), until one carries (`p2 edge`).
  Ranged stand and shoot until she is over 27 yd off, then walk with the stack until 15 (`follow`);
  warlock and hunter DPS, once she is over 25, shoot her from 36 yd on her bearing, 10° apart
  (`edge`). In phase
  two a warlock at its stack node with no circle within 8 yd of it lays Demonic Circle: Summon;
  within 3 s of its wave's end, one more than 12 yd from its node Teleports to a circle within 40 yd
  and 12 yd nearer the node, a hunter in combat Disengages toward the node, turned in the same tick.
  From 41% in phase two the call and the siphoner pick stop and DPS go to him (`push`), stuns and
  slows go on. One stun in flight and one slow kept up per Val'kyr, those not called first, the next caster at 0.5 s left, a
  1 s grace for a cast in flight, one duty per bot, never the holder. In waves 1-3 (a Val'kyr first
  seen over 20 s after the last wave began opens one), once a wave, a free warlock bot on duty with
  Inferno ready and an Infernal Stone (from level 50 maintenance teaches Inferno and keeps 5 stones)
  drops it on a carrier no stunner holds, under 0.5 s of stun left and no stun cast in the last 1 s,
  where its stun lands: on the carrier, led along its path up to 5 yd, in range and sight
  (`inferno`); Inferno's 10 min cooldown makes each wave's warlock another. Melee chase while the
  line clears every puddle, ranged past 30 yd too; healers stay. A melee chaser with a puddle in the
  line walks a waypoint beside the first one, latched until reached, reach held (`round`). Once the
  carrier is past the broken ring (Broken ring), a chaser out of reach or off the floor walks toward
  the floor point on her bearing up to 43 yd out, to the first spot 4 yd inside its reach of her,
  else 1 yd (`ledge`, latched, reach held): ranged keep her all the way, melee until about 51 yd
  out. One with no such spot, or no way to it round the puddles, goes back to him. A bot a Val'kyr
  lets go with no floor under it dies as a player's fall kills it, the fallen ring included, the
  wave's despawn too (`lk.drop`, plan decision 409): it drops at real gravity (`MoveFall`) and the
  script kills it below Z 700, immune or not, about 4-9 s after the drop; with the script idle it
  lands at Z 0 after about 16 s through `HandleFall`. One coming down on the platform's rim wall (Z
  818-838, under drops 49-54 yd out over the broken ring) slides out 2 yd at a time and falls on
  (`SlideOffRim`). Until then its every action is zeroed (`fall` multiplier), no duty counts it and
  it loses its threat, so he turns away. Nobody resurrects the body, its own Soulstone and
  Reincarnation included, nor one that dies in her arms past the floor (`body`: three of 38 on
  `d0bdaba21` stood up there by a stone and walked back in). One let go over floor lives; a real
  player's client makes its own fall. Heroic siphoners (attackable, so not a fresh Val'kyr; no
  68985, Z above 850, within 20 yd of C): the free tank taunts each once taunts land, at its siphon
  spot, never-taunted first, then longest ago (`lk.siphon`), and ranged kill the lowest once no
  carrier is called.
- **Vile Spirits** (`lk.side`, `lk.vile`): east from the second Quake, flipped at each cast; the
  holder drags him over and the raid follows. One soaker, a bot with Divine Shield, Dispersion,
  Cloak of Shadows or Ice Block ready, non-healers first, else the free tank, walks into woken
  spirits within 8 yd and 5 yd of the floor after its immunity or button; a non-tank with nothing
  left ready waits on its spot. The lowest-guid hunter with Frost Trap ready drops it once they
  wake. Once a woken spirit is within 12 yd of the stack, one paladin bot a wave with Divine
  Sacrifice ready and 50% health, not the soaker, Divine Guardian first, then guid, breaks its cast
  for it and drops it once Divine Guardian is up (`lk.vile` `sacrifice`). Ranged DPS shoot woken
  spirits within 20 yd of the stack, skipping a burst one, unselectable for its last 3 s.
- **Harvest Soul**, normal (`lk.harvest`): inside, non-healers attack the warden and kick Soul Rip
  from the second scan that sees it (Kick, Pummel, Shield Bash, Mind Freeze, Counterspell, Wind
  Shear); priest and paladin healers dispel it off Terenas or themselves, and every healer heals
  Terenas under 80%.
- **Heroic Frostmourne** (`lk.bombdodge`, `lk.stack` `fm`): the lowest-guid bot tank inside leads,
  else the lowest-guid bot. With a bomb's ground point within 13 yd it walks to the nearest spot 13 yd
  off every bomb, else off those landing within 4 s, else notes `stuck`. The rest stack within 3 yd
  of it, forced only while it dodges, reach held for everyone inside. Ranged DPS kill the woken
  Wicked Spirit nearest it within 30 yd of themselves.
- **Housekeeping** in the tick: the heroic buffs, a saved `rti` of cross or star reset to skull once
  per instance.
- **Hooks**: lust in phase one, and in phase three once no Raging Spirit lives; damage cooldowns in
  phase two only while a carrier is called, so none between waves or from 41%; opener boss 36597,
  shadow and frost resistance.
- **Cooldowns on a Val'kyr** (`lk.burst`): the shared burst gate saves its names for bosses, which she
  isn't, so a row of their own casts them (`LichKingCooldowns.cpp`) by a DPS bot in reach of the Val'kyr
  in `lk.focus`, Killing Spree only over floor. In the first winter, him above 41%, DPS bots hold for
  the first wave each ready damage cooldown or on-use trinket of 2-3 min, talents counted, that would
  still be down at its first carry (`wave hold`, plan decision 423): 23.5 s after the Quake's cast,
  before it 89 s after his 70%. Longer ones, defensives and heals aren't held.
- **Skipped without the class**: no warlock bot, no soulstones or Circle return; no hunter bot, no
  Disengage; neither, no edge casters; no paladin bot with Divine Sacrifice ready, no Vile
  sacrifice.

`GetLkTarget` (`lk.target`), tanks, DPS and healers, per bot per ms: a player's skull, not for a
healer or a bot braked on it; in the outro him while levitating; then the late picks (called
Val'kyr, siphoner, Vile Spirit, warden, Wicked Spirit), and inside Frostmourne nothing else; nothing
on a vehicle or under Harvest Soul's stun. Winters: the free tank (Spirit tanks) a loose Shambling
(`loose`; its own first until that one is in melee reach), one emerging (`emerge`), its own lowest
(`leftover`), then, like the other spirit tank, its spirit, last a ghoul; DPS him in reach while he
walks to C, before the Quake and his cast (`walkback`); a hunter the unit its Misdirection window is
for (`redirect`); sphere guards, and in the second winter
every ranged DPS, the sphere in sight within 30 yd nearest its target, then a spirit, Shambling or
ghoul in that reach; the first winter's other ranged a sphere within 18 yd (25H 28) of its target, a
Shambling, a spirit, a ghoul, then any sphere; melee DPS the held spirit or leftover, then any;
healers nothing. A DPS bot takes a Shambling only once its tank held it 3 s, skips a spirit or
Shambling it is braked on and, left with nothing (melee: braked on the held spirit or leftover),
waits (`spiritbrake`). Phase one: the holder him; the free tank a Shambling in its emerge's last 1.5
s (`emerge`), else its lowest Shambling, else the nearest loose add, a Shambling first, a ghoul only
as their holder, else its lowest own; the ghoul holder a ghoul loose within 15 yd of him, else as
the other DPS; heroic melee DPS a Frenzied Shambling they aren't braked on (`frenzy`); ranged DPS
the one they help on (`help`); else him (`infeststop` while the stop holds them). Phases two and
three: the free tank, in phase two a leftover Shambling as in the winters first, a loose or its own
spirit, ranged a leftover sphere (it still knocks its target
off the platform), DPS the lowest living Shambling they aren't braked on (`leftover`), then the
lowest spirit they aren't braked on, ranged both within 30 yd, else him; a melee bot on a spirit or
Shambling walks 3 yd behind it from its victim, out of Soul Shriek's cone, else, within 12 yd of him, leaves
its stack node (`lk.stack` `p2 spirit`). A braked bot gets nothing for him.

A stack walk whose straight line crosses the Soul Shriek cone of a spirit in combat on someone else
(17 yd, 52° each side, 30° on 10N; a cone the bot already stands in is ignored) goes by the point,
reached clear of every cone, on the floor and off puddles, giving the shortest walk: 19 yd from the
spirit 20° past either cone edge, or 3 yd behind it; with none it holds (`lk.stack` ending `cone`).

Rules: `OwnTargeting`; a `Block` of the pickers, follow, random moves and the pet picker while the
resolver holds a tank or DPS bot; while live, `DebuffOnAttacker` blocked for non-tanks (`add dot
hold`) and a healer's pickers (`healer target hold`), and `army of the dead` in phase one and the
winters (`army hold`), the raid cooldowns' class nodes in phases one and two (`cover hold`), warlock
bots' `soulstone` on the Frozen Throne, between pulls too (`soulstone hold`), the four save spells
on party members in phases one and two (`save hold`), the stun keeper's class stuns (`stun hold`);
`OwnMovement` over every Mover row, Attack kept under
an `LkState` walk or stand, Attack and Reach under a `LateState` one (a Harvest Soul victim walks to
the Spirit Warden, far stack nodes step into melee), Attack alone in heroic Frostmourne and on a
walk round a puddle; spell movers blocked; `AvoidAoe` (it flees a few yards at most, against the
forced runs), tanks' taunts blocked while live, their caster form from the intro; the tank defensive
hold. Multipliers: brake, splash, cure hold, redirect hold (the class Misdirection and Tricks of the
Trade only onto the holder, while the caster's pick is him), wave hold, floor guard, fall (between
pulls too).

## Decisions

Source, then the choice:

- WT, IC (adds faced off the raid; the plague must reach an add before its 5 s tick): the adds stay
  within a carrier's run of both camps, not on WT's rim; area damage held only near a Shambling not
  yet at its tank or one the bot is braked on.
- AG, the user (plan decision 226; 25H on `50b75b0cb`: 30 of 30 pulls died in phase one, Shambling
  melee 368, his melee 250 with Plague Siphon at 7-81 stacks as each plague hopped add to add about
  five times): the first two phase one plagues grow on the add pile, later ones end away from
  everyone before the first tick (one Siphon stack each, nobody else catching them), and DPS stay
  on him (decision 323 below). The jump reaches 10 yd, and a 25H
  tick (150k a stack) kills a tank, so a plague on the free tank is dispelled beside an add. Heroic
  melee still kill a Frenzied Shambling (Frenzy under 20% lasts 10 min). Replaces killing each held
  Shambling with him held at 72% (decision 11), the ghoul cleave (91) and heroic phase one kept as
  built (206).
  The add brake stays: a Shambling one-shots a non-tank, and DPS out-threat a fresh taunt within
  seconds. A pile carrier with no trap-clear walk isolates instead: at 25H on `7f46b4b07`, 22 stood
  still in their square (the pile 24-43 yd off, every line past a Shadow Trap) until the emergency
  cure jumped the plague onto a neighbour. `--plague` on `ba5375e96`: the raid-side spot sat among
  the melee on the Shambling's back, so 7 25N pile plagues jumped onto a member 0.5-1.1 yd off, and
  later ones onto members 9.4-10 yd off (the rule taken at the duty tick, cast later) or adds inside
  the core's reach (its 10 yd from their combat reach): the delivery spot keeps clear of members,
  and reach and the cure rule follow the core and live positions. On `241489236` 11 of the 25H
  plagues `226 plague` put on members (7 later ones 9.7-10 yd off) gave no member the jump aura, its
  samples lagging the removal up to 0.1 s; the core's player reach is exactly 10 yd 3D, checked in
  the cure's own tick, so the cure rule stays, and `308 plague` reads member landings from the jump
  aura.
- The user (plan decision 323, replacing 253, 277, 288 and 310's Shambling focus and 72% hold;
  both kill videos leave every Shambling at 96-99% while the raid hits him, the plague killing them,
  and push through 70% with two alive; here a 25H Shambling under focus took a median 60-86 s
  against 60 s between summons, so 3-6 spawned and Shambling melee and Shockwave were the top
  killers, his lowest 71-73%): DPS stay on him all phase one, in every difficulty; the pile's
  plagues kill the Shamblings, the free tank keeps a leftover through the first winter, heroic
  melee still kill a Frenzied one. Back out per difficulty if its phase one gets worse. The free
  tank holding it is what matters: with every DPS on him on `bb27ea40b` and `fffd5c2d1` the second
  25N Shambling lived into the first winter in 29-30 of 30 pulls, followed the free tank to the
  spirit stands, and its Shockwave hit 126 past its victim there on the first.
- The user (plan decision 386), RG (its drawing of the walk; the melee, ranged and Shambling
  triangle; the end near the edge for the first winter), on `910f38ce5` (25H, in squares by the
  stairs: Shockwave 210 deaths, a member in a held Shambling's cone in 26% of its samples, 81 trap
  hits from melee crossing 7 traps): phase one is the ring walk (Layout, Duties), every held
  Shambling faced away from both camps, a trap on the main tank passed on the rim side, and a DPS
  death knight holding the ghouls in the melee. RG names no moment to step: a step per trap at a
  group's place fits our pace, as 25H drew a median 9 traps before the first winter at 2:35 (25N,
  with none, at 2:01), and his health closes the rest. What it must improve is how fast the plague
  kills: on `910f38ce5` 19 and 23 of the 30 first and second 25H Shamblings died before the winter,
  7 and 0 at 25N, with the plague on them for 31% and 41% of their lives (25N 41% and 36%), its
  stacks sound (25H a median 3.4 and 7.9 a tick) and cures a median 0.2 s after `delivered`; for
  25-35% of those lives it sat on a ghoul beside them, which the death knight now keeps by him. A
  ghoul's death or its plague running out also adds a stack, so the second Shambling's ticks may
  come out lighter. Replaces 92's and 371's squares and AT, 321's facing into the ice shard, 348's
  hold, 351's turn of the layout and 372's free tank on every ghoul.
- The user (plan decision 390) on `f77e72c6e`: the holder faces him on every step and its healers
  walk after it. It ran 82-85% of its walk with its back to him, his swings landing on it for 15.0k
  a second at 25H, 8.6k with him in front (25N 9.9k, 5.9k); healing on it halved in a step's first 2
  s, 75-88% of the healers walking; 24 of 37 25H main tank deaths in phase one came within 4 s of a
  step. And no Distracting Shot, RG's way to pull a new Shambling in: it one-shots the hunter, 33 of
  56 casters at 25H and 14 of 40 at 25N dead within 12 s.
- The user (plan decision 413; `0a1cfda74` and `d0bdaba21`, 25H: his tank died in phase one in 7 and
  6 of 30 pulls, the free tank in 7 and 5; 13 of the 19 went to two of his hits in a row, 1.7-1.9 s
  apart, and 43-44% of his 25k hits found a cast heal under way; on `0a1cfda74` three Shockwaves
  loosed by a tank's death killed 41 of phase one's 82): healers cast ahead of the hit, all of them
  on a tank about to die, saves come singly and for a reason (before, 105 of 400 on top of another),
  healers cast while the holder walks. Replaces 309's externals on the loaded free tank
  and, in phase one, the health triggers of 279 and 304. The 40% floor is the lowest that asks for a
  heal at the first hit of every such death (35% misses one of seven): on `0a1cfda74` it asks at 86%
  of his swings, 23 casts a minute, ten landing, a paladin's 44% of its time. A second swing counted
  asks at 98%, so each attacker counts for one.
- The user (plan decision 402), on `59a710cf1` (25H, 30 pulls and a filmed one):
  - A trap that makes the raid step is walked off towards the next place: 734 of 2,373 ranged walks
    there set off over 60° off it to dodge it first, arriving 0.8 s later.
  - The ice shards: in 4 pulls 13 melee 1.6-3.9 yd from the 43° one, he having gone on from O4, had
    no sight of him and stood idle 11-21 s, four dying. Navprobe finds every one of them blocked and
    56 of 56 casting ones clear. O4 moved 3 yd in, off the shard.
  - Infest before the winter: 26 of 77 phase one Infest deaths came in the 11 of 261 casts within 6
    s of his 70%, the raid leaving for its winter slots with it up. The stop at 71% is short and for
    Infest only, unlike the 72% hold decision 323 dropped, which waited for Shamblings to die. His
    pace since the pull counts the opener and puts his 70% a median 10 s early at 1:56 (25H), 3 s
    counted from 45 s in; replayed at both sizes with 1 s spare, 7 of 26 stops ran past the next
    summon, against 2 of 23 from 45 s with 4 s.
  - The leftover (amends 323): the first winter's ranged had no target for 59% of it, a median 47 yd
    from the Shambling, and 7 of 10 leftovers at 98% or more outlived it or the raid. So the ranged
    but the sphere guards, and the melee, hit it before the ghouls, which took 69% of the melee's
    first 10 s.
- The user (plan decision 403), same pulls:
  - Ranged help (amends 323): two or more Shamblings are up 92 s a 25H pull and three 17 s, and
    three kill about three times as fast as two. Replayed, helping from 20 s before the third leaves
    2 s of three up and his 70% 11 s later, which without the summon guard takes 11 of 25 pulls past
    the fourth (3). Every ranged bot on each one from 35% costs 14 s and 14 of 25, focus fire's old
    flaw.
  - Winter pets: hunters' and warlocks' spent 62% of the first winter in the storm and 49 of 122
    died there or vanished, for 0.27% of his health. Every Mirror Image, 33 of 33, went for him,
    whatever its mage shot.
- The free tank's spot 4 yd past the foremost Shambling and its 0.5 yd re-latch: on `56e84e0b1` 2.5
  yd past, re-latched only on a 2 yd move, let one sliding 1.3 yd turn the cone 30-41° onto the
  healers at 18-22 yd, all 17 of the 25N free tank's hits past its victim. Melee leave the cone the
  turn is heading for, since the tank's walk outruns the adds' turn.
- The user (plan decisions 307-315; Shambling melee 13.9 deaths a 25H pull on `3f864d085`, 395 of
  417 after the first tank death, the free tank first to die in 24 of 30; on `d4ae82a96` 17 of 135
  25H Shamblings hit a non-tank first with the free tank alive, 22-54 yd off at 3.5 s, and 9 of 12
  plague ticks taken had no curer within 30 yd): no Shambling melee deaths. Every phase one plague
  goes to the pile (308, replacing 226's first two and 278's 20 yd); one tank healer per tank (309);
  no soulstone, battle res or Shambling stand-in for a dead free tank (311); redirects onto it at
  each emerge (312); its reaper button at any health and buttons saved 15 s before (314, amending
  304's 70%), its taunt kept 8 s before (315). The investigation's lane fixes: running area channels
  stop near an unheld Shambling; the free tank's own button under load; the reach walk forced and
  capped at 35 yd.
- A hold of every DPS bot on him (25N on `f094c7a60`: about 1,100 pet casts on him meanwhile): the
  brake moves a braked bot's pets too.
- `--guide` `add tank` on `f12edcb70` (an emerge with the free tank past Taunt's 30 yd went
  untaunted to a non-tank, 12 of 61 at 25H, 11 of 108 at 25N; a Shambling lands 1-30 yd in front of
  him, up to 57 yd from its spot at 25H once traps move him): the free tank walks to 27 yd of the
  Shambling it must taunt, capped at 35 yd while holding another, whose cone it would drag at the
  raid. The cap was 12 yd until `add6f2e78`: there all 12 heroic emerges needing a longer walk went
  untaunted (to healers 9 times), against 5 of 56 within it; 28 until plan decision 307.
- Deaths on `f12edcb70` (25H: a warrior tank without Defensive Stance at the pull in 7 of 10 pulls,
  dead in 6, his hits 53-72k against 58.7k health, 41-45k with it; a druid out of Bear Form took
  103k; the class stance node ranks under the raid rows): tanks take their form from the intro.
- `--guide` `holder adds` and `--tanks` on `f094c7a60` (25N, 8.4 yd from him: 22 of 23
  Challenging Shouts and Roars took him too, 18 role swaps right after one; 20 Shamblings turned
  from the free tank onto the holder after its Thunder Clap, Swipe or Shockwave): no area taunt
  with him in reach; the holder's area damage held near a Shambling it may pull.
- Script (Shockwave fires at its victim from wherever the Shambling stands and takes anyone within 2
  yd of its centre), `--shockwave` on `d98c29b4a` (25N: DPS chasing it from its emerge stunned it in
  the raid with Charge, Intercept, Hammer of Justice and pet stuns, so 28 casts 6 yd or more off its
  victim killed 105; inside its boundary 77 died, 25H 48): DPS start once it stands at its tank, and
  melee keep 3 yd off its centre, in the winter too: on `d0bdaba21` (25N) they stood 3 yd inward of
  a pile and stayed while it shifted up to 2 yd, 15 of the first winter's 23 deaths to one within
  1.9 yd of it. The user (plan decision 192), `--shockwave` on `347e9b710` and `ab30657c7` (25H:
  melee 3-6 yd in front of a Shambling the free tank held, in its reach and past the boundary, died
  in its cone, 87 of 182 deaths past the victim, mostly at its first Shockwave; in phase one the
  trap guard drops their set-behind; a free tank's trap dodge or re-latch put it inward of its
  Shambling, turning the cone across the raid): melee also leave any Shambling's cone, and the free
  tank's dodge and re-latch keep the Shambling it holds faced away. Plan decision 218, `--shockwave`
  on `72e8bfe59` (25H: 15 free tank casts more than 8 yd off its Shambling, stunned or slowed on its
  walk in, killed 28, 22 before any tank died): the free tank fetches it. Within 10 yd of him it
  fetches from its own place's side (plan decision 279): outward from C there pointed the cone
  through the melee behind him, the first 25N Shambling killing 2, 7 and 10 at 0:36 in three pulls
  on `7f46b4b07`; on `251390026` 16 25H free tank casts there killed 31. Kept at 25N (plan decision
  289): on `ba5375e96` two casts killed 9 there after the fetch walk, its re-aims refused while its
  first move's booking ran, carried the tank past its Shambling. `--shockwave` on `72e8bfe59` (25H:
  46 of 47 melee hits within 8 yd of a Shambling came with no boundary step and a trap within 15 yd,
  every back-half 4 yd spot inside its 11 yd): the step tries wider rings. `--shockwave` on
  `241489236` (25H: the free tank's casts hit 71 past the victim, 59 melee; 33 hits on melee held by
  a trap, their steps sought only round him across it; 18 on bots with no walk or stand, such as
  melee 7.6 yd into another Shambling's cone, past their melee reach plus 2 yd; trap dodges landing
  by the pile): the cone check reaches Shockwave's 20 yd plus 2, a step with no spot round its pick
  sweeps round the bot, and the trap dodge prefers a spot no Shambling fouls.
- `--spirits` on `4f95646ef` (25N first winter: the spirit tank at (7, 62) died in 17 of 24 pulls,
  its nearest healer 44 yd off, out of heal range; a spirit left a live tank 67 times, 64 for a
  member that hit it in the 4 s before, 36 within 0.3 s of the 3 s taunt aura's end): healers stand
  in every group, about 15 yd from the next gap's tank, and DPS brake on a held spirit as on a
  Shambling.
- [Taunt](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds) (it matches the
  top threat, and its 3 s aura's end hands the spirit to whoever passed 130%, melee 110%, meanwhile),
  `--spirits` on `a0320f695` (25N first winter, medians: DPS hit a spirit 0.4 s after it appears,
  the first taunt lands at 3.5 s, it stands at its tank at 5.0 s; 47 of 72 flips off a live tank came
  2.9-3.4 s after a taunt, 59 of 76 to ranged DPS braked at the flip or in the 3 s before): DPS start
  on a spirit once settled at its tank, held off it by the brake, since a bot with no pick falls to
  `dps assist` (25N winters there: its first cast after one hit a Raging Spirit 181 times).
- The user (plan decision 33), `--shriek` on `26d4d4ec6` (25N phase two: 73 Soul Shrieks hit 547
  members past the victim, 232 of them off a spirit on the free tank at (20, 4), 9 yd from the stack,
  melee on it among them): melee stand behind a spirit, not where reach parks them; ranged take a
  spirit within 30 yd only, since a far node's reach fights its stack walk. Where the free tank
  holds it, the user (plan decision 324, amending 33's spot 16 yd north; at 25N on `00b1d1cb9`
  spirit melee and Soul Shriek were the second and third killers, 91 of their 338 deaths in phase
  two; in kill A the
  add tank holds it beside him and the stack's cleave takes it from 54.7% to 4.8% in 16 s): beside
  him, the tank past the spirits on the line out from the stack, so Soul Shriek, cast at the tank,
  points away from the stack and the holder.
- Misdirection and Tricks of the Trade hand their caster's threat, on any unit, to the recipient,
  past the brakes; rogues pick the main tank within 20 yd in the first 10 s or while their threat on
  their target tops half the tank's, else their top-AP melee. `--redirects` on `42a171ef9` (25N: a
  Shambling turned onto a recipient 15 times, a spirit 39; 8 Shockwaves on the holder from the pile
  killed 47; 25H: him onto a melee 23 times, in 18 of 30 pulls before 0:20): redirects go only onto
  the holder, while the caster's pick is him. AG (plan decision 228; 25N on `50b75b0cb`: a spirit's
  first DPS hit came a median 12.6 s after it appeared): in a winter also onto a Raging Spirit's tank,
  so the tank leads before the brake bites. The user (plan decision 412; `0a1cfda74`: hunters waited
  until the tank held the spirit, and never helped with a winter Shambling): Winter Misdirection.
- The user (plan decision 47), WH (a Power Word: Shield blanket before each Infest), `--infest` on
  `f89dd28f9` (25H: Infest killed 354 in phase one, 5-12 a cast at the third and fourth, 0.6-3.2
  members shielded at each hit): priest bots shield before each phase one Infest at every
  difficulty, lowest health points first, since the hit is flat (25H median 14.0k against a
  non-tank's 26-34k). Shadow priests too: Shadowform allows the spell, and its 4 s cooldown without
  Soul Warding costs them two casts a window. The user, `--infest` on `72e8bfe59` (no member warded
  at any of 16,306 Infest hits): Anti-Magic Shell and Shadow Ward on each. AG (plan decisions 227
  and 233; 25N on `50b75b0cb`: 61 phase two Infests killed, 58 of their 912 hits shielded): the
  window also before each phase two Infest and each heroic Harvest Souls, whose 6 s channel deals
  2.5k or 4k a second; a raid cooldown also covers each Harvest Souls landing, cast inside.
- Script (an add keeps its top threat), `--shamblings` on `71cd04ca2` (warlocks' Seed of Corruption
  on attacker, hunters' Serpent Sting, healers' wands and Army of the Dead ghouls held Shamblings off
  the free tank, whose pick sat on far loose ghouls): no healer, DoT or army threat on an add, a
  healer's target only him, which a holy paladin's Judgement of Light needs; the free tank's single
  taunt goes to Shamblings, held for one emerging, and its pick to its own Shambling, since a ghoul's
  hit is negligible and a Shambling's one-shots a non-tank.
- Script (adds join zone combat at summon), `--shamblings` on `6fb528b18` (63 of 117 Shamblings
  emerged onto a non-tank, 28 onto a healer, despite those holds): the held taunt lands late in the
  emerge, and the free tank's pick goes there too, since a taunt keeps only matched threat once its
  aura fades. The next Shambling appears 60.4-61.1 s after the last; 15 of 59 second ones there
  came right after a ghoul taunt whose 8 s cooldown outlasted their emerge.
- WH: the plague cured once delivered, by one curer.
- VG (stun the Enrage cast), script (a stun cancels the 1 s cast), `--guide` on `f89dd28f9` (two 25N
  and two 25H pulls: 3 of 14 Enrages ran unanswered, none cut short; hunters were picked only with
  Tranquilizing Shot castable at that moment, global cooldown included): stuns on every Enrage cast
  at every difficulty, hunters picked whatever their global cooldown. Anesthetic Poison needs weapon
  poisons bots don't manage. DBC (Holy Wrath travels at 20 yd/s), `--guide` on `f6aff54e5` (41
  phase one Enrages ran open in 60 pulls: about 11 with only Holy Wrath called, the rest mostly
  called 0.2-0.5 s into the cast or with no stunner in reach): only instant stuns on the cast, and
  the duties rerun on the scan that sees it rather than waiting out their 250 ms.
- The user (plan decision 200), `--adds` on `ab30657c7` and `eb505e4c1` (25H: 5, then 13 of 29 open
  Enrages, in 8 pulls, had every living hunter 39-57 yd from a Shambling 14-38 yd out from C; the
  ranged nodes then nearest the pile can't reach one 36 yd out): the cover hunter. `--adds` on
  `eb505e4c1` (15 of 68 Tranquilized Enrages at 25H and 29 of 51 at 25N took two shots, a second
  hunter called while the first shot flew; two open ones were called to a hunter 4 yd off): the call
  skips a hunter too close to shoot and holds 1.5 s past a shot.
- Script (arms after 5 s; any unit within 3 yd, a pet, totem or human too, fires its 10 yd throw):
  every bot keeps off traps, not only the main tank. The user (plan decision 371): clearances key on
  the 3 yd trigger, not the throw, since at 11 yd four live traps left nowhere to stand. `--traps`
  on `852104884` (25H: 5,647 fresh dodges, healers up to 33 a pull, most right after a stand walk,
  1,890, or a set-behind step, 1,781, crossed the 10.5 yd the walks then kept only 3.5 yd off):
  walks stay out of the trigger ring and set-behind waits near a trap.
- The user (plan decision 410), AG, on `f43c5bc90`:
  - Three tight groups with the spirit tanks between them, in both winters at every size, the first
    beside the ring walk's end. Over 2,093 casts Pain and Suffering hit a median 5 members, all by
    its line, while 9-11 more stood inside 52° of it unhit, so the 60° between the two clusters
    before (386, 402) bought nothing; 24 yd between groups does. A tank taunts the spirits of the two
    groups beside it from its gap, the third's after a walk of up to 14 yd, inside their 3 s root.
  - The Shambling before the spirits: 142 died to Shamblings in 56 first winters (120 at 25N), every
    one of which had been on the free tank, by then on a spirit (106) or dead (29).
  - No pre-move at 41.5%, which keeps phase two's stack for the Val'kyrs.
- Script (a sphere spawns within 10 yd of him and follows a random player at 3 yd/s), WH (hunters
  suit spheres): a guard a group, since spheres come at all three; and any ranged takes one within
  18 yd of its target (6 s off), since on `f43c5bc90` and `0a1cfda74` 26-27% burst at 25H with all
  four guards alive, less than one bot on average shooting each. The user (plan decision 414; 47 of
  232 burst there on `d0bdaba21`): from 28 yd at 25H.
- Gap lanes' one-bot-tank rule, WH (ghouls are plague fodder, abysmal damage): a damage dealer holds
  ghouls only, a paladin one only with no DPS death knight and one tank player. Taunt needs
  Defensive Stance and Growl bear form, so no warrior or druid. None takes a Shambling, a Raging
  Spirit, the Soul Reaper swap or a siphoner: `creature_template` swings of 50/131.9/90.5/214.8 ×
  177 per 2 s (Shambling, +200% enraged), 66.4/152.4/95.2/219.2 (spirit) and 139/276.1/244.3/492.9
  per 1.5 s (him, +100% haste after Soul Reaper) kill a damage dealer, and Life Siphon heals the
  Val'kyr 10× whoever it hits.
- Instance script (the ring is down from the first Quake's shatter until the second winter's cast),
  AG (plan decision 232: wait on the broken ring's spurs at the 45 yd edge): bots wait at 46 yd,
  inside the crack triggers at 47-51. WT, WH: each Raging Spirit on the tank with less to hold,
  facing out.
- AG (plan decision 233): an Ice Sphere's target steps along the ring off the others once its
  sphere is within 10 yd (lane may tune), so Ice Pulse and Ice Burst take only it; the walk into
  phase two keeps out of a leftover spirit's Soul Shriek cone (25N on `50b75b0cb`: 69 of 123 phase
  two Soul Shrieks hit past the tank, 107 died); heroic: a tank holding a Frenzied Shambling uses
  its button, as on an Enrage.
- Reach would walk a winter bot into Remorseless Winter: it is held under `LkState` walks and stands,
  so winter ranged picks stay within 30 yd, every caster's base nuke range.
- WT, WH: back to 38 yd for the Quake, held for its 5 s.
- VG (the tanks take turns on Soul Reaper, each with an outside cooldown and its own), script (it
  hits his current target, so a swap moves the next one): the free tank taunts on every Soul Reaper,
  and one external goes on each victim. Replaces plan decision 48's wait. The sheet's Hand of
  Salvation and Divine Protection pairs are the tank's own button or threat, so they are skipped;
  its Aura Mastery and Divine Sacrifice go to Infest. Plan decision 174 (healers spent Pain
  Suppression and Guardian Spirit 25-150 s before the first Soul Reaper, 8 of 21 `reaper cover`
  fails on `5d8570dba`): from phase two both wait for its victim; Hand of Sacrifice stays free.
  Plan decision 190 (25N on `347e9b710`: none spent in phase two before the first Soul Reaper, but 9
  Guardian Spirits and 5 Pain Suppressions in the first winter, about 100 s before it, inside their
  3 min cooldown; `reaper cover` 10 of 15): the hold starts at the first winter. The user, `--tanks`
  on `72e8bfe59` (25H: the holder died first in about 20 of 30 pulls, 75 holder deaths against the
  free tank's 23; 106 externals went to non-tanks, 12 to the holder; its buttons came only under
  40%): the holder's buttons from 70%, an external on it under 60%. Plan decision 304 (25N on
  `add6f2e78`: the free tank took the first Soul Reaper at 35-69% with a leftover spirit on it and
  died in 4 pulls): its button goes with the reaper taunt under 70%, and the tank healers heal it
  first from 5 s before each due Soul Reaper. The user (plan decision 414; `9bf26f496`: his tank dead
  with two thirds of the raid up in 12 of 28 pulls at 25H and 12 of 30 at 25N, with a heal under way at
  43-45% of his hits; its delayed hit takes a median 44k and up to 84k at 25H): phase two predicts his
  hits too and spends a save only where one would kill. The button, the external and the holds above
  stay for phase three. Plan decision 319 (25N `reaper swap` on `d4ae82a96`:
  two takers on a Defile run, whose node outranked the taunt's, ran past the 3 s): the swap taunt
  ranks above the Defile run; it is instant, off the global cooldown and moves nobody.
- VG (a blood DK on him, a protection paladin on the adds, whose stuns and Holy Wrath suit the
  pile): a paladin holds him only when no other tank is free. Designs A and C put the paladin on the
  adds; B has none, so the main tank holds him.
- VG (six raid cooldowns in turn on Infest; Divine Sacrifice on the return from Frostmourne): one
  per Infest in phases one and two and per heroic return. The sheet's three paladins are one holy
  paladin here, plus A's and C's protection paladin, so Anti-Magic Zone, Divine Hymn (from phase
  two, plan decision 402) and Tranquility join the turn.
- His melee one-shots non-tanks: brake at 90%/80%. WH, VG: lust on the pull, the DPS check while
  Plague Siphon ramps; VG: again in phase three once every Raging Spirit is dead, for a bot no
  longer Sated. Shadow and frost resistance: most damage is shadow, the winters frost.
- WT diagram, WH, IC: phase two stacked tight south of him at C, the holder north. WT, WH, script
  (the puddle lands at cast end): the target runs during the cast; "12 yd off puddles" is past the
  edge, the side the half-plane through the stack centre. WT, VG (plan decision 86): the rest spread
  8 yd apart. Plan decision 146, script (Defile 38 s after the Quake, then every 32.5 s, moved round
  Val'kyr summons and his casts), `--guide` `defile spread` on `f094c7a60` (members 2.7-4.0 yd from
  their nearest at every landing with the spread started at the 2 s cast): the spread starts 3 s
  before each due cast, back to the stack after its landing.
  `--defile` on `852104884` (12 of 24 25N fails; spread spots were stack nodes × 4, so 23 bots on
  19 nodes shared spots, 345 of 646 arrived walkers still within 5 yd of another, 73 on a shared
  spot, and 446 of 1,180 spread targets jumped past 8 yd when the drag frame turned mid-spread):
  one spot each, dealt once per spread. Plan decision 173 (the first Defile lands while the first
  wave carries; chasers skipped the prespread): a bot whose bucket's carrier is in reach spreads
  too, its spot pulled into that reach.
- VG (plan decision 87): the set drags him toward the called carrier to cleave it, turned so his
  frontal (at the holder) and the leftover spirit's cone (beside him, out from the stack) point
  away from the stack; out to 32 yd, so the stack behind him stays on the 44 yd floor.
- VG (plan decision 88): warlocks and hunters at 36 yd, the floor's edge while the ring is down,
  back up with Demonic Circle: Teleport or Disengage; 10° apart, since one shared spot put 58 of 72
  at a landing within 5 yd of another (`852104884`).
- VG (plan decision 95): Divine Sacrifice once a Vile Spirit reaches the stack, Divine Guardian
  first since it covers the whole raid.
- VG's sheet (plan decision 96; a tank was the first death in 15 of 30 25H pulls on `f1cd37a61`):
  two healers on the tanks, one free, two on the raid, paladins and discipline priests on the tanks
  first; a pick in his strategy alone. Plan decision 97: the sheet's four warlock-to-target pairs
  cut to the tank and two healers; dead bots already self-resurrect with a stone. `--infest` on
  `f094c7a60` (four healers alive: 25.5% of members hit died per phase two Infest, 1.3% on
  `f1cd37a61`, single-target split heals having replaced Chain Heal, Circle and Prayer of Healing):
  raid healers leave group heals to the engine. The user, `--tanks` on `72e8bfe59` (the class node
  beacons the lowest tank: Beacon of Light spent 2,419 s on the free tank against the holder's 4,437
  at 25H, 5,898 against 4,831 at 25N): Beacon stays on the holder, and paladin tank healers heal the
  free tank and Infested members through it. `--tanks` on `add6f2e78` (25N: at the phase two change
  every healer walked from its phase one seat to the stack, that node ranking over the split heal; the
  tank healers healed the tanks 9-102k, median 33k, of a median 113k taken in its first 8 s, and 7
  of 29 pulls lost a tank within 11 s): phase two tank healers hold the walk to heal, stopping one
  already in flight (iccn21 and iccn13 walked before a tank was in reach and low). Not in the edge
  set: held within heal reach (38.5 yd) of the holder 37 yd out, they would wait near C for the
  second winter's run.
- Plan decision 114 (5 s at +150% on a 3 min cooldown; a median 26 a pull at 25N on `f1cd37a61`,
  mostly winter stands, where users took 0.05 first-winter ticks against walkers' 2.54, 18.4k, with
  deaths alike): Nitro Boosts only where the run decides a hit.
- The user (plan decision 416), 59 pulls at 25H and 60 at 25N on `d0bdaba21` and `9bf26f496`: every
  DPS on one Val'kyr, then the next, a healer's first. At 25H one holds 4.31M and lets go at 50%, so a
  wave takes 6.5M in the 22.6 s of a carry, 286k a second; the raid's 190k, split over three by VG's
  melee on the first and ranged on the second, freed 33 of 142 in the first wave and none in 34 of 59
  pulls. At 25N, 1.00M each, 145 of 163 went free. The bots walked for 34-40% of a carry and put two
  thirds of their aims on one, hence ranged standing till 27 yd; damage cooldowns went to him, so they
  wait for a wave. The free tank stays on its leftovers and siphoners. WH: one stun and one slow each. WT (keep Val'kyr
  out of Defile, which grows on each player it hits): melee walk round a puddle, never across.
  Script (Life Siphon hits its last taunter): the free tank taunts siphoners. AG (plan decision
  231): Inferno as a backup stun in waves 1-3, a warlock each; its stun 22703 shares the one
  diminishing-returns group of every stun the bots use (`SpellMgr.cpp:291`), so it only fills a
  gap no other stun covers. Inferno is no trainer spell but warlock class quest 7603's reward, and
  bots learn trainer spells only, quest ones only with `Playerbots.PreQuests` (0 here): on
  `fffd5c2d1` no warlock knew it, so none was cast in 28 pulls with Val'kyrs, free warlocks within
  range of unstunned carriers in waves 1-3. `PlayerbotFactory::InitClassSpells` teaches it from
  level 50.
- The user (plan decision 423), 28 pulls at 25H and 30 at 25N on `9bf26f496`: 4 and 6 Shockwaves into
  the raid on a move killed 18 and 10, one stopped (`d0bdaba21`: 12 at winters' ends in 3 pulls).
  Melee DPS stand 20-35 yd from the Shamblings in phase one, so the free tank is mostly the only
  melee in reach, and its stun was down from an Enrage; those keep the hunters and the other
  stunners. The first carry comes 86-93 s after his 70%: the 55 and 59 damage cooldowns of 2-3 min
  cast in the first winter, all but one Cold Blood or Feral Spirit, were down for it.
- The user (plan decision 424), 16 pulls at 25H on `24171ceaa`: the discipline priest spent 26% of its
  time on heals ahead and cast 19.7 Power Word: Shields a minute, 25.8 before it healed ahead, so it
  heals ahead only once every other healer does. Of the Shockwave hits of 30% of a tank's
  health or more 30% met a cast heal, so they are forecast now; about half of the forecast ones hit nobody.
- VG ("ignore these, push the boss"), script (at 40% he walks to C wherever he stands and the living
  Val'kyr despawn): from 41% in phase two DPS leave the Val'kyrs for him, the stuns and slows still
  holding the carriers. Plan decision 123, script (passive and attackable on his walk to C at about
  12 yd/s, `boss_the_lich_king.cpp:774-791`): from 43% once the wave is dead the set drags him 34
  yd north (holder at 37, stack at 29), so the walk back is damage (`walkback`, both winters). At
  70% the ring walk already ends 43 yd out (plan decision 386).
- The user (plan decision 409; on `f43c5bc90` dropped bots hung in the air at Z 846 and walked back
  in): a bot has no game client to make its fall, so the strategy makes it, and a drop past the edge
  costs a member as in a real raid.
- WT, WH: phase three side swapped at each Vile Spirits cast; the soaker's immunity first, Ice Block
  last since it roots the mage, then the free tank whether or not it has a button. VG (phase three
  map: him at the edge): the side 32 yd out, so a puddle slide (anchor within 40 yd of C) keeps every
  spot within 44 yd of C, inside the broken floor's 46.
- WH: inside normal Frostmourne, DPS on the warden with a kick, healers on Terenas with a dispel. WH,
  IC: heroic Frostmourne moves as one group behind a leader, so reach is held there.
- Harvest Soul's hold keys on its stun: Harvest Souls 73654 has no duration.
- The user, plan decisions 347, 349 and 350 (25H on `6bfeb8f2b`: melee reached him 4-10 s after the
  pull, stood in front of him fleeing a held Shambling's cone, and the shadow priest died to a
  waiting free tank's Shambling and stood off its square after three trap dodges): melee open behind
  his stop out of his reach (347); no channelled area spell in phase one, the ghouls left to the
  plague (349); the free tank faces every held Shambling where no member stands, also on a reach
  walk, and a ranged bot walks back to its place round traps (350).

## Cheats

Removed: `lk.ragingspiritkill` (tanks taunt the spirits and DPS burn them), `lk.wickedspiritkill`
(ranged kill woken Wicked Spirits), `lk.hoj` (the stun rotation over the raid's kits),
`lk.frostmourneescape` (the Harvest Soul duty), the Val'kyr drop dive (buckets, stuns and slows), the
1 yd platform snap, which cancelled Shadow Trap and Ice Burst knockbacks mid-flight, and the heroic
Frostmourne snaps; earlier `lk.nitro`, `lk.painsuppression` and `lk.aegis`. `lk.floorsnap` put a bot
sunk through the platform's or Frostmourne's floor back on it (plan decision 405): the Floor gap and
Broken ring duties keep bots from sinking, and a bot that sinks is left where its walks take it. No
icon writes.

Record-only, `EnableICCBuffs`, heroic: `lk.heroicbuff` (every member), `lk.empoweredblood` (60-40%),
`lk.valkyrstun` (Hammer of Justice once per carrying Val'kyr).

## Known gaps

- Pulls through `6fb528b18` reached phase two only with the raid already dying in the first winter:
  every later threshold is a model. Frostmourne's floor is unprobed, and no trace shows a bot walking
  there: up to `d7cf9fb65` five 25N pulls had one member inside for 2-40 s, none given a walk, none
  sinking.
- A Shambling whose emerge taunt misses emerges onto its top threat, often a healer: 6 of 60 at 25N
  on `3a80eba9f`. The reach cap leaves one spawning more than 39 yd from a free tank holding
  another untaunted (3 of 12 such at 25H on `f12edcb70`), and nobody taunts one emerging after the
  free tank died (8 of 71 at 25H on `5d8570dba`).
- Stuns run short at 25H with two Shamblings up: 74 of 170 Enrage casts drew no stun call on
  `f12edcb70`, and a loose one's Enrage on a non-tank mostly goes open. On `5d8570dba` most open
  ones came after both hunters died, the rest with the hunter past Tranquilizing Shot's range or
  inside its melee range; on `ab30657c7` 26 of 31 came after more than 5 deaths; on `eb505e4c1` 13
  of 29 had every living hunter out of reach, before the cover hunter, on `72e8bfe59` 2 of 28, while
  18 had every hunter dead and 8 a living one within 35 yd (not root-caused).
- The plague kills the adds slowly: a Shambling has 7.8M health at 25H, two plagues grown on the
  pile give him about 16 Plague Siphon stacks early, and one the plague leaves under 20% Frenzies
  on heroic until melee kill it. A mid-cast victim change turns Shockwave on the new victim; a pet
  leaves a Shambling only for its owner's brake, never its own threat; class stuns still land on
  one walking to its tank. A keeper whose global cooldown outlasts the 1.25 s Shockwave cast, with no
  second stunner in reach, can't stop it.
- Only melee DPS with no stand step out of a Shockwave cone: one loose on a non-tank still hits
  whoever stands beyond its victim (25H on `eb505e4c1`: 99 hits past the victim, 94 after the first
  tank death, which loosens them; on `241489236` about 133), and a free tank whose trap leaves no
  clear spot facing its Shambling along `away` takes the nearest clear one. A Shambling stunned on
  its walk in still fires from where it stands until the fetching free tank arrives, and none is
  fetched while the free tank holds another within 8 yd. One beside him that the holder
  out-threatens goes back to the holder as the free tank's taunt aura ends and fires through the
  melee whatever the fetch side (25N on `251390026`: 6 died at 0:36 in one pull). On `72e8bfe59` 13
  of 47 melee hits beside a trap had a clear back-half spot yet no boundary step, cause unknown.
- The Defile pre-spread runs on a timer model: a cast his other casts hold back more than 2.5 s
  past due finds the raid back at the stack (`--defile` `prespread` per cast).
- Raging Spirits: area damage isn't held near one, a pet leaves one only for its owner's brake, and
  the spirit brake caps DPS at its tank's threat rate (a killed spirit lived a median 37 s on
  `4f95646ef` unbraked and on `a0320f695` braked, before the settle). Soul Shriek, a 15 yd cone at
  its victim, still reaches others where a spirit tank walks through its spirit, which turns the
  cone on the raid: at the Quake hold, spirit tanks walking in to 38 yd beside the raid (25N on
  `26d4d4ec6`: 17 casts hit 146; a Shambling's Shockwave did the same there and on the way out, hence
  the kept stun), and on phase two's walk in from there, where the leftover spirit
  follows the free tank in to the leftover spot and its cone at the tank sweeps the raid walking in
  beside it (25N on `347e9b710`: 36 casts hit 210, 78 died; the stack walk's cone detour leaves a
  bot a cone has already swept over where it stands); a spirit on the holder at (0, 3) hit 100 in
  12 casts, 67 died.
- Phase two while a spirit lives: a Soul Reaper taunt or the holder's death makes the free tank the
  holder, which then keeps its spirits, and him, at the leftover spot until the new free tank
  taunts them off (plan decision 159; on `347e9b710` 25N 49 spirits sat on a new holder over 80
  flips, off after a median 1.0 s, 90th percentile 12.0 s, 6 never), so melee lose reach meanwhile
  (`--tanks`).
- An Ice Sphere's target in the middle group or on a spur has no step to take, so a sphere not
  killed in time bursts on a whole group (`--winters`): at 25H on `d0bdaba21` 47 of 232 did, two
  of them killing 24 of the 62, first picked a median 5.0 s before the burst, three bots on it 3 s
  before.
- 10-man has no hunter or rogue in any design, so no winter redirect there.
- One tank player: Shamblings run loose on whomever they pick, every Raging Spirit lands on the lone
  bot tank, and nobody swaps on Soul Reaper (see Decisions).
- Gnaw through the ghoul and Intimidation's pet stun are untested (`--adds`).
- The farthest stack nodes can sit just past the 2.5 yd unpark from his melee reach, so a melee bot
  there may bounce (`--stands` moves). A chaser walks round only the first puddle in its line, and a
  ranged one with a puddle in between shoots only from in range.
- A bot whose trap dodge found no clear spot holds inside the throw rather than reaching.
- A place slid only 7 yd off a trap leaves neighbours inside its 10 yd throw, so a pet or totem
  stepping within 3 yd of it still throws them.
- At 25H nearly every step is a trap's, and half the healers stood within 7 yd of it on `f77e72c6e`,
  so they still walk with the holder. The free tank still turns its back on its Shamblings on its own
  steps.
- Every roster pool has two DPS death knights, so the free tank's ghoul pickup and a paladin holder
  run in tests only once both are dead.
- Trap reach and the walk round a puddle have no cap like the stands' 15 s: one that never lands holds
  its bot until the pick moves 2 yd, the trap goes or the Val'kyr drops (`lk.trap` `reach`, `lk.valkyr`
  `round`).
- Humans hold no duty.
- From 41% a carrier the stuns and slows don't hold can still reach the edge before he reaches 40%,
  where on normal it drops its player (`--guide` `valkyr drops`).
- The second winter: the ring stays down until its cast, so bots wait on the spurs at 46 yd, 1 yd
  past its 45; at the old 42 yd hold its first ticks killed them on the way out (`f1cd37a61`, 25N:
  108 Remorseless Winter deaths, mostly there). They step onto the ring only once it is back, 1.5 s
  after the cast lands.
- A walk under way through the floor gap is laid anew if the bot's speed changes or a stun on it
  ends, which sinks it: once in 14 second winters on `d0bdaba21` (25N), a rogue's Sprint running
  out; it sank 4 yd and its next walk brought it back up.
- r14: the `IccInstanceState` Lich King members (`ICCScripts.h`) go unwritten, and
  `ICC_BUCKET_MARKERS`, `IccRtiNameForBucket` and `IccEnsureIconOn` (`ICCSharedHelpers`) have no
  caller; removing them is a shared-code change. Hoist one walk base and the Cleansing Totem swap
  Rotface has too.

## Targets for the next pulls

25N first: `--guide` every line PASS; `--phases` steps one, winter1, two, winter2, three, outro;
`--ahead` a heal under way at 75% of his phase one hits and 60% of phase two's, no tank dead, saves
singly; `--tanks` one holder per
phase, a ghoul holder (`3`) while a DPS death knight lives, a reaper swap
on every Soul Reaper, each taker with a button at its taunt and none dying, `lk.brake` on the free
tank; `--round` a step per trap at a place, the end by 70% and no holder death; `--life` the first
two Shamblings dead before the first winter; `--plague` every carrier `delivered` (`far` past a run
before the first tick), no tick taken, few `emergency` cures; `--ghouls` each wave on its holder
within seconds of its spawn; `--adds` every Enrage stunned in its cast or Tranquilized;
`--shamblings` each Shambling's first victim the free tank; `--leftovers` any alive into the first
winter only on a tank, none into phase two; `--shockwave` no one hit but its victim, the free tank's
cones 120° or more off the camps, and in `--aims` every one into the raid on a move stopped;
`--redirects` windows on the holder and, in the winters, on spirit
tanks; `--infest` each Infest cleared before its ticks ramp, most members shielded at each phase one
and two hit; `--stands` ranged and healers on `middle` stands; `--aims` few walks off the way, no
freeze, no Infest death by 70%, no pet in the storm; `--winters` a sphere guard a group, a median 7
members or fewer hit by a strip, no Shambling or Ice Burst death and the Quake hold;
`--spirits` each spirit on a tank till it dies; `--shriek` nobody hit past the victim; `--valkyrs`
chained stuns, `inferno` in waves 1-3, no drop, `round` only beside a puddle, and in `--aims` one
freed in the first wave (every one at 25N) and no 2-3 min damage cooldown cast in the first winter;
`--defile` runs with no puddle hits, `prespread` before each cast; `--vile` one soaker, no burst on the stack;
`--frostmourne` the warden killed. 25H: the same plus `--traps` with no hit and `reach` over `hold`,
Frenzy stuns and tank buttons, siphon taunts, bomb dodges with no death inside and no `winter2`
after the return.

## Test runs

Scenario `icc-lich-king` ([raid test runs](../../systems/raid-test-runs.md)): every earlier boss set
done, the raid dropped at the core's Frozen Throne landing point (529.3, -2124.49, 840.86); DC picks
Tirion's gossip, the intro (about 60 s) replays every pull and ends with him attacking, and Tirion
respawns 20 s after a wipe. The ICC zone buff is off at 25N; 25H runs with the 30% one (plan decision
205). Two tanks at 25 and 10, five healers at 25, two at 10.

**Done** by the rule: 8 of 10 clean kills (at most 5 deaths) per roster design on one build at 25N
(`iccn`) and 25H (`icch`), then one pull per pool at 10N and 10H.

**Baseline** on `71cd04ca2`, one pull per design and difficulty: six wipes, 31-33 deaths each; 25N
reached the first winter, phase two once (A), 25H never left phase one. Shamblings killed 98: their
melee 54 (41 on non-tank members) and Shockwave 44; then Raging Spirit melee and Soul Shriek in the
first winter (34, 25N), Infest (23, 25H) and his melee (21).

**Then** on `bb27ea40b` (the animated guide, plan decisions 226-233), 30 pulls each, all wipes:
25N reached phase two in 21, best 45%, median 69%, median wipe 3:27, dying most to Shockwave (304)
and Raging Spirit melee (217); 25H the first winter in 13, best 69%, median 72%, median wipe 3:14,
to Shambling melee (282) and Shockwave (274).

**Then** on `fffd5c2d1` (class disease cures held all fight, the pile on the free tank's adds,
plague nitro against the next tick, no fetch off a held Shambling), 30 pulls each, all wipes: 25N
reached phase two in 30, phase three once, best 39%, median 68%, dying most to his melee (296) and
Soul Shriek (170); 25H the first winter in 19, phase two in 3, best 69%, median 70%, to Shockwave
(237) and Shambling melee (212). `--guide` missed winter adds in 30 and 17, 233c shriek in 29 at
25N, 229 squares in 24 at 25H.

**Then** on `7f46b4b07` (the Shambling focus from 75% and hold from 71%, the ranged focus walk,
warlocks with Inferno): 25N reached phase two in 27, phase three in 2, best 39%, median 68%; 25H
the first winter in 6, phase two in 4, median 72%. `--guide` missed winter adds in 5 and 3, the
first two plagues onto a member in 12 and 30 of 60.

**Then** on `251390026` (the hold from 72% and before a due Shambling, the holder unbraked under it,
stranded pile carriers isolating): 25N reached phase two in 28, phase three in 1, best 39%, median
69%, dying most to Raging Spirit melee (198) and his melee (189); 25H the first winter in 3, phase
two in 2, best 69%, median 72%, to Shambling melee (345) and Shockwave (290). `--guide` missed add
tank in 16 and 30, 226 plague in 11 and 28, winter adds in 18 of 29 at 25N.

**Then** on `ba5375e96` (the hold's lead from the raid's push time to 70%, focus from the pull, far
pile carriers isolating, the fetch by him from AT's side), 30 pulls each, all wipes: 25N reached
phase two in 28, phase three in 1, best 39%, median 67-69%, dying to his melee (229), Soul Shriek
(178) and Shockwave (85); 25H never left phase one, best 71%, median 82-84%, to Shambling melee
(352) and Shockwave (278). `--guide` missed add tank in 15 and 30, 226 plague in 16 and 22, 233c
shriek in 26 at 25N.

**Then** on `241489236` (focus from 75% on heroic, the free tank's stand walk re-aiming mid-walk, the
pile spot clear of members, jump reach counting an add's combat reach), 30 pulls each, all wipes:
25N reached phase two in 30, the second winter in 5, phase three in 3, best 38%, median 55-68%,
dying to his melee (345), Raging Spirit melee (191), Soul Shriek (138) and Infest (101), Shockwave
at most 8; 25H left phase one once, best 70%, median 72-73%, dying to Shambling melee (370),
Shockwave (294), his melee (142) and ghoul melee (83). `--guide` misses of 30 (25N and 25H): add
tank 1 and 30, 226 plague 7 and 21 (8 and 14 read by the jump aura), enrage 0 and 23; at 25N 233c
shriek 29, valkyr drag 18, 233b burst 14, valkyr drops 13, valkyr split 11; at 25H 229 squares 24
(17 leaving out the cover hunter), 233a frenzy 18, ghouls 10. Of 60: healer split 17, holder adds
11.

**Then** on `add6f2e78` (the free tank's Shockwave aim, no melee trap hold inside a cone, the plague
jump read off its aura), 30 pulls each, all wipes: 25N reached phase two in 29, the second winter in
8, phase three in 7, best 39%, median 65-67%, dying to his melee (284), Raging Spirit melee (202),
Soul Shriek (132) and Infest (109), Shockwave 8; 25H reached the first winter once, best 70%, median
72-73%, dying to Shambling melee (399), Shockwave (218), his melee (146) and Infest (84). The free
tank's Shockwave hits past its victim fell from 71 to 34 at 25H. `--guide` misses of 30 (25N and
25H): add tank 2 and 30, 226 plague 6 and 18, enrage 1 and 23; at 25N 233c shriek 26, 233b burst 18,
valkyr drag 17, reaper cover 13, valkyr split 10; at 25H 229 squares 20, 233a frenzy 17. Of 60:
healer split 21.

**Then** on `3f864d085` (phase two tank healers holding the stack walk to heal, the free tank's
reach walk while holding a Shambling to 28 yd), 30 pulls each, all wipes: 25N reaches phase two in
30, the second winter in 6, phase three in 4, best 39%, median 55-67%, dying to his melee (254),
Raging Spirit melee (182), Soul Shriek (177, 114 in the first winter) and Infest (106); 25H reaches
the first winter once, best 70%, median 72%, dying to Shambling melee (417), Shockwave (251), his
melee (124) and ghoul melee (69). Tank healers put a median 88k on the tanks in phase two's first 8
s (33k before). At 25H emerges missed with the free tank alive fell from 22 to 14 and Shockwave hits
past a victim other than the free tank, with it alive, from 37 to 16, but its own rose from 34 to
57, 24 of them from cones turned past 90° off the line out from C (5 before): Shamblings beside the
one it faced. `--guide` misses of 30 (25N and 25H): add tank 3 and 30, 226 plague 8 and 15, enrage 0
and 24; at 25N 233c shriek 28, valkyr drag 23, 233b burst 22, reaper cover 12, valkyr split 10; at
25H 229 squares 21, 233a frenzy 15. Of 60: healer split 25.

**Then** on `d4ae82a96` (the free tank facing its Shamblings from the face spot, the reaper taker's
button under 70%), 30 pulls each, all wipes: 25N reaches phase two in 30, the second winter in 12,
phase three in 6, best 39%, median wipe 11:35, dying to his melee (228), Raging Spirit melee (181),
Soul Shriek (169) and Infest (124); 25H best 69-72%, median wipe 4:05, two pulls reaching a winter,
dying to Shambling melee (402), Shockwave (231), his melee (121) and ghoul melee (106). The free
tank's own Shockwave hits past its victim 51 (57 before), 21 from cones turned past 90°; reaper
takers dying within 15 s 12 (11), only 1 of 7 under 70% with a button, the rest dying at 73-100%
with none. `--guide` misses of 30 (25N and 25H): reaper swap 10 and 0, 226 plague 5 and 16, add tank
0 and 28, enrage 0 and 22; at 25N 233c shriek 30, valkyr drag 18, valkyr drops 17; at 25H 229
squares 18, 233a frenzy 17.

**Then** on `69c58383e` (plan decisions 307-315: every phase one plague to the pile, the squares
nearer AT, one tank healer per tank, externals on the loaded free tank, redirects onto it, its
reaper button at any health), 30 pulls each, all wipes: 25N reaches phase two in 29, phase three
in 9, best 38%, median wipe 9:38, dying to his melee (197), Raging Spirit melee (162), Soul Shriek
(158) and Infest (141); 25H the first winter in 11, phase two in 5, best 69%, median 70-72%, median
wipe 3:58, dying to his melee (195), Shambling melee (183, 6.1 a pull against 13.4) and Shockwave
(168). His first swing killed the healers' paladin at 0:00 in 26 25N and 17 25H pulls, and the
free tank's own Shockwave hits past its victim rose to 86 (51), 57 on the healers' square; both
answered, by the engage seat and plan decision 386. Reaper takers dying within 15 s 9 (12).
`--guide` misses of 30 (25N and 25H): 308 plague 13 and 28, add tank 12 and 25, 233b burst 19 and 7,
healer split 14 and 3; at 25N 233c shriek 24, reaper swap 5; at 25H 229 squares 23, 233a frenzy 22,
enrage 18.

**Then** on `56e84e0b1` (the engage seat, the reaper taker held within 25 yd, square 1 at (181.5,
34.9)), 30 pulls each, all wipes: no death before 0:23 (43 pulls of 60 had one at 0:00 before); 25N
reaches phase two in 30, the second winter in 9, phase three in 6, best 38%, median wipe 9:08,
dying to his melee (211), Raging Spirit melee (190), Soul Shriek (160) and Infest (146), Shockwave
18; 25H the first winter in 12, phase two in 5, best 69%, median 70-74%, median wipe 4:19, dying to
Shambling melee (235, 7.8 a pull), Shockwave (164) and his melee (140). The 25H free tank's own
Shockwave hits past its victim 75 (86), 26 on square 1 (57): its face spot latched at 2 yd let
cones turn 30-41°, answered by plan decision 321's shard facing. `--guide` misses of 30 (25N and
25H): 308 plague 13 and 28, add tank 7 and 23, 233b burst 16 and 8, nitro 13 and 7; at 25N 233c
shriek 28, valkyr split 14, valkyr drag 14, healer split 14, reaper cover 13, reaper swap 3 (2
with the moot one before the second winter left out); at 25H 233a frenzy 26, 229 squares 19,
enrage 15.

**Then** on `00b1d1cb9` (plan decision 321's shard facing, 319's swap taunt above a Defile run), 30
pulls each, all wipes: 25N reaches phase two in 30, the second winter in 14, phase three in 6,
best 38%, median 44-48%, median wipe 10:26, dying to his melee (200), Raging Spirit melee (171),
Soul Shriek (165) and Infest (147); 25H the first winter in 12, phase two in 2, best 69%, median
71-73%, median wipe 4:08, dying to Shambling melee (265, 8.8 a pull), Shockwave (175) and his
melee (112). The free tank's own Shockwave hits past its victim fell to 23 at 25H (75) and 2 at
25N (17), 22 of its 247 25H casts turned past 45° off the shard line (51); the 25H Shockwave
deaths came mostly from loose Shamblings. `--guide` misses of 30 (25N and 25H): 308 plague 16 and
28, add tank 3 and 22, healer split 16 and 5, 233b burst 13 and 7, nitro 10 and 5; at 25N 233c
shriek 29, valkyr drag 24, valkyr split 15, valkyr drops 14, 232 spurs 12, reaper swap 5 (paladin
free tanks on a phase two spirit electing the taunt without casting, one silenced); at 25H 233a
frenzy 23, 229 squares 20, enrage 18, winter adds 8 of 12.

**Then** on `6bfeb8f2b` (plan decision 323: DPS on him, the plague kills the Shamblings; 324's
leftover spirit beside him), 30 pulls each, all wipes: 25N wipes in the first winter at 66-69% in
20, the rest reach about 39%, median low 49% (A) and 68% (B, C), median wipe 4:26, dying to Raging
Spirit melee (193), Soul Shriek (165) and his melee (146); 25H a median low 69-70%, median wipe
3:55, dying to Remorseless Winter (167 in 24 pulls), Shambling melee (146, 4.9 a pull) and
Shockwave (118). The upstream merge `9aed8c1b4` read the same at 90-120 raids at once. Melee DPS
reached him a median 5.2 s after he took a victim; phase one held 73-95 channelled area casts a
pull; 5.5 s after the first winter's cast a median 80% (25N) and 48% (25H) of the living raid stood
past 45 yd; at 25H 39% of melee samples near him stood in front of him or in a cone, a member stood
in a held Shambling's cone in 14% of its samples, and 44% of trap dodges were back in a square 8 s
later.

**Then** on `0da797d16` (plan decisions 347-351: melee open out of his reach, no phase one
channels, held cones faced off members, the drag from 75%), 30 pulls each, all wipes: 25N wipes at
68-69% in the first winter in 18, reaches 39% in 5, median low 69% (A), 56% (B), 68% (C), median
wipe 4:06, dying to his melee (199), Raging Spirit melee (180) and Soul Shriek (159); 25H a median
low 69-72%, best 67%, median wipe 3:41, dying to Shambling melee (195, 6.5 a pull), Shockwave
(156) and Raging Spirit melee (138), Remorseless Winter down to 23 (167). Melee reach and the
channel hold passed every pull; `348 front` missed 21 25H pulls, `350a facing` 22 and 25, `351
winter` 12 and 19. The free tank held a median 41% (25N) and 33% (25H) of phase one ghoul samples,
each ghoul reaching it a median 16 and 18 s after its spawn; of 92 and 153 phase one plagues 11%
and 42% ended on nobody.

**Then** on `910f38ce5` (plan decisions 371-373: the guide's trap squares, he moved between two, the
free tank picking up each ghoul wave), 30 pulls each, all wipes: 25N reaches phase two in 30, 18 of
them ending at 67-69%, the second winter in 9 and phase three in 4, best 38%, median low 69% (A),
68% (B), 67% (C), median wipe 4:00, dying to his melee (211), Raging Spirit melee (206), Shockwave
(141) and Soul Shriek (134); 25H the first winter in 28, phase two in 14, best 62%, median low
69-70%, median wipe 3:45, dying to Raging Spirit melee (216), Shockwave (210), Shambling melee (164,
5.5 a pull) and Soul Shriek (105). Each bot stood in its square and he in his in nearly every pull
(`371 his` missed 5 of 30 at 25H), Shadow Traps hit 81 from 7 crossed, the free tank held 57% and
56% of the ghouls (41% and 33%), 12 s after their spawn (16-18), and 1 and 7 pulls lost over 25% of
their plagues to nobody; its held Shamblings had a member in their cone in 26% of samples at 25H, up
from 9%.

**Then** on `f77e72c6e` (plan decision 386: the ring walk), 30 pulls each, all wipes: 25N reaches
phase two in 26, the second winter in 10, phase three in 6, best 38%, median low 69% (A), 68% (B,
C), median wipe 4:42, dying to Raging Spirit melee (193), Shockwave (163), Shambling melee (116) and
his melee (107); 25H the first winter in 20, phase two in 16, best 63%, median low 71% (A), 70% (B),
69% (C), median wipe 4:24, dying to Shambling melee (210, 7.0 a pull), his melee (160), Shockwave
(159) and Raging Spirit melee (131). Every pull that reached the winter had walked the whole ring,
the plague sat on the first two Shamblings for 68% and 49% of their lives (31% and 41%; 25N 68% and
41%), 26 and 20 of 30 dead by the winter (19 and 23; 25N 7 and 3), a member stood in a held one's
cone in 9% of samples (26%), and one trap was crossed (7). But phase one killed 413 at 25H and 59 at
25N, the main tank on its steps and the hunters under the Shamblings they shot (plan decision 390),
and the winter came at 3:08 and 2:20 (2:35, 2:01). The free tank swapped between `addtank` and
`addtank face` within 3 s 258 and 257 times, its face spot walking its Shamblings out of the 8 yd
that kept it there: answered by the place's 14 yd past.

**Then** on `59a710cf1` (plan decision 390: the holder faces him on each step, its healers walk after
it, no Distracting Shot), 30 pulls each, all wipes: 25N reaches phase two in 25, the second winter
in 10, phase three in 8, best 39%, median low 69% (A, C), 40% (B), median wipe 4:28, dying to Raging
Spirit melee (220), Shockwave (151), his melee (100) and Shambling melee (99); 25H the first winter
in 25, phase two in 19, best 58%, median low 69%, median wipe 4:35, dying to his melee (162),
Shambling melee (147, 4.9 a pull), Raging Spirit melee (147) and Shockwave (135). Phase one killed
269 at 25H (413) and 8 at 25N (59), a main tank within 4 s of a step 7 and 1 times (24, 0), its back
to him for 4% and 3% of its walk (83%, 85%). But the end was late: `386 end` missed 11 and 8, `386
places` 9 at 25H, answered by steps from 85%, 5.5 s apart. The first two Shamblings died before the
winter in 27 and 22 of 30 at 25H, 8 and 1 at 25N.

**Then** on `d7cf9fb65` (plan decisions 402 and 403), 30 pulls each, all wipes: 25N reaches phase
two in 29, the second winter in 11, phase three in 6, best 39%, median low 69% (A, C), 40% (B),
median wipe 6:10, dying to Raging Spirit melee (168), his melee (162), Shockwave (154) and Soul
Shriek (145); 25H the first winter in 24, phase two in 19, best 58%, median low 69-70%, median wipe
5:48, dying to his melee (167), Shambling melee (145), Infest (132) and Shockwave (130). Walks off a
trap the wrong way fell from 716 of 2,303 to 1 of 2,391 (ranged), pulls with a bot frozen by a shard
from 3 to 0, Infest deaths in the last 6 s before 70% from 26 to 1, ranged without a target in the
first winter from 59% and 61% to 23% and 17%, pets in its storm from 55% and 45% to 12% and 22%.
Kills came no nearer: 25H's phase two Infests kill 2.1 each, as before, and more of them land (85,
62). Phase one without Divine Hymn lost 13 to two sixth Infests at 25N. `386 places` missed 12 at
25H, each time the held Shamblings', not a stop's.

**Without the floor cheat** (plan decision 405) on `f43c5bc90`, 30 pulls each, all wipes: no death
under the floor (67 in 60 pulls), dips in 1 pull. 25N gets to 40% in 14 (11), best 38%; 25H to 60% in
5 (1), best 48%, median wipe low 67-69%. 25N dies most to Raging Spirit melee (255), his melee (198)
and Soul Shriek (193), 25H to his melee (272) and Infest (205). `405 valkyr` missed in about half the
pulls with Val'kyrs at both. Val'kyrs let go 122 (25N) and 140 (25H) living members past the edge, in 43
pulls, and 20 and 46 of them died within 16 s; he sank under the floor after one in 4 and 9 pulls
(`409 his dips`). From plan decision 409 on each such drop is a death.

**Then** on `0a1cfda74` (plan decision 409), 30 pulls each, all wipes: 25N reaches phase two in 30,
the second winter and phase three in 8, best 38%, median low 66% (A), 56% (B), 57% (C), median wipe
7:58, dying to his melee (231), Val'kyr drops (180), Raging Spirit melee (150) and Shockwave (106);
25H the first winter in 26, phase two in 23, best 61%, median low 69%, median wipe 4:58, dying to
his melee (181), Raging Spirit melee (132), Shockwave (102) and Infest (98). Dropped members died a
median 4-8 s later, but 12 let go 49-54 yd out landed on the rim wall, 9 of them at 25N walking back
up (`409 drops` missed in 1 and 10 pulls, `409 his dips` in 1 and 2): since answered by
`SlideOffRim`. The two winter clusters this build still had: 57 and 58 first winter deaths to
Shamblings, 96 and 64 to Raging Spirits, 79 and 8 to Ice Burst (25H and 25N), 65 of 205 and 26 of
240 spheres burst.

**Then** on `d0bdaba21` (plan decisions 410 and 412), 30 pulls each, all wipes: 25N reaches phase two
in 30, the second winter in 14, phase three in 13, best 29%, median low 59% (A), 40% (B), 44% (C),
median wipe 9:38, dying to his melee (234), Val'kyr drops (208), Raging Spirit melee (157) and Soul
Shriek (70); 25H the first winter and phase two in 29, best 52%, median low 65% (A), 69% (B), 67%
(C), median wipe 6:37, dying to his melee (263), Val'kyr drops (163), Infest (152) and Raging Spirit
melee (75). First winter deaths: to Shamblings 5 and 23, to Raging Spirits 54 and 38, to Ice Burst
46 and none (25H and 25N), 47 of 232 and 15 of 240 spheres burst, a median 6 and 5 members under his
strip. Leftover Shamblings killed 41 in phase two in 4 25N pulls, all with the free tank on a
spirit. Three 25H members died in her arms past the edge, stood up by Soulstone or Reincarnation and
walked back in: the fall takes them now. Phase one, before plan decision 413 (25H and 25N): the main
tank dead in 6 and 2 pulls, the free tank in 5 and 1, a cast heal under way at 43% and 48% of his
hits, 110 of 403 and 74 of 307 saves on top of another, paladins at 56% and 52% mana at its end.

**Now** on `9bf26f496` (plan decision 413), 28 pulls at 25H and 30 at 25N, all wipes: 25H reaches phase
two in 28, the second winter in none, best 55%, median low 64% (A), 65% (B, C), median wipe 8:26, dying to
his melee (237), Val'kyr drops (187), Infest (165) and Ice Burst (58); 25N phase two in 30, the second
winter in 12, phase three in 8, best 32%, median low 44% (A), 54% (B), 39% (C), median wipe 10:15, dying
to his melee (282), Val'kyr drops (250), Infest (95) and Raging Spirit melee (94). Phase one (25H; 25N):
his tank dead in no pull, the free tank in 0; 1, a cast heal under way at 74%; 65% of his hits, no save on
top of another, paladins at 46%; 50% mana at its end, 8; 11 others dead. Before plan decisions 414 and 416,
phase two: his tank dead with two thirds of the raid up in 12; 12 pulls, the free one in 5; 0, a heal under
way at 43%; 45% of his hits; two leftover Shamblings killed 24 at 25H, each once the free tank had died in
phase two's first 5 s. The first wave let 17 of 67; 74 of 81 go in time, 8.8; 5.4 a pull went over the edge.

**Open:** how long phase one's Shamblings outlive the plague (`--life`), a 25N third one, out just
before the winter, untouched by it in 19 of 20; the 25H free tank dying under two to four Shamblings
and emerges past its reach going to healers, loose ones' Shockwave on the 25H raid, the free tank's
reach walk turning its held Shamblings' cones inward (15 25H hits on `56e84e0b1`), 25H plague
carriers with no walk clear of the traps (`stranded`, 54 of 67 misses on `69c58383e`), 25N carriers
at the pile with melee DPS on the adds' sides until an emergency cure jumps it onto them, a resisted
Hand of Reckoning on a reaper swap, a taker beside the 43° shard not taunting (one 25N pull on
`56e84e0b1`, line of sight unchecked), a paladin free tank on a phase two spirit electing the reaper
taunt with no cast in 3 s (three 25N pulls on `00b1d1cb9`, one silenced by Soul Shriek, the others'
cause unchecked), Enrage once the hunters die and Frenzy with the tank buttons spent at 25H (12 of
14 sampled 25H Frenzies on `56e84e0b1` drew no button); at 25N a tank dying in phase two's first
seconds (6 of 30), the new holder dying in his +100% haste 5-10 s after a Soul Reaper swap (9 of 172
takeovers on `69c58383e`), Soul Shriek in the first winter (114 deaths, 78 melee) and in phase two
(melee just behind a spirit, cones during the Val'kyr drag, a spirit on the holder by C aimed at the
raid), Raging Spirit melee at both, the Val'kyr drag and drops.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `lk.phase` | per bot | `one`, `winter1`, `two`, `winter2`, `three`, `frostmourne`, `outro` |
| `lk.tank` | traced map, tank | `1` holder, `2` free, `3` the damage dealer holding the ghouls, `0` off |
| `lk.step`, `lk.stepfor` | traced value | phase one's ring step, `0`-`9`; the Shadow Trap the newest one was for, `0` a catch-up on his health |
| `lk.outer`, `lk.middle`, `lk.inner` | traced value | the three lines' places in force, slid ones included |
| `lk.healer` | traced map, healer bot | `1` on the tanks, `2` free, `3` on the raid |
| `lk.brake`, `lk.addbrake`, `lk.spiritbrake`, `lk.spiritwait` | traced set | `1` braked on him by threat; on a Shambling; on a Raging Spirit; on one not yet settled; `0` free |
| `lk.infest` | traced value | the shield window before `1` a phase one or two Infest, `2` a heroic Harvest Souls; `0` |
| `lk.infeststop` | traced value | `1` while DPS are off him at 71% for an Infest, `0` |
| `lk.help` | traced value | the Shambling ranged DPS help kill, `0` |
| `lk.stun` | traced map, bot | the Shambling its stun goes on: an Enrage cast, a Shockwave cast into the raid, an unanswered Enrage, heroic Frenzy |
| `lk.stunkeep` | traced value | the melee bot keeping its stun for a Shockwave, `0` |
| `lk.cover` | traced map, bot | the raid cooldown it casts on the next hit, `1`-`5` as in Duties |
| `lk.external` | traced map, bot | the tank its external goes on: a save, Soul Reaper's victim or a low holder |
| `lk.focus` | traced value, phase two | the Val'kyr every DPS bot is on, `0`; before plan decision 323 a Shambling |
| `lk.healsahead` | traced set, healer bot | `1` it heals ahead of the hits |
| `lk.ahead` | per healer in `lk.healsahead`, phases one and two | `cast <tank> by <attacker> size <hit> left <health % it would leave>`, then `through`, `let go` or `broken <tank>` |
| `lk.spike` | per healer, phases one and two | `<tank> with <spell> in <ms to the killing hit> short <health it lacks>` |
| `lk.burst` | per DPS bot | the cooldown its Val'kyr row cast |
| `lk.save` | per tank, phases one and two | `death`, `frenzy` or `siphon` (phase two: only `death`), then `<spell> by <giver>` |
| `lk.side` | traced value | `1` east, `2` west, `0` before phase three |
| `lk.stand` | per bot | `opening`, `circle` (a warlock at the end place before the pull), `melee opening`, `holder <n>` (its outer stop, `slid` off a trap), `holder return` (up again, at the outer place), `addtank`, `addtank face` (past its Shamblings along `away`), `addtank reach` (to taunt range, forced), `addtank fetch` (to its far Shambling), `addtank pickup` (into its pickup spell's reach of the ghouls), `middle <n>` (its middle stop; `engage` at M2 while he engages, `circle` a warlock at M9 already, `wait` behind a step, `slid` off a trap), `cover <shambling>`, `winter group <n>`, `winter guard <n>`, `winter sphere`, `gap` (a spirit tank facing its pile out), `gap lead` (leading it in), `gap fetch` (to a Shambling it doesn't hold), `gap reach` (to taunt range), `spirit` (melee by a held spirit or leftover), `quake`, `none` |
| `lk.stack` | per bot | `p2 holder`, `p2 holder leftover` (the holder while a spirit or Shambling is on it), `p2 free`, `p2 leftover` (the free tank while one lives), `p2 <n>`, `p2 spirit`, each `p2` but `spirit` also as `p2 drag …` or `p2 edge …`, `p3 east\|west holder\|free\|<n>\|spirit`, `fm`, `none` (n from 1, nearest him); a free tank's spot pulled into taunt reach adds `reaper`, a walk detouring or held by a Soul Shriek cone ends `cone`, a phase two healer's walk held to heal ends `heal` |
| `lk.taunt` | per tank, DK, paladin | `reaper`, `back`, `return`, `spirit`, `add`, `emerge` with the unit, `none` |
| `lk.pickup` | per tank, DPS DK | the ghoul holder's pickup: `dnd`, `boil`, `clap`, `swipe`, or `grip`, `shield`, `throw`, `faerie` with the ghoul, `defense` with the member; `walk <rule>` into its reach; `none` |
| `lk.plague` | per bot | `walk <add>`, `delivered <add>`, `isolate`, a pile plague isolating: `far` (no run reaches the pile before the first tick), `stranded` (no walk found); `none` |
| `lk.cure` | per priest, paladin, shaman | `delivered`, `addtank`, `isolated`, `emergency` with the carrier, `totem`, `none` |
| `lk.enrage`, `lk.silence` | per hunter; per priest, paladin | the Shambling casting or holding an Enrage; the silenced member; `none` |
| `lk.trap` | per bot, heroic | `dodge`, `step` (off a step's trap on its way), `reach`, `hold` with the trap, `none` |
| `lk.boundary` | per melee DPS bot | `step` (inside its 3 yd) or `cone` with the fouling Shambling, `front` (in front of him), `sight` (blind to its pick), `none` |
| `lk.pet` | per bot with a pet, winters | `sent` with the unit, `home` |
| `lk.defile` | the target | the listener's cast, with its 10 yd hazard circle |
| `lk.defilerun` | per bot | `run`, `clear`, `spread`, `prespread` (before a due cast), `puddle <defile>`, `none` |
| `lk.valkyr` | per bot | `dps`, `follow` (ranged walking with the stack after her), `round`, `edge`, `ledge`, `stun`, `slow`, `inferno` with the Val'kyr, `none` |
| `lk.drop` | per bot a Val'kyr takes | `carried`, then as she lets go `fall` (no floor under it) or `floor`, `body` for one dead in her arms |
| `lk.siphon` | free tank, heroic | the siphoner after each taunt, `none` |
| `lk.vile` | per bot | `soak`, `trap`, `sacrifice`, `none` |
| `lk.harvest` | per victim, normal | `warden`, `kick`, `heal`, `dispel`, `none` |
| `lk.bombdodge` | per bot, heroic Frostmourne | the leader's `safe`, `dodge`, `stuck`; `none` |
| `lk.target` | per bot | rule and unit: `skull`, `outro`, `valkyr`, `siphon`, `vile`, `warden`, `wicked`, `frostmourne`, `held`, `brake`, `winter`, `sphere`, `spirit`, `spiritbrake`, `leftover`, `walkback`, `redirect`, `boss`, `infeststop`, `emerge`, `loose`, `add`, `frenzy`, `help`, `none` |
| `lk.defensive`, `lk.humancall` | per tank | the button (phases one and two: only a save's), `idle`; the call to a human tank |

Change-only per bot; units are guid counters. Traces before plan decision 323 also carry the `focus`
stand and target. Health steps began at 90% up to `59a710cf1`, so `386 steps`, which
expects them from 85%, misses on those.

`tools/botobs/bosses/the_lich_king.py`: `--phases`, `--tanks`, `--stands`, `--plague`, `--ghouls`,
`--adds`, `--shamblings`, `--life`, `--leftovers`, `--shockwave`, `--redirects`, `--spirits`,
`--shriek`, `--infest`, `--traps`, `--round`, `--winters`, `--valkyrs`, `--defile`, `--vile`,
`--frostmourne`, `--targets`, `--cheats`, `--ahead`, `--aims`, `--guide`; `--summary` is the banner,
`--shamblings`, `--shockwave`, `--spirits`, `--shriek` and `--infest`; `--window <report>...` runs
over every pull a window report lists, printing `--guide`'s misses by composition, `--life`'s
medians and `--aims` summed. `--aims` measures plan decisions 402, 403, 410, 413, 414, 416 and 423: walks to the next
place setting off over 60° off it, damage dealers with a target idle 8 s within 5 yd of an ice
shard, phase one Infest deaths (those of casts within 6 s of his 70% apart) and the stop's length,
time with two and three Shamblings up, ranged help and the Shamblings a ranged bot took off a tank,
when he reaches 70% and after how many Shamblings, the first winter's ranged picks, its leftovers'
ends and where its pets stood, Ice Burst deaths, and per winter, as in `--winters`, 410's figures:
members hit per Pain and Suffering (hits within 0.12 s one cast, its ticks told by their size) and
its deaths, deaths to Shamblings by the unit the free tank was on, to spirits and to Ice Burst, and
spheres burst against killed with the killed ones' last distance from their target; then `--ahead`'s
figures, 413's: heals cast ahead and how they ended, the share of melee hits of 25k or more from 5 s
on that found a cast heal under way for their tank (or through a Beacon on it), spike answers, saves
and those on top of another, phase one deaths by duty, Shockwaves killing five within 6 s of a
tank's death, and the healing paladin's mana as phase one ends; the same for phase two (414), his Soul
Reaper's hits apart, its tank deaths only while two thirds of the raid have not died and those within
10 s of a Soul Reaper, and the Shamblings alive there: their time on the free tank and whom they
killed; then 416's, off the grips (68985: cast by the passenger on the Val'kyr, its aura on the
passenger): the first wave's let go at half her health, by pull, those carried over the edge (past
38 yd with half her health or more), passengers alive 20 s on, what the DPS are on and how much they walk
while one is carried, and damage cooldowns then and in the rest of phase two. At 25N a let-go under half
includes some carried to the drop; the passengers alive tell. 423's: the Shockwaves cast on a move (up to
1.25 s before it, 12 s from 70%, 14 s from a Quake cast, 8 s from a ring step) that hit past their victim,
or would have when stopped, the stopped ones, those with a stun kept and the dead; the first winter's
cooldowns held (`icc lich king wave hold` vetoes, a bot and name once), those of them cast on the first
wave, and the 2-3 min ones cast in it. Last, over both phases, what the heals ahead cost
([shared part](../README.md#predictive-tank-healing-raidpredictivehealingh)), Shockwave apart, and the
discipline priests' shields a minute alive and share of the heals ahead; `--window` splits all of it by
`Playerbots.RaidPredictiveHealing`. `--ahead` lists each tank death with
its last hit's heal, spike answers and saves. All but the probe counts read off records, so older
builds give a before. `--tanks` counts externals by their target's `lk.tank` role (the holder split
by a Soul Reaper on it), sums Beacon of Light time by role, and ends with each phase two holder
change and how long its spirits stayed on the new holder, then phase two's pickup: tank deaths
within 15 s of its start, the tanks' damage taken and the tank healers' healing on them in its first
8 s, and the tank healers holding their walk to heal, then per Soul Reaper takeover the taker's
health at its reaper taunt, its button, its death within 15 s and the tank healers' healing on it in
the 5 s before; `--traps` names the walk each bot took in the 1.5 s before a fresh dodge; `--round`
lists each ring step with its cause and his health, traps that landed at a place with no step, each
line's distance to its place and the holder's deaths by the time since the last step; `--life` gives
each phase one Shambling its life, the plague's share of it, its first tick, ticks and stacks, what
else hurt it, where the plague was meanwhile, every jump by the unit it left and the wait from
`delivered` to the cure; a tick is a drop of 1.6% or more between snapshots, since traces log no
aura on an add, so a splash burst can pass for a one-stack tick; `--ghouls` splits phase one ghoul
snapshots by their victim's duty, times each ghoul from its first snapshot to its first on its
holder, and prints `lk.pickup`; `--defile` counts the members within 5 yd of another at each landing
by their duty 1.5 s before; `--adds` gives each open Enrage every hunter's distance at the cast
(counting those with every living one past 35 yd) and each cover hunter's distance to its Shambling
each second (median, share within 30 yd). `--guide` judges each VG tactic off casts, auras and
snapshots, not the probes ordering it, one line each with its threshold: `enrage` (each Enrage cut
short in its cast or hit by a stun cast inside it after its last snapshot still casting, the
Shambling alive past it, else Tranquilized or stunned while it lasts; none open), `reaper swap` (his
target on the other tank within 3 s of every Soul Reaper with that tank alive and on `lk.tank` 1 or
2), `reaper deaths` (no tank dead within 10 s of one with two thirds of the raid up), `infest cover`
(a raid cooldown within 1.5 s of half the phase one and two landings), `return cover` (every heroic
return), `lust` (phase one, and phase three once Sated ran out and its spirits died), `tanks` (no
paladin holder beside another tank), `healer split` (`lk.healer`'s tank healers half their healing
on `lk.tank` tanks, its raid healers half on everyone else), `soulstones` (none seen, by aura row or
a death's auras, off the tanks and healers), `ghouls` (half gone 1 s before the end), `add tank` (no
death within 1 s of a Shockwave hit past its victim), `holder adds` (no Shambling's victim going
from the `lk.tank` free tank to the holder between two phase one snapshots, unless the free tank
died between them), `winter adds` (every Shambling alive 1 s into the first winter on a `lk.tank` 1
or 2 victim in each of its snapshots there, none alive into phase two),
`valkyr drops` (no death under Z 835 or past 60 yd in phase two), `valkyr drag` (him a median 10 yd
or less from the Val'kyr called, else the nearest living, in phase two), `edge casters` (a Demonic Circle: Teleport or
Disengage by 3 s past every wave, waves being first sightings 20 s apart, judged only when ending 3
s before the pull's end with a warlock or hunter alive and an `edge` in it), `push` (no DPS on a Val'kyr
0.5 s past 41%),
`edge walk` (him 25 yd or more off C at his first snapshot at 40%), `defile spread` (5 yd or more
from the median living member to its nearest on the platform, the median over Defile landings),
`sacrifice` (a Divine Sacrifice in a phase three Vile Spirits wave), `side` (him a median 28 yd or
more off C in phase three) and `nitro` (no Nitro Boosts outside a winter, a Necrotic Plague or a
Defile on the user). Then a line per plan decision, named by its number: `308 plague` (every fresh
phase one plague landing on a Shambling or ghoul at its first removal, or on nobody when its
carrier's nearest sample to the cast stood over 35 yd from every living add on the `lk.tank` free
tank, or every living add while it holds none; a plague lands on the member given the jump aura
(70338/73785/73786/73787) within 0.25 s of the removal, else on the carrier's nearest living add
within 10 yd and its combat reach at the samples nearest it, since the core casts the jump on every
removal, reach or not, and traces log no aura on an add), `323 dps` (of phase one DPS casts at him
or an add, 90% at him), `227 p2 shield` (a third of phase two Infest hits shielded), `228 redirects`
(a Misdirection or Tricks window opening, in every winter with a hunter or rogue alive, on a tank a
Raging Spirit snapshot names as its victim between 0.5 s before the window and its close), `231
inferno` (one or more Infernos, each warlock once, in waves 1-3), `232 spurs` (no second winter
death whose rewind ends in Remorseless Winter), `233a frenzy` (a tank button from 1 s before to 5 s
after every heroic Frenzy on a tank), `233b burst` (no Ice Burst hit on anyone but the sphere's
snapshot victim), `233c shriek` (no phase two Soul Shriek hit past its victim), `233d harvest` (a
third of the living members shielded at each heroic Harvest Souls cast), `233e fm cover` (a raid
cooldown round every landing 6.25 s after it), `347 reach` (melee DPS within 8 yd of him a median 3
s or less after his first snapshot with a victim), `348 front` (10% or less of phase one melee DPS
samples within 10 yd of him, his victim left out, within 60° of his facing or in a Shambling's 3 yd
boundary or 22 yd, 60° cone while it has another victim), `349 channels` (no phase one Blizzard,
Hurricane, Volley, Mind Sear or Rain of Fire), `351 winter` (90% of the living members past 45 yd
from C 5.5 s after his first Remorseless Winter cast), `373 plague` (25% or less of phase one
plagues ending on nobody, listed by end: ghoul, Shambling, member, lost, or open when never removed
or unsampled) and decision 386's: `386 two dead` (the first two Shamblings dead by the first
winter), `386 places` (75% of the samples of him and of the ranged and healers' median within 5 yd
of their place, and of the held Shamblings' mean within 10, his first 15 s with a victim and 8 s
after a place moves left out), `386 steps` (a step within 3 s of every trap within 10.5 yd of a
place with a step left, none with neither a trap nor his health due), `386 traps` (no heroic phase
one Shadow Trap hit; it counts the traps set off), `386 end` (the last step taken before the first
winter, each line that near its place as it starts), `386 ghouls` (75% of phase one ghoul samples on
their holder) and `386 front` (no Shockwave hit past the free tank, a member in its held Shamblings'
cones in 5% of their phase one samples or less), then decision 390's: `390 holder` (no holder death
within 4 s of a step, him over 90° off its facing in 20% or less of its walking samples; it also
gives the share of healers walking while a step moves it) and `390 taken` (every Shambling formed
with the free tank alive on it within 3 s, no other member killed by one before that), then decision
405's, a member a Val'kyr held just before, in phase two or until the second winter's cast lands,
apart: `405 deaths` (none with its last height under the platform's floor or Frostmourne's), `405
dips` (no living member's height going under it, counted by phase, `gap` the second winter's 1.5 s
without a floor, and by the last walk or leap before), `405 gap` (no walk given to a member in that
gap and none sunk; one sunk without a walk has another cause) and `405 valkyr` (ranged DPS over 39.5
yd from their Val'kyr in 10% of its samples or less; it also gives the share with her past
41 yd from C), then decision 409's: `409 drops` (every bot let go past the edge dead within 16 s,
none walking or casting later than 0.5 s after the drop, none up again before the outro's mass
resurrection, a priest's Spirit of Redemption left out), `409 floor` (none let go over floor dead
under it) and `409 his dips` (him never under the floor in phase two within 20 s of a drop with the
dropped member as his victim), then `412 redirects` (60% of the winter spirits seen with a hunter
alive shot under its own Misdirection window; it also counts the Shamblings), then 413's: `413
holder` and `413 free tank` (no phase one death), `413 ahead` (75% of his hits), `413 wake` (no
Shockwave killing five within 6 s of a tank's death), `413 mana` (25%), `413 saves` (none on top of
another), `413 winter` (reached) and `413 raid` (four or fewer other deaths in phase one), then 414's:
`414 tanks` (no tank dead in phase two with two thirds of the raid up), `414 ahead` (60% of his phase
two hits, Soul Reaper's too) and `414 leftover` (nobody killed by a Shambling alive there), then 416's:
`416 focus` (80% of the DPS aiming at a Val'kyr with a passenger on the same one), `416 freed` (one of
the first wave let go at half her health, every one on normal) and `416 edge` (five or fewer carried
over the edge), then 423's: `423 stuns` (every Shockwave into the raid on a move stopped) and `423
cooldowns` (75% of those held cast on the first wave). Without
`lk.drop` (a real player, builds before it) a release is read off the snapshots, past the edge from
58 yd of C. A death within 16 s of `fall` is named "dropped past the edge by a Val'kyr" in the
window report (`death_mechanics`) and left out of the Infest, Soul Shriek, spirit, reaper taker and
`232 spurs` counts; `--valkyrs` lists each member let go. Besides the probes it counts plague ticks,
Enrage and Frenzy casts, Tranquilizing Shot, trap, Defile and bomb hits, and Spirit Burst hits by
source; `--shamblings` reads each Shambling's victim off the snapshots (time on tanks, other members
and anything else), the DPS `lk.target` sent to it (`frenzy`, `focus`) and its last snapshot (`gone`
before the pull's end), counts the Shamblings whose first victim comes with an earlier one's last
snapshot at or after it, prints `lk.addbrake`, and counts non-tank casts aimed at Shamblings and
ghouls; `--leftovers` gives each Shambling alive into the first winter its first sighting and his
health then, its first-winter snapshots on a tank and on anyone else, and whether it lived into
phase two (`winter adds` too counts one first seen after the winter starts: it came with the
crossing); `--shockwave` places each cast's victim and every other member hit off the snapshots
(inside the 2 yd boundary or in the cone, dead within 1 s), sums those hits by the victim's
`lk.tank` duty at the landing (cone hits split at 8 yd), sorts the free tank's casts by how far the
Shambling's facing points off the nearer of its lines to him and to the median living ranged or
healer (60° and 120° bands), counts those landing more than 8 yd off it, and counts `lk.boundary`
steps by rule, `lk.stand` `addtank fetch` walks, the free tank's turns between `addtank` and
`addtank face` (those within 3 s of the last apart) and its stand moves, issued and refused while
its last one ran; `--plague` ends listing each phase one plague that missed 308 (its kind, end,
nearest unit in reach); `--redirects` reads Misdirection's proc (its recipient the hunter's last
Misdirection target) and the Tricks of the Trade buff as windows, counts them by recipient (`holder`
off `lk.tank`), and lists each turn of him, a Shambling or a Raging Spirit onto a window's recipient
from 0.5 s before it opens to 1.5 s after it closes; `--spirits` reads each Raging Spirit's victim
off the snapshots (time until a tank held it and until `lk.target` first handed it to a DPS bot,
each time it left a live tank and for whom), splits the deaths to spirits by where the spirit stood
with its tanks, gives each winter's spirit tank bots their healing and nearest living healer, and
prints `lk.spiritbrake` and `lk.spiritwait`; `--shriek` places each Soul Shriek off the snapshots,
per phase the casts that hit past the spirit's victim, the members hit and those dead within 1 s,
and in phase two the median spot of the spirit and its victim; `--infest` reads each cast's aura
rows: members hit, those with Power Word: Shield at the hit (or a shield absorb on its stamp, since
the hit's own removal comes first), those with Anti-Magic Shell or Shadow Ward at the landing, hit
or not (Anti-Magic Shell keeps the aura off), how long each held it before a heal past 90% cleared
it, deaths with it on, and the living healers' mana at the cast, folding the casts everyone cleared
into one line, then the `lk.infest` windows by value and the shields cast on members inside them.
The banner names silent keys only for the phases the pull reached, spares `lk.trap`, `lk.siphon` and
`lk.bombdodge` off heroic and `lk.harvest` on it, and never names the unused `IccInstanceState` keys
`lk.winterinbound`, `lk.mtinbound`, `lk.rangedinbound`, `lk.sharedslot`.
