# Valithria Dreamwalker

Boss id 10, trace slug `valithria-dreamwalker`, prefix `vd.` ([README](README.md)). Code: stem `Valithria`
(`src/Ai/Raid/ICC/Valithria/`); nodes `icc valithria` dodge, kite, interrupt, freedom, distract, tank
defensive, lust, guardian spirit, amplify, beacon, dream aura, dream, portal, taunt, tank stand, raid
stand, snare, void, target, innervate, heal; multipliers `icc valithria splash`, `icc valithria dream
totems`. Core: `boss_valithria_dreamwalker.cpp`. Main guide: the video guide and its assignment sheet.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps a difficulty row through
`GetSpellIdForDifficulty`. Every area is a creature's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Win and loss | Friendly, at (4203.65, 2483.89), guid slot 10; starts at 50%, healed to 100% wins (credit spell 72706), `DONE` ~6.5 s later (Dreamwalker's Rage, then Dream Slip kills the trigger), she despawns 4 s after that; at 0 the combat trigger 38752 (slot 35) sets `NOT_STARTED` and despawns the room 5 s later. `IN_PROGRESS` once a player pulls one of the archmages channelling on her. Immune to percent heals. `CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT`, so raid-targeted spells reach her. Heroic's 7 min berserk is a yell only | Heal her; 5-10 healers in 25, 3-5 in 10, 1 tank; from 80% after a Dream State, lust, Guardian Spirit 47788, Amplify Magic and healing cooldowns; heroic, a paladin's Beacon of Light on her | Bot healers heal her by name (`icc valithria heal`); the push (`vd.push`); Beacon and Amplify Magic on her |
| Adds | The Lich King controller summons at the doors, north corners on 10-man (x 4241), all four on 25-man, on decaying timers (floor 5 s), first at: Gluttonous Abomination 37886 5 s, Suppresser 37863 10 s (3 at each of 2 doors), Blistering Zombie 37934 15 s, Risen Archmage 37868 20 s, Blazing Skeleton 36791 30 s. Each attacks a random player within 200 yd; suppressers go for her. None obeys taunt DR | Two halves, a tank each, each killing its side's adds: skeletons, suppressers, archmages, zombies, then abominations and their worms | Resolver by kill order, own half first (`vd.target`, `vd.side`) |
| Lay Waste 69325/71730 | Skeleton, 15-20 s, every 2 s for 12 s 69326 (row 2095) on the raid and her | Kill skeletons first | First; fire resistance aura |
| Frostbolt Volley 70759 (row 2112) | Archmage, 2 s cast every 8-15 s, 40 yd, slows 50% for 8 s, magic snare; archmages are silence immune | Interrupt | Third; one elected kicker per cast (`vd.interrupt`); a slowed kiter freed (`vd.freedom`) |
| Column of Frost 70704/71747 | Archmage, on a random player past 10 yd: a marker 37918 that 2 s later casts 70702 (row 2101) 11-20k and a knock-up within 3 yd | Move out | Forced dodge, cutting a cast, to 5.5 yd while the marker is under 2.5 s old (`vd.dodge column`) |
| Mana Void 71179/71741 | Archmage, on a mana user past 15 yd: a void 38068 burning mana within 6 yd every 0.5 s (71086, row 2100) for 36 s | Move out | Mana users step to 8.5 yd, finishing their cast first (`vd.void`) |
| Suppression 70588 | Each suppresser channelling on her: -10% healing taken; it channels only standing still in her melee reach | Kill them before they reach her; Avenger's Shield slows them | Second; snared on their walk in (`vd.snare`) |
| Acid Burst 70744 (row 2096) | A zombie at 1 health roots and casts it, 0.75 s: 9-20k within 15 yd plus a 20 s DoT, then turns unselectable 2 s before despawning | Nobody near a dying zombie | Everyone but its victim dodges forced, cutting a cast, to 17.5 yd from under 15% until it bursts (`vd.dodge burst`); kite legs keep out |
| Zombie melee | Huge swings (30-60k on cloth at 25H) landing within 7.66 yd while both run (5 yd floor plus 2.66 leeway); runs 5 yd/s on normal, 8 on heroic (difficulty rows 38723, 38733), against a player's 7; stun immune. Corrosion 70751 is never applied | Hunters take them with Distracting Shot and kite; snare with Chains of Ice; ranged only | A bot hunter Distracting Shots one off anyone else (`vd.distract`); its victim kites the 25 yd ring (`vd.kite`); one snare per zombie (`vd.snare`); melee never target one, ranged fourth; area damage held within 10 yd of one |
| Gut Spray 70633 (row 2002) | Abomination, 10-13 s, instant 104° cone along its facing, 8 yd past the target's combat reach (9.5 yd centre to centre on a player), and anyone within 2 yd of it at any bearing: nature DoT, +25% physical taken, disease | Its half's tank, faced away from the melee; cleanse | Its half's tank (`vd.tank`) holds it at that half's stand (`vd.stand`), damage dealers on it fifth once held; the rest dodge it (`vd.dodge spray`); class cleanses; tank valve (`vd.defensive`) |
| Rot Worms 37907 | An abomination's death spawns them on random players: Flesh Rot 72963 stacks | AoE them | Fifth, with abominations; area damage allowed; tanks taunt them off healers |
| Portals | Every 45-48 s, first at 45-48 s: 3 (10-man) or 8 (25-man) pre-effects 38186 (heroic 38429) 20-30 yd from her, on her north half on 10-man; their visual 71304 (71986) shows 15 s, then a real portal 37945 (38430) opens on the spot for 10 s and the pre-effect lingers 6 s | 1 healer outside on 10-man, 1-2 on 25-man | Bot healer split; portal healers claim one each (`vd.healer`, `vd.portalclaim`) |
| Dream State 70766 | The portal's spell click: 20 s, phase 16, flight at +100%; phased from her, the adds and everyone outside. Dream Clouds 37985 (heroic Nightmare 38421) hover 17-24 yd up, 25-48 yd round her, wandering 10 yd, back 10 s (25 s) after use; a player within 5 yd bursts one 0.5-1.25 s later | Pop the nearest at once, then fly together; fly low before the end; Crusader Aura speeds the flight | Flight mover (`vd.dream`, `vd.cloud`); a paladin bot dreamer runs Crusader Aura |
| Emerald Vigor 70873, heroic Twisted Nightmares 71941 (DB-only row) | On everyone within 10 yd of a burst cloud, a stack: +10% healing and damage, 200 mana every 3 s; 40 s, up to 100 stacks; heroic adds 71940, 200 nature a stack a second | Never let the stacks drop; heroic: heal each other | Portal healers take every wave at any stack count; no totem in Dream State, where a flying shaman re-dropped them instead of healing |
| Fall | Leaving Dream State in the air drops the player | Fly low | Descend 3.5 s before the end; a bot still airborne falls with real damage, after the win too |

