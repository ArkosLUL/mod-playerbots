# Valithria Dreamwalker

Boss id 10, trace slug `valithria-dreamwalker`, prefix `vd.` ([README](README.md)). Code: stem `Valithria`
(`src/Ai/Raid/ICC/Valithria/`); nodes `icc valithria` dodge, burst kick, kite slow, kite, interrupt, freedom, distract,
tank defensive, lust, guardian spirit, amplify, beacon, dream aura, dream mastery, pet, dream heal, dream, portal,
taunt, tank stand, raid stand, nova, trap, snare, void, ranged stand, target, innervate, heal; multipliers `icc
valithria splash`, `icc valithria dream totems`, `icc valithria worm dots`. Core: `boss_valithria_dreamwalker.cpp`. Main
guide: the video guide and its assignment sheet.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps a difficulty row through `GetSpellIdForDifficulty`. Every area is
a creature's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Win and loss | Friendly, at (4203.65, 2483.89), guid slot 10; starts at 50%, healed to 100% wins (credit spell 72706), `DONE` ~6.5 s later (Dreamwalker's Rage, then Dream Slip kills the trigger), she despawns 4 s after that; at 0 the combat trigger 38752 (slot 35) sets `NOT_STARTED` and despawns the room 5 s later. `IN_PROGRESS` once a player pulls one of the archmages channelling on her. Immune to percent heals. `CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT`, so raid-targeted spells reach her. Heroic's 7 min berserk is a yell only | Heal her; 5-10 healers in 25, 3-5 in 10, 1 tank; from 80% after a Dream State, lust, Guardian Spirit 47788, Amplify Magic and healing cooldowns; heroic, a paladin's Beacon of Light on her; optionally a hunter pet in her, Holy Lighted under Beacon | Bot healers heal her by name (`icc valithria heal`); the push (`vd.push`); Beacon and Amplify Magic on her; a parked pet (`vd.pet`) |
| Adds | The Lich King controller summons at the doors, north corners on 10-man (x 4241), all four on 25-man, first at: Gluttonous Abomination 37886 5 s, Blistering Zombie 37934 15 s, Risen Archmage 37868 20 s, Blazing Skeleton 36791 30 s, Suppresser 37863 70 s (3 at each of 2 doors; its timer summons nothing on apply). Then every 60 s (archmage and zombie 30 s), from each timer's third tick 5 s shorter a wave for skeletons, 3 for abominations, 2 for suppressers, 1 for archmages, floor 5 s; zombies stay at 30 s. Each attacks a random player within 200 yd; suppressers go for her. None obeys taunt DR | Two halves, a tank each, each killing its side's adds: skeletons, suppressers, archmages, zombies, then abominations and their worms | Resolver by kill order, melee their own half first, ranged what is in reach first (`vd.target`, `vd.side`) |
| Lay Waste 69325/71730 | Skeleton, 15-20 s, every 2 s for 12 s 69326 (row 2095) on the raid | Kill skeletons first | First; fire resistance aura |
| Frostbolt Volley 70759 (row 2112) | Archmage, 2 s cast every 8-15 s, 40 yd, slows 50% for 8 s, magic snare; archmages are silence immune | Interrupt | Third; one elected kicker per cast (`vd.interrupt`); a slowed kiter freed (`vd.freedom`) |
| Column of Frost 70704/71747 | Archmage, on a random player past 10 yd: a marker 37918 that 2 s later casts 70702 (row 2101) 11-20k and a knock-up within 3 yd | Move out | Forced dodge, cutting a cast, to 5.5 yd while the marker is under 2.5 s old (`vd.dodge column`) |
| Mana Void 71179/71741 | Archmage, on a mana user past 15 yd: a void 38068 burning mana within 6 yd every 0.5 s (71086, row 2100) for 30 s; the void lingers to 36 s | Move out | Mana users step to 8.5 yd while its burn aura 71085 lasts, finishing their cast first (`vd.void`) |
| Suppression 70588 | Each suppresser channelling on her: -10% healing taken; it channels only standing still in her melee reach | Kill them before they reach her; Avenger's Shield slows them; a mage Frost Novas them in their path | Second, ranged toward their half's doors in the 10 s before a wave (`vd.stand`); snared on their walk in (`vd.snare`); a mage per half novas them, an idle half's mage a second pack (`vd.nova`); a hunter Frost Traps their path (`vd.trap`) |
| Acid Burst 70744 (row 2096) | A zombie at 1 health roots and casts it, 0.75 s: 9-20k within 15 yd plus a 20 s DoT, then turns unselectable 2 s before despawning. A kick ends the cast: zombies are immune to silence, not interrupt | Nobody near a dying zombie | Bot mages and shamans in reach kick it (`vd.burstkick`); with none ready, or under 60% health, everyone but its victim dodges forced, cutting a cast, to 17.5 yd from under 15% until it bursts (`vd.dodge burst`); kite legs keep out |
| Zombie melee | Huge swings (30-60k on cloth at 25H) landing within 7.66 yd while both run (5 yd floor plus 2.66 leeway); runs 5 yd/s on normal, 8 on heroic (difficulty rows 38723, 38733), against a player's 7; stun immune. Corrosion 70751 is never applied | Hunters take them with Distracting Shot and kite; snare with Chains of Ice; ranged only | A bot hunter Distracting Shots one off anyone else (`vd.distract`); its victim kites the 25 yd ring (`vd.kite`), slowing it itself (`vd.kiteslow`); one snare per zombie (`vd.snare`); melee never target one, ranged fourth; area damage held within 10 yd of one |
| Gut Spray 70633 (row 2002) | Abomination, 10-13 s, instant 104° cone (10N 15°, `spell_cone`) along its facing, 8 yd past the target's combat reach (9.5 yd centre to centre on a player), and anyone within 2 yd of it at any bearing: nature DoT, +25% physical taken, disease | Its half's tank, faced away from the melee; cleanse | Its half's tank (`vd.tank`) holds it with his back at that half's room pillar (`vd.stand`), damage dealers on it fifth once held; the rest dodge its own cone while a spray is due (`vd.dodge spray`); class cleanses; tank valve (`vd.defensive`) |
| Rot Worms 37907 | An abomination's death spawns them on random players: Flesh Rot 72963 stacks | AoE them | Fifth, with abominations, third once on a tank for 10 s; area damage allowed; tanks taunt them off anyone; warlocks put no DoT on one off a tank |
| Portals | Every 45-48 s, first at 45-48 s: 3 (10-man) or 8 (25-man) pre-effects 38186 (heroic 38429) 20-30 yd from her, on her north half on 10-man; their visual 71304 (71986) shows 15 s, then a real portal 37945 (38430) opens on the spot for 10 s and the pre-effect lingers 6 s | 1 healer outside on 10-man, 1-2 on 25-man | Bot healer split; portal healers claim one each (`vd.healer`, `vd.portalclaim`), none with her at 97% (`vd.portalskip`) |
| Dream State 70766 | The portal's spell click: 20 s, phase 16, flight at +100%; phased from her, the adds and everyone outside. Dream Clouds 37985 (heroic Nightmare 38421) hover 17-24 yd up, 25-48 yd round her, wandering 10 yd, back 10 s (25 s) after use; a player within 5 yd bursts one 0.5-1.25 s later. Each Nightmare Cloud casts Nightmares on her every 3 s until burst, 5.5k (25H 8k) | Pop the nearest at once, then fly together; fly low before the end; Crusader Aura, with Aura Mastery, speeds the flight | Flight mover (`vd.dream`, `vd.cloud`); a paladin bot dreamer runs Crusader Aura and Aura Mastery |
| Emerald Vigor 70873, heroic Twisted Nightmares 71941 (DB-only row) | On everyone within 10 yd of a burst cloud, a stack: +10% healing and damage, 200 mana every 3 s; 40 s, up to 100 stacks; heroic adds 71940, 200 nature a stack a second, sharing Vigor's stacks and duration | Never let the stacks drop; heroic: heal each other | Portal healers take every wave at any stack count, on heroic gathering no more from 30 (`vd.dream`); a low dreamer healed first (`vd.lowheal`); no totem in Dream State, where a flying shaman re-dropped them instead of healing |
| Fall | Leaving Dream State in the air drops the player | Fly low | Descend 3.5 s before the end; a bot still airborne falls with real damage, after the win too |

