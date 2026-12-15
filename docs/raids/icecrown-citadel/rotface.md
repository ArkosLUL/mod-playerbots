# Rotface

Boss id 5, slug `rotface`, prefix `rf.`. Code: stem `Rotface` (`src/Ai/Raid/ICC/Rotface/`); nodes
`icc rotface` dodge, sacrifice, lust, shield, freedom, totem, infected defensive, tank defensive, dispel,
ooze taunt, kite, carrier, cure walk, freer walk, target, stand; multipliers `icc rotface ooze splash`,
`icc rotface self cure`. Raid conventions: [README.md](README.md). Core: `boss_rotface.cpp`. Main guide:
the video guide `rotface.video.md` and its assignment sheet, the Guide column's source unless a row names
another.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; the Spell constructor remaps a cast, so code matches the base
id through `GetSpellIdForDifficulty`. Every area below is a creature's or a player's on players: centre to
centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Mutated Infection 69674/71224/73022/73023 | From 14 s on one random player but his victim, every 14 s; 25-man only, 2 s shorter every 90 s down to 6 s at 6:00. Disease, 12 s, 3.4-3.6k (10N), 3.9-4.1k (25N, 10H), 4.9-5.1k (25H) a second, healing taken -50% (-75% heroic). Its removal, by expiry, cure, death, or the purge of Divine Shield or Ice Block (nature and shadow school), summons a Little Ooze on the spot | The first: its carrier moves away from everyone, then is cured. The second: cured, and the two carriers meet. Later ones walk into the Big Ooze. A damage dealer with it presses a defensive | Carrier walk (`rf.carrier`), a cure duty (`rf.dispel`), a walk to the carrier with no curer in reach (`rf.curewalk`), the infected bot's defensive |
| Little Ooze 36897 | 500k threat on its player, taunt-immune, 8 yd/s. Weak Radiating Ooze 10 yd every 2 s; Sticky Ooze on its victim 5 s in, then every 15 s. Merges with another Little Ooze within 8 yd (every 0.5 s) into a Big Ooze | Move it out of the raid | Carrier walk; area damage held near it; all but carriers and the kiter keep 10 yd off |
| Big Ooze 36899 (25: 38123) | 4 yd/s. Opens on the nearest player, then threat only. A physically immune player's threat is suppressed (`ThreatReference::ShouldBeSuppressed`), so the ooze, like a Little Ooze off its immune victim, turns to the top unsuppressed threat. Swings average 31k (10) and 54k (25) before armor (DamageModifier 88.2 and 152.5, level 82). Radiating Ooze 10 yd every 2 s; absorbs a Little Ooze (+1) or a Big Ooze (stacks added) within 8 yd: Unstable Ooze 69558, +20% a stack. Taunt diminishing returns (0x80000); immune to snares, stuns, roots (-361) | The ooze tank taunts each and kites it at once, back and forth on the outer ring, never hit; a second Big Ooze goes to the first (Wowhead) | The kiter (`rf.kiter`, `rf.bigooze`); the two players whose oozes merge into a new one shield first (`rf.shield`) |
| Unstable Ooze Explosion 69839 | At 5 stacks, 4 s cast. At its end a stalker 38107 marks where every player and pet stands, and a missile flies there from the ooze at 5 yd/s: 9.8-10.3k (10N), 11.7-12.3k (25N, 10H), 14.6-15.4k (25H) within 6 yd. The ooze turns invisible 2 s later and lingers so for a minute; the bots' scan skips it | Plant through the cast, move off your spot when it explodes; Divine Sacrifice on it, paladins in turn | Everyone, kiter and carriers included, keeps 12.5 yd off it through the cast; then a dodge clear of every mark until it lands. Divine Sacrifice in the cast's last 2.5 s (`rf.sacrifice`) |
| Sticky Ooze 37006 | A 30 s puddle: 2.9-3.1k (10), 3.9-4.1k (25) a second within 6 yd, -50% speed with no mechanic, so no freedom clears it | Avoid | Dodge; slots and kite legs keep clear |
| Slime Spray 69508 | From 20 s, every 20 s, at a random non-tank: a stalker 37986 at the target, 1.5 s cast, 5 s channel. He casts on himself and faces the stalker, so it is the cone's axis. Each second 69507/71213/73189/73190 hits a 25° cone (10N, `spell_cone`) or 24° (others) at any range, and anyone within 2 yd of him | Step left or right of him | Dodge out of the cone |
| Ooze Flood | From 8 s, every 25 s, one quadrant: random first, then counter-clockwise. Its two ground stalkers 37013 carry 69783/69797/69799/69802 for 5 s, then 69788 for 20 s, each casting 69789/71215/71587/71588 every second within 25 yd: 4.4-4.6k (10N), 5.4-5.6k (25N, 10H), 6.3-6.7k (25H), a snare of -25% (normal) or -10% a stack to 10 (heroic). Never within 13.9 yd of his spawn. A high stalker channels each warning onto its nearest ground stalker, and the ticks name the high one; the north-west one at 152 degrees warns but never floods (no tick in 164 north-west floods at 25N and 25H on `5d8570dba`) | Step left or right of it or into melee; the kiter crosses it, freed by Hand of Freedom or Anti-Magic Shell (Wowhead). Warcraft Tavern's "no slow on normal" is wrong: 69789 and 71215 slow | Slots there swap at the warning; dodge; kite legs stay dry and wade only with no dry leg left; the freedom duties (`rf.freedom`, `rf.carrierfreedom`); `rf.flood` |
| Vile Gas, heroic | Putricide casts 69240 (73019/73020) from 15-20 s, every 15-20 s, triggered, at a random player more than 14.5 yd from him (5 yd past both combat reaches) when 3 (10) or 8 (25) stand there, else anyone. 8 yd round the victim at cast; 6 s: damage, -50% speed and confusion (69248), and every carrier hits allies in 8 yd every 2 s. A confused tank loses his hold (`ThreatReference::ShouldBeSuppressed`), so he swings at the next on threat, 46-51k at 25H | Ranged spread so it doesn't chain; healers keep out of a carrier's splash | Spread slots; on heroic healers and ranged return to their own ring once it has room, an outer-ring one with no outer slot takes an overflow spot past his pick range, outer-slot and overflow holders keep out of that range, melee and his tank dodge inside it; others step out of 8 yd round a carrier; a gassed kiter with its ooze within 20 yd spends a defensive |

