# Rotface

Boss id 5, slug `rotface`, prefix `rf.`. Code: stem `Rotface` (`src/Ai/Raid/ICC/Rotface/`); nodes `icc rotface` dodge,
sacrifice, lust, shield, freedom, totem, infected defensive, tank defensive, dispel, ooze taunt, kite, carrier, cure
walk, freer walk, target, stand; multipliers `icc rotface ooze splash`, `icc rotface self cure`. Raid conventions:
[README.md](README.md). Core: `boss_rotface.cpp`. Main guide: the video guide `rotface.video.md` and its assignment
sheet, the Guide column's source unless a row names another.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; the Spell constructor remaps a cast, so code matches the base id through
`GetSpellIdForDifficulty`. Every area below is a creature's or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Mutated Infection 69674/71224/73022/73023 | From 14 s on one random player but his victim, every 14 s; 25-man only, 2 s shorter every 90 s down to 6 s at 6:00. Disease, 12 s, 3.4-3.6k (10N), 3.9-4.1k (25N, 10H), 4.9-5.1k (25H) a second, healing taken -50% (-75% heroic). Its removal, by expiry, cure, death, or the purge of Divine Shield or Ice Block (nature and shadow school), summons a Little Ooze on the spot | The first: its carrier moves away from everyone, then is cured. The second: cured, and the two carriers meet. Later ones walk into the Big Ooze. A damage dealer with it presses a defensive | Carrier walk (`rf.carrier`), a cure duty (`rf.dispel`), a walk to the carrier with no curer in reach (`rf.curewalk`), the infected bot's defensive |
| Little Ooze 36897 | 500k threat on its player, taunt-immune, 8 yd/s. Weak Radiating Ooze 10 yd every 2 s; Sticky Ooze on its victim 5 s in, then every 15 s. Merges with another Little Ooze within 8 yd (every 0.5 s) into a Big Ooze | Move it out of the raid | Carrier walk; area damage held near it; all but carriers and the kiter keep 10 yd off |
| Big Ooze 36899 (25: 38123) | 4 yd/s. Opens on the nearest player, then threat only. A physically immune player's threat is suppressed (`ThreatReference::ShouldBeSuppressed`), so the ooze, like a Little Ooze off its immune victim, turns to the top unsuppressed threat. Swings average 31k (10) and 54k (25) before armor (DamageModifier 88.2 and 152.5, level 82). Radiating Ooze 10 yd every 2 s; absorbs a Little Ooze (+1) or a Big Ooze (stacks added) within 8 yd: Unstable Ooze 69558, +20% a stack. Taunt diminishing returns (0x80000); immune to snares, stuns, roots (-361) | The ooze tank taunts each and kites it at once, back and forth on the outer ring, never hit; a second Big Ooze goes to the first (Wowhead) | The kiter (`rf.kiter`, `rf.bigooze`); the two players whose oozes merge into a new one shield first (`rf.shield`) |
| Unstable Ooze Explosion 69839 | At 5 stacks, 4 s cast. At its end a stalker 38107 marks where every player and pet stands, and a missile flies there from the ooze at 5 yd/s: 9.8-10.3k (10N), 11.7-12.3k (25N, 10H), 14.6-15.4k (25H) within 6 yd. The ooze turns invisible 2 s later and lingers so for a minute; the bots' scan skips it | Plant through the cast, move off your spot when it explodes; Divine Sacrifice on it, paladins in turn | Everyone, kiter and carriers included, keeps 12.5 yd off it through the cast; then a dodge clear of every mark until it lands. Divine Sacrifice in the cast's last 2.5 s (`rf.sacrifice`) |
| Sticky Ooze 37006 | A 30 s puddle: 2.9-3.1k (10), 3.9-4.1k (25) a second within 6 yd, -50% speed with no mechanic, so no freedom clears it | Avoid | Dodge; places and kite legs keep clear |
| Slime Spray 69508 | From 20 s, every 20 s, at a random non-tank: a stalker 37986 at the target, 1.5 s cast, 5 s channel. He casts on himself and faces the stalker, so it is the cone's axis. Each second 69507/71213/73189/73190 hits a 25° cone (10N, `spell_cone`) or 24° (others) at any range, and anyone within 2 yd of him | Step left or right of him | Dodge out of the cone |
| Ooze Flood | From 8 s, every 25 s, one quadrant: random first, then counter-clockwise. Its two ground stalkers 37013 carry 69783/69797/69799/69802 for 5 s, then 69788 for 20 s, each casting 69789/71215/71587/71588 every second within 25 yd: 4.4-4.6k (10N), 5.4-5.6k (25N, 10H), 6.3-6.7k (25H), a snare of -25% (normal) or -10% a stack to 10 (heroic). Never within 13.9 yd of his spawn. A high stalker channels each warning onto its nearest ground stalker, and the ticks name the high one; the north-west one at 152 degrees warns but never floods (no tick in 164 north-west floods at 25N and 25H on `5d8570dba`) | Step left or right of it or into melee; the kiter crosses it, freed by Hand of Freedom or Anti-Magic Shell (Wowhead). Warcraft Tavern's "no slow on normal" is wrong: 69789 and 71215 slow | Places there change at the warning; dodge; kite legs stay dry and wade only with no dry leg left; the freedom duties (`rf.freedom`, `rf.carrierfreedom`); `rf.flood` |
| Vile Gas, heroic | Putricide casts 69240 (73019/73020) from 15-20 s, every 15-20 s, triggered, at a random player more than 14.5 yd from him (5 yd past both combat reaches) when 3 (10) or 8 (25) stand there, else anyone. 8 yd round the victim at cast; 6 s: damage, -50% speed and confusion (69248), and every carrier hits allies in 8 yd every 2 s. A confused tank loses his hold (`ThreatReference::ShouldBeSuppressed`), so he swings at the next on threat, 46-51k at 25H | Ranged spread so it doesn't chain; healers keep out of a carrier's splash | Places 8.75 yd apart; on heroic outer places and their holders' dodges and walks keep out of his pick range, melee and his tank dodge inside it; others step out of 8 yd round a carrier; a gassed kiter with its ooze within 20 yd spends a defensive |