## Layout

navprobe `--nav 0x09` settles every point within 30 yd of her at 364.86-364.88, 11 rings of up to 48 headings, each in
sight of her; 427 sight lines from the 25 yd ring to every cloud spawn and between every pair of clouds are clear. Every
derived stand stays in that disc: dodge spots, the kite ring at 25 yd (24 points), the heal walk to 25 yd, the landing
points (20 yd out, or the bot's own bearing at most 25 yd out, 1 yd above her), the tanks' waiting stands 18 yd from her along y
(west +y, east -y), the raid healer's 5 yd from her toward the entrance (+x), the parked pet's 2 yd that way, Frost Trap
spots 25-28 yd out on a suppresser's bearing and a Disengage's landing. Her spawn settles at 364.873. Exceptions:

- The tanks' pillar stands, on y 32.3 yd west and 31.3 yd east of her: the floor ends there (32.38 and 31.36), 0.85 and
  0.65 yd before the stone of a wall pillar 8-10 yd wide, at 364.87-364.88 over 3x3 yd, in sight of her, the raid
  healer, the other tank and every portal. An abomination stops 4.6 yd inside them. A tank pushed off one steps 5.5 yd
  aside along x, to 31.0 yd west or 29.8 yd east.
- Spray dodge spots follow the abominations, 24-45 yd from her, so the map's collision check
  (`CheckCollisionAndGetValidCoords`) settles each.
- Frost Nova posts reach 40 yd out on a suppresser's bearing, its walk-in line from the doors (x 4166/4241, y
  2411.5/2557.5; 63°, 117°, 243° and 297° from her), and ranged door stands 35 yd on a door bearing. navprobe settles
  every heading at 28-31 yd; past 31 yd only headings within 8° of ±y (82-98°, 262-278°) leave the floor, 27° or more
  off any door bearing, and the door bearings settle at 364.54-364.88.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
