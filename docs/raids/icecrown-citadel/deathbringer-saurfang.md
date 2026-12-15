# Deathbringer Saurfang

Boss id 3, slug `deathbringer-saurfang`, prefix `dbs.`. Code: stem `Saurfang`
(`src/Ai/Raid/ICC/Saurfang/`); nodes `icc dbs` rune swap, rune yield, kite escape, beast taunt,
shadowfury, typhoon, tricks, beast control, mark heal, frost trap, protect, raid cover, righteous fury,
tank defensive, mark defensive, target, demonic circle, opening army, stand; the last three, the tick and
the slot, mover and Army holds also run between pulls in the room. Multipliers `icc dbs area damage`,
`icc dbs beacon duty`. Raid conventions: [README.md](README.md). Core:
`boss_deathbringer_saurfang.cpp`. Tactics follow the `video` guide and its sheet; the others fill its
gaps.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; the Spell constructor remaps a cast, so code matches the
base id through `GetSpellIdForDifficulty`. The leech, Boiling Blood, Blood Nova, the Mark splash and the
Mark's death heal have a row (none in the world DB); the Mark, the Rune and Frenzy auras do not. He and
his beasts carry the default 1.5 yd reach. Everything he does is physical (swings, the Rune leech, Boiling
Blood, Blood Nova, the Mark splash), so Anti-Magic Shell and Cloak of Shadows are worth nothing here. He
swings once a second, 1.3 a second in Frenzy.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Blood Power 72371, Blood Link 72178 | Energy 0-100, +1% of all his damage a point. Fed by his spell damage (+1 a hit, +2 per Blood Nova target), +3 per Blood Beast hit, every difficulty; his swings feed none. At 100: a Mark, energy to 0 | Mitigate his damage, defensives from 70, majors kept for Frenzy; in Frenzy over 50 a raid cooldown always running | `dbs.phase`; tank ladder, marked bots' buttons, raid cover rotation (`dbs.cover`) |
| Rune of Blood 72410 | On his victim from 20 s, then every 20-25 s, 20 s aura. Each swing on it leeches 5.1-6.9k (10) or 5.95-8.05k (25) (72409/72447/72448/72449) and heals him 10× that, 20× on heroic | The other tank taunts at once | A bot tank free of the rune swaps (`dbs.swap`), the rune tank stops hitting him (`dbs.yield`); a human partner is called |
| Boiling Blood 72385/72441/72442/72443 | From 15.5 s, every 15-20 s: 5k every 3 s for 15 s on 1 (10) or 3 (25) players, never his current victim, so the off-tank can carry it | Heal; Hand of Protection on cloth wearers at Blood Power 70+ or in Frenzy | Generic heals; Hand of Protection duty (`dbs.protect`) |
| Blood Nova 72378 (10), 73058 (25) | 1 s cast from 17 s, every 20-25 s. Victim drawn at random from players more than 12 yd off his edge (15 yd from his centre, 16.5 at full Blood Power), or the farthest 4 (10) / 10 (25) when fewer. 72380/72438/72439/72440: 7.6-8.4k (10) or 9.5-10.5k (25) to everyone within 12 yd of the victim, centre to centre | Ranged and healers 12 yd apart, part of the raid out of melee | 10 slots, 13.5 yd apart; overflow stacks with the melee; melee fill slots when too few are out |
| Mark of the Fallen Champion 72293 | At 100 Blood Power, 1.5 s cast, on a random player other than his victim or the marked, so the off-tank can carry it; permanent, through death. Each of his swings deals 72255/72444/72445/72446, 4.3-4.7k (10) or 6.2-6.8k (25), to every marked player, armor ignored. A marked death heals him 5% (72260/72278), 20% on heroic (72279/72280) | Mark 1 holy paladin 1 with Beacon, mark 2 holy paladin 2, mark 3 holy paladin 1; marks 4-5 Divine Intervention; marked players use their own buttons | Mark heal plan (`dbs.markheal`); marked bots' own buttons (`icc.personal`); Hand of Protection |
| Blood Beast 38508 | From 30 s, every 40 s: 2 (10) at his left and right, 5 (25) also back-left, back-right and front, 7 yd out. Rooted 1.5 s, opens on a random player but his victim, then threat; 8 yd/s; Resistant Skin 72723 -95% area damage; open to stun, root, snare, knockback (`creature_immunities` -205) | Shadowfury and Frost Trap on the spawn; melee take a back beast, ranged the rest, each the far side's; Chains of Ice, Typhoon, stuns; a loose one taunted back; its target kites it, with Blink and Demonic Circle; paladins with Righteous Fury at the back draw them; nobody gets hit; no area damage | Shadowfury duty (`dbs.shadowfury`), Frost Trap duty (`dbs.trap`), melee beast (`dbs.meleebeast`, `dbs.held`), kill split (`dbs.kill`), control duty (`dbs.cc`), rogue stun (`dbs.stun`) with Tricks of the Trade (`dbs.tricks`), kites (`dbs.kite`), Typhoon duty (`dbs.typhoon`), the free tank's taunts, healer paladin bait (`dbs.rf`) |
| Scent of Blood 72769 (heroic) | 10 s after each wave, on every live beast, older waves too: the raid slowed 80% for 10 s, the beasts +300% damage (72771) | Kill them inside 10 s | None of its own: the beast taunt keeps its swap reserve here too |
| Frenzy 72737 | Once, at 30%: +30% attack speed | Lust at 25-30% with the beasts dead; majors for it | Lust waits for it and no live beast; `dbs.phase` 2; the holder spends tank buttons throughout |
| Berserk | 8 min (6 min heroic) | | |

