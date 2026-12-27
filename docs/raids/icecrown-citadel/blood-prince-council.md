# Blood Prince Council

Boss id 7, slug `blood-prince-council`, prefix `bpc.` ([README](README.md)). Code: stem `BloodPrinces`
(`src/Ai/Raid/ICC/BloodPrinces/`); nodes `icc bpc` dodge, nitro, raid cover, lance external, flame defensive, prison
defensive, lance defensive, dispel, tank defensive, ball wait, ball, prince taunt, nucleus, soak, misdirect, target,
frost presence, stand, brake, hands off, holder buff, keleseth heal; multipliers `icc bpc` splash, brake, direct hit,
hands off. The stand and frost presence nodes, the tick and the `icc bpc` `stand hold`, `presence hold` and `opening
still` rows also run between pulls within 80 yd of the room. Core: `boss_blood_prince_council.cpp`.

## Mechanics

Ids and damage are 10N/25N/10H/25H where they differ; code remaps a difficulty row through `GetSpellIdForDifficulty`.
Every area is a creature's or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Three princes | Valanar 37970, Keleseth 37972, Taldaram 37973, guid slots 21/19/20. Any engage pulls all three in one update; Valanar's sets `IN_PROGRESS`, his death is `DONE`, one death kills the others. Taunt DR (`flags_extra` 0x80000); immunities -361 block neither taunt nor attack-me. Berserk at 10 min; leaving the ellipse round (4660.95, 2769.19), 85 by 60 yd, evades them | 2-3 tanks: one on Valanar and Taldaram, one on Keleseth, or one each; spots picked in advance; a warlock can tank Keleseth. The sheet: a tank on Keleseth, one on Valanar, a fury warrior on Taldaram, Valanar and Taldaram on top of the stairs | Tank roster (`bpc.tank`), a stand-in on Keleseth at 25H or with one living tank; recovery taunt below DR level 3, generic taunts blocked; threat brake on the empowered prince (`bpc.brake`) |
| Invocation of Blood 70952/70981/70982 | Only its holder takes damage; the others sit at 1 hp, so execute spells light up on them, and damage on them becomes threat. Valanar at the pull, then at 45 s and every 46 s on to a random one of the other two, the last, Valanar again, by a 25 yd/s missile; the next takes the current one's health | Kill the empowered one | Resolver on the empowered prince (`bpc.phase`, `bpc.target`) |
| Kinetic Bomb 72053 | 1.5 s cast at 18-24 s, then every 30.5 s (10) or 20.5 s (25). A bomb 38454 appears 20 yd above its Kinetic Bomb Target 38458, at a random point within 50 yd of Valanar, falls 2 yd/s (heroic 3) and explodes within 2 yd of that target: 72052 10.8-13.2k/12.6-15.4k/16.2-19.8k/18-22k and a knockback within 50 yd, 36 yd on level floor (heroic 42), that throws a tank 20-60 yd off his spot. A damaging hit, melee included, never periodic or a DoT's application (Unstable 72059, `spell_proc` `SpellTypeMask` 1), gives it Kinetic Bomb Knockback 72087 for 3 s and lifts it 2 yd/s until 3 s after the last hit. Combat reach 0, so melee hits it within 5 yd, height included. Despawns after 60 s | A hunter or three pets juggle | One duty bot per bomb (`bpc.bomb`), one in reach first, melee only when no ranged one is free, else the first to arrive, walking into reach before its window, Nitro Boosts on a long walk (`bpc.nitro`), one shot at a time from 7 s before it lands, rising or not, peaking under 18 yd (`bpc.juggle`); one pet per bomb (`bpc.petbomb`), on it only in that window; nobody else touches it; spells that deal no damage held on it; Divine Hymn after a landing (`bpc.hymn`) |
| Shock Vortex 72037 | 1.5 s cast at 15-20 s, then every 18-23 s while Valanar is not empowered: a vortex 38422 within 13 yd of a random player; from 4.5 s on, 71944 8k/10k/10k/12k and a knockback within 12 yd (36 yd, heroic 42) every 1.5 s, for its 30 s | Stay out; tanks move the princes off one | A healer or ranged bot leaves its place only for one within 12.75 yd (Layout); a stand or nucleus walk (place, spot, walk-in, scatter, nucleus) whose straight line cuts deeper into a vortex's 14.25 yd than either end goes via the cheapest of 16 points 15.75 yd off the nearest such vortex (19.25 if none fits), both legs clear of every vortex, on floor within 2.5 yd of the ends' heights and in sight; with none, it hops to the point whose clear first leg opens the line to its stand most, by 0.5 yd or more, past every other vortex; else, outside an urgent walk (Layout), a bot 12.5 yd clear of every vortex stops where it stands (`wait`), any other walks straight (`bpc.detour`); a bot without a place, or with no clear one to walk to, dodges, forced, cutting a cast (its hits cost more than any cast), melee to a clear spot in their melee range, else anywhere clear (`bpc.dodge`); a non-tank melee bot owning no prince, its target a prince within 12.5 yd plus melee range of a vortex or its straight line to him cutting deeper into one, moves to it only by a straight walk to a clear spot in range keeping 12.5 yd off every vortex, else by the detour to the nearest clear spot in range, never cutting a cast (`rejoin`), never by reach, set behind, flank or charge (`icc bpc melee vortex hold`) |
| Empowered Shock Vortex 72039 (73037-73039) | Empowered, every 30 s instead: a 4.5 s cast (heroic 4), then 5k to every player within 30 yd of him and 72038 5k/6k/7k/8k plus a knockback of 18 yd (heroic 27) within 12 yd of each of them | Everyone 12 yd apart; melee scatter toward the back, onto the dais; Divine Sacrifice on each | Every bot but the princes' owners and tanks that would share a hit runs to the spot in reach that shares fewest (Layout; `bpc.place` `scatter`, `bpc.hits`); Divine Sacrifice (`bpc.hymn`) |
| Shadow Lance 71405, Empowered 71815 | Keleseth casts from 10 yd off his victim, 1.5 s casts: 15.6-16.4k/17.1-17.9k/18-19k/19-20k; empowered 78-82k/85-90k/90-95k/95-100k | Tank him; save cooldowns for his phase; externals on his tank, most of all under 3 nuclei; heal his tank early | His tank chains buttons through his phase (`bpc.defensive`); a stand-in spends `icc.personal` on a lance that would leave it under 25%; a healer's external on that victim; healers top his owner under 3 stacks (`bpc.kheal`) |
| Shadow Resonance 71943 | Every 10-15 s a Dark Nucleus 38369 at a random point within 60 yd of him, kept if past 35 yd and inside the room (x > 4585, y 2716-2822), else moved to the farthest such point in sight on that line. Area searches skip it (immunities -363), yet Death and Decay ticks (52212), cleaves and chains land on it; it takes the last unit to hit it directly (500M threat), chases it at 10 yd/s about 4 yd off, and beams 71822 on it within 15 yd: -35% shadow taken, 1k a 3 s tick, one per nucleus. A taunt lends it for 3 s only: it matches the top threat, on a fresh one a healer's from healing its victim. It damages itself (72980, 4k a 3 s tick) and dies in 75 s untouched | Keleseth's tank holds up to 6; nobody else touches them | His owner hits them within 30 yd and walks toward one (`bpc.nucleus`); nobody else or any pet touches one; area damage held near them |
| Glittering Sparks 71806 → 71807 (72796-72798) | 12-15 s, then every 15-25 s, a 104° cone (10N 60°) 90 yd ahead of Taldaram: fire, then a magic fire DoT and slow, 8 s and 20%, heroic 10 s and 40% | Dispel at once, Mass Dispel on several | The nearest priest or paladin bot within 30 yd dispels each carrier (`bpc.dispel`) |
| Conjure Flame 71718, Empowered 72040 | 3 s cast at 20 s, then every 20-25 s, or 15 s empowered. A ball 38332 (empowered 38451) appears on him 5 yd up at the cast's start, marks a random player more than 10 yd from him and chases it at 11 yd/s from the cast's end by 1000 threat on the mark (a live Misdirection or Tricks of the Trade on the mark passes it on), then by threat, so healing threat can switch it; on contact Flames 71393 7.5k/10k/10k/12k within 15 yd, through immunities (`SPELL_ATTR0_NO_IMMUNITIES`) | Victim moves away from others | The victim walks 16.5 yd clear of everyone, else to the least crowded node within 28 yd (`bpc.ball`), moving for nothing else; Misdirection and Tricks of the Trade blocked |
| Ball of Inferno Flame | Carries 71756 (row 2232), 20 stacks on 10-man and 25 on 25-man, each adding 3520/3200/5280/4800 fire to the explosion; every 0.2 s Empowered Flare 71708 1k/1k/1.5k/1.5k hits players within 10 yd, and each player hit takes a stack | Melee in its path, ranged shuffle in, victim runs straight away through ranged; defensive cooldowns on the catch; Aura Mastery (Fire Resistance) before it lands | Before its chase nobody outside 16.5 yd of it walks within (`bpc.wait`); up to 3 soakers that reach its path in time, melee first, stand in it short of the victim and hold there, dealt again when it switches victim (`bpc.soak`); the victim steps straight away and spends a magic button or Dispersion on a catch that would leave it under 25%, else a healthstone on a lethal one (`bpc.flame`); Aura Mastery (`bpc.hymn`) |
| Shadow Prison, heroic | Valanar's 73001 ticks on every player each second, and on a moving one 72999 stacks: 350 plus 500 a stack, gone after 10 s still | Move only when needed; a defensive for any long move | Generic movers held all fight; only the encounter's movers and reach move a bot; a personal button on a lethal move; at 6 stacks a bot out of every vortex and with no Empowered Shock Vortex cast, ball, soak or bomb walk due moves only to dodge until they clear (`icc bpc prison rest`, `bpc.rest`), a prince's owner only outside Keleseth's phase with all its princes on it and a healer within 38 yd, its nucleus walks held too, not its grab casts in reach |