Sticky Ooze's and the flood's slows are shadow-nature, so Anti-Magic Shell keeps both off. He has 8 yd combat reach, so
his melee reaches 10.8 yd and a hunter's minimum range against him 15.8 yd. He follows only a tank more than 10.8 yd
away. No phase, no Berserk in this script. His boundary is x 4385..4505, y 3082..3195. His state reaches `IN_PROGRESS`
only at Putricide's balcony point, seconds in, so his gate (`RfGate`) is open and live from his combat: every node,
rule, multiplier and the tick start at the pull.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
vetoes in `RotfaceDefinition.cpp` and the multipliers. **User call** marks a choice only the user changes. Commits name
the build a figure comes from.

### His tank

- **It drags him back past 4.5 yd**: his 10.8 yd reach keeps him where the pull left him.
- **After 2 s on no tank with one tank alive, that tank takes him** (`rf.taker`, user call) and a damage dealer takes
  the kite: a wipe had the kiter kiting on while he killed 17. Only with one live tank: with two, the main tank taunts
  back itself once Vile Gas's confusion ends.
- **The holder and the kiter ignore a player's skull**, each keeping its unit.
- **No opening positions**: 8 s to the first flood, 14 to the first infection.

### The kiter

- **One bot tank, the main tank only until another is free** (`rf.kiter`), unless a Big Ooze is on it: a flick onto the
  assist tank at the pull made the main tank the kiter for the whole fight, and a kiter's generic taunts are blocked.
- **With no such tank a Death Knight, then a paladin damage dealer**, never standing for the ooze: Dark Command and Hand
  of Reckoning need no stance or form, and a 25-man swing averages 54k.
- **It kites from the pickup on** (`rf.bigooze`), against Wowhead's hold under 3 stacks, which drew 446 swings on it. An
  ooze on it within 15 yd goes before a loose one, and its dodges clear that ooze: most first kiter deaths came from the
  ooze it towed.