## Layout

navprobe `--nav 0x09` settles every point within 30 yd of her at 364.86-364.88, 11 rings of up to 48
headings, each in sight of her; 427 sight lines from the 25 yd ring to every cloud spawn and between
every pair of clouds are clear. Every derived stand stays in that disc: dodge spots, the kite ring at
25 yd (24 points), the heal walk to 25 yd, the landing point (the bot's bearing from her, at most 25
yd out, 1 yd above her), the tank stands 18 yd from her along y (west +y, east -y) and the raid
healer's 5 yd from her toward the entrance (+x). Her spawn settles at 364.873. Spray dodge spots are
the exception: they follow the abominations, 24-45 yd from her, so the map's collision check
(`CheckCollisionAndGetValidCoords`) settles each.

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
  dropped cast. It clicks the real portal within 5 yd, out of form and cast first: the click casts
  Dream State, which a cast in progress refuses. A claim ends in Dream State or when nothing stands on
  the spot; a kited healer claims none, and one holding a claim kites. Its reach is held, since a far
  heal target would walk it off its portal.
- **Healing her**: by name, the bot's best rank, since she is no party member and no generic heal
  reaches her; unless, within 40 yd, someone is under 40% (portal healers) or a tank under 85% or
  anyone else under 65% (raid healers); inside 36 yd and in sight, else walk to 25 yd from her. By
  class, renewing a heal over time with 2 s left: druid Lifebloom (3), Rejuvenation, Regrowth, Wild
  Growth, Nourish, Healing Touch; priest Renew, Penance, Greater Heal, Flash Heal; shaman Riptide,
  Healing Wave, Lesser Healing Wave; paladin Holy Shock, Holy Light, Flash of Light. Earth Shield
  and Sacred Shield stay on the tank.
