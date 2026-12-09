# Blood Prince Council

Boss id 7, slug `blood-prince-council`, prefix `bpc.` ([README](README.md)). Code: stem `BloodPrinces`
(`src/Ai/Raid/ICC/BloodPrinces/`); nodes `icc bpc` dodge, raid cover, lance external, flame defensive,
prison defensive, lance defensive, dispel, tank defensive, ball, prince taunt, nucleus, soak, target,
stand, brake, hands off; multipliers `icc bpc` splash, brake, direct hit, hands off. Core:
`boss_blood_prince_council.cpp`.

## Mechanics

Ids and damage are 10N/25N/10H/25H where they differ; code remaps a difficulty row through
`GetSpellIdForDifficulty`. Every area is a creature's or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Three princes | Valanar 37970, Keleseth 37972, Taldaram 37973, guid slots 21/19/20. Any engage pulls all three in one update; Valanar's sets `IN_PROGRESS`, his death is `DONE`, one death kills the others. Taunt DR (`flags_extra` 0x80000); immunities -361 block neither taunt nor attack-me. Berserk at 10 min; leaving the ellipse round (4660.95, 2769.19), 85 by 60 yd, evades them | 2-3 tanks: one on Valanar and Taldaram, one on Keleseth, or one each; spots picked in advance; a warlock can tank Keleseth | Tank roster (`bpc.tank`), with one tank in the raid, or two on heroic, a stand-in on Keleseth; recovery taunt below DR level 3, generic taunts blocked; threat brake on the empowered prince (`bpc.brake`) |
| Invocation of Blood 70952/70981/70982 | Only its holder takes damage; on the others damage becomes threat. Valanar at the pull, then at 45 s and every 46 s on to a random one of the other two, the last, Valanar again, by a 25 yd/s missile; the next takes the current one's health | Kill the empowered one | Resolver on the empowered prince (`bpc.phase`, `bpc.target`) |
| Kinetic Bomb 72053 | 1.5 s cast at 18-24 s, then every 30.5 s (10) or 20.5 s (25). A bomb 38454 appears 20 yd above its Kinetic Bomb Target 38458, at a random point within 50 yd of Valanar, falls 2 yd/s (heroic 3) and explodes within 2 yd of that target: 72052 10.8-13.2k/12.6-15.4k/16.2-19.8k/18-22k and a knockback within 50 yd that throws a tank 20-60 yd off his spot. A damaging hit, melee included, never periodic or a DoT's application (Unstable 72059, `spell_proc` `SpellTypeMask` 1), gives it Kinetic Bomb Knockback 72087 for 3 s and lifts it 2 yd/s until 3 s after the last hit. Combat reach 0, so melee hits it within 5 yd, height included. Despawns after 60 s | A hunter or three pets juggle | One duty bot per bomb (`bpc.bomb`), one in reach first, melee only when no ranged one is free, walking into reach before its window, shooting it within 5 s of landing (10 yd over its target, heroic 15; melee add their walk) while it carries no knockback (`bpc.juggle`); one pet per bomb (`bpc.petbomb`), on it only in that window; nobody else touches it; spells that deal no damage held on it |
| Shock Vortex 72037 | 1.5 s cast at 15-20 s, then every 18-23 s while Valanar is not empowered: a vortex 38422 within 13 yd of a random player; from 4.5 s on, 71944 8k/10k/10k/12k and a knockback within 12 yd every 1.5 s, for its 30 s | Stay out; tanks move the princes off one | Nodes within 14.25 yd blocked and re-dealt; a bot without one dodges, forced, cutting a cast (its hits cost more than any cast), melee to within 4 yd of their target's edge (`bpc.dodge`) |
| Empowered Shock Vortex 72039 (73037-73039) | Empowered, every 30 s instead: a 4.5 s cast (heroic 4), then 5k to every player within 30 yd of him and 72038 5k/6k/7k/8k plus a knockback within 12 yd of each of them | Everyone 12 yd apart; melee scatter toward the back, onto the dais; Divine Sacrifice on each | Healers and ranged already on nodes; everyone else runs to a free node it reaches before the cast ends, else to the reachable node that costs the fewest hits (`bpc.slot`, `bpc.hits`); Divine Sacrifice (Raid covers) |
| Shadow Lance 71405, Empowered 71815 | Keleseth casts from 10 yd off his victim, 1.5 s casts: 15.6-16.4k/17.1-17.9k/18-19k/19-20k; empowered 78-82k/85-90k/90-95k/95-100k | Tank him; save cooldowns for his phase; externals on his tank, most of all under 3 nuclei | His tank chains buttons through his phase (`bpc.defensive`); a stand-in spends `icc.personal` on a lance that would leave it under 25%; a healer's external on that victim (Defensives) |
| Shadow Resonance 71943 | Every 10-15 s a Dark Nucleus 38369 at a random point within 60 yd of him, kept if past 35 yd and inside the room (x > 4585, y 2716-2822), else moved to the farthest such point in sight on that line. Area searches skip it (immunities -363), yet Death and Decay ticks (52212), cleaves and chains land on it; it takes the last unit to hit it directly (500M threat) and beams 71822 on it within 15 yd: -35% shadow taken, 1k a 3 s tick, one per nucleus. A taunt lends it for 3 s only: it matches the top threat, on a fresh one a healer's from healing its victim. It damages itself (72980, 4k a 3 s tick) and dies in 75 s untouched | Keleseth's tank holds up to 6; nobody else touches them | His owner hits them within 30 yd and walks toward one (`bpc.nucleus`); nobody else or any pet touches one; area damage held near them |
| Glittering Sparks 71806 → 71807 (72796-72798) | 12-15 s, then every 15-25 s, a cone at Taldaram's victim: fire, then a magic fire DoT and slow, 8 s and 20%, heroic 10 s and 40% | Dispel at once, Mass Dispel on several | The nearest priest or paladin bot within 30 yd dispels each carrier (`bpc.dispel`) |
| Conjure Flame 71718, Empowered 72040 | 3 s cast at 20 s, then every 20-25 s, or 15 s empowered. A ball 38332 (empowered 38451) appears on him 5 yd up at the cast's start, marks a random player more than 10 yd from him and chases it at 11 yd/s from the cast's end; on contact Flames 71393 7.5k/10k/10k/12k within 15 yd, through immunities (`SPELL_ATTR0_NO_IMMUNITIES`) | Victim moves away from others | The victim walks 16.5 yd clear of everyone, else to the least crowded node within 20 yd (`bpc.ball`) |
| Ball of Inferno Flame | Carries 71756 (row 2232), 20 stacks on 10-man and 25 on 25-man, each adding 3520/3200/5280/4800 fire to the explosion; every 0.2 s Empowered Flare 71708 1k/1k/1.5k/1.5k hits players within 10 yd, and each player hit takes a stack | Melee in its path, ranged shuffle in, victim runs straight away through ranged; defensive cooldowns on the catch; Aura Mastery (Fire Resistance) before it lands | Up to 3 soakers, melee first, stand in its path short of the victim and hold there (`bpc.soak`); the victim steps straight away (Balls) and spends a magic button or Dispersion on a catch that would leave it under 25% (`bpc.flame`); Aura Mastery (Raid covers) |
| Shadow Prison, heroic | Valanar's 73001 ticks on every player each second, and on a moving one 72999 stacks: 350 plus 500 a stack, gone after 10 s still | Move only when needed; a defensive for any long move | Generic movers held all fight; only the encounter's movers and reach move a bot; a personal button on a lethal move (Defensives) |

