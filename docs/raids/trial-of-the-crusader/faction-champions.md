# Faction Champions

Raid-wide facts and the code layout: [README.md](README.md). Core: `boss_faction_champions.cpp`; lineup, release and
kill credit: `instance_trial_of_the_crusader.cpp`. Code: `src/Ai/Raid/ToC/FactionChampions/`, one file per job under
each `Jobs/`. How a rule works is in its code; here is what it is for, what was tried and what must not change. **User
call** marks a choice only the user changes. Measured figures are 25H unless marked.

## Lineup

`ToCFactionChampions`: 14 per faction, the same entries on every difficulty. `EVENT_SUMMON_CHAMPIONS` rolls a new lineup
each pull:

- **Healers**: Resto Druid, Holy Paladin, Disc Priest, Resto Shaman, minus 1 at random (25-man) or 2 (10-man). Each
  removed healer adds its class's DPS spec (Balance, Retribution, Shadow, Enhancement), so no class brings both.
- **DPS**: Death Knight, Hunter, Mage, Rogue, Warlock, Warrior plus those hybrids; 10-man drops 4 of them at random.
- **25-man is 3 healers + 7 DPS** with exactly one paladin, shaman, priest and druid, so Hand of Protection and lust
  come every pull. 10-man is 2 + 4 and may lack any of them. The warlock and hunter each summon a pet (Felhunter 35465,
  Cat 35610): no Aegis, no kill credit.

They jump in non-attackable and passive and are released 4 s later. Released, they idle until a player comes within 20
yd (3D, centre to centre) or attacks one; the first to engage starts the others on their nearest player. A wipe despawns
them; the next pull brings new guids and a new lineup.

## Mechanics every choice rests on

- **Threat is assigned, never earned.** On engage, 2 s later, then every 8.75-9.25 s, `RecalculateThreat` resets each
  player holding **nonzero** threat on that champion (damage on it, or any heal, self-heals included, split over every
  champion) to 10,000,000 × `mod_dist × mod_health × mod_armor`:
  - health 2.0 above 40,000 current, rising to 6.0 near 0; melee and pets `15/(10+d)` past 5 yd and the damage share
    armour leaves (`1 − A/(A+15232.5)`); casters `25/(d−10)` past 35 yd, no armour.
  - So at the release each champion takes the nearest player. A tank (~0.68 for melee) keeps a melee champion only while
    plate DPS stand ~23+ yd off it, leather and mail ~38, a plate healer ~32, cloth ~60. A plate DPS in melee range
    (~1.35-1.55) keeps one against cloth ~24-28 yd off, leather or mail ~13. Casters take almost any raider within 50-57
    yd.
  - A taunt lasts until the next reset, a threat redirect does nothing, and a pet's earned threat never nears a
    player's.
- **The champions focus one victim together**, casters too (the lowest current health within 35 yd), until it dies or
  turns suppressed: immune to physical (Hand of Protection, Divine Shield and Ice Block drop it from all ten), confused,
  or under a breakable stun. A recount moves one off its victim only past 110% of its score, 130% for a new victim out
  of its melee range. 5+ champions sat on one raider in 77% of samples. Retail did the same (Warcraft Wiki).
- **Taunt**: normal templates obey it with diminishing returns; heroic ones (`CreatureImmunitiesId` -13) are immune to
  taunt and Attack Me. Both are immune to charm; roots, fear and disarm land.
- **Death Grip** 49576 lands on both and interrupts a cast. On heroic it leaves no aura, so no diminishing return; on
  normal it shares `DIMINISHING_TAUNT` with every class taunt, so the fifth inside the window misses outright.
- **What cuts a grip.** The pull is the champion's own 57604 jump, cast with the grip: refused on a rooted caster, and a
  root or stun landing mid-flight ends it where it is. A stun already on doesn't block it. A hunter pet's Charge and a
  bot's Frost Nova each cut one.
- **25H health** is 4.19M, cloth 3.35M (`mod-dungeon-scale`'s 1.3 included). Every champion is boss-flagged, so the
  burst gate treats each as a boss.
- **Champion's Aegis** 68595, on every champion: −75% AoE damage, all schools, flat. Single-target only.
- **Diminishing returns as on players** (`CREATURE_FLAG_EXTRA_ALL_DIMINISH`): every CC category goes 10 s → 5 → 2.5 →
  immune, unlike most raid adds ([lessons](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)),
  and resets 15 s after its last aura ends. A CC the trinket breaks still costs its step.
- **Most CC breaks on damage**: Fear and Entangling Roots after 2,652, Polymorph and Hibernate on any hit. Cyclone 33786
  never breaks and makes the champion immune to everything. In the pack 66 of 67 Fears ended within 30 ms of a hit,
  median 0.49 s (25N).
- **One target per caster** for Cyclone, Polymorph, Fear, Banish, Hex and Entangling Roots.
- **Banish**: the Resto Druid champion is an elemental, so Banish lands on it (never breaks on damage) and Polymorph and
  Hex don't. The other three healers are humanoid.
- **Disarm 676** (main hand, Defensive Stance only) and **Dismantle 51722** (both hands) land on every champion.
  Main-hand swings keep full damage; a disarm gates only what the script checks, every 5 s:
  - Warrior: Bladestorm (not one running), Mortal Strike, Overpower, Sunder Armor. Rogue: Fan of Knives, Blade Flurry,
    his strikes. Retribution: Crusader Strike, Divine Storm. DK: Frost Strike only.
  - Enhancement: Lava Lash hangs on the off hand and Stormstrike on both, so only Dismantle stops them, never his Earth
    Shock.
  - **The Hunter casts and shoots nothing** while either holds. His Deterrence 65871 (5 s, under 25%) parries everything
    from the front, a disarm too.
- **Heroic PvP trinket** 65547, 2 min: breaks fear, stun, confuse or freeze (frost root or stun) the moment the
  champion's AI next updates, and clears every snare and root with it. **Never on Chains of Ice or other snares, nature
  roots, silences, Disarm, Dismantle, Hex or Death Grip**, and a silenced champion can't use it. Its cooldown is the
  creature's own, so bots can read it. A rooted champion keeps casting.
- **Their AoE needs a crowd**: Psychic Scream, Intimidating Shout, Hellfire, Arcane Explosion, Frost Nova, Bladestorm,
  Fan of Knives and Divine Storm fire only with 3+ of the raid, pets included, within 5-10 yd of the caster, so
  spreading denies them.
- **Helpful casts go to the most-injured friendly** within 40 yd, self included: heals, Cleanse, Dispel Magic, shields,
  Hand of Protection. In practice the raid's kill target. Mana and energy never run out.
- **Who kills**, share of the damage to the raid: DK 20%, Rogue 17-19%, Retribution 17%, Warrior, Hunter and Mage
  13-15%. The four melee deal 52-65%.
- **Exhaustion and Sated** last 10 min, outlive a pull and clear on death, so a raid lust under 10 min before the pull
  leaves none here.
- **Snares** don't diminish. Frost Trap and Earthbind Totem sit at the caster's feet (no Trap Launcher in 3.3.5). A
  champion's Hand of Freedom makes it immune.
- **Hand of Freedom 1044 on a raider** strips roots and snares already on: the DK champion's Chains of Ice 66020 (a
  snare whose second effect roots for its 10 s), Entangling Roots, Frost Nova. Never Dazed 1604, 4 s from hits in the
  back on a runner.

