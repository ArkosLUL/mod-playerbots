# Blood Prince Council

Boss id 7, slug `blood-prince-council`, prefix `bpc.` ([README](README.md)). Code: stem `BloodPrinces`
(`src/Ai/Raid/ICC/BloodPrinces/`); nodes `icc bpc` dodge, nitro, raid cover, lance external, flame
defensive, prison defensive, lance defensive, dispel, tank defensive, ball wait, ball, prince taunt,
nucleus, soak, misdirect, target, frost presence, stand, brake, hands off, holder buff, keleseth heal;
multipliers `icc bpc` splash, brake, direct hit, hands off. The stand and frost presence nodes, the
tick and the `icc bpc` `stand hold`, `presence hold` and `opening still` rows also run between pulls
within 80 yd of the room. Core: `boss_blood_prince_council.cpp`.

## Mechanics

Ids and damage are 10N/25N/10H/25H where they differ; code remaps a difficulty row through
`GetSpellIdForDifficulty`. Every area is a creature's or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Three princes | Valanar 37970, Keleseth 37972, Taldaram 37973, guid slots 21/19/20. Any engage pulls all three in one update; Valanar's sets `IN_PROGRESS`, his death is `DONE`, one death kills the others. Taunt DR (`flags_extra` 0x80000); immunities -361 block neither taunt nor attack-me. Berserk at 10 min; leaving the ellipse round (4660.95, 2769.19), 85 by 60 yd, evades them | 2-3 tanks: one on Valanar and Taldaram, one on Keleseth, or one each; spots picked in advance; a warlock can tank Keleseth. The sheet: a tank on Keleseth, one on Valanar, a fury warrior on Taldaram, Valanar and Taldaram on top of the stairs | Tank roster (`bpc.tank`), a stand-in on Keleseth at 25H or with one living tank; recovery taunt below DR level 3, generic taunts blocked; threat brake on the empowered prince (`bpc.brake`) |
| Invocation of Blood 70952/70981/70982 | Only its holder takes damage; the others sit at 1 hp, so execute spells light up on them, and damage on them becomes threat. Valanar at the pull, then at 45 s and every 46 s on to a random one of the other two, the last, Valanar again, by a 25 yd/s missile; the next takes the current one's health | Kill the empowered one | Resolver on the empowered prince (`bpc.phase`, `bpc.target`) |
| Kinetic Bomb 72053 | 1.5 s cast at 18-24 s, then every 30.5 s (10) or 20.5 s (25). A bomb 38454 appears 20 yd above its Kinetic Bomb Target 38458, at a random point within 50 yd of Valanar, falls 2 yd/s (heroic 3) and explodes within 2 yd of that target: 72052 10.8-13.2k/12.6-15.4k/16.2-19.8k/18-22k and a knockback within 50 yd, 36 yd on level floor (heroic 42), that throws a tank 20-60 yd off his spot. A damaging hit, melee included, never periodic or a DoT's application (Unstable 72059, `spell_proc` `SpellTypeMask` 1), gives it Kinetic Bomb Knockback 72087 for 3 s and lifts it 2 yd/s until 3 s after the last hit. Combat reach 0, so melee hits it within 5 yd, height included. Despawns after 60 s | A hunter or three pets juggle | One duty bot per bomb (`bpc.bomb`), one in reach first, melee only when no ranged one is free, walking into reach before its window, Nitro Boosts on a long walk (`bpc.nitro`), shooting it within 5 s of landing (10 yd over its target, heroic 15; melee add their walk) while it carries no knockback (`bpc.juggle`); one pet per bomb (`bpc.petbomb`), on it only in that window; nobody else touches it; spells that deal no damage held on it; Divine Hymn after a landing (Raid covers) |
| Shock Vortex 72037 | 1.5 s cast at 15-20 s, then every 18-23 s while Valanar is not empowered: a vortex 38422 within 13 yd of a random player; from 4.5 s on, 71944 8k/10k/10k/12k and a knockback within 12 yd (36 yd, heroic 42) every 1.5 s, for its 30 s | Stay out; tanks move the princes off one | A healer or ranged bot leaves its place only for one within 12.75 yd (Own places); a stand or nucleus walk (place, spot, walk-in, scatter, nucleus) whose straight line cuts deeper into a vortex's 14.25 yd than either end goes via the cheapest of 16 points 15.75 yd off the nearest such vortex (19.25 if none fits), both legs clear of every vortex, on floor within 2.5 yd of the ends' heights and in sight; with none, it hops to the point whose clear first leg opens the line to its stand most, by 0.5 yd or more, past every other vortex; else, outside an urgent walk (Own places), a bot 12.5 yd clear of every vortex stops where it stands (`wait`), any other walks straight (`bpc.detour`); a bot without a place, or with no clear one to walk to, dodges, forced, cutting a cast (its hits cost more than any cast), melee to a clear spot in their melee range, else anywhere clear (`bpc.dodge`); a non-tank melee bot owning no prince, its target a prince within 12.5 yd plus melee range of a vortex or its straight line to him cutting deeper into one, moves to it only by a straight walk to a clear spot in range keeping 12.5 yd off every vortex, else by the detour to the nearest clear spot in range, never cutting a cast (`rejoin`), never by reach, set behind, flank or charge (`icc bpc melee vortex hold`) |
| Empowered Shock Vortex 72039 (73037-73039) | Empowered, every 30 s instead: a 4.5 s cast (heroic 4), then 5k to every player within 30 yd of him and 72038 5k/6k/7k/8k plus a knockback of 18 yd (heroic 27) within 12 yd of each of them | Everyone 12 yd apart; melee scatter toward the back, onto the dais; Divine Sacrifice on each | Every bot but the princes' owners and tanks that would share a hit runs to the spot in reach that shares fewest (Own places; `bpc.place` `scatter`, `bpc.hits`); Divine Sacrifice (Raid covers) |
| Shadow Lance 71405, Empowered 71815 | Keleseth casts from 10 yd off his victim, 1.5 s casts: 15.6-16.4k/17.1-17.9k/18-19k/19-20k; empowered 78-82k/85-90k/90-95k/95-100k | Tank him; save cooldowns for his phase; externals on his tank, most of all under 3 nuclei; heal his tank early | His tank chains buttons through his phase (`bpc.defensive`); a stand-in spends `icc.personal` on a lance that would leave it under 25%; a healer's external on that victim (Defensives); healers top his owner under 3 stacks (`bpc.kheal`) |
| Shadow Resonance 71943 | Every 10-15 s a Dark Nucleus 38369 at a random point within 60 yd of him, kept if past 35 yd and inside the room (x > 4585, y 2716-2822), else moved to the farthest such point in sight on that line. Area searches skip it (immunities -363), yet Death and Decay ticks (52212), cleaves and chains land on it; it takes the last unit to hit it directly (500M threat), chases it at 10 yd/s about 4 yd off, and beams 71822 on it within 15 yd: -35% shadow taken, 1k a 3 s tick, one per nucleus. A taunt lends it for 3 s only: it matches the top threat, on a fresh one a healer's from healing its victim. It damages itself (72980, 4k a 3 s tick) and dies in 75 s untouched | Keleseth's tank holds up to 6; nobody else touches them | His owner hits them within 30 yd and walks toward one (`bpc.nucleus`); nobody else or any pet touches one; area damage held near them |
| Glittering Sparks 71806 → 71807 (72796-72798) | 12-15 s, then every 15-25 s, a 104° cone (10N 60°) 90 yd ahead of Taldaram: fire, then a magic fire DoT and slow, 8 s and 20%, heroic 10 s and 40% | Dispel at once, Mass Dispel on several | The nearest priest or paladin bot within 30 yd dispels each carrier (`bpc.dispel`) |
| Conjure Flame 71718, Empowered 72040 | 3 s cast at 20 s, then every 20-25 s, or 15 s empowered. A ball 38332 (empowered 38451) appears on him 5 yd up at the cast's start, marks a random player more than 10 yd from him and chases it at 11 yd/s from the cast's end by 1000 threat on the mark (a live Misdirection or Tricks of the Trade on the mark passes it on), then by threat, so healing threat can switch it; on contact Flames 71393 7.5k/10k/10k/12k within 15 yd, through immunities (`SPELL_ATTR0_NO_IMMUNITIES`) | Victim moves away from others | The victim walks 16.5 yd clear of everyone, else to the least crowded node within 28 yd (`bpc.ball`), moving for nothing else; Misdirection and Tricks of the Trade blocked |
| Ball of Inferno Flame | Carries 71756 (row 2232), 20 stacks on 10-man and 25 on 25-man, each adding 3520/3200/5280/4800 fire to the explosion; every 0.2 s Empowered Flare 71708 1k/1k/1.5k/1.5k hits players within 10 yd, and each player hit takes a stack | Melee in its path, ranged shuffle in, victim runs straight away through ranged; defensive cooldowns on the catch; Aura Mastery (Fire Resistance) before it lands | Before its chase nobody outside 16.5 yd of it walks within (`bpc.wait`); up to 3 soakers that reach its path in time, melee first, stand in it short of the victim and hold there, dealt again when it switches victim (`bpc.soak`); the victim steps straight away (Balls) and spends a magic button or Dispersion on a catch that would leave it under 25%, else a healthstone on a lethal one (`bpc.flame`); Aura Mastery (Raid covers) |
| Shadow Prison, heroic | Valanar's 73001 ticks on every player each second, and on a moving one 72999 stacks: 350 plus 500 a stack, gone after 10 s still | Move only when needed; a defensive for any long move | Generic movers held all fight; only the encounter's movers and reach move a bot; a personal button on a lethal move (Defensives); at 6 stacks a bot out of every vortex and with no Empowered Shock Vortex cast, ball, soak or bomb walk due moves only to dodge until they clear (`icc bpc prison rest`, `bpc.rest`), a prince's owner only outside Keleseth's phase with all its princes on it and a healer within 38 yd, its nucleus walks held too, not its grab casts in reach |

