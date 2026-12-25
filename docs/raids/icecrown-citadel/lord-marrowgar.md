# Lord Marrowgar

Boss id 0, slug `lord-marrowgar`, prefix `lm.`. Code: stem `Marrowgar` (`src/Ai/Raid/ICC/Marrowgar/`),
`Marrowgar/MarrowgarDefinition.cpp`. Raid conventions: [README.md](README.md). Guides: a 25H video
guide with a guild's 25-man assignment sheet (the main source), Warcraft Tavern 25 and 10, Wowhead,
instant-carry.

## Mechanics

Core: `boss_lord_marrowgar.cpp`. Ids are 10N / 25N / 10H / 25H; one id means no difficulty row (CSV
and world DB checked). His combat reach is 20.25. Timers run from the engage.

| Ability | Core | Guide | Bots |
|---|---|---|---|
| Bone Slice 69055 / 70814 / 69055 / 70814 | Every swing from 10 s in and 10 s after each storm. 5 yd round his victim (SpellInfoCorrections, not the guides' 8), at most 2 (10) or 3 (25) random targets, damage split. Hit players can't be spiked. | 2-3 tanks stacked, everyone else 8 yd off the main tank | Off-tanks 2 yd beside the main tank, everyone else 10+ yd off; every tank spends a defensive as it resumes ([Defensives](#defensives)) |
| Coldflame 69140, patch 69146 / 70823 / 70824 / 70825 | Every 5 s outside storms, at a random player over 22.75 yd (3D) from his centre who is not his last victim or Impaled, else at anyone. A head (36672) appears 10.1 yd out on that bearing, lays a patch where it stands every 450 ms and steps 5 yd, for 12 s or until a wall. Patch: 3 yd (SpellInfoCorrections) plus the player's 1.5, 3 s (heroic 8 s), 1 s ticks of 6k / 8k / 9k / 11k, partly resistible; Impaled players are skipped (`spell_marrowgar_coldflame_damage`). | 6-8 (25) or 3 (10) out of melee, everyone else under him; Frost Resistance Aura | Two baits 31 yd out (user's call), everyone else within 3 yd of his centre, where no line reaches; a dodge; Frost Resistance Aura ([Heroism and aura](#heroism-and-aura)) |
| Bone Spike Graveyard 69057 / 70826 / 72088 / 72089 | 3 s cast at 10-15 s, then every 15-20 s; normal skips storms and re-arms 15-20 s after. 1 (10) or 3 (25) spikes (36619, 38712, 38711; 39k / 63k / 113k / 113k health) on random players within 150 yd but his victim and the last Bone Slice targets. Impaled 69065: 10% max HP a second, physical. | Melee cleave spikes near them, ranged take far ones; Hand of Protection stops Impaled's ticks | Direct targeting, below. No Hand of Protection: Impaled carries `SPELL_ATTR0_NO_IMMUNITIES`, so the physical immunity doesn't stop its ticks on this core |
| Bone Storm 69076, hit 69075 / 70834 / 70835 / 70836 | 3 s cast at 45-50 s, then every 90-95 s. 20 s (10) or 30 s (25). Every 2 s 6k / 6k / 12k / 14k to all, divided by √(d − 9) past 10 yd. Drops his target (so tanks count), then every 5 s charges at 25 yd/s at the farthest player (25: one of the two farthest) under x −337 and drops 72705: four heads 2.5 yd out on the world diagonals. No swings, Bone Slice or plain Coldflame meanwhile. After: back to top threat. Its hits can be parried from the front. | Raid stacked mid-room; two soaks of a tank and a hunter on opposite sides (older guides: tanks and a hunter or warlock in a triangle 30-40 yd out); whoever he reaches steps off the cross; hunters Deterrence; raid cooldowns one after another so one always runs, Divine Guardian early; healers' big cooldowns (Avenging Wrath); personal saves | The raid stays inside, three soaks 20 yd round his spot, hunters on 70 and 290 with Deterrence, below; Divine Sacrifice as it lands, then a raid cooldown per 6 s of ticks, healer paladins' Avenging Wrath and personal saves ([Defensives](#defensives)) |
| Heroic | Bone Spike Graveyard goes on through storms, as an instant | Spikes go on through the storm | Same targeting; in a storm a bot takes only a spike it reaches from its place |
| Berserk 26662 | 10 min | Very lenient | No pacing; `--phases` prints the margin |

**Room.** He evades if he leaves a circle of r 95 round (−428, 2211) inside x −430..−330, checked every
2.5 s; the whole floor is inside it. He attacks and charges nobody past x −337, the gate.

**Chase** (`ChaseMovementGenerator`): he stands while his victim stays within 22.25 yd (centre to
centre); past it he walks after it, and once walking keeps closing on a moving victim until it stands
still (400 ms recheck). A victim within 10.9 yd of his centre makes him back off at 2.5 yd/s to 11.5 yd
(`MoveBackwards`, checked every 2-6 s). After a storm he plainly chases top threat. Bone Spike
Graveyard's 3 s cast roots him. So a walking main tank drags him, and the inner group after him,
through his own Bone Slice.

## Layout

Bots hold one latched stand each (park 1 yd, back past 2.5): `lm.stand`.

- **Main tank** at `ICC_LM_TANK_SPOT`, 14 yd from his spawn `ICC_LM_BOSS_SPOT` away from the gate,
  which keeps him on his spawn. With him more than 8 yd off his spot as a storm ends (read at once, not
  once he settles), or once he stands still and isn't casting, it first walks to a pull point 18 yd
  past the spot, so he follows back onto it; at most three pulls per normal phase, none started from
  5 s before Bone Slice resumes to the next storm, since a pull walking through the swings leaves the
  off-tank behind, except in the engage's phase (user's call): an engage that leaves him settled off
  his spot gets another pull however late. A pull ends once he stands within 8 yd of the spot or the
  tank is on the pull point: holding out for 5 yd kept 25H pulls open past Bone Slice while a heroic
  patch held the tank short. From over 45° round him, a walk to either that would pass within 12 yd of
  his centre first goes round him (`round`): walking back through him from a pull point made him back off
  ([Chase](#mechanics)) to up to 11.6 yd off his spot as Bone Slice resumed. Each step takes the first
  of 30°, 60° and 90° (13.5, 15.1 and 18.4 yd from him) whose point is on the floor
  (`ValidateFloorPoint` within 1 yd of it and 3 yd of its height) and 6 yd clear of Coldflame, else the
  first on the floor, else the tank holds where it stands. 30° steps alone held the 25H main tank
  still 5.8-9.5 s in 7 of the 10 phases opening on one on `5d8570dba`: after a storm ending on the 180
  anchor with the tanks dodged west of him, the 30° point fell past the floor's edge and under the
  cross's 8 s heroic patches, so the walk clamped to the tank's own spot.
  Taken off it, it holds no stand and its class "lose aggro" taunt brings him back. Off-tanks' taunts
  are held while the main tank lives (`icc lm off-tank taunts`): one at 0.6-2.4 s in every engage,
  mostly with him already on the main tank, handed him back and forth, and in B he walked after it.
- **Off-tanks** 2 yd beside the main tank across his bearing; all tanks stack, the 10-man spare
  included. In a normal phase until Bone Slice resumes, they stand beside the main tank's stand while
  it walks to one clear of Coldflame (`OffTankBeside`), else beside the main tank: chasing its live
  position left them 5-14 yd behind as Bone Slice resumed in 31 of 60 25-man pulls on `2ecfc013c`
  (the B warrior parks on the engage pull point at 9.6-10.4 s). Not after it: a `round` stand runs 7 yd
  ahead of the main tank. Alone, a tank takes the whole Bone Slice: 50-95k at 25H, over its 54-61k
  health. Released while the main tank walked, the off-tank was still up to 40 yd off as Bone Slice
  resumed.
- **Walking back together** (user's call): from 2 s before Bone Slice resumes, with him within 8 yd of
  his spot, the off-tanks stand beside the main tank itself, and a main tank walking to its stand
  stops (`lm.walk` `wait`) while the nearest living off-tank off a spike is over 4 yd off, until it is
  within 3 yd, parked on its stand, or `held`: Coldflame leaves it no clear point nearer its stand (a
  real player's, nearer the main tank). Leading to the stand alone left 39 lone swings in Bone Slice's
  first 4 s in 26 of 60 pulls on `852104884`, 36 with him within 8 yd of his spot: the main tank
  walking back round him after a storm, the off-tank 5-15 yd behind, or just parked ahead of it; the
  wait took those 36 to 9 on `347e9b710`. Waiting on a `held` off-tank never ended: icch7's main tank
  stood 18 yd from him among the healers at the storm stack's spikes from Bone Slice resuming, and his
  swings killed 3 at +0.1 s (as the wait began), 2 at +2.6 s and 1 at +3.9 s.
- **Inside**: melee, healers and ranged that don't bait, 2 yd from his settled centre on a 160° arc
  round his back (the bearing from the tank spot to him), out of his parry arc and far from Bone
  Slice. A line starts 10.1 yd out with 4.5 yd reach, so nothing reaches 5.6 yd from him (Wowhead puts
  non-baits in melee for the spikes). Healers stay here too, not in the video's ranged spread: a
  healer on the bait ring stands 45 yd from the main tank and in the lines. After a storm, until he is
  back within 8 yd of his spot or Bone Slice resumes, the places lie round his fixed spot: he starts on a
  soak and nobody runs to him and back. Ranged keep their place while their spike is within 28 yd; without
  one, casters fled the spike and walked back. `set behind` is held for inside bots: the places are behind
  him already, and it moved melee 98 times a pull at 25H.
- **Baits**: two at every size (user's call; 13 Warmane raids of 13 have one or two), hunters first, then
  the casters least hurt by moving: warlock, priest, druid, shaman, mage; a healer only with no ranged dps.
  A third hunter baits too: inside him it can't shoot. Bearings 70 and 290 round his fixed spot (0 the
  entrance, 180 the tanks), the bearings of their soaks, then 50, 310, 30, 330, 10, 350; 31 yd out, slid out
  along the bearing up to 37 to stay 31 yd from him while he stands settled within 8 yd of his spot: he
  settles a median 4.3 yd off it, and a hunter under 28.1 yd from his centre can't shoot. Round his live
  position they fell off the floor after a storm: 28 falls in 18 of 30 25H pulls on `9aed8c1b4`, 5 or 6 of
  the 14 deaths. A bait keeps its place when another dies (`KeepBaitPlaces`).
- **Bone Storm**, from the cast: the raid stays on its inside places and three soaks stand 20 yd round his
  fixed spot, `ICC_LM_STORM_ANCHOR_180/70/290`: every tank on 180, 6 yd from the tank spot, the first two
  baits on 70 and 290, 11 yd in from their places. Without a bot tank the next ranged takes 180. His melee
  reach is 23.08 yd, so from a soak melee still hit him; from the 34 yd anchors before, with the raid on a
  stack 17 yd off his spot, they reached him 32% of a storm at 25H, 23% at 25N. Melee go to the places
  round his fixed spot (he stands a median 4.3 yd off it at the cast); ranged and healers within 5 yd of
  it stay put and cast.
  - He charges one of the two farthest (10: the farthest). From a soak the others are 32.8 and 37.6 yd
    off, 26.6 once a dodge moved one, so nobody else may stand over 11 yd from his spot.
  - His cross passes the raid at 7 yd or more; under 65 degrees it falls under dodge reach. His path
    between 70 and 290 passes 6.8 yd from the spot: at 10 he runs mostly that one.
  - The model (hits measured within 4%): 5.0k a hit on the raid at 25H against 2.9k before, 5.5k at 10H.
- Nobody chases him: the storm hold blocks reach melee and spell.

Inside places use his settled position (still 500 ms) and hold while he stays within 3 yd of where
they latched; otherwise reach follows him. A place whose ground is over 3 yd off its height is refused:
the bot holds no stand. Tank stands (`tank`, `pull`, `round`, `offtank`) keep
attacks only (`icc lm tank stand hold`): reach melee walked tanks toward him, off the stack and off a
pull. They
also walk through Coldflame: with a patch within 6 yd of the stand, a tank walks to the clear point
nearest it on the stand's half facing the tank, at least 2.5 yd nearer the stand, and its dodge holds
while it walks to a clear spot. Waiting out a heroic patch (8 s) instead held the 25H pull walks
until Bone Slice resumed, and so did searching only the line back toward the tank: the lines aimed
at the raid run along the pull walk. A tank's walk to its stand breaks a cast pinning it: a Ritual of
Souls channel carried into the engage held an off-tank at the door for 13 s. A bot on a spike holds
no stand, an anchor excepted, nor does anyone while he evades home after a wipe.

Navprobed `--nav 0x09` (settled Z 41.4-42.4): the boss and tank spot, rings of 18, 20, 21 and 22 yd round
his spot on 24 headings with sight to it, the 31 yd ring but for 140 to 240 degrees, and the inner slots
for him up to 6 yd off his spot.
The floor ends near x −427.5, inside his boundary: rings round the tank spot (8-18 yd, 72 headings)
settle on it out to 12 yd, while from 13 yd at 160-200° (wider farther out) the ground settles at
z −138 to −151 under a navmesh poly reaching up to 4 yd past the edge. Derived spots also run
`ValidateFloorPoint` when they latch; past the edge it keeps x and y, so only the height shows a point
off the floor.

**Line of sight**, navprobe `los` with him on his spot and 3, 6 and 8 yd off it in 16 directions: clear
for tank spot to him and every inner slot (1 to 20 bots) to him and the tank spot. 31 yd from any point
of a 2 yd grid out to 10.5 yd round his spot, bearings −80° to 100° in steps of 20° are on the floor
(settled Z 41-43), which takes in the baits' 31 to 37 yd. Gameobject collision isn't modelled.

## Targeting

`GetLmTarget`, Impaled bots excluded. Main tank and off-tanks: him only, as `tank assist` took off-tanks
out of the stack to spikes. DPS bots: a player's skull on him or a spike first. With a
spike up, one holding a healer (by spec for a human) goes first, as a healer on a spike heals nobody: melee
take the nearest within 10 yd unless it is within 8 yd of the main tank, a healer's before any other;
ranged split by guid over the healers' spikes, else over those no melee reaches, else over all.
Otherwise him. In a storm (cast included) only
spikes within 10 yd (melee, and within 11 yd of his spot) or 28 yd (ranged) of the bot count, so ranged
shoot a soak's spike from inside. Spikes come
from Impaled members' vehicle, no sweep. `icc lm targeting` holds the generic pickers while it picks. Once per
instance a bot's saved rti of cross or star goes back to skull for the icon-led fights after him; only
once, so a player's later order sticks.

Damage dealer bots run the [threat brake](../README.md#defensive-windows-and-threat-brakes) (`lm.brake`)
against his victim while it is a living tank, else the top living tank: the core gives him a newcomer
in melee range at 110% of his victim's threat, and in B the bear off-tank out-damages the walking
warrior main tank (iccn8 7,619 to 5,121 dealt by 4.0 s on `f6aff54e5`). It also holds area spells
cast from or aimed within his 20.25 yd reach, and drops Blade Flurry and Sweeping Strikes, which carry
its hits on a spike onto him. Until Bone Slice opens in the first `normal` phase it holds persistent
ground area spells there too (`SPELL_EFFECT_PERSISTENT_AREA_AURA`: Consecration, Death and Decay),
whose ticks run on past it. Killing Spree is held while he is live (`icc lm killing spree hold`): it
lands the rogue 6.5 yd behind him, on a line's first patch, which drew 107 of 110 Coldflame ticks on
inner bots at 25 on `f094c7a60`.

A rogue bot's generic Tricks of the Trade is held while its pick is not a tank (`icc lm tricks hold`):
with the walking main tank out of its 20 yd range it picks the top melee, and the 6 s redirect hands
the rogue's threat to that melee, unseen by the brake. On `f6aff54e5` he took a damage dealer at
4.3-7.0 s in 13 of 39 25-man pulls (11 of the 13 B), each the one whose Tricks buff landed at 1.3-1.7
s; none in the 16 pulls with no Tricks on a melee, though damage dealers laid Consecration or Death
and Decay at 2.2-3.3 s in each. The two B Tricks targets that laid neither by 5 s were not taken
(iccn14, icch2), so the ground spell hold stays.

A braked bot still takes spikes. At 10 a combat rogue outran the main tank, which walks 9 s to its spot
first: he took the rogue at 0:14-0:23 in 15 of 60 pulls on `42a171ef9`, and his swings at it killed
healers inside him, opening 4 of the 10H wipes.

## Coldflame

`GetLmColdflame` reads the tick's sweep from him, at most every 100 ms per instance: every live
patch (remapped id), the next three patches of each live head (dead once still 700 ms past its first wait, or after 12.5
s), and while he charges in a storm the two nearest patches of each line of the cross at his spline's
end. The dodge fires within 5 yd of one, at `ACTION_EMERGENCY + 6` with `MOVEMENT_FORCED`, interrupts a
pinning cast and walks to the nearest spot 7 yd clear (5.5 if none), near its stand, below x −340,
on a walk that crosses no other patch within 5 yd (`cross` in `lm.dodge`: taken only when no such walk
exists, over standing in a line). His victim on a tank stand, while he stands, takes a spot within
21.25 yd of him first (`LM_CHASE_HOLD`, his [chase](#mechanics) leash less 1 yd): one past it after a
pull had him chase the main tank 22 yd off his spot as Bone Slice resumed (iccn21, iccn24 on
`f6aff54e5`).
A walk stood still 500 ms after `MoveTo` took it is cleared, so
the next skips the 5 s duplicate-move refusal; counting refused retries as issued kept a teleported
rogue `locked` on a patch for 5 s. A raid stand never walks into or across one; a tank stand crosses
them ([Layout](#layout)). The soak a charge aims at leaves before he lands.

**In a storm** (`GetLmStormRing`) a soak dodges to a spot 18.5 to 22.5 yd from his fixed spot, the 5.5 yd
clearance tried first, else farther out, never inward: about 8 yd west from 70 and 290, north or south from
180. A charge follows it there, and 93 of 121 charges beside an anchor on `9aed8c1b4` followed such a dodge,
up to 11 yd nearer the raid. East of 70 or 290 his next cross would run through the raid, and the band
leaves it out. Anyone else dodges to within 11 yd of the spot.

`avoid aoe` is blocked while live.

## Defensives

His only predictable tank spike is Bone Slice resuming: plain swings for 10 s after the engage and after
each storm (`EVENT_ENABLE_BONE_SLICE`), then 200% (300% on 25) split over at most 2 (3) players round the
victim on every swing.

- **Tanks**: the model is the core's timers, so no cast is read. A window opens 10 s into every
  `normal` phase. The main tank and each off-tank spend `NextTankDefensive` (physical only, so no
  Anti-Magic Shell) once per window, from 1 s before to 6 s after, and again under 40% while it runs.
  Each takes the weakest ready button, so the cooldowns rotate over the storms. The class buttons
  (`HeldTankDefensiveNames()`) stay held over these casts until the tank is under 25%, when they stack on
  the first. A human tank in the victim's place gets `CallHumanTankDefensive` at the window and under 40%.
- **Stance**: a warrior tank out of Defensive Stance takes it first (`icc lm tank stance`, above the
  stand walk). The class stance node sits below the walk, so a warrior carrying no stance into the
  engage walked to its stand without one for 9 s: his plain swings landed about 14% heavier, and
  Shield Block and Taunt were unusable. Bear tanks shift within 1.5 s on their own, and forcing it
  would undo a druid tank's caster form for Rebirth.
- **Raid cover**: Bone Storm (ticks in [Mechanics](#mechanics)) is physical and unreduced by armor,
  and the guides keep one raid cooldown running through it. **Its first tick lands with the aura**, 12.2k at
  25H on everybody inside him, so a Divine Sacrifice is dealt in the cast, 1.5 s before (`DealLanding`), and
  takes the first window below. `DealLmStormCover` (the tick) splits the storm from its second tick into 6 s
  windows of three ticks (25: five, 10: three) and deals each, 1.5 s before it, to one holder in
  this order: Divine Sacrifice (a paladin with Divine Guardian at 50%+ health), Divine Hymn, Tranquility, Aura Mastery (a paladin holding its own Frost Resistance Aura, for
  the Coldflame crossing the storm). Each is dealt once a storm, and only one of Divine Hymn and
  Tranquility (user's call), so the next storm keeps one. Healers go
  first for the channels, never a channel to an anchor. With fewer ready than windows left, the early
  windows go bare, since the raid's health falls as the storm runs. The holder casts within 4 s of its
  window's start (`icc lm storm cover`); the class cover nodes are held while he is out of `normal`.
  Anti-Magic Zone is never dealt: it absorbs spells only. Cooldowns: Divine Sacrifice and Aura Mastery
  2 min, Divine Hymn and Tranquility 8 min, storms 90-95 s apart, so every storm needs its own paladin with
  Divine Guardian: A and C have two (tank and healer), **B one, so its second storm lands bare**. Healers
  need no order for the cast: 4 of 1,371 non-tanks were under 80% as a storm landed, all on spikes.
- **Avenging Wrath**: a healer paladin bot casts it once the storm aura lands (`icc lm storm wrath`),
  so its 20 s cover the windows the rotation leaves bare. The class strategy never cast it in a storm
  on its own.
- **Personal saves**: `GetLmStormHit` gets each window as a hit, timed from the aura's remaining time
  (the core shortens the aura to the storm's 20 or 30 s just after it lands, so a longer reading means
  none has passed): the tick at the bot's distance from his path (him to his spline's end). A non-tank
  bot whose window would leave it under 25% spends the shared personal pick (`GetRaidPersonalDefensive`,
  `icc lm storm defensive`). The raid's mean 28 yd offered nobody one at 25H on `f094c7a60`: 62 of 68
  bots under 25% in a storm were Impaled or had him within 13 yd. Impaled's ticks stay out of the hit:
  it stuns (`SPELL_AURA_MOD_STUN`), and a stunned bot casts nothing (31 of those 68).
- **Deterrence**: a hunter on an anchor, off a spike, casts it once he stands or his charge ends within
  10 yd of it (`icc lm anchor deterrence`), then faces him while it runs: Bone Storm's hits are parried
  only from the front. The hunter holds its anchor. Its 90 s cooldown against storms 90-95 s apart
  leaves a hunter he reached late in one storm without it when he comes early in the next.

## Heroism and aura

Through the ICC hooks (`ICCSeams.cpp`):

- **Heroism** (`GetLmBurstWindow`): from 5 s after the engage once the main tank stands within 3 yd of
  `ICC_LM_TANK_SPOT`, else from 15 s; the sheet casts it about 5 s in, once threat and positions are
  set. Ungated, it went out at 3.4-6.2 s with the main tank still 10-31 yd off.
- **Frost Resistance Aura** (`GetLmResistSchools`): wanted while a non-tank bot paladin lives.
  Coldflame is resistible, and the aura's 130 frost resistance replaces Mark of the Wild's 54-75 (the
  two don't stack): about 9-12 more points of each tick resisted.

## Cheats

None.

## Known gaps

- Humans hold no duty and count toward nothing: a human far out draws his charges.
- The first Bone Storm tick lands as the aura does (69076 has `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`); no
  personal save counts it, and in B's second storm no cover does.
- The personal save counts only his current charge, not the next: `--guide`'s personal line and the
  deaths in a storm say whether it fires too early or too late.
- Each cover kind goes out once a storm, so the sheet's second Divine Sacrifice or Aura Mastery from
  another paladin never does. Aura Mastery needs the Frost Resistance Aura holder to know it, and the
  shared aura election (which may also pick a tank paladin) isn't steered toward one that does: that
  needs a `frostWantsMastery` ICC hook, built only if `--covers` shows Aura Mastery never dealt (user's
  call). On `5d8570dba` it was dealt and cast in 30 of 60 25N storms and 41 of 86 25H.

## Targets for the next pull

25N: no Bone Slice on a non-tank; no Coldflame tick inside him; baits dodge (`--dodges` mostly `move`
between storms, few `cross` or `none`; a soak in a storm `tight`); every storm's anchors on their stands (`--storms`),
charges ending on them; spikes dying before the second tick; a tank button in every Bone Slice
window (`--defensives`); `--guide` PASS on every line it can grade. 25H: the same with spikes through
storms.

## Test runs

Scenario `icc-marrowgar` ([raid test runs](../../systems/raid-test-runs.md)): the raid drops inside his
door at (-358, 2211, 42.3), his room's trash despawned, the ICC zone buff off, and DC engages him on the
main tank. Two tanks and five healers at 25, two and two at 10.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks.
25N and 25H pass on `71b843665` (clean A, B, C: 10, 10, 10 and 10, 8, 9), 10N on `42a171ef9` (10, 10, 10;
1 death). 10H does not: clean A 6, B 7, C 3 on `42a171ef9`, ten wipes; Impaled 61, Coldflame 51, Bone
Slice 51, Bone Storm 16, and 121 of the 181 dead were Impaled when they died. The user called him
good enough on `f89dd28f9` (10H 6, 6, 9 clean) and waived 10H.

Tanks on him only and the off-tank following the main tank ([Layout](#layout), [Targeting](#targeting))
took the 25H swings at a tank
with the other tank past 5 yd from 191 to 35 (15 on `6e1e78f04`), none on a spike. Tank buttons
landed in 73 of 76 Bone Slice windows at 25H, 66 of 67 at 25N, on `e01f91cf8`. Healers' spikes first
took 25H healers' Impaled median from 2.6 s to 1.7 s (over 4 s 28 of 198 to 15 of 213) and Impaled
deaths from 15 to 6 on `98994c87b`; 25N healers 1.8 s to 1.1 s. Tank stands walking through
Coldflame, to a clear point beside a line, and pulls ending with him within 8 yd ([Layout](#layout))
took the 25H post-storm pulls still open as Bone Slice resumed from 34 of 62 to 5 of 54, swings
during one from 85 to 5, and the deaths in the first 25 s of a phase opening from the 180 anchor from
39 to 11 (`--recentre`), on `6e1e78f04`, with no tank dead to Coldflame. No tank channelled Ritual of
Souls past the engage there (icch20's off-tank had for 13 s, a wipe). Warrior tanks taking Defensive
Stance first ([Defensives](#defensives)) had it within 0.1 s in every B pull at 25H, 10H and 10N, and
took 25H B from 6 to 8 clean on `71b843665`, none dead out of it (at 0:06 in 5 of 40 B pulls over the
four builds before).

**Open**, 10H ranked on `42a171ef9`, then 25H on `6e1e78f04`:

1. 10H Bone Spikes: 113k health against six damage dealers, and all three 10-man ranged baited then, so
   a bait's spike gets only the other two while melee stay on him ([Targeting](#targeting)). Bait
   spikes lasted a median 11.0 s (96 of 117 over 8 s; 10N 5.0 s, 25H 6.1 s), inner ones 5.4 s (25H
   2.6 s); pinned bots die to Impaled, or to Bone Storm they can't leave. Who takes a
   bait's spike at 10H is a plan question.
2. The engage: he chases a slowed main tank onto the tank spot. His swings from behind Dazed (1604)
   icch5's walking main tank at 7.5 s (2 of 30 25H engages); he followed it 14 yd past his spot, the
   inner group stood round him within 5 yd of the main tank, and Bone Slice killed 11, a wipe. In B he
   walks 15-26 yd toward the warrior at the door and is still 10-15 yd off as Bone Slice opens (icch20,
   icch26 on `347e9b710`), on his spot 0.5-4 s later; a late engage pull now covers one that leaves him
   settled off it ([Layout](#layout)).
3. The off-tank trails the walking main tank as Bone Slice resumes, on the engage and round Coldflame
   after a storm from 180: icch23 and icch29 lost the main tank with the bear 8-15 yd off, both wipes;
   icch3 held a pull open 15 s, 5 splashed. Lone swings in Bone Slice's first 4 s: 50 in 31 of 60
   pulls on `2ecfc013c`, 12 at 10 s (B 9); 20 in 18, 1 at 10 s, on `5d8570dba` with the off-tank
   leading to the main tank's stand; 15 in 11 on `347e9b710` with the walk-back wait, 9 with him on his
   spot, 7 of those with the main tank waiting on an off-tank 5-27 yd off that Coldflame held behind it
   on the pull (`held` or `short`).
4. Both tanks stacked still die to the shared swings when healing falls behind (icch11 2:01, icch15
   0:11, icch30 3:32 at 25H; 6 of 10 first tank deaths on `98994c87b`; icch8 B at 0:31 on `347e9b710`,
   the bear 2 yd off, which opened a wipe).
5. The damage dealers outran the off-tank's threat: once the main tank died its taunt held him 3 s,
   then he took a damage dealer and each swing killed two or three of the inner group (38 swings
   killed 84 at 25H). The threat brake now holds them under the off-tank.
6. Inner bots end up within Bone Slice's 5 yd of his victim as he walks after it or backs off it, or
   as they walk to their stand past a tank still pulling: 22 killed at 25H, 16 of them in items 2
   and 3.
7. Members other than tanks still carry a Ritual of Souls channel past the engage (10 of 30 25H
   pulls, up to 15 s), on every boss DC engages that way.
8. After a storm a pull can end with him 8-25 yd off his spot, and none may start after it: 7 of 120
   phases on `347e9b710`, 4 off it to the phase's end (icch29 51 s, iccn5 50 s, icch27 47 s, icch20
   30 s, a wipe). The main tank on the pull point dodges Coldflame as he arrives, so he chases it on
   past his spot (iccn7 24.8 yd, iccn26 17.3), or he moved during the pull and the pull point fell
   inside his 22.25 yd leash, so he never followed (icch29).

25N and 25H pass again on `f094c7a60` (10, 8, 10 and 10, 9, 10), on `2ecfc013c` (10, 10, 10 and 9,
8, 10) and on `5d8570dba` (10, 10, 10 and 8, 8, 10), there with no Tricks of the Trade on a non-tank,
no damage dealer taken with every tank alive and no death at 0:06-0:08 in 60 pulls (13 takeovers and
4 such pulls of 39 on `f6aff54e5`). On `852104884` (10, 10, 10 and 10, 9, 10) the `round` steps
([Layout](#layout)) left no 25H walk standing still 5 s (7 phases in 6 pulls on `5d8570dba`; worst
4.5 s, 25N 0.3 s) and nobody fell off the floor's west edge (both 25H wipes on `5d8570dba`). Deaths
there: 25N Bone Slice 1; 25H Bone Slice 41 in 9 pulls (28 in the icch26 B wipe at 23%, its main
tank dead to shared swings at 1:37), Coldflame 3 in 2, Bone Storm 2 in 2. On `347e9b710` (10, 10, 10
and 9, 8, 10): 25N Bone Slice 1; 25H Bone Slice 63, 55 in the icch20 and icch8 B wipes (items 4 and
8), Bone Storm 8, Impaled 5, Coldflame 3.

On `9aed8c1b4` 59 of 60 pulls were clean (25H 30 of 30, median 3:12, 14 deaths; 25N 29 and one reset, 3:08,
4 deaths). An engage still leaves him over 8 yd off his spot as Bone Slice opens in 32 of 60 pulls (B 18 of
20), but for 5.0 s at most; after a storm in 3 of 108 phases.

**Next pulls should show** (`--pace`, against `9aed8c1b4`, 25H / 25N): melee in his reach 80% of a storm (32%
/ 23%), the median kill 6 s shorter, at most 0.2 deaths a storm (0); a Divine Sacrifice up as each storm
lands but B's second, few bots under 35% then; no bot under the floor (28 falls / 12); two outside (8) and
less walking between storms (2,698 / 2,193 yd) with Coldflame ticks on tanks at 4.9 / 1.5 a pull or fewer;
no `set behind` on inside bots (98 / 64). 10H, if run: `--brake` with no swing at a non-tank while every
tank lives (39 on `42a171ef9`, 8 killed).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `lm.phase` | per bot | `normal`, `stormcast`, `bonestorm` |
| `lm.duty` | roster | 1 main tank, 2 off-tank, 3 inside, 4 bait, 0 lost |
| `lm.anchor` | roster | 1 at 180 (every tank), 2 at 70, 3 at 290; 60 and 300 in a trace with a `stack` stand |
| `lm.stand` | per bot | `tank`, `pull`, `round` (the main tank walking round him), `offtank`, `inner` (in a storm too), `bait`, `anchor`, `none`; older traces `stack` |
| `lm.spike` | per bot | `skull`, `healer`, `melee`, `far`, `spread`, `boss`, `brake` (nothing: the brake holds it off him) |
| `lm.brake` | per damage dealer bot | `1` held off him by the threat brake, `0` free |
| `lm.dodge` | per bot | `move N`, `tight`, `cross`, `hold`, `none`, `locked`, `stunned`, `clear` |
| `lm.walk` | per tank bot, on a tank stand | `full` walking to it, `short` to the clear point nearest it, `held` with none 2.5 yd nearer the stand, also while it waits on one, `wait` the main tank stopped for the off-tank, `none` parked |
| `lm.defensive` | per tank bot | the button offered (cast name), `covered` once one runs, `none` with nothing ready, `idle` outside a window |
| `lm.humancall` | per call | the button a human tank was told to press |
| `lm.cover` | roster | the raid cooldown dealt for one storm window: 1 Aura Mastery, 2 Divine Sacrifice, 4 Divine Hymn, 5 Tranquility; `0` once the next window is dealt or the storm ends. Traces before it carry `icc.cover`, the shared threshold deal |
| `icc.personal` | per bot, non-tank | the personal save for a storm window: a cast name, `healthstone`, `none`, `channel` (channelling a raid cooldown), `covered` (one of its own runs) |
| haz 72705 | circle | the cross a storm charge is about to drop |

`tools/botobs/bosses/lord_marrowgar.py`:

- `--phases` (ends with the Berserk margin), `--duties`, `--storms`, `--spikes`, `--dodges`, `--cheats`.
- `--impaled`: Impaled spans, healers apart.
- `--pace`: per storm, melee's time within his reach off a spike, bots without an anchor over 11 yd from his
  spot, the cover up and the lowest health as it lands; bots under the floor (height under 40.5), bots
  outside at 0:30, yards walked between storms, in them and in the 10 s after, `set behind` moves of
  inside bots.
- `--defensives`: a window opens 10 s into every `normal` phase; the casts are the `cast` rows.
- `--covers`: deals from `lm.cover` or `icc.cover`, and casts.
- `--slices` (also `--summary`): swings at a tank with the other tank past 5 yd, the victim's
  `lm.walk`, what the other tank was doing and the seconds since Bone Slice resumed (counting those in
  its first 4 s, and of them those with him within 8 yd of his spot), at non-tanks, those with every
  tank alive apart, and the first tank death.
- `--recentre`: per `normal` phase, his distance off his spot at its start and as Bone Slice resumes,
  the main tank's `pull` spans, swings during one, its `held` and `short` time in them, its still time
  on a `round` walk before Bone Slice resumes (`stood`, a `wait` excluded), its `wait` time up to its
  death (`waited`), his time over 8 yd off his spot from Bone Slice resuming to the phase's end
  (`off`), deaths in the phase's first 25 s.
- `--stance`: each warrior or druid tank's Defensive Stance or bear form gained in the pull, from its
  `aura` rows, and his plain swings on it before then, or its death out of one; `aura` rows are gains,
  so one held from before the trace shows none.
- `--brake`: each damage dealer's `lm.brake` spans, each Tricks of the Trade buff landing on a non-tank
  (a refresh within 1 s counted once), and his swings at a non-tank with every tank alive.
- `--guide`: one line per video guide tactic, the measured value, PASS, FAIL or `n/a`, and the rule;
  kept out of `--summary`. Heroism takes the main tank's sample nearer its spot either side of the
  cast; Deterrence counts only a soak he came within 10 yd of with it off cooldown and the hunter off
  a spike; storm covers name the one up as the storm lands and grade the gaps after it, and skip a storm with none that the pull ended in, or with every cover cast in the
  pull on cooldown (Divine Sacrifice, Aura Mastery 2 min, Divine Hymn, Tranquility 8 min), unless the
  pull cast none; a personal save counts the offered pick cast, or any save of the bot's own on itself
  (`unoffered`: a class save or healthstone) from 3 s before the storm to 2 s after it fell low (user's
  call), and is wanted only from a bot low off a spike; the frost aura counts only ticks off a spike,
  as an Impaled bait can't reach the holder.