## What the offence plays against

| Champion | Abilities |
|---|---|
| Holy Paladin | Flash of Light 1.3 s, Holy Light 2 s, Holy Shock, Cleanse; Hand of Protection (10 s physical immunity), 5 min; Divine Shield below 25% (12 s, 5 min) |
| Disc Priest | Flash Heal 1.5 s, Renew, Shield; Mana Burn 2 s; Psychic Scream below 50% with 3+ of the raid within 8 yd |
| Resto Shaman | Lesser Healing Wave 1.5 s, Riptide, Earth Shield; Hex; Heroism or Bloodlust 25-40 s in, as does the Enhancement Shaman |
| Resto Druid | Nourish 1.5 s, Regrowth 2 s, Rejuvenation, Lifebloom; Tranquility channel every 2-3 min |
| Mage | Ice Block below 25% (5 s, 5 min) |
| Warlock, Shadow Priest, Warrior | the three fears (next section): every 10-15 s, 30 s and 2 min |

Divine Shield, Ice Block and every CC the champions cast but Death Grip have one id on every difficulty. 53 of the
script's 121 ids remap, heals included, in the client DBC only.

**Guides** (Warcraft Tavern 25-man, 2009 heroic threads): healers first, or the most dangerous DPS first (Rogue and
Warrior, then Hunter). DKs chain-grip a healer off the pack, an AoE CC baits the trinkets, Polymorph and Fear alternate
on the healers not being killed, melee are slowed and disarmed, every cooldown goes at the pull. The Holy Paladin heals
most and his Cleanse strips our CC; the Resto Druid, with no dispel, is least threatening.

## What the defence plays against

**CC on the raid**, one id on every difficulty unless a row is named:

| Spell | Cast by, on | Lasts | Removed by |
|---|---|---|---|
| Polymorph 65801 | Mage, random within 30 yd, every 15 s | 10 s, breaks on damage | Magic |
| Fear 65809 | Warlock, random within 20 yd, every 10-15 s | 10 s | Magic |
| Psychic Scream 65543 | Shadow Priest, and Disc Priest below 50%: 3+ within 8 yd | 8 s | Magic |
| Intimidating Shout 65930 | Warrior, 3+ within 8 yd; 65931 stuns his victim | 8 s | nothing |
| Hex 66054 | Resto Shaman, random within 20 yd, every 45 s | 8 s, pacify and silence, damage doesn't break it | Curse |
| Repentance 66008 | Retribution, lowest threat within 20 yd, every 60 s | 10 s, breaks on damage | Magic |
| Hammer of Justice 66613, 66007 | Holy (farthest within 15 yd), Retribution (top threat within 15 yd), every 40 s | 6 s stun | Magic |
| Wyvern Sting 65877 | Hunter, random within 35 yd, every 60 s | 8 s sleep, breaks on damage | Poison |
| Silence 65542, Strangulate 66018 | Shadow Priest on a mana user within 30 yd, every 45 s; DK on his victim, every 2 min | 5 s | Magic |
| Cyclone 65859 | Balance, farthest within 20 yd, every 25-40 s | 6 s, immune to everything | nothing |
| Blind 65960 | Rogue, lowest threat within 20 yd, every 2 min | 10 s, breaks on damage | nothing |
| Death Grip (row 66017), Chains of Ice 66020 | DK, his victim 12-30 yd away: pulled in on a hit only (Spell Reflection pulls the DK to the reflector), then rooted | 10 s | nothing |

Also Magic: Entangling Roots 65857, Frost Nova 65792, Psychic Horror 65545 (3 s). Counterspell 65790 (8 s), Spell Lock
67519 (6 s) and Earth Shock (row 65973, 2 s) lock the school of the cast they interrupt, dispels included.

**Melee champions on a kiter.**

- They run 8.0 yd/s against a player's 7, so running only holds a gap an escape, CC or snare opened. A moving victim
  still takes about half their damage, in contact too.
- **Swing reach while both move is 7.7 yd, the Tauren Warrior's (Narrhok) and Enhancement's (Broln) 11.6**
  (`SwingReach`: combat reach 6.075 against 2.25, plus 2.66 yd of leeway). Standing it is 5.1 and 8.9.
- **Weapon specials reach 3 yd past that: 10.7 and 14.6** (`StrikeReach`). Mortal Strike goes on the
  Warrior's victim. The Enhancement's Stormstrike and Lava Lash go to his top threat within 12.6 yd, **whoever he
  chases**: an iced one put 46-57% of his damage on raiders other than his victim.