## Layout

Tank spots, opening nodes and the ball walk's fallback are points of one triangular lattice with
13.5 yd sides (12 yd vortex plus two 0.75 yd park tolerances; neighbours sit 13.499 yd apart); own
places stay within 8 yd of one. Nodes 1-42 are navprobed with `--nav 0x09` to within 0.1 yd, and each
sees nodes 1 and 42, Keleseth's spot and his place 10 yd east of it (164 `los` rays); paths to the
dais nodes are normal. Stands park within 0.75 yd and walk back past 2.5. The floor is
flat at 361.16 out to 45 yd from (4638.71, 2769.37); the dais east of x 4662 climbs the stairs to
364.1 on top. Over the west part sit the gallery (z 384.7, its Darkfallen still up) and the
Blood-Queen 37955's floor (her spot z 402.2): her engage while the council lives teleports the raid
out (Light's Hammer Teleport 70781), a reset. A walk whose goal lies over 2 yd under the dais can
drop the bot through it to the ground 270 yd below, so nucleus, soak, bomb and own place goals take
their height from the room's floor (`OnRoomFloor`: z 361.16 to 364.1, 2 yd slack each way), or there
is no walk.

- **Tank spots**: Valanar (4678.38, 2762.50, 364.09) on top of the stairs, node 9, never dealt
  before the pull, with Taldaram too while one tank holds both; Taldaram's own owner (4678.38, 2749.00,
  363.80), node 5, 13.5 yd south, a human's too beside a bot holding Valanar alone, an opening node
  otherwise; Keleseth (4655.00, 2789.50) at the stair foot, 35.7 yd from Valanar's, outside his 30 yd.
  A heroic stand-in never brings him there: he is fought near the room's centre, in his phase at about
  (4648, 2776).
- **Own places** (`Jobs/BloodPrincesPlaces.cpp`, `bpc.place`): every healer and ranged bot that owns no
  prince keeps the spot it stands on, all fight, and leaves it only
  - for a Shock Vortex within 12.75 yd, to the nearest spot 13.5 yd clear, still inside after 2 s
    urgent (forced, cutting a cast);
  - for its duty bomb, to 2 yd inside shot reach (Kinetic Bombs);
  - after 1 s out of reach: a caster over 33 yd or a hunter over 38 or under 7 off the empowered
    prince (their 30 and 35 yd spells plus both combat reaches, 1.5 and 1.75), or out of his sight; a
    healer (heals pick targets out to 38.5) with under half of the other living members within 38 yd, or
    a prince's holder out of its own 38 yd with no other healer in reach of him (two for the empowered
    prince's), to the nearest spot in reach with 2 yd to spare;
  - for an Empowered Shock Vortex cast it would share, urgent. One deal covers every bot but tanks and
    owners, most crowded first, over two rounds: the nearest spot that shares fewest vortex hits, given
    and taken (a neighbour within 12.75 yd, both within 31.5 yd of Valanar), within 28 yd and what it
    runs at 7 yd/s in the cast left less 0.25 s, a ranged bot still in reach of him and of its bomb.

  It stays where that walk, a ball, a soak or a throw ends; melee go back to the prince. A walk
  called off, by an Empowered Shock Vortex cast or a lost goal, stops at once. Spots lie within
  45 yd, on the room's floor, in sight and 13.5 yd off every vortex.
- **Nodes** (`ICC_BPC_NODES`, 49): 42 is the stair foot below Valanar's spot; 43-49, the stage, are
  every node from 43 on (keep them last): 43-47 and 49 behind his spot, 48 on the south stairs. Dealt
  before the pull only (Opening), a healer or ranged bot each: healers off the stage and, while a node
  outside it reaches a tank spot, out of 28 yd of Valanar's spot, each tank spot in use reached within
  36 yd (held to 38) by half of them rounded up; ranged the nearest 20-28 yd (hunters 32) off his spot,
  held from 18 to 31 (35), a stage node only with no other free.

## Duties

The tick scans every 200 ms and deals duties every 250 ms; queries read its
state as missing 1 s after the last scan.

- **Tanks** (`bpc.tank`): bot tanks ranked main tank, assist tanks in order, guid. Three or more:
  Valanar, Keleseth, Taldaram one each. At 25H with two living tanks, humans included, the first
  holds Valanar, the second Taldaram (a lone bot beside a human: Valanar, the human Taldaram), and
  Keleseth goes to a stand-in unless a third tank lives. Otherwise two: Keleseth to the second, or to
  the first when only it is a DK, Valanar and Taldaram to the other; one: Valanar and Taldaram, and
  Keleseth to a stand-in while the raid, humans included, has under two living tanks. The stand-in: a
  DK DPS, else a paladin DPS, else a warlock, else any ranged DPS, kept while it lives. A tank's
  resolver takes its own prince somebody else holds first, then, holding two, the one without the
  Invocation whose threat lead over anyone else fell under 1.5, until it reaches 2 (`lead`), then its
  empowered one, then the one it is on. With all its princes on it, it walks to its spot; until it
  first parks there with that set, only once it leads each idle one by 1.5 and the empowered one by
  1.1, or 6 s after it got them all, and short of that fights where it stands (`bpc.lead`; never the
  heroic stand-in, whose walk is back into healer reach); a melee owner of Keleseth alone stops once
  he parks within 15 yd of his spot (he casts from 10 yd plus both combat reaches: 13 yd off it while
  his tank stands on it) and fights him there, dragging him back past 19; a ranged stand-in keeps
  the spot. An owner of Valanar or Taldaram whose spot lies within
  14.25 yd of a Shock Vortex stands 14.75 yd from the nearest such vortex instead, on its line to the
  spot, else to the tank, on floor within 2.5 yd of the spot's height and clear of every vortex, and
  keeps that stand while it stays clear and within 15.75 yd of the vortex; with no such point it holds
  no stand. A prince of its own on someone else is taunted once in sight and in the taunt's reach
  (combat reaches counted), those without the Invocation first (its resolver's damage brings the
  empowered one back); while one of those still walks within 5 yd past that reach, onto the
  empowered one's victim, the taunt waits for it. Only below DR level 3, by a warrior only in
  Defensive Stance. A paladin with its taunt on cooldown casts Righteous Defense on the member its
  prince is on, if only its own princes attack that member (`icc bpc prince taunt`). A fourth tank
  fights the empowered prince under the brake.
- **Opening**: while Valanar stands idle and the group leader is within 80 yd of the room, once every
  member lives, is past its post-login buff grace and no paladin bot has a blessing left to cast,
  each healer and ranged bot takes its node if that node and the straight walk to it keep aggro
  range plus combat distance plus 3 yd (26 yd at level 80) off every prince, else the node nearest it
  of those closer than the bot with a clear walk, else stays; the pull ends the deal and starts own
  places. Until then a bot on its node holds it (`icc bpc stand hold`), and any other duty bot
  without a prince targeted keeps only follow movement (`icc bpc opening still`).
- **Keleseth on a damage dealer**: a DK wears Frost Presence, before the pull too, its rotation's
  Blood and Unholy Presence blocked (`icc bpc frost presence`, `presence hold`, `bpc.presence`), and
  the nearest hunter with Misdirection ready casts it on the holder in the first 8 s, from its own
  reach of Keleseth, and shoots him while it runs (`icc bpc misdirect`, `bpc.misdirect`, `bpc.target`
  `misdirect`). That hunter skips the shared opener's cast on the main tank; unspent, it is taken off
  at 0:15, since the first ball (0:20) would pass its mark on through it.
- **Paladin tank buffs** (`icc bpc holder buff`): while Keleseth is empowered, a holy paladin bot casts
  Beacon of Light and Sacred Shield on his owner (a human tank he is on when no bot owns him), again
  under 5 s left; its own picks of a tank for both are blocked meanwhile, or two targets would trade
  them. One paladin does both; a second skips an owner under another's Beacon.