vetoes in `ValithriaDefinition.cpp` and `Classes/ValithriaMultipliers.cpp`. **User call** marks a choice only the user
changes; numbered decisions are in the ICC plan. Commits name the build a figure comes from.

### Healers and portals

- **One raid healer** at 10 and 25 (`vd.healer`, decision 10), since portal healers' Emerald Vigor carries her healing:
  a discipline priest, else a non-paladin, holy paladins being her best healers. It stands under her, in reach of the
  whole raid; following far tanks failed. It heals her too while the raid holds.
- **Portal healers never heal the raid** (user call): their Vigor is what heals her. Their reach is held too, as a far
  heal target walks them off the portal.
- **Healing her goes by name**: she is no party member, so no generic heal reaches her. Earth Shield and Sacred Shield
  stay on the tank.
- **A portal healer waits 5.5 yd short of its portal**: a click works from 8 yd (5.5 yd plus both reaches), and walking
  onto the spot cost 20 yd a wave. The stand must stay within that reach, or the bot walks again as the portal opens.
- **A portal click needs the bot out of form and cast first**: it casts Dream State, which a cast in progress refuses.
  An open portal is worth a dropped cast or the rest of a kite or dodge leg.
- **No portal once she is at 97%** (`vd.portalskip`, decision 429): in 8 of 29 kills the healers went into the last
  dream with her nearly full; staying out would have ended them 14-27 s sooner (estimate).
- **A chased healer claims a portal too**, and kites until the straight walk stays outside the zombie's running reach.
  The margin shrinks once it walks, so it doesn't flap at the edge.