He never aggroes by sight (`REACT_DEFENSIVE`, empty `MoveInLineOfSight`), obeys taunt diminishing
returns (`flags_extra` 0x80000) and is immune to nearly all control and knockback
(`creature_immunities` -286). His boundary is x -565..-465, y 2160..2260. Beasts come 30 s after his
engage (`boss_deathbringer_saurfang.cpp:391`), then every 40 s (:524), later while he casts (:510).

**Intro.** Every pull starts from the event NPC's gossip (Muradin 37200, Horde: High Overlord Saurfang
37187; instance data 13): his `Reset` clears `_introDone` (:350). The gossip drops the NPC's gossip flag
(:1008, Horde :664) and starts fixed timers while he runs to his spot. At 24.5 s (:1014; Horde 21.4 s,
:668) the NPC walks 14.7 yd at 2.5 yd/s, about 5.9 s, from (-556.01, 2211.42) to its first step
(-541.32, 2211.37); 15.6 s after it arrives (:1094; Horde 66.2 s, :746) `EVENT_INTRO_FINISH` sends him
at the nearest player within 100 yd (:1160-1167; Horde :844-852). The pull lands about 46.0 s (Horde
93.5 s) after the gossip. Until then he is immune to all (:347), `CanAIAttack` is false (:414-417) and
an engage only stops combat (:368-372): no spot in the room pulls him early. His door east (201825 at
-469.62, 2211.30) shuts when he reaches his spot (:470-476) and opens at his kill.

## Duties

- **Tanks**: the main tank's stand is 2.1 yd east of his spot (-496.35, 2211.33), the next tank's 1.5
  yd north of it, a third's 1.5 yd south: all on the platform inside his melee reach, so he stays on
  his spot facing east. Generic taunts are blocked while he is live. When the rune lands on the
  holder or a non-tank holds him, the lowest-guid bot tank free of it, taunt ready in its form (bear,
  Defensive Stance) and within 30 yd, taunts him (a rune tank only for a non-tank holder); nobody does
  while a taunt aura is on him, since one just landed and his victim catches up next update. The rune
  tank not holding him drops its attack on him, its pickers blocked, and takes a beast on it or in
  reach; a druid stays in bear form, which its non-combat nodes would drop with no target. The tank not
  holding him taunts the loose beast nearest its victim, only while its own rune has the taunt cooldown
  plus 0.5 s left or another bot tank free of the rune has its taunt ready, so the next swap is covered,
  in Scent of Blood windows too. Otherwise its second taunt, on its own cooldown, takes that beast:
  Righteous Defense at the beast's victim (40 yd, never his victim), Death Grip (30 yd), Mocking Blow
  (melee reach only: the tank keeps its spot); a bear druid has none.
- **Tank defensives** (`dbs.defensive`, physical only): the holder, or a tank carrying a Mark, spends
  one button from Blood Power 70 (40 with a Mark, whose splash hits it every swing, held or not) once per
  cycle, a cycle ending at each Mark, and whatever is ready all through Frenzy; any tank under 40% spends
  one. Class nodes stay held until 25%. A human holder gets the same windows as calls
  (`dbs.humancall`): per cycle, at Frenzy, when low. A human partner is called to taunt when the rune
  sits on a bot holder and no bot tank is free. The rune is no window: the swap ends it in a swing or
  two.
