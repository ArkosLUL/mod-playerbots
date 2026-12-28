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
| Quake 72262 | 62.5 s after he reaches C: 1.5 s cast; the ring shatters 5 s after it lands, and he turns aggressive 5.25 s after | back onto the platform before the shatter | from the cast, everyone past 40 yd walks, forced, interrupting, to 38 yd on its bearing and holds until he turns aggressive; the free tank with spirits to `aside` |
| Soul Reaper 69409/73797/73798/73799 | after each Quake 40 s, then 30.5 s (1 s retry out of melee); instant on his victim: 50% weapon damage, 50k/60k/60k/70k shadow 5 s later, then +100% haste on him for 5 s (69410) | VG: an outside cooldown and the tank's own on each, the tanks taking turns | the free tank taunts at once; phase two: a save only where the strike, the delayed hit or a hasted swing would kill; phase three: the victim's button and one external, both kept for it, and no taunt while the free tank takes Vile Spirits |
| Defile 72762, puddle 38757 | after each Quake 38 s, then 32.5 s (1 s retry), kept 4 s (10-man) or 5 s (25-man) off a Val'kyr summon; heroic: at once on the return from Frostmourne. 2 s cast at a random player within 100 yd in sight whom no Val'kyr has searched or carries. The puddle lands where the target stands at cast end and ticks every 1 s for 45 s on everyone within 10 × its scale (2D, not vehicle riders or Harvest Soul victims): 72754/73708/73709/73710 deal 3k/5k/6.5k/10k shadow × scale, and each hit adds 72756/74162/74163/74164, +10%/+5%/+10%/+5% scale | spread before it; the target runs out of the raid with Nitro Boosts; never stand in one | the target runs 12 yd off the stack, from 43% toward C, others within 13 yd of where it lands step away; all spread only from a target that does not run; everyone keeps 10 × scale + 2 yd off a puddle; walks never cross one |
| Summon Val'kyr 69037 (25-man 74361) | after the first Quake 20 s, then 45 s; one (10-man) or three (25-man) 15 yd up by him. Each charges a random player 2.5 s later, not a tank, a searched or carried player or the Defile target, and carries it to the drop trigger nearest the grab at 5.6 yd/s (normal 4.9; 3 slowed); Wings of the Damned 74352 floors slows at 50%. Stun lands, root doesn't, taunt not while carrying. Normal: drops it there to its death and despawns. Heroic: at 50% drops it where it is, flies 5-15 yd off C at Z 855-859, turns tauntable and casts Life Siphon 73488/73782/73783/73784 (2 s, every 2.5 s) on its last taunter, else a random non-tank, healing 10× | him in the centre, the raid stacked tight behind him; kill it (heroic: to 50%) before the edge, stuns and slows; heroic: kill siphoners before the next grab; VG: melee on the first, ranged on the second, all on the third; drag him to them to cleave; warlocks and hunters at the edge, back with Demonic Circle: Teleport or Disengage; near 40% ignore them and push him; AG: reach 40% with none up, as one still carrying then flies past its drop point | the raid packed at one spot for the grabs, so all three fly to one drop spot; every DPS on one carrier until she lets go, one with a healer first, then the next, but no wave grabbed after 41%, area spells while three fly within 8 yd; he, the tanks and melee follow her, ranged and healers stand, a ranged walks once she is 38 yd off; a stun rotation over the raid's kits, Inferno as a backup in waves 1-3, one slow; melee walk round a puddle; heroic: the free tank taunts siphoners, nobody shoots them |
| Vile Spirits 70498 (37799) | after the second Quake 20 s, then 30 s (heroic: delayed 52.5 s by Harvest Souls); 0.5 s cast, 10 (25-man) or 8 (10-man) spirits within 13 yd of him, 13 yd up. They wander 15 s, then each chases a random player, descending; a player within 5 yd (search 70534 takes players only, no pet or Army of the Dead ghoul) sets off Spirit Burst 70503/73806/73807/73808: 18.8-21.2k/23.6-26.4k/28.3-31.7k/35.1-36.9k shadow within 5 yd. Stun and snare land | the raid runs to the far side; a tank with cooldowns, Divine Shield or Dispersion pops them; Frost Trap between; VG: stuns, knockbacks and Army of the Dead on them; Divine Sacrifice when one reaches the raid | the holder drags him to the other side spot and the raid follows; the free tank stands between, walks into each and taunts those flying past; hunters trap; a paladin casts Divine Sacrifice |
| Harvest Soul, normal, 68980/74325 | after the second Quake 14 s, then 75 s (10 s retry); instant on a random non-tank within 55 yd in sight: 6 s stun, 7.5k/15k shadow per s. At 6.25 s the victim enters Frostmourne, the 40 yd round F (495.71, -2523.76, 1049.95). Terenas 36823 at half health (Light's Favor 69382: 5k per s, damage up by his health %) fights the Spirit Warden 36824 (taunt-immune, interruptible; Soul Rip 69397, an 8 s magic channel on its victim, 5k × tick number, 12-15 s then 23-27 s; Dark Hunger 69383 heals it for half its damage). The warden's death sends the victim back (Restore Soul 72595). At 60 s, or with Terenas dead, Destroy Soul 74086 kills the victim and gives him Harvested Soul 72679/74318 (+100%/+200% damage, 15 s) | heal the victim through the drain; inside, DPS kill the warden and kick Soul Rip, healers keep Terenas up and dispel it | priests shield before it, two raid healers and one outside cooldown stay on the victim; inside, DPS kill the warden and stop Soul Rip, healers dispel it, fill Terenas up and hit the warden |
| Harvest Souls, heroic, 73654/74296/74297 | after the second Quake 14 s, then 100-110 s: the whole raid stunned 6 s for 2.5k/4k shadow per s (the aura has no duration and ends with his channel), then sent 2-20 yd off F at 6.25 s, taking 2k per s inside (73655). He stays passive until 1 s after the return; until then only attackers within 40 yd of F damage him, so the raid's DoTs on him tick in full (AG: he takes 99% less). Terenas 39217 (immune) channels Restore Souls 73650 for 40 s from 8 s. Spirit Bombs 39189: one a second within 25 yd of F, every 2 s one (25-man three) above a random player, all 30 yd up; the blast comes 1.5 s + height / 3.9 yd/s later (± 0.3 s), 9.5 s after it appears, on whoever stands within 10 yd, no combat reach added (73804/73805: 18.8-21.2k/23.6-26.4k). 23 Wicked Spirits 39190 hang at Z 1069.6; one wakes every 3 s from 9 s, 13 in all, and chases a random player to Spirit Burst within 5 yd; immune to taunt, stun and snare. At the return each member who went in and is dead at that moment, whenever it died, gives him Harvested Soul 74319/74320 (+100%/+500%, 15 s); one raised inside before it doesn't count, nor one that died in the 6 s of the cast | group up and move together off the bombs; ranged kill the Wicked Spirits early; nobody dead at the return; spread at once on the return for Defile; VG: Divine Sacrifice on the return; AG: shields before the cast, a raid cooldown inside | priest bots shield before each cast; a raid cooldown on the landing; the raid stacks on one leader who steps off falling bombs, reach held; the dead are raised inside; ranged kill the woken spirit nearest the group within 30 yd; Defile handling and a raid cooldown on the return |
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
(49-62) only while the platform is whole, the spurs at 46 otherwise, Frostmourne spots within 28 yd
of F. Every sweep refuses a point off those floors or, once the bot's own spot reads
the gameobject floor, more than 2 yd off its Z. On their phase's placed floor (shards shut in phase
one), navprobe settles the ring's stops, each with 5 yd to its four sides, and the spurs (3×3, 1 yd)
on 840.857, each outer stop in sight of its middle one, the spurs of C. Walks are straight lines at
the floor's Z (`exact_waypoint`), arrival judged in 2D, since the path search refuses off-mesh
spots. A blocked sweep (trap dodge, trap reach, plague walk) waits 1 s before the next. Frostmourne
is judged in 2D: its creatures hang up to 20 yd above the floor.