- **Keleseth's owner**: under 6 Shadow Resonance (past six the ticks cost more than the cut saves) it
  hits the nearest nucleus inside the room box not on it within 30 yd. A tank, DK or paladin turns to it
  and casts its first ready damaging spell in reach: Faerie Fire (Feral) in bear form, Avenger's Shield,
  Death Coil (whose script refuses a target behind, and `CastSpell` doesn't turn the bot), Heroic Throw,
  a Judgement, Icy Touch, Exorcism. Any other stand-in takes the nucleus as its pick,
  its pet held off it. With a 30 yd hit ready (else its stand walks it straight back) or none, it
  walks to 28 yd of one farther off, in his phase too. A stand-in walks only for a nucleus out of
  its reach, and with one in reach skips its spot walk until the hit lands. On heroic it walks to
  his spot only with no healer within 36 yd (38 once it stays), reach and charge held (`icc bpc
  stand-in stay`); in his phase a melee one also walks, once each time he turns on it, to melee
  range less 1.5 yd off him, waiting while a Shock Vortex covers that point, then fights him
  wherever it stands (`bpc.walkin`). Once he has been off it 5 s it walks, once per loss, toward the
  point 25 yd off him on its side until its taunt reaches him in sight (30 yd without one), waiting
  while a Shock Vortex covers that point (`bpc.regain`).
- **Targets**: a stand-in's nucleus, owners their princes, a bomb shot, a player's skull on the
  empowered prince, else the empowered prince. Area damage is held within 12 yd of a prince without the Invocation, whose damage
  becomes threat, or of a nucleus: area searches skip it, but a cleave or chain takes it, and the
  splash test can't tell them apart. Tanks hold only near a nucleus, counting Hammer of the Righteous
  and Avenger's Shield, which jump to a second target; a tank holding Keleseth never. A bot's pet with
  a nucleus other than its victim within 12 yd of it or of its victim has its area and chained
  autocasts (Cleave, Swipe) off, restored once clear and at fight end (`bpc.petsplash`). On a bomb
  shot or a nucleus grab, spells that deal no damage on landing are held (`icc bpc direct hit`).
- **Hands off** (`icc bpc hands off`): a bomb belongs to the bot whose shot it is now, and to that
  bot's duty pet inside the same window; a nucleus to Keleseth's owner, never a pet; a prince without
  the Invocation to his owners, never a pet, so an owner's pet takes the empowered prince. The multiplier
  zeroes spells, attacks, reach and pet attacks on anyone else's; the node clears a bot's victim,
  current target or Auto Shot and wand off one, and sends its minions on one to its pet pick or the
  empowered prince, else stops them. Totems are left out.
- **Threat brake** (`bpc.brake`): a damage dealer that doesn't own the empowered prince is held off
  him from 90% of his owner's threat (a prince past taunt DR level 3 comes back on threat alone), or
  his victim's with no owner on his list, until under 80%; a bot holding him away from his owner too.
  It still shoots bombs and follows a skull on anything else; its pickers, follow and random moves are
  blocked, its swing, Auto Shot or wand on him stops (`icc bpc brake`), and its attacks on him and area
  damage within 15 yd of him are held.
- **Kinetic Bombs**: each bomb goes to a free DPS bot within 60 yd, kept while both live: first a
  ranged one that reaches it from where it stands as its window opens, then any; within each,
  hunters, mages, other ranged, melee, nearest first. Reach is 30 yd (hunters 35) with the height.
  The bot shoots it within 5 s of landing (its height over its own Kinetic Bomb Target, else the
  361.17 floor; never the map under it, which can be an upper floor; the dais stands 3 yd higher),
  plus its walk for melee, without Kinetic Bomb Knockback, else fights. Before the window a ranged
  bot whose place won't reach the bomb as it opens walks to a spot on the line to the bomb that does,
  2 yd inside reach (`bpc.juggle` `walk`), never in an Empowered Shock Vortex cast or into a vortex,
  and its other walks to a new place keep the bomb in reach where they can. Each bomb also gets the nearest pet
  within 60 yd, hunter, warlock, DK, others, kept while both live; the pet hits it only inside the
  same 5 s, knockback or not, and no other bomb.
- **Nitro Boosts** (`icc bpc nitro`, `bpc.nitro`): a prince's owner over 20 yd off its spot after
  once standing on it, within 5 s of a bomb landing, not resting (`thrown`), and a ranged bomb duty
  bot, neither soaker nor chased, over 10 yd beyond its reach within 7 s of its bomb landing, the
  bomb without knockback (`bomb`). No other walk spends them.
- **Balls**: a chased bot walks to the nearest spot within 22 yd 16.5 yd from every other player and
  clear of vortices, else to the node within 28 yd with fewer players in 16.5 yd than where it stands.
  A ball on a bot's totem or minion chases that bot, the totem counting as a player to clear; the
  explosion lands where the ball's victim stands, the soak path ends there. An Inferno ball's own
  victim first takes the clear spot nearest 15 yd straight on from the ball, any spot farther from the
  ball than it stands (`away`), so the path stays straight; else the steps above. A chased bot
  moves only by its ball walk and vortex dodges (`icc bpc ball victim hold`).
  While a Ball of Inferno Flame waits for its chase, a bot 16.5 yd or more off it, neither chased
  nor soaking, moves only by vortex dodges (`icc bpc ball keep out`), and its walk already ending
  within 16.5 yd of the ball stops unless forced (`icc bpc ball wait`, `bpc.wait`).
  For a Ball of Inferno Flame with stacks, three non-tank bots without a bomb or a prince, melee first,
  shortest walk first, among those that can soak: one within 6 yd of the path (Flare reaches 8.6 yd
  across the floor from a ball 5 yd up) and 16.5 yd of the victim holds there (`icc bpc soak hold`),
  any other walks to the first point within 20 yd it reaches before the ball, 16.5 yd short of the
  victim; dealt again when the ball changes victim. Soakers keep soaking through an Empowered
  Shock Vortex cast: an unsoaked 25H Inferno is 132k on the victim, a shared vortex 8k. Ball, soak and
  nucleus walks re-aim once their point moves 2 yd. A ball or soak walk clears the movement lock,
  which refuses it otherwise, over any other walk in flight and over its own when turning over 45°
  ([pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)).
- **Defensives**: Keleseth's tank spends `NextTankDefensive` through his empowered phase while he hits
  it; any tank under 40% spends a physical button; class buttons are held to 25%. A human tank is
  called for both (`bpc.humancall`). A stand-in asks `GetRaidPersonalDefensive` on each lance at it,
  the hit due from the cast's end over 1 s of bolt flight, as a victim keeper: an immunity would drop
  Keleseth off it, so no Hand of Protection lands on any prince's owner either. The Inferno victim, or a chased totem's or minion's owner within 16.5 yd of it,
  1.5 s out, spends `NextMagicDefensive` or Dispersion, lasting 0.5 s past the predicted catch, when
  Flames plus the ball's stack bonus would leave it under 25%;
  never an immunity (Flames ignores them) or Cloak of Shadows (Flames always hits,
  `SPELL_ATTR3_ALWAYS_HIT`). With neither ready, a healthstone at 70% health or under if the catch
  after its running damage cuts would kill it, never under Anti-Magic Shell.
  On heroic a moving bot spends `GetRaidPersonalDefensive` (`bpc.prison`)
  when Shadow Prison's next 3 ticks at its stacks would leave it under 25%, a prince's owner as a
  victim keeper; Keleseth's owner never in his phase, where its buttons go to his lances.
- **Externals**: on an Empowered Shadow Lance whose hit, after the victim's shadow resistance and
  damage taken cuts (Shadow Resonance), would leave it under 25%, the nearest healer bot in sight and
  in the spell's range with Pain Suppression, Guardian Spirit or Hand of Sacrifice ready casts it, guid
  breaking ties, cutting its cast; never on a victim already under one. Guardian Spirit always
  counts; Pain Suppression or Hand of Sacrifice only if the hit after its cut leaves the victim alive,
  Hand of Sacrifice also only if its share leaves the paladin at 25%.
- **Keleseth heals** (`icc bpc keleseth heal`, `bpc.kheal`): while Keleseth is empowered, a healer
  bot heals his victim with its throughput heal if that victim owns him or is a human tank, holds
  under 3 Shadow Resonance and sits under the almost-full mark, in heal range and sight, unless
  somebody else in its range is lower and under the medium mark.
- **Raid covers** (`icc bpc raid cover`; the class Aura Mastery, Divine Sacrifice and Divine Hymn
  are blocked all fight): within 4 s of a bomb landing, with nobody (a player too) channeling Divine
  Hymn, the duty tick deals it (`bpc.hymn`) to the priest healer bot with it ready and its mana,
  chased by no ball and soaking none, whose 40 yd holds the most members under 80%, at least 3, guid
  breaking ties, kept while it stays so. That priest breaks a cast once Hymn is off its global
  cooldown and casts it, stopping a walk for the channel (never a knockback still in flight). The
  paladin bot holding Fire Resistance Aura (the resist election hands fire to one with Aura Mastery)
  casts Aura Mastery once a stacked Inferno ball is 1.5 s off a victim within 40 yd of it. In the
  last 2.5 s of an Empowered Shock Vortex cast, with
  Divine Guardian on nobody, the paladin bot with Divine Guardian, Divine Sacrifice ready and 50%
  health whose Divine Guardian (30 yd) reaches the most members within the vortex's 30 yd of
  Valanar, guid breaking ties, casts Divine Sacrifice, removed again once Divine Guardian is up.
  Without a prot paladin it is the holy one from its place.
- **Glittering Sparks**: with 3 or more carriers within 15 yd of one a priest bot reaches (30 yd, in
  sight), the priest covering the most, nearest breaking ties, kept while it covers 3, casts Mass
  Dispel on that carrier, stopping its walk (`bpc.massdispel`); no priest on Hymn, soak, scatter, a
  ball or a bomb. Each other carrier gets the nearest other priest (Dispel Magic) or paladin (Cleanse)
  bot that can land it now within 30 yd, kept while it can (`bpc.dispel`). Nobody walks: the stand
  hold blocks it.
- **Hooks for the merge stage** (`HookRows()`): burst `IccBloodPrincesBurstWindow` (lust while
  Valanar or Taldaram is empowered), opener `GetBpcOpenerBosses` (Valanar), resist
  `IccBloodPrincesResistSchools` (shadow and fire all fight), `IccBloodPrincesFireWantsMastery` (fire
  to a paladin with Aura Mastery).

Rules: targeting owned for the whole fight; place keepers keep only attacks and resurrect reach (own
places know their reach), owners on their spot (a stand-in included) and soakers on the path only
attacks (reach would walk a soaker back to its target before the ball passes); heroic prison hold and
rest; melee vortex hold; spell movers (resting too), avoid aoe (it flees a vortex 5
yd and the ball the soak walks into), generic taunts, Death Grip (it shares the princes' taunt DR) and
Army of the Dead (a ghoul's hit takes a nucleus off its tank) blocked; a stand-in's Soulshatter, Fade,
Feign Death and Invisibility (Keleseth and one nucleus are the two attackers that fire them)
blocked, and everyone's Misdirection and Tricks of the Trade (`icc bpc ball redirects`: they hand a
ball's mark, or a stand-in's Keleseth, to the main tank; the opener's, spent by 0:13, and the one on
Keleseth's holder stay);
Starfall (its stars climb bombs at any height), a non-tank's Death and Decay (its ticks take nuclei), DoTs cast on attackers and Blade
Flurry (they reach a prince without the Invocation, whose damage turns into threat on the caster)
blocked; tank druids kept out of caster form.

A bomb and a loose nucleus are the picks that can be out of combat: nobody may have hit a bomb yet, and a
loose nucleus has no victim. Both exist only mid-fight, so they pull nothing, and drop target is blocked
while a bot holds either.

## Decisions

- Valanar and Taldaram are tanked on top of the stairs, as the sheet (the user's call), Keleseth at
  the stair foot: before, the Warcraft Tavern diagram's stair-foot spots 40.5 yd apart, and before
  those, 51 yd apart, out of ranged reach of each other.
- Healers and ranged keep their own places all fight, no stack in any phase (the user's call, over the
  sheet's stacks): the stacks and the nodes dealt anew walked a 25H raid's healers and ranged a mean
  4,322 yd a pull on `9aed8c1b4`, 21-35 yd at each change of prince before their first cast, and every
  Shock Vortex on the stack moved about 14 bots. Fifteen kills on video keep one place, a
  ranged walking 7-78 yd a minute against our 76-83. Replayed on those pulls, own places walk 1,612 yd, leave
  ranged out of the empowered prince's reach 9/8/11% of Valanar's, Keleseth's and Taldaram's phases
  (stacked 8/27/18), share 1.2 vortex hits a cast on them (4.3) and take 13 Flames hits a pull (50).
  What the stack gave, a short way to a raid-wide heal, is not in the replay. A ball victim still
  clears 16.5 yd of everyone within 22 yd, its node fallback within 28.
- One deal covers all sharers at an Empowered Shock Vortex, on free points: dealt one by one to lattice
  nodes, half the melee runners shared one (367 of 698 at 25N and 338 of 607 at 25H on `852104884`),
  since only 17 nodes lie within 28 yd of Valanar. Spots keep to 8 yd round the lattice, the probed
  part of the floor.
- A lattice, not rings round Valanar: a 25-man ring at 13 yd spacing left the room.
- Melee scatter only for the cast and go back: a place all fight would cost their uptime.
- Nuclei are grabbed by a damaging hit, never a taunt: on the first pulls (`71cd04ca2`) taunted ones
  drifted to healers as the aura faded, and the owner held 0-1 through every empowered lance.
- Nuclei are the owner's alone and bombs their shooter's, enforced on every action and pet, not only
  by the resolver: on `6fb528b18` wands, Immolate, Death and Decay ticks and pets took nuclei off the
  owner 409 times in 60 pulls, and shooters kept hitting a bomb after it left their window. Hands off
  holds a pet's attacks on a nucleus, not its cleave off Keleseth, so near one its splash autocasts go
  off too: on `42a171ef9` pets took 82 of 158 25H nuclei off a living stand-in, a felguard's Cleave
  every 6 s with no cast at the nucleus.
- The owner picks from the core's room box, not a 55 yd circle round the room: on `6fb528b18` 227 of
  746 nuclei spawned past the circle, out of its pick.
- Keleseth's tank keeps its area damage: on `6fb528b18` a held nucleus lost about 2.5% health a
  second whoever held it (bear, DK, warlock stand-in, thief) against 1% untouched, and no Swipe
  landed on one, so its own hits are not what shortens a nucleus's life.
- A tank's own prince, a stand-in's nucleus and a bomb shot outrank a player's skull, as Rotface's
  kiter's ooze does: the bomb would land, the prince go to a DPS.
- Keleseth's stand-in, needed at 25H and with one living tank, is a DK DPS, then a paladin DPS, then a
  warlock (the user's call), though Warcraft
  Tavern and Wowhead tank him with a warlock: on `ba0a7ffd7` (25H) the warlock, 26-31k health, died
  holding him on all 30 pulls, 9 before 0:46 to plain lances and Empowered Shock Vortex, and all 10
  that met his phase at 0:46 to his empowered lances within 14 s, at 0-3 stacks; with no taunt the
  next one couldn't take him back. A DK has 34-36k, Anti-Magic Shell and Dark Command, a paladin
  32-35k, Divine Protection and Hand of Reckoning, and either is let go to melee him like a tank.
  Never other melee, since he casts from 10 yd. A human tank holds no duty and takes what the bots
  leave, Keleseth beside one bot tank, so no bot stands in beside him.
- The sheet's tank jobs (the user's calls): a tank on Keleseth, the design's blood DK where it has
  one, the other on Valanar and Taldaram. The sheet's fury warrior on Taldaram is backed out at both
  difficulties: it died in all 60 pulls on `f094c7a60`, one swing of his out-hitting its 35-37k
  (45.8k at 25N, 48.6k at 25H), then Taldaram one-shot healers (54-74k): no 25H kill there or on
  `f6aff54e5` (13 on `f1cd37a61`). Valanar's tank holding both pays in the pair's swings landing
  together: on `d98c29b4a` one tank on both took up to 78k at once against the 25H tank's 50-62k
  health and died on 14 of 30 pulls, 7 by 0:15 (split between two tanks, on `4f95646ef`, once); on
  `f094c7a60` pairs on one member killed 4 times at 25N and 10 at 25H. So 25H splits them again
  (the user's call): pairs killed that tank in 14 of 30 25H pulls on `f12edcb70` and on
  `852104884` (A 5, B 5, C 4), over the quarter the user set; the split had 13 25H kills on
  `f1cd37a61`.
- An owner of two princes hits the one without the Invocation whenever its threat lead thins: damage
  on him is threat alone, and with the owner on Valanar only, healing threat (split over all three)
  took Taldaram to a healer within 4 s in 8 of 30 25N pulls on `f6aff54e5` (`opening`). Its taunt
  goes to such a prince first: on `f12edcb70` (25N) the owner's opening taunt went to Valanar in 6
  pulls, 3 with Taldaram already on healers, where he stayed up to 10 s. It reads the taunt's reach,
  not 30 yd from the centre, and waits for one still walking in: on `5d8570dba`, in 4 pulls, the
  warrior's taunt at 0.9 s went to Valanar with Taldaram 30.3-33 yd off, 5 yd behind him, then on
  healers until the next at 6-7 s. Righteous Defense covers the taunt's cooldown: there, in 9 design
  A pulls, the paladin owner's Hand of Reckoning went to Valanar on the enhancement shaman or a
  felguard at about 1 s, and Taldaram took a healer 1.8-3.8 s in, until 6.2-8.3 s. It taunts every
  attacker of that member, so it waits while anything not the owner's attacks it.
- An owner builds threat before its first walk to its spot: a taunt lends a prince for 3 s, and the
  walk lands no hit. On `347e9b710` (25H) the bear (B, C) Growled Taldaram at about 1.3 s, walked
  for node 5 with one Maul landed, and he turned on healers at 4.0-5.0 s for 3.1-5.3 s in 10 of 30
  pulls (B 3, C 7; design A's DK, Icy Touch on the way, 2.3 s at most), killing a healer in 9. At
  25N Taldaram (`iccn12`, after Righteous Defense) and Keleseth (`iccn16`) left their walking owners
  3 s after the taunt the same way.
- Heroic bots without a prince rest at 6 Shadow Prison stacks: on `f12edcb70` (25H) it killed 272
  in 29 of 30 pulls, first at a median 1:41, and 40-45% of a non-owner's Prison damage came from
  walks at 6 stacks or more that no duty forced: stand walks to a new node (a phase, a vortex
  ending), reach. Owners rest too outside Keleseth's phase, nucleus walks held (the user's call): on
  `5d8570dba` Keleseth's bear reached 51 stacks, 55% of it after nucleus walks, and on `852104884`
  owners took 30% of the 25H Prison damage and 30 of its 107 deaths. An owner with a prince off it,
  or no healer within 38 yd, walks on: 10 s still would cost the prince or the owner.
- A melee dodge ends in melee range: to 4 yd of the target's edge it ended out of range, and on
  `f12edcb70` reach melee walked the bot back into the vortex after about 90% of melee vortex hits.
- Misdirection and Tricks of the Trade are blocked all fight: the core passes a ball's 1000 fixation
  threat through a live redirect, so the ball turns on the main tank in the melee and goes off at
  once; on `f6aff54e5` 6 Inferno balls did, killing 43 (18 at 25N).
- Nobody walks within 16.5 yd of an Inferno ball before its chase: its mark, picked outside 10 yd of
  Taldaram, walking in meanwhile (melee reach, nucleus or stand walks) brought the Flames into the
  raid, 15 balls and 97 deaths on `f6aff54e5`, 75 of the 108 25N Flames deaths. A ball victim moves
  for its ball alone: there 559 of 1011 chases had another walk (reach to cast or melee, its stand)
  between its ball steps.
- A stair-top tank whose spot a Shock Vortex covers stands at its edge: on `f094c7a60` (25N) a vortex
  1.9 yd from Valanar's spot left his tank with no stand, 34 s off his spot and up to 37 yd away.
- Stand walks go round a Shock Vortex: on `eb505e4c1` 314 of 315 25N and 173 of 177 25H vortex hits
  on a slotted ranged bot or healer landed while it walked, 305 and 172 on its stand walk (phase
  changes to the shared stack node, re-dealt nodes), 253 and 130 of those entering from outside,
  nearly all after the vortex was up; the node itself was always clear. No single point rounds a
  vortex from its edge to its far side, hence the hop: replayed in 2D on 12 of those pulls' 168
  stand-walk hits, one point alone left 45 of the 156 starting outside walking in, the hop 23, each
  with a second vortex up.
- A stand or nucleus walk no detour clears waits while its bot is clear of every vortex: on
  `72e8bfe59` 82 stand-walk hits came on a `blocked` detour, whose spans ran a median 0.66 s, 142 of
  225 with the bot clear. A scatter, or a bot already inside, walks on.
- Melee rejoin also covers a line to the prince that cuts into a vortex: on `72e8bfe59` 80 of 97
  melee walk-ins by reach had their prince over 17.5 yd off the vortex, past the old check.
- Soakers are dealt only from bots that reach the path in time, again on each victim switch: on
  `72e8bfe59` (25H) 24 Flames deaths came from 16 balls fewer than 3 soakers hit, some dealt
  by distance to the line with no soak point in reach; 106 of 134 balls switched victim.
- Healers walk after a prince's holder nobody reaches, in every mode (own places): a landing throws him
  34-36 yd, and on `4f95646ef` (25N) Valanar's tank died in 5 of the spans no healer had him within
  38 yd. On heroic the walk costs a few Shadow Prison stacks; own places save far more of them.
- A stand-in with a nucleus in reach holds still for its hit: on `4f95646ef` (25H) it walked to 28 yd
  of a nucleus already in its 30 yd reach, then back to its spot before the hit landed; the first
  stand-in switched walks up to 63 times before Keleseth's first phase, moving 11-33 s of 46, Shadow
  Prison ticks up to 15k.
- On heroic the stand-in stays where his last grab left it and lets him come, walking only for
  nuclei and back into healer reach (the user's call): every walk stacks Shadow Prison, which killed
  9 of 26 first DK stand-ins on `6e62e1cd2`. Once he has been off it 5 s it walks back into taunt
  range, once per loss (the user's call, the 5 s lane may tune): on `50b75b0cb` (25H) he turned 13
  times off a stand-in over 40 yd away, which never came back, and 12 of those turns killed. In his
  phase a melee stand-in walks into his melee reach once per hold and fights him there (the user's
  call): staying 13 yd off, the DK landed one or two Icy Touches a phase and held him on taunts alone
  (Known gaps). A ranged one deals its full damage from where it stands, so it keeps staying.
- Keleseth's owner walks for nuclei in his phase too: a nucleus lives 75 s and spawns 35-60 yd off
  him, so an owner that only holds through his 46 s phase loses one every 10-15 s. On `6e62e1cd2`
  (25H), with no walk in his phase, 70 of the 123 beams that left a living owner there aged out
  (median 75 s), owners took 21 of the 172 nuclei spawned in it, and 10 of the first DK stand-in's
  13 deaths to his lance came after one aged out in his phase, 7 within 3 s.
- Keleseth's melee owner is let go at 15 yd, not 12: on `a0320f695` (25N) he stood 12.5-14.5 yd off
  his spot for 84% of the time his tank parked on it, so the tank held him by Faerie Fire and taunts,
  within 5 yd of him 41% of his hold, and braked bots' DoTs and procs carried them past its threat:
  55 times in his phase, 45 of them braked, and half the 68 lance deaths were theirs.
- Bombs are hit only when low, pets included, unlike the guides' all-fight pets: on `6fb528b18` the old
  shooter fired all fight and climbed bombs to a 39 yd median and 77 yd at most at 25N, and a flying
  pet after one reached the Blood-Queen (4 of 30 25N pulls teleported out). Height is all this guards:
  a hit during a bomb's 3 s of lift isn't wasted, it starts the 3 s anew. The window is time to landing,
  since heroic bombs fall faster. Only damaging hits proc Unstable, so mages rank above other casters
  and spells that deal no damage are held on a bomb. Melee juggle only when no ranged bot can, as they reach a bomb only at 5 yd.
- A shooter in reach outranks the class order, and one out of reach walks in before its window: on
  `3a80eba9f`, with nobody but the duty bot on a bomb, 66 of 121 25N bombs landed with it out of reach
  as its window opened (median 47 yd, 45 of them hunters picked across the room), and a landing
  throws the tanks off their spots.
- Opening spots before the pull (the user's call), only where node and walk keep out of aggro: the
  old "pre-pull stands would catch bots walking through" meant a stand opened before the engage
  would walk bots onto nodes inside the princes' 23 yd aggro range and pull them. Against their idle
  spots, of the ranged nodes within 28 yd of Valanar's spot only 13, 20 and 42 clear the 26 yd, so
  most bots open where the raid stood.
- Healers top Keleseth's owner under 3 stacks in his phase, before Dark Nuclei build up on it (the
  user's call): on `f1cd37a61` (25H) his empowered lance killed 182 in 20 of 30 pulls, and in only 8
  of 30 did 80% of those lances find the owner at 90% or more.
- Lust falls while Valanar or Taldaram is empowered (the user's call), so in the opener: held for
  Keleseth's phase it was cast in 2 of 30 25H pulls on `9aed8c1b4`, since the shared lust also waits for
  a boss a tank spec has held, and a damage dealer holds him there. His phase is also the slowest, 46%
  of steady damage against 90% in Valanar's first.
- The Keleseth stand-in wears Frost Presence and gets the opener's Misdirection (the user's call): in
  Blood Presence, threat -20%, a DK built 2.9k threat a second on `9aed8c1b4` against 5-6k on kill
  videos, the brake held half the dealers after 45 s, and he sat on a member not holding him in 19 of
  28 kills. It costs the DK about 13% of its damage. The brake stays at 90%.
- Beacon of Light and Sacred Shield follow Keleseth's holder in his phase (the user's call): both pick
  a tank spec, so a stand-in got neither, and 5 of 39 deaths on `9aed8c1b4` were his holder.
- A priest's Divine Hymn follows a bomb landing (the user's call); Divine Sacrifice stays on the
  Empowered Shock Vortex. On `f1cd37a61` (25H) landings killed 28 in 16 of 30 pulls, and the class
  node's hymns came 0-2 a pull away from any landing. The landing reads as the bomb going
  unselectable about 1 s after it goes off, or dying or leaving the scan under 6 yd over its target:
  the blast strips its absorb, so shots kill most bombs at once, and on `50b75b0cb` (25H) a priest was
  dealt for 5 of 68 such landings against 9 of 9 whose bomb lived on. Not one gone 59 s after it was
  first seen: an unexploded bomb despawns at 60 s, often juggled under 6 yd (7 in 60 pulls on
  `50b75b0cb`). The priest stops walking for
  it: a moving bot can't start a channel, and on `f094c7a60` a landing's knockback had the stacked
  priests walking back through 80% of the 4 s window at 74 of 142 priest-landings with Hymn ready;
  Hymn followed 27 of 104 landings.
  Not mid-knockback: a bot's knockback is a spline, and a stop cuts it in the air. Not a ball victim
  or soaker either: stopped, it stays in the ball's way, and its next ball walk cuts the channel.
  Dealt, and breaking a cast: a priest mid-cast sees no trigger until the cast ends (the AI sleeps
  through it), and each priest deferring to a free one with more hurt in reach left nobody casting;
  on `490b0daf0` a Hymn followed 20 of 94 25N and 21 of 129 25H landings hitting 3 or more. That
  cause covers few of those misses: of 113 landings with a priest's Hymn ready and 3 hurt in reach,
  the priest due by the old pick (stacked priests tie, so the lower guid) was mid-cast in 5;
  `bpc.hymncast` names what holds the dealt one.
- Nitro Boosts (5 s at +150% speed, 3 min cooldown) go only where a walk decides a death (the user's
  call): on `f1cd37a61` (25H) 45 of 137 landings found the duty bot out of reach as the window opened
  (median walk 32 yd), landings threw tanks 202 times, and Valanar's tank spent 125 spans over 20 yd
  off his spot, 127 s with no healer in reach, dying in 18.
- Heroic holds generic movers all fight rather than past a stack count (old: 12, tanks 18).
- No Berserk pacing: all three berserk at 10 min whatever the bots do.
- Tanks other than Keleseth's hold area and chained hits near a nucleus, the video's "paladin tanks
  skip Hammer of the Righteous and Avenger's Shield" widened to every tank: on `42a171ef9` tanks' area
  hits took 67 of 158 25H nuclei off a living stand-in.
- One Aura Mastery a Taldaram phase, from the Fire Resistance Aura holder, where the sheet rotates
  three paladins: it doubles only its caster's own aura. Divine Sacrifice only with Divine Guardian,
  whose 20% cut is the point: alone its redirect only drains the paladin.
- The Shadow Prison button is heroic only, as the prison is (decision 30).
- A priest Mass Dispels Glittering Sparks once 3 or more carry it, single dispels for fewer (the
  user's call, the 3 lane may tune): the cone hits everyone within 90 yd ahead of Taldaram, a median
  4 carriers a cast, up to 22 at 25H. The 3 counts carriers one cast covers.
- Nobody but his owners touches a prince without the Invocation, pets included, and a skull on him
  is ignored: he sits at 1 hp and takes no damage, so executes (Hammer of Wrath, Kill Shot, Shadow
  Word: Death, Execute, Drain Soul), wands and pets went on him, a median 113 casts a pull on
  `50b75b0cb` at 25N and 25H, mostly healers' wands and pets, each only threat on him. A Searing
  Totem takes the nearest enemy itself, so `--idle` counts its attacks apart (over 10 in 27 of those
  60 pulls); keeping one off an idle prince would mean a placement or fire totem rule.

## Cheats

None. The old floor snaps (an assist tank 6 yd off the floor, a bomb shooter above Z 371.2, through
`NearTeleportTo`) are gone: knockbacks land on the floor by themselves.

## Known gaps

- A warrior owner grabs only with Heroic Throw, once a minute: Shoot and Throw auto-repeat, which would
  keep it off Keleseth.
- A DK owner walks to a nucleus only with 40 runic power for Death Coil: Icy Touch reaches 20 yd.
- A stand-in takes Keleseth with no Shadow Resonance at the pull, 15.6-20k a lance until its first
  nucleus 10-15 s in (`icc.personal`, its deaths). A warlock or other ranged stand-in, with no class
  taunt, takes him off the main tank by damage alone, which turns into threat on him. With no DK,
  paladin, warlock or ranged DPS bot nobody holds him.
- A stand-in may not outlast a 25H Empowered Shadow Lance: a nucleus comes every 10-15 s (and lives
  about 75 s), so it holds 3 at most at his first phase (0:46), and each stack keeps 65% of the
  95-100k: 63k at one, 41k at two, 27k at three, before resists. Once he leaves it he turns on healers
  by healing threat.
- Keleseth's owner grabbing by spell (a tank, a DK or paladin stand-in) still loops between nucleus
  and spot walks: 72 switches on `4f95646ef` `631_9` (25N), moving 146 of 311 s. At normal it costs
  uptime. On heroic it is rarely still the 10 s that clears Shadow Prison: on `6e62e1cd2` (25H) the
  first DK stand-in took a median 255k of it a pull (33-534k), 42% after nucleus walks, 27% after
  melee reach to Keleseth, 13% after stand walks, and 9 of 26 died to it. In his phase his owner
  never rests: on `f12edcb70` (25H) it took 1.1M a pull, 73% from walks at 6 stacks or more.
- A resting bot can sit out of reach of its target or heal target for the 10 s its stacks take to
  clear; a resting owner off its spot (a bomb throw) drags its princes with it.
- A melee bot with no clear spot in range, straight or round the nearest vortex in its way, waits
  out of range until the vortex ends.
- A stand or nucleus walk with no clear point round the nearest vortex in its way (a second vortex
  close by, a wall) waits for the vortex to end (`bpc.detour` `wait`), and from within 12.5 yd of a
  vortex or in a scatter walks straight through it (`blocked`).
- Own places read reach only: totems, auras and group heals that fall short of a spread raid are not
  counted.
- A place cut off from every reachable spot (no spot in 45 yd fits) stays out of reach and looks again
  each second.
- Valanar's tank holding both (normal, or 25H with one living tank) takes their paired swings
  (`--swings`).
- Only a paladin owner has a second taunt: a warrior's Mocking Blow and a bear's Challenging Roar go
  unused, so with the taunt on cooldown a prince stays where it turned (`--opening`).
- An Inferno ball can still explode among healers and ranged: a ball follows threat, so
  healing threat switches it, mostly to a healer (77 of 156 Inferno and 130 of 344 plain balls on
  `f6aff54e5`, one killing 13 at 25N), worst when a Kinetic Bomb landing has just knocked them
  together (25N, 8-19 Flames deaths at once on four pulls of `f094c7a60`).
- The keep-out reads only a walk's end: a path crossing an Inferno ball's 16.5 yd to a point beyond
  it goes on.
- Nodes 43-47 are not navprobed, and no node's sight of the stair-top spots (nodes 5 and 9) is
  checked; an own place checks its floor and sight in the game, never its path.
- Whether a pet held to the shot window and a melee bot's reach get under a bomb before it lands needs
  a pull (`--bombs` pet, `--landings`). No DPS bot in 60 yd and no pet: the bomb lands.
- A duty bot mid-cast sees its window only once that cast ends (the AI sleeps through it), then may
  cast a 2 s spell plus flight at the bomb: on `3a80eba9f` 25 of 121 25N bombs landed on the floor with
  the bot in reach. The walk spot is not navprobed: an obstacle on the line ends the walk short.
- Keleseth's tank keeps its second-target and area hits: its glyphed Maul (bear) or Heart Strike (DK)
  on him also hits a nucleus beside him, shortening its life. A totem (Searing) is never steered off a
  nucleus or bomb.
- Aura Mastery covers one of the two or three Inferno balls of a Taldaram phase.
- A stand-in's own immunity (a mage's Ice Block) still drops Keleseth off it.
- Melee still share about 4.5 hits an Empowered Shock Vortex at 25H in the replay: they start in one
  pile, and the cast leaves them 26 yd to run.
- On the Inferno catch a class with no magic row (warlock, hunter, mage, rogue) has only the
  healthstone, which saves few: of 150 deaths with no button ready (700 pulls) its 4.3k covered 11, and
  123 took a ball with stacks left. Soaking is the lever.
- The soak path is the straight line from the ball to its victim; a kiting victim bends it. The
  fallback node can hop as players move. A victim within 17 yd of the ball leaves no path to soak on.
- A ball on a pet fighting a prince lands there: its owner walks clear but never calls the pet back.
- A braked bot's DoTs, bleeds and procs keep building threat (Ignite, Explosive Shot, Wandering
  Plague, Deep Wounds): 90% of a slow owner's threat is no margin, so they take Keleseth off a heroic
  stand-in (`--flicks`). The DK stand-in, staying put while he cast from 13 yd, held him on Dark
  Command alone: on `347e9b710` (25H) he flicked 193 times (`631_69`: 3-5 s after each taunt); of
  270 empowered lance deaths 71 were stand-ins, 80 others with one alive and 103 others within 15 s
  of one dying; on `eb505e4c1` 137 flicks, the stand-in within 5 yd of him a median 23% of his
  phase. Its walk-in comes once per hold, so after a nucleus walk (they spawn 35-60 yd off him) it
  fights from 13 yd until he next turns on it: on `50b75b0cb` (25H, `icch28`) he flicked to braked
  ranged with it 13-20 yd off, within 5 yd of him 7-9% of his phase.
- Glittering Sparks on a carrier with no priest or paladin bot within 30 yd waits for the class
  dispel nodes; one Mass Dispel at a time.
- The brake is blind at a threat wipe, a braked bot idles, and its pet keeps hitting the empowered
  prince: only the bot's own threat is braked (`--brake` against his target changes).
- Humans hold no duty.
- r14: unused `bpcSpreadLockTimers` (`ICCScripts.h`) and the council ids in `ICCData.h` (`NPC_PRINCE_*`,
  `NPC_DARK_NUCLEUS`, `NPC_KINETIC_BOMB1-4`, both balls, `NPC_SHOCK_VORTEX`, the Invocations,
  `SPELL_EMPOWERED_SHOCK_VORTEX1-4`); hoist one walk base, and `CanPayFor` and the dispel pick shared
  with Rotface.

Not defects: Kinetic Bomb 38775-38777 are 38454's difficulty entries, which `GetEntry` never returns
([pitfalls.md](../../engine/pitfalls.md#detection-that-never-fires)).

## Test runs

Scenario `icc-blood-prince-council` ([raid test runs](../../systems/raid-test-runs.md)): no boss set
done (the council checks none), the room's Darkfallen despawned, the ICC zone buff off at normal and
at 30% on every member and pet at heroic (since `72e8bfe59`). The raid drops
at (4590, 2769, 361.16), the intro starts at 100 yd, the princes stand up about 15 s later, and DC
engages an attackable prince on the main tank, which pulls all three. Two tanks and five healers at
25, two and two at 10. The second tank, the DK (design A) or the bear druid (B, C), holds Keleseth,
the main tank Valanar and Taldaram; at 25H the main tank holds Valanar, the second Taldaram, and a DK
DPS stands in on Keleseth.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks.
25N met it on `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`, `f12edcb70`, `5d8570dba`, `852104884` (clean
A 10, B 10, C 10), `347e9b710` (9, 9, 10), `ab30657c7` (10, 10, 9), `eb505e4c1` (9, 10, 8),
`72e8bfe59` (10, 10, 10), `490b0daf0` (9, 8, 9), `50b75b0cb` (9, 10, 10) and `7f46b4b07` (9, 10,
10), not on `6e62e1cd2`, `f094c7a60` or `f6aff54e5`; 25H on `7f46b4b07` (8, 10, 8, 29 kills) and
`9aed8c1b4` (10, 9, 8, 28 kills), not before: on
`f1cd37a61` clean A 3, B 2, C 4, kills 4, 4, 5, under the split (a stand-in on Keleseth); none on
`f094c7a60` and `f6aff54e5` (a DPS warrior on Taldaram) or `f12edcb70` (Valanar's tank on both); on
`5d8570dba` kills 1, 2, 1, clean B 1; on `852104884` kills 1, 0, 3, none clean (Valanar's tank on
both); on `347e9b710` (split again) kills 1, 2, 1, clean B 1, C 1; on `ab30657c7` kills 2, 0, 1,
clean A 2; on `eb505e4c1` kills 3, 4, 0, clean B 3; on `72e8bfe59`, the first with the zone buff,
so not like-for-like, kills 9, 10, 9, clean A 7, B 8, C 5; on `490b0daf0` kills 7, 9, 8, clean 7, 6,
7; on `50b75b0cb` kills 10, 10, 10, clean A 5, B 10, C 10.
Deaths on `eb505e4c1` at 25N: Flames 28, Taldaram melee 21, Valanar melee 18, Empowered Shadow Lance
12; at 25H: Empowered Shadow Lance 222 (217 on `ab30657c7`, 270 on `347e9b710`, 98 on `852104884`),
Taldaram melee 148 (153; 287 on `852104884`), Shadow Prison 117 (109; 272 on `f12edcb70`), Valanar
melee 111 (139), Flames 56, Kinetic Bomb 45, Shadow Lance 26. On `72e8bfe59` 25N lost 6; 25H
Empowered Shadow Lance 77 (16 pulls), Flames 37 (4), Shadow Prison 19 (9), Empowered Shock Vortex 12
(7), Taldaram melee 10 (2). On `490b0daf0` 25N Flames 27 (3 pulls), Taldaram melee 20 (7),
Empowered Shadow Lance 10 (4), Valanar melee 7 (3); 25H Empowered Shadow Lance 105 (12), Flames 35
(8), Shadow Prison 33 (12), Taldaram melee 20 (6), Shadow Lance 19 (7), Valanar melee 14 (6),
Empowered Shock Vortex 13 (9), Kinetic Bomb 11 (4). On `50b75b0cb` 25N Flames 21 (1, the `iccn1`
wipe: two Inferno balls no soaker was dealt to), Empowered Shadow Lance 5 (2), Taldaram melee 4,
Valanar melee 2; 25H Empowered Shadow Lance 48 (14), Shadow Prison 7 (5), Empowered Shock Vortex 6
(6), Flames 6 (2), Taldaram melee 2 (1). On `9aed8c1b4` 25H Empowered Shadow Lance 59 (12), Empowered
Shock Vortex 12 (7), Shadow Prison 7 (6), Valanar melee 7 (3), Taldaram melee 5 (2), Flames 2 (1).

**Open**, ranked:

1. Empowered Shadow Lance at 25H: the stand-in holds Keleseth on taunts alone (`--flicks`,
   `--standins`, Known gaps); its stacks fall as nuclei age out (`--beams`), and healers rarely had
   it topped (`--guide` `keleseth heals`). On `eb505e4c1` the first stand-in died to it in 21 of 30
   pulls, a bomb landing throwing it out of its nuclei's 15 yd first in 9; each replacement starts at
   0 stacks. On `50b75b0cb` 48 deaths in 14 of 30 pulls, 12 on turns off a stand-in 44-61 yd away
   that never came back (Decisions: the walk back into taunt range). On `9aed8c1b4` 59 in 12 of 30,
  half the dealers braked on the DK's thin threat (Decisions: Frost Presence).
2. Flames (`--infernos`): an Inferno ball switched to a healer among others (Known gaps). On
   `50b75b0cb` 21 25N deaths in 1 pull (two balls no soaker was dealt to), 6 25H in 2. `--guide`
   `inferno away` failed 12 and 11 of 30 (tanks, melee victims, side steps).
3. Shadow Prison at 25H (`--prison`, Known gaps): 7 deaths in 5 pulls on `50b75b0cb`.
4. Empowered Shock Vortex scatter (Known gaps): `vortex spread` failed all 60 pulls on `50b75b0cb`,
   6 25H deaths.
5. Prince melee at 25H (`--swings`): pairs killed 4 of 30 on `ab30657c7` after a tank fell.
6. Landing bombs kill and throw the tanks off their spots (`--landings`, `--offspot`); `--guide`
   `kinetic bombs` failed 54 of 60 pulls on `eb505e4c1` and all 60 on `490b0daf0`: 61 of 151 25H
   landings on `eb505e4c1` had their duty bot out of reach as the window opened, most dealt the bomb
   at its spawn with the window 2-4 s away.
7. Shock Vortex hits: `--guide` `vortex dodge` failed 51 of 60 pulls on `eb505e4c1`, 12 on
   `490b0daf0` (193 hits at 25N, 146 at 25H): `--vhits` bomb and vortex knockbacks (114 and 69,
   Decisions), stand walks in on a `none` detour (35 and 46).
8. At 25H Keleseth turns on healers for about 4 s between the stand-in's taunts in the first
   seconds (`--opening`), no deaths on `ab30657c7`.

**Next pulls should show**, 25N holding the done rule and first the changes under test: `--changes`
prints each with its value over 30 25H pulls of `9aed8c1b4` (in brackets here), its aim and its
back-out, and `--window <report>` the same per roster design over a window's pulls.

- `nucleus floor`: nobody under the floor (6 of 30 pulls, 2 of them by 7-8 yd, 3 holders dead).
- `bloodlust`: cast 5-10 s into every pull (2 of 30), no dealer killed by Valanar's melee in the
  first phase.
- `keleseth threat`: Keleseth on a member not holding him in about 9 of 28 kills (19).
- `own places`: healers and ranged walk about 1,560 yd a pull (4,322); ranged out of the empowered
  prince's reach 9/7/10% of Valanar's, Keleseth's and Taldaram's phases (8/27/18), his owner short of
  two healers 7/6/7% (6/17/5); 1.0 shared hits a cast on them (4.1), under 12 at the first cast of
  Valanar's second phase (14); 17 Flames hits (62), 5 of 108 Inferno balls at most going off with
  stacks; no more than 2.9 landings.
- `holder buffs`: Beacon of Light on a damage dealer holding Keleseth 90% of his phase, Sacred Shield
  60% (neither), his holder dead in 2 of 30 pulls (5).

Then, by section:

- `--hymns`: a priest dealt on every landing hitting 3 or more with a priest's Hymn ready, bombs shot
  dead at the blast included (15 of 71 and 15 of 81 on `50b75b0cb`); `hymn on landing` failing far
  under 19 and 16 of 30.
- `--standins`: `back in taunt reach`, no turn off a 25H stand-in over 40 yd away lasting past 10 s;
  `walked in` for most of a DK's holds in his phase; a DK holding him through his first phase, no
  immunity on it. 25H Empowered Shadow Lance deaths under 48.
- `--flicks`: that DK within 5 yd of him for 23% of his phase or more (the median on `eb505e4c1`),
  under 137 flicks; at normal none, the owner within 5 yd of him most of its hold.
- `--dispels`: Mass Dispels dealt and cast, each Glittering Sparks covered. `--refused`: no walk
  refused while turning (none on `50b75b0cb`, 154 and 226 on `490b0daf0`).
- `--vhits`: no stand walk in on a `blocked` detour, melee walking in under 12. `--spread`: `rejoin`
  dodges.
- `--opening`: no healer dead in the first 15 s, Taldaram off a tank about 1 s at most. `--targets`:
  `empowered` for DPS after each transfer, `recover` only at the pull, `brake` short, `lead` spans on
  Valanar's tank.
- `--prison`: `rest` time on non-owners, and on owners outside Keleseth's phase; stacks under 10
  outside the scatter and transfers; 25H Prison deaths under 19.
- `--infernos`: no `redirect` or `walked in` ball, 3 of 3 soakers hit on nearly every ball and few left
  with stacks. `--balls`: no explosion over 20k. 25H Flames deaths under 35.
- `--swings`: no killing pair at 25N, and at 25H none while both tanks live. `--tanks`: each prince on
  its owner most of the pull (`4f95646ef`: 25H Valanar and Taldaram 90%, Keleseth 45%), with a stand-in
  Keleseth on it from the first seconds. `--offspot`: a thrown owner back within seconds, a healer
  within 38 yd of him.
- `--nucleus`: a stand-in's flips near 0, its `cast` or `hit`, grab casts `FAILED` near none, Shadow
  Prison peak far under 15k. `--thefts`: next to none, no pet's. `--lances`: the owner at 4 or more
  stacks for most, none on others. `--beams`: most nuclei spawned in his phase taken, few beams aged out
  on a living owner there.
- `--landings`: few, the duty bot in reach and no tank thrown. `--bombs`: shots per bomb under 6 and a
  pet on each. `--climb`: peaks near the 20 yd spawn, nobody off the floor, no teleport, no resets.
- `--guide`: `idle princes` passing nearly every pull (a median 113 casts a pull on `50b75b0cb`),
  `vortex dodge` more than its 21 (25N) and 27 (25H) of 30, `sparks dispels` and `divine guardian`
  held; `tank jobs` at 25H too (9 of 30 failed on `eb505e4c1`, each on Keleseth), `opening`,
  `stair-top tanks`, `in reach`, `keleseth heals` on most 25H pulls, `nitro boosts` (each use `thrown`
  or `bomb`); `aura mastery`, `lance externals`, `inferno away` and at 25H `nucleus thefts`, which
  failed on most 25H pulls of `eb505e4c1` that had one to judge.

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
| `bpc.bomb`, `bpc.juggle`, `bpc.petbomb` | per duty bot | the bomb, `0` gone; `shoot`, `walk` (into reach before the window) or `wait`; its pet's bomb |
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

`tools/botobs/bosses/blood_prince_council.py`: `--phases`, `--targets`, `--tanks` (owners, then each
prince's time on its owner, else on whom by role), `--swings` (Valanar's and Taldaram's melee within
0.3 s on one member, against its health pool, and whether it killed), `--spread` (per bot: walks to a
new own place by reason, dodges, detours), `--scatter` (per Empowered Shock Vortex landing: bots
spreading, own hits and those a neighbour passed on, by role), `--bombs`,
`--balls`, `--infernos` (per Inferno ball: its first victim's distance at birth and chase,
`redirect` or `walked in`, victims, bots `bpc.wait` stopped, soakers Flare hit of those dealt,
Flare hits on members, stacks left at the explosion, deaths), `--vhits` (per Shock Vortex hit on a
member: knocked in by a vortex or bomb, landed on, or the walk that took it in, with a stand walk's
`bpc.detour`), `--nucleus` (also grab cast spans by the action's verdict, each owner's nucleus and
spot walks, switches between them, time moving and highest Shadow Prison tick), `--lances` (per Keleseth
phase: lances on his owner and others, its stacks as each landed, lance deaths), `--beams` (per
Keleseth phase, then outside them: Shadow Resonance beams that left a holder of his bit, by cause,
gone with the median age, taken, out of 15 yd, owner died; nuclei spawned in his phase and how many a
holder took), `--thefts` (per
thief, nuclei taken off the owner by the snapshots' victim column and its casts at one in the 1.5 s
before; pet splash holds; nucleus lives by holder), `--climb` (bomb peaks over
the floor, casts landing above the shot window by caster, members and pets over 20 yd up or under the
floor, Light's Hammer Teleport), `--landings` (per bomb that went off: its duty bot's distance as its
window opened, walk, first cast, members hit, tanks thrown over 20 yd), `--hymns` (per landing hitting 3 or more:
the priest dealt Divine Hymn and the first Hymn after it), `--refused` (ball and soak walks the
movement lock refused, the same way as the walk in flight or turned over 45°, by that walk),
`--offspot` (Valanar's owner over 20 yd off
his spot once he has reached it: the nearest healer, time with none within 38 yd, death), `--flicks`
(Keleseth's victim leaving his living owner in his phase: to whom, braked or not, the owner's
distance, lances on that member; the owner's time within 5 yd of him, over the pull and in his
phase), `--opening` (the first 15 s:
each prince's victim as it changes, taunts and Righteous Defense, `bpc.lead` changes, deaths; each
prince's time off a tank), `--standins` (each non-tank
holding Keleseth: class, hold, empowered lances on it and its stacks as each landed, `bpc.walkin`
and `bpc.regain` walks reached of those started, Hand of Protection, Divine Shield or Ice Block on
it, death while holding him), `--prison` (heroic, per
member: Shadow Prison damage by what moved it, knockback, the last walk or none, peak stacks,
deaths, `rest` time), `--brake`, `--dispels` (also Mass Dispels dealt and cast), `--idle` (casts on
a prince without the Invocation by members that don't own him and by pets, from 1.5 s after each
`bpc.phase` step, by spell and role, Searing Totems apart),
`--defensives`, `--cheats`, `--guide` (one line per guide tactic, pass or FAIL against the threshold it
prints, from damage, auras, casts and snapshots, so it reads an older build too; the sheet's tank
jobs, spots and opening among them; `tank jobs` counts Keleseth on his stand-in as on a
tank, `stair-top tanks` a prince only on its owner,
against the spot that owner holds, `in reach` the ranged's share of each phase out of the empowered prince's
reach, `vortex spread` names the first cast of Valanar's second phase, `heroism` fails when nobody
casts it, `aura mastery` judges only a ball that went off with stacks (largest raw
Flames over the base plus half a stack), `inferno away` the victim's step until the ball chases
somebody else, `nitro boosts` matches each use to its `bpc.nitro` row, and `idle princes` counts
the `--idle` casts, blind to DoTs and to casts under way at a change), `--changes` and
`--window <report>...` (Test runs). `--summary` is
`--swings`, `--lances`, `--climb` and `--landings`.
`blood_prince_trash.py` reads a trash file: banner and cheats.

## Blood Prince trash

Boss id 14, slug `blood-prince-trash`, prefix `bpc.`. The state goes `NOT_STARTED` then `DONE` once
the four spawns guarding the Crimson Hall door (201479, 201482, 201646, 201659) die, never
`IN_PROGRESS`, and none of the trash is boss-flagged. So a `UnitScript` in `Shared/ICCScripts.cpp`
opens the trace with `RaidObs::MarkPull(map, creature, "blood-prince-trash")` when any spawn of the
Darkfallen Advisor 37571, Archmage 37664, Blood Knight 37595 or Noble 37663 engages a player (18
spawns on 631). The pull that kills the last door guard closes on the `DONE`, as `kill`; any other
closes `idle`. A pet's pull is traced only once one of them engages a player: each fires the hook
once, at `Creature::AtEngage`, on its first target. The strategy has no trash code.