- **Ranged and healers**: one latched slot each (`dbs.slot`). A healer paladin takes 7 or 6 first, the
  back of the room, other healers 1, 3, 2, 10; hunters 4 and 5, then ranged, hunters leading (one can't
  shoot from the stack, inside its minimum range), take 7, 6, 5, 4, 9, 8, 1, 3, 2, 10; spare healers the
  inner rest; the rest stack 3.5 yd behind him (12). Every slot sits within 31 yd of his spot, inside
  `reach spell`'s 32. Bots park within 0.75 yd, so neighbours stay 12 yd apart. Reach, heal reach and
  spell movers are held while a slot holds. While fewer bots than Blood Nova needs (4 on 10, 10 on 25)
  hold a slot, melee bots idle on the free inner ones, those already out first.
- **Opening** (`dbs.opening`): while the intro runs (the NPC without its gossip flag, at most 120 s)
  every bot takes its stand, melee damage dealers the stack until the pull frees them. A bot death
  knight, parked or standless, casts Army of the Dead 10 to 4.5 s before the pull, timed from the NPC
  reaching its first step (`dbs.army`); the channel calls a ghoul every 0.5 s for 4 s, each for 40 s,
  so the last expires 34 s (cast at 10 s) to 39.5 s (at 4.5 s) after the pull, 4-9.5 s into the
  first wave, whose beasts turn from their openers to the ghouls within 0.2 s. A bot warlock parked
  on its slot with no Demonic Circle within 3 yd summons one, then and whenever it lapses (6 min;
  `dbs.circle`); one on the stack has none, since only slot holders kite. From the pull the opener
  (`icc.opener`) holds a DPS bot's damage and its pick on him until a tank has held him 2 s, 5 s at
  most.
- **Paladin bait** (`dbs.rf`): every bot healer paladin keeps Righteous Fury up from the pull until the
  fight ends, which removes it. Not between pulls: it lasts until cancelled, so after the last wipe it
  would follow the paladin to the next boss. Its heals then draw every beast nobody has hit yet to plate
  at the back.
- **Shadowfury** (`dbs.shadowfury`, warlock → him or a beast): in each wave's first 4 s, the
  lowest-guid bot warlock with it ready, in range and sight stuns at him or at the beast that catches
  the most unstunned beasts within 7.5 yd, at least two (one when only one lives), its cast in
  progress broken: a beast rooted at the spawn still swings at whoever its threat or its opener puts
  in reach, the stack included. One cast a wave: a holder's cooldown closes the wave.
- **Melee beast** (`dbs.meleebeast`, per beast): within 2 s of a wave of two or more, the beast nearest
  the stack goes to the melee: bot melee damage dealers on no slot, rogues and druids excepted. They hit
  it only once it is held: stunned or on a tank at least once (`dbs.held`), and only while it stays
  within 9 yd of his spot; the slot ranged's kill split then leaves it out, unless it is the last one
  alive. Bot ranged on the stack take it while it lives. Once it dies, those melee and the stack ranged
  take the front beast: the held beast within 9 yd of his spot lowest in health (`front`).
- **DPS targets** (`dbs.target`): a player's skull, then ranged on their kill duty: slot holders split
  evenly over the beasts, each the one furthest from it within 32 yd, kept while in reach; stack ranged
  on the melee beast, then the front beast, else the beast nearest them; the stun rogue on its beast;
  melee on the melee beast, then the front beast, else a held beast in their melee reach; else him.
- **Control** (`dbs.cc`): each beast on a non-tank and not held by a stun, root or snare with time
  left gets one bot, any but the tank holding him, casting from where it stands in a form or stance
  the spell allows: Hammer of Justice, Kidney Shot (with combo points on that beast), Concussion Blow,
  Bash, Chains of Ice, Slow, Concussive Shot, Frost Shock, Curse of Exhaustion, Hamstring, Wing Clip.
  Released once it lands, after 4 s, or when the beast dies or reaches a tank.
- **Rogue stun** (`dbs.stun`, rogue → beast): the lowest-guid bot rogue takes the beast nearest it,
  the melee beast left out while another lives, again when it dies; its combo points there make it
  the control duty's Kidney Shot, behind Hammer of Justice.
- **Tricks of the Trade** (`dbs.tricks`, rogue → tank): in each wave's first 5 s that rogue, Tricks
  ready, casts it on the nearest tank within 20 yd not holding him at the cast, so its next attack and
  6 s after give that tank their threat. Its class Tricks nodes are blocked while he is live, keeping
  the 30 s cooldown for the waves; the opener's Tricks at the pull is ready again by the first.
