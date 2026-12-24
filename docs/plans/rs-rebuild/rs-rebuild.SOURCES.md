# Ruby Sanctum: what the guides and narrated videos say

Input for the tactic tables: each tactic in our own words, by boss and job, with its sources. Tactics
only. Where a guide states a mechanic (a count, a radius, a timer), the core script decides; the
`facts/` files hold it. Points marked **[1]** rest on one source.

Texts: `build-toc-wt/_guides-rs/text/<slug>.<tag>.md` under the core root, videos in
`<slug>.video.md` with the second of every line and "on screen" marks for the footage analysts.

## Sources

| Tag | What it is |
|---|---|
| `wt` | Warcraft Tavern, Classic. Its 10 and 25 pages are one guide, counted once |
| `wowhead` | Wowhead Classic, Halion page (2024-05-10), minibosses included. Its overview page has no tactics |
| `tth` | Ten Ton Hammer, 2010 |
| `mt` | Mythic Trap, Classic. Its text sits in `raw/mt/halion.html`; the converted file holds only the site menu |
| `kurn`, `typeh`, `wotlkt`, `wracnel`, `underct` | 2010 raid blogs: general, healer, general, general, warlock. `kurn`'s raid had failed on Halion; parts of `typeh` come from the test server |
| `aestu` | 25 heroic, 2010-09: the most detailed heroic guide |
| `bear` | 25 heroic, 2010-07, an add tank **before their first kill** |
| `totemz` | 10 heroic, 2010, a realm-first guild |
| `feral`, `wowth`, `medpri`, `honor` | 2010 raid diaries: tree druid 10H/25H, 10N, 10-man priest, 10-man paladin tank |
| `wiwar`, `wispr`, `witot`, `wirx`, `wihal`, `wibal`, `wipal` | WoW Insider columns, 2010: warrior, priest, shaman (partly **test server**), healing lead, general (**test server**), moonkin, holy paladin |
| `mill` | Millenium, French, Classic |
| `ith`, `frosty`, `bf` | One text lineage (Crusader's Coliseum), counted once |
| `esq` | Portuguese blog, 2017, **private server** |
| `choco`, `subtle` | Videos on trash and minibosses: retail 10-man 2010; Classic 2024, tank's view, also Halion |
| `krip`, `shin`, `tldr` | Videos on all bosses: test server 2010; Classic 2023, built on `krip` and Wowpedia; Classic 2024 |
| `sero`, `tfp`, `fish` | Halion videos: 25N 2010; 25H 2010; normal, **private server** |
| `snip` | Search-result text of the Wowpedia Commander page. The page itself refuses us, so unchecked |

Position drawings, all Halion, under `_guides-rs/`: `img/wt25/halion/` (start, Combustion run, meteor
crossing, beam), `img/bear/halion/*.bmp` (25 heroic: raid spot, Inferno and Ember spots, quadrants with and
without beams), `img/totemz/halion/` `*hallionstart2.png`, `*andershalion7.png`, `*hallionpos1.png` (10 heroic),
`wowhead/Halion*_files/29429.jpg` (heroic beam quadrants). None exists for a miniboss or the trash.

## Trash

**7 independent sources** (`choco`, `subtle`, `kurn`, `medpri`, `wiwar`, `wirx`, `ith`), but only
`choco` and `subtle` give a whole plan. Wowhead, Warcraft Tavern, Ten Ton Hammer: nothing.

- **Packs that matter:** two of 2 Invokers, 2 Assaulters, 1 Commander on the way in `choco 0:21`. Later two pulls
  of 2 Elites at the back `choco 1:25`, on the way to Zarithrian `subtle 3:04`. `snip` adds smaller
  ones: 2 Invokers with 1 Assaulter, and 2 Assaulters.
- **Commander.** Rallying Shout gives +25% damage per ally within 8 yards, +100% in a full pack `kurn, medpri`.
  Get him out of the pack, by one of two ways:
  - a tank taunts him and drags him well away, he dies first `choco 0:29`; pull him out `wiwar, kurn`; at least 10 yards `snip`;
  - crowd control on the pull, kill him last: Hibernate `subtle 1:05`; "must be CC pulled" `ith`; `medpri`, `kurn`.
- **Rest of the pack:** strongest tank `choco 0:51`. A second tank holds the other Invoker about 10 yards out `snip`.
- **Kill order:** Commander, Invokers, Assaulters `choco`; pack by area damage, sleeping Commander last `subtle`;
  Invoker, Commander, Elite, Assaulter `snip`.
- **Interrupt:** Invokers' Flame Wave every time, it knocks back everyone near `choco 0:55, subtle 0:45, kurn, medpri, ith`;
  stuns and silences too, Charge back after a knock `wiwar`. Scorch isn't worth the kick `subtle 0:45`.
- **Crowd control:** dragonkin take Hibernate, Freezing Trap, Wyvern Sting, Repentance, Sap `kurn`. Some raids sleep the
  Invokers instead `wirx`. No Whirlwind or other area damage next to a controlled mob `wiwar`.
- **Assaulters:** face them away, cleave and shockwave `choco 1:13, subtle 0:30, kurn, ith`.
- **Elites:** one tank can hold both; a 2 s stun; can be disarmed `subtle 3:10` **[1]**.
- **What must be cleared:** the area around Baltharus, his wave throws people into packs `kurn, wiwar, typeh`. Leftover
  trash does not join Halion `subtle 0:25, 3:58`; `kurn` only suspected it does.

## Baltharus the Warborn

**14 independent sources** (`wt, wowhead, tth, kurn, typeh, wiwar, wispr, witot, medpri, wowth, ith, choco,
subtle, krip`) and `esq`. Broad agreement; the exact spot and the clone's path rest on `choco` alone, on
screen. Called the hardest of the three `kurn, wispr`.

- **Tank spot:** back against something solid so Repelling Wave can't move him: the tree root beside the trunk
  `choco 2:00, esq`, a wall `wowhead, kurn`, anything `subtle 2:10`. Boss faces away from the raid (all).
- **Clone tank:** waits out of the frontal cone and joins at the root just before 50% `choco 2:08`; stays out of the wave
  altogether, so he isn't stunned when the clone appears `wiwar`. Takes the clone at once and moves it off, facing away
  `typeh, tth, kurn, wiwar, medpri, wispr`. On 25-man two clone tanks `typeh, kurn`.
- **If the clone tank can't take it:** swap roles, main tank on the clones `tth` **[1]**. One tank can hold all, with cooldowns `subtle 2:45, wowth`.
- **Melee:** behind him, 12 yards from the tank where possible `choco 3:00`, or at his side but never in the cone `tth`.
- **Ranged and healers:** at range, out of the wave `tth, wispr`; 12 yards from melee and tank `choco 3:12`; spread the whole
  fight `typeh`; 12 yards from each other, or on 25-man pairs and threes per spot `kurn`. Backs to a tree `kurn`.
- **Enervating Brand:** the carrier leaves everyone by more than 12 yards at once and returns when it is gone (all). It boosts
  the boss's damage, so the tank answers with a cooldown `wowhead`, a priest helps with one `wispr`.
- **Blade Tempest:** tank cooldown or trinket each time `choco 2:24, wiwar, wowth`; both tanks when two spin at once `wowth`.
- **The push to a clone:** single target damage only until the clone tank has it `wiwar`. If Blade Tempest comes just
  before the threshold, stop damage, let it end, then push `choco 2:31` **[1]**.
- **Target:** the original only; clones vanish with him (all but `ith`, which kills each copy or ignores it, "see what you prefer").
  Mark the real one `tth, subtle 2:41, krip 0:45`.
- **Healers:** HoTs and Earth Shield before the wave, Earth Shield on the clone tank `witot`.
- **Heroism:** none, except `esq` (one here, one on Halion).

## Saviana Ragefire

**15 independent sources** (`wt, wowhead, tth, kurn, typeh, wiwar, wispr, witot, medpri, wowth, honor, ith, choco,
subtle, krip`) and `esq`; `wowth` and `honor` speak only of the enrage. **No source says where in her area to
tank her** or where she lands. Called the easiest `kurn, wispr`.

- **Tank:** one is enough `typeh`; face her away (all). Damage dealers at her sides `wt, tth` or behind `ith`; the
  narrator of `choco` saw no tail swipe (4:02).
- **Enrage:** remove at once with Tranquilizing Shot or Anesthetic Poison (all). `kurn`: easier with, possible without. `wowth, honor`:
  without it hurts. Then tank cooldowns in a fixed order and raid healing `choco 4:14`. A rogue can keep the
  poison on a third weapon `wowth`.
- **Air phase, raid:** two schools.
  - Stack tight so the marked can run out `choco 4:29, wiwar, frosty`.
  - Spread out `wt, tth, medpri, typeh, ith`; the marked still avoid others.
  - Either works `subtle 1:44`.
- **Air phase, marked players:** at least 10 yards from everyone `kurn, wowhead, choco 4:42` and from each other `choco`; a
  fixed place for them, there the water `typeh` **[1]**. Disengage, Nitro Boosts `wt`.
- **Landing:** the tank picks her up `wiwar`. If he was caught by Conflagration and still wanders, the other tank or a plate
  damage dealer with cooldowns takes her `choco 5:03, medpri`.
- **Healers:** area healing in the air phase `ith, witot`. Fire resistance aura or totem `kurn`.
- `esq`: the off-tank taunts her when she tries to take off (private server only).

## General Zarithrian

**15 independent sources**, the same as for Saviana, and `esq`. Where to tank him rests on `choco` and `tth`; everything about the adds is disputed.

- **Position:** ranged and healers go to where he stood, the tank drags him to the wall on the far side `choco 5:56`; pull
  him aside `tth`; the raid stays close to him so adds run into the off-tank `wispr`. Face him away `ith, frosty`.
- **Cleave Armor swap:** at 2 `kurn`; 2-3, and back when the first tank's stacks are gone `wowhead`; 2-3 `witot`; 3 `tth, wiwar,
  choco 6:07`, then whenever one's own stacks run out `choco 6:19`; 3-4 `typeh`; 4 `esq`.
- **No swap:** Hand of Protection or Divine Shield clears the stacks `wt`, one tank does the fight, at about three
  `subtle 3:20`.
- **Fear:** Tremor Totem, Fear Ward on the tanks (nearly all). External cooldown on the tank `choco 6:24`. While the tank is
  feared he goes for people who are not: a warrior who broke the fear died to one hit `honor`, `typeh` and `esq` agree.
  So nobody but the tank should break it early. Fade when adds arrive with the fear `wispr`.
- **Adds, who takes them:** the tank who isn't on the boss `wowhead, tth, choco 6:39, ith`; a third tank on 25-man `wiwar,
  typeh, ith`; melee damage dealers on 10-man `typeh`, a plate one takes the second `honor`; sleep one `wowth`; Death Grip
  them together `subtle 3:33`.
- **Adds, what to do with them:**
  - everyone switches and kills them `tth, kurn, typeh, wowth, bf`;
  - ranged kill them, melee stay on the boss `ith, frosty, choco 6:57, wiwar`;
  - bring them to the boss and cleave `wowhead, subtle, krip`;
  - ignore them and step away `medpri` **[1]**;
  - late in the fight only hold them and finish him: below about 700k on 10-man `choco 7:12`.
- **Interrupts:** Lava Gout by kick (all). Blast Nova can't be kicked `kurn, subtle 3:38, shin 3:01`, a stun stops it `shin 3:01`;
  `wowhead`, `krip` and `frosty` want it interrupted. Assign the interrupters `frosty`.
- **Healers:** switch to the add tank, Earth Shield on each new boss tank `witot`.

## Halion: raid and split

About **30 independent sources**; the 25 heroic tactics rest mainly on `aestu, bear, tfp, wowhead, subtle`, the 10 heroic on
`totemz, feral`.

- **Tanks:** one per realm. A third for the adds on 25 heroic `aestu, bear, wowhead, subtle 8:53`; two is possible `subtle 4:04`.
- **Healers:** 25-man 4-5 `wowhead`, 5 `wihal`, 5-7 `wt`, 6-7 `typeh, aestu, sero 0:11`; 10-man 3 `typeh, wowth, wihal, totemz, medpri`,
  2 at a push `wt, totemz`.
- **Split in phase three:** melee in twilight, ranged in the physical realm (all). Half the healers each `wt, wowhead`, but more in
  twilight because of the aura `typeh, wracnel`; 10-man 1 physical, 2 twilight `totemz, medpri, wowth`. Paladins, shamans and
  Discipline outside, druids and Holy inside `wipal, wirx, esq, wowth, feral, wt`.
- **25 heroic:** more damage in the physical realm because of the adds `wowhead, tldr 2:07`; 1-2 more `shin 11:55`; **15-17 players
  physical, 8-10 twilight** `subtle 8:33`; half and half `aestu, tfp 5:32`.
- **Buffs:** move a hunter or moonkin across so each realm has its big raid buffs `wt`. Split by players' real damage, not by
  head count `wotlkt`. A battle-resurrection druid belongs in the physical realm: the dead always lie there `feral, wotlkt`.

## Halion: phase one

- **Where:** in the middle `wt, wowhead, totemz, tfp 0:19, bear` (drawings), or at the edge `tth, wihal, wiwar, mill, typeh, medpri,
  sero 0:34`. For the edge: room to run out, breath and tail point nowhere. Against it: at the wall the meteor's
  fire can't spread and killed the tank at once `wirx`. The heroic guides `tfp, bear, wowhead, totemz` all use the middle.
- **Tank:** back up a little, turn him 45°, raid at his right rear leg `aestu`. Main tank does not move otherwise `tfp 0:26`.
- **Raid:** everybody on one flank, close together, just behind the front legs `kurn`; loosely `wt, wowhead`. Always his left flank `esq`. On both
  flanks: only `wracnel`. Ranged a little further out `sero 0:44, wowth`. Melee never in front: a parried swing speeds up his
  next hit and can kill the tank `aestu, tfp 5:23`.
- **Meteor Strike:** the stacked raid baits it, then all go **through him to the other flank** in about 5 s and stay there until the next
  `wt, wowhead, aestu, bear, tldr 1:06, tfp 1:32, shin 5:15, fish 10:01`. Cross at his lower middle and back legs: the tail
  only stuns, the cleave kills `aestu`. Or step 15 yards aside `tth`.
  On the tank: he runs through the dragon and spins him `wt`, backs up 15 yards `tth`.
- **Adds (25 heroic).** Keep Embers 15 yards from the Inferno, its aura makes them stronger (all).
  - One dedicated off-tank takes everything `wowhead, shin, tldr`; or split:
  - *Inferno:* on Halion's tank by Misdirection, as it **can't be taunted** `aestu`; Halion's tank **taunts** it `subtle 5:53`; third
    tank at Halion's front `bear`; off-tank 15 yards away, later dragged under Halion and cleaved `tfp 1:49`.
  - *Embers:* add tank stands on the raid, rogue uses Tricks and Fan of Knives, Death Grip strays `aestu, tfp`; near the hind
    leg, Holy Paladin with Righteous Fury catches them `bear`; Holy Priest pulls them into the tank's Consecration with
    Circle of Healing `wispr`; melee may hold some `feral, typeh`.
  - *Kill order:* Inferno, Halion, Embers `aestu`; Inferno first `bear`; Embers first by area damage, then the Inferno
    `tfp`; ranged on the Inferno while melee cleave Embers `typeh`; with strong area damage both at once `subtle 6:03`.
- **The push to 75%:** stop at 77-78%, clear all adds, then push `bear`; clear all adds first `wowhead`; or push after at most two
  meteors and leave the last Embers to those outside, or the enrage gets tight `aestu`.

## Halion: Combustion and Consumption

- **Carrier:** straight to the nearest edge, at once, dispelled only there (all). A three-stack patch at the edge is better than a one-stack
  patch in the middle `totemz`. The edge is under 5 s away on foot `tfp 1:10`; keep speed for the way out `wt, wowhead` or for
  the way back `tfp`. Melee cross through the boss `mill`. Never enter a portal with it: it goes off there `totemz`.
- **When to dispel:** as soon as he is in place; look, don't count `wispr, wipal, wirx`; at most two stacks `kurn`; after 4-5 s `sero 3:01`.
  If he doesn't run, wait `kurn`. At the very rim, so half the patch falls outside `fish 2:02`.
- **Who:** one named dispeller per realm, not a tank healer `feral, typeh, wracnel`; mages, paladins, druids clear themselves at the
  edge `aestu`. Magic and curse removal both work (all).
- **Twilight:** give the carrier Hand of Freedom `wt, wowhead, subtle 6:56, shin, tldr, tfp, totemz`, Body and Soul `feral, typeh, wispr`.
- **With the beams about to come:** at the edge of the beam that is moving away `wt`; run on in the orbs' direction `wowth`; diagonally
  forward to the edge `totemz`; stay in the raid's own quadrant and use its outer edge `wowhead` (drawing).
- **Heroic, phase three:** patches count in both realms. The physical side drops them next to old ones `wowhead, tldr 2:15`, goes round the
  room in one direction `typeh`, and its tank turns Halion so the raid stands where the fewest patches are `totemz`.

## Halion: phase two and Twilight Cutter

- **Entry:** the twilight tank alone first, with HoTs and a big own or external cooldown on him before he clicks `wt, feral, wispr, kurn, fish
  10:16`; raid 1 s later `aestu`. Halion wakes when anyone acts there `aestu`, or by himself after a few seconds `mill`.
- **Who stays outside:** the physical tank and 1-2 healers `typeh, kurn, mill, wihal, wotlkt, tldr, ith, mt, witot`; on 25 heroic two tanks,
  1-2 healers, maybe a hunter `aestu`. Or no healer: the tank bridges it `honor`, or his healer goes out just before 50% `wracnel`.
- **Place:** Halion in the exact middle (all). Raid close together on his **left** flank `bear, totemz, wowth, wowhead, wotlkt`, on both flanks `mill`.
  Not too close: the hitbox leaves about 10 yards, which gives more time `tfp 5:02, subtle 7:33`.
- **Idle orbs:** stand still and do damage; turn only while the beams are on `aestu, bear, wibal, wowth, tfp, subtle, typeh`. The orbs are
  back where they stopped when the next beam starts, so stopping at once leaves everyone in place `typeh, wowth`.
- **Beams:** begin turning clockwise a few seconds before (all); the boss mod counts twice, the beam comes at the end of the
  second, 5 s timer `subtle 7:42`. The tank keeps the beam on his right and steps left, away from it `fish 2:39, wotlkt`. He
  turns on Halion's centre at a steady pace `aestu, wt`: too fast hits the raid with the tail, too slow with the beam.
- **Normal:** the beam runs almost lengthwise through him `wotlkt`, from 1 to 7 o'clock with his head at 12 `wowth`, at 45° `typeh`.
- **Heroic:** tank in one quadrant, **raid in the next one** `bear, wowhead` (drawing: he faces west, tank in the west quadrant,
  raid south at his left flank), `totemz, tfp 4:43, shin 10:55`. Lean towards the leading beam for one more cast `feral`;
  walk close behind a beam `typeh, tth`.
- **Calls:** one damage dealer watches the orbs and calls `totemz`; the tank calls start and stop `aestu`.
- **Tank in the beam phase:** a cooldown for each, in a rotation `aestu, feral, tfp 5:28`.

## Halion: phase three and Corporeality

- **Entry:** physical tank picks him up at once with cooldowns, healers heal him beforehand `aestu, wowth, kurn`. Twilight pauses its
  damage until the physical side stands `typeh`. Ranged hybrids heal until the healers are up `wibal`. Leave when no beam is on `totemz`.
- **Reading it:** each realm shows **its own** percentage. The side below 50 deals too much, the side above 50 too
  little `wotlkt, kurn, fish 4:24, sero 5:27, underct`. `tfp 6:09` says the opposite, which fits only if the
  number is read in twilight.
- **Goal:** 40-60 `kurn, wihal, totemz, mill, sero`; within 5-10 points on heroic `aestu`.
- **What to do**, three schools:
  - the side ahead slows or stops until it is 50 again `totemz (at 40), kurn, tfp, wt, wiwar, fish, honor`, in `sero`'s raid five calls
    in 100 s (7:55-9:31);
  - do nothing, it corrects itself: "stopping should never be needed" `wotlkt, wowhead`; plan the split well, only short stops `aestu`;
  - players change realm: one warlock near a portal hops `wowth`, one or two damage dealers `typeh, wt, tth, kurn, mill`. `aestu`
    forbids it on heroic, or only with Hand of Protection on the player.
- **Empty realm:** he heals `totemz, mill, tldr 2:03, krip 5:43`. When someone dies and can't be raised, a damage dealer crosses over `wt`.
- **Physical side:** phase one again, Inferno first, adds dead before the next meteor `aestu, shin 12:02`. Raid in a loose arc of
  about 60° `aestu`.
- `esq` (private server): deliberately more damage inside, so the few outside hit a vulnerable boss.

## Halion: cooldowns and class jobs

- **Heroism:** at the start of phase two once the tank stands `bear, typeh, totemz, wotlkt, underct`; at the first beam with all cooldowns `tth`;
  on the pull with Fire Elemental `aestu`; at 51% `typeh` as second choice. Not in phase three, one realm only gets it `totemz, wotlkt`.
- **Enrage:** 8 min on heroic, a few dead damage dealers lose the race `aestu`; no problem on 25 heroic in heroic
  Icecrown gear `wowhead`, on 10 heroic `totemz`, on normal `typeh, medpri, wowth`.
- **Paladin:** Aura Mastery when a breath falls into a movement `aestu`; fire aura outside, shadow aura inside `aestu, wt`; Divine
  Guardian for the adds `wowhead`, Divine Sacrifice `wt, tfp`; Hand of Freedom.
- **Hunter:** Misdirection ready for every Inferno `aestu`. **Rogue:** Tricks and Fan of Knives on Embers.
- **Mage:** decurses himself, Blink; damage on Halion and Inferno `aestu`. **Warlock:** circle 15 yards from his place `underct`, or on the
  other flank `aestu`.
- **Priest:** Guardian Spirit or Pain Suppression on the tank before the portal `feral, wispr`. **Druid:** HoTs before it; Swiftmend kept
  for beams; travel form works; shifting removes the snare `feral, aestu`.
- **Death knight:** Death Grip Embers to the add tank, no Army of the Dead `aestu`. **Shaman:** Magma Totem on Embers `aestu`.
- **Soaks:** none in this raid; no source names one.

## Where the sources disagree

The script or the DBC settles the first group, the interview the second.

Mechanics:

1. Baltharus's clones on 25-man: at 66/33 `kurn, wispr`, 70/35 `typeh`, 75/50/25 `tth, witot`, 50 only `wt, wowhead`. On 10-man: 50 (all but `tth`).
2. Saviana's beacons: 10-man 2 `choco, frosty` or 3 `kurn, shin`; 25-man 5 `kurn, wowhead, frosty` or 6 `wt, shin`.
3. Zarithrian's adds per wave: 2 and 4 `kurn, typeh`, 3 `wowhead`, 6 `wt`. Fear 8 yards `wowhead` or 40 `typeh, witot`. Blast Nova
   interruptible or not.
4. Living Inferno: tauntable `subtle` or not `aestu`.
5. Beams: an immunity helps `aestu` or not `subtle 7:12`. Idle time 20 s (most) or 15 `wowhead`.
6. Patches: 40 s `wowhead, tth, totemz, typeh` or permanent on heroic `tldr`.
7. Leftover trash joins Halion `kurn` (a guess) or not `subtle`.

Tactics:

1. Commander: dragged off and killed first, or asleep and killed last.
2. Baltharus: raid spread all fight, or only the branded player leaves.
3. Saviana in the air: raid stacked or spread.
4. Zarithrian: swap at 2, 3 or 4 stacks, or one tank cleared by a paladin; adds for all, for ranged only, or cleaved at the boss.
5. Halion phase one: middle or edge.
6. Inferno first or Embers first, and which tank takes which.
7. Adds all dead before the portal, or a fast push that leaves Embers to the outside team.
8. Corporeality: stop damage, let it balance itself, or move players.
9. Heroism: phase two or the pull.