- **Ring at 36 yd, counter-clockwise first**: floods move that way, so a kiter behind one is never flooded onto.
- **It wades a flood only with no dry leg either way** (`wade`): a 3-stack ooze hits a tank for ~25k a second, a flood
  for 4.4-6.7k. Floods leave a towing kiter's dodge, which pulled it out of the leg the kite walked again.
- **A towing kiter dodges no nearer than 32.5 yd from his spawn**: a puddle costs less than its ooze's aura on the outer
  ring.
- **It taunts only an ooze not on it, never at the immune level.** No Misdirection onto it: the shots on him would hand
  it his threat.
- **Its rotation stays free mid-leg**: an instant's facing lasts until the next spline update, and a cast-time spell is
  refused anyway.
- **Only the kiter threatens an ooze**: debuffs on other attackers, Army of the Dead, Death Grip and a warrior's Taunt,
  Heroic Throw and Shockwave on one are held. Spread DoTs took a bear's oozes to warlocks and priests. Its pet attacks
  him, never the ooze.
- **The ooze spot lies opposite the latest flood** (`rf.oozespot`), so it never floods while it is the spot. At a
  handover the warned quadrant counts (`rf.flood` too), as the old flood's last tick can overlap the warning.
- **Hand of Freedom goes to the kiter first** (`rf.freedom`), its own before a paladin's; a near-rooted kiter is freed
  anywhere, the nearest non-tank paladin walking to it (user call), at normal too. The generic party cast is blocked:
  688 of 764 went to any slowed player. A freer counts as ready during its global cooldown, else its duty flickers.
  Anti-Magic Shell frees a wading Death Knight.
- **Nitro Boosts only where the run decides a death** (user call): an infected carrier whose walk outlasts its
  infection, a kiter its ooze can swing at.

### Infections and merges

- **The first carrier is cured away from everybody** (`rf.dispel`), once only the kiter is within 12 yd and a bot
  carrier 30 yd out; later ones at the merge, anyone under 35%.
- **Its point is the nearest clear one to its own bearing** (`rf.carrier`), within its reach, 13.5 yd from all but the
  kiter, and **kept while clear**: picked again each tick it swung and sent the walk through the centre, and near the
  ooze spot the walk crossed the spray and the marks. It stops once its cure duty stands, and turns at once to a new
  point, as the move lock holds a same-priority walk behind the old one.
- **A walk to a ring point waits while it crosses the spray**, else walk and dodge traded steps until the infection
  lapsed.
- **A walking carrier ignores a mark it leaves 2.5 s before landing**, and dodges keep 12 yd off the first carrier's
  point while any clean try can: all 7 missed first cures of two builds came under explosion marks.
- **A carrier meets a moving Big Ooze on its line to its victim**: aimed at its current spot, lapses rose from 57 to 131.
  No fixed back-and-forth arc as on the sheet: floods wet a third of the ring, and turning back passes the ooze in its
  reach.
- **A carrier over 50% wades a flood** once waiting would lapse its infection (user call), and gets Hand of Freedom for
  the flood's slow (`rf.carrierfreedom`, user call), never Hand of Protection, which turns its ooze onto the raid.
  Freedom lifts neither Vile Gas's nor Sticky Ooze's slow.
- **An infected carrier keeps 10 yd off a stray Little Ooze and gets no cure nearer** (`stray`): two meeting make
  another Big Ooze, whose first swing kills, 9-24 times in 30 pulls.
- **Priests use Cure Disease before Abolish Disease**, whose ticks cure a re-infected player wherever it stands.
  Cleansing Totem is replaced, not only blocked, as one already down keeps pulsing.
- **A curer walks to a carrier no curer reaches** (`rf.curewalk`), never the holder, the kiter or a carrier.
- **The two whose oozes merge into a new one take a physical shield** (`rf.shield`, user call), for its opening swing:
  the carrier before its cure, the partner with it, as an early one turns its Little Ooze away. Never a tank or the
  kiter, whose suppressed threat would lose the pickup.
- **A magic defensive for an infected bot, healers included**, never Divine Protection, whose Forbearance blocks the
  merge shields, or Cloak of Shadows, which strips the disease where it stands. A Death Knight keeps the runic power its
  ready one costs.