- **Frost Trap** (`dbs.trap`, hunter → side, 1 north, 2 south): right after the last Blood Nova before
  each wave, per side the nearest bot hunter on a slot, not kiting, Frost Trap ready, walks to its trap
  stand, faces him and drops it 2 yd ahead: 6.47 yd from his spot at ±112.5° from his facing, 2.7 yd
  from the side's two spawns, past where he would trigger it. The window opens when a Nova lands (his
  1 s 72378 / 73058 cast ends) 29.7 s or less before the wave is due and closes 15 s later or 2 s
  before the wave: the next Nova comes 20 s after at the soonest, so the walk shares none, and the
  trap, laid after a walk of at least 11 yd, still stands when the wave comes. A Nova landing
  20-29.7 s out may not be the last; the next then lands in the wave's last 9.7 s, the hunter back on
  its slot. The stand pair follows the tank spot nearest his victim. The duty ends when Frost Trap's
  cooldown starts, then the hunter walks back. The class Freezing Trap, which shares that cooldown, is
  blocked while he is live.
  The trap (164639) lasts the spell's 30 s (`SpellEffects.cpp:4861-4862`, `GameObject.cpp:749-753`),
  arms 1 s after an in-combat drop (`GameObject.cpp:574-586`), triggers on a hostile within 2.5 yd of
  its edge (about 4.4 yd centre to centre, `GameObject.cpp:48-72`) and slows 50% within 10 yd for 30 s
  (13810). One laid before the pull is gone when the first wave comes.

  | Tank spot | North stand | South stand |
  |---|---|---|
  | 1 | -500.39, 2218.77 | -498.75, 2203.21 |
  | 2 | -503.83, 2215.29 | -493.86, 2203.24 |
  | 3 | -495.01, 2219.69 | -503.21, 2206.37 |
- **Kiting** (`dbs.kite`, bot → slot it runs to): a bot on a slot, healer paladins excepted, kites a
  beast on it within 22 yd, neither rooted nor stunned, once the best slot's lead on foot drops under
  0.75 s: to the slot it reaches furthest ahead of the beast (8 yd/s against its 7; at least 6 yd off,
  its path 6 yd clear of his spot). It repicks on arrival by the same rule, or when the beast would
  arrive first and another slot gains 0.5 s; released when the beast dies, leaves it or is 25 yd off.
  The tick breaks the kiter's cast with each slot it sets, since a bot mid-cast runs no action. A
  kiter spends Nitro Boosts when the beast is within 8 yd and its walk is 10 yd or more, the fight's
  only Nitro use. With the beast within 6 yd a mage Blinks toward a slot 20 yd or more off (the leap
  lands on the path; a ready Blink counts its 20 yd in the pick, never in the lead: there it keeps
  every lead over 2 s and the mage never kites), a warlock teleports to a Demonic Circle within 40 yd
  and 12 yd clear of the beast.
- **Typhoon** (`dbs.typhoon`, druid → beast): a beast chasing a kiter gets the nearest bot druid with
  Typhoon ready, within 25 yd and sight, where the knockback pushes it away from its victim; the druid
  turns to it. Released on the cast, after 4 s or when the kite ends. Glyph of Typhoon (62135) drops
  the knockback (`spell_druid.cpp:1142-1146`) and leaves the 50% daze for 6 s, so a glyphed druid
  casts from any side.