- **Beacon of Light**: a paladin bot healer on the raid duty, or on any duty on heroic, keeps its
  beacon on her, recast inside 5 s of its end, the generic beacon nodes blocked (`vd.beacon`).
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
  and the generic movers fly only with a flying master). First the cloud nearest the bot until a
  stack is newer than the dream (Vigor holds 19 s or more beyond what is left of Dream State: the dream
  lasts 20 s, Vigor 40 s from its last cloud, so a smaller gap came from inside the dream); then the group of refreshed bot dreamers flies onto its lowest-guid
  leader when over 6 yd off, else to the shared cloud nearest the leader, left once the leader has
  waited 1.3 s within 3 yd. A player in Dream State leads instead. A flight re-aims once its point
  moves 2 yd. The clouds are read from the combat trigger, which shares the Dream State phase; she
  doesn't. Descent in the last 3.5 s; once out, a bot still flagged drops through `MoveFall` and
  `HandleFall`, since no client sends the landing that applies fall damage. `PlayerbotAI::CastSpell`
  exempts Dream State 70766 from its in-flight refusal, as it does Gravity Lapse, so heroic dreamers
  heal each other.
- **Crusader Aura in the dream**: a paladin bot in Dream State without it casts it, and its other
  auras, the ICC resistance-aura raise included, are held until it leaves. Its +20% (aura 210, not
  stacking) is the base `Unit::UpdateSpeed` applies Dream State's +100% to, so its party's dreamers
  fly at 2.4 times instead of 2.
- **Halves** (`vd.side`): bot tanks and damage dealers, kept once set; each new one joins the half
  with fewer of its kind (tank, melee, ranged), then of its class (so mages and death knights
  split), else west. An add's half is where it was first seen. On 10-man the adds come only from the
  two north doors, one each side.
- **Targets**: tanks and damage dealers; a player's skull, a tank's own abomination, then the kill
  order (skeletons, suppressers, archmages, zombies, then abominations and worms as one rank), own
  half first, then nearest her within 50 yd; the current pick kept while it shares the best pick's
  rank and half. Zombies are ranged only, and none at 1 health (bursting, past damage); damage
  dealers take an abomination only once a tank holds it.
- **Tanks** (`vd.tank`): each abomination to a free bot tank of its half, else the nearest free one.
  A tank taunts its own back, else a worm off a healer; generic taunts, which would pull a zombie,
  are blocked. Holding its abomination, or with no pick, a bot tank walks to its half's stand once 6
  yd off it, unless dreaming, kiting or the stand sits in a column, burst or void (`vd.stand`).
- **Distract** (`vd.distract`): per zombie chasing a non-hunter, neither bursting nor taunted, the
  nearest bot hunter not chased itself or dreaming, with Distracting Shot ready, in range and sight,
  casts it, one zombie each, so the zombie turns onto a ranged kiter.
- **Kite**: a bot a zombie chases within 45 yd, unless it is a tank with an abomination assigned,
  on it yet or not. It drops its cast, uses Nitro Boosts and walks forced along the ring, two points
  (30°) at a time away from the zombie, else three, one, or back the other way, boxed in the ring
  point farthest from it; legs pass the zombie outside its running reach plus 2.5 yd (about 10), or,
  once inside that, never closer than it already is, end 12 yd off it, keep clear of live columns
  and other zombies' bursts, and re-aim once their point moves 2 yd. Meanwhile it only kites, dodges
  and frees itself; the freedom node runs above the kite, which wins every tick a kiter walks.
- **Snare**: zombies first, then suppressers still walking in (outside her melee reach): per unit no
  slow holds (none ending over 1 s from now, or a zombie runs at 90% of its victim's speed or more,
  as under a decayed Chains of Ice), the nearest non-healer bot, not kiting, one unit a bot, with
  Chains of Ice (20 yd), Concussive Shot (30), Frost Shock (20) or, on suppressers only since its
  threat would turn a zombie onto the tank, Avenger's Shield (30) ready, paid for and in sight:
  `CanCastSpell` checks neither mana nor runes. A bot whose snare failed sits out 1.5 s, and a cast
  holds its unit's next election 1 s, a Concussive Shot's flight. Ranged only, since
  `IccTryClassCC`'s melee stuns and fears put bots in reach or scatter adds.
