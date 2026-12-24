# Blood-Queen Lana'thel

Boss id 8, slug `blood-queen-lana-thel`, prefix `bql.` ([README](README.md)). Code: stem `BloodQueen`
(`src/Ai/Raid/ICC/BloodQueen/`); nodes `icc bql` dodge, vampiric bite, carrier fear guard, swarming
shadows, keeper ward, pact of darkfallen, tremor totem, bite meet, tank stance, mass dispel, whirl
defensive, whirl cover, tank defensive, anti fear, frenzy cc, taunt, brake, target, innervate, stand,
redirect, heal spread; multipliers `icc bql brake`, `icc bql splash`, `icc bql anti fear totem guard`;
damage hook `IccBqlDamageScript`. Core: `boss_blood_queen_lana_thel.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps a difficulty row through
`GetSpellIdForDifficulty`. The world DB remaps none of hers. Every area is a creature's or a player's
on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Blood-Queen 37955 | Instance guid slot 8. `IN_PROGRESS` at her engage, which evades unless the council is `DONE`; zone combat. Combat reach 7.2, so melee reach her from 10 yd. Taunt DR (`flags_extra` 0x80000), no parry haste (0x8), 0x200 leaves her gravity flag to her script. Evades past 64 yd from (4595.93, 2769.37). Berserk at 330 s: +500% damage done, so Shroud of Sorrow ×6; her bolts skip it | 2 tanks, 4-6 healers (10-man 1-3) | Tank roster (`bql.tank`); recovery taunt below DR level 3, generic taunts and Death Grip blocked |
| Shroud of Sorrow 70986 → 70985 (row 2092) | Every 2 s, shadow within 40 yd: 4k on 10N, 4.5k otherwise | Healed through | Shadow resistance aura (hook) |
| Presence of the Darkfallen, heroic | Each bite stacks 70995 on her: +5% shadow damage done a vampire; her bolts and splashes (71818, 71899, 71446, 71447) ignore caster modifiers, so it never raises them | Raid cooldowns late | Counted on Shroud in the Whirl's predicted hit |
| Blood Mirror 70821 | From 2.5 s, every 2.5 s: links her victim to the nearest other alive player within 39 yd, vampires included; the victim carries 70821, the linked player 70838 and takes each hit the victim took again in its school, only its own immunity counting (`SPELL_AURA_SHARE_DAMAGE_PCT`) | The off-tank stays next to the main tank, in stamina gear | Mirror tank stands on the main tank, everyone else held at the pull until it carries the link; with one tank player in the raid, a damage dealer is the mirror |
| Delirious Slash 71623 (row 2091) | 10-12 s, then every 20-24 s: 50% weapon damage (heroic 75%) plus a 15 s bleed on the linked player within 10 yd plus both reaches, else her victim | Off-tank in stamina gear | Tank buttons under 40% |
| Vampiric Bite 71726, hers | Once, at 15 s, on the highest-threat player who is no vampire and not her victim, the linked off-tank included: Essence of the Blood Queen 70867 (row 2082). It charges her to that player (effect 96); out of her victim's reach there, she walks back to stop 9.2 yd short of it | Bitten third on threat | Tanks but the main one, and a damage-dealer mirror, don't attack her until the first vampire exists; the planned first vampire stands behind her toward the centre, Misdirected onto (`bql.firstvampire`) |
| Essence of the Blood Queen 70867, 70879 after a bite (rows 2082, 2087) | 75 s (25-man 60 s): +100% damage, heals 10% of damage done; 70871 sets threat ×0. It ends in Frenzied Bloodthirst 70877 (row 2083: 71474 on 25-man), 15 s (25-man 10 s), with pacify and silence (72649, 25-man 72650), a magic debuff a dispel takes off | Bite another player inside the window, never a healer: by damage done and distance, the first vampire as late as it can so the next Frenzy misses the Whirl | Each biter is handed a target 8 s before its Frenzy (`bql.bite`), who walks to it just before (`bql.bitecall`); it bites by id, held over an air spread (`bql.bitehold`); Frenzy's pacify never dispelled (`dispel_whitelist`) |
| Vampiric Bite 70946, the vampire's (row 2084) | Melee range, not a vampire, physical: renews the biter's Essence, gives the target one; a target immune to it gets none and the biter stays frenzied. An override spell, never in the spellbook | As above | Cast by id: a name resolves to nothing; never at a player immune to physical damage |
| Uncontrollable Frenzy 70923 | A Frenzy that runs out: a permanent charm with +100% damage; 70924 (25-man 73015, linked) adds immunity to fear and grips, +300% health (25-man +900%) and +1000% healing done; she kills them all if she evades | Mind controlled until killed (Wowhead) | One CC bot per victim (`bql.cc`), area damage held round it; one no bot can control for 2 s is killed (`bql.kill`) |
| Pact of the Darkfallen 71340 | 20 s, then every 30 s (5 s after landing), on 2 players (25-man 3), never her victim, the linked off-tank or a frenzy victim, for 28 s. Every second 71341 hits the carrier and every unlinked ally within 10 yd of it, +10% each 5 s, +20% on heroic; it ends once every member stands within 5 yd of every other | Gather at a spot picked in advance, in the middle | Members meet where their longest walk is shortest (`bql.pact`), or at a human member who doesn't come; a paladin's Aura Mastery, or Divine Sacrifice where the Whirls spare it (`bql.pactcover`) |
| Swarming Shadows 71264 → 71265 | 30 s, then every 30 s (20 s after landing), on a random player not her victim, the off-tank, a Pact member or a frenzy victim: a 2 s warning, then a Swarming Shadows 38163 at its feet every 0.5 s for 6 s, each living 90 s (80 s on 25-man) and hitting 71268 (row 2213) within 4 yd every second; the carrier takes 71277 (row 2214). On 25-man the one 20 s after landing opens about 1.5 s before the next Incite Terror, so every later fear lands on its carrier as the trail starts | Run to the edge of the room, never near the Pact spot; back once the trail ends | The carrier walks a wall lane (`bql.curve`); everyone else dodges, nodes near a shadow are re-dealt (`bql.dodge`), bite, Pact and stand walks detour (`bql.detour`) |
| Twilight Bloodbolt 71818 (row 2109) | 15-25 s, then every 10-15 s, retried every 5 s while she flies, so the first after a landing comes 4-5 s after touchdown, on 2 players (25-man 4) not her victim, the off-tank, Pact or frenzy; 15 yd/s missile, then Bloodbolt Splash 71447 (row 2086) within 6 yd | 6 yd spread, melee in 2-3 small stacks | 7.5 yd lattice, melee in up to 5 groups |
| Air phase | 124 s (25-man 127 s): passive, she runs to (4595.71, 2769.42), casts Incite Terror 73070 there (instant, a 4 s magic fear within 99 yd, no difficulty row), takes off 2.5 s later to 22 yd up at 4.5 yd/s, then Bloodbolt Whirl. The next comes 120 s (25-man 100 s) after she reaches the centre | Priests Fear Ward themselves, then Mass Dispel; Tremor Totem; tanks stay put | Priests ward themselves from 8 s before the walk, but for a keeper (`bql.wardkeeper`); each shaman drops Tremor Totem where its party stands, pulsing just after the fear (`bql.tremor`); a shadows carrier whose trail outlasts her walk spends its own fear guard, else takes the keeper's ward; free priests Mass Dispel the feared, a carrier first (`bql.massdispel`); the main tank holds the tank spot |
| Bloodbolt Whirl 71772 | A 6 s channel at the top: every 2 s 71899 (row 2113) picks a third of the raid not yet hit, so everyone once; it flies 30 yd/s, then 71446 (row 2085) 40 yd/s, each over the distance less her 7.2 reach, and splashes 71447 within 6 yd, all shadow and arcane, so a hit resists on the lower of the two and shadow resistance (Aura Mastery) does nothing: a bolt lands 1.3 s or more after its tick, the last third up to 2.5 s after the channel ends. She starts down 7 s after the cast starts, lands at the centre and runs to her top threat | Spread 6 yd; raid cooldowns, personal ones saved for it, paladins Divine Shield | Melee, spare and mirror tanks take air nodes until 3 s after the Whirl ends; raid cover but Aura Mastery, and a saved personal button from every bot that is no tank (`icc.cover`, `icc.personal`) |

## Phase

`IccBqlPhaseOf` publishes `bql.phase` from her own state: `center` while passive with gravity on (the
walk and Incite Terror), `air` from takeoff until she lands, `ground` otherwise. Not a height test plus
latches: they saw the walk late and misread her tanked off-spot near the centre.

## Layout

A stand parks within 0.75 yd and walks back past 2.5. Every point is navprobed with `--nav 0x09` and
settles within 0.1 yd of its Z; every node's 3x3 grid at 1 yd sees her ramp spot and her air spot 22 yd
above the centre, and those in 38 yd of the tank spot see it and the group spots. The bowl is flat at
400.14 out to 37.5-39 yd from the centre (4595.71, 2769.42) on the sides and past 41 yd at the south
end; the dais north of it is flat at 401.75 from 27 to 37.5 yd north, 12-14 yd either side of the tank
spot, over a ramp, and drops to the council room below (z 361.17) 38.4-39.3 yd out, 30 degrees
either side of north.

- **Tank spot** (4630.71, 2769.42, 401.75), 3.5 yd short of the dais edge (the old one was 1 yd). She
  stops 9.2 yd short of a tank she chases, on the ramp at (4621.51, 2769.42, 401.32).
- **Nodes** (`ICC_BQL_NODES`, 45): one triangular lattice for ground and air (rings round the centre,
  the old air slots, can't hold the ground rules) with 7.5 yd sides (6 yd splash plus two 0.75 yd park tolerances) within
  25 yd of the centre, so a shadow on the inner lane misses it, plus
  three of its points on the dais edge 33-35 yd north, outside the lanes' ends and 8.3 yd or more off
  them: (4627.46, 2758.18) on the dais, (4627.46, 2784.16) on its slope, (4623.71, 2751.68) on the bowl,
  each with a straight bot path from the centre. The 30 ground nodes keep 12 yd off the first fixed Pact spot:
  20 are in caster reach of her ramp spot, 14 in heal reach of the tank spot too. The rest are air nodes.
  A ground node within 7.5 yd of a live group spot is given up: her latch moves the spots onto nodes 1,
  3, 28 and 29.
- **Pact places**: a 4 yd lattice within 28 yd of the centre (149 points, `PickPactPlace`), a point
  taken only on floor within 2.5 yd of 400.14. The three fixed spots, 6 yd south of the centre and 8 yd
  either side of that, set the limit on hits and stand in when no point passes.
- **Lanes**: arcs of 35.5 and 30.5 yd round the centre, 40 degrees either side of north round the south
  end, a point every 5 yd: a horseshoe, so three live trails fit.
- **Melee groups**: 7.5 yd from her latched spot, behind her, then 60 and 120 degrees either side in that
  order (two groups 45 degrees), stepped 30 degrees at a time to at most 120 off her back when a shadow
  or a closer group fouls one, a group left with no spot joining the nearest (`bql.groupspot` `shared`,
  else `own`); on floor within 2.5 yd of her height, 36 yd of the centre. Groups 60 degrees apart are
  7.5 yd apart, tested with 0.01 yd slack:
  float rounding failed the exact test, putting the second group at 90 degrees in half the pulls on
  `6e1e78f04`. 7.5 + 1.5 drift + 0.75 park stays in her 10 yd melee reach. The groups 120 degrees off
  her back stand in her front arc, where she parries (a world boss 14% before expertise, no parry
  haste), 6.5 yd or more from the main tank; the one on the mirror's side lies 5-7.5 yd from the mirror
  at the latches seen on `6e1e78f04`, often within a 6 yd splash.

## Duties

- **Tanks** (`bql.tank`): bot tanks ranked main tank, assist tanks in order, guid: main, mirror, then
  spares. With a human main tank in the group, the first bot tank is the mirror. With one tank player in
  the raid, human or bot, the mirror is the sturdiest damage dealer: plate melee (DK, warrior, paladin),
  then other melee, then ranged, most health, latched so the link doesn't hop as buffs move health; it
  skips groups, nodes, CC and kills. The main tank holds the tank spot all fight, air phase included
  (`bql.tankstand`), leaving it only to fetch her while she is on someone else more than 15 yd off it
  (its taunt reaches 30 yd, her landing spot is 35 yd away). While a shadow lies within 5.25 yd (its
  4.5 trigger plus the park) of the spot or of the mirror's spot 1.5 yd beside it, it takes the first
  of 2, -2, 4, -4, 6, -6 yd along y with both clear on floor within 0.5 yd of the spot's height, else
  no stand: on `ab30657c7` a trail 5.7 yd off the spot dropped its stand, it charged her at the centre
  on landing and the link went to damage dealers (2 of 120 landings). The mirror stands on it (1.5 yd
  beside the main tank's held spot once a bot main tank holds that stand, parked or still walking,
  else on the main tank) and takes an air node over the Whirl (Spread); spares join the melee groups.
  The main tank taunts her back below DR level 3 when she is on somebody else on the ground. A tank
  out of Defensive Stance or (Dire) Bear Form takes it: a braked tank has no target, so its class
  strategy never shifts.
- **Opening** (`bql.hold`): Blood Mirror first links at 2.5 s to whoever stands nearest the main tank,
  so every bot but the main and mirror tanks holds where it stands until the mirror carries 70838 or
  5.5 s pass.
- **Innervate**: a druid that is no tank and on no side duty casts it on the healer with the least mana
  under 60%, itself included, in range and sight, leaving a non-caster form first.
- **Heal spread** (`bql.healskip`, `icc bql heal spread`): a bot healer on no side duty, not mind
  controlled, and no shaman owing Tremor Totem, whose shared heal pick (`party member to heal`) another
  player is casting a heal on, heals someone else unless that pick is a tank, holds a `bql.tank` role
  or is under 25% health: the member under 65% within heal reach and sight with the least health plus
  1% per 10 yd, skipping members under another's heal by the same test. It casts the first that
  succeeds of Circle of Healing, Wild Growth, Holy Shock, Riptide, Penance, Prayer of Mending, Chain
  Heal, Holy Light, Nourish, Greater Heal, Flash Heal, Healing Wave, Lesser Healing Wave, Flash of
  Light, Regrowth, Healing Touch: the node outranks a holy priest's and a druid's group heals in their
  health bands, so those lead. Ranked over the class single-target heals but under the group heal
  settings; with no such member the class heal goes on as before.
- **Mirror healer** (`bql.mirrorhealer`, `icc bql mirror heal`): one bot healer, latched, the first
  of a holy paladin, holy priest, restoration shaman and restoration druid (lowest guid on a tie),
  never a discipline priest, heals the mirror while she is on the ground and it is under the almost
  full health setting (92% here), in heal reach and sight, with `CastRaidThroughputHeal`; not on side
  duty, mind controlled, under the low mana setting (15%) or a shaman owing Tremor Totem. Ranked over
  the class heals and under the walk to its stand, over that walk under the medium health setting
  (65%, `urgent`), stopping for a cast-time heal once no instant is ready. A paladin keeps its Beacon of
  Light on the main tank, recast under 5 s left in any phase, after an urgent heal.
- **Targets and brake** (`bql.target`, `bql.brake`): a player's skull on her or a mind-controlled
  vampire, then for a damage dealer no vampire a vampire marked for the kill, else her; nothing for a
  frenzied bot, nor for a braked one but a vampire. Non-holders other than healers and vampires are
  braked past 90% of her holder's threat until under 80%, the main tank's while she has none (her walk
  to the centre until she lands on her top threat); tanks but the main one, and a damage-dealer mirror,
  are braked until a vampire exists or 20 s in, the others until then also past 85% of the planned
  first vampire's threat (`bql.firstvampire`) until under 80%, but the Misdirecting hunter while its
  Misdirection is up (34477 or 35079), its threat landing on that player, instead while that player is
  past 90% of the holder's threat until under 80%, and from its 35079's end outright. A braked bot's
  attacks on her and its area damage within 17 yd of her are held. No bot casts Bladestorm or Killing
  Spree until a vampire exists, as no brake stops their hits under way (6 s and 2 s).
- **Redirects** (`icc bql redirect`): bot hunters and rogues cast Misdirection or Tricks of the Trade on
  the roster's main tank, human or bot, on cooldown all fight, a rogue only within 20 yd. The generic
  redirect nodes are blocked, and the brake never holds the cast. Until a vampire exists, one hunter
  bot knowing Misdirection, latched from the pull, the one whose Misdirection is back soonest after 8 s
  (lowest guid on a tie), casts nothing before 8 s, the ICC opener redirect blocked too, then its
  Misdirection on the planned first vampire. No 10-man design has a hunter.
- **First vampire** (`bql.firstvampire`): from 8 s until a vampire exists, at every size, the player
  with the most threat on her (lowest guid on a tie), latched while it fits, never the Misdirecting
  hunter, her victim, a tank, a `bql.tank` role, a healer, a vampire, a mind control or a shadows
  carrier. A bot so planned stands 7.5 yd from her latch toward the room centre (a hunter 17 yd, past
  its shots' 15 yd minimum), farther if needed to stay 12.5 yd off the tank spot, while that point
  passes the group spots' floor test, kept while she stands off her latch until she latches again or
  the plan changes, and holds Mirror Image, Army of the Dead, Feign Death, Fade,
  Invisibility, Vanish, Feint, Soulshatter and Cower.
- **Bites** (`bql.bite`): from 8 s before its Essence runs out each vampire is handed the damage dealer with
  the most damage done on her this pull (pets and charms counted, `IccBqlDamageScript`), nearest on a
  tie, then the nearest tank she isn't on or damage-dealer mirror, then the nearest healer, who gains
  nothing from it, never her victim or the main tank, nobody another biter holds, no vampire, mind
  control, shadows carrier or player immune to physical damage; anyone under 15k health (a bite hits up
  to 11.8k) after those, and last, nearest first in the same order, anyone it can't reach within 3 yd at
  run speed with 1.5 s of its Frenzy to spare. A held target it can no longer reach in the Frenzy left
  is handed again by that order. Two biters not yet frenzied trade targets not yet called whenever that
  shortens the two walks by 2 yd or more together: the same players get bitten. A bot cancels Ice Block,
  walks within 3 yd and bites by id, aiming 2 yd past a target within 5 yd of her victim, away from the
  victim: aimed at the mirror tank itself, a biter overran it, stood nearer the main tank and took Blood
  Mirror (icch16 on `eb505e4c1`).
- **Meeting the biter** (`bql.bitecall`, `icc bql bite meet`): a bot target is called once the biter's
  Frenzy is no further off than the target's run to 3 yd plus 1 s, fights on until then, and has a cast
  still running broken at the run plus 0.5 s if it can walk. It walks within 2.5 yd of the biter, by the
  same aim off her victim, and stays there attacking or healing until bitten; one already that near
  doesn't walk. Meanwhile the biter fights on, and walks too once frenzied. A human biter's target
  follows him the same way until he bites, whomever he picks. Not called, so walked to: a human, the
  mirror tank, and the target of a biter that carries shadows or holds its bite.
  - Target dead, a carrier, immune, a vampire or mind controlled: the biter is handed the next one, who
    is called at once.
  - Target feared: the pair holds; it walks on once free, the biter comes once frenzied.
  - Target in a Pact: it meets the Pact first, the biter coming once frenzied. Biter in one: the target
    walks to where the Pact meets, its place or the human member.
  - A shadow across every way: the target stops where it is and the biter comes.
- **Waiting for the biter** (`bql.bitewait`): a target handed to a frenzied biter that holds no bite
  (`bql.bitehold` `0`) and stands over 3 yd from it, called or not, pauses its stand walk, stopping one
  under way, until bitten or handed on; dodges, the Pact and its own trail still move it.
- **Bite timing** (`bql.bitehold`): in an air spread (her walk until the Whirl's air nodes let go: the
  Whirl's time left plus 3 s, before it 20 s from her walk) a biter carrying no shadows or Pact holds
  its bite (`1`), its target staying uncalled, keeping its stand, dodges and attacks, while its Frenzy
  outlasts the spread plus the walk to its target and 2.5 s.
- **Mind control** (`bql.cc`, `bql.kill`): each Uncontrollable Frenzy victim gets the nearest bot that
  can land a CC now (Polymorph, Cyclone, Hex, Repentance or Hammer of Justice, Blind, Death Coil, Scatter
  Shot: known, off cooldown, in its form, short of DR immunity, not immune, in range); it recasts
  whenever the victim isn't stunned, confused, feared or pacified, and hands it on once nothing it can
  land is left and its last CC has worn off. Area damage waits while a controlled vampire stands within
  15 yd of the bot or its target (`icc bql splash`). One left uncontrolled 2 s, by bots and players,
  with no bot able to land a CC is marked for the kill until it dies or the charm ends: damage dealers
  other than vampires, CC holders and the mirror take the nearest and drop their stands.
- **Pact**: one place per Pact, picked as it lands from where the members stand, held until it ends, or
  a shadow comes within 6 yd of it: the lattice point where the longest of their walks is shortest, a
  walk across a shadow counting 8 yd more. It must hit no more raid members than the fixed spot would
  (`PactHits`: the members' run from 0.4 s, those within 10 yd of each at 0.5 s and every second after,
  until all are within 5 yd), lie 13.5 yd or more off her, so off the melee spots, in her back half, and
  clear of shadows by 6 yd. Every member walks there (`bql.pact`) at forced priority, its cast broken
  every duty refresh, and stops within 1 yd. A human member still over 4 yd off it 3 s after the Pact
  landed is walked to instead (he holds no duty, and the Pact ends only on a meeting), the lowest guid
  of several, the bots stopping within 2 yd of him.
- **Pact cover** (`bql.pactcover`, `icc bql pact cover`): on the ground, at each Pact no Aura Mastery
  (31821) or Divine Guardian (70940) already runs on, one paladin bot on no side duty, not mind
  controlled, casts Aura Mastery (holding its own Shadow Resistance Aura), else Divine Sacrifice
  (talented into Divine Guardian, at 50% health or more), lowest guid, cutting a cast, Divine Sacrifice
  lifted once Divine Guardian is up. Divine Sacrifice only if spending it leaves as many Whirls before
  Berserk covered by it: each Divine Guardian paladin's cooldown matched against the Whirls ahead, 10 s
  after her predicted walk, then 103 s apart at 25 and 123 s at 10 (`KeepsWhirlCover`). The class Aura
  Mastery and Divine Sacrifice nodes are blocked all fight.
- **Nitro Boosts**, cast once the walk is issued: a Pact member's walk from over 10 yd off its meeting
  point, a frenzied bot's bite walk once its Frenzy would not outlast the run-speed walk by 2.5 s, the
  ward keeper's walk once the run to 28 yd plus 1 s would miss the fear, the mirror's walk back to its
  stand from over 15 yd off it and the main tank once Blood Mirror has first linked to it. Nowhere else.
- **Detours** (`bql.detour`): a bite, meet, Pact or stand walk whose straight line crosses a shadow's
  4.5 yd, or the ring round her victim (a player; not for the mirror), goes through the nearest point
  within 16 yd clear of shadows by 5.75 yd and of the ring whose two legs miss them, at most 8 yd longer
  (about the second a crossing costs in shadow ticks), kept while its legs stay clear and the walk goes
  on. A shadow the bot or its goal stands within doesn't count. Blood Mirror takes the player nearest
  her victim, so the ring is the mirror tank's distance from her victim plus 1 yd, at least 3 yd, kept
  0.5 yd inside the walk's nearer end, none with that end within 3.5 yd: a melee's stand walk across the
  main tank took the link off the mirror 2.6 s (icch6 on `72e8bfe59`), and at a landing a caster's node
  walk passing 3.3 yd from the main tank, with the returning mirror 7-19 yd off, took it twice, one
  death (iccn19 on `490b0daf0`). With no such point a bite or Pact walk goes straight, and so does a
  meet or stand walk the ring alone blocks; any other meet walk, and any other stand walk but a tank's,
  stops where it is. Walking on, it stepped into the trail, the dodge stepped it out, and the two took
  turns until the node changed or the trail ended: in 51 of 60 pulls on `490b0daf0`, a mean 74
  bot-seconds a 25N pull and 50 a 25H, 81% of them with the walk blocked (`--loops`), each turn cutting
  a cast. A walk to a player re-aims once the player moves 1.5 yd, a stand walk once its stand moves 3
  yd, lowering its own booking past the movement gate: on `2ecfc013c` the mirror walked on 2 s to the
  main tank's old spot and lost Blood Mirror to a melee.
- **Swarming Shadows** (`bql.curve`): the carrier weighs every lane point clear of shadows by 5.5 yd,
  each direction, as an entry: the walk to it, 6 yd more on the inner lane, 40 yd more if the part of
  that walk under its trail (past the warning's time left at its run speed) passes within 8 yd of her,
  and twice the clear run it lacks against the trail it will lay there (the trail's time left, 6 s while
  only warned, at its run speed, less the walk past the warning). Its cast is broken every duty refresh
  from the warning on (`BreakCarrierCasts`). It takes the lowest, walks it point to point at forced
  priority, cutting a cast since a shadow drops at its feet every 0.5 s, and re-plans at a lane end or a
  foreign shadow ahead (its own newest lie a step behind it, close enough to read the next point as
  fouled). Its trail over or its Frenzy on, the lane walk's forced booking is cleared: on `f6aff54e5`
  the movement gate refused an equal-priority dodge until a walk's time ran out (only a lower one since
  `9f98a5838`), and ended carriers walked on into old shadows 1.2-4.5 s. Everyone else within 4.5 yd of
  a shadow steps 5.75 yd clear, cutting a cast (`bql.dodge`); on the ground the mirror keeps within 5 yd
  of the main tank and other melee their target within 3 yd of its edge. In the air a melee keep drew
  the mirror toward her above the centre, late back on the main tank (`98994c87b`).
- **Precedence**: the bite, then a shadows trail, then the Pact, then a shaman's Tremor Totem, then
  meeting its biter, when they stack on one bot: an Uncontrollable Frenzy waits behind a missed bite,
  and a trail dropped on the way to the Pact spot would land there.
- **Spread** (`bql.slot`, `bql.airslot`, `bql.group`): healers keep a ground node in 36 yd (held to
  38) of the main tank's held stand (else the main tank) and her; ranged one in 35.5 yd of her
  (hunters 40, held to 37.5 and 42), a 30 yd spell reaching 38.7 yd (hunters 43.7) past her 7.2
  combat reach. While she walks or flies held nodes stay put. A node whose straight walk crosses no
  shadow's 4.5 yd goes before a nearer one (air nodes after the Tremor reach), and a held node whose
  walk a shadow cuts is traded for a clear one nobody holds, if any, while she walks or flies too. From
  her walk to the centre until 3 s after the Whirl ends, when its last bolts have landed, every bot but
  the main tank without a ground node takes the nearest free node: let go at the channel's end
  (`0f8518b8e`), melee walking in took nine in ten of each Whirl's splashes; Tremor Totem bends these
  picks (below). Melee and spares split into up to five balanced groups by guid. Nodes and spots
  within 5.75 yd of a shadow are given up.
- **Defensives**: raid cover and personal buttons over the Whirl (a third of a bolt per tick left at
  its base, each landing 850 ms after its tick, plus Shroud's ticks times her damage done, Presence and
  Berserk; shadow and arcane, so no Aura Mastery is dealt; a bot due to bite skips it), class cover
  nodes held while a Whirl before Berserk is ahead. Where the shared pick presses
  nothing (only for a bot the hit leaves under 25%), every bot that is no tank by role or `bql.tank`,
  mind controlled or channelling presses its own from 1 s before the first bolt lands: a paladin no
  vampire Divine Shield, else the weakest class row that outlasts the Whirl (`NextMagicDefensive`). Such
  a paladin holds Avenging Wrath, which locks Divine Shield and Divine Protection for 30 s, while the
  next Whirl before Berserk is under 30 s off and one of them would be ready by it. Its
  Barkskin, Anti-Magic Shell, Icebound Fortitude, Cloak of Shadows and Divine Protection class nodes
  are held at 25% health or more while a Whirl before Berserk is ahead and the button would not be back
  10 s after her next walk starts (at once from the Whirl cast). These two holds count a frenzied bot
  too: a 25H druid spent Barkskin 0.1 s into its Frenzy on `f6aff54e5`. A dealt cover not back by the
  next Whirl before Berserk waits for it (`bql.coversave`), unless a channel, or another bot's of
  its kind is ready (once the Whirl is seen, back by the next one). Any tank or damage-dealer mirror
  under 40%, and her holder and the mirror in the last minute before Berserk, spend
  `NextTankDefensive` (a damage dealer `NextPhysicalDefensive`, `bql.defensive`), tank class buttons
  held to 25% until that minute: no hit of hers is predictable, and Wowhead saves them for the end. A
  human tank is called for both (`bql.humancall`).
- **Fear**: priests run `RaidAntiFear` from 8 s before her predicted walk (124/127 s in, then 120/100 s
  after she reaches the centre, taken as 3 s after the walk starts until a bot sees her arrive) until
  takeoff: Fear Ward on each priest knowing Mass Dispel, else the shared main tank or healer. With two
  or more priest bots one keeper, a non-healer first, then lowest guid (`bql.wardkeeper`), keeps its
  ward until, at any fear, it wards the nearest other Swarming Shadows carrier with no guard up or ready
  of its own whose trail outlasts the fear by 0.5 s (her walk's time left, or the predicted walk plus
  2.7 s), walking within 28 yd and sight first at forced priority (`icc bql keeper ward`). A carrier
  whose trail outlasts her walk (her spline's time left) casts the first ready of Berserker Rage,
  Anti-Magic Shell, Lichborne, Cloak of Shadows, Fear Ward and Divine Shield on the way
  (`icc bql carrier fear guard`).
  Under Incite Terror each unfeared priest on no side duty takes, in 30 yd and sight, fear outlasting
  the 1.5 s cast, nobody within 15 yd of another free priest's pick: a feared carrier, else the feared
  player with the most feared within 15 yd (at most 10, at least 3) (`bql.massdispel`), and casts Mass
  Dispel there, stopping a walk first.
- **Tremor Totem** (`bql.tremor`, `bql.tremorparty`): from 8 s before her walk until the Whirl's air
  nodes let go, each shaman bot not on side duty holds a node for its party, tanks and members on side
  duty left out: the one nearest it with every member's stand within 22.5 yd, else the one whose
  farthest member is nearest, its own ground node allowed, other bots' and shamans' nodes not (ground
  node picks skip shamans' nodes too). It walks there and drops Tremor Totem once her walk has 2.5 s
  left, cutting a cast: the first pulse, 3 s after the drop, lands about 0.5 s after Incite Terror.
  Its spell casts wait from her walk until the drop, its earth totems until 4.5 s after she arrives;
  then Strength of Earth goes back. Over the air spread a member takes an air node within 21 yd of
  the shaman's node first and keeps one within 22.5 yd; one whose ground node lies farther takes such
  a node, else keeps its ground node.
- **Hooks** (`HookRows()`): burst `IccBloodQueenBurstWindow` (lust at the vampire peak, 8 vampires, 16
  on 25-man, once no Whirl before Berserk is ahead, else 280 s in), opener `GetBqlOpenerBosses` (her),
  resist `IccBloodQueenResistSchools` (shadow all fight). Bloodlust and Heroism are blocked outside
  that window too (`icc bql lust hold`): the shared burst multiplier passes a bot out of combat, as a
  shaman is after Reincarnation (a 25H Heroism at 2:32 on `f6aff54e5`).

Rules: targeting owned for the whole fight; a braked bot's pickers held; a frenzied bot not holding its
bite moves and attacks only for it, a shadows carrier only on its lane; a called target keeps attacks
and moves only to its biter, a Pact, off shadows or to ward a carrier; Pact members and stand holders
keep attacks and resurrect reach only, stand holders the keeper's walk too (every healer node covers the
tank spot and her), the main tank and mirror on their stands, any role, attacks only; held at the
opening, attacks and shadow dodges only, Charge and Blink blocked; Charge while she is off the ground (a
bite target's Feral Charge took it up to her, out of its biter's reach), Force of Nature while she or
the bot's target stands over 32 yd from the room centre (`icc bql treant hold`: the core puts each
treant within 5 yd of the target, and the floor ends 37-39 yd out but at the south end; on `490b0daf0`
one fell to the council room and pulled its trash, her 38 yd out), spell movers, avoid aoe (it flees a
shadow 5 yd), generic taunts (a mirror tank's would move Blood Mirror), generic redirects, Death Grip
(it shares her taunt DR and drags her off the tank spot), tank caster form, the class Innervates (self
or any healer), the mirror healer's class Beacon of Light, the class Fear Ward on the main tank and its
Divine Shield (on the ground and once her Whirl starts) blocked.

## Decisions

- The mirror, a damage dealer too, stays off her until the first vampire and is bitten after the other
  damage dealers: her bite takes the linked player, not only DPS, and a frenzied mirror walks off the
  main tank.
- With one tank player the mirror goes to the most health, plate first (they carry a class taunt too):
  it takes the main tank's hits again plus Delirious Slash, and with nobody posted Blood Mirror lands on
  whoever stands nearest. No damage-dealer mirror beside a second tank player, human included: two
  racing for nearest move the link. A melee mirror in front loses only its own parried swings.
- Bites reach tanks and healers after the damage dealers: Warcraft Tavern's 10-man count of eight
  vampires by 3:30 needs them, and an Uncontrollable Frenzy costs more. Never the main tank: a vampire
  makes no threat.
- Among damage dealers the bite goes to the most damage done on her that the biter reaches in its
  Frenzy, nearest on a tie, at every difficulty (the ICC answers): Essence doubles a vampire's damage,
  so the top damage dealer gains most. Nearest first handed a damage dealer ranked by damage a median
  9-10 of 14-15 at 25N, 7-9 of 11-14 at 25H (`b377e9b0b`).
- Bot healers heal past a member another player's cast-time heal is already on, at her fight only, the
  shared heal pick unchanged (the ICC answers): on `b377e9b0b` 24-31% of 25H direct heals started on
  such a member, overhealing 38-58% against 29-44% for the rest, while Shroud runs healers dry. A tank,
  a roster role or anyone under 25% keeps a second heal: Blood Mirror lands the main tank's hits twice.
- One direct healer heals the mirror first, at every difficulty (the ICC answers): on `6e62e1cd2` the
  25H mirror died first in 25 of 30 pulls, healers spending 11-13% of their casts in its last 10 s on
  it. No discipline priest: absorbs miss the mirrored share. Ranked as at Saurfang's marks. A paladin
  beacons the main tank, so each heal on the mirror lands there too: the class beacon goes to the lower
  tank and sat on the mirror 82-96% of the time (25H medians, A and B), where the paladin's own heals on
  it are not copied. Under 65% it stops its walk to heal: two 25H B mirrors died at 0:07 there, one
  mirrored hit taking 40% of a bear's health, with no heal landing on them while the healers walked to
  their nodes from the link at 2.5 s. Healer nodes measure from the main tank's held stand: measured
  from the main tank, healers took nodes west of the centre as she paused there 4 s in and kept them
  through the drag, the mirror healer 43-60 yd off the mirror for a median 2.9-4.3 s of the opening in
  all 60 pulls on `eb505e4c1`, and a 25N mirror died at 0:11.
- Misdirection and Tricks of the Trade go on the main tank on cooldown, at every difficulty, as at
  Festergut (the ICC answers): the generic Tricks went to a melee 7-11 times per 25H pull on
  `b377e9b0b`, lifting a damage dealer toward the brake (non-hunter ranged spent 42-85 s braked
  together per 25H pull after 0:20). One hunter's first Misdirection instead makes a top damage
  dealer her first vampire (the ICC answers), as Essence doubles most what it deals: on `f1cd37a61`
  every Misdirection went on the main tank at 0:00, and she bit the #1-#8 by damage done at 15 s, mostly
  #2-#3. It waits for 8 s, when the damage dealers have begun to rank, and its 4 s redirect still ends
  before the bite. It goes on the most threat, as her bite does (plan decision 155): planned on damage
  done, which counts pets and an opener redirect's stretch, she bit a melee with more threat in 13 of
  111 pulls on `f6aff54e5`, `2ecfc013c` and `f12edcb70`, and 5 of 60 on `5d8570dba`, all design A.
  Planned on threat, she still bit another player in 3 of 60 on `852104884`, all A: twice the
  Misdirecting hunter itself, never planned, once a melee overtaking; so the others are braked at 95%
  of its threat until the bite (plan decision 155), at 85% since a shot in flight passed that (plan
  decision 224, Known gaps). Braked, she still bit another in 3 of 60 on
  `347e9b710`: a planned mage's Mirror Image (aura 103, -90M threat) and a planned death knight's
  Army of the Dead channel let a braked hunter's running damage pass, hence the planned player's held
  threat drops. Braked on its own threat against the planned player's, the Misdirecting hunter spent
  its redirect only after the bite (iccn22 on `eb505e4c1`, a healer bitten), and a redirect running
  onto a planned player already near the holder's threat lifted it past the main tank
  (`ab30657c7`); hence its brake on the planned player's share while the Misdirection is up. Then free
  at 95% from its transfer's end, about 2 s before the bite, it outran the planned player in 3 of 20 A
  pulls on `72e8bfe59` (29k in one 0.4 s burst), hence its hold from then. A planned arms warrior's
  Bladestorm at 10.4 s, with that transfer landing on it, took her off the main tank at 14.2 s; it
  died to her melee, the melee linked to it to Blood Mirror (icch11 on `72e8bfe59`). A combat rogue's
  Killing Spree from 12.6 s ran past its brake to 14.6 s, 59k to 166k dealt, and she bit it (icch14
  on `490b0daf0`). The ICC
  opener redirect waits too: on `f094c7a60` it spent that Misdirection on the main tank at 0:00.2 in
  all 60 pulls. The hunter is picked by its cooldown: on `f6aff54e5` the lowest-guid one's
  Misdirection, cast before the pull, cooled until 0:24, so none landed before the bite.
- The planned first vampire stands behind her toward the centre, planned at 10-man too (plan decision
  189): her bite's charge takes her to it, out of the main tank's reach, and she walks back onto the
  ramp spot, where the group spots fit. Bitten elsewhere, she stays on a dais side, where groups fail
  her height or the room and share spots: before her first walk a melee bolt splashed 0.81 others
  with her on the ramp spot (7 pulls, 73 bolts), 1.70 on a side (53 pulls, 650 bolts, 65 hitting 4
  or more; `347e9b710`). Bitten 5.7-6.2 yd behind her, she never moved. On `ab30657c7` she stopped
  on the ramp spot in 58 of 60 pulls (bites 4.0-8.7 yd behind her, a hunter's at 17), the melee
  splash before her first walk 0.92 (25N) and 1.07 (25H). The spot runs toward the centre, not off
  her victim: latched 3 yd east of the tank spot, that line left the room and the plan fell to a
  group spot beside her. 12.5 yd off the tank spot keeps her usual latches' spot at 7.5 yd and puts
  the east one's past the ramp spot: on `eb505e4c1` she stopped on it in 57 of 60 pulls, both east
  latches included. The spot outlives her steps off the latch: dropped, a planned hunter walked back
  toward its node 1.3 s as she stepped 4.8 yd west (iccn22 on `eb505e4c1`).
- The mind-controlled vampire is controlled while any bot can, so area damage near it is held; a
  player's skull on it still wins. Warlocks use Death Coil: the vampire is immune to fear. One nobody
  can control is killed, after Wowhead, by the damage dealers that are no vampire: its health makes the
  kill dear (+900% on 25-man), and a vampire's doubled damage is worth more on her.
- Priests ward themselves rather than the main tank, after Warcraft Tavern and Wowhead: she is passive
  through the fear, so a feared tank costs nothing, and a warded priest can Mass Dispel the rest. The
  class node warding the main tank would spend that ward first: it took the keeper's in 56 of 60 pulls
  on `98994c87b`.
- No Divine Shield on the main tank on the ground or once her Whirl starts: the core skips an immune
  victim on her threat list, so she turns on the next player on it, a damage dealer, for up to 12 s,
  Blood Mirror following her victim (on `b377e9b0b` 30 25H deaths to her melee and the link that way,
  in 9 of 30 pulls). Lay on Hands and Divine Protection keep her. Earlier in the air phase it may
  bubble: she is passive and lands 11.8 s after the Whirl cast, the bubble about over.
- One priest keeps its ward for the first shadows carrier a fear catches mid-trail, at any fear (the
  ICC answers): at 25-man the second fear's (the first lands after the trail), at 10-man, walking 3 s
  sooner on the same shadows timer, the first's. Fear Ward's 3 min cooldown leaves the other priests
  none at the second fear, and most carrier classes have no guard of their own. The 0.5 s margin, about
  one pool: on `6e1e78f04` the 25-man first fear caught 2 of 60 carriers with under 0.11 s of trail
  left, and a walk took up to 1 s longer than the 2.7 s guess, either one spending the ward the second
  fear's carrier needs. Not a lone priest: the first fear would get no Mass Dispel.
- Five melee groups, behind her and 60 and 120 degrees either side, at every difficulty (the ICC
  answers): with three, a regular Twilight Bloodbolt on a melee splashed 2.1-2.2 others while she
  stood still, and melee took 31 of the 38 25H splash deaths outside the Whirls (`6e1e78f04`). Ground
  nodes give way, as fixed spots with 30 for at most 14 casters and healers at 25.
- Each shaman's Tremor Totem covers its party but the tanks (the ICC answers): its pulse frees only
  the shaman's party within 30 yd, a feared tank costs nothing, and the tanks hold their posts for her
  landing. The drop waits for her walk because a pulse before the fear is lost and the next comes 3 s
  later.
- A shadows carrier spends its fear guard, Divine Shield included: feared mid-trail, it lays its pools
  wherever the fear walks it, among a feared raid.
- Three dais-edge nodes for the 25-man shortage rather than overflow onto the air nodes by the fixed
  Pact spot, in the middle of the room.
- No opening positions: her aggro radius is 23 yd.
- Innervate only on healers (the ICC answers): Shroud outlasts their mana, and the class nodes spend it
  on the druid itself at medium mana, damage dealers included.
- Raid cooldowns go to the Whirls first (Warcraft Tavern): the class nodes spent them on any group
  damage, two Divine Hymns at the pull. At 25 the Whirls come 103 s apart, under the 2 min cooldown of
  Divine Sacrifice and Anti-Magic Zone, so a lone holder keeps it for the second, the worst on heroic
  (Wowhead; on `71b843665` 25H lost 4.5 players per pull there, 0.7 at the first). Channels go at the
  first: the deal hands out one of each kind per Whirl, so a second priest's Hymn waits anyway. At 10
  (123 s) each 2 min cover reaches both.
- Aura Mastery on every Pact it is ready for, never a Whirl (plan decision 261): the Whirl's bolts are
  shadow and arcane, so there it trims only Shroud's ticks, which it trims at a Pact too, with the
  Pact's own. Divine Sacrifice on each Pact the Whirls spare it for (video guide): Pacts come every 30 s
  against its 2 min cooldown, so at 25 that is the second Pact (a second Divine Sacrifice takes the
  first Whirl) and one after the last Whirl. On `f1cd37a61` 0-2 of 10 Pacts per pull got either, the
  class nodes' after the last Whirl.
- No dispel takes Frenzy's pacify (plan decision 265): a freed vampire casts little but its bite, and
  on `50b75b0cb` 808 of 1314 dispels went on a frenzied player, about 13 casts a pull.
- Nitro Boosts on walks that decide a death (the ICC answers) and on Pact walks, since a fast stack ends
  the Pact's damage (the user's call), from 10 yd since the place is picked per Pact: from 20 yd they
  ran on 801 of 1680 walks on `9aed8c1b4`, and the walks are shorter now. At 25H a vampire chased a
  walking target 10 s into a mind control, keepers stood 30-47 yd off 1.7-2.6 s before the fear in 6 of
  the 8 unwarded second-fear carriers, and mirrors 33-42 yd off at a landing handed Blood Mirror on,
  once with a death. None for a mirror at the main tank's side: on the opening walk to the tank spot
  boots would run it ahead, and Blood Mirror goes to whoever is nearest him.
- Bites wait out an air spread (video guide): on `6e62e1cd2` the second-wave pairs frenzied at
  2:15-2:22, inside the first spread, and walked across it to bite. No hold on the ground for the
  pair's next Frenzy, at every difficulty (plan decision 160): the guide's ground hold bit the 1:15
  pair 6.3-9.2 s after its Frenzy and every later wave about 10 s late, 25N Essence by 5:00 falling
  from 1463 to about 1305 player-seconds (`041dcf02a`), about 2% of her health, while every 25N wipe
  on `5d8570dba` missed by 2.1-3.3%. With the air hold it had cut bite-pair splash hits at the first
  Whirl from 53 (25N) and 77 (25H) to 20 and 17 (`--whirl`). Dropped on `347e9b710`: her health at
  5:00 a median 11.1% (25N) and 19.8% (25H), from 13.7% and 21.6% on `852104884`; the 1:15 pair
  frenzied in the first spread with too little Frenzy to wait it out in 53 of 60 pulls, first-Whirl
  splash hits 98 and 103 (60 and 80).
- The bite's target walks, the biter fights on (plan decision 417, the user's call): on `9aed8c1b4` 945
  bot bites came 2.7 s (25N) and 3.1 s (25H) after the Frenzy (medians), the biter pacified and walking
  19-20 yd, the target 0.1-0.3. Called 1 s ahead, as the target's yards are cheaper than a vampire's
  (+100% damage) and a bite in reach still took 0.3 s. Handed 8 s ahead so the walk fits; the trades cut
  the pairs' mean distance from 20.7-22.0 yd to about 14 in a replay of 920 Frenzies.
- A Pact meets where its members' longest walk is shortest, hitting no more players than the fixed spot
  would (plan decision 417, the user's call): there the farthest member stood 28 yd off (median) and 560
  Pacts on `9aed8c1b4` lasted 3.3 s (mean), hitting others 19 times each; replayed on the lattice, the
  longest walk is 20 yd (mean), the Pact 2.25 s, the hits as many. A 3 yd lattice saves 0.06 s more, the
  stand nodes alone as places cost 0.1-0.2 s. A quarter of the ranged members started 1 s or later, held
  by a cast, so casts are broken.
- An uncalled bite target pauses its stand walk at every difficulty (plan decision 156): its stand moves
  on without it, and a biter a step behind never closes. On `f6aff54e5` a 25N biter chased 6.8 s, the
  Frenzy ending 3.7 yd short; on `5d8570dba` a 25H target given a new node walked 2.6 s ahead of its
  biter, 3-4 yd off, into a mind control.
- A shadows carrier's lane entry weighs every clear point and the trail it will lay, and pays for
  trailing past her: with only the nearest clear point per lane, a near arc fouled by older shadows
  (they live 80 s at 25) put carriers on a lane end with one 5 yd step of run, and the re-plan 2.5-3.5 s
  later walked 40-53 yd past her back with the trail on. On `5d8570dba` 30 lane walks of 20 yd or more
  trailed within 5 yd of her, in 24 of 60 pulls (`--shadows`), and melee pushed off their fouled group
  spots clumped: in icch22 all 8 on one spot at 1:32, one volley's splash hitting 19. Weighing every entry
  without the 40 yd made more such walks on that window's 810 lane plans replayed (79 within 8 yd of
  her, from 56); with it none, the median walk 24 yd (20). Barring those entries outright forced 58-67
  yd walks across the room's centre.
- A carrier's cast is broken at its warning: on `852104884` a cast in progress held 127 of 557
  carriers 0.5 s or more of their 2 s warning (97 a second or more), their trail starting on their
  stand; icch24's, casting Fireball, walked 48 yd at 2:03.3 with the trail on, 7.25 yd behind her,
  fouling her group spots until about 3:28.
- Every bot that is no tank presses a personal button at each Whirl and saves it for one, a paladin its
  Divine Shield (video guide): on `6e62e1cd2` 1-6 of 8-9 such 25-man bots had one up at the first
  Whirl, the rest only under the 25% floor, and druids spent Barkskin on cooldown, 5-8 casts a pull too
  close to a Whirl to be back. Forbearance (2 min) leaves a 25-man paladin Divine Shield or Divine
  Protection for one of the two Whirls 103 s apart. Avenging Wrath waits for that Whirl: on `f094c7a60`
  it comes back about 2:06, and 73 of 77 retribution paladins without a button at a Whirl had cast it
  in the 31 s before.
- Lust waits for the last Whirl before Berserk (the video's sheet, about 4:30): at 25 the peak came
  after it anyway (4:27-4:40 on `6e62e1cd2`), at 10 the peak of 8 can fall on the second Whirl.
- The sheet's spread rings, Pact marker 10 yd north of the centre, class bite order and clock-timed
  cover stagger stay out: the lattice holds the same spread, a picked place meets sooner, damage done
  ranks what the class list guesses, and here the first Whirl's bolts land from about 2:18, after the
  sheet's 2:10 Divine Sacrifice (6 s) would end, so covers go by the predicted hit.

## Cheats

None, and none before: `bql.swarmingshadows`, a tank stripping Swarming Shadows, was removed earlier (the
script never puts it on her victim or the off-tank). Own-aura cancels (Ice Block before a bite) are
not cheats.

## Known gaps

- A damage-dealer mirror carries the shared hits and Delirious Slash on DPS health: `--mirror` says how
  long each lasts.
- The Whirl's predicted hit lands each bolt 850 ms after its tick, not 1.3 s or more, ends with the
  channel, before the last third lands, and resists Shroud's ticks as the bolts', on the lower arcane
  rate: a little high.
- Humans hold no duty; two human Pact members apart still keep the Pact up, the bots meeting one.
- A 25-man kill takes non-vampire damage off her for seconds: `--cc` kill marks against the victim's
  death time say how long.
- Mass Dispel needs a warded or unfeared priest within 30 yd of a cluster, and Fear Ward's 3 min cooldown
  (2 min glyphed) wards only the first Incite Terror: at the second, 120 s (25-man 100 s) later, only a
  glyphed 10-man priest is warded, the rest waiting for their Tremor Totem or the fear's end
  (`--fear` freed early).
- The keeper has the carrier's warning, 0.3-3.4 s before the fear (`0f8518b8e`), to reach and ward it:
  a fixed shadow priest stood within 30 yd at the warning in 43 of 58 second fears.
- A party member flees until the Tremor pulse, later than 0.5 s after a GCD or a slow AI tick: a
  22.5 yd stand plus the totem's 3 yd offset from the shaman leaves 4.5 yd of the 30 yd pulse.
- A shaman carrying Swarming Shadows over her walk drops nothing: the shadows hold lets only its walk
  run.
- Percent cuts (Shield Wall, Divine Protection, Icebound Fortitude) and absorbs miss the mirrored
  share, which only immunity and health count against (`Unit::DealDamage`): the mirror's buttons cut
  only Delirious Slash and direct hits, and `--defensives` against its deaths says whether to pick
  health buttons.
- Pact members walking in hurt bots within 10 yd of their path: a 7.5 yd spread has no 10 yd corridor,
  and the guides' walk to one fixed spot pays more.
- At 25N the fifth wave of Frenzies came at 5:20-5:22 on `9aed8c1b4` with 8-9 players left to bite for
  16 vampires; each earlier bite pulls it forward, about 5 s in all, and a vampire with no target is
  mind controlled 10 s later. The Essence gained should end the kill first (estimate).
- Three live trails can fill both lanes; the carrier then takes the best partial run (`--shadows`).
- With no clear point inside 16 yd and 8 yd extra (`bql.detour` `blocked`), a bite or Pact walk
  crosses straight, and a melee's or Tremor shaman's stand walk across a shadow waits where it stands
  until the trail ends: only nodes are re-dealt for a clear walk.
- A melee group spot only follows her once she has stood still 0.5 s; while she walks, generic reach
  follows her, so a bolt on a melee then splashes 4.4-5.5 others (`6e1e78f04`; `--splash` `moving`).
- On 25-man the ground nodes run short with more than 20 casters and healers; the rest hold no stand.
- A bite target still dodges, meets a Pact or walks its own trail while its biter chases it, and a
  held biter's target walks on until the hold lets go.
- A ranged bot dealt a dais-edge node at a landing can pass nearer the main tank than the mirror walking
  back: on `9aed8c1b4` a mage 11.7 yd off took Blood Mirror for 2.3 s with the mirror 16.5 yd off, and
  Delirious Slash killed it (1 of 122 landings).
- A carrier whose trail ends under the first Incite Terror (2:09) stands feared in it, dodging nothing
  (`bql.dodge` `blocked`): the 2:01 trail ends 0.1-1.9 s before the fear in nearly every 25-man pull,
  too late for the keeper's ward, and her fear runs a victim 28-43 yd off her a random 9-18 yd, often
  back over its trail (ticks under the fear in 24 of 60 pulls on `2ecfc013c` and `f12edcb70`). Boxed
  between an older trail and the wall, it has no exit that crosses no shadow, so its dodge walks
  through one into the fear (icch30 on `eb505e4c1`). Stopped in its own last shadow at the trail's
  end, it cannot step 4 yd clear before a tick lands in the 0.3 s to the fear (iccn29 on `72e8bfe59`).
- The mirror starts at the drop point, 55 yd from the tank spot, and released melee chasing her can
  pass it there (one 25N pull a build).
- The first-vampire brake starts with the plan at 8 s: a player already far past the planned one may
  still lead at her bite at 15 s.
- A human planned first vampire holds no stand.
- The brakes hold casts, not threat already under way: on `ab30657c7` a braked destruction
  warlock's DoTs carried it past the planned player, on `eb505e4c1` a death knight sharing the
  planned one's spot, on `72e8bfe59` a hunter braked 0.9 s before the bite with a shot in flight
  (icch9), then 5% under the planned player's threat, less than one shot or DoT tick.
- A carrier whose lane re-plans as she walks to the centre can turn back over its own fresh trail,
  and the fear then holds it there (one pull on `ab30657c7`).
- A plan hops when its player turns ineligible after the Misdirection landed: a 25H mirror dead at
  0:11 made the planned melee the damage-dealer mirror for 0.3 s (icch14 on `347e9b710`).
- A carrier still inside 8 yd of her once its trail lands pays the 40 yd on every entry, so nothing
  steers its trail off her melee then. Trails 8-13.25 yd from her (a group spot's 7.5 plus 5.75
  clear) cost nothing and still foul group spots: on `852104884` 85 lane walks of 20 yd or more
  trailed within 13.5 yd of her, 63 of them 8 yd or more off.
- r14: unused `bqlBotCurrentCurve`, `bqlAirSlotMemory`, `bqlBotSlotMemory` (`ICCScripts.h`, whose
  keys this stem reuses) and `NPC_SWARMING_SHADOWS`, `SPELL_PACT_OF_THE_DARKFALLEN`,
  `SPELL_BLOODBOLT_WHIRL` in `ICCData.h`; hoist one walk base.

## Test runs

Scenario `icc-blood-queen` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire and the
council set done, the princes and the intro NPC despawned (an evading prince would undo the council's
kill), the ICC zone buff off but at 25H, where from `72e8bfe59` every member and pet carries the 30%
buff (plan decision 205). The raid drops in her bowl at (4575, 2769, 400.14), DC engages her on the
main tank, and she respawns 20 s after a wipe. Two tanks and five healers at 25, two and two at 10; the
mirror is the DK (design A) or the bear druid (B, C). Parties fill five at a time in slot order
(tanks, healers, damage dealers): at 25 the resto shaman's holds both tanks and two healers, and the
enhancement and elemental shamans lead two more; the shadow priest is the ward keeper. On
`0f8518b8e` 263 of 1500 party members at a fear stood over 30 yd from their shaman. The video sheet's
jobs go by class: at 25 every design has each one (Divine Sacrifice only from a paladin talented into
Divine Guardian); at 10 (two tanks, the first two healers and six damage dealers) the only druid is
B's and C's bear tank, so Innervate and a non-tank's Barkskin go undone, C's only paladin is its
tank, so Aura Mastery and a non-tank's Divine Shield do too, and no design has a hunter, so the first
vampire gets no Misdirection.

**Done** by the rule: 8 of 10 clean per roster design at 25N, 8 kills of 10 per design at 25H (deaths
not counted, the ICC answers), then the 10N and 10H checks. Met at 25N on `72e8bfe59`, `50b75b0cb` and
`9aed8c1b4` (A 7 of 10 on `490b0daf0`), at 25H on those and `490b0daf0`, at 10N on
`42a171ef9`; 10H open; every `--guide` line passed every pull first on `50b75b0cb`. Polishing goes
on past the rule (plan decision 255). Baseline (`e01f91cf8`, 10 pulls
per design): 25N clean A 10, B 6, C 9 (B three wipes and a 24-death kill); 25H none clean, every pull
a wipe (30-33 deaths). Deaths at 25N: Shroud of Sorrow 84, Blood Mirror 47, Bloodbolt Splash 19, her melee 13, Twilight Bloodbolt 11; at 25H: Shroud 286, Blood
Mirror 235, Twilight Bloodbolt 125, her melee 80, Splash 70, Delirious Slash 59, Swarming Shadows 54.
On `fbd076c73`: 25N clean A 7, B 9, C 9 (four wipes at Berserk with her at 2.5-11%, one to Crimson
Hall trash); 25H 0 of 30. On `0f8518b8e`: 25N clean A 10, B 7, C 10 (B wipes: a healer dead on its own
trail at 1:16, a mirror dead at 4:50, Berserk at 3.8%); 25H A 1, B 0, C 0, the first 25H kill. On
`98994c87b`: 25N clean A 10, B 9, C 9, done (B: the mirror dead after the first landing, Berserk at
6.3%; C: Crimson Hall trash at 1:18); 25H 0 of 30. There the Whirl's air nodes held until its last bolt
(no splash or Whirl death after the release), and Tremor Totem pulsed just after the fear. On
`6e1e78f04`: 25N clean A 10, B 10, C 9 (C: two shadows deaths at 3:55, then Shroud, Berserk at 1.3%);
25H 0 of 30 (icch1 and icch22 wiped to Crimson Hall trash by 1:27). There the keeper warded no main
tank, and second-fear carriers dead within 12 s fell to 25N 1, 25H 3. On `71b843665`: 25N clean A 10,
B 9, C 9 (both wipes at Berserk, her at 1.9% and 10.4%), kills 5:04-5:25; 25H 0 kills of 30, wipes
4:36-5:53, the best two with 25 alive at 5:00 and her at 5-8% at Berserk; the 10-man jobs cut short by
a server crash. There five melee groups cut a still melee bolt's splash to 1.4-1.5 others (from
2.1-2.2), and raid cooldowns went at the pull or the first Whirl, none left for the second. On
`b377e9b0b`: 25N clean A 9, B 9, C 9 (an A kill with 23 deaths, a B and a C wipe); 25H 0 of 30, wipes
3:44-5:58, the best 3.8% short at Berserk; 10H 0 of 30, median wipe 3:58; the 10N check passed on
`42a171ef9`. There the Whirl covers cut 25H deaths within 12 s of the second Whirl to 1.6 per pull
(from 4.5), and more players lived at 4:30 in every design. On `6e62e1cd2`: 25N clean A 8, B 8, C 9;
25H 1 kill of 30 (A, after Berserk), wipes 2:40-5:58; 10H 0 of 30, median wipe 4:01. There no stretch
she struck the raid fell under the main tank's Divine Shield (22 in 9 25H pulls on `b377e9b0b`). On
`f1cd37a61`, five healers at 25: 25N clean A 8, B 10, C 10, done a sixth build; 25H 1 kill of 30 (A,
5:32, 21 deaths), every other pull but one (Crimson Hall trash at 0:53) a wipe at Berserk with 25 alive
at 5:00, her health then a median A 19.8%, B 22.5%, C 24.5% (21-23% before), at Berserk 5.5%, 8.2%,
9.6%; no 10-man jobs. There the 25H mirror lived to Berserk (median deaths 5:30-5:34, from 3:27-5:25),
bites went to a median #2 by damage done, and every redirect went on the main tank near the 30 s cap.
On `f094c7a60`, which took an upstream merge: 25N clean A 8, B 6, C 7, every miss at Berserk (wipes
at 5:57-5:58 with her at 0.6-5.2%, kills past 5:30 with 2-27 deaths), median pull 5:30 (5:24 before);
25H 1 kill of 30 (A, 5:30, clean), the rest wipes at Berserk, her health at 5:00 a median A 25.3%, B
23.2%, C 24.7%, at Berserk 11.1%, 9.4%, 11.2%. There Pact cover covered 2-4 of 10 Pacts with the last
Whirl's covers kept, Nitro Boosts went only on their walks, and the ICC opener redirect still spent the
first-vampire Misdirection at 0:00.2. On `f6aff54e5`, before the enchant fix (`421df6d8c`: melee wore
Giant Slayer, idle in ICC, 2-6% short on damage), 9 25N pulls the instance reset cut left out: 25N
clean A 3 of 7, B 8 of 9, C 2 of 5, 17 kills of 21 (5:23-5:42), the 4 wipes at Berserk with her at
0.2-16%; 25H 0 kills of 30, her health at Berserk best A 3.4%, B 5.7%, C 3.7%, medians 6.8%, 7.1%,
9.2%. There the first-vampire Misdirection was on the player she bit in 42 of 51 pulls (0 of 60
before), every first Whirl found 75% or more of the eligible bots with a personal button up (all in
36 of 51), and no Feral Charge went up to her aloft. On `2ecfc013c` (25N) and `f12edcb70` (25H), the
enchant fix in: 25N clean A 2, B 7, C 6, 19 kills of 30, every miss at Berserk with her at 0.1-9.5%
but one pull to Crimson Hall trash; 25H 0 kills of 30, her health at Berserk best A 2.4%, B 3.3%, C
1.7%, medians 8.0%, 8.8%, 7.1%. There every `--guide` line passed in every pull but `first vampire`
(55 of 60, each miss on threat), with no forced-priority refusal after a trail end. On `5d8570dba`:
25N clean A 5, B 8, C 8, 25 kills of 30, the 5 wipes at Berserk with 25 alive and her at 2.1-3.3%
(17-20% at 5:00), A's other misses kills with 17-26 deaths; 25H 1 kill of 30 (C, 5:32, 18 deaths),
her lowest best A 1.1%, B 0.2%, medians 9.4%, 6.9%. There every `--guide` line passed in every pull
but `first vampire` (55 of 60, the misses all design A, on threat) and `bite hold` (one 25H chase
into a mind control), the mirror kept its first link past 10 s in 58 of 60 pulls, its stand walk
re-aimed within 0.2 s of a refusal, and 30 lane walks in 24 pulls trailed within 5 yd of her. On
`852104884`: 25N clean A 8, B 10, C 9, 28 kills of 30, the 2 wipes (A) at Berserk with her at 0.4%
and 0.8%, C's miss a 5:35 kill with 12 deaths; 25H 1 kill of 30 (C, 5:37, 29 deaths), her lowest
best A 1.5%, B 1.6%, medians 5.1%, 5.5%. There every `--guide` line passed in every pull but
`first vampire` (57 of 60, all A), `walk back` (one stand walk through a dense field) and
`saved buttons` (one carrier's Cloak of Shadows 1 ms past the warning it wiped, a reader miss);
`bite hold` passed in all 60 with the target's pause, and lane walks trailing within 5 yd of her fell
to 2. On `347e9b710`, no ground bite hold: 25N clean A 8, B 8, C 10, 26 kills of 30, the 4 wipes at
Berserk with her at 0.8-2.7%; 25H 0 kills of 30, her lowest best A 1.3%, B 1.9%, C 1.5%, medians
8.9%, 7.1%, 4.5%. There every `--guide` line passed in every pull but `first vampire` (57 of 60),
carriers 0.5 s or more late fell to 47 of 551, 1 s or more to 9, 7 of them frenzied, biting first.
On `ab30657c7`, the first vampire planned behind her: 25N clean A 10, B 10, C 9, 29 kills of 30, the
wipe at Berserk with her at 0.2%; 25H 0 kills of 30, her lowest best A 0.7%, B 1.9%, C 0.9%, medians
7.8%, 6.2%, 5.5%, her health at 5:00 as before. There she stopped on the ramp spot in 58 of 60 pulls,
`shared` group spot bolts fell to 48 of 1668, 25H Bloodbolt Splash deaths to 17 in 10 pulls (21 in
12), carriers 0.5 s or more late to 35 of 542, and every `--guide` line passed in every pull but
`first vampire` (58 of 60) and `walk back` (59). On `eb505e4c1`, the vampire spot toward the centre
and the tank stand: 25N clean A 7, B 9, C 10, 27 kills of 30 (wipes at 0.2%, 0.4% and 1%, an A kill
with 19 deaths); 25H 2 kills of 30 (A and C, 28 deaths each), the closest B and C wipes 1.6% short;
her health at 5:00 as before. There she stopped on the ramp spot in 57 of 60 pulls, `bql.tankstand`
was never `fouled` and no main tank leapt at a landing, the mirror healer stood out of reach of the
mirror 2.9-4.3 s of the opening (medians) in every pull, carriers 0.5 s or more late were 49 of 551
(10 at 1 s or more, all warned at 3:19), and every `--guide` line passed in every pull but
`first vampire` (58 of 60), `walk back` (59), and `nitro` and `saved buttons` (59 each, reader misses
since fixed). On `72e8bfe59`, healer nodes off the main tank's stand, the vampire spot kept off her
latch, the Misdirecting hunter's brake on the planned player's share and the bite aim, 25H with the
zone buff: 25N clean A 8, B 10, C 10, 28 kills of 30 (A wipes at Berserk with her at 0.5% and 1.6%),
her health at 5:00 as before; 25H 30 clean kills of 30, 4:41-5:08. There the mirror healer stood in
reach of the mirror all its first 20 s in 45 of 60 pulls (the rest 0.6-3.4 s, stopped to heal it),
every planned player bitten stood on its spot, she stopped on the ramp spot in 55 of 60 (the misses
the 5 first-vampire ones), the first-vampire 35079 ran before the bite in all 60, and every
`--guide` line passed in every pull but `first vampire` (55 of 60) and `walk back` (59). On
`490b0daf0`, the Misdirecting hunter held from its transfer's end, Bladestorm held to the bite and
the 3 yd victim ring: 25N clean A 7, B 9, C 9, 26 kills of 30 (wipes at Berserk with her at
0.4-1.2%, B's at 11% after a splash and a shadows death; an A kill with 24 deaths), her health at
15 s, 60 s and 5:00 as before; 25H 29 kills of 30, all clean, the wipe a Force of Nature treant
summoned below the dais edge pulling Crimson Hall trash at 0:15 (icch14 B). There no Bladestorm
fell before the bite, the hunter was held from its transfer's end to the bite wherever the transfer
ended first, and every `--guide` line passed in every pull but `first vampire` (57 of 60: two
planned mages walking 40 yd from the drop to their spot, dealing nothing on the way, and the Killing
Spree). On `50b75b0cb`, stand walks a shadow blocks stopped, the first-vampire brake at 85%, Killing
Spree held to the bite and the victim ring scaled to the mirror: 25N clean A 9, B 10, C 10 (A's miss
a wipe at Berserk with her at 1.6%), her health at 5:00 a mean A 11.4%, B 11.5%, C 10.3% (14.0%,
12.6%, 11.5%), at 60 s as before; 25H 30 clean kills of 30. There no stand and dodge turns ran, she
bit the planned player in all 60 pulls with no burst before it, no landing moved Blood Mirror, every
`--guide` line passed in every pull, and 808 of 1314 friendly dispels went on a frenzied player. On
`9aed8c1b4`, the Frenzy off the dispel list, Aura Mastery off the Whirl and the treant hold: 30 clean
kills of 30 at 25N, median 5:20, one death in all (the landing link, Known gaps), her health at 5:00 a
mean A 11.8%, B 11.6%, C 10.8%; 30 of 30 at 25H, no death, median 4:49. There none of 515 friendly
dispels went on a frenzied player, no Aura Mastery at a Whirl, and no treant fell in 82 casts (the hold
vetoed 8, one each in 8 pulls); every `--guide` line passed but `first vampire` (60 of 61: the Misdirection
on another player than planned), `walk back` (60) and `pact cover` (57: no Divine Sacrifice at the last
Whirl, a second holder keeping it to the next Pact).

The 25N kill crept onto Berserk: median 5:17 on `041dcf02a`, 5:24 on `f1cd37a61`, 5:30 on
`f094c7a60`, 5:32 on `2ecfc013c`, her health at 5:00 9.9% to 16.6% (17-20% in the 25N wipes on
`5d8570dba`). Five healers for four (`f1cd37a61`) cost about 5% of the damage, the ground bite hold
(`98d455c39`) about 2% (Decisions), the upstream core fixes (`f094c7a60`) 1-2%; the enchant fix gave
B and C about 1% back, none to A.

**Open**, ranked (deaths on `50b75b0cb` and `9aed8c1b4`, 25N / 25H; 10H on `6e62e1cd2`):

1. Damage: one 25N wipe at Berserk 1.6% short (iccn4 A on `50b75b0cb`), so Shroud of Sorrow (21 / 2,
   10H 130) kills only after it; 25H kills since the zone buff. `--pace` and `--vampires` judge it.
2. Swarming Shadows at the second fear (1 / 1, and 25H's two Shroud deaths at 3:56-3:58 after it, none
   on `9aed8c1b4`; 10H 32): feared players fleeing from air nodes into the second-fear carrier's lane; at 10H the first
   fear catches a carrier with no guard, and the lone priest keeps no ward.
3. A pet pulling Crimson Hall trash (2 of 60 pulls on `fbd076c73`, 1 on `98994c87b`, 2 of 30 25H on
   `6e1e78f04`, 1 on `f1cd37a61`, 1 25N on `2ecfc013c`, the 25H wipe on `490b0daf0`, none on
   `50b75b0cb`): an enhancement shaman's Feral Spirit, a feared hunter pet off the bowl, pets pathing
   out of the bowl from 14 s; the Force of Nature treant held since (on `50b75b0cb` 78 casts with her
   23.9-30.9 yd from the centre, none fell).
4. Blood Mirror (1 / 0) and her melee (5 / 0), all in the Berserk wipe; Delirious Slash (1 / 0) after a
   landing link. 10H 57 and 41.
5. The first volley after a landing, 4.9-5.8 s on with her still on the ramp spot, splashes 3.0
   players against about 1.4 for another still volley (`50b75b0cb`): melee on their group spots or
   walking in. No death; holding melee off it would cost about 5 s of their damage a landing.

**Next pulls should show:** `--meets` beside its old figures: Frenzy to bite near 0.5 s (medians 2.7 s
at 25N, 3.1 at 25H), the biter walking under 5 yd (19-20), its target 1.5-2.5 s, most targets called;
Pacts about 2.3 s (3.3), their hits on others no more (19); `--bites` no mind control; `--vampires`
Essence seconds up at each minute, her 25N health at 5:00 lower; at 25N no wipe or mind control after
5:15; `--mirror` no link off the mirror from a meet walk; `--loops` no run. Still: `--dispels` no dispel
on a frenzied player; `--covers` no Aura Mastery at a Whirl; `--treants` no treant under z 395; `--guide`
`pact cover` PASS (57 of 61 on `9aed8c1b4`); `--loops` no run (51 of 60 pulls on `490b0daf0`, none on `50b75b0cb`);
`--firstbite` no Bladestorm or Killing Spree before the bite, the Misdirecting hunter braked from its
transfer's end to the bite; `--targets` `brake` on damage dealers from 8 s, her 25N health at 15 s and
60 s no higher; `--mirror` no link off the mirror tank while she holds the main tank; `--mirrorheal`
the `bql.mirrorhealer` holder in reach of the mirror all its first 20 s (45 of 60 on `72e8bfe59`);
`--splash` her stopping on the ramp spot in every pull (55 of 60), the melee splash before her first
walk near 1.0, few `shared` `bql.groupspot` bolts (48 of 1668 on `ab30657c7`); `--landings` no main
tank leap and no link off the mirror tank at a landing, `bql.tankstand` never `fouled`; `--guide` every
line PASS in every pull, at 10-man `first vampire` on the plan, the first-vampire Misdirection's 35079
before the bite, no Mirror Image or Army of the Dead from the planned player before the bite;
`--shadows` carriers late only while frenzied (49 of 551), no lane walk past her (3); `--mirror` the
mirror keeping the first link past 10 s; every paladin's Divine Shield up at the first Whirl (none in 5
of 51 pulls on `f6aff54e5`); `--pace` her health at Berserk lower, 25H kills; 25N 8 of 10 clean per
design; `--fear` fewer unwarded second-fear carriers (8 of 50 on `f1cd37a61`); `--mirror` no re-link at
a landing; `--mirrorheal` the `bql.mirrorhealer` healer's casts in the mirror's last 10 s mostly on it,
a paladin's beacon mostly on the main tank; `--collisions` fewer colliding heals (a 25H pull 26%, 87 of
337, with 135 `bql.healskip` handoffs); `--redirects` every cast on the main tank near the 30 s cap but
the first vampire's; `--covers` no raid cooldown outside a Whirl or Pact before the last Whirl, at 25
Divine Sacrifice at the second Whirl with `bql.coversave` at the first, at 10 the 2 min covers at both;
`--fear` the keeper's ward on the second fear's carrier at 25-man, the first's at 10-man, each Tremor
pulse at +0.2 to +1.0 s freeing most of its feared party; `--whirl` no splash or Whirl death after the
release, nobody hit twice; `--mirror` only the mirror carrying the link while it lives, no death in the
first 10 s; `--mana` Innervates only on healers; `--bites` every window `bit`; `--tanks` one main and
one mirror all fight (with one tank, a plate damage-dealer mirror); `--targets` `brake` on the mirror
until 15 s and rarely after; `--pact` every bot member on the same place, Pacts under 6 s; `--shadows` every
trail on a lane, no `--spread` node lost to a shadow; `--spread` every caster and healer on a ground
node; `--fear` freeing most of each Incite Terror early, a guarded carrier `not feared`; `--cc` a kill
only once CC runs out.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `bql.phase` | per bot | `ground`, `center`, `air` |
| `bql.target` | per bot | `boss`, `skull`, `brake`, `bite`, `kill` |
| `bql.brake` | per bot | `1` braked, `0` free |
| `bql.tank` | per tank, or a damage-dealer mirror | `1` main, `2` mirror, `3` spare, `0` off the roster |
| `bql.hold` | per bot | `1` held at the opening, `0` free |
| `bql.bite` | per biter | the player handed, from 8 s before its Frenzy, `0` once that ends |
| `bql.bitecall` | per bite target | `1` called to walk to its biter, `0` bitten or let go |
| `bql.bitehold` | per biter | `1` holds its bite over an air spread, `0` may bite; `2` in older traces, a ground hold for the pair's next Frenzy |
| `bql.bitewait` | per bot | `1` pauses its stand walk: called, or for a frenzied biter holding no bite, from over 3 yd off until bitten or handed on; `0` otherwise |
| `bql.cc` | per CC bot | the mind-controlled vampire, `0` released |
| `bql.kill` | per vampire | `1` marked for the kill, `0` dead or released |
| `bql.massdispel` | per priest | the feared player its Mass Dispel centres on, `0` none |
| `bql.wardkeeper` | per priest | `1` keeps its Fear Ward for a later carrier, `0` released |
| `bql.tremor` | per shaman | the node 1-45 it drops Tremor Totem on, `0` none |
| `bql.tremorparty` | per covered party member | the shaman whose totem covers it, `0` none |
| `bql.pact` | per bot | the meeting place's `x y` while in a Pact (`spot N` in older traces), `human` walking to a human member, `none` |
| `bql.curve` | per carrier | lane `1` outer rising, `2` outer falling, `3` inner rising, `4` inner falling, `0` trail over |
| `bql.slot`, `bql.airslot`, `bql.group` | per bot | ground node 1-30, node 1-45, melee group 1-5; `0` given up |
| `bql.groupspot` | per melee group bot | `own` its group's spot, `shared` the nearest group's, `none` off a group spot |
| `bql.dodge` | per bot | `melee`, `mirror`, `clear`, `blocked`, `none` |
| `bql.detour` | per bite, meet, Pact or stand walker | `via`, `blocked`, `none` |
| `bql.defensive`, `bql.humancall` | per tank or mirror | the button spent, `idle`; the call to a human tank |
| `bql.coversave` | per bot | `1` holds its dealt raid cooldown (`icc.cover`) for a later Whirl, `0` otherwise |
| `bql.pactcover` | per paladin bot | `1` Aura Mastery, `2` Divine Sacrifice to cast for the Pact (`RaidCover` order), `0` cast, a cover running or the Pact over |
| `bql.firstvampire` | per player | `1` the planned first vampire, the most threat on her, standing toward the centre from her, Misdirected onto, `0` once a vampire exists |
| `bql.tankstand` | per main tank bot | `spot` the tank spot, `shift` 2-6 yd along y off a shadow, `fouled` no clear spot, `none` fetching her or on side duty |
| `bql.healskip` | per bot healer | the member it heals instead of its shared pick under another's heal, `0` none |
| `bql.mirrorhealer` | per bot healer | `1` heals the mirror first, `0` released |

`tools/botobs/bosses/blood_queen_lana_thel.py`: `--phases`, `--pace` (her health and the players alive
each minute and at her Berserk cast), `--targets`, `--tanks`, `--mirror` (per Blood Mirror 70838
carrier: its `bql.tank` role, the mirrored 70821 damage, a death while linked; when the opening hold
let go), `--bites` (per Frenzied Bloodthirst: the players handed, a damage dealer's rank by damage done
among the damage dealers alive then, no vampire, the seconds they held `bql.bitewait`, `bit`, `frenzy`,
`died` or `open`), `--vampires` (vampires and the Essence and Frenzy seconds summed over the roster
each minute; per Frenzy wave the bite delays, those not biting and the `bql.bitehold` hold seconds by
kind), `--mana` (per healer: mana each minute, when it fell under 5%; every Innervate cast), `--heal`
(per 30 s: damage the players took against effective healing from healers and from everyone else,
absorbs, overhealing), `--collisions` (cast-time direct heals started on a player another healer's was
still on: their overhealing against the rest, targets by tank and health band, `bql.healskip`
handoffs), `--mirrorheal` (the roster's first mirror until it dies: per healer its effective healing on
it and that share of its own, casts on a player in the mirror's last 10 s and those on it,
`bql.mirrorhealer`; the time Beacon of Light sat on it and on the main tank; the time in its first 20 s
with no `bql.mirrorhealer` holder within 38.5 yd of it, and that holder's largest gap), `--redirects`
(each hunter's and rogue's Misdirection and Tricks against the 30 s cooldown: on the main tank, mirror,
another tank or someone else), `--firstbite` (each `bql.firstvampire` plan, the Misdirection on a
damage dealer before her first bite, its 35079 transfer and that hunter's `bql.brake` from its end to
the bite, Bladestorm and Killing Spree casts before it, the player she bit), `--cc` (with the kill
mark), `--fear` (per Incite Terror: feared, freed early, each priest's centres and casts; each shaman's
last Tremor drop, its first pulse at or after the fear, its `bql.tremorparty` members feared and freed
by that pulse; a shadows carrier mid-trail: feared or not, the fear guard it cast, a Fear Ward from
another player, a death within 12 s; the ward keeper and each Fear Ward it cast), `--pact`, `--meets`
(per bot bite: Frenzy to bite, the pair's distance at the Frenzy, the yards the biter walked, how long
before the Frenzy the target was called, its walk; per Pact: its length, its 71341 hits on others, the
longest walk, the place; medians and means beside those of 25N and 25H on `9aed8c1b4`), `--shadows`
(per carrier its lanes, its first lane walk's delay after the warning, late from 0.5 s, and each lane
walk of 20 yd or more whose stretch after its trail lands, at 7 yd/s, passes within 5 yd of her),
`--spread` (with detours), `--loops` (each run of a bot's stand and dodge walks taking turns, 5 turns
or more each within 0.7 s of the last, with its `bql.detour` value at the first; bot-seconds by value),
`--whirl` (per Bloodbolt Whirl: when the air nodes let go and the last bolt landed, splashes before and
after that, players hit twice, deaths to a bolt or splash), `--splash` (per regular Twilight Bloodbolt
volley: whether she moved over the second before, each bolt's target with its group and the players its
splash hit; the mean on melee, on melee by `bql.groupspot` `own` and `shared`, and on the rest, the
hits on the main tank or mirror, deaths to a bolt or splash outside the Whirls; her first bite: the
bitten player's distance and angle off her line to the room centre, her distance from the ramp spot
where she stops, the melee splash before her first walk), `--landings` (per landing: her and the main
tank's distance off the tank spot 6 s on, its `bql.tankstand` and leaps from 2 s before, Blood Mirror
links off the mirror tank within 15 s), `--defensives`, `--loose` (per stretch she struck a player who
is no tank: whom, her `bql.tank` main tank then, alive, dead or under Divine Shield, Hand of Protection
or Ice Block, deaths to her melee or Blood Mirror), `--covers` (per Bloodbolt Whirl: the raid cooldowns
cast and held for a later one; those cast outside a Whirl), `--dispels` (Dispel Magic, Cleanse and
Cleanse Spirit on a frenzied player, and whether its pacify came off within 1.5 s), `--treants` (per
Force of Nature: her distance from the room centre, each treant's at first sight and its height, `FELL`
under z 395; the reads `icc bql treant hold` vetoed), `--cheats`, `--guide` (per video guide tactic
`PASS`, `FAIL` or `n/a` against the threshold it prints: bot bites landing in an air spread with Frenzy
to wait it out (its end past the spread's by the run to the first pick at 7 yd/s and 2.5 s), the rest
apart, `bql.bitehold` holds and a mind control after one, picks on an immune player, the first lust
against each Whirl's let-go, the eligible bots with a personal button up at each Whirl, saved buttons
spent at 25% health or more (the lowest of the snapshots either side of the cast and the player's own
damage and heal rows in the 1 s up to it: the snapshots missed a 25H death knight's dip to 23% on
`f6aff54e5`) with a Whirl closer than their shortest cooldown (a player's own shorter cast gap counts:
a feral druid's 48 s Barkskin), none the player cast again at that Whirl (a cat druid's Barkskin 56.8 s
off one, back for it, on `eb505e4c1`), none by a carrier from 5 s before its Swarming Shadows to 250 ms
after (Cloak of Shadows wipes the warning), bite timing, lust and saved buttons over spreads and Whirls
before Berserk only; shadow ticks in the 10 s after a bot's own trail, those under her fear apart
unless the player took one in the 600 ms before it landed; Pacts with Aura Mastery or Divine Sacrifice
cast from 6 s before to their end, `bql.pactcover` deals, Divine Sacrifice at the last Whirl before
Berserk in a pull that casts any, and any Aura Mastery at a Whirl, which fails it; the last
Misdirection on a player who is no tank before her first bite, with no bot hunter the last
`bql.firstvampire`, against the player she bit and its damage rank; each Nitro Boosts 54861 by walk:
`bite`, `keeper` in the 8 s before an Incite Terror or the pull's end, `mirror` over 15 yd from the
main tank, `pact`, `other`).
`--summary` is `--pace`, `--mirror` and `--whirl`.