# Lady Deathwhisper

Boss id 1, slug `lady-deathwhisper`, prefix `ldw.`. Code: stem `Deathwhisper`
(`src/Ai/Raid/ICC/Deathwhisper/`); nodes `icc lady deathwhisper` shade escape, shade free, dodge, blast
cover, volley cover, defensive, bolt kick, cap swap, push stop, splash stop, cleave, kite, frostbolt,
dominate mind, purge, salvation, taunt, stun, snare, pickup nitro, takeover, heal first, redirect, target,
frost trap, door, center, healer, platform, and the trash's `icc dark reckoning`.
Raid conventions: [README.md](README.md). Core: `boss_lady_deathwhisper.cpp`; Dark Reckoning is the
Deathspeaker High Priest's SmartAI. Her adds, shades and Death and Decay pools within 120 yd (the entrance
spawn is 111 yd from her) come from the tick's scan, every 200 ms; a scan over 1 s old reads as missing.

## Mechanics

Ids are 10N/25N/10H/25H where they differ (`spelldifficulty` rows 2121-2125, 2133, 2185-2188, 2250 and
802, CSV only; the world DB table holds none of them); the Spell constructor remaps a cast, so the code matches
the base id through `GetSpellIdForDifficulty`. `GetEntry` reports the 10N entry on every difficulty.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Mana Barrier 70842 | Phase 1: each second heals her missing health out of her mana (25H: 13.99M base, 18.2M at the test runs' 1.3 scale). Phase 2 on the first hit at least her remaining mana: barrier off, every threat wiped, she moves and melees | Burn the mana, end phase 1 just after a wave dies | `ldw.phase` reads the aura. On heroic, ranged damage dealers drain it through the waves while melee kill the adds (kill order below). **Push hold** (`ldw.push`), every difficulty: from 5% mana while an add is up in combat or the tank due as [pickup tank](#add-pickup) stands over 13 yd from her, nobody hits her, area damage within 12 yd of her included, until neither holds, once per pull, for at most one wave interval (60 s normal, 45 s heroic). No generic target picker runs under it, and a bot's swing, shot, wand or channel on her stops, its pets going to its pick or stopping (`ldw.pushstop`) |
| Shadow Bolt 71254 | Phase 1, every 2.1 s on a random player, 2 s cast, no interrupt (InterruptFlags 0) | Heal | Generic; [class interrupts held](#bolt-kicks) |
| Death and Decay 71001/72108/72109/72110 | Dynobject, 8 yd plus the player's 1.5 yd reach, 10 s; from 10 s, then every 22-30 s under a random player | Step out; melee spread round her | One dodge covers her hazards (pools, shades, blasts, a [Deformed Fanatic](#deformed-kite)), so no two forced walks fight: a spot 12.5 yd from every pool, nearest the bot's target, or just past the reach when overlapping pools leave nothing that clear; generic movers, Blink and Disengage held inside that band, `avoid aoe` blocked while she fights (it steps 5 yd at most and its flees lock out the dodge), and a melee bot whose target stands in a pool waits |
| Dominate Mind 71289 | From 30 s, every 40-45 s: none/1/1/3 players within 150 yd, never her victim or an add's; 12 s, +200% damage, +500% healing | Cyclone at once, any CC will do; stop cleaving | CC duty, one bot per victim (`ldw.cc`), see [Dominate Mind](#dominate-mind) |
| Adds | Phase 1 waves from 5 s, then 60 s (normal) or 45 s (heroic): 10-man 3 from one door, alternating; 25-man both doors, always fanatic-adherent-fanatic at the low and adherent-fanatic-adherent at the high, plus one at the entrance. Heroic phase 2 every 45 s: 25H 3 from one door, 10H 1 at the entrance. Each goes for a random player | A tank per side, a third takes her in phase 2; kill by immunity, melee on adherents, casters on fanatics | Phase 1: each bot tank owns one side by her y, the main tank the lower (east) one, the spare a share of the fanatics; all hold their adds at the front stand in front of her and taunt their own adds a non-tank holds; hunters Misdirect the entrance add and the side tanks' fanatics ([Add pickup](#add-pickup)). Phase 2: the [add tank](#add-pickup) (else the tanks she isn't on, the pickup tank aside) takes any loose add. DPS kill order below |
| Dark Empowerment 70901, Dark Transformation 70900 | Phase 1 only (the event is phase-bound): a random cultist every 18-25 s from 20-30 s, or Dark Martyrdom instead. Empowered Adherent: Deathchill Blast 70906 10 yd, a kickable 2 s cast (Dark Empowerment's mask 1794 grants no immunity). Dark Transformation: a 2.5 s cast, not interruptible, the fanatic turning Deformed at its end. Deformed Fanatic: damage x3 (entry 38135 modifier 76.2 against 25.4) plus a +99% aura, 4 yd/s against 8; its immunities (-204) add fear and polymorph to the Cult ones, not stun or snare | Bounce the Deformed one between tanks and hunters; no face-tank without a major defensive. Kick the Blast | Kill order below; heroic phase 1 casters take a Deformed Fanatic off her. The Blast on the [kick duty](#bolt-kicks). Deformed, or transforming, on a bot tank: [kited](#deformed-kite), the Deformed snared and [stunned](#fanatic-control); in its melee, a [defensive window](#tank-defensives) |
| Dark Martyrdom 70903 (adherent), 71236 (fanatic) | 4 s cast, then 15 yd, 12k (25k heroic); back 6 s later as Reanimated: adherent takes no magic damage (71234; a spell kick still lands), fanatic no physical (71235). Reanimated and Empowered adds have damage modifier 7.5, so they swing for about a tenth of a Cult add; Shadow Cleave stays full | Move away; right school on each | Hazard of 15 yd (17.5 clear) while it casts; the kill order skips what the bot's school can't hurt |
| Shroud of the Occult 70768 | Adherent: 50k absorb, reflects spells, so a spell kick bounces; a physical kick still interrupts (47 of 48 bolts on `b377e9b0b`) | Break it with physical damage | Casters skip a shrouded adherent; only a physical kick is tried on it; a shrouded Empowered one draws a [shroud kicker](#bolt-kicks) |
| Necrotic Strike 70659 (72490-72492) | Fanatic on its victim, every 11-13 s from 10-12 s: 70% of a swing and a heal absorb of 9k/14k/14k/20k | | Generic |
| Shadow Cleave 70670 (72006, 72493, 72494) | Fanatic, first 14-16 s then every 9.5-11 s: frontal cone, 8 yd, 14-21k; 60 degrees on 10N (`spell_cone`), 104 on the rest | Tanks face fanatics away; melee behind | Generic tank facing. A non-tank bot within 1 yd of a fanatic's cone (aimed at the fanatic's victim: 8 yd plus the bot's combat reach, 104 degrees, all round within 2.5 yd) walks to the nearest spot 2 yd clear of every cone and of her hazards, melee in reach of their target, the rest within 10 yd and no farther from theirs. There only attacks, reach and the dodges move it, until its target changes, a melee target moves 2 yd, a cone comes within 1 yd of the spot, a ranged bot has no fanatic within 6 yd of its cone, or, once there, it is moved 2.5 yd off onto ground clear of every cone. A bot on a Dominate Mind duty takes no stand (`ldw.cleave`) |
| Vampiric Might 70674 | Fanatic every 20-27 s on a timer (the Tavern guide says at 25% health): +25% damage, heals 300% of what it deals; a stealable Magic buff | Purge or Spellsteal at once | [Purge duty](#vampiric-might) |
| Frost Fever 67767 (67932-67934) | Adherent, 9-13 s from 10-12 s, its victim: disease DoT and -15% attack speed | | Generic |
| Curse of Torpor 71237 | Adherent, random player, 14-16 s then 9-13 s: +15 s cooldowns, 15 s curse | Decurse at once | Generic: a druid's Remove Curse (57) and a mage's (40); [class interrupts held](#bolt-kicks) |
| Deathchill Bolt 70594 (72005, 72488, 72489) | Adherent, 2 s cast on its victim, then every 9-13 s | Interrupt | Kick duty (`ldw.kick`), see [Bolt kicks](#bolt-kicks) |
| Frostbolt 71420/72007/72501/72502 | Phase 2, on her victim from 10-12 s, every 12 s; 2 s cast, 41-62k | Interrupt every one | The [Frostbolt rotation](#bolt-kicks)'s bot with a kick in reach and castable in its form (`ldw.interrupter`); she is immune to silence. Unkicked, a [defensive window](#tank-defensives) |
| Frostbolt Volley 72905 (72906-72908) | Phase 2, raid-wide every 13-15 s from 19-21 s, instant, frost, 30% slow for 4 s | Aura Mastery on Frost Resistance Aura, in turn | From the break a paladin holds Frost Resistance Aura, the Aura Mastery one when it can (`icc.aura`). Each volley is due 20 s after the break, then 14 s after the last one seen (the slow on a member), and gets the [Aura Mastery turn](#raid-covers), else the raid cover planner (`icc.cover`, offered from 3 s before to 1 s after) minus Divine Sacrifice; its class cooldown nodes are held from the lead-in |
| Touch of Insignificance 71204 | Phase 2, on her victim every 6-9 s from 6-9 s: -20% threat a stack, 5 stacks, 30 s. Heroic: no taunt or attack-me all fight (`creature_immunities` -287) | Normal: the second tank taunts. Heroic, no taunt: two tanks keep level on threat, Misdirection and Tricks on the tank, Divine Shield drops the stacks | Normal: when she holds a non-tank, the add tank, or another tank at 3 stacks, a tank with its taunt ready within 30 yd taunts, the add tank excluded, fewest stacks first, then lowest guid: off a tank at 3 stacks only one free of stacks, off the add tank one under 3. Stacks last 30 s, so each later swap waits for the taunter's stacks to fade and lands at 4-5. Heroic: every tank she isn't on, the add tank excluded, keeps hitting her; hunters and rogues redirect onto her tank, or the [pickup tank](#add-pickup) while she is on none. Every difficulty: a damage dealer holds fire on her, area damage within 12 yd of her included, from 90% of the top tank's threat until it falls under 80%, and under the [open hold](#add-pickup) (`ldw.brake`) |
| Vengeful Shade 38222 | Phase 2 every 12 s from 12-15 s, near 1/2/1/3 non-tanks (10N/25N/10H/25H). Summoned for 7 s (spell 71426), rooted 2 s, then chases the player nearest its spawn at 5.25 yd/s for 5 s (26 yd); not attackable or selectable, so no player spell reaches it. It despawns without a blast once its victim is not its target after the root: death, Dominate Mind, Feign Death, Vanish, or immunity to its melee (Divine Shield, Ice Block, Hand of Protection). Its first swing casts Vengeful Blast: 71544/72010 on that player, 72011 15 yd, 72012 20 yd round it. It blasts only on reaching that player: 71494 procs on the shade's own melee auto attack (aura 42, `ProcTypeMask` 4), which hits only its victim | Run, Nitro Boosts; never let one touch | [Shade escape](#shade-escape). While chased the victim starts no cast-time spell outlasting the shade's walk to 15 yd at its live speed, and holds no Dominate Mind duty. Heroic: everyone else clears the victim by the blast plus 2.5 once the shade is within 10 yd of it, its cast broken too; a [Divine Sacrifice](#raid-covers) answers the blast |
| Berserk | 10 min | | |
| Dark Reckoning 69483 | Trash, the High Priest: from 5-10 s, every 10-15 s on a random player; 8 s later 15k to everyone within 15 yd of it | | Between pulls too, within 70 yd of her spawn, where both priests stand. A marked non-tank bot walks 17.5 yd clear of every member; the rest clear a marked tank, which keeps the priest where he is, or a player, who decides for himself |
| Darnavan 38472/38485 | The weekly quest's first add of wave 1 (Deprogramming): Bladestorm, Charge, Intimidating Shout, Mortal Strike, Shattering Throw, Sunder Armor. Killing him fails the quest | | Not in the kill order; whoever he hits fights him with the generic nodes |

### Dominate Mind

- **First CC:** Cyclone, Hammer of Justice, Hex, Polymorph, Repentance, Fear, Blind, each only if
  castable, then the nearest; the first two don't break on damage, the rest do. A druid in cat form or
  Tree of Life (a shaman in Ghost Wolf) drops the form and casts, ranked just behind a caster who needn't
  shift; no other form can be left (`RemoveShapeshift` ends none, Metamorphosis included). Tanks hold no
  duty.
- **Follow-up:** a victim that already had a control aura takes an instant CC first (Hammer of Justice,
  Repentance, Blind). Cyclone makes its target immune to every cast, so a second Cyclone starts only at
  the fade and leaves the victim free for its 1.5 s cast; an instant spell lands the tick after.
- **Early duty:** in the last second of a Cyclone the duty goes out, and the caster walks into range and
  sight but casts only once the Cyclone is gone. A duty landing nothing in 4 s passes to another caster.
- **Splash hold:** area damage, Starfall, Hammer of the Righteous, Avenger's Shield, Living Bomb, Blade
  Flurry and Magma Totem included, is held while a victim is within 15 yd of the bot's target or of the
  bot (Starfall 35, its stars' reach), unless the victim's Cyclone outlasts the cast plus the area's life
  (channel, ground effect, summon or DoT) plus 0.5 s; and on every difficulty but 10N from 1 s before her
  next Dominate Mind is due to 2.5 s after (`ldw.dmdue`): 30 s after the pull, then 40-45 s after the
  last one landed.
- **Splash stop** (`ldw.splashstop`, `ACTION_RAID + 7.15`): an undominated bot within 8 yd of a victim
  with at most 1 s of Cyclone left cancels its Blade Flurry; a shaman whose own Magma Totem stands within
  10.5 yd of one pulls it.
- A holder mid-cast at the fade waits out that cast: a bot mid-cast runs no triggers.
- No bot picks a victim: the generic `attack enemy player` is blocked all fight. So is the generic
  `polymorph`: it targets only creatures, here her adds, which it confuses for about 0.5 s; the duty
  casts its own.

Kill order of the DPS resolver, after a player's skull, each school's only kill first:

- physical (melee, hunters): Reanimated Adherent, Empowered Adherent, Cult Adherent, Deformed Fanatic,
  Cult Fanatic, then her;
- melee while the barrier holds, every difficulty: Reanimated Adherent, Cult Fanatic, Empowered Adherent,
  Cult Adherent, then her;
- magic (casters): Reanimated Fanatic, Deformed Fanatic, Cult Fanatic, Empowered Adherent, Cult
  Adherent (neither shrouded), then her.

Melee never take a Deformed Fanatic or one casting Dark Transformation: it is [kited](#deformed-kite).

On heroic, in phase 1 ranged damage dealers (casters, hunters) take her, a caster only a Reanimated or
Deformed Fanatic off her, a hunter only a Reanimated Adherent; under the push hold they take the adds by
the kill order. Within a tier the bot keeps its current target, else the lowest health, then guid. Under
the push hold a bot with no add to take has no pick (`push`). The tank pick ([Add pickup](#add-pickup))
ends on her too, so the targeting rule covers the whole fight.

**Fanatic cap** (`ldw.addcap`): a damage dealer skips a Cult or Deformed Fanatic a tank holds from 90%
of that tank's threat on it, and takes it back under 80%, so the pick falls through the tiers, to her at
worst. From 90%, damage aimed at it holds, under a player's skull too. Area damage holds while such a
fanatic within 12 yd of the bot or its target has the bot 10 points under its pull (110% in its melee
reach, 130% outside): from 100% of the tank's threat in reach, 120% outside, so the stack at the [front
stand](#add-pickup) still takes area damage. A melee bot whose swing stays on a fanatic it is capped on
drops it for its pick, else stops (`ldw.capswap` `swap`, `stop`).

**Fresh hold** (`ldw.fresh`): while a tank other than hers lives, a damage dealer skips a Cult Fanatic no
tank has held yet, for up to 10 s from its first sighting, aimed damage and swings held as under the cap;
a hunter Misdirecting it still shoots it.

### Add pickup

- **Roles** (`ldw.role`) by the bot tanks' order (main tank, then guid; dead and dominated ones out).
  Phase 1, two or more: `low`, `high` (the door sides), a third `spare`. Phase 2, three or more: the
  first and third `boss`, the second `adds`. Otherwise `any`, which keeps the rules below as they read
  without roles: 10-man, or a 25-man tank down.
- **Tank pick:** in phase 2 her while she is on that tank, it is the pickup tank (`pickup`) or a `boss`
  tank; else a loose add of its own (phase 1 its entrance add, its fanatic share, else its side's; phase 2
  any) within taunt
  range while its class taunt is ready, a [Deformed one on a non-tank](#deformed-kite) first, then fanatics
  (Cult, Deformed, Reanimated), then the nearest;
  else a held Cult or Deformed Fanatic whose top threat outside the tanks reached 95% of its own
  (`threat`), the current one kept unless another's ratio is 0.1 higher; else the nearest loose add,
  fanatics first, a Deformed one on a non-tank only with the taunt ready; else a held add, the current
  one first; else her, none under the push hold. An add on a `boss` tank counts as loose.
- **Pickup tank** (`ldw.pickup`), phase 2 while she is on no tank (the threat reset at the break, a lost
  tank): the third bot tank, which spent phase 1 on her; with two, the one with the fewest adds on it,
  the nearer to her on a tie. Kept until she is on a tank or it dies or is dominated. Its adds walk with
  it; hunters and rogues redirect onto it. On normal the walk in brings it into the swap taunt's 30 yd.
  Over 20 yd from her it uses Nitro Boosts (`ldw.nitro` `pickup <yd>`).
- **Open hold** (`ldw.open`), phase 2, every difficulty, while a tank lives: with her on no tank, for up
  to 5 s from the break or from her leaving a tank, and for her first 3 s on a tank she reached from no
  tank or the barrier, every bot damage dealer holds fire on her as under the push hold (`ldw.brake` `1`;
  stops logged as `ldw.openstop`), one with no add to take reading `open`.
- **Center** (`ldw.center`), phase 2, every difficulty: the bot tank she is on walks her to the room's
  middle (-598.0, 2211.13, 50.01), halfway between the door stands, and holds there while she stays on
  it, moved only by the walk, the dodges and a battle res. It walks from over 5 yd off, on a straight path
  clear of every hazard's dodge trigger.
- **Front stand** (`ldw.door`): in phase 1 every bot tank whose pick is none, her or an add already on it
  holds its stand between the torch posts in front of her: the `spare` the [Frost Trap](#phase-1-setup)
  spot (`front`), `low` (-626.0, 2206.0, 51.8) (`front low`), `high` (-626.0, 2216.5, 51.8) (`front
  high`), so cleaves and area damage hit its adds and her together; a loose add it picks draws it off.
  **Door
  stand**, 25H phase 2: the `adds` tank, she not on it, waits 24 yd in front of the next wave's middle
  door, low (-598.0, 2179.0) or high (-598.0, 2243.26), in sight of all three of that side's adds ([Line of
  sight](#line-of-sight)): the core's wave counter alternates sides from the first phase 1 wave, so the
  tick counts waves (adds first seen over 3 s apart) and the stand is low on an even count. While it holds
  either stand, only the stand, the [kite](#deformed-kite), the dodges and a battle res move it; at the
  door it keeps her as target. It walks to the stand only on a straight path clear of every hazard's dodge
  trigger, or it walks back into what it dodged. A walk still under way when the stand ends is stopped
  (`ldw.release`), since reach melee shares its priority and waits it out. With one bot tank (the other a
  human, dead or dominated) that tank owns both sides and takes no stand; the `spare` owns no side.
- **Fanatic share** (`ldw.share`, add → tank), phase 1 with three bot tanks: each loose Cult Fanatic not
  from the entrance belongs to the spare while its fanatics (held, plus loose ones it owns) are fewer than
  its side tank's, else to the side tank; kept until the add dies or the owner leaves the tank order.
- **Entrance add** (25-man phase 1, 10H phase 2), told by its summon home: it belongs to the bot tank
  with the fewest other adds on it when first seen, the nearer on a tie, her tank excluded in phase 2,
  re-picked the same way when that tank dies, is dominated or becomes her tank (`ldw.entrance`). In
  phase 1 that tank, not the side rule, picks it up.
- **Misdirection duty** (`ldw.md`), only on an entrance add no tank has held yet: the bot hunter nearest
  it with Misdirection ready and no shade on it. It targets the add (`ldw.target` `entrance`), stops an
  Auto Shot on anything else, casts Misdirection on the add's tank, then shoots the add, Steady Shot while
  the proc runs. A shade on it ends the duty; else it holds while Misdirection is primed or its proc runs,
  held add or not, and ends once the add is held, Misdirection is spent, or 5 s pass uncast (another
  hunter takes it). The duty outranks the phase 2 redirect onto her tank or the pickup tank.
- **Side Misdirection** (`ldw.mdside`, hunter → tank), while the barrier holds: each bot hunter with
  Misdirection ready, no duty and no shade takes the Cult or Deformed Fanatic on a `low` or `high` tank
  with the highest top non-tank threat against that tank's, within 35 yd and in sight, not capped on it
  and no other duty's add. It targets the add (`ldw.target` `misdirect`), casts Misdirection on the tank
  and shoots. Kept while Misdirection is primed or its proc runs, else up to 5 s with it ready, ending
  with the add, the barrier or either player. At 25 the lowest-guid hunter knowing Misdirection takes no
  side duty, keeping its cooldown for the entrance add, whose duty skips side duty holders.
- **Misdirection reserve:** phase 1 holds the generic `misdirection on main tank`, so the duties find the
  cooldown ready.

### Phase 1 setup

Every difficulty, while the barrier holds, besides the [front stand](#add-pickup):

- **Platform:** each ranged or healer bot owns a spot behind her: casters and healers on a 3.5 yd ring
  round (-641.5, 2211.4, 51.55), 30 degrees apart by guid; hunters on a line at x -650, 3 yd apart by
  guid (y 2206.9-2215.9), 15 yd or more from her. It owns it while the barrier holds and, for a damage
  dealer, it has no target or one in reach of the spot (30 yd, a hunter 35: its shot range), for a
  healer, every tank is within 35 yd of it; a shade, a Misdirection duty or the trap walk ends that.
  While it owns the spot (`platform hold`) only this boss's movers, attacks, reach heal and battle res
  move it, and Blink and Disengage wait. Past 2.5 yd off it walks back on a path clear of hazards
  (`ACTION_MOVE + 6`), yielding to the [healer stand](#healer-stand). Outside the push hold, a damage
  dealer owning a spot picks only adds in that reach and in sight of it, else her.
- **Frost Trap** (`ldw.trap`): the lowest-guid bot hunter with Frost Trap, no Misdirection duty and no
  shade walks to (-626.0, 2211.4, 51.79), between the torch posts in front of her, and lays it whenever it
  is off cooldown.

The trap spot and the kite anchors, the old corner stands at (-626.0, 2194.0, 51.26) and (-626.0, 2228.8,
51.0), come from positions bots walked on `f1cd37a61` (platform floor z 51.0-51.9),
the platform ring and hunter line from those on `f094c7a60` (z 51.5 from x -652 to -634, y 2198-2225),
not from navprobe. The front side stands are navprobed: 3x3 grids at 1 yd round each and round the trap
spot settle on the floor at z 51.78-51.83, and every point sees her, the 12 ring slots and the 4 hunter
slots (static collision).

### Deformed kite

`ldw.kite`, every difficulty, written by the kite trigger: a bot tank a Deformed Fanatic, or a Cult
Fanatic casting Dark Transformation, is on, she not on it after the barrier (under it she never swings),
never walks to the add, and its charges (Charge, Intercept, Feral Charge) are blocked. Once the add is
within its melee reach plus 6 yd, the tank hops to the nearest spot within 20 yd clear of that reach plus
12 yd and of her hazards, within 45 yd of the room's middle and off her platform (x -625 or less, y
2198-2225), on a path not crossing the reach, nearest its side's [kite anchor](#phase-1-setup) (the spare
the nearer one, other tanks where they stand); with none, it runs a
[shade escape](#shade-escape) leg away from the add, ending that reach plus 12 yd clear. That clearance
is a hazard of its own to the tank: its dodges end outside it, and the hazard band holds its generic
movers inside it. Kiting, it starts no cast-time spell outlasting the add's walk to that reach plus 6 yd
at its live speed (`icc lady deathwhisper kite cast hold`). Casters kill it by the kill order, melee never
take it. The stand walk waits while it kites (`ACTION_RAID + 6.8`).

From the cast it is a [dodge](#mechanics) hazard (`ldw.dodge` `deformed`) to every bot but its kiting
tank, and after the barrier her tank and the pickup: within its melee reach plus 6 yd, its victim within
reach plus 12, the bot walks 2.5 yd past that, the tick breaking a non-tank victim's cast there
(`ldw.castbreak` `deformed`). On a non-tank, it belongs to the nearest bot tank within 30 yd with its class
taunt ready that takes adds (not her tank, the pickup or a `boss` tank), one kiting no Deformed first;
that tank taunts it from any side, ahead of every other loose add, and the other tanks leave it. With no
such tank the [tank pick](#add-pickup)'s side rule holds, the add first of its loose ones.

**Snare** (`ldw.snare`, bot → add), from the tick every 200 ms: each Deformed Fanatic chasing a bot tank,
with no slow over 1 s left and no duty, goes to a free ranged non-healer bot, by spell, then the nearest:
Concussive Shot, Curse of Exhaustion, Frost Shock, Mind Flay, Frostbolt, payable, in range and sight, the
add not immune. Free: undominated, mid-cast in nothing, no shade, under 80% of the kiter's threat on the
add, holding no other duty. The duty ends once a slow is on, the add or its holder is lost, or after 2 s
uncast. The cast is `ACTION_RAID + 3.8`. The [stun rotation](#fanatic-control) takes it too.

### Shade escape

Every difficulty. Once its shade is within 15 yd, the tick breaks any cast the victim is in
(`ldw.castbreak`, checked every 100 ms), and the victim runs a leg of 28 yd, else 20, else 13, at one of
13 bearings across the half-circle away from the nearest shade, clipped to the floor, within the room and
at least 10 yd long. Its path keeps 8 yd from every shade on it (its current distance if nearer) and
crosses no other hazard's trigger, its end none of their clears. The leg ending farthest from the nearest
of them wins, less half a yard per yard past 35 yd from the room's middle, so open floor beats a wall. A
leg under way is kept while its end stays 15 yd off each with the path clear. With no leg, the nearest
spot 24 yd clear on a path passing the shade at 6 yd; there is no fallback past the shade. Generic movers,
Blink and Disengage stay held for the shade's whole life, not only near it. A stunned shade, blasted and
0.5 s from its despawn, is no hazard.

**Freedom** (`ldw.free`, bot → victim), from the tick every 100 ms: each unstunned shade's victim carrying
the Frostbolt Volley slow goes to a free bot paladin or priest, the victim itself first, then non-tanks,
then by Hand of Freedom, Cleanse, Dispel Magic, then the nearest, with the spell ready, payable, in range
and sight. Free: undominated, mid-cast in nothing, no shade but the victim's own, holding no other duty.
The duty ends with the slow, the shade or its holder, or after 1.5 s uncast. The cast
(`ACTION_EMERGENCY + 6.5`) outranks the dodge.

**Own escape** (`ldw.escape`, `ACTION_EMERGENCY + 7`): a non-tank bot whose shade, unrooted and
unstunned, is within 9 yd casts Divine Shield (no Forbearance), Ice Block (no Hypothermia), Feign Death
or Vanish, so the shade despawns. Tanks never do: their adds would leave them. The tick cancels such an
Ice Block once no live shade has the mage as victim.

**Nitro Boosts** go on a leg of 10 yd or more only where the blast decides a death: heroic always, normal
while the victim's health is at most the blast's maximum (`ldw.nitro` `shade`). Bots use them nowhere else
in this fight but the [pickup](#add-pickup).

### Raid covers

The class nodes for Aura Mastery and Divine Sacrifice are held all fight, so neither goes off-window.

- **Aura Mastery turn:** from 1.5 s before a volley to 1 s after, the lowest-guid bot paladin with Aura
  Mastery ready, payable and its own Frost Resistance Aura up casts it.
- **Divine Sacrifice turn** (`ldw.sacrifice` note): once a shade, its root over and not stunned (the
  core stuns a shade for the 0.5 s between its blast and its despawn), is within 10 yd of its
  victim (on `f1cd37a61` 593 of 852 25H shades spawned that close, before the victim's run) and the blast
  would hit 3 or more (heroic: members within its radius of the victim) or kill the victim (health at most
  the blast's maximum), the lowest-guid bot paladin with Divine Guardian, Divine Sacrifice ready, 50% health
  or more and within 30 yd of the victim casts it; Divine Sacrifice comes off once Divine Guardian is up.

### Takeover cooldowns

`ldw.takeover`, every difficulty: Avenging Wrath, Berserk, Dancing Rune Weapon, Berserking and Blood Fury
are held off bot tanks all fight but the 10 s after she, in phase 2, turns to that tank; then the first
castable one goes out (`ACTION_RAID + 3.5`), Dancing Rune Weapon on her.

### Bolt kicks

`ldw.kick`, every difficulty, both phases, from the tick every 100 ms:

- Each Cult or Reanimated Adherent casting a Deathchill Bolt, or Empowered Adherent casting a Deathchill
  Blast, with no duty on it, lowest guid first, goes to its spot interrupter when that one is free with a
  kick ready in reach, else to the lowest-guid free bot with one: Kick, Pummel, Shield Bash, Mind Freeze,
  Counterspell or Wind Shear, castable in its form, and only the first three on a shrouded one.
- Free: alive, undominated, mid-cast in nothing, holding no kick, CC or shroud duty. Once the barrier is
  down the lowest-guid pick skips the Frostbolt rotation; a spot interrupter in it still takes its own
  spot's. A shrouded Empowered Adherent's shroud kicker in reach takes its Blast first.
- The duty ends with the cast, or once its holder dies, is dominated or loses the kick. The kick
  (`ACTION_RAID + 7.5`) outranks the cleave stand.
- **Shroud kicker** (`ldw.shroudkick`, decision 284): each live Empowered Adherent carrying Shroud of the
  Occult goes to the nearest free bot rogue or warrior, no tank, with Kick, Pummel or Shield Bash castable
  in its form and gear, no other duty or shade near. It targets the adherent (`ldw.target` `shroud`,
  ahead of its spot and fanatic picks), which walks it into reach, and takes no other kick, Frostbolt
  or stun. Kept while the adherent stays shrouded or casts the Blast and its holder lives undominated,
  no shade near.

Both lists are re-dealt every second from the bot damage dealers knowing a kick, slots kept while their
holders stay eligible:

- **Spot interrupters** (`ldw.spot`, slots 1-4), both phases: one per adherent spawn spot of the core, low
  middle (-598.9, 2155.0), high outer (-619.4, 2268.5) and (-578.7, 2269.9), entrance (-524.2, 2211.9),
  which hold every adherent of every wave and difficulty (an add's spot is its summon home within 3 yd).
  Physical kickers first, then ranged spell kickers, then melee ones, by guid. A melee holder targets its
  spot's live adherent (`ldw.target` `spot`), the only walk to an adherent but the shroud kicker's. On
  heroic, while that adherent casts nothing kickable and isn't Reanimated itself, it takes a Reanimated
  Adherent instead (`risen`), its current one first, else the lowest health, then guid.
- **Frostbolt rotation** (`ldw.rota`): slots 1-3 and their backups 4-6 from the kickers left in the same
  order, then from the spot interrupters, physical ones last. Her nth Frostbolt is slot
  ((n-1) mod 3)+1's, else its backup's, else the lowest-guid bot with a kick in reach.

**Kick hold** (`icc lady deathwhisper kick hold`), every difficulty: a class interrupt, the six above or a
felhunter's Spell Lock, is held on her outside a Frostbolt and on an add outside a Deathchill Bolt or Blast
(Curse of Torpor too: decision 98 decurses it), and a spell one on a shrouded adherent, so the generic
nodes keep it for a duty.

### Vampiric Might

`ldw.purge`, every difficulty, from the tick every 200 ms: each live add carrying Vampiric Might with no
duty on it goes to the nearest free bot, damage dealers before healers, with a ready, castable Purge
(shaman), Spellsteal (mage), Dispel Magic (priest) or Tranquilizing Shot (hunter) in range and sight;
every roster design has all four classes. Free as for a kick, also holding no Misdirection duty or shade.
The duty ends once the buff is gone or its holder dies, is dominated or has a shade on it, and after 3 s
passes to another bot. The cast (`ACTION_RAID + 4.5`) outranks the taunts.

### Tank defensives

`NextTankDefensive` (`RaidTankDefensive.h`) presses the weakest ready button, and nothing while one runs.
A tank bot asks it on four windows:

- a Deformed Fanatic on it in melee: physical buttons only, since Anti-Magic Shell does nothing against it,
  unless the Frostbolt or 35% window is open too;
- a Cult or Deformed Fanatic on it and its health under 60%;
- a Frostbolt on it (the bolt's own target: a swap mid-cast leaves it on a tank she no longer hits)
  with 1.1 s of the cast left and no bot with a kick ready in reach;
- under 35% health, the valve the held class nodes used to be.

The class buttons stay held off the tank for the whole fight, so nothing spends a long cooldown on a bare
health trigger. A human tank is told the same through `CallHumanTankDefensive`.

### Fanatic control

Every difficulty, both phases, from the tick every 200 ms:

- **Stun rotation** (`ldw.stun`, bot → add): each Cult or Deformed Fanatic a tank holds, not stunned and
  with no duty, goes to the nearest free melee or tank bot with Hammer of Justice, Concussion Blow, Kidney
  Shot, Bash or Maim payable, usable in its form, in range and sight, and the fanatic short of stun immunity
  by diminishing returns; Kidney Shot and Maim only with combo points on that fanatic. A Deformed Fanatic
  also goes to a ranged non-healer bot: a warlock's Shadowfury, unless her Dominate Mind is due or a
  victim with at most 0.5 s of Cyclone left stands within 15 yd of the add, or a hunter's Intimidation
  once its pet stands in melee reach of the add, the pet sent onto it. Intimidation stuns whatever the pet
  hits next, so the target node leaves a pet carrying it on a Deformed there. Free: undominated, no shade,
  kiting no other Deformed, holding no stun, kick, CC, purge, Misdirection, Salvation, freedom or snare
  duty. The duty ends once the stun lands, its holder or the add is lost, or after 2 s uncast (another bot
  takes it). The cast is `ACTION_RAID + 3.9`.
- **Hand of Salvation** (`ldw.salv`, paladin → dealer): each damage dealer, a player's too, without it whose
  threat on a held Cult or Deformed Fanatic reached the 90% [fanatic cap](#dominate-mind), highest ratio
  first, goes to a bot paladin, non-tanks before tanks, then the nearest, with it ready in range and sight
  and no other duty. The duty ends once the dealer is uncapped or covered, or after 3 s. The cast is
  `ACTION_RAID + 4.4`.
- **Heal first** (`ACTION_RAID + 3.2`): a bot healer with no CC duty or shade casts its throughput heal on
  the tank holding the most Cult and Deformed Fanatics (the lower health on a tie) while it is under
  `AlmostFullHealth` (85% by default), within heal reach and sight, and fewer than two other cast-time
  heals are coming its way.

### Healer stand

`ldw.heal`, every difficulty, both phases. A bot healer over 38 yd from any live, undominated tank (a human
one too) walks to a spot, taking the first that fits:

1. within 35 yd of every tank, nearest it;
2. else the one whose farthest tank is nearest, if within 37 yd;
3. else one within 35 yd of more tanks than it now has within 38 (none: `blocked`, retried after 500 ms).

Candidates lie on its line to, and rings round, the midpoint of the two tanks farthest apart; each is clear
of every Shadow Cleave cone and hazard, its straight path crosses no hazard, and it is on the floor and in
sight of every tank. The walk ends at the spot, once every tank is within 35 yd, or when the spot covers
fewer tanks than it did or a cone or hazard reaches it. A cleave stand, a Dominate Mind duty or a shade on
the healer comes first (`yield`). The walk (`ACTION_MOVE + 7`) outranks most heal casts but not the generic
`reach party member to heal`, so a heal target out of reach still draws the healer.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| No tank stand behind the torches | Warcraft Tavern stands the tanks at the torches to break casters' sight, which a bot can't plan | navprobed stands at the posts (see [Line of sight](#line-of-sight)) |
| Phase 1: every tank holds its adds between the torch posts in front of her, the spare at the Frost Trap spot, the side tanks 5 yd either side of it; ranged and healers on her platform | Decision 212: cleaves and area damage hit the adds and her together. Decision 143 for the spare: holding its adds where it took them on `f094c7a60` 25H, it stood over 35 yd from the platform 30% of phase 1 and the healer stand walked healers after it | wait 24 yd in front of each side's middle door (until `f1cd37a61`); side tanks at the platform corners, the spare alone at the trap (decision 64, until `72e8bfe59`); all three on the trap spot (until `490b0daf0`); wait on her; the spare holds where it took them (until `f6aff54e5`) |
| A platform damage dealer with no add in reach hits her | Decision 148. Held fire on normal moved the 25N break from a median 2:59 (2:39-3:42, `f6aff54e5`) to 7:05 (5:21-9:50, `f12edcb70`): 6 of 30 pulls met her 10 min berserk (Frostbolt Volley 111 deaths), and a held hunter's target and `drop target` nodes took the ticks its Frost Trap needed (laid every 55-60 s) | hold fire on normal (`f12edcb70`) |
| Platform spots held against the generic movers, hunters 15 yd behind her, the walk straight to the spot | Her combat reach is 6 (model 30893): Auto Shot fails inside 13.8 yd of her (`Spell::CheckRange` adds her melee range to its 5 yd minimum), and `enemy too close for spell` flees a caster targeting her inside 9.5 yd. On `f094c7a60`, with an 8 yd return band and generic movers free, ranged and healers spent 36-68% of phase 1 within 10 yd of the old ring, moved off by reach spell and flee; the walk's floor check (`ValidateFloorPoint`, from the bot) clipped it at a torch post, stranding bots there for 5% of 25N phase 1 | free generic movers; one ring for every class |
| Three bot tanks at 25: in phase 2 two share her, the second in order holds the adds; the third, idle in phase 1, picks her up | The video guide and its sheet (decision 61): a tank per side, a third takes her in phase 2, two trade her lead | two tanks |
| Normal: the swap taunt also takes her off the add tank, by a tank under 3 stacks, fewest stacks first | On `7f46b4b07` 25N she stayed 16-23 s on the add tank, the swap waiting for 3 stacks on it and a taker free of stacks; two tanks failed to share her in 5 of 30 pulls | off the add tank only at 3 stacks, by a taker free of stacks, the lowest guid first (until `7f46b4b07`) |
| 25H phase 2: the add tank waits at the door of the next wave | The video guide: the add tank intercepts each wave, switching sides | no phase 2 door stand, the tank she isn't on takes the adds |
| A hunter Misdirects the entrance add onto the bot tank with the fewest adds on it, the nearer on a tie | The user: it walks in behind the raid, inside its path, and was a far tank's. The nearer tank alone was the high door's in 88 of 134 25H spawns on `b377e9b0b`, the side already taking two adherents a wave, whose tank died first in 18 of 21 phase 1 tank deaths | the y-side tank's pickup; the nearer tank |
| Phase 1 holds the generic Misdirection on the main tank | It fired at the wave spawn (4.4 s after the entrance add on `fbd076c73`, `631_100`), sending a random add's threat to the main tank and spending the duty's cooldown | generic on |
| No opening positions | The guides put the raid behind her, inside her 23 yd aggro radius (detection 20, three levels up) | a stand that pulls her |
| Phase 2: her tank walks her to the room's middle and holds her there | The video guide (melee behind her, ranged and healers round the room) | tanked where she stands; Wowhead's drag to each heroic wave's side |
| Kill order by school, melee on adherents and casters on fanatics, each school's only kill (a Reanimated add) first | instant-carry; the immunities 71234, 71235 and Shroud; the video guide: a reanimated add is called on the school that can hurt it | one kill order |
| The push waits for the wave and the pickup tank: from 5% of her mana, with an add up or the pickup tank over 13 yd from her, nobody hits her and bots' swings and pets on her stop, once per pull, for at most one wave interval | The video guide: never enter phase 2 with a fresh wave up. 13 yd takes in every front stand: up to 10.2 yd from her, a tank resting up to 2 yd off it; with two bot tanks a side tank is the pickup tank. On `72e8bfe59` 25H the 25 s cap ran out with 4-10 adds still up in most pulls, the adds dying a median 48 s after the hold began (5-113 s), and her melee killed 34 within 30 s of the break, 31 of them ranged. The wave interval cap keeps a stray add from stalling phase 1 past the next wave. On `50b75b0cb` 25H 13 pulls broke with adds up: 4 pushes began within about 5 s of the next wave, 3 holds ran out at 45 s with that wave alive, and in the rest the hold leaked, her mana draining 0.36-0.47% a second with melee swinging in reach (0.12 with none) and 0.23-0.39 with pets on her, while dps and tank assist picked her. On `7f46b4b07` holding for a wave due before the push could end (at 0.5% a second plus 2 s), up to two intervals from the latest wave's start, held 25H for up to 114 s: the median break moved from 3:08 to 3:46 and 4 of 30 pulls met her berserk. A hold restarting at each clear would meet each next wave spawning in the drain. One hold per pull on `8a026e2a0`: a median break of 3:08 (2:47-4:31), 10 of 30 25H pulls breaking with adds up, mostly a wave spawning in the drain after the hold ended; 4 met her berserk at 7-43% left, two of them after holds of 5-13 s | push free; at most 25 s (until `72e8bfe59`); swings and pets left running (until `50b75b0cb`); a new hold after each clear, a wave lead, up to two intervals from the latest wave (until `7f46b4b07`) |
| Area damage holds round each Dominate Mind due | The video guide: stop cleave and AoE when it is due, or the raid kills its own | the 15 yd victim hold only |
| Vampiric Might goes to a purge duty | The video guide: dispel it at once. Generic purges took 4-6 of 19-21 25H casts within 3 s on the old build (`--guide`) | generic purges |
| Frost Resistance Aura from the break, Aura Mastery through the cover planner | The video guide: Aura Masteries on Frost Resistance Aura for the volleys, in turn | heal through |
| Deathchill Bolts and Blasts are kicked on a duty, not by whoever is on the adherent | With melee on fanatics and heroic ranged on her through phase 1, nobody stood on an adherent: on `b377e9b0b` 25H, before the first tank death, of 1731 bolts (1618 on a tank) 166 were kicked (79 of 167 on `42a171ef9`) and 1468 landed, while a bot with a kick stood in reach of 1610 | melee back on adherents; generic interrupts |
| While the barrier holds, melee take a Reanimated Adherent, then fanatics before adherents, on every difficulty | The user; the Reanimated Adherent first from the video guide. On `42a171ef9` a fanatic pile killed a 25H tank in phase 1 in all 30 pulls (0:30-4:08, 1-5 fanatics on it, 3-8 up) while melee spent 64-68% of phase 1 on adherents: fanatics lived a median 41.5 s, adherents 20.5 | adherents first in phase 1 |
| Bot healers stay within 38 yd of every tank, below the generic heal reach | The user (within 40 yd). On `42a171ef9` 25H healers stood where they arrived, at a median x -581, about 35 yd from each door stand; in some pulls at (-575, 2209), 39-41 yd from both, past `HealDistance` (38.5 yd), where the heal pick adds 30 to health, so a tank there drew no healer unless under 70% and 30 points below everyone nearer. A tank holding adds had no healer in 40 yd 10-22% of the time. Below the heal reach because a stand that strands a heal target fights it ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md)) | generic heal reach only; a hold above it |
| Phase 1 ranged damage dealers stay on her while melee kill the adds, on heroic; a caster takes a Reanimated or Deformed Fanatic first, a hunter a Reanimated Adherent | The user, heroic only if normal loses by it; the video guide has casters finish the Deformed and hunters help on the Reanimated Adherent. On `0f8518b8e` the 15 25H pulls with no early break drained her 0-0.12% a second with adds up against 0.05-0.52% with none, ranged on her 10-28% of phase 1, and never broke. On every difficulty (`98994c87b`) 25N gained nothing, the early break still ending 26 of 30 phase 1s, and lost 4 tanks to fanatics in phase 1 against 0, 30 deaths against 16. A Reanimated Fanatic would otherwise outlive phase 1 | the kill order by school in phase 1; every difficulty |
| Phase 2: while she is on no tank, the third bot tank, else the one with the fewest adds, goes to her before any add | On heroic nobody can taunt her, and at the break both tanks held 1-4 adds 31-65 yd off until those died: on `98994c87b` she killed 128 non-tanks in 23 25H opens of 1-29 s. Fewest adds drags the fewest fanatics into the raid, for up to 21 yd more walk in the 14 opens it was the farther tank | the nearest tank; a tank takes her once its adds are dead |
| Lust waits for phase 2 and her on a tank, on every difficulty | Wowhead (heroic); the video guide: once threat is established | normal free; at the break |
| Only the encounter taunts her: tanks' class taunts are blocked | All four entries carry taunt diminishing returns (`flags_extra` 0x80000), and generic taunts would spend them | generic taunts on |
| Dark Reckoning walks to a hazard-clear spot, not a fixed one | The old spot at the entrance was 106 yd from both priests, against 56 yd in 8 s | the fixed spot |
| Follow-up CC is an instant spell, handed out in the Cyclone's last second | CC chain rule in [raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds): `CanCastSpell` refuses a Cycloned target | a Cyclone recast, 1.5-2 s free |
| A form-blocked druid or shaman drops the form to cast | The guides: Cyclone from every druid spec; `CheckShapeshift` | leave them out of the duty |
| Deformed Fanatic is kited by its tank while casters kill it, her phase 1 tank too | Decision 65 and the video guide. Face-tanked on a defensive on `f1cd37a61` 25H, 55 lived a median 12 s, mostly on a tank, and killed 21 tanks and 22 melee. She never swings under her barrier, yet on `eb505e4c1` her phase 1 tank face-tanked one in 4 25H and 4 25N pulls, for up to 147 s, and died to one | face-tank on a defensive; taunt ping-pong between the tanks; hunter Distracting Shot; her tank never kites (until `eb505e4c1`) |
| Melee never take a Deformed Fanatic, every bot but its kiting tank (and after the barrier her tank and the pickup) walks out of its reach from the cast, and a tank with its taunt ready taunts it off a non-tank | Decisions 65 and 179. A kiting tank builds no threat, so melee on it pass its 110%: on `5d8570dba`, before the first tank death, Deformed Fanatics killed 14 in 9 25H pulls (10 melee) and 13 in 7 25N ones (all melee). Left only while a tank held it, once on a melee no tank held it and every melee took it: on `852104884` 8 of the 9 melee it killed at 25H before the first tank death; the ninth, on another add, stood in its reach. Tanks stood or walked into its reach while it was on another unit, as a loose add while their taunt cooled, then taunted it at 4-8 yd: on `eb505e4c1` 8 of its 14 25H kills, in 7 pulls | melee on it by the kill order (until `5d8570dba`); melee leave it only while a tank holds it (until `347e9b710`); tanks exempt from its reach (until `eb505e4c1`) |
| Blink and Disengage held inside the hazard band and while a shade chases | Both leap off the bot's target, not the hazard: on `347e9b710` 25N, 3 of 8 blasts came right after the victim, just past 15 yd of its shade, Disengaged back toward it, a fourth after a Blink | free |
| The kite starts at Dark Transformation's cast | It can't be kicked, and the add swings as the Deformed the moment it ends: on `f6aff54e5` 7 of 30 25H first tank deaths came 2.4-2.9 s after the cast began (an eighth 7 s after), a 25N one 2.6 s after | from the Deformed's entry (until `f6aff54e5`) |
| The kite hops from the add's reach plus 6 yd to 12 yd clear of it, the tank's charges blocked | At plus 2 and 8 (`f12edcb70`) hops began 5.9-7.1 yd from the add, whose swings landed up to 8.2 yd off while both moved, and kiting tanks charged 20 times in 16 25H pulls (13 in 10 25N), a bear into the transforming add: its melee killed 24 25H tanks while they kited | reach plus 2, hop 8 (until `f12edcb70`) |
| Kite hops stay within 45 yd of the room's middle and off her platform, else take an escape leg; the kiting tank's dodges end clear of the add | On `ab30657c7` 25H hops drifted into the back corners and door passages, 55-68 yd from the middle, where no spot was clear (35 failed hops): 13 of 18 swings on a kiting tank landed while it stood, 15 of them 45 yd or more out, and 5 of the 7 first tank deaths the Deformed dealt came there. A Death and Decay dodge walked another kiting tank back into its reach. On `eb505e4c1` 100 of 471 25H hops (25 of 71 25N) ended on the platform among the ranged, where one Shadow Cleave of a dragged Deformed killed 3 | hops anywhere in the room, standing when none is clear (until `ab30657c7`); platform spots (until `eb505e4c1`) |
| A kiting tank starts no cast-time spell outlasting the Deformed's run to its kite trigger | On `eb505e4c1` 25H five kiting tanks began Holy Light, Flash of Light or Regrowth, and a 2.5 s Holy Light kept one standing as its Deformed killed it | free casts (until `eb505e4c1`) |
| The generic `attack enemy player` is blocked all fight | It picks a Dominate Mind victim: on `f12edcb70` it fired in 28 of 30 25N pulls and every 25H one, and a damage dealer had taken the victim with it before 6 of the 17 25N dominated deaths (splash and pets killed the other 11 and all 3 at 25H) | the picker on |
| The splash hold spares a Cycloned victim only while the Cyclone outlasts the cast and the area it leaves, and holds Starfall, Hammer of the Righteous, Avenger's Shield and Living Bomb, which carry no area tag | On `490b0daf0` 25H, during dominations, bots cast Consecration 116 times, Seed of Corruption 95 and Death and Decay 69 within 15 yd of a Cycloned victim, and the named four 505 times near a free one, none held; Consecration, Starfall, Explosive Trap and Hammer of the Righteous dealt 46% of the raid's damage to dominated players | any Cyclone spares its victim (until `490b0daf0`) |
| A bot near a dominated victim not Cycloned cancels its Blade Flurry or pulls its own Magma Totem, and the splash hold holds both | Both splash a victim once running, past any hold on the cast: on `7f46b4b07` Blade Flurry hit the dominated players who died in icch1, 9 and 25, another shaman's Magma Totem those in icch8 and iccn26 (the victim's own in icch9 and 25). 8 and 10.5 yd are lane-tuned | the hold alone |
| The generic `polymorph` is blocked all fight | On `5d8570dba` 25H, up to the first tank death, it cast 1430 times on adds, most confusing theirs for about 0.5 s | the generic on |
| A stand walk stops once its stand ends | Reach melee shares the walk's `MOVEMENT_COMBAT` and waits out its delay (`IsWaitingForLastMove`): on `f6aff54e5` tanks walked on 1 s or more past the stand's end 165 times in 30 25H pulls (median 2.4 s) and 132 in 29 25N, one high tank 5.5 s with its fanatic loose | the walk runs out |
| A shade's victim runs long legs away from it, generic movers held for the shade's life | Decision 66. On `f1cd37a61` 25H 43 of 854 shades blasted, killing 38: legs ended 16 yd off, `reach melee` walked victims back between them, legs ran into the high door wall, and a cornered last leg passed the shade | the nearest spot 16 yd clear |
| Nitro Boosts only where the run decides a death: heroic shade escapes, normal ones the blast would kill, the pickup walk past 20 yd | Decision 114. On `f1cd37a61` all went to shade escapes: 25H 266 (7 blasted anyway), 25N 214, where the blast hits only its victim, for 1 death in 15 blasts | every shade escape |
| Tank damage cooldowns wait for her takeover | Decision 67: fired at the pull they buy no threat when damage dealers break on her | the class nodes |
| Aura Mastery in turn on every volley, Divine Sacrifice saved for shade blasts | Decision 99, the video guide's sheet. On `f1cd37a61` 25H Volley killed 59 in 15 of 30 pulls and the blasts 38; 4 of 8 Aura Masteries in one pull missed a volley | the cover planner on volleys only |
| A shrouded Empowered Adherent: the nearest free rogue or warrior walks to it and keeps its kick for the Blast | Decision 284. The shroud reflects spells, so only Kick, Pummel or Shield Bash land, and the kick duty goes only to a kicker already in reach: on `7f46b4b07` 4 25H pulls lost a Blast with every rogue and warrior 21-40 yd off (1 of 3 on `8a026e2a0`, the nearest 15 yd off) | a physical kick only from a kicker already in reach (until `8a026e2a0`) |
| Bot damage dealers hold fire on her while she is on no tank, up to 5 s, and for her first 3 s on a tank reached from none | The brake caps a dealer at 90% of the top tank's threat, and after the break's threat wipe no tank has any, so the ranged on her platform took her: on `8a026e2a0` her melee killed 28 within 15 s of the break in 17 of 30 25H pulls (2-4 in 7 of them). Held up to 10 s and released as she landed, on `ba5375e96` 25H, her spans off a tank from the break fell from 19 to 12 (non-tank deaths to her melee in them 12 to 8), but those off a tank she was on under 6 s held 39 such deaths (36), and 6 pulls met her berserk (4) at a median pull of 8:24. The cap keeps a far or slow pickup from stalling her | no hold while no tank has threat (until `8a026e2a0`); 10 s, released as she lands (`ba5375e96` only) |
| Bot damage dealers skip a Cult Fanatic no tank has held yet, up to 10 s from its first sighting, while a tank other than hers lives, but for a hunter Misdirecting it | The fanatic cap measures against a tank's threat, which a fresh fanatic lacks: on `ba5375e96` 25H, before the first tank death, Cult Fanatics never held by a tank killed 47 non-tanks (25 on `8a026e2a0`), casters on their kill order's fanatics and melee in phase 1. A tank first held a Cult Fanatic a median 3.4 s after its first sighting, 90% within 10 s; the cap hands the rest back to the kill order. Her tank takes no adds in phase 2, and a Misdirecting hunter's shots are its tank's threat | free on a fanatic no tank holds (until `ba5375e96`) |
| A fixed interrupter per adherent spawn spot, her Frostbolt on a three-bot rotation with backups | Decision 100. On `f1cd37a61` 25H Deathchill Blast was kicked 0 of 29 times, Deathchill Bolt and Blast killed 33, and 5 of 22 Frostbolts in one pull had nobody elected | the dynamic duty alone |
| Class interrupts held but for her Frostbolt and the adherents' Deathchill Bolt and Blast | Her Shadow Bolt can't be kicked, and the generic nodes spent kicks on it: on `5d8570dba`, up to the first tank death, 615 on her at 25H (1930 at 25N) and 260 (221) on adds, 108 (56) of them on a Curse of Torpor, which decurse answers; of 144 unkicked 25H Deathchill Bolts, 85 had a kicker in reach whose kick was cooling down from her, as had 17 of 29 Blasts | generic interrupts free |
| On heroic a melee spot interrupter takes a Reanimated Adherent while its spot's adherent casts nothing kickable | Decision 152. On `5d8570dba` 25H 0-4 of a pull's 2-9 reanimated adds died within 20 s, adherents living a median 15-53 s | its spot's adherent all along |
| Defensive windows: Deformed in melee, a Cult or Deformed Fanatic held under 60%, a Frostbolt nobody kicks, under 35% | Convention 43; decision 57 for the fanatics; Wowhead's Frostbolt 45-60k to the tank | a button on every Frostbolt; fanatics at 35% (until `72e8bfe59`) |
| No window on her own swing or the Touch stacks | A steady hit every 2 s, about 11k (10N) to 28k (25H) before armor, is healed; Touch costs threat, not health; the 35% valve covers a bad stretch | a window on 25H phase 2 |
| Damage dealers hold fire at 90% of the top tank's threat, free under 80%, on every difficulty | ToC Anub'arak's cap; her pull is 110% (melee), and the "threat" value wraps past 255% so the threat list is read | heroic only, the `ldw.nothreat` buff |
| The same cap on a tank's Cult or Deformed Fanatic, by skipping it, not idling; on a player's skull, by holding fire | Bots run no generic threat strategy (`AiFactory` only removes `threat`). A 25H fanatic swing (damage modifier 80.5, Deformed 241.5) kills cloth in one or two; on `e01f91cf8` 225 of 488 adds lost by a tank went to the unit hitting it. A skull is the player's pick, which the bot keeps | every add: adherents hit for 36.7 and lead the physical kill order; skipping a skulled fanatic |
| A held Cult or Deformed Fanatic whose top non-tank threat reaches 95% of its tank's outranks a loose add that tank can't taunt this moment | On `0f8518b8e` 25H the tank was on a loose add in 216 of 297 fanatic losses, its taunt cooling down in most, and 193 went to a bot capped in the 6 s before (DoTs, splash, spells in flight). 95% clears the damage dealers' 90% cap, so the tank answers a leak past the cap, not a damage dealer held at it. A Reanimated Fanatic is uncapped and the casters' first target, so it would sit above 95% and pin a tank that, as a warrior or bear, can't hurt it | the nearest loose add first; at risk from 80%, which pins the tank to the casters' target; Reanimated Fanatics too |
| Area damage near a capped fanatic holds from 100% of its tank's threat in its melee reach, 120% outside, not 90% | Decision 212: at 90% the stack in front of her would silence the raid's area damage; 10 points under the core's 110% and 130% pulls still leaves a margin for the splash in flight | 90% like aimed damage (until `72e8bfe59`) |
| A melee bot's auto attack leaves a fanatic it is capped on | The cap only moves the pick: on `72e8bfe59` 25H the melee kept its swing on the capped fanatic 3 s or more in 36 of 156 cap spans over 8 pulls, the resolver's attack failing | the pick alone |
| Melee and tanks stun each held Cult or Deformed Fanatic in turn, warlocks' Shadowfury and hunters' Intimidation a Deformed too; ranged bots snare a Deformed Fanatic chasing its kiter, the hops kept | Decisions 213, 263 and 273: its immunities (-204) cover root, not stun or snare. Non-tank melee walk out of a kited Deformed's reach and its kiter hops past Hammer of Justice's 10 yd | none; the Deformed on hops alone (until `50b75b0cb`); melee and tank stuns alone (until `7f46b4b07`) |
| A volley-slowed shade victim is freed first by Hand of Freedom or a Magic dispel, and within 9 yd of its shade uses its own escape | Decision 262: the slow is a Magic snare (72905 effect 2), and a shade whose victim leaves its threat list despawns without a blast. On `50b75b0cb` 25H 242 of 2041 shades' victims carried it at the unroot; every blasted shade came within 8 yd of its victim after the unroot, about 15 unblasted ones within 9 yd, but 1342 within 9 yd while rooted, so the escape waits for the unroot. 9 yd is lane-tuned | the run alone |
| Hunters Misdirect onto the side tanks under the barrier, one keeping it for the entrance add at 25; paladins Hand of Salvation dealers at the fanatic cap | Decision 214, keeping decisions 14 and 56 | the entrance duty alone |
| With three bot tanks the spare takes Cult Fanatics while it holds fewer than their side's tank | The user, spreading the fanatics over three tanks | the side rule alone |
| Bot healers start on the tank holding the most fanatics | The user | the generic heal pick |
| No Divine Shield | A shielded victim is immune, so she drops it (`ShouldBeSuppressed`) and, untauntable on heroic, takes whoever has next-most threat; two tanks already trade her by stacks | shield the victim at 4-5 stacks with a second tank in reach |
| A non-lethal dodge spot must see the bot's target | A spot behind a torch post drops the target (`invalid target`); a shade or its blast keeps the nearest spot | no sight test |
| Only a shade or its blast cuts a cast that pins the bot | A shade's blast kills outright; the other hazards only hurt | cut a cast for every hazard |
| A chased victim starts no cast, and the tick cuts one it is in (`RequestSpellInterrupt`) | A bot mid-cast runs no triggers, so its own dodge can't cut the cast: on `fbd076c73` 58 of 96 25H blasts caught a victim in a spell begun after its shade appeared; with that start held, on `f6aff54e5` 10 of 14 25N blasts caught it in a cast begun before | the start hold alone (until `f6aff54e5`) |
| Non-tank bots step out of every fanatic's Shadow Cleave cone, on every difficulty | Rear flank covers only the bot's own target: on `6e1e78f04` 25H, before the first tank death, cleaves hit 396 melee, 121 ranged and 45 healers besides their victim, mostly melee on another add 2-6 yd from that fanatic's tank (25N 52). The cleave exists on every difficulty | rear flank only; heroic only |
| A cleave stand lets go once its bot is moved off it onto cone-free ground; a Dominate Mind duty takes none | The walk back outranks reach heal, battle res and the duty walk, pinning those bots by the spot while a fanatic is near | walk back to the spot |
| Heroic blast clearance stays at the shade within 10 yd of its victim | The shade lives 5 s of chase and its victim outruns it, so the others' move is insurance; earlier would send the raid walking every 12 s | clear whenever a shade is in the blast radius |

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
- The dodge sweeps for a spot that sees the bot's target ([Decisions](#decisions)); a Dominate Mind caster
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
- The 25H phase 2 door stand trusts the tick's wave count: a wave it missed puts the add tank at the
  wrong door.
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

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design
are clean: a kill with at most 5 deaths. 25N met it on every build from `e01f91cf8` to `ba5375e96` (A 10,
B 10, C 10 on the last two), at worst A 8 of 9 (`f6aff54e5`), but `f12edcb70` (A 10, B 6, C 8), its normal
hold fire meeting her berserk. A size is polished only once every `--guide` line also passes in every pull
it applies to; 25N on `ba5375e96` failed in 8 of 30 (12 on `8a026e2a0`): a dominated player's death in 4
(7), Deathchill Blast kicks in 3 (none shrouded; 0), the takeover cooldowns, two tanks sharing her and the
push in 1 each. The Deformed kite met the polish loop's stuck rule on
`852104884`, picked in three rounds and still failing; plan decision 179 waives it while each round's fix
holds for its own cause. A dominated player's death met it on `8a026e2a0`, picked in three rounds.

**Barrier.** Until mod-dungeon-scale's local commit `1092464`, its creature reset (`ResetCreatureIfNeeded`)
kept mana as `GetPower / GetMaxPower`, an integer division that zeroed any mana not full, so her next hit
ended phase 1 (41 of 60 pulls on `6e1e78f04`, at 0:17-0:33). From `42a171ef9` no pull broke early: 25N
phase 1 drains to a break at a median 2:50-2:59 (3:53 on `f094c7a60`, 7:05 under `f12edcb70`'s hold fire;
2:31-2:58, median 2:43, on `490b0daf0`; 2:15-2:54, median 2:45, on `50b75b0cb`; 2:36-5:03, median 2:43,
on `7f46b4b07`; 2:06-3:01, median 2:45, on `ba5375e96`), kills at 3:39-6:39. 25H without the zone buff
needed about 5 min of phase 1 and broke in 0-20 of 30 pulls a build; with it all 30 broke, at 3:02-4:24
(median 3:38) on `72e8bfe59`, 2:31-4:31 (median 3:06) on `490b0daf0`, 2:31-3:51 (median 3:08) on
`50b75b0cb`, 2:56-4:51 (median 3:46) on `7f46b4b07`, 2:47-4:31 (median 3:08) on `8a026e2a0`, 2:50-4:05
(median 3:08) on `ba5375e96`.

**Baseline** `e01f91cf8`, 30 pulls each. 25N: 30 kills at 1:38-5:00, 0-5 deaths. 25H: 30 wipes at 2:29-8:56
with 26-33 deaths, phase 2 reached in 3. 25H deaths by the blow: Cult Fanatic melee 476, Shadow Cleave 160,
Necrotic Strike 45, adherent melee 31, Death and Decay 24. Before the first tank death (median about 3:30),
adds killed 206 non-tanks: 112 never held by a tank, 94 held and lost; of 488 adds lost by a tank, the tank
was on another target in 364. On `eb505e4c1`, the last build without the zone buff, 25H wiped all 30
(fanatic melee 14.7 deaths a pull, best 24%).

**Open**, ranked:

1. 25H on `ba5375e96` (zone buff): 23 kills (A 4, B 5, C 3 clean; 26 and 8/5/5 on `8a026e2a0`) at
   6:47-9:54, median pull 8:24 (8:00); 6 wipes at her berserk (A 3, C 3; 4), a seventh at 8:37. Deaths:
   her melee 94 in 24 pulls (75), 59 of them in 44 spans off a tank (51 in 46), 39 in the 25 off a tank
   she was on under 6 s (36 in 24); Frostbolt Volley 90 in 14 (51), Cult Fanatic melee 66 in 23 (43),
   47 non-tanks to Cult Fanatics never held by a tank before the first tank death (25), Necrotic Strike
   15, Holy Shock 14, Consecration 11.
2. 25H push: `--guide` failed it in 9 of 30 (A 2, B 2, C 5; 10 on `8a026e2a0`, 8 on `7f46b4b07`, 13 on
   `50b75b0cb`, 26 on `72e8bfe59`); the causes are in the push row of [Decisions](#decisions).
3. 25H `--guide`, failing in 23 of 30 (20), besides: the next door's add tank in 9 (5), reanimated adds
   in 6 (4), a dominated player's death in 3 (7), shades and Divine Sacrifice in 2 each, Deathchill Blast
   and Bolt kicks, Frost Trap, Aura Mastery, Vampiric Might, takeover cooldowns and two tanks sharing her
   in 1 each.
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
| `ldw.door` | per tank | `front` (the spare), `front low` or `front high` while it holds a phase 1 front stand (through `490b0daf0` `front` for all three), `low` or `high` the 25H phase 2 door stand (through `72e8bfe59` also the side tanks' phase 1 corners), `none` |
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
| `ldw.pushwave` | raid | `1` while the push hold waited on a wave due before a push could end (`7f46b4b07` only) |
| `ldw.pushstop` | note | Under the push hold, an attack on her stopped: the bot's own (`self`), its pet's (`pet`) or both (`both`) |
| `ldw.open` | raid | `1` while the [open hold](#add-pickup) stops damage on her |
| `ldw.openstop` | note | As `ldw.pushstop`, under the open hold |
| `ldw.dmdue` | raid | `1` while area damage holds for her next Dominate Mind |
| `ldw.purge` | bot → add | The [Vampiric Might](#vampiric-might) duty; `0` released |
| `ldw.entrance` | add → tank | The bot tank an entrance add belongs to |
| `ldw.md` | hunter → tank | The Misdirection duty on an entrance add; `0` released |
| `ldw.mdside` | hunter → tank | The [side Misdirection](#add-pickup) duty onto a `low` or `high` tank; `0` released |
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
| `ldw.cleave` | per non-tank bot | Its Shadow Cleave stand: `walk`, `parked`, `blocked` (no clear spot), `clear` (out of every cone), `duty` (on a Dominate Mind duty) |
| `ldw.heal` | per bot healer | Its [healer stand](#healer-stand): `in` (within 38 yd of every tank), `walk`, `blocked`, `yield` |
| `ldw.defensive` | per tank | The ladder's answer while a window is open: a cast name, `covered`, `none`; an unchanged answer is not written again |
| `ldw.brake` | per damage dealer | `1` while it holds fire on her |
| `ldw.addcap` | per damage dealer | `1` while its pick skipped a capped fanatic |
| `ldw.fresh` | per damage dealer | `1` while its pick skipped a Cult Fanatic under the fresh hold |
| `ldw.humancall` | note | A call to a human tank, with the spell named |

Cheat keys: `ldw.nothreat`, `ldw.spitefulfury`. `tools/botobs/bosses/lady_deathwhisper.py`:
`--phases`, `--barrier` (in `--summary`: the break and her mana just before it, or what was left; her mana
drain a second with a live add and with none; the `ldw.push` holds, the share on `ldw.pushwave` where
written, and the `ldw.pushstop` notes; ranged and melee bots' phase 1 picks), `--pickup` (in `--summary`:
each phase 2 span of 1 s or more with her on no tank, the tank she came off with her time on it, the tank
that ended it, the `ldw.pickup` tank with its yards to her and adds then, non-tank deaths to her melee in
it; the spans off a tank she was on under 6 s; the `ldw.open` holds and `ldw.openstop` notes), `--targets`,
`--cc` (each
Dominate Mind, its duty, every control aura with its offset and the time free of the 12 s; the
`ldw.splashstop` counts), `--kicks`
(each Frostbolt and its interrupter; up to the first tank death the class interrupts on her or an add
casting nothing kickable, by spell, and the adherents' Deathchill Bolts: on a tank, landed, kicked,
under `ldw.kick` and kicked by its holder, kicks by spell; over the whole pull each Deathchill Blast with
its adherent's last Shroud of the Occult cast, landed, the kick, and the `ldw.shroudkick` holder with its
yards), `--dodges`,
`--defensives`, `--brake` (both caps and the fresh hold), `--control` (the time Cult Fanatics spent on a
tank and the share stunned, stuns by spell, each stun read off its cast for the spell's full duration less
diminishing returns, cut at the fanatic's next swing, since no trace records an aura on a creature; a
Shadowfury or Intimidation, logged without the add as target, counts on its caster's `ldw.stun` add, else
not; the `ldw.stun`, `ldw.mdside` and `ldw.salv` duties and how many their holder cast on the duty's unit;
Misdirections and Hands of Salvation cast, those on a dealer capped in the 6 s before; `ldw.capswap` counts; loose fanatics first owned per tank in `ldw.share`; heal first leaves only
its `act` rows), `--adds` (in `--summary`: the first 5 waves, each with its spawn
points, time to the first tank hold and each tank's distance to the nearer door stand; the pull's
entrance adds by tank, and how many went to the tank holding the fewest other adds when first seen; the
first 3, each with its tank, the adds on each tank then, duty hunter, first Misdirection cast and first
tank hold; adds lost by
a tank, per fanatic loss the tank's pick and whether the taker was capped in the 6 s before, non-tank
deaths to adds never held or lost, all up to the first tank death, which names that tank, the healers
within 40 yd over its last 10 s, its damage taken then by source and the healing that landed; each
tank's average fanatics and adherents on it up to then, with its first phase 1 `ldw.role` (else its first
`ldw.door` stand); stand walks kept 1 s or more
past the stand's end, and the `ldw.release` count), `--shades` (in `--summary`: the first 4 Vengeful
Blasts with their hits, deaths and the victim's cast running once its shade appeared and within 1.5 s of
the blast, the `icc lady deathwhisper shade cast hold` vetoes, the `ldw.castbreak` `shade` count, and
Blink or Disengage cast by a bot a live shade was on; victims carrying the volley slow 2 s after their
shade first showed, `ldw.free` duties and how many their holder cast on the victim, Hand of Freedom,
Cleanse and Dispel Magic on a chased victim, `ldw.escape` by spell and how many left their shade
blasting nobody), `--kite` (each `ldw.kite` span, up to its tank's
death; a Deformed Fanatic's melee from its cast on a kiting tank, another tank or others, deaths too;
those on a kiting tank while it stood and 45 yd or more from the room's middle, and the kite's FAILED
rows, each a hop with no spot; hops ending on her platform and cast-time casts a kiting tank began; its
kills before and after the first tank death, each with its victim, kiting or not, the blow and the yards
between them; spans of 1 s or more on a tank not holding `ldw.kite` (her tank after the break left out),
and each time a tank came within 9 yd of it while it was on another unit; the charges a kiting tank used;
its stretches on a non-tank by its rows' victim column, and how many ended on a tank, after a
median; melee `ldw.target` `deformed` picks, `ldw.dodge` `deformed` walks and `ldw.castbreak`
`deformed` breaks; `ldw.snare` duties and how many their holder cast, snares and stuns on it by spell
from its cast, a Shadowfury or Intimidation read as in `--control`), `--cleave`
(Shadow Cleave hits up to the first tank death on anyone but the cleaver's victim, with that bot's
`ldw.cleave` then, and the stand counts), `--healers` (up to the first tank death, the time tanks held
adds, her too from the break, the share of it with no healer within 40 yd and the healers within 40 yd on
average; that tank's healers over its last 10 s; the `ldw.heal` counts), `--platform` (phase 1 from
15 s: the share of ranged and healer snapshots on the platform, x -625 or less, y 2198-2225, those off it
by the `by` of their last `move`, and each `ldw.role` tank's share over 35 yd from the ring), `--guide`
(not in `--summary`: one line per video guide tactic, pass or FAIL against the rule it prints, read off
positions, casts and auras, so an older trace reads too; only the Dominate Mind hold needs `ldw.dmdue`;
the tank share counts her on the `ldw.role` `adds` tank, on a trace without it the third tank; the
center line reads her tank's row while she is on one, since she stands up to her melee reach (about
9 yd) off it; a takeover is timed from the snapshot before the one showing her on the tank; the
stand line reads `ldw.door`, the Nitro line `ldw.nitro`, the platform line the `--platform` share; the
kick lines credit `ldw.spot` and `ldw.rota` holders and count a felhunter's Spell Lock; Vampiric Might
owes no purge on an add dead within 3 s of the buff), `--cheats`.