- **Kicker** (`vd.interrupt`): per archmage casting Frostbolt Volley, the nearest bot not casting,
  dreaming or kiting with a kick ready, in reach and sight, one per archmage, elected in the 200 ms scan.
- **Freedom** (`vd.freedom`): a kiter the Volley slowed frees itself where it can (Hand of Freedom,
  Cleanse, Dispel Magic), else the nearest paladin bot with Hand of Freedom, else the nearest bot that
  can dispel it, within 30 yd and in sight.
- **Spray dodge** (`vd.dodge spray`): a bot not tanking, claiming a portal, dreaming or kiting,
  within 2.75 yd of an abomination with another victim, or inside its cone widened to 120° and 8.75
  yd past both combat reaches, walks forced, cutting a cast, to the nearest of 4 probed spots clear
  of every such cone (140°, 10.5 yd past both reaches), 3.25 yd core and the column, burst and void
  hazards: melee on rings at its melee reach and 1 yd inside round its target, over 100° off its
  facing unless it is on the bot; ranged on rings 2-12 yd round itself, within spell reach of its
  target; healers within 34 yd of her, or no farther than now. The generic stand-behind parks melee
  1.2-1.5 yd from an abomination's centre, inside the core.
- **Tank valve** (`vd.defensive`): a bot tank its abomination hits spends `NextTankDefensive`
  (physical) under 40%, 50% under Gut Spray; the class nodes keep theirs to 25%; a human tank in that
  state is called (`vd.humancall`).

Rules: follow blocked, since it would walk a bot across the room to its master; avoid aoe blocked, since
it flees 5 yd at most, against the dodges.

## Decisions

- **Kill order** (the video guide's sheet, replacing plan decision 53): skeletons, suppressers,
  archmages, zombies (ranged only), then held abominations and their worms as one rank, area damage
  on the worms. Each half kills its own side's adds first; nearest her after that, so every bot
  agrees.
- **Halves** (the video guide): two even halves with a tank each, mages and death knights split.
  The tanks hold their abominations 18 yd out along y, the sheet's tanks above and below her.
- **Melee and zombies**: never, per Wowhead's one-shot warning; area damage near one is held too,
  since its threat would turn the zombie.
- **Hunters take zombies** with Distracting Shot (the video guide), so no tank wears one: tanks no
  longer taunt zombies off healers. Every design has a hunter at 10 and 25.
- **One raid healer** at 10 and 25 (plan decision 10; the video guide uses one), since the portal
  healers' Emerald Vigor stacks carry her healing. A discipline priest takes it, as in the video
  (every design has one), else a non-paladin, holy paladins being her best healers; it heals her
  too while the raid holds (instant-carry), a small share without Vigor. It stands under her, where
  the video's raid healer reaches the whole raid, rather than following far tanks (round 8's walk
  failed on `6e62e1cd2`).
- **Stacks never drop** (the video guide): portal healers take every wave, heroic too, with no stack
  cap.
- **Amplify Magic and Crusader Aura** (the sheet): a mage keeps Amplify Magic on her; a paladin
  dreamer runs Crusader Aura. Design C at 10 has no paladin healer, so no dreamer runs it there.
- **Suppressers slowed** (the video guide): Avenger's Shield, Chains of Ice, Concussive Shot and
  Frost Shock on their walk in. Frost Nova is not used: point blank, it needs a mage in their path.