| Stand | θ, r | Who |
|---|---|---|
| outer stops | O1 (139, 33), O2 (106, 32), O3 (77, 30), O4 (47, 31), O5 (15, 33), O6 (345, 30), O7 (313, 32), O8 (284, 32), O9 (264, 43) | him, the holder and the melee (`holder <n>`). The holder backs 7 yd past the place on the line from him (Ring walk) until he is 2.5 yd from it, again once he is 4.5 off: he chases only past 8.3 yd and stops 7.5 yd short, so a holder at the place would leave him short of it. Then it stands 3 yd from him toward the inner place, so his Shamblings spawn on the pile's side and the melee stand behind him. Its trap dodge first takes a spot no nearer the inner place than its own less 3 yd (one at 25H on `6bfeb8f2b` took him 14 yd from the free tank's Shamblings). (180, 30) during the intro, in taunt range of his stop |
| middle stops | M1 (175, 38), M2 (150, 27), M3 (114, 22), M4 (70, 18), M5 (22, 20), M6 (337, 19), M7 (289, 19), M8 (250, 24), M9 (239, 32) | ranged and healers (`middle <n>`), each on its own seat of a spiral round the place for the whole pull, all within 4.2 yd of it. While he engages (the intro, then up to 10 s until his victim is a tank), with the place within 12 yd of his intro stop (465.07, -2123.47), at M2 (`engage`): his first victim within reach of the stop dies at 0:00 (the healers' paladin in 26 of 30 25N and 17 of 30 25H pulls on `69c58383e`, healers 6.6 yd off) |
| inner stops | I1 (147, 16), I2 (75, 8), I3 (26, 14), I4 (344, 15), I5 (302, 16), I6 (272, 19), I7 (250, 24), I8 (239, 32), I9 (234, 42), I10 (230, 50) | the free tank and its Shamblings, near enough to both camps that a carrier reaches them before the first tick. It stands on `away`, the bearing from the place away from both camps: 4 yd past the place, or with Shamblings held at it (within 8 yd, or past it along `away` by up to 14 yd and 8 yd to the side; 2 yd more once it faces them, since that spot walks them on) 4 yd past the one foremost along `away` on the line from their centre, on the floor, so every Shockwave points off both camps (`addtank face`), re-latched once that spot moves 0.5 yd while its Shambling faces over 15° off `away`, else 2 yd. That spot over 5 yd off the place: instead the one within 5 yd of it, on the floor and clear of traps, 1.5 yd off each held Shambling, whose cones catch the fewest members and camp places, then facing them most nearly along `away`, kept while they catch nobody; with its taunt's Shambling, else the nearest emerging one, past 27 yd, within 27 yd of it, unless it holds one and that walk passes 35 yd (`addtank reach`, walked forced and never rested): holding none, 27 yd from it toward its stand; else, of that spot and those 27 and 21 yd from it every 15°, on the floor and 7 yd off traps, the one putting the fewest members in its held Shamblings' 22 yd, 60° cones or 3.5 yd boundary (each turning to it from where it walks, and chasing it to 3 yd short), then with every one facing within 20° of `away`, then the shortest walk, kept while those cones stay empty (at 25H on `6bfeb8f2b` one waiting there killed a priest 6 yd off its Shambling); else, with its own Shambling over 8 yd off and no other of its own within 8 yd (walking off one drags its cone over the raid), 2.5 yd past that one along `away` (within 10 yd of him, toward the inner place, so its cone doesn't cross the melee behind him) while that spot stays within 27 yd of the taunt's Shambling, latched until within 5 yd of it and it isn't stunned or rooted, then back with it (`addtank fetch`); a trap fouling its spot re-latches it within 27 yd of that Shambling, else anywhere clear, retried each second; while a Shambling is on it, its trap dodge and re-latch first take a spot within 20° of `away` from that Shambling, and a re-latch spot past 30° off it is retried each second |
| ring places | up to 18 yd round the group's own stop or its next two | a group a trap fouls, laid by the rules under Phase one: the ring walk. They start at O1, M1, I1 |
| cover | own seat, else 16, 20, 24 or 27 yd from a Shambling on the seat's bearing, up to 60° off | phase one: the hunter bot nearest each Shambling, kept while both live. It keeps its seat while 12-30 yd from it, 7 yd off traps and outside every Shambling's 3.5 yd and, within 22 yd, 70° of its victim; else the nearest such spot to the seat (`cover`), within 15 yd of it |
| winter groups 1-3 | 0, 25.5, -25.5 from the winter's side; r 54 | everyone but the spirit tanks, on a 0.8 yd spiral within 3 yd of the group's centre: 1 the middle, 2 past the free tank's gap, 3 past the holder's. Healers and ranged split evenly, the first tank healers in 1, then 2; melee and other tanks in 1 |
| second winter's pile | 11.5 from the winter's side, on the half away from phase three's first side; r 57 (46 ring down) | both spirit tanks and all their spirits, tanks 4 yd past them, facing out; the group across from it at 20.5, not 25.5 |
| winter gaps, first winter | 12.75, -12.75 from the winter's side | a spirit tank, in the same gap all winter (alone, the last tank keeps its own): the free tank at 12.75, in the first winter in the gap its way out sweeps fewer raiders to: its pile at r 57, 12 yd from both groups, itself 4 yd past the outermost unit it holds there (62 with none), facing it out. Melee DPS 3 yd inward of a held spirit or leftover, further (to 0.5 yd inside their reach) until 4 yd off every Shambling, laid anew once that spot moves 1 yd |
| winter side | 0, or every 15° on to 120 and 240 | `lk.winterdeg`. First: the nearest to the outer place's bearing with floor over ±30° at r 46 and 54 and at r 62 in both gaps, picked within 22 s of 70%, laid anew as the outer group steps until somebody sets off (navprobe: none at r 54 from 160 to 195, at 57 from 160 to 200). Second, picked as it starts: the fewest places, at 46 and 54 yd over ±30°, within 5 yd of a puddle, then the least cost of the way out, per raider but the tanks: its yards inside 45, and 2 for each within 1.5 yd of a puddle; left in its first second only for one with fewer or 5 yd less. Any but 0 needs the floor to read at 46 yd over the whole ±30° |
| sphere step | own bearing ± 3-20°, own r held to 50-61 | an Ice Sphere's target once it is within 10 yd, ring standing: the nearest spot 11 yd off every other member, latched while that sphere chases it. Only a side group has one, on its far side |
| spurs | stand's bearing, 46 | every winter stand while the ring is down or the floor gone |
| Quake hold | own bearing, 38 | the second winter: anyone past 40 yd, a tank with spirits on it later (Winters) |
| aside | the winter's side ± 80°, 38 | from the first Quake's cast, for 15.5 s at most: the free tank with every Raging Spirit, until each has shrieked; with only a Shambling, until phase two. With one still to take past 27 yd, that far from it, 28-40 yd out. First Quake: on its gap's side, pulled to 36 yd from K2, as healers there reach 41.5. Second: on the pile's half, in phase three at most 30 yd from the stack |
| phase two | camp K2 (240, 8), him 5 yd north of it at (278, 7); a puddle on it: (300, 12), then (150, 12) | about him: the holder (0, 3), the free tank (20, 4), while a Raging Spirit or Shambling lives on the leftover spot: B beside him at (90, 5), else (-90, 5), the tank 2.5 yd past the leftovers within 8 yd of B and not on its stack side (none: B) on the line from the stack centre through their centroid, so Soul Shriek points off the stack and the holder, the holder there too while one is on it and another tank, bot or player, can act, the rest on 19 nodes 1 yd apart within 2 yd of K2, melee nearest him, hunters on 7 round (173, 9) |
| drag | called carrier's bearing, up to 32 | him, the tanks and melee while a Val'kyr carries: the phase two set turned to point 0° at it, him at most 34 yd from the camp so healers there reach his tank |
| circle | (281, 30), with the camp at (150, 12) (125, 30) | a warlock dealer laying its Demonic Circle, on the walk in and in a calm |
| edge | 345, 34 | him from 43% to 40%, once no Val'kyr lives (**user call**, 440): the phase two set turned to 345°, its camp at (345, 29) kept through a carry |
| edge casters | called carrier's bearing, 36, 10° apart | warlock and hunter DPS once she is over 38 yd from them, until another is called; other ranged step to 10 yd inside their reach of her |
| ledge | carrier's bearing, up to 43 | a chaser out of reach of a carrier past the broken ring |
| Defile spread | 37 spots 8 yd apart within 24 yd of the stack centre, 5 yd or more off the holder and free tank spots; ranged and healers in a carry and at the middle camp: the same round the camp | only for a target that does not run: one each, dealt once per cast, melee nearest him then the rest, by guid, at the middle camp nearest the camp; 14 yd or more off the landing; a DPS bot in reach of the called carrier takes its spot pulled into that reach (ranged 27 yd, melee its reach less 1) |
| phase three | east (270, 32), west (90, 32) | the phase two set, its nodes 2 yd apart within 4 yd, rotated so 0° points out along the side: spots 23-36 yd from C, up to 44 after a puddle slide. The first side is the one on the second winter's half, east for 0. A leftover spirit on phase two's spot beside him. In a Vile Spirits wave without a living second tank the nodes stand 6 yd apart, three rings (`loose`) |
| middle camp | his side's bearing, 5 yd; after a crossing 16; 8 yd aside | ranged and healers in phase three from the first return from his sword on, so never on normal, 19 nodes 2 yd apart; the nearer of the two asides, the other when a puddle fouls it, else slid up to 12 yd |
| soak spot | 22, 25 or 20 yd from the stack toward the old side, up to 30° off round a puddle | the free tank, a player as the other tank too; Frost Trap at the midpoint |

Ground stands latch (park 1 yd, walk back past 2.5), latching again once what they hang off moves 2 yd; one
unparked for 15 s lets go for 3 s. A stand walk re-aims mid-walk once its spot moves over 0.5 yd. A puddle
fouling him, the holder spot or K2 moves phase two's set to the next camp clear of it, else slides it, or
phase three's, up to 20 yd within 40 yd of C, and back once the spot clears; one fouling B takes the other
side, one fouling the leftover spot slides it up to 4 yd.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under
`Jobs/`, the order of the walks in `State/LichKingTick.cpp`, the vetoes in `LichKingDefinition.cpp` and
`Classes/LichKingMultipliers.cpp`. **User call** marks a choice only the user changes; a number after it
is the plan decision a `--guide` line is named by.

Two `RaidInstanceState`s, `LkState` and `LateState`, each scan every 200 ms and rerun their duties
every 250 ms. Per bot one walk wins, highest first: quake, trap, plague, boundary, trap reach, stand;
late: Defile, Vile Spirits, the chase round a puddle, stack. The boundary step and trap reach go on the
stand row, since they dodge nothing. A move waits out one booked at its priority; only a trap walk
replaces any booked move. A query reads a state as missing 1 s after its last scan.

### Tanks

- **Roles** (`lk.tank`): a tank that isn't a paladin holds him, a paladin only with no other tank free:
  its stuns and Holy Wrath suit the adds (VG). The next bot tank by guid is the free tank. In phase one a
  free tank with a Shambling on it takes him where it stands when the holder dies; the first holder, up
  again, takes him back from 70% health and the Shamblings stay. A human tank's spirit is never taunted
  off it.
- **Soul Reaper swap**: the free tank, unless on Vile Spirits, taunts on every one and the roles flip, since it hits his current
  target. The swap taunt ranks above the Defile run (two takers on a run came past the 3 s) and is
  instant, off the global cooldown and moves nobody. The taker keeps its taunt from 8 s before a due
  one and stands within 25 yd of him: 4 of 6 missed swaps were takers past the 30 yd range after a
  Defile run or a drag walk, the other 2 a resisted Hand of Reckoning.
- **Forms**: tanks take Defensive Stance or bear form from the intro, above the class stance node, which
  the raid rows outrank. Without it his hits took 53-72k of a warrior's 58.7k (41-45k with it) and it was
  dead in 6 of 10 pulls.
- **Area taunts** never with him in reach: 22 of 23 Challenging Shouts and Roars took him too. The
  holder's area damage is held near a Shambling it may pull: 20 turned onto it after a Thunder Clap,
  Swipe or Shockwave.
- **Buttons** in the winters: Anti-Magic Shell only on Soul Reaper, as Plague Siphon is physical.
  The sheet's Hand of Salvation and Divine Protection pairs are the tank's own button or threat, so they
  are skipped.
- **Externals** (`lk.external`), winters: one per Soul Reaper victim, else per holder
  under 60%. Pain Suppression and Guardian Spirit wait for Soul Reaper from the first winter on: healers
  spent them 25-150 s before the first one, inside their 3 min cooldown. Hand of Sacrifice stays free.
- **In Soul Reaper's haste** (433's pick 9), phases one and two, his tank presses its strongest damage cut at once, and one outside cooldown, Pain
  Suppression first, follows when no cut of its own runs or is ready. Not after a lost Harvest: his swings, 47k to 154k there,
  killed a tank in 14 of 16 even with that rule (25N), the button mostly spent before.
- **No damage dealer tanks** a Shambling, a Raging Spirit, the swap or a siphoner: their swings kill one,
  and Life Siphon heals the Val'kyr 10x whoever it hits.

### Predicted hits

User calls (413, 414; 443 for phase three): healers cast ahead of the hit, all of them answer a hit that would kill a tank, and
saves come one at a time and for a reason. Before, his tank died in phase one in 7 and 6 of 30 25H pulls,
13 of 19 deaths to two of his hits in a row, with a heal under way at 43% of his hits; 105 of 400 saves
went on top of another; and a dead tank's loose Shamblings killed 41 of phase one's 82. In phase two his
tank was dead with two thirds of the raid up in 12 of 28 pulls. The shared part is
[predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh);
`LichKingPredict` adds the hits.

- The 40% floor is the lowest that asks for a heal at the first hit of every such death; 35% misses one
  of seven. Each attacker counts for one swing: a second one asks at 98% of his swings.
- A paladin with its Beacon on the tank casts on an Infested member or the lowest other tank instead.
- Discipline priests heal ahead only once every other healer does (user call, 424): one spent 26% of its
  time on it and cast 19.7 Power Word: Shields a minute, 25.8 before.
- Shockwave is forecast too, for its victim and any tank in its cone: only 30% of its hits of 30% of a
  tank's health or more met a cast heal. About half of the forecast ones hit nobody.
- In phase two the healers not healing ahead answer spikes only: Infest comes first for them. Soul
  Reaper's delayed hit takes a median 44k and up to 84k at 25H, so a save goes only where one would kill.
- Soul Reaper's strike is forecast for his victim by the clock (30.5 s after the last, never early, a median 0.3 s late, 3.1 at p95),
  as nothing announces it. Unforecast, it killed 36 tanks in 90 pulls at 25H with the raid up, a median 54k, half of them with a swing
  0.6 s or less before, nearly all with an outside cooldown ready. A strike that kills leaves no aura, so
  his tank's death from 0.5 s before to 4 s after the due time restarts the clock, or the next tank would be saved from a hit that isn't coming.
- A healer on a Shadow Trap or Defile run lets the walk win, or it would drop the heal every tick. A
  plague carrier gives only instants, so its walk goes on.
- Nothing but a save presses a save spell (`save hold`), except the last resort under 25%.
- **Phase three books saves by moment** (user call, 472): 1.5 s before Soul Reaper's strike on his victim, its haste on whoever he hits then, a landing of
  three or more Vile Spirits on the soaker, and any tank under 25%. One strong button each (a cut or health of 30% or more, no Anti-Magic Shell): the tank's
  own that is ready again soonest, else Hand of Sacrifice, Pain Suppression, Guardian Spirit, Divine Sacrifice, else a weak own one. One that still runs
  1.5 s past the moment counts, looked at again for the strike until it lands. Both rows sit above every walk of the phase, and a cast that outlasts the 0.8 s a booking waits is broken off. Only bots' buttons are planned; a human tank is called 2.5 s ahead. Tank healers and the free one heal a holder under 60%
  first in the 5 s before a strike: under half health a button saves nobody (4 of 4 died with one, 25H `fa6d0178e`), from half up 1 of 18 died with one, 5 of
  34 without.
- **Phase three's heals and spike answers** are phase two's. The forecast adds the Spirit Bursts due on a tank (25N a median 11.7k, up to 20.2k): the spirit
  the soaker walks into and the woken ones chasing a tank, which close at about 4 yd/s and burst at 5. Harvest Soul's
  victim and its two healers are left out. No healer is held for a tank: one with a crossing or puddle walk due gives
  instants only, one casting ahead inside a puddle's reach breaks off. So a cast heal at about half of his hits is the
  most to expect at 25N: a third land with no tank healer standing.

### Phase one: the ring walk

User call (386), after RG: round the ring from the stairs, in three groups: him, the holder and the melee outside, ranged and
healers in the middle, the free tank with the Shamblings inside, every Shambling faced away from both camps. Standing in squares by the
stairs had a member in a held Shambling's cone in 26% of its samples, 210 Shockwave deaths at 25H and 81
trap hits from melee crossing traps.

- **Each group steps for itself** (user call, 447), as a Shadow Trap lands within 10.5 yd of its own place; off heroic,
  with no traps, nobody steps. All three stepping for any trap cost a raider 10 walks and 149 yd a pull at 25H; replayed
  over 30 pulls of `94dc0dac7` it is 7 and 84. About 7 of 11 traps a pull fall on the middle and must move it. The walk on his health,
  to an end place at 240°, went with it, and the warlocks' circle there.
- **The next place** is the fewest raider yards away: heads times (7 + yards), plus 25 for each raider the held
  Shamblings' fronts sweep on their turn. It keeps 10.5 yd off every trap, 7.5 yd off a shard, floor there and 4 yd
  further out, sight of the other two places, and r 30 or more outside, 20 in the middle, 8 inside, so the winter catches nobody.
  - Middle to outer 10-30 yd, middle to inner 11-28, outer to inner 17-25: ranged reach him at 36.5 and a Shambling at 35 from a
    seat up to 4.2 yd out; closer puts melee in the Shamblings' fronts.
  - None fits: the other groups step too, then the upper limits + 4, then the nearest clear spot within 14 yd of its stop.
  - Each group kept to its drawn stops saves 8 of 149 yd and puts a ranged out of his reach for 4.3 s a pull.
- **The inner place follows its Shamblings**, on each step and, from 1.5 s after one, when two raiders stand in their fronts:
  the free tank's 5 yd leash otherwise keeps it from turning them, 10-12 raiders in a front for 13 s. Middle to inner stays within 32 yd
  there, as healers reach the free tank at 41.5.
- **The holder backs up on a step** (user call, 390), facing him, so it blocks, parries and dodges: it ran
  82-85% of its walk with its back to him, taking 15.0k a second against 8.6k, and 24 of 37 25H main tank
  deaths came within 4 s of a step. A player backs up at 4.5 yd/s whatever its speed buffs. Its trap
  dodge stays a run.
- **Healers wait** on a step of his until he is at his new place, 8 s at most: healing on the holder halved in a
  step's first 2 s with 75-88% of them walking.
- **Engage seat**: ranged and healers open at M2. At their own seats his first swing killed the healers'
  paladin at 0:00 in 26 of 30 25N and 17 of 30 25H pulls. Melee open behind his stop, out of his reach
  (user call, 347): sent on his first victim they reached him 4-10 s late.
- **No channelled area spell** in phase one (user call, 349): the ghouls are plague fodder.
- **The way out** (447, after heroic kills on video, whose raids stand at their winter place by 70%): each third of ranged
  and healers sets off once its run to r 45 + 2 s outlasts the forecast time to 70%, his walk to C and the 2.5 s cast; melee and
  the holder at 70%. A free tank with a leftover goes ahead, its way's length / 7 yd/s before the forecast 70%, with one
  healer, by one waypoint round the raid (straight on once a trap lands within 6 yd of it).
  - The way costs its yards, 6 for each raider in a Shambling's front and 15 for each 2 yd with every healer over 38 yd away
    or every hunter over 34 from the Shamblings. Without that last price it led them behind the raid, 41-61 yd from the healers, and
    an Enrage no hunter reached killed it with one 85-95k blow: 4 of 30 pulls at 25H (`3a9b15526`), two of them then losing 9
    and 10 raiders to one Shockwave.
  - It can't simply leave with the raid: replayed on those pulls that puts 51 raider-seconds in the fronts, the priced way 11, as built then 18.
  - It never waits for a Shockwave first. One hit those standing where it started three times in 60 pulls (25H), 11 dead, but a wait
    of up to 6 s for one due within 8 s (`64e3d05fe`) only made it leave with the camp: they come 20.1-24.8 s apart, so the wait ended
    first and the cast fell on the walk. Dead to them in the first winter went from 5 to 19 at 25N and from 0 to 17 at 25H, 30 pulls each.

### Shamblings

- **DPS stay on him** all phase one (user call, 323); the plagues kill the Shamblings and the free tank
  keeps a leftover through the first winter. Focus fire took a median 60-86 s a Shambling against 60 s
  between summons, so three to six stood, and he never left 71-73%. The old hold at 72% until they died
  is dropped with it. Heroic melee still kill a Frenzied one, since Frenzy lasts 10 min.
- **Ranged help** (`lk.help`, user call, 403) from 20 s before the third is due, on the weakest at 50% or
  less: three kill about three times as fast as two. It stops when it would push his 70% past the next
  summon. Every ranged bot on each one from 35% was replayed: 14 s later, and 14 of 25 pulls past the
  fourth.
- **Every plague kills adds**, so what counts is how long it sits on a Shambling: on a ghoul beside them
  it wasted 25-35% of their lives. So a DPS death knight, unholy first, keeps the ghouls by him in the
  melee, off the plague's way. Taunt needs Defensive Stance and Growl bear form, so no warrior or druid
  does it, a paladin only with no death knight and one tank player.
- **Taking an emerge**: a Shambling emerges onto its top threat, healing included, so the free tank's
  taunt lands in the last 1.5 s of the 5 s emerge and its pick goes there too: a taunt keeps only matched
  threat once its 3 s aura fades. It spares ghouls its taunt from 55.5 s to 63 s after the last summon, as
  15 of 59 second ones came right after a ghoul taunt whose 8 s cooldown outlasted the emerge.
- **The free tank keeps a fresh one** until it has held it in melee for 3 s: that one ranks above the lowest, unless the
  lowest is not firmly his. It comes 12-27 yd away and the taunt fades in 3 s: 0 of 56 hit in that time were lost, 8 of
  35 not hit, in 32 of which he was aiming at the old one. He throws at it as at a spirit (Winters), and
  `icc lich king throw hold` keeps his throws off everything else from 6 s before one stands up; half the late druids had
  just spent Faerie Fire.
- **Reach**: the free tank walks to 27 yd of a Shambling it must taunt, forced, at most 35 yd while it
  holds another, whose cone it would drag over the raid. At a cap of 12 yd all 12 longer heroic emerges
  went untaunted.
- **Nobody else's threat lands on an add**: warlocks' Seeds, hunters' Serpent Sting, healers' wands and
  Army of the Dead held Shamblings off the free tank. Healers target only him, which a holy paladin's
  Judgement of Light needs.
- **DPS start on one** only once its tank held it 3 s, and brake at 90% of the tank's threat until 80%: a
  Shambling one-shots a non-tank and DPS out-threat a fresh taunt within seconds.
- **No Distracting Shot** (user call), RG's way to pull one in: it one-shots the hunter, 33 of 56 casters
  dead within 12 s.
- **A dead free tank** gets no soulstone, battle res or stand-in (user call, 311).
- **Pickup spells** stay off cooldown all phase one: a paladin's Avenger's Shield, recast from 0:03, was
  down at 157 of 184 ghoul waves.

### Shockwave

It fires at its victim from wherever the Shambling stands, stunned or slowed on its walk in too, and takes
anyone within 2 yd of its centre at any angle.

- **Faced away** from both camps by the free tank's spot (`addtank face`), 4 yd past the foremost held
  Shambling and laid anew when it moves 0.5 yd: at 2.5 yd past and 2 yd it let the cone turn 30-41° onto
  the healers. It re-aims its walk even while one is booked, as a re-aim refused so carried it past its
  Shambling.
- **Fetched** when stunned or slowed far off: 15 casts more than 8 yd off the free tank killed 28. Within
  10 yd of him from the free tank's own side; outward from C the cone went through the melee behind him.
- **Melee keep 3 yd off its centre and out of its cone** (`lk.boundary`), in the winters too: reach parks a
  bot inside the boundary of a target that moves, and in front of one when a trap drops set-behind.
  Leaving the cone the turn is heading for matters, since the tank's walk outruns the adds' turn. The cone
  check reaches 22 yd, and a step with no spot round its pick sweeps round the bot itself, as 33 hits fell
  on melee held by a trap. A trap dodge prefers a spot no Shambling fouls.
- **One stun is kept** for a Shockwave cast on a move (`lk.stunkeep`, user call, 423), from a step, the way out
  or the Quake on for 8, 12 and 14 s: 4 and 6 of those killed 18 and 10 in 28 and 30 pulls. Melee DPS stand
  20-35 yd from the Shamblings, so the free tank is mostly the only melee in reach. Kept between the moves too,
  it stood unused 4 yd from Enrages that ran on: 1 in 11 at 25H against 1 in 60.
- **Shadowfury is kept for it too**, reaching 39.5 yd to a Shambling (its combat reach is 8): never by the warlock's rotation while one
  lives in phase one, a winter or on the way in, and from 34 s before the forecast 70% and on every move on an Enrage or a Frenzy only
  with nobody else: with every Frenzy barred the free tank died before phase two in 10 of 60 pulls, not 1 of 30.
  In 60 pulls at 25H (`7c35375cf`, `94687f26f`) all 13 stopped way-out casts drew a stun, and the 9 others, 34 dead,
  had none left: the rotation had spent four in five Shadowfuries. Those hit were at full health; the Shambling was not Enraged.
- **Within 5 yd of its place** (user call, 433): 4 yd past the foremost Shambling the spot crept off with them, up
  to 19 yd, and three pulls lost the free tank out of its healers' reach.
- **On the way out the free tank stands while its own Shambling's cone runs** (`gap shock`, user call, 471), 1.25 s, as his
  walk turns that cone over the raid beside him; never for one still to come. Trap, plague and boundary
  walks still win.

### Enrage and Frenzy

Two instant stuns on every Enrage cast at every size (a stun cancels the 1 s cast), called on the very scan
that sees it; Holy Wrath flies at 20 yd/s and comes late. A hunter is picked whatever its global cooldown,
kept 1.5 s past its shot, which flies meanwhile (15 of 68 took two shots), and never one inside its melee
range. A cover hunter keeps a seat 12-30 yd from each Shambling (user call): 13 of 29 open Enrages had every
living hunter 39-57 yd off. Anesthetic Poison needs weapon poisons bots don't manage.

### Necrotic Plague

- **To the pile** (user call, 308): every phase one plague goes to the Shamblings, first one without it, and
  is dispelled there before the first tick, on the camps' side of it. Kept out: letting it hop (five hops an
  add gave him 7-81 Plague Siphon stacks and killed 30 of 30 25H pulls in phase one), and only the first two
  to the pile.