- **Beacon of Light on her** for raid healers, for all on heroic, and while a hunter parks a pet in her (`vd.beacon`).
- **A hunter pet parked in her** (`vd.pet`, decision 82): Beacon copies a Holy Light on the pet in full and its glyph
  splashes 10% onto her, about 10% over healing her directly. On normal it moves portal paladins' beacons off the tanks.
  Such a heal must be marked ahead (`MarkHealAhead`): the pet is always at full health, where `PlayerbotAI` cuts a heal,
  and 38 of 8,048 finished before, worth about 37 s a kill (estimate). The fight must win without it.
- **Innervate goes to healers, not damage dealers** (user call), skipping portal healers and Vigor carriers: raid
  healers run dry, portal healers never.
- **The push** (`vd.push`) opens at 80% after a Dream State, with a Vigor carrier out. Lust comes from an encounter
  node, not a hook: the base burst gate holds it off a friendly boss, and a per-boss window can only hold.

### Dream State

- **Dreamers wait 3 yd past the shared cloud, toward the next one**: a cloud sees a player from 5 yd plus reach and bursts
  10 yd wide 0.5 s later, so the group stays inside both with a shorter hop. 4 yd past loses clouds that drift. A burst
  counts as the shared cloud's within 10 yd of it, or as that of a used one still up and nearer, since the nearest one
  can then be the next.
- **The first cloud is the one nearest the portal healers' middle**, not the first dreamer: they enter apart.
- **Dreamers land 45° apart, 20 yd from her**, round the group's bearing: portals open 20-30 yd out, on 25-man all round her, and
  bots landing in a heap shared the near ones. With one low on Twisted Nightmares all go straight down, the shorter
  flight, which leaves time for a timed heal.
- **One shared cloud from the start, led by the lowest guid** (`vd.dream`, decision 82), a solo refresh only to save
  stacks. Wowhead's refresh-then-gather reached a median 5 clouds a dream at 25N and 4 at 25H.
- **Stacks never drop**: portal healers take every wave, heroic too. Dreams come about 46.5 s apart, past Vigor's 40 s,
  so one cloud a dream can't keep them: it takes a refresh and a carry.
- **Heroic stack cap at 30** (decisions 194, 202, 208): from there a healer keeps clear of group bursts and takes clouds
  only to keep its stacks. Twisted Nightmares deaths rose from 1.7-4.0 per 1000 s at 30-39 to 11-12 at 40+; with the
  zone buff 30-39 cost 3 in 9,756 s, 40+ is untested. The cap was 25 until the buff.
- **The cap's parts each answer a lapse**: `join`, since a capped bot waiting 12 yd off missed Vigor's 10 yd when
  another burst its cloud; no cast starts in `approach`, since a bot mid-cast runs no triggers; a held carry cloud,
  since a solo refresher took 5-7 and left none; `wait` 9 yd off a held cloud, inside its burst and outside its trigger.
- **Dreamers heal each other** (`vd.lowheal`, decision 157), above her and the flight: a portal healer died first in all
  30 25H pulls on `f12edcb70`, 89 of 120 to Twisted Nightmares, 52k of it against 27k healing.
- **The flight stops for a cast only once a cloud is late enough to carry the stacks**, or for a dire dreamer: stopping
  from the start cut the dream's last cloud, and lapses rose from 3 to 23 of 30 pulls. Before that, instants only.
- **In the descent only a heal that ends before Dream State does**: a cast aloft holds the bot up past the end, so it
  falls. A bot still airborne takes the real fall, no snap, after the win and a wipe too: hence the gate stays open past
  `DONE`.
- **The flight sets the fly flags by hand**, as no client answers the aura and the generic movers fly only with a flying
  master. Clouds are read from the combat trigger, which shares the dream's phase; she doesn't. No totem in Dream State.