- **Mark heal** (`dbs.markheal`): bot healers rank holy paladins, holy priest, shaman, druid,
  discipline priest. Mark 1 goes to the top one, mark 2 to the next, mark 3 to the top one again, each
  when it reaches the mark: in sight within heal range (40 yd), Beacon range (60 yd) for a paladin
  carrying no other mark; any other mark to a healer in reach first, then the least loaded. A healer
  never carries its own Mark. A paladin keeps Beacon of Light on its earliest mark, its class beacon
  nodes held (they carry the spell's name, which no rule can list); every duty healer heals its marks
  under 75% within 40 yd unless a tank is under 35%.
- **Marked bots** (`icc.personal`): a marked non-tank, from Blood Power 70 or in Frenzy, asks
  `GetRaidPersonalDefensive` about 4 s of splash at the current Blood Power: a class button, and on a
  lethal reading an immunity or a healthstone, since a Mark's death heals him 5%, 20% on heroic.
- **Hand of Protection** (`dbs.protect`, paladin → player): at Blood Power 70 or in Frenzy, a bot
  priest, mage or warlock (no tank) with 7 s or more of Boiling Blood and no Forbearance gets the nearest
  bot paladin with the hand ready within 30 yd and in sight, marked ones first. Ticks and splash are
  physical: the hand takes both and the Blood Power they feed. `icc dbs hand of protection reserve`
  blocks the class `hand of protection on party` all fight, keeping the hand for this duty.
- **Raid covers** (`dbs.cover`): before Frenzy from Blood Power 70, in Frenzy above 50, one bot at a
  time, lowest guid first, is dealt the next ready cover in turn: Divine Sacrifice (a paladin with Divine
  Guardian at 50% health or more, which drops the Sacrifice right after), Aura Mastery (a paladin with
  its own Devotion Aura), Divine Hymn (a healer priest, Frenzy only). The next waits for the running one
  to end (6 s, the Hymn 8 s); a duty not cast in 3 s passes to the next cover. `icc dbs cover hold`
  blocks the three class nodes all fight.
- A damage dealer's area damage is held, since he stands alone and Resistant Skin leaves it only pulling
  the beasts (tanks keep theirs for threat), and so is the class Army of the Dead in the room, whose
  ghouls taunt the beasts, which then feed him Blood Power. Buff actions are exempt (Heroism and
  Bloodlust read as area spells, so the hold vetoed every lust), except Magma Totem, Blade Flurry and
  Sweeping Strikes, which hit the beasts. Starfall, which that test misses, is blocked outright.

Slots, navprobe-clean (`--nav 0x09`; settled z 539.28-539.29 west, 541.11 east and on the tank
spots, stack 540.64), paths from the stack normal. `los` from every slot, the stack and each tank spot
to him and to the three tank spots is clear with him anywhere in 2.5 yd of his spot (each stand to his
spot, 8 points on a 2.5 yd ring round it, and the tank spots). With his door (shut all fight) and
the room's other gameobjects placed, a ring sweep from his spot loses sight only past the door, so no
slot lies east of it.

| Slot | x, y | From his spot |
|---|---|---|
| 1 | -515.85, 2211.33 | 19.5 yd, 180° |
| 2 | -511.07, 2224.12 | 19.5, 139° |
| 3 | -511.07, 2198.54 | 19.5, 221° |
| 4 | -499.07, 2230.64 | 19.5, 98° |
| 5 | -499.07, 2192.02 | 19.5, 262° |
| 6 | -525.19, 2221.26 | 30.5, 161° |
| 7 | -525.19, 2201.40 | 30.5, 199° |
| 8 | -511.60, 2237.74 | 30.5, 120° |
| 9 | -511.60, 2184.92 | 30.5, 240° |
| 10 | -478.85, 2211.33 | 17.5, 0° (east causeway) |

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Tanks east, the raid west | Warcraft Tavern diagram; the old spot | Wowhead: him facing the ship |
| 13.5 yd slot spacing, 10 slots, overflow with the melee | 72380's 12 yd plus 0.75 yd park tolerance each; the floor holds no more inside reach; ten meet the 25-man Nova minimum | 12.5 yd for 13 |
| Slot 10 on the east causeway, 17.5 yd out | navprobe `los`: 33 yd north or south of him the platform edge hides the tank spots (blind from 80° to 95° and from 265° to 285°, clear from 100° and 260° out) while his own spot stays visible, so healers 4 and 5 never saw a tank. The first robust west spots lie 37-39 yd from the tank spots, past the 38.5 yd heal reach of the far one | Keep them at 33 yd |
| No slot 11 (31 yd out, past his door) | decision 138: the shut door blinded its holder, who cast at nobody and died to most Marks; slot 10 lies 9.2 yd from the door, too close for another slot west of it | Keep it |
| Hunters on slots 4 and 5 | decision 140: walks from slot 6 to the north trap stand shared Blood Novas with slots 1 and 2 | Trap stands 12.75 yd clear of slots 2 and 3, if shares remain |
| Stack ranged on the melee beast; melee only on a held beast | decision 139: a far beast drawn by the stack's kill duty, and the rooted back beast the melee hit, gave most beast hits on non-tanks | Everyone ranged on a far beast, melee on the spawn |
| Melee and stack ranged on the front beast once the melee beast dies | decision 168: on `852104884` 223 of 323 beasts living past 10 s stood within 9 yd of his spot, each about 7 s past the melee beast's death | Only the slot ranged reaching it |
| The stun rogue's Tricks of the Trade on the free tank at each wave, its stun kept | decision 166: its own hits made it its beast's target, 315 of 748 beast hits on non-tanks on `852104884` | The rogue only on a held beast; Kidney Shot backup only |
| Heal reach held on slots | slot 1 reaches every slot and tank spot; a walk breaks the spread | heal reach kept, as `docs/engine/pitfalls.md` advises |
| Stands from the intro's start | decision 70; nothing pulls him early, and the hold ends with the intro, so it never strands bots | none before the pull (a hold stranded bots when the leader left) |
| Army 10-4.5 s before the pull | decision 102, timed off the intro's fixed timers | video, sheet: 14 s |
| DPS bots pick nothing on him while the opener holds them | parked in his reach, a pick's first swing lands before the opener can stop it and draws his first swing off the tank | the shared first pick, which lets melee walk in |
| Frost Trap right after the last Blood Nova before each wave, none before the pull | decisions 68, 169: walks 9-2 s before the wave shared Novas; an untriggered trap lasts 30 s, the first wave comes 30 s after the engage | 9-2 s before the wave; one before the pull |
| Kiters run from slot to slot | decision 69; slots are navprobed and in reach | open-floor points |
| A kite starts once the best slot's lead drops under 0.75 s, the beast within 22 yd | decision 175: at 12 yd every slot lies past a beast coming from his side for a corner slot (8, often 6): on `5d8570dba` 35 of slot 8's 83 kites were caught, 2 of 67 begun with a lead | 12 yd; the corner slots' kill duty on the nearest beast |
| Nitro Boosts on kites only | decision 114: the run decides a death only there | any walk |
| Kidney Shot second in the control duty | decision 103: a backup to Hammer of Justice | a duty of its own |
| Rune tank yields | a taunt only matches threat, so the rune tank could take him back | keep hitting |
| Beast taunt gated on the rune clock, Scent windows included; a second taunt spell for the rest | an 8 s taunt spent on a beast late in the rune misses the next swap; decision 147 | taunt loop; Scent windows exempt |
| Ranged on the furthest beast | video: the far side's beasts run longest; Wowhead: the beast you hit comes for you, so it crosses the slows | nearest |
| Melee take the back beast nearest the stack, rogues and druids out | sheet: beast #5 to the melee but rogues and ferals; video: one back beast | melee only on beasts in reach |
| Shadowfury at each spawn | video, sheet; the 1.5 s root holds the beasts 7 yd from him, inside its 8 yd | Frost Trap alone |
| Typhoon only on a kited beast, when it pushes it off its victim (any side with the glyph's daze alone) | video: knock them back; decision 121 | any loose beast, in the control duty |
| Healer paladins at the back with Righteous Fury | video; a beast opens on a random player at no threat, then follows threat, which every heal gives each beast | no bait |
| Raid covers in turn, before Frenzy only from 70 | sheet: from 30% Divine Sacrifice, Aura Mastery with Devotion Aura, Divine Hymn; video: one always running above 50 | the shared hit-based dealer |
| No roots | a rooted creature here keeps its threat victim, unlike the guides' retail note, but roots break on their damage cap under focus fire | roots |
| Mark heal plan 1-2-1, Beacon on the earliest mark | video, sheet: holy paladin 1, 2, then 1. Each design has one holy paladin, so mark 2 goes to the holy priest at 25, the discipline priest at 10; design C at 10 has no paladin, so its shaman carries marks 1 and 3 with no Beacon | Wowhead: the least effective tank healers carry every mark |
| The plan's reach is the spells' own: heals 40 yd, a Beacon 60 | the bait paladin on slot 7 is 38.8-39.2 yd from slots 4 and 8 and 47 from 10, which the 38.5 yd bot heal reach gave to other healers | `Playerbots.HealDistance` |
| No healer carries its own Mark | a marked bait paladin assigned its own Mark died to the splash in Frenzy | the plan's healer whoever is marked |
| Lust in Frenzy with no beast up | sheet: at 25-30% with the beasts dead | at Frenzy |
| Beast Blood Power on every difficulty | the script | Warcraft Tavern: none on normal |
| Holder ignores a player's skull | it must keep him | |
| Scent of Blood by the latest wave's clock | the script's 10 s event on every live beast; 72771's target is unproven | the aura |
| Tank ladder: one button at Blood Power 70, all in Frenzy, class nodes held to 25% | Wowhead tank tips (defensives from 70, majors for Frenzy); convention 43 | A button per Rune; a timer |
| A Mark on a tank opens its window at 40, holder or not | the splash hits it every swing and Blood Power scales that too | 70; the holder only |
| Marked bots ask the shared personal pick about 4 s of splash | Wowhead (personal cooldowns at 70+ and in Frenzy); the pick adds an immunity or a healthstone only when the model reads lethal | Class buttons only |
| Hand of Protection on cloth at Blood Power 70+ or in Frenzy, marked first | sheet: a paladin rotation on cloth wearers when Blood Power is high; 1022/10278 is physical immunity plus pacify, and nothing on 72255 or 72385 pierces it | The video's first Boiling Blood; marked spell users only (Wowhead); Divine Intervention and Hearthstone lines (cheese) |
| Melee fill free slots below the Nova minimum | `spell_deathbringer_blood_nova_targeting`: victim among players off his edge, else the farthest 4 / 10, stack included | The stack takes the Nova |
| Calls to a human tank, no duty | convention 43; Humans decision | None |

## Cheats

None ever. The old beast taunt loop (one beast per 8 s cooldown, both tanks), the melee skull icon and
the root CC (`IccTryClassCC`'s Frost Nova and Entangling Roots) are gone.

## Known gaps

- No Earthbind Totem at the spawn (video, sheet): it drops at the shaman's feet, inside his Blood Nova
  spread for its whole life. The trapping hunter leaves its slot for only a few seconds a wave.
- The tank ladder spends the weakest ready button at each peak and keeps no major for Frenzy.
  `--defensives` shows what each window spent.
- No Divine Intervention on marks 4 and 5 (video, sheet) nor hearthstone lines (Wowhead): the spell
  kills its paladin, who needs a soulstone to come back, and each takes the Mark carrier out of the
  fight; the hand and Beacon lines carry the Marks.
- Aura Mastery comes only from a paladin already running Devotion Aura; nothing switches auras for it.
  With it rare, Divine Sacrifice 2-6 and Divine Hymn 2 a pull cover under half of a long Frenzy above
  Blood Power 50.
- Healer paladin jobs (bait, Beacon) skip design C at 10, which has none. No pool druid knows Typhoon:
  the `balance pve` premade (`Playerbots.PremadeSpecLink.11.0.80`) spends no point in it, and its
  glyphs (`PremadeSpecGlyph.11.0`) carry Glyph of Typhoon (44922). The 10-man comps (the first six DPS) carry no hunter, rogue, mage or balance
  druid, so Frost Trap, the rogue stun, Blink and Typhoon skip them, and Army comes only from design A's
  death knight tank.
- No healing debuff duty (sheet: Aimed Shot, which only matters on him): hunter rotations cast it
  whenever they are on him.
- No healer external cooldowns (Pain Suppression, Guardian Spirit, Hand of Sacrifice) at Blood Power 70
  or in Frenzy: no shared dealer exists for a single-target cooldown.
- A rune holder with no free tank, and a tank on a scented beast, get only the low-health rule. A human
  holder gets one call at Frenzy, then low-health calls. A call is held back while a button of the
  human's is running, and a taunt call and a button call share one 6 s repeat window.
- The stack and the melee on him sit within reach of the beasts' back spawn points (no room on the
  floor or the causeway holds the overflow 13.5 yd from the rest), so a beast opening on one of them,
  or drawn by its heal threat (a death knight's Blood Presence, a paladin's self-heals), hits it before
  a stun or a tank holds it (`--beasthits`). Each hit feeds him 3 Blood Power.
- Tricks of the Trade moves the stun rogue's threat for 6 s only; past that its hits on its beast count
  for it again.
- Melee hitting a held beast can draw it off its tank (feral druids, rogues and enhancement shamans
  did on `5d8570dba`); the front beast puts every melee damage dealer on one.
- A kite only delays a beast at 8 yd/s, and Scent slows the raid 80%; a kiter on another's slot shares
  its Blood Novas until it walks back. `--kites` shows which kites were caught.
- A kite begun out at 22 yd stops its kiter's casts for beasts a tank or a stun would have taken
  before they came close.
- A bait paladin on slot 7 reaches slot 10 (47 yd) by Beacon only, so a Mark there while it carries
  another goes to a nearer healer.
- On heroic, a beast loose in a Scent window gets a tank only by a second taunt or a taunt the rune
  swap can spare (`--taunts`): a bear druid has no second taunt (Challenging Roar takes every enemy
  near it), and Mocking Blow needs melee reach.
- Melee fill counts bots only. Humans hold no duty. Sight is static geometry only.

## Test runs

Scenario `icc-deathbringer-saurfang` (DC stage B): preDone 0, 1, 2, the event NPC un-hidden, each
pull started from its gossip with the raid in the room. Never an engage: he can't be attacked before
the intro ends, and the opening keys on the intro.

**Done** by the rule: 8 of 10 clean (a kill with at most 5 deaths) per roster design at 25N and 25H,
then the 10N and 10H checks. 25N passes on `f6aff54e5`, `f12edcb70`, `5d8570dba`, `852104884` and
`347e9b710`, 25H on `f12edcb70`, `5d8570dba`, `852104884` and `347e9b710` (29 or 30 of 30 clean
each); polished also needs every `--guide` line passing in every pull.

**Baseline** (`347e9b710`): 25N kills 3:39-4:02 after the pull, 25H 4:47-5:29 against the 6:00
berserk, no deaths in 60 pulls. A marked death heals him 20% on heroic: on `852104884` one 25H pull
lost two marked healers in Frenzy (+40%) and wiped at the berserk.

**Open**: beast hits on non-tanks, most within 2.5 s of the spawn and before the wave's Shadowfury
(on `347e9b710` 235 of 343, 160 of them from the two spawns behind him, 65 of those within 0.25 s);
the front beast, out of most slots' reach, dying last on heroic (a wave clears in 10.6 s median);
Blood Novas shared by kiters away from their slot; cover uptime in a long heroic Frenzy.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `dbs.phase` | per bot | `1`, `2` once he is in Frenzy |
| `dbs.slot` | per bot | 1-10 a slot (older builds also 11), 12 the stack, 13-15 a tank spot; `0` released |
| `dbs.target` | per bot | The resolver's rule: `skull`, `kill`, `stun`, `meleebeast`, `front`, `reach`, `beast` (a tank's), `boss`, `none` |
| `dbs.opening` | per bot | At the pull: `parked` on its stand, `walking`, `none` |
| `dbs.army` | per death knight | At the pull: Army of the Dead's lead in seconds, `none` |
| `dbs.circle` | per warlock | At the pull: `1` with a Demonic Circle down |
| `dbs.trap` | hunter → side | The Frost Trap duty: 1 north, 2 south; `0` released |
| `dbs.kite` | per bot | The slot a kiter runs to; `0` released |
| `dbs.typhoon` | druid → beast | The Typhoon duty; `0` released |
| `dbs.stun` | rogue → beast | The rogue stun; `0` released |
| `dbs.tricks` | rogue → tank | The Tricks of the Trade duty; `0` released |
| `dbs.kill` | ranged → beast | The kill duty; `0` released |
| `dbs.meleebeast` | per beast | `1` while it is the melee's beast |
| `dbs.held` | per beast | `1` from its first stun or tank on, when melee may hit it |
| `dbs.shadowfury` | warlock → him or a beast | The Shadowfury duty's centre; `0` released |
| `dbs.cc` | bot → beast | The control duty; `0` released |
| `dbs.cover` | per bot | The raid cover dealt, as `RaidCover`'s number: 1 Aura Mastery, 2 Divine Sacrifice, 4 Divine Hymn; `0` released |
| `dbs.rf` | per healer paladin | `1` while Righteous Fury is up |
| `dbs.markheal` | marked → healer | The Mark heal duty; `0` released |
| `dbs.swap` | per tank | `1` for the bot elected to taunt him |
| `dbs.yield` | per tank | `1` while the rune tank stands off him |
| `dbs.defensive` | per tank | The ladder's pick: a cast name, `covered`, `none`, `idle` outside a window |
| `dbs.humancall` | per sender | The button or taunt a human tank was told to press |
| `dbs.protect` | paladin → player | The Hand of Protection duty; `0` released |
| `icc.personal` | per bot | A marked bot's pick: a cast name, `healthstone`, `none`, `covered` |

`tools/botobs/bosses/deathbringer_saurfang.py`: `--phases`, `--slots`, `--targets`, `--swaps` (each
Rune of Blood, the swap taunt after it and the rune tank's yield), `--novas` (players each Blood Nova hit),
`--kills`, `--control`, `--marks` (each Mark, its healer and whether it died), `--defensives` (tank
windows with the buttons cast, calls to a human tank, the marked bots' picks), `--protect` (each hand
duty and its cast), `--opening` (stands parked at the pull, Army leads, circles, his first swing's
victim), `--kites` (each kite, its beast hits, Blink, Circle and Nitro spent, and its start: the
kiter's stand, a beast on it, a cast in progress, its first move), `--sight` (per slot, casts its
holders aimed at others and heals they took from others, a minute held: a blind slot casts 0),
`--beasthits` (non-tank beast hits by stand, rule, and spawn or later; the spawn hits before or after
the wave's Shadowfury and by spawn point: behind him, beside, in front), `--taunts` (each tank's
taunts at beasts, Righteous Defense included, and each heroic Scent window's beasts loose on a
player: taken by a tank or never), `--cheats`, `--guide` (one line per guide tactic, pass or FAIL
against the rule it prints); `--summary` is `--marks`, since a marked death decides a heroic pull.
His Blood Power is his snapshot power column; a beast wave is the beasts first seen within 5 s of each
other. A control duty released inside 0.5 s without a cast went with its need and isn't judged; a swap
counts once his target is another tank within 2 s, taunt or not. A Blood Nova lands 1 s after his
72378 / 73058 cast row; one that hit nobody writes no damage row, so the Frost Trap line reads the casts.

Next pull: every `--guide` line passes or reads n/a for a class the roster lacks, every Mark carrier
alive with a healer, a tank button in every `--defensives` window.