- **The cure rule follows the core**, on live positions in the cure's own tick: a jump reaches 10 yd in 3D
  to a player, 10 yd from its combat reach to an add. The delivery spot keeps 4.5 yd clear of members; 7
  pile plagues had jumped onto one 0.5-1.1 yd off.
- **The free tank beside its Shambling is cured at once**, after phase one any tank with one on it: in the winters the cure waited for the tick, so the plague sat
  on the free tank a median 3.5 s instead of on the leftover, and one 10-stack tick of 1.28M killed it (25H, `3a9b15526`).
- **Isolate instead** when no walk reaches the pile before the first tick (`far`) or a trap blocks each one
  (`stranded`): 22 carriers stood still until the emergency cure jumped it onto a neighbour.
- **Class disease cures and Cleansing Totem wait all fight**: a carrier lands before the state tick lists it.

### Infest

- **Shields first** (`lk.infest`, user calls, 47, 227 and 233): every priest bot, shadow too, shields the
  lowest in health points before each hit, Harvest Soul and Harvest Souls included: the hit is flat, and at 25H it
  killed 354 in phase one with 0.6-3.2 members shielded. Anti-Magic Shell and Shadow Ward go on each too. From
  each Vile Spirits cast on, for 20 s, everybody too (user call, 433), a tank healer for the first 12 s only, a
  priest healing a Harvest Soul's victim not until its drain ends.
- **Heals over time next** (`lk.hot`, user call, 467): in the same window Rejuvenation, Renew and Riptide go on members
  with neither a shield nor a heal over time that outlasts the hit, one healer a member, those no priest can shield before it first, then
  the highest in health points, as the shields start from the lowest. At 25H 4.8 an Infest had neither, and it killed 1.75% of those against
  0.94 and 0.45% (12 or more alive, no tanks, falls left out). The limit, since heals ahead and shields come first: no tank gets one; tank
  healers stay out unless no other healer has such a spell; a healer named in `lk.healsahead`, at 25 the druid, gives them
  only while every tank in reach is above 85%; nobody under 25% mana or with a member in reach under half health. The holy priest
  alone can't pay for them: he ends phase two at 19% mana, the druid at 61%.
- **Raiders under 60% before the hit** (`lk.lift`, user call, 471): in the same window each, lowest first, gets one free healer: the one already on it, then one that
  stands, no tank healer, the nearest, never one that has no lift spell to cast right now. Power Word: Shield without Weakened Soul, else the class's heals that still land in time, a late one if none does. Tank healers and `lk.healsahead` only with
  every tank in reach above 85% and nothing planned. The other raid healers leave that member alone. It helps few: 29 in 30 pulls were under 60% as an Infest
  landed and 12 of them died (25H), of about 120 dead; the others stood mostly full and died to its ticks 6 to 15 s later.