- **Crusader Aura and Aura Mastery are kept for the dream** (decision 115), the other auras held there: its party flies
  at 2.4 and 2.8 times instead of 2.

### Adds

- **Kill order** (the video guide's sheet): skeletons, suppressers, archmages, zombies (ranged only), then held
  abominations and their worms. Heroic ranged take zombies before archmages, as they outrun players.
- **The kill order gives way to the walk** (decision 429, replacing 201 and 207): melee take any add of their own half
  before one of the other, ranged what is in spell reach first, skeletons anywhere. Kind before half sent melee across
  the room for 41% of their 15,400 yd a pull, for adds that died on the way (25%) or stood in reach under 1.5 s (28%).
  Damage is about twice what the adds need: over 30 replayed 25H pulls the walk falls 23% with every add but zombies (16
  s, not 14) dying as soon. This is the mild version; melee kept to 15 yd round their column would save 68% at 4 s
  longer archmages.
- **Worms on a tank for 10 s move up to third** (429): Flesh Rot stacks without end while one bites, and as the last
  rank they stayed 46-72 s; both tank deaths of one pull and the only wipe of 30 came from it.
- **Tanks hold abominations with their back at the room pillar** (user call, 429; four of five raid tanks on video), so
  these look away from the raid. At 18 yd, turned by the generic `tank face`, they stood 13-14 yd short of it and 60°
  off, cost 221 spray dodges a kill and sprayed 6-7 others; so `tank face` is blocked all fight. The tank waits at 18
  yd, since from the pillar itself he would meet one on its outer flank, facing the raid, and walks out only with it on
  him.
- **A free tank takes only adds within 12 yd of his waiting stand** (429): hunting within 50 yd of her he was 15 yd off
  when the next abomination came, and 16 of 22 abomination kills had it on a tank and lost it again.
- **Two even halves with a tank each** (`vd.side`), mages and death knights split.
- **Melee never touch a zombie**, and area damage near one is held: its threat would turn it.
- **Hunters take zombies with Distracting Shot, tanks never** (`vd.distract`): the taunt lasts 6 s of an 8 s cooldown,
  so two hunters chain it. It waits out the global cooldown and drops a channel, since `CanCastSpell` refuses during
  both.
- **A tank with an abomination assigned face-tanks a zombie** rather than kite, also on its way to it: kiting left it
  loose on the raid.
- **Tanks taunt worms off any non-tank, and warlocks put no DoT on a loose one** (user call): of 113 worm deaths 9 were
  healers, 35 warlocks.
- **Amplify Magic on her** from the pull, by one mage.
- **Volley is kicked**, a slowed kiter freed (`vd.freedom`), rather than the kite reversing.
- **Every mage and shaman in reach kicks Acid Burst** (`vd.burstkick`, decision 267), its cast lasting 0.75 s: 319 of
  368 at 25N and 336 of 363 at 25H on `414f52d69`, by chance 29 of 360 and 14 of 358 before. So nobody at 60% health
  runs from a covered one (429); of 49 kicks refused in 20 of those pulls 42 came after another had landed, and the
  biggest burst took 15.2k. The kick runs above the dodge, else a kicker would run instead. A tank holding an
  abomination leaves only for an uncovered one, under 50% health.
- **The spray dodge knows the timer** (429): sprays never come sooner than 9.8 s after the spawn or 10 s after the last,
  and 153 of 219 dodges a kill fell in the quiet time, so it runs from 8.5 s on. It stays out of the abomination's core;
  melee hit from a median 4.9 yd (3.4-5.3).

### Kiting zombies

- **On a ring 25 yd from her** (`vd.kite`): a normal zombie settles about 17 yd behind, outside Acid Burst's 15, with
  the kiter in heal range. A heroic one outruns it, so there the kite rests on the snare. It starts at 20 yd (429): from
  45 it cost 350 yd a pull with the zombie nowhere near.
- **The kiter slows its own zombie** (`vd.kiteslow`, user call): the snare election leaves kiters out. Frost Trap is
  laid with the zombie 8-16 yd behind, as it arms 1 s after.
- **Nitro Boosts only for a zombie closing in** (decision 114): spent on every leg they were on cooldown for 70% of
  zombie kills.

### Suppressers

- **Met on their walk in, 80 yd out** (decisions 144, 158): at 50 yd 92% channelled on her, at 82-89% health. Ranged
  join melee there, as melee alone left them channelling in 20 of 30 pulls.
- **A damage dealer whose pick is out of sight walks toward it**: `Attack` refused 6-14% of picks for it, and those
  switched 3-5 s late.
- **Ranged but hunters wait 30-35 yd out toward their doors, only in the 10 s before a wave** (`vd.stand`, decision 429,
  replacing 201), in the raid healer's 40 yd: from 17-20 yd they first hit a wave 4.3 s after first sight, with channels
  starting at 9-10 s, and the stand took that to 3.2 s, but held between all waves it cost 3,008 yd a pull. At other
  times they stay where they last cast.
- **Hunters keep off the door stands** (decision 221), as from there Distracting Shot misses most of the ring; they walk
  out to Frost Trap a pack's path (`vd.trap`). The spot 28 yd out keeps the ring in the shot's reach. Freezing Trap
  shares its cooldown, so it is blocked.
- **A mage per half waits in their path for Frost Nova** (`vd.nova`, decision 116), its root not covered by their
  immunities; an idle half's mage takes a second pack (decision 222), one in a third of 25-man waves. Evocation is held
  then: it would lose its channel to the nova. The class Frost Nova is off all fight, so the cooldown is there.
- **Snares** (`vd.snare`): Avenger's Shield on suppressers only, since its threat turns a zombie onto the tank. The
  election checks mana and runes itself, as `CanCastSpell` checks neither. Ranged only: `IccTryClassCC`'s stuns and
  fears scatter adds.

### Rest

- **No opening positions**: the archmages pull on approach, so any stand near her starts the fight.
- **Resist hook**: fire and frost; nature only while a hunter is off Viper with 30%+ mana, else the shared pick pins the
  last hunter in Aspect of the Wild, and a dry hunter casts no Distracting Shot.
- **Follow is blocked**, as it walks a bot across the room to its master; avoid aoe too, which flees 5 yd at most,
  against the dodges, and a healer's walk to hit an add.
- **At 10 no design has a hunter**, so no Distracting Shot and no pet; only A has a mage, C no paladin healer, so no
  dream aura.

## Cheats

Removed:

- `vd.dreamteleport` and `vd.cloudteleport`, same-map teleports onto a human dreamer and the shared cloud: replaced by
  the flight mover.
- The floor snaps (`NearTeleportTo` to z 365 above z 367.961): replaced by the descent and a real fall.
- `vd.nitro` and `vd.speed` earlier: the kite uses the bot's own boots; Dream State's speed is the aura's.

## Known gaps

- No push if she never reaches 80%, and no other healing cooldown is timed to it.
- A kiter the Volley slows with no paladin or priest bot free in 30 yd stays slow.
- Humans hold no duty; a bot may claim the portal a human takes, and claims again if one is left.
- A heroic zombie outruns its victim while neither a snarer nor the victim has a slow ready in range, as on its run in
  from the door.
- A melee bot whose target stands deep in an abomination's cone finds no clear spot in reach and stays (`vd.dodge
  blocked`).
- Damage breaks a Frost Nova's root. A half's second pack gets no post while the other half still has a suppresser
  alive.
- A Frost Nova walk runs straight: across an abomination's spray cone it loops dodge, walk, dodge until the wave passes,
  the post never reached (`late` in `--novas`).
- Melee and hunters wait near her between waves: melee first hit a suppresser 45-46 yd from her, 5.5 s after first
  sight, and it starts channelling at 9-10 s.
- A tank's reach hold leaves the damage tanks did to archmages and suppressers behind, unmeasured.
- Guide tactics left out: Lay on Hands on her (a flat heal of the paladin's own health; plan decision 119), stuns on
  zombies (immune), healers flexing from hybrids (no respec), the 15 s portal re-entry wait (none on this core), the
  sheet's two tank healers, flex healer and second raid healer (the video's one raid healer kept).

## Test runs

Scenario `icc-valithria` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done, dropped between
her door and bed at (4270, 2484, 365.35); DC tracks her combat trigger 38752, since she is friendly, starts the fight by
engaging a Risen Archmage on the main tank, and counts a kill once her boss state reads done; the ICC zone buff is off
on normal and 30% on heroic (plan decision 205, first on the `72e8bfe59` pulls). Two tanks and five healers at 25, two
and two at 10.

**Done** under the loop's 8-of-10 rule per roster design at 25N and 25H, then the 10N and 10H checks.

Kills of 30:

| Build | 25N | 25H |
|---|---|---|
| through `a0320f695`, `6e62e1cd2` | 0 | 0 |
| `4f95646ef`, `ba0a7ffd7`, `42a171ef9` | 2, 3, 2 | 0 |
| `f1cd37a61` (the video guide's tactics) to `f12edcb70` | 22, 27, 28, 27 | 0 |
| `5d8570dba`, `852104884`, `347e9b710`, `ab30657c7`, `eb505e4c1` | 30, 26, 30, 30, 29 | 0, her peak at best 85% |
| `72e8bfe59` (heroic gets the zone buff) | 27 (clean 8/9/7) | 24 (clean 6/6/8) |
| `50b75b0cb` | 30 (clean 10/10/10) | 30 (clean 9/7/8, B one short) |
| `414f52d69` | 28 (clean 9/9/9), a median 6:24 and 1 death | 27 (clean 9/7/9), a median 6:13 and 2 deaths |
| `1a067e078` (decision 429) | 30 (clean 10/10/10), a median 5:16 and 1 death | 60 of 60 (59 clean), a median 5:01 and 2 deaths |

**`--guide` on `1a067e078`** (fails of 30 at 25N, of 60 at 25H): acid burst kicked 12/15, though a burst then hits 0.1
to 0.2 players a pull; stacks per dream 0/11, stacks kept 0/3, the rest 2 or fewer.

**What decision 429 changed** (`--backouts`, 25N/25H, `414f52d69` → `1a067e078`): pet heals finished 0.6%/0.6% →
100%/100%, sprays on others 7.1/7.3 → 1.9/1.6 a kill, abominations settled over 8 yd from their place 64%/65% →
14%/12%, melee 306/303 → 261/256 and ranged 172/169 → 119/119 yd a minute, suppressers channelling 106/101 → 67/52 s a
kill, burst hits 2.1/1.9 → 0.1/0.2 a pull. Worse: abomination melee deaths in 30 kills 4/20 → 11/26, zombie melee ones
18/23 → 16/35.

**Open** (deaths a pull on `1a067e078`, 25N/25H):

- Zombie melee 0.5/1.2: 59 of 70 heroic victims had the zombie on them for under 1 s, so a kite can't answer it.
- Abomination melee 0.4/0.9: 44 of 52 heroic ones within 15 s of its spawn; 24 of 43 left the tank after 2.3-3.6 s, a
  taunt's length.
- Worm melee 0.2/0.2; Gut Spray, Flesh Rot and Twisted Nightmares under 0.1 each.
- Heroic dreamers die at 25-37 stacks when add melee, a Gut Spray or an Acid Burst lands on top of Twisted Nightmares.
- Frost Nova was late on 21 of 289 heroic half-waves on `852104884` (the spray-cone walk loop).
- A paladin dreamer back at low health re-beacons her before healing itself.
- Heroic Nightmare Clouds left unburst wear her down (8k every 3 s each at 25H), unmeasured.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `vd.health` | latch | Her health floored to 5%, from the scan: the only record, since a friendly boss is never sampled |
| `vd.wave` | per bot healer | `pre` while pre-effects show their visual, `open` while a real portal stands, `none` |
| `vd.healer` | traced map, healer → duty | `1` raid, `2` portal, `0` released |
| `vd.portalclaim` | traced map, healer → pre-effect | The claimed portal; `0` once it lapses |
| `vd.portalskip` | latch | Her health as a portal wave the healers skip opened (97% or more); `0` once it is gone |
| `vd.lowheal` | per bot healer | `dream`, `dire` or `out` and the low dreamer it heals first; `fly` with instants only while its stacks need a later cloud, `descent` in the last 3.5 s; `hold` while its heal on one casts in Dream State; `kite` and itself while it heals itself on a kite; `none` |
| `vd.dream` | per bot | The flight rule: `refresh`, `cloud`, `human`, `wait`, `hover`, capped `clear`, `approach`, `carry`, `join`, `descend` (straight down), `arc` (to its own landing place), `land`, `none`; `gather` (onto the leader) in older traces |
| `vd.cloud` | the bot that moves the shared cloud | `cloud` and the unit, `none` |
| `vd.target` | per tank and damage dealer | `skull`, `owned`, the add kind, `none` |
| `vd.side` | traced map, tank or damage dealer → half | `1` west (+y of her), `2` east |
| `vd.tank` | traced map, tank → abomination | The one it holds; `0` once it lapses |
| `vd.stand` | per bot tank, ranged bot damage dealer but hunters | Tank: `pillar` while walking to its pillar stand; `wait`, `hold`, `idle` to its waiting stand; ranged: `door` while walking to its door stand; `none` |
| `vd.distract` | per hunter bot | `zombie` while elected to Distracting Shot one, `none` |
| `vd.kite` | per bot | `ring ccw`, `ring cw`, `reverse`, `blocked`, `none` |
| `vd.snare` | per non-healer bot | The spell, `none` |
| `vd.nova` | per bot mage | `walk`, `post`, `cast`, `blocked` (no spot clear), `none` |
| `vd.trap` | per bot hunter | `walk`, `cast`, `blocked` (no spot clear), `none` |
| `vd.kiteslow` | per kiting bot | `disengage`, the snare spell, `frost trap`, `none` |
| `vd.pet` | per bot hunter | `park` and the pet, `none` |
| `vd.dodge` | per bot | `column`, `burst`, `spray`, `blocked`, `none` |
| `vd.void` | per mana user | `step`, `blocked`, `none` |
| `vd.interrupt` | per bot | `volley` while elected to kick, `none` |
| `vd.burstkick` | per bot mage and shaman | `counterspell`, `wind shear` while elected to kick an Acid Burst, `none` |
| `vd.freedom` | per bot | `hand`, `dispel` while elected to free a slowed kiter, `none` |
| `vd.push` | per shaman and priest bot asking | `open`, `closed` |
| `vd.beacon` | per paladin bot healer | `her`, `none` |
| `vd.defensive`, `vd.humancall` | per bot tank; per call | The ladder's cast name, `idle`; the button a human tank was told |

Dream State itself is the `aura` stream (70766), so no probe repeats it; each Column of Frost is a 3 yd hazard circle
for 2.5 s. Notes are change-only per bot. `vd.healer` and `vd.side`, set before the trace opens, are restated within 0.5
s of it. Aura Mastery, Frost Nova (no target), Frost Trap, Nitro Boosts and Holy Light are `cast` rows; Frost Trap's
slick 13810 is a hazard row.

`tools/botobs/bosses/valithria_dreamwalker.py --help` says what each flag prints; `--guide` holds each tactic against
its threshold, `--backouts` each figure decision 429 and the portal healers' places are judged by against the limit at
which its change is taken back,
`--summary` adds the first four sections, and the banner names declared keys the pull never wrote. `--window [--traces
<folder>] [--jobs <n>] <report>...` pools `--backouts` and the `--guide` fails over a window report's pulls, all and per
composition.