Sticky Ooze's and the flood's slows are shadow-nature, so Anti-Magic Shell keeps both off. He has 8 yd
combat reach, so his melee reaches 10.8 yd and a hunter's minimum range against him 15.8 yd. He follows only a
tank more than 10.8 yd away. No phase, no Berserk in this script. His boundary is x 4385..4505, y 3082..3195.
His state reaches `IN_PROGRESS` only at Putricide's balcony point, seconds in, so his gate (`RfGate`) is
open and live from his combat: every node, rule, multiplier and the tick start at the pull.

## Duties

- **Main tank**: the bot tank he hits holds a stand 5 yd east of his spawn (4445.87, 3137.31). Once he is
  4.5 yd off it, the stand moves 9 yd past the spawn on the far side from him until he is back within 2.5.
- **Taker** (`rf.taker`): once he has spent 2 s on no tank and the one live tank is a bot, it takes him
  with its class taunt, skipping a player's skull and cure walks, and leaves the kite to a Death Knight,
  then a paladin damage dealer; none is named with no such damage dealer. It stays the taker until
  another tank lives.
- **Kiter** (`rf.kiter`): one bot tank, not the one holding him, an assist tank first, kept while it can;
  with none, a Death Knight, then a paladin damage dealer. A damage dealer, or the main tank with no Big
  Ooze on it, is kept only until a tank other than the main tank is free (the main tank is free whenever
  he drops his victim for a moment, and would take the duty for one refresh). Its duty (`rf.bigooze`):
  with carriers out and no Big Ooze it waits at the ooze spot; it taunts a Big Ooze not on it from 30 yd
  (`icc rotface ooze taunt`, never at the immune level of taunt diminishing returns) and walks to it,
  unless a Big Ooze on it that it would kite is within 15 yd (9 for a damage dealer kiter with a Little
  Ooze on it): it kites that one instead. It kites one on it from the pickup on: once the ooze is within
  15 yd, a leg of 20, 30, 10 or 40 degrees in that order
  (20 degrees is 12.5 yd) along the kite ring (36 yd), counter-clockwise first, to a point 16 yd from the
  ooze, dry by 28 yd, clear of puddles, its walk not through the ooze's aura or a flood. With no dry leg
  either way it wades (`wade`), the longest leg first; floods leave its dodge, and one under it moves it
  on whatever the ooze does. It drops a cast that pins it once the ooze is within 10 yd or it stands wet.
  It holds while it carries an ooze itself. Kiting with that ooze in swing reach (its melee range plus 1
  yd, with the core's leeway for two moving units) and free to move, it spends Nitro Boosts after the
  walk. Kiting, with its ooze on it, or off its bursting one, it never dodges within 32.5 yd of his
  spawn. Kiting, its dodge spot clears every Big Ooze on it by 11 yd plus the dodge's margin, its walk
  crossing none it stands 11 yd from. Generic taunts are blocked for it.
- **Damage dealer kiter**: never stands for a Big Ooze (no `hold`). It waits 30 degrees
  counter-clockwise of the ooze spot, walks to 20 yd of an ooze it has to taunt from past 25 yd, is cured at
  once while it tows, and with a Little Ooze on it lets the Big Ooze to 9 yd so the two merge behind it.
- **Freedom** (`rf.freedom`): a towing kiter with a snare or root and its ooze within 20 yd, or
  near-rooted (rooted, or slowed 50% or more by a snare or root) anywhere, casts its own
  Hand of Freedom, Every Man for Himself or Escape Artist, else the nearest paladin bot within 30 yd and in
  sight with Hand of Freedom ready (its global cooldown aside) casts it on it. With none in reach of a
  near-rooted kiter, the nearest such paladin bot but a tank, carrier or cure walker walks to 25 yd of it
  (else 28) like a cure walker, its stand released (`icc rotface freer walk`). A Death Knight kiter in a
  ticking flood, not its warning, casts Anti-Magic Shell. A carrier but the kiter, players included
  (`rf.carrierfreedom`, carrier → freer), with a snare or root, no Hand of Freedom on it and its merge
  target past 6 yd casts its own of those three if a bot, else gets the nearest such paladin bot, never
  the kiter or its freer, one carrier per paladin, kept while it can. A bot's own cast needs the power to
  pay for it. Generic party Hand of Freedom is blocked.
- **Ooze spot** (`rf.oozespot`): the kite ring point at the middle of the quadrant opposite the latest
  flood, so it moves on a quadrant with each flood and never floods while it is the spot; the south-west
  one before the first flood. At a handover the old flood's last tick can overlap the next warning, so
  the warned quadrant counts (`rf.flood` too).
- **Carriers** (`rf.carrier`): a bot with Mutated Infection or a Little Ooze on it walks to the Big Ooze
  (the kiter's first), else another Little Ooze, else the ooze spot, and stops within 4 yd. For the ooze
  spot it takes the kite ring point nearest it in 10-degree steps up to 60 either way (of a step's two,
  the one nearer the kiter, so carriers bound there meet; any with no kiter, the one nearer itself) clear
  of the spray, and of every hazard by 2.5 yd; none such, the spot itself. The first carrier steps from
  its own bearing instead (the side nearer itself), up to 180 either way, also within its reach (run
  speed times its infection's time left less 2 s), its straight walk clear of the spray by 0.5 yd, and
  13.5 yd from everyone but the kiter; none such, the same without the spacing; none, the point at its
  bearing. It keeps that point while it stays 0.5 yd clear of every hazard and the spray, its walk clear
  of the spray, and 12 yd from all but the kiter, else searches again from it (unspaced too unless only
  the spacing failed), keeping it if none qualifies. Bound for the spot, a carrier turns at once to a new
  point, stops where it is once its cure duty stands, and waits while its walk would cross the spray. A
  Big Ooze walking at its victim is met, not chased: the walk aims at the first point on the ooze's line
  to its victim, short of its melee range, the carrier reaches within 4 yd no later than the ooze at
  their run speeds; none such, at that line's end. An infected one whose run there takes longer than its
  infection has left less 2 s spends Nitro Boosts after the walk. While a Big Ooze not bursting lives, an
  infected one but the kiter keeps 10 yd off every stray (another's Little Ooze more than 8 yd from every
  such Big Ooze): its walk waits while it would cross one, its dodge steps off one. An infected carrier
  but the kiter above 50% health wades (`wade`: floods leave its dodge) to a Big Ooze within 25.5 yd of a
  flooding or warned stalker once the flood's time left (a warned one's warning plus 20 s), its walk to
  the meeting point and 2 s outlast its infection; carrier freedom lifts the flood's slow.
- **Cure duty** (`rf.dispel`): an infected player within 6 yd of the Big Ooze, or of another Little Ooze,
  or of another infected player with neither up, or the first carrier (no ooze or other infection up)
  with no one but the kiter within 12 yd, a bot one 30 yd or more from his spawn, or under 35%, and,
  but for the kiter, 10 yd from every stray, gets the nearest bot priest, paladin or shaman with a disease
  cure ready within 30 yd and in sight, a priest's Cure Disease before Abolish Disease; one whose cure
  makes a new Big Ooze waits while its shield is due, up to 2 s from first standing there, unless under
  35%. With none, the nearest one with a cure ready
  that holds neither him nor the kite and carries nothing walks to 25 yd of the carrier on its own side,
  swung 20 degrees at a time until clear of every hazard, its stand released (`rf.curewalk`). The class
  cure nodes, Stoneform and Cleansing Totem are blocked; a paladin's own Cleanse and Purify through `icc
  rotface self cure`, since they report `cleanse` and `purify`, not the names they register under. A
  shaman bot with a Cleansing Totem down replaces it with Mana Spring, else Healing Stream (`icc rotface
  totem`).
- **Shields** (`rf.shield`): with no mergeable Big Ooze, an infected player within 6 yd of another Little
  Ooze or infected player (the carrier) and that ooze's victim or that player (the partner) each take a
  physical shield: their own Divine Shield, Ice Block or Deterrence, else Hand of Protection from the nearest
  paladin bot within 30 yd and in sight, else none; never a tank or the kiter, never the same bot twice.
  The carrier's lands first and holds its cure; the partner's goes out once the carrier is covered, with the
  cure. A carrier's own Divine Shield or Ice Block is its cure, so it goes out with the partner's. No new
  shield 2 s after the pair first stood there. Generic party Hand of Protection is blocked.
- **Spread** (`rf.slot`): healers on the outer ring (21.5 yd, 13 slots) with three or more healers in the
  raid, else the inner (12 yd, 6), ranged on the outer, each on the other ring when theirs is full (only
  until its own has a usable slot free), hunters outer only, the rest the stack 8 yd behind him. Healers
  are placed first: one with no free usable slot on its own ring takes one a ranged holds there, a
  caster's before a hunter's, before the other ring. A
  healer's first slot on its own ring leaves the widest gap to the other healers, so with two or more one
  always reaches the kiter (inner slots 90 degrees off it are 38 yd away; three healers spread on the outer
  ring leave one within 32 yd, two up to 44, hence the three). A lone bot healer takes the inner slot
  nearest the kiter, again once its own is 30 yd from it. Every slot
  is 9.5 yd or more from every other. A slot within 1.75 yd of a flood or puddle or 11.75 of a Big Ooze
  changes for the nearest usable one. Reach, heal reach and spell movers are held while a stand holds. On
  heroic an outer-slot or overflow holder beyond his Vile Gas pick range walks to a new stand round the
  outer ring by 15-degree points whose legs stay out of that range, else straight.
- **Overflow** (`rf.slot` 21, heroic): a healer or ranged whose own ring is the outer, with no usable outer
  slot, takes a spot 17.25 yd from him (one of 36 round him), within 21.5 yd of his spawn, at least 16.5
  from him and usable like a slot; the widest gap to held slots and overflow spots wins, gaps past 9.75 yd
  alike, then the nearest. It keeps the spot while that stays so, and leaves it for a usable outer slot.
  Not the lone healer; hunters too. With no such spot: an inner slot until one clears, else the stack
  (hunters none).
- **Dodge** (`rf.dodge`, emergency, forced): within half a yard of a hazard (Slime Spray cone, a mark not
  yet landed but for a walking carrier whose straight walk leaves it before it is 2.5 s from landing, a
  puddle, a flood or its warning but for a towing kiter or wading carrier, a Vile Gas carrier for others,
  a Big Ooze casting its explosion for all by 12.5 yd, any other Big or Little Ooze for all but the kiter and
  carriers, a stray for an infected carrier but the kiter), to the nearest spot clear of all of them by
  2.5 yd, 0.75 when nothing is, its walk across none (else across any), the cone cleared by 2 yd; but for
  the kiter, every try with its walk across none first also 12 yd plus its margin off another first
  carrier (its point if a bot), all before any without; melee but carriers, and
  the main tank, within 9 yd of him first; on heroic an outer-slot or overflow holder beyond his Vile
  Gas pick range to a spot 2 yd past it (or no nearer than it stands) first, its walk outside it, unless
  a flood ticks or is 1.5 s from ticking on it (`out`); on heroic those melee and the main tank next to
  a spot 1 yd inside it, clear by 2.5 then 0.75 yd, their walk free to cross a mark more than 2.5 s from
  landing (`in`). A cast is cut for the spray, a bursting ooze, a mark landing
  within 2.5 s, a puddle, a gas carrier, a flood or its last 1.5 s of warning. A stand walks back only
  once no hazard covers its spot; generic movers are held while a mark flies or he sprays.
- **Targets** (`rf.target`): the kiter's Big Ooze, then a player's skull on him or an ooze for all but the
  tank holding him, else him. Area damage from a damage dealer but the kiter is held while an ooze is within
  15 yd of it or its target. Army of the Dead (ghouls taunt the oozes), Death Grip (all three are grip
  immune), debuffs on other attackers and a warrior's Taunt, Heroic Throw and Shockwave on a snare target
  (an ooze chasing a non-tank; `icc rotface ooze grabs`) are held. The kiter's pet attacks him, never the
  kited ooze: there it would pull the ooze off a kiter that can't reach it, and die to its swings.
- **Tank defensives** (`rf.defensive`): a tank kiter under a Big Ooze of 4 stacks within 6 yd, a damage
  dealer kiter under any within 6 yd (its physical buttons), the kiter gassed with its ooze within 20 yd,
  any tank under 40%; class buttons held to 25%. A human tank gets the same as calls (`rf.humancall`).
- **Infected defensive**: an infected bot but a tank or the kiter presses its next magic defensive
  covering the infection's time left up to 5 s (`NextMagicDefensive`), never Divine Protection or Cloak of
  Shadows. In the rosters that is druids, Death Knights and enhancement shamans. A Death Knight bot but a
  tank or the kiter keeps the runic power its cheaper ready Anti-Magic Shell or Icebound Fortitude costs:
  no other runic power spell takes it below that (`icc rotface runic reserve`).
- **Heroism**: 5 s after the pull, with no Heroism or Bloodlust up in the raid, the lowest-guid shaman bot
  with it ready and neither Sated nor Exhaustion casts it. Generic Heroism and Bloodlust are blocked.
- **Divine Sacrifice** (`rf.sacrifice`, emergency, above the dodge): in a Big Ooze's explosion cast's
  last 2.5 s, the paladin bot nearest his spawn with Divine Sacrifice ready and Divine Guardian
  talented, at 50%+ health, not the kiter or lost control, casts it and drops its own Divine Sacrifice
  once Divine Guardian is up (`FinishRaidCover`), so it takes no redirected damage; none within 15 s of a
  Divine Sacrifice or Divine Guardian aura in the raid, so paladins take turns. A protection paladin
  holding him stands nearest and goes first. Generic Divine Sacrifice is blocked. Every design has such a
  paladin at 10 and 25 (holy and protection specs take both talents, retribution neither); C at 10 only
  its main tank.

Every stand but an overflow spot (round him) is computed round his spawn, bearings counter-clockwise
from east: slot n of 1-6 at 30 + 60(n-1) degrees on the inner ring, of 7-19 at 13.85 + 27.69(n-7) on the
outer, the stack at 180, the tank spot at 0, the ooze spots at 45 + 90q on the kite ring, the damage
dealer kiter's wait at 75 + 90q, kite points every 10 degrees. The floor is navprobe-clean (`--nav 0x09`,
settled z 360.385, in sight of his spawn) on rings 3 yd or less apart from 2 to 41 yd at 72 headings, as
are paths from the outer ring to the kite ring and across the room, and 2211 chords between ring points
are clear: every computed spot (cure walks, pick-up stand-offs, dodges, all inside 41 yd) is covered.
His ooze valve and door (shut all fight) lie past 45 yd and, placed, change none of it. A flood takes
4-5 outer slots; inner slot 3 sits 1.96 yd outside the north-west flood.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Spread on two rings, 9.5 yd apart, on every difficulty | Warcraft Tavern: everyone 8 yd apart; Vile Gas 8 yd plus park tolerance; the video guide: ranged spread so the gas doesn't chain | Wowhead normal: stack behind him; the sheet's four spots S1-S4 of 3-4, one per diagonal quarter (each such quarter is one flood's, and a group there chains the gas) |
| Healers outside 14.5 yd with ranged at three or more healers in the raid, every difficulty; with fewer inside | The sheet puts healers with ranged; on heroic too few stood outside and Vile Gas hit the melee pile. Costs gassed healers and a farther kiter; two outer-ring healers can both be 44 yd from it, so a 10-man's two stay inside | Healers inside on normal (old); one ring |
| Kite ring 36 yd, counter-clockwise first | 14.5 yd past the outer ring; a flood moves counter-clockwise, so a kiter behind it is never flooded onto | Kite ring 24-34 yd; fixed points |
| Wade a flood only with no dry leg either way | Both guides: cross it freed; a held 3-stack ooze hits a tank ~25k a second, a flood 4.4-6.7k | Hold and tank it at the edge; reverse past it (drags the aura onto the outer ring) |
| Floods leave a towing kiter's dodge | The dodge pulled it out of the leg the kite walked again | Dodge and kite both own floods |
| Freedom: the kiter's own first, then the nearest paladin bot; a wading Death Knight's Anti-Magic Shell | Wowhead; 1044 clears snares and roots in 30 yd; 48707 makes it immune to magic auras | Generic paladin self-freedom only |
| Kite the Big Ooze from the pickup | The video guide: taunt it and start kiting, never be hit; on `6e62e1cd2` the hold under 3 stacks drew 446 swings on the kiter past the openings, kiting 215 | Hold it at the ooze spot under 3 stacks (old, Wowhead) |
| Ooze spot opposite the latest flood | It never floods while it is the spot; one held into its own warning leaves the way out through the raid | Hold it until it floods, then jump across the room |
| Healers' first slots spread round the inner ring; a lone one follows the kiter | Kiter in heal reach at any bearing; an inner slot within 30 degrees of a kite ring point is 26.3 yd from it | Nearest slot; fixed slot |
| Taunt only off the kiter, never at the immune level | 0x80000 on the ooze | Taunt every ooze each cooldown |
| No threat redirect onto the kiter | The pickup taunt recovers it; Misdirection's shots on him would hand the kiter his threat | Misdirection on each pickup |
| Cure the first once no one but the kiter is within 12 yd, a bot 30 yd or more from his spawn, the rest at the merge, any under 35% | The video guide: the first carrier moves away, then is cured; held, it lapsed or was cured among others (0 of 7 first infections in four `6e62e1cd2` pulls cured away, `--guide`), on -50/75% healing for 12 s. A human picks his own spot. Held for the ooze spot itself (to `f094c7a60`), carriers kept 6-10 yd off it by marks or the spray lapsed. At 11 yd, 4 cures on `f6aff54e5` landed with a walker 9.1-9.7 yd off | The first not cured (old, Wowhead); cure at once; cure only on the ooze spot |
| A carrier bound for the ooze spot takes the nearest clear kite ring point within 60 degrees of it; the first carrier the one nearest its own bearing, 13.5 yd from all but the kiter, kept while clear and 12 yd spaced; one bound there stops once its cure duty stands and turns at once to a new point | A hazard on the spot stopped the walk where it stood (a 25H carrier 42 yd off for 7 s on `f094c7a60`). Two carriers walked there at once in 34 of 60 pulls on `f094c7a60`, so each picking the side nearer itself could part them. The first carrier's walk across the room crossed the 2:00 spray and the first explosion's marks, whose dodges sent it back and forth until it lapsed (8 of 15 missed first cures on `f6aff54e5`); walking on after its cure duty opened, it left curer reach. Picked again each tick from the bearing it walked on, the point swung and sent the walk across the room's centre (3 of 7 misses on `f12edcb70` and `2ecfc013c`). The move lock holds a walk of the same priority behind the one under way (25H carrier re-aims waited a median 3.1 s on `347e9b710`): icch14's first carrier walked on 3.5 s to a dropped point, then off a clear one after its duty opened, and lapsed | The ooze spot only; the side nearer each carrier; the first carrier near the ooze spot (to `f6aff54e5`); a fresh pick each tick (to `f12edcb70`); a new point once the old walk ends (to `347e9b710`) |
| The first carrier's point within its reach, its walk clear of the spray, an unspaced one before the fallback; a walk to a ring point waits while it crosses the spray | The first carrier's walk and the spray dodge traded steps from 2:00 until it lapsed (iccn21 and icch9 on `852104884`, icch18 on `5d8570dba`); a search for spacing sent one 127 degrees across the centre, past its reach (icch24); with no point 13.5 yd clear, the fallback at its bearing sat in a flood and held its walk 6.3 s (iccn1) | The spray ignored, no reach limit, the fallback straight after the spaced search (old) |
| A walking carrier ignores a mark more than 2.5 s from landing that its straight walk leaves before then; dodges keep 12 yd off the first carrier's point (a human's position) while any clean try can | All 7 missed first cures on `f12edcb70` and `2ecfc013c` came under explosion marks: the dodge pushed the carrier back out of a mark its walk crossed and the walk returned, for 3-6 s at a time (4), and mark dodges parked healers and ranged 7.9-9.9 yd from its point for the marks' flight (2). Kept per try, an `out` dodge with no such spot took one 7.5 yd off icch22's point on `347e9b710`; the point moved a 4 s walk off and the carrier went uncured. Costs a ranged its walk outside his Vile Gas pick range for that dodge | Dodge every mark; dodge anywhere (both old); each try first with the spacing, then without (to `347e9b710`) |
| Priests cure with Cure Disease before Abolish Disease | Abolish's ticks over 12 s cure a re-infected player within 0.2-3 s wherever it stands, its Little Ooze spawning away from the Big Ooze (7 merge misses and a first carrier cured among others on `f6aff54e5`) | Abolish first (old) |
| An infected carrier keeps 10 yd off a stray and gets no cure nearer | Two Little Oozes meeting away from a live Big Ooze make another, whose opening swing kills: 15-32 such births in 30 25H pulls on each build from `0f8518b8e` to `42a171ef9`, 9-24 of them lethal, most from a cure under 35% or a lapsed infection beside a stray | Cure and walk wherever |
| Shield the two players whose oozes merge into a new Big Ooze: own Divine Shield, Ice Block or Deterrence, else a paladin bot's Hand of Protection | The user's call: its opening swing, 37-50k at 25H, was the top death at 25N and 25H | Take the swing |
| The carrier's shield before its cure, the partner's with it | The cured carrier is the usual victim; the partner's shield turns its Little Ooze off it, so an early one can carry the ooze out of merge reach | Both, then the cure |
| No shield for tanks or the kiter | Suppressed threat would cost the kiter the new ooze's pickup | Everyone |
| A curer walks to a carrier no curer reaches; never the holder, the kiter or a carrier | Cures reach 30 yd; a far merge sits beyond every 10-man curer | The infection runs its 12 s |
| Cleansing Totem replaced, not only blocked | It strips a disease every 3 s; one already down keeps pulsing | Block Call of the Elements |
| Explosion: everyone 12.5 yd off the casting ooze, then dodge every mark until its missile lands | The script: marks at cast end, 5 yd/s flight, so 12.5 yd leaves 2.5 s for the step | Dodge the marks only (the kiter's lands in ~1 s); 25 slots on a 40 yd ring |
| Divine Sacrifice on each explosion, paladins in turn, the redirect dropped at once | The video guide and sheet; Divine Guardian cuts the raid's damage 20% for 6 s, past the marks' flight | No raid cooldown (old); keep the redirect |
| Divine Sacrifice in the cast's last 2.5 s, ranked above the dodge | It is on the 1.5 s global cooldown: in a 1 s window the named paladin, often a protection main tank mid-rotation, never cast it on 34 uncovered explosions (`f094c7a60`). An instant, it costs a dodging paladin one tick | The last second, below the dodge (old) |
| Heroism 5 s after the pull | The sheet: once positions settle, about 5 s in | The generic lust on a boss target, 3.4-12.8 s in four `6e62e1cd2` pulls |
| An infected bot's magic defensive, healers included, never Divine Protection or Cloak of Shadows | The video guide (to damage dealers): healing can't keep up through the infection. Divine Protection's Forbearance blocks the Divine Shield and Hand of Protection merge shields need; Cloak strips the disease, spawning its Little Ooze where it stands | Every class's button |
| A damage dealer Death Knight but the kiter keeps the runic power for its ready Anti-Magic Shell or Icebound Fortitude | 17 of 18 infected defensives missed on `f6aff54e5` were Death Knights under the 20 it costs, pressed 3-7 s late. It costs a runic power spell held until the power clears the reserve | Spend it freely (old) |
| Generic party Hand of Freedom blocked | It spent paladins' cooldowns on any slowed player: 688 of 764 25H casts on `f6aff54e5` (75 of 171 at 25N), so carriers' freers were on cooldown (3 of 10 freed at 25H) | Free anyone between duties (old) |
| A freer is named with Hand of Freedom ready but for its global cooldown | Checked as castable now, a paladin mid-rotation was skipped or its duty flickered: a carrier freer named 3.8 s late (`f094c7a60`) | Castable now (old) |
| Hand of Freedom on a carrier slowed on its way to a merge; never Hand of Protection | The user's call: freed, it reaches the Big Ooze sooner. Hand of Protection lifts no slow and suppresses its threat, turning its ooze onto the raid. Freedom's immunity lifts only snare and root mechanics: a flood's snare, never Vile Gas's slow or root or Sticky Ooze's slow (no mechanic), the carriers' common slows on `f1cd37a61` (25H: the gas's slow in 50 infections, its root in 46, a flood's in 11) | The kiter only (old); the video guide: either on any slowed or gassed player with an ooze |
| A carrier above 50% wades a flood to its Big Ooze once waiting it out would lapse its infection | The user's call: of 82 merge misses on `852104884`, 42 came with the carrier dodging at a flood's edge while the ooze trailed through it; a flood ticks 4.4-6.7k and carrier freedom lifts its slow | Wait at the edge (old) |
| A near-rooted kiter freed anywhere; with no paladin bot in reach, the nearest non-tank one walks to it | The user's call: on heroic a wading kiter's slow stacks toward a root (icch21 on `5d8570dba`: 10 stacks, about 0.7 yd/s, 5 swings, paladins 34-57 yd off); on `852104884` a flood slow held the towing 25H kiter under 3.5 yd/s 26 times in 20 pulls, 7 freed within 6 s. Keyed on the slow, so it runs on every difficulty | Free only within 30 yd with the ooze within 20 (old); heroic only |
| A carrier meets a moving Big Ooze on its line to its victim | Kiting from the pickup runs the ooze round the ring, 81 degrees in an infection's 12 s (median, `f1cd37a61` 25H): aimed at its current spot, a carrier 36 yd off closed at 3 yd/s and lapsed 16 yd short; lapses while one lived rose from 57 (`6e62e1cd2`) to 131, their Little Oozes meeting in the raid as new Big Oozes | Its current spot (old); the sheet's fixed back-and-forth arc: floods wet 100-115 degrees of the kite ring and move on every 25 s, and turning back past the ooze in the 19.5 yd between the outer ring and the wall puts the kiter in its swing reach and its aura over the outer ring |
| Nitro Boosts only for an infected carrier whose walk outlasts its infection and a kiter its ooze can swing at | The user's call: only where the run decides a death; a 3 min cooldown | Every long walk; none (old) |
| Slime Spray: step out of the cone | The script's cone and 2 yd boundary; the old stack onto his centre was inside it | Run through him |
| Vile Gas: spread, others step away; a gassed kiter spends a defensive | Its carrier is confused for 6 s, in which the ooze closes 24 yd | Carrier runs 40 yd out |
| Heroic: outer-slot and overflow holders keep out of his Vile Gas pick range in dodges and walks | With too few beyond it the gas lands on the melee pile or a tank, and he kills the raid off a confused one; a flood's warning stepped outer ranged 8-10 yd inward, slot walks cut across | The nearest clear spot, the straight walk |
| Heroic: melee and his tank dodge inside his pick range before anywhere else | An explosion's marks sent the melee pile 15-19 yd out for 6-12 s, where a cast picked it and hit 8-14 | The nearest clear spot |
| A melee carrier dodges like ranged, not back to him | Its job is the Big Ooze on the kite ring: on `42a171ef9` 61 of 323 melee carrier dodges at 25H ran 15+ yd back to within 12 yd of him, ranged none (`--dodges`) | Melee keep within 9 yd of him, then inside his pick range |
| A healer or ranged on the other ring goes home once its own ring has a usable free slot, every difficulty | A swapped slot stuck long after the flood moved on (25H ranged on inner slots a fifth of their time on `fbd076c73`), leaving fewer than 8 beyond his pick range; at 25N healers swapped in by the first flood stayed inside all fight (bot healers outside 59% of the time on `f094c7a60`) | Keep any held slot still usable (normal, to `f094c7a60`) |
| Healers placed before ranged, taking a ranged's slot on their ring (a caster's first) before the other ring | Ranged kept the dry outer slots, so a healer a flood moved inside found none to go home to and swapped inner slots every few hundred ms (25N `healers out` failing 9 of 30 pulls on `f6aff54e5`); on heroic the ranged it displaces take overflow spots, still beyond Vile Gas's pick range | Ranged keep their slots (old) |
| Heroic: an outer-ring healer or ranged with no outer slot takes an overflow spot just past his pick range, in the widest gap | The user's call: 14 share 13 outer slots and a flood or Big Ooze takes 5-9, so casts with fewer than 8 beyond picked the melee pile or the stack (22 deaths in 4 casts on `98994c87b`, about 21 in 5 on `6e1e78f04`); a gas there catches one neighbour, not 10 | An inner slot or the stack (old); a fixed third ring at 16.5 yd, never 9.5 yd from the outer slots |
| The kiter kites a Big Ooze on it within 15 yd before walking to a loose one, and its dodges clear that ooze | The pickup walk and a dodge ignoring the towed ooze let it catch the kiter: a pull's first tank kiter death came from the ooze it was kiting in 5 of 6 such pulls on `6e1e78f04`, 3 of 3 on `98994c87b`, 7 of 10 on `0f8518b8e` | Pick up whatever the towed ooze does |
| Main tank drags him back past 4.5 yd | His 10.8 yd reach keeps him where the pull left him | No drag |
| The main tank hands the kite duty back once the other tank is free, unless a Big Ooze is on it | A flick onto the assist tank at the pull made the main tank the kiter for the whole fight: a kiter's generic taunts are blocked, so the flagged main tank never took him back | Keep any tank kiter |
| He spends 2 s on no tank and one tank lives: it takes him, a damage dealer the kite | The user's call: with the main tank dead the kiter kept kiting and he killed a player every few seconds (one 25H wipe on `42a171ef9`, 17 deaths in 122.9 s). Only with one live tank: with two, the main tank taunts him back itself once Vile Gas's 6 s confusion ends | Keep kiting (old); any tank after 2 s, swapping the jobs on each gassed main tank |
| One bot tank: a Death Knight, then a paladin damage dealer kites, never standing for the ooze | Gap lanes' rule; Dark Command and Hand of Reckoning need no stance or form; a 25-man swing averages 54k | Warrior or cat (Taunt and Growl need Defensive Stance or Bear Form), a hunter (no taunt), the main tank; nobody (old) |
| No debuffs on other attackers, no snare-target Taunt, Heroic Throw or Shockwave | Only the kiter threatens an ooze: a bear kiter's ranged threat is Faerie Fire and Growl, so spread DoTs took its oozes to warlocks and priests (it held them three quarters of the time on `0f8518b8e`, a Death Knight 93%), and a warrior holding him taunted them onto the melee pile and died under one | Spread DoTs; the holder catches loose oozes |
| The holder and the kiter ignore a player's skull | Each must keep its unit; Saurfang's holder does the same | The skull wins |
| A towing kiter keeps 32.5 yd in its last dodge | A puddle or mark on the kiter costs less than its ooze's aura on the outer ring | Drop the keep-out last |
| The kiter's rotation stays free mid-leg | An instant's facing lasts until the spline's next update (`Unit::UpdateSplinePosition`), and `PlayerbotAI::CastSpell` refuses a cast-time spell while moving | Block its casts while walking |
| No opening positions | 8 s to the first flood, 14 s to the first infection | Pre-pull stands |

## Cheats

None: `rf.nitro`, `rf.spitefulfury` and the skull icon write are gone.

## Known gaps

- The kiter keeps a kited Big Ooze by its threat and instants alone; heal threat and Starfall's stars
  (any enemy within 30 yd of the druid) can still pull it, a damage dealer kiter's sooner (no threat
  multiplier). The taunt hits the immune level after four taunts inside 15 s of each other. `--grabs`
  gives the share on the kiter and who took the rest.
- Sticky Ooze's slow has no mechanic, so only a Death Knight's Anti-Magic Shell keeps it off a kiter. A
  paladin walking to free the kiter leaves its slot, a healer its heal reach, and with no clear point 25
  or 28 yd from the kiter stays put. The shell a wading Death Knight spends isn't there for a
  4-stack ooze. A wade can find no leg at all (every point a puddle or past the ooze); the kiter then stands
  in the flood, which its dodge no longer sees. A damage dealer kiter's pick-up walk ignores floods its
  dodge still sees, so the two can trade steps at a flood's edge until the ooze is within 25 yd:
  `rf.dodge` `flood` rows between `rf.bigooze` `pickup` rows show it. Vile Gas's slow and root carry no
  mechanic either, so no freedom lifts them off a carrier.
- A carrier's meeting point assumes the ooze walks straight at its victim; each turn of the kiter moves
  it, re-aimed past 2 yd. A Little Ooze target is still walked to where it stands.
- A carrier's walk still crosses the raid; those within 10 yd step off its Little Ooze after the first tick.
- Call of the Elements can drop a Cleansing Totem again; it pulses until the next tick replaces it (only
  with the opt-in `cleansing` water totem strategy).
- On normal, and on heroic with no overflow spot clear, overflow ranged and healers stand in the stack and
  overflow hunters get no stand: a third ring would sit in the kite ring's aura, and 19 slots hold 6
  healers and 13 ranged.
- An overflow spot keeps 9.75 yd off other stands only while the gaps allow, so a gas on it can catch an
  outer neighbour.
- A loose Big Ooze past taunt range stays on its victim while a Big Ooze on the kiter is within 15 yd of
  the kiter.
- On heroic the kiter, 36 yd out, is a Vile Gas target, and its ooze still catches it in the 6 s of
  confusion; only the defensive answers it.
- With no second bot tank and no Death Knight or paladin damage dealer, no one kites, and a lone tank
  kiter never takes him. Humans hold no duty, but get cured and their gas avoided.
- The taker walks to him with its Big Oozes on it until the new kiter taunts them off.
- A new Big Ooze opens on the player nearest its birth, usually the carrier just cured beside it, since the
  second Little Ooze spawns at that carrier's feet: 37-50k at 25H, often lethal. No stand answers it; a
  shield does only while a button is ready (4-5 births a pull against 1.5-5 min cooldowns), and the
  partner's, going out with the cure, can land after the birth. Deterrence only parries from the front.
  Behind a shield the ooze turns to the top threat anywhere in the room until the kiter's pickup taunt.
- Carriers towing a Little Ooze don't keep off each other's, so two can still meet away from the Big
  Ooze (`--births` `littles` beside a live one). An infected carrier held off a stray can die to the
  infection, its Little Ooze then spawning where it fell.
- An explosion can leave no spot inside his pick range clear of every mark (about a fifth of melee dodges
  replayed on `fbd076c73`'s marks); those melee still step out of it, where a gas can pick them.
- On heroic at 25, 14 healers and ranged share 13 outer slots; a flood and a Big Ooze near the ring
  leave 6-9 usable. Overflow spots take the rest, but a flood or Big Ooze covering that side too sends
  them inside his pick range, where a cast with fewer than 8 beyond it can land on the melee pile.
- A flood can tick from a ground stalker the scan saw warned but never flooding, so slots, dodges and
  kite legs treat it as dry: in 4 of 30 25H pulls on `5d8570dba` a ranged held an outer slot 18.5-24 yd
  from it, and icch21's kiter waded in under 10 stacks. Cause unknown; traces carry no stalker auras.
- With no ring point in the first carrier's reach clear of hazards and the spray, the fallback at its
  bearing can still sit in a flood or across the spray.
- A carrier's own low-health Divine Shield, Ice Block or Cloak of Shadows, from its class strategy,
  purges its infection where it stands, its Little Ooze spawning away from the Big Ooze.
- A paladin carrier can spend its Hand of Freedom on another carrier, left without one for its own flood
  slow. `--guide` `carrier freedom` counts only Hand of Freedom, so a carrier's own Escape Artist or Every
  Man for Himself reads as unfreed.

## Test runs

Scenario `icc-rotface` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done
(Marrowgar, Deathwhisper, Gunship, Saurfang), the raid dropped north of his door at (4445.7, 3095,
360.39), DC engages him on the main tank; Precious stays; zone buff off. Two tanks and five healers at
25, two and two at 10; 25N and 25H first, the 10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design
are clean: a kill with at most 5 deaths. 25N passes on `e01f91cf8` (clean A 9, B 10, C 10), `fbd076c73`
and `0f8518b8e` (A 10, B 9, C 10 on both), `98994c87b`, `6e1e78f04`, `42a171ef9`, `6e62e1cd2`,
`f1cd37a61`, `f094c7a60`, `f6aff54e5`, `2ecfc013c`, `5d8570dba` and `347e9b710` (A 10, B 10, C 10 on
all ten) and `852104884` (A 10, B 10, C 9); 25H on `f6aff54e5` (A 9, B 9, C 9), `5d8570dba` (A 9, B 8,
C 10) and `347e9b710` (A 8, B 10, C 9), not before (`6e62e1cd2`: A 7, B 6, C 9; `f1cd37a61`: A 4, B 2,
C 9; `f094c7a60`: A 5, B 9, C 4) nor on `f12edcb70` (A 9, B 7, C 9) and `852104884` (A 8, B 7, C 9).

**Baseline** `347e9b710`, 30 pulls each, all kills. 25N: 31 deaths (A 11, B 10, C 10), 22 to Big Ooze
melee (17 pulls), 8 to his melee in the first second, 1 to an explosion. 25H: 86 deaths (A 35, B 25,
C 26); by cause Big Ooze melee 41 (23 pulls), Vile Gas 17, his melee 15 (10 pulls), explosion 4,
Radiating Ooze 4, Mutated Infection 3, Weak Radiating Ooze 2. `--guide`, pulls passing of 30 at 25H /
25N: lust, healers out, kite, sacrifice, infected defensive, kiter freedom and nitro 30 / 30; first cure
28 / 30 (98% / 100% of first infections); merge 29 / 30 (95% / 98% of infections); carrier freedom 28 /
30 (4 of 6 / 2 of 2 slowed carriers freed); kiter freedom 4 of 4 25H slows freed.

**Open**, ranked:

1. A new Big Ooze's opening swing, from cures beside the live Big Ooze and from births in the raid after
   lapses (Known gaps); `--guide` `merge` and `--births` judge them. Merge misses on `347e9b710`: 25H 25
   of 476 infections ending while a Big Ooze lived, 25N 8 of 354; of 25H's, 15 low cures under 35%, 8
   lapses, one Divine Shield purge, one cure. Carrier re-aims at a moving ooze wait out the move lock (median
   3.1 s at 25H).
2. His melee: in the first seconds on melee or a healer (DC engages from 27 yd), on confused tanks, and
   on the raid once both tanks are dead (`--tanks`).
3. The kiter caught by the ooze it kites: a heroic flood's stacks while it wades, Sticky Ooze's slow, a
   flood the scan never saw (Known gaps), and after a tank kiter's death the damage dealer kiters
   (`--kiterdeaths`).
4. Vile Gas at 25H, 17 deaths on `347e9b710`, casts hitting two or more beside the overflow spots (Known
   gaps).
5. A flood-slowed carrier left unfreed: a paladin carrier's Hand spent on another carrier (Known gaps).

**Next pulls should show:** `first cure` passing every pull, no first carrier walking on to a dropped
point or off its point once its cure duty stands, and no mark dodge parked within 12 yd of its point;
`kiter freedom` and `merge` holding (25H 4 of 4, 95%); 25H A clean 8 or more.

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
| `rf.slot` | per bot | 1-6 inner, 7-19 outer, 20 the stack, 21 an overflow spot; `0` released |
| `rf.flood` | raid | The flooding quadrant counter-clockwise from east, 1-4; `0` none |
| `rf.oozespot` | raid | The ooze spot's quadrant, 1-4; `0` no merge pending |
| `rf.dodge` | per bot | `<hazard> <branch> <yards>`, hazard `spray`, `mark`, `sticky`, `flood`, `gas`, `burst`, `ooze`, `little`, `stray`, branch `move`, `out`, `in`, `tight` or `cross`; `hold`, `<hazard> none`, `<hazard> locked`, `pinned` |
| `rf.defensive` | per tank or kiter | The ladder's pick, `idle` outside a window |
| `rf.humancall` | per sender | The button a human tank was told to press |
| `rf.vilegas` | event | Heroic: the victim of each cast, `txt` the spell id |

`tools/botobs/bosses/rotface.py`; its banner names declared keys the pull never wrote, sparing Vile Gas
on normal: `--births` (each Big Ooze's opening swing: victim, damage, death, the kiter's distance, who
stood within 10 yd under a shield; an immune swing leaves no damage row, so behind a shield the swing named
is the ooze's next; how its second Little Ooze came out, `cure`, `low cure` under 35%, `lapse` uncured or
`littles` both already out; the yards to another live Big Ooze `beside` it), `--oozes` (Big Ooze time on
target by role, the kiter, its duty, its freedom),
`--grabs` (Big Ooze time on the kiter, his tank and other roles; each ooze taken off the kiter past its
opening swing with its new holder's casts on it in the 8 s before; casts on Big Oozes but the kiter's),
`--carriers` (merge walks, cure, shield and carrier freedom duties, cure walks), `--dodges` (dodges by
hazard and branch, per bot; carriers' of 15+ yd by role and those ending within 12 yd of him),
`--spread` (floods, ooze spot, slots, time on the other ring and on overflow spots, the healers' own ring
outer with three or more healers), `--vilegas` (each cast's victim, players beyond his
pick range, players hit, `short` under 3 / 8, `marks` while explosion marks fly, `died` up to the next
cast; gas deaths, deaths to his melee while a tank was confused), `--bursts` (each explosion: melee beyond
his pick range 2 and 6 s after the marks, their mark dodges by branch), `--tanks` (his time by target, the
tank he opened on and its kite time while another tank lived, his spans past 10 s on anyone but a tank,
each taker with when he left the tanks and when it held him),
`--kiterdeaths` (each death of the kiter: the Big Oozes on it, their damage in the 10 s before, its last
`rf.bigooze` and `rf.dodge` rows), `--cheats`, `--guide` (one line per video-guide tactic, its value
and PASS, FAIL or `n/a` with no case against the rule it prints: the first lust's time with a shaman in
the raid, bot healers' share beyond his pick range, first infections cured 10 yd from all but the
kiter in the snapshot nearest the cure, leaving out those a second joined, landing within 1.5 s of
another's end, or ended by the kill or a death, Big Ooze swings on the kiter past the openings,
explosions ending before the kill with Divine Sacrifice while a holy or protection paladin has it off
cooldown and isn't confused by Vile Gas through the cast's last 2.5 s, none in the 21 s before, infected
druid, Death Knight and enhancement shaman bots with no defensive in the minute before, not confused
through those 3 s and not ended by the kill inside them pressing one within 3 s, infections ending while
a Big Ooze lives ending within 8 yd of one (but those the kill or a death ends, or whose carrier is
confused through their last 2.5 s: the kill removes every infection with time left 0-0.5 s before the
trace's end record), carriers but the kiter slowed by a flood (1 s or more of slow and infection short
of 6 yd from a live Big Ooze, unless freed) 6+ yd from one with a paladin bot in 30 yd whose Hand of
Freedom is off its 25 s cooldown freed within 3 s, kiters a flood slow holds under 3.5 yd/s over 2 s of
moving on their `kite` or `wade` duty with a live Big Ooze on them, the slow lasting 1 s more, while a
non-tank paladin bot lives with its Hand off cooldown freed within 6 s, Nitro Boosts spent by anyone but
an infected carrier or the kiter).
`--summary` is `--births`, `--kiterdeaths` and `--vilegas`.