- **One raid cooldown an Infest**, in turn (VG); the sheet's three paladins are one holy paladin here, so
  Anti-Magic Zone, Tranquility and, from phase two, Divine Hymn join the turn. Hymns stay out of the shield
  window and of any Infest up until the first winter ends. With 12 or more alive (25H) an Infest in a carry kills 0.4 with one and 1.0
  without, in the calm 0.1 and 0.2, but saving them for the carries (`842fb9a40`) gained nothing: 53% of those covered against 46, 0.54
  dead each against 0.53, and the calm's dead rose from 35 to 62 in 30 pulls. In 84 of the 87 uncovered ones no cooldown was ready.
- **The stop at 71%** (`lk.infeststop`, user call, 402): 26 of 77 phase one Infest deaths came in the 11 of
  261 casts within 6 s of his 70%, as the raid left for its winter places. It waits for Infest only, once a
  pull, 10 s at most, and never past the next summon.
- **Everybody full before a heroic Harvest Souls:** in the 8 s before it the raid and free healers fill every non-tank under 98%, those that walk
  anybody under 95%, with instants. The raid went in at 86 to 94% health (25H).
- **Group heals stay with the engine**, but Wild Growth and Circle of Healing wait out their cooldown before the landing and Chain Heal
  the last 2 s in which it would land too early (467), so all three heal the hit; not with a member in reach under half health. Single-target split heals raised the deaths per Infest from 1.3% to
  25.5% of those hit.

### Healers

Two on the tanks, one free, two on the raid, paladins and discipline priests on the tanks first (VG's
sheet; a pick in his strategy alone). In phase one each tank has its own (user call, 309). Beacon stays on
the holder (user call), and a paladin heals the free tank and Infested members through it: the class node
put it on the free tank for 2,419 s against the holder's 4,437.

At the change to phase two a tank healer holds its walk to the stack while its tank needs a heal: all
healers walked at once, healed the tanks 33k of 113k taken in 8 s, and 7 of 29 pulls lost a tank. Not in the
edge set, where they would wait near C for the second winter's run, and not round a Val'kyr wave, as one
grabbed off the stack starts near the edge.

Soulstones go on the main tank and two healers (a pick in his strategy alone), a paladin first, then a druid: Terenas' fight inside
the sword killed 10 of 10 restoration druids in 60 pulls at 25N and 3 of 15 healing priests. One who stays dead gives him Harvested
Soul as they are put back, and one who gets up in there does not; a shaman has Reincarnation.

### Shadow Traps, heroic

- Every distance keys on the **3 yd trigger, not the 10 yd throw** (user call, 371): at 11 yd four live traps
  left nowhere to stand. The places of the ring walk key on the throw.
- Walks starting outside 5 yd of a trap stay outside it, and nobody within 12 yd of one takes set-behind or
  rear-flank in phase one: most of 5,647 fresh dodges came right after a walk or such a step.
- The trap a step is for is **walked off towards the next place** (user call, 402): 734 of 2,373 walks set off
  over 60° off it to dodge first and arrived 0.8 s later.
- The **ice shards block sight**: 13 melee beside one had no sight of him and stood idle 11-21 s, unseen by
  healers, four dying. Dodges, reach, boundary and cover spots are taken in sight of him or the pick.

### Winters

User call (410), after AG: three tight groups 24 yd apart in both winters at every size, on the side nearest
him, in the first with the spirit tanks between them. Pain and Suffering takes everyone on its line, so
only the gaps between groups help; the 60° between the two clusters before bought nothing. No move ahead at
41.5%: phase two's stack is kept for the Val'kyrs.

- **The Shambling before the spirits** for the free tank: 142 died to Shamblings in 56 first winters, every
  one of which had been on a free tank by then on a spirit (106) or dead (29).
- **A spirit is taunted 2 s after its call** (user call, 433), 1 s before its 3 s root ends: taunted after it, its
  first swing killed a raider in 17 of 81 spirits at 25H and 29 of 119 at 25N. A taunt does nothing to one with
  an empty threat list, or on its top victim, so it waits for somebody else to lead it: 47 of the 59 untaunted
  first swings at 25H on `f31924e91` hit a tank that led it already.
- **No tank taunts a ghoul in a winter**: on `f31924e91` all 19 untaunted spirits of the first winter that swung at
  a raider had their tank's taunt spent on a ghoul, 4.5 s before to 1.8 s after they appeared.
- **A tank throws at its spirit** (`spirit throw`) until it is in melee reach. The taunt's 3 s end while a spirit
  walks in from 27 yd: 26 of 194 taunts with no hit behind them were lost, 1 of 120 with one. The throw hold (Shamblings)
  keeps the throw from 6 s before his next taunt, and while a spirit of his is not settled.
- **DPS start on a spirit** only after 3 s settled at its tank: 59 of 76 flips off a live tank went to ranged DPS
  already braked. A bot with no pick falls to `dps assist`, so the hold is a brake, not a missing pick.
- **Winter Misdirection** (`LichKingRedirects`, user call, 412): onto the tank of a fresh Shambling, then of
  each unsettled spirit, rooted ones included, as threat built during the root picks its first victim.
  Everywhere else the class redirects go only onto the holder while the caster's pick is him: they hand over
  the caster's threat on any unit, and turned him onto a melee 23 times in 30 pulls.
- **Healers in every group**, about 15 yd from the next tank: a spirit tank 44 yd from its nearest healer died
  in 17 of 24 pulls.
- **Spheres, first winter**: a guard a group, hunters first, and any ranged one within 18 yd of its target, 28 at 25H (user
  call): 26-27% burst with all guards alive. The target steps away from its group once the sphere is within
  10 yd.
- **Ranged hit the leftover** before the ghouls (user call, 402): they had no target for 59% of the winter.
- **Pets** (`lk.pet`, user call, 403) stay out of the storm, where 49 of 122 died for 0.27% of his health; no
  Mirror Image, which goes for him whatever its mage shot.
- **Reach is held** under a winter stand, so ranged picks stay within 30 yd: it would walk a bot into the
  storm. Nitro Boosts only on a walk that would cost 75% of the health; the second winter's are below.
