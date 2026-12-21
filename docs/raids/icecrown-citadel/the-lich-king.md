# The Lich King

Boss id 12, trace slug `the-lich-king`, prefix `lk.` ([README](README.md)). Code:
`src/Ai/Raid/ICC/LichKing/`, one definition, stem `LichKing`: `LkState` for phase one, the winters,
tanks, healers and targeting, `LateState` for phases two and three and Frostmourne, whose rows sit
in the `LichKingLate` class files. Mechanics: `boss_the_lich_king.cpp`.

## Mechanics

The intro ends about 60 s after Tirion's gossip: he stops at (465.07, -2123.47) and pulls the zone,
which puts him `IN_PROGRESS`; Berserk at 15 min. Combat reach 5.5, so his melee reaches about 8.3 yd;
taunt diminishing returns (`flags_extra` 0x80000). His melee victims carry Boss Hittin' Ya 73879 for
60 s, which keeps tanks out of Necrotic Plague, the Val'kyrs and Harvest Soul. He and his adds attack
only units within 90 yd of the centre C (503.63, -2124.66, 840.857) between Z 840 and 875 and off
vehicles, and every 5 s the script kills any player under Z 700. Ids are 10N/25N/10H/25H, one id when
no spelldifficulty row exists (the world DB adds none). A creature's area spell adds no target size. A
`spell_cone` row names only the 10N id of Pain and Suffering, Soul Shriek and Shockwave, so the other
three difficulties fall back to 104°. Guides: the 25H video guide and its assignment sheet (VG), the
main source; an animated 25H video (AG); Warcraft Tavern (WT), Wowhead (WH), instant-carry (IC).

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
| Infest 70541/73779/73780/73781 | 2 s cast, 5 s then 22.5 s; after the first Quake 14 s then 22.5 s; none in phase three. Raid-wide hit, then 1k/1k/1.5k/2k shadow per s growing 15% a tick from the 2nd, removed above 90% health | heal everyone above 90%, shields; VG: a raid cooldown on each, in turn | healer engine; priest bots shield first; one raid cooldown per Infest, in turn |
| Necrotic Plague 70337/73912/73913/73914, jump 70338/73785/73786/73787 | phase one, 30-31 s then 30-31 s (5 s retry); a random player but his victim. Disease, 15 s, 50k/100k/75k/150k shadow every 5 s. Dispel, expiry or death jumps it to the nearest unit within 10 yd (an add's 10 yd from its combat reach, in 2D), adds included, not him; expiry or death adds a stack, a dispel's stack is lost. Each removal gives him Plague Siphon 74074: +2% physical damage a stack, up to 500, 30 s refreshed by each new stack, so it holds while plagues keep ending (25H on `50b75b0cb`: peaks of 47-81 in 8 of 10 pulls, median tank swing 45k at 0-9 stacks, 84k at 40-49) | the carrier runs to the add pile and is dispelled there before the first tick; in a winter the carrier stands 10 yd off everyone, then is dispelled; AG: the first two grow on the add pile to kill the adds, later ones end away from everyone | phase one: the carrier walks to the pile's raid side, an elected curer dispels once its nearest unit is a pile add; one that can't reach the pile before the first tick, with no add alive, and after phase one, it isolates first, near a curer; any: under 1 s to the tick or under 35% health; class disease cures held all fight, combined cures off carriers, a Cleansing Totem replaced |
| Shambling Horror 37698 (70372) | phase one, 1 s cast, 15 s then 60 s; spawns in front of him, among the raid (pulls: 2-18 yd from C), in zone combat, passive 5 s, then attacks its top threat (healing threat counts), else a random non-tank. Shockwave 72149/73794/73795/73796: 1.25 s cast, 20-25 s, 20 yd cone at its victim wherever it stands, 90° on 10N, plus anyone within 2 yd of its centre. Enrage 72143/72146/72147/72148: 1 s cast, 11-14 s then 20-25 s, +200% damage for 6 s, enrage dispel. Heroic Frenzy 28747 at 20%: +100% damage, +50% haste for 10 min, no dispel type. Stun and grip land; a stun cancels a cast; snare, root and interrupt don't | off-tank faces Shockwave away; VG: beside him at the throne side, faced off the raid; stun the Enrage cast; Tranquilizing Shot or Anesthetic Poison on Enrage; stunned through Frenzy, tank cooldowns; the plague kills it, DPS ignore it | the free tank taunts it during its emerge, hunters and rogues redirect onto it, and it holds it at AT, faced into the ice shard at 137°, with an external and its button under two or more; two stuns on each Enrage cast, hunters Tranquilize one that lands; stuns chained on one no hunter answers, the add tank's button while no stun holds or is called on it; DPS stay on him, melee 3 yd or more off its centre and out of its cone; heroic Frenzy: stun rotation, its tank's button, melee finish it |
| Drudge Ghoul 37695 (70358) | phase one, 0.5 s cast, 10 s then 30 s; three over 3 s by him, passive 5 s, negligible damage | off-tank; WT, WH: keep them alive as plague fodder; VG: cleave them | add tank picks them up, else a DK or paladin damage dealer stands in |
| Shadow Trap, heroic, 73539 → 39137 | phase one, 15.5 s then 15.5 s; 0.5 s cast at a random player within 100 yd in sight. Arms after 5 s (73530); then any unit within 3 yd, a pet or totem too, fires 73529 at everyone within 10 yd: 23.6-26.4k and a 30/40 knockback off the platform. Lives 60 s; the first winter's opening hit despawns them | run out, never step on one; drag him off one; AG: touching 10 yd squares, two for him and the melee, one per ranged group and the healers, a group leaving for a free one when a trap lands in it, him moved to his second | anyone within 5 yd of a trap walks, forced, interrupting, 7 yd off every trap, a bot with no stand to the spot nearest him, preferring one no Shambling fouls (Shockwave boundary); a stand within 6 yd of one re-latches; a trap in a square moves its group, or him to his second; walks starting outside 5 yd of a trap stay outside it, others keep 3.5 yd off; in phase one no set-behind or rear-flank step within 12 yd of one; melee reach round a trap |
| Remorseless Winter 68981/74270/74271/74272, second 72259/74273/74274/74275 | at 70% and 40%, on the first hit at or under while he isn't casting: passive, walks to C, 2.5 s cast, 60 s aura; 68983/73791/73792/73793 deal 7.1-7.9k/9.4-10.6k/9.4-10.6k/14.1-15.9k frost per s within 45 yd | everyone on the ice past 45 yd; AG: the second on the broken ring's spurs at its edge | two clusters on the ring past 49 yd while the platform isn't `DAMAGED`, else on the spurs at 46; DPS in reach hit him on his walk to C |
| Pain and Suffering 72133/73788/73789/73790 | 0.5 s cast from 3.5 s into each winter, every 1.75-2.25 s (heroic 1.25-1.75 s), at a random target: a 100 yd cone from him, 25° on 10N; 2.8-3.2k/4.7-5.3k/4.7-5.3k/7.5-8.5k shadow, then 0.5k/0.8k/0.8k/1.2k per s for 3 s | spread; WH: ranged and healers apart from tanks and melee; AG: three groups about 20 yd apart on the edge | the clusters sit the cone's half-width plus 8° apart |
| Ice Sphere 36633 (69104) | 8 s into each winter, then every 7.5 s; spawns within 10 yd of him and follows a random player at about 3 yd/s. Ice Pulse 69099/73776/73777/73778 every 3 s: 2.8-3.2k/4.7-5.3k/4.7-5.3k/7.5-8.5k frost within 5 yd of its target. A player within 4 yd sets off Ice Burst 69108/73773/73774/73775: 10 yd, 20/35 knockback. Immune to stun, snare and taunt; drops a target beyond 75 yd of C or outside Z 830-855 | ranged kill them at once, hunters first; AG: its target runs out of its group | ranged DPS kill the sphere within 30 yd closest to its target first; 25N/10H/25H: sphere guards in the tank cluster; winter slots 6 yd apart; its target steps along the ring off the others once it is within 10 yd |
| Raging Spirit 36701 (69200) | 4 s into each winter, then every 20 s (15 s at 40% and under): three in the first winter, four in the second. Copies a random player within 100 yd, rooted 3 s, then attacks its source or threat. Stun, snare and interrupt don't land; taunt does. Soul Shriek 69242/73800/73801/73802: 0.5 s cast, 12-15 s, 15 yd cone at its victim, 60° on 10N; 18.8-21.2k/28.3-31.7k/28.3-31.7k/42.4-47.6k shadow and a 5 s magic silence | a tank takes each at once and faces it away; burn it before the phase ends; dispel the silence. Leftovers: tanked on him and cleaved in phase two, first priority in phase three; AG: Misdirection or Tricks onto its tank | tanks taunt each as it unroots, a winter hunter or rogue on it redirects onto its tank, never off a human tank, and hold it on the ring's rim facing out; DPS burn it once it has stood 3 s at its tank, melee behind it; phase two's leftovers held north, off the stack; priests and paladins dispel silenced healers first, paladins never a plague carrier |
| Quake 72262 | 62.5 s after he reaches C: 1.5 s cast; the ring shatters 5 s after it lands, and he turns aggressive 5.25 s after | back onto the platform before the shatter | from the cast, everyone past 40 yd walks, forced, interrupting, to 38 yd on its bearing and holds until he turns aggressive |
| Soul Reaper 69409/73797/73798/73799 | after each Quake 40 s, then 30.5 s (1 s retry out of melee); instant on his victim: 50% weapon damage, 50k/60k/60k/70k shadow 5 s later, then +100% haste on him for 5 s (69410) | VG: an outside cooldown and the tank's own on each, the tanks taking turns | the victim's button and one external; the free tank taunts at once with its button, both kept for it |
| Defile 72762, puddle 38757 | after each Quake 38 s, then 32.5 s (1 s retry), kept 4 s (10-man) or 5 s (25-man) off a Val'kyr summon; heroic: at once on the return from Frostmourne. 2 s cast at a random player within 100 yd in sight whom no Val'kyr has searched or carries. The puddle lands where the target stands at cast end and ticks every 1 s for 45 s on everyone within 10 × its scale (2D, not vehicle riders or Harvest Soul victims): 72754/73708/73709/73710 deal 3k/5k/6.5k/10k shadow × scale, and each hit adds 72756/74162/74163/74164, +10%/+5%/+10%/+5% scale | spread before it; the target runs out of the raid with Nitro Boosts; never stand in one | the target runs off the stack, the rest spread; others within 13 yd step away; everyone keeps 10 × scale + 2 yd off a puddle; walks never cross one |
| Summon Val'kyr 69037 (25-man 74361) | after the first Quake 20 s, then 45 s; one (10-man) or three (25-man) 15 yd up by him. Each charges a random player 2.5 s later, not a tank, a searched or carried player or the Defile target, and carries it to the drop trigger nearest the grab at about 4.9 yd/s; Wings of the Damned 74352 floors slows at 50%. Stun lands, root doesn't, taunt not while carrying. Normal: drops it there and despawns. Heroic: at 50% drops it where it is, flies 5-15 yd off C at Z 855-859, turns tauntable and casts Life Siphon 73488/73782/73783/73784 (2 s, every 2.5 s) on its last taunter, else a random non-tank, healing 10× | him in the centre, the raid stacked tight behind him; kill it (heroic: to 50%) before the edge, stuns and slows; heroic: kill siphoners before the next grab; VG: melee on the first, ranged on the second, all on the third; drag him to them to cleave; warlocks and hunters at the edge, back with Demonic Circle: Teleport or Disengage; near 40% ignore them and push him; AG: reach 40% with none up, as one still carrying then flies past its drop point | stack behind him, dragged toward the first carrier; melee on the first carrier, ranged on the second, warlocks and hunters from 36 yd out, none from 41%; a stun rotation over the raid's kits, Inferno as a backup in waves 1-3, one slow; melee walk round a puddle; heroic: the free tank taunts siphoners, ranged kill them |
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
(49-62) only while the platform isn't `DAMAGED`, the spurs at 46 while it is, Frostmourne spots
within 20 yd of F. Every sweep refuses a point off those floors or, once the bot's own spot reads
the gameobject floor, more than 2 yd off its Z. On their phase's placed floor (shards shut in phase
one), navprobe settles AT, the squares (their 4×4 seat grids) and the spurs (3×3, 1 yd) on
840.857, all in sight of C. Squares are 10 yd, their sides along south (s = −r cos θ) and west
(w = r sin θ). Walks are straight lines at the floor's Z (`exact_waypoint`), arrival judged in 2D,
since the path search refuses off-mesh spots. A blocked sweep (trap dodge, trap reach, plague
walk) waits 1 s before the next. Frostmourne is judged in 2D: its creatures hang up to 20 yd above the floor.

