# Professor Putricide

Boss id 6, slug `professor-putricide`, prefix `pp.`. Code: stem `Putricide` (`src/Ai/Raid/ICC/Putricide/`);
nodes `icc putricide` dodge, feign, victim blink, hand, pain suppression, swap, cover, soulstone, tank
defensive, kite, plague, stack, abomination, brake, target, holder heal, stand, opening, pet hold; multiplier
`icc putricide brake`; setting `Playerbots.IccPutricideSoulstone` (default 0). Raid conventions:
[README.md](README.md). Core: `boss_professor_putricide.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps the base id through `GetSpellIdForDifficulty`. Every
area is a creature's, or a player's on players: centre to centre.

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

His combat reach is 7.8 (9 transformed): melee range 10.6/11.8 yd, a hunter's minimum range 15.6/16.8. Ooze
Tank Protection 71770 protects whoever he hits from both adds' picks. He obeys taunt diminishing returns
(`flags_extra` 0x80000). `CanAIAttack` takes only targets within 80 yd of (4356, 3211), z 388-410, y above
3157.1. The bots' phase comes from his health rather than `_phase`, which flips a tick or a cast later, and
never falls back: a Mutated Plague's removal heals him back over 35%. He turns passive only on the first
damage past 80% or 35%, so a scan can read the new phase while he still fights.

Before the first pair lands nothing hits the raid as a whole: he has no cleave, the first plague comes at
20 s, the first experiment at 30-35, goo and bombs in P2, the abomination's raid hit once ridden (about
0:17).

Health in our traces (`unit` rows' `mhp`): him 54.39M (25N) and 65.26M (25H), the template's ×1.3; each add
2.11M and 2.64M, the template's ×1.337. The 25H videos' adds had 2.32M (A) and 1.98M (B), him 52.7M and
50.2M, so ours carry 1.14-1.34× their add health and 1.24-1.30× his: scale their kill times by that before
comparing.

A pet in an eruption counts in its split and takes a tenth of its share (Avoidance 32233/65220); traces
imply 1-13 non-player sharers already (25H: 21 players hit, 32-34 units). Blink 1953 and Demonic Circle:
Teleport 48020 move a rooted caster with the adhesive still on: its mechanic-0 root survives Blink's
stun-and-root immunity (aura 77 purges by mechanic, `SpellInfo.cpp:1940`), `Spell::CheckCast` tests a root
only for charge, leap back and jumps (:6460, :6863, :6876), and 48020 moves in its aura handler
(`spell_warlock.cpp:929`). The adhesive's target is picked as its cast ends, so nothing can move early.

## Duties

- **Boss spot** (`pp.spot`; the room's centre is the Tear Gas stalker, 4356.64, 3211.78, 389.40), in turn:
  - `36`, the **wall** (`pp.wall`, decision 374), from the pull to the first scan with a slime down, 16 s at
    most: W (4399.0, 3231.5, 389.46), the wall 0.5-1 yd off it at 0-45 degrees (east 0), 31 yd from where the
    green ooze appears. Every duty bot but the driver stands on it, parked at 0.3 yd (out again past 1): a
    held stand, so Disengage, Blink, `flee` and the place rule are off. The first pair ends it: about one tick
    of each slime (25H 14k, 25N 11k) on the way out to the places.
  - `35`, the **hold point** (`pp.hold`, decisions 376, 422), until he is at his table in P3: 3.5 yd off the
    saved slime's edge toward where the green ooze appears, 10 yd from there at most, or right there. Aimed
    so as it is first taken and, once 4 yd off, while he is passive; else he stays until it is fouled: a
    slime within 0.5 yd, a bomb within 9, closing ground (Round a slime) or no clear line, a bearing with the
    tank's point clear and one for the melee opposite, up to 67.5 degrees round. Then it moves to the nearest
    clear ground not shut in (2 yd more margin; 2 yd rings to 30 yd, 24 bearings, nearest the ooze's place on
    a tie).
  - `1`-`34`, the table spots, in P3 once he casts Guzzle Potions or fights again (3 s past 35%, as he turns
    passive only one hit after crossing): 1 the centre, 2-9 at 8 yd
    from 0 degrees, 10-17 at 16 yd from 22.5, each in steps of 45 (counterclockwise), 18-33 the wall ring at
    31 yd from 0 degrees in steps of 22.5, 34 his table (4356.19, 3262.90). It opens on 34 and stays on a
    spot until forced off it (decisions 306, 422): a slime within 2.5 yd, a bomb within 9, or no clear line
    2 yd ahead of the slimes (on 34 the drink stand or every melee point), read off where he stands once
    within 5 yd of the spot. The next is the clear one nearest it (no bomb within 9, no puddle within 11 yd,
    5 while someone drives, a yard more to move there), on a 0.5 yd tie the one farther from every puddle and
    bomb, never back. With none clear, it takes the spot the puddles leave widest, once that beats its own by
    2 yd.
- **Holder**: the bot tank he hits stands past the spot on the line from him to it, re-aimed until he is
  within 2 yd of the hold point (10 of a table spot), 1.5 yd inside his melee range, so he stops on it.
  There it stands on its own side of him (again dragging past 5 yd), re-aimed once 2 yd off that range or
  fouled: the bearing nearest its own (22.5 degree steps) clear of puddles by half a yard past their growth
  and of bombs' blasts, with the ground opposite clear for the melee, else clear for itself. Each melee
  damage dealer on him keeps its own point (decision 422): where it stands while within a yard past that
  range, 85 degrees of straight behind him and a yard clear of a puddle's growth; else the nearest such
  point within 75 degrees, then 90, one 2 yd clearer first. With a damage dealer holding him, any side will
  do. Melee and free tanks on nothing while he is passive: on normal at the hold point while an add lives; on
  heroic within 5 yd of where the ooze appears (the hold point once a slime covers that) for the first 10 s
  after a crossing, and at 80% again once both adds are dead until he is back in melee, else where they
  stand. In P3 a walk to the stand with him over 90 degrees off its heading goes backwards, facing him, at
  run-back speed (4.5 yd/s, against 7). On 34 the stand is the drink stand (4356.60, 3265.74). In P3 while he
  is passive or hits nobody, the tank that last held him, human or bot, waits (`pp.waiter`) once he is at his
  table: a bot one takes that stand, out of the stack duty.
- **Places** (`pp.place`, decisions 361, 362, 380, 422), in every phase: each caster and healer bot with no
  other duty and no ooze rooting it keeps a place, wherever it stands after a dodge, a throw or a stack, while
  it holds: on the floor (42 yd of the centre, or by W up to 0.5 yd off the wall line: `OnPpFloor`); in reach
  of its aim, judged only while the aim stands still: a ranged bot's kill pick among live oozes (none under Gas
  Variable), else him, within 30 yd (a hunter 35, and 8+ yd off an add or 5 past his melee range); a healer's,
  the player he hits, within 34.5 yd; for both, his spot and the tank's stand while a bot tank drags him, the
  hold point while he is passive, then his table. A heroic transition has one aim instead, **home**, (4364.6,
  3225.6): within 14 yd of it, picked within 9 (13 when full, at last unspaced), at 35% for healers until he
  drinks, for ranged until both adds are dead as well. Also off closing ground (Round a slime); clear of growing
  puddles (plus a yard of growth), bomb gas, armed blasts and landing goo by 0.75 yd; on heroic, with an
  Unbound Plague carrier within 10 yd, 4.5 yd off every bot standing still or holding a place, a place
  yielding only to a lower guid's. Broken, it walks to the nearest point that holds all of them, a bot shut in
  taking one across the slime only with none inside (rings round it 1.5 yd apart to 50 yd, 24 bearings,
  nearest its aim on a tie, one behind a slime or bomb counted 10 yd farther), picked stricter: 3 yd inside
  reach, a yard past a hunter's floor or inside the floor's edge, 1.75 yd off hazards, puddles 2 yd ahead (the
  saved one 6), every bomb's blast, on heroic 5 yd apart, else unspaced; none found, it stands and retries
  each second. Only a picked place is walked to. An ooze stack comes first. Spells and reach movers are held
  while a place holds.
- **Opening** (`icc putricide opening`, decisions 364, 374): between pulls, with him idle in his lab, every
  member alive and past the post-login buff grace, and no Ritual of Souls portal standing (10 s at most),
  each duty bot walks onto W, cutting a channel to go, while the leader is in the lab, it is no tank with
  him as its target, and its straight walk there keeps clear of him: his aggro range plus his combat
  distance plus 5 yd, for a bot with a pet that pet's aggro range plus its reach plus its follow distance
  plus 1. Held there (`icc putricide opening hold`), a bot keeps only that walk, attack and heal reach, the
  circle walk and resurrection; once ready, Ritual of Souls is held. The wall stand takes over at the pull.
  `pp.openlead`, `pp.openheld` record it.
- **Kite** (`pp.kite`, decisions 378, 414): the bloated bot plans its whole route for the bloat's time left (12
  legs of 8 yd at most, 16 headings, the 24 best kept a leg), simulating its cloud's pursuit at its pace: slowed
  while Regurgitated Ooze covers the chase, or from the landing of a spit in flight (whoever drives); its own
  pace drops to 7 yd/s as a speed boost ends. A route is scored by its smallest gap to the cloud (caught under
  12 yd, the later the better; thin under 16; better up to 24), the time in slimes (growing), bomb gas, blasts
  and goo as they land, the time within 15 yd of another rooted ooze victim, in heroic transitions too, and
  legs heading within 60 degrees of a cloud under 30 yd off; turning, and the yards past heal distance less 8 of
  its second-nearest healer, only break ties. It keeps its route until a new hazard or a gap 2 yd smaller spoils
  it, a new one preferring its heading; at most every 400 ms it re-plans while it stands, and while its route
  runs under 16 yd, taking a clearly safer one. Only a slowed cloud's kiter stands
  (`hold`, free to cast: any other's casts are cut), through 1 s or its cast plus 0.5 s with a clean route left
  after, from a 24 yd gap down to 16, and only with those healers in reach or no nearer on its route. It walks
  forced, taking over its own dodge and cutting a cast to move. Once its cloud comes within 12 yd (centre
  distance less the cloud's combat reach, decision 343) it uses Nitro Boosts, else a rogue's Sprint or a cat's
  Dash; the class `sprint` and `dash` nodes are blocked while live, and `ice block` for it: Ice Block roots it,
  and the cloud's touch sets off Expunged Gas through the immunity. `killing spree` is blocked for it and for
  everyone while a cloud picks: each hop drags the rogue back for 2 s.
- **Round a slime** (`PutricideRound.cpp`, decision 379): a stand or plague walk whose line crosses a puddle
  (a yard of growth and 1.2 yd clear), bomb gas or an armed blast goes to the first corner of the shortest
  way round (12 points a hazard), in one move. A melee bot or free tank whose target stands by or behind a
  slime takes a `round` stand: the nearest clear point in reach of it (off the `OnPpFloor` floor only for a
  target off it, as at his table, and no farther from the centre than it), else the clear slime edge nearest
  it. A dodge whose held stand lies straight out of every hazard within 4 yd walks on to it (`stand`)
  instead of back. Every 0.5 s a 1.5 yd grid maps the dry floor (`UpdatePpFloor`): the part he is held on, or
  the largest once his is under half of it, is open; ground cut off from it is shut, ground a yard more
  of growth on each side would cut off is closing, and a stand there moves out while the way is dry. A bot
  with no dry way to its stand wades across at the least slime in one go, its dodge blind to puddles
  (`pp.wade`), 4 s of slime at most and only with 35% health plus 15% a second (85% at most), never through
  bomb gas or an armed blast; else it stands and casts. The holder, a plague carrier and a `reach` tank never
  wait.
- **Ooze stack** (`pp.stack`, `pp.stay`): 12 share an eruption (decision 422). As the adhesive lands, each
  living player within 9 yd of the victim and of the point 5 yd from it toward the ooze counts (no rider, no
  cloud's kiter; from 4.5 yd out with an Unbound Plague carrier); then the nearest ranged, healers and tanks
  holding nothing who can run there in the ooze's time (its walk to 5 yd plus its 1 s search) are called up to
  12, kept until it picks again. A called bot stands still in that zone, out of bomb gas, armed blasts,
  landing goo and slimes; one outside walks to 8 yd inside it on its way to 1.5 yd off the rooted victim
  toward his table (4356.19, 3262.90). Dodges skip the called, so that point steers clear itself (decisions
  38, 318): with bomb gas, an armed blast, goo landing within 2 s, any bomb's 10 yd blast or goo in flight
  within a yard of it, or a puddle on it, they take the ring point nearest it (1.5, 2.75 or 4 yd off the
  victim, 16 bearings, in the room) clear of all those and puddles; else that point if only blasts and goo
  still to come cover it; else the nearest ring point clear of gas, armed blasts, landing goo and puddles;
  else, with an armed blast or landing goo within a yard of every ring point outside a puddle (and of one at
  least), they step out until it lands: their own spot, else the nearest on 2 yd rings round them (16
  bearings, nearest the victim on a tie) in the room and within 30 yd of the victim, a yard clear of gas,
  armed blasts and landing goo and out of puddles, also of goo in flight where such a spot exists; else the
  nearest ring point clear of gas and puddles; else that point. With no ring point in the room (the victim
  past about 46 yd, by his table), they step out the same way while an armed blast, landing goo or goo in
  flight lies within a yard of that point. Bound for a point clear of armed blasts and landing goo, a stacker
  within a yard of one first walks to the nearest spot a yard clear (2 yd rings up to 30 yd, nearest the point
  on a tie); one whose straight walk crosses one holds where it stands, free to cast, until it clears. 6 yd
  off the victim on the ooze's side, hazards ignored, when it carries Unbound Plague. Carriers, the driver,
  the waiter, the kiter, a priest's Spirit of Redemption and the two slot healers don't: the healer bots with
  the lowest guids that are none of those nor an ooze's victim, kept while they stay so (`pp.slotheal`; at 10
  both healers). The eruption stops a walker where it is; healers and ranged keep that place (Places), free
  tanks and a rooted victim stay (dodges aside) until that ooze dies or they take another duty. No transition
  stacks before an ooze has a victim (decisions 365, 377).
- **Abomination** (`pp.driver`, `pp.abom`): all of P1-P2, one bot not holding him, once a tank holds him: the
  assist tank, any free tank, else a damage dealer (melee first, since Mutated Slash replaces their swings,
  Death Knights and paladins last of them, their taunt kept to pick him up if the holder dies; then ranged),
  never a healer; a bot already riding keeps it. It walks to (4356.60, 3265.74), below the table, and uses it:
  the drink's 5 s aura (70308) summons the abomination as it fades, and another drink would only restart it.
  The walk cuts any cast blocking it: through `c65fdb234` Ritual of Souls clickers channelled into the pull
  (30 s on `6fc91c3e1`, 3 of 60 pulls wiped early by the late ride). Only his fighting again in P3 despawns
  the abomination, so on heroic the rider eats and spits through the whole 35% transition; on normal Tear Gas
  stuns it. Only that walk and the drive move the driver; it attacks only through the abomination or, still on
  foot, with a pickup taunt, and a plague it carries on foot is passed first. Riding, it never shows as
  moving, so its walk is read off the abomination. While he is off every tank and no other tank stands on
  foot, a riding tank exits (`exit`), unless a tank died under 3 s ago with a self-resurrection or
  resurrection pending, and a tank driver on foot is dropped. Otherwise riding: Regurgitated Ooze (on a unit
  within 45 yd and in sight) with 45 energy on a cloud not slowed that chases a victim above 2 stacks and is
  free of Tear Gas 71618, driving at such a cloud while it is farther or out of sight (`close`); on an ooze
  only from 90 or with no spit held, and on heroic never in P1, while the gate is on, or from 80% until, past
  the transition, he has his victim in melee reach or turned aggressive 10 s ago (his hook reads his health
  before each hit, so he turns passive one hit after crossing 80%: phase 2 alone already holds it; he turns
  aggressive 0.5-6 s before his first swing, walking back); else, unless its Unbound Plague pass is due, it
  eats: its meal until gone, then the smallest, the one nearest the spot breaking a tie (in P3 first those
  within 20 yd of his table), each whole and at any energy, and last the saved one (`pp.reserve`, decision
  375). That is, of the first pair, the one farther from the centre if within 8 yd of W, else a later pair's,
  20+ yd off his table (settled 1.5 s after the pair lands), kept through P1-P2: eaten from 7.5 yd down to
  about 5 (`trim`) and whole in P3, on normal from the 37% gate, all at any energy (decision 422). Mutated
  Slash and its swing hit its kill pick, the ooze, the cloud or him (neither on him while the gate holds),
  whenever in melee reach, eating or not; eating with that one out of reach, any ooze, cloud or him in reach;
  with nothing to eat or hit it leaves any puddle it stands in (`leave`). A puddle hits by centre distance, so
  the driver keeps out of every puddle but its meal, grown by 1 yd: it stays put where clear, else drives to
  the nearest spot clear by 1 yd more on rings 2 yd apart (16 bearings), on the floor: 1.5 yd inside the
  meal's edge, 13 yd from its centre at most (Eat Ooze reaches 15) and nearer that than any other's, the one
  nearest its slash target when that lies within the target's melee reach less 1 yd; slashing alone, within
  that reach, else 16 yd of it (nearest the target); within 16 yd to leave. With no spot clear to eat (an
  overlapping pair) it takes, on those rings within the edge less 1.5 yd, the point farthest out of the other
  puddles that still eats the meal, staying put where it stands already clear of them or within 1 yd of that
  point's clearance; with none clear to slash from it slashes from melee reach, puddles or not. It holds a
  spit with 45 energy until some cloud lives and every live one is covered: slowed for as long as its victim's
  bloat stays above 2 stacks at 2 s a stack, 16 s for a cloud re-picking. A refused vehicle cast answers true,
  so the energy is the receipt for the cooldown stamp: the longer of 1 s and a spit's flight (its distance, at
  least 5 yd, at 20 yd/s, plus 0.5 s).
- **Swap** (`pp.swap`, `icc putricide swap` above the movers): a tank picks him up off anyone else at any
  phase; with no tank alive a bot Death Knight or paladin damage dealer does (the driver last, then Death
  Knights, then the healthiest) and keeps him. In P3 a hold ends after 2 applications, or at 3 stacks
  once it has taken one while his taunt DR is under level 3; then a sharer, else 1.2 s before the next
  application the tank with the fewest stacks below the holder's, taunts. A sharer is a bot Death
  Knight or Retribution paladin damage dealer at 80% health or more, with at most 1 stack and fewer than
  every tank, that is under Hand of Protection, has a hand coming, or keeps 25% (`pp.sharehp`) through two
  of his swings at his current damage, after its armor, damage taken auras and its ready button's cut. The
  hand (`icc putricide hand`) comes from a paladin bot not holding him, within 30 yd and in sight of the
  sharer, with it ready and the sharer free of Forbearance and the Avenging Wrath marker (61987), either of
  which fails the hand's cast: others before the sharer, non-tanks first, then
  the nearest. A sharer with a hand coming taunts only once it is on, with no button; otherwise it raises
  the button from 2.5 s (`pp.sharedefensive`) and taunts within 1.2 s of the application; without the
  button up by then it must survive bare or drops out to the tank. With no hand on or coming, the nearest
  priest bot not holding him, within 40 yd and in sight of the sharer, with Pain Suppression ready, casts it
  on the sharer from 2.5 s (`icc putricide pain suppression`); like the button's, its cut counts toward the
  25% until 1.2 s before the application, then only once on. A
  handed taunter stays his victim for its taunt (`ThreatManager` suppresses an immune victim only when it
  isn't taunting), its swings land nothing, and the 10 s cast still lands. A tank takes him back once the
  stack lands, inside the sharer's 3 s taunt aura: the latest taunt wins. Never at the immune level of taunt
  DR or while a taunt aura from anyone he isn't hitting is on him. Generic taunts are blocked, and Death Grip,
  which would drag the ooze or the cloud off its scripted path. In P3, while he isn't passive, a bot tank
  neither holding nor waiting for him that is 24+ yd off him walks to the point nearest it on a 13 yd ring
  round him (16 bearings, on the floor, 2.5 yd clear of its dodge hazards) until within 16 yd, staying in
  taunt range (30 yd). On the way it wades slime puddles, dodging only the other hazards.
- **Brake** (`pp.brake`): while live, any bot but a healer, the holder and a rider, past 90% of the
  holder's threat (the waiter's while he hits nobody) until under 80%, or while the gate holds, holds
  damage on him and area spells within 18 yd. Its resolver hands it nothing on him; pickers, follow and
  random moves are blocked; a bear stays a bear. While the gate holds, its pets and guardians with pet
  controls on him are sent to its pick, else stopped.
- **Gate** (`pp.gate`): from his 37% in P2 and, on heroic, his 84% in P1, not passive: on heroic in P1
  above 83% `5`, open, while no ooze or cloud lives (decision 341): damage dealers and the driver's
  slash stay on him. Else he crosses only with every experiment's add dead (decision 422): `1` while an ooze
  or cloud lives, each for 60 s at most, `2` while an Unstable Experiment cast (read off his current spell) is
  under 8.5 s old or the next is due before a push would end, unless it is 10 s overdue, else on heroic in P1
  `4` while a ridden abomination has under 90 energy, 45 s at most, else `3`, push. The push's length is the
  time to 80% or 35%, 30 s at most, at the rate he lost health over the last 20 s the raid was on him (no add
  up, no hold, not passive; 5 s of it at least; decision 360), 10 s without that rate; 2 s are added to begin
  one, 1.5 s taken off to go on, and within 0.6% only an add or a cast stops it. 120 s after the gate began,
  `5` included, only a cast under 8.5 s old still holds. The next is due 30 s after his engage, else 35 s
  after the last cast, plus 24 s (heroic 49) when a transition came after it. While it holds the raid kills
  the add, the holder keeps him and the abomination eats and slows clouds.
- **Unbound Plague** (`pp.plague`, `pp.receiver`), alike in every phase (decision 380): a bot carrier keeps
  everyone 4.5 yd off, stepping clear when crowded. From its 6th tick a receiver is elected (a bot without
  Plague Sickness, bounce protection, the plague, a vehicle or an add on it, not his victim; healers and
  ranged, then melee, tanks; nearest); from tick 8, or under 50%, with its searcher ticked twice and 3 s left,
  it walks onto the receiver. A carrier that can't walk (his holder, which keeps dragging him, the rooted ooze
  victim, a rider) has its receiver walk onto it (`receive`) instead. Others dodge a carrier but their own's
  receiver. With the setting on, a carrier that is no tank, holder, Mutated Plague holder, driver, rider,
  waiter or ooze victim gets a soulstone from the nearest warlock bot within 28 yd and in sight with one off
  cooldown (`pp.stoner`, `icc putricide soulstone`); stoned, it gets no receiver and only keeps clear
  (`stoned`) until the plague ends or kills it, then resurrects. Without a stone the pass line runs.
- **Covers** (`pp.cover`, `icc putricide cover` above the tank defensives): one paladin bot dealt at a
  time, until its spell goes on cooldown. Divine Sacrifice for an ooze due at its living victim within 3 s
  (its distance over its own speed), or casting its adhesive (a channel, in the ooze's channel slot) with
  a third of the living raid within 15 yd of it (due as the cast ends, as its first eruption follows the
  landing by about 0.4 s), unless a running
  Divine Guardian lasts 1 s past that (the eruption's search; Aura Mastery doesn't count, the Nature and
  Shadow eruption meets the lower resistance): the nearest paladin within 26 yd of the victim, else the
  casting ooze, with Divine Guardian and 50% health. In P3 from 3 Mutated Plague
  stacks with no cover running, three Divine Sacrifices then one Aura Mastery, from a paladin holding its
  own Shadow Resistance Aura, else the other kind. The class nodes `aura mastery` and `divine sacrifice`
  are blocked while live; the ICC resist aura gives Shadow to a paladin with Aura Mastery, and a hunter
  keeps Aspect of the Wild up for Nature.
- **Heal first** (`pp.healfirst`, `icc putricide holder heal` above the class heals): a healer bot not
  kiting or riding heals the lowest of the Mutated Plague holders under medium health and the kiters of
  clouds carrying Regurgitated Ooze below full health (a heal on a full target is cut while it casts)
  within heal distance and in sight, while fewer than 2 other direct heals are being cast on it; on a
  kiter, fewer than half the living healers but the kiter (rounded down, at most 2).
- **Heals ahead** (`pp.ahead`, `pp.spike`; `PutricidePredict.cpp`, rows above heal first and the stand walk,
  decision 421): in P3, him not passive, the shared [predictive tank
  healing](../README.md#predictive-tank-healing-raidpredictivehealingh) on his swings, each after the next
  counted at half (lane may tune), at a 40% floor. From 4 healers up two heal ahead, from 2 one: paladins, then
  shamans, any class only as the first, a paladin renewing its Beacon on the tank first. Every healer bot
  answers a swing that would kill. Neither from one kiting, holding or receiving the plague, walking to an
  ooze or in a hazard.
- **Rejuvenation** (`pp.rejuv`, `icc putricide rejuvenation` above the class heals, decision 344): in
  P1-P2 the restoration druid bot with the lowest guid that is not riding, driving, kiting or an ooze
  victim keeps its Rejuvenation on the ridden abomination within 40 yd and in sight while it has under
  92 energy, for Revitalize's energy (48540, 8 a proc).
- **Pets** (`pp.pet`): a hunter or warlock bot's pet, but the imp, attacks the nearest ooze chasing a
  victim until it erupts; the owner keeps its own target. From the opening's readiness while the leader
  is in the lab (the hold runs only in the lab, so it must let go before the raid walks out) until a tank
  has held him 2 s, or 5 s after his engage (`pp.petsfree`), duty bots' pets stay passive with their
  positive autocasts off (`icc putricide pet hold`, `pp.petbuffs`) and `pet acid spit` is held, as
  Festergut's.
- **Dodge** (`pp.dodge`, emergency, forced): all but the holder, the driver, the kiter, stackers and the
  rooted victim: within half a yard of a puddle, gas, an armed blast, goo in flight, a plague carrier, a
  cloud re-picking within 15 yd (melee keep hitting a heroic transition's new cloud until 1.5 s into
  its first bloat cast), or, for a slot healer, 12 yd round an ooze still picking its victim, else round
  the point 4 yd from its victim toward it (`eruption`), to the nearest spot clear by 2.5 yd (0.75 when
  nothing is), its walk across none, melee within his melee range first. Puddles, gas, blasts,
  eruptions, goo landing within 2 s and a cloud with no victim yet cut a cast. A stand walks back only
  once nothing covers it.
- **Feign Death** (`icc putricide feign`, emergency): a hunter bot rooted by an ooze within 12 yd of it
  feigns death. The class node `hand of protection on party` is blocked while live: its hand blocks a
  rooted hunter's Feign Death (physical).
- **Blink** (`icc putricide victim blink`, emergency): a bot rooted by an ooze 15+ yd off moves away from
  it. A mage blinks onto the first 20 yd landing of the bearing from the ooze through it, turned 0, then
  ±22.5 up to ±90 degrees, inside the room, off every hazard and 5+ yd farther from the ooze; a warlock
  takes its Demonic Circle once that is 10+ yd farther from the ooze, never onto a hazard.
- **Demonic Circle** (`pp.circle`, decision 345): before the pull a warlock bot in his lab (within 45 yd
  of the centre or 8 of W) walks to (4356.64, 3232.90), 21 yd north of the centre, and summons its circle
  there unless one stands within 3 yd, letting a channel finish only until the opening is ready. Live, a
  warlock parked on its place summons one when it has none (it lasts 6 min), or in P3 on his table spot
  when its circle lies over 12 yd from that place.
- **Wake**: a preparing cast runs no triggers ([pitfalls](../../engine/pitfalls.md)), so the shared
  tick interrupts the cast of a kiter (of a slowed cloud's, only one ending later than 0.5 s before the
  gap closes to 16 yd), of a rooted victim with Feign Death or Blink due, of a slot healer within an
  `eruption` hazard, and of a paladin dealt a cover whose cast ends later than 0.5 s before the eruption.
- **Walks**: a dodge, stack, plague or kite walk takes over any walk the bot is still booked on at its
  own priority, the stand's walk back included; for a dodge that is only the forced kite leg left as a
  bloat ends, so the old kiter clears the re-picking cloud at once. The stand waits out every other walk. A bot
  standing still 0.5 s after its last accepted walk drops the booking, else it refuses the same spot for the
  walk's whole length.
- **Targets** (`pp.target`): the holder stays on him unless he is passive; others take a player's skull,
  their 25H Variable's add, the ooze, the cloud (not melee while it re-picks), him. In a heroic
  transition a melee bot without Ooze Variable takes a new cloud before the ooze while it can reach the
  cloud's melee range, at its run speed, before 1.5 s into the cloud's first bloat cast (`CloudFresh`,
  `FreshCloud`); until then that cloud is no dodge hazard for melee. A ranged bot takes an add only within
  30 yd (a hunter 35), its spell range; its place walks it into reach (Places). Damage dealers burst on
  both adds (`burstAdds`). Lust waits for P3: on heroic from its start, on normal until he resumes
  from the Tear Gas transition, or 30 s into P3 if no resume shows.
- **Tank defensives** (`pp.defensive`): a P3 holder in the first 4 s of each hold (physical buttons only),
  any tank under 40%; class buttons held to 25%. A human tank gets the same as calls, and a call to taunt
  when a bot holder is due to hand him over and no bot can (`pp.humancall`).

Rings round the centre from 6 to 45 yd are on the floor (navprobe `--nav 0x09`, settled z 389.39-389.45), at
50 yd the north-east and north-west corners are not, and every ray from it to 42 yd is clear. By W the floor
runs on past 42 yd: W has floor 0.5 yd all round, clear sight to both ooze spawns and his table and normal
walks from the table (47 yd) and the drop point (63 yd), and a half-yard floor map finds no cell off the
floor within 20 yd of W on the room's side of its wall line set back 0.5 yd (normal 0.7986, 0.6018). The
drink stand settles at 389.397, its 54 yd path from the centre is normal and in sight. Round spot 34, his
table (4356.19, 3262.90, 389.48), the floor reaches 20 yd, in sight, from 190 to 350 degrees; it ends 2-4 yd
out at the table's dais from 40 to 140, 6-18 yd out elsewhere. Spots 22 (4356.64, 3242.78) and 34 and the
drink stand settle at 389.40 over 3×3 grids 1 yd apart (the drink stand's row a yard nearer the table on the
dais, 390.99), with clear rays and normal paths between them. The lab table (GO 201584, display 9188) placed
changes none of this. The hold point, places, kite routes, corners round a slime and the holder's, melee,
dodge, stack and receiver spots are derived inside those probed areas, unprobed themselves; so are the
point where the green ooze appears (4380.40, 3206.60, 389.40), the other wall ring spots 18-33 at 31 yd (z
389.40), their holder stands (up to about 41 yd off the centre) and the Demonic Circle point (4356.64,
3232.90, 389.40). Home (4364.60, 3225.60, 389.40) and eight points 9 yd round it are probed, on the floor.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Each puddle but the saved one eaten whole as it lands, the smallest first | Decision 252, the user's: a puddle grows 0.67 stacks a second, an eat takes 3 and the driver eats about 0.42 a second, so a pair takes 6-8 eats of the 14 a 35 s cycle allows; held 35 s it reaches 30 stacks (17.5 yd), and on `fffd5c2d1` a median 7 puddles lived at 2:00 | The newest pair held 35 s, then trimmed to a 5 yd leftover (decision 235, through `fffd5c2d1`); the opening's puddles at a wall kept as a reserve (through `50b75b0cb`); the puddle crowding the spot most (through `6e62e1cd2`) |
| One wall slime saved all of P1-P2: of the first pair the one deeper at the wall, trimmed to about 5 yd at any energy, eaten whole in the 35% transition | Decision 375, the user's: "this one slime should be saved for most of the fight, so that Abomination always has something to eat". On `910f38ce5` 28 25H clouds caught their kiter, killing 302; 15 were never slowed, the abomination under a spit's 45 energy, in 13 of them no slime on the floor, and after 35% it had under 45 at 35 of 56 picks. A 5 yd slime regrows about 31 energy in 35 s. Lane may tune the bites (7.5 down to 5 yd); saving a later pair's when neither of the first lands by the wall is the lane's assumption. Decision 422: on `18506d3c4` and `24171ceaa` it filled the green corner at 27.5 yd two minutes into P2, the driver at its edge past Eat Ooze's 15 yd: 57% of P2's bites shrank nothing | Left to grow to 20 yd while the abomination is full, bitten from its edge (through `24171ceaa`); each pair's second saved from the 84% gate on heroic, trimmed once, eaten from 80% (decision 325, `6bfeb8f2b` through `910f38ce5`); every puddle eaten as it lands (through `31f80dc48`) |
| P1-P2 near where the green ooze appears, by the saved slime's edge toward it, staying wherever the last forced step off a slime or bomb put him | Decision 376, the user's: "held near the place where the ooze spawns, but not strictly, it can be adjusted depending on slime pools, choking gas, etc". Each green then spawns in every damage dealer's reach, the cloud's spawn far across the room, and nobody is dragged to a far meal. Decision 422: 44% of his P2 moves were early or for nothing, 105-124 yd a minute, the raid's damage on him 19-23% lower while he walks; four of the thirteen kills studied park him | Back by the saved slime's edge once 4 yd off it, that point aimed at the vessel (`18506d3c4`, `24171ceaa`); spot 22, 20 yd south of his table, the animated guide's (decision 236, `bb27ea40b` through `910f38ce5`); wall spot 18, the pull on 20, along the walls once fouled (through `50b75b0cb`); the centre (through `6e62e1cd2`); 16 yd east (through `f1cd37a61`); the opening's slots let go at the first puddle (decision 109, through `7f46b4b07`) |
| P3 on spot 34, his table, the waiter on the drink stand | Decision 239, the animated guide | Wall spot 30, then counterclockwise round the 16 yd ring, Wowhead's walk delaying his stack (through `50b75b0cb`: 21 of 60 routes failed on `72e8bfe59`); start on 13 (through `f1cd37a61`); the nearest clear spot (through `6e62e1cd2`) |
| Melee each at the nearest clear point behind him, out of every slime; on heroic straight to where the green ooze appears as he crosses | Decision 342, the user's: "hitting Putricide back but not staying in the Slime"; 376 drops its drag to the meal. Decision 422: 47 of the 71 yd a minute melee walked in P2 to one point opposite the tank were ways back from an add; in one kill studied half a dozen wait at the ooze's spawn | One point opposite the holder, and after him to his table (through `24171ceaa`); him tanked 3 yd off the edge of the puddle being eaten, wherever it lay (`0da797d16` through `910f38ce5`: within 6 yd of it at 5-37% of eats); his stand square to an eaten puddle within 10 yd of the spot (decision 236, through `9aed8c1b4`); on the line through the spot only (through `50b75b0cb`) |
| Divine Sacrifice before each eruption, P3 Divine Sacrifice and Aura Mastery 3:1 from 3 stacks, in Putricide's code alone | Video guide and sheet; the shared raid cover counts every member as hit, an eruption hits only its stack | The holy paladin's generic low-group trigger, both at once (through `f1cd37a61`) |
| An eruption's cover dealt on the adhesive cast when a third of the raid stands on the ooze | With the raid on the ooze's spawn its first eruption follows the landing by about 0.4 s: on `f094c7a60` 28 of 58 25N eruptions bare with a ready paladin were never dealt; read off the generic slot, `f6aff54e5` dealt none of 162 adhesive casts | Dealt once the victim is known (through `f094c7a60`) |
| Mutated Plague holders and the kiters of slowed clouds healed first, a Putricide pick; on a kiter at most half the other healers | Video guide sheet; the shared heal pick stays. Kiters by the user's choice: on `347e9b710` they died in 224 of 362 25N chases and 154 of 191 25H, most to their own ticks. An unslowed cloud catches its kiter in 5-10 s, so a heal there only carries it to the catch: with every kiter healed first (`ab30657c7`) 25N catches rose 10 to 24 and Expunged Gas 62 to 259, while kiter deaths in slowed chases fell 197 to 129; at 10-man 2 heals on a kiter are both healers | No priority (through `f1cd37a61`); holders only (through `347e9b710`); every bloated kiter, up to 2 heals (through `ab30657c7`) |
| Pets, but the imp, on the chasing ooze | Video guide: pets share the eruption; script: the split counts every unit hit; the imp only chases to Firebolt range, and a victim-less pet takes the owner's target on every hit (`Spell.cpp:4008`) | Pets on the owner's target (through `f1cd37a61`) |
| A kiter's Nitro Boosts, else Sprint or Dash, only once its cloud is within 12 yd (lane may tune); the class Sprint and Dash blocked while live | Decision 343, the user's: "only when the orange ooze is close to them, not when it just targeted them". On `6bfeb8f2b` (25H) uses came a median 22-31 yd off the cloud, and the class Sprint and Dash fired off kites. One to three Nitro Boosts a fight (3 min). At 8 yd plus the cloud's reach the boost and the catch, 9.4-11.5 yd between centres, came in one tick on `18506d3c4`; a replay of its 387 chases caught 6 of the 366 slowed ones at 12 yd, 13 at 8 | Within 8 yd (`0da797d16` through `18506d3c4`); on every kite once its walk is accepted (`f1cd37a61` through `9aed8c1b4`: 3 of 147 25N kites with them caught above 2 stacks, 8 of 31 without); within 15 yd plus stack walks of 15 yd or more (`f094c7a60`: 85 of 199 25N kiters on cooldown) |
| A kiter never casts Ice Block | It roots the mage, and the cloud's touch sets off Expunged Gas through the immunity: on `347e9b710` and `ab30657c7` 5 of 22 chases with one were caught | The class's low-health Ice Block (through `ab30657c7`) |
| Kite legs ignore him | Turning off his melee range at the wall turned kiters back into the cloud: on `f094c7a60` 24 25N chases with him within 12 yd, 14 caught | His melee range as a kite hazard (`f094c7a60`) |
| Every dodger keeps 15 yd off a re-picking cloud; in a heroic transition, melee within reach of a new cloud from 1.5 s into its first pick | The re-pick takes a random player, and a near one is caught within seconds: on `f094c7a60` 27 25N re-picks and 6 spawns took a player within 15 yd of the cloud, 631_155 killing 22. Decision 237, the animated guide: melee hit each new cloud for 1.5 s (lane may tune) in heroic transitions; re-picks stay off-limits. The cloud spawns at the west stalker, 64 yd from the hold point, so only melee that can reach it inside the 1.5 s go | Melee only (through `f094c7a60`); heroic melee off at once (through `50b75b0cb`) |
| The holder's stand re-aimed from him until he is on the spot | Set once on the line from his table, it stopped him 14 yd short of spot 20 as he came up from the south behind the main tank (`f094c7a60`) | Set once per spot change |
| A rooted mage blinks away from an ooze 15+ yd off, a warlock to a Demonic Circle 10+ yd farther from it | Decision 240, the animated guide: a longer walk for the ooze; both move a rooted caster with the root on (Mechanics); an ooze within 15 yd is on it before the jump pays | Toward its stackers (through `50b75b0cb`); neither (through `90644b490`) |
| Warlocks place Demonic Circle before the pull at (4356.64, 3232.90), again on expiry or in P3 at his table | Decision 345, the user's: the rooted-warlock teleport (decision 240) needs a circle, and none was ever placed. On `910f38ce5` the raid's Ritual of Souls caster had none in 47 of 60 pulls: the duty asked `CanCastSpell`, false while it channels or walks | No circle (through `9aed8c1b4`) |
| A mage's Blink turned up to 90 degrees off a covered landing | On `347e9b710` 2 of the 5 roots failing `--guide`'s Blink line had the straight landing in a puddle; on `bb27ea40b` 9 of the 11 mages that stayed with a landing in the room had every one up to ±45 degrees under a puddle (estimated radii) | Straight only (through `347e9b710`); up to 45 degrees (through `bb27ea40b`) |
| Heroic Unbound Plague: a pass line in every phase; soulstones by setting | Decision 380 leaves no P3 pack to bounce in; passing there instead is the lane's assumption; video guide, Wowhead, WT: let the carrier die soulstoned, for a raid that struggles; a soulstone spends a warlock's 15 min stone cooldown | Soulstones always; Mutated Plague soulstones, whose death heals him like an expiry; a free bounce in the P3 pack, the animated guide's (decision 238, `bb27ea40b` through `910f38ce5`) |
| Each caster and healer keeps the place its last dodge, throw or stack left it, in P3 too, while its aim stays in reach and the place stays clear of puddles, gas, armed blasts and landing goo (heroic, a plague carrier within 10 yd: 4.5 yd from the others), then walks the shortest way to one meeting all; a ranged bot's aim is a live ooze before him | Decision 361, the user's: "Bots spend too much time walking to a specific positions this hurts their DPS"; on `0da797d16` in P1-P2 casters and healers moved 30% (25N) and 38% (25H) of their time, 135 and 172 yd a minute, most of it to slots hung off a spot moving about 4 times a minute, the bearing about 6. Decision 380, the user's: "The last phase is a dps race so we can't spend time walking to stack". Decision 362 (c), the user's: oozes before him; ranged stood out of reach of a live ooze 34% (25N) and 27% (25H) of the time, 43% and 38% off a stack, hitting him then. 4.5 yd keeps Unbound Plague's 3 yd jump off (decision 238). Decision 422, the user's: "I still want to cut the unnecessary walks, I think currently bots move too much". On `18506d3c4` and `24171ceaa` 75-86% of the yards casters and healers walked on their own in the phases met no need; over half of all new places were for spacing, a carrier due near the old one in 14-17% of them | Spacing at all times, a walk back to the place after each dodge or throw, reach measured to the hold point (through `24171ceaa`); in heroic P3 one pack 10-17 yd off the spot, 2.5 yd apart, for Unbound Plague to bounce in (decision 238, through `910f38ce5`); one group 3-12 yd off the spot, slots 4.5 yd apart, hunters and overflow behind at 18 (through `0da797d16`; decision 236: on `6fb528b18` ooze stackers within 10 yd of the victim as its adhesive landed reached it 96-98% of the time, 20-25 yd 57-58%, past 25 yd 6-41%); 6.5-16 yd, hunters at 22 (through `50b75b0cb`); rings at 12 and 22 yd (through `6fb528b18`); him tanked by the green stalker (decision 362 (a)) |
| Damage dealers and the abomination hold off him from 37%, and on heroic from 84%, from each experiment's cast until its add is dead, 60 s at most, and while the next is due before the push would cross; on heroic from 84% also while a ridden abomination has under 90 energy, 45 s at most; after 120 s in all only for 8.5 s from a cast. On heroic they and the driver's slash stay on him down to 83% while no add lives, the push's length read off his own loss | Decision 341, the user's ("Let's try 83%"), and 360, the user's (the 35% lead too; 25N met 35% with an add up in 9 pulls on `6bfeb8f2b`): on `6bfeb8f2b` 25H, with the lead read off the last add's kill rate, every hold reached its cap and 24 of 29 pulls met a transition with an add up; in the evidence pull no add lived for 16 s with him at 82.6%. Video guide: stop at about 82%, handle the add, never reach 80% with an ooze spawning. Decision 303: two spits for the heroic transition's cloud and its re-pick; on `c65fdb234` the driver met 80% with a median 71 energy (59-99) and the re-pick ran unslowed in 27 of 30 pulls; on `6e62e1cd2` each of the 3 newest pulls reaching 80% did so with a cloud up; on `eb505e4c1`, pushing at the cap whatever was due, 5 25H pulls reached 80% and wiped in the transition with three adds up. Adds (25N 2.1M) live a median 24-28 s, dying 1-8 s before the next cast, so on `f12edcb70` every hold ran to the 45 s cap; the push from 82% takes a median 13.5 s at the add kill rate. Decision 316: 84%, so a hold leaking up to 2.9% (`67d59dd12`) ends above 80%; on `67d59dd12` 16 of 30 25H pulls met 80% with an add up, B's holds leaking 2.9% a minute. Heroic only by the user's choice: normal's Tear Gas stuns the adds through the transition, and on `852104884` a 25N transition with an add up lost no more in its first 50 s than a clean one. Every difficulty by the user's choice (decision 281): no abomination slows a cloud left from 35%, and on `8a026e2a0` 14 of 18 25N catches came from one in P3, 25N meeting 35% with an add up or an experiment cast in 18 of 27 pulls. Decision 331, the user's (the video study's Q3): 37%, where the videos slow; from 37% a hold leaked him to about 35.5% in 45 s, 25N meeting 35% with an add up in 12 of 30 pulls on `fecf2eaa0` and 8 on `9afb6ab40`, while from 39% (decision 317) it ran a median 95 s to 35% on `55efd424b` (31 s from 37%) and 25N kills took a median 8:54. Decision 422: a crossing within 8 s of a cast met its add 31 of 31 times, first cause of 7 of 14 25H wipes on `24171ceaa`, and 11 of its 44 crossings met an add or a cast. A hold loses 0.65% in 3 s, 1.0-1.3% in 10, 1.5-1.7% in 20, a push from 1% above takes 4.4-5.8 s, so 37% and 84% leave room for both; the abomination's swing alone cost 0.3% a hold. With a cast every 35-40 s the holds chain: replayed on `24171ceaa`'s add lives, uncapped ones from 84% last a median 86 s, 27% over 120 and up to 401; the cap raises crossings with an add up from 0.5 to 2.7% at 80%, not at 35% (Estimate) | Never held within 1% of the crossing, adds 45 s at most, the abomination swinging on (`24171ceaa`); push through (through `6e62e1cd2`); a fixed 10 s lead (through `f12edcb70`); every difficulty (through `347e9b710`); push at the cap (through `72e8bfe59`); 37% heroic only (through `8a026e2a0`); 82% on heroic (through `67d59dd12`); 37% (through `9afb6ab40`); 39% (through `31f80dc48`); held from 84% whatever lives, the 80% lead off the last add's kill rate (through `9aed8c1b4`); the 35% lead off it (through `0da797d16`) |
| Ooze stackers stand up to 4 yd off the victim, clear of bomb gas, blasts and goo where a point that close is, and step up to 30 yd off until it lands when an armed blast or landing goo covers all of it | Dodges skip stackers, so the stack point stood in them: on `67d59dd12` 116 Choking Gas Explosion and Malleable Goo hits landed on 25N stackers in 13 of 30 pulls (B 51, C 41, A 24), 65 on 25H in 7, iccn20's one blast hitting 17 stackers and iccn16's goo killing 8. Any point within 4 yd of the victim shares the eruption, the ooze reaching it within 5 yd and hitting 10 yd round it. Decision 318 (amends 38): a blast costs each stacker 14-20k (25N) against one eruption share, and an eruption while they are out falls on the victim, melee and pets alone; 84 of those 116 hits and 43 of the 65 came from a blast or goo covering every point within 4 yd, and on `9afb6ab40` 95 of 136 (25N goo 76 in 5 pulls, iccn30's two goos on the rooted victim killing 18) | 1.5 yd toward his table whatever covers it (through `67d59dd12`); within 4 yd whatever covers that (through `9afb6ab40`) |
| The bots' phase never falls back | A Mutated Plague's removal heals him over 35%: on `72e8bfe59` 11 of 60 pulls stepped back to P2, moving the spot to the walls, re-assigning a driver, stopping the swaps and, on heroic, holding the gate | His health alone (through `72e8bfe59`) |
| The kiter plans its whole route against the cloud's simulated pursuit and keeps it until newly blocked | Decision 378, the user's: "the bot should look ahead to predict that there is something that needs to be dodged". On `910f38ce5` a 25H kiter with a 50 yd gap to a slowed cloud held at the wall between two bombs, turned twice in 2 s and was caught, 14 dead; 9 of the 28 catches came past 45 yd in the alcove by his table, where the 36 yd disk turned every leg back into the cloud. The cloud reaches its kiter at 9.4 yd (77 catches on `d98c29b4a`), and a pursuit simulation catches any unslowed route in a median 7.4 s (9.6 with Nitro Boosts), so only the slow saves a chase (decision 375) | One 10 yd leg at a time, straight away inside a 36 yd disk (through `910f38ce5`); the old scored open-space flee; legs to the endpoint farthest from the cloud |
| A slowed cloud's kiter stands to cast while a clean way out remains; its healers' reach only breaks ties | Decision 378. Healers matter: on `eb505e4c1` early slowed-chase kiters that died had a median 0 (25N) and 1.5 (25H) healers within heal distance, survivors 2.25 and 4. The gap matters more: on `910f38ce5` one held by the alcove from a 49 yd gap to 19, then had no way out | Holds and legs ending nearest its second-nearest healer, 16 yd clear of the cloud (`72e8bfe59` through `910f38ce5`); straight away from every cloud (through `eb505e4c1`); an end leaving another slowed leg ranked before the healers (`28862ec37`-`6fc91c3e1`: boxed 25H slowed chases 24 before it, 14 and 29 with it; kiters dying with 10 or fewer of the raid dead 2, then 7, mostly 35-50% of their chase in 2 healers' reach) |
| A kiter keeps 15 yd off every other rooted ooze victim and never turns back toward its cloud, in heroic transitions too | Decision 414 (l), the user's: "the player the Gas Cloud chases stays 15 yd from the group on the Volatile Ooze and never turns back toward the cloud". On `18506d3c4` 13 of the 15 slowed 25H catches came in the heroic transitions (208 dead), where decision 237 drew the route to the stack and left out its eruptions: the way back to it closed the gap, or the throw did (31 to 10 yd). A route planned before the spit landed stayed hopeless and was kept. Replaying 130 such chases, the old planner lost 23, this one 3 | By the green's victim on ties, its eruption ignored (decision 237, `bb27ea40b` through `18506d3c4`); no toward cost, the first route kept (`18506d3c4`); 15 yd outside the transitions only (through `18506d3c4`); puddles, gas, blasts and goo only (through `72e8bfe59`) |
| Ranged and healers fight both heroic transitions from (4364.6, 3225.6), 60 degrees and 16 yd off the centre, back there after a throw; no waiting stack | Decision 422, the user's pick from the video study: 30 of 34 25H wipes on `18506d3c4` and `24171ceaa` start in a transition or within 15 s after, the raid following the ooze's victims round the room; the kills fight there as one loose group. Replayed on our traces, home cuts ranged walks from 168 and 158 yd a minute to 82 and 95, eruptions on 9 or fewer from 34 and 43% to 24 and 36%, and puts 3.4 healers instead of 2.6 within 40 yd of the tank as he returns; (45 degrees, 14), (80, 22), (90, 28) and the centre did worse on one of these. It is no wait: they fight from it. Decision 377, the user's: the alcove by his table is a dead end for a kiter (the route row); stacked there at 35%, the raid stood a median 12 yd from his table at the first pick on `910f38ce5`. Decision 365, the user's ("Why even have the waiting spot? I think we just drop it"): at 80% on the disc's north-east edge (decision 330) a median 9 of the 12 Gas Variable bots stood within 30 yd of the transition cloud (3 by his table on `55efd424b`), yet it kept a median 67% health as he resumed (73%), and the transition's first 50 s killed 273 on `6bfeb8f2b` (132) and 259 on `0da797d16` | Places by the hold point, ranged and healers to his table once he drinks and the adds are dead (`910f38ce5` through `24171ceaa`); at 35% stacked 12 yd south of his table (decision 237, `bb27ea40b` through `910f38ce5`); at 80% on the disc's north-east edge (decision 330, through `0da797d16`); by his table at 80% too (through `31f80dc48`); stack only once a victim is rooted (through `50b75b0cb`: the ranged 6-8 yd spread, 65-72 yd from him) |
| A kite route may wade puddles and bomb gas at a cost, the gap to the cloud first | A puddle costs the kiter 5.4-7.2k a second, a catch costs the raid; on `f6aff54e5` they started a median 25 yd off the centre (12 on `f1cd37a61`) and bounced along the wall between puddles, 19 of 140 25N zig-zag chases caught (1 of 124). On `f12edcb70`, crossing to a clear end only, every catch came at the rim, 48 of 76 after 5+ legs turning back (33 of 401 uncaught): a 10 yd leg can't clear a grown puddle, so a kiter boxed between puddles or bombs stood still; a simulation with the slow on catches 74 of 400 boxed chases, 0 wading | On through puddles and gas before turning back, one leg at a time (`5d8570dba` through `910f38ce5`); any clear leg first (through `f6aff54e5`); through to a clear end only (through `f12edcb70`) |
| A walk whose line crosses a slime, bomb gas or an armed blast goes round it in one move; a target by a slime is waited for at the nearest clear point | Decision 379, the user's: "when bots are blocked by the slime pool, they go back and forth in small steps to try to get around it". On `910f38ce5` the straight walk entered the slime and the dodge turned it back about once a second: a mean 244 (25H) and 326 (25N) turns a pull, 121 and 159 bot-seconds in streaks of 3+ | The straight walk (through `910f38ce5`) |
| Bots leave ground the slimes are about to cut off; one with no dry way left wades across once or stands and casts | On `18506d3c4` the way round failed where grown phase 3 slimes met: the walk fell back to the straight line, the dodge turned it back for up to 50 s, and the bots neither cast nor left, in all four 25N wipes and in 25H's at 2.3%, 7.9% and 12.5%. 204 of 223 bots on closing ground still had a dry way out; the crossing later costs a median 3.2 s of slime at 3.8k (25N) and 5.3k (25H) a tick | The straight line (through `18506d3c4`) |
| Kiters, rooted victims and dealt paladins woken out of a preparing cast; a slowed cloud's kiter only out of one outlasting its gap | On `f6aff54e5` 13 of 64 caught kiters were mid-cast as the bloat landed, kites starting a median 0.6-0.9 s late against 0.22 s; rooted hunters mid Steady Shot or Revive Pet missed Feign Death. A slowed cloud leaves a healer kiter time to heal itself | Each finishes its cast first (through `f6aff54e5`); every kiter woken (through `eb505e4c1`) |
| Stack on the rooted victim at once | WT/Wowhead; the eruption's damage is shared within 10 yd of the ooze | Stack only once it is close |
| 12 share an eruption: whoever stands there, then the nearest who can arrive in time | Decision 422: on `18506d3c4` and `24171ceaa` 11 were called each time, 2 already there and 4-5 arriving after the hit, an eruption costing 410-515 yd of walks and throws; in the kills the victim already stands among 7-17. Replayed, 12 sharers put 1-4 points more hits on 9 or fewer in P1-P2 and fewer in the transitions only with their home place, so the two go together | Every ranged, healer and free tank (through `24171ceaa`) |
| Stackers 1.5 yd off the victim toward his table | Video guide: the eruption then throws everyone the same way, toward the ranged; on `6e62e1cd2` stackers stood a median 74-114 degrees off that side | Within 3.5 yd on the stacker's own side (through `6e62e1cd2`) |
| A rooted hunter feigns death with the ooze within 12 yd | Video guide; the ooze AI re-picks off a feigning victim (`npc_putricide_oozeAI::UpdateAI`), 30 s cooldown against its 35-40 s | Stay rooted |
| The class `hand of protection on party` blocked while live | On `347e9b710` every one of 5 eruptions on a hunter with no Feign Death (of 43) followed that hand on the rooted hunter, which blocks physical abilities; the sharer's hand is Putricide's own action | The class node (through `347e9b710`) |
| Stackers stay where they stand: healers and ranged on a place seeded there (decision 361), tanks until the ooze dies | The user's choice over a fifth healer; on `a0320f695`, with the raid under 80%, healers walked 70% (25N) and 72% (25H) of the time, healing about half as much a second, half of it back to their slots between eruptions; the ooze stops where it erupts and re-picks 4 s later | Back to the slots after each eruption (through `a0320f695`); heal from the slots, not stacking; a fifth healer |
| Two healer bots, none in Spirit of Redemption, keep their places through every ooze stack, at 10 both, stepping out of its eruption | The user's choice (decisions 215, 241); on `eb505e4c1` 25H healers moved 61% of the time, healing 12.2k a second standing and 5.6k moving. With a victim near their stands, on `bb27ea40b` 48 of 60 pulls had an eruption hit one of them. A priest in Spirit of Redemption counts alive for 15 s: on `fffd5c2d1` one kept its seat that long | Every free healer stacks (through `72e8bfe59`); held on the slot through the eruption (through `bb27ea40b`) |
| A healer's place or stay keeps within 34.5 yd of the player he hits | [Lessons](../../engine/raid-mechanics-lessons.md): a healer stand keeps its heal targets in range, as the heal pick ranks a member past heal distance (38.5) 30 points healthier; on `b377e9b0b`, up to the first tank death, healers spent 9-12% of their time past it of the tank he hit (2-7% on `a0320f695`), 63-85% of it staying | Stay anywhere (`b377e9b0b`); a far healer back to its slot |
| Kill order ooze, cloud, him; the lowest health of one entry | WT/Wowhead | Cloud first |
| Melee leave a cloud at 2 stacks or with no victim; a heroic transition's new cloud from 1.5 s into its first pick | Wowhead: run at 2-3 stacks; decision 237 | none |
| Regurgitated Ooze on a cloud first, an ooze only from 90 energy or with no spit held, on heroic none in P1, in the 80% transition until he is back in melee reach of his victim (10 s at most after turning aggressive), or while the gate is on | WT/Wowhead: the slow is worth most on a cloud; energy only from Eat Ooze. Decisions 242, 296 and 303: on heroic both transition spits go to its cloud; on `6fc91c3e1` icch4, icch9 and icch16 met 80% with 95-100 energy, spat the transition's ooze and lost the re-pick's spit (16, 17 and 11 dead). On `6fc91c3e1` 7 of 30 25H pulls spat on a P1 ooze, 4 of them reaching 80% with 30-38 energy and no slowed transition chase. On `8a026e2a0` the 25H transition cloud's re-pick ran unslowed in 29 of 30 pulls; decision 280's saving slowed its first 2 chases in 16 of 23 on `ba5375e96`, but the unslowed P1 cloud caught 41 of 67 chases from 82% to 80% (0 of 31) and 25H Expunged Gas stayed past its 300 back-out (353). On `fecf2eaa0` all 9 25H transition ooze spits came after he turned aggressive, 0.5-6.1 s before his first swing; on `9afb6ab40` 2, each with his victim already in his reach 1.2-2.9 s before his first landed swing (a swing the tank avoids leaves no `dmg` row) | Spend on whatever is up; spit on an ooze under the gate (through `50b75b0cb`: 2 spits at 37-35% in 1 of 2 25H pulls); decision 280, on heroic nothing from 82% in P1 and only the new cloud in the 80% transition (through `ba5375e96`); on heroic an ooze spit in P1 (through `6fc91c3e1`), in the 80% transition from 90 energy (through `6a0189be0`) or once he turns aggressive (through `fecf2eaa0`) |
| The driver slashes its target whenever in melee reach, eating or not; eating, any ooze, cloud or him in reach | Decision 242, the animated guide; on `fffd5c2d1` 13 of 19 sampled eats without a slash had a cloud 3.8-6.9 yd off while the kill pick stood 25-35 yd away | Its target only (through `fffd5c2d1`); slash only with nothing to eat (through `50b75b0cb`: 0-2 of 7-30 eats with the target in reach a pull) |
| The cloud's spit waits for a chase above 2 stacks, never under Tear Gas | Slow and bloat both last 20 s; spat at a spawning cloud on `71cd04ca2`, the normal transition's Tear Gas held the cloud through the slow and the first phase 2 kite ran unslowed | Spit once a cloud is up |
| Stack, plague and kite walks take over a booking of their own priority | A booking refuses its own priority until it lapses ([pitfalls](../../engine/pitfalls.md)); on `71cd04ca2` the stand's walk back held 448 of 476 refused stack walks 1-3 s, the ooze reaching its victim in 1-4 s | Wait the booking out |
| Holds of 2 applications, ending at 3 stacks after one when a taker has fewer and DR is under level 3; DPS sharers of one | Wowhead's rotation, taunts 20 s apart clear DR; WT: never 4, delay 3; script: 3+3 costs 31% less a tick than 4+2 | Tanks only; the old swap on every application (immune by the fourth taunt); holds of 2 only (4 by the third hold) |
| Brake on every non-holder | Festergut's 90/80% | Tanks only |
| A braked bot's pets on him sent to its pick while the gate holds | On `8a026e2a0` he lost a median 2.2% per 45 s held on 25H, more than the 82-80% gap, with pets and guardians casting 735 times on him in the holds; about 1.25% on `ba5375e96` | Pets left on him (through `8a026e2a0`) |
| A P3 bot tank off him walks back within 16 yd once 24 yd off, wading puddles | The swap's taunt reaches 30 yd; on `7f46b4b07` the braked off-tank stood still while the holder dragged him, past 30 yd at 69 of 277 25N P3 applications after the first, and stacks peaked at 4-8. On `ba5375e96` 16 of 18 25N misses followed a reach walk and a dodge within 6 s: P3's puddles reach 28 yd, the straight walk to the nearest clear ring point crossed one at 14 of 18 (2 had none), and the puddle dodge turned it back (iccn17: 36-60 yd off from 7:30 to 8:14 as the holder stacked 3 to 7) | Stand where the brake leaves it (through `7f46b4b07`); dodge puddles on the walk (through `ba5375e96`) |
| Unbound Plague pass line in P1-P2 from tick 8 | WT: about 10 s each; decision 238 (lane may tune within 6-10) | Battle-res a dead carrier |
| Receivers healers and ranged first | Video guide: run it out of melee to the ranged, ideally a healer | Ranged DPS, melee, healers, tanks (through `6e62e1cd2`) |
| Tank buttons for P3 holds | WT/Wowhead: Mutated Strength | Also P1-P2 swings |
| Bomb blast from 8 s | 10 s period, 10 s summon | Gas only |
| Before the pull the raid waits stacked on W at the wall by the green ooze's spawn, its walk past his aggro range plus 5 yd, once everyone is alive with no Ritual of Souls portal up; the tank pulls him onto it and all stay until the first pair lands | Decision 374, the user's: "first two slimes should be dropped on the wall there as well by stacking the raid in one place", "as close to the wall as possible". A slime lands where its target stood, hence the 0.3 yd park: at W 53% of a 20 yd slime and 59% of a 6 yd one covers floor, 67% and 93% of one 4.5 yd off the wall; the corner (4395.2, 3240.0) leaves 44% but lies 28 yd from the green spawn. Decision 364, the user's: "Bots need to pre-position before the fight". On `910f38ce5` the raid still stood at the entrance at the pull in 29 of 60, waiting for a blessing, and the first damage came a median 5.6 s in on both builds. His aggro range is 23 yd | Opening places round spot 22, 3 yd past his aggro range, once buffed and blessed (decision 364, `910f38ce5`); no pre-pull positions (through `0da797d16`) |
| Duty bots' pets passive with positive autocasts off and `pet acid spit` held from the opening's readiness until a tank has held him 2 s, freed at 5 s | On `0da797d16` his first target was a warlock's Felguard in 50 of 60 pulls, a tank in 9: pets attack at the engage, before DC's tank has threat (an Imp's Firebolt 63 ms in, a hunter pet's Call of the Wild 65 ms); Festergut's hold, started before the pull since the opening puts their owners near him | Pets free from the pull (through `0da797d16`) |
| A damage dealer drives when no bot tank is free | Gap lanes' one-tank rule; driving needs no taunt | Nobody drives; puddles fill the room by P3 |
| Drive despite the abomination's raid hit | Every guide drives; a puddle hits 4.4k+ a second and grows to 27.5 yd | No abomination |
| Drive all of P1-P2 and the heroic 35% transition, at every difficulty | The abomination stands until he fights again in P3; on `910f38ce5` its driver was let go at 35%. Video guide: the off-tank rides P1-P2, puddles first, slows, then him; the fifth healer at 25 carries the raid hit (90% of the time on 25N, 72% on 25H up to the first death on `3a80eba9f`); a ride gated on puddles cut Transformation deaths 391 to 311 but doubled Expunged Gas (308 to 614), and on `b377e9b0b` 73 of 117 heroic transition chases ran with nobody riding | Only while puddles crowd the spot, mounted while a spit is held, held on heroic from his 85% (through `6e62e1cd2`) |
| A slow covers a cloud only through its chase above 2 stacks | The spit is a 20 yd/s missile slowing 20 s, the bloat loses a stack every 2 s; on `d98c29b4a` (icch30) a cloud re-picked at the end of its slow and the chase was caught at 6 stacks, 19 dead | Any slow on it |
| With no spot clear, the spot moves only for 2 yd more clearance | On `3a80eba9f` two puddles growing in turn swung the spot, and the group with it, between two spots every 0.5-1.5 s in 3 of 60 pulls | The widest spot on every scan |
| In P3 he keeps a spot until a slime, a bomb or a blocked line forces him off, then takes the clear one nearest it, never back | Decision 422: 53% of his P3 moves on `18506d3c4` and `24171ceaa` were early or for nothing, 125-147 yd a minute (the kills' 49-118). Decision 306, once a puddle fouled 34: 34 is lost by then. On `c65fdb234` 25N P3 spots lived a median 9.4 s, 103 of 268 moves from a puddle growing over the spot; a replay of its P3 picks, puddles read 15 s on, made 172 moves and 72 yd of drag a minute nearest the table, 149 and 55 nearest the fouled spot with no move back. Read 15 s on in the bots (`6a0189be0`), moves fell 4.7 to 3.4 a minute but grew a median 20 to 24 yd, the moves off 34 to 48-81 yd, and 25N Mutated Slime deaths with a tank up rose 15 to 39, crowding the 3-10 s after a move | Off a spot once a puddle came within 11 yd, back nearer the table until one fouled 34 (through `24171ceaa`); nearest the table, moving back nearer it (through `6a0189be0`); each puddle nobody eats read at its size 15 s on (`6a0189be0`) |
| In P3 the holder walks to its stand backwards, facing him, when he lies over 90 degrees off its heading | Decision 306, P3 only: a player can't dodge, parry or block a swing from behind, and the stand lies past the spot, so a move walks away from him; on `c65fdb234` the 25N P3 holder walked with him behind 36% of the time held, taking 0.74 swings a second at 19.1k against 0.51 at 13.3k. The core's backward point walk moves at run-back speed | Forward, its back to him (through `6a0189be0`) |
| A riding tank exits when nobody else can tank him, waiting up to 3 s on a dead tank's pending soulstone or resurrection; with no tank alive a Death Knight or paladin damage dealer takes him | The exit dismisses the minion, so the table serves a new driver; Gap lanes' rule. Soulstoned bot tanks stand up 0.2-0.6 s after dying: on `852104884` 54 of 66 exits came at such a death, and 17 of the 23 catches above 2 stacks followed one | A damage dealer holds him while the tank rides; he roams the healers. Exit at once (through `852104884`) |
| A driver holding a spit drives at a chasing cloud past 45 yd or out of sight | On `852104884` a driver drew the reserve at 93-100 energy while the cloud chased 46-58 yd off; it spat 7.1 s late and the catch killed 17 | Spit only once the cloud comes within 45 yd (through `852104884`); spit from past 45 yd (`f12edcb70`: 3 such chases, 1 caught) |
| A sharer keeps 25% through two swings, button up by its taunt 1.2 s before the stack | A dead sharer heals him 300k-2.1M a stack; P3 swings run 30.6-42.2k a second before armor on 10N, twice that on 25-man; Wowhead taunts 1 s before | 80% and a button ready, taunt at 2.5 s |
| The tank takes a sharer's stack back inside the sharer's taunt aura | `ThreatManager::TauntUpdate`: the latest taunt wins; Wowhead's tank taunts back 2 s after the sharer | Wait out its 3 s aura, three or four P3 swings |
| A riding carrier stops eating while its pass is due | Eating parks it inside a puddle, which its receiver's dodge won't enter | The receiver stands in the puddle |
| Sharers stay Death Knights and Retribution paladins | Taunt needs Defensive Stance, Growl Bear Form, and encounter code changes neither | Wowhead's and both video guides' fury warriors and ferals, the animated guide's feral |
| Hand of Protection on a DPS sharer before its taunt | Video guide: the Shield Wall warrior gets one to survive his stack; taunts are usable under its pacify (prevention type silence) | The sharer's own button only (through `6e62e1cd2`) |
| Pain Suppression on a sharer with no hand on or coming, its cut counted in the share model until 1.2 s before the application | Decision 239, the animated guide's discipline priest | Hand of Protection or the sharer's own button only (through `50b75b0cb`) |
| In P3 heals timed before his swings | Decision 421. On `18506d3c4` and `24171ceaa` 7 of 35 pulls at 25N and 5 of 47 at 25H lost a tank from 60% or more within 4 s, no heal under way at the first swing. Replayed over P3s from `910f38ce5` on (64 at 25N, 47 at 25H), tanks his swings killed go from 12 to 5 (25H 3 to 0) in our gear, 21 to 10 (9 to 2) at item level 245, 49 to 27 (23 to 12) at 226, for 12-28 heals ahead a minute. A 30% floor saved fewer at 226, 50% only added overheal; later swings at 0.4 to 0.7 or 1 or 3 healers ahead came out the same | The class heals and heal first alone (through `24171ceaa`) |
| Normal lust once he resumes from the 35% transition, else 30 s into P3; heroic at P3's start | Decision 242: Tear Gas stuns the raid; on `50b75b0cb` a 25N lust came 1.1 s after 35%, the gas ending 22.9 s after it | At P3's start (through `50b75b0cb`) |
| An anchored carrier's receiver walks to it; stackers keep 6 yd off a plagued ooze victim | Jump 3 yd plus reach; eruption 10 yd round the ooze, which erupts within 5 yd of its victim | The carrier waits or drags him |
| Goo timed from his position when the impact first showed, kept 16 s | A scan follows the cast within 200 ms; impacts live until the next cast | From where he stands now, dropped at 9 s |
| No kite slow but Regurgitated Ooze, no Hand of Freedom | Set -362 makes both adds immune to snares; nothing slows the kiter | Player snares |
| One restoration druid keeps Rejuvenation on the ridden abomination under 92 energy (lane may tune) | Decision 344, the user's: Revitalize (`spell_dru_revitalize`, 15% a tick at rank 3, the fork's restoration link probably taking it) gives it 8 energy (48540), about 6 a Rejuvenation | No heal on it (through `9aed8c1b4`) |
| Healers keep heal reach on their places | One walks to a kiter past 40 yd | A healer slot following the kiter |
| The driver keeps out of every puddle but the one it eats | The user's choice; the eat needs only its own puddle's tick on it, and Eat Ooze takes the nearest puddle. On `347e9b710` a median 30% (17-54%) of the abomination's Slime Puddle damage came from puddles it wasn't eating, and it died in 9 of 60 pulls | Ignore hazards, standing in a puddle being its job (through `347e9b710`); the raid's dodge |
| At full energy the driver still eats, the overflow lost | Decisions 375 and 422 amend the user's 217 and 320: a slime left to grow takes the floor, and on `910f38ce5` its health never fell under 71% in 20 traces. On `eb505e4c1` 1219 of 5620 25N eats came at 96+ energy, each costing it about 4.85k of a 1.41M life (25H about 6.2k), and Slime Puddle killed it in 11 of 30 25N pulls. Barred from eating past 96, on `fecf2eaa0` the heroic holds left the driver over 96 energy 13.5% of its snapshots, and pairs landing at 87-100 energy grew uneaten through the transition to 30-50 stacks (17-28 yd): 252 missed 11 25H pulls, Slime Puddle killed 80, the pre-stack fell on fouled ground; on `9afb6ab40` 252 missed 11 again, pairs landing at 99 eaten 0 times and at 75 stopping mid-pair. Spending the spit instead would cost the transition cloud's slow | Every puddle but the saved one (`18506d3c4`, `24171ceaa`); only the newest pair at full energy (decision 320, `55efd424b` through `910f38ce5`); nothing past 96 (through `9afb6ab40`) |
| A hunter keeps Aspect of the Wild up | Mutated Transformation, the eruption, the bloat, Expunged Gas and the puddles are Nature and Shadow (DBC school mask 40), meeting the lower resistance, so the Shadow aura alone helps only the Shadow-only hits: Unbound Plague, the bomb gas and its explosion, Mutated Plague's raid tick; Transformation wore 3.7M a 25H pull on `eb505e4c1` | Shadow only (through `72e8bfe59`) |
| Damage dealers burst on the ooze and the cloud | Both are the top kill priority; on `eb505e4c1` the 25H first ooze lived 28 s, four eruptions, and the shared gate allowed bursts on bosses and Yogg-Saron's adds only | Bursts on him only (through `72e8bfe59`) |

## Cheats

Removed: `pp.nitro` (Nitro Boosts are the bot's own), `pp.oozekill` and `pp.gascloudkill` (kill order),
`pp.unboundplague` (the pass line), `pp.freeooze` (the energy duty cycle), the skull icon writes.
Record-only, `EnableICCBuffs`: `pp.heroicbuff` and `pp.spitefulfury` on every member on heroic (README).

## Known gaps

- Figures outside [Test runs](#test-runs) are unchecked against traces.
- One bot tank: a damage dealer shares one application at most, so the tank still takes two of every three
  (`--plague` peaks). On 25-man the sharer model likely passes everyone over (`pp.sharehp`), its swing
  figure being an estimate: no crushing blows, heals or avoidance.
- After a share the sharer stays braked until the tank's threat is 25% clear of it (`pp.brake`). A human
  holder is relieved on the bots' rotation but told only its buttons.
- A bloated carrier keeps the Unbound Plague: its cloud outruns any receiver, and the bloat ends within
  20 s.
- A plague landing in the melee cluster can jump before its carrier steps out (the searcher's second tick at
  1 s); `--plague` carrier branches on 25H say how often.
- In P3 puddles gather round his table; the holder backs him to each new spot at 4.5 yd/s, slower than a
  forward walk.
- Home lies 35 yd from where the cloud appears and 25 from the ooze's place, so a ranged bot on its far side
  reaches neither until they close in; melee and the near half start on them.
- On normal the 80% crossing has no gate (decision 316): Tear Gas stuns the adds with the raid.
- The driver drinks by his table as the first slimes are thrown: one aimed at it, or at a member late to W,
  lands off the wall. With neither within 8 yd of W the saved slime is a later pair's, wherever it lands.
- `RedirectRunning` in the shared `RaidOpener.cpp` lets a rogue out of the opener hold for a Tricks of the
  Trade on anyone: on `910f38ce5` 33 of 60 pulls had one on a damage dealer, and the hold ran late in 51.
- The gate's next experiment is the earliest the script allows (35 s, 40 at most), so a late one holds up
  to 5 s more. Damage over time, the holder, healers' wands, Starfall from past the brake's 18 yd and
  guardians without pet controls keep hitting him through the hold, mostly the holder. An add dies 7-20 s
  before the next cast, so a push of over about 10 s waits for the next add's death: a leak long enough can
  still carry him over with an add up, as can one alive past its 60 s or the gate's 120.
- The P3 wait needs a living tank that held him: after a damage dealer's pickup he walks to whoever has
  threat.
- Covers need a paladin bot with Divine Guardian (eruptions) or Aura Mastery and its own Shadow Resistance
  Aura; a design without one skips them. The eruption's 3 s lead assumes the ooze keeps its speed.
- A heal ahead waits until he is on the tank: 21 of 259 tank changes at 25N (`910f38ce5` to `24171ceaa`) ended
  with the taker dead within 5 s, though 95 in 100 took him at 97% health or more.
- Healers keep healing a soulstoned carrier, which then may outlive the plague instead of dying.
- The imp shares no eruption; nor does a passive pet.
- An Unbound Plague carrier puts its place neighbours (4.5 yd) inside the dodge's 5 yd trigger,
  so they leave their places until it steps clear.
- The bomb blast timing is read off the DBC, unconfirmed (`--dodges` blast rows).
- A riding tank that exits picks him up only once within 30 yd of him; a dead holder in 10-man leaves him
  loose that long.
- A riding carrier finding no clear spot by its slash target still draws its receiver into a puddle. The
  driver's spots clear puddles only, not bomb gas or blasts.
- Revitalize's rank on the fork's restoration druids is unchecked in game; without it the Rejuvenation
  duty gives the abomination no energy.
- A pickup exit throws the abomination's energy away (a new one starts at 0; a spit costs 45, 12 eats).
  The full ride keeps the raid hit up through all of P1-P2.
- A released driver walks to the table from where it stands: with the 5 s drink and the drive back, a new
  pair lies uneaten for about 13-18 s.
- Humans hold no duty; carriers among them are avoided.
- Energy leaves the abomination only by a 45 energy spit, so at full energy its eats waste theirs, the core
  casting Eat Ooze all the same (`Spell::CheckItems`' full-power check covers player item casts only).
- The 25H transition cloud, hit only by the Gas Variable half until he resumes, outlives the transition:
  on `55efd424b` (30 pulls, the pre-stack by his table) none died before he resumed about 40 s after 80%,
  keeping a median 73% health (53-95); 16 died a median 52 s after spawning (42-112), the rest outlived
  the pull. A median 3 of the 12 living Gas Variable bots stood within 30 yd of it until he resumed,
  dealing a median 26% of its damage, most of the rest landing after; the first kiter ran a median 36 yd
  off the stack's middle, and 1-2 spits hit it in the 52 s after 80%. The videos': dead within about
  40 s, four spits. With the pre-stack on the disc (`6bfeb8f2b`) a median 9 Gas Variable bots stood
  within 30 yd, yet it kept a median 67% as he resumed, dead before then in 3 of 29. With nobody waiting
  (`910f38ce5`) the transition's first 50 s killed 186 (259). With one spit in
  hand at 80% (a median 71 energy, 55-99, on `6a0189be0`) its re-pick about 24 s after the first bloat runs
  unslowed (27 of 30 on `c65fdb234`), then it re-picks every 6-12 s as its kiters die, and nothing
  refills the abomination before the puddles resume 49 s after 80%, so early P2 clouds chase unslowed
  too. The energy hold ends at 90 or its cap, and a P1 cloud spit in the push from 84%
  spends 45 of it again: meeting 80% with a median 99 energy on `fecf2eaa0`, the re-pick still ran
  unslowed in 8 of 30.
- A bloat landing on an ooze sharer lets the eruption throw it, up to 27 yd, toward its cloud before it can
  leave.
- A cloud of the 35% transition still alive as he returns chases unslowed in P3: no abomination slows it. On
  `18506d3c4` and `24171ceaa` 8 of 20 such chases caught their kiter, 63 dead.
- An ooze stacker stepped off a blast or goo shares no eruption until it lands, nor does one holding
  short of one on its walk in (2 s at most). By his table the room's 42 yd keeps the step-out out of
  the alcove and at least the victim's yards past 42 off it, about 10 at the table.
- A place's reach is judged only while its aim stands still: a healer keeps its place while the player
  he hits walks, a ranged bot while its ooze chases a victim.
- A bot whose straight walk to W passes inside his clearance, or with the leader out of the lab, takes no
  opening stand; the readiness gate does not delay DC's engage, so a raid not ready at it runs to W at the
  pull.
- On normal, Tear Gas stuns the rider at 35%, so what it hasn't eaten of the saved slime since 37% stays.

## Test runs

Scenario `icc-putricide` ([raid test runs](../../systems/raid-test-runs.md)): Festergut and Rotface set
done and despawned (a pull of theirs sends him to watch), his state back to not started so he resets
attackable; the raid drops in his lab at (4356.6, 3185, 389.4) and DC engages him on the main tank. Zone
buff off, but at 30% on heroic from `72e8bfe59`, the runner putting it on every member and pet. Two tanks
and five healers at 25, two and two at 10; 25N and 25H first, the 10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design
are clean: a kill with at most 5 deaths; and every `--guide` line passes in every pull it applies to.

**Baseline** `f1cd37a61`, the video guide's tactics, five healers, 30 pulls at 25N and 30 at 25H: 25N
killed 8 (clean A 2, B 2, C 4 of 10, at 9:07-9:47 with 0-4 deaths); 11 of its 22 wipes ran past the 10 min
berserk. 25H wiped every pull at 2:20-4:28 (1:40-3:13 on `6e62e1cd2`). Deaths by the blow, 25N: his melee
363 (191 on `6e62e1cd2`), Expunged Gas 142 (200), Ooze Eruption 47 (208), Mutated Slime 42, Gaseous Bloat
25, Mutated Plague 24 in 5 pulls, Malleable Goo 18, Transformation 16; 25H: Expunged Gas 256 (319), Eruption
254 (274), Transformation 161 (73), Bloat 100, his melee 99, Unbound Plague 25, Adhesive 21. `--guide`, 25N
and 25H passes: gate 3 and 0 (25 and 23 fail, an add up at a crossing), ride 28 and 17, smallest puddle 22
and 10, table side 30 and 29, green side 29 and 23, P3 route 5 of 24 (25N), Hand of Protection 21 of 21,
Feign Death 18 of 25 and 13 of 18, receivers 30 of 30 (25H). On `6e62e1cd2` first deaths came a median
2:22-3:24 per design on 25N, in P2, and 1:00-1:09 on 25H, in P1. The ooze erupts a median 2 s after
its adhesive lands, and its next adhesive lands 4 s after the eruption. Healers never fell under 20% mana
alive and cast a median 93% (25N) and 100% (25H) of their time on `6fb528b18`, mostly group heals
(`a0320f695`), so they lack healing per second, not mana or heal choice. With the raid's mean health under
80% they walk 54-61% (25N) and 48-57% (25H) of the time (70% and 72% on `a0320f695`), healing about half as
much a second as standing. On `b377e9b0b`, up to the first death, the raid hit ticked 62-68% (25N) and 59-65%
(25H) of the time (44% and 40% on `d98c29b4a`, 90% and 72% driving all of P1-P2 on `3a80eba9f`), and
eruption deaths came at a median 42-57% (25N) and 44-52% (25H) health (28-34% and 39-43% on `a0320f695`).
`f094c7a60` (covers, wall tanking, a Nitro budget and him as a kite hazard) killed nothing: 25N Expunged Gas
553 (18.4 a pull), 25H never past 80%; its kite changes are backed out. Its wall drag and pets pass nearly
every pull, the first puddles at a wall 35 of 60 (2 on `f1cd37a61`). `f6aff54e5` (those kite changes
backed out, every dodger clear of a re-picking cloud, covers dealt on the adhesive cast) killed nothing
either, melee wearing Giant Slayer: 25N closest 34-36% per design, Expunged Gas 338 (11.3 a pull), 25H
closest 79%, Eruption 228. `f12edcb70` (Divine Sacrifice read off the adhesive's channel, Nitro Boosts
once the kite walk is accepted, kite legs through puddles to a clear end, casts woken; melee wearing
Berserking) killed nothing: 25N closest 12-32% per design, median 6:36, Expunged Gas 433 (14.4 a pull),
his melee 191, Bloat 77, Eruption 72; 25H closest 76-78%, median 2:35, Expunged Gas 261, Eruption 216,
Transformation 143, Bloat 118, Slime Puddle 61. Divine Sacrifice and Nitro Boosts pass every pull.
`5d8570dba` (kite legs wading into puddles and bomb gas before turning back, the gate's lead from the last
add's kill rate) killed nothing: 25N closest 11-50% per design, median 6:13, his melee 179, Eruption 153,
Bloat 149, Expunged Gas 138 (4.6 a pull); 25H closest 78-79%, median 2:45, Eruption 265, Transformation
191, his melee 144, Bloat 125, Slime Puddle 78, Expunged Gas 77. Kiters now escape the cloud but die before
the chase ends (187 of 333 25N chases, 162 of 200 25H), 149 and 125 of them to their own ticks.
`852104884` (the same code) killed nothing: 25N closest 7.5-30% per design, median 7:10, four wipes at the
berserk; his melee 213, Bloat 168, Eruption 150, Expunged Gas 137 (12 pulls), Transformation 124; 25H
closest 79%, median 2:56, Eruption 290, Transformation 163, Expunged Gas 126 (8 pulls), his melee 123, Bloat
115. Kiters died in 213 of 361 25N chases and 153 of 195 25H, healed a median 30% and 12% of their health
pool during the chase (survivors 70% and 92%) with a healer in reach 56% and 83% of the time.
`347e9b710` (a riding tank's exit waiting out a pending rise, `close` on a far cloud) killed nothing: 25N
closest 3.6% (A; B 47%, C 18%), median 6:58, his melee 214, Transformation 169, Bloat 168, Eruption 161,
Mutated Slime 94, Expunged Gas 62 (7 pulls); 25H closest 79%, median 2:50, Eruption 263, Transformation
225, his melee 174, Bloat 109, Expunged Gas 59 (8 pulls), Slime Puddle 54. No exit followed a tank that
rose within 1 s (54 of 66 on `852104884`); catches above 2 stacks 19 (23). Kiters died in 224 of 362 25N
chases and 154 of 191 25H.
`ab30657c7` (every bloated kiter healed first, the driver out of other puddles, the gate on heroic only)
killed nothing: 25N closest 27% (A; B 42%, C 35%), median 6:30, Expunged Gas 259 (22 pulls; 62), his
melee 171, Eruption 145, Transformation 117, Mutated Slime 99, Bloat 97 (168); 25H closest 79%, median
2:41, Eruption 279, Transformation 197, his melee 163, Expunged Gas 89, Slime Puddle 87, Bloat 73. 25N
catches 10 to 24, 18 of them after 4.7 s or more, mostly unslowed; 13 caught kiters had taken more bloat
damage than their health, healed through it. Kiter deaths in slowed chases 197 to 129 (25N). The
driver's puddle damage off its meal 32% to 29% (25N) and 32% to 24% (25H): slashing and idle 15% to 6%,
but drawing the reserve 10% to 17% (Known gaps). Feign Death fails 1 of 44 pulls, Blink 2 of 57.
`eb505e4c1` (heal first only on a slowed cloud's kiter, Ice Block blocked for kiters) killed nothing: 25N
closest 5.2% (C; A 35%, B 46%), median 6:07, his melee 205, Eruption 182, Mutated Slime 127,
Transformation 126, Expunged Gas 124 (14 pulls; 259), Bloat 106; 25H closest 79%, median 2:41, Eruption
280, Transformation 222, his melee 157, Bloat 110, Slime Puddle 71, Expunged Gas 46. Unslowed chases
healed first 1 of 49 (32 of 48), 25N catches above 2 stacks 17 (24). Kiters died in 119 of 242 slowed 25N
chases and 107 of 138 25H, with 2 healers in reach a median 47% and 53% of a slowed chase (`--chases`).
The abomination died to Slime Puddle in 11 25N and 9 25H pulls; 1219 of 5620 25N eats came at 96+ energy.
`72e8bfe59` (a slowed cloud's kiter holding or legging toward its healers; 25H with the 30% zone buff)
killed nothing: 25N closest 0.5% (A; B 5%, C 3.1%), median 8:38, his melee 378, Mutated Slime 189,
Eruption 92, Transformation 70, Mutated Plague 50 (5 pulls), Expunged Gas 49, Bloat 48; 25H closest 20% (C;
A 33%, B 36%), median 4:33, Expunged Gas 254, Eruption 202, his melee 144, Transformation 141, Slime Puddle
61, Bloat 56, Unbound Plague 31. Slowed chases had 2 healers in reach a median 85-100% per pull (47% and
53%); kiters died in 37 of 184 slowed 25N chases (119 of 242), and in 51 of 186 25H with 12 more caught, 1
thrown into its cloud by an eruption while kiting and 1 just before its bloat landed. 25N catches above 2
stacks 9, all unslowed (17). A Mutated Plague heal set the bots back to P2 in 11 pulls.
`50b75b0cb` (two slot healers, no eat past 100 energy, the phase never falling back) killed nothing: 25N
closest 18% (C; A 34%, B 44%), median 5:58, Mutated Slime 225, Expunged Gas 151, his melee 146, Eruption
128, Transformation 104; 25H closest 12% (A; B 36%, C 34%), median 6:12, Slime Puddle 204, Eruption 146,
Transformation 129, his melee 118, Expunged Gas 108, Malleable Goo 73.
`bb27ea40b` (the animated guide, decisions 235-242) killed nothing: 25N closest 72% (B; A 74%, C 73%),
median 3:10, Mutated Slime 337, Transformation 174, Eruption 136, his melee 119, Expunged Gas 64; 25H
closest 78% (A, C; B 79%), median 2:56, Slime Puddle 359, Eruption 204, Transformation 153, his melee 70,
Expunged Gas 43. Held pairs flood the room (Known gaps): `--puddles` finds 58 of 293 25N puddles (25H 43
of 273) gone by the pull's end against 410 of 574 (398 of 536) on `50b75b0cb`, a median 6.5-7 live at
2:00 (2), the biggest at 28 yd, with about 25 eats a minute on both builds. The spot leaves his table as
they foul it, so 236 fails 60 of 60 and the heroic pre-stack 16 of 16.
`fffd5c2d1` (slot healers stepping out of eruptions, Blink up to ±90 degrees) killed nothing: 25N closest
65% (A; B 74%, C 67%), median 2:53, Mutated Slime 349, Eruption 186, his melee 159, Transformation 106,
Expunged Gas 56; 25H closest 78% (C; A, B 79%), median 2:54, Slime Puddle 339, Eruption 248,
Transformation 147, his melee 81. Healers off the ooze stack fail 22 pulls (48), Blink 8 (11). The held
pairs still flood the room: 58 of 282 25N puddles (25H 40 of 272) gone by the pull's end, a median 7 live
at 2:00, a held pair reaching 30-32 stacks; in heroic the spot ends on 30, 82 yd from him.
`7f46b4b07` (decision 252, each puddle eaten as it lands; the slash on anything in reach while eating)
killed 2 of 30 25N, both B (clean, 2-3 deaths at 7:57-8:16), closest A 0.2%, C 4.7%, median 8:04, 25 pulls
reaching P3; 25H none, closest 30% (A, C; B 70%), median 3:23. Deaths, 25N: his melee 301, Mutated Plague
270 (15 pulls), Expunged Gas 81, Mutated Slime 78 (349), Eruption 46 (186), Choking Gas Explosion 41; 25H:
Expunged Gas 434 (28 pulls), Eruption 140 (248), his melee 117, Transformation 97, Bloat 79, Slime Puddle 21
(339). A median 0 puddles live at 2:00 (7); 252 fails 2 of 60 (60), 236 2 (59), the slash 1 (23). In P3
the braked off-tank stood still as the holder dragged him: no other tank within 30 yd at 69 of 277 25N
applications after the first, stacks peaking at 4-8.
`8a026e2a0` (a P3 bot tank off him walking back into taunt range) killed 8 of 30 25N, all clean (A 3, B 1,
C 4, 0-1 deaths at 7:22-8:08), closest wipes A 4.6%, B 2.9%, C 3.3%, median 8:08, 27 pulls reaching P3;
25H none, closest 1.7% (A; B 33%, C 30%), median 3:33. Deaths, 25N: Mutated Plague 266 (14 pulls), his
melee 157 (301), Expunged Gas 119, Mutated Slime 68, Choking Gas Explosion 24; 25H: Expunged Gas 395 (434),
Eruption 137, Transformation 120, his melee 109, Bloat 82. Off-tank in taunt range fails 10 of 27 25N pulls
(23 of 25), 13 of 292 applications (69 of 277), stacks still peaking at 4-7. 14 of 18 25N catches came in
P3 from a cloud left from 35%, and 18 of 27 25N pulls met 35% with an add up or an experiment cast. On 25H
a P1 cloud took a spit from 82% to 80% in all 30 pulls, the abomination met 80% with a median 65 energy
(30-99), and the transition cloud's re-pick ran unslowed in 29 of 30.
`ba5375e96` (decisions 280 and 281, a braked bot's pets sent off him in the gate's hold) killed 11 of 30
25N, all clean (A 5, B 3, C 3, 0-4 deaths), closest wipes A 2.1%, B 0.8%, C 1.8%, median 8:25, one wipe
past the berserk; 25H none, closest 39% (A; B 77%, C 73%), median 3:10, his health a median 78-80% per
design (71-73%), 7 pulls never reaching 80%. Deaths, 25N: Mutated Plague 227 (12 pulls), his melee 127,
Mutated Slime 61, Expunged Gas 56 (119), Eruption 40, Choking Gas Explosion 32; 25H: Expunged Gas 353
(395), Eruption 216, Transformation 129, his melee 83, Bloat 51, Slime Puddle 48. With no spit from 82%
the P1 cloud caught 41 of 67 chases to 80% (0 of 31), 209 deaths; the driver met 80% with 99-100 energy
in most pulls and ate nothing full, 252 failing 10 (1). 25N P3 catches 15 to 5; `no add at a
transition` failed 13 of 25 (18 of 27), its passing pulls killing 9 of 12 against 2 of 13. The 25H hold
lost him a median 1.25% per 45 s (2.2%). Off-tank in taunt range failed 9 25N pulls and 18 applications,
16 after a reach walk and a dodge.
`9423e1ad5` (decision 280 backed out, a reach-walking P3 tank wading puddles) killed 15 of 30 25N, 14
clean (A 3, B 5, C 6), closest wipes A 1.1%, B 15%, C 2.5%, median 8:10, 6 wipes in P2 at 4:30-6:17 and
2 past the berserk; 25H none, closest 12% (C; A 35%, B 36%), median 3:47, his health a median 69-73% per
design, 1 pull never reaching 80%. Deaths, 25N: his melee 143, Mutated Plague 118 (227), Eruption 58,
Malleable Goo 40 (6 pulls), Mutated Slime 38, Expunged Gas 33; 25H: Expunged Gas 363 (353), Eruption 154,
Transformation 120, his melee 113, Bloat 79, Slime Puddle 20 (48). From 82% to 80% 1 of 31 chases was
caught, all slowed (41 of 67); the transition re-pick and early P2 clouds chased unslowed 143 times, 41
caught, 321 deaths. Off-tank in taunt range failed 4 25N pulls and 7 of 273 applications (9, 18). The
driver took 2,108k Slime Puddle from puddles it wasn't eating (18,783k from its meals), 72% of it at a
meal's centre; with its bloat above 2 stacks a slowed kiter fell back to an unslowed leg in 23 of 136 25N
and 24 of 110 25H slowed chases, 4 of the 7 slowed catches (`--chases` `boxed`).
`28862ec37` (the driver eating from the meal spot least inside other puddles, slowed kites ranking ends
with an onward leg first) killed 13 of 30 25N, 12 clean (A 5, B 4, C 3), closest wipes A 1.3%, B 6.5%, C
6.8%, median 8:27, 3 wipes in P2 at 3:50-6:07 and 1 at the berserk; 25H none, closest 31% (A; B 41%, C
69%), median 3:32. Deaths, 25N: his melee 176, Mutated Plague 115, Eruption 64, Malleable Goo 56 (13
pulls), Mutated Slime 51, Expunged Gas 49; 25H: Expunged Gas 471 (363, every pull), Eruption 132,
Transformation 115, his melee 83, Bloat 60. Boxed slowed chases 19 of 156 25N and 14 of 98 25H, slowed
catches 5 (7), 3 of them a kiter at the rim flipping legs 150-300 ms apart as the cloud closed. Of 67
eruption hits on slot healers, 65 came 3.0-4.2 s after the ooze's adhesive cast began: a pick within its
reach, so the victim, and with it the old hazard, was known at most 1 s before. 25N P3 opened at his
table, a puddle fouling it 6-61 s after his first swing (by 35% in 3 pulls); 239's old reading failed 26 of
26 25N pulls reaching P3. The driver's Slime Puddle off its meal fell from 2,108k to 1,794k, 1,115k of
it from a puddle covering every spot it could eat its meal from.
`6fc91c3e1` (slot healers keeping 12 yd off an idle ooze) killed 13 of 30 25N, 11 clean (A 5, B 1, C 5),
closest wipes A 1.3%, B 0.2%, C 3.8%, median 8:05, 2 wipes in P1 at 1:58-3:21 and 3 in P2 at 3:53-5:37;
25H none, closest 15% (C; A 31%, B 34%), median 3:55. Deaths, 25N: his melee 185, Mutated Plague 93,
Mutated Slime 81, Expunged Gas 73 (4 pulls), Transformation 34, Choking Gas Explosion 26; 25H: Expunged
Gas 380 (471), Eruption 158, his melee 97, Bloat 85, Transformation 84. Healers off the ooze stack failed 1
pull (16). In both P1 wipes and 25H's earliest (82% at 2:09) the driver channelled a Ritual of Souls
click from before the pull to 30-31.5 s, its drink walk refused for the cast, and first rode at 0:47-0:48
(about 0:17 elsewhere). 25H clouds caught 50 of 160 unslowed chases and 4 of 131 slowed (25N 3 of 20 and
3 of 133); slowed catches 7 (5), boxed slowed chases 18 25N and 29 25H (19, 14), and 7 kiters died with
10 or fewer of the raid dead (2).
`c65fdb234` (the driver cutting a held cast to drink, no heroic P1 ooze spit, the onward-leg rank backed
out) killed 13 of 30 25N, all clean (A 5, B 1, C 7), closest wipes A 3.4%, B 0.6%, C 1.2%, median 8:46, 3
wipes in P2 at 2:49-5:39 and 3 B wipes past the berserk; 25H none, closest 27% (C; A 30%, B 68%), median
3:52. Deaths, 25N: his melee 215, Mutated Plague 147, Mutated Slime 56, Expunged Gas 54, Malleable Goo 27;
25H: Expunged Gas 488 (380), Eruption 109, Transformation 96, his melee 88, Bloat 70. Every first ride
came by 0:17.2, no heroic P1 ooze was spat, and the 25H driver met 80% with a median 71 energy (59-99),
the transition re-pick still running unslowed in 27 of 30. Slowed catches 10 (7), 5 of them killing 15-23
with the kiter boxed; kiters dying with 10 or fewer of the raid dead 3 (7); boxed slowed chases 21 25N and
34 25H, so boxed doesn't track the rank. In 25N P3 the spot moved 4.7 times a minute and the holder walked
him with its back turned 36% of the time held (24-47% a pull), taking 0.74 swings a second at 19.1k
against 0.51 at 13.3k (`--drag`).
`6a0189be0` (a new spot counting each puddle nobody eats at its size 15 s on) killed 8 of 30 25N, all
clean (A 2, B 3, C 3), closest wipes A 1.5%, B 0.7%, C 2%, median 8:26, 8 wipes in P2 at 35-57% (opened
by Expunged Gas 3, Malleable Goo 3, bomb gas 1, an eruption 1) and 2 past the berserk; 25H none, closest
26% (B; A 30%, C 33%), median 3:36. Deaths, 25N: his melee 173 (24 pulls), Mutated Plague 173 (11),
Mutated Slime 85 (17), Expunged Gas 79 (5), Eruption 68, Choking Gas Explosion 35; 25H: Expunged Gas 415
(27 pulls), Eruption 165, his melee 119, Transformation 103, Bloat 59. In 25N P3 the spot moved 3.4 times
a minute (4.7) and 95 yd a minute (114), but a median 24 yd a move (20), off 34 48-81 yd; Mutated Slime
deaths with a tank up rose from 15 to 39, 3-10 s after such moves, and the holder still walked him
behind it 33% of the time held. No Ritual of Souls channel ran past the pull's first second. The 25H
driver met 80% with a median 71 energy (55-99), 6 pulls spat an ooze in the transition, and from 82% only
10 of 30 drivers reached 90 energy before 80%.

`67d59dd12` (decisions 303 and 306: the heroic 82% hold waiting for the driver's 90 energy, no transition
ooze spit; a fouled P3 spot moving to the clear one nearest it, the holder backing him) killed 17 of 30
25N, 16 clean (A 8, B 2, C 6), closest wipes A 3.2%, B 2.8%, C 4.5%, median 8:26, 5 wipes in P2 at 41-68%
and 8 in P3; 25H killed 2, the first heroic kills (icch28 A, 1 death at 7:48; icch6 C, 3 at 8:03),
closest wipes A 25%, B 28%, C 26%, median 5:18, 11 wipes in P3. Deaths, 25N: his melee 119 (16 pulls),
Mutated Plague 72 (9), Expunged Gas 51 (5), Eruption 41, Mutated Slime 37, Choking Gas Explosion 33 (8),
Malleable Goo 33 (10); 25H: Expunged Gas 345 (21), Eruption 183 (24), his melee 110, Transformation 74,
Bloat 56. The 25H driver met 80% with a median 91 energy (A 93, B 77, C 99; 71); of 5 transition ooze
spits, 3 came 0-106 ms after 80%, before his hook turned him passive, 2 others 2.4-3.4 s before his first
swing, after he turned aggressive. In 25N P3 the holder walked with him behind a median 12% of the time
held (33%), the spot moving 4.9 times a minute (3.4) but 84 yd a minute (95). B trails A and C on its
roster: he lost a median 0.198% a second in P1 (A 0.232, C 0.224) with add lives alike, B's P3 tanks took
13.7k (warrior) and 16.6k (bear) a second holding (A 10.0-11.1k, C 10.6-14.2k), dying 77-100 s into P3
(103-137 s), and its 25N stackers took 51 bomb and goo hits (A 24, C 41).

`fecf2eaa0` (decision 316, the heroic gate from 84%; the ooze stack point clear of bombs and goo within
4 yd of the victim; the transition ooze hold from 80% itself) killed 18 of 30 25N, all clean (A 7, B 6, C
5), closest wipes A 3.7%, B 1%, C 0.1%, median 8:03, 3 wipes in P1-P2 at 65-74% opened by Expunged Gas
and 9 in P3 losing the Mutated Plague race (P3 lasting 2:34-2:53, 1:51-2:26 in kills); 25H killed 1
(icch16 A, 5 deaths), closest wipes A 24%, B 32%, C 69%, median 4:09, 24 wipes at 62-80%. Deaths, 25N:
Mutated Plague 175 (10 pulls), Expunged Gas 71 (4), his melee 65 (19), Mutated Slime 37, Choking Gas
Explosion 10, Malleable Goo 10; 25H: Expunged Gas 322 (22), Eruption 161, Transformation 101, his melee
98, Bloat 81, Slime Puddle 80 (14 pulls; 28 in 8). Bomb and goo hits on ooze stackers fell 181 to 63, in
8 pulls (20). 11 25H pulls met 80% with an add up (16), the driver at a median 99 energy (A 99, B 98.5,
C 99), the transition re-pick still unslowed in 8. The holds from 84% stretched 85% to 80% to a median
~95 s (~65) and left the driver over 96 energy 13.5% of its snapshots (3.5%), so pairs landing then
grew uneaten through the transition (Known gaps). All 9 transition ooze spits came after he turned
aggressive, 0.5-6.1 s before his first swing.

`9afb6ab40` (the heroic transition ooze hold until he is back in melee reach) killed 18 of 30 25N, 17
clean (A 4, B 6, C 7), closest wipes A 0.2%, B 0.3%, C 2.6%, median 7:52: 4 wipes opened by goo on the
ooze stack, 2 at 34-35% by a cloud left from 35%, 2 by P1-P2 Expunged Gas and 4 in P3; 25H killed 3, all
C (icch6 6 deaths, icch21 and icch30 3), closest wipes A 10%, B 48%, C 45%, median 4:34. Deaths, 25N:
Expunged Gas 88 (4 pulls), his melee 73 (15), Mutated Plague 50 (3; 175), Malleable Goo 49 (5; 10),
Eruption 41 (8), Mutated Slime 30; 25H: Expunged Gas 256 (17; 322), Eruption 141, Transformation 127, his
melee 103, Slime Puddle 91 (13), Bloat 56. Transition ooze spits 2 (9), both with his victim already in
his reach; the re-pick unslowed in 8 pulls (8). 95 of 136 blast and goo hits on ooze stackers came with
every point within 4 yd covered.

`55efd424b` (decisions 317, 318 and 320: the gate from 39%; ooze stackers stepping out of a blast or goo
covering every point within 4 yd; the full driver eating the newest pair) killed 15 of 30 25N, all clean
(A 5, B 4, C 6), closest wipes A 2.9%, B 0%, C 7%, median 8:59 (kills 8:54), 3 wipes in P1-P2 and 12 in
P3, 5 lasting past 9:30; 25H killed 2, both A (icch4 2 deaths, icch10 0), closest wipes A 13%, B 26%, C
30%, median 4:47, 8 pulls reaching P3 (5). Deaths, 25N: his melee 143 (16 pulls), Mutated Plague 129
(9), Expunged Gas 97 (8), Mutated Slime 50, Eruption 23 (41), Malleable Goo 12 (49); 25H: Expunged Gas
418 (27; 256), his melee 104, Bloat 100, Transformation 96, Eruption 92 (141), Slime Puddle 12 (91). The
39% hold ran to its cap (Known gaps): P3 began a median 6:57 (5:54), and clouds left from 35% made 6 of
9 25N catches. Ooze stacker blast and goo hits fell 136 to 53, 20 of them on a victim by his table with
no ring point in the room. 252 failed 0 (11), 237 stacked before the pick 3 (20), the driver meeting 80%
with a median 90.5 energy (98.5).

`6bfeb8f2b` (the stack's walk-in held short of blasts and goo; decisions 325, 330 and 331: one saved
puddle, the 80% pre-stack on the disc's north-east edge, the gate from 37%) killed 20 of 30 25N, all clean
(A 7, B 5, C 8), closest wipes A 1.9%, B 0.3%, C 1.1%, median kill 7:58 (8:54), 4 wipes past 9:30 (5); 25H
killed 1 (icch2 B, 5 deaths), closest wipes A 15%, B 23%, C 14%, median 4:49, 13 pulls reaching P3 (8), 17
wiping at 72-82%. Deaths, 25N: Mutated Plague 102 (7 pulls), his melee 87, Mutated Slime 55, Expunged Gas
53 (3), Eruption 17; 25H: Expunged Gas 375 (26; 418), his melee 129, Eruption 125, Transformation 82,
Bloat 65, Slime Puddle 34. 325 failed 0 of 29 25H pulls, 252 0, 237 stacked before the pick 7 (3). The
driver met 80% with a median 100 energy (90.5); the transition cloud had a median 9 Gas Variable bots
within 30 yd (3) but kept a median 67% health as he resumed (73%), dead before then in 3 of 29, with 2
spits in the 52 s after 80%; the transition's first 50 s killed 273 (132), 10 pulls wiping there. `no add
at a transition` failed 24 of 29 25H pulls (16) and 9 25N (13): with the lead read off the last add's
kill rate every heroic hold reached its cap. `9aed8c1b4` (upstream merges, the same Putricide code, 25N
only) killed 20, all clean (A 7, B 6, C 7), closest wipes A 1%, B 1.1%, C 3.6%; Mutated Plague 102, his
melee 101, Mutated Slime 43, Expunged Gas 42.

`0da797d16` (decisions 341-345: the heroic 83% opening with the 80% lead off his loss, him tanked at the
meal's edge, kite boosts within 8 yd of the cloud, Rejuvenation on the abomination, pre-pull Demonic
Circles) killed 22 of 30 25N, 20 clean (A 7, B 4, C 9), closest wipes A 2.1%, B 0.5%, C 6.4%, median
8:37, 5 wipes past 9:30 and 2 at 33% to Expunged Gas; 25H killed 2 (icch13 A, 3 deaths; icch17 B, 1),
closest wipes A 0.1%, B 30%, C 3.1%, median 4:56, 18 wiping at 62-86%. Deaths, 25N: his melee 91 (9
pulls), Mutated Slime 59, Expunged Gas 48 (2), Mutated Plague 31 (102); 25H: Expunged Gas 232 (375),
Eruption 220 (125), his melee 130, Transformation 111, Mutated Plague 57, Bloat 50. 25H `no add at a
transition` failed 19 (24); damage dealers hit him in 10-49% of 341's open span (0-2%); he stood within
6 yd of the meal's edge at 5-37% of eats, a median 7.5-14 yd off (0-13%, 13-20 yd); Rejuvenation
covered 32-84% of the ridden snapshots (no cast); 2-3 of 3 warlocks had a circle at the pull (none).
The 80% transition's first 50 s killed 259 (273). His first target was a warlock's Felguard in 50 of 60
pulls, a tank in 9; damage dealers' first damage came a median 5.6 s in; in P1-P2 the ranged and
healers moved 30% (25N) and 38% (25H) of their time, 135 and 172 yd a minute, and ranged off a stack
stood past 30 yd of every live ooze in 43% and 38% of snapshots.

`910f38ce5` (decisions 360, 361, 362 (c), 364 and 365, pets held at the pull) killed 26 of 30 25N, 25 clean
(A 9, B 7, C 9), median kill 7:44, its 4 wipes A 51% and B 1.5-6.3%; 25H killed 8, all clean (A 2, B 2, C
4), median kill 8:12, closest wipes A 18%, B 6.3%, C 8.2%, 8 wiping at 71-78% and 13 from 35% on. Deaths, 25N:
his melee 68 (14 pulls), Mutated Slime 27, Mutated Plague 26 (2), Expunged Gas 14, Choking Gas Explosion
14; 25H: Expunged Gas 301 (18), his melee 129, Eruption 101 (220), Mutated Plague 47, Transformation 39
(111), Bloat 31, Unbound Plague 19. 25H wipes followed a caught cloud: 28 of 294 chases caught, killing 302,
19 of them after 35%. In P1-P2 casters and healers moved 18% (25N) and 29% (25H) of their time (30, 38),
ranged in reach of a live ooze in 83% and 84.5% of snapshots off a stack (57, 62). First damage stayed at
5.6 s, the raid still at the entrance at the pull in 29 of 60; his first target was no tank in 10 (51).

`18506d3c4` (decisions 374-380: the wall opening, one wall slime kept, the hold by the ooze's spawn, the
planned kite, the way round a slime, phase 3 without a stack) killed 26 of 30 25N, 25 clean (A 8, B 8, C 9),
median kill 7:45, its wipes A 7.3% and 11.5%, B 5.7% and 11.4%, all in phase 3; 25H killed 10, 8 clean (A 2,
B 3, C 3), median kill 7:46, closest wipes A 2.3%, B 7.9%, C 27.8%, 11 wiping at 31-34% and 3 at 72-79%.
Deaths, 25N: his melee 62, Mutated Slime 51 (all phase 3), Mutated Plague 18; 25H: Expunged Gas 256 (14
pulls), his melee 100, Eruption 93, Mutated Plague 66 (5), Slime Puddle 44 (43 in phase 3), Transformation
36, Bloat 19, Unbound Plague 14. 25H caught 17 of 256 chases, 13 of them slowed ones in the heroic
transitions. Every pull stood on W at the pull and kept its wall slime to 35%; damage dealers' first damage
came inside 4.5 s in 53 of 60. A phase 3 pocket between grown slimes held bots turning back and forth in
all four 25N wipes. His first target was a healer or ranged bot for 0.2-2 s in 14 pulls, 52 yd off, and he
hit none: a tank had him first each time.

`24171ceaa` (decision 414's kiter rule, poor routes planned again, bots leaving floor the slimes close, no
Killing Spree on a kiter, no gate hold within 1% of a crossing; 23 valid pulls at 25H and 5 at 25N, the rest lost
to server freezes) killed 9 25H, 7 clean, median kill 7:27, closest wipes 0.2% and 1.2%, and 4 of 5 25N, all
clean, median 7:55. Deaths, 25H: Expunged Gas, Mutated Plague and his melee 95 each, Eruption 87, Transformation
20, Slime Puddle 19, Malleable Goo 18, Unbound Plague 9; 25N: his melee 31, Malleable Goo 3. The 14 25H wipes by
first cause: an experiment's add up as he crossed 7, a caught cloud 2, a tank dead as he returned at 35% 2, phase
3 too slow 2, an ooze living 60 s at 35% 1. 10 of 205 25H chases were caught above 2 stacks, 3 of them slowed
ones in the transitions. Casters and healers moved 25% (25H) and 16% (25N) of P1-P2, 120 and 76 yd a minute.

**Open**, ranked by pulls missed on `24171ceaa` (25N of 5, 25H of 23), slime sizes read as corrected; the 422
lines read changes built after it:

1. 422.2 to 422.6 in 22-23 of the 25H pulls each, 361 casters and healers still 26 (3, 23), 376 held by the
   ooze's spawn 22 (3, 19), 422.7 saved slime kept small 22 (5, 17), 378 kiters keep their way 21 (2, 19).
2. 414 kiter off the ooze group 14 (25H), 422.1 no third add 11 (2, 9), 344 Rejuvenation 9 (25H), 240 Blink 9
   of 19 (25H), plague holders healed 9 (2, 7), 378 gas clouds kited 8 (25H), 379 round a slime 8 (1, 7), 341
   hit him to 83% 7 (25H), kiters healed 6 (25H).
3. 25H: 237 melee off a picking cloud and 380 Unbound Plague deaths in phase 3 5 each, 364 first damage 4, 375
   energy at cloud picks, stack out of blasts and goo and Divine Sacrifice 3 each, 303, 239 by his table and
   off-tank in taunt range 2 each; 25N: 242 slash 2, 374 on the wall 1; the rest 0-1.
4. Phase 3 race: his tanks die (`--ahead`), or the raid runs out of dry floor from about 65 s in (no line).

**Next pulls should show** (`--ahead --window`, 25N in our gear): a tank dead from 60% or more in 3 of 30 pulls at
most, a heal under way at half his swings of 8k or more; back out under 23 kills of 30 (25H under 6), under 65%
healer mana 45 and 90 s into P3 (25H 45% at 90 s) or over 2 raid deaths a pull before the first tank's (25H 13). At
item level 245 and 226 the replay loses tanks to his swings in 8 and 20 of 64 P3s, 17 and 37 without it.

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
| `pp.plague` | per bot | Carrier `hold`, `clear`, `pass`, `stoned`, `bounce` (heroic P3 through `910f38ce5`); receiver `receive`; `none` |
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

`tools/botobs/bosses/professor_putricide.py`; its banner names declared keys the pull never wrote, sparing
`pp.receiver` and `pp.stoner` on normal: `--phases`, `--bursts` (each Ooze Eruption and Expunged Gas with
its hits, deaths, damage range, victim and the bloat's stacks), `--wear` (up to the first death: damage
taken a second by source, healing, the raid hit's uptime; each eruption death's health before the blow;
with `--bursts` the `--summary`), `--healers` (up to the first death: each healer's time with the raid's
mean health under 80% and above, the share moving and the walks owning it, its healing a second standing
and moving; how much healers move, walk back to a slot and stay, between an eruption and the next adhesive;
up to the first tank death or the pull's end, their time past heal distance of the player he hits and the
share staying), `--adds` (each ooze victim with its stack count, each bloat with its kite branches),
`--abom` (driver, its first drink walk and a cast it held from the pull, duty switches with exits, Slime
Puddle damage on it from the puddle it was eating, from another covering every spot it could eat that one
from, and the rest, Eat Ooze casts at over 96 energy, each ride's span, peak and last energy and end, an
exit holding a spit marked, the tank death up to 2 s
before an exit with its rise within 5 s, each Regurgitated Ooze cast with its cloud's chase, one an exit
cancelled marked), `--puddles` (estimated: 7 stacks at first sight, +1 every 1.5 s to 50, none under Tear
Gas, 3 off per Eat Ooze put on the live puddle nearest the abomination, none past 16 yd of its middle; each
pair's stacks and radius as the next pair shows with the abomination's energy as it landed, the puddles gone,
live puddles every 30 s with the biggest radius, the abomination's share of snapshots over 96 energy),
`--chases` (each bloat: the gap to its cloud as it landed, the spit, the abomination's energy, caught, kiter
dead, ran out or dropped; the gap at the catch; the kite walks turned back against the one before; a healer
putting the kiter first, the share with 2 healers in heal reach and the slowed chases' median of it, overall
and where the kiter died, its Ice Block; `boxed`, a slowed kiter's unslowed legs while its bloat is above 2
stacks, from 2 s after the first spit cast at most 6.25 s before it: an earlier one's slow ends first, so the
bot kites unslowed by design), `--catches` (each caught kiter second by second: its gap, spot, branch, and the
yards to the nearest slime's edge and gas bomb), `--steps` (accepted walks turned back within 3 s and 6 yd of
a slime, the dodge one of the two, kiters aside, by role and the two walks, each streak of 3+, the wades and
the places left as closing), `--transition` (his 85%, 80% and resuming, read off his first swing 10 s or more
after 80%; the ride at 85% and 80% with its energy and end, ooze spits before 80%, the chases and deaths of
the transition's first 50 s; the saved puddle's stacks at 80% and its eats until he resumes; the first cloud
born within 15 s of 80%: its life, dead or despawned with the health it kept, its health as he resumed, the
spits on it, every spit in the 52 s after 80% by target, the living Gas Variable bots within 30 yd of it until
he resumed, the damage on it split by each player's Variable aura, read off `dealt` growth between snapshots
credited to the earlier snapshot's target, and each bloat's kiter's median distance to the living ranged and
healer bots' middle), `--plague` (Mutated Plague peaks, swap elections, each sharer's model range, braked
bots, heroic carriers and their branches, receivers walking in), `--dodges`, `--walks` (encounter walks
refused behind another booking, by the walk holding them; stackers per ooze victim and how many were held up),
`--reach` (ooze stackers by their distance to the victim as the adhesive landed, and how many the eruption
hit), `--spots` (the boss spot, the hold point's moves, each role's share of time in each `pp.stand`),
`--drag` (from his first swing 10 s or more after 35%: the spot's moves a minute, their yards spot to spot a
minute and the longest, and the bot tank he hits walking with him more than 90 degrees off its facing, a
backing holder facing him, against facing him or still: seconds, share, swings, their rate and damage a
second), `--gate` (each hold before a transition split by `pp.gate` state, with his health, the adds and the
abomination's energy as each began; the experiments cast from its start to the crossing and the adds up at
it), `--guide` (one line per guide tactic, pass or FAIL against its rule, a line named by its decision number
reading that decision's tactic: adds or his own (untriggered) experiment cast at 35% and, on heroic, 80%,
`pp.phase`'s rises only (422.1), with `pp.gate`'s hold time and his health lost in it; 341 on heroic his
snapshot spans at 83-84% up to 80% with no add up, the share with living damage dealer bots hitting him (him
their target, `dealt` growing) and the slashes on him; eruptions missing 2 living healer bots (one dead
earlier living again once a snapshot shows its health); the first ride by 30 s and its share up to P3 or the
first pickup exit with spits by add; 344 the ridden abomination's snapshots under 92 energy within 15 s of a
restoration druid bot's Rejuvenation cast on it; 378 chases caught above 2 stacks with their deaths, and the
share with no kite walk turned back; kiters dying with a spit on their cloud in the 20 s before (deaths under
an unslowed cloud apart) with the healers that put a kiter first; the abomination's Slime Puddle damage from
neither its meal nor a puddle covering every spot it could eat that from (`--abom`'s split); 252 each pair
(puddles grouped by first snapshot, a new pair from one seen over 6 s after the last pair's start) ridden from
within 10 s of its landing to the next pair's, every puddle of it gone by then but a saved one (one
`pp.reserve` named unless the next it named is of its pair), which counts with the pair superseding it; 375 a
slime of the first pair saved and alive to 35% (on normal to the 37% gate), its radius shown, and the ridden
abomination's energy at each Gaseous Bloat landing before he resumes from 35%, 45 the bar; 376 his share of
P1-P2 after the first pair, his transition aside, within 12 yd of where the green ooze appears; 342 the melee
bots within 12 yd of him standing inside a slime in P1-P2; 379 the bot-seconds of `--steps`' streaks; 361 the
living ranged and healer bots' moving share and yards a minute over P1-P2 snapshot gaps up to 2 s; 362 the
living ranged bots' P1-P2 snapshots with a live ooze within 30 yd (hunters 35), kiters, rooted victims, Gas
Variable bots and riders left out, judged off a stack; 374 the living bots within 2 yd of W, his target and
the driver left out, in the pull's first snapshot and all up to the first slime, their Disengages and Blinks
before it, and each first slime's distance to W, one with a tank or the driver within 6 yd in the 4 s before
aside; 364 damage dealer bots' median first damage (`dealt` first growing); his first snapshot target in the
pull, no pet, and unless a tank one taking him within 3 s before he hits anyone; 242 Eat Ooze casts with the
abomination's target in reach (8 yd for him, 5.5 for an add) and a Mutated Slash within 1 s either side, n/a
with none in reach; 303 heroic ooze spits in P1, from 80% to whichever comes first 10 s or more after it, his
first swing or his first snapshot with his target within 8 yd (or 10 s after it first shows), and from his
first snapshot at 37% to 35%, and in the 35% transition alike, with the energy at 80%; 377 at the heroic 35%
rise the living ranged and healer bots' median distance to his table at the first Volatile Ooze cast; 414 each
kiter from 3 s into its bloat: its time within 15 yd of another's ooze root (1 s allowed), its accepted walks
heading within 60 degrees of a cloud under 30 yd off and the eruptions that hit it; 237 melee and tank bot
hits on a cloud 2.5-3 s into each Gaseous Bloat cast (the first 1.5 s counted apart), and at each new cloud's
first transition pick the living melee and tank bots without Ooze Variable within 15 yd of it that never hit
it in that first 1.5 s; stackers' bearing off the table side before each eruption; Choking Gas Explosion and
Malleable Goo hits on a bot whose `pp.stack` names a victim, those followed by its death within 0.2 s fatal,
those on a victim with no ring point in the room apart; 239 on heroic his distance to his table at his first
swing 10 s or more after 35% (on normal Tear Gas holds the raid until he resumes), and his share within 30 yd
from then until a puddle's estimated radius reaches within 11 yd of the table, n/a if that comes first, and
share taunts bare while a priest bot that cast Pain Suppression or Penance this pull had cast no Pain
Suppression in 3 min; 380 P3's length from his first swing, the raid's damage a second in it and, on heroic,
Unbound Plague deaths from 35%; 242 the first Bloodlust or Heroism against the last Tear Gas removal within 50
s of 35%, else his first swing 10 s on; eruptions under Divine Guardian and those bare while a Divine Guardian
paladin bot within 26 yd of the victim, at 50% health or more and not driving, had cast no Divine Sacrifice in
its 2 min cooldown; P3 Divine Sacrifice and Aura Mastery casts from 3 stacks; P3 Mutated Plague applications
after the first with no other living tank bot within 30 yd of him 1.5 s before (each unit's own snapshot row
up to 5 s old; no swap precedes the first, which on normal lands 0.1-1.5 s after Tear Gas frees the raid), and
of those the ones where such a tank had an accepted `icc putricide stand` and `icc putricide dodge` walk in
the 6 s before; Mutated Plague holdings ending in a death; erupting oozes a pet was sent on; 343 each Nitro
Boosts, Sprint or Dash speed aura against its bloat's cloud in the snapshot before (20 yd between centres at
most; one with no bloat off a kite); share taunts bare while the sharer was free of Forbearance and the
Avenging Wrath marker and a living paladin bot had cast no hand in 5 min; eruptions on hunters rooted 1 s or
more with no Feign Death in the 30 s before (an adhesive landing in the ooze's reach erupts the same tick);
240 mage and warlock bots rooted 1 s or more with the ooze 15+ yd off, a mage failing with no Blink in the 15
s before or during the root unless no bearing up to ±90 degrees off straight away lands 20 yd on inside the
room's 42 yd and 5 yd farther from the ooze (puddles left out), and any jump landing no farther 1 s on; 345
each warlock bot's first `pp.circle` within 10 s of the pull, and P3 Demonic Circle summons; heroic receivers'
roles; soulstoned carriers that still passed; decision 422's other changes, walks leaving out kiters, riders
and the 2 s after an eruption's hit: 422.2 the ranged and healers' time within 14 yd of home in the heroic
transitions, their yards a minute and the healers within 40 yd of his tank as he returns, 422.3 eruptions on 9
players or fewer (4 at 10) by phase and the called sharers they missed, 422.4 new places a minute by rule in
the phases and Unbound Plague deaths, 422.5 melee yards a minute in P2 and P3, their slime time and how many
wait where a transition's first ooze appears, 422.6 his yards and new spots a minute in P2 and P3 and the
tanks and melee slimes kill in P3, 422.7 the P2 bites that reached a slime and the saved one's median radius),
`--cheats`, `--ahead` (P3: the shared [heals ahead](../README.md#predictive-tank-healing-raidpredictivehealingh)
figures, tanks his swings killed and the health they left with the raid up; with `--window <reports or traces>`
over a set of pulls, against the old ones). `--window <report>...` pools the `--guide` fails and the 422 figures
over a window report's pulls, 3 traces at a time.
