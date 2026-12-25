# Valithria Dreamwalker

Boss id 10, trace slug `valithria-dreamwalker`, prefix `vd.` ([README](README.md)). Code: stem `Valithria`
(`src/Ai/Raid/ICC/Valithria/`); nodes `icc valithria` dodge, burst kick, kite slow, kite, interrupt,
freedom, distract, tank defensive, lust, guardian spirit, amplify, beacon, dream aura, dream
mastery, pet, dream heal, dream, portal, taunt, tank stand, raid stand, nova, trap, snare, void,
ranged stand, target, innervate, heal; multipliers `icc valithria splash`, `icc valithria dream
totems`, `icc valithria worm dots`. Core: `boss_valithria_dreamwalker.cpp`. Main guide: the video
guide and its assignment sheet.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps a difficulty row through
`GetSpellIdForDifficulty`. Every area is a creature's on players: centre to centre.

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

navprobe `--nav 0x09` settles every point within 30 yd of her at 364.86-364.88, 11 rings of up to 48
headings, each in sight of her; 427 sight lines from the 25 yd ring to every cloud spawn and between
every pair of clouds are clear. Every derived stand stays in that disc: dodge spots, the kite ring at
25 yd (24 points), the heal walk to 25 yd, the landing point (the bot's bearing from her, at most 25
yd out, 1 yd above her), the tanks' waiting stands 18 yd from her along y (west +y, east -y), the raid
healer's 5 yd from her toward the entrance (+x), the parked pet's 2 yd that way, Frost Trap spots
25-28 yd out on a suppresser's bearing and a Disengage's landing. Her spawn
settles at 364.873. Exceptions:

- The tanks' pillar stands, on y 32.3 yd west and 31.3 yd east of her: the floor ends there (32.38 and
  31.36), 0.85 and 0.65 yd before the stone of a wall pillar 8-10 yd wide, at 364.87-364.88 over 3x3
  yd, in sight of her, the raid healer, the other tank and every portal. An abomination stops 4.6 yd
  inside them. A tank pushed off one steps 5.5 yd aside along x, to 31.0 yd west or 29.8 yd east.

- Spray dodge spots follow the abominations, 24-45 yd from her, so the map's collision check
  (`CheckCollisionAndGetValidCoords`) settles each.
- Frost Nova posts reach 40 yd out on a suppresser's bearing, its walk-in line from the doors (x
  4166/4241, y 2411.5/2557.5; 63°, 117°, 243° and 297° from her), and ranged door stands 35 yd on a
  door bearing. navprobe settles every heading at
  28-31 yd; past 31 yd only headings within 8° of ±y (82-98°, 262-278°) leave the floor, 27° or more
  off any door bearing, and the door bearings settle at 364.54-364.88.

## Duties

- **Live** while her state is `IN_PROGRESS` and the bot is within 100 yd of her. For a bot still
  flagged in the air within 100 yd of her spawn the dream node also runs between pulls, and the gate
  (`VdGate`) stays open past `DONE`, so it lands with real fall damage after a wipe or the win.
- **Healer split** (`vd.healer`): bot healers only, a discipline priest first, then non-paladins, by
  guid; one raid healer, never the last bot healer. The rest take portals, every wave at any stack
  count.
- **Raid healer stand**: 5 yd from her toward the entrance, walked back to once 5 yd off unless the
  spot sits in a column, burst, void or spray; its generic reach to a far heal target is blocked, the 30 yd
  floor staying within 40 yd of it.
- **Portal healers**: each claims the nearest unclaimed pre-effect, walks to it and parks within 1 yd
  (back past 2.5); a Mana Void on the spot waits for the portal to open, an open portal is worth a
  dropped cast or the rest of a kite or dodge leg. A wave that opens with her at 97% or more is skipped
  (`vd.portalskip`): the claims lapse and they keep healing her. It clicks the real portal within 5 yd,
  out of form and cast first: the click casts Dream State, which a cast in progress refuses. A claim
  ends in Dream State or when nothing stands on the spot. A chased healer claims too, and kites until
  its portal stands open within 5 yd or the straight walk to it stays outside the zombie's running
  reach plus 2.5 yd, the zombie's speed edge over that walk counted; once walking, plus 1.25 yd, so it
  doesn't flap between walk and kite at the edge. A chased healer whose open portal fails that test
  claims the nearest unclaimed open one that passes. Its reach is held, since a far heal target would
  walk it off its portal.