## Layout

Every stand is a point of one triangular lattice with 13.5 yd sides (12 yd vortex plus two 0.75 yd park
tolerances; neighbours sit 13.499 yd apart), navprobed with `--nav 0x09` to within 0.1 yd; every node
sees all three tank spots and Keleseth's place 10 yd east of his (164 `los` rays), and paths to the dais
nodes are normal. Stands park within 0.75 yd and walk back past 2.5. The floor is flat at 361.16 out to
45 yd from (4638.71, 2769.37); the dais east of x 4662 climbs to 364.1. Over the west part sit the
gallery (z 384.7, its Darkfallen still up) and the Blood-Queen 37955's floor (her spot z 402.2): her
engage while the council lives teleports the raid out (Light's Hammer Teleport 70781), a reset.

- **Tank spots**, at the stair foot: Valanar (4655.00, 2749.00), with Taldaram too while one tank
  holds both; Keleseth (4655.00, 2789.50), 40.5 yd north, outside Valanar's 30 yd; Taldaram's own
  tank (4643.31, 2742.25), 13.5 yd west of Valanar's, node 1, a spread node otherwise.
- **Nodes** (`ICC_BPC_NODES`, 41): only 15 reach Valanar's spot within 28 yd, 14 with Taldaram's own
  spot. Healers stay out of that zone while a node outside it reaches a tank spot, each tank spot in use
  reached within 36 yd (held to 38; heals pick targets out to 38.5) by half the healers rounded up, every healer node by one spot at
  least; with no bot tank any node serves. On normal, while the tank holding Valanar and Taldaram is
  over 20 yd off his spot after first reaching it, each healer whose node reaches that spot within
  36 yd and him not stands 34 yd from him on the line to its node, re-aimed past 2 yd, never in an
  Empowered Shock Vortex cast or a vortex; it goes back once he is within 20 yd. The dais field, the
  five dais nodes within 28 yd of his spot, is never a healer's and in his phase no ranged bot's: the melee scatter there. Ranged take the
  nearest node within 28 yd (hunters 32) of the empowered prince, held to 31 (35): 30 yd spells
  (hunters 35) plus both combat reaches, 1.5 and the princes' 1.75, less his drift. During Empowered
  Shock Vortex every other bot takes the nearest free node it runs to at 7 yd/s in the cast left less
  0.25 s, at most 28 yd, forced, cutting a cast: one short of its node when the vortices land takes
  every neighbour's hit. With none free, the reachable node whose vortex hits on it and on the players
  it lands next to are fewest, shared if need be and only if that beats staying put; it gives the node
  back 0.5 s after the cast. A bot without a node holds no stand.

## Duties

The tick scans every 200 ms and deals duties every 250 ms; queries read its
state as missing 1 s after the last scan.

- **Tanks** (`bpc.tank`): bot tanks ranked main tank, assist tanks in order, guid. Three or more:
  Valanar, Keleseth, Taldaram one each; two: Valanar and Taldaram, then Keleseth, on heroic Valanar,
  then Taldaram; one: Valanar and Taldaram, on heroic Valanar alone beside a human tank, who takes
  Taldaram. Keleseth goes to a stand-in while the raid, humans included, has under two living tanks
  (heroic three): a DK DPS, else a paladin DPS, else a warlock, else any ranged DPS, kept while it lives. A tank's resolver takes its own prince somebody else holds first, then its
  empowered one, then the one it is on. With all its princes on it, it walks to its spot; a melee
  owner of Keleseth alone stops once he parks within 15 yd of his spot (he casts from 10 yd plus both
  combat reaches: 13 yd off it while his tank stands on it) and fights him there, dragging him back
  past 19; a ranged stand-in keeps the spot. A prince of its own on someone else is taunted
  only below DR level 3 (`icc bpc prince taunt`). A fourth tank fights the empowered prince under the
  brake.
- **Keleseth's owner**: under 6 Shadow Resonance (past six the ticks cost more than the cut saves) it
  hits the nearest nucleus inside the room box not on it within 30 yd. A tank, DK or paladin turns to it
  and casts its first ready damaging spell in reach: Faerie Fire (Feral) in bear form, Avenger's Shield,
  Death Coil (whose script refuses a target behind, and `CastSpell` doesn't turn the bot), Heroic Throw,
  a Judgement, Icy Touch, Exorcism. Any other stand-in takes the nucleus as its pick,
  its pet held off it. With a 30 yd hit ready (else its stand walks it straight back) or none, it
  walks to 28 yd of one farther off, in his phase too. A stand-in walks only for a nucleus out of
  its reach, and with one in reach skips its spot walk until the hit lands.
- **Targets**: a stand-in's nucleus, owners their princes, a bomb shot, a player's skull, else the
  empowered prince. Area damage is held within 12 yd of a prince without the Invocation, whose damage
  becomes threat, or of a nucleus: area searches skip it, but a cleave or chain takes it, and the
  splash test can't tell them apart. Tanks hold only near a nucleus, counting Hammer of the Righteous
  and Avenger's Shield, which jump to a second target; a tank holding Keleseth never. A bot's pet with
  a nucleus other than its victim within 12 yd of it or of its victim has its area and chained
  autocasts (Cleave, Swipe) off, restored once clear and at fight end (`bpc.petsplash`). On a bomb
  shot or a nucleus grab, spells that deal no damage on landing are held (`icc bpc direct hit`).
- **Hands off** (`icc bpc hands off`): a bomb belongs to the bot whose shot it is now, and to that
  bot's duty pet inside the same window; a nucleus to Keleseth's owner, never a pet. The multiplier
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
  bot whose node won't reach the bomb as it opens walks to a spot on the line to the bomb that does,
  2 yd inside reach, its floor from the map (`bpc.juggle` `walk`), never in an Empowered Shock
  Vortex cast or into a vortex; in the window it leaves its node only while its node is out of
  reach, so a shot never walks it off its node in a cast window. Each bomb also gets the nearest pet
  within 60 yd, hunter, warlock, DK, others, kept while both live; the pet hits it only inside the
  same 5 s, knockback or not, and no other bomb.
- **Balls**: a chased bot walks to the nearest spot within 15 yd 16.5 yd from every other player and
  clear of vortices, else to the node within 20 yd with fewer players in 16.5 yd than where it stands.
  A ball on a bot's totem or minion chases that bot, the totem counting as a player to clear; the
  explosion lands where the ball's victim stands, the soak path ends there. An Inferno ball's own
  victim first takes the clear spot nearest 15 yd straight on from the ball, any spot farther from the
  ball than it stands (`away`), so the path stays straight; else the steps above.
  For a Ball of Inferno Flame with stacks, three non-tank bots without a bomb or a prince, melee first,
  nearest its path: one within 6 yd of the path (Flare reaches 8.6 yd across the floor from a ball 5 yd
  up) and 16.5 yd of the victim holds there (`icc bpc soak hold`), any other walks to the first point
  it reaches before the ball, 16.5 yd short of the victim. Soakers keep soaking through an Empowered
  Shock Vortex cast: an unsoaked 25H Inferno is 132k on the victim, a shared vortex 8k. Ball, soak and
  nucleus walks re-aim once their point moves 2 yd.
- **Defensives**: Keleseth's tank spends `NextTankDefensive` through his empowered phase while he hits
  it; any tank under 40% spends a physical button; class buttons are held to 25%. A human tank is
  called for both (`bpc.humancall`). A stand-in asks `GetRaidPersonalDefensive` on each lance at it,
  the hit due from the cast's end over 1 s of bolt flight, as a victim keeper: an immunity would drop
  Keleseth off it, so no Hand of Protection lands on any prince's owner either. The Inferno victim, or a chased totem's or minion's owner within 16.5 yd of it,
  1.5 s out, spends `NextMagicDefensive` or Dispersion, lasting 0.5 s past the predicted catch, when
  Flames plus the ball's stack bonus would leave it under 25%;
  never an immunity (Flames ignores them) or Cloak of Shadows (Flames always hits,
  `SPELL_ATTR3_ALWAYS_HIT`). On heroic a moving bot spends `GetRaidPersonalDefensive` (`bpc.prison`)
  when Shadow Prison's next 3 ticks at its stacks would leave it under 25%, a prince's owner as a
  victim keeper; Keleseth's owner never in his phase, where its buttons go to his lances.
- **Externals**: on an Empowered Shadow Lance whose hit, after the victim's shadow resistance and
  damage taken cuts (Shadow Resonance), would leave it under 25%, the nearest healer bot in sight and
  in the spell's range with Pain Suppression, Guardian Spirit or Hand of Sacrifice ready casts it, guid
  breaking ties, cutting its cast; never on a victim already under one. Guardian Spirit always
  counts; Pain Suppression or Hand of Sacrifice only if the hit after its cut leaves the victim alive,
  Hand of Sacrifice also only if its share leaves the paladin at 25%.
- **Raid covers** (`icc bpc raid cover`; the class Aura Mastery and Divine Sacrifice are blocked all
  fight): the paladin bot holding Fire Resistance Aura (the resist election hands fire to one with
  Aura Mastery) casts Aura Mastery once a stacked Inferno ball is 1.5 s off a victim within 40 yd of
  it. In the last 2.5 s of an Empowered Shock Vortex cast, with Divine Guardian on nobody, the
  paladin bot with Divine Guardian, Divine Sacrifice ready and 50% health whose Divine Guardian
  (30 yd) reaches the most members within the vortex's 30 yd of Valanar, guid breaking ties, casts
  Divine Sacrifice, removed again once Divine Guardian is up. Healers stand outside the vortex, so
  without a prot paladin it is the holy one from its node.
- **Glittering Sparks**: per carrier the nearest priest (Dispel Magic) or paladin (Cleanse) bot that can
  land it now within 30 yd, kept while it can; nobody walks and no Mass Dispel: the cone mostly hits
  Taldaram's tank, and nodes block the walk.
- **Hooks for the merge stage** (`HookRows()`): burst `IccBloodPrincesBurstWindow` (lust in Keleseth's
  phase, the guide's quietest), opener `GetBpcOpenerBosses` (Valanar), resist
  `IccBloodPrincesResistSchools` (shadow and fire all fight), `IccBloodPrincesFireWantsMastery` (fire
  to a paladin with Aura Mastery).

Rules: targeting owned for the whole fight; node holders keep only attacks and resurrect reach (a
healer walking off breaks the spread), owners
on their spot (a stand-in included) and soakers on the path only attacks (reach would walk a soaker back
to its target before the ball passes); heroic prison hold; spell movers, avoid aoe (it flees a vortex 5
yd and the ball the soak walks into), generic taunts, Death Grip (it shares the princes' taunt DR) and
Army of the Dead (a ghoul's hit takes a nucleus off its tank) blocked; a stand-in's Soulshatter, Fade,
Feign Death and Invisibility (Keleseth and one nucleus are the two attackers that fire them) and
Misdirection (it would hand his threat to the main tank) blocked; Starfall (its stars climb bombs at
any height), a non-tank's Death and Decay (its ticks take nuclei), DoTs cast on attackers and Blade
Flurry (they reach a prince without the Invocation, whose damage turns into threat on the caster)
blocked; tank druids kept out of caster form.

A bomb and a loose nucleus are the picks that can be out of combat: nobody may have hit a bomb yet, and a
loose nucleus has no victim. Both exist only mid-fight, so they pull nothing, and drop target is blocked
while a bot holds either.

## Decisions

- Spots 40.5 yd apart at the stair foot, per the Warcraft Tavern diagram; the old ones were 51 yd
  apart, out of ranged reach of each other. Only about six nodes reach both sides, so ranged change
  sides with the empowered prince and healers never move.
- A lattice, not rings round Valanar: a 25-man ring at 13 yd spacing left the room.
- Melee hold nodes only for the cast; all fight would cost their uptime. They scatter onto the dais,
  the diagram's melee spread area, which the ranged leave free in his phase.
- Healers leave Valanar's zone and reach a tank spot by half of them, not every spot each: with every
  healer on every spot, five of six 25-man healers sat in his 14-node zone and left the ranged and
  melee short. A runner with no free node shares one rather than stay in the melee stack: a shared node
  costs one extra 6-8k vortex, the stack round him one per neighbour.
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
- Keleseth's stand-in is a DK DPS, then a paladin DPS, then a warlock (the user's call), though Warcraft
  Tavern and Wowhead tank him with a warlock: on `ba0a7ffd7` (25H) the warlock, 26-31k health, died
  holding him on all 30 pulls, 9 before 0:46 to plain lances and Empowered Shock Vortex, and all 10
  that met his phase at 0:46 to his empowered lances within 14 s, at 0-3 stacks; with no taunt the
  next one couldn't take him back. A DK has 34-36k, Anti-Magic Shell and Dark Command, a paladin
  32-35k, Divine Protection and Hand of Reckoning, and either is let go to melee him like a tank.
  Never other melee, since he casts from 10 yd. A human tank holds no duty and takes what the bots
  leave: Keleseth at normal, so no bot stands in beside him, Taldaram on heroic.
- Heroic gives Valanar and Taldaram a tank each and Keleseth a stand-in, normal one tank on both
  (the user's call): on `d98c29b4a` their swings landed together for up to 78k against the 25H
  tank's 50-62k health and killed him on 14 of 30 pulls, 7 by 0:15; split, on `4f95646ef`, once.
- On normal, healers walk to a thrown Valanar and Taldaram tank (the user's call): a landing throws him
  34-36 yd, out of every healer's reach. On `4f95646ef` (25N) 24 of his 71 spans over 20 yd off his
  spot had no healer within 38 yd for a while, 74 s in all; he died in 7 spans, 5 of those. Heroic
  keeps healers put: every step stacks Shadow Prison.
- A stand-in with a nucleus in reach holds still for its hit: on `4f95646ef` (25H) it walked to 28 yd
  of a nucleus already in its 30 yd reach, then back to its spot before the hit landed; the first
  stand-in switched walks up to 63 times before Keleseth's first phase, moving 11-33 s of 46, Shadow
  Prison ticks up to 15k.
- Keleseth's owner walks for nuclei in his phase too: a nucleus lives 75 s and spawns 35-60 yd off
  him, so an owner that only holds through his 46 s phase loses one every 10-15 s. On `6e62e1cd2`
  (25H), with no walk in his phase, 70 of the 123 beams that left a living owner there aged out
  (median 75 s), owners took 21 of the 172 nuclei spawned in it, and 10 of the first DK stand-in's
  13 deaths to his lance came after one aged out in his phase, 7 within 3 s.
- Keleseth's melee owner is let go at 15 yd, not 12: on `a0320f695` (25N) he stood 12.5-14.5 yd off
  his spot for 84% of the time his tank parked on it, so the tank held him by Faerie Fire and taunts,
  within 5 yd of him 41% of his hold, and braked bots' DoTs and procs carried them past its threat:
  55 times in his phase, 45 of them braked, and half the 68 lance deaths were theirs.
- Bombs are hit only when low, pets included, unlike the guides' all-fight pets: the old shooter fired
  all fight, a lost DPS slot, and on `6fb528b18` each hit above the window climbed a bomb (25N peaks
  39 yd median, 77 max) and a flying pet after one reached the Blood-Queen (4 of 30 25N pulls
  teleported out). The window is time to landing, since heroic bombs fall faster. Only damaging hits
  proc Unstable, so mages rank above other casters and spells that deal no damage are held on a bomb.
  Melee juggle only when no ranged bot can, as they reach a bomb only at 5 yd.
- A shooter in reach outranks the class order, and one out of reach walks in before its window: on
  `3a80eba9f`, with nobody but the duty bot on a bomb, 66 of 121 25N bombs landed with it out of reach
  as its window opened (median 47 yd, 45 of them hunters picked across the room), and a landing
  throws the tanks off their spots.
- No opening positions: every stand opens on Valanar's engage, and pre-pull stands would catch bots
  walking through.
- Heroic holds generic movers all fight rather than past a stack count (old: 12, tanks 18).
- No Berserk pacing: all three berserk at 10 min whatever the bots do, and lust already waits for
  Keleseth's phase.
- Tanks other than Keleseth's hold area and chained hits near a nucleus, the video's "paladin tanks
  skip Hammer of the Righteous and Avenger's Shield" widened to every tank: on `42a171ef9` tanks' area
  hits took 67 of 158 25H nuclei off a living stand-in.
- One Aura Mastery a Taldaram phase, from the Fire Resistance Aura holder, where the sheet rotates
  three paladins: it doubles only its caster's own aura. Divine Sacrifice only with Divine Guardian,
  whose 20% cut is the point: alone its redirect only drains the paladin.
- The Shadow Prison button is heroic only, as the prison is (decision 30).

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
  melee reach to Keleseth, 13% after stand walks, and 9 of 26 died to it.
- On heroic a thrown tank walks back under his prince on HoTs alone: no healer walks to him.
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
- 25-man scatter overflow shares a node, two vortices each (`--spread` hits); a shooter whose node
  is out of the bomb's reach still leaves it mid-cast.
- A healer node reaches only some tank spots, so a far tank relies on half the healers.
- No personal defensive on the Inferno catch for a class with no magic row (warlock, hunter, mage, rogue),
  and no healthstone: the victim mostly walks, and an item use stops it.
- The soak path is the straight line from the ball to its victim; a kiting victim bends it. The
  fallback node can hop as players move.
- A ball on a pet fighting a prince lands there: its owner walks clear but never calls the pet back.
- A braked bot's DoTs, bleeds and procs keep building threat (Ignite, Explosive Shot, Wandering
  Plague, Deep Wounds): 90% of a slow owner's threat is no margin, so they take Keleseth off a heroic
  warlock stand-in (`--flicks`).
- Glittering Sparks on a carrier with no priest or paladin bot within 30 yd waits for the class
  dispel nodes.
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
done (the council checks none), the room's Darkfallen despawned, the ICC zone buff off. The raid drops
at (4590, 2769, 361.16), the intro starts at 100 yd, the princes stand up about 15 s later, and DC
engages an attackable prince on the main tank, which pulls all three. Two tanks and five healers at
25, two and two at 10. The second tank, the DK (design A) or the bear druid (B, C), holds Keleseth
at normal and Taldaram on heroic, where Keleseth goes to a DK DPS.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks.
Not yet: 25N met it on `4f95646ef` and `ba0a7ffd7`, not on `6e62e1cd2` (clean A 7, B 9, C 10); 25H
1 clean per design on `6e62e1cd2`, 4 kills in 30. Deaths there at 25N: Flames 39 (5 pulls),
Valanar and Taldaram melee 32, Empowered Shadow Lance 14 (3 pulls); at 25H: lance 236, melee 236,
Shadow Prison 182, Flames 57, Shadow Lance 48, Kinetic Bomb 41.

**Open**, ranked:

1. At 25H Keleseth's DK stand-in still dies holding him (26 of 30 pulls on `6e62e1cd2`: his lance
   13, Shadow Prison 9, plain lances 3), then he takes the next stand-in at no stacks and the
   healers. Its stacks fall through his phase as nuclei age out (`--beams`), and its walks stack
   Shadow Prison on it (`--nucleus`, Known gaps).
2. Shadow Prison at 25H, mostly after the tanks fell.
3. An Inferno victim within 15 yd of the melee round Valanar's spot takes them with it; a tank victim
   cannot walk off (15 dead at once on a 25H pull, `71cd04ca2`; 10-16 Flames deaths on each of
   25N A's three unclean pulls on `6e62e1cd2`).
4. Landing bombs throw the tanks off their spots: 3.0 landings a 25N pull on `a0320f695`
   (`--landings`, `--offspot`).

**Next pulls should show:** `--swings` no killing pair at 25H; `--tanks` each prince on its owner
most of the pull (`4f95646ef`: 25H Valanar and Taldaram 90%, Keleseth 45%), and with a stand-in,
Keleseth on it from the first seconds; `--nucleus` a stand-in's flips near 0 and Shadow Prison peak
far under 15k; `--offspot` at normal a healer within 38 yd of a thrown tank within seconds;
`--landings` few, the duty bot in reach and no tank thrown; `--thefts` next to no thefts; `--lances`
with the owner at 4 or more stacks for most lances and none on others; `--beams` most nuclei spawned
in his phase taken and few beams aged out on a living owner there; `--flicks` none, and at normal
the owner within 5 yd of Keleseth most of his hold; `--climb` peaks near the 20 yd spawn, nobody off
the floor, no teleport, and no resets; `--targets` `empowered` for DPS after each transfer,
`recover` only at the pull, `brake` short; `--bombs` shots per bomb under 6 and a pet on each;
`--spread` every non-tank on a node at each Empowered Shock Vortex, `hits` 1 for most and 2 at worst;
`--balls` soakers on every Inferno Flame and no explosion over 20k; `--dispels` covering each
Glittering Sparks. 25H also: Shadow Prison stacks under 10 outside the scatter and transfers. With a
stand-in: `--nucleus` its `cast` or `hit`, grab casts `FAILED` near none; `--standins` a DK holding him
through his first phase, no immunity on it; `--thefts` no pet thefts. `--guide` passes `divine
guardian`, `aura mastery`, `lance externals`, `inferno away` and at 25H `nucleus thefts`, mostly
failed on `6e62e1cd2`.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `bpc.phase` | per bot | `valanar`, `keleseth`, `taldaram`, `none` while the Invocation flies |
| `bpc.target` | per bot | `nucleus`, `owned`, `recover`, `bomb`, `skull`, `brake`, `empowered`, `none` |
| `bpc.tank` | per owner | prince bits 1 Valanar, 2 Keleseth, 4 Taldaram |
| `bpc.slot`, `bpc.hits` | per bot | node 1-41, `0` given up; vortex hits on it in the cast, `none` outside |
| `bpc.dodge` | per bot | `melee`, `clear`, `blocked`, `none` |
| `bpc.bomb`, `bpc.juggle`, `bpc.petbomb` | per duty bot | the bomb, `0` gone; `shoot`, `walk` (into reach before the window) or `wait`; its pet's bomb |
| `bpc.ball`, `bpc.soak`, `bpc.flame` | per bot | `plain`/`inferno`, `minion` when the ball is on its totem or minion, then `clear`, `away`, `step`, `fewest`, `none`; soaker `1`/`0`; the Inferno victim's button, `safe`, `none`, `idle` |
| `bpc.prison` | per bot | heroic button on a Shadow Prison move: a cast or item, `covered`, `channel`, `none` |
| `bpc.nucleus` | per owner | `cast N` (a spell on one), `hit N` (a stand-in's pick), N its stacks; `walk`, `cooldown` (no hit ready in reach), `full`, `none` |
| `bpc.petsplash` | per pet owner | `held` (splash autocasts off near a nucleus), `free`, `none` (nothing to hold) |
| `bpc.brake` | per bot | `1` held, `0` freed |
| `bpc.dispel` | per carrier | the bot dealt to dispel it, `0` done |
| `bpc.defensive`, `bpc.humancall` | per tank | the button spent, `idle`; the call to a human tank |

`tools/botobs/bosses/blood_prince_council.py`: `--phases`, `--targets`, `--tanks` (owners, then each
prince's time on its owner, else on whom by role), `--swings` (Valanar's and Taldaram's melee within
0.3 s on one member, against its health pool, and whether it killed), `--spread`, `--bombs`,
`--balls`, `--nucleus` (also grab cast spans by the action's verdict, each owner's nucleus and spot
walks, switches between them, time moving and highest Shadow Prison tick), `--lances` (per Keleseth
phase: lances on his owner and others, its stacks as each landed, lance deaths), `--beams` (per
Keleseth phase, then outside them: Shadow Resonance beams that left a holder of his bit, by cause,
gone with the median age, taken, out of 15 yd, owner died; nuclei spawned in his phase and how many a
holder took), `--thefts` (per
thief, nuclei taken off the owner by the snapshots' victim column and its casts at one in the 1.5 s
before; pet splash holds; nucleus lives by holder), `--climb` (bomb peaks over
the floor, casts landing above the shot window by caster, members and pets over 20 yd up, Light's
Hammer Teleport), `--landings` (per bomb that went off: its duty bot's distance as its window opened,
walk, first cast, members hit, tanks thrown over 20 yd), `--offspot` (Valanar's owner over 20 yd off
his spot once he has reached it: the nearest healer, time with none within 38 yd, death), `--flicks`
(Keleseth's victim leaving his living owner in his phase: to whom, braked or not, the owner's
distance, lances on that member; the owner's time within 5 yd of him), `--standins` (each non-tank
holding Keleseth: class, hold, empowered lances on it and its stacks as each landed, Hand of
Protection, Divine Shield or Ice Block on it, death while holding him), `--brake`, `--dispels`,
`--defensives`, `--cheats`, `--guide` (one line per guide tactic, pass or FAIL against the threshold it
prints, from damage, auras, casts and snapshots, so it reads an older build too). `--summary` is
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