- **One pile in the second winter** (user call, 470, for 410's two gaps): both tanks hold every spirit on one spot, so all melee and the spells of
  every group land on them. Ranged and healers keep their groups. Its cones pass every group by 65° or more and the melee by 98 with two to four spirits.
  Nobody shoots him before the Quake, for almost no damage. It judges the leftovers too: first after the return, melee on them until a Vile Spirit wakes.
- **Its sphere shooters**: two in the middle group, hunters first, else other ranged. Replayed over 336 spheres one lets 52% burst, two 7, two
  non-hunters 16, two in the side groups 20; the rest help only within 12 yd of a sphere's target. Up to the Quake two do hold: 4% burst (5 of 118, 25H).
- **Its last spheres**: every ranged bot shoots spheres first in the storm's last 8 s, and the stop for a sphere on the walk in (Phase two) holds here too.
  Before, 37 of the 66 alive at the Quake burst, as the raid walked into them with a sphere picked. Not built: standing 3 s first, as at the
  first Quake, which puts raiders into the Soul Shrieks (replayed).
- **Out before the storm lands**: its first tick comes 4.2 s after the cast, 38 yd from the camp. The raid breaks every cast and channel from the winter's
  start until the storm lands (`BreakForWinter`, from the raid's tick: a bot mid-cast skips its own), and all but the tanks press Nitro Boosts for any tick. Without boots
  5.1 s of running is 2 ticks. Waiting 28 yd out from 41% on would cost 12.7% of the damage on him with everybody there.
- **The second winter goes to his side, off the puddle** (user call, 433): always north, the last Defile, 20-30° off
  his bearing at 32-40 yd, lay on the places in 7 of 27 at 25N and killed 150 there, 21 or more in 6. Only
  puddles on the places rule a side out. One on the way counts as yards: ruled out too, it sent the raid a median 63° off its bearing at 25H, 40-53 yd,
  mostly through the middle. The ways are measured from each raider, as those from him led through a puddle in 2 of 29, 32 dead.
- **Whose spirit**: the nearest living spirit tank's, each spirit held counting 10 yd, a Shambling 40. Dealt by count
  alone it went to a tank 20-38 yd off with the other at 3-16, and the taunt's 3 s ended on the way.
- **The Quake**: the first one starts the walk in (Phase two). At the second everybody holds at 38 yd through its 5 s
  and the free tank takes every spirit aside, as at the first: brought in among the raid their Soul Shriek hit 307
  and killed 46 in 22 pulls at 25N, up to 40 s into phase three. Nearly every spirit shrieks from 0.3 s before to 3.1 s after that cast,
  then not for 10 s: walking in at once, the tanks turned the cones across the raid, 77 dead in 42 second winters at 25H. So the free
  tank stays put for 1.5 s while a bot tank has a spirit, his holder with one on it for 2.5 (`quake stay`), both inside before the ring breaks at 6.6.
  Bots wait for the second winter on the broken ring's
  spurs at 46 yd, inside the crack triggers; at 42 its first ticks killed 108.

### The floor

User call (405): no snap puts a bot back on the platform.

- **Floor gap**: while the platform is `DESTROYED` nobody on it gets a new walk, charge, Blink or Disengage.
  A walk ordered then is laid on what lies below and sinks its bot from the first step: 174 of 218, against
  none of 163 still waiting.
- **Broken ring**: reach walks, set-behind and charges to a unit past 44 yd of C or under the floor are held:
  their path aims at the unit, and 2,270 of 2,322 sinkings in 60 pulls were `reach melee` or `reach spell`.
- **A dropped bot falls and dies** (`lk.drop`, user call, 409) unless its own spell brings it back (463, Phase two): a bot has no game client to make its fall, so
  `MoveFall` does, and the script kills it below Z 700. Before, dropped bots hung in the air and walked back
  in. One landing on the rim wall slides on (`SlideOffRim`), and nobody resurrects it, its own Soulstone and
  Reincarnation included.

### Phase two

- **The walk in** (user call, 433), after every raid on video: at the Quake's cast the free tank takes all
  the Raging Spirits aside, the ones on him too, with a button, until each has shrieked once (12-15 s after the
  last), then brings them beside him. Everybody else stands and shoots for 3 s and walks straight to the stack.
  The ring breaks 6.6 s after the cast. Led in through the raid, the spirits' Soul Shriek and melee and the
  spheres cost 4.8 members a pull at 25H from 7 s before phase two to 20 s after it.
  - The free tank leaves at the cast: at 3.8 s it is still past the edge as the ring breaks.
    Its taunt and button outrank the Quake walk (`aside taunt`, `aside defensive`), which takes every tick until
    it arrives: on a 3 s one neither tank did anything else.
  - Ranged DPS shoot spheres first, and one within 25 yd stops anybody but a tank from 44 yd of C on, the ring's
    break. Stopping from 40 yd, and melee and healers from 12, left 53 bursts in 54 pulls at 25H: ranged walked
    4 yd toward spheres they had in reach, and a stop at 12 yd ended at 4-9.
  - `aside` lies off the raid's straight way in from the winter's side, (180, 38) crossed it.
- **The camp** (user call, 433) stands at one spot for all of phase two, since a Val'kyr flies to the drop spot
  nearest the grab (true of 1,527 of 1,531 flights): the ten lie 64-68 yd out at 15, 53, 80, 106, 125, 241, 267,
  295, 320 and 343°. A grab anywhere within 4.6 yd of (240, 8) goes to 267, 57 yd, so the pile keeps to 2 yd. At C
  behind him 15; 13% of waves flew on one line, the grabbed 7 yd apart; at (250, 10), 55 yd of flight, 77; 47%.
  (150, 8) gives 5.0 yd to spare and 58 of flight.
- **Stack** tight south of him, the holder north (WT, WH, IC). The free tank holds a leftover spirit or
  Shambling **beside him** (user call, 324), itself past it on the line out from the stack, so the stack's
  cleave takes it and Soul Shriek, cast at the tank, points off the stack. 16 yd north, the spot before, left
  spirit melee and Soul Shriek the second and third killers. Leftover Shamblings come before spirits (414).
  - While he is dragged to a carrier, a free tank with one on it stands on that spot as laid from the camp (user call, 455),
    stepping toward the healers until 2 are within 38 yd. Taken along, it led them through the stack: 37 raiders hit in 30
    pulls at 25H. Never the holder: he would no longer be dragged.
- **Soul Shriek**: melee stand behind a spirit, not where reach parks them; ranged take one within 30 yd only,
  since a far node's reach fights the stack walk. A stack walk goes round its cone.
- **Defile** (user call, 433): only the target runs, toward C off the camp, since the puddle lands where it stands
  at the end. Whoever is within 13 yd of that spot steps off. The spread 3 s before each cast cost 37; 40 yd a
  member a Defile for 0.07; 0.11 others hit as it landed. All still spread from a target that does not run, a
  player's or a stunned bot. One spot each, dealt once a spread; spots shared or jumping mid-spread left 345 of
  646 within 5 yd. Nothing may carry the target back: in 6 of 7 Defiles in 120 pulls that landed on five or more, its own Killing Spree (3),
  Demonic Circle: Teleport (2) or Disengage had, once onto 24 members and the whole raid died. So rogues hold Killing Spree
  from 2.5 s before one is due (38 s after a Quake, 32.5 s after the last, up to 6 s late) until it has landed, as the server lets nobody cancel it,
  and an edge caster it is cast at runs instead of going home. The target breaks its cast: 51 of 323 were caught casting and set off a median 0.7 s late, up to 2.2,
  and all 6 Defiles that hit five or more others within 4 s were theirs. From 43%, at the edge, it runs toward C
  (user call, 433), so the last puddle is not on the winter's places.
- **Val'kyrs** (`lk.focus`, user call, 416): every DPS bot on one until she lets go or is over 50 yd from C, where a let-go
  kills her passenger anyway, one with a healer first. With none left inside they hit him.
  At 25H a wave takes 286k a second and the raid does 190k, so split over three it freed 33 of 142, none in 34
  of 59 pulls. The class rotations' own area spells go into three carriers within 8 yd: 29-70% of a class's casts.
  The last wave is ignored (`push`), one already carrying finished first: from 41%, or when the raid takes him to 40% within
  20 s of the grab on heroic, 12 s on normal, at 0.8 of its own damage between this pull's waves. Replayed on 103 25H pulls that
  adds 12 waves, 9 s sooner each, 10 dead for 11; at 25N 16 s would cost 2 lives in 2 waves. At the second winter's cast the
  living ones despawn where they are. Of those carried before 41% and dropped for the push 13 of 15
  died, 50-67 yd out; of those grabbed after it 0 of 18, 12-41 yd out (25N). Stuns and slows go on.
- **Ranged shoot a Val'kyr from the moment she appears** (`early` in `lk.target`), 2.9 s before the grab, from where they
  stand; melee only one in reach. One of the three until somebody is carried, then 416's rule picks. The cooldowns and his
  drag wait for the carrier. The script marks her not attackable until 1 s after the grab, yet 397 of 576 lost
  health before it; why is not found, so the rule asks `IsValidAttackTarget` and does nothing where it says no.
- **One Hammer of Justice each** before any other stun, 0.8 to 4 s after the grab, as a stun during her first second with a
  passenger is wasted: her script runs on. With too few hammers the ones not called come first. Of 138 carriers 68 got none in
  9 s and stood still 3.4 s, the others 5 to 6.
- **An area stun counts for every Val'kyr it reaches** (user call, 446): Shockwave, Holy Wrath, Shadowfury, War Stomp, Inferno last.
  It goes out, the one reaching most first, then the longest, only while each Val'kyr in its radius has a passenger for 0.8 s, no
  hammer due and 0.5 s or less of a stun left. All stuns share one diminishing-returns group (full, half, a quarter, none, reset after 15 s),
  so one spent on a stunned Val'kyr halves the next for nothing. Heroic's siphoners, a passenger already dropped, don't count,
  whatever their health. While one comes or carries, the class rotations' own
  area stuns and Intimidation are held (`wave stun hold`): they cast about half of those. Replayed on 411 recorded waves she
  stands 1.0 to 1.5 s longer.
- **Heroic frees one a wave at this gear**: she has 3.89M with the server's 1.3 health modifier and lets go at half;
  a living damage dealer gives the called one 9-12k a second, so 15 on foot take 11 s for the first, 20-22 s for the
  second, and she is over the edge at 21. Freed a wave with 14 or more dealers alive 1.65, 10 to 13 0.48, fewer none
  (`94dc0dac7`). At 2.99M, without the modifier, 15 would free all three. Area spells are not the leak: their
  casters give the called one as much as the others do. Nor is the start: 93-97% are on her 1-2 s after the grab.
- **No area spells between waves** (`area hold`): all they add there goes into the siphoners round him, so casters use their
  single-target spells, and one still running at the last let-go is cut off. Allowed while a wave to be freed comes or is
  carried, an ignored one too, and while a Shambling, ghoul or spirit is left. Replayed on `fa6d0178e`, phase two gets
  6.0 s shorter at 25H, in all 20 finished pulls; 0.4 s at 25N, which has no siphoners.
- **Ranged and healers stand while one is carried** (user call, 433), a ranged until she is 38 yd off; out of its
  reach it shoots him. Healers and shields count a carried member like any other.
- **Damage cooldowns wait for a carrier** (`wave hold`, user calls, 416 and 423): 55 and 59 of the 2-3 min ones
  went in the first winter and were down for the first carry. One held but missing from the wave's own row
  (`ClassCooldowns`) comes late: Cold Blood went on the wave for 18 of 67 rogues alive and free.
- **Inferno** is a backup stun in waves 1-3. Bots learn trainer spells only, so `PlayerbotFactory::InitClassSpells`
  teaches it.
- **Warlock, hunter and mage dealers come back alone** (`lk.alone`, `lk.back`, user call, 463) by Demonic Circle: Teleport, Disengage and
  Blink. Nobody is called onto their Val'kyr, stuns or slows her, nor is he dragged, while the spell will be ready at her drop
  spot and ends on floor; else, and for a real player, she is called like any. No made-up jump: a spell that doesn't work takes its class out.
  - All three go through in the fall: 68 of 77 warlocks, 55 of 55 hunters and 50 of 50 mages back on the floor (25H, `94687f26f`).
  - She lets go at Z 845.9 and the bot passes the floor's height 0.7 s later, so `TickLkFalls` casts on the tick of the drop.
  - Blink goes level over a drop only with `MOVEMENTFLAG_FALLING`; without it, it walks the ground below.
  - The bots' general answer to a knockback lands Disengage level with its start, 15.6 yd on, over the void. `CastReturn` lays
    the same throw again with the height it has: 24 yd, landing 40 to 44 yd out.
  - The teleport asks for the circle within 40 yd, so it lies 36 yd from the drops the camp's grabs go to, not at the stack, 58 off.
  - The first one goes down on the way into phase two, on the walk alone: a grab "coming" bars later ones, and the first wave appears 21 s after the
    Quake cast. 8 of 250 had one by then, 249 would when sent from the phase's start (25H).
- **Hunters stand out of his melee reach** (user call, 463), on the pile's far side: a median 8.4 yd from him they cast 3.1 Steady Shots a minute
  under 10 yd and 7.1 beyond, 16.7 in phase one. On the seats 10.0 (`94687f26f`, 25H).
  Not off the pile: at (238, 30) hunters, mages and warlocks deal 16.4k a second each, 17.2k in it, the loss on the Val'kyrs, and Infest
  kills as many (`bdce08680`, 25H).
- **Edge casters** 36 yd out, 10° apart, so no two share a spot at a Defile. One that spent its spell coming home is called when carried.
- **Him dragged toward the carrier** to cleave her (VG), at most 32 yd out, so the stack behind him stays on the
  floor. From 43% with the wave dead 34 yd out at 345°, so his walk back to C is damage.
- **Heroic siphoners** (user call, 433, 463): the free tank taunts each, as Life Siphon hits its last taunter. Nobody shoots
  one, however many are up: with ranged on them past 12 up, he lost 54-72k a second between waves then, 139-160k with 7 to 12 up.

### Phase three and Frostmourne

- **Sides** swap at each Vile Spirits cast but one just before his sword, 32 yd out so a slide off a puddle stays on the broken floor. While a woken
  spirit of the last wave lives, raid and soaker stay up to 4 s after the cast, less when a puddle reaches a place: a burst after
  the next cast hit 1.95 of the crossing raid, 0.58 before it (25N). The first spirit is born up to 2.9 s after the cast, so a wave
  without one ends no sooner than 5 s; at 2 s, 1 in 9 lost its soaker, 12.6 deaths each against 1.5. On normal, with a
  Harvest Soul due within 12 s, they cross at the cast: every second one comes 7-9 s after a cast, in the middle of the
  late crossing. Heroic has no healed drain, and its Harvest Souls puts the flying spirits to sleep, so it keeps the wait.
- **No crossing before his sword** (user call, 470, heroic): a cast 20 s or less before Harvest Souls is due has its spirits down only 3.5 s after the
  return, so the raid crosses at the return, when dealers hit little anyway, or 25 s after the cast without a sword (it comes up to 21.5 s after it).
- **Casters stand beside the middle** (user call, 470) so a crossing is 32 yd for them, not 54, and he is pulled past; only once the raid is back from his
  sword. On normal, where one player goes, they stay in the stack: the soaker has 27 yd to catch spirits before the middle camp, 37 before the
  stack, and with the camp bursts on the tank fell from 5.9 to 4.4 a wave, bursts on three or more doubled. Not in the middle
  itself: replayed, 5 to 6 raiders are hit a wave at (14, 5), 2.7 where they stand, 2.4 in one stack. The soaker is measured from the melee's stack for the same
  reason. A Defile's target there runs to its own side of the ring, as a puddle in the middle would take the camp.
- **The Defile at his return** (heroic): he casts it within a second of it, onto the stacked raid as it starts for its places. With over half the raid 10 yd or more from its
  place, in any mode, the target runs to the nearest spot within 18 yd that is 12 yd off everyone's line to its place, away from the camp. Whoever is 14 yd clear of the
  landing before the cast ends on its own walk goes on, the soaker and a trap's walker aside. A puddle on the way over the middle cost his tank: his first swings
  land 4-8 s after the return, Soul Reaper's strike at 7-11, and with half the healers over later than 6 s he died in 5 of 7, sooner in 1 of 6 (25H, `3877c84c9`).
- **The free tank takes the spirits** (user call, 433, after raids on video): 20-25 yd ahead of the stack. It meets them (user call, 472) on the line from
  each to its victim's feet, where they are 4 yd up or lower and 9.5 yd or more off stack and camp, at a point it reaches first; the one whose line leaves
  that zone soonest goes first, looked at every 0.5 s. Under 50% health, or with none to meet, it keeps its place. Running to the nearest one let half pass:
  replayed on 19 landings of 25H `fa6d0178e`, 4.7-5.5 of 10 bursts on it alone → 7.1-8.7, 2.2 dead a landing → 0.8. The immune damage dealer 10 yd ahead before it left 95 of 445 bursts on three or more and 219 dead in 80
  waves at 25N. Meanwhile the other tank keeps him through a Soul Reaper, its button kept for that, and one tank healer
  goes with each. From his place he taunts (user call, 443) the woken spirit nearest the stack that chases somebody else,
  within 30 yd of him and 10 yd or more off the stack, after any Raging Spirit; he never attacks it. The row
  sits above his soak walk, which takes every tick while it runs. Nobody shoots them (user call, 465): ranged spent 16% of the
  phase on them and killed 8 of 1,848. Army of the Dead, stuns and knockbacks on them stay
  out (user call, 94); `vile stun hold` keeps the class's Intimidation, 61 of them in 30 pulls, for a Soul Rip. A player as the
  other tank does the same job, told to press a button 2.5 s before one reaches it.
  A leftover Raging Spirit's tank crosses ahead of the raid (user call, 472): off at the Vile Spirits cast, first to a point 14 yd beside the middle (11 or 18
  if a puddle is there) on the side away from the casters, 8 s at most, so its Soul Shriek cone points off them.
  Without a living second tank the raid stands 6 yd apart. Divine Sacrifice once a spirit reaches
  the stack (VG), Divine Guardian first since it covers the whole raid.
- **Lust** (`lk.lustplace`): at 25H in the second Val'kyr wave, else on the pull; again in the first window after a return once three in four living
  dealers are free of its debuff, which death takes off: 15 s after the return, or 22 s after it with a Raging Spirit still alive. Damage on him over the next
  40 s is best from 18 s after a first return (3.36M; 2.86M at the return, 2.54M from 30 s on). His elected shaman casts it itself (`late lust`, over its heals
  ahead), as the class row needs a tank holding the target; the class row only has phase one, its first 2 min.
  - **The second wave** (user call, 460) gets it where the carriers' health to the let-go is over dealers x 10k x 21 s: 25H, 5.84M against 3.8M, not
    25N (2.7M) nor 10-man. Missed, any later wave with 14 dealers takes it. Phase one gets it after all from 90 s on if the pace puts 70% past the
    fourth Shambling. On the pull at 25H (470) it lost: phase two at 115k a second against 130k, and 13 of 30 second winters begun with 20 alive against 17 to 19.
  - It waits for the next window during a trip, a Quake, the 12 s of a crossing and the last 20 s before a heroic Harvest Souls. One that comes due with
    20 s left goes at once.
  - With no window left before the Berserk it goes at once, in phase two or three.
  - Normal has no trips: it goes as the debuff ends in phase three.
  - Nobody casts it at the pull: the first one waits for the window too. One shaman casts both, a dead one is waited for.
  - **Long damage cooldowns wait for it** from the second winter on (`wave hold`), each only where that costs no use before the Berserk.
- **Harvest Soul's drain, normal**: priests shield non-tanks before it, two raid healers (one at 10) heal the victim alone, even
  at full health (`lk.drainheal`), and it gets a Hand of Sacrifice, else Pain Suppression, while another outside cooldown stays
  ready for his tank (`lk.drainsave`). Unhealed it is dead in 3-5 s. The two healers stand still meanwhile: walking on
  with the raid 10 yd or more they lost 7 of 18, else 3 of 53 (25N, a count that ran on past the victim's death, so too harsh on walking).
- **Normal Frostmourne** (`lk.harvest`): a lost fight costs the raid more than anything else in phase three. DPS stop Soul Rip
  with a kick, else Strangulate, Silence, Silencing Shot, Spell Lock or Wyvern Sting, Maim, a stun (Intimidation too), Inferno, Bash from
  bear form, a shadow priest's Dispel Magic; an arms warrior
  changes to Berserker Stance, which Pummel needs. Healers dispel (a shaman kicks, a druid bashes). A victim arrives 19 yd
  from the warden; balance and restoration druids walk to 2.5 yd from it for Bash, holy paladins for Judgement
  (10 yd), Shield of Righteousness, Consecration and Holy Wrath.
  A bot in the middle of a cast skips its own tick, so the raid outside breaks that cast as the Rip starts, but never Inferno.
  - The warden is immune to fear and horror only; stuns, sleep, banish and silence all end the channel. A stun as a Rip is due skips it.
  - A dealer with a stop came back 43 of 43 times, one without 2 of 11 (25N, `3a9b15526`). On `bffe98533` beast mastery and
    survival hunters and warlocks came back 9 of 9.
  - Intimidation takes a beast and Holy Wrath demons and undead only, so `CanCastSpell` refuses both with the bot as target: ask with
    the pet, and with the warden.
  - No Cyclone: it stops the Rip, but the warden is immune to all damage for 6 s, and 0 of 6 restoration druids came back with it (`bffe98533`).
  - A holy paladin opens with Hammer of Justice: replayed, that and Holy Wrath bring it back at 49-56 s instead of 8-31k short.
  - Healers bring Terenas to 75%, whose damage grows with his health, then hit the warden until he is under 60%, and heal him
    while no nuke is ready. A model fitted to 46 returns ends the fight 2-3 s sooner so than at 98 and 80%: priests came back at
    57-59 s of the 60, or not at all.
  - An unstopped first Rip kills Terenas 20-22 s in; the second comes 23-27 s after the first.
  - Dire Bear Form can't be cast from another form: the duty leaves that form first, in the same tick, once the global
    cooldown is over. Short of the mana for it, the druid stays in its form.
  - `form hold` drops Innervate inside: the healer it wants is 400 yd away, and its prerequisite put a cat in caster form every tick.
- **Heroic Frostmourne**: one group behind a leader who steps off the bombs, reach held. Packed, it draws every bomb aimed at a player, so
  it can't stand 9.5 s on one spot, and two blasts within 2 s kill.
  - It stands and casts until a blast is due on it within 5 s, then walks to the nearest spot no known blast catches on the way or
    once there (12 yd clear, else 10.8), else the one with the fewest, latest blasts. Blasts are timed, not circled: about 15 bombs
    hang under 14 yd at any time, and keeping off all of them left no spot in the 20 yd ring, 258 dead in 16 trips (25H, `94687f26f`).
  - Spots reach 28 yd out: at 20, inside the bombs' own 25, every blast near the rim had one side to step to.
  - Once it is there, the others' place is that spot. It used to move only with a leader over 2 yd from the old one, so after the shortest
    step, 2 yd, the raid could walk back into the blast: 17, 22 and 11 stood on the old place in three of those trips.
  - Simulated at the traces' rates: two blasts within 2 s in 61-76% of the trips so, 1-5% by landing time. Leaving at once instead of at 5 s
    gets no fewer and walks 85% of the time instead of 45%.
  - **Nobody dead at the return** decides the pull, as each gives him 15 s of +500%. Alive 25 s after a return
    with 12 or more back: 21 with nobody dead, 3 with one, 2 with two (25H).
  - **Druids raise inside** (`lk.raise`), each one in turn, bear first, then the dealers, restoration last: a healer's body first, then a tank's; within
    30 yd, where no blast lands during the cast, until 6 s before the return. The raised one is everybody's first heal for 10 s.
  - **A Rebirth is kept for each trip ahead** (user call, 470; `lk.rebirths`): from phase two on tanks and healers are raised at once, a dealer only with more ready
    than trips left before the Berserk (one in phase two). The shared pick puts a player master first: one who deals damage is raised
    with the kept one only while a tank or healer lies dead too, as the pick would never get to them otherwise. That leaves 8 dealers dead in phase two in 90 pulls, 3 in the 30 on `2aad9b056`.
  - **Healers on the move** cast one instant a global cooldown, so nobody waits for the group to stand.
  - **Raid heals at 9 and 24 s after the cast** by Divine Hymn and Tranquility, a healer's first, a tank's last (`fm channel`), as the drain and the first
    bombs leave the raid lowest there; the caster stands for it only where no blast lands.
- Harvest Soul's hold keys on its stun: Harvest Souls 73654 has no duration.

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

- First winter, 25H: the free tank leading a spirit in turns its Soul Shriek on the raid (6 of about 10 casts at a `gap lead` in 90 pulls
  hit somebody). Too few to tell which lead angle is safe.
- A tank alone with a spirit on it stands at the plain holder spot, as the leftover spot asks for a second tank: 13 of its 24 Soul Shrieks
  in phases two and three hit the raid.
- Pulls through `6fb528b18` reached phase two only with the raid already dying in the first winter:
  every later threshold is a model. Frostmourne's floor is unprobed: nobody has stood past 20 yd from
  F, none under Z 1049.8, and spots now go out to 28.
- A restoration druid loses its fight inside Frostmourne, as Bash stops the first Rip only; its Soulstone answers what that costs.
- After a heroic Frostmourne he casts Defile at once, before a clock knows it: a rogue in Killing Spree then still ends in the raid.
- While he is dragged, a spirit can still turn its cone on the raid at the camp, 4 dead in 30 pulls at 25H: a free tank that takes one over 27 yd away
  after a Soul Reaper swap leads it back through the camp (3), and one lost to a raider or a Mirror Image goes its own way (the free tank waits).
- At 25H the raid is too slow even with nobody dead: at its pace since the pull he dies at 16:17 to 17:12, the Berserk comes at 15:00,
  149k a second would make it (`bffe98533`).
- Nothing keeps his holder alive after a lost Harvest: of 20 replayed, every cooldown and the tanks in turn save 1.6 at best, and he
  outruns a kiting tank.
- Vile Spirits: 86 died to Spirit Bursts with two thirds of the raid alive in 30 pulls at 25N (`aeb1f818d`), mostly to two bursts within
  3 s, and only 34 of the 82 off the tanks were a spirit's own target, so shields on those would save about 13. Replayed on 30 pulls of
  `cae373483`: a stand 6 yd apart takes 0-7% off the raid's hits, ranged DPS killing one spirit (260k health) after another 3-7%.
  At 25H (`3877c84c9`) 80 of 89 had an earlier burst within 8 s, a median 0.6 s, 49 with no heal between: ten spirits wake within 5 s, one soaker catches few. A looser
  stack: 0-14% fewer hit.
- His tank within 13 s of a return from his sword, 25H: 8 of 15 died, with half the healers over on time in 13. No strong button ran in any of the 12 deaths with the raid up on
  `fa6d0178e`: 7 to Soul Reaper's strike, 5 to his first three or four swings, where
  only the moment under 25% helps.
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
- Raging Spirits: area damage isn't held near one, a pet leaves one only for its owner's brake, and
  the spirit brake caps DPS at its tank's threat rate (a killed spirit lived a median 37 s on
  `4f95646ef` unbraked and on `a0320f695` braked, before the settle). Soul Shriek, a 15 yd cone at
  its victim, still reaches others where a spirit tank walks through its spirit, which turns the
  cone on the raid, as at the Quake before the free tank went aside (25N on `347e9b710`: 36 casts hit
  210, 78 died). The aside needs a free tank: alone, a tank walks its spirits in through the raid. A
  spirit that never shrieks on anybody holds it there for the whole 15.5 s. A spirit on the holder at (0, 3) hit 100 in
  12 casts, 67 died. Three more ways at 25N on `be4cc1a46`: a side change with a leftover spirit, the tank ahead of it so
  the cone runs onto the crossing raid (8 and 3 dead); the free tank going aside at the second Quake with one, past the
  melee on their way to 38 yd (8); its spirits turning on a pet as it left them (7).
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
  bot tank, and nobody swaps on Soul Reaper (see Tanks). The Vile Spirits are his too: a player who stays in the
  stack brings them there.
- Gnaw through the ghoul is untested, and so is Intimidation as a duty: no hunter could cast it for one up to `6a60c4118` (`--adds`).
- The farthest stack nodes can sit just past the 2.5 yd unpark from his melee reach, so a melee bot
  there may bounce (`--stands` moves). A chaser walks round only the first puddle in its line, and a
  ranged one with a puddle in between shoots only from in range.
- A bot whose trap dodge found no clear spot holds inside the throw rather than reaching.
- A place slid only 7 yd off a trap leaves neighbours inside its 10 yd throw, so a pet or totem
  stepping within 3 yd of it still throws them.
- The free tank still turns its back on its Shamblings on its own steps.
- Each group stepping for itself leaves more raiders in a held Shambling's front (replayed 1.7 to 5.9 raider-seconds a pull at 25H, over
  15 in 4 of 30 pulls); replays show far less of it than traces do.