- **So every distance gate reads the reach live**: flat 8 and 10 yd gates missed the Tauren two, whose chase parks at
  8.1 yd.
- Gap closers on their victim: Warrior Charge 8-25 yd every 10 s; DK Death Grip 12-30 yd every 35 s and Chains within 25
  yd every 10-15 s; Rogue Shadowstep 10-40 yd every 30 s; Retribution none (Hammer of Justice within 15 yd, 40 s).

**Unstable Affliction backlash.** Dispelling the Warlock's Unstable Affliction (row 65812/68154/68155/68156, kept on his
victim) hits the dispeller with 5 s of silence plus 9,250-10,750 shadow (10N, 25N), 11,563-13,437 (10H) or 13,875-16,125
(25H).

**Every dispel picks at random** among the target's eligible auras (`Spell::EffectDispel`), so a magic dispel on a
raider with Polymorph, DoTs and Unstable Affliction may take any of them.

**Champion buffs**, positive and Magic, mostly on the kill target: HoTs and Power Word: Shield (all remap), Earth Shield
66063, Hand of Freedom (row 66115/68756/68757/68758; the script names the 10H id), Barkskin 65860, Avenging Wrath 66011,
Heroism 65983 or Bloodlust 65980 (40 s, +30% haste within 100 yd), Nature's Grasp 66071 (roots whoever hits the druid)
and Thorns 66068, which goes to each champion in turn, so nearly every one carries a magic buff. Deterrence, Icebound
Fortitude, Cloak of Shadows, Retaliation, Blade Flurry and Bladestorm aren't dispellable.

**Immunity shields**, all mechanic 29 and Magic:

- **Divine Shield** 66010 (Holy and Retribution below 25%, 12 s) and **Ice Block** 65802 (Mage below 25%, 5 s): immune
  to every school, so no Purge, Dispel Magic or Spellsteal lands.
- **Hand of Protection** 66009, 10 s: physical immunity only and, unlike a player's, no pacify, so the champion keeps
  fighting. Holy 20-35 s into the pull, Retribution 25-40 s, then every 5 min each. Magic still lands, so a purge can
  take it.
- **Mass Dispel** 32375 (1.5 s cast at a point): friendlies within 15 yd lose a magic debuff; enemies within 10 yd lose
  a magic buff and one mechanic-29 aura (39897, which ignores immunity). **Unverified on this core**: whether that chain
  reaches a champion immune to Holy.

**Crowd AoE.** `EnemiesInRange` subtracts both combat reaches; a creature's AoE hits centre to centre.

- **Bladestorm** 65947, 3+ within 8 yd, every 90 s: 8 s, 50% weapon damage a second to all within 8 yd. Slows him to 5.6
  yd/s.
- **Hellfire** (row 65816/68145/68146/68147), 3+ within 9 yd, every 30 s: an interruptible 15 s channel,
  2,500/4,000/7,000/9,000 fire a second (10N/25N/10H/25H) to all within 10 yd.
- **Instants**: Fan of Knives (row 65955, 10 yd), Divine Storm 66006 (8 yd, 5 targets), Arcane Explosion (row 65800, 10
  yd, every 6 s), Frost Nova, Psychic Scream, Intimidating Shout. On 25N crowd AoE was 32% of champion damage, 97% of it
  on melee and tanks, Arcane Explosion alone 17%.
- **No ground AoE** but the Hunter's Frost Trap 65880, a slow.

**Totems and treants.**

- The Enhancement Shaman drops Grounding 65989 (NPC 5925, 45 s), Windfury 65990 (6112, 5 min) or Tremor Totem 65992
  (5913, 5 min) 10-20 s in, then every 30 s. **The raid's own totems share these entries, so tell them apart by owner.**
  Within 30 yd Grounding draws the next hostile spell aimed at a champion, Windfury gives them 16% melee haste, Tremor
  pulses fear, charm and sleep off them.
- The Balance Druid's Force of Nature 65861, 20-40 s in then every 3 min: three Treants 36070 for 30 s, each on the
  nearest target.

## What the code decides

### Kill target and focus

- **Kill order: Holy Paladin, Disc Priest, Resto Shaman, Resto Druid; then the casters Hunter, Mage, Warlock, Shadow
  Priest, Balance; then the melee Rogue, DK, Warrior, Retribution, Enhancement.** Healers first because champion heals
  go to the kill target; casters before melee because they dealt 41-50% of the damage and 15 of 22 healer deaths, the
  Hunter most. Pets are never picked or CC'd.
- **One latch per instance** (`KillTarget`): a per-bot lowest-health pick splits the raid. It keeps its
  target while attackable, and an attackable healer takes it off a non-healer.
- **A pulled healer takes the latch** off one above 30% never pulled out, a human DK's grip included, as it is out of
  its friends' 40 yd heal reach. **Pulled means it moved 10+ yd inside 1 s**, which only a grip does, besides standing
  20+ yd off the pack's moving centre with no champion within 12. On distance alone the latch went to a Resto Druid that
  had wandered off. Once pulled, a kill target is kept.
- **Immune to physical and magic both, it is suspended, not dropped**: it returns once attackable and no healthier than
  the current, a healer over a non-healer whatever the health. A healer the pick skips as immune is suspended too, **so
  our own CC leaves it alone**: healers the pick passed over under our own Cyclone or Banish lived 95-138 s more. Ask
  each half apart: `IsImmunedToDamage` wants one aura covering the whole mask, and Ice Block is two.
- **A player's skull on a champion that can be hurt outranks all of this**, and Counterspell, purge, the physical switch
  and CC follow it.
- **Focus**: every non-healer with no ice duty, tanks included, attacks the kill target directly. Assist is zeroed
  meanwhile, or it takes the bot off on any tick the settled node returns false.