### Places

- **A bot keeps its place** (`rf.place`, user call), one a dodge ends on included, until a flood, puddle or the range
  takes it: walking back to fixed slots cost ranged 29% of the fight at 25H, a dodge only 5-8%. A place in the next
  flood costs 15 yd more, since 45% of the walks out of one ended there.
- **8.75 yd apart on heroic, 5 on normal**: Vile Gas is heroic only. Over the sheet's four group spots, where the gas
  chains.
- **Healers stand out with the ranged**, on every difficulty, as with too few outside Vile Gas hits the melee pile;
  fewer than three healers stand inside, since two outer ones can both be 44 yd from the kiter. They are placed first,
  to cover the kite ring.

### Dodges

- **Explosion: 12.5 yd off the casting ooze for all, then off every mark** (`rf.dodge`): marks appear at the cast's end
  and fly 5 yd/s, so 12.5 yd leaves 2.5 s for the step. Dodging the marks only gives the kiter 1 s.
- **Divine Sacrifice in the cast's last 2.5 s, above the dodge** (`rf.sacrifice`), paladins in turn, its redirect
  dropped once Divine Guardian is up: in a 1 s window a tank mid-rotation never cast it on 34 explosions.
- **Slime Spray: step out of the cone.** Stacking on his centre stands in its 2 yd core.
- **Heroic: outer holders dodge and walk outside his Vile Gas pick range, melee and his tank inside it**, before
  anywhere else: a mark dodge 15-19 yd out had a cast pick the melee pile and hit 8-14. A melee carrier dodges like a
  ranged one, its job being on the ring.
- **A gassed kiter spends a defensive**, as its ooze closes 24 yd in the 6 s.
- **Lust 5 s after the pull**, once positions settle, from an encounter node.

## Layout

Every stand is computed round his spawn, bearings counter-clockwise from east: places every 5 degrees, the tank spot at
0, the ooze spots at 45 + 90q on the kite ring, the damage dealer kiter's wait at 75 + 90q, kite points every 10
degrees. The floor is navprobe-clean (`--nav 0x09`, settled z 360.385, in sight of his spawn) on rings 3 yd or less
apart from 2 to 41 yd at 72 headings, as are paths from the outer ring to the kite ring and across the room, and 2211
chords between ring points are clear: every computed spot (cure walks, pick-up stand-offs, dodges, all inside 41 yd) is
covered. His ooze valve and door (shut all fight) lie past 45 yd and, placed, change none of it. A flood takes about a
third of the outer places.

## Cheats

None: `rf.nitro`, `rf.spitefulfury` and the skull icon write are gone.

## Known gaps

- The kiter keeps a kited Big Ooze by its threat and instants alone; heal threat and Starfall's stars (any enemy within
  30 yd of the druid) can still pull it, a damage dealer kiter's sooner (no threat multiplier). The taunt hits the
  immune level after four taunts inside 15 s of each other. `--grabs` gives the share on the kiter and who took the
  rest.
- Sticky Ooze's slow has no mechanic, so only a Death Knight's Anti-Magic Shell keeps it off a kiter. A paladin walking
  to free the kiter leaves its place, a healer its heal reach, and with no clear point 25 or 28 yd from the kiter stays
  put. The shell a wading Death Knight spends isn't there for a 4-stack ooze. A wade can find no leg at all (every point
  a puddle or past the ooze); the kiter then stands in the flood, which its dodge no longer sees. A damage dealer
  kiter's pick-up walk ignores floods its dodge still sees, so the two can trade steps at a flood's edge until the ooze
  is within 25 yd: `rf.dodge` `flood` rows between `rf.bigooze` `pickup` rows show it. Vile Gas's slow and root carry no
  mechanic either, so no freedom lifts them off a carrier.
- A carrier's meeting point assumes the ooze walks straight at its victim; each turn of the kiter moves it, re-aimed
  past 2 yd. A Little Ooze target is still walked to where it stands.
- A carrier's walk still crosses the raid; those within 10 yd step off its Little Ooze after the first tick.
- Call of the Elements can drop a Cleansing Totem again; it pulses until the next tick replaces it (only with the opt-in
  `cleansing` water totem strategy).