- With the first winter on a side 60° off his bearing, melee and the holder run up to 45 yd at 70%. The free tank's Shamblings are still
  out of every hunter's reach for 2.4 s a pull on its way out (replayed; 8.4 before).
- Walking into phase two (25H, `f9419357b`), once each in 30 pulls: a Shambling stunned on the way stayed behind, so its next Shockwave
  went through the raid at the free tank past it (14 dead); of two spirits aside, the first shrieked again on the walk in (8 dead).
  Waiting for both to have 6 s left helps 2 of 4 such pulls in the replay.
- Every roster pool has two DPS death knights, so the free tank's ghoul pickup and a paladin holder
  run in tests only once both are dead.
- Trap reach and the walk round a puddle have no cap like the stands' 15 s: one that never lands holds
  its bot until the pick moves 2 yd, the trap goes or the Val'kyr drops (`lk.trap` `reach`, `lk.valkyr`
  `round`).
- The edge stand from 43% (440) never starts at 25H: it needs no living Val'kyr, and a siphoner nobody shoots (463) lived in all 43 second winters
  on `1831815cc` and `2ec4d1f28`, so the raid starts out of the storm 10 yd from the middle. At 25N 46 of 60 start from the edge.
- Humans hold no duty.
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

25N first: `--guide` every line PASS; `--phases` steps one, winter1, two, winter2, three, outro; `--ahead` a
heal under way at 75% of his phase one hits, 60% of phase two's and 50% of phase three's, no tank dead, saves
singly, no healer caught casting ahead by a crossing or a puddle; `--tanks` one
holder per phase, a ghoul holder (`3`) while a DPS death knight lives, a reaper swap on every Soul Reaper,
each taker with a button at its taunt and none dying, `lk.brake` on the free tank; `--round` a step of the fouled group per trap
at its place, 90% of the camp on the winter's side as it lands and no holder death; `--life` the first two Shamblings dead before the first
winter; `--plague` every carrier `delivered` (`far` past a run before the first tick), no tick taken, few
`emergency` cures; `--ghouls` each wave on its holder within seconds of its spawn; `--adds` every Enrage
stunned in its cast or Tranquilized; `--shamblings` each Shambling's first victim the free tank; `--leftovers`
any alive into the first winter only on a tank, none into phase two; `--shockwave` no one hit but its victim,
the free tank's cones 120° or more off the camps, and in `--aims` every one into the raid on a move stopped;
`--redirects` windows on the holder and, in the winters, on spirit tanks; `--infest` each Infest cleared
before its ticks ramp, most members shielded at each phase one and two hit, and in `--aims` 1.5 or fewer with neither a shield
nor a heal over time; `--stands` ranged and healers on
`middle` stands; `--aims` few walks off the way, no freeze, no Infest death by 70%, no pet in the storm;
`--winters` a sphere guard a group in the first, a median 7 members or fewer hit by a strip, no Shambling or Ice Burst
death; `--spirits` each spirit on a tank till it dies; `--shriek` nobody hit past the victim; `--aims` nobody dead to a Soul Shriek
in the second Quake's first 4 s, no tank killed by a Soul Reaper's strike in phase two; into
phase two under 3 deaths and 3 Soul Shriek hits on non-tanks a pull, an Ice Burst in 1 pull of 3, no
healer-less second for the free tank; `--valkyrs` chained stuns, `inferno` in waves 1-3, no drop, `round` only
beside a puddle, and in `--aims` 70% of full waves on one line, one freed in the first wave (every one at 25N)
and no 2-3 min damage cooldown cast in the first winter, at 25H Bloodlust in the second wave and once more in the first window after his sword (`--guide` `lust`), 70% of the warlocks', hunters' and mages' drops back on the floor, under 6 dead by a drop in waves one to six and 12 Steady Shots a minute on him between waves; `--defile` runs with no puddle hits, a
target caught casting off within 0.3 s, none carried back onto five or more (`--aims`), nobody else walking but a step off it; `--vile` one soaker, still there 5 s in and
alive, 85% of bursts on a tank before the next cast, none on the stack, and in `--aims` under 1.33 of the raid dead to a wave's
bursts at 25N and no ranged aiming at a spirit;
`--frostmourne` 3 in 4 back from his sword, no Harvested Soul from a druid, and under 1 in 10 dead in the drain. 25H:
the same plus `--traps` with no hit and `reach` over `hold`, Frenzy stuns and tank buttons, siphon taunts,
no ranged on a siphoner and 130k a second on him between waves with 13 or more up (`--aims`),
bomb dodges with under 4 dead to bombs a trip, 8 of 10 trips entered with 15 or more ending with nobody dead (`--aims`), nobody under Z 1049 in there, a Shadowfury ready as the free tank leaves for the first winter (`--aims`) and no
`winter2` after the return; in the second winter 8M into Raging Spirits by the Quake's landing, 5 dead in 30 pulls in the storm's first 8 s, under 12% of the spheres burst; after a clean return the
leftovers dead by 21 s and dealers walking under 30%; at a return the raid crosses at, half the healers over by 5.5 s; a strong button on the tank at 85% of Soul Reaper's
strikes and of the landings in phase three, 65% of bursts on tanks only, 1.5 dead to them between two trips (all in `--aims`).

