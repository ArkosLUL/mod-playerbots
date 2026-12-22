# Faction Champions

Raid-wide facts and the code layout: [README.md](README.md). Mechanics: `boss_faction_champions.cpp`;
lineup, release and kill credit: `instance_trial_of_the_crusader.cpp`.

## Lineup

The raid fights the other faction's champions: `ToCFactionChampions` in
`FactionChampions/Jobs/FactionChampionsCommon.h`, 14 per faction, same entries on every difficulty.
`EVENT_SUMMON_CHAMPIONS` rolls a new lineup each pull:

- **Healers**: Resto Druid, Holy Paladin, Disc Priest, Resto Shaman, minus 1 at random (25-man) or 2
  (10-man). Each removed healer adds its class's DPS spec (Balance, Retribution, Shadow,
  Enhancement), so no class brings both.
- **DPS**: Death Knight, Hunter, Mage, Rogue, Warlock, Warrior plus those hybrids; 10-man drops 4 of
  them at random.
- 25-man: 3 healers + 7 DPS; 10-man: 2 + 4. The warlock and hunter each summon a pet (Felhunter
  35465, Cat 35610): no Aegis, no kill credit.

They jump in `UNIT_FLAG_NON_ATTACKABLE` and `REACT_PASSIVE`; `EVENT_CHAMPIONS_ATTACK` releases them
4 s later and sets `IsEncounterInProgress`. Released, they idle (no AI out of combat) until a player
comes within 20 yd (`detection_range` 20; level 80 like the raid, so no level gap; 3D centre to
centre) or attacks one. The first to engage calls `SetInCombatWithZone` and starts the others on their nearest player
(`TYPE_FACTION_CHAMPIONS_START`, `SelectNearestTarget(200)`). The last champion's death gives kill credit and stage 6. A wipe
(`TYPE_FAILED` → `InstanceCleanup`) despawns them at stage 4; the next pull brings new guids and a new
lineup.

## Mechanics every choice rests on

- **Threat is assigned, never earned.** Zone combat adds every player at 0 threat. On engage, 2 s
  later, then every 8.75-9.25 s, `RecalculateThreat` resets each player holding **nonzero** threat on
  that champion (damage on it, or any heal, self-heals included, split over every champion) to
  10,000,000 × `mod_dist × mod_health × mod_armor`: health 2.0 above 40,000 current, rising to 6.0 near
  0; melee and pets `15/(10+d)` past 5 yd and the damage share armour leaves (`1 − A/(A+15232.5)`,
  the champion's level 80); casters `25/(d−10)` past 35 yd, no armour. So at the release each
  champion takes the nearest player, and a tank (~0.68 for melee, 2.0 for casters) keeps a melee
  champion only while plate DPS stand ~23+ yd off it, leather and mail ~38, a plate healer ~32,
  cloth ~60; casters take almost any raider within 50-57 yd. A plate DPS in melee range (~1.35-1.55)
  keeps one against cloth ~24-28 yd off and leather or mail ~13 (rescaled from level-83 figures, a
  tank at ~29.6k armour). A taunt lasts until the next reset, a threat redirect does nothing, and pets
  keep earned threat, which never nears a player's 10M x modifier.
- **The champions focus one victim together**: the same modifiers give every one the same pick, casters
  too (the lowest current health within 35 yd), and they stay on it until it dies or turns suppressed
  (`ThreatReference::ShouldBeSuppressed`: immune to their melee school, physical for all ten, so Hand
  of Protection, Divine Shield and Ice Block drop it from every champion; confused; or under a
  breakable stun), then all take the next. A recount moves one off its victim only past 110% of its
  score, or 130% for a new victim out of its melee range (`ThreatManager::ReselectVictim`). Retail
  also reset every 9 s and "frequently" ganged up on one raider (Warcraft Wiki), damage counted.
  25H (2026-10-17): each switch 1-7 yd off, a hurt bot taken from 19-21 yd; melee took 1.05M in
  the first 60 s, ~0.31M of it crowd AoE; the kill target had 2+ other champions within 8 yd in
  every sample. 25H 2026-10-22: 5+ champions on one raider in 77% of samples, each until it died;
  Smartface's Ice Block moved them 0.5 s later.
- **Taunt**: normal templates obey it with diminishing returns; heroic ones (`CreatureImmunitiesId`
  -13) are immune to taunt and Attack Me. Both are immune to charm.
- **Death Grip** 49576 lands on both: `spell_dk_death_grip` exempts the 28 entries from its boss
  check, the taunt and Attack Me effects of its 49560 bounce off a heroic champion while the dummy
  still makes it jump in front of the DK, leaving no aura and so no diminishing return. On normal
  the taunt aura shares `DIMINISHING_TAUNT` with every class taunt, so the fifth inside the window
  misses outright. The hit interrupts a cast. No rune cost, 35 s cooldown, 30 yd.
- **What cuts a grip.** The pull is the champion's own 57604 (`SPELL_EFFECT_JUMP_DEST`), cast with the
  grip: `Spell::CheckCast` refuses it on a rooted caster, and a root or stun landing mid-flight runs
  `SendMoveRoot` → `StopMoving`, ending the jump where it is. A stun already on doesn't block it (no
  `UNIT_STATE_ROOT`; `SetControlled` returns early). 25H 2026-10-19: a hunter pet's Charge (61685, root
  53148) refused or cut the bot DK's link in both pulls (3-4 yd carried), and a bot's Frost Nova cut the
  player's 22 yd short.
- **25H health**: the template's 3.23M (non-cloth) and 2.58M (cloth) times
  `mod-dungeon-scale`'s 1.3
  (`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_HEROIC_BOSS_HEALTH`, every champion
  being boss-flagged): 4.19M and 3.35M, as the traces show.
- **Champion's Aegis** 68595, on every champion via `creature_template_addon`: −75% AoE damage, all
  schools (aura 229), flat rather than stacking. The guide's advice follows: single-target only.
- **Diminishing returns as on players** (`CREATURE_FLAG_EXTRA_ALL_DIMINISH`): every CC category
  diminishes 10 s → 5 → 2.5 → immune, under the PvP duration cap, unlike most raid adds
  ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)),
  and a category resets 15 s after its last aura ends. `Unit::GetDiminishing` reads the level the
  next cast lands at.
- **Most CC breaks on damage.** Fear and Entangling Roots break once the damage since the apply
  reaches 2,652 (level-80 warrior base health 12,600 / 4.75, `AuraEffect::CalculateAmount`);
  Polymorph and Hibernate break on any hit (`AURA_INTERRUPT_FLAG_TAKE_DAMAGE`). Cyclone 33786 never
  breaks and makes the champion immune to everything. Raid DoTs, cleaves, Consecration and
  Retribution Aura reach every champion: on 25N (2026-10-16), outside Cyclones, the champions spent
  0.3 s in all more than 2 s past a hit, and 66 of 67 Fears ended within 30 ms of one, median 0.49 s.
- **Banish and Disarm.** The Resto Druid champion (34459/34469, heroic 35688/35716) is an elemental,
  so Banish (710/18647: stun plus school immunity, never breaks on damage) lands and Polymorph and
  Hex don't; the other three healers are humanoid. Disarm 676 (main hand, Defensive Stance only) and
  Dismantle 51722 (both hands) land on every champion: mechanic 3, `DIMINISHING_DISARM`, and heroic
  immunities (-13) hold only charm, taunt and Attack Me, so roots and fear land too. Main-hand swings
  keep full damage (`Creature::CalculateMinMaxDamage` halves its out-params before setting them). A
  disarm gates only what the script checks, rechecking every 5 s (`boss_faction_champions.cpp`):
  Warrior Bladestorm (not one running), Mortal Strike, Overpower, Sunder Armor, Shattering Throw,
  Retaliation; Rogue Fan of Knives, Blade Flurry, Hemorrhage, Eviscerate; Retribution Crusader Strike,
  Divine Storm; DK Frost Strike, never Death Coil, Icy Touch, Chains of Ice or Death Grip; Enhancement
  Lava Lash on the off hand and Stormstrike on both, so only Dismantle stops them and his off-hand
  swings, never his Earth Shock. The Hunter (34448/34467) casts and shoots nothing while ranged-disarmed,
  which both give (`myCanCast`, every update). His Deterrence 65871 (5 s, under 25%) parries everything
  from the front, a disarm too; its pacify stops his casts, not his triggered Shoot. DR applies on apply,
  so a CC the trinket breaks still costs its step.
- **One target per caster** for Cyclone, Polymorph, Fear, Banish, Hex and Entangling Roots
  ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).
- **Who kills**, 25H 2026-10-20, damage to the raid: DK 20% and rogue 17%, then rogue 19% (8 kills) and
  Retribution 17%; warrior, hunter and mage 13-15%. The four melee dealt 52-65%, the rogue steadiest at
  the top.
- **Exhaustion and Sated** (57723, 57724) last 10 min, outlive a pull and clear on death, so a raid
  lust under 10 min before the pull leaves none here: on 25N the Jaraxxus one, 7.9 min earlier,
  held the raid's to 2:09.
- **Heroic PvP trinket** 65547, 2 min cooldown, no DR check: breaks fear, stun, confuse or freeze (a
  frost root or stun; Polymorph, Cyclone, Intimidating Shout, Hungering Cold and Frost Nova included)
  the moment the champion's AI next updates, and clears every snare and root with it. Never on Chains
  of Ice and other snares, nature roots, silences, Disarm, Dismantle, Hex or Death Grip, and a silenced
  champion can't use it. Roots are not in `IsCCed`, so a rooted champion keeps casting. Its cooldown is
  the creature's own (`GetSpellHistory()->HasCooldown`), so bots can read it.
- **Their AoE needs a crowd**: Psychic Scream, Intimidating Shout, Hellfire, Arcane Explosion, Frost
  Nova, Bladestorm, Fan of Knives and Divine Storm fire only with 3+ of the raid within 5-10 yd of the
  caster (`EnemiesInRange`), so spreading denies them.
- **Never out of resources**: mana users regain a third of their pool every 4 s, energy users every
  1 s.
- **Boss-flagged** (`type_flags` 12 carries `CREATURE_TYPE_FLAG_BOSS_MOB`), so the burst gate treats
  every champion as a boss.
- **Helpful casts go to the most-injured friendly**: heals, Cleanse, Dispel Magic, Power Word: Shield
  and Hand of Protection all take `SelectTarget_MostHPLostFriendlyMissingBuff` (most health lost, in
  combat, within 40 yd, self included). In practice they land on the raid's kill target.
- **Snares**: none diminishes. In reach of a champion: Hamstring and Wing Clip (melee), Piercing
  Howl (10 yd round the warrior), Chains of Ice (20 yd, a frost rune), Frost Shock (25 yd),
  Concussive Shot (35 yd). Frost Trap and Earthbind Totem sit at the caster's feet (no Trap
  Launcher in 3.3.5). Hand of Freedom makes a champion immune.
- **Hand of Freedom 1044 on a raider** is immune to roots and snares (mechanics 7 and 11) and, with
  `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT`, strips those already on (`RemoveAurasWithMechanic`): the DK champion's
  Chains of Ice 66020 (a snare whose second effect roots for its 10 s), Entangling Roots, Frost Nova. Never
  Dazed 1604 (mechanic 27), 4 s from hits in the back on a runner.

## What the offence plays against

| Champion | Abilities |
|---|---|
| Holy Paladin | Flash of Light 1.3 s, Holy Light 2 s, Holy Shock, Cleanse; Hand of Protection (10 s physical immunity), 5 min; Divine Shield below 25% (12 s, 5 min) |
| Disc Priest | Flash Heal 1.5 s, Renew, Shield; Mana Burn 2 s; Psychic Scream below 50% with 3+ of the raid within 8 yd |
| Resto Shaman | Lesser Healing Wave 1.5 s, Riptide, Earth Shield; Hex; Heroism or Bloodlust 25-40 s in, as does the Enhancement Shaman |
| Resto Druid | Nourish 1.5 s, Regrowth 2 s, Rejuvenation, Lifebloom; Tranquility channel every 2-3 min |
| Mage | Ice Block below 25% (5 s, 5 min) |
| Warlock | Fear 65809 on a random player within 20 yd every 10-15 s |
| Shadow Priest | Psychic Scream 65543 with 3+ of the raid within 8 yd, every 30 s |
| Warrior | Intimidating Shout 65930 with 3+ of the raid within 8 yd, every 2 min |

The three fears, Divine Shield 66010, Ice Block 65802 and every CC the champions cast but Death Grip
have one id on every difficulty. 53 of the script's 121 ids remap, heals included, all in the client
DBC only.

**Tactics** (Warcraft Tavern, 25-man): kill healers first or the most dangerous DPS first, the
second by the guide's danger table — Rogue and Warrior S, Hunter A, Enhancement, Death Knight and
Retribution B, Warlock, Shadow Priest and Mage C, Balance D. Its death ball: DPS start across the room,
a tank runs in for the champions' attention (with everyone 40+ yd off they take the nearest), DKs grip
a healer as far off the pack as they can, chaining grips, and a second one once the first is near 20%,
an AoE CC burns the trinkets, ranged stay as far back as they can still hit, escapees are CC'd until
gripped back, and after two healers the raid finishes the clump. Among healers the Holy Paladin heals
most and his Cleanse strips the raid's CC; the Disc Priest's instants and dispels make her the next
to kill or chain-CC; the Resto Shaman's cast heals are interruptible but killing him is faster; the
Resto Druid, with no dispel, is least threatening. Mark every target (bots mark nothing and attack
directly), assign CC, and CC dangerous champions that are free: a Mage and a Warlock alternate
Polymorph and Fear on the healers not being killed, swapping at DR, and Banish or Fear the Resto
Druid. Keep melee champions off the raid: Chains of Ice and Death Grip, Hamstring and Disarm (no
Bladestorm while disarmed), Frost Trap, Entangling Roots, Frost Nova, Thunderstorm. Lust and every
DPS cooldown at the pull: each early kill makes the rest easier.

**Heroic raids** (warcraft.wiki.gg, Engadget 2009, mmo-champion threads, Sept-Dec 2009): one controller
per melee champion, away from the raid and the other champions, often a DK with Death Grip and Chains
of Ice ("if a kiter dies before his target is dead your raid will wipe"); trinket bait at the pull
(Hungering Cold, a Charge into Intimidating Shout, Psychic Scream), then real CC; a 50% healing debuff
on the kill target; a fear bomb when several champions converge, trinkets down. Kill order had no
consensus: healers first was most common.

**The bots' CC pipelines.** Every bot running `cc` casts its CC nodes on whatever its `rti cc`
names (`moon` by default), assigned or not. Warlock Fear and the druid's Cyclone, Entangling Roots
and Hibernate aim at `rti cc target`; the mage's Polymorph doesn't in a raid: `PolymorphTrigger` is a
`HasCcTargetTrigger`, which reads `rti cc target` only in a non-raid dungeon, and
`CastPolymorphAction` aims at `cc target`, whose scan lets any later attacker overwrite the marked
one. On 25N both assigned mages cast no Polymorph (49 `FAILED`, 11 `IMPOSSIBLE` rows). The druid's
`… on cc` nodes carry the `caster form` prerequisite, which drops cat and bear form (the 25N feral
left cat form for Cyclone); `BalanceDruidStrategy` swaps it for `moonkin form` on Cyclone and Roots,
so a Balance druid casts them in Moonkin Form.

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
| Death Grip (row 66017), Chains of Ice 66020 | DK, his victim 12-30 yd away: pulled in by 49560 on a hit only (an immune target stays put; Spell Reflection pulls the DK to the reflector), then rooted | 10 s | nothing |

