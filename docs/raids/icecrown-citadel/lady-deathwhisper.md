# Lady Deathwhisper

Boss id 1, slug `lady-deathwhisper`, prefix `ldw.`. Code: stem `Deathwhisper`
(`src/Ai/Raid/ICC/Deathwhisper/`); nodes `icc lady deathwhisper` shade escape, shade free, dodge, blast
cover, volley cover, defensive, bolt kick, threat drop, cap swap, push stop, splash stop, cleave, kite, frostbolt,
dominate mind, purge, salvation, taunt, second taunt, stun, snare, pickup nitro, takeover, heal first, redirect,
target, frost trap, door, center, healer, platform, and the trash's `icc dark reckoning`.
Raid conventions: [README.md](README.md). Core: `boss_lady_deathwhisper.cpp`; Dark Reckoning is the
Deathspeaker High Priest's SmartAI. Her adds, shades and Death and Decay pools within 120 yd (the entrance
spawn is 111 yd from her) come from the tick's scan, every 200 ms; a scan over 1 s old reads as missing.

## Mechanics

Ids are 10N/25N/10H/25H where they differ (`spelldifficulty` rows 2121-2125, 2133, 2185-2188, 2250 and
802, CSV only; the world DB table holds none of them); the Spell constructor remaps a cast, so the code matches
the base id through `GetSpellIdForDifficulty`. `GetEntry` reports the 10N entry on every difficulty.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Mana Barrier 70842 | Phase 1: each second heals her missing health out of her mana (25H: 13.99M base, 18.2M at the test runs' 1.3 scale). Phase 2 on the first hit at least her remaining mana: barrier off, every threat wiped, she moves and melees | Burn the mana, end phase 1 just after a wave dies | `ldw.phase` reads the aura. On heroic, ranged damage dealers drain it through the waves while melee kill the adds (kill order below). **Push hold** (`ldw.push`), every difficulty: from 5% mana while an add is up in combat or the tank due as [pickup tank](#add-pickup) stands over 13 yd from her, nobody hits her, area damage within 12 yd of her included, until neither holds or the [rush](#push-and-open-holds) starts, once per pull, for at most one wave interval (60 s normal, 45 s heroic). No generic target picker runs under it, and a bot's swing, shot, wand or channel on her stops, its pets going to its pick or stopping (`ldw.pushstop`) |
| Shadow Bolt 71254 | Phase 1, every 2.1 s on a random player, 2 s cast, no interrupt (InterruptFlags 0) | Heal | Generic; [class interrupts held](#bolt-kicks) |
| Death and Decay 71001/72108/72109/72110 | Dynobject, 8 yd plus the player's 1.5 yd reach, 10 s; from 10 s, then every 22-30 s under a random player | Step out; melee spread round her | One dodge covers her hazards (pools, shades, blasts, a [Deformed Fanatic](#deformed-kite)), so no two forced walks fight: a spot 12.5 yd from every pool, nearest the bot's target, or just past the reach when overlapping pools leave nothing that clear; generic movers, Blink and Disengage held inside that band, `avoid aoe` blocked while she fights (it steps 5 yd at most and its flees lock out the dodge), and a melee bot whose target stands in a pool waits |
| Dominate Mind 71289 | From 30 s, every 40-45 s: none/1/1/3 players within 150 yd, never her victim or an add's; 12 s, +200% damage, +500% healing | Cyclone at once, any CC will do; stop cleaving | CC duty, one bot per victim (`ldw.cc`), see [Dominate Mind](#dominate-mind) |
| Adds | Phase 1 waves from 5 s, then 60 s (normal) or 45 s (heroic): 10-man 3 from one door, alternating; 25-man both doors, always fanatic-adherent-fanatic at the low and adherent-fanatic-adherent at the high, plus one at the entrance. Heroic phase 2 every 45 s: 25H 3 from one door, 10H 1 at the entrance. Each goes for a random player | A tank per side, a third takes her in phase 2; kill by immunity, melee on adherents, casters on fanatics | Phase 1: each bot tank owns one side by her y, the main tank the lower (east) one, the spare a share of the fanatics; all hold their adds at the front stand in front of her and taunt their own adds a non-tank holds; hunters Misdirect the entrance add and the side tanks' fanatics ([Add pickup](#add-pickup)). Phase 2: the [add tank](#add-pickup) (else the tanks she isn't on, the pickup tank aside) takes any loose add; 25H [brings them to her](#phase-2-waves). DPS kill order below |
| Dark Empowerment 70901, Dark Transformation 70900 | Phase 1 only (the event is phase-bound): a random cultist every 18-25 s from 20-30 s, or Dark Martyrdom instead. Empowered Adherent: Deathchill Blast 70906 10 yd, a kickable 2 s cast (Dark Empowerment's mask 1794 grants no immunity). Dark Transformation: a 2.5 s cast, not interruptible, the fanatic turning Deformed at its end. Deformed Fanatic: damage x3 (entry 38135 modifier 76.2 against 25.4) plus a +99% aura, 4 yd/s against 8; its immunities (-204) add fear and polymorph to the Cult ones, not stun or snare | Bounce the Deformed one between tanks and hunters; no face-tank without a major defensive. Kick the Blast | Kill order below; heroic phase 1 casters take a Deformed Fanatic off her. The Blast on the [kick duty](#bolt-kicks). Deformed, or transforming, on a bot tank: [kited](#deformed-kite), the Deformed snared and [stunned](#fanatic-control); in its melee, a [defensive window](#tank-defensives) |
| Dark Martyrdom 70903 (adherent), 71236 (fanatic) | 4 s cast, then 15 yd, 12k (25k heroic); back 6 s later as Reanimated: adherent takes no magic damage (71234; a spell kick still lands), fanatic no physical (71235). Reanimated and Empowered adds have damage modifier 7.5, so they swing for about a tenth of a Cult add; Shadow Cleave stays full | Move away; right school on each | Hazard of 15 yd (17.5 clear) while it casts; the kill order skips what the bot's school can't hurt |
| Shroud of the Occult 70768 | Adherent: 50k absorb, reflects spells, so a spell kick bounces; a physical kick still interrupts (47 of 48 bolts on `b377e9b0b`) | Break it with physical damage | Casters skip a shrouded adherent; only a physical kick is tried on it; a shrouded Empowered one draws a [shroud kicker](#bolt-kicks) |
| Necrotic Strike 70659 (72490-72492) | Fanatic on its victim, every 11-13 s from 10-12 s: 70% of a swing and a heal absorb of 9k/14k/14k/20k | | Generic |
| Shadow Cleave 70670 (72006, 72493, 72494) | Fanatic, first 14-16 s then every 9.5-11 s: frontal cone, 8 yd, 14-21k; 60 degrees on 10N (`spell_cone`), 104 on the rest | Tanks face fanatics away; melee behind | Generic tank facing. A non-tank bot within 1 yd of the cone of a fanatic [due to cleave](#fanatic-control) (aimed at the fanatic's victim: 8 yd plus the bot's combat reach, 104 degrees, all round within 2.5 yd) walks to the nearest spot 2 yd clear of every cone and of her hazards, melee in reach of their target, the rest within 10 yd and no farther from theirs. There only attacks, reach and the dodges move it, until its target changes, a melee target moves 2 yd, a cone comes within 1 yd of the spot, a ranged bot has no fanatic within 6 yd of its cone, no due cone comes within 2 yd of it on the way, or, once there, it is moved 2.5 yd off onto ground clear of every due cone. A bot on a Dominate Mind duty takes no stand (`ldw.cleave`) |
| Vampiric Might 70674 | Fanatic every 20-27 s on a timer (the Tavern guide says at 25% health): +25% damage, heals 300% of what it deals; a stealable Magic buff | Purge or Spellsteal at once | [Purge duty](#vampiric-might) |
| Frost Fever 67767 (67932-67934) | Adherent, 9-13 s from 10-12 s, its victim: disease DoT and -15% attack speed | | Generic |
| Curse of Torpor 71237 | Adherent, random player, 14-16 s then 9-13 s: +15 s cooldowns, 15 s curse | Decurse at once | Generic: a druid's Remove Curse (57) and a mage's (40); [class interrupts held](#bolt-kicks) |
| Deathchill Bolt 70594 (72005, 72488, 72489) | Adherent, 2 s cast on its victim, then every 9-13 s | Interrupt | Kick duty (`ldw.kick`), see [Bolt kicks](#bolt-kicks) |
| Frostbolt 71420/72007/72501/72502 | Phase 2, on her victim from 10-12 s, every 12 s; 2 s cast, 41-62k | Interrupt every one | The [Frostbolt rotation](#bolt-kicks)'s bot with a kick in reach and castable in its form (`ldw.interrupter`); she is immune to silence. Unkicked, a [defensive window](#tank-defensives) |
| Frostbolt Volley 72905 (72906-72908) | Phase 2, raid-wide every 13-15 s from 19-21 s, instant, frost, 30% slow for 4 s | Aura Mastery on Frost Resistance Aura, in turn | From the break a paladin holds Frost Resistance Aura, the Aura Mastery one when it can (`icc.aura`). Each volley is due 20 s after the break, then 14 s after the last one seen (the slow on a member), and gets the [Aura Mastery turn](#raid-covers), else the raid cover planner (`icc.cover`, offered from 3 s before to 1 s after) minus Divine Sacrifice; its class cooldown nodes are held from the lead-in |
| Touch of Insignificance 71204 | Phase 2, on her victim every 6-9 s from 6-9 s: -20% threat a stack, 5 stacks, 30 s. Heroic: no taunt or attack-me all fight (`creature_immunities` -287) | Normal: the second tank taunts. Heroic, no taunt: two tanks keep level on threat, Misdirection and Tricks on the tank, Divine Shield drops the stacks | Normal: when she holds a non-tank, the add tank, or another tank at 3 stacks, a tank with its taunt ready within 30 yd taunts, the add tank excluded, fewest stacks first, then lowest guid: off a tank at 3 stacks only one free of stacks, off the add tank one under 3. Stacks last 30 s, so each later swap waits for the taunter's stacks to fade and lands at 4-5. Heroic: every tank she isn't on, the add tank excluded, keeps hitting her; hunters and rogues redirect onto her tank, or the [pickup tank](#add-pickup) while she is on none. Every difficulty: a damage dealer holds fire on her, area damage within 12 yd of her included, from 90% of the top tank's threat until it falls under 80% (a ranged one over 10.5 yd from her 100% and 90%), and under the [open hold](#push-and-open-holds) (`ldw.brake`) |
| Vengeful Shade 38222 | Phase 2 every 12 s from 12-15 s, near 1/2/1/3 non-tanks (10N/25N/10H/25H). Summoned for 7 s (spell 71426), rooted 2 s, then chases the player nearest its spawn at 5.25 yd/s for 5 s (26 yd); not attackable or selectable, so no player spell reaches it. It despawns without a blast once its victim is not its target after the root: death, Dominate Mind, Feign Death, Vanish, or immunity to its melee (Divine Shield, Ice Block, Hand of Protection). Its first swing casts Vengeful Blast: 71544/72010 on that player, 72011 15 yd, 72012 20 yd round it. It blasts only on reaching that player: 71494 procs on the shade's own melee auto attack (aura 42, `ProcTypeMask` 4), which hits only its victim | Run, Nitro Boosts; never let one touch | [Shade escape](#shade-escape). While chased the victim starts no cast-time spell outlasting the shade's walk to 15 yd at its live speed, and holds no Dominate Mind duty. Heroic: everyone else clears the victim by the blast plus 2.5 once the shade, its root over, is within 10 yd of it, its cast broken too; a [Divine Sacrifice](#raid-covers) answers the blast |
| Berserk | 10 min | | |
| Dark Reckoning 69483 | Trash, the High Priest: from 5-10 s, every 10-15 s on a random player; 8 s later 15k to everyone within 15 yd of it | | Between pulls too, within 70 yd of her spawn, where both priests stand. A marked non-tank bot walks 17.5 yd clear of every member; the rest clear a marked tank, which keeps the priest where he is, or a player, who decides for himself |
| Darnavan 38472/38485 | The weekly quest's first add of wave 1 (Deprogramming): Bladestorm, Charge, Intimidating Shout, Mortal Strike, Shattering Throw, Sunder Armor. Killing him fails the quest | | Not in the kill order; whoever he hits fights him with the generic nodes |

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`,
the order of the state's work in `State/`, the vetoes in `DeathwhisperDefinition.cpp` and
`Classes/DeathwhisperMultipliers.cpp`. **User call** marks a choice only the user changes; a number is the plan
decision a `--guide` line is named by. Commits name the last build that played the old way.

### Kill order

By school, each school's only kill (a Reanimated add) first: melee on adherents, casters on fanatics. The
immunities 71234 and 71235 and the Shroud decide it (instant-carry), and the video guide calls a reanimated add
on the school that can hurt it.

- **While the barrier holds, melee take fanatics before adherents** (user call), a Reanimated Adherent first: a
  fanatic pile killed a 25H tank in phase 1 in all 30 pulls on `42a171ef9`, melee spending 64-68% of the phase
  on adherents. Under the push hold only, while casters take the fanatics, they take adherents first (431).
- **Melee stay on her until an add arrives** (431): it is within 12 yd of a front stand or of her, or 12 s have
  passed since its first sighting, as 3-33% of a spawn point's adds stop 14-29 yd off. Running out at the spawn
  cost 8 deaths out in the room in 30 pulls. Interrupt and shroud duties still go at once.
- **On heroic, ranged stay on her in phase 1** (user call), a caster taking only a Reanimated or Deformed Fanatic
  off her, a hunter a Reanimated Adherent: with the ranged on adds her mana drained 0-0.12% a second and phase 1
  never broke. On normal it gained nothing and lost 4 tanks against 0.
- **A platform damage dealer with no add in reach hits her** (148): holding fire on normal moved the break from
  2:59 to 7:05 and 6 of 30 pulls met her berserk (`f12edcb70`).
- **The fanatic cap** (`ldw.addcap`): a damage dealer skips a fanatic from 90% of its tank's threat and takes it
  back under 80%, by skipping it, not idling; on a player's skull it holds fire. A 25H fanatic swing kills cloth
  in one or two, and 225 of 488 lost adds went to the unit hitting them. Adherents are uncapped: they hit for
  under half as much and lead the physical kill order. A melee swing left on a capped fanatic is dropped (`ldw.capswap`), as
  the cap alone only moves the pick.
- **Area damage near a capped fanatic** holds only from 100% of the tank's threat in melee reach, 120% outside
  (212): at 90% the stack in front of her would silence it. The core pulls at 110% and 130%.
- **The fresh hold** (`ldw.fresh`): nobody but a Misdirecting hunter hits a Cult Fanatic no tank has held yet, 10 s
  at most and only while a tank other than hers lives, since the cap needs a tank's threat to measure against: such fanatics killed 47 non-tanks before the
  first tank death. A tank first held one a median 3.4 s after its first sighting, 90% within 10 s.

### Phase 2 waves

25H only, the one mode with door waves after the break. Replaces everybody running to each wave (431, `3d49bc45e`):
in a replay of 30 pulls this shortens phase 2 from 222 s to 188 s, 212 s without the threat drops.

- **The add tank** is the second bot tank, or the first other free one while that one is dead, dominated or has her:
  a tank was away 6% of phase 2 and she was on the second one 4% of it (`3d49bc45e`). So one bot tank beside a
  player's is enough, and with none the raid runs to the waves as before.
- **The wave comes to her, the raid stays on her.** Everybody but three shooters skips adds first seen after the
  break. An add no shooter's school can hurt (a shrouded adherent with no hunter among them), and any add left from
  phase 1, is everybody's as before; stun, kick, shroud and Dominate Mind duties go on.
- **Three ranged shoot the adherents** (`ldw.wavegroup`), who stop 35 yd from the middle whoever holds them (268),
  then the fanatics a tank holds. Picked anew at each spawn by who is nearest the threat stop, never by guid (user
  call); one whose walk there passes within 12 yd of her goes last, as ranged walking past her at the stop turned
  her off a live tank (`3d49bc45e`). They start once an adherent is within 42 yd of the middle or 5 s old.
- **Everybody helps against loose fanatics** while two are past their fresh hold and on no tank (`ldw.wavehelp`).
- **The add tank waits 12 yd from the middle on the next wave's side** (`ldw.door` `low` or `high`), 2 yd from her
  gathers its fanatics (`gather`) until all are within 8 yd of her, then steps out to 11.5 yd (`pack`), so they
  turn their cleaves away from the raid and still take splash. It leaves the stand only for a loose fanatic past 30
  yd, one in reach while it holds none, or a phase 1 leftover. It never walks to a wave's adherent: it taunts one off
  a non-tank only with no fanatic loose and the next spawn over 8 s off.

### Push and open holds

- **The push waits for the wave and the pickup tank** (`ldw.push`, VG: never enter phase 2 with a fresh wave up):
  from 5% mana nobody hits her while an add is up or that tank is over 13 yd off, which takes in every front
  stand. Bots' swings and pets on her stop as well: left running, her mana drained 0.36-0.47% a second with
  melee in reach. Once per pull, one wave interval at most, so a stray add can't stall phase 1.
  Tried: 25 s at most (`72e8bfe59`, 4-10 adds still up), a new hold after each clear and a lead for the next wave
  (`7f46b4b07`, up to 114 s, 4 of 30 pulls meeting her berserk).
- **The rush** (`ldw.rush`, 431) ends the hold for good when her next wave is due in the time her last mana needs
  plus 2 s, and lasts until the break. That time is 0.5 s plus her mana at 0.6 of her average drain since the pull,
  as adds still up draw dealers off her; a replay gained 8 s a pull with the real drain at 0.35-0.75 of the average.
  Ranged take her before adds in it at every difficulty, from off the platform too once she is in reach. A hold
  that starts with less time left runs on instead. Without it 13 of 60 25H pulls broke into a wave under 10 s old
  (`9aed8c1b4`), and such a pull took 61 s longer to bring her to 50%.
- **The open hold** (`ldw.open`): after the break's threat wipe no tank has threat for the brake to measure, so
  bots hold fire on her up to 5 s, and for her first 3 s on a tank: her melee killed 28 within 15 s of the break in
  17 of 30 pulls. Held 10 s and released as she landed (`ba5375e96`), 6 pulls met her berserk. A hunter or rogue
  whose Misdirection or Tricks of the Trade runs onto her tank or the pickup tank hits her through it, its pet
  still held (431): 41 of 102 such redirects were used within 3 s before (`9aed8c1b4`). The redirect counts by its
  aura, as Vigilance on a dealer keeps `HasRedirects` true for good.
- **The brake** (`ldw.brake`): fire held at 90% of the top tank's threat until under 80%, at every size. Ranged over
  10.5 yd from her hold at 100% until under 90% (431), as the core turns her to them only at 130%: at 90% they stood
  stopped 13-14% of phase 2. The fanatic cap keeps the 90% and 80%. The "threat" value wraps past 255%, so the
  threat list is read.
- **Threat drops** (`ldw.drop`, 431): from 90% of the top tank's threat, or with her on it, a warlock uses
  Soulshatter, a hunter Feign Death, a rogue Vanish, unless a Misdirection duty or redirect of its own runs. At 100%
  ranged still stood stopped 10% of phase 2, and 6 turns off a live tank killed 10 (`3d49bc45e`): most took a ranged
  that had walked within 10 yd of her above 90%, where she turns at 110%.

### Dominate Mind

- **Cyclone and Hammer of Justice first**: they don't break on damage. A druid or shaman in a blocking form drops
  it to cast; Metamorphosis can't be left (`RemoveShapeshift`). Tanks hold no duty.
- **The follow-up is an instant spell**, handed out in the Cyclone's last second: `CanCastSpell` refuses a Cycloned
  target ([crowd control](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)), so a second
  Cyclone leaves the victim free 1.5-2 s.
- **Area damage holds** round a victim and round each Dominate Mind due (VG: stop cleaving when it is due), on
  every difficulty but 10N. A Cycloned victim is spared only while the Cyclone outlasts the cast and the area it
  leaves. Starfall, Hammer of the Righteous, Avenger's Shield and Living Bomb carry no area tag and are held by
  name: Consecration, Starfall,
  Explosive Trap and Hammer of the Righteous dealt 46% of the raid's damage to dominated players.
- **Splash stop** (`ldw.splashstop`): Blade Flurry and Magma Totem splash a victim once running, past any hold on
  the cast, so a bot near one cancels its own. Lane may tune the 8 and 10.5 yd.
- **`attack enemy player` and `polymorph` are blocked all fight**: the first picks a dominated player, the second
  confused adds 1430 times for about 0.5 s.

### Add pickup

- **Three bot tanks at 25** (61, VG): a tank per side in phase 1, the third idle on her; in phase 2 two share her
  and the second in order holds the adds.
- **The pickup tank** (`ldw.pickup`): while she is on no tank, the third bot tank, else the one with the fewest
  adds, goes to her before any add. On heroic nobody can taunt her, and at the break both tanks held adds 31-65
  yd off: she killed 128 non-tanks in 23 opens. Fewest adds drags the fewest fanatics into the raid.
- **Both fanatics of a wave on the add tank** (431), 25H phase 2: on `3d49bc45e` the second was on a tank a median 6.4
  s after its spawn, never in 8 of 69 waves. With its taunt down the add tank uses Death Grip, Righteous Defense, or
  Challenging Roar or Shout inside 9 yd (`ldw.taunt2`). A hunter Misdirects the fanatic it isn't on (`ldw.mdside`),
  one hunter keeping Misdirection from 30 s before a two-fanatic wave. A death knight holding her grips a fanatic loose
  for 1.5 s that the add tank can't taunt; the add tank then taunts it off. With under three bot tanks up it doesn't, as
  nobody would. Death Grip lands on Cult Fanatics: immunity mask -202 has no grip bit.
- **Front stands** (`ldw.door`, 212 and 143): every tank holds its adds between the torch posts in front of her,
  so cleaves and area damage hit adds and her together. Tried: in front of each door (`f1cd37a61`), the platform's
  corners (`72e8bfe59`), all three on the trap spot (`490b0daf0`). None behind the torches, where Warcraft Tavern
  breaks casters' sight: a bot can't plan that.
- **Door stand**, 25H phase 2 (431): the add tank waits on the next wave's side, read off a count of the waves
  ([Phase 2 waves](#phase-2-waves)). Through `3d49bc45e` it waited in front of the door, 32 yd from the middle.
- **She is held at the room's middle** in phase 2 (`ldw.center`, VG), not dragged to each wave's side.
- **A held fanatic about to be lost comes before a loose add** whose taunt isn't ready: from 95% of the tank's
  threat, above the damage dealers' 90%, so the tank answers a leak past the cap. The tank was on a loose add in
  216 of 297 losses. Not a Reanimated Fanatic: the casters' first target, uncapped, it would pin the tank.
- **The spare takes Cult Fanatics** while it holds fewer than their side's tank (`ldw.share`, user call).
- **Entrance add** (user call): it walks in behind the raid, so a hunter Misdirects it onto the bot tank with the
  fewest adds (`ldw.md`). The nearer tank alone was the high door's in 88 of 134 spawns, which has two adherents
  a wave and died first in 18 of 21 pulls.
- **Side Misdirections** (`ldw.mdside`, 214) go onto the side tanks under the barrier; at 25 one hunter keeps its
  own for the entrance add. The generic `misdirection on main tank` is held in phase 1: it sent a random add to
  the main tank and spent the cooldown.
- **Taunts**: only this encounter's, since all four entries carry taunt diminishing returns. On normal the swap
  taunt also takes her off the add tank, by a tank under 3 stacks: waiting for one free of stacks left her there
  16-23 s.
- **A stand walk stops once its stand ends**: reach melee shares its priority and waits it out, so tanks walked on
  1 s or more 165 times in 30 pulls, one 5.5 s with its fanatic loose.

### Phase 1 setup

- **Ranged and healers own spots behind her** on her platform (`platform hold`), held against the generic movers:
  with those free they spent 36-68% of the phase within 10 yd of the ring. Her combat reach is 6, so Auto Shot
  fails inside 13.8 yd of her and `enemy too close for spell` flees a caster inside 9.5: hunters stand 15 yd
  behind her on their own line. The walk goes straight to the spot, as `ValidateFloorPoint` from the bot clipped
  it at a torch post.
- **On the platform a bot walks back only when it has to** (431): its target, for a healer a tank, is out of reach
  or sight, or a hunter's target is inside Auto Shot's range. Walking back from 2.5 yd off its spot, 714 of 1,030 yd
  a pull changed nothing. Past x -630 or 13.5 yd to a side of its middle it always walks back.
- **Ranged leave her platform at the push hold** (431, replacing 212 for that part), for four spots a side on the
  room's floor, 15-20 yd from the middle, and shoot the last adds and her last mana from there: at the break they
  stood a median 10 yd from her, where the core turns her at 110%, and all 15 non-tanks her melee killed in the first
  10 s on `3d49bc45e` were ranged. All spots are 14 yd or more off her way to the middle. A target out of reach or
  sight of its spot frees the bot. Healers stay.
- **No opening positions**: the guides' lie inside her 23 yd aggro radius.
- **One Frost Trap** (`ldw.trap`) lies between the torch posts, laid whenever it is ready.
- **Lust** waits for phase 2 and her on a tank, at every size (Wowhead, VG).

The trap spot (-626.0, 2211.4, 51.79) and the kite anchors (-626.0, 2194.0, 51.26) and (-626.0, 2228.8, 51.0) come
from positions bots walked, the platform ring round (-641.5, 2211.4, 51.55) and the hunter line at x -650 too, not
from navprobe. The side stands (-626.0, 2206.0, 51.8) and (-626.0, 2216.5, 51.8) are navprobed: 3x3 grids at 1 yd
round each and round the trap spot settle at z 51.78-51.83, and every point sees her, the 12 ring slots and the 4
hunter slots.

The floor spots, casters (-613, 2197.13) and (-609, 2197.13), hunters (-603, 2197.13) and (-605.5, 2192.63), all
mirrored on y 2211.13, and the 25H waiting places (-598, 2199.13) and (-598, 2223.13) lie at z 49.5: players stood
within 1.5 yd of each 850 times or more on `3d49bc45e`.

### Deformed kite

- **Its tank kites it while casters kill it** (`ldw.kite`, 65, VG), her phase 1 tank too, as she never swings under
  the barrier. Face-tanked on a defensive, 55 of them killed 21 tanks and 22 melee.
- **From Dark Transformation's cast**: it can't be kicked, and the add swings as the Deformed the moment it ends: 7
  of 30 first tank deaths came 2.4-2.9 s after the cast began.
- **Hops start at its reach plus 6 yd and end 12 yd clear**, charges blocked: at plus 2 and 8 its swings landed up to
  8.2 yd off while both moved, and kiting tanks charged back 20 times.
- **Within 45 yd of the room's middle and off her platform**, else an escape leg: hops drifted into the back corners,
  where 5 of 7 first tank deaths it dealt came, and 100 of 471 ended among the ranged.
- **No cast that outlasts its run to the kite trigger**: a 2.5 s Holy Light kept a tank standing as it died.
- **Melee never take it, and everybody else leaves its reach from the cast** (65, 179), loose adds' tanks included: a
  kiting tank builds no threat, so melee pass its 110%. Tried: melee off it only while a tank holds it
  (`347e9b710`), tanks exempt from its reach (`eb505e4c1`, 8 of its 14 kills).
- **On a non-tank, a tank with its taunt ready taunts it**, ahead of every other loose add (179). Tried and rejected:
  taunt ping-pong between tanks, hunters' Distracting Shot.
- **Snared by ranged bots, stunned by Shadowfury and Intimidation** (213, 263, 273): its immunities (-204) cover root,
  not stun or snare, and its kiter hops past Hammer of Justice's 10 yd.

### Shade escape

- **Long legs away from the shade**, generic movers held for its whole life (66): with legs ending 16 yd off, `reach
  melee` walked victims back between them and 43 of 854 shades blasted, killing 38. A leg into a wall or past the
  shade is the losing case.
- **A chased victim starts no cast that outlasts the run, and the tick cuts one it is in** (`RequestSpellInterrupt`):
  a bot mid-cast runs no triggers, and 58 of 96 blasts caught a victim casting.
- **Blink and Disengage are held** near any hazard and while a shade chases: both leap off the bot's target, not the
  hazard.
- **Nitro Boosts only where the run decides a death** (114): heroic escapes, normal ones the blast would kill, the
  pickup walk past 20 yd.
- **A volley-slowed victim is freed first** by Hand of Freedom or a Magic dispel (`ldw.free`, 262), and within 9 yd of
  its unrooted shade uses its own escape (`ldw.escape`): a shade whose victim leaves its threat list despawns
  without a blast. The escape waits for the unroot, as 1342 of 2041 stood within 9 yd while rooted. Tanks never
  do: their adds would leave them. Lane may tune the 9 yd.
- **The others clear the victim only once the shade is unrooted and within 10 yd of it** (431): from the spawn on, 14
  bots left every rooted shade, 30% of all phase 2 yards. Its victim still runs from the spawn: raids whose victims
  start late lose several players to one blast.
- **Only a shade or its blast cuts a cast that pins a bot**; the other hazards only hurt. Any other dodge spot must
  see the bot's target, as one behind a torch post drops it (`invalid target`).

### Raid covers

- **Aura Mastery in turn on every volley, on Frost Resistance Aura, and Divine Sacrifice kept for shade blasts** (99,
  VG's sheet): on `f1cd37a61` volleys killed 59 in 15 of 30 pulls and blasts 38, and 4 of 8 Aura Masteries in a pull
  missed a volley. Both class nodes are held all fight.
- **No Divine Shield on her victim**: she drops an immune victim (`ShouldBeSuppressed`) and, untauntable on heroic,
  takes whoever has next-most threat.

### Takeover cooldowns

Tank damage cooldowns (`ldw.takeover`, 67) wait for the 10 s after she turns to that tank in phase 2: at the pull they
buy no threat when damage dealers break on her.

### Bolt kicks

- **Bolts and Blasts are kicked on a duty** (`ldw.kick`), not by whoever is on the adherent: with melee on fanatics
  nobody stood there, and 1468 of 1731 bolts landed while a kicker stood in reach of 1610.
- **A fixed interrupter per adherent spawn spot and a three-bot rotation with backups on her Frostbolt** (`ldw.spot`,
  `ldw.rota`, 100): with the dynamic duty alone Blast was kicked 0 of 29 times. The four spots hold every adherent
  of every wave.
- **On heroic a melee one takes a Reanimated Adherent** while its own casts nothing kickable (152): 0-4 of a pull's 2-9
  reanimated adds died within 20 s.
- **A shrouded Empowered Adherent gets the nearest free rogue or warrior** (`ldw.shroudkick`, 284), who walks to it and
  keeps the kick: the Shroud reflects spells, so only Kick, Pummel or Shield Bash land.
- **Class interrupts are held otherwise** (98 for the Curse of Torpor, which is decursed): her Shadow Bolt can't be
  kicked, and generic nodes spent 615 kicks on her before the first tank death.

### Vampiric Might

A purge duty (`ldw.purge`, VG: dispel it at once), since generic purges took 4-6 of 19-21 within 3 s. Every roster
design has all four classes that can.

### Tank defensives

Windows (57): a Deformed in melee (physical buttons only), a Cult or Deformed Fanatic held under 60% health, a
Frostbolt nobody can kick, and under 35%. None on her own swing or the Touch stacks: a steady hit of 11-28k every 2 s
is healed, and Touch costs threat, not health. Class buttons are held all fight, so no bare health trigger spends one.

### Fanatic control

- **Stuns in turn on every held Cult or Deformed Fanatic** (`ldw.stun`, 213, 263, 273).
- **Hand of Salvation on dealers at the cap** (`ldw.salv`, 214), and after the break on whoever is nearest its threat
  stop on her, from 90% of it, unless its own [threat drop](#push-and-open-holds) is ready (431).
- **Healers start on the tank holding the most fanatics** (user call).
- **Everybody but the tank steps out of every fanatic's Shadow Cleave cone** (`ldw.cleave`), at every size: standing
  behind one's own target covers only that one, and cleaves hit 396 melee, 121 ranged and 45 healers before the
  first tank death. The stand lets go once its bot is moved off it onto clear ground, and a Dominate Mind duty takes
  none: the walk back outranks reach heal, battle res and the duty's walk.
- **Only a cone due to cleave moves a bot** (431): from 12 s after the fanatic's first sighting, 7.5 s after its last
  cleave, and while one is queued, as it lands with the fanatic's next swing, a median 1.1 s and up to 11 s after the
  cast. The cast is heard in `Jobs/DeathwhisperScripts.cpp`. Stepping out of every cone, no cleave came for 768 of
  996 yd a pull. The spot walked to still clears every cone.

### Healer stand

Healers stay within 38 yd of every tank (`ldw.heal`, user call: within 40). Past `HealDistance` (38.5) the heal pick
adds 30 to a tank's health, so it drew no healer; a tank holding adds had none in 40 yd 10-22% of the time. The stand
ranks below the generic heal reach: one that strands a heal target fights it
([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md)).

### Trash

Dark Reckoning walks to a hazard-clear spot, not a fixed one: the old spot at the entrance was 106 yd from both priests,
against 56 yd in 8 s.

## Line of sight

Probed with navprobe `ring --los-from` and `los` on the room (floor Z 50.9 at the doors, 50.1 and 49.9
at the low and high door stands, 51.6-52.2 on her platform):

- Torch posts stand about 13.8 yd from her at the 45 and 315 degree bearings, near (-625.0, 2221.1) and
  (-625.0, 2201.7): a ray from her is clear to 13.5 yd and blocked from 14, and the slots behind them at 20
  and 30 yd are blind. Every other bearing is in sight out to 30 yd.
- Door spawn points (-619.3, 2154.5), (-598.9, 2155.0), (-619.4, 2268.5) and the entrance (-524.2, 2211.9)
  see her; (-578.7, 2154.2), (-578.7, 2269.9) and (-598.97, 2269.3) don't.
- Each door spawn point sits at the back of its own walled passage, about 14 yd deep, and sees no other
  door; no spot within 30 yd of a side's three spawn points sees all three. Over a 3x3 grid at 1 yd, a
  door stand sees its middle spawn point and each outer add once it walks 2-6 yd out, within 30 yd.
- The dodge sweeps for a spot that sees the bot's target ([Shade escape](#shade-escape)); a Dominate Mind caster
  walks until it sees its victim.
- Not checkable offline: gameobject collision (a door, the elevator).

## Cheats

Replaced: `ldw.cyclone` by the CC duty, `ldw.insignificance` by the normal-mode swap and the heroic
threat parity with redirects and the brake.

Record-only, `EnableICCBuffs` on heroic, from the definition's tick: `ldw.nothreat` (1% Threat on a
non-tank she holds) and `ldw.spitefulfury` (the main tank, while she is on someone else). The
raid-wide strip takes the 1% Threat off once her fight ends ([README.md](README.md#cheats)).

## Known gaps

- The brake holds spells and swings, not an auto attack already running (the push and open holds stop
  those). The breaking hit's maker keeps her threat, and DoTs, heal threat and spells in flight run on
  past the open hold. The push hold misses area damage cast from over 12 yd that lands on her, and DoTs
  and spells in flight land: on `50b75b0cb` 25H a hold drained her 0.31% mana a second in its first 5 s,
  0.15 the next 5, about 0.03-0.06 from 15 s. It holds once per pull, so a push that meets the next wave
  goes on.
- The 25H phase 2 door stand trusts the tick's wave count: a wave it missed puts the add tank on the
  wrong side.
- In 25H phase 2 a wave's adherents bolt a non-tank whenever the add tank keeps its taunt for fanatics.
- With no instant CC in the raid the follow-up is a Cyclone recast, leaving the victim free 1.5-2 s, and
  one Hammer of Justice (1 min) covers a single victim per round.
- A defensive per unkicked Frostbolt, and the next one each time a button ends under a Deformed Fanatic,
  spends long cooldowns; tank health is unmeasured.
- Darnavan is outside the kill order.
- On heroic the pickup tank takes her by threat alone, against a victim whose DoTs and spells in flight
  run on past the brake, and her swings land on top of its adds'.
- The fanatic cap and the fresh hold miss heal threat, pets, splash, DoTs already ticking and spells in
  flight: on `98994c87b` 49 of 110 25H fanatic losses went to a bot capped in the 6 s before. The fresh
  hold misses a fanatic that turned Deformed or Reanimated.
- A volley-slowed victim (4.9 yd/s) is slower than its shade: with no free paladin or priest in reach and
  no escape of its own, only a long leg or Nitro Boosts save it.
- Melee and tank stuns rarely reach a kited Deformed Fanatic: non-tank melee walk out 6 yd past its reach,
  and its kiter hops at about 11 yd, past Hammer of Justice's 10. Only Shadowfury and Intimidation reach
  it from range.
- Aura Mastery turns follow the Frost Resistance Aura election: a second Aura Mastery paladin never
  holds the aura, so its Aura Mastery never goes.
- A kited Deformed Fanatic turns from its tank, whose threat stops growing, onto a caster past the 90%
  cap on it or a melee that hit the fanatic before the cast, staying there until a tank's taunt: on
  `eb505e4c1` 25H it was on a non-tank 78 times, back on a tank in 59 (88 and 64 on `ab30657c7`).
- Melee can't close on an add beside a Deformed Fanatic, its kiting tank's others included: the hazard
  band holds their reach within its reach plus 8.5 yd.
- A melee spot interrupter leaves the fanatics to its adherent; a ranged one kicks only an adherent that
  walks into its reach.
- A melee bot whose target stands in another fanatic's cone, as in a pile on one tank, may find no spot
  in reach outside it (`blocked`) and keeps its place: on `42a171ef9` 25H, 254 of 395 bystander hits
  before the first tank death.
- A heal target out of the healer stand's reach draws a healer away, and the stand walks it back once
  that target is healed or in range.
- A bolt with no free kicker already in reach lands ([Bolt kicks](#bolt-kicks)), and a duty drops once
  its holder or the adherent walks out of reach: on `8a026e2a0` 2 unshrouded 25H Blasts landed so. A
  shroud kicker needs time to close on a Blast cast seconds after the shroud, and a shrouded Cult
  Adherent gets none.
- The splash hold misses cleaves, Maul, Revenge, Wandering Plague, pets, ground effects laid before it
  (Consecration, Death and Decay, traps, Blizzard, Flamestrike, the victim's own Magma Totem), channels
  begun before its window (Volley, Hurricane, Blizzard at 25N's first Mind at 0:30) and DoTs: on
  `490b0daf0` a dominated player died in 10 25N and 14 25H pulls (5 and 13 on `72e8bfe59`, 2 and 5 on
  `7f46b4b07`, 7 and 7 on `8a026e2a0`, 4 and 3 on `ba5375e96`), stunned victims too.

## Test runs

Scenario `icc-deathwhisper` ([raid test runs](../../systems/raid-test-runs.md)): Marrowgar set done, the
raid dropped on the stairs at (-540, 2211, 57.05), her room's Deathspeakers despawned, DC engages her on
the main tank, cutting her intro. Normal pulls run without the ICC zone buff; 25H pulls from `72e8bfe59` with
its 30% on every member and pet (plan decision 205), so earlier 25H figures are not like-for-like. Three
tanks and five healers at 25, two and two at 10; 25N and 25H first, the 10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design are
clean: a kill with at most 5 deaths. A size is polished only once every `--guide` line also passes in every pull it
applies to. 25N met the first on every build from `e01f91cf8` on but `f12edcb70`, whose hold fire met her berserk; every
size met it on `407177dd1`, and 25H missed it again on `9aed8c1b4`.
25H wiped all 30 pulls on `e01f91cf8` and on `eb505e4c1`, the last build without the zone buff (fanatic melee 14.7
deaths a pull, best 24%); with it 26 of 30 on `8a026e2a0` and 23 on `ba5375e96` were kills. The Deformed kite met
the polish loop's stuck rule on `852104884` (plan decision 179 waives it while each round's fix holds for its own
cause), a dominated player's death on `8a026e2a0`.

**Barrier.** Until mod-dungeon-scale's local commit `1092464`, its creature reset (`ResetCreatureIfNeeded`) zeroed any
mana not full, so her next hit ended phase 1 (41 of 60 pulls on `6e1e78f04`, at 0:17-0:33); figures before `42a171ef9`
carry that. Since then 25N breaks at a median 2:43-2:59 (3:53 on `f094c7a60`), and 25H with the zone buff at
3:03-3:46.

**On `3d49bc45e`** (431's first half, zone buff at 25H, 30 pulls a size) every pull is a clean kill: 25H at a median
6:38 (8:07 on `9aed8c1b4`), phase 2 219 s of it, 25N at 4:15, phase 2 96 s. 25H deaths fell to 74 in 30 pulls.

**Open**, ranked:

1. 25H phase 2 on `3d49bc45e`: the wave work and the threat stop set its length. Ranged stopped 10% of it; her
   melee killed 15 non-tanks within 10 s of the break and 10 later than 30 s after it, fanatics 12.
2. 25H push: `--guide` failed it in 11 of 30 (24 of 60 on `9aed8c1b4`), 1 into a wave under 10 s old (13).
3. 25H `--guide` besides, of 30: a dominated player's death in 5; reanimated adds, two tanks sharing her, shades and
   Deathchill Blast in 2 each; the add tank's stand and Bolt kicks in 1 each. 17 pulls failed a line.
4. Held Cult Fanatics spent a median 14.5-21% of their held time stunned at 25H, 26.5-30% at 25N, per
   design, on `ba5375e96` (16.5-20% and 25-34.5% on `8a026e2a0`).
5. Unchecked on a trace: every Dominate Mind free under 2 s, every Frostbolt with an interrupter (read
   `--defensives` beside any without one), no death to a pool, reanimated adds only on the right school;
   25H: `--brake` shows the holds, a Deformed Fanatic on a tank shows a `ldw.defensive` button.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `ldw.phase` | per bot | `1` while Mana Barrier holds, `2` after |
| `ldw.target` | per bot | The resolver's pick: an add kind, `boss`, `pickup` (her, for the pickup tank), `loose`, `threat` (a held Cult or Deformed Fanatic at risk) or `held` (a tank's add), `skull`, `entrance` and `misdirect` (the entrance and side Misdirection duties), `spot` (a melee spot interrupter's adherent), `risen` (its heroic Reanimated Adherent), `shroud` (a shroud kicker's adherent), `push` and `open` (nothing to take under the push or open hold), `hold` (her, fire held: `f12edcb70` only), `none` |
| `ldw.pickup` | raid | The [pickup tank](#add-pickup)'s guid, `0` none |
| `ldw.role` | per bot tank | Its [role](#add-pickup): `low`, `high`, `spare`, `boss`, `adds`, `any` |
| `ldw.door` | per tank | `front` (the spare), `front low` or `front high` while it holds a phase 1 front stand (through `490b0daf0` `front` for all three), in 25H phase 2 `low` or `high` waiting, `gather` and `pack` with [a wave](#phase-2-waves) (`low` and `high` through `72e8bfe59` also the side tanks' phase 1 corners), `none` |
| `ldw.release` | note | A tank's stand walk stopped once its stand ended |
| `ldw.kite` | per tank | `1` while a Deformed Fanatic is on it and it [kites](#deformed-kite); before `4ca8fd8c3` written about 2 s after the cast |
| `ldw.trap` | per hunter | `1` while it owes the [Frost Trap](#phase-1-setup) |
| `ldw.takeover` | per tank | `1` in its 10 s [takeover](#takeover-cooldowns) window |
| `ldw.spot` | bot → slot | Its [spot interrupter](#bolt-kicks) slot, 1-4 in the spot order |
| `ldw.rota` | bot → slot | Its Frostbolt rotation slot, 1-3, backups 4-6 |
| `ldw.nitro` | note | A Nitro Boosts use: `shade`, or `pickup` with its yards to her |
| `ldw.sacrifice` | note | A Divine Sacrifice on a shade blast |
| `ldw.center` | per tank | `1` while she is on it in phase 2 and it holds her at the room's middle |
| `ldw.push` | raid | `1` while the push hold stops damage on her |
| `ldw.rush` | raid | `1` from a push hold let go for her next wave until the break |
| `ldw.pushwave` | raid | `1` while the push hold waited on a wave due before a push could end (`7f46b4b07` only) |
| `ldw.pushstop` | note | Under the push hold, an attack on her stopped: the bot's own (`self`), its pet's (`pet`) or both (`both`) |
| `ldw.open` | raid | `1` while the [open hold](#push-and-open-holds) stops damage on her |
| `ldw.openstop` | note | As `ldw.pushstop`, under the open hold |
| `ldw.dmdue` | raid | `1` while area damage holds for her next Dominate Mind |
| `ldw.purge` | bot → add | The [Vampiric Might](#vampiric-might) duty; `0` released |
| `ldw.entrance` | add → tank | The bot tank an entrance add belongs to |
| `ldw.md` | hunter → tank | The Misdirection duty on an entrance add; `0` released |
| `ldw.mdside` | hunter → tank | The [side Misdirection](#add-pickup) duty onto a `low` or `high` tank, in 25H phase 2 the add tank; `0` released |
| `ldw.wavegroup` | per ranged | `1` while it shoots a [phase 2 wave](#phase-2-waves)'s adherents; `0` released |
| `ldw.wavehelp` | raid | `1` while everybody may take the wave's loose fanatics |
| `ldw.pack` | raid | `1` while the add tank stands out with its gathered fanatics |
| `ldw.taunt2` | note | A loose fanatic taken without the class taunt, by spell |
| `ldw.drop` | note | A [threat drop](#push-and-open-holds) on her, by spell |
| `ldw.share` | add → tank | The tank owning a loose Cult Fanatic under the [fanatic share](#add-pickup); dropped silently |
| `ldw.stun` | bot → add | The [stun rotation](#fanatic-control) duty; `0` released |
| `ldw.snare` | bot → add | The [snare](#deformed-kite) duty on a Deformed Fanatic chasing its kiter; `0` released |
| `ldw.free` | bot → victim | The [freedom](#shade-escape) duty on a volley-slowed shade victim; `0` released |
| `ldw.escape` | note | A shade victim's own escape, by spell: `divine shield`, `ice block`, `feign death`, `vanish` |
| `ldw.salv` | paladin → dealer | The Hand of Salvation duty; `0` released |
| `ldw.capswap` | note | A melee bot left a fanatic it is capped on: `swap` onto its pick, `stop` with none |
| `ldw.cc` | caster → victim | The CC duty; `0` released |
| `ldw.splashstop` | note | A bot's [splash stop](#dominate-mind) near a dominated player: `blade flurry`, `magma totem` |
| `ldw.interrupter` | per bot | `1` for the bot elected to kick a Frostbolt |
| `ldw.kick` | bot → adherent | The [bolt kick](#bolt-kicks) duty, Blasts included; `0` released |
| `ldw.shroudkick` | bot → adherent | The [shroud kicker](#bolt-kicks) duty; `0` released |
| `ldw.dodge` | per bot | The hazard walked out of: `dnd`, `martyrdom`, `shade`, `blast`, `deformed`, `none` |
| `ldw.castbreak` | note | A cast the tick broke: `shade` for a shade's victim, `deformed` for a Deformed Fanatic's non-tank victim |
| `ldw.cleave` | per non-tank bot | Its Shadow Cleave stand: `walk`, `parked`, `blocked` (no clear spot), `clear` (in no cone due to cleave; through `9aed8c1b4` out of every cone), `duty` (on a Dominate Mind duty) |
| `ldw.heal` | per bot healer | Its [healer stand](#healer-stand): `in` (within 38 yd of every tank), `walk`, `blocked`, `yield` |
| `ldw.defensive` | per tank | The ladder's answer while a window is open: a cast name, `covered`, `none`; an unchanged answer is not written again |
| `ldw.brake` | per damage dealer | `1` while it holds fire on her |
| `ldw.addcap` | per damage dealer | `1` while its pick skipped a capped fanatic |
| `ldw.fresh` | per damage dealer | `1` while its pick skipped a Cult Fanatic under the fresh hold |
| `ldw.humancall` | note | A call to a human tank, with the spell named |

Cheat keys: `ldw.nothreat`, `ldw.spitefulfury`. `tools/botobs/bosses/lady_deathwhisper.py --help` says what each
flag prints; `--guide` holds each tactic against its threshold, read off positions, casts and auras, so an older
trace reads too; `--backouts` gives a pull's share of the number each change of decision 431 is backed out on. A
trace records no aura on a creature: `--control` estimates stuns from their casts.