- At 25H a flood and a Big Ooze near the ring leave too little room for 8.75 yd each, so a gas can catch a neighbour or
  two.
- A loose Big Ooze past taunt range stays on its victim while a Big Ooze on the kiter is within 15 yd of the kiter.
- On heroic the kiter, 36 yd out, is a Vile Gas target, and its ooze still catches it in the 6 s of confusion; only the
  defensive answers it.
- With no second bot tank and no Death Knight or paladin damage dealer, no one kites, and a lone tank kiter never takes
  him. Humans hold no duty, but get cured and their gas avoided.
- The taker walks to him with its Big Oozes on it until the new kiter taunts them off.
- A new Big Ooze opens on the player nearest its birth, usually the carrier just cured beside it, since the second
  Little Ooze spawns at that carrier's feet: 37-50k at 25H, often lethal. No stand answers it; a shield does only while
  a button is ready (4-5 births a pull against 1.5-5 min cooldowns), and the partner's, going out with the cure, can
  land after the birth. Deterrence only parries from the front. Behind a shield the ooze turns to the top threat
  anywhere in the room until the kiter's pickup taunt.
- Carriers towing a Little Ooze don't keep off each other's, so two can still meet away from the Big Ooze (`--births`
  `littles` beside a live one). An infected carrier held off a stray can die to the infection, its Little Ooze then
  spawning where it fell.
- An explosion can leave no spot inside his pick range clear of every mark (about a fifth of melee dodges replayed on
  `fbd076c73`'s marks); those melee still step out of it, where a gas can pick them.
- A flood can tick from a ground stalker the scan saw warned but never flooding, so places, dodges and kite legs treat
  it as dry: in 4 of 30 25H pulls on `5d8570dba` a ranged stood 18.5-24 yd from it, and icch21's kiter waded in under 10
  stacks. Cause unknown; traces carry no stalker auras.
- With no ring point in the first carrier's reach clear of hazards and the spray, the fallback at its bearing can still
  sit in a flood or across the spray.
- A carrier's own low-health Divine Shield, Ice Block or Cloak of Shadows, from its class strategy, purges its infection
  where it stands, its Little Ooze spawning away from the Big Ooze.
- A paladin carrier can spend its Hand of Freedom on another carrier, left without one for its own flood slow. `--guide`
  `carrier freedom` counts only Hand of Freedom, so a carrier's own Escape Artist or Every Man for Himself reads as
  unfreed.

## Test runs

Scenario `icc-rotface` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done (Marrowgar,
Deathwhisper, Gunship, Saurfang), the raid dropped north of his door at (4445.7, 3095, 360.39), DC engages him on the
main tank; Precious stays; zone buff off. Two tanks and five healers at 25, two and two at 10; 25N and 25H first, the
10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design are clean:
a kill with at most 5 deaths. 25N passes on every build since `e01f91cf8`. 25H, clean A/B/C:

| Build | Clean | | Build | Clean |
|---|---|---|---|---|
| `6e62e1cd2` | 7/6/9 | | `5d8570dba` | 9/8/10, passes |
| `f1cd37a61` | 4/2/9 | | `852104884` | 8/7/9 |
| `f094c7a60` | 5/9/4 | | `347e9b710` | 8/10/9, passes |
| `f6aff54e5` | 9/9/9, passes | | `9aed8c1b4` | 10/10/9, passes |
| `f12edcb70` | 9/7/9 | | | |

**Baseline** `9aed8c1b4`, 30 pulls each, all kills, median 4:15 at 25N, 3:56 at 25H. 25N: 22 deaths, 17 to Big Ooze
melee, 5 to his. 25H: 33 deaths: Big Ooze melee 14 (11 pulls), Vile Gas 7, his melee 6 (3 pulls), explosion 4, flood 1,
Radiating Ooze 1. `--guide` passes 27-30 of 30 on every line. `--walks`, share of the living time spent walking at 25H /
25N: ranged 28.7% / 27.8%, healers 27.2% / 22.3%, melee 12.2% / 11.5%, tanks 40.0% / 39.7%; place changes a pull 151 / 1496.

**Open**, ranked:

1. Walking: the kept places should halve it. Replayed on the baseline's traces they give ranged 13% and healers 12% at
   25H, 11% and 10% at 25N.
2. A new Big Ooze's opening swing, from cures beside the live Big Ooze and from births in the raid after lapses (Known
   gaps); `--guide` `merge` and `--births` judge them.