- **Healers take no target.** Assist offers a Feared champion that `invalid target` drops the next tick, flipping a
  healer to the non-combat engine and back with no heal (`raid.healerengine`): all four looped through a 10 s Fear and
  two bots died. A healer's pick also holds our Polymorph and Fear off that champion.
- **Kill squad melee wait** (`faction champions kill squad wait`) while the player's pull is open or a grip duty is on a
  kill target still in the pack: going in earlier they stand in the pack it leaves. **Rejected**: waiting for every
  healer to be pulled out, which held the squad 94 s for 12% of a healer's health.
- **Hand of Protection on the kill target**: physical attackers switch (`fc.physical`) only to a champion already
  pulled, as one in the pack would take the melee into it; with none they stay. Casters keep the kill target.

### Crowd control

- **One duty per cast and one caster per champion** (`fc.cc`), as piling CC burns its diminishing returns. Mages
  Polymorph, warlocks Fear (Banish an elemental or demon), ranged druids Cyclone, DPS shamans Hex. Picking the longest
  hold by DR gives the guides' alternating pair. Nothing for the first 1.5 s, while a human's opening grip lands and
  moves the latch. It runs on normal too: a Cyclone cycle denies a third of the next healer's output for ~11% of one
  druid's time.
- **User call: with no ranged druid alive in the raid, a player counting, cat druids take Cyclone and Roots** while
  their mana pays for the shift back to Cat Form.
- **Order**: healers off the tanks nearest the kill target, other healers, the danger champion, champions off the tanks
  casters first, the rest in kill order.
- **Never on the kill target, a suspended, skulled, pulled, iced or grip-guarded champion, nor one in Bladestorm.**
  Cyclone or Banish makes a healer immune to the next grip and to the kill; CC on the suspended one blocks the latch's
  return.
- **Polymorph, Fear and Hex only on a champion no group member (CC bots aside) or its pet or guardian has as victim,
  selection or cast target, and with no group DoT.** In the pile they break at once: 417 casts once bought 4-7% fear
  uptime (25N).
- **A caster keeps its champion until the hold runs shorter than its own cast + 0.4 s**, unless moving off a non-healer
  onto a healer: its next cast ends the last one (29 of 39 Cyclones, freed on landing). A flat 2 s release failed both
  ways, hence the cast time.