## Layout

Tank spots, opening nodes and the ball walk's fallback are points of one triangular lattice with 13.5 yd sides (12 yd
vortex plus two 0.75 yd park tolerances; neighbours sit 13.499 yd apart); own places stay within 8 yd of one. Nodes 1-42
are navprobed with `--nav 0x09` to within 0.1 yd, and each sees nodes 1 and 42, Keleseth's spot and his place 10 yd east
of it (164 `los` rays); paths to the dais nodes are normal. Stands park within 0.75 yd and walk back past 2.5. The floor
is flat at 361.16 out to 45 yd from (4638.71, 2769.37); the dais east of x 4662 climbs the stairs to 364.1 on top. Over
the west part sit the gallery (z 384.7, its Darkfallen still up) and the Blood-Queen 37955's floor (her spot z 402.2):
her engage while the council lives teleports the raid out (Light's Hammer Teleport 70781), a reset. A walk whose goal
lies over 2 yd under the dais can drop the bot through it to the ground 270 yd below, so nucleus, soak, bomb and own
place goals take their height from the room's floor (`OnRoomFloor`: z 361.16 to 364.1, 2 yd slack each way), or there is
no walk.

- **Tank spots**: Valanar (4678.38, 2762.50, 364.09) on top of the stairs, node 9, never dealt before the pull, with
  Taldaram too while one tank holds both; Taldaram's own owner (4678.38, 2749.00, 363.80), node 5, 13.5 yd south, a
  human's too beside a bot holding Valanar alone, an opening node otherwise; Keleseth (4655.00, 2789.50) at the stair
  foot, 35.7 yd from Valanar's, outside his 30 yd. A heroic stand-in never brings him there: he is fought near the
  room's centre, in his phase at about (4648, 2776).
- **Own places** (`Jobs/BloodPrincesPlaces.cpp`, `bpc.place`): every healer and ranged bot that owns no prince keeps the
  spot it stands on, all fight, and leaves it only
  - for a Shock Vortex within 12.75 yd, to the nearest spot 13.5 yd clear, still inside after 2 s urgent (forced,
    cutting a cast);
  - for its duty bomb, to 2 yd inside shot reach (Kinetic Bombs), urgent in the last 5 s before it lands;
  - after 1 s out of reach: a caster over 33 yd or a hunter over 38 or under 7 off the empowered prince (their 30 and 35
    yd spells plus both combat reaches, 1.5 and 1.75), or out of his sight; a healer (heals pick targets out to 38.5)
    with under half of the other living members within 38 yd, or a prince's holder out of its own 38 yd with no other
    healer in reach of him (two for the empowered prince's), to the nearest spot in reach with 2 yd to spare;
  - for an Empowered Shock Vortex cast it would share, urgent. One deal covers every bot but tanks and owners, most
    crowded first, over two rounds: the nearest spot that shares fewest vortex hits, given and taken (a neighbour within
    12.75 yd, both within 31.5 yd of Valanar), within 28 yd and what it runs at 7 yd/s in the cast left less 0.25 s, a
    ranged bot still in reach of him and of its bomb.

  It stays where that walk, a ball, a soak or a throw ends; melee go back to the prince. A walk called off, by an
  Empowered Shock Vortex cast or a lost goal, stops at once. Spots lie within 45 yd, on the room's floor, in sight and
  13.5 yd off every vortex. With none in reach there and the empowered prince over 45 yd off, it walks 20 yd nearer him
  and looks again: a bomb throws some to the far end, where whole ranged groups stood out of reach for 40 s.
- **Nodes** (`ICC_BPC_NODES`, 49): 42 is the stair foot below Valanar's spot; 43-49, the stage, are every node from 43
  on (keep them last): 43-47 and 49 behind his spot, 48 on the south stairs. Dealt before the pull only (Opening), a
  healer or ranged bot each: healers off the stage and, while a node outside it reaches a tank spot, out of 28 yd of
  Valanar's spot, each tank spot in use reached within 36 yd (held to 38) by half of them rounded up; ranged the nearest
  20-28 yd (hunters 32) off his spot, held from 18 to 31 (35), a stage node only with no other free.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
vetoes in `BloodPrincesDefinition.cpp` and `Classes/BloodPrincesMultipliers.cpp`. **User call** marks a choice only the
user changes. Commits name the build a figure comes from.

### Tanks and spots

- **The sheet's tank jobs** (`bpc.tank`, user call): a tank on Keleseth, the design's blood DK where it has one, the
  other on Valanar and Taldaram, on top of the stairs; Keleseth at the stair foot. Tried: stair-foot spots 40.5 and 51
  yd apart, out of ranged reach of each other.
- **At 25H two tanks split Valanar and Taldaram** and a stand-in takes Keleseth (user call): the pair's swings landing
  together killed a tank holding both in 14 of 30 pulls, over the quarter the user set.
- **The sheet's fury warrior on Taldaram is out** at both sizes: it died in all 60 pulls on `f094c7a60`, one swing
  out-hitting its health.
- **An owner of two princes hits the one without the Invocation** whenever its threat lead thins (`lead`): with the
  owner on Valanar only, healing threat took Taldaram to a healer within 4 s in 8 of 30 pulls. Its taunt goes there
  first too, and waits for one still walking in: spent on Valanar with Taldaram 30-33 yd off, it left him on healers for
  6 s. Righteous Defense covers a paladin's cooldown, only while nothing else attacks that member.
- **It builds threat before its first walk to its spot** (`bpc.lead`): a taunt lends a prince for 3 s, and the walk
  lands no hit. He turned on healers in 10 of 30 pulls, killing one in 9.
- **A tank whose spot a Shock Vortex covers stands at its edge**: with no stand it was 34 s off its spot.
- **Keleseth's melee owner is let go within 15 yd of him**, not 12: he casts from 13 yd off, so a tank parked on its
  spot held him by taunts alone and braked bots' DoTs took him.
- **A tank's own prince, a stand-in's nucleus and a bomb shot outrank a player's skull**: the bomb would land, the
  prince go to a damage dealer.
- **The brake** (`bpc.brake`) holds damage dealers from 90% of the owner's threat: past taunt DR level 3 a prince comes
  back on threat alone. Outside Keleseth's melee range (3 yd of slack) from 110%: there he turns only at 130%.
- No Berserk pacing: all three berserk at 10 min whatever the bots do.

### The Keleseth stand-in

- **A DK, else a paladin, else a warlock** (user call), against Warcraft Tavern's and Wowhead's warlock: with 26-31k
  health it died in all 30 pulls, and with no taunt the next one couldn't take him back. No other melee, since he casts
  from 10 yd. None beside a human tank, who takes what the bots leave.
- **It wears Frost Presence and gets the opener's Misdirection** (`bpc.presence`, `bpc.misdirect`, user call): in Blood
  Presence it built 2.9k threat a second against 5-6k on kill videos, and he sat on a member not holding him in 19 of 28
  kills. It costs the DK 13% of its damage.
- **It stays where its last grab left it** (`stand-in stay`, user call), walking only for nuclei and back into healer
  reach: every walk stacks Shadow Prison, which killed 9 of 26. Once he has been off it 5 s it walks back into taunt
  range, once per loss (`bpc.regain`, user call; lane may tune).
- **In his phase a melee one walks into his melee reach**, once per hold (`bpc.walkin`, user call): from 13 yd it held
  him on taunts alone. A ranged one deals its full damage from where it stands.
- **With a nucleus in reach it holds still for the hit**: it walked to one already in reach and back before the hit
  landed, up to 63 times.

### Dark Nuclei

- **Only Keleseth's owner touches them, by a damaging hit, never a taunt** (`bpc.nucleus`): a taunted one drifts to a
  healer as the aura fades. The hit also needs its bot turned: Death Coil's script refuses a target behind, and
  `CastSpell` doesn't turn it.
- **Six at most**: past that the ticks cost more than the cut saves.
- **It walks for them in his phase too**: one lives 75 s and spawns 35-60 yd off him, so an owner that only holds loses
  one every 10-15 s, and most of the stand-in's lance deaths came just after one aged out.
- **It picks from the core's room box**, not a circle round the room: 227 of 746 spawned past a 55 yd one.
- **Everybody else's hits are kept off** on every action and pet (`hands off`), not only by the resolver: wands, DoT
  ticks and pets took 409 in 60 pulls. Area searches skip a nucleus, but a cleave or chain lands on it, so near one
  pets' splash autocasts go off (`bpc.petsplash`) and tanks other than Keleseth's hold area and chained hits, Hammer of
  the Righteous and Avenger's Shield too. Keleseth's own tank keeps its area damage: a held nucleus lost 2.5% health a
  second whoever held it, and no Swipe landed on one.
- Army of the Dead, a non-tank's Death and Decay, DoTs cast on attackers and Blade Flurry are blocked for the same
  reason, or because they reach a prince without the Invocation.

### Places for casters and healers

- **Everybody keeps its own place all fight, no stack in any phase** (`bpc.place`, user call, over the sheet's stacks):
  stacks and nodes dealt anew walked healers and ranged 4,322 yd a pull, 21-35 yd at each change of prince, and every
  Shock Vortex on the stack moved about 14 bots. Fifteen kills on video keep one place. Replayed, own places walk 1,612
  yd and take 13 Flames hits a pull (50).
- **A Shock Vortex moves only those within 12.75 yd.** Walks go round one, in a hop where no single point clears both
  legs, and wait where none does (`bpc.detour`): 314 of 315 vortex hits on them landed while they walked, nearly all on
  a stand walk. A bot already inside, or scattering, walks on.
- **Healers walk after a prince's holder nobody reaches**: a bomb landing throws him 34-36 yd.
- **At an Empowered Shock Vortex one deal covers every sharer**, on free points, nearest spot sharing fewest hits
  (`bpc.hits`): dealt one by one to lattice nodes, half the melee shared one. Melee scatter for the cast only.
- **A melee dodge ends in melee range** and melee rejoin only by a line clear of vortices: reach walked them back in
  after about 90% of their hits.
- **Opening spots before the pull** (user call), only where node and walk keep 26 yd off every prince. A lattice, not
  rings round Valanar: a 25-man ring left the room.

### Shadow Prison, heroic

- **Generic movers are held all fight**, not past a stack count.
- **Bots rest at 6 stacks** (`bpc.rest`): it killed 272 in 29 of 30 pulls, 40-45% of the damage from walks no duty
  forced. Owners rest outside Keleseth's phase (user call), but not with a prince off them or no healer in 38 yd.
- **A moving bot spends a personal button** (`bpc.prison`) when the next 3 ticks would leave it under 25%, but
  Keleseth's owner never in his phase: its buttons go to his lances.
- **Nitro Boosts only where a walk decides a death** (`bpc.nitro`, user call): a thrown owner over 20 yd off its spot, a
  bomb's bot out of reach.

### Kinetic Bombs

- **A shooter fires from 7 s before landing, rising or not** (`bpc.juggle`, user call), as a hit during the 3 s of lift
  starts them anew; from out of reach, and pets, within 5 s, unlike the guides' all-fight pets: juggled all fight bombs
  climbed to 77 yd, and a flying pet reached the Blood-Queen, which teleports the raid out. The window is time to
  landing, as heroic bombs fall faster.
- **Nobody hits a bomb whose lift will peak over 18 yd**, pets included: chains of Firebolts on rising bombs took 16 of
  275 over 25 yd.
- **No second cast while a shot flies**: its lift would be wasted.
- **A bomb that went off frees its bot and pet after 1 s**: some stay 5 s more, unselectable, and held them.
- **Only damaging hits lift one**, so mages rank above other casters and spells that deal no damage are held on it.
- **A shooter in reach outranks the class order; with none, the one that arrives first**, its cast in progress counted:
  66 of 121 landed with the bot out of reach. It walks in before its window, turning up to 80 degrees round the bomb
  where a Shock Vortex covers the straight spot. Melee only when no ranged bot can: they reach it only at 5 yd.
- **Starfall is blocked**: its stars climb bombs at any height.
- **Height comes from its own Kinetic Bomb Target, never the map under it**, which can be an upper floor.

### Balls of flame

- **The victim walks clear of everyone and moves for its ball alone** (`bpc.ball`): 559 of 1011 chases had another walk
  between their steps. From an Inferno ball it goes straight on, so the soak path stays straight.
- **Nobody walks within 16.5 yd of an Inferno ball before its chase** (`bpc.wait`): marks walking in brought the Flames
  into the raid, 15 balls killing 97.
- **Three soakers, only from bots that reach the path in time**, dealt again on each victim switch (`bpc.soak`): 106 of
  134 balls switched. They soak through an Empowered Shock Vortex: an unsoaked 25H ball is 132k on the victim, a shared
  vortex 8k.
- **Misdirection and Tricks of the Trade are blocked all fight** but for the opener's and the one on Keleseth's holder:
  the core passes a ball's 1000 fixation threat through a live redirect, so it turned on the main tank in the melee, 6
  balls killing 43. An unspent one is taken off at 0:15, before the first ball.
- **The victim's button is never an immunity or Cloak of Shadows**: Flames ignores the first and always hits.
- A ball or soak walk replaces any other walk in flight, which the movement gate refuses otherwise
  ([pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)).

### Idle princes

A prince without the Invocation sits at 1 hp and takes no damage, so executes, wands and pets went on him (a median 113
casts a pull), each only threat on him. Nobody but his owners touches him, a skull on him is ignored, and area damage is
held within 12 yd. A Searing Totem takes the nearest enemy itself; keeping one off would mean a placement rule.

### Covers and heals

- **Divine Hymn follows a bomb landing** (`bpc.hymn`, user call), Divine Sacrifice stays on the Empowered Shock Vortex.
  The tick deals the priest, which stops walking and breaks a cast, since a moving bot can't start a channel and one
  mid-cast sees no trigger. Not mid-knockback (a stop cuts the spline in the air), nor a ball's victim or soaker. A
  landing reads as the bomb going unselectable, or gone under 6 yd over its target: shots kill most at once. Not one
  gone at 59 s, which despawned.
- **Divine Sacrifice only with Divine Guardian**: alone its redirect only drains the paladin.
- **One Aura Mastery a Taldaram phase**, from the Fire Resistance Aura's holder: it doubles only its caster's own aura.
- **Healers top Keleseth's owner under 3 stacks** in his phase (`bpc.kheal`, user call): in 8 of 30 pulls did 80% of the
  empowered lances find it at 90% or more.
- **Beacon of Light and Sacred Shield follow his holder in his phase** (user call): both pick a tank spec, so a stand-in
  got neither.
- **Externals** on his victim count Shadow Resonance first; no Hand of Protection on any prince's owner, as an immunity
  drops the prince off it.
- **Mass Dispel from 3 carriers of Glittering Sparks** (`bpc.massdispel`, user call; lane may tune), counting those one
  cast covers.
- **Lust while Valanar or Taldaram is empowered** (user call), so in the opener: held for Keleseth's phase it was cast
  in 2 of 30 pulls, as the shared lust waits for a boss a tank spec has held. His phase is also the slowest. The splash
  hold and the brake let it through: both read an area buff as area damage, and at normal, with two princes on one tank,
  that kept it back in half the pulls.

## Cheats

None. The old floor snaps (an assist tank 6 yd off the floor, a bomb shooter above Z 371.2, through `NearTeleportTo`)
are gone: knockbacks land on the floor by themselves.

## Known gaps

- A warrior owner grabs only with Heroic Throw, once a minute: Shoot and Throw auto-repeat, which would keep it off
  Keleseth.
- A DK owner walks to a nucleus only with 40 runic power for Death Coil: Icy Touch reaches 20 yd.
- A stand-in takes Keleseth with no Shadow Resonance at the pull, 15.6-20k a lance until its first nucleus 10-15 s in
  (`icc.personal`, its deaths). A warlock or other ranged stand-in, with no class taunt, takes him off the main tank by
  damage alone, which turns into threat on him. With no DK, paladin, warlock or ranged DPS bot nobody holds him.
- A stand-in may not outlast a 25H Empowered Shadow Lance: a nucleus comes every 10-15 s (and lives about 75 s), so it
  holds 3 at most at his first phase (0:46), and each stack keeps 65% of the 95-100k: 63k at one, 41k at two, 27k at
  three, before resists. Once he leaves it he turns on healers by healing threat.
- Keleseth's owner grabbing by spell (a tank, a DK or paladin stand-in) still loops between nucleus and spot walks: 72
  switches on `4f95646ef` `631_9` (25N), moving 146 of 311 s. At normal it costs uptime. On heroic it is rarely still
  the 10 s that clears Shadow Prison: on `6e62e1cd2` (25H) the first DK stand-in took a median 255k of it a pull
  (33-534k), 42% after nucleus walks, 27% after melee reach to Keleseth, 13% after stand walks, and 9 of 26 died to it.
  In his phase his owner never rests: on `f12edcb70` (25H) it took 1.1M a pull, 73% from walks at 6 stacks or more.
- A resting bot can sit out of reach of its target or heal target for the 10 s its stacks take to clear; a resting owner
  off its spot (a bomb throw) drags its princes with it.
- A melee bot with no clear spot in range, straight or round the nearest vortex in its way, waits out of range until the
  vortex ends.
- A stand or nucleus walk with no clear point round the nearest vortex in its way (a second vortex close by, a wall)
  waits for the vortex to end (`bpc.detour` `wait`), and from within 12.5 yd of a vortex or in a scatter walks straight
  through it (`blocked`).
- Own places read reach only: totems, auras and group heals that fall short of a spread raid are not counted.
- A place cut off from every reachable spot within 45 yd of the empowered prince stays out of reach and looks again each
  second.
- A bomb's shooter on the stage with no spot in reach of both its bomb and the empowered prince keeps to the bomb: mages
  stood 43-52 yd off Keleseth for 25-45 s of his phase (`631_379`, `631_394` on `aeb1f818d`).
- The splash hold also keeps auras, shouts and Horn of Winter back within 12 yd of an idle prince: they read as area
  damage. About two bots a pull at normal.
- Valanar's tank holding both (normal, or 25H with one living tank) takes their paired swings (`--swings`).
- Only a paladin owner has a second taunt: a warrior's Mocking Blow and a bear's Challenging Roar go unused, so with the
  taunt on cooldown a prince stays where it turned (`--opening`).
- An Inferno ball can still explode among healers and ranged: a ball follows threat, so healing threat switches it,
  mostly to a healer (77 of 156 Inferno and 130 of 344 plain balls on `f6aff54e5`, one killing 13 at 25N), worst when a
  Kinetic Bomb landing has just knocked them together (25N, 8-19 Flames deaths at once on four pulls of `f094c7a60`).
- The keep-out reads only a walk's end: a path crossing an Inferno ball's 16.5 yd to a point beyond it goes on.
- No node's sight of the stair-top spots (nodes 5 and 9) is checked; an own place
  checks its floor and sight in the game, never its path.
- Whether a pet held to the shot window and a melee bot's reach get under a bomb before it lands needs a pull (`--bombs`
  pet, `--landings`). No DPS bot in 60 yd and no pet: the bomb lands.
- A duty bot mid-cast sees its window only once that cast ends (the AI sleeps through it), then may cast a 2 s spell
  plus flight at the bomb: on `3a80eba9f` 25 of 121 25N bombs landed on the floor with the bot in reach. The walk spot
  is not navprobed: an obstacle on the line ends the walk short.
- Keleseth's tank keeps its second-target and area hits: its glyphed Maul (bear) or Heart Strike (DK) on him also hits a
  nucleus beside him, shortening its life. A totem (Searing) is never steered off a nucleus or bomb.
- Aura Mastery covers one of the two or three Inferno balls of a Taldaram phase.
- A stand-in's own immunity (a mage's Ice Block) still drops Keleseth off it.
- Melee still share about 4.5 hits an Empowered Shock Vortex at 25H in the replay: they start in one pile, and the cast
  leaves them 26 yd to run.
- On the Inferno catch a class with no magic row (warlock, hunter, mage, rogue) has only the healthstone, which saves
  few: of 150 deaths with no button ready (700 pulls) its 4.3k covered 11, and 123 took a ball with stacks left. Soaking
  is the lever.
- The soak path is the straight line from the ball to its victim; a kiting victim bends it. The fallback node can hop as
  players move. A victim within 17 yd of the ball leaves no path to soak on.
- A ball on a pet fighting a prince lands there: its owner walks clear but never calls the pet back.
- A braked bot's DoTs, bleeds and procs keep building threat (Ignite, Explosive Shot, Wandering Plague, Deep Wounds):
  no cap on a slow owner's threat is a margin, so they take Keleseth off a heroic stand-in (`--flicks`). The DK
  stand-in, staying put while he cast from 13 yd, held him on Dark Command alone: on `347e9b710` (25H) he flicked 193
  times (`631_69`: 3-5 s after each taunt); of 270 empowered lance deaths 71 were stand-ins, 80 others with one alive
  and 103 others within 15 s of one dying; on `eb505e4c1` 137 flicks, the stand-in within 5 yd of him a median 23% of
  his phase. Its walk-in comes once per hold, so after a nucleus walk (they spawn 35-60 yd off him) it fights from 13 yd
  until he next turns on it: on `50b75b0cb` (25H, `icch28`) he flicked to braked ranged with it 13-20 yd off, within 5
  yd of him 7-9% of his phase.
- Glittering Sparks on a carrier with no priest or paladin bot within 30 yd waits for the class dispel nodes; one Mass
  Dispel at a time.
- The brake is blind at a threat wipe, a braked bot idles, and its pet keeps hitting the empowered prince: only the
  bot's own threat is braked (`--brake` against his target changes).
- Humans hold no duty.
- r14: unused `bpcSpreadLockTimers` (`ICCScripts.h`) and the council ids in `ICCData.h` (`NPC_PRINCE_*`,
  `NPC_DARK_NUCLEUS`, `NPC_KINETIC_BOMB1-4`, both balls, `NPC_SHOCK_VORTEX`, the Invocations,
  `SPELL_EMPOWERED_SHOCK_VORTEX1-4`); hoist one walk base, and `CanPayFor` and the dispel pick shared with Rotface.

Not defects: Kinetic Bomb 38775-38777 are 38454's difficulty entries, which `GetEntry` never returns
([pitfalls.md](../../engine/pitfalls.md#detection-that-never-fires)).

## Test runs

Scenario `icc-blood-prince-council` ([raid test runs](../../systems/raid-test-runs.md)): no boss set done (the council
checks none), the room's Darkfallen despawned, the ICC zone buff off at normal and at 30% on every member and pet at
heroic (since `72e8bfe59`). The raid drops at (4590, 2769, 361.16), the intro starts at 100 yd, the princes stand up
about 15 s later, and DC engages an attackable prince on the main tank, which pulls all three. Two tanks and five
healers at 25, two and two at 10. The second tank, the DK (design A) or the bear druid (B, C), holds Keleseth, the main
tank Valanar and Taldaram; at 25H the main tank holds Valanar, the second Taldaram, and a DK DPS stands in on Keleseth.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks. 25N met it on
thirteen builds from `4f95646ef` to `7f46b4b07`, not on `6e62e1cd2`, `f094c7a60` or `f6aff54e5`; 25H on `7f46b4b07` (8,
10, 8, 29 kills), `9aed8c1b4` (10, 9, 8, 28 kills) and `aeb1f818d` (10, 10, 9, 30 kills, median 3:24; 25N 30, 3:20).

25H kills of 30 by tank jobs, before the zone buff: 13 with a stand-in on Keleseth and the other two split
(`f1cd37a61`), none with a fury warrior on Taldaram (`f094c7a60`, `f6aff54e5`), 0-4 with Valanar's tank on both
(`f12edcb70` to `852104884`), 3-7 split again (`347e9b710` to `eb505e4c1`). With the buff: 28 on `72e8bfe59`, 24 on
`490b0daf0`, 30 on `50b75b0cb`.

Deaths at 25H on `9aed8c1b4`: Empowered Shadow Lance 59 (12 pulls), Empowered Shock Vortex 12 (7), Shadow Prison 7 (6),
Valanar melee 7 (3), Taldaram melee 5 (2), Flames 2 (1).

**Open**, ranked:

1. Empowered Shadow Lance at 25H: 28% of the dealers braked on the DK stand-in's thin threat, its stacks falling as nuclei
   age out (`--flicks`, `--standins`, `--beams`).
2. Flames (`--infernos`): an Inferno ball switched to a healer among others.
3. Shadow Prison at 25H (`--prison`): 7 deaths in 6 pulls.
4. Empowered Shock Vortex scatter: `vortex spread` failed all 60 pulls on `50b75b0cb`.
5. Landing bombs throw the tanks off their spots (`--landings`, `--offspot`): most of those out of reach were dealt at
   the bomb's spawn with the window 2-4 s away.
6. Shock Vortex hits (`--vhits`): bomb and vortex knockbacks, and stand walks in on a `none` detour.
7. At 25H Keleseth turns on healers for about 4 s between the stand-in's taunts in the first seconds (`--opening`).

**Next pulls should show**, both sizes holding the done rule: `--changes` prints each change under test with its value
before it, its aim and its back-out, and `--window <report>` the same per roster design over a window's pulls. The aims,
against 30 pulls a size of `aeb1f818d`:

- `bloodlust`: cast 5-10 s into every pull at 25N too (15 of 30, median 2:30), no dealer killed by Valanar's melee in
  the first phase.
- `bomb shots`: 1.5 landings a pull at 25H and 25N (2.1, 1.7), no more cast time than 100 and 79 s, next to no bomb over
  25 yd up (16 of 275, 4 of 274).
- `keleseth threat`: about 15% of the dealers braked at 25H (28), him on a member not holding him in no more than 9 of
  30 kills (4).
- `own places`: ranged out of the empowered prince's reach no more than 12% of any phase at 25H (11/10/13).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `bpc.phase` | per bot | `valanar`, `keleseth`, `taldaram`, `none` while the Invocation flies |
| `bpc.target` | per bot | `nucleus`, `owned`, `recover`, `lead`, `misdirect` (its Misdirection runs, on Keleseth), `bomb`, `skull`, `brake`, `empowered`, `none` |
| `bpc.tank` | per owner | prince bits 1 Valanar, 2 Keleseth, 4 Taldaram |
| `bpc.lead` | per owner | `wait` (fights where it stands to build threat before its first spot walk), `go` |
| `bpc.misdirect` | per hunter | the holder of Keleseth it is dealt to misdirect to, `0` done |
| `bpc.presence` | per DK | `frost`, `due` (holds Keleseth without it), `none` (doesn't hold him, or a tank) |
| `bpc.place` | per healer, ranged | `stay`, walking for `vortex`, `bomb`, `reach` or `scatter` (melee too), `stuck` (no clear spot), `duty` (ball, soak, a shot out of reach), `none` |
| `bpc.hits` | per bot | vortex hits on its dealt spot in an Empowered Shock Vortex cast, `none` outside |
| `bpc.slot` | per healer, ranged | opening node 1-49 (43 on the stage), `0` once pulled |
| `bpc.kheal` | per healer | `focus` (healing Keleseth's owner), `other` (somebody lower under the medium mark), `none` |
| `bpc.nitro` | per bot | one row per Nitro Boosts use: `thrown` or `bomb` |
| `bpc.dodge` | per bot | `melee`, `clear`, `blocked`, `rejoin` (melee walking back into range clear of vortices), `none` |
| `bpc.detour` | per bot | `around` (stand or nucleus walk via a point round a Shock Vortex), `hop` (to a point round it where none clears both legs), `wait` (neither, stops), `blocked` (neither, walks straight), `none` |
| `bpc.rest` | per heroic bot | `rest` (still for Shadow Prison), `none` |
| `bpc.walkin` | per heroic melee stand-in | `walk` (into Keleseth's melee reach in his phase, once per hold), `wait` (that point under a Shock Vortex), `in`, `none` |
| `bpc.regain` | per heroic stand-in | `off` (Keleseth off it under 5 s, or this loss's walk done), `walk` (toward 25 yd off him), `wait` (that point under a Shock Vortex), `in` (in taunt reach), `none` (he is on it) |
| `bpc.bomb`, `bpc.juggle`, `bpc.petbomb` | per duty bot | the bomb, `0` gone; `shoot` (no shot of its own in the air), `walk` (into reach) or `wait`; its pet's bomb |
| `bpc.ball`, `bpc.soak`, `bpc.flame` | per bot | `plain`/`inferno`, `minion` when the ball is on its totem or minion, then `clear`, `away`, `step`, `fewest`, `none`, or `none` alone with no ball on it; soaker `1`/`0`; the Inferno victim's button or `healthstone`, `safe`, `none`, `idle` |
| `bpc.wait` | per bot | `stop <ball>` (walk toward a waiting Inferno ball stopped), the ball's guid counter |
| `bpc.prison` | per bot | heroic button on a Shadow Prison move: a cast or item, `covered`, `channel`, `none` |
| `bpc.hymn` | per priest | `1` dealt Divine Hymn for a landing, `0` released |
| `bpc.hymncast` | per priest | its raid cover check: `due`; holding the dealt one, `channel` (another's Hymn), `knocked`, `cast` (its cast check); `none` not dealt |
| `bpc.nucleus` | per owner | `cast N` (a spell on one), `hit N` (a stand-in's pick), N its stacks; `walk`, `cooldown` (no hit ready in reach), `full`, `none` |
| `bpc.petsplash` | per pet owner | `held` (splash autocasts off near a nucleus), `free`, `none` (nothing to hold) |
| `bpc.brake` | per bot | `1` held, `0` freed |
| `bpc.dispel` | per carrier | the bot dealt to dispel it, `0` done |
| `bpc.massdispel` | per priest | the carrier its Mass Dispel centres on, `0` released |
| `bpc.defensive`, `bpc.humancall` | per tank | the button spent, `idle`; the call to a human tank |

`tools/botobs/bosses/blood_prince_council.py --help` says what each flag prints; `--guide` holds each tactic against its
threshold, from damage, auras, casts and snapshots, so it reads an older build too. `blood_prince_trash.py` reads a
trash file: banner and cheats.

## Blood Prince trash

Boss id 14, slug `blood-prince-trash`, prefix `bpc.`. The state goes `NOT_STARTED` then `DONE` once the four spawns
guarding the Crimson Hall door (201479, 201482, 201646, 201659) die, never `IN_PROGRESS`, and none of the trash is
boss-flagged. So a `UnitScript` in `Shared/ICCScripts.cpp` opens the trace with `RaidObs::MarkPull(map, creature,
"blood-prince-trash")` when any spawn of the Darkfallen Advisor 37571, Archmage 37664, Blood Knight 37595 or Noble 37663
engages a player (18 spawns on 631). The pull that kills the last door guard closes on the `DONE`, as `kill`; any other
closes `idle`. A pet's pull is traced only once one of them engages a player: each fires the hook once, at
`Creature::AtEngage`, on its first target. The strategy has no trash code.
