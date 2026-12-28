# Professor Putricide

Boss id 6, slug `professor-putricide`, prefix `pp.`. Code: stem `Putricide` (`src/Ai/Raid/ICC/Putricide/`); nodes `icc
putricide` dodge, feign, victim blink, hand, pain suppression, swap, cover, soulstone, tank defensive, kite, plague,
stack, abomination, brake, target, holder heal, stand, opening, pet hold; multiplier `icc putricide brake`; setting
`Playerbots.IccPutricideSoulstone` (default 0). Raid conventions: [README.md](README.md). Core:
`boss_professor_putricide.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps the base id through `GetSpellIdForDifficulty`. Every area is a
creature's, or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Phases | `DamageTaken`: phase 2 at 80%, 3 at 35%; each transition delays his abilities 24 s (+25 heroic). Normal: Tear Gas 71617 stuns the raid while he drinks at his table. Heroic: no stun, two Unstable Experiments, the drink 25 s after he reaches the table (Create Concoction 71621-72852, Guzzle Potions 71893-73122, 4 s casts), resuming about 37 s (80%) or 40 s (35%) after arriving | Transitions are a pause on normal, a fight on heroic; the animated guide: on heroic the raid stacks on him before the oozes pick | `pp.phase` from his health, never falling back; both heroic transitions fought from one place (Places) |
| Unstable Experiment 70351/71966/71967/71968 | 2.5 s cast every 35-40 s, first at 30-35 s, P1-P2: alternately a Volatile Ooze from the east tank stalker, the green vessel (4388, 3213), and a Gas Cloud from the west one (4324, 3215). Each appears about 5 s later, on heroic also after a crossing, and stands 4 s: the ooze at (4380.4, 3206.6), the cloud at (4335.0, 3206.8) | Both are the top kill priority; stop on him at about 82%, never reaching 80% or 35% with an ooze spawning | Kill order ooze, cloud, him; of two of one entry the lowest health; the transition gate (`pp.gate`) |
| Volatile Ooze 37697 | Taunt-immune, 9 yd/s, immunity set -362 (snare, root, stun and more) like the cloud's. Adhesive 70447/72836/72837/72838: 3 s cast on a random player without its 25 s protection, roots (aura 26, mechanic 0) and ticks. Erupts 70492/72505/72624/72625 when within 5 yd of the victim (search every 1 s): 10 yd round the ooze, any unit (`SRC_AREA_ENEMY`), damage split over every unit hit (`SPELL_ATTR0_CU_SHARE_DAMAGE`, `SpellEffects.cpp:345`), knockback; then re-picks after 1 s, standing where it erupted, also off a victim feigning death, not one under Divine Shield: a pick within 5 yd of it erupts within 1 s of the cast's end | Everyone stacks on the victim's table side, so the eruption throws them toward the ranged; hunters Feign Death; Divine Sacrifice on each eruption; pets share it; the animated guide: Divine Shield sets it wandering | 12 players share: those already within 9 yd hold still, the nearest ranged, healers and free tanks who can arrive in time walk to 1.5 yd off it toward his table, up to 4 yd off it clear of bombs and goo, up to 30 yd off a blast or goo covering all that, 6 yd on the ooze's side of an Unbound Plague carrier (`pp.stack`); melee and pets stay on the ooze; a rooted hunter feigns; Divine Sacrifice (`pp.cover`) |
| Gas Cloud 37562 | Taunt-immune, 8.05 yd/s against a player's 7, set -362: only Regurgitated Ooze slows it. Gaseous Bloat 70672/72455/72832/72833: 3 s cast, 10 stacks, a tick every 2 s (1.2k/1.5k/1.5k/1.9k a stack) that burns one; Expunged Gas 70701 on the whole raid when it reaches its victim, the per-stack amount times (stacks+1)/2. At 0 it re-picks a random player | Kite it the whole bloat; melee leave it at 2-3 stacks; the animated guide, heroic transitions: melee hit a new cloud's pick for 1.5 s, and the kiter runs it through the stack as the green erupts | Planned kite routes (`pp.kite`), a heroic transition's near the stack; melee 15 yd off it from 2 stacks and while it picks; in a heroic transition, melee that can reach a new cloud before 1.5 s into its first pick hit it until then |
| Slime Puddle 70341 | Every 35 s from 10 s, at 2 random players at any range: a missile (12 yd/s from him) to where each stood at the cast, the first pair down 10.3-11.5 s in; there a Growing Ooze Puddle 37690 hits 70346/72456/72868/72869 every 1 s within 2.5 yd times its scale. 7 Grow stacks at spawn (6 yd), +1 every 1.5 s (+0.5 yd), 50 at most (27.5 yd) | Pull him to a wall with the raid there so the first puddles land there, one left to grow as the abomination's energy; drag him along the walls; the abomination eats them; the animated guide: each pair left until the next lands, then eaten down to a leftover that regrows, him tanked beside it | The raid at the wall until the first pair lands, then dodge; the hold point and places stay off them; the abomination eats each whole as it lands but one wall slime, kept small (`pp.reserve`) |
| Malleable Goo 70852 | P2 on, every 25-30 s: 1 player (25N 2, 25H 3), never his last victim nor within 7 yd plus both reaches (16.3 yd, 17.5 once he transforms to reach 9). A 6 yd/s missile to where the target stood; 5 yd impact 70853 with a 15 s cast slow | Dodge | The dodge clears every impact until it lands, timed from where he stood when it showed |
| Choking Gas Bomb 71255 | P2 on, every 35-40 s: 2 of 3 bombs 38159 within 6 yd of him for 10 s. Gas 71278/72460/72619/72620 within 3 yd every 1 s; explosion 71279/72459/72621/72622 within 10 yd on a 10 s period; both Shadow, -75% hit (heroic -100%) for 15 s (gas) or 20 s (explosion) | Drag him away, step out | The spot moves; the dodge clears the gas, the blast from 8 s |
| Melee | Every 1.5 s, (177.07 + attack power 805 / 14 × attack time) × DamageModifier 87/176.4/118/243.4 to ×1.5 that: 10N 22.9-30.6k before armor | Tank cooldowns as needed, kept for P3 | Any tank under 40% |
| Mutated Strength 71603/72461 | P3 buff: +50% damage and attack speed (10N 30.6-42.2k a second before armor) | Tank cooldowns | Tank buttons |
| Mutated Plague 72451/72463/72671/72672 | P3, instant, every 10 s on his victim at any range, each stack refreshing 180 s; his swings add none for all Mutated Strength's proc (71604/72673/72674/72675): of 465 intervals between casts one was under 9 s; every 3 s the raid takes 75 (10N) × 2.5^stacks. Its removal, death included, heals him 300k/1.7M/500k/2.1M a stack | Spread stacks over tanks and taunt-capable DPS, Hand of Protection on a DPS sharer; never 4; three Divine Sacrifices and one Aura Mastery (Shadow) in turn; heal the holders first; the tank waits for him far from his table, which delays no stack here; the animated guide: P3 by his table, Pain Suppression on a DPS sharer | The swap rotation (`pp.swap`), Hand of Protection or Pain Suppression on sharers, covers (`pp.cover`), heal first (`pp.healfirst`), the wait (`pp.waiter`) |
| Unbound Plague 70911/72854/72855/72856 | Heroic, from 20 s every 90 s (3.5 s retry) on a random player within 45 yd but his victim, 60 s: 200 (10H) or 800 (25H) a second, ×1.25 a tick. Once its searcher 70917 (500 ms) has ticked twice it jumps to a random ally within 3 yd (70920) without bounce protection 70955 (5 s), restarting the ramp; the old carrier gets Plague Sickness 70953/73117, +250% from it a stack, 60 s | A pass line about 10 s each, out of melee to the healers and casters; or soulstone the carrier and let it die; the animated guide: in P3 it bounces freely inside the pack | The pass line in every phase (`pp.plague`, `pp.receiver`); soulstones under the setting (`pp.stoner`) |
| Ooze/Gas Variable 70352/74118, 70353/74119 | 25H transitions only: half the raid deals no damage to the cloud, half none to the ooze, until he resumes | Each half on its add | The resolver follows the bot's own Variable |
| Mutated Abomination 37672 (25: 38285) | The Drink Me! table 201584 summons it while he is in P1-P2 and none exists; despawned when P3 resumes. A minion of its driver (vehicle 591): an exit dismisses it. 630k/945k/441k/441k health, energy 0, no regen (70385). Eat Ooze 70360/72527: needs the puddle tick's aura on it, eats the nearest puddle within 15 yd for 3 stacks (the whole puddle at 3 or fewer), +4 energy, 1 s. Regurgitated Ooze 70539/72457/72875/72876: 45 energy, 50 yd, -50% speed for 20 s, no mechanic. Mutated Slash 70542: melee, armor -4% a stack. The three share no global cooldown, each only its own 1 s. While it lives 70402/72511/72512/72513 hits every player but its driver for 1950-2050/2925-3075/2925-3075/4388-4612 every 2 s | The off-tank rides all of P1-P2: puddles first, smallest first; slows both adds; then slashes him. The animated guide: him tanked beside a puddle so it eats and slashes together; 90 energy into each transition, a spit per add | The driver (`pp.driver`, `pp.abom`) |
| Berserk | At 10 min | | |

His combat reach is 7.8 (9 transformed): melee range 10.6/11.8 yd, a hunter's minimum range 15.6/16.8. Ooze Tank
Protection 71770 protects whoever he hits from both adds' picks. He obeys taunt diminishing returns (`flags_extra`
0x80000). `CanAIAttack` takes only targets within 80 yd of (4356, 3211), z 388-410, y above 3157.1. The bots' phase
comes from his health rather than `_phase`, which flips a tick or a cast later, and never falls back: a Mutated Plague's
removal heals him back over 35%. He turns passive only on the first damage past 80% or 35%, so a scan can read the new
phase while he still fights.

Before the first pair lands nothing hits the raid as a whole: he has no cleave, the first plague comes at 20 s, the
first experiment at 30-35, goo and bombs in P2, the abomination's raid hit once ridden (about 0:17).

Health in our traces (`unit` rows' `mhp`): him 54.39M (25N) and 65.26M (25H), the template's ×1.3; each add 2.11M and
2.64M, the template's ×1.337. The 25H videos' adds had 2.32M (A) and 1.98M (B), him 52.7M and 50.2M, so ours carry
1.14-1.34× their add health and 1.24-1.30× his: scale their kill times by that before comparing.

A pet in an eruption counts in its split and takes a tenth of its share (Avoidance 32233/65220); traces imply 1-13
non-player sharers already (25H: 21 players hit, 32-34 units). Blink 1953 and Demonic Circle: Teleport 48020 move a
rooted caster with the adhesive still on: its mechanic-0 root survives Blink's stun-and-root immunity (aura 77 purges by
mechanic, `SpellInfo.cpp:1940`), `Spell::CheckCast` tests a root only for charge, leap back and jumps (:6460, :6863,
:6876), and 48020 moves in its aura handler (`spell_warlock.cpp:929`). The adhesive's target is picked as its cast ends,
so nothing can move early.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the order
of the state's work in `State/PutricideTick.cpp`, the vetoes in `PutricideDefinition.cpp` and
`Classes/PutricideMultipliers.cpp`. **User call** marks a choice only the user changes; a number is the plan decision a
`--guide` line is named by. Commits name the last build that played the old way.

### Boss spots

- **The wall opening** (`pp.wall`, user call, 374): the raid waits stacked on W (4399.0, 3231.5, 389.46), the wall 0.5-1
  yd off it, and stays until the first pair of slimes lands: a slime lands where its target stood, so there 53% of a 20
  yd slime covers floor, 67% of one 4.5 yd off the wall. Parked at 0.3 yd for that. The corner (4395.2, 3240.0) leaves
  44% but lies 28 yd from the green ooze's spawn, W 31. Walked before the pull (user call, 364), since in 29 of 60 pulls
  the raid still stood at the entrance; it waits for no blessing. A bot's walk there keeps outside his 23 yd aggro
  range, its pet's included.
- **The hold point** (`pp.hold`, user calls, 376 and 422), all of P1-P2: near where the green ooze appears, by the saved
  slime's edge, so each green spawns in every damage dealer's reach and the cloud across the room. He stays wherever the
  last forced step off a slime or bomb put him: 44% of his P2 moves were early or for nothing, 105-124 yd a minute, the
  raid's damage on him 19-23% lower while he walks. Tried: back to the slime once 4 yd off it (`24171ceaa`), 20 yd south
  of his table (236, `910f38ce5`), along the walls (`50b75b0cb`), the centre, 16 yd east.
- **P3 on his table**, spot 34 (239, the animated guide), the waiting tank on the drink stand. He leaves a spot only
  when a slime, a bomb or a blocked line forces him off, for the clear one nearest it, never back (306, 422): 53% of his
  P3 moves were early or for nothing. Tried: wall spots round the ring (21 of 60 routes failed), the clear spot nearest
  his table, back to the table, and each puddle read at its size 15 s on (`6a0189be0`: fewer but longer moves, Mutated
  Slime deaths 15 to 39).
- **With no spot clear** he moves only for 2 yd more clearance: two puddles growing in turn swung the spot, and the
  group with it, every 0.5-1.5 s.

### The holder and the melee

- **The holder stands past the spot** on the line from him, re-aimed until he is on it: set once, it stopped him 14 yd
  short.
- **In P3 it walks backwards**, facing him, when the stand lies over 90 degrees off its heading (306): a player can't
  dodge, parry or block a swing from behind, and it walked with him behind 36% of the time, taking 0.74 swings a second
  at 19.1k against 0.51 at 13.3k.
- **Melee each keep their own clear point** behind him, out of every slime (user calls, 342 and 422): "hitting Putricide
  back but not staying in the Slime". One shared point opposite the tank made 47 of the 71 yd a minute they walked ways
  back from an add. Tried: him tanked at the edge of the puddle being eaten (`910f38ce5`: within 6 yd of it at 5-37% of
  eats).
- **Those points lie at 2, 4 and 6 yd from him, at the rim of his reach or at the bot's own distance**, whichever is the
  shortest walk: with the last two alone a bot from his front ran round or past him, turned away from him 142
  bot-seconds a pull at a quarter of its damage. Near him melee deal as much as at the rim.
- **Damage dealers use instants on the way** to a melee, round or caster's place: a walk under way gives its turn back.
  Healers' walks don't, as the stand hold lets `reach party member to heal` through, which could start a second walk.
- **On heroic, melee go straight to where the green ooze appears** as he crosses (user call).
- **A bot tank off him in P3** walks back within 16 yd once 24 yd off, wading puddles: the swap's taunt reaches 30 yd,
  the braked off-tank stood still as he was dragged off, and dodging puddles on the way turned it back at 14 of 18
  misses.

### Places for casters and healers

User calls (361, 362, 380, 422): "Bots spend too much time walking to a specific positions this hurts their DPS", "The
last phase is a dps race so we can't spend time walking to stack", "I still want to cut the unnecessary walks". Each
keeps the ground its last dodge, throw or stack left it (`pp.place`) while its aim is in reach and the ground clear,
then takes the shortest walk to a point meeting everything. Slots hung off a moving spot cost 30-38% of their P1-P2
time.

- **A ranged bot's place reaches 36 yd from him, a hunter's 41**, centre to centre, an ooze 30 and 35: every spell's range
  adds his combat reach of 7.8 yd and the bot's 1.5, an ooze's only 2. At 30 yd half the walks back to him began in range.
- A ranged bot's aim is a live ooze before him; a healer's is the player he hits, within 34.5 yd, as the heal pick ranks
  a member past heal distance (38.5) 30 points healthier.
- Reach is judged only while the aim stands still. Judged to the hold point, or all the time, 75-86% of the yards walked
  met no need.
- Spacing, 4.5 yd, only on heroic with an Unbound Plague carrier within 10 yd: it keeps off the plague's 3 yd jump. Kept
  at all times it made over half of all new places, a carrier near in 14-17% of them.
- No pack in P3. Tried: one for the plague to bounce in (238, `910f38ce5`), one group 3-12 yd off the spot
  (`0da797d16`), rings at 12 and 22 yd.
- **Home**, (4364.6, 3225.6), in both heroic transitions (user call, 422, from the video study): 30 of 34 25H wipes
  start in a transition or within 15 s after, the raid following the ooze's victims round the room. Replayed, it halves
  the ranged's walks, cuts eruptions on 9 or fewer from 34-43% to 24-36% and puts 3.4 healers instead of 2.6 within 40
  yd of the tank as he returns; (45 degrees, 14 yd), (80, 22), (90, 28) and the centre did worse. It is no wait: they
  fight from it.
- **No waiting stack** in a transition (user calls, 365 "Why even have the waiting spot? I think we just drop it", and
  377): by his table the alcove is a dead end for a kiter; on the disc's north-east edge the cloud still kept a median
  67% health as he resumed.

### Slimes on the floor

- **A walk goes round a slime** in one move (user call, 379), and a target standing by one is waited for at the nearest
  clear point: the straight walk entered it and the dodge turned it back about once a second, a mean 244 (25H) and 326
  (25N) turns a pull.
- **Bots leave ground the slimes are about to cut off**, and one with no dry way left wades across once or stands and
  casts: bots in a closed pocket turned back and forth for up to 50 s in all four 25N wipes on `18506d3c4`; 204 of 223
  still had a dry way out when it began to close.
- **Dodges**: the bomb's blast counts from 8 s, its period being 10 s. Goo is timed from where he stood when the impact
  first showed and kept 16 s: a scan follows the cast within 200 ms and impacts live until the next.

### The abomination

- **One bot rides all of P1-P2** and the heroic 35% transition, at every size (`pp.driver`): puddles first, then slows,
  then him. Every guide drives despite the raid hit; a puddle hits 4.4k+ a second. Riding only while puddles crowd the
  spot cut Transformation deaths 391 to 311 but doubled Expunged Gas (308 to 614).
- **A free tank rides, else a damage dealer**, as driving needs no taunt; Death Knights and paladins last, their taunt
  kept to pick him up. The drink walk cuts any cast: Ritual of Souls clickers channelled 30 s into the pull and rode
  late.
- **Each puddle is eaten whole as it lands, smallest first** (user call, 252): a puddle grows 0.67 stacks a second, an
  eat takes 3 and the driver eats about 0.42 a second, so a pair takes 6-8 of the 14 eats a 35 s cycle allows. Pairs
  held 35 s (235) reached 30 stacks and flooded the room, a median 7 live at 2:00.
- **But one wall slime** (`pp.reserve`, user calls, 375 and 422), of the first pair the one deeper at the wall: "this
  one slime should be saved for most of the fight, so that Abomination always has something to eat". It is trimmed to
  about 5 yd at any energy and eaten whole in the 35% transition; a 5 yd slime regrows about 31 energy in 35 s. Without
  it 15 of 28 catches were never slowed, the driver under a spit's 45 energy. Left to grow to 20 yd it filled the green
  corner, the driver past Eat Ooze's 15 yd: 57% of the bites shrank nothing.
- **At full energy it still eats** (375, 422), the overflow lost: uneaten pairs at 87-100 energy grew to 30-50 stacks
  through the transition (252 missed 11 25H pulls, Slime Puddle killed 80). Spending the spit instead costs the
  transition cloud's slow.
- **It keeps out of every puddle but its meal** (user call): a median 30% of its Slime Puddle damage came from others,
  and it died in 9 of 60 pulls. With an Unbound Plague pass due it stops eating, since its receiver's dodge won't enter
  the puddle.
- **It slashes whatever is in reach while eating** (242): 13 of 19 sampled eats without a slash had a cloud 3.8-6.9 yd
  off while the kill pick stood 25-35 yd away.
- **Regurgitated Ooze goes on a cloud first**, an ooze only from 90 energy or with no spit held. It waits for a chase
  above 2 stacks and is never spat under Tear Gas: slow and bloat both last 20 s. The driver heads for a chasing cloud
  past 45 yd: one waited, spat 7.1 s late and the catch killed 17.
- **On heroic both transition spits go to its cloud** (242, 296, 303): no ooze spit in P1, nor in the 80% transition
  until he is back in melee reach of his victim. The re-pick ran unslowed in 27-30 of 30 pulls. Tried: nothing from 82%
  on (280, `ba5375e96`): the unslowed P1 cloud then caught 41 of 67 chases.
- **A slow covers a cloud only through its chase above 2 stacks**: a cloud re-picked at the end of one caught its kiter
  at 6 stacks, 19 dead.
- **A riding tank exits** when nobody else can tank him, after 3 s for a dead tank's soulstone or resurrection: 54 of 66
  exits came at such a death, 17 of 23 catches followed one. With no tank alive a Death Knight or paladin damage dealer
  takes him; left alone he roams the healers.
- **One restoration druid keeps Rejuvenation on it** under 92 energy (`pp.rejuv`, user call, 344; lane may tune), for
  Revitalize: 8 energy, about 6 a Rejuvenation.

### Gas Cloud and its kiter

- **The kiter plans its whole route** against the cloud's simulated pursuit (user call, 378: "the bot should look ahead
  to predict that there is something that needs to be dodged") and keeps it until newly blocked. The cloud reaches its
  kiter at 9.4 yd between centres. Any unslowed route is caught in a median 7.4 s (9.6 with Nitro Boosts), so only the
  slow saves a chase. Tried: one 10 yd leg at a time, straight away, or to the endpoint farthest from the cloud: 28
  catches killed 302 on `910f38ce5`, 9 of them past 45 yd in the alcove by his table.
- **It may wade puddles and gas**, the gap to the cloud first: a puddle costs it 5.4-7.2k a second, a catch the raid.
  Kiters held to clear legs were boxed at the rim and stood still.
- **It keeps 15 yd off every other rooted ooze victim and never turns back toward its cloud**, in heroic transitions too
  (user call, 414): 13 of 15 slowed 25H catches came there, where the route ran to the stack.
- **A slowed cloud's kiter stands to cast** while a clean way out remains; its healers' reach only breaks ties: they
  matter, but one held near them from a 49 yd gap to 19 had no way out. It never starts to stand where a gas bomb or goo
  lands within a cast (3 s and the walk out): a bot does not act while it casts, and a blast throws it 8-10 yd. Bombs go
  off 9.8-10.2 s after they appear.
- **Him being near never bends a route**: clear of his melee range at the wall, kiters turned back into the cloud, 14 of
  24 caught (`f094c7a60`).
- **Nitro Boosts, else Sprint or Dash, only once the cloud is within 12 yd** (user call, 343: "only when the orange ooze
  is close to them, not when it just targeted them"; lane may tune): one to three a fight. At 8 yd boost and catch came
  in one tick; on every kite, 85 of 199 kiters had it on cooldown.
- **No Ice Block for a kiter**: it roots the mage, and the cloud's touch sets off Expunged Gas through it.
- **No other slow and no Hand of Freedom**: set -362 makes both adds immune to snares, and nothing slows a kiter.
- **Every dodger keeps 15 yd off a re-picking cloud**: it takes a random player, and a near one is caught within
  seconds. Melee leave a cloud at 2 stacks. In a heroic transition, melee in reach hit a new one for 1.5 s first (237;
  lane may tune), re-picks never.

### Volatile Ooze and its stack

- **12 share an eruption** (422): whoever stands there, then the nearest who can arrive in time. With everyone called,
  11 came each time, 4-5 of them after the hit, for 410-515 yd of walks and throws.
- **Stackers go at once, not when the ooze is close, and stop where they share**: within 8 yd of the victim and of the
  point the ooze erupts at. They head for the point 1.5 yd off the victim toward his table (VG), so few reach it.
- **Melee are never called** to share. An ooze that re-picks a melee bot is already in reach and erupts within a second
  or two: melee within running distance would have filled 7 of the 35 eruptions on a melee victim that hit 9 or fewer
  (`1831815cc`, 25H).
- **Out of bombs and goo** (318, amends 38), up to 4 yd off the victim: any point that close shares the eruption. They
  step out only when a blast or goo covers all of it: a blast costs each stacker 14-20k, one eruption share, but an
  eruption while they are out falls on the victim, melee and pets alone.
- **Called healers and ranged keep the ground they end on**, tanks stay until the ooze dies (user call over a fifth
  healer): walking back between eruptions had healers moving 70% of the time, healing half as much.
- **Two healers never stack** (`pp.slotheal`, user calls, 215 and 241), at 10 both, and step out of eruptions: moving
  they heal 5.6k a second, standing 12.2k. A priest in Spirit of Redemption counts alive for 15 s and must not hold a
  seat.
- **Pets but the imp go on the chasing ooze** (`pp.pet`): the split counts every unit hit, and a pet with no victim
  takes the owner's target on every hit (`Spell.cpp:4008`).
- **A rooted hunter feigns death** with the ooze within 12 yd: it re-picks off a feigning victim, 30 s cooldown against
  its 35-40 s. `hand of protection on party` is blocked while live, as it blocks Feign Death: all 5 eruptions on a
  hunter without one followed that hand.
- **A rooted mage blinks away** from an ooze 15+ yd off, turned up to 90 degrees off a covered landing, and a warlock
  takes a Demonic Circle 10+ yd farther from it (240): a longer walk for the ooze. Within 15 yd it is on it before the
  jump pays. Warlocks place the circle before the pull at (4356.64, 3232.90) and again on expiry (user call, 345). That
  duty must not ask `CanCastSpell`, false while the warlock channels or walks: with it the Ritual of Souls caster had no
  circle in 47 of 60 pulls.
- **Kill order ooze, cloud, him** (WT/Wowhead), of one entry the lowest health; damage dealers burst on both.

### The gate before 80% and 35%

He crosses only with every experiment's add dead (`pp.gate`): from 37% at every size (281, 331), and from 84% on heroic
(316). A crossing within 8 s of a cast met its add 31 of 31 times, the first cause of 7 of 14 25H wipes on `24171ceaa`.

- **Heroic only at 80%** (user call): normal's Tear Gas stuns the adds, and a transition with one up lost no more.
  **Every size at 35%** (user call): no abomination slows a cloud left from there, 14 of 18 25N catches.
- **Damage stays on him down to 83%** on heroic while no add lives (user call, 341: "Let's try 83%").
- **On heroic it also waits for 90 energy** (303), two spits for the transition's cloud and its re-pick.
- **The push's length comes from his own loss** (360), not the last add's kill rate, with which every hold reached its
  cap.
- **The caps** (422): an add 60 s, the energy 45 s, the whole gate 120 s, then only a cast under 8.5 s old. With a cast
  every 35-40 s holds chain up to 401 s; the cap raises crossings with an add up from 0.5 to 2.7%.
- **Leaks**: a hold loses 0.65% in 3 s, 1.0-1.3% in 10, 1.5-1.7% in 20, so 37% and 84% leave room for both. Braked bots'
  pets are sent off him, since with them on him he lost 2.2% in 45 s, and the abomination's swing alone cost 0.3%.
- Tried: 82% on heroic (holds leaked 2.9% a minute, 16 of 30 pulls met 80% with an add up), 39% (a median 95 s to 35%,
  kills at a median 8:54), a fixed 10 s lead, pushing through, pushing at the cap whatever was due.

### Phase 3: Mutated Plague and the tanks

- **Holds of 2 applications**, ending at 3 stacks after one when a taker has fewer and taunt DR is under level 3
  (`pp.swap`); damage dealers share one. Wowhead's rotation: taunts 20 s apart clear DR. WT: never 4. 3+3 costs 31% less
  a tick than 4+2. A swap on every application left him immune by the fourth taunt.
- **Sharers are Death Knights and Retribution paladins** only: taunt needs Defensive Stance and Growl bear form, which
  encounter code never changes.
- **A sharer must keep 25% health through two swings**, its button up and its taunt 1.2 s before the stack: a dead one
  heals him 300k-2.1M a stack. A Hand of Protection goes on before its taunt (VG; taunts work under it), else Pain
  Suppression (239).
- **The tank takes the stack back inside the sharer's taunt aura**: the latest taunt wins
  (`ThreatManager::TauntUpdate`), and waiting out the 3 s costs three or four P3 swings.
- **The brake** (`pp.brake`) holds every non-holder at 90% of the holder's threat until under 80%.
- **Tank buttons** are kept for P3 holds (Mutated Strength).
- **Heals are timed before his swings** (`pp.ahead`, 421), at a 40% floor: 7 of 35 pulls at 25N lost a tank from 60% or
  more within 4 s with no heal under way. Replayed, tanks his swings killed go from 12 to 5 of 64 P3s at 25N; a 30%
  floor saved fewer, 50% only added overheal. Never from a healer kiting, holding or receiving the plague, walking to an
  ooze or in a hazard.
- **Covers** (`pp.cover`): Divine Sacrifice before each eruption; in P3 from 3 stacks Divine Sacrifice and Aura Mastery
  3:1. Dealt here alone, as the shared raid cover counts every member as hit. It is dealt on the adhesive cast itself
  when a third of the raid stands on the ooze, whose first eruption then follows by about 0.4 s: dealt once the victim
  was known, 28 of 58 came bare. The cast is a channel, so it shows in the channel slot: the generic slot dealt none of 162.
- **Plague holders and slowed clouds' kiters are healed first** (`pp.healfirst`, user call), on a kiter at most half the
  other healers, 2 at most. An unslowed cloud catches its kiter anyway, so a heal there only carries it to the catch:
  Expunged Gas deaths rose 62 to 259.
- **The bots' phase never falls back**: a Mutated Plague's removal heals him over 35%, and 11 of 60 pulls stepped back
  to P2, moving the spot, the driver and the swaps.
- **Lust**: heroic at P3's start, normal once he resumes from Tear Gas, else 30 s into P3 (242).
- **Hunters keep Aspect of the Wild up**: the eruption, bloat, gas and puddles are Nature and Shadow, meeting the lower
  resistance, so the Shadow aura alone helps only the Shadow hits.

### Unbound Plague, heroic

- **A pass line in every phase** from tick 8 (238, lane may tune within 6-10), receivers healers and ranged first (VG).
  No bounce in P3, there being no pack (380).
- **Soulstones only by `Playerbots.IccPutricideSoulstone`** (VG, Wowhead, WT, for a raid that struggles): a stone spends
  a warlock's 15 min cooldown.
- **The receiver is the carrier's from the moment the pass is due**: no new place, no ooze stack. It stands and casts
  while the carrier is within 12 yd, else both walk. Left on its own duties it walked on ahead at the carrier's own
  speed: of 29 passes over 5 s (`f7be4cbe4`, `1831815cc`) 26 had it walking away 1.5 s or more or over 25 yd off. In a
  straight-line replay of 833 passes 12 yd costs 0.03 s a pass over always walking. Never toward a kiting carrier,
  his tank included.
- **A carrier that can't walk** has its receiver walk to it at any distance, and stackers keep 6 yd off a plagued ooze
  victim: the jump reaches 3 yd plus reach.

### Casts, walks and pets

- **Casts are cut** for kiters, rooted victims with a button due and dealt paladins: 13 of 64 caught kiters were
  mid-cast as the bloat landed. A slowed cloud's kiter only out of one that outlasts its gap or the way out of a blast.
- **Stack, plague and kite walks take over a booking of their own priority**, which refuses its own until it lapses
  ([pitfalls](../../engine/pitfalls.md)): the stand's walk back held 448 of 476 refused stack walks 1-3 s, the ooze
  reaching its victim in 1-4.
- **Pets are held passive from the opening** until a tank has held him 2 s, freed at 5 s: his first target was a
  warlock's Felguard in 50 of 60 pulls.

### Floor probes

Rings round the centre (4356.64, 3211.78, 389.40) from 6 to 45 yd are on the floor (navprobe `--nav 0x09`, settled z
389.39-389.45), at 50 yd the north-east and north-west corners are not, and every ray from it to 42 yd is clear. By W
the floor runs on past 42 yd: W has floor 0.5 yd all round, clear sight to both ooze spawns and his table, and normal
walks from the table (47 yd) and the drop point (63 yd). A half-yard floor map finds no cell off the floor within 20 yd
of W on the room's side of its wall line set back 0.5 yd (normal 0.7986, 0.6018). Round his table, spot 34 (4356.19,
3262.90, 389.48), the floor reaches 20 yd, in sight, from 190 to 350 degrees; it ends 2-4 yd out at the dais from 40 to
140, 6-18 yd out elsewhere. The drink stand (4356.60, 3265.74) settles at 389.397, its 54 yd path from the centre normal
and in sight; a yard nearer the table is the dais, 390.99. The lab table (GO 201584, display 9188) changes none of this.
Home and eight points 9 yd round it are probed; the hold point, places, kite routes, corners round a slime and the
dodge, stack and receiver spots are derived inside those areas, unprobed themselves.

## Cheats

Removed: `pp.nitro` (Nitro Boosts are the bot's own), `pp.oozekill` and `pp.gascloudkill` (kill order),
`pp.unboundplague` (the pass line), `pp.freeooze` (the energy duty cycle), the skull icon writes. Record-only,
`EnableICCBuffs`: `pp.heroicbuff` and `pp.spitefulfury` on every member on heroic (README).

## Known gaps

- Figures outside [Test runs](#test-runs) are unchecked against traces.
- One bot tank: a damage dealer shares one application at most, so the tank still takes two of every three (`--plague`
  peaks). On 25-man the sharer model likely passes everyone over (`pp.sharehp`), its swing figure being an estimate: no
  crushing blows, heals or avoidance.
- After a share the sharer stays braked until the tank's threat is 25% clear of it (`pp.brake`). A human holder is
  relieved on the bots' rotation but told only its buttons.
- A bot thrown by an eruption or a blast can land next to a cloud, a bomb or far from its plague receiver.
- A bloated carrier keeps the Unbound Plague: its cloud outruns any receiver, and the bloat ends within 20 s.
- A plague landing in the melee cluster can jump before its carrier steps out (the searcher's second tick at 1 s);
  `--plague` carrier branches on 25H say how often.
- In P3 puddles gather round his table; the holder backs him to each new spot at 4.5 yd/s, slower than a forward walk.
- Home lies 35 yd from where the cloud appears and 25 from the ooze's place, so a ranged bot on its far side reaches
  neither until they close in; melee and the near half start on them.
- On normal the 80% crossing has no gate (decision 316): Tear Gas stuns the adds with the raid.
- The driver drinks by his table as the first slimes are thrown: one aimed at it, or at a member late to W, lands off
  the wall. With neither within 8 yd of W the saved slime is a later pair's, wherever it lands.
- `RedirectRunning` in the shared `RaidOpener.cpp` lets a rogue out of the opener hold for a Tricks of the Trade on
  anyone: on `910f38ce5` 33 of 60 pulls had one on a damage dealer, and the hold ran late in 51.
- The gate's next experiment is the earliest the script allows (35 s, 40 at most), so a late one holds up to 5 s more.
  Damage over time, the holder, healers' wands, Starfall from past the brake's 18 yd and guardians without pet controls
  keep hitting him through the hold, mostly the holder. An add dies 7-20 s before the next cast, so a push of over about
  10 s waits for the next add's death: a leak long enough can still carry him over with an add up, as can one alive past
  its 60 s or the gate's 120.
- The P3 wait needs a living tank that held him: after a damage dealer's pickup he walks to whoever has threat.
- Covers need a paladin bot with Divine Guardian (eruptions) or Aura Mastery and its own Shadow Resistance Aura; a
  design without one skips them. The eruption's 3 s lead assumes the ooze keeps its speed.
- A heal ahead waits until he is on the tank: 21 of 259 tank changes at 25N (`910f38ce5` to `24171ceaa`) ended with the
  taker dead within 5 s, though 95 in 100 took him at 97% health or more.
- Healers keep healing a soulstoned carrier, which then may outlive the plague instead of dying.
- The imp shares no eruption; nor does a passive pet.
- An Unbound Plague carrier puts its place neighbours (4.5 yd) inside the dodge's 5 yd trigger, so they leave their
  places until it steps clear.
- The bomb blast timing is read off the DBC, unconfirmed (`--dodges` blast rows).
- A riding tank that exits picks him up only once within 30 yd of him; a dead holder in 10-man leaves him loose that
  long.
- A riding carrier finding no clear spot by its slash target still draws its receiver into a puddle. The driver's spots
  clear puddles only, not bomb gas or blasts.
- Revitalize's rank on the fork's restoration druids is unchecked in game; without it the Rejuvenation duty gives the
  abomination no energy.
- A pickup exit throws the abomination's energy away (a new one starts at 0; a spit costs 45, 12 eats). The full ride
  keeps the raid hit up through all of P1-P2.
- A released driver walks to the table from where it stands: with the 5 s drink and the drive back, a new pair lies
  uneaten for about 13-18 s.
- Humans hold no duty; carriers among them are avoided.
- Energy leaves the abomination only by a 45 energy spit, so at full energy its eats waste theirs, the core casting Eat
  Ooze all the same (`Spell::CheckItems`' full-power check covers player item casts only).
- The 25H transition cloud, hit only by the Gas Variable half until he resumes, outlives the transition: on `55efd424b`
  (30 pulls, the pre-stack by his table) none died before he resumed about 40 s after 80%, keeping a median 73% health
  (53-95); 16 died a median 52 s after spawning (42-112), the rest outlived the pull. A median 3 of the 12 living Gas
  Variable bots stood within 30 yd of it until he resumed, dealing a median 26% of its damage, most of the rest landing
  after; the first kiter ran a median 36 yd off the stack's middle, and 1-2 spits hit it in the 52 s after 80%. The
  videos': dead within about 40 s, four spits. With the pre-stack on the disc (`6bfeb8f2b`) a median 9 Gas Variable bots
  stood within 30 yd, yet it kept a median 67% as he resumed, dead before then in 3 of 29. With nobody waiting
  (`910f38ce5`) the transition's first 50 s killed 186 (259). With one spit in hand at 80% (a median 71 energy, 55-99,
  on `6a0189be0`) its re-pick about 24 s after the first bloat runs unslowed (27 of 30 on `c65fdb234`), then it re-picks
  every 6-12 s as its kiters die, and nothing refills the abomination before the puddles resume 49 s after 80%, so early
  P2 clouds chase unslowed too. The energy hold ends at 90 or its cap, and a P1 cloud spit in the push from 84% spends
  45 of it again: meeting 80% with a median 99 energy on `fecf2eaa0`, the re-pick still ran unslowed in 8 of 30.
- A bloat landing on an ooze sharer lets the eruption throw it, up to 27 yd, toward its cloud before it can leave.
- A cloud of the 35% transition still alive as he returns chases unslowed in P3: no abomination slows it. On `18506d3c4`
  and `24171ceaa` 8 of 20 such chases caught their kiter, 63 dead.
- An ooze stacker stepped off a blast or goo shares no eruption until it lands, nor does one holding short of one on its
  walk in (2 s at most). By his table the room's 42 yd keeps the step-out out of the alcove and at least the victim's
  yards past 42 off it, about 10 at the table.
- A place's reach is judged only while its aim stands still: a healer keeps its place while the player he hits walks, a
  ranged bot while its ooze chases a victim.
- A bot whose straight walk to W passes inside his clearance, or with the leader out of the lab, takes no opening stand;
  the readiness gate does not delay DC's engage, so a raid not ready at it runs to W at the pull.
- On normal, Tear Gas stuns the rider at 35%, so what it hasn't eaten of the saved slime since 37% stays.

## Test runs

Scenario `icc-putricide` ([raid test runs](../../systems/raid-test-runs.md)): Festergut and Rotface set done and
despawned (a pull of theirs sends him to watch), his state back to not started so he resets attackable; the raid drops
in his lab at (4356.6, 3185, 389.4) and DC engages him on the main tank. Zone buff off, but at 30% on heroic from
`72e8bfe59`, the runner putting it on every member and pet. Two tanks and five healers at 25, two and two at 10; 25N and
25H first, the 10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design are clean:
a kill with at most 5 deaths; and every `--guide` line passes in every pull it applies to.

Kills of 30 pulls a size, or the best health on a build without one; the window reports hold the rest. 25H runs with the
30% zone buff from `72e8bfe59` on.

| Build | What it brought | 25N | 25H |
|---|---|---|---|
| `f1cd37a61` | the video guide's tactics, five healers | 8 | 79% |
| `f094c7a60` | covers, wall tanking, him as a kite hazard | 0 | 80% |
| `5d8570dba` | kite legs wading puddles and gas | 11% | 78% |
| `347e9b710` | a tank's exit waiting for a rise | 3.6% | 79% |
| `ab30657c7` | every bloated kiter healed first | 27% | 79% |
| `eb505e4c1` | heal first only on slowed kiters, no Ice Block | 5.2% | 79% |
| `72e8bfe59` | slowed kiters held near their healers | 0.5% | 20% |
| `50b75b0cb` | two healers off the stacks, the phase never falling back | 18% | 12% |
| `bb27ea40b` | the animated guide: slime pairs held 35 s | 72% | 78% |
| `7f46b4b07` | each puddle eaten as it lands (252) | 2 | 30% |
| `8a026e2a0` | the P3 off-tank kept in taunt range | 8 | 1.7% |
| `ba5375e96` | 37% gate at every size, no spit from 82% | 11 | 39% |
| `9423e1ad5` | that spit saving backed out | 15 | 12% |
| `6a0189be0` | P3 spots read 15 s ahead | 8 | 26% |
| `67d59dd12` | 90 energy before 80%, the holder backing up | 17 | 2 |
| `fecf2eaa0` | the heroic gate from 84% | 18 | 1 |
| `9afb6ab40` | no transition ooze spit until he is back | 18 | 3 |
| `55efd424b` | the gate from 39%, stackers out of blasts | 15 | 2 |
| `6bfeb8f2b` | one saved puddle, the gate from 37% | 20 | 1 |
| `0da797d16` | 83% on heroic, boosts within 8 yd | 22 | 2 |
| `910f38ce5` | places instead of slots, no waiting stack | 26 | 8 |
| `18506d3c4` | the wall opening, one wall slime, planned kites | 26 | 10 |
| `7a4835dc6` | home in the transitions, fewer walks (422), heals before P3 swings | - | 25 |
| `f7be4cbe4` | places up to 36 yd from him, hunters 41 | - | 28 |
| `1831815cc` | damage dealers hit on stand walks, melee stop close behind him | 30 | 27 |

Roster design B trails A and C on its gear: he lost 0.198% a second in P1 against 0.232 and 0.224 with add lives alike,
and its P3 tanks took 13.7-16.6k a second holding against 10.0-14.2k. Healers lack healing a second, not mana or heal
choice: they never fell under 20% mana alive. The ooze erupts a median 2 s after its adhesive lands, and its next
adhesive lands 4 s after the eruption.

`18506d3c4` (decisions 374-380: the wall opening, one wall slime kept, the hold by the ooze's spawn, the planned kite,
the way round a slime, phase 3 without a stack) killed 26 of 30 25N, 25 clean (A 8, B 8, C 9), median kill 7:45, its
wipes A 7.3% and 11.5%, B 5.7% and 11.4%, all in phase 3; 25H killed 10, 8 clean (A 2, B 3, C 3), median kill 7:46,
closest wipes A 2.3%, B 7.9%, C 27.8%, 11 wiping at 31-34% and 3 at 72-79%. Deaths, 25N: his melee 62, Mutated Slime 51
(all phase 3), Mutated Plague 18; 25H: Expunged Gas 256 (14 pulls), his melee 100, Eruption 93, Mutated Plague 66 (5),
Slime Puddle 44 (43 in phase 3), Transformation 36, Bloat 19, Unbound Plague 14. 25H caught 17 of 256 chases, 13 of them
slowed ones in the heroic transitions. Every pull stood on W at the pull and kept its wall slime to 35%; damage dealers'
first damage came inside 4.5 s in 53 of 60. A phase 3 pocket between grown slimes held bots turning back and forth in
all four 25N wipes. His first target was a healer or ranged bot for 0.2-2 s in 14 pulls, 52 yd off, and he hit none: a
tank had him first each time.

`24171ceaa` (decision 414's kiter rule, poor routes planned again, bots leaving floor the slimes close, no Killing Spree
on a kiter, no gate hold within 1% of a crossing; 23 valid pulls at 25H and 5 at 25N, the rest lost to server freezes)
killed 9 25H, 7 clean, median kill 7:27, closest wipes 0.2% and 1.2%, and 4 of 5 25N, all clean, median 7:55. Deaths,
25H: Expunged Gas, Mutated Plague and his melee 95 each, Eruption 87, Transformation 20, Slime Puddle 19, Malleable Goo
18, Unbound Plague 9; 25N: his melee 31, Malleable Goo 3. The 14 25H wipes by first cause: an experiment's add up as he
crossed 7, a caught cloud 2, a tank dead as he returned at 35% 2, phase 3 too slow 2, an ooze living 60 s at 35% 1. 10
of 205 25H chases were caught above 2 stacks, 3 of them slowed ones in the transitions. Casters and healers moved 25%
(25H) and 16% (25N) of P1-P2, 120 and 76 yd a minute.

`f7be4cbe4` killed 28 of 30 at 25H, all clean (A 10, B 9, C 9), median 6:57, 6:57 and 6:16; walking costs 14-15% of the
raid's damage, up to 54-63 s of a kill.

`1831815cc` killed 30 of 30 at 25N, all clean, median 6:36, and 27 at 25H, all clean (A 10, B 7, C 10), median 6:17, 6:22
and 6:16; walking costs 12-13%, up to 46-49 s of a kill. Damage dealers cast 0.60 (melee) and 0.31 (ranged) times a second
on a stand walk, 0.08 and 0.01 before; melee stepped away from him 85 s a pull, 143 before. B's three 25H wipes start
with an Expunged Gas, 55 deaths: a hunter thrown by an eruption into an unslowed cloud, a healer thrown toward its cloud
by a gas bomb it stood casting beside, a tank bloated 17 yd from the cloud. Fatal catches were 3 of 71 chases in B and 0
of 123 in A and C, on `f7be4cbe4` 1 of 69 and 1 of 127: too few to tell B apart. Unbound Plague killed 9 (1 on
`f7be4cbe4`), mostly carriers trailing a receiver that walked on.

**Open**, by pulls missed of 30 on `1831815cc` at 25H:

1. Expunged Gas, all 3 wipes; Unbound Plague 9 deaths; Ooze Eruption 11 with the raid up, most on a melee victim.
2. 422.6 he stays until forced 20, 361 casters and healers still 17, 422.3 ooze hits well shared 16, 341 hit him to 83%
   12 of 28, 414 kiter off the ooze group 12, 344 Rejuvenation and 362 ranged in reach of oozes 10 each, 240 Blink 9 of
   28, 378 kiters keep their way and 364 first damage 8 each, the rest 0-5.

**Next pulls should show** (`--window`, 30 at 25H): plague passes over 5 s at most 6 (20 of 389), Unbound Plague deaths at
most 2 (9), a gas blast on a kiter at most 1 (2 of 194 chases), kills 28 or more. Back out the receiver's walk over 5
plague deaths, at 20 slow passes, or with over 34% of eruptions on 9 or fewer (29%); the kiter's early leave over 6
fatal catches (3).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `pp.phase` | per bot | `1`, `2`, `3` from his health, never falling back; traces up to `72e8bfe59` step back to `2` when a Mutated Plague heal lifts him over 35% |
| `pp.target` | per bot | `skull`, `ooze`, `cloud`, `boss`, `brake`, `variable ooze`/`cloud`/`boss` |
| `pp.spot` | raid | The boss spot: `36` the wall, `35` the hold point, 1-34 the table spots (34 his table); P1-P2 on 1-33 through `910f38ce5` |
| `pp.wall` | raid | `1` from the pull until the first slime lands |
| `pp.hold` | raid | The hold point, `x,y` |
| `pp.stand` | per bot | The stand held: `tank`, `stay`, `reach`, `melee`, `place`, `round`, `opening`, `wall`, `none` |
| `pp.gate` | raid | From 37% and, on heroic, 84% (39% from `55efd424b` through `31f80dc48`; 82% through `67d59dd12`; heroic only through `8a026e2a0`): `0` off, `1` an add alive, `2` an experiment landing or due, `3` push, `4` heroic P1 with a ridden abomination under 90 energy (none through `6a0189be0`), `5` open, heroic P1 above 83% with no add up (none through `9aed8c1b4`) |
| `pp.place` | per bot | Each new place: `<rule> <yd> #<n>`, the rule broken (`room`, `closing`, `reach`, `home` in its stead in a heroic transition, `puddle`, `gas`, `blast`, `goo`, `spread`; through `24171ceaa` never `home`), the walk to the new one, its picks this pull |
| `pp.wade` | per bot | `1` crossing slime in one go with no dry way round, `0` out |
| `pp.petsfree` | raid | `1` once a tank held him 2 s, or 5 s after his engage |
| `pp.petbuffs` | pet owner | `held` (positive autocasts off) or `free` |
| `pp.openlead`, `pp.openheld` | raid | Ms the opening places had been ready at the engage (`0` never), and their last wait: `0` none, `1` a dead member, `2` a fresh login, `3` a paladin's blessing (`910f38ce5` only), `4` a ritual portal, `5` never checked |
| `pp.stack` | per bot | The rooted victim it is called to share with, `none`; through `24171ceaa` every ranged, healer and free tank; `pre` the heroic pre-stack through `910f38ce5` |
| `pp.stay` | per bot | The ooze whose victim it last stood on or was, held until it dies; healers and ranged keep a place instead; `0` released |
| `pp.slotheal` | per healer | `1` while one of the two kept off every ooze stack; `0` released |
| `pp.kite` | kiter | `hold`, `route` (planned, its smallest gap 16+ yd), `thin` (under 16), `none` (no leg), `locked`; through `910f38ce5` the leg's branch: `reach` (slowed cloud), `away`, `wall`, `puddle`, `wade`, `back`, `cross` |
| `pp.driver` | raid | The driver's guid, `0` none |
| `pp.abom` | driver | `drink`, `spit <unit>`, `close <cloud>` (driving into spit range), `eat <puddle>`, `trim <puddle>` (the saved puddle down to its leftover; heroic P1 only through `910f38ce5`; through `fffd5c2d1` the newest pair), `slash <unit>`, `exit`, `leave` (out of a puddle, nothing to hit), `none` |
| `pp.reserve` | raid | The saved wall slime, `0` none; through `910f38ce5` each pair's second on heroic from the 84% gate |
| `pp.swap` | per tank, sharer, guard | `take`, `share`, `back`, `pickup`, `none` |
| `pp.sharehp` | would-be sharer | Health % its model keeps after one application, in 5s; under 25 passed over |
| `pp.sharedefensive` | sharer | The button it raises before taking him |
| `pp.brake` | per bot | Held past 90% of the holder's or waiter's threat, or by the gate |
| `pp.waiter` | raid | The tank waiting for him in P3, `0` none |
| `pp.plague` | per bot | Carrier `hold`, `clear`, `pass`, `stoned`, `bounce` (heroic P3 through `910f38ce5`); receiver `receive` while walking in; `none` |
| `pp.receiver` | carrier → bot | Heroic: the bot it walks onto, or that walks onto it; `0` released |
| `pp.stoner` | carrier → bot | Heroic, under the setting: the warlock due to soulstone it; `0` released |
| `pp.cover` | paladin | The cover dealt: `1` Aura Mastery, `2` Divine Sacrifice; `0` released |
| `pp.healfirst` | healer | The plague holder or slowed cloud's kiter it heals first, `0` none |
| `pp.ahead` | healer | P3: `cast <tank> by <him> size N left P` as a heal ahead starts, then `through`, `let go` or `broken` |
| `pp.spike` | healer | P3: `<tank> with <spell> in <ms> short <health>`: a heal against a swing that would kill |
| `pp.rejuv` | raid | The druid keeping Rejuvenation on the abomination, `0` none |
| `pp.circle` | warlock | `1` while its Demonic Circle stands, `0` none |
| `pp.pet` | hunter, warlock | The chasing ooze its pet is sent on, `0` none |
| `pp.dodge` | per bot | `<hazard> <branch> <yards>`, the branch `stand` straight on to its held stand; `hold`, `<hazard> none`, `<hazard> locked`, `pinned` |
| `pp.defensive` | per tank | The ladder's pick, `idle` outside a window |
| `pp.humancall` | per sender | The button or taunt a human tank was told to press |

`tools/botobs/bosses/professor_putricide.py --help` says what each flag prints; its banner names declared keys the pull
never wrote. `--guide` holds each tactic and plan decision against its threshold, and `--window <report>...` pools its
fails over a window report's pulls, with lines of its own on what dealers do on a stand walk, the plague passes and
blasts on kiters. `--puddles` estimates sizes from the growth and the eats, as a trace carries none.