| Stand | θ, r | Who |
|---|---|---|
| his squares | 5 (180, 36), 6 (158.96, 27.86) | the guide's two at the foot of the throne stairs, joined corner to corner: him and the melee. The holder stands 3 yd from him 20° north of due west, so he faces off the block and his Shamblings spawn west of him; (180, 30) during the intro, in taunt range of his stop. A trap fouling his square (see squares) moves him to the nearest free one of his two, else of the block (`holder <n>`), with none free he stays. To move him, and once he is over 2 yd outside his square, the holder walks 7 yd past its centre on the line from him until he is 2 yd inside it: he chases only past 8.3 yd and stops 7.5 yd short, so a holder at the next square's near spot would leave him where he is. Its trap dodge first takes a spot no nearer AT than its own less 3 yd (one at 25H on `6bfeb8f2b` took him 14 yd from AT's Shamblings) |
| melee opening | 160, 30 | melee DPS bots while he engages (the intro, then up to 10 s until his victim is a tank), spread 2.5 yd round it by guid, in square 6: 10.5 yd off his run from his stop to the holder, out of his reach (`melee opening`); at the drop (529.3, -2124.5) they reached him 4-10 s after the pull |
| phase one drag | every phase one stand turned by `lk.drag` | from 75% the phase one layout (the squares, AT, the shard AT faces) turns 15° a step, paced by his health to end at 71% and at most one step every 1.9 s, toward lower θ, through the west, to 180°: squares (0, 16), (21.04, 27.86), (32, 18.87), (0, 26), (0, 36), (338.96, 27.86), AT (315, 24), shard (317, 41), each a short walk from its winter cluster at 70% (on `6bfeb8f2b` a median 48% of the living 25H raid stood past 45 yd 5.5 s after the first winter's cast; at a fixed 2 s a step, 169 of the 229 25H phase one deaths to Shamblings on `0da797d16` came while it turned, a quarter of phase one, against 10 at 25N; 75-70% takes a median 40 s at 25H, 24.5 s at 25N) |
| AT | 135, 24 | the free tank, beside the block, square centres 11-29 yd off, so a carrier from any square reaches its pile before the first tick; picking up ghouls it may walk toward them (Duties: Adds); with Shamblings it holds within 8 yd, on the line from their centre to the ice shard at (137, 41), 4 yd past the one foremost toward it and never within 5 yd of the shard's centre, so every Shockwave goes into the shard (`addtank face`), re-latched once that spot moves 0.5 yd while its Shambling faces over 15° off its line to the shard, else 2 yd; with its taunt's Shambling, else the nearest emerging one, past 27 yd, within 27 yd of it, unless it holds one and that walk passes 35 yd (`addtank reach`, walked forced and never rested): holding none, 27 yd from it toward AT; else, of that spot and those 27 and 21 yd from it every 15°, on the floor and 7 yd off traps, the one putting the fewest members in its held Shamblings' 22 yd, 60° cones or 3.5 yd boundary (each turning to it from where it walks, and chasing it to 3 yd short), then with every one facing the shard, then the shortest walk, kept while those cones stay empty (at 25H on `6bfeb8f2b` one waiting there killed a priest 6 yd off its Shambling); else, with its own Shambling over 8 yd off, not within 2.5 yd of C, and no other of its own within 8 yd (walking off one drags its cone over the raid), 2.5 yd past that one from C (within 10 yd of him, 2.5 yd from it toward AT, so its cone points at AT, not the melee behind him) while that spot stays within 27 yd of the taunt's Shambling, latched until within 5 yd of it and it isn't stunned or rooted, then back with it (`addtank fetch`); a trap fouling its spot re-latches it within 27 yd of that Shambling, else anywhere clear, retried each second; while a Shambling is on it, its trap dodge and re-latch first take a spot within 20° of the line from that Shambling to the shard, and a re-latch spot past 30° off that line is retried each second |
| squares | 1 (180, 16), 2 (201.04, 27.86), 3 (212, 18.87), 4 (180, 26) | the guide's 2×2 block inside the centre ring, 4 touching his 5 and 6, 1-3 17, 28.5 and 27 yd from AT, outside its Shamblings' cones into the shard (healers at (174, 32.5), 18 yd off AT, took 57 of its 86 25H hits past its victim on `69c58383e`): healers in 1, then each ranged in the group it already holds, a new one in the smaller of 2 and 3; 4 spare. A group takes the cells of a 4×4 grid 2.5 yd apart in its square by guid: those 10.5 yd or more off every trap (past its throw) first, then those 7 yd off, then the rest farthest first, each rank corners first, then inner cells, then edges. A trap within a square's bounds plus 1 yd fouls it: in phase one his square moves first, then, nearest trap first, a group in a fouled square takes the nearest free unfouled block square, else one of his (`square <n>`), else stays on its square's clear seats. While he engages (the intro, then up to 10 s until his victim is a tank) a group whose square is within 12 yd of his intro stop (465.07, -2123.47) takes a free block square (`square <n> engage`; none is now): his first victim within reach of it dies at 0:00 (the healers' paladin in 26 of 30 25N and 17 of 30 25H pulls on `69c58383e`, healers 6.6 yd off). A ranged or healer bot whose seat is 6 yd off every trap but whose straight walk to it crosses a trap's reach walks first to the waypoint within 20 yd, 7 yd off traps, with both legs clear and the shortest path, again from each one reached; one whose seat is within 6 yd of a trap and whose sweep round it finds no spot it can walk to straight walks that way to the sweep's first spot 7 yd off traps (on `6bfeb8f2b` a priest stood 70 s off its square, the sweep round its seat failing, 28 s of it with its seat 3 yd off a trap) |
| cover | 24 yd from a Shambling toward C, else 27 or 20, up to 60° off | phase one: the hunter bot nearest each Shambling, kept while both live (`cover`); re-picked once past 30 yd, under 12, 75° off C, within 7 yd of a trap, or inside any Shambling's 3.5 yd or, within 22 yd, 70° of its victim; then back to its square |
| winter tank cluster | from 0 east, r 51 and 57 | 6 yd apart along the arc: half the healers rounded up (10N all) first, each followed by one of the non-spirit tanks and melee, then the rest of those; off 10N the sphere guards in the middle of the tanks and melee |
| winter ranged cluster | from 20.5 (10N) or 60 west | the rest |
| spirit spots | -7, 62; 7, 62 | the holder bot, then the free tank, spirit inward; melee DPS 3 yd inward of a held spirit or leftover |
| sphere step | own bearing ± 3-40°, own r held to 50-61 | an Ice Sphere's target once it is within 10 yd, ring standing: the nearest spot 11 yd off every other member, latched while that sphere chases it |
| spurs | slot's bearing, 46 | every winter stand while the ring is down |
| Quake hold | own bearing, 38 | anyone past 40 yd |
| phase two | him at C | the holder (0, 3), the free tank (20, 4), while a Raging Spirit lives on the leftover spot: B beside him at (90, 5), else (-90, 5), the tank 2.5 yd past the spirits within 8 yd of B and not on its stack side (none: B) on the line from the stack centre through their centroid, so Soul Shriek points off the stack and the holder, the holder there too while one is on it and another tank, bot or player, can act, the rest on 19 nodes 2 yd apart within 4 yd of K2 (180, 5), melee nearest him |
| drag | first carrier's bearing, up to 32 | him while a Val'kyr carries: the phase two set turned to point 0° at it |
| edge | 0, 34 | him from 43% to 40%, from when no Val'kyr lives until one carries: the phase two set |
| edge casters | carrier's bearing, 36, bucket mates 10° apart | warlock and hunter DPS bucketed on a carrier, until the push |
| Defile spread | 37 spots 8 yd apart within 24 yd of the stack centre, 5 yd or more off the holder and free tank spots | one each, dealt once per spread (prespread through landing), melee nearest him then the rest, by guid; 14 yd or more off the landing; a bot with a carrier in its bucket takes its spot pulled into that carrier's reach (ranged 27 yd, melee its reach less 1) |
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
  next bot tank by guid. Elected taunts (`lk.taunt`), reaper before back before spirit before add,
  his taunt DR read first: the holder takes him back off a non-tank; every Soul Reaper on the holder
  sends the free tank to taunt at once, its node (`icc lich king reaper taunt`) above the Defile run,
  and the roles flip; from 8 s before a due Soul Reaper its taker takes no spirit or siphon taunt,
  and a free tank taker's stack spot past 25 yd from him
  moves to 25 yd on that line, also steering its Defile and puddle exits, unless off the platform
  or in a puddle (`lk.stack` adds `reaper`): 4 of 6 25N swap misses on `69c58383e` were takers
  past the 30 yd taunt range after a Defile run or a drag walk, the other 2 a resisted Hand of
  Reckoning. Generic taunts are blocked. A spirit on a human tank stays there. From the intro, bot
  tanks take Defensive Stance, else Dire Bear or Bear Form, above the class stance node, which the
  raid rows outrank.
- **Externals** (`lk.external`): one bot per Soul Reaper victim, else, with none, per phase one free
  tank holding two Shamblings under 60% or a Frenzied one, else per holder under 60%, kept while
  able, casts Pain Suppression, else Hand of Sacrifice, else Guardian Spirit on it, else Divine
  Sacrifice from a paladin in its party within 30 yd; the best spell first, then a non-tank, then
  the nearest; none while one is on it. From the first winter on (Frostmourne too) Pain Suppression
  and Guardian Spirit are held for Soul Reaper, so a holder without it gets only Hand of Sacrifice,
  which stays free.
- **Adds**: the free tank taunts each emerged add on someone else, the nearest Shambling first, then
  a Shambling in the last 1.5 s of its 5 s emerge (`emerge`), so the 3 s taunt aura still holds when
  it picks a victim, and no ghoul while one emerges (Challenging Shout or Roar on two within 10 yd,
  never with him within its reach plus 2 yd),
  leftovers through the winters too. In phase one, with no taunt due on him or a Shambling, it picks
  up each ghoul wave once the oldest ghoul not on it is 2.5 s out (`lk.pickup`): a DK Death and
  Decay at their centre, else Death Grip; a paladin Avenger's Shield on the one nearest their
  centre, else Righteous Defense on the member most of them attack, never his victim (it would
  taunt him too); a warrior Thunder Clap within 7 yd, else Heroic Throw; a druid Swipe (Bear) within
  7 yd, else Faerie Fire (Feral); the first one ready, runes included, and in reach. Its rotation
  leaves Avenger's Shield and Death and Decay to the pickup all phase one
  (`icc lich king pickup hold`): on `0da797d16` a paladin's shield, recast every 31 s from 0:03, was
  on cooldown at 157 of 184 waves. With none in reach, holding no Shambling and none due or
  emerging, it walks to 4 yd inside the longest reach of the ready ones but Righteous Defense from
  their centre (`addtank pickup`). From 1.5 s
  before each emerge to 10 s after, hunter and rogue bots cast Misdirection or Tricks of the Trade
  (rogue: within 20 yd) on the free tank, a hunter's charges shot at that Shambling. In phase one
  it also spares ghouls its taunt from 55.5 s to 63 s after the last Shambling appeared, so the 8 s
  cooldown is up for the next one's emerge. Only a
  tank's or a duty's threat lands on an add (the holds in Rules). With no tank player but the
  holder, phase one's stand-in (`lk.tank` 3), a DK, then a paladin damage dealer, kept while able,
  holds the ghouls alone at AT: its class taunt on each loose one, its pick a loose ghoul, else its
  own healthiest; it never walks the plague and its cure is `addtank`. Enrage (`lk.stun`,
  `lk.enrage`): the duties rerun on the scan that first sees the cast; during its 1 s cast two
  stunners with an instant stun ready (no Holy Wrath or Intimidation), not the holder, whose global
  cooldown ends before the cast does, drop what they cast and stun it, non-healers, then
  non-casters, then the shortest global cooldown first. The nearest hunter outside its melee range
  of it (the shot fails too close) takes each Shambling casting or holding an Enrage whatever its
  global cooldown, kept while able and for 1.5 s after its shot, which flies meanwhile, and drops
  its cast for one that holds it. An Enrage no hunter answers, and heroic Frenzy, get one stun in
  flight, the next stunner at 0.5 s left; a stunner that hasn't landed in 1.5 s sits out 2 s. Heroic
  melee DPS kill a Frenzied Shambling. Every other DPS stays on him all phase one: the pile's
  plagues kill the Shamblings, and the free tank keeps a leftover through the first winter.
- **Control**: stuns (only below the immune DR) Hammer of Justice, Concussion Blow, Bash, Kidney Shot,
  Shockwave, Holy Wrath, Shadowfury, War Stomp, Intimidation and Gnaw with the pet in melee
  (Intimidation's DR read off its pet's stun 24394); slows
  Chains of Ice, Slow, Concussive Shot, Frost Shock, Curse of Exhaustion, Hamstring, Wing Clip,
  Frostbolt, Piercing Howl.
- **Necrotic Plague** (`lk.plague`, `lk.cure`): every phase one plague goes to the pile: a non-tank
  carrier walks, forced, interrupting, to 2 yd off the nearest pile add (one on the free tank or
  stand-in, any add while they hold none), at its raid side, else up to 90° either way in 30° steps:
  the first spot clear of traps with no other member within 3.5 yd, else the first clear of traps,
  re-picked at most each second while another member stands within 2.5 yd of it. Any with no add
  alive, every one after phase one, and one whose carrier, at its landing, can't run into jump reach
  of such an add 1.5 s before the first tick (`far`) or finds no such walk (`stranded`), either kept
  till it ends: it walks 12 yd off every member and add's combat reach (winters: outside 49 yd),
  within 27 yd of a curer while any spot is. One curer per carrier, healers then guid, kept while it
  can cure, dispels a pile plague once the nearest unit in jump reach is a pile add (`delivered`,
  `addtank`), any other at once with no unit in reach (`isolated`), and either with under 1 s to the
  tick or the carrier under 35% (`emergency`), the rule re-checked on live positions at the cast.
  Class disease cures and Cleansing Totem wait all fight (the plague is its only disease, and a
  carrier lands before the state tick lists it), cures that also strip a disease (Cleanse, Purify,
  Cleanse Spirit, Cure Toxins, Stoneform) only off a carrier; a shaman bot's Cleansing Totem already
  down is replaced by Mana Spring, else Healing Stream (`lk.cure` `totem`).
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
  three members within its radius. Cast on self from 1 s before the hit (channels from the hit) to
  1.5 s after, breaking the bot's own cast, a channel standing still. In phases one and two the
  class nodes of all five are blocked (`cover hold`).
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
  outside that Soul Reaper window, a paladin tank healer whose Beacon is on the holder first heals
  the lowest of the free tank under the almost-full threshold and any Infested member, so Beacon
  copies each heal to the holder. In
  phase two but the edge set, a tank healer with such a tank to heal holds its plain stack walk
  (`lk.stack` ending `heal`), its split heal stopping a walk in flight; Defile, Val'kyr and edge
  caster walks still run.
- **Soulstones**: warlock bots by guid stone the main tank (the holder, else the one the holder pick
  would choose), then the first two healers by that rank, from 30 yd in sight, whenever the target
  has none and the stone is off cooldown, between pulls too.
- **Shadow Traps**, heroic (`lk.trap`): see the table. A melee DPS bot whose straight approach to its
  pick passes within 5 yd of a trap walks to the clear spot in its melee reach nearest it
  (`reach`), else holds (`hold`). Stands, sweeps, plague and boundary walks that start outside a
  trap's 5 yd stay outside it, and in phase one nobody within 12 yd of a trap takes the
  generic set-behind or rear-flank step, so no walk leads a bot back into a dodge. Every clearance
  keys on the 3 yd trigger, not the 10 yd throw (plan decision 371), so neighbours stand inside a
  throw as in the guide's squares.
- **Shockwave boundary** (`lk.boundary`): in phase one a Shambling with a victim fouls a melee DPS
  bot with no stand that isn't that victim within 3 yd of its centre (`step`), or within 22 yd of
  it (Shockwave's 20 plus 2) and 60° of its bearing to the victim (`cone`: the 104° cone plus 8°),
  or, while the free tank or stand-in holds it within 8 yd of AT, of its bearing to the 137° shard,
  where the face spot turns it (trap dodges preferring a spot no Shambling fouls use this test too);
  a fouled bot stays so until 3.5 yd and 70°. It walks round its pick (with no pick, braked, the
  nearest Shambling), unless that is a Shambling with no victim or on the bot: to the nearest of 16
  spots round the pick, on the floor and clear of traps, preferring spots no Shambling fouls and
  taking a fouled one only when its own Shambling pick fouls it. Rings in turn, the first with a
  clean spot winning, else the nearest fouled one of all: 4 yd from a Shambling (its melee reach
  less 2 yd from him), then its melee reach less 0.5 yd, each 90° or more off the bearing to its
  victim, then both at 75°, then 8 yd at 90° and 75°. With none, it sweeps rings 2-16 yd round
  itself, 2 yd apart, at 16 bearings, for a spot on the floor, clear of traps and fouled by no
  Shambling even at 3.5 yd and 70° (so arriving ends the step), taking the one nearest the pick in
  the first ring with any. Reach melee parks a bot inside the boundary of a target that moves, and
  in front of one whenever the trap guard drops set-behind. Fouled by no Shambling, a melee DPS bot
  with no stand on him, not his victim, within its melee reach plus 3 yd of him and 60° of his
  bearing to his victim (until 70°) takes the first clean spot of those rings round him (`front`;
  at 25H on `6bfeb8f2b` 39% of phase one melee samples within 10 yd of him stood in front of him or
  in a Shambling's cone).
- **Channelled area spells** (plan decision 349): in phase one nobody casts Blizzard, Hurricane,
  Volley, Mind Sear or Rain of Fire (`icc lich king channel hold`): the ghouls are left to the
  plague, DPS stay on him. Phases two and three keep them.
- **Splash**: in phase one, area damage within 12 yd of a Shambling is held, a spell triggering an
  enemy area one (Mind Sear) counted: a non-tank's near one not yet held 3 s at its tank or one the
  bot is braked on, and its running enemy area channel stops once the area plus 3 yd reaches one
  (`splash stop`; never a friendly one, so Divine Hymn and Tranquility still cover Infest); the
  holder's, while a free tank is named,
  near one not on it that isn't held yet or whose victim leads the holder's threat by under 40k.
- **Nitro Boosts**: only on a walk past 8 yd that is late without them: the plague walk over the
  time to its next tick less 1.5 s, the Quake hold over the cast's time left (any length with no
  cast), the Defile run over its 2 s cast, a winter slot or spirit spot where the time outside 45 yd
  after Remorseless Winter lands (his walk to C and 2.5 s cast, else the cast's time left), at
  7.9k/10.6k/10.6k/15.9k a second (10N/25N/10H/25H), costs 75% of the bot's health.
- **Winters**: slots laid out at his turn to passive. Winter slots and spirit spots are walked
  forced, racing Remorseless Winter's first ticks; phase one stands walk at combat priority. Each
  Raging Spirit goes to the spirit tank holding fewer, taunted once unrooted and off its tank; a
  spirit tank more than 28 yd off its spirit walks to 22 yd of it. Later phases leave every spirit
  to the free tank. Off 10N, a third of the ranged DPS bots rounded up, hunters first, are sphere
  guards in the middle of the tank cluster (`winter guard <n>`). An Ice Sphere's target outside the
  Quake takes the sphere step (`winter sphere`). A hunter or rogue bot on winter duty whose pick is
  a Raging Spirit on its spirit tank casts Misdirection or Tricks of the Trade (rogue: within 20 yd)
  on that tank. Priests and paladins dispel Soul Shriek, silenced healers first, paladins never a
  plague carrier, whose plague Cleanse takes too (`lk.silence`).
- **Brake** (`lk.brake`): in phases one to three, non-holders at 90% of the holder's threat until
  80%: nothing of theirs lands on him, nor area damage within 15 yd, the swap taunt and the spirit
  redirect excepted, and auto attack and shot stop. A DPS bot at 90% of its tank's threat on a held
  Shambling until 80%, in any phase, is braked on that Shambling the same way, area damage left to
  Splash (`lk.addbrake`), and in any phase on a Raging Spirit a tank holds (`lk.spiritbrake`). A DPS bot is
  also braked on a spirit until it settles, a tank player its victim in its melee reach (then within
  8 yd) for 3 s, a new victim restarting the count, while a bot tank can take it: in a winter either
  spirit tank, else the free tank (`lk.spiritwait`). A braked bot's pets and guardians leave a unit
  it is braked on, cast dropped, for its pick, else follow it.
- **Tank buttons** (`lk.defensive`, `lk.humancall`): the holder at 15 Plague Siphon stacks and each
  Soul Reaper, the free tank on an Enrage on it no hunter, stun or called stun answers, heroic: any
  tank with an unstunned Frenzied Shambling on it, the holder under 70%, any other tank under 40%,
  the phase one free tank holding three Shamblings or two under 60%, the free tank while its reaper
  taunt is elected (every button but Frenzied Regeneration and every taunt is off the global
  cooldown, so the taunt still lands at once); from 15 s before a due Soul Reaper its taker spends
  none on anything else unless under 40%; Anti-Magic Shell
  only on Soul Reaper (Plague Siphon is physical); class buttons held to 25%; a human tank is called
  on the same windows, as reaper taker while the holder has Soul Reaper.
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
- **Val'kyrs** (`lk.valkyr`): while one carries (heroic: above 50%), DPS bots are bucketed, melee on
  the lowest-guid carrier, ranged on the next, all on a lone one, dealt again only when the carriers
  change. The phase two set follows the first carrier (`lk.stack` `p2 drag`), and from 43% to 40%
  goes to the edge once no Val'kyr lives (heroic siphoners too), until one carries (`p2 edge`).
  Warlock and hunter DPS shoot their carrier from 36 yd on its bearing, 10° apart (`edge`). In
  phase two a warlock at its stack node with no circle within 8 yd of it lays Demonic Circle:
  Summon; within 3 s of its wave's end, one more than 12 yd from its node Teleports to a circle within 40 yd and 12 yd
  nearer the node, a hunter in combat Disengages toward the node. From 41% in phase two buckets and
  the siphoner pick stop and DPS go to him (`push`), stuns and slows go on. One stun in flight and
  one slow kept up per Val'kyr, the next caster at 0.5 s left, a 1 s grace for a cast in flight, one
  duty per bot, never the holder. In waves 1-3 (a Val'kyr first seen over 20 s after the last wave
  began opens one), once a wave, a free warlock bot on duty with Inferno ready and an Infernal Stone
  (from level 50 maintenance teaches Inferno and keeps 5 stones) drops it on a carrier no stunner
  holds, under 0.5 s of stun left and no stun cast in the last 1 s, where its stun lands: on the
  carrier, led along its path up to 5 yd, in range and sight (`inferno`); Inferno's 10 min cooldown
  makes each wave's warlock another. Melee chase while the
  line clears every puddle, ranged past 30 yd too; healers stay. A melee chaser with a puddle in the
  line walks a waypoint beside the first one, latched until reached, reach held (`round`).
  Heroic siphoners (attackable, so not a fresh Val'kyr; no 68985, Z above 850, within 20 yd of C):
  the free tank taunts each once taunts land, at its siphon spot, never-taunted first, then longest
  ago (`lk.siphon`), and ranged kill the lowest once their bucket has no carrier.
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
  per instance, the floor rescue.
- **Hooks**: lust in phase one, and in phase three once no Raging Spirit lives; opener boss 36597,
  shadow and frost resistance.
- **Skipped without the class**: no warlock bot, no soulstones or Circle return; no hunter bot, no
  Disengage; neither, no edge casters; no paladin bot with Divine Sacrifice ready, no Vile
  sacrifice.

`GetLkTarget` (`lk.target`), tanks, DPS and healers, per bot per ms: a player's skull, not for a
healer or a bot braked on it; in the outro him while levitating; then the late picks (Val'kyr
bucket, siphoner, Vile Spirit, warden, Wicked Spirit), and inside Frostmourne nothing else; nothing
on a vehicle or under Harvest Soul's stun. Winters: spirit tanks their spirit, the free tank then a
leftover; DPS him in reach while he walks to C, before the Quake and his cast (`walkback`); ranged
DPS the sphere within 30 yd nearest its target, else a spirit or leftover in that reach; melee DPS
the held spirit or leftover, then any; healers nothing. A DPS bot skips a spirit or Shambling it
is braked on and, left with nothing (melee: braked on the held spirit or leftover), waits
(`spiritbrake`). Phase one: the
holder him; the free tank a Shambling in its emerge's last 1.5 s (`emerge`), else its lowest
Shambling, else the nearest loose add, a Shambling first, else its lowest own; the stand-in a loose
ghoul, else its healthiest, which keeps threat and the plague's fodder alive longest; heroic melee
DPS a Frenzied Shambling they aren't braked on (`frenzy`); else him. Phases two and three: the
free tank a loose or its own spirit, ranged a leftover sphere (it still knocks its target off the
platform), DPS the lowest living Shambling they aren't braked on (`leftover`), then the lowest
spirit they aren't braked on, ranged both within 30 yd, else him; a melee bot
on a spirit walks 3 yd behind it from its victim, out of Soul Shriek's cone, else, within 12 yd of
him, leaves its stack node (`lk.stack` `p2 spirit`). A braked bot gets nothing for him.

A stack walk whose straight line crosses the Soul Shriek cone of a spirit in combat on someone else
(17 yd, 52° each side, 30° on 10N; a cone the bot already stands in is ignored) goes by the point,
reached clear of every cone, on the floor and off puddles, giving the shortest walk: 19 yd from the
spirit 20° past either cone edge, or 3 yd behind it; with none it holds (`lk.stack` ending `cone`).

Rules: `OwnTargeting`; a `Block` of the pickers, follow, random moves and the pet picker while the
resolver holds a tank or DPS bot; while live, `DebuffOnAttacker` blocked for non-tanks (`add dot
hold`) and a healer's pickers (`healer target hold`), and `army of the dead` in phase one and the
winters (`army hold`), the raid cooldowns' class nodes in phases one and two (`cover hold`), warlock
bots' `soulstone` on the Frozen Throne, between pulls too (`soulstone hold`); `OwnMovement` over
every Mover row, Attack kept under an `LkState` walk or stand, Attack and Reach under a `LateState`
one (a Harvest Soul victim walks to the Spirit Warden, far stack nodes step into melee), Attack
alone in heroic Frostmourne and on a walk round a puddle; spell movers blocked; `AvoidAoe` (it flees
a few yards at most, against the forced runs), tanks' taunts blocked while live, their caster form
from the intro; the tank defensive hold. Multipliers: brake, splash, cure hold, redirect hold (the
class Misdirection and Tricks of the Trade only onto the holder, while the caster's pick is him).

## Decisions

Source, then the choice:

- WT, IC (him near the centre, adds faced off the raid; the plague must reach an add before its 5 s
  tick): phase one compact round C, not WT's adds on the rim; area damage held only near a
  Shambling not yet at its tank or one the bot is braked on.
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
  cure jumped the plague onto a neighbour. So does one landing over 20 yd from the pile (the user,
  plan decision 278): the squares sit 27-41 yd from AT against about 4 s to the first tick, and
  about 20 walkers on `7f46b4b07` were cured short of the pile, the jump taking a melee, tank or
  healer; on `251390026` 34 of 60 25N and 31 of 60 25H first-two plagues landed that far.
  `--plague` on `ba5375e96`: the raid-side spot sat among the melee on the Shambling's back, so 7
  25N pile plagues jumped onto a member 0.5-1.1 yd off, and later ones onto members 9.4-10 yd off
  (the rule taken at the duty tick, cast later) or adds inside the core's reach (its 10 yd from
  their combat reach): the delivery spot keeps clear of members, and reach and the cure rule follow
  the core and live positions. On `241489236` 11 of the 25H plagues `226 plague` put on members (7
  later ones 9.7-10 yd off) gave no member the jump aura, its samples lagging the removal up to
  0.1 s; the core's player reach is exactly 10 yd 3D, checked in the cure's own tick, so the cure
  rule stays, and `226 plague` reads member landings from the jump aura.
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
- VG's map (plan decision 92; Shockwave killed 161 at 25H on `f1cd37a61`, in 28 of 30 pulls): AT
  beside him, where Shamblings spawn a median 20.1 yd off (90th percentile 29.3), in taunt range;
  the tank stands past its Shambling from C, so the cone points out. AG (plan decision 229): AT
  moves further along the ring's edge to (140, 30), and ranged and healers leave the stack round
  (0, 8) for the guide's 2×2 trap squares by the ice shard beside him at 223°, away from the add
  tank, healers in the square nearest the centre ring's edge; a group whose square a trap fouls
  moves to a free one. Plan decision 308 moves the healers to (174, 32.5) behind him and the ranged
  to the two squares nearest AT; 371 moves AT and the squares to the guide's (Layout).
- The user (plan decision 321; on `69c58383e` 141 of 168 25H Shockwave deaths stood within 45° of
  the add's front, the outward line from AT pointing at the healers and ranged at 140-180°; on
  `56e84e0b1` a face spot 2.5 yd past the adds, re-latched only on a 2 yd move, let one sliding 1.3
  yd turn the cone 30-41° onto square 1 at 18-22 yd, all 17 of the 25N free tank's hits past its
  victim): the free tank stands between its adds and the 137° ice shard, as in the kill videos, so
  Shockwave goes into the shard; the 223° shard sits behind the squares. Melee leave the cone the
  turn is heading for, since the tank's walk outruns the adds' turn.
- The user (plan decisions 307-315; Shambling melee 13.9 deaths a 25H pull on `3f864d085`, 395 of
  417 after the first tank death, the free tank first to die in 24 of 30; on `d4ae82a96` 17 of 135
  25H Shamblings hit a non-tank first with the free tank alive, 22-54 yd off at 3.5 s, and 9 of 12
  plague ticks taken had no curer within 30 yd): no Shambling melee deaths. Every phase one plague
  goes to the pile (308, replacing 226's first two and 278's 20 yd), the healers' square 23 yd from
  AT (18 put them in its Shamblings' cones); one tank healer per tank and externals on the loaded
  free tank (309, its 60% lane-tunable); no soulstone, battle res or Shambling stand-in for a dead
  free tank (311); redirects onto it at each emerge (312); its reaper button at any health and
  buttons saved 15 s before (314, amending 304's 70%), its taunt kept 8 s before (315). The
  investigation's lane fixes: running area channels stop near an unheld Shambling; the free tank's
  own button under load; the reach walk forced and capped at 35 yd.
- A hold of every DPS bot on him (25N on `f094c7a60`: about 1,100 pet casts on him meanwhile): the
  brake moves a braked bot's pets too.
- `--guide` `add tank` on `f12edcb70` (an emerge with the free tank past Taunt's 30 yd went
  untaunted to a non-tank, 12 of 61 at 25H, 11 of 108 at 25N; a Shambling lands 1-30 yd in front of
  him, up to 57 yd from AT at 25H once traps move him): the free tank walks to 27 yd of the
  Shambling it must taunt, capped at 35 yd while holding another, whose cone it would drag at the
  raid. The cap was 12 yd until `add6f2e78`: there all 12 heroic emerges needing a longer walk went
  untaunted (to healers 9 times), against 5 of 56 within it; 28 until plan decision 307.
- Deaths on `f12edcb70` (25H: a warrior tank without Defensive Stance at the pull in 7 of 10 pulls,
  dead in 6, his hits 53-72k against 58.7k health, 41-45k with it; a druid out of Bear Form took
  103k; the class stance node ranks under the raid rows): tanks take their form from the intro.
- `--guide` `holder adds` and `--tanks` on `f094c7a60` (25N, AT 8.4 yd from him: 22 of 23
  Challenging Shouts and Roars took him too, 18 role swaps right after one; 20 Shamblings turned
  from the free tank onto the holder after its Thunder Clap, Swipe or Shockwave): no area taunt
  with him in reach; the holder's area damage held near a Shambling it may pull.
- Script (Shockwave fires at its victim from wherever the Shambling stands and takes anyone within 2
  yd of its centre), `--shockwave` on `d98c29b4a` (25N: DPS chasing it from its emerge stunned it in
  the raid with Charge, Intercept, Hammer of Justice and pet stuns, so 28 casts 6 yd or more off its
  victim killed 105; inside its boundary 77 died, 25H 48): DPS start once it stands at its tank, and
  melee keep 3 yd off its centre. The user (plan decision 192), `--shockwave` on `347e9b710` and
  `ab30657c7` (25H: melee 3-6 yd in front of a Shambling the free tank held, in its reach and past
  the boundary, died in its cone, 87 of 182 deaths past the victim, mostly at its first Shockwave;
  in phase one the trap guard drops their set-behind; a free tank's trap dodge or re-latch put it
  inward of its Shambling, turning the cone across the raid): melee also leave any Shambling's cone,
  and the free tank's dodge and re-latch keep the Shambling it holds faced away (outward, then into
  the shard: decision 321 above). Plan decision 218,
  `--shockwave` on `72e8bfe59` (25H: 15 free tank casts more than 8 yd off its Shambling, stunned or
  slowed on its walk in, killed 28, 22 before any tank died): the free tank fetches it. Within 10 yd
  of him it fetches from its AT side (plan decision 279): outward from C there pointed the cone
  through the melee behind him, the first 25N Shambling killing 2, 7 and 10 at 0:36 in three pulls
  on `7f46b4b07`; on `251390026` 16 25H free tank casts there killed 31. Kept at 25N (plan decision
  289): on `ba5375e96` two casts killed 9 there after the fetch walk, its re-aims refused while its
  first move's booking ran, carried the tank past its Shambling. `--shockwave`
  on `72e8bfe59` (25H: 46 of 47 melee hits within 8 yd of a Shambling came with no boundary step and
  a trap within 15 yd, every back-half 4 yd spot inside its 11 yd): the step tries wider rings.
  `--shockwave` on `241489236` (25H: the free tank's casts hit 71 past the victim, 59 melee; 33
  hits on melee held by a trap, their steps sought only round him across it; 18 on bots with no
  walk or stand, such as melee 7.6 yd into another Shambling's cone, past their melee reach plus 2
  yd; trap dodges landing by the pile): the cone check reaches Shockwave's 20 yd plus 2, a step
  with no spot round its pick sweeps round the bot, and the trap dodge prefers a spot no Shambling
  fouls.
- `--spirits` on `4f95646ef` (25N first winter: the spirit tank at (7, 62) died in 17 of 24 pulls,
  its nearest healer 44 yd off, out of heal range; a spirit left a live tank 67 times, 64 for a
  member that hit it in the 4 s before, 36 within 0.3 s of the 3 s taunt aura's end): the tank
  cluster's healers stand first, 11-17 yd from both spirit spots, and DPS brake on a held spirit as
  on a Shambling.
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
  from the hunter or rogue attacking that spirit, so the tank leads before the brake bites.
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
  ranged nodes then nearest AT can't reach one 36 yd out): the cover hunter. `--adds` on
  `eb505e4c1` (15 of 68 Tranquilized Enrages at 25H and 29 of 51 at 25N took two shots, a second
  hunter called while the first shot flew; two open ones were called to a hunter 4 yd off): the call
  skips a hunter too close to shoot and holds 1.5 s past a shot.
- Script (arms after 5 s; any unit within 3 yd, a pet, totem or human too, fires its 10 yd throw): every
  bot keeps off traps, not only the main tank (11 yd until plan decision 371's 6). `--traps` on
  `852104884` (25H: 5,647 fresh dodges, healers up to 33 a pull, most right after a stand walk,
  1,890, or a set-behind step, 1,781, crossed the 10.5 yd the walks then kept only 3.5 yd off):
  walks stay out of the trigger ring and set-behind waits near a trap.
- WT, WH, `spell_cone`: two winter clusters, Pain and Suffering's half-width plus 8° apart, growing
  away from each other (two centred clusters of 6 yd slots don't fit the margin); healers split but on
  10N. No pre-move at 71.5% or 41.5%, which keeps phase two's stack for the Val'kyrs.
- Script (a sphere spawns within 10 yd of him and follows a random player at 3 yd/s), WH (hunters
  suit spheres): off 10N the ranged cluster sits 44 yd or more off every path to the tank cluster, so
  the sphere guards stand in its middle, on a 25-man roster within 27 yd of every path to it and 7-29
  yd from the spirit spots; on 10N the ranged cluster at 20.5° covers them already.
- Gap lanes' one-bot-tank rule, WH (ghouls are plague fodder, abysmal damage): the stand-in holds
  ghouls only. Taunt needs Defensive Stance and Growl bear form, so no warrior or druid. No stand-in
  takes a Shambling, a Raging Spirit, the Soul Reaper swap or a siphoner: `creature_template` swings
  of 50/131.9/90.5/214.8 × 177 per 2 s (Shambling, +200% enraged), 66.4/152.4/95.2/219.2 (spirit)
  and 139/276.1/244.3/492.9 per 1.5 s (him, +100% haste after Soul Reaper) kill a damage dealer, and
  Life Siphon heals the Val'kyr 10× whoever it hits.
- Instance script (the ring is down from the first Quake's shatter until the second winter's cast),
  AG (plan decision 232: wait on the broken ring's spurs at the 45 yd edge): bots wait at 46 yd,
  inside the crack triggers at 47-51. WT, WH: each Raging Spirit on the tank holding fewer, held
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
  first from 5 s before each due Soul Reaper. Plan decision 319 (25N `reaper swap` on `d4ae82a96`:
  two takers on a Defile run, whose node outranked the taunt's, ran past the 3 s): the swap taunt
  ranks above the Defile run; it is instant, off the global cooldown and moves nobody.
- VG (a blood DK on him, a protection paladin on the adds, whose stuns and Holy Wrath suit the
  pile): a paladin holds him only when no other tank is free. Designs A and C put the paladin on the
  adds; B has none, so the main tank holds him.
- VG (six raid cooldowns in turn on Infest; Divine Sacrifice on the return from Frostmourne): one
  per Infest in phases one and two and per heroic return. The sheet's three paladins are one holy
  paladin here, plus A's and C's protection paladin, so Anti-Magic Zone, Divine Hymn and Tranquility
  join the turn.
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
- VG (plan decision 87): the set drags him toward the first carrier to cleave it, turned so his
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
  every healer walked from its square to the stack, the stack node ranking over the split heal; the
  tank healers healed the tanks 9-102k, median 33k, of a median 113k taken in its first 8 s, and 7
  of 29 pulls lost a tank within 11 s): phase two tank healers hold the walk to heal, stopping one
  already in flight (iccn21 and iccn13 walked before a tank was in reach and low). Not in the edge
  set: held within heal reach (38.5 yd) of the holder 37 yd out, they would wait near C for the
  second winter's run.
- Plan decision 114 (5 s at +150% on a 3 min cooldown; a median 26 a pull at 25N on `f1cd37a61`,
  mostly winter stands, where users took 0.05 first-winter ticks against walkers' 2.54, 18.4k, with
  deaths alike): Nitro Boosts only where the run decides a hit.
- VG: melee on the first Val'kyr, ranged on the second, all on the one left; the free tank stays
  out of the buckets, on its spirits and siphoners. WH: one stun and one slow each. WT (keep Val'kyr
  out of Defile, which grows on each player it hits): melee walk round a puddle, never across.
  Script (Life Siphon hits its last taunter): the free tank taunts siphoners. AG (plan decision
  231): Inferno as a backup stun in waves 1-3, a warlock each; its stun 22703 shares the one
  diminishing-returns group of every stun the bots use (`SpellMgr.cpp:291`), so it only fills a
  gap no other stun covers. Inferno is no trainer spell but warlock class quest 7603's reward, and
  bots learn trainer spells only, quest ones only with `Playerbots.PreQuests` (0 here): on
  `fffd5c2d1` no warlock knew it, so none was cast in 28 pulls with Val'kyrs, free warlocks within
  range of unstunned carriers in waves 1-3. `PlayerbotFactory::InitClassSpells` teaches it from
  level 50.
- VG ("ignore these, push the boss"), script (at 40% he walks to C wherever he stands and the living
  Val'kyr despawn): from 41% in phase two DPS leave the Val'kyrs for him, the stuns and slows still
  holding the carriers. Plan decision 123, script (passive and attackable on his walk to C at about
  12 yd/s, `boss_the_lich_king.cpp:774-791`): from 43% once the wave is dead the set drags him 34
  yd north (holder at 37, stack at 29), so the walk back is damage (`walkback`, both winters). At
  70% none: from his phase one spot, about (179, 19.5), out to the intro stop at 38.6 yd adds about
  1.6 s of walk but costs about 2.6 s of melee chase and leaves the ranged's 30 yd reach.
- WT, WH: phase three side swapped at each Vile Spirits cast; the soaker's immunity first, Ice Block
  last since it roots the mage, then the free tank whether or not it has a button. VG (phase three
  map: him at the edge): the side 32 yd out, so a puddle slide (anchor within 40 yd of C) keeps every
  spot within 44 yd of C, inside the broken floor's 46.
- WH: inside normal Frostmourne, DPS on the warden with a kick, healers on Terenas with a dispel. WH,
  IC: heroic Frostmourne moves as one group behind a leader, so reach is held there.
- Harvest Soul's hold keys on its stun: Harvest Souls 73654 has no duration.
- The user, plan decisions 347-351 (25H on `6bfeb8f2b`: melee reached him 4-10 s after the pull,
  stood in front of him fleeing a held Shambling's cone, the shadow priest died to a waiting free
  tank's Shambling and stood off its square after three trap dodges, and only 5 of 22 stood past
  45 yd 5.5 s after the first winter's cast): melee open behind his stop out of his reach (347); the
  holder keeps him where melee behind him stand outside every cone and boundary with room to step
  off a trap, L1 moved in (348); no channelled area spell in phase one, the ghouls left to the
  plague (349); the free tank faces every held Shambling where no member stands, also on a reach
  walk, and a ranged bot walks back to its square round traps (350); from about 75% the phase one
  layout turns toward the winter clusters (351).
- The user, plan decisions 371-372 (AG's trap squares; on `0da797d16` 25H `229 squares` missed in
  24 of 30 pulls, `348 front` in 21, and the free tank held a median 41% (25N) and 33% (25H) of
  phase one ghoul samples, each ghoul reaching it a median 16-18 s after its spawn): phase one in
  the guide's touching 10 yd squares, his two at the foot of the throne stairs, a 2×2 block inside
  the centre ring for the healers and both ranged groups with one spare; a group whose square a trap
  takes steps into a free one, the holder moves him into his second, and the free tank holds its
  pile beside the block in a carrier's reach of every square (371, replacing 229's and 308's square
  spots and 348's L1; 351's drag stays). The clearances key on the trap's trigger, not its throw,
  so neighbours stand inside a throw as the guide's squares do. The free tank picks each ghoul wave
  up with its class's area threat, a loose Shambling still first (372).

## Cheats

Removed: `lk.ragingspiritkill` (tanks taunt the spirits and DPS burn them), `lk.wickedspiritkill`
(ranged kill woken Wicked Spirits), `lk.hoj` (the stun rotation over the raid's kits),
`lk.frostmourneescape` (the Harvest Soul duty), the Val'kyr drop dive (buckets, stuns and slows), the
1 yd platform snap, which cancelled Shadow Trap and Ice Burst knockbacks mid-flight, and the heroic
Frostmourne snaps; earlier `lk.nitro`, `lk.painsuppression` and `lk.aegis`. No icon writes.

Kept, behind the raid cheat: `lk.floorsnap`, asked last: a bot under Z 838 within 44 yd of C, or under
1046 within 38 yd of F, is `NearTeleportTo`'d in place onto 840.857 or 1049.95. Both floors are
gameobject collision only, so only a collision fault puts a bot there, and without it the script kills
the bot at Z 700.

Record-only, `EnableICCBuffs`, heroic: `lk.heroicbuff` (every member), `lk.empoweredblood` (60-40%),
`lk.valkyrstun` (Hammer of Justice once per carrying Val'kyr).

## Known gaps

- Pulls through `6fb528b18` reached phase two only with the raid already dying in the first winter:
  every later threshold is a model. Frostmourne's floor is unprobed.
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
  one walking to its tank.
- Only melee DPS with no stand step out of a Shockwave cone: one loose on a non-tank still hits
  whoever stands beyond its victim (25H on `eb505e4c1`: 99 hits past the victim, 94 after the first
  tank death, which loosens them; on `241489236` about 133, mostly on the squares), and a free tank
  whose trap leaves no clear spot facing its Shambling into the shard takes the nearest clear one.
  A Shambling stunned on its walk in still fires from where it stands until the fetching free tank
  arrives, and none is fetched while the free tank holds another within 8 yd. One beside him that
  the holder out-threatens goes back to the holder as the free tank's taunt aura ends and fires
  through the melee whatever the fetch side (25N on `251390026`: 6 died at 0:36 in one pull). A
  cone pointed at AT still crosses the raid once heroic traps drag him near AT (25H on
  `251390026`: of 34 hits past the victim from free tank casts within 10 yd of him, 13 came from
  casts within 90° of the line to AT, 7 deaths from one with him 7 yd from AT). On `72e8bfe59` 13
  of 47 melee hits beside a trap had a clear back-half spot yet no boundary step, cause unknown.
- The Defile pre-spread runs on a timer model: a cast his other casts hold back more than 2.5 s
  past due finds the raid back at the stack (`--defile` `prespread` per cast).
- Raging Spirits: area damage isn't held near one, a pet leaves one only for its owner's brake, and
  the spirit brake caps DPS at its tank's threat rate (a killed spirit lived a median 37 s on
  `4f95646ef` unbraked and on `a0320f695` braked, before the settle). Soul Shriek, a 15 yd cone at
  its victim, still reaches others where a spirit tank walks through its spirit, which turns the
  cone on the raid: at the Quake hold, spirit tanks walking in to 38 yd beside the raid (25N on
  `26d4d4ec6`: 17 casts hit 146), and on phase two's walk in from there, where the leftover spirit
  follows the free tank in to the leftover spot and its cone at the tank sweeps the raid walking in
  beside it (25N on `347e9b710`: 36 casts hit 210, 78 died; the stack walk's cone detour leaves a
  bot a cone has already swept over where it stands); a spirit on the holder at (0, 3) hit 100 in
  12 casts, 67 died.
- Phase two while a spirit lives: a Soul Reaper taunt or the holder's death makes the free tank the
  holder, which then keeps its spirits, and him, at the leftover spot until the new free tank
  taunts them off (plan decision 159; on `347e9b710` 25N 49 spirits sat on a new holder over 80
  flips, off after a median 1.0 s, 90th percentile 12.0 s, 6 never), so melee lose reach meanwhile
  (`--tanks`).
- Sphere guards take Pain and Suffering with the tank cluster, and `--winters` shows whether they
  kill every sphere headed there before its Ice Burst. The sphere step needs the ring, so in the
  second winter a sphere's target holds its spur.
- 10-man has no hunter or rogue in any design, so no spirit redirect there.
- One tank player: Shamblings run loose on whomever they pick, every Raging Spirit lands on the lone
  bot tank, and nobody swaps on Soul Reaper (see Decisions).
- Gnaw through the ghoul and Intimidation's pet stun are untested (`--adds`).
- The farthest stack nodes can sit just past the 2.5 yd unpark from his melee reach, so a melee bot
  there may bounce (`--stands` moves). A chaser walks round only the first puddle in its line, and a
  ranged one with a puddle in between shoots only from in range.
- A bot whose trap dodge found no clear spot holds inside the throw rather than reaching.
- Square seats stand inside a trap's 10 yd throw, so a pet or totem stepping within 3 yd of it still
  throws its neighbours (plan decision 371).
- Faced west from square 5, he spawns his Shamblings toward 150-160°, where the floor reaches 50-62
  yd: whether one lands past the stairs' 46 yd edge is unchecked.
- Trap reach and the walk round a puddle have no cap like the stands' 15 s: one that never lands holds
  its bot until the pick moves 2 yd, the trap goes or the Val'kyr drops (`lk.trap` `reach`, `lk.valkyr`
  `round`).
- Humans hold no duty.
- From 41% a carrier the stuns and slows don't hold can still reach the edge before he reaches 40%,
  where on normal it drops its player (`--guide` `valkyr drops`).
- The second winter: the ring stays down until its cast, so bots wait on the spurs at 46 yd, 1 yd
  past its 45; at the old 42 yd hold its first ticks killed them on the way out (`f1cd37a61`, 25N:
  108 Remorseless Winter deaths, mostly there).
- r14: the `IccInstanceState` Lich King members (`ICCScripts.h`) go unwritten, and
  `ICC_BUCKET_MARKERS`, `IccRtiNameForBucket` and `IccEnsureIconOn` (`ICCSharedHelpers`) have no
  caller; removing them is a shared-code change. Hoist one walk base and the Cleansing Totem swap
  Rotface has too.

## Targets for the next pulls

25N first: `--guide` every line PASS; `--phases` steps one, winter1, two, winter2, three, outro;
`--tanks` one holder per phase, a reaper swap on every Soul Reaper, each taker with a button at its
taunt and none dying, `lk.brake` on the free tank;
`--plague` every carrier `delivered` (`far` past a run before the first tick), no tick taken, few
`emergency` cures; `--ghouls` each wave on the free tank within seconds of its spawn; `--adds`
every Enrage stunned in its cast or Tranquilized; `--shamblings` each Shambling's first victim the
free tank; `--leftovers` any alive into the first winter only on a
tank, none into phase two; `--shockwave` no one hit but its victim, cones into the 137° shard;
`--redirects` windows on the holder and, in the winters, on spirit tanks; `--infest` each Infest
cleared before its ticks ramp, most members shielded at each phase one and two hit; `--stands`
ranged and healers on `square` stands; `--winters` a third of the ranged as sphere guards, `winter
sphere` steps, spheres killed before Ice Burst and the Quake hold; `--spirits` each spirit on a
tank till it dies; `--shriek` nobody hit past the victim; `--valkyrs` chained stuns, `inferno` in waves 1-3, no drop,
`round` only beside a puddle; `--defile` runs with no puddle hits, `prespread` before each cast;
`--vile` one soaker, no burst on the stack; `--frostmourne` the warden killed. 25H: the same plus
`--traps` with no hit, `reach` over `hold` and few square moves, Frenzy stuns and tank buttons,
siphon taunts, bomb dodges with no death inside and no `winter2` after the return. With one tank
player, `--tanks` names a stand-in.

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
answered in the squares row. Reaper takers dying within 15 s 9 (12). `--guide` misses of 30 (25N
and 25H): 308 plague 13 and 28, add tank 12 and 25, 233b burst 19 and 7, healer split 14 and 3; at
25N 233c shriek 24, reaper swap 5; at 25H 229 squares 23, 233a frenzy 22, enrage 18.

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

**Now** on `0da797d16` (plan decisions 347-351: melee open out of his reach, no phase one
channels, held cones faced off members, the drag from 75%), 30 pulls each, all wipes: 25N wipes at
68-69% in the first winter in 18, reaches 39% in 5, median low 69% (A), 56% (B), 68% (C), median
wipe 4:06, dying to his melee (199), Raging Spirit melee (180) and Soul Shriek (159); 25H a median
low 69-72%, best 67%, median wipe 3:41, dying to Shambling melee (195, 6.5 a pull), Shockwave
(156) and Raging Spirit melee (138), Remorseless Winter down to 23 (167). Melee reach and the
channel hold passed every pull; `348 front` missed 21 25H pulls, `350a facing` 22 and 25, `351
winter` 12 and 19. The free tank held a median 41% (25N) and 33% (25H) of phase one ghoul samples,
each ghoul reaching it a median 16 and 18 s after its spawn; of 92 and 153 phase one plagues 11%
and 42% ended on nobody.

**Open:** the 25H free tank dying under two to four Shamblings and emerges past its reach going to
healers, loose ones' Shockwave on the 25H squares, the free tank's reach walk turning its held
Shamblings' cones inward (15 25H hits on `56e84e0b1`), 25H plague carriers with no walk clear of
the traps (`stranded`, 54 of 67 misses on `69c58383e`), 25N carriers at the pile with melee DPS
on the adds' sides until an emergency cure jumps it onto them, a resisted Hand of Reckoning on a
reaper swap, a taker beside the 43° shard not taunting (one 25N pull on `56e84e0b1`, line of sight
unchecked), a paladin free tank on a phase two spirit electing the reaper taunt with no cast in 3
s (three 25N pulls on `00b1d1cb9`, one silenced by Soul Shriek, the others' cause unchecked),
Enrage once the hunters die and Frenzy with the tank buttons spent at 25H (12 of 14 sampled 25H
Frenzies on `56e84e0b1` drew no button); at 25N a tank dying in phase two's first seconds (6 of
30), the new holder dying in his +100% haste 5-10 s after a Soul Reaper swap (9 of 172 takeovers
on `69c58383e`), Soul Shriek in the first winter (114 deaths, 78 melee) and in phase two (melee
just behind a spirit, cones during the Val'kyr drag, a spirit on the holder by C aimed at the
raid), Raging Spirit melee at both, a leftover Shambling chasing the free tank from the turned AT (-45°) through the tank
cluster to its winter spot (7, 62) (on `0da797d16` its Shockwave killed 53 at 25N in the first
winter's first 10 s, in 13 pulls, and 24 in 8 at 25H; 18 in 9 at 25N before the drag), the Val'kyr
drag, split and drops, Soul Reaper cover, the second winter (11 members falling through the floor
45-49 yd out in each of two 25N pulls on `ba5375e96`, cause unchecked).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `lk.phase` | per bot | `one`, `winter1`, `two`, `winter2`, `three`, `frostmourne`, `outro` |
| `lk.tank` | traced map, tank | `1` holder, `2` free, `3` stand-in, `0` off |
| `lk.healer` | traced map, healer bot | `1` on the tanks, `2` free, `3` on the raid |
| `lk.brake`, `lk.addbrake`, `lk.spiritbrake`, `lk.spiritwait` | traced set | `1` braked on him by threat; on a Shambling; on a Raging Spirit; on one not yet settled; `0` free |
| `lk.infest` | traced value | the shield window before `1` a phase one or two Infest, `2` a heroic Harvest Souls; `0` |
| `lk.stun` | traced map, bot | the Shambling its stun goes on: an Enrage cast, an unanswered Enrage, heroic Frenzy |
| `lk.cover` | traced map, bot | the raid cooldown it casts on the next hit, `1`-`5` as in Duties |
| `lk.external` | traced map, bot | the Soul Reaper victim, loaded free tank or low holder its external goes on |
| `lk.side` | traced value | `1` east, `2` west, `0` before phase three |
| `lk.stand` | per bot | `opening`, `melee opening`, `holder <n>` (his square), `addtank`, `addtank face` (between its Shamblings and the shard), `addtank reach` (to taunt range, forced), `addtank fetch` (to its far Shambling), `addtank pickup` (into its pickup spell's reach of the ghouls), `square <n>` (the square it holds, 1-6; `square <n> engage` the free one while he engages), `cover <shambling>`, `winter tank <n>`, `winter guard <n>`, `winter ranged <n>`, `winter sphere`, `spirit`, `quake`, `none` |
| `lk.stack` | per bot | `p2 holder`, `p2 holder leftover` (the holder while a spirit is on it), `p2 free`, `p2 leftover` (the free tank while a spirit lives), `p2 <n>`, `p2 spirit`, each `p2` but `spirit` also as `p2 drag …` or `p2 edge …`, `p3 east\|west holder\|free\|<n>\|spirit`, `fm`, `none` (n from 1, nearest him); a free tank's spot pulled into taunt reach adds `reaper`, a walk detouring or held by a Soul Shriek cone ends `cone`, a phase two tank healer's walk held to heal ends `heal` |
| `lk.taunt` | per tank, DK, paladin | `reaper`, `back`, `spirit`, `add`, `emerge` with the unit, `none` |
| `lk.pickup` | per tank | the free tank's ghoul pickup: `dnd`, `clap`, `swipe`, or `grip`, `shield`, `throw`, `faerie` with the ghoul, `defense` with the member; `walk <rule>` into its reach; `none` |
| `lk.plague` | per bot | `walk <add>`, `delivered <add>`, `isolate`, a pile plague isolating: `far` (no run reaches the pile before the first tick), `stranded` (no walk found); `none` |
| `lk.cure` | per priest, paladin, shaman | `delivered`, `addtank`, `isolated`, `emergency` with the carrier, `totem`, `none` |
| `lk.enrage`, `lk.silence` | per hunter; per priest, paladin | the Shambling casting or holding an Enrage; the silenced member; `none` |
| `lk.trap` | per bot, heroic | `dodge`, `reach`, `hold` with the trap, `none` |
| `lk.boundary` | per melee DPS bot | `step` (inside its 3 yd) or `cone` with the fouling Shambling, `front` (in front of him), `none` |
| `lk.drag` | traced value | degrees the phase one layout has turned toward the winter clusters, `0` above 75% |
| `lk.defile` | the target | the listener's cast, with its 10 yd hazard circle |
| `lk.defilerun` | per bot | `run`, `clear`, `spread`, `prespread` (before a due cast), `puddle <defile>`, `none` |
| `lk.valkyr` | per bot | `dps`, `round`, `edge`, `stun`, `slow`, `inferno` with the Val'kyr, `none` |
| `lk.siphon` | free tank, heroic | the siphoner after each taunt, `none` |
| `lk.vile` | per bot | `soak`, `trap`, `sacrifice`, `none` |
| `lk.harvest` | per victim, normal | `warden`, `kick`, `heal`, `dispel`, `none` |
| `lk.bombdodge` | per bot, heroic Frostmourne | the leader's `safe`, `dodge`, `stuck`; `none` |
| `lk.target` | per bot | rule and unit: `skull`, `outro`, `valkyr`, `siphon`, `vile`, `warden`, `wicked`, `frostmourne`, `held`, `brake`, `winter`, `sphere`, `spirit`, `spiritbrake`, `leftover`, `walkback`, `boss`, `emerge`, `loose`, `add`, `frenzy`, `none` |
| `lk.defensive`, `lk.humancall` | per tank | the button, `idle`; the call to a human tank |

Change-only per bot; units are guid counters. Traces before plan decision 323 also carry `lk.focus`
and the `focus` stand and target.

`tools/botobs/bosses/the_lich_king.py`: `--phases`, `--tanks`, `--stands`, `--plague`, `--ghouls`,
`--adds`, `--shamblings`, `--leftovers`, `--shockwave`, `--redirects`, `--spirits`, `--shriek`,
`--infest`, `--traps`, `--winters`, `--valkyrs`, `--defile`, `--vile`, `--frostmourne`, `--targets`,
`--cheats`, `--guide`; `--summary` is the banner, `--shamblings`, `--shockwave`, `--spirits`,
`--shriek` and `--infest`. `--tanks` counts externals by their target's `lk.tank` role (the holder
split by a Soul Reaper on it), sums Beacon of Light time by role, and ends with each phase two
holder change and how long its spirits stayed on the new holder, then phase two's pickup: tank
deaths within 15 s of
its start, the tanks' damage taken and the tank healers' healing on them in its first 8 s, and the
tank healers holding their walk to heal, then per Soul Reaper takeover the taker's health at its
reaper taunt, its button, its death within 15 s and the tank healers' healing on it in the 5 s
before;
`--traps` names the walk each bot took in the 1.5 s before a fresh dodge, then the square moves
(bots making the same `square <n>` change within 1.5 s counted as one group's) and his `holder
<n>` ones;
`--ghouls` splits phase one ghoul snapshots by their victim's duty, times each ghoul from its first
snapshot to its first on the free tank or stand-in, and prints `lk.pickup`; `--defile` counts the
members within 5 yd of another at each landing by their duty 1.5 s before; `--adds` gives each open
Enrage every hunter's distance at the cast (counting those with every living one past 35 yd) and
each cover hunter's distance to its Shambling each second (median, share within 30 yd).
`--guide` judges each VG tactic off casts, auras and snapshots, not the probes ordering it, one line
each with its threshold: `enrage` (each Enrage cut short in its cast or hit by a stun cast inside
it after its last snapshot still casting, the Shambling alive past it, else Tranquilized or stunned
while it lasts; none open), `reaper
swap` (his target on the other tank within 3 s of every Soul Reaper with that tank alive and on
`lk.tank` 1 or 2), `reaper cover` (an external
on the victim from 1 s before the hit, two thirds), `infest cover` (a raid cooldown within 1.5 s of
half the phase one and two landings), `return cover` (every heroic return), `lust` (phase one, and
phase three once Sated ran out and its spirits died), `tanks` (no paladin holder beside another
tank), `healer split` (`lk.healer`'s tank healers half their healing on `lk.tank` tanks, its raid
healers half on everyone else), `soulstones` (none seen, by aura row or a death's auras, off the
tanks and healers), `ghouls` (half gone 1 s before the end), `add tank` (no death within 1 s of a
Shockwave hit past its victim), `holder adds` (no Shambling's victim going from the `lk.tank` free
tank to the holder between two phase one snapshots, unless the free tank died between them),
`winter adds` (every Shambling alive 1 s into the first winter on a `lk.tank` 1 or 2 victim in
each of its snapshots there, none alive into phase two), `valkyr split` (melee
and ranged each on one Val'kyr, not the same one while a call names another, through every wave),
`valkyr drops` (no death under Z 835 or past 60 yd in phase two), `valkyr drag` (him a median 10 yd
or less from the nearest living Val'kyr in phase two), `edge casters` (a Demonic Circle: Teleport or
Disengage by 3 s past every wave, waves being first sightings 20 s apart, judged only when ending
3 s before the pull's end with a warlock or hunter alive), `push` (no DPS bucket 0.5 s past 41%),
`edge walk` (him 25 yd or more off C at his first snapshot at 40%), `defile spread` (5
yd or more from the median living member to its nearest on the platform, the median over Defile
landings), `sacrifice` (a Divine Sacrifice in a phase three Vile Spirits wave), `side` (him a median
28 yd or more off C in phase three) and `nitro` (no Nitro Boosts outside a winter, a Necrotic Plague
or a Defile on the user). Then a line per plan decision, named by its number: `226 plague` (phase
one's first two fresh plagues landing on a Shambling or ghoul at their first removal, the later ones
on nobody, but one on the `lk.tank` free tank or stand-in at the cast on an add; a plague lands on
the member given the jump aura (70338/73785/73786/73787) within 0.25 s of the removal, else on the
carrier's nearest living add within 10 yd at the samples nearest it, since the core casts the jump
on every removal, reach or not, and traces log no aura on an add; it also counts the first two
landing on a member,
and judges one of them by the later rule when its carrier's nearest sample to the cast stood over
20 yd from every living add on the free tank or stand-in, or every living add while they hold none),
`323 dps` (of phase one DPS casts at him or an add, 90% at him), `227 p2 shield`
(a third of phase two Infest hits shielded), `228 redirects` (a Misdirection or Tricks window
opening, in every winter with a hunter or rogue alive, on a tank a Raging Spirit snapshot names as
its victim between 0.5 s before the window and its close), `231 inferno` (one or more Infernos,
each warlock once, in waves 1-3), `232 spurs` (no second winter death whose rewind ends in
Remorseless Winter), `233a frenzy` (a tank button from 1 s before to 5 s after every heroic
Frenzy on a tank), `233b burst` (no Ice Burst hit on anyone but the sphere's snapshot victim),
`233c shriek` (no phase two Soul Shriek hit past its victim), `233d harvest` (a third of the
living members shielded at each heroic Harvest Souls
cast), `233e fm cover` (a raid cooldown round every landing 6.25 s after it), `347 reach` (melee DPS
within 8 yd of him a median 3 s or less after his first snapshot with a victim), `348 front` (10%
or less of phase one melee DPS samples within 10 yd of him, his victim left out, within 60° of his
facing or in a Shambling's 3 yd boundary or 22 yd, 60° cone while it has another victim), `349
channels` (no phase one Blizzard, Hurricane, Volley, Mind Sear or Rain of Fire), `350a facing` (no
Shockwave hit past the free tank, a member in its held Shamblings' cones in 5% of their phase one
samples or less, `addtank reach` ones counted apart), `350b back` (75% of ranged and healer trap
dodges inside a square 8 s after, still on a `square` stand), `351 winter` (90% of the
living members past 45 yd from C 5.5 s after his first Remorseless Winter cast), `371 squares` (75%
of living ranged and healer phase one samples inside the square their `lk.stand` names, any square
without one, `cover` or `focus` walks left out), `371 his` (75% of his phase one samples inside the
square the holder's `holder <n>` names), `371 traps` (no heroic phase one Shadow Trap hit
on a member; it counts the group and his square moves too), `372 ghouls` (75% of phase one ghoul
samples on the free tank or stand-in) and `373 plague` (25% or less of phase one plagues ending on
nobody, listed by end: ghoul, Shambling, member, lost, or open when never removed or unsampled);
squares turn with `lk.drag`. Besides the probes
it counts plague ticks, Enrage and Frenzy casts, Tranquilizing Shot, trap, Defile and bomb hits,
and Spirit Burst hits by source;
`--shamblings` reads each Shambling's victim off the snapshots (time on tanks, other members and
anything else), the DPS `lk.target` sent to it (`frenzy`, `focus`) and its last snapshot (`gone`
before the pull's end), counts the Shamblings whose first victim comes with an earlier one's last
snapshot at or after it, prints `lk.addbrake`, and counts non-tank casts aimed at Shamblings and
ghouls;
`--leftovers` gives each Shambling alive into the first winter its first sighting and his health
then, its first-winter snapshots on a tank and on anyone else, and whether it lived into phase two
(`winter adds` too counts one first seen after the winter starts: it came with the crossing);
`--shockwave` places each cast's victim and every other member hit off the snapshots (inside the 2
yd boundary or in the cone, dead within 1 s), sums those hits by the victim's `lk.tank` duty
at the landing (cone hits split at 8 yd), sorts the free tank's casts by how far the Shambling's
facing turned off the line from it to the 137° shard (45° and 90° bands), counts those landing
more than 8 yd off it, bands those with the Shambling within 10 yd of him by the turn off the line
from it to AT with their hits past it and deaths, and counts `lk.boundary` steps by rule and
`lk.stand` `addtank fetch` walks and the free tank's stand moves, issued and refused while its last
one ran;
`--plague` ends listing each phase one plague that missed 226 (its kind, end, nearest unit in
reach); `--redirects` reads Misdirection's proc (its recipient the hunter's last Misdirection
target) and the Tricks of the Trade buff as windows, counts them by recipient (`holder` off
`lk.tank`), and lists each turn of him, a Shambling or a Raging Spirit onto a window's recipient
from 0.5 s before it opens to 1.5 s after it closes;
`--spirits` reads each Raging Spirit's victim off the snapshots (time until a tank held it and until
`lk.target` first handed it to a DPS bot, each time it left a live tank and for whom), splits the
deaths to spirits by where the spirit stood with its tanks, gives each winter's spirit tank bots
their healing and nearest living healer, and prints `lk.spiritbrake` and `lk.spiritwait`; `--shriek`
places each Soul Shriek off the snapshots, per phase the casts that hit past the spirit's victim,
the members hit and those dead within 1 s, and in phase two the median spot of the spirit and its
victim; `--infest` reads each cast's aura rows: members hit, those with Power Word: Shield at the
hit (or a shield absorb on its stamp, since the hit's own removal comes first), those with
Anti-Magic Shell or Shadow Ward at the landing, hit or not (Anti-Magic Shell keeps the aura off),
how long each held it before a heal past 90% cleared it, deaths with it on, and the living healers'
mana at the cast, folding the casts everyone cleared into one line, then the `lk.infest` windows by
value and the shields cast on members inside them. The banner names silent keys only for the
phases the pull reached, spares `lk.trap`, `lk.siphon` and `lk.bombdodge` off heroic and
`lk.harvest` on it, and never names the unused `IccInstanceState` keys `lk.winterinbound`,
`lk.mtinbound`, `lk.rangedinbound`, `lk.sharedslot`.
