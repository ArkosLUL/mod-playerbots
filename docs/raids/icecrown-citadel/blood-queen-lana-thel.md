# Blood-Queen Lana'thel

Boss id 8, slug `blood-queen-lana-thel`, prefix `bql.` ([README](README.md)). Code: stem `BloodQueen`
(`src/Ai/Raid/ICC/BloodQueen/`); nodes `icc bql` dodge, vampiric bite, carrier fear guard, swarming shadows, keeper
ward, pact of darkfallen, tremor totem, bite meet, tank stance, mass dispel, whirl defensive, whirl cover, tank
defensive, anti fear, frenzy cc, taunt, brake, target, innervate, stand, redirect, heal spread; multipliers `icc bql
brake`, `icc bql splash`, `icc bql anti fear totem guard`; damage hook `IccBqlDamageScript`. Core:
`boss_blood_queen_lana_thel.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps a difficulty row through `GetSpellIdForDifficulty`. The world DB
remaps none of hers. Every area is a creature's or a player's on players: centre to centre.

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

`IccBqlPhaseOf` publishes `bql.phase` from her own state: `center` while passive with gravity on (the walk and Incite
Terror), `air` from takeoff until she lands, `ground` otherwise. Not a height test plus latches: they saw the walk late
and misread her tanked off-spot near the centre.

## Layout

A stand parks within 0.75 yd and walks back past 2.5. Every point is navprobed with `--nav 0x09` and settles within 0.1
yd of its Z; every node's 3x3 grid at 1 yd sees her ramp spot and her air spot 22 yd above the centre, and those in 38
yd of the tank spot see it and the group spots. The bowl is flat at 400.14 out to 37.5-39 yd from the centre (4595.71,
2769.42) on the sides and past 41 yd at the south end; the dais north of it is flat at 401.75 from 27 to 37.5 yd north,
12-14 yd either side of the tank spot, over a ramp, and drops to the council room below (z 361.17) 38.4-39.3 yd out, 30
degrees either side of north.

- **Tank spot** (4630.71, 2769.42, 401.75), 3.5 yd short of the dais edge (the old one was 1 yd). She stops 9.2 yd short
  of a tank she chases, on the ramp at (4621.51, 2769.42, 401.32).
- **Nodes** (`ICC_BQL_NODES`, 45): one triangular lattice for ground and air (rings round the centre, the old air slots,
  can't hold the ground rules) with 7.5 yd sides (6 yd splash plus two 0.75 yd park tolerances) within 25 yd of the
  centre, so a shadow on the inner lane misses it, plus three of its points on the dais edge 33-35 yd north, outside the
  lanes' ends and 8.3 yd or more off them: (4627.46, 2758.18) on the dais, (4627.46, 2784.16) on its slope, (4623.71,
  2751.68) on the bowl, each with a straight bot path from the centre. The 30 ground nodes keep 12 yd off the first
  fixed Pact spot: 20 are in caster reach of her ramp spot, 14 in heal reach of the tank spot too. The rest are air
  nodes. A ground node within 7.5 yd of a live group spot is given up: her latch moves the spots onto nodes 1, 3, 28 and 29.
- **Pact places**: a 4 yd lattice within 28 yd of the centre (149 points, `PickPactPlace`), a point taken only on floor
  within 2.5 yd of 400.14. The three fixed spots, 6 yd south of the centre and 8 yd either side of that, set the limit
  on hits and stand in when no point passes.
- **Lanes**: arcs of 35.5 and 30.5 yd round the centre, 40 degrees either side of north round the south end, a point
  every 5 yd: a horseshoe, so three live trails fit.
- **Melee groups**: 7.5 yd from her latched spot, behind her, then 60 and 120 degrees either side in that order (two
  groups 45 degrees), stepped 30 degrees at a time to at most 120 off her back when a shadow or a closer group fouls
  one, a group left with no spot joining the nearest (`bql.groupspot` `shared`, else `own`); on floor within 2.5 yd of
  her height, 36 yd of the centre. Groups 60 degrees apart are 7.5 yd apart, tested with 0.01 yd slack: float rounding
  failed the exact test, putting the second group at 90 degrees in half the pulls on `6e1e78f04`. 7.5 + 1.5 drift + 0.75
  park stays in her 10 yd melee reach. The groups 120 degrees off her back stand in her front arc, where she parries (a
  world boss 14% before expertise, no parry haste), 6.5 yd or more from the main tank; the one on the mirror's side lies
  5-7.5 yd from the mirror at the latches seen on `6e1e78f04`, often within a 6 yd splash.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
vetoes in `BloodQueenDefinition.cpp` and `Classes/BloodQueenMultipliers.cpp`. **User call** marks a choice only the user
changes (the ICC answers included); a number is the plan decision a `--guide` line is named by. Commits name the build a
figure comes from.

One bot can owe several duties at once. The order is the bite, a shadows trail, the Pact, a shaman's Tremor Totem,
meeting its biter: an Uncontrollable Frenzy waits behind a missed bite, and a trail dropped on the way to the Pact would
land there.

### Tanks and the mirror

- **The mirror stands on the main tank** and everybody else holds still until it carries the link (`bql.hold`): Blood
  Mirror first links at 2.5 s to whoever stands nearest. It takes the main tank's hits again plus Delirious Slash.
- **With one tank player the mirror is the sturdiest damage dealer** (`bql.tank`), plate first, latched so the link
  doesn't hop as buffs move health. None beside a second tank player, human included: two racing for nearest move the
  link.
- **The mirror stays off her until the first vampire** and is bitten after the other damage dealers: her bite takes the
  linked player, and a frenzied mirror walks off the main tank.
- **The main tank holds its spot all fight**, air phase included (`bql.tankstand`), shifting 2-6 yd along y off a
  shadow: with no shift a trail 5.7 yd off dropped its stand, it charged her at the centre on landing and the link went
  to damage dealers.
- **No Divine Shield on the main tank on the ground or once her Whirl starts**: the core skips an immune victim, so she
  turns on a damage dealer for up to 12 s, the link with her (30 deaths in 9 of 30 25H pulls). Lay on Hands and Divine
  Protection keep her. Earlier in the air phase it may.
- **Nobody walks closer to her victim than the mirror** (`bql.detour`): a bite, meet, Pact or stand walk goes round a
  ring of the mirror's distance plus 1 yd, at least 3 yd. A melee walking across the main tank and a caster passing at
  3.3 yd each took the link. A biter aims 2 yd past a target near her victim, for the same reason.
- **Walks re-aim as their target moves**, lowering their own booking: the mirror walked on 2 s to the main tank's old
  spot and lost the link.
- **Tank buttons** under 40% health, and for her holder and the mirror in the last minute (Wowhead saves them for the
  end): no hit of hers is predictable.
- **A tank out of its stance or bear form takes it**: a braked tank has no target, so its class strategy never shifts.
- Blocked: generic taunts (a mirror's would move Blood Mirror), Death Grip (it shares her taunt DR and drags her off the
  tank spot), tank caster form.

### First vampire and the brake

- **The planned first vampire** (`bql.firstvampire`, user call): one hunter's first Misdirection makes a top damage
  dealer her first bite, as Essence doubles most what it deals. It is planned on threat, as her bite goes (155): planned
  on damage done, which counts pets, she bit another in 18 of 171 pulls. Planned from 8 s, when the damage dealers have
  begun to rank; the 4 s redirect still ends before the bite at 15 s.
- **It stands 7.5 yd behind her toward the centre** (189): her bite's charge takes her to it, and she walks back onto
  the ramp spot, where the group spots fit. Bitten elsewhere she stays on a dais side, a melee bolt splashing 1.70
  others instead of 0.81. The line runs toward the centre, not off her victim, as from an east latch that one left the
  room; 12.5 yd off the tank spot; and it outlives her steps off the latch.
- **It holds its threat drops** (Mirror Image, Army of the Dead, Feign Death and the like): a -90M Mirror Image let
  another damage dealer pass.
- **The others are braked at 85% of its threat** until the bite (224): at 95% a shot in flight passed it.
- **The Misdirecting hunter is braked on the planned player's share** of her holder's threat while its Misdirection is
  up, and outright from its transfer's end: braked on its own threat it spent the redirect after the bite, and freed 2 s
  before the bite it outran the planned player in 3 of 20 pulls.
- **That hunter is the one whose Misdirection is back soonest**, and the opener redirect waits: the lowest-guid one's
  was cooling until 0:24, and the opener spent it at 0:00.2 in 60 of 60.
- **No Bladestorm or Killing Spree before the first vampire**: no brake stops hits under way, and each took her or the
  bite once.
- **All other redirects go on the main tank on cooldown** (user call); the generic Tricks went to a melee 7-11 times a
  pull, toward the brake.

### Bites

- **The target is the damage dealer with the most damage on her** (`bql.bite`, user call) the biter reaches in its
  Frenzy, nearest on a tie: Essence doubles a vampire's damage. Nearest first gave a median rank of 9-10. Then tanks she
  isn't on and healers: Warcraft Tavern's count of eight vampires by 3:30 at 10 needs them, and an Uncontrollable Frenzy
  costs more. Never the main tank: a vampire makes no threat.
- **The target walks, the biter fights on** (`bql.bitecall`, user call, 417): a pacified vampire walked 19-20 yd to it,
  bites coming 2.7 and 3.1 s after the Frenzy. The target's yards are cheaper than a vampire's. It is handed 8 s ahead
  so the walk fits and called 1 s ahead; trades between two biters cut the pairs' distance from 21 to about 14 yd.
- **An uncalled target pauses its stand walk** (`bql.bitewait`, 156): a biter a step behind never closes, and one ran
  into a mind control.
- **Bites wait out an air spread** (`bql.bitehold`, VG): second-wave pairs walked across the first one. No hold on the
  ground for the pair's next Frenzy (160): it cost about 2% of her health, while 25N wipes missed by 2.1-3.3%.
- **It bites by id**: 70946 is an override spell and never in the spellbook, so a name resolves to nothing.
- **No dispel takes Frenzy's pacify** (265): a freed vampire casts little but its bite, and 808 of 1314 dispels went
  there.
- **A mind-controlled vampire** (`bql.cc`) is controlled while any bot can and area damage near it is held; Death Coil
  works, fear doesn't (immune). One nobody can control for 2 s is killed (`bql.kill`, Wowhead) by damage dealers that
  are no vampire: its health makes the kill dear, and a vampire's doubled damage is worth more on her.

### Pact of the Darkfallen

- **Members meet where their longest walk is shortest** (`bql.pact`, user call, 417), hitting no more players than the
  fixed spot south of the centre would: there the farthest stood 28 yd off and a Pact lasted 3.3 s; replayed, 2.25 s. A
  3 yd lattice saves 0.06 s more; the stand nodes alone as places cost 0.1-0.2 s. Casts are broken, since a quarter of
  the ranged members started 1 s or later.
- **A human member who doesn't come is walked to** after 3 s.
- **Covers** (`bql.pactcover`, 261): Aura Mastery on every Pact it is ready for, never a Whirl, whose bolts are shadow
  and arcane, so there it trims only Shroud's ticks. Divine Sacrifice only on a Pact the Whirls spare it for: at 25 the
  second one and one after the last Whirl.
- **Nitro Boosts** on Pact walks over 10 yd (user call: a fast stack ends the damage), on frenzied bites, the ward
  keeper's walk and the mirror's way back from over 15 yd. None at the main tank's side on the opening walk: boots would
  run the mirror ahead of him.

### Swarming Shadows

- **The carrier walks a wall lane** (`bql.curve`), picking among every clear entry by the walk to it, the run it still
  lacks and 40 yd more for trailing past her within 8 yd. With only the nearest entry per lane it re-planned past her
  back; 30 trails within 5 yd of her fouled the group spots and one volley's splash hit 19. Barring those entries
  outright forced 58-67 yd walks across the centre.
- **Its cast is broken at the warning**: a cast in progress held 127 of 557 carriers 0.5 s or more, their trail starting
  on their stand.
- **Its lane walk's booking is cleared once the trail ends**: the movement gate refused an equal-priority dodge, and
  ended carriers walked on into old shadows.
- **It spends its own fear guard**, Divine Shield included, when the trail outlasts her walk: feared mid-trail it lays
  its pools wherever the fear takes it.
- **Walks go round shadows** (`bql.detour`), 8 yd longer at most, about the second a crossing costs. With no way round,
  a bite or Pact walk crosses and a stand walk stops where it is: walking on, dodge and stand took turns in 51 of 60
  pulls, 50-74 bot-seconds each.
- In the air the mirror has no melee keep: it drew the mirror toward her above the centre, late back on the main tank.
- The generic `avoid aoe` is blocked: it flees a shadow by 5 yd.

### Spread

- **One lattice for ground and air** (`bql.slot`, `bql.airslot`), 7.5 yd sides. Healers' ground nodes are measured from
  the main tank's held stand: from the tank itself, they took nodes west of the centre as she paused there and the
  mirror healer stood 43-60 yd off for 2.9-4.3 s of the opening.
- **Air nodes hold until 3 s after the Whirl ends**, when its last bolts land: let go at the channel's end, melee took
  nine in ten of its splashes.
- **Five melee groups** (`bql.group`, user call), behind her and 60 and 120 degrees either side: with three, a bolt on a
  melee splashed 2.1-2.2 others, 1.4-1.5 with five.
- **Three nodes on the dais edge** for the 25-man shortage, not the air nodes by the fixed Pact spot in the middle.
- **No opening positions**: her aggro radius is 23 yd.
- **Charge is blocked while she is off the ground**: a Feral Charge took a bite target up to her. **Force of Nature**
  while she or the target stands over 32 yd from the centre: the core puts treants within 5 yd of the target, and one
  fell off the dais edge and pulled Crimson Hall trash.

### The Whirl and its covers

- **Raid cooldowns go to the Whirls first** (Warcraft Tavern); class nodes spent them on any group damage. At 25 the
  Whirls come 103 s apart, under the 2 min cooldown of Divine Sacrifice and Anti-Magic Zone, so a lone holder keeps it
  for the second, the worst on heroic (`bql.coversave`); channels go at the first. At 10, 123 s apart, 2 min covers
  reach both.
- **Every bot that is no tank keeps a personal button for a Whirl** (VG), a paladin Divine Shield: 1-6 of 8-9 had one up
  before. Class nodes for Barkskin, Icebound Fortitude, Cloak of Shadows and such are held while they wouldn't be back
  in time, frenzied bots included.
- **Avenging Wrath waits for that Whirl**, as it locks Divine Shield for 30 s: 73 of 77 retribution paladins without a
  button had cast it in the 31 s before.
- **Lust waits for the last Whirl before Berserk** (VG's sheet), blocked outside the window by a multiplier of its own:
  the shared one passes a bot out of combat, as a shaman after Reincarnation is.
- Left out of the sheet: its spread rings, Pact marker, class bite order and clock-timed covers (her first Whirl's bolts
  land here after its Divine Sacrifice would end).

### Incite Terror

- **Priests ward themselves, not the main tank** (Warcraft Tavern, Wowhead): she is passive through the fear, and a
  warded priest can Mass Dispel the rest. The class ward on the main tank took the keeper's in 56 of 60 pulls.
- **One priest keeps its ward for the first shadows carrier a fear catches mid-trail** (`bql.wardkeeper`, user call): at
  25 the second fear's, at 10 the first's. Only for a trail outlasting the fear by 0.5 s: with less, the first fear took
  the ward the second one's carrier needs. Never a lone priest: the first fear would get no Mass Dispel.
- **Each shaman's Tremor Totem covers its own party but the tanks** (`bql.tremor`, user call): a pulse frees only the
  party within 30 yd. The drop waits for her walk, as a pulse before the fear is lost and the next comes 3 s later.

### Healers

- **One direct healer heals the mirror first** (`bql.mirrorhealer`, user call): the 25H mirror died first in 25 of 30
  pulls. No discipline priest: absorbs miss the mirrored share. Under 65% it stops its walk to heal: two bear mirrors
  died at 0:07 while the healers walked.
- **A paladin keeps its Beacon on the main tank**, so each heal on the mirror lands there too; the class beacon goes to
  the lower tank and sat on the mirror 82-96% of the time.
- **Heals skip a member another's cast is already on** (`bql.healskip`, user call), at this fight only: 24-31% of direct
  heals collided, while Shroud runs healers dry. A tank, a roster role or anyone under 25% keeps a second heal, as Blood
  Mirror lands the main tank's hits twice. Its spell list starts with the group heals, since the node outranks the class
  nodes that cast them.
- **Innervate only on healers** (user call): the class nodes spend it on the druid itself.

## Cheats

None, and none before: `bql.swarmingshadows`, a tank stripping Swarming Shadows, was removed earlier (the script never
puts it on her victim or the off-tank). Own-aura cancels (Ice Block before a bite) are not cheats.

## Known gaps

- A damage-dealer mirror carries the shared hits and Delirious Slash on DPS health: `--mirror` says how long each lasts.
- The Whirl's predicted hit lands each bolt 850 ms after its tick, not 1.3 s or more, ends with the channel, before the
  last third lands, and resists Shroud's ticks as the bolts', on the lower arcane rate: a little high.
- Humans hold no duty; two human Pact members apart still keep the Pact up, the bots meeting one.
- A 25-man kill takes non-vampire damage off her for seconds: `--cc` kill marks against the victim's death time say how
  long.
- Mass Dispel needs a warded or unfeared priest within 30 yd of a cluster, and Fear Ward's 3 min cooldown (2 min
  glyphed) wards only the first Incite Terror: at the second, 120 s (25-man 100 s) later, only a glyphed 10-man priest
  is warded, the rest waiting for their Tremor Totem or the fear's end (`--fear` freed early).
- The keeper has the carrier's warning, 0.3-3.4 s before the fear (`0f8518b8e`), to reach and ward it: a fixed shadow
  priest stood within 30 yd at the warning in 43 of 58 second fears.
- A party member flees until the Tremor pulse, later than 0.5 s after a GCD or a slow AI tick: a 22.5 yd stand plus the
  totem's 3 yd offset from the shaman leaves 4.5 yd of the 30 yd pulse.
- A shaman carrying Swarming Shadows over her walk drops nothing: the shadows hold lets only its walk run.
- Percent cuts (Shield Wall, Divine Protection, Icebound Fortitude) and absorbs miss the mirrored share, which only
  immunity and health count against (`Unit::DealDamage`): the mirror's buttons cut only Delirious Slash and direct hits,
  and `--defensives` against its deaths says whether to pick health buttons.
- Pact members walking in hurt bots within 10 yd of their path: a 7.5 yd spread has no 10 yd corridor, and the guides'
  walk to one fixed spot pays more.
- At 25N the fifth wave of Frenzies came at 5:20-5:22 on `9aed8c1b4` with 8-9 players left to bite for 16 vampires; each
  earlier bite pulls it forward, about 5 s in all, and a vampire with no target is mind controlled 10 s later. The
  Essence gained should end the kill first (estimate).
- Three live trails can fill both lanes; the carrier then takes the best partial run (`--shadows`).
- With no clear point inside 16 yd and 8 yd extra (`bql.detour` `blocked`), a bite or Pact walk crosses straight, and a
  melee's or Tremor shaman's stand walk across a shadow waits where it stands until the trail ends: only nodes are
  re-dealt for a clear walk.
- A melee group spot only follows her once she has stood still 0.5 s; while she walks, generic reach follows her, so a
  bolt on a melee then splashes 4.4-5.5 others (`6e1e78f04`; `--splash` `moving`).
- On 25-man the ground nodes run short with more than 20 casters and healers; the rest hold no stand.
- A bite target still dodges, meets a Pact or walks its own trail while its biter chases it, and a held biter's target
  walks on until the hold lets go.
- A ranged bot dealt a dais-edge node at a landing can pass nearer the main tank than the mirror walking back: on
  `9aed8c1b4` a mage 11.7 yd off took Blood Mirror for 2.3 s with the mirror 16.5 yd off, and Delirious Slash killed it
  (1 of 122 landings).
- A carrier whose trail ends under the first Incite Terror (2:09) stands feared in it, dodging nothing (`bql.dodge`
  `blocked`): the 2:01 trail ends 0.1-1.9 s before the fear in nearly every 25-man pull, too late for the keeper's ward,
  and her fear runs a victim 28-43 yd off her a random 9-18 yd, often back over its trail (ticks under the fear in 24 of
  60 pulls on `2ecfc013c` and `f12edcb70`). Boxed between an older trail and the wall, it has no exit that crosses no
  shadow, so its dodge walks through one into the fear (icch30 on `eb505e4c1`). Stopped in its own last shadow at the
  trail's end, it cannot step 4 yd clear before a tick lands in the 0.3 s to the fear (iccn29 on `72e8bfe59`).
- The mirror starts at the drop point, 55 yd from the tank spot, and released melee chasing her can pass it there (one
  25N pull a build).
- The first-vampire brake starts with the plan at 8 s: a player already far past the planned one may still lead at her
  bite at 15 s.
- A human planned first vampire holds no stand.
- The brakes hold casts, not threat already under way: on `ab30657c7` a braked destruction warlock's DoTs carried it
  past the planned player, on `eb505e4c1` a death knight sharing the planned one's spot, on `72e8bfe59` a hunter braked
  0.9 s before the bite with a shot in flight (icch9), then 5% under the planned player's threat, less than one shot or
  DoT tick.
- A carrier whose lane re-plans as she walks to the centre can turn back over its own fresh trail, and the fear then
  holds it there (one pull on `ab30657c7`).
- A plan hops when its player turns ineligible after the Misdirection landed: a 25H mirror dead at 0:11 made the planned
  melee the damage-dealer mirror for 0.3 s (icch14 on `347e9b710`).
- A carrier still inside 8 yd of her once its trail lands pays the 40 yd on every entry, so nothing steers its trail off
  her melee then. Trails 8-13.25 yd from her (a group spot's 7.5 plus 5.75 clear) cost nothing and still foul group
  spots: on `852104884` 85 lane walks of 20 yd or more trailed within 13.5 yd of her, 63 of them 8 yd or more off.
- r14: unused `bqlBotCurrentCurve`, `bqlAirSlotMemory`, `bqlBotSlotMemory` (`ICCScripts.h`, whose keys this stem reuses)
  and `NPC_SWARMING_SHADOWS`, `SPELL_PACT_OF_THE_DARKFALLEN`, `SPELL_BLOODBOLT_WHIRL` in `ICCData.h`; hoist one walk
  base.

## Test runs

Scenario `icc-blood-queen` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire and the council set
done, the princes and the intro NPC despawned (an evading prince would undo the council's kill), the ICC zone buff off
but at 25H, where from `72e8bfe59` every member and pet carries the 30% buff (plan decision 205). The raid drops in her
bowl at (4575, 2769, 400.14), DC engages her on the main tank, and she respawns 20 s after a wipe. Two tanks and five
healers at 25, two and two at 10; the mirror is the DK (design A) or the bear druid (B, C). Parties fill five at a time
in slot order (tanks, healers, damage dealers): at 25 the resto shaman's holds both tanks and two healers, and the
enhancement and elemental shamans lead two more; the shadow priest is the ward keeper. On `0f8518b8e` 263 of 1500 party
members at a fear stood over 30 yd from their shaman. The video sheet's jobs go by class: at 25 every design has each
one (Divine Sacrifice only from a paladin talented into Divine Guardian); at 10 (two tanks, the first two healers and
six damage dealers) the only druid is B's and C's bear tank, so Innervate and a non-tank's Barkskin go undone, C's only
paladin is its tank, so Aura Mastery and a non-tank's Divine Shield do too, and no design has a hunter, so the first
vampire gets no Misdirection.

**Done** by the rule: 8 of 10 clean per roster design at 25N, 8 kills of 10 per design at 25H (deaths not counted, the
ICC answers), then the 10N and 10H checks. Met at 25N and 25H on `72e8bfe59`, `50b75b0cb` and `9aed8c1b4`, at 10N on
`42a171ef9`; 10H is open (0 of 30 on `6e62e1cd2`). Polishing goes on past the rule (plan decision 255).

Kills of 30 pulls a size on the builds that changed the plan; the window reports hold the rest:

| Build | What it brought | 25N | 25H |
|---|---|---|---|
| `98994c87b` | air nodes held to the last bolt, Tremor just after the fear | 28 clean | 0 |
| `71b843665` | five melee groups | 28 clean | 0 |
| `f1cd37a61` | five healers instead of four | 28 clean | 1 |
| `5d8570dba` | the enchant fix | 25 | 1 |
| `347e9b710` | no ground bite hold | 26 | 0 |
| `ab30657c7` | the first vampire planned behind her | 29 | 0 |
| `72e8bfe59` | healer nodes off the tank stand; 25H with the 30% zone buff | 28 | 30 |
| `490b0daf0` | Bladestorm held, the ring round her victim | 26 | 29 |
| `50b75b0cb` | blocked stand walks stop, the brake at 85% | 29 | 30 |
| `9aed8c1b4` | Frenzy off the dispel list, treants held | 30 | 30 |

On `9aed8c1b4` one bot died in the 60 pulls (a landing link), median kill 5:20 at 25N and 4:49 at 25H. Before the zone
buff every 25H miss was her Berserk. The 25N kill sits just before it (330 s): five healers for four cost about 5% of
the damage, a ground bite hold about 2%, the upstream core fixes 1-2%.

**Open**, ranked:

1. Damage: one 25N wipe at Berserk 1.6% short (`50b75b0cb`). `--pace` and `--vampires` judge it.
2. Swarming Shadows at the second fear: feared players fleeing from air nodes into the carrier's lane; at 10H the first
   fear catches a carrier with no guard, and the lone priest keeps no ward.
3. A pet pulling Crimson Hall trash (about 1 pull in 60): an enhancement shaman's Feral Spirit, a feared hunter pet off
   the bowl, pets pathing out of it from 14 s.
4. The first volley after a landing splashes 3.0 players against about 1.4, with melee walking in. No death; holding
   melee off it would cost about 5 s of their damage a landing.

**Next pulls should show**, for plan decision 417: `--meets` Frenzy to bite near 0.5 s (2.7 at 25N, 3.1 at 25H), the
biter walking under 5 yd (19-20), Pacts about 2.3 s (3.3) with their hits on others no more (19); `--bites` no mind
control; `--vampires` Essence seconds up at each minute; `--mirror` no link off the mirror from a meet walk; `--loops`
no run. Every `--guide` line passes in every pull.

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

`tools/botobs/bosses/blood_queen_lana_thel.py --help` says what each flag prints; `--guide` holds each tactic and plan
decision against its threshold. A saved button counts as spent early by the lowest of the snapshots either side of the
cast and the player's own damage rows, since the snapshots alone missed a dip.