- **Innervate goes to healers, not damage dealers** (the user's call): raid healers run dry, portal
  healers never do.
- **Dream group**: Wowhead's refresh-then-gather; the lowest guid leads so every bot agrees.
- **Fall**: a bot still airborne takes the fall a player would, not a snap.
- **Ring kite**: a normal zombie settles inside the ring and behind, about 17 yd (outside Acid Burst's
  15 yd), and the kiter stays in heal range; a heroic one outruns the kiter unless slowed, so there
  the kite rests on the snare. A tank with an abomination assigned face-tanks rather than drag it,
  also while it goes to pick the abomination up: kiting then left it loose on the raid.
- **Beacon on her** for raid healers and on heroic (WT and Wowhead heroic tips); Earth Shield stays on
  the tank, no guide asking for it on her and her rarely being hit.
- **Volley is kicked** (both guides), and a kiter it still slows is freed, rather than the kite reversing.
- **No opening positions**: the archmages channel on her and pull on approach, so any stand near her
  starts the fight.
- **Resist hook**: fire, frost and nature.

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
- A heroic zombie outruns its victim while no snarer has it in range, as on its run in from the door.
- A melee bot whose target stands deep in an abomination's cone finds no clear spot in reach and
  stays (`vd.dodge blocked`).
- Guide tactics left out: Aura Mastery on Crusader Aura (6 s on a 2 min cooldown), Lay on Hands on
  her (a flat heal of the paladin's own health), stuns on zombies (immune), healers flexing from
  hybrids (no respec), the 15 s portal re-entry wait (none on this core), the hunter pet parked in
  her for Beacon and Holy Light (unverified, optional in the video), the sheet's two tank healers,
  flex healer and second raid healer (the video's one raid healer kept).

## Test runs

Scenario `icc-valithria` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set
done, dropped between her door and bed at (4270, 2484, 365.35); DC tracks her combat trigger 38752,
since she is friendly, starts the fight by engaging a Risen Archmage on the main tank, and counts a
kill once her boss state reads done; the ICC zone buff is off. Two tanks and five healers at 25, two
and two at 10.

**Done** under the loop's 8-of-10 rule per roster design at 25N and 25H, then the 10N and 10H checks.
No baseline: every pull wiped on `6fb528b18`, `3a80eba9f`, `d98c29b4a` and `a0320f695`; 25N killed
twice in 30 on `4f95646ef` (once clean), three times on `ba0a7ffd7` and twice on `42a171ef9`, all
clean, never on `6e62e1cd2`. On `6e62e1cd2` 25N lasted a median 8:25: she peaked at 65-95% (80% in
26 of 30) and the adds overran the raid once its tanks fell (first tank death ~7:40). 25H wiped
every pull at a median 6:21, peak 55-75%, first tank death ~5:10.

**`--guide` on `6e62e1cd2`** (two 25N, two 25H wipes, before the guide tactics): kill order 58-70%,
skeleton life 10-12 s, suppressers channelling 1.05-1.36, raid healer 20-24 yd off its stand and
82-97% of tanks within 40 yd, disc raid healer yes, stack lapses 0-1, hunters chased 5-12% with
4-8 tank taunts at zombies, no Amplify Magic, Crusader Aura in 0 of 13 paladin dreams, suppressers
slowed 4-7%; halves and stands not yet traced.

**Open** (a pull on `6e62e1cd2`): worm melee ~4-9, the most before the first tank death, its
killers mostly never attacked behind skeletons, suppressers and zombies; the guide's kill order,
which puts worms last again with area damage, postdates it, unread. Abomination melee ~4-8, nearly
all after the first tank death, unmoved by the raid healer's walk to a far tank; zombie ~3 at 25N, where healing threat and taunts keep switching
them, ~7 at 25H; 25N archmages ~7-13 (Volley, melee) and Lay Waste ~2-3, mostly after 7:00; Gut
Spray ~1-2; heroic Twisted Nightmares ~1.6-2.6 (on `42a171ef9` portal healers, below the 25-stack
skip, since removed).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `vd.health` | latch | Her health floored to 5%, from the scan: the only record, since a friendly boss is never sampled |
| `vd.wave` | per bot healer | `pre` while pre-effects show their visual, `open` while a real portal stands, `none` |
| `vd.healer` | traced map, healer → duty | `1` raid, `2` portal, `0` released |
| `vd.portalclaim` | traced map, healer → pre-effect | The claimed portal; `0` once it lapses |
| `vd.dream` | per bot | The flight rule: `refresh`, `gather`, `cloud`, `human`, `hover`, `descend`, `land`, `none` |
| `vd.cloud` | the bot that moves the shared cloud | `cloud` and the unit, `none` |
| `vd.target` | per tank and damage dealer | `skull`, `owned`, the add kind, `none` |
| `vd.side` | traced map, tank or damage dealer → half | `1` west (+y of her), `2` east |
| `vd.tank` | traced map, tank → abomination | The one it holds; `0` once it lapses |
| `vd.stand` | per bot tank | `hold`, `idle` while walking to its half's stand, `none` |
| `vd.distract` | per hunter bot | `zombie` while elected to Distracting Shot one, `none` |
| `vd.kite` | per bot | `ring ccw`, `ring cw`, `reverse`, `blocked`, `none` |
| `vd.snare` | per non-healer bot | The spell, `none` |
| `vd.dodge` | per bot | `column`, `burst`, `spray`, `blocked`, `none` |
| `vd.void` | per mana user | `step`, `blocked`, `none` |
| `vd.interrupt` | per bot | `volley` while elected to kick, `none` |
| `vd.freedom` | per bot | `hand`, `dispel` while elected to free a slowed kiter, `none` |
| `vd.push` | per shaman and priest bot asking | `open`, `closed` |
| `vd.beacon` | per paladin bot healer | `her`, `none` |
| `vd.defensive`, `vd.humancall` | per bot tank; per call | The ladder's cast name, `idle`; the button a human tank was told |

Dream State itself is the `aura` stream (70766), so no probe repeats it; each Column of Frost is a
3 yd hazard circle for 2.5 s. Notes are change-only per bot.

`tools/botobs/bosses/valithria_dreamwalker.py`; its banner names declared keys the pull never wrote,
and `--summary` adds the first three sections:

- `--health`: her start, peak and last `vd.health`, and when she first reached each 10% mark;
- `--chase`: per Blistering Zombie, its moving time and share at 7 yd/s or more (no creature aura
  reaches a trace, so speed is read off snapshots), the snares cast at it and whom it killed;
- `--tanks`: per tank's death, its yards from her spawn and from the raid healer then and 5 s
  before, that healer's mana, and the healing the tank took in its last 15 s by duty;
- `--waves`: per wave, pre and open times, the claiming healers and who entered Dream State;
- `--dream`: each Dream State window, `vd.dream` per bot and the `vd.cloud` counts;
- `--heal`: `vd.healer` per healer;
- `--mana`: per healer its duty, its casts and their share on her (`cast` rows aimed at her, since
  no `heal` row reaches her), when and how long it sat under 5% mana, and the Innervates it took;
  each Innervate with its target's mana; overheal on raid members by duty, Beacon of Light's free
  transfers aside;
- `--adds`: `vd.target` per bot, melee and ranged bots' live time on each pick, and `vd.tank` per
  tank;
- `--abominations`: each player an abomination's melee killed, against `vd.tank` then: its own tank,
  held by another tank (and that tank's `vd.kite` leg) or by none; and the time tanks kited while
  holding one;
- `--spray`: Gut Spray hits (the `aura` stream) on the abomination's snapshot target and on
  bystanders, and how many of those stood within 2.5 yd of it; deaths to it by role; spray dodges;
- `--suppressers`: per minute, the mean suppressers alive and channelling Suppression on her, and how
  many died and their median life, all off snapshots: no creature death reaches a trace, so a
  suppresser's last sample stands in;
- `--lives`: per add kind, the median life of those gone before the end, read the same way; per
  player its melee killed, the killer's age, the share of its samples a bot targeted it, and whether
  an add ahead of it in the kill order stood within 50 yd of her (`ahead`);
- `--zombies`: kites, snares, kicks, freedom, dodges and void steps per bot;
- `--push`: the open windows, the lust, Guardian Spirit and Beacon of Light casts, `vd.beacon`;
- `--defensives`: tank buttons and human tank calls;
- `--cheats`: uses in the pull, none of them hers;
- `--guide`: one line per guide tactic, its measured value and `PASS`, `FAIL` or `n/a` (untested)
  against the threshold in brackets: damage dealers' add samples on the first kind left in the kill
  order (75%+) and, with that rank on their half, on their own half (80%+); skeleton median life
  (20 s or less); suppressers channelling on her, mean (0.5 or less); halves (tanks, melee and
  ranged each within 1); bot tanks' median yards from their stand while an abomination's target (8
  or less) and abominations first held by their half's tank (75%+); the raid healer's median yards
  from its stand (6 or less) and bot tank samples within 40 yd of it (90%+); every raid-duty healer
  a Penance caster; Emerald Vigor or Twisted Nightmares removals on bots, those within 2 s of a
  death aside (0), with the peak stacks; zombie chase samples on a hunter (50%+, no bot tank taunt
  at a zombie), with Distracting Shots and `vd.distract` elections; Amplify Magic on her (by 1:00);
  paladin bots' Dream State windows with Crusader Aura up 3 s in (80%+); suppressers snared at
  least once (50%+).