Also Magic: Entangling Roots 65857 (Balance, random within 30 yd), Frost Nova 65792 (Mage below 50%,
3+ within 10 yd), both roots; Psychic Horror 65545 (3 s). Counterspell 65790 (8 s), Spell Lock 67519
(6 s) and Earth Shock (row 65973, 2 s) lock the school of the cast they interrupt, dispels included
(`Player::ProhibitSpellSchool`).

**Melee champions on a kiter** run at 8.0 yd/s (`speed_run` 1.14286; 25H 2026-10-23 late, p90 7-8) against
a player's 7, so running only holds a gap an escape, CC or snare opened. Still, a moving victim takes about half their damage, in contact
too (25H 2026-10-25, ranged: 3.7-4.5 against 7.9-8.2k/s; within 5 yd, unsnared, 2.9-3.6 against 5.0-8.7k/s).
Their melee range on a player is 5.1 yd, the Tauren Warrior's and Enhancement's 8.9 (combat reach 6.075
since `2026_11_06_01`, the rest 2.25), plus 2.66 yd while both move (`Unit::IsWithinMeleeRange`'s leeway):
7.7 and 11.6, their swing reach (`FactionChampionsSwingReach`, read live by every melee distance gate below
but the kite's), so a kite started inside it is hit as it starts. 25H 2026-11-22: those two swung from a median
8.1-11.3 yd, 52-94% of swings past 8, the rest from 5-7 (0-9% past 8).
Their weapon specials (range index 2, 5 yd) reach 3 yd past the swing reach while both move, 1 yd past the melee
range otherwise (`Spell::CheckRange` takes off `MIN_MELEE_REACH` 2, or twice that without the leeway): 10.7 and
14.6, their strike reach (`FactionChampionsStrikeReach`). Mortal Strike, aimed at the Warrior's victim, gets all of
it; Overpower and Sunder Armor wait for 5 yd plus both combat reaches, 12.6, and the Enhancement's Stormstrike and
Lava Lash go to his top threat within that 12.6, whoever he chases. 25H 2026-11-23, eight pulls, on moving bots:
Mortal Strike p90 14.0 yd (max 14.9), Stormstrike 12.3 (12.6), Overpower 12.3, white swings 12.0; an iced
Enhancement put 46-57% of his damage on raiders other than his victim, his ice DK included.
Gap closers on their victim: Warrior Charge 8-25 yd every 10 s (Charge Stun 65929), DK Death Grip 12-30 yd
every 35 s and Chains of Ice within 25 yd every 10-15 s, Rogue Shadowstep 10-40 yd every 30 s; Retribution none
(Hammer of Justice within 15 yd, 40 s).

**Unstable Affliction backlash.** The Warlock keeps Unstable Affliction on his victim (row
65812/68154/68155/68156). Dispelling it hits the dispeller with 65813 (row 65813/68157/68158/68159):
5 s silence plus 9,250-10,750 (10N, 25N), 11,563-13,437 (10H) or 13,875-16,125 (25H) shadow.

**Every dispel picks at random.** `Spell::EffectDispel` draws each removal from the target's eligible
auras, weighted by stacks: Purge and Dispel Magic take two, Cleanse one per dispel type, Spellsteal
one. So a magic dispel on a raider carrying Polymorph, DoTs and Unstable Affliction may take any of
them. Mana: Purge 8% of base, Dispel Magic 14%, Spellsteal 20%, Mass Dispel 33%; Tranquilizing Shot
8% on an 8 s cooldown.

**Champion buffs**, positive and Magic, mostly on the kill target: Renew, Power Word: Shield,
Riptide, Rejuvenation, Lifebloom, Regrowth (all remap), Earth Shield 66063 (2 min), Hand of Freedom
(row 66115/68756/68757/68758; the script names the 10H id), Barkskin 65860, Avenging Wrath 66011,
Heroism 65983 or Bloodlust 65980 (40 s, +30% haste on every champion within 100 yd; the
Enhancement Shaman's entry check compares against the Resto entry, so he always casts Bloodlust),
Thorns 66068 (10 min) and Nature's Grasp 66071 (45 s, roots whoever hits the druid). Thorns goes
to each champion in turn, so over a pull nearly every one carries a magic buff. Not dispellable:
Seal of Command, Shadowform, Dispersion, Cloak of Shadows, Deterrence, Icebound Fortitude,
Retaliation, Blade Flurry, Bladestorm.

**Immunity shields**, all mechanic 29 and Magic:

- **Divine Shield** 66010, Holy and Retribution below 25%, 12 s; **Ice Block** 65802, Mage below
  25%, 5 s. Immune to every school, so no Purge, Dispel Magic or Spellsteal lands.
- **Hand of Protection** 66009, 10 s: physical immunity only (aura 39 misc 1) and, unlike a
  player's, no pacify, so the champion keeps fighting. Holy 20-35 s into the pull, Retribution
  25-40 s, then every 5 min each; it goes to the most-injured friendly missing it within 40 or
  30 yd. Magic still lands, so a purge can take it.
- **Mass Dispel** 32375 (1.5 s cast at a point, in range within 30 yd plus the caster's own size):
  up to 10 friendlies within 15 yd, centre to centre, lose a magic debuff; enemies within 10 yd lose
  a magic buff (32592) and one mechanic-29 aura (39897, which ignores immunity). Whether that chain
  reaches a champion immune to Holy is unverified on this core.

**Crowd AoE.** `EnemiesInRange` measures `GetDistance2d`, which subtracts both combat reaches
(champions 0-2.6, players 1.5), and counts every unit on the threat list, pets included. A creature's
AoE hits centre to centre.

- **Bladestorm** 65947, Warrior, 3+ within 8 yd, every 90 s: 8 s aura ticking 65946 each second for
  50% weapon damage to all within 8 yd. Slows him 30%, to 5.6 yd/s.
- **Hellfire** (row 65816/68145/68146/68147), Warlock, 3+ within 9 yd, every 30 s: an interruptible
  15 s channel ticking 65817 (row 65817/68142/68143/68144) each second for 2,500/4,000/7,000/9,000
  fire (10N/25N/10H/25H) to all within 10 yd. The aura sits on the warlock.
- **Instants**: Fan of Knives (row 65955, 10 yd), Divine Storm 66006 (8 yd, 5 targets), Arcane
  Explosion (row 65800, 10 yd, every 6 s), Frost Nova, Psychic Scream and Intimidating Shout (above).
- **No ground AoE** but the Hunter's Frost Trap 65880, a slow: no Blizzard, Consecration or Death and
  Decay.
- **Measured, 25N 2026-10-16**: crowd AoE was 32% of champion damage to raid players (0.90M of
  2.79M), 97% of it on melee and tanks; Arcane Explosion alone 0.47M (20 casts, 6.7 victims each).
  Ranged and healers took 11% of champion damage; stacked (median 0.5 yd to the nearest raider), all
  13 were feared by the opening Intimidating Shout at 14.7 s. Every death was a melee's.

**Roster by size.** 25-man always fields exactly one paladin, one shaman, one priest and one druid
(the healer or its DPS spec), so Hand of Protection and lust come every pull; 10-man may lack any of
them.

**Totems and treants.**

- The Enhancement Shaman drops Grounding Totem 65989 (NPC 5925, 45 s), Windfury Totem 65990 (6112,
  5 min) or Tremor Totem 65992 (5913, 5 min) 10-20 s in, then every 30 s; health modifiers 0.05, 1.1,
  0.05. The raid's own totems share these entries, so tell them apart by owner. Same-faction
  creatures count as one party (`Unit::IsInPartyWith`), so within 30 yd Grounding (8178) draws the
  next hostile spell aimed at a champion, Windfury (8515) gives the champions 16% melee haste, and
  Tremor (8145) pulses fear, charm and sleep off them.
- The Balance Druid's Force of Nature 65861, 20-40 s in then every 3 min, summons three Treants 36070
  (health modifier 1.5) for 30 s, each attacking the nearest target within 200 yd.
- On 25N either comes only when its class's healer was the one removed.

## What the code decides

| Topic | Decision | Why |
|---|---|---|
| Kill order | Holy Paladin, Disc Priest, Resto Shaman, Resto Druid; then the casters: Hunter, Mage, Warlock, Shadow Priest, Balance; then the melee, held apart till last: Rogue, DK, Warrior, Retribution, Enhancement. Pets are never picked or CC'd | The guide's healers-first school: champion heals go to the most-injured friendly, the kill target. 25H 2026-10-22: casters dealt 41-50% of the damage and 15 of 22 healer deaths, the Hunter killed most. Pets carry no Aegis and no kill credit |
| Kill latch | `FactionChampionsKillTarget`, one grid scan per instance so every bot agrees, keeps its target while attackable. A healer pulled out of the pack (gripped: it moved 10+ yd inside 1 s, until back within 20 yd of the pack centre, which also clears the landing jump every champion makes at the start; and 20+ yd off that centre, no champion within 12 yd) takes the latch off one above 30% never pulled out (`pulled`), and `first`, `dead` and `immune` prefer one, farthest off the pack first; a kill target once pulled is kept. Otherwise on its death the best attackable champion takes over, else the best immune one. Turned immune to physical and magic damage both (Divine Shield, Ice Block, Cyclone), it is suspended for the best attackable other, if any (a newer suspension replaces it), and returns once attackable and no healthier than the current, a healer over a non-healer whatever the health. A healer the `first` or `dead` pick skips as immune is suspended the same way, so CC leaves it; an attackable healer takes the latch off a non-healer (`healer`). A player's skull (`GetToCHumanSkull`: alive, in combat, selectable, attackable) on a champion that can be hurt outranks all of this (`skull`); CC skips the skulled champion, immune or not. The pack centre starts at the landing centroid (`GetFactionChampionsLandingCentre`) and each refresh moves to the mean of the champions but the kill target within 20 yd of the last one; with none, round the champion with the most others within 15 yd | A per-bot, per-tick lowest-health pick splits the raid. A pulled healer is out of its friends' 40 yd heal reach, and a human DK's grip picks it too: 25H 2026-10-18, one gripped the Resto Druid out at 0.6 s while the bots stayed on the Holy Paladin in the pack. Divine Shield and Ice Block fire below 25%. Each half is asked apart: `IsImmunedToDamage` wants one aura covering the whole mask, and Ice Block 65802 is a physical aura plus a magic one. A player's skull wins; through the latch, Counterspell, purge, the physical switch and CC follow it too. The pack goes wherever its picks walk it, 32-40 yd off the landing spot on 25H 2026-10-19, so its centre follows. Champion healers carry no blink or charge, and a run covers ~7 yd/s, so only a grip moves one 10 yd in 1 s. 25H 2026-10-20, on distance alone: Thrakgar at 40% stopped counting as pulled when the DK champion walked up, and the latch went to a Resto Druid that had wandered off ungripped (99 → 72% in 59 s, no kill); likewise off Caiphus at 90%. 25H 2026-10-23 evening: at both second-healer kills Erin Misthoof sat under our own Banish or Cyclone (3-6.1 s a cast), the pick took the Hunter or the Mage, and she lived 95-138 s more off the latch, our CC's first candidate |
| Focus | Non-healers with no ice duty, tanks included, attack the kill target directly (`faction champions focus priority`, pet sent too). The rule `faction champions target guard multiplier` (the reader's name) zeroes `DpsAssist`/`TankAssist` exactly while that node has a kill target, or the bot has an ice duty. Healers take no target: `faction champions healer target guard multiplier` zeroes their `DpsAssist` while live | Assist makes its own pick and would take the bot off the kill target on any tick the settled focus node returns false. An ice duty DK hits only its own champion (Ice duty). Assist offers a Feared champion that `invalid target` drops the next tick, flipping a healer to the non-combat engine and back with no heal (`raid.healerengine`), and a healer's pick holds our Polymorph and Fear off that champion. 25H 2026-11-16: during Harkzog's Fear (1:03-1:13) all four healers looped, near no healing 1:04-1:10, Elemena and Hellflame died |
| CC | One duty per cast (`faction champions crowd control`, `ACTION_RAID + 3.4`, probe `fc.cc`), none for 1.5 s after the pull, while a human's opening grip lands and moves the kill latch. CC bots: dps mages (Polymorph), warlocks (Fear; Banish on an elemental or demon), ranged druids (Cyclone; with no ranged druid alive in the raid, a player counting, cat druids while their mana pays for it and Cat Form back, dropping Cat Form at the cast once off the global cooldown), dps shamans, Enhancement included (Hex). Candidates: healers off the tanks nearest the kill target, other healers, the danger champion (Peel), champions off the tanks casters first, the rest in kill order; not the kill target, a suspended, skulled, pulled or iced one (Ice duty), nor one the grip guard holds. None while CC'd 2+ s more, a CC cast at it is under way or it is in Bladestorm. A caster whose spell holds a champion longer than its own cast time + 0.4 s casts it nowhere else (Mechanics) unless moving it off a non-healer onto a healer, nor on that champion until its own runs that short. The caster: the spell landing (creature type, immunity) and holding over 2.5 s by DR (Cyclone's third step, 1.5 s, holds no longer than its cast), in range and LOS or up to 15 yd past the range, which it walks to 3 yd inside (stand released meanwhile; never from a Cyclone stand); in range first, then never-breaking, then the longest hold, which by DR prefers another group's spell on a champion coming out of one (Banish 6 → 3 s, then Cyclone), then the nearest. Polymorph, Fear and Hex only on a champion that is no group member's victim or selection (CC bots aside), cast target (a bot's Vampiric Touch or Unstable Affliction in progress shows only there) nor any member's pet's or guardian's victim, and with no group DoT. Released when a fresh one lands (over its cast time + 0.4 s left, so the caster's own fading one doesn't count) or 3 s pass with none going (6 s for a walk); a cast at a champion that stops being a candidate is interrupted. None for, and dropped by, a caster a melee champion it kites from (Kite) has as victim within 30 yd. Every difficulty | Guide: a Mage and a Warlock alternate Polymorph and Fear on the healers not being killed, Banish or Fear the Resto Druid. Ranking by hold gives that pair without fixed pairs: Polymorph 10 → 5 s, then Fear 10 → 5 s while Polymorph's 15 s DR resets. Breakable CC breaks at once in the pile (above); 25N: four CC bots spent 55-80% of the pull on 417 Fears and Cyclones for 4-7% fear uptime. 25H 2026-10-18: Cyclone druids alone, 2 Cyclones in 80 s, two mages and three warlocks idle. One caster per champion: champions diminish like players, so piling burns its DR. A Cyclone or Banish would make the opening grip's healer or the next grip's immune to Death Grip and to the kill; CC on the suspended one breaks or blocks the latch's return; one on the next kill target at its switch is an ordinary suspension. A Cyclone cycle, ~3 s of casting for 9 s held per 27 s, denies a third of the next healer's output (Thrakgar healed 10.4k/s alive) for ~11% of one druid's time, so it runs on normal too. The user's call (2026-11-23): with no ranged druid a cat takes Cyclone (Known gaps); Cyclone can't be cast in Cat Form, and a cat left short of the mana to shift back fights in caster form. The trinket breaks the first CC on a champion, so the next holds. 25H 2026-10-19: Pestilence and Death and Decay diseased nearly every pack champion (pull 1: 0 Fears, 1 Polymorph), and the stands kept the CC bots 40-58 yd from the champion healers (no duty 15-36 s), so they were held 9-31%. 25H 2026-10-20: a landed duty freed its bot for the next champion, so 29/39 and 39/43 of Druidica's Cyclones ended as its next landed (~1.3 s held) and it never hit the kill target in 80 s; Power's recast duty flapped every refresh on its own fading Polymorph (62 duties, 10 casts). Later, with a flat 2 s release: the next cast elsewhere landed 1+ s early and the healer exception sent Druidica straight back, so 12/18 and 10/15 Cyclones ended on its own next one; 3 went into Bladestorm. 25H 2026-10-25: Fel stopped to cast Fear with Maz'dinah closing 20 → 12 yd, and died. 25H 2026-10-29: a recast dealt at 2 s left was released as landed the next refresh, 70 of Fel's 84 duties under 0.3 s |
| CC casts | `faction champions cc guard multiplier` zeroes every class CC node (`CastCrowdControlSpellAction`) while live, and a DoT spread (`… on attacker`) at any champion but the kill target and those of the next row | The class nodes cast at their own `cc target` or `rti cc` picks (above); a spread DoT breaks the CC on its first tick and keeps Polymorph, Fear and Hex off for its whole run. 25H 2026-10-21: raid members and pets targeted the four casters 10-52% of their live time, 13 and 10 Polymorphs a pull |
| DoTs beside the kill target | Affliction and Demonology warlocks, Shadow Priests and Balance druids keep Corruption, Unstable Affliction, Curse of Agony, Shadow Word: Pain, Vampiric Touch, Insect Swarm and Moonfire on the melee champions an ice duty names (Ice duty), besides the kill target, through their class's `… on attacker` nodes: never on another champion, the Warrior included while nobody ices him, nor on a pet, an untouchable champion or one under or about to get a hold a hit breaks, Hex, roots and a player's cast included (`HoldBreaksOnDot`). `ToCRaidStrategy` answers the class pickers (`TargetValueExclusionType::DebuffTarget`) from `FactionChampionsDotExclusions`, for these specs in this fight only; the cc guard lets the same champions through. Only the kill target below `Playerbots.LowMana` (15%), and for a warlock while it still owes the kill target a DoT it can cast (8 s of life left by group damage). `faction champions iced swarm` (17.9, just under the kill target's Insect Swarm at 18) spreads the druid's Insect Swarm while it stands. Immolate stays on the kill target. Every difficulty | The user's call (2026-12-22), who accepts that the priest and the druid get chased more. The ban above exists for Polymorph and Fear, and an iced champion gets neither (CC, Peel); the un-iced Warrior needs to stay clear for Repentance, Blind and Freezing Arrow. 25H `9aed8c1b4`: 8% of champion health was lost off the kill target, against 56-66% in four recorded guild kills; 2.2-2.5 iced champions stood beside the kill target with three DKs, 1.6-1.8 with two, 57-71% of the time in these bots' reach. The warlock's `… on attacker` nodes (18.5-19.5) outrank its kill target DoTs (17-18), hence the gate; the druid's sit at 5.1-5.2 under its nukes and only fired while moving, hence the extra node. The priest fell to 12-14% mana in a third of the pulls, and Dispersion waits for 15%. Off a champion no longer iced the DoTs run on up to 24 s: 3 CC casts in 30 pulls came within 18 s of that, so nothing guards it beyond the CC and Peel rows' own DoT checks |
| Interrupts | One mage, first by guid within 30 yd and neither CC'd nor silenced, counterspells the kill target's helpful spell unless it is immune, only one `Spell::EffectInterruptCast` would stop, so the cooldown goes only on a stopped heal: a channel at once, a cast in its last 600 ms, starting no cast-time spell of its own while it waits (`faction champions counterspell kill target`, which re-checks the duty when it pops). `faction champions late interrupt multiplier` holds every class interrupt, silence and `… on enemy healer` node (the stuns too) on a champion's cast-time spell until its last 600 ms. Hellfire: one bot, the nearest with an interrupt that reaches the warlock, ranged first (Counterspell, Wind Shear, Silence, Strangulate, Silencing Shot, a felhunter's Spell Lock), else a melee kick, interrupts it at once, kept by its holder while that interrupt stays ready (`faction champions channel interrupt`, `ACTION_INTERRUPT + 4`, probe `fc.kick`) | No mage node interrupts its own target: there is no current-target counterspell, and every `… on enemy healer` node skips the bot's target. Rogue, shadow priest, warrior, paladin, warlock pet, DK and shaman already cover the kill target, their healer nodes the others. The user's call, as in PvP: a kick at the end wastes the cast; `ReactDelay` 100 ms leaves several ticks in 600. 25H 2026-10-19: heals were kicked 6-10% into the cast, and 3 of 4 Hellfires ran ~9 s: a negative channel, kicked only by bots targeting the warlock |
| AoE | Suppressed, the raid's own splash too: area spells (`SpellSplashes`), the multi-target actions (`MULTI_TARGET_ACTIONS`: Bladestorm, Sweeping Strikes, Cleave, Blade Flurry, Swipe (cat), Multi-Shot and the like, buffs included), the totem and trap summons whose spell reads positive (`SummonSplashes`: Magma Totem, Fire Nova, Explosive Trap and its Trap Launcher) and Death and Decay, Pestilence, Blood Boil, Consecration, Hammer of the Righteous, Avenger's Shield, Swipe (bear), Fire Elemental Totem, Searing Totem, Starfall and Call of the Elements with Magma or Searing Totem on its bar (`faction champions suppress aoe multiplier`); area heals and other buffs stay | Champion's Aegis. The guide exempts Death and Decay and Pestilence; the core doesn't confirm it. A Death and Decay or Consecration breaks every Polymorph and Fear in the pack, and Pestilence's diseases rule each champion out for both. 25H 2026-10-23: 6-7 Trap Launcher Explosive Traps a pull and 8 Fire Novas got past the positive-spell exemption. The Greater Fire Elemental (`npc_pet_shaman_fire_elemental`) attacks its shaman's selected unit at the summon and keeps it till it dies, which no focus steers, and that champion gets no breakable CC meanwhile (CC). 25H 2026-11-23, 24 pulls, the CC duty still blind to it: it targeted the kill target in 14-22% of its samples and another champion in 61-71%, often the next healer or a caster on CC duty, where Polymorph held a median 0.7 s (2.1 elsewhere) and Fear 1.8 s (3.8). None of the others skips a crowd-controlled target (`SPELL_ATTR6_DO_NOT_CHAIN_TO_CROWD_CONTROLLED_TARGETS` unset), and a Searing Totem takes the nearest attackable unit (`TotemAI`). Call of the Elements drops the bar's totems past their own veto: 25H 2026-11-23, 15 pulls, 20 Magma Totems, all an Enhancement bot's, whose bar holds it. 25H 2026-11-23, 15 pulls: raid cast rows naming a champion our Polymorph or Fear held, those ending it within 0.7 s in brackets: Starfall stars 111 (87), warrior Deep Wounds, Trauma and Blood Frenzy 79 (50; 47 in a Bladestorm, 24 after a Cleave), Searing Totem 51 (21), Blade Flurry 31 (26), Sweeping Strikes 29 (27); one Bladestorm on the kill target broke the CC on three casters 3-11 yd off, who killed both bots that pull lost. The kill target loses little: Bladestorm, Starfall and the extra hits land mostly off it, Heroic Strike takes Cleave's rage, and Blade Flurry's 20% haste goes |
| Burst | Lust and every cooldown at the pull, Fire Elemental Totem aside (AoE), per the guide (`ToCFactionChampionsBurstWindow` allows both). The base tank-held gate and `OffensivePotionTrigger` exempt the 28 entries (`BossHasNoStableVictim`) | Re-seeded threat lets a tank hold a champion only by chance, so that gate would stay shut |
| Threat redirect | Misdirection and Tricks on the main tank vetoed; smart Tricks only when it resolves to him | Threat is assigned; Tricks' 15% damage on a melee DPS is all it still gives |
| Fears | `RaidAntiFear` (Fear Ward, Tremor Totem, the earth totem guard) while a warlock, priest or warrior champion lives | Only they fear (above) |
| CC dispels | `faction champions dispel cc` (`ACTION_RAID + 3.5f`) gives each CC'd raider one dispeller. Counted, with 2 s or more left: Polymorph, Fear, Psychic Scream, Repentance, both Hammers of Justice, Hex, Wyvern Sting on anyone; Silence and Strangulate on healers. Healers first, then guid; Magic before Curse before Poison. A dispeller: a bot not CC'd, silenced or casting, within 30 yd and in LOS, whose class spell of that type is off cooldown and affordable; non-healers first, one raider each | The class `cure` nodes sit below `ACTION_RAID`, and `party member to dispel` hands every dispeller the same first member, DoTs included. A CC'd healer costs the raid most. Roots, Psychic Horror (3 s) or a 1 s remainder aren't worth a GCD. CC'd means `UNIT_STATE_LOST_CONTROL`, which Hex lacks: it only silences, hence both tests. An idle dispeller is the fastest, and an instant dispel can't double up. A kicked healer is idle, but its dispels share the locked school. The champion's Repentance is 66008, the player's 20066: 25H 2026-11-26, counting 20066, the duty took none of four Ret pulls' 24 Repentances, the class cures 20 |
| Unstable Affliction | Magic-removing dispels, duty and class `cure` nodes alike (Cleanse whatever type its node aimed at), skip its carrier (`faction champions dispel guard multiplier`); no Mass Dispel while a carrier stands within 15 yd of its point | The backlash above, and a dispel can't pick its aura. Mass Dispel's friendly half reaches the melee around the kill target, often the Warlock's victims |
| Purge | One purger purges the kill target while it holds Hand of Protection or a champion buff above but Thorns and Nature's Grasp (`faction champions purge kill target`, `ACTION_RAID`): first by guid of the non-healer shaman (Purge) and priest (Dispel Magic) bots with the spell off cooldown and affordable, and, while a kill target exists, within 30 yd of it and not CC'd or silenced. The next purger by the same election takes Bloodlust, Heroism, Avenging Wrath and Hand of Freedom off a pack champion within 30 yd, melee on an ice duty first. Class Purge and Spellsteal are vetoed on champions (`faction champions purge guard multiplier`); Tranquilizing Shot and Devour Magic stay | Guide: "a Shaman or Priest … spamming Purge or Dispel Magic on your kill target"; healers heal. Class purges fire on any dispellable buff on the bot's target, so Thorns alone kept every mage on 20%-of-base-mana Spellsteals. With those vetoed, a purger without a shot must hand the duty on; the first with one keeps it. 25H 2026-10-19: the champions' Bloodlust and Avenging Wrath (Malithas, top damage on Justice) went unpurged |
| Mass Dispel | A priest bot with it off cooldown, non-healers first, the first in range of the point (above) and in LOS, casts it on Hand of Protection or Divine Shield on the kill target, else Divine Shield on the suspended champion, 3 s or more left (`faction champions mass dispel`, `ACTION_RAID + 5`). Never on AoE fears or champion lust, the guide's other two uses | Guide: Divine Shield "can be Mass Dispelled". Ice Block lasts 5 s against a 1.5 s cast. Nothing else casts it here. Fears, 25N: Psychic Scream held 8 raiders 8.5 s in all, 4 of whom drew a dispel, and the costly Intimidating Shout (22 raiders, 87 s) can't be dispelled. Lust comes once a pull and the purge duty already takes it off the kill target; the hostile half draws one random magic buff per champion within 10 yd, where Thorns, HoTs and shields crowd the draw, and the Unstable Affliction guard blocks it in the ball |
| Hand of Protection | While the kill target is immune to physical and not to magic, physical attackers (non-healer melee, hunters) attack `fc.physical` instead (`faction champions physical switch`, `ACTION_RAID + 2.5f`, focus vetoed for them): kept while still eligible, else the first champion in kill order that is pulled and isn't the kill target, suspended, under breakable CC (`FactionChampionsCcProtected`) or physically immune. None: they stay | Casters keep the kill target, so `fc.kill` stays put. One in the pack would take the melee into it |
| Champion AoE | Dodge Bladestorm and Hellfire only, from within their radius + 1 yd, to 12 and 13 yd clear (`faction champions avoid aoe`, `ACTION_EMERGENCY + 6`, `MOVEMENT_FORCED`), to the first ring out with a clear spot within 30 yd of another living healer and out of every melee champion's swing reach whose walk crosses no other source, the one nearest the healers' centre; with none, the nearest clear spot. A Bladestorm reaches along the warrior's walk: from him toward his victim as far as he runs in 1.5 s, stopping at the victim or the aura's end; for his victim it stays round him. The spot holds until arrival, a 500 ms stall, 3 s, or it turns unclear (a Bladestorming warrior walks). A Hellfire's interrupter (Interrupts) ignores it for its first 2 s when its interrupt is a melee kick; a bot that can move ignores a Bladestorm whose warrior it kites from, and the kite runs from him clear of it. A bot inside a source it doesn't ignore, mid cast-time spell with over 300 ms left, has the cast broken, at most once a second (`fc.aoebreak`). A rooted or out-of-control bot gets neither dodge nor break. Melee hold instead of reaching a target that is a source or within radius + 1 + the bot's melee range of one (`faction champions aoe guard multiplier`, on `reach melee` and `set behind`) | The only two a bot can see, auras on the caster. Bladestorm slows him to 5.6 yd/s, and he walks at his victim (25H 2026-11-23, 24 pulls: median 5° off, p90 21°). A bot mid cast-time spell runs no trigger (`PlayerbotAI::UpdateAIInternal` waits the cast out). A rooted bot can't walk out, so the dodge only broke its channel. Same 24 pulls, of 238 Bladestorm ticks on others than his victim and the tanks: 41 on a bot casting since he came within 9 yd, with no dodge (Toczar died to one), 118 after a dodge to a spot he walked onto (Tocyal's death, window 22a). Guide: Hellfire is "quickly interrupted", and class interrupts already fire on a channel of the bot's target. A ranged interrupt reaches from the clearance; power and the GCD stay out of the kicker's test, or it would flip every swing. A reach back in fights the dodge, and the bot stands up to its melee range on the target's near side. 25H: 4 of the first 7 deaths of a pull came mid-dodge 40-47 yd from the nearest healer, and the melee champions follow anyway, so the walk goes toward heals; standing in a Bladestorm costs more than leaving heal range. 25H 2026-10-25: Hellflame dodged a Bladestorm into three melee champions, Trueshot Narrhok's for 8 s with him 2-3 yd behind |
| Grip chain | The player targets a champion and types `pull`. A bot tank takes it as the generic `pull my target`, which `RaidTrialOfTheCrusaderStrategy::OnTick`, before triggers, turns into the chain at the Faction Champions stage (`FactionChampionsTakePullRequest`, before the pull too) and ends as `pull end` would; with no bot tank a bot DK's `faction champions chain request` (the chat `pull` trigger, `ACTION_RAID + 4.7`) opens it on the player's target. Opening the open one again changes nothing; probe `fc.chain`, per instance. No chain opens on its own: the other healers die in place (Kill order). Links (`FactionChampionsGripChain.h`, native test `fc_grip_chain_test`): the bot DKs knowing Death Grip and in control at the open, tank DKs first then by guid, up to three, one per post (`fc.link`, DK → post from 1): post 0 on the tank line (a tank DK's stand, any other 3 yd behind it), posts 1 and 2 54 and 78 yd down the lane from the landing centroid. With no link, the pull still guards its champion while the player grips. Staging deals the same posts, a 4th or later bot DK beside post 1; the player grips last while a post is free. Each link (`faction champions chain grip`, `ACTION_RAID + 4.6`) walks to its post before its turn (staging holds it there before the pull). Its turn comes once the last grip has landed (300 ms, not in the air) or the link before was skipped: it grips from its own spot when in reach and LOS and, in combat, the grip lands the champion 12+ yd farther from the pack centre, else from 27 yd off it toward its post, else on the floor bearing farthest from the pack; at an immune champion it waits out its turn. A link's grip passes the turn before its cooldown is read. A link is skipped (`fc.linkskip`) when its Death Grip is over 3 s off (it tells the master), it's dead or out of control, or its turn lapses: 15 s for the first, 10 s after a grip or skip. A link's grip goes to nothing else (`faction champions chain grip reserve` zeroes the class `death grip`; no peel, wall grip or ice duty). The chain closes after the last link, the champion's death or a new pull | The user's chain, for the first healer: the bots' grips go out with no walk and the player's, last, carries it farthest; the user's call (2026-10-28): any bot DK opens it, a DPS DK in the tank's place, a 3rd bot DK extends it, bots before the player. A 4th grip would land the healer past the far wall, ~83 yd off. The generic DK pull walks to 29.5 yd, opens with Icy Touch when Death Grip isn't castable, refuses a target already in combat, and its multiplier zeroes everything else while armed; every bot tank answers it. 25H 2026-10-19: no DK tank opener existed, and Felesta spent her grips on peels. 25H 2026-10-21: no `pull` came after the first kill; the human's lone grip carried the next healer 22 yd, inside her friend's heal reach, and Liandra lived 120 s in the pack (98 → 11%). 25H 2026-10-22, with the after-kill chain: it carried her 12-28 yd, she walked back, and 1-2 champions died a pull. 25H 2026-10-25 to 10-28: Felesta, Obliteration, Deathsong every pull, each grip carrying the healer 28-30 yd, ending 72-82 yd off the pack. 25H 2026-10-29: each link was skipped as `cooldown` at its own grip, so it whispered a skip, the next link didn't wait for the landing and the guard tail ran from the open |
| Death Grip | One DK bot (no ice duty first, whose Chains would lapse while it walks, then lowest guid; in control, grip ready within 1 s) (`faction champions death grip`, `ACTION_RAID + 4.5`, latched in `fc.grip`). Never while a pull is open; then only a kill target already pulled out (a grip someone made) while under 45 yd off the pack centre or within 40 yd of another champion healer. Never on a champion in the air (`EFFECT_MOTION_TYPE` in its controlled motion slot). Elected afresh each tick until one holds, a DK gripping from its own spot first, else the lowest within 50 yd of the target. The stand is the DK's own spot when the target is in reach (30 yd plus both combat reaches) and LOS and 12+ yd nearer the pack centre, else 27 yd off it on the floor bearing farthest from the pack centre (16 bearings, within 44 yd of `ARENA_CENTER`). A walk to a new stand clears the DK's older booking unless a dodge holds it. Released on the grip's cooldown, a new target, the target out of reach of its own spot or past 29 yd of a far stand, or 8 s. The rule `faction champions grip hold` zeroes reach, set behind, flank, formation, follow, flee and the spell movers for the DK, and for a chain link still to grip; `faction champions kill squad wait` holds the melee meanwhile (Kill squad). All difficulties | Guide: grip a healer "as far from the other Champions as possible", chaining grips, and the next healer at ~20%; here the player calls each pull. Each grip carries it ~27 yd, a human's included; 45 yd puts it past its friends' heal reach plus the pack's spread. The grip also interrupts its cast. Melee joining before the grip stand in the pack. 25H 2026-10-18, the old 20 yd stand by the healers: it moved 17 yd, every champion stayed within 40 yd of it and another champion healer within 5.5-16 yd. The arena floor reaches 46 yd or more on every bearing ([README.md](README.md#arena-floor)). 25H 2026-10-18: the human gripped at 1.7 s and the bot 7.8 s later, `MoveTo` refusing its new walk 2.5 s on its own walk's COMBAT booking (`IsWaitingForLastMove`) before 31 yd of walking. 25H 2026-10-19: elected 0.2 s after the human's grip with the healer mid-jump 53 yd off, the bot walked 3.4-4.5 s to a stand derived from her mid-air spot; landed, she was 25 yd from its post |
| Grip guard | Guarded: the player's pull until 6 s after the last bot DK's grip, a grip duty's target, and any champion in the air. A spell that roots, stuns, fears, confuses, charges or knocks back, itself or one trigger or linked spell down (`FactionChampionsSpellHoldsTarget`), is zeroed at a guarded champion, and an area or self-cast one (Frost Nova, Intimidation, Shockwave) while any guard is up (`faction champions grip guard multiplier`, which also zeroes the class `toggle pet spell` then). CC skips a guarded champion, peels skip it and take no area spell meanwhile. A pet's holding autocasts (Charge, Gnaw) go off while a guard is up and back on after it, its taunts off for the fight on heroic (`faction champions pet autocast`, `ACTION_RAID + 6`) | What cuts a grip (Mechanics). The player's link came 3-4 s after the last bot DK's. Pet stuns are autocast only: a bot's cast of a pet spell flips its autocast, Spell Lock and Devour Magic aside, so off for the fight would lose them; unholy DKs and frost mages run `toggle pet spell` in combat |
| Wall grip | A bot DK knowing Death Grip and in control, not the grip duty's DK, nor a chain link still to grip, nor a pack tank without an ice duty, grips a melee champion to the wall (`faction champions wall grip`, `ACTION_RAID + 2.3`, `MOVEMENT_FORCED`, probe `fc.wall`): an ice duty DK its own champion while it's on someone else and the DK's own Chains of Ice on it have over 4 s left plus the walk to the stand and 1 s; any other one within 50 yd on a raider that's no tank, not on another DK's ice duty, healer victims first, then lowest health; one DK per champion, ice duty DKs first. Never the kill target, nor one rooted, CC'd, guarded (Grip guard), held by our breakable CC, or in the air in the last 8 s. The stand: 27 or 22 yd off the champion at 16 bearings, 34-44 yd off `ARENA_CENTER`, within 38 yd of a raid healer, clear of Bladestorm and Hellfire, a walk of 6 s or less (on an ice duty DK's own champion, one its Chains outlast as above), landing it 12+ yd farther from its victim; the one farthest from it. Taken only once Death Grip is ready by the arrival plus 1 s; the grip goes out within 1.5 yd of the stand, the DK fighting from there while it waits, then Chains of Ice once the champion lands (unslowed, 20 yd, a frost rune). Before the grip dropped on the cooldown, the stand past 29 yd of the champion, 8 s, or the champion gripped by someone else or off its victim; after it, once the champion is slowed or 4 s pass. The grip is marked at the cast with no refresh, which would see Death Grip on cooldown and drop the duty first. The rule `faction champions wall grip hold` zeroes what `faction champions grip hold` does until the grip goes out; no snare duty for that DK meanwhile | The user's call (2026-10-25): after the chain's grip, DKs grip melee champions near the wall and slow them, and no bot grip undoes a raider's. 25H 2026-10-25: the raid stood a median 16-24 yd off centre and the melee champions 26; the user's grips landed them 32-46 yd off, the floor reaching 44. The DK goes back to its job after, about 5 s at the wall per 35 s grip. 25H 2026-10-25 kill: 5 bot grips landed 32-38 yd off; 4 found the champion already slowed (Chains of Ice or Frost Shock in the 3 s before), one got its Chains. 25H 2026-11-22, with an ice DK's Chains due or gone: a champion running at its victim left the stand's 29 yd keep inside one refresh, so the duty was re-elected every refresh, and its forced walk to a stand past Chains range locked out the ice reach; 276 of 442 holds came with the Chains due, 157 with them gone for 2 grips (34 grips from 166 in their first 6 s), and one Rogue went 44 s unchained. 25H 2026-11-23, 15 pulls, the 4 s keep alone: 64 Chains lapses (181 s) followed an own-champion wall walk that ended without a grip, the DK released 22-27 yd off and past Chains range while the champion ran on at its victim, which killed a bot in two of them |
| Snares | A melee champion (DK, Warrior, Rogue, Enhancement, Retribution) whose victim kites from it (`FactionChampionsKitesFrom`: no tank, or the DK whose ice duty it is), or that is an escapee (20+ yd off the pack centre, not iced, victim no tank), not slowed (an iced one is), CC'd or immune to snares, gets one snarer (`faction champions snare`, `ACTION_RAID + 3.2`): healer victims first, then lowest victim health; the nearest non-healer bot, not on grip, wall grip or ice duty, not casting, with a ready snare in range (Hamstring or Piercing Howl, Chains of Ice, Wing Clip or Concussive Shot, Frost Shock) and LOS. The rule `faction champions concussive guard` zeroes the class Concussive Shot, listed by the name `CastSnareSpellAction` gives both nodes' action, `concussive shot on snare target` | Guide: keep melee champions "slowed or CC'd" and kite. A slowed champion takes longer to its next victim, and only a slowed chaser loses ground to a kite: 25H 2026-10-25, a snare reached the chaser within 4 s in 7 of 18 kites and 10 of 19. 25H 2026-11-22, six pulls: Auto Shot kept hunters off this duty (25 of its 154 casts), while hunters put 65% of their 350 Concussive Shots, nearly all from the class nodes, on iced champions and 13% on casters; a melee champion out of its Chains ran 6+ yd/s at a non-tank for 298 s, only 13% of it within 4 s of a raid snare cast (one that holds ends the run), the un-iced Warrior killing 9 on one roster. Later the same day, with hunters on the duty, 18-36%; the guard, then listing the creators[] key `concussive shot`, matched nothing, and the class still put 50 of 58 on iced champions on one roster. Frost Trap and Earthbind Totem need it at the caster's feet (above), and Earthbind would take Tremor's earth slot from the anti-fear |
| Peel | A melee champion not CC'd, rooted, iced or immune, within its swing reach + 2.25 yd (10, the Tauren two 13.8) of a victim that's no tank, the Warrior champion with 2+ of ours (pets too) within 8 yd, or the danger champion anywhere while not disarmed, gets one peeler (`faction champions peel`, `ACTION_RAID + 3.3`, probe `fc.peel`): danger first, then Warrior, then healer victims, then lowest victim health. The danger champion (probe `fc.danger`): the first alive Rogue, DK, Retribution or Warrior champion that isn't iced, the kill target, pulled or suspended, one not held (a player's fear, stun or confuse, or disarmed) first. The nearest bot not on grip or CC duty, not casting, with a ready spell and LOS: Disarm (Defensive Stance, not on an Enhancement) or Dismantle in melee on one not disarmed (an Enhancement in the off hand), Hammer of Justice on the danger champion short of its third stun step, else Repentance, Blind, Freezing Arrow (judged by its trap's freeze, 60210), Death Coil, Frost Nova within 9 yd, Entangling Roots (not a healer; a cat only on the CC row's terms) or Psychic Horror; a DK's grips go to the wall instead (Wall grip). A CC a hit breaks, roots aside, only on a champion that is no group member's victim, selection or cast target nor its pet's or guardian's victim, and with no group DoT; none its DR group would make immune. None on an iced champion, where a stun or fear would pop its trinket and the Chains with it, but a Disarm or Dismantle on an iced Tauren (Broln, Narrhok) within that reach of a victim that's no tank, after every free champion. The Hunter champion, not CC'd, guarded or ranged-disarmed, gets a Disarm or Dismantle the same way, whatever his victim, after every melee champion, during his Deterrence only from behind. While he is the kill target and no rogue or tank warrior is alive, a DPS warrior bot counts too when its global cooldown is clear and the rage it keeps through a stance change (Stance Mastery, Tactical Mastery) pays for Disarm: the peel casts Defensive Stance, the Disarm the next tick, and its class stance trigger takes it back once the peel ends, the 1 s stance cooldown first. No Nova or root within 12 yd of a pack tank, nor on a champion but the kill target with a DoT of the specs in the DoT row, which breaks it; none on a guarded champion and no Nova while a guard is up (Grip guard) | Guide: Chains of Ice and Death Grip, Hamstring and Disarm, roots, Frost Nova. Disarm keeps Bladestorm off; the user's call (2026-11-22): a disarm on an iced Tauren trips neither trinket nor Chains and gates his weapon abilities (Mechanics); 25H 2026-11-22, iced Broln's Stormstrike and Lava Lash dealt 345k of his 748k in a wipe where he killed 5. The user's call (2026-11-23): a disarm stops every cast and shot of the Hunter's for 10 s, 5 and 2.5 by DR, with no trinket and no DR shared with our Polymorph or Fear; 25H 2026-11-23, Ruj'kah dealt 14 of 66 killing blows, 8 as kill target, 5 of those with both rogues dead; the three pulls after, a rogue stood within 5.5 yd of him for 86-90% of his kill-target time. The user's call (2026-11-23): with no rogue alive and no prot warrior, a DPS warrior swaps stance for it; 25H windows 14-16, 9 of his 15 kill-target kills came with both rogues dead, three holds of 45-67 s with neither alive. Consecration and Death and Decay break a root at once. Other group DoTs don't refuse one: every Chains of Ice leaves Frost Fever (`spell_dk_chains_of_ice`), and on 25H `9aed8c1b4` 44 of 447 roots and Novas off the kill target landed on another class's disease, poison or Ignite, 29 of those on a champion an ice duty named. Every bot grip after the chain goes to the wall; the old grip back toward the pack never fired (25H 2026-10-25). 25H 2026-10-18: Malithas (Retribution) killed five casters 54-78 yd off the tanks, Narrhok (Warrior) likewise, against 30 snares and no root, Nova or Disarm. The danger order is the measured damage (Mechanics); 25H 2026-10-20 the rogue was held 18.5 s and 9 s of ~2 min, disarmed once, most of it on the frontline where no peel looked. Kill-squad rogues stay on the kill target, so only bots already in reach peel. 25H 2026-10-21: danger stayed on the rogue all pull while the DK dealt the most (21%), held 17 s and 0.1 s; in four pulls, whichever melee champion was held, the next one topped the damage. 25H 2026-10-23: the three melee champions dealt 57-61% of the damage under 0-7 s of our CC each; Repentance, Blind, Freezing Arrow and Death Coil were added on the user's call. Frost Trap goes to the chased hunter's own escape (Escapes) |
| External defensives | A group member holding none of the four or a physical immunity, with champions on it (not CC'd; melee within swing reach of it, the rest at any range) or about to pick it at their next recount (Focus clock), gets one caster (`faction champions protect`, `ACTION_EMERGENCY + 4`): healers first, then lowest health; casters non-healers first, best spell first. Hand of Protection (no Forbearance, 30 yd) for a non-tank with four on it, a melee one only at 50% or under; Pain Suppression, Guardian Spirit (40 yd) and Hand of Sacrifice (30 yd, not self, caster 50%+: it moves 30% of the damage onto the paladin) from four on a non-tank at any health, or two at 60% or under; one member per caster, in LOS. A non-tank with four on it that got none gets Divine Sacrifice from a free paladin bot with Divine Guardian, at 50%+, within Divine Guardian's radius of it, while no member carries Divine Guardian; cast on itself and cancelled once Divine Guardian is up (`FinishRaidCover`). The rule `faction champions divine sacrifice hold` zeroes the class `divine sacrifice` while live. Lay on Hands too: a member at 20% or under with any champion on it and none of the four, one per member in 15 s, from a free paladin bot other than it within 40 yd and in LOS, healers first, held until the cast goes out or 2 s; the rule `faction champions lay on hands guard` zeroes the class `lay on hands on party` (self stays) and `faction champions hand of protection guard` the class `hand of protection on party` | The melee champions focus together (above) and kill a bot in 1-2 s on 25H. Hand of Protection leaves its holder suppressed, so they move on at once; on a caster it costs nothing, on a melee bot its swings for 10 s. 25H 2026-10-19: every Hand went on melee DPS at 7-36 s and Pain Suppression and Hand of Sacrifice at 5-12 s, before anyone was low; Prayer (kill squad healer) took 66k from two melee champions with none left. The class protect node waits for 30% health (`party member to protect`). 25H 2026-10-20: each paladin's class node fired at one dying bot, three Lay on Hands on Totemist in 8 s, who died anyway. 25H 2026-10-21: the Hunter, Mage, Warlock and Shadow Priest together killed healers and ranged from full in 1-2 s, and no external went to any. The class raid cooldowns wait for `medium group heal setting`, but at most 2 members had 3+ champions on them at once: one Divine Sacrifice in two pulls, at 2:03. Divine Guardian (70940) is 20% less damage taken for the raid within 30 yd for 6 s; the 30% redirect would drain the paladin. 25H 2026-10-22: six of nine externals went to the frontline melee in the first 22 s, 1.2-1.8 s after their focus began, and none was left when the healers were focused from 0:41. 25H 2026-10-23, Hand of Protection still from one physical champion: all three went in the first 30 s, often against the Hunter on a healer at 63-100%, and 15-20 focus episodes after 1:00 had no cover. 25H 2026-10-25 kill, melee then barred: Totemist (Enhancement) died under 6-7 champions after 47 s with Holylight's Hand ready 23 yd off; Hellflame's only ready Hand was 31-49 yd off. 25H 2026-10-28, melee allowed at any health: Hands went to melee bots at the pull, before any hit (Mighty 0:01, Totemist 0:02-0:03), the predicted picks counting four on them |
| Hand of Freedom | A group member a champion rooted or snared (mechanic root or snare, so not Dazed), with a melee champion it kites from within 15 yd and no Hand of Freedom on, gets one from the nearest paladin bot with it ready, in control, not casting and on no protect duty (dealt first), within 30 yd and in LOS (`faction champions freedom`, `ACTION_EMERGENCY + 3`): healers first, then lowest health, one paladin each. The rule `faction champions freedom guard` zeroes the class `hand of freedom on party` while live | It strips the DK champion's Chains of Ice (Mechanics). 25H 2026-10-25: that root caught 6 of the 22 ranged bots that died; none of its 21 landings got a Hand, the class node's 13 going to melee, tanks, healers and two ranged |
| Personal defensives | A bot with 2+ champions as victim on it whose health loss over the last 2 s (sampled every 250 ms), run on for 4 s, would leave it under 25%, or a non-tank with 4+ on it (a hit just past that floor), casts `GetRaidPersonalDefensive`'s pick for that measured hit, physical when a physical champion is among them (`faction champions personal defensive`, `ACTION_EMERGENCY + 8.4`, interrupting its cast; `toc.personal`): a non-tank paladin's Divine Shield first, a mage's Ice Block with 4+ on it (ready on the GCD or mid-cast, only a cooldown or its excluded caster aura stops it), the champions about to pick it counted (Focus clock), then the weakest ready row (Divine Protection, Shamanistic Rage, Barkskin, Icebound Fortitude…), for a physical hit then Evasion, Deterrence or Pain Suppression on itself; none while one runs; on a lethal one Dispersion, the class immunity or a healthstone at 70% or under. The rule `faction champions avenging wrath hold` zeroes `avenging wrath` for tank and healer paladin bots; `faction champions self lay on hands hold` zeroes the class `lay on hands` for a paladin whose own Divine Shield is ready (known, off cooldown, no Forbearance 25771 or 61988); `faction champions personal reserve` zeroes the class `shamanistic rage` all fight | The class nodes wait for critical health, but focus takes 40-60% in 1-2 s, from full before the log shows a loss. Divine Protection's Forbearance locks out Divine Shield, and Avenging Wrath's 30 s marker Divine Shield, Divine Protection and Hand of Protection, on the tank and healer paladins the champions focus. 25H 2026-10-20: Divine Protection at 20-21%, Shamanistic Rage at 13-27%, Enraged Regeneration at 1%, no Divine Shield from Justice or Holylight. Later: the trigger fired at 52-89%, but 15/24 and 13/21 picks were a healthstone (the tank rows hold nothing physical for rogues, hunters or Disc priests); Justice's Avenging Wrath and Holylight's early Divine Protection left both without a bubble when focused. 25H 2026-10-22: `Castable` failed Divine Shield on the GCD (Divine Protection is off it), so Justice (0:03, just after a Hand of Sacrifice) and Holylight (1:30, at 100%) took Divine Protection and lost the bubble; three healthstones went at 79-90%. 25H 2026-10-23: Holylight's class self Lay on Hands at 23%, no champion on him, left Forbearance, and the focus 15 s later found no bubble. 25H 2026-10-29: the Enh rotation (medium mana, low health, T10 2-piece) spent Totemist's Rage at full health after Reincarnation, none left at its death 36 s later |
| Focus clock | Each tick, per champion in combat, its threat list against the last tick's: 2+ player entries moved over 1% (and 100,000) is a recount (damage and heal threat add a few thousand, Feint or Fade move one entry). From 1 s before its earliest next one (8.75 s) to 250 ms past the latest (9.25 s), a champion not under lost control is predicted to pick the top score (the recount's formula, over players with threat on it, online and not immune to physical), keeping its victim unless past 110% (new victim in its melee range) or 130%, counted only 10% clear of the runner-up. External defensives and Personal defensives count those as on the member. `fc.repick` notes 3+ recounts within 500 ms; `fc.nextfocus` holds the member 4+ are about to pick | A focus kills a bot from full in 3-4 s, and the externals and personals came 1.2-1.8 s after it began (25H 2026-10-22). The recount reads only the threat list, health, distance and armour, all visible to the bots; an immunity up before it leaves the bot suppressed, so they pick another |
| Battle res | The rule `faction champions battle res guard` zeroes the class `rebirth` while live; `faction champions battle res` (`ACTION_RAID + 4.2`) takes corpses (Corpse state, no res pending, no Soulstone), healers, then tanks, never a DPS; each gets the nearest non-tank druid bot, not casting, Rebirth ready and affordable, within 30 yd and in LOS, at most one champion within 8 yd of it (the res lands where the druid stands), skipping a corpse a res is already being cast on. Caster form first. A dead bot's self-res (Reincarnation, Soulstone) waits while 2+ champions stand within 8 yd of it (`FactionChampionsCorpseCrowded`, read by the generic `can self resurrect` trigger, since the dead engine runs no encounter rule) | The class target lists the master first, then healers, and takes a corpse inside the pack. 25H: every Rebirth fired within 1 s of a melee death, mostly 4-8 champions round the corpse, and each died again in 3-25 s. 25H 2026-10-20: 4 of 6 went to frontline DPS who died again in 7-28 s, and Holylight, Prayer and Tree then stayed dead; later, with one Rebirth kept back, all three still went to melee DPS, dead again in 13-32 s. 25H 2026-10-25 kill: Totemist's Reincarnation brought it back at 32% with 4 casters within 4-8 yd, dead 3 s later. 25H 2026-11-16: Druidica's Rebirth raised Elemena 5-6 yd from Harkzog and Ginselle, none round the corpse; dead 0.3 s later |
| Heroic taunts | The rule `faction champions heroic taunt guard` zeroes the `Taunt` family on heroic; `faction champions pet autocast` turns a pet's taunt or threat autocast off (Grip guard), which the non-combat `toggle pet spell` turns back on | Immune to taunt (above). The family holds the generic Death Grip, which would spend the duty's cooldown. Hunter pet Growl is threat only, which a pet never turns into a pick, and costs 15 focus a cast. 25H: 13 Righteous Defense and 44-46 pet Growls a pull |
| Start | Staging (`LayoutChampions`): bot tanks as forced duties on the line from the landing centroid to `ARENA_CENTER`, at the first 0.5 yd step 25.5+ yd from every landing slot (~30 yd out), extras 3 yd to alternate sides; non-tank DK bots knowing Death Grip 54 yd out on it (`grip`, the grip post, extras alike); everyone else 28+ yd from every slot and 3+ yd farther from each than the nearest tank stand. So a player starts the fight, and every champion's first pick is a tank | 23 yd aggro (above), plus the 2.5 yd a parked bot drifts before it walks back. 25H 2026-10-18: tanks staged on the centroid started the fight at the release, before the human could open. The grip post sits ~24 yd past the tank line, where the DK tank's grip drops a healer, so the bot DK grips with no walk; the player stands ~24 yd further, ~78 yd out, still floor: raid samples reach 85 yd on that line |
| Fire resistance | One bot paladin holds Fire Resistance Aura (README, Resistance) | The user's call. 25H 2026-10-19: fire was 7-8% of champion damage on the raid (Hunter 67985, Warlock 68150 and 68144, Enhancement 65974), against arcane 9-11%, frost 8-9% and shadow 5-10% |
| Ice duty | Each bot DK knowing Chains of Ice, in control and no grip chain link still to grip, keeps one melee champion in Chains of Ice (`FactionChampionsIceTarget`, probe `fc.ice`, DK → champion): dealt Retribution, Enhancement, Rogue, DK, Warrior, the kill target last, each to the nearest such DK. Kept while the DK lives on the map (a stun keeps it) until it turns a link, the champion dies or leaves combat, or the champion turns kill target while another melee champion is free; `fc.iceoff` notes why. The DK attacks it while it's on someone else (`faction champions ice target`, `ACTION_RAID + 2`; while our breakable CC holds it or a breakable peel is aimed at it, `FactionChampionsCcProtected`, it stops its own and its pet's attack and clears its target, assist still vetoed) and kites when it's the victim, a tank DK too (Kite). Chains of Ice (`faction champions chains of ice`, `ACTION_RAID + 2.47`, an instant above the kite, whose walk goes on after it) once its own is off the champion or has 4 s or less left (the slow near 35%), the champion not CC'd, held by our breakable CC, snare immune or in the air, in 20 yd and LOS, a Frost or Death rune ready; out of range or sight it walks to 15 yd off the champion on its own side, turning up to 90° for the floor and the AoE (`faction champions ice reach`, `ACTION_RAID + 2.44`, under the kite), re-aimed once that spot drifts 3+ yd off the booked leg, over whatever booked it. The rule `faction champions ice rune reserve` zeroes Icy Touch, Obliterate, Howling Blast, Death Strike, Scourge Strike, Death and Decay, Unbreakable Armor, Army of the Dead and the class Chains of Ice for it, and no snare duty takes it; `faction champions ice hold` zeroes formation, follow, flee, run away and random moves, which would drag its champion onto the raid. A champion with an ice duty and that DK's Chains on it (`FactionChampionsIced`) gets no other snare, peel (a Tauren's disarm aside, Peel), CC or danger, nor the class `hammer of justice on snare target` (`faction champions ice guard multiplier`), is no escapee, and its victim's kite waits till it's near (Kite); once the Chains lapse it's open to them again. The pack purger takes an ice duty champion's Hand of Freedom first; the DK wall-grips only its own champion (Wall grip) | The user's calls (2026-10-28): no holders, the tactic is the kite; each DK keeps a melee champion in Chains of Ice on its Frost runes, and the other CC goes elsewhere; the DK hits its champion till it turns on it, then kites; Chains stops best the ones with no gap closer (Ret, Enh), then the Rogue (Shadowstep) and the DK (Death Grip), the Warrior charging every 10 s last; with fewer DKs than melee champions the last in that order go un-iced (2026-11-23). Chains of Ice 45524: 1 Frost or Death rune, 20 yd, 10 s, the slow 95% easing 10% a second (`spell_dk_chains_of_ice_aura`), Frost Fever with it; two Frost runes at 10 s each pay one every 5 s. The trinket fires only on fear, root, stun or confuse (Mechanics), so Chains never sets it off; the holy paladin champion's Hand of Freedom (25 s) and Cleanse (10-15 s) go to its friend with the most health lost, the Rogue's Cloak below 50%, the Ret's Divine Shield below 25%. Holders, 2026-10-23 to 10-28: heroic has no taunt, so a hold lasted only while the champion's own pick preferred the holder. 25H 2026-10-28, three wipes (22, 27, 28 deaths) against the 10-25 kill: melee champions did 45-64% of the champion damage behind the first 8 deaths (kill 31%), a champion was on its holder a median 5-29% of the hold (kill 57%), the loose ones killed the soft targets (Prayer, Hellflame, Tree, Agony inside 9 s), every holder that kept its champion died with it, and the Ret and Enh champions, with no gap closer, did 17% and 26%. 25H 2026-11-22, six pulls: that class node put 39 of its 79 Hammers on champions on iced ones; nine pulls: 38 trinkets went off on iced champions (Hammer of Justice 9, Psychic Scream 7, the ice DK's own ghoul's Gnaw 5), the DK's Chains back a median 0.5 s later, no death within 10 s |
| Release | Bot tanks staged nearest take every champion's first pick | The release pick is the nearest player, and his hits seed the champions before the 2 s recount. 25H 2026-10-18, staged on the centroid: all 10 first picks on tanks, then at the 2 s recount 8 took melee bots 20-28 yd off holding healing threat (Healing Stream, Divine Storm) |
| Stay put | Healers and ranged bots, no tank, keep where they stand: the rule `faction champions stay put` zeroes set behind, flank, formation, follow, flee, run away, random moves, charges, blinks and disengage. Only a dodge (Champion AoE), a Nitro run, a kite (Kite, healers too), a CC walk, the Cyclone stand, `reach spell` or `reach party member to heal` with the target out of range (both held while kiting), or a step-off moves one. Step-off: a healer not casting, rooted, stunned or kiting with a melee champion not under lost control within its swing reach walks 10 yd away from them (±45°, ±90° to stay on the floor and clear of Bladestorm and Hellfire; `faction champions step off`, `ACTION_RAID + 2.4`), latched to arrival within 1.5 yd or 2.5 s, then none for 3 s | The user's calls (2026-10-23): a moving bot neither heals nor casts, and a healer steps off melee. 25H 2026-10-23, healers stood 26-30+ yd off the held champions and ranged on slots off the kill target: healers moved 56-84% of their live samples (61-65% on the stand alone), ranged 27-29% on theirs, and the raid healed 5.1-5.8k/s against 10.6-11.2k/s taken; the 25N kill's healers moved 8-16%. The 3 s rest keeps a champion that follows from turning the step into a kite. 2026-10-23 late, ranged DPS stood a median 13-16 yd from the nearest melee champion, within 8 yd 21-35%, and moved 5-7% with one on them that close |
| Cyclone stand | A ranged DPS druid bot knowing Cyclone, once the kill target has been out (latched: `FactionChampionsIsPulled` flips each time a champion steps near it) and a champion healer is left in the pack, stands on the 20, 26 or 30 yd ring round the kill target (every 15°, floor and clearances) within Cyclone reach (its range with talents plus both combat reaches, less 2) of the pack healer nearest the kill target (probe `fc.cyclone`): one still in reach after the healer drifts 6 yd first, then one in reach, each farthest from the pack centre then nearest the druid; with none in reach, the spot nearest that healer. Kept while the kill target and healer stay the same, the healer within that reach of it, the kill target within 36 yd and the spot clear (`faction champions cyclone stand`, `ACTION_RAID + 1.9`). It takes no CC duty it would walk to meanwhile, and has no stand while it holds one | The user's call: hit the pulled healer and Cyclone the healer in the pack from one spot. 25H 2026-10-20: its slot past the kill target sat 35-60 yd from the pack healers, so every Cyclone was a walk in and out. Later, farthest-from-the-pack first put the stand at the edge of reach: both in reach 28% and 50%, the healer at a median 26 and 22 yd against 23. 30 yd is inside Wrath's 33 with Nature's Reach. 25H 2026-10-23, re-picked on every 6 yd drift: the druid walked 24-29% of the pull |
| Kill squad | Every focus bot: ranged, melee holding no champion, tanks included. The rule `faction champions kill squad wait` zeroes `reach melee` and charges for those melee while the player's pull is open or a grip duty is on a kill target still in the pack; ranged then hit it from their slots | The pulled healer takes the latch when it lands, so melee going in earlier stand in the pack it leaves. With no later chains the other healers die where they stand (Kill order). 25H 2026-10-22, the old wait for each healer to be pulled out: the squad held 94 s at 13 yd while the next chain failed; 99 → 87% |
| Nitro Boosts | Only to escape: a bot with them (enchant 3606) that is no tank, not rooted, stunned or on a CC duty, at 30% health or more, with 3+ champions, or 2+ melee champions, as victim on it (not CC'd), one such melee champion within its swing reach unrooted and unslowed (`contact`), or named by `fc.nextfocus`, boosts away from the melee on it (else all on it, else those within 30 yd): straight or 30-120° off, on each bearing the farthest floor spot clear of Bladestorm and Hellfire up to the boost's reach (run speed × 2.5 × 5 s, ~87 yd), stepping back 5 yd, 15 yd at least, for a non-healer 10 yd off other healers, and in heal reach as the Kite's hops; the one farthest from every melee champion, a tie to the longer run. Latched to arrival or the boost's end (`faction champions chased`, `ACTION_RAID + 2.5`, `MOVEMENT_FORCED`). Each run notes `fc.nitro` | The user's call (2026-10-23): no boost to pre-position, only when several champions start on a bot; 2026-10-25: run as far from the melee as the boost goes, then (after the kill) only as far as heal reach allows: 6 of 12 runs that pull ended past 30 yd of every healer. 25H 2026-10-25, the old 25 yd run: a median 24 yd of the boost's ~87, the chaser back within 3-20 yd in about half; one melee chaser in contact, which the kite can't shake, never set it off. 25H 2026-10-22: 9 of 30 uses were the frontline's walk in at the pull; chased runs at full health shed one melee chaser (the bot lived 20-80 s), late ones at low health died within 8 s (10 of 21). 25H 2026-10-23 evening: casters died 3-8 s after two melee champions reached them, before a third came |
| Escapes | A healer or ranged bot, no tank, in control and not silenced, with a melee champion (not CC'd) that has it as victim within its swing reach, casts its first ready instant (the nearest below: the one deepest inside its reach), CC before movement (`FactionChampionsEscape`, `faction champions escape`, `ACTION_RAID + 2.6`, instants before the Nitro run they free up, a cast in progress interrupted; `fc.escape` notes the spell): a mage Frost Nova, Blink 20 yd away from every melee champion within 15 yd (±30°, ±60°, ±90°, on the floor clear of Bladestorm and Hellfire, the landing farthest from them and 12+ yd off all), Dragon's Breath facing the nearest; a warlock Shadowfury on the nearest, Demonic Circle: Teleport when the circle (62388 up, within 40 yd) is 12+ yd farther from them, 12+ yd off every melee champion and clear, Howl of Terror if talented instant, Death Coil on the nearest; a priest Psychic Scream; a hunter Frost Trap at its feet (13809, armed 1 s on, a 10 yd 50% slick for 30 s) with no iced or grip-guarded champion in the slick's reach (12.6 yd, the Tauren two 16.5), whom Entrapment's root would free of Chains or end the pull of, then Disengage with the nearest inside its standing melee range (5.1, the Tauren two 8.9), facing it, the landing 15 yd behind clear. An AoE goes only with no champion in its reach (radius + the champion's combat reach, per the core's area search) held by our landed breakable fear, stun or confuse (a duty still casting or a root peel doesn't count) or grip-guarded, a fear or Dragon's Breath none on the kill target (a fear would run the kill squad round the arena). Before the pull a warlock parked on its Champions staging stand casts Demonic Circle: Summon 48018 when it has none or under 60 s left of its 6 min (`faction champions demonic circle`, `ACTION_RAID + 1`). The class `blink back` stays zeroed (Stay put) | The user's calls (2026-10-23 evening; Frost Trap 2026-10-29: the chaser walks over it on the kite). Casters died 3-8 s after two melee champions reached them, mostly the DK, Warrior, Ret and Rogue; no Blink went out (Stay put zeroes the class one, which faces off the current target, not the attacker), the AoE ban vetoed Frost Nova, Dragon's Breath and Shadowfury, and Psychic Scream and Howl of Terror were never tried. Warlocks fought a median 16-34 yd off their pre-pull spot, inside the teleport's 40 yd. 2026-10-23 late: 12-14 a pull; teleports that kept 26-58 yd made the chasers drop the bot within 2-9 s, a bot that stood or walked back to reach its target was caught in 2-7 s; Blink gained 11-21 yd and once landed past the pack; no Frost Nova or Shadowfury, the gate then counting unlanded duties and Entangling Roots peels; Psychic Scream left the chasers 2-4 yd off. 25H 2026-11-22, a flat 8 yd gate: the Tauren two hit mages, warlocks, priests and hunters with no champion within 8 yd on 48 of 74 swings, the rest on 7 of 105; a Tauren chase parks at 8.1 yd (both reaches + 0.5), just past it. 25H 2026-11-23, 18 pulls, the circle checked against the chasers in reach only: 17 of 82 teleports landed within 12 yd of a melee champion (Blink 1 of 122), one 9 yd from the Enhancement also on the bot, dead 0.6 s later |
| Kite | Every bot but tanks, not rooted, stunned, on a Nitro run or a CC duty, with a melee champion it kites from (`FactionChampionsKitesFrom`: it has the bot as victim; a tank kites only its own ice duty champion) within 30 yd, however close, a crawling one (rooted, out of control or at 60% run speed or less) only within its strike reach + 2.25 yd (13, the Tauren two 16.8), a Ret 17 at least (its Hammer of Justice goes on its target within 15), hops away from them (`FactionChampionsKite`, `faction champions kite`, `ACTION_RAID + 2.45`, over the step-off, a cast in progress interrupted, `MOVEMENT_FORCED`; `fc.kite` per hop). A bot mid hard cast runs no triggers, so any bot's refresh breaks the cast (`RequestSpellInterrupt`, `fc.castbreak`, at most once a second per bot) once a chaser the kite counts would reach it before it lands (gap minus strike reach within its run speed times the time left), the bot free to kite and a hop open: 0 to ±120° at 15 yd, else at 7.5 (`, short` on its note), on the floor clear of Bladestorm and Hellfire, not within 10 yd of another raid healer (a chaser dragged onto one re-picks it); of those within 30 yd of another living healer (`KITE_HEAL_REACH`, the Hands' reach) or nearer one than the bot is now, the farthest from every melee champion, else the one nearest a healer; a healed hop not heading toward a chaser it counts (cosine over 0.1) comes first, at either step; latched to arrival or 2.5 s, dropped once none is within 30 yd. A new hop first lowers its own walk's `MOVEMENT_FORCED` booking in flight one step, restored when nothing issues. While one is within 45 yd, the rule `faction champions kite hold` zeroes `reach spell`, `reach melee`, `reach party member to heal` and charges, which would hand the chaser its gap again. Speed boost (`FactionChampionsSpeedBoost`, `faction champions speed boost`, `ACTION_RAID + 2.48`, under Nitro, whose faster boost overrides it, over the kite): a rogue's Sprint or a Cat Form druid's Dash (+70%, 15 s, 3 min, no GCD) with one it kites from within its swing reach not rooted, slowed or stunned, none as fast on it yet (Nitro's included, same aura type), not rooted, stunned, on a Nitro run or a CC duty. The rule `faction champions speed boost guard` zeroes the class `sprint` and `dash` all fight, the opening run-in included | The user's calls: kite until the chaser re-picks (2026-10-24); every bot but tanks, healers and melee included (2026-10-25), hops ending in heal reach (2026-10-25), an ice duty DK from its own champion (2026-10-28): an iced champion crawls, so its victim keeps casting till it's near. Cloth 30 yd off loses the re-pick to a plate DPS in melee range (Mechanics), and a moving victim takes about half the chaser's damage, in contact too (What the defence plays against). 25H 2026-10-23 late, every escape that kept 26+ yd made the chasers switch within 9 s. 25H 2026-10-25: ranged kited a median 21-22 yd off (8-15 before); melee bots, the melee champions' main victims (~1,100 samples a pull against 80-250 per other role), moved 2-7% of that time. A walk (7 yd/s) only gains on a slowed chaser (8 yd/s); the class Sprint and Dash, keyed on a target out of melee, went on the opening run-in, 3-4 a pull, and once in two pulls on a chased bot (the user's call 2026-10-25: use them on the kite). 25H 2026-10-25 kill: 30 of 53 kites ended past 30 yd of every healer, most at the wall; Justice and Malediction died there on 13-29k healing in their last 10 s. 25H 2026-10-29 kill: iced 94% of the pull, the Ret still did 20% of champion damage, 340k of 458k within 10 yd; all 9 of its Hammers of Justice landed, one on Totemist at 7 yd, dead 1.8 s later. 25H 2026-11-16: 37% of melee champion damage on ranged and healers landed mid hard cast; Power began Frostbolt at 44% as the DK and Ret turned on it 9-14 yd off and died before it landed. 25H 2026-11-22, a flat 10 yd crawl reach: the chaser hit within 2 s after 77-89% of crawl kites from the Tauren two against 8-13% from the rest, and the iced Enhancement killed 15 of a wipe's 34. 25H 2026-11-23, 18 pulls, a crawl reach on the swing reach (11.6 for the Tauren): an iced chaser's weapon hit within 2 s after 106 of 328 Tauren kites started inside its strike reach, 5 of 81 past it (other iced champions 164 of 664, 38 of 435). 25H 2026-11-22 later, three pulls: the lock refuses a same-priority re-target until hop length over run speed at issue (4.3 s Dazed), so 276 of the 718 hops issued first waited behind the bot's own walk, 110 over 1 s; that walk ended a median 15 yd from the chaser against the refused hop's 26, and 639k of melee champion damage landed meanwhile. 25H 2026-11-23 window 22a toc1, 15 yd only: 45 of 63 broken casts had no hop after, 287k of melee damage on those bots in the 2 s after; Tocxas, 37.7 yd off centre, recast Immolate five times as iced Gorgrim crawled from 17.5 to 4.9 yd and killed him, every 15 yd turn off the floor or by a healer, a 7.5 yd one clear. Replayed on windows 20-22a, 7.5 yd finds a hop in 511 of the 567 chased samples 15 yd left without. 25H 2026-11-26, 30 pulls: the clearance is measured from where the chasers stand, so 883 of 6,062 hops turned back across a chaser's path (mostly ±120°, often the only healed turn near the 30 yd edge); 59% were hit within 2 s against 31% of the rest, and such a hop was the last before 27 of 88 kited deaths. Tocqar, 29 yd from the nearest healer, hopped 120° off iced Broln at 16 yd and died 1.6 s later, a healed 90° turn open. Replayed (no hazards), 668 of 805 such picks had a healed turn that doesn't close, at 15 or 7.5 yd |
| Opener | Heroic: the bot, not a healer or the grip DK and in control, whose ready instant AoE fear or Frost Nova (Intimidating Shout, Psychic Scream, Hungering Cold, Howl of Terror once talented instant, Frost Nova) reaches the most champions with their PvP trinket up, within its radius − 1, three or more, casts it where it stands, at the nearest such champion for Intimidating Shout (it stuns its target and fears the rest round the warrior), else on itself (`faction champions opener`, `ACTION_RAID + 4.4`, probe `fc.opener`). The holder keeps a tie. Never with a grip-guarded champion within its radius + 1. It comes back whenever trinkets are up again | Guide: trinket bait at the pull. Feared and frozen both pass `IsCCed`, so each champion caught trinkets at once and the next CC holds; trinkets read off each champion's own cooldown (`HasSpellCooldown`), so it re-arms on the 2 min trinket. A fear or freeze ends a grip where it catches the champion. 25H 2026-10-22: no AoE fear went out, the old opener's walk to the pack stalled 2.8 s and its 2.5-8 s window closed, and every trinket went on single-target CC: Polymorph 12, Cyclone 7, Hammer of Justice 7, pet Intimidation 5, Fear 5 |
| Totems | Each champion totem (alive, `IsTotem`, owned by a champion, attackable) gets one killer, latched in `fc.totem`: the nearest eligible group bot holding no totem (`GetExactDist2d`, ties by guid), eligible meaning alive, on the map, in control, not a healer, on no ice duty and within 30 yd. The hold ends once the totem stops counting or its bot turns ineligible. `faction champions kill totem` (`ACTION_RAID + 2.7f`) attacks it directly; the rule `faction champions totem guard multiplier` blocks focus and the physical switch for the holder | Guide: "a melee player dedicated to killing his totems". Grounding eats a Cyclone or Counterspell, Windfury hastes the champions' melee, Tremor undoes fears (above). The raid's own totems share the entries. The settled duty returns false, so without the rule focus drags the bot back to the kill target. An ice duty DK hits only its own champion (Ice duty), and the Enhancement drops totems at its feet, next to its ice DK: 25H 2026-11-23, that DK, 13 yd off, took the duty and never walked: `faction champions ice target` and `kill totem` each retarget it while the other's target is current; a Tremor or Windfury Totem lived 23-35 s under it (five holds, two windows), 0-5 s under any other holder |
| Treants | No node; `--adds` measures them | No trace has a Balance Druid yet, the guide doesn't mention them, and they're three 30 s adds every 3 min |

The three definitions' ticks, in that order, refresh the champion scan (kill latch, pack, CC, ice
and danger), the defence duties and the ball duties at most once per ms while live; the first also
advances or closes the grip chain at the Faction Champions stage, and off the live window clears the
champion scan, so a re-pull starts its CC settle and pack centre afresh. Queries read the last
refresh, and one over 1 s old as none.

Once per group per ms ([`ToCGroupMemo`](README.md#code-layout), per thread): the Counterspell mage,
per kill target, and the living healers a Nitro run or kite hop measures its spots against.

A duty's "not casting" (snare, peel, protect, Hand of Freedom, battle res, Chains of Ice, CC dispel, the
Hellfire kick) ignores Auto Shot and a firing wand.

## Known gaps

- Two bot DKs ice two melee champions; the Warrior, last in the order, and any other one get only the kite
  and the snares. Shadowstep and the DK champion's Death Grip get past Chains of Ice, Hand of Freedom and
  Cleanse strip it.
- Without a ranged druid, Cyclone and Entangling Roots come only from cat druid bots (CC), as far as
  their mana goes; with no cat either, all CC breaks on damage. 25H 2026-11-23, windows 10-16, before
  the cat took them: the roster with a cat and a resto druid held the champion healers off the latch
  10-22% of the first 120 s (the two with a Balance bot 19-35%, whose 15-17 Cyclones and 12-20 Roots a pull
  went on the free Warrior), and killed in 2 of its 6 pulls without the Enhancement, the other two in all 8.
  Window 22a, the cat on them: 48 Cyclones and 11 Roots, CC landed 3.06 per 10 s (1.62 before), the second healer
  held 36 of its 82 s off the latch (0.1 s before), 0 deaths; the cat out of Cat Form 29% of the pull and down to
  1.6M damage from 2.6M.
- Our CC still breaks on the bear tank's Maul, two targets with its glyph, and a mage's own Mirror Images:
  25H 2026-11-23, 15 pulls, Infected Wounds on a champion our Polymorph or Fear held 37 times, 34 ending it,
  the images' bolts 19 (12).
- An ice duty DK spends no Frost or Death rune but on its Chains: a DK tank loses Death Strike, and the DKs
  add no damage to the kill target.
- Reincarnation's wait is too loose: 25H 2026-10-28, 3 of 6 died again within 10 s, the casters picking the
  lowest health within 35 yd (Totemist 0.2 s after a 35 s wait).
- Casters join a melee champion's pick list through their own snares, peels, CC and self-heals (Fel Armor,
  Vampiric Embrace, healthstones); left as is by the user's call (2026-10-24).
- 25H 2026-10-23 late, four healers healed 12-15k/s against 15-17k/s taken.
- Healing follows the generic lowest-health pick; only externals put healers first.
- 25H 2026-10-25 kill (7 deaths, all before 3:16): a caster focus after every external was spent (Tree), and
  two melee champions on one bot, the Warrior's Charge plus a held champion (Agony, Justice).
- The Hand of Freedom duty, the pre-pull Demonic Circle and the trinket opener are unscored until
  a trace carries them.
- Dazed (Mechanics), the Warrior's Charge Stun, burst from full inside one sample and the caster champions go
  unanswered: 25H 2026-10-25, casters killed 8 of the 22 ranged bots that died, mostly from 20-21 yd.
- Ranged stand where they are (Stay put), so a melee champion passing or re-picking within its strike reach hits
  one before any kite: Stormstrike and Lava Lash on whoever tops the Enhancement's threat in 12.6 yd, and every
  recount takes a near one. 25H 2026-11-23, 18 pulls: 191 of 256 iced Tauren kites inside 13.8 yd began with the
  Tauren picking a bot already that close, 72 hit within 2 s.
- A running Bladestorm ignores snares, roots, stuns and fears, so his victim has only the kite: 25H 2026-11-23,
  24 pulls, 111 of the 349 ticks on raiders but tanks, 4 deaths.
- A kite finds no hop when every turn at 15 and 7.5 yd leaves the floor or lands within 10 yd of another healer,
  mostly at the wall; the bot stands and its cast goes unbroken. 25H 2026-11-23, 15 yd only: 2% of chased samples,
  207k of melee damage in 18 pulls.
- The kill target loses its melee while they kite a melee champion off themselves, and the boots mostly go on
  the first melee contact, early in the pull.
- Two paladin bots give at most two Hands of Freedom every 25 s.
- No Ghost Wolf on a kite: its 2 s cast needs Improved Ghost Wolf to go instant, and none of the server's 124
  shamans has it (2026-10-25). Warriors, Retribution paladins and DKs have no speed spell.
- The grip guard keeps every stun and root, Gnaw and Intimidation included, off the player's pull for
  6 s after the last bot DK's grip, heals or not.
- A kick held for the last 600 ms that a lag spike misses lets the heal through.
- The reader's escapee seconds and `--ball` pack still read off the landing centroid, not the moving
  pack centre.
- Kill squad melee hold wherever they stand between pulls, the pack included if they were there.
- Rebirth brings a healer back on low health, the top score at the next recount: all three on 25H
  2026-10-22 died again in 0-14 s.
- The humans and their pets, a Fire Elemental and healers with a caster champion selected still keep
  Polymorph, Fear and Hex off the casters.
- Ranged reach to 28.5 yd of their target, the pack included; 25H 2026-10-18 that put them 17-24 yd
  off the pack and 44-79% of champion targets on them.
- The other champion healers walk back into heal reach of a pulled one in 6-10 s, behind the raid
  members they chase (25H 2026-10-23); only CC keeps them off it.
- Frost Trap goes only at a chased hunter's feet (no Trap Launcher for it here, only Explosive Trap,
  custom 425777-425782), and its 30 s cooldown is Freezing Arrow's, so that hunter has no Freezing Arrow
  peel meanwhile. Wyvern Sting, Gouge, Maim and Slow are never cast.
- `fc.nextfocus` is unscored until a trace carries it.
- No bot grips a champion out of the pack but on the player's `pull`. With one bot DK and no human DK the champion
  stops ~27 yd off, inside its friends' heal reach. Without a DK bot nothing grips, a melee champion to the wall included.
- Nothing but CC and the kite holds the casters, who take almost anyone within 50-57 yd, the healers
  and the kill target's melee included.
- 25H 2026-11-16 kill (7 deaths): bursts from full no reaction beats (Elemena, DoT ticks and Frostbolt in 0.3 s; Smartface, the hunter's 26k in 0.2 s). The Ret's Hammer of Justice still landed 9 times despite its 17 yd kite (4.4 s held, dispels). `AttackersValue::hasRealThreat` drops only Polymorphed units, so a Feared one still loops a healer through assist and `drop target` outside this fight.
- 25H 2026-10-29 kill (3 deaths): burst from full during a stun (Totemist, Hammer of Justice; Agony, Warrior and hunter 28k in one tick, the hunter's Polymorph broken 0.6 s before). Peels run dry on the un-iced Warrior: roots diminish, both Hammers of Justice on cooldown, and Freezing Arrow and Blind wait for no raid member hitting or targeting it (`ClearOfOurHits`), and Auto Shot kept hunters off the peel duty until 2026-11-22, so Freezing Arrow went out 0-1 times a pull over five pulls. Three externals go out in the first 2.5 s on the predicted picks; none was ready in reach at the later deaths.
- A DPS warrior bot Disarms only the Hunter, as kill target, with no rogue or tank warrior alive (Peel): only
  Defensive Stance casts it.
- A healer whose heal target is past its reach stalls until someone else is lower (`PartyMemberToHeal`
  adds 30 past HealDistance).
- With no eligible champion left, physical attackers keep swinging at the Hand of Protection target.
- Stage 6 closes the gate at the kill, before any cleanup runs: no latch is cleared (no `reset`
  switch, no `kill` or `physical` `0`), and `ccaura`, `totem`, `grip` and `peel` keep their last
  values. Every refresh answers nothing outside the live fight: one after the kill would write its
  reset into the next encounter's trace.
- The melee on the kill target take any instant crowd AoE a champion brings to them (Fan of Knives,
  Divine Storm, Arcane Explosion, Frost Nova, Psychic Scream, Intimidating Shout); the stands are only
  5-7 yd apart.
- The mage champion's Arcane Explosion, 17% of champion damage on 25N, sits under a C-tier kill
  order.
- The externals run out against the focus: three paladins' Hands every 5 min and a Pain
  Suppression every 3 min, against a new victim every 1-2 s once one dies.
- Under 4 champions the personal defensive reads 2 s of health loss, so a burst from full inside one
  sample goes up late.
- A champion healer knocked 10+ yd in 1 s (Typhoon, Thunderstorm) counts as gripped.
- The danger order is fixed; it only moves past one held at the time.
- No bot walks to peel the danger champion, so a rogue loose among the ranged gets only their stuns and
  Psychic Horror.
- The kill squad gets no healer of its own.
- `--pack` reads stalls only with 10+ bots on the kill target; on 25H the long flat spells came as
  the attackers fell below that.
- Treants are unanswered.
- Polymorph, Fear and Hex wait for a champion clear of our attackers and DoTs; on heroic the trinket
  breaks the first CC on each champion every 2 min.
- Within 30 yd a Grounding Totem draws the next Cyclone or Counterspell aimed at a champion before
  the duty kills it.
- Cyclone, Blind and Intimidating Shout can't be dispelled, and no node answers them; the DK champion's
  Death Grip plus Chains of Ice only Hand of Freedom.
- Mass Dispel on Divine Shield rests on the unverified chain above; `--hop` shows whether `back`
  came before the shield's own end after a Mass Dispel (`early`).
- A dispel may take a DoT instead of the CC; the duty fires again next tick.
- While Unstable Affliction holds, its carrier gets no magic dispel at all, and no Mass Dispel
  lands within 15 yd of it.

## Test runs

Scenario `totc-champions` ([raid test runs](../../systems/raid-test-runs.md)): Barrett's gossip
([README.md](README.md#test-runs)) with the Beasts and Jaraxxus set done, then DC engages the first
kill-order healer on the main tank. DC types no `pull`, so no grip chain runs and the healers die in
place; a trace files under the first champion engaged. Two tanks and four healers at 25, two and two
at 10; the pick needs a DPS DK and a mage. Roster design A brings three DKs (a blood tank and two
DPS), B and C two DPS DKs; B has no cat, C no Balance druid. Lineups are drawn per instance, so
compare a lineup with itself.

**Done** at 25H on `baf47824b` (kills with 2/0/3 deaths), with its 10H check
(0/1/0). `82c682723` dropped B to 6 and C to 8 of 10 clean, all six unclean
pulls on the four-melee lineup; passing again since `75bd5a0f4` (10/9/10).
Baseline `9840f4b4f` (ten 25H pools per design): 30 kills of 30, clean 10/10/10,
median 1 death (38 in all), median kill 5:09. Without the DoTs beside the kill
target (`9aed8c1b4`): 10/10/9, 30 deaths, 5:15. Their gain is unproven: health lost
off the kill target rose from 8% to 13%, but the target itself lost 4% less a
second, which leaves the raid 2.6% faster, inside the noise of 30 pulls.

**What wiped it last:** the four-melee lineup (Maz'dinah, Narrhok, Broln,
Gorgrim) against B or C's two DKs. Broln and Maz'dinah are iced, Narrhok and
Gorgrim free until the kill order frees a DK; iced Broln catches kiters and hits
the ranged near his walk, and once a healer or two CC bots fall in the first
2 min the casters (Ruj'kah first) finish the raid, wipes at 3-7 min. On
`82c682723` it was clean 4 of 10 on B and C against 20 of 20 for every other
lineup, and iced Broln dealt the top damage on 28 of its first 57 deaths. On
`9aed8c1b4` it killed 8 of 8 (4 on B and C) with 0-2 deaths, on `9840f4b4f` 9 of 9
with 0-3; over all 30 pulls of the former
melee from Gorgrim (7 of 30 deaths) and Narrhok (4) led.

**Open leads:**

- Ranged bots stepping 10 yd off Broln or Narrhok within his strike reach while he chases someone
  else: declined for now (the user, 2026-11-23); it comes back if iced Broln still tops the
  four-melee lineup's deaths.
- A kiter whose only healed hops turn back toward its chaser hopping out of heal
  reach instead: not yet (the user, 2026-11-26). On `9aed8c1b4` closing hops
  were 6% of all (15% on `82c682723`), hit within 2 s 64% of the time against
  31%, and the last hop before 8 of 30 deaths; ask again if deaths rise.

## What a trace answers

The Faction Champions rows, under `--notes fc.`:

| Key | Says |
|---|---|
| `kill` | The kill target, `0` when cleared. Per instance. At a kill the last one runs to the trace end |
| `switch` | Why the latch moved: `first` (from empty), `dead` (died, or left combat), `immune`, `back` (the suspended one returned), `skull` (a player's skull took it), `pulled` (a healer gripped out of the pack), `reset` (not live, a wipe). An event, one row per switch |
| `cc` | A CC duty's champion, keyed on the bot: one cast, `0` once it lands, 3 s pass or the champion stops being a candidate |
| `physical` | The physical switch target, `0` when none. Per instance, restated each pull |
| `ccaura` | Keyed on the champion: the spell of a player's fear, stun or confuse aura on it (Cyclone, Polymorph, Banish), `0` when none. The only record of CC on a champion; roots aren't in it |
| `totem` | A totem killer's totem, keyed on the bot, `0` on release |
| `grip` | The grip duty's champion, keyed on the DK, `0` on release |
| `peel` | A peel duty's melee champion, keyed on the bot, `0` on release |
| `ice` | An ice duty's melee champion, keyed on the DK, `0` on release |
| `iceoff` | Why an ice duty ended, keyed on the DK: `dk gone`, `chain link`, `champion dead`, `out of combat` or `kill target`. An event |
| `opener` | The opener's spell, keyed on the bot while it reaches 3+ champions with their trinket up, `0` on release |
| `nitro` | An escape run on Nitro Boosts, on the bot: `focus N` (N champions on it), `melee N`, `contact N` (of the melee champions on it, the unrooted, unslowed ones within their swing reach) or `next` (`fc.nextfocus`). An event |
| `wall` | A wall grip's melee champion, keyed on the DK, `0` on release |
| `kick` | A Hellfire interrupter's warlock, keyed on the bot, `0` on release |
| `chain` | The player's pull in flight, `0` once it closes. Per instance; one made before the engage shows from the trace's opening |
| `link` | A grip chain link's post from 1, keyed on the DK, `0` once the chain closes; a chain opened before the trace restates them on its first write after, at the latest its close |
| `linkskip` | A link skipped, on the DK: `cooldown`, `gone` or `timeout`. An event |
| `cyclone` | The pack healer a Cyclone stand covers, keyed on the druid, `0` on release |
| `danger` | The danger champion, `0` when none. Per instance |
| `castbreak` | A chased bot's hard cast broken for its kite, on the bot: the spell's name. An event |
| `aoebreak` | A hard cast broken for the AoE dodge, on the bot: the spell's name. An event |

Bladestorm and Hellfire write `haz` circles (aura id, source, radius, 1 s ttl), one per source a
second at most. The duties (counterspell, dispel, purge, Mass Dispel, snare, externals, Hand of Freedom,
Sprint and Dash, battle res) have no probe: their nodes are in `act`, their casts in `cast`.

`tools/botobs/bosses/faction_champions.py` reads the rest:

- banner: the lineup and the `fc.` keys the pull never wrote;
- `--kill`: each kill hold with its reason, length, health at start and end, whether it died, the
  share of non-healer bot samples on it, and for a `pulled` one the raid Death Grip on it in the 3 s
  before, or `no grip`; the seconds a champion healer lived with a non-healer on `fc.kill`, and the
  longest span;
- `--cc`: per bot its `fc.cc` duties, how many its own cast went out in, their median length and
  spells; per champion, `fc.ccaura` time by spell and fear uptime (the share of its live samples from
  the pull at moveGen 9, fleeing) and the share a raid member or pet targeted it; per bot its Polymorph, Fear, Cyclone, Banish and Entangling Roots
  casts, started and landed, on the assigned target and on the kill target; landed per 10 s. A Fear
  lands when its target turns to fleeing within the cast time + 1 s, a Cyclone or Polymorph when
  `fc.ccaura` turns to that spell (`n/a` without the key, and for Roots), each turn landing one
  cast. A CC broken between two samples shows in neither, so landed is a lower bound: 52 of 67
  Fears on 25N. Per caster, its `fc.ccaura` spans that ended within 400 ms of its next cast of the
  spell landing on another champion, over 1 s short of its longest hold of that spell (29 of 39 and 39
  of 43 Cyclones by the 400 ms rule alone, 25H 2026-10-20; 4 of 13 with both, 2026-10-22). By spell,
  the raid's cast rows (its summons' too) naming a champion our Polymorph, Fear or Hex held, and those
  it ended within 0.7 s: a lower bound, since only some spells and procs write one (a Starfall star,
  Deep Wounds, a totem's Attack). Per melee druid, its Cyclones and Roots on champions, the share of its
  live samples out of Cat Form (power type not energy), the longest such run and its lowest mana %;
- `--heals`: champion cast-time heals, how many a raid or pet interrupt on the caster followed
  inside the cast, kill target against the rest, by interrupter class; how far into the cast the
  followed ones were kicked (median) and how many in the last 600 ms; each Hellfire and Tranquility
  with its first interrupt within 10 s; `fc.kick` holds;
- `--burst`: the first raid lust; each member who carried Exhaustion or Sated into the pull (its
  first row of either a removal), `expired` (`dur` 0) or `cleared` (time left, a death), how many and
  when the last expired; each bot's first burst cooldown; the tank-held and ToC burst vetoes;
- `--fear`: Fear, Psychic Scream and Intimidating Shout on the raid, count and time held, and Fear
  Ward and Tremor Totem casts;
- `--dispel`: per counted CC, auras on the raid, time held, removed with over 500 ms left and drawing
  a dispel; the first dispel cast inside each that can remove its type and its delay from the apply,
  by class; Mass Dispels while CC held, counted apart, and how many of them fell inside a champion
  shield's duration; Unstable Affliction backlashes; the duty's `OK` rows;
- `--purge`: raid and pet offensive dispels on champions, kill target against the rest, by spell and
  caster class; each champion Bloodlust, Heroism, Avenging Wrath and Hand of Freedom and the raid
  offensive dispel within 8 s on it (on any champion for a lust); the duty's `OK` rows;
- `--hop`: champion Hand of Protection, Divine Shield and Ice Block casts, on the kill target or
  not, the first Mass Dispel inside each and how many, and for the two suspending shields on the
  kill target the first `back` to that champion up to 2 s past its end, `early` when before it; each
  `fc.physical` hold, its length and the share of physical bot samples (tank and melee roles,
  hunters) on it;
- `--aoe`: per crowd-AoE spell, casts, raid victims per cast (its `dmg` rows from 50 ms before the
  cast row, since an instant's land 0-6 ms ahead of it; aura applies for the fears), hits per victim
  for Bladestorm and Hellfire; the bots' own splash casts from the pull, by spell; the avoid
  node's `OK` rows; Bladestorm ticks on raiders but tanks, on his victim (his target at the tick) apart,
  the rest by how the raider came within 9 yd of him: under 0.5 s before the tick, casting a cast-time
  spell and no dodge after, dodged, other; `fc.aoebreak` by spell;
- `--adds`: champion totem and Force of Nature casts; each champion totem and treant with its first
  and last snapshot, and treant damage to the raid with its victims; each `fc.totem` hold, its length,
  whether the totem left the snapshots inside it and whether its bot held an `fc.ice` duty (wants
  none); the duty's `OK` rows; each raid Greater Fire Elemental (wants none), its share on the kill
  target, the champion it targeted most off it, and the Polymorphs and Fears that began on its target;
- `--pack`: per role, mean champions within 8 yd (centre to centre); melee deaths in the first
  60 s; median melee to nearest healer; time to the first kill; the longest span with 10+ bots on
  the kill target and its health moving under 3 points, a stall at 20 s; each raid Death Grip on a
  champion with the other champions within 8 yd before and a second after, how far it moved and
  the time since the raid's grip before it, a human's (`*`) included; `fc.grip` holds and how many
  ended in the bot's grip;
- `--chain`: per `fc.chain` pull, `chain N s after a kill` when it opened within 20 s of a `dead` switch, its Death Grips on that champion until the next pull or 20 s past
  its close, with the gap from the pull or the link before, the carry and the distance off the landing
  centroid a second after, each labelled `link k/n` by its `fc.link` post (by role without one), in order when
  the links came by post, skips left out, then the player while fewer than 3 were left (DK tank, bot DK,
  player without `fc.link`), and the skipped links with their reason; per link `no pull` when the
  champion cast no 57604 with it, and `cut by` each raid or pet cast that holds it within 1.2 s (a
  Frost Nova when its caster stood within 12 yd); bot grips outside any pull, each with the champion's victim,
  its landing off `ARENA_CENTER` 1.5 s on (34+ the wall), a raid Chains of Ice on it within 6 s and `regrip`
  (another raider's grip on it in the 8 s before); `fc.wall` holds and how many held the DK's grip;
- `--peel`: snares on champions by spell and class, split by whether the champion's victim kites from it
  (no tank, or the DK whose ice duty it is), and how many hit one in its ice duty's Chains, an ice duty's own Chains
  of Ice left to `--ice`; trinket poppers aimed at a champion in its ice duty's Chains, by spell and class, and how
  many its trinket followed; full-speed chases: per melee champion out of its ice duty's Chains and not fleeing, the
  0.5 s steps it ran 6+ yd/s within 15 yd of the raider it targets, no tank, and those with a raid snare cast at it
  in the 4 s before; peels by spell and class, on an `fc.peel` duty or not (Death Grip, Frost
  Nova and Freezing Arrow only on one) and how many hit an iced champion; per Warrior champion its Bladestorms
  against the raid's Disarm, Dismantle and Psychic Horror casts; per Tauren champion the raid's Disarms and
  Dismantles while iced, and its disarm-gated casts while iced, within 10 s after one or not; per Hunter
  champion the raid's Disarms and Dismantles, those on the kill target, and his casts and damage (by the cast
  that fired it) while one held or not: 10 s halved per DR step, less the last 250 ms, where its aura can
  already be gone; his kill-target time with no rogue or tank warrior alive, and the DPS warriors' Defensive
  Stance casts, those a Disarm followed within 3 s (on the Hunter apart) and the time back to Battle or Berserker
  Stance; each external on the raid, Lay on Hands and Divine Sacrifice included, the champions on its
  target at the cast (physical + caster), whether it died within 10 s, and how many Divine Guardian
  reached; Aura Mastery, Divine Hymn, Tranquility and Anti-Magic Zone casts; the DK champion's Chains of Ice
  66020 on the raid, how many a Hand of Freedom followed within 4 s, and Hand of Freedom casts by target role;
  each Rebirth with the champions within 8 yd of where its target died and when it died
  again; taunts on champions by spell, bot or human;
- `--damage`: damage to the raid per champion, its pets counted in, with share, kills, top spells and
  victims by role; per melee champion its `fc.ccaura` time and the raid's disarm, stun and CC casts on
  it, the `fc.danger` ones marked, and how long each was danger;
- `--personal`: each bot's personal defensives with its health at the cast, the `toc.personal` picks,
  per death the first one in the 15 s before it, the melee champions' share of the champion damage in the
  10 s before, the champion roots, stuns and slows landing in the 12 s before (Chains of Ice, Charge Stun,
  Dazed, Entangling Roots, Frost Nova), an `fc.kite` or `fc.nitro` note in the 5 s before, and how many
  deaths melee did half of; healthstones over 70%, and each `fc.escape`, Sprint or Dash cast and kite (`fc.kite` hops under 3 s
  apart, with the bot's role and its nearest other living healer 2 s after the last hop, and how many
  kites ended past 30 yd of every healer) with the melee and other champions on the bot, its health, the
  nearest of those melee champions' distance 2 and 6 s after, whether none was on it 9 s after, and
  whether it lived 10 s more; at an escape the nearest melee champion on the bot and its distance, and how
  many escapes had it past 8 yd (only the Tauren two hit from there); the Blinks and circle teleports landing
  within 12 yd of any melee champion (the bot's first sample 8+ yd off); per melee champion, the kites it was the
  nearest chaser at the first hop of and how many it hit the bot within 2 s of, those with it iced apart, and
  its iced ones started inside its strike reach or past it with how many a weapon hit within 2 s;
  the re-hops the bot's own kite walk refused, how long they waited and the melee champion damage meanwhile;
  the `fc.castbreak` notes no hop of the bot followed within 1.5 s, with the melee champion damage on it in the
  2 s after, and the half-step hops; the `fc.kite` hops with a walk heading toward a melee champion on the bot
  within 30 yd (cosine over 0.1, from the last sample), and how many of those and of the rest a melee champion hit
  within 2 s;
- `--focus`: the share of samples by the most champions on one raider; each focus (4+ on one raider)
  with its peak, health, death and the externals and own immunities from 1 s before it; per
  `fc.repick` the `fc.nextfocus` member against the one with the most champions 1.5 s later;
- `--ball`: the raid's first cast on a champion, human or bot, and each champion's first pick by
  role; per 10 s from the pull, champion targets by role and the median ranged and healer distance
  to the pack centre (the champions within 25 yd of their first-snapshot centroid, the kill target left
  out); per kill hold, its median distance to the pack centre and the share of samples with no other
  champion healer within 40 yd; escapee seconds per champion (past 20 yd of the landing centroid, neither
  iced, its duty DK's Chains of Ice cast in the 10 s before, nor on a tank);
- `--ice`: per `fc.ice` span the DK, champion, start and length, the DK's Chains of Ice casts on it, uptime
  (inside 10 s of one) and strong uptime (5 s), the longest gap, the DK's Frost spenders in it (Chains of
  Ice elsewhere included, none wanted), the champion's median travel over 10 s, the share of its live samples
  on the DK, whether the DK died and the champion by its end, the `fc.iceoff` reason, its other victims,
  the deaths it did half the damage of in the 10 s before, the DK's `fc.wall` holds on it (those with its
  Chains 6+ s old, none wanted) and its grips on it; then the melee champions never iced and the
  median uptime;
- `--trinket`: `fc.opener` holds, each with whether its holder cast an opener spell inside it; per
  champion PvP trinket cast its trigger, read off timing (no creature aura is recorded): the latest
  opener AoE in the 1.5 s before whose caster stood within 12 yd of the champion (`aoe`), else the latest
  raid or pet fear, stun or confuse cast on it, how long before, and whether its caster held
  `fc.opener`; a tally by trigger and the share burned by opener AoE; those on a champion in its ice duty's Chains
  by trigger, and the median wait for that DK's next Chains of Ice on it;
- `--dots`: per warlock, Shadow Priest and Balance druid (Destruction left out)
  and DoT of the DoT row, its casts on the kill target, on the champions an ice
  duty names and on any other (wants none), and on the named ones the share in
  reach and with the DoT on (off the cast row, so an upper bound); each cast on
  another champion or under our breakable CC, off the latch; the breakable CC
  cast on a champion one of them ran on, by spell; the share of champion health
  lost off the kill target; the share of champion healers and casters under
  control off the latch; how much of its time a melee champion chased each of
  these bots, against the other ranged;
- `--stands`: per bot with a stand move (`faction champions ball stand` in older traces, `cyclone
  stand`, `step off`), those moves, jumps (targets 5+ yd off the one before), and snapshot path against
  net distance from its first one; per healer its moving and casting share of its live samples, and
  from the first `fc.kill` hold its first cast on a raider and moving share of the next 10 s; per role,
  humans apart, the distance to the nearest melee champion (median, share within 8 yd), the moving share
  with one on them that close and its damage per second to them moving and standing (its hits up to the
  next sample, 1.5 s at most); per healer and ranged bot its moving share by the mover of its last accepted move row within 4 s; the
  raid's effective healing (heal rows less overheal) and damage taken per second, healing per healer; per Cyclone caster its Cyclones against its
  casts on the kill target, and over its `fc.cyclone` holds the median distance to the kill target and
  the covered healer and the share with both in reach (33 and 23 yd); each Nitro Boosts use with its
  `fc.nitro` reason (`walk` when the bot noted none within 1 s, a boost no rule asks for), health, how far
  it ran in 5 s, the nearest melee champion and other living healer then, whether a melee champion was
  still on it 9 s on, and the move row nearest it with its length; a tally by reason, the median run and
  the runs ending past 30 yd of every healer;
- `--vetoes`: the multipliers' and rules' vetoes by action.

Still invisible: creature deaths, heals and auras but `fc.ccaura`'s. A champion died when it left
the snapshots mid-fight, or was the kill target when the trace closed on a kill; heals landed and
heals stopped are upper bounds, both read off cast starts. Divine Shield, Ice Block, Cyclone and
Banish on a champion show as an `immune` switch, Cyclone and Banish also on `fc.ccaura`, a disarm
not at all, the shields and Hand of Protection
also as the champion's cast; a purge or Mass Dispel shows as its own cast, never as the aura it
took. Exhaustion or Sated applied before the trace shows only as its removal; a fresh lust writes
the caster's copy as a removal with time left, then the member's apply. Mass Dispel is cast at a
point, so its row names no target. A CC removed with time left was dispelled, broken by damage, or
its holder died. A victim is a player: `dmg` covers no pet, while the champions' 3+ check counts
pets.

## What it costs

The Defence and Ball refreshes run once per instance per ms, so nearly every
bot pass pays one. Their member filters test the member's own state (class,
cast, control, distance) before `GET_PLAYERBOT_AI`, a hash lookup, and that
before `FactionChampionsIceDutyOf`, which locks a mutex shared across
instances.