## Test runs

Scenario `icc-lich-king` ([raid test runs](../../systems/raid-test-runs.md)): every earlier boss set
done, the raid dropped at the core's Frozen Throne landing point (529.3, -2124.49, 840.86); DC picks
Tirion's gossip, the intro (about 60 s) replays every pull and ends with him attacking, and Tirion
respawns 20 s after a wipe. The ICC zone buff is off at 25N; 25H runs with the 30% one (user call).
Two tanks at 25 and 10, five healers at 25, two at 10.

**Done** by the rule: 8 of 10 clean kills (at most 5 deaths) per roster design on one build at 25N
(`iccn`) and 25H (`icch`), then one pull per pool at 10N and 10H.

One hundred and ninety pulls have beaten him, all at 25N: one on `360f5758b`, 13 alive at 14:30, one on `e548a2feb` at 13:36, five of 30
on `be4cc1a46` at a median 13:36, three of them clean, seven of 30 on `aeb1f818d` at 13:24 to 14:17, three clean, seven of 30 on `3a9b15526`
at 13:15 to 13:34 (design medians), three clean, eight of 30 on `bffe98533`, twelve of 30 on `cae373483`, 16 of 30 on `7c35375cf`, nine of 30 on `94687f26f`, 17 of 30 on `0e72df4a2`, 15 of 30 each on `3f392d3a3` and `2aad9b056`, 20 of 30 on `a3b22a94c`, 18 of 30 on `1831815cc`, 20 of 30 on `2ec4d1f28`, 19 of 30 on `3877c84c9`. The harness calls a wipe 15 s after Fury of Frostmourne, so the
reader calls the kill. Best health and median wipe over 30 pulls a size, for the builds that changed the plan; the window
reports hold the rest:

| Build | What it brought | 25N | 25H |
|---|---|---|---|
| `bb27ea40b` | the animated guide's play | 45%, 3:27 | 69%, 3:14 |
| `d4ae82a96` | Shamblings focused, held faced away | 39%, 11:35 | 69%, 4:05 |
| `6bfeb8f2b` | DPS on him, plagues on the Shamblings | 39%, 4:26 | 69%, 3:55 |
| `f77e72c6e` | the ring walk | 38%, 4:42 | 63%, 4:24 |
| `59a710cf1` | the holder backing up on a step | 39%, 4:28 | 58%, 4:35 |
| `d7cf9fb65` | ranged help, the stop for Infest, the leftover | 39%, 6:10 | 58%, 5:48 |
| `f43c5bc90` | no floor cheat | 38% | 48% |
| `0a1cfda74` | dropped members die | 38%, 7:58 | 61%, 4:58 |
| `d0bdaba21` | three winter groups, Winter Misdirection | 29%, 9:38 | 52%, 6:37 |
| `9bf26f496` | predicted hits in phase one | 32%, 10:15 | 55%, 8:26 |
| `b41aa01fd` | one camp for phase two, only a Defile's target runs | 24%, 10:16 | 40%, 10:41 |
| `360f5758b` | the second winter off the puddle, a tank on the Vile Spirits | 10% | 40% |
| `e548a2feb` | the Harvest Soul won inside the sword | 10% | not run |
| `be4cc1a46` | the crossing after the old Vile Spirits, a soaker in every wave | 10% | not run |
| `aeb1f818d` | the crossing at the cast before a Harvest Soul, heals ahead in phase three | 10% | not run |

The pulls since, 90 at 25H on `7a4835dc6` and 60 at 25N on `9e5afc2f4`, had the server freeze over 2 s in all but
8, so they judge what bots do and not who wins: every damage dealer on one Val'kyr (96-100%), no 2-3 min
cooldown in the first winter, a cast heal under way at 56; 51% of his phase two hits. With the heals ahead off
(half of 25H) phase one lost his tank in 25 of 45 pulls, with them on in 18.

On `9bf26f496` (28 pulls at 25H, 30 at 25N): 25H reaches phase two in 28, the second winter in
none, dying to his melee (237), Val'kyr drops (187), Infest (165) and Ice Burst (58); 25N phase two in
30, the second winter in 12, phase three in 8, dying to his melee (282), Val'kyr drops (250), Infest
(95) and Raging Spirit melee (94). Phase one (25H; 25N): his tank dead in no pull, the free tank in 0;
1, a cast heal under way at 74%; 65% of his hits, no save on top of another, paladins at 46%; 50% mana
at its end, 8; 11 others dead. Before plan decisions 414 and 416, phase two: his tank dead with two
thirds of the raid up in 12; 12 pulls, the free one in 5; 0, a heal under way at 43%; 45% of his hits;
two leftover Shamblings killed 24 at 25H, each once the free tank had died in phase two's first 5 s. The
first wave let 17 of 67; 74 of 81 go in time, 8.8; 5.4 a pull went over the edge.

**Now**, 30 pulls a size on `3877c84c9` (the second winter by the shortest way out, its casts broken, spheres first; Bloodlust in the second wave). 25H: no kill, best 12%, a median
39% left, the sixth death at 10:17, 9:18 and 9:19 with him at 42, 40 and 41% (A, B, C); 127k a second on him in phase two, its Infests kill 0.70 a minute, Val'kyr drops 3.9 a pull in waves
one to six. 22 reach the second winter, 2.7 dead each, 5 in its storm's first 8 s. 21 reach phase three: 32 of 36 trips with 15 or more end with nobody dead, Spirit Bursts kill 2.8 a clean window before the
Berserk, his tank dies there with the raid up 10 times before it. 25N: 19 kills, 7, 4 and 8 of 10, clean 2, 3 and 6, at 13:17, 12:40 and 12:36; Spirit Burst kills 1.08 a wave, 161 on three or more at once.

Before it, 30 pulls a size on `2ec4d1f28` (one pile in the second winter, one crossing between two trips, casters beside the middle). 25H: no kill, best 16%, a median
39% left, the sixth death at 9:31, 8:54 and 9:24 with him at 40% (A, B, C). 23 reach the second winter, 3.9 dead each: 41 to Ice Burst, 17 in its storm's first 8 s.
Spirit Bursts kill 3.5 a clean window between two trips, phase two's Infests 0.59 a minute. 25N: 20 kills, 4 clean; Spirit Burst kills 1.24 a wave, 344 on three or more at once.