- **Dreamer heals** (`vd.lowheal`): a dreamer (anyone in Dream State or back from it this pull, a
  portal healer or a Twisted Nightmares carrier) runs low under 50% health or under 4 s of its
  Twisted Nightmares (the tick's amount a second, 200 a stack). A bot healer heals the lowest low
  dreamer within 40 yd and in sight, itself included, before her, skipping one another player's
  heal is casting on: a portal healer always; the raid healer ahead of its tank and raid triage
  while the dreamer left Dream State within 10 s, else once the raid holds. In Dream State, where
  dreamers see only each other, this node runs above the flight. Until the healer's Emerald Vigor
  outlasts Dream State by 33 s (the walk to its next portal plus that dream's first cloud), it heals
  with instants only and keeps flying (`fly`), unless the dreamer carries Twisted Nightmares and is
  dire: under 25% or 2 s of it (`dire`). Once the Vigor carries, for a dire dreamer, or for a capped
  healer (Dream flight) before its refresh or approach, it also stops the flight (off the global
  cooldown, at most once per 2 s) for a cast that ends before the descent, or the capped healer's
  refresh or approach, and holds the flight while that heal casts. In the descent (`descent`) it heals with instants until it
  reaches the landing point, then with anything ending before Dream State does: a cast aloft holds
  it up past the end, so it falls. A kiting bot healer carrying Twisted Nightmares that runs low
  heals itself with instants on the walk (`kite`). By class: druid Rejuvenation, Swiftmend,
  Nourish, Regrowth, Healing Touch; priest Renew, Penance, Flash Heal, Greater Heal; shaman
  Riptide, Lesser Healing Wave, Healing Wave; paladin Holy Shock, Holy Light, Flash of Light; a heal
  over time renewed with 2 s left.
- **Healing her**: by name, the bot's best rank, since she is no party member and no generic heal
  reaches her; after a low dreamer, and for the raid healer only while no tank within 40 yd is under
  85% and nobody else under 65%, portal healers never healing the raid; inside 36 yd and in sight, else
  walk to 25 yd from her. By class, renewing a heal over time with 2 s left: druid Lifebloom (3),
  Rejuvenation, Regrowth, Wild Growth, Nourish, Healing Touch; priest Renew, Penance, Greater Heal,
  Flash Heal; shaman Riptide, Healing Wave, Lesser Healing Wave; paladin Holy Shock, Holy Light, Flash
  of Light, its Holy Light on the parked pet instead while its beacon is on her and the pet within 40
  yd and in sight, marked as a heal ahead (`MarkHealAhead`): the pet is always at full health, where
  `PlayerbotAI` cuts a heal. Earth Shield and Sacred Shield stay on the tank.
- **Beacon of Light**: a paladin bot healer on the raid duty, on any duty on heroic, or while a pet
  hunter is named, keeps its beacon on her, recast inside 5 s of its end, the generic beacon nodes
  blocked (`vd.beacon`).
- **Pet** (`vd.pet`): while a holy paladin, bot or player, lives, the lowest-guid bot hunter with a
  live pet, Tenacity first, sends it passive on stay to 2 yd from her toward the entrance, again
  once it is 3 yd off and not on its way. The fight's end returns every pet left there to the config
  stance (`Playerbots.DefaultPetStance`), following.
- **Innervate**: every druid bot but a tank, outside Dream State, casts it on the healer with the
  least mana under 60% in range and sight, itself included, skipping portal healers and anyone
  carrying Emerald Vigor, which refills them; above the heal node, so a resto healer gets to it. The
  generic self and healer Innervates are blocked.
- **Push** (`vd.push`): open while she is at 80%+, no bot healer is in Dream State and a healer carries
  Emerald Vigor, the guides' 80% after a Dream State. The lowest-guid shaman bot able to, neither Sated
  nor Exhausted (the DBC allows that cast), casts Heroism or Bloodlust when none runs, from this
  encounter node, not a hook: the base burst gate holds lust off non-boss adds and a friendly boss, and
  a per-boss window can only hold. The lowest-guid priest bot able to casts Guardian Spirit on her
  whenever hers has run out.
- **Amplify Magic**: the lowest-guid mage bot not dreaming or kiting, within 30 yd and in sight,
  keeps it on her from the pull.
- **Dream flight**: straight 3D splines with the fly flags set by hand (no client answers the aura,
  and the generic movers fly only with a flying master). A bot whose Emerald Vigor has under 6 s
  left flies to its nearest unburst cloud (`refresh`); every other bot dreamer flies straight to
  the shared cloud nearest the group's lowest-guid member (`cloud`). A cloud counts as burst,
  skipped 5 s, once a bot dreamer's Vigor duration rises while that cloud is its nearest and within
  15 yd, or once the leader has waited 1.3 s within 3 yd; the shared cloud then moves on. A player
  in Dream State leads instead. A heroic bot dreamer at 30 stacks or more is capped: out of the
  group and the player's lead, it refreshes as above; while its Vigor won't carry (counted 1.5 s
  short, so a joined cloud carries), it holds a carry cloud until burst, by guid the nearest
  unburst one no other capped dreamer holds, the shared one last, which the shared cloud never and
  a refresh only last takes; from 10 s left it waits 12 yd off that cloud,
  starting no cast below the dreamer heals (`approach`), and from 7 s left
  flies into it (`carry`), from 8.5 s once another dreamer is within 8 yd of it (`join`); otherwise
  it holds 15 yd from her on the shared cloud's bearing (else its own), 5 yd up, under and inside
  the ring the clouds spawn on (`clear`). With no shared cloud left, an uncapped bot dreamer whose
  Vigor won't carry waits 9 yd off the nearest cloud another dreamer holds, inside the burst's 10 yd
  and outside its 5 yd trigger (`wait`), else stays put (`hover`). A flight re-aims once its point
  moves 2 yd. The clouds are read from the combat trigger, which shares the Dream State phase; she
  doesn't. Descent in the last 3.5 s; once out, a bot still flagged drops through `MoveFall` and
  `HandleFall`, since no client sends the landing that applies fall damage. `PlayerbotAI::CastSpell`
  exempts Dream State 70766 from its in-flight refusal, as it does Gravity Lapse, so heroic dreamers
  heal each other.
- **Crusader Aura in the dream**: a paladin bot in Dream State without it casts it, and its other
  auras, the ICC resistance-aura raise included, are held until it leaves. Its +20% (aura 210, not
  stacking, party-wide) is the base `Unit::UpdateSpeed` applies Dream State's +100% to, so its
  party's dreamers fly at 2.4 times instead of 2. With its own Crusader Aura up and over 5.5 s of
  Dream State left, it casts Aura Mastery, which doubles the aura's effects for 6 s: 2.8 times. The
  generic Aura Mastery is held for paladin bot healers all fight.
- **Halves** (`vd.side`): bot tanks and damage dealers, kept once set; each new one joins the half
  with fewer of its kind (tank, melee, ranged), then of its class (so mages and death knights
  split), else west. An add's half is where it was first seen. On 10-man the adds come only from the
  two north doors, one each side.
- **Targets**: a player's skull, a tank's own abomination, then the kill order: skeletons, suppressers,
  worms on a tank for over 10 s, archmages, zombies (heroic ranged: before archmages), then
  abominations and other worms as one rank; adds within 50 yd of her, a damage dealer's own-half
  suppressers within 80. Melee take any add of their own half before one of the other. Ranged take what
  is in spell reach before what is not, skeletons first wherever they are, then the kill order, own
  half and nearest her. A tank takes only adds within 12 yd of his waiting stand, so he is there when
  the next abomination comes. The current pick is kept while it ranks the same (3 yd more reach for
  it). `Attack` refuses a pick out of sight, so a damage dealer whose suppresser pick is walks toward
  it (`ReachCombatTo`, half the gap a walk) until it isn't, where a ranged one stops. Zombies are
  ranged only, and none at 1 health (bursting, past damage); damage dealers take an abomination once it
  has stood within 8 yd of the tank it is on. A warlock casts no spell with a periodic damage or leech
  aura, channels aside, on a worm off a tank.
- **Tanks** (`vd.tank`): each abomination to a free bot tank of its half, else the nearest free one. A
  tank taunts its own back, else a worm off a non-tank, a healer's first, then the nearest; generic
  taunts, which would pull a zombie, are blocked. Unless dreaming or kiting he walks (`vd.stand`) to
  his waiting stand with no pick (`idle`, once 6 yd off), while his abomination is over 50 yd from her
  or within 30 yd of the stand with his taunt ready (`wait`), and while it runs at him (`hold`, both 2
  yd). Else he goes and gets it. Once it is on him, within 8 yd, and the way from it to the pillar
  stand leads within 35° of straight outward, he walks out through it to the pillar stand (`pillar`, 1
  yd) and stays until it dies or is off him and over 12 yd away, so it turns and looks at the pillar. A
  column or a void pushes him to the nearest clear of the pillar stand and its two side steps; an Acid
  Burst only uncovered (Burst kick) and under 50% health. His reach and charges are blocked while he
  waits or holds, `tank face` all fight, since it turned abominations sideways.
- **Ranged door stand** (`vd.stand` `door`): from 10 s before the next suppresser wave (the periodic
  timer of 70912 on the Lich King controller, guid slot 36) and while no suppresser of its half lives,
  a ranged bot damage dealer but a hunter, not dreaming or chased, waits on her bearing to a door of
  its half: by guid among its half's such bots, alternating the north and south door at 25 (north only
  at 10), 30 yd out plus 2.5 yd per such bot ahead of it at its door, at most 35. It walks there once 5
  yd off, unless the spot sits in a column, burst or void or would put its pick out of spell reach less
  3 yd or out of the spot's sight. At other times it stays where it last cast.
- **Distract** (`vd.distract`): per zombie neither bursting nor shot at in the last 1.5 s (the
  shot's flight), chasing a non-hunter untaunted or with its taunt under 1.5 s from fading, the
  nearest bot hunter off the global cooldown, else the nearest on it, not chased itself or dreaming,
  in control, with Distracting Shot off cooldown, paid for, in range and sight, casts it, one zombie
  each, so the zombie turns onto a ranged kiter; it waits out the global cooldown and drops a
  channel (Volley) to cast. `CanCastSpell` refuses during both, which kept channelling hunters out
  of the election. The taunt lasts 6 s against an 8 s cooldown, and threat then sends the zombie
  back to the top damage dealer, so the other hunter chains it.
- **Kite**: a bot whose zombie is within 20 yd, until it is 22 off, unless it is a tank with an
  abomination assigned, on it yet or not; one chased from up to 45 yd is only kept off the nova and
  door walks, and freed. Once the zombie is within its running reach plus 5.5 yd (about 13) and runs at
  90% of the kiter's speed or more, it drops its cast and uses Nitro Boosts. It walks forced along the
  ring, two points (30°) at a time away from the zombie, else three, one, or back the other way, boxed
  in the ring point farthest from it; legs pass the zombie outside its running reach plus 2.5 yd (about
  10), or, once inside that, never closer than it already is, end 12 yd off it, keep clear of live
  columns and other zombies' bursts, and re-aim once their point moves 2 yd. Meanwhile it only kites,
  dodges and frees itself; the freedom node runs above the kite, which wins every tick a kiter walks.
- **Kite slow** (`vd.kiteslow`): above the kite, a kiter slows its own zombie while no slow holds
  (as Snare) and its own last slow didn't fail within 1.5 s: a hunter Disengages once the zombie is
  within the Nitro distance at that pace, if the leap, 15.5 yd straight away from it, lands within
  30 yd of her clear of columns, bursts and voids; else any bot its ready snare (Snare's list); else
  a hunter lays Frost Trap at its feet with the zombie 8-16 yd behind, as the trap arms 1 s after.
- **Snare**: zombies first, then suppressers still walking in (outside her melee reach): per unit no
  slow holds (none ending over 1 s from now, or a zombie runs at 90% of its victim's speed or more,
  as under a decayed Chains of Ice), the nearest non-healer bot, not kiting or on trap duty, one
  unit a bot, with Chains of Ice (20 yd), Concussive Shot (30), Frost Shock (20) or, on suppressers
  only since its threat would turn a zombie onto the tank, Avenger's Shield (30) ready, paid for and
  in sight: `CanCastSpell` checks neither mana nor runes. A bot whose snare failed sits out 1.5 s,
  and a cast holds its unit's next election 1 s, a Concussive Shot's flight. Ranged only, since
  `IccTryClassCC`'s melee stuns and fears put bots in reach or scatter adds.
- **Frost Nova** (`vd.nova`): suppressers walking in (outside her melee reach, unrooted, over 19 yd
  from her) form a pack per half and door (north or south of her x), led by the one nearest her. A
  half's pack nearest her goes to its lowest-guid bot mage not dreaming or chased, Frost Nova off its
  own cooldown and affordable (the global cooldown and casts don't unpost it); its second pack (both
  doors on one half, 25-man only) to the other half's such mage while no suppresser of that half lives.
  The mage takes the spot on its lead's bearing 28 to 40 yd from her, in 3 yd steps, clear of columns,
  bursts and voids, preferring one it already stands on (`blocked` when none is clear). It walks there
  (`walk`), dropping its cast and any stale move of combat priority or lower, and holds (`post`), any
  other movement but kite, dodge and void blocked. It drops its cast and novas (`cast`), waiting out
  the global cooldown, once its half's walking suppressers within 20 yd are all inside 9 yd, or one
  inside 9 yd is nearer her than it. Evocation is held then: it outranks the nova, so it would take the
  due tick, start the global cooldown and lose its channel to the nova. A half without a bot mage has
  no post; a bot mage never casts its class Frost Nova during the fight, so the cooldown is there for
  them.
- **Frost Trap** (`vd.trap`): per pack (as Frost Nova's) not yet trapped whose lead is over 38 yd
  from her (the spot's 28 plus the slick's 10), a bot hunter not dreaming, chased or elected to
  Distracting Shot, Frost Trap ready and affordable: its half's nearest to the spot, else one of a
  half with no pack walking in. It walks, as the nova walk and under its movement hold, to the
  lead's bearing 28 yd from her (25 past a column, burst or void, else `blocked`) and lays the trap
  within 1.5 yd of it (`cast`); it keeps the duty while the pack's lead, whichever suppresser that
  is, stays over 28 yd out, and its spent trap marks the pack trapped. Distracting Shot outranks
  the walk; Freezing Trap, sharing the 30 s cooldown, is blocked all fight.
- **Kicker** (`vd.interrupt`): per archmage casting Frostbolt Volley, the nearest bot not casting,
  dreaming or kiting with a kick ready, in reach and sight, one per archmage, elected in the 200 ms scan.
- **Burst kick** (`vd.burstkick`): every bot mage and shaman alive, in control, not dreaming or in
  Evocation, with Counterspell or Wind Shear ready, paid for, in reach and sight of a zombie casting
  Acid Burst kicks one: of those it reaches, the one with the fewest kickers so far, nearest on a tie,
  bots reaching fewer choosing first. Elected in the 200 ms scan, which breaks its cast or channel; the
  node runs above the dodge, else a kicker would run instead. The same election over zombies under 15%
  marks a burst covered, and who has 60% health stays for a covered one.
- **Freedom** (`vd.freedom`): a chased bot the Volley slowed frees itself where it can (Hand of
  Freedom, Cleanse, Dispel Magic), else the nearest paladin bot with Hand of Freedom, else the nearest
  bot that can dispel it, within 30 yd and in sight.
- **Spray dodge** (`vd.dodge spray`): from 8.5 s after an abomination's last spray (its aura on a
  member) or, before the first, after it was first seen, a bot not tanking, claiming a portal, dreaming
  or kiting, within 2.75 yd of an abomination with another victim, or inside its spray's own cone
  widened by 16° and 8.75 yd past both combat reaches, walks forced, cutting a cast, to the nearest of
  4 probed spots clear of every such cone (widened by 36°, 10.5 yd past both reaches), 3.25 yd core and
  the column, burst and void hazards: melee on rings at its melee reach and 1 yd inside round its
  target, over 100° off its facing unless it is on the bot; ranged on rings 2-12 yd round itself,
  within spell reach of its target; who has no target in reach yet steps out round itself; healers
  within 34 yd of her, or no farther than now. Melee hit an abomination from a median 4.9 yd (3.4-5.3).
- **Tank valve** (`vd.defensive`): a bot tank its abomination hits spends `NextTankDefensive`
  (physical) under 40%, 50% under Gut Spray; the class nodes keep theirs to 25%; a human tank in that
  state is called (`vd.humancall`).

Rules: follow blocked, since it would walk a bot across the room to its master; avoid aoe blocked, since
it flees 5 yd at most, against the dodges; a healer's walk to hit an add blocked.

## Decisions

- **Kill order** (the video guide's sheet, replacing plan decision 53): skeletons, suppressers,
  archmages, zombies (ranged only), then held abominations and their worms as one rank, area damage on
  the worms. On heroic, where zombies outrun players, ranged take zombies before archmages.
- **The kill order gives way to the walk** (plan decision 429, replacing 201 and 207): comparing the
  kind before the half sent melee across the room 41% of their 15,400 yd a pull, for adds that died on
  the way (25%) or stood in reach under 1.5 s (28%), and ranged took an archmage 67 yd off over an
  abomination in front of them. Damage is about twice what the adds need, so nothing is lost: a replay
  of 30 25H pulls walks 23% less with every add but zombies (16 s, not 14) dying as soon. The half
  before the kind is the mild version; melee kept to 15 yd round their column would save 68% of their
  walking at 4 s longer archmages.
- **Old worms move up** (429): Flesh Rot stacks without end while a worm bites, and the last rank left
  worms on tanks for 46-72 s; both tank deaths of one pull and the only wipe of 30 came from it.
- **Portals skipped at 97%** (429): in 8 of 29 kills the healers went into the last dream with her
  nearly full; staying out would have ended them 14-27 s sooner (estimate).
- **Halves** (the video guide): two even halves with a tank each, mages and death knights split.
- **Abominations at the pillars** (plan decision 429, the user: "with tanks back touching the column"):
  four of five raid tanks on video hold them there, looking away from the raid. At 18 yd, turned by the
  generic `tank face`, they stood 13-14 yd short of it and 60° off, cost 221 spray dodges a kill, and
  sprayed 6-7 others. The tank waits at 18 yd, since from the pillar itself he would meet it on its
  outer flank, facing the raid.
- **A free tank stays near his stand** (429): he hunted adds within 50 yd of her and was 15 yd off when
  the next abomination came; 16 of 22 abomination kills had it on a tank and lost it again.
- **The spray dodge knows the timer** (429): sprays never come sooner than 9.8 s after the spawn or 10
  s after the last, and 153 of 219 dodges a kill fell in the quiet time.
- **Melee and zombies**: never, per Wowhead's one-shot warning; area damage near one is held too,
  since its threat would turn the zombie.
- **Hunters take zombies** with Distracting Shot (the video guide), so no tank wears one: tanks no
  longer taunt zombies off healers.
- **One raid healer** at 10 and 25 (plan decision 10; the video guide uses one), since the portal
  healers' Emerald Vigor stacks carry her healing. A discipline priest takes it, as in the video
  (every design has one), else a non-paladin, holy paladins being her best healers; it heals her
  too while the raid holds (instant-carry), a small share without Vigor. Portal healers never heal
  the raid (the user's call): their Vigor is what heals her. It stands under her, where
  the video's raid healer reaches the whole raid, rather than following far tanks (round 8's walk
  failed on `6e62e1cd2`).
- **Stacks never drop** (the video guide): portal healers take every wave, heroic too.
- **Heroic stack cap** (plan decisions 194, 202, 208): from 30 stacks a portal healer keeps clear of
  group bursts and takes clouds only to keep its stacks, so they grow about two a wave, not six. One
  cloud a dream can't keep them: dream entries come about 46.5 s apart (20 s inside, a median 26.5 s
  to the next, p90 28.1), past Vigor's 40 s, so it takes two, a refresh and a carry. On `ab30657c7`
  25H portal healers spent 7,621 s at 30+ stacks over 30 pulls, 2,016 at 40+, where Twisted
  Nightmares deaths rose from 1.7-4.0 per 1000 s (30-39) to 11-12; dreams entered at 25+ still took
  a median 6 clouds. On `eb505e4c1` the cap held them to 2,902 s at 30+ and none at 40+, Twisted
  Nightmares deaths 50 → 30, but stacks lapsed in 11 pulls (2 before): in three a capped bot waited
  12 yd off, outside Vigor's 10 yd, while another dreamer burst its cloud, and found no other in
  time. Hence the join. In two it had started a generic 1.4-1.7 s heal there at 7.4-8.2 s left; a
  bot mid-cast runs no triggers, so neither join nor carry could fire. Hence no cast starts in
  `approach`. On `72e8bfe59` (25H with the 30% zone buff) half the 10 lapses were clouds run out: a
  solo uncapped refresher took 5-7 while capped dreamers spent theirs on refreshes, leaving none to
  carry. Hence the held carry cloud. The cap was 25 until then (208: raised once zombie and worm
  deaths fell, 12.5 → 3.7 and 4.9 → 1.7 a pull): with the buff, portal healers at 30-39 stacks died
  to Twisted Nightmares 0 times in 2,243 s out of the dream, 0.7 per 1000 s in it; 40+ untested.
  On `50b75b0cb` (cap 30, the buff on) every 25H pull held the cap, and 30-39 stacks cost 3 deaths
  in 9,756 s; of 2 lapses one was an uncapped dreamer hovering 7.6 s once every cloud left was
  held for a carry. Hence the wait.
- **Dreamers kept alive** (plan decision 157): heroic portal healers survive Twisted Nightmares with
  their stacks by healing each other, and at high stacks by the cap; the dreamer heals outrank her
  and the dream flight, so gathering slows at high stacks. On `f12edcb70` a portal healer died first
  in all 30 25H pulls, 89 of 120 to Twisted Nightmares at a median 26 stacks (39 inside the dream),
  taking 52k from it against 27k healing in their last 10 s; in the dream the flight outranked every
  heal. Stopping the flight for a cast waits for a cloud late enough to carry the stacks to the next
  dream: stopping from the start (`852104884`) cut the dream's last cloud, and 25H stack lapses
  rose from 3 to 23 of 30 pulls, 41 of 53 after a dream with 5 s or more of such heals, while casts
  gave 14% of the healing inside the dream (HoTs and instants the rest). Kept stacks grow the DoT:
  on `347e9b710` lapses fell to 10 and portal-healer time at 30+ stacks doubled (at 40+ from 63 s to
  1,912 s over 30 pulls), so 25H deaths to it rose from 20 to 38 while healing kept pace with it
  per stack band as before (0.92-0.98 of its damage from 30 stacks). From about 35 stacks 4 s of it
  tops a 28k healer, so every dreamer reads low: outside the dream portal healers aimed 56-58% of
  their casts at her under 20 stacks, 46% at 20-29, 14% at 30-39 and 4% at 40+.
- **Amplify Magic and Crusader Aura** (the sheet): a mage keeps Amplify Magic on her; a paladin
  dreamer runs Crusader Aura, with Aura Mastery whenever ready (plan decision 115).
- **Designs at 10** (two tanks, the first two healers, the first six damage dealers): none has a
  hunter, so no Distracting Shot (the chased bot kites) and no pet; only A has a mage, so one
  half's Frost Nova post and Amplify Magic there, none in B or C; C has no paladin healer, so no
  dream aura or Aura Mastery.
- **Suppressers slowed** (the video guide): Avenger's Shield, Chains of Ice, Concussive Shot and
  Frost Shock on their walk in, and a mage per half posted in their path for Frost Nova (decision
  116), its root not covered by their immunities; on `f1cd37a61` snares reached 19%/10% of them.
- **Suppressers met on their walk in** (plan decisions 144, 158): a half's damage dealers take their
  own half's suppressers within 80 yd of her, the doors about 82 yd out, rather than 50. At 50, on
  `f6aff54e5`, melee met them a median 13-14 s after first sight, 22 yd from her, and 92%
  channelled, at a median 82%/89% health (25N/25H). Melee alone at 80 left them channelling on her
  in 20 of 30 25H pulls on `852104884`, so ranged join them there. On `347e9b710` ranged targeted
  them from first sight, 78-85 yd out, but held 20-35 yd from her, so they hit them only about 45
  yd out: 14 of 30 25H pulls still failed. Their `reach spell` rows under 1 yd are no short walks:
  they are repeats the last-move gate refused (`wait`) while the first walk ran. On `ab30657c7`
  `Attack` refused 6-14% of bot suppresser picks first, every other refusal ruled out for a
  resolver pick but sight, and those switched a median 3-5 s late against 0.2 s: hence the sight
  walk (Targets).
- **Ranged wait toward the doors only before a wave** (plan decision 429, replacing 201): with the
  sight walk on `eb505e4c1` refused picks switched in 2.1-2.4 s, yet 25H still failed `suppressers on
  her` in 16 of 30: ranged waited 17-20 yd from her and first hit a wave 4.2-4.4 s after first sight,
  52-53 yd out, while channels start at 9-10 s. The door stand (201), 30-35 yd out and inside the raid
  healer's 40 yd, took that to 3.2-3.3 s and 3 pulls on `72e8bfe59`, but held between all waves it cost
  3,008 yd a pull. The last 10 s keep the early cast.
- **Hunters split two jobs** (plan decision 221): off the door stands, since from there Distracting
  Shot's 35 yd would miss most of the kite ring, but walked out to Frost Trap a pack's path, none
  laid on `72e8bfe59`. The spot, 28 yd out, keeps the ring within ±82° of its bearing in Distracting
  Shot's reach, inside the 30 yd floor. Suppressers chase her straight in, over the trap: the first
  within 2.5 yd (body to body) sets it off, its 10 yd slick slows the rest.
- **Second pack novaed** (plan decision 222): a third of 25-man waves bring six suppressers to one
  half in two packs, and one post roots only one pack.
- **Kiters slow their own zombie** (the user's call): the snare election leaves kiters out, so a
  heroic zombie outran a kiter no other snarer reached.
- **Worms off anyone** (the user's call): of the 113 players worms killed on `72e8bfe59` (57 at 25N,
  56 at 25H) 9 were healers and 35 warlocks; tanks taunt them off any non-tank and warlocks keep
  their DoTs off loose ones.
- **Nitro Boosts saved** (decision 114) for a zombie closing in: spent on every kite leg (20-23 a
  pull, mostly with the zombie 20-45 yd off), they were on cooldown for about 70% of zombie kills on
  `f1cd37a61`.
- **Hunter pet in her** (the video, optional; decision 82): Beacon copies a Holy Light on the pet in
  full (before the pet's healing-taken modifiers, overheal included) and Glyph of Holy Light splashes
  10% onto her, about 10% over healing her directly. Until the heals were marked ahead 38 of 8,048
  finished, worth about 37 s a kill (estimate). On normal it moves portal paladins' beacons off the
  tanks. The fight must win without it.
- **Innervate goes to healers, not damage dealers** (the user's call): raid healers run dry, portal
  healers never do.
- **Dream group** (decision 82, stacks the main lever): one shared cloud from the start, a solo
  refresh only to save stacks; the lowest guid leads so every bot agrees. Wowhead's
  refresh-then-gather reached a median 5 clouds a full dream at 25N and 4 at 25H on `f1cd37a61`:
  each burst still waited out 1.3 s at the cloud, gatherers outside the paladin's party trailed at 2
  times, and heroic's 9 clouds, back only after 25 s, went to solo refreshes.
- **Fall**: a bot still airborne takes the fall a player would, not a snap.
- **Ring kite**: a normal zombie settles inside the ring and behind, about 17 yd (outside Acid Burst's
  15 yd), and the kiter stays in heal range; it starts at 20 yd (429), since starting at 45 cost 350 yd
  a pull with the zombie nowhere near. A heroic one outruns the kiter unless slowed, so there the kite
  rests on the snare. A tank with an abomination assigned face-tanks rather than drag it, also while it
  goes to pick the abomination up: kiting then left it loose on the raid.
- **Beacon on her** for raid healers and on heroic (WT and Wowhead heroic tips); Earth Shield stays on
  the tank, no guide asking for it on her and her rarely being hit.
- **Volley is kicked** (both guides), and a kiter it still slows is freed, rather than the kite reversing.
- **Acid Burst is kicked** (plan decision 267) by every bot mage and shaman in reach, its cast lasting
  0.75 s: on `414f52d69` 319 of 368 bursts at 25N and 336 of 363 at 25H, by chance 29 of 360 and 14 of
  358 before. So nobody runs from a covered one (429); of 49 kicks refused in 20 of those pulls 42 came
  after another had landed. The biggest burst hit there took 15.2k, hence the 60%.
- **No opening positions**: the archmages channel on her and pull on approach, so any stand near her
  starts the fight.
- **Resist hook**: fire and frost; nature only while a living hunter is off Viper with 30%+ mana,
  since the shared pick otherwise pins the last hunter in Aspect of the Wild without Viper, and a
  dry hunter casts no Distracting Shot.

## Cheats

Removed:

- `vd.dreamteleport` and `vd.cloudteleport`, same-map teleports onto a human dreamer and the shared
  cloud: replaced by the flight mover.
- The floor snaps (`NearTeleportTo` to z 365 above z 367.961): replaced by the descent and a real fall.
- `vd.nitro` and `vd.speed` earlier: the kite uses the bot's own boots; Dream State's speed is the aura's.

## Known gaps

- No push if she never reaches 80%, and no other healing cooldown is timed to it.
- A kiter the Volley slows with no paladin or priest bot free in 30 yd stays slow.
- Humans hold no duty; a bot may claim the portal a human takes, and claims again if one is left.
- A heroic zombie outruns its victim while neither a snarer nor the victim has a slow ready in range,
  as on its run in from the door.
- A melee bot whose target stands deep in an abomination's cone finds no clear spot in reach and
  stays (`vd.dodge blocked`).
- Damage breaks a Frost Nova's root. A half's second pack gets no post while the other half still
  has a suppresser alive.
- A Frost Nova walk runs straight: across an abomination's spray cone it loops dodge, walk, dodge
  until the wave passes, the post never reached (`late` in `--novas`).
- A tank's reach hold leaves the damage tanks did to archmages and suppressers behind, unmeasured.
- Melee and hunters wait near her between waves: melee first hit a suppresser 45-46 yd from her,
  5.5 s after first sight, and it starts channelling at 9-10 s.
- Guide tactics left out: Lay on Hands on her (a flat heal of the paladin's own health; plan
  decision 119), stuns on zombies (immune), healers flexing from hybrids (no respec), the 15 s
  portal re-entry wait (none on this core), the sheet's two tank healers, flex healer and second
  raid healer (the video's one raid healer kept).

## Test runs

Scenario `icc-valithria` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set
done, dropped between her door and bed at (4270, 2484, 365.35); DC tracks her combat trigger 38752,
since she is friendly, starts the fight by engaging a Risen Archmage on the main tank, and counts a
kill once her boss state reads done; the ICC zone buff is off on normal and 30% on heroic (plan
decision 205, first on the `72e8bfe59` pulls). Two tanks and five healers at 25, two and two at 10.

**Done** under the loop's 8-of-10 rule per roster design at 25N and 25H, then the 10N and 10H checks.
No baseline: every pull wiped on `6fb528b18`, `3a80eba9f`, `d98c29b4a` and `a0320f695`; 25N killed
twice in 30 on `4f95646ef` (once clean), three times on `ba0a7ffd7` and twice on `42a171ef9`, all
clean, never on `6e62e1cd2`. With the video guide's tactics 25N killed 22 of 30 on `f1cd37a61`, 6
of 10 clean in each design, 27 of 30 on `f094c7a60`, 28 of 30 on `f6aff54e5`, 27 of 30 on
`f12edcb70`, 30 of 30 on `5d8570dba` (clean 10/9/10 in A/B/C), 26 of 30 on `852104884` (clean
10/8/8), 30 of 30 on `347e9b710` (clean 10/9/10) and on `ab30657c7` (clean 9/10/9), 29 of 30 on
`eb505e4c1` (clean 9/9/10, a median 6:14 and 1 death, passing the 8-of-10 rule) and 27 of 30 on
`72e8bfe59` (clean 8/9/7, a median 2.5 deaths) and 30 of 30 on `50b75b0cb` (clean 10/10/10, a
median 6:17 and 1 death). 25H wiped every pull through `eb505e4c1` (a median 6:31 and 32 deaths,
her peak at best 85%); with the zone buff it killed 24 of 30 on `72e8bfe59` (clean 6/6/8), a median
6:23 and 3.5 deaths, and 30 of 30 on `50b75b0cb` (clean 9/7/8, B one short), a median 6:11 and 2
deaths. On `414f52d69` 25N killed 28 of 30 (clean 9/9/9, a median 6:24 and 1 death), 25H 27 of 30
(clean 9/7/9, a median 6:13 and 2 deaths).

**`--guide` over the 60 pulls on `414f52d69`** (fails of 30, 25N/25H): stacks kept 1/5, acid burst
kicked 3/1, stacks per dream 0/4, dreamers alive (heroic only) 4, suppressers on her 1/3, suppressers
novaed 2/1, frost trap 1/1. `tank stand`, `own half`, `kill order` and `pet beacon` there scored the
tactics before decision 429 and the heals started, not finished.

**Before decision 429** (`--backouts`, 25N/25H on `414f52d69`): pet heals finished 0.6%/0.6%, sprays on
others 7.1/7.3 a kill, abominations settled over 8 yd from their place 64%/65%, melee 306/303 and
ranged 172/169 yd a minute, suppressers channelling 106/101 s a kill, skeletons over 15 s 8.9%/12.5%,
archmages a median 13.0/13.4 s, burst hits 2.1/1.9 a pull.

**Open** (a pull on `414f52d69`, 25N/25H): worm melee 1.1/1.2, zombie melee 1.0/1.3, abomination melee
0.7/1.6, Flesh Rot 0.3/0.1, Gut Spray 0/0.4; heroic dreamers dying at 25-37 stacks when add melee, a
Gut Spray or an Acid Burst lands on top of Twisted Nightmares; Frost Nova late on 21 of 289 heroic
half-waves on `852104884` (the spray-cone walk loop); a paladin dreamer back at low health
re-beacons her before healing itself; heroic Nightmare Clouds left unburst wear her down (8k every
3 s each at 25H), unmeasured.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `vd.health` | latch | Her health floored to 5%, from the scan: the only record, since a friendly boss is never sampled |
| `vd.wave` | per bot healer | `pre` while pre-effects show their visual, `open` while a real portal stands, `none` |
| `vd.healer` | traced map, healer → duty | `1` raid, `2` portal, `0` released |
| `vd.portalclaim` | traced map, healer → pre-effect | The claimed portal; `0` once it lapses |
| `vd.portalskip` | latch | Her health as a portal wave the healers skip opened (97% or more); `0` once it is gone |
| `vd.lowheal` | per bot healer | `dream`, `dire` or `out` and the low dreamer it heals first; `fly` with instants only while its stacks need a later cloud, `descent` in the last 3.5 s; `hold` while its heal on one casts in Dream State; `kite` and itself while it heals itself on a kite; `none` |
| `vd.dream` | per bot | The flight rule: `refresh`, `cloud`, `human`, `wait`, `hover`, capped `clear`, `approach`, `carry`, `join`, `descend`, `land`, `none`; `gather` (onto the leader) in older traces |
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

Dream State itself is the `aura` stream (70766), so no probe repeats it; each Column of Frost is a
3 yd hazard circle for 2.5 s. Notes are change-only per bot. `vd.healer` and `vd.side`, set before
the trace opens, are restated within 0.5 s of it. Aura Mastery, Frost Nova (no target), Frost Trap,
Nitro Boosts and Holy Light are `cast` rows; Frost Trap's slick 13810 is a hazard row.

`tools/botobs/bosses/valithria_dreamwalker.py`; its banner names declared keys the pull never wrote,
and `--summary` adds the first four sections:

- `--health`: her start, peak and last `vd.health`, and when she first reached each 10% mark;
- `--chase`: per Blistering Zombie, its moving time and share at 7 yd/s or more (no creature aura
  reaches a trace, so speed is read off snapshots), the snares cast at it and whom it killed;
- `--tanks`: per tank's death, its yards from her spawn and from the raid healer then and 5 s
  before, that healer's mana, and the healing the tank took in its last 15 s by duty;
- `--nightmares`: per death whose last damaging hit was Twisted Nightmares, the player's duty, in or
  out of Dream State and how long after entering or leaving it, its cause (`hit`: other damage 40%
  or more of its last 5 s; `dream`; `exit`: within 5 s of leaving; `kite`: 3 s or more of its last
  10 s kiting; `out`), its stacks, and in its last 10 s the damage from it against the effective
  healing it got by source (self, the healer's duty, other);
- `--stacks`: portal-duty bots by stack band (0, 1-19, 20-29, 30-39, 40+), in and out of Dream
  State: their live seconds, Twisted Nightmares damage and effective healing taken a second, deaths
  to it per 1000 s, and outside the dream the share of their casts aimed at her;
- `--waves`: per wave, pre and open times, the claiming healers and who entered Dream State;
- `--dream`: each Dream State window, `vd.dream` per bot and the `vd.cloud` counts;
- `--vigor`: per Dream State window its bot's stacks in and out, the clouds reaching it (a stack
  gain inside the window or 1.5 s after), the first and the median gap, the time per flight rule;
- `--lapses`: per stack lapse the guide counts, the stacks lost, in or out of Dream State and how
  long after entering or leaving it, and of the dream before it, its last cloud after entry and its
  time on `vd.lowheal` `dream`, `dire` or `hold` (flight-stopping heals) and `fly`;
- `--heal`: `vd.healer` per healer;
- `--mana`: per healer its duty, its casts and their share on her (`cast` rows aimed at her, since
  no `heal` row reaches her), when and how long it sat under 5% mana, and the Innervates it took;
  each Innervate with its target's mana; overheal on raid members by duty, Beacon of Light's free
  transfers aside;
- `--adds`: `vd.target` per bot, melee and ranged bots' live time on each pick, and `vd.tank` per
  tank;
- `--abominations`: each player an abomination's melee killed, against `vd.tank` then: its own tank,
  held by another tank (and that tank's `vd.kite` leg) or by none; the time tanks kited while holding
  one; and per abomination, when it was first seen, first on a tank and settled (on a tank, 2 s within
  0.5 yd), and how far that is from its place 4.6 yd inside the pillar stand;
- `--spray`: Gut Spray hits (the `aura` stream) on the abomination's snapshot target and on
  bystanders, and how many of those stood within 2.5 yd of it; deaths to it by role; spray dodges;
- `--suppressers`: per minute, the mean suppressers alive and channelling Suppression on her, and how
  many died and their median life, all off snapshots: no creature death reaches a trace, so a
  suppresser's last sample stands in; how many a damage dealer of their half targeted, a median how
  long after their first sample and how far from her, and how many channelled on her, at what
  health; per role (ranged without hunters), over suppresser half-waves, its half's living bot
  damage dealers' median yards from her at its first sample, and the seconds to their first cast on
  it and its yards from her then; per role, bots' `vd.target` suppresser picks with the median
  seconds to their snapshot target switching, apart for picks the `icc valithria target` act refused
  (`FAILED`) first, and that action's accepted moves (sight walks);
- `--lives`: per add kind, the median life of those gone before the end, read the same way; per
  player its melee killed, the killer's age, the share of its samples a bot targeted it, and whether
  an add ahead of it in the kill order stood within 50 yd of her (`ahead`);
- `--zombies`: kites, snares, kicks, freedom, dodges and void steps per bot;
- `--push`: the open windows, the lust, Guardian Spirit and Beacon of Light casts, `vd.beacon`;
- `--nitro`: each bot's Nitro Boosts use with its `vd.kite`, the chasing zombie's yards and speed
  (nearest snapshot within 1 s) and a zombie kill within 20 s; per zombie kill, boots spent in the
  3 min before;
- `--bursts`: per zombie's Acid Burst cast, the first bot Counterspell or Wind Shear on it within
  1 s and its delay, the players the burst hit within 3 s, and the ready kickers in reach: bot mages
  and shamans alive, out of Dream State and within their kick's range plus 2 yd in the nearest
  snapshot, its cooldown past since their last cast of it; `vd.burstkick` counts;
- `--novas`: per suppresser half-wave (a half's suppressers first sampled within 4 s) with a living
  bot mage of that half, how many a bot Frost Nova reached, the mage's first `vd.nova` walk, post,
  cast and blocked after first sight, and why none was reached: the mage died, `spent before` (its
  own Frost Nova in the 25 s before), `missed` (it cast), `blocked`, `late` (still walking),
  `never posted`;
- `--traps`: bot Frost Trap casts and the caster's median yards from her, `vd.trap` and
  `vd.kiteslow` counts, and per half-wave with a living bot hunter its suppressers sampled alive in
  a slick and the first `vd.trap` walk and cast after first sight;
- `--defensives`: tank buttons and human tank calls;
- `--cheats`: uses in the pull, none of them hers;
- `--backouts`: the figures decision 429's changes are judged by, each with the limit it is taken back
  at, plus worms on tanks for over 10 s and how long they lived on;
- `--guide`: one line per guide tactic, its measured value and `PASS`, `FAIL` or `n/a` (untested)
  against the threshold in brackets: damage dealers' add samples on the first rank left in the kill
  order as melee and ranged each read it (Targets; spell reach taken as 32 yd, hunters 37) (75%+) and,
  with a choice, on their own half (80%+), the adds within the resolver's reach (50 yd of her, 80 for
  the bot's own-half suppressers); skeleton median life (20 s or less); suppressers channelling on her,
  mean up to the first tank death, after which the adds cascade through the raid (0.5 or less); halves
  (tanks, melee and ranged each within 1); bot tanks' median yards from their pillar stand while an
  abomination's target (5 or less) and abominations first held by their half's tank, of those first
  held while it lived and held no other (75%+); the raid healer's median yards from its stand (6 or
  less) and bot tank samples within 40 yd of it (90%+); every raid-duty healer a Penance caster;
  Emerald Vigor or Twisted Nightmares removals on bots, those within 2 s of a death, on a bot then on
  raid duty or released, or after a skipped portal and before the bot's next dream aside (0), with the
  peak stacks; the median clouds per bot dream lived to 19 s, on heroic only those left under 30 stacks
  (6+), and apart those of heroic dreams entered at 30+ (`stack cap`, 2 or less); bot deaths to Twisted
  Nightmares up to the first tank death (0, `n/a` with none carried); zombie chase samples on a hunter,
  of those on one or with a bot hunter alive, out of Dream State, unchased and with Distracting Shot
  off cooldown within 35 yd for 1 s (85%+, no bot tank taunt at a zombie), with Distracting Shots and
  `vd.distract` elections; Amplify Magic on her (by 1:00); paladin bots' Dream State windows with
  Crusader Aura up 3 s in (80%+); bot paladins' Aura Mastery casts, all in Dream State (1+);
  suppressers snared, novaed or slicked at least once (50%+); suppressers first sampled while a bot
  mage of their half lived, within 11 yd of a bot mage's Frost Nova in the nearest snapshot (50%+, n/a
  without such a suppresser); half-waves with a living bot hunter with a suppresser slicked (`frost
  trap`, 50%+); bot Nitro Boosts uses with the zombie within 14 yd (75%+); Acid Bursts kicked, of those
  met by a kick or a ready kicker in reach as `--bursts` reads them (75%+); bot paladins' Holy Lights
  on the `vd.pet` pet among those on her or it while parked and the pet lived (75%+), and of those the
  finished (80%+).

`--window [--traces <folder>] [--jobs <n>] <report>...` pools `--backouts` over a window report's pulls,
all and per composition, passing or failing each limit, and counts the `--guide` fails.