- No CC cast that holds 2.5 s or less by DR (Cyclone's third step lasts no longer than its cast), and none by a caster
  with a melee champion it kites from within 30 yd: a warlock stopped to Fear with the Rogue closing and died.
- **The class CC nodes are zeroed** (`faction champions cc guard multiplier`): they cast at their own `cc target` or
  `rti cc`, and in a raid Polymorph reads only `cc target`, which any later attacker overwrites. **So is every DoT
  spread** at a champion but the kill target and the iced ones below: it breaks the CC on its first tick and keeps
  Polymorph, Fear and Hex off for its whole run.
- **DoTs on the iced melee champions. User call**, who accepts that the priest and the druid get chased more: Affliction
  and Demonology warlocks, Shadow Priests and Balance druids keep theirs there besides the kill target, since only 8% of
  champion health was lost off the kill target against 56-66% in recorded guild kills.
  - Never on another champion, **the un-iced Warrior included** (he must stay clear for Repentance, Blind and Freezing
    Arrow), a pet, or one under or about to get a hold a hit breaks.
  - Only the kill target below 15% mana, and for a warlock while it still owes the kill target a DoT, as its `… on
    attacker` nodes outrank its kill target DoTs. The druid's sit under its nukes, hence the extra `faction champions
    iced swarm` node. Immolate stays on the kill target.
  - DoTs that outlast the ice are left unguarded: 3 CC casts in 30 pulls met one.
- **Cyclone stand. User call**: a ranged druid hits the pulled healer and Cyclones the pack healer from one spot. The
  spot must stay in reach if that healer drifts 6 yd: farthest-from-the-pack first put it at the edge of reach, and
  re-picking on every drift had it walking 24-29% of the pull. "Kill target out" is latched, as the pulled flag flips
  whenever a champion steps near.

### Interrupts, dispels, AoE

- **Kicks wait for the last 600 ms of a cast. User call**, as in PvP; before, heals were kicked 6-10% in. One mage
  counterspells the kill target's heal: no class node interrupts a mage's own target.
- **Hellfire is interrupted at once** by one bot (`fc.kick`): the class nodes left the channel to bots targeting the
  warlock and 3 of 4 ran ~9 s.
- **AoE is suppressed, the raid's own splash included** (`faction champions suppress aoe multiplier`): Aegis cuts it, it
  breaks every Polymorph and Fear in the pack, and diseases rule a champion out for both. The guide exempts Death and
  Decay and Pestilence; the core doesn't confirm it. Area heals and buffs stay. What slips past a plain area check:
  - Magma Totem, Fire Nova and Explosive Trap with its Trap Launcher read as positive summons; Call of the Elements
    drops the bar's totems past their own veto.
  - Multi-target buffs and cleaves count: one Bladestorm on the kill target broke the CC on three casters, who killed
    both bots that pull lost. Starfall was the worst breaker, 87 holds in 15 pulls.
  - **No Fire Elemental Totem**: the Greater Fire Elemental keeps the unit its shaman had selected till it dies and no
    focus steers it; 61-71% of its time went on another champion, often one on CC duty.
- **CC dispels**: one dispeller per CC'd raider, since `party member to dispel` hands every dispeller the same first
  member. Healers first; only CC with 2+ s left; Silence and Strangulate count on healers only; roots and Psychic Horror
  aren't worth a GCD. Hex sets no `UNIT_STATE_LOST_CONTROL`, so silence is tested too. The champion's Repentance is
  **66008**, not the player's 20066: counting the latter, the duty took none of 24.
- **No magic dispel on an Unstable Affliction carrier**, class nodes included, and no Mass Dispel while one stands
  within 15 yd of its point.
- **Purge**, only by a non-healer shaman or priest who sees the champion: one strips the kill target of Hand of
  Protection and the buffs above **but Thorns and Nature's Grasp**; a second, or the first while the kill target carries
  none, takes Bloodlust, Heroism, Avenging Wrath and Hand of Freedom off a pack champion, melee on an ice duty first.
  Class Purge and Spellsteal are vetoed on champions, since Thorns alone kept every mage on 20%-mana Spellsteals.
  Tranquilizing Shot and Devour Magic stay.
- **Mass Dispel** only for Hand of Protection or Divine Shield on the kill target, else Divine Shield on the suspended
  champion, with 3+ s left. Not Ice Block (5 s against a 1.5 s cast). **Never on AoE fears or champion lust**, the
  guide's other uses: Psychic Scream costs little, Intimidating Shout can't be dispelled, and Thorns, HoTs and shields
  crowd the lust's draw.
- **Fears**: `RaidAntiFear` (Fear Ward, Tremor Totem) runs while a warlock, priest or warrior champion lives.
- **Champion AoE dodge**: Bladestorm and Hellfire only, the two a bot can see (auras on the caster).
  - **Toward a healer and out of every melee champion's swing reach**: 4 of the first 7 deaths of a pull came mid-dodge
    40-47 yd from the nearest healer, and one dodge ended in three melee champions. With no such spot the nearest clear
    one, as standing in a Bladestorm costs more than leaving heal range.
  - **A Bladestorm covers the warrior's walk ahead, toward his victim**: 118 of 238 ticks followed a dodge to a spot he
    walked onto.
  - A hard cast is broken for the dodge, as a bot mid hard cast runs no triggers (41 of those ticks). Never for a rooted
    bot: it can't walk out and only loses its channel.
  - Exempt: a melee kicker for a Hellfire's first 2 s, and a bot kiting that warrior, whose kite runs clear of him.
    Melee hold instead of reaching a target in a source, or the reach fights the dodge.
- **Totems**: one killer per champion totem; focus is blocked for it, as its settled duty returns false. **Never an ice
  duty DK**: the two duties retarget each other and a totem lived 23-35 s under it against 0-5 s.
- **Treants**: no node. No trace had a Balance Druid and the guide doesn't name them.

### Grips

- **The chain is the player's. User call.** The player targets a champion and types `pull`: a bot tank turns its `pull
  my target` into the chain, or with no bot tank any bot DK opens it, a DPS DK in the tank's place. Up to three bot DKs
  grip first, tank DKs before the rest, **and the player last, whose grip carries the healer farthest**. A 4th bot grip
  would land it past the far wall.
- **No chain opens on its own, and it is for the first healer only**: the others die where they stand. **Rejected**: a
  chain after each kill, which carried the healer 12-28 yd, she walked back and 1-2 champions died a pull.
- Posts: the tank line, then 54 and 78 yd down the lane from the landing centroid; a link stands at its post before its
  turn. **The grip passes the turn before its cooldown is read**, or each link is skipped as `cooldown` at its own grip,
  and the next waits for the landing.
- The generic DK pull can't serve: it opens with Icy Touch when Death Grip isn't castable, refuses a target already in
  combat, zeroes everything else while armed, and every bot tank answers it.
- **Outside an open pull, one DK grips only a kill target someone already pulled**, while under 45 yd off the pack or
  within 40 yd of another champion healer (45 is their heal reach plus the pack's spread). Its stand must bring the
  champion 12+ yd farther out: the old stand by the healers moved it 17 yd, every champion still within 40. No grip on a
  champion in the air: a stand derived from her mid-air spot was 25 yd off.
- **Grip guard**: nothing that roots, stuns, fears, confuses, charges or knocks back goes at a champion in the player's
  pull until 6 s after the last bot DK's grip, a grip duty's target or one in the air, and no area version of it while
  any guard is up. Pets' Charge and Gnaw go off **only while a guard is up**: a bot's cast of a pet spell flips its
  autocast, so off for the whole fight would lose them.
- **Wall grip. User call**: after the chain's grip, DKs grip melee champions to the wall (34-44 yd off centre) and slow
  them, and no bot grip undoes a raider's: none on a champion in the air in the last 8 s.
  - An ice duty DK grips only its own champion, only while it is on someone else, **and only if its Chains outlast the
    walk to the stand by 1 s with over 4 s left**: with the Chains due or gone (433 of 442 holds) the walk locked out
    the ice reach for a handful of grips, and one Rogue went 44 s unchained.
  - Any other DK takes one on a non-tank, healer victims first. One DK per champion, never the kill target, nor one
    rooted, CC'd, guarded or held by our breakable CC.

### Melee champions: ice, snares, peels

- **Ice duty. User call: no holders, the tactic is the kite.** Each bot DK keeps one melee champion in Chains of Ice on
  its Frost runes, the other CC goes elsewhere, the DK hits its champion till it turns on it, then kites.
  - **Order Retribution, Enhancement, Rogue, DK, Warrior** (user): Chains stops best those with no gap closer, and the
    Warrior charges every 10 s. With fewer DKs than melee champions the last in that order go un-iced. The kill target
    is dealt last.
  - **Rejected: holders.** Heroic has no taunt, so a hold lasted only while the champion's own pick preferred the
    holder, a median 5-29% of it, and every holder that kept its champion died with it.
  - Chains of Ice 45524: 1 Frost or Death rune, 20 yd, 10 s, a 95% slow easing 10% a second, so it is recast at 4 s
    left. Two Frost runes pay one every 5 s, hence `faction champions ice rune reserve`. The price: a DK tank loses
    Death Strike, and the DKs add no damage to the kill target.
  - **An iced champion gets no other snare, peel, CC or danger**: a stun or fear pops its trinket, which clears the
    Chains too. `faction champions ice guard multiplier` stops the class `hammer of justice on snare target`, which put
    39 of 79 on iced ones. Once the Chains lapse it is open again.
- **Snares**: a melee champion whose victim kites from it, or loose 20+ yd off the pack on a non-tank, gets one snarer:
  only a slowed chaser loses ground to a kite. `faction champions concussive guard` must list `concussive shot on snare
  target`, the name `CastSnareSpellAction` gives: the creators[] key `concussive shot` matched nothing, and the class
  put 65% of its shots on iced champions. No Earthbind Totem, which would take Tremor's earth slot from the anti-fear.
- **Peels**: one peeler for a melee champion within swing reach + 2.25 yd of a non-tank victim, for the Warrior with 2+
  of ours within 8 yd, and for **the danger champion** anywhere while not disarmed: the first of Rogue, DK, Retribution,
  Warrior that isn't iced, one not held first, as whichever was held, the next one topped the damage.
  - Repentance, Blind, Freezing Arrow and Death Coil are in on a **user call**. A CC a hit breaks, roots aside, only on
    a champion clear of our attackers and DoTs.
  - **User call: a Disarm or Dismantle on an iced Tauren (Broln, Narrhok)** whose victim is no tank, after every free
    champion: it trips neither trinket nor Chains, and iced Broln's Stormstrike and Lava Lash dealt 345k of his 748k in
    a wipe. The one exception to the ice rule.
  - **User call: a Disarm or Dismantle on the Hunter**, whatever his victim: it stops every cast and shot for 10 s, 5
    and 2.5, with no trinket and no DR shared with Polymorph or Fear. During Deterrence only from behind.
  - **User call: with no rogue and no tank warrior alive, a DPS warrior swaps to Defensive Stance** for that Disarm,
    only on the Hunter as kill target. Not on the Enhancement: a warrior's Disarm stops nothing of his.
  - No Nova or root within 12 yd of a pack tank (its Consecration breaks it at once), nor on a champion but the kill
    target with a DoT of the DoT specs. Other group DoTs don't refuse one: every Chains of Ice leaves Frost Fever.

### Staying alive

- **External defensives come early**: a focus kills a bot from full in 1-4 s, and the class node waits for 30% health.
  Two champions on a member at 60% or under, or **four on a non-tank at any health, counting those about to pick it**
  (focus clock), bring Pain Suppression, Guardian Spirit or Hand of Sacrifice; four on a non-tank bring Hand of
  Protection first.
  - **Hand of Protection leaves its holder suppressed, so they all move on at once.** It costs a caster nothing and a
    melee bot its swings, so melee get it **only at 50% or under**: at any health the Hands went at the pull before a
    hit, and with melee barred one died under 6-7 champions with a Hand ready 23 yd off. From one physical champion
    only, all three were gone in 30 s.
  - **Divine Sacrifice is cast for Divine Guardian** (20% less damage for the raid within 30 yd, 6 s) and cancelled once
    that is up, as its 30% redirect would drain the paladin.
  - Lay on Hands at 20% or under, one per member in 15 s: three class nodes once fired at one dying bot.
  - The class nodes for all of these and Hand of Freedom are blocked, or they go to the frontline melee first.
- **Hand of Freedom** goes to a rooted or snared kiter with its chaser within 15 yd, healers first: the DK champion's
  Chains caught 6 of 22 ranged bots that died.
- **Personal defensives fire on the predicted hit** (2 s of health loss run on 4 s, or 4+ champions on a non-tank), not
  on critical health. **A non-tank paladin's Divine Shield goes first and must be kept free**: Divine Protection and a
  self Lay on Hands leave Forbearance, and Avenging Wrath's 30 s marker locks Divine Shield, Divine Protection and Hand
  of Protection. So `avenging wrath` is held for tank and healer paladins, the class self `lay on hands` while the
  bubble is ready, and the global cooldown doesn't count as not ready. The class `shamanistic rage` is reserved too: the
  rotation spent it at full health.
- **Focus clock** (`FactionChampionsDefenceFocus`): the recount reads only threat list, health, distance and armour, so
  bots see it happen (2+ player entries moving over 1%) and predict the next pick from 1 s before it. An immunity up
  before the recount leaves the bot suppressed and they pick another; before this, covers came 1.2-1.8 s after a focus
  began.
- **Battle res**: healers, then tanks, **never a DPS** (4 of 6 once went to frontline DPS who died again in 7-28 s while
  healers stayed dead). The nearest druid that sees the corpse casts it, with at most one champion within 8 yd **of
  itself**: the res lands where it stands, not at the corpse. A dead bot's Reincarnation or Soulstone waits while 2+
  champions stand within 8 yd.
- **Heroic taunts are zeroed**, pet taunts too. The `Taunt` family holds the generic Death Grip, which would spend the
  duty's cooldown. Pet Growl is threat only and costs 15 focus.
- **Threat redirect**: Misdirection and Tricks on the main tank are vetoed, smart Tricks only when it resolves to him,
  since its 15% damage on a melee DPS is all it still gives.
- **Burst**: lust and every cooldown at the pull, per the guide, Fire Elemental Totem aside. The tank-held gate and
  `OffensivePotionTrigger` exempt the 28 entries (`NoTankCanHoldBoss`), as a tank holds a champion only by chance and
  the gate would stay shut.
- **Fire Resistance Aura on one bot paladin. User call** (fire is 7-8% of champion damage).
- **Trinket opener** (heroic): the bot whose ready instant AoE fear or Frost Nova reaches the most champions with their
  trinket up, 3+, casts it **where it stands**, so the next CC holds. The old opener walked to the pack, stalled, and
  every trinket went on single-target CC. Never with a grip-guarded champion in its reach.

### Moving

- **Stay put. User call**: a moving bot neither heals nor casts, so healers and ranged keep where they stand, and a
  healer steps off melee. On assigned stands healers moved 56-84% of the time and the raid healed 5.1-5.8k/s against
  10.6-11.2k/s taken. The step-off rests 3 s, or a champion that follows turns it into a kite.
- **Kite. User calls**: a bot kites until the chaser re-picks; every bot but tanks, healers and melee included; hops end
  in heal reach (30 yd of a living healer); an ice duty DK from its own champion.
  - **A crawling chaser (rooted, or at 60% speed or less) is kited only within its strike reach + 2.25 yd**, so its
    victim keeps casting till then; Retribution from 17 yd, as its Hammer of Justice goes out within 15. An iced Tauren
    hit within 2 s after 106 of 328 kites started inside his strike reach, 5 of 81 past it.
  - **Another bot breaks a chased bot's hard cast** (`fc.castbreak`), since a bot mid cast runs no triggers, only when a
    hop is open and the chaser would arrive first: 37% of melee damage on ranged and healers landed mid cast.
  - Hops are 15 yd, else 7.5: with 15 only, bots at the wall had none and recast until they died. None within 10 yd of
    another healer, as a chaser dragged onto one re-picks it.
  - **A healed hop not heading toward a chaser goes first**: those that closed were hit within 2 s 59% of the time
    against 31%.
  - A new hop lowers its own walk's `MOVEMENT_FORCED` booking, or it waits behind it. `faction champions kite hold`
    zeroes the reach nodes and charges, which would hand the chaser its gap back.
- **Sprint and Dash go on the kite. User call**; the class nodes are zeroed all fight, as they spent both on the opening
  run-in.
- **Nitro Boosts. User call: only to escape**, never to pre-position, when 3+ champions, 2+ melee, or one melee in
  contact start on a bot or are about to. They run as far from the melee as the boost goes **but only as far as heal
  reach allows**: 6 of 12 uncapped runs ended past 30 yd of every healer. Not under 30% health, where runs came too
  late.
- **Escapes. User call**: a healer or ranged bot with a melee champion on it inside its swing reach casts its first
  ready instant (`EscapeOrder`), CC before movement, Frost Trap included: the chaser walks over it on the
  kite.
  - An AoE only with no champion in its reach held by our landed breakable CC or grip-guarded; no fear or Dragon's
    Breath on the kill target, which would run the kill squad round the arena.
  - **No Frost Trap with an iced or guarded champion in the slick's reach**: Entrapment's root would free it of its
    Chains or end the pull.
  - Blink and the teleport land 12+ yd off **every** melee champion, not only the chasers: 17 of 82 teleports landed
    next to another one. The class `blink back` stays zeroed: it faces off the current target, not the attacker.
  - A parked warlock casts Demonic Circle: Summon before the pull.

### Start

- **Bot tanks are staged nearest, so a player starts the fight and every first pick is a tank**
  ([README.md](README.md#pre-pull-staging)). Staged on the landing centroid they started it at the release, before the
  human could open. All 10 first picks went on tanks, but at the 2 s recount 8 took melee bots 20-28 yd off holding
  healing threat.

The three definitions' ticks run in order: champion scan, defence duties, ball duties. A duty's "not casting" ignores
Auto Shot and a firing wand, which once kept hunters off snares and peels.

## Known gaps

**Left as is, user call**: casters join a melee champion's pick list through their own snares, peels, CC and self-heals
(Fel Armor, Vampiric Embrace, healthstones).

**Melee champions**

- Two bot DKs ice two; the rest get only the kite, snares and peels. Shadowstep and the DK's Death Grip get past Chains
  of Ice, Hand of Freedom and Cleanse strip it.
- Ranged stand where they are, within 28.5 yd of their target even when it is in the pack, so a champion passing or
  re-picking within its strike reach hits one before any kite (191 of 256 iced Tauren kites).
- A kite finds no hop when every turn leaves the floor or lands within 10 yd of another healer, mostly at the wall; the
  bot stands and its cast goes unbroken.
- A running Bladestorm ignores snares, roots, stuns and fears, so his victim has only the kite.
- Peels run dry on the un-iced Warrior: roots diminish, both Hammers cool, Freezing Arrow and Blind wait until nobody
  hits or targets him.
- No bot walks to peel the danger champion, and its order is fixed. The kill target loses its melee while they kite.
  Retribution's Hammer of Justice still lands despite the 17 yd kite.
- Frost Trap shares its 30 s cooldown with Freezing Arrow. Wyvern Sting, Gouge, Maim and Slow are never cast. No Ghost
  Wolf on a kite: no shaman here has the instant talent.
- The kill target's melee take any instant crowd AoE a champion brings to them.

**Damage and healing**

- Four healers heal 12-15k/s against 15-17k/s taken. Healing follows the generic lowest-health pick; only externals put
  healers first. The kill squad gets no healer of its own.
- **Bursts from full inside one sample have no answer**, nor do Dazed, the Warrior's Charge Stun and the casters, who
  take almost anyone within 50-57 yd: only CC and the kite hold them.
- The externals run out against the focus: three Hands of Protection every 5 min and a Pain Suppression every 3 min
  against a new victim every 1-2 s once one dies.
- Rebirth brings a healer back on low health, the top score at the next recount: all three of one pull died again within
  14 s. **Reincarnation's wait is too loose**: 3 of 6 died again within 10 s, as the casters pick the lowest health
  within 35 yd.
- A healer whose heal target is past its reach stalls until someone else is lower (`PartyMemberToHeal` adds 30 past
  HealDistance).
- `AttackersValue::hasRealThreat` drops only Polymorphed units, so outside this fight a Feared one still loops a healer
  through assist and `drop target`.

**CC, grips, dispels**

- With neither a ranged druid nor a cat, all CC breaks on damage. The cat's duty costs it: out of Cat Form 29% of the
  pull, 1.6M damage from 2.6M.
- Our CC still breaks on the bear tank's Maul (two targets with its glyph), a mage's Mirror Images, humans and their
  pets.
- Polymorph, Fear and Hex wait for a champion clear of our attackers and DoTs; on heroic the trinket breaks the first CC
  on each every 2 min.
- Without a DK bot nothing grips; with one bot DK and no human DK the champion stops ~27 yd off, inside its friends'
  heal reach. Other champion healers walk back into heal reach of a pulled one in 6-10 s; only CC keeps them off.
- A champion healer knocked 10+ yd in 1 s (Typhoon, Thunderstorm) counts as gripped. The grip guard keeps every stun and
  root off the player's pull for its 6 s tail, heals or not. Between pulls the kill squad's melee hold wherever they
  stand, the pack included.
- A Grounding Totem draws the next Cyclone or Counterspell before the duty kills it. A kick held for the last 600 ms
  that a lag spike misses lets the heal through.
- Cyclone, Blind and Intimidating Shout can't be dispelled and no node answers them. A dispel may take a DoT instead of
  the CC; the duty fires again next tick. An Unstable Affliction carrier gets no magic dispel at all.
- Unscored: the Hand of Freedom duty, the pre-pull Demonic Circle, the trinket opener, `fc.nextfocus`.

**Leave as is**: stage 6 closes the gate at the kill, so no latch is cleared; a later refresh would write its reset into
the next encounter's trace. Ball and Defence state is dropped whole at the fight's end, which writes nothing.

## Test runs

Scenario `totc-champions` ([raid test runs](../../systems/raid-test-runs.md)): Barrett's gossip
([README.md](README.md#test-runs)) with the Beasts and Jaraxxus set done, then DC engages the first kill-order healer on
the main tank. **DC types no `pull`, so no grip chain runs** and the healers die in place; a trace files under the first
champion engaged. Two tanks and four healers at 25, two and two at 10; the pick needs a DPS DK and a mage. Design A
brings three DKs (a blood tank and two DPS), B and C two DPS DKs; B has no cat, C no Balance druid. **Lineups are drawn
per instance, so compare a lineup with itself.**

**Done** at 25H, the 10H check passed (0/1/0 deaths). Baseline `9840f4b4f`: 30 kills of 30, clean 10/10/10, median 1
death, median kill 5:09. Without the DoTs beside the kill target (`9aed8c1b4`): 10/10/9, 30 deaths against 38, 5:15.
**Their gain is unproven**: health lost off the kill target rose from 8% to 13%, the target itself lost 4% less a
second, 2.6% faster in all, inside the noise.

**What wiped it last:** the four-melee lineup (Maz'dinah, Narrhok, Broln, Gorgrim) against B or C's two DKs, 4 of 10
clean on `82c682723` where every other lineup was 20 of 20. Iced Broln catches kiters and hits the ranged near his walk;
once a healer or two CC bots fall in the first 2 min the casters, Ruj'kah (Hunter) first, finish the raid. On the two
builds after, the raid beat it 17 of 17 with 0-3 deaths.

**Open leads**, both held back by the user:

- Ranged bots stepping 10 yd off Broln or Narrhok within his strike reach while he chases someone else: declined for
  now. It comes back if iced Broln still tops the four-melee lineup's deaths.
- A kiter whose only healed hops turn back toward its chaser hopping out of heal reach instead: not yet. Closing hops
  were 6% of all, hit within 2 s 64% of the time, and the last hop before 8 of 30 deaths; ask again if deaths rise.

## What a trace answers

`tools/botobs/bosses/faction_champions.py --help` lists the views. The rows, under `postmortem.py <file> --notes fc.`; a
duty's key sits on its bot and reads `0` on release:

| Key | Says |
|---|---|
| `kill`, `switch` | the kill target, per instance (at a kill the last one runs to the trace end); why the latch moved: `first`, `dead`, `immune`, `back` (the suspended one returned), `healer`, `skull`, `pulled`, `reset` |
| `cc`, `ccaura` | a CC duty's champion; keyed on the champion, the player's fear, stun or confuse aura on it, **the only record of CC on a champion**, roots not in it |
| `physical`, `totem`, `peel`, `danger`, `kick`, `cyclone` | the physical switch target; a totem killer's totem; a peel's champion; the danger champion; the Hellfire interrupter's warlock; the pack healer a Cyclone stand covers |
| `chain`, `link`, `linkskip` | the player's pull in flight; a DK's post from 1; a link skipped: `cooldown`, `gone`, `timeout` |
| `grip`, `wall`, `ice`, `iceoff` | the DK duties' champions; why an ice duty ended: `dk gone`, `chain link`, `champion dead`, `out of combat`, `kill target` |
| `opener`, `escape`, `kite`, `nitro` | the opener's spell; the escape instant; one row per hop (`, short` at 7.5 yd); a Nitro run: `focus N`, `melee N`, `contact N`, `next` |
| `castbreak`, `aoebreak` | a hard cast broken for the kite or the AoE dodge |
| `repick`, `nextfocus` | 3+ recounts within 500 ms; the member 4+ are about to pick |

- Bladestorm and Hellfire write `haz` circles. Counterspell, dispel, purge, Mass Dispel, snare, externals, Hand of
  Freedom, speed boosts and battle res have no probe: their nodes are in `act`, their casts in `cast`.
- **Invisible**: creature deaths, heals and auras but `ccaura`'s, a disarm included. A champion died when it left the
  snapshots mid-fight. A purge shows as its cast, never as the aura it took. Mass Dispel's row names no target.
- A CC broken between two samples shows nowhere, so `--cc`'s landed count is a lower bound; `--heals`' stopped heals are
  upper bounds; `--dots`' uptime is one too, read off the casts.
- A CC removed with time left was dispelled, broken by damage, or its holder died. `dmg` covers no pet, while the
  champions' 3+ check counts them.
- The reader's escapee seconds and `--ball` pack read off the landing centroid, not the moving pack centre. `--pack`
  reads stalls only with 10+ bots on the kill target.

## What it costs

The Defence and Ball refreshes run once per instance per ms, so nearly every bot pass pays one. Their member filters
test the member's own state (class, cast, control, distance) before `AiOf`, a hash lookup, and that before `IceDutyOf`,
which locks a mutex shared across instances.