Before it, 30 pulls a size on `1831815cc` (the sword's bombs dodged across the whole room, raises and raid heals in there, a circle before the first wave). 25H: no kill, best
21%, a median 39% left, the sixth death at 8:19, 9:12 and 10:26 (A, B, C); 130k a second on him in phase two. Trips into his sword with 15 or more that end with nobody dead: 24
of 26; 56 of 670 died in there, 13 were raised and none of them died again. Dead: Val'kyr drops 3.3 a pull in waves one to six, phase two's Infests 87, Spirit Bursts 87 in the 24 windows
between two trips. The second winter starts with 20 or more alive in 17. 25N: 18 kills.

Before it, 30 pulls a size on `a3b22a94c` (nobody shoots a siphoner, the tanks' wait at the second Quake, Soul Reaper's strike in the forecast). 25H: no kill, best
33%, the median best point of a pull at 39% in each design, the sixth death at 8:51, 9:21 and 9:49 with him at 40% (A, B, C); 126k a second on him in phase
two, 134k between waves with 13 or more siphoners up (72k before). 22 reach the second winter, where 20 die in its storm in the first 8 s, 19 to Ice Burst and 17 to his strip. Trips into his sword
with 15 or more that end with nobody dead: 7 of 22. 25N: 20 kills, 6, 6 and 8 of 10, clean 3, 4 and 2, at 13:01, 11:59 and 12:21; Spirit Burst kills 1.11 a wave.

Before it, 30 pulls a size on `2aad9b056` (heals over time before each Infest) and on `3f392d3a3` (the sword's bombs dodged, Shadowfury kept
for the way out). 25H: no kill, best 31%, the median best point of a pull at 40, 39 and 40% (A, B, C; 54, 55 and 40% before), the sixth death
at 9:06, 8:28 and 9:16 (7:29, 5:00 and 8:44). Pulls with six dead before 5:00 come and go: 5, 8 and 4 of 30 on `94687f26f`, `3f392d3a3` and `2aad9b056`. Spirit
Bombs kill 1.8 of the raid a trip into his sword (4.5; 16.1 on `94687f26f`), Infest in phase two 1.03 a minute (1.71), 114k a second on him there (95k).
Trips into his sword with 15 or more that end with nobody dead: 9 of 12 (7 of 17). Warlocks grabbed in the first wave: 12, none with a circle down (14).
25N: 15 kills each; clean 5, 1 and 3 of 10 (1, 2 and 3), kills at 12:21 to 12:53; Spirit Burst kills 1.15 a wave (1.14).

On `94687f26f` (30 pulls a size; three classes back alone from a drop, ranged on him through the Vile Spirits). 25H: no kill, a median
end at 40.0%, best 36%, the sixth death at 9:12, 9:29 and 9:36 with him at 45, 43 and 42% (A, B, C); 28 reach the sixth wave with a median 22
alive and him at 47.5%, 3.6 a pull dead by a drop until then. 17 reach the second winter, 15 his sword, where 314 die. 25N, the same strategy on `0e72df4a2`: 17 kills, 7, 5 and 5 of 10, ten clean, at 12:28
to 12:55; the wipes' sixth death at 9:21, 10:10 and 9:08 with him at 33, 22 and 34%. Spirit Burst kills 1.03 a wave, no Infest anyone in phase two.
On `94687f26f` 9 kills on a server that lagged in phase three; 16 on `7c35375cf`.

25H on `cd3671c36` (30 pulls, siphoners left alone up to 12): no kill, a median end at 47.0%, best 39%; 28 reach the sixth wave with a median 18
alive and him at 51%; 12.4 a pull go over the edge, 8.4 of them dead by then, a third warlocks, hunters and mages.

Before it, on `cae373483` (30 pulls a size). 25N: 12 kills, 5, 3 and 4 of 10 (A, B, C), four clean, at 12:36 to 13:35; the wipes end at a median
26.5%, the sixth death at 8:34 to 9:45 with him at 28 to 39%. What broke the 18: a Shockwave on the way into the first winter (4), a restoration druid dead
inside the sword (3), one Defile (1), a victim dead in the drain (3), else Spirit Bursts, 7.8 dead a pull. 25H: no kill, a median end at 50.5%; Bloodlust in the second
wave in 26 pulls, 2.04 of its 3 passengers alive (1.28 before). It also had the way-out wait and the saved cooldowns, both out since.

On `bffe98533` (30 pulls a size): 25N 8 kills, 23 of 84 Harvest Souls lost, 12 in the drain. 25H: the sixth death at 6:58, 7:43 and 7:19 with him at
59, 53 and 56% (A, B, C). Of 678 Val'kyrs 269 let go at half her health. A wave with 14 or more dealers frees 1.99, with 10 to 13 0.52.

25N on `3a9b15526` (30 pulls, area stuns counted for all they reach, druids stopping Soul Rip): 3, 0 and 4 kills of 10 (A, B, C), three
clean, all A's; the sixth death of the wipes at 9:43, 9:09 and 10:09 with him at 32, 35 and 27%. 24 of 75 Harvest Souls are lost, 6 in the
drain and 18 inside, by design 5 of 29, 8 of 16, 11 of 30; a tank dies within 20 s of 21 of them. Back from the sword: every melee, mage and
shaman dealer, 4 of 9 hunters (no beast mastery one), 3 of 7 warlocks, 6 of 14 healers. The raid frees 354 of 375 passengers.

25N on `aeb1f818d` (30 pulls): 3, 2 and 2 kills of 10 (A, B, C), one clean each; the sixth death of the wipes at 9:14, 10:02
and 10:08 with him at 39, 29 and 29%. His tank dies in phase three with the raid up 44 times in 19 of 29 pulls, 33 of them within 20 s of
a lost Harvest Soul. 25 of 78 Harvest Souls are lost, 7 in the drain and 18 inside: 8 of 11 healers, 6 of 8
balance and feral druids, 3 of 7 hunters, 1 of 10 warlocks. The raid kills 346 of 381 Val'kyrs in time. With 17 or more damage dealers
alive A drops 29 of 233 passengers on this build and `748899009` together, B 10 of 243, C 12 of 210, by no rule of its own: it brings the
fewest hammers and deals 173k a second to the called one, the others 201-205k. Spirit Burst kills 7.7 a pull.

25H on `94dc0dac7` (30 pulls, 10 a design): no kill, the sixth death at 7:17, 7:02 and 8:36 with him at 58, 58 and 51% (A, B, C); at the
pace since the pull he would die at 15:59 to 17:03, the Berserk comes at 15:00. Of 576 carried 216 were let go at half her health, 153
within 50 yd of the middle, and 177 lived; in the first wave 51 of 79. Before it 25 died in 12 pulls: 9 of 91 fresh Shamblings and
9 of 83 Raging Spirits left their tank within 16 s.

`fa6d0178e` (30 pulls a size): 25H no kill, the sixth death at 8:30, 10:55 and 9:45 with him at 45, 39 and 40% (A, B, C), best 14%; 25N 19 kills, 7 clean.
Soul Reaper's strike in phase three met a strong button in 21 of 61 at 25H, 42 of 200 at 25N, and killed 14 and 6.

25H on `3a9b15526` (30 pulls, a step a group and the way out): no kill, a median wipe at 54.5%, 70% at 2:55. 23 died in phase one, the free
tank before phase two in 6 pulls; 45 of 48 Shambling kills came with or after its death. 42 Shamblings outlived phase one, 40 of them
dead in the first winter.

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
| `lk.outerstep`, `lk.middlestep`, `lk.innerstep`, `lk.stepfor` | traced value | how many ring steps each group took; the Shadow Trap the newest one was for |
| `lk.outer`, `lk.middle`, `lk.inner` | traced value | the three groups' places in force; the inner one following its Shamblings is no step |
| `lk.healer` | traced map, healer bot | `1` on the tanks, `2` free, `3` on the raid |
| `lk.lustplace`, `lk.lustby` | traced value | `0` held, `1` the pull, `2` a window open, `3` the last chance before the Berserk, `4` kept in phase one for a wave, `5` a wave open, `6` kept, then let go in phase one; the shaman it is due from |
| `lk.brake`, `lk.addbrake`, `lk.spiritbrake`, `lk.spiritwait` | traced set | `1` braked on him by threat; on a Shambling; on a Raging Spirit; on one not yet settled; `0` free |
| `lk.infest` | traced value | the shield window before `1` a phase one or two Infest, `2` a Harvest Soul or Harvest Souls, `3` a landing of the Vile Spirits; `0` |
| `lk.hot` | traced map, healer bot | the member its heal over time goes on before an Infest |
| `lk.lift` | traced map, healer bot | the raider under 60% it heals up before an Infest |
| `lk.infeststop` | traced value | `1` while DPS are off him at 71% for an Infest, `0` |
| `lk.help` | traced value | the Shambling ranged DPS help kill, `0` |
| `lk.stun` | traced map, bot | the Shambling its stun goes on: an Enrage cast, a Shockwave cast into the raid, an unanswered Enrage, heroic Frenzy |
| `lk.stunkeep` | traced value | the melee bot whose stun is kept for a Shockwave while the raid walks, `0` |
| `lk.cover` | traced map, bot | the raid cooldown it casts on the next hit, `1` Aura Mastery, `2` Divine Sacrifice, `3` Anti-Magic Zone, `4` Divine Hymn, `5` Tranquility |
| `lk.external` | traced map, bot | the tank its external goes on: a save, Soul Reaper's victim or a low holder |
| `lk.focus` | traced value, phase two | the Val'kyr every DPS bot is on, `0`; before plan decision 323 a Shambling |
| `lk.healsahead` | traced set, healer bot | `1` it heals ahead of the hits |
| `lk.ahead` | per healer in `lk.healsahead` | `cast <tank> by <attacker> size <hit> left <health % it would leave>`, then `through`, `let go` or `broken <tank>` |
| `lk.spike` | per healer | `<tank> with <spell> in <ms to the killing hit> short <health it lacks>` |
| `lk.burst` | per DPS bot | the cooldown its Val'kyr row cast |
| `lk.save` | per tank, phases one to three | `death`, `frenzy` or `siphon` (phase two: only `death`), in phase three `strike`, `haste`, `landing`, `low` or `weak`, then `<spell> by <giver>` |
| `lk.side` | traced value | `1` east, `2` west, `0` before phase three |
| `lk.winterdeg` | traced value | the bearing the winter's groups stand on, the first winter's picked in phase one |
| `lk.stand` | per bot | `opening`, `melee opening`, `holder <n>` (its outer stop, `slid` off a trap), `holder return` (up again, at the outer place), `addtank`, `addtank face` (past its Shamblings along `away`), `addtank reach` (to taunt range, forced), `addtank fetch` (to its far Shambling), `addtank pickup` (into its pickup spell's reach of the ghouls), `middle <n>` (its middle stop; `engage` at M2 while he engages, `wait` behind a step, `slid` off a trap), `cover <shambling>`, `winter group <n>`, `winter guard <n>`, `winter sphere`, `gap shock` (it stands for its own Shambling's Shockwave), `gap way` (the free tank's waypoint round the raid; like the other winter stands in phase one: on the way out), `gap` (a spirit tank facing its pile out), `gap lead` (leading it in), `gap fetch` (to a Shambling it doesn't hold), `gap reach` (to taunt range), `spirit` (melee by a held spirit or leftover), `quake` (standing, or the second winter's hold), `quake stay` (a tank whose spirits still have to shriek), `quake aside` (the free tank with the spirits), `quake in` (to the stack), `quake sphere` (stopped to shoot one), `none` |
| `lk.stack` | per bot | `p2 holder`, `p2 holder leftover` (the holder while a spirit or Shambling is on it), `p2 free`, `p2 leftover` (the free tank while one lives), `p2 camp leftover` (one on it, he dragged away), `p2 aside` (it still waits for the first shrieks), `p2 <n>`, `p2 far <n>` (a hunter), `p2 circle` (a warlock on its way to lay one), `p2 spirit`, each `p2` but `spirit` also as `p2 drag …` (tanks and melee) or `p2 edge …`, `p3 east\|west holder\|holder leftover\|free\|leftover\|<n>\|middle <n>\|loose <n>\|spirit`, `p3 aside` (the free tank with the spirits after the second Quake), `p3 east\|west cross aside` (a leftover spirit's tank ahead of the raid), `fm`, `fm channel` (a healer standing for its raid heal), `none` (n from 1, nearest him); a free tank's spot pulled into taunt reach adds `reaper`, a walk detouring or held by a Soul Shriek cone ends `cone`, a healer's walk held to heal, in phase three only for a Harvest Soul's victim, ends `heal`, one stopped for an Ice Sphere `sphere` |
| `lk.taunt` | per tank, DK, paladin | `reaper`, `back`, `return`, `spirit`, `vile`, `add`, `emerge` with the unit, `none` |
| `lk.pickup` | per tank, DPS DK | the ghoul holder's pickup: `dnd`, `boil`, `clap`, `swipe`, or `grip`, `shield`, `throw`, `faerie` with the ghoul, `defense` with the member; `walk <rule>` into its reach; `none` |
| `lk.plague` | per bot | `walk <add>`, `delivered <add>`, `isolate`, a pile plague isolating: `far` (no run reaches the pile before the first tick), `stranded` (no walk found); `none` |
| `lk.cure` | per priest, paladin, shaman | `delivered`, `addtank`, `isolated`, `emergency` with the carrier, `totem`, `none` |
| `lk.enrage`, `lk.silence` | per hunter; per priest, paladin | the Shambling casting or holding an Enrage; the silenced member; `none` |
| `lk.trap` | per bot, heroic | `dodge`, `step` (off a step's trap on its way), `reach`, `hold` with the trap, `none` |
| `lk.boundary` | per melee DPS bot | `step` (inside its 3 yd) or `cone` with the fouling Shambling, `front` (in front of him), `sight` (blind to its pick), `none` |
| `lk.pet` | per bot with a pet, winters | `sent` with the unit, `home` |
| `lk.defile` | the target | the listener's cast, with its 10 yd hazard circle |
| `lk.defilerun` | per bot | `run`, `clear`, `spread` (off a target that does not run), `puddle <defile>`, `none`; up to `f31924e91` also `prespread` |
| `lk.valkyr` | per bot | `dps`, `follow` (ranged stepping after her past 38 yd), `round`, `edge`, `ledge`, `stun`, `slow`, `inferno` with the Val'kyr, `none` |
| `lk.drop` | per bot a Val'kyr takes | `carried`, then as she lets go `fall` (no floor under it) or `floor`, `body` for one dead in her arms |
| `lk.alone` | per warlock, hunter and mage dealer | in her arms its `teleport`, `disengage` or `blink` (nobody called), or `called` with `spell`, `cooldown`, `cost`, `form`, `circle`, `reach` or `floor`; `none` |
| `lk.back` | per bot a Val'kyr takes | after a `fall`: `cast <spell>`, the spell once it stands, or `failed` with `not ready`, `out of reach`, `too late`, `refused` (the first of these stays) or `short` (off the floor after the cast); `none` |
| `lk.siphon` | free tank, heroic | the siphoner after each taunt, `none` |
| `lk.vile` | per bot | `soak`, `trap`, `sacrifice`, `none` |
| `lk.harvest` | per victim, normal | `warden`, `kick`, `maim`, `stun`, `inferno`, `dispel`; `bear` and `rage` towards Bash, `caster` out of a form, `stance` for Pummel; `heal` Terenas, `self`, `nuke` a healer on the warden; `none` |
| `lk.drainheal`, `lk.drainsave` | traced set, healer bot; traced value | the healers kept on the victim in the drain; who gives it an outside cooldown, `0` |
| `lk.bombdodge` | per bot, heroic Frostmourne | the leader's `safe`, `dodge`, `stuck` (it takes the walk with the fewest blasts; before round 62 it stood); `none` |
| `lk.raise` | traced map, druid | the member it raises inside Frostmourne |
| `lk.rebirths` | traced value, heroic | the Rebirths ready now, those kept for a trip among them |
| `lk.target` | per bot | rule and unit: `skull`, `outro`, `valkyr`, `early` (a Val'kyr before the grab), `warden`, `wicked`, `frostmourne`, `held`, `brake`, `winter`, `sphere`, `spirit`, `spiritbrake`, `leftover`, `walkback`, `redirect`, `boss`, `infeststop`, `emerge`, `loose`, `add`, `frenzy`, `help`, `none` |
| `lk.defensive`, `lk.humancall` | per tank | the button (outside the winters: only a save's), `strong <button>` in Soul Reaper's haste in phases one and two, `idle`; the call to a human tank |

Change-only per bot; units are guid counters. Traces before plan decision 323 also carry the `focus`
stand and target. Up to `c144511db` one `lk.step` counted the whole raid's steps, so `386 steps` and `--aims`' trap steps read
none there and `386 end` does not apply.

`tools/botobs/bosses/the_lich_king.py --help` says what each flag prints; `--guide` holds each tactic and
plan decision against its threshold, and `--window <report>...` runs over every pull a window report
lists. `--aims` counts the second winter's spheres burst before and after its Quake, and who the storm hit three times or more in its first 8 s. A Shambling's aura is not traced, so the plague on one is read off its health drops.