3. Vile Gas at 25H, casts hitting two or more (Known gaps).
4. His melee: in the first seconds on melee or a healer (DC engages from 27 yd), on confused tanks, and on the raid once
   both tanks are dead (`--tanks`).
5. The kiter caught by the ooze it kites: a heroic flood's stacks while it wades, Sticky Ooze's slow, a flood the scan
   never saw (Known gaps), and after a tank kiter's death the damage dealer kiters (`--kiterdeaths`).
6. First cure at 25N; a flood-slowed carrier left unfreed: a paladin carrier's Hand spent on another carrier (Known
   gaps).

**Next pulls should show** (`--walks`, `--vilegas`, `--guide`): ranged and healers walking about 15% at 25H and 13% at
25N; about 80 place changes a pull at either size, no bot trading two places; at most 20% of walks out of a flood ending
where it floods next; at most 2.45 players hit a gas cast; the kiter without a healer in 40 yd no more than 3% of the
time; `healers out`, `first cure` and `merge` holding; median kills near 3:47 at 25H and 4:04 at 25N, since a ranged
deals about half its damage while walking.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `rf.target` | per bot | The resolver's rule: `skull`, `ooze`, `boss` |
| `rf.kiter` | raid | The elected kiter's guid, `0` none |
| `rf.taker` | raid | The one live tank due to take him after 2 s on no tank, `0` none |
| `rf.bigooze` | kiter | `none`, `spot`, `pickup <ooze>`, `kite <ooze>`, `wade <ooze>`, `hold <ooze>`; `tank <ooze>` on builds before the guide round |
| `rf.freedom` | raid | The bot due to free the kiter, the kiter itself included, `0` none |
| `rf.sacrifice` | raid | The paladin due to cast Divine Sacrifice on the explosion under way, `0` none |
| `rf.carrier` | per bot | Merge walk to `ooze`, `wade` (through a flood), `little`, `spot`; `none` |
| `rf.dispel` | infected → bot | The cure duty; `0` released |
| `rf.shield` | player → bot | The shield duty before a merge that makes a new Big Ooze, the player itself for its own button; `0` released |
| `rf.curewalk` | per bot | The carrier a curer walks to, `none` |
| `rf.carrierfreedom` | carrier → bot | The bot due to free a slowed carrier, the carrier itself for its own button; `0` released |
| `rf.place` | per bot | `<why> <bearing> <yards>` from his spawn: `start`, `back` (after a duty), `flood`, `sticky`, `range` (what took the last one), `crowd`, or kept without a walk, `dodge` (where one ended) and `here` (where it stood); `none` released. Builds to `9aed8c1b4` wrote `rf.slot` |
| `rf.flood` | raid | The flooding quadrant counter-clockwise from east, 1-4; `0` none |
| `rf.oozespot` | raid | The ooze spot's quadrant, 1-4; `0` no merge pending |
| `rf.dodge` | per bot | `<hazard> <branch> <yards>`, hazard `spray`, `mark`, `sticky`, `flood`, `gas`, `burst`, `ooze`, `little`, `stray`, branch `place`, `stay`, `move`, `out`, `in`, `tight` or `cross`; `hold`, `<hazard> none`, `<hazard> locked`, `pinned` |
| `rf.defensive` | per tank or kiter | The ladder's pick, `idle` outside a window |
| `rf.humancall` | per sender | The button a human tank was told to press |
| `rf.vilegas` | event | Heroic: the victim of each cast, `txt` the spell id |

`tools/botobs/bosses/rotface.py --help` says what each flag prints; `--guide` holds each video-guide tactic against its
rule, and `--summary` is `--births`, `--kiterdeaths` and `--vilegas`. Its banner names declared keys the pull never
wrote.
