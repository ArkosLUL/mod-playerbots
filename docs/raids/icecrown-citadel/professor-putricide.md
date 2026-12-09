# Professor Putricide

Boss id 6, slug `professor-putricide`, prefix `pp.`. Code: stem `Putricide` (`src/Ai/Raid/ICC/Putricide/`);
nodes `icc putricide` dodge, feign, hand, swap, tank defensive, kite, plague, stack, abomination, brake,
target, stand; multiplier `icc putricide brake`. Raid conventions: [README.md](README.md). Core:
`boss_professor_putricide.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; code remaps the base id through `GetSpellIdForDifficulty`. Every
area is a creature's, or a player's on players: centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Phases | `DamageTaken`: phase 2 at 80%, 3 at 35%; each transition delays his abilities 24 s (+25 heroic). Normal: Tear Gas 71617 stuns the raid while he drinks at his table. Heroic: no stun, two Unstable Experiments, the drink 25 s after he reaches the table (Create Concoction 71621-72852, Guzzle Potions 71893-73122, 4 s casts) | Transitions are a pause on normal, a fight on heroic | `pp.phase` from his health |
| Unstable Experiment 70351/71966/71967/71968 | 2.5 s cast every 35-40 s, first at 30-35 s, P1-P2: alternately a Volatile Ooze from the east tank stalker (4388, 3213) and a Gas Cloud from the west one (4324, 3215) | Both are the top kill priority; stop on him at about 82%, never reaching 80% or 35% with an ooze spawning | Kill order ooze, cloud, him; of two of one entry the lowest health; the transition gate (`pp.gate`) |
| Volatile Ooze 37697 | Taunt-immune, 9 yd/s, immunity set -362 (snare, root, stun and more) like the cloud's. Adhesive 70447/72836/72837/72838: 3 s cast on a random player without its 25 s protection, roots and ticks. Erupts 70492/72505/72624/72625 when within 5 yd of the victim (search every 1 s): 10 yd round the ooze, damage shared, knockback; then re-picks, also off a victim feigning death | Everyone stacks on the victim's table side, so the eruption throws them toward the ranged; hunters Feign Death | Ranged, healers and tanks with nothing to hold stand 1.5 yd off it toward his table, 6 yd on the ooze's side of one carrying Unbound Plague (`pp.stack`); melee stay on the ooze; a rooted hunter feigns |
| Gas Cloud 37562 | Taunt-immune, 8.05 yd/s against a player's 7, set -362: only Regurgitated Ooze slows it. Gaseous Bloat 70672/72455/72832/72833: 3 s cast, 10 stacks, a tick every 2 s (1.2k/1.5k/1.5k/1.9k a stack) that burns one; Expunged Gas 70701 on the whole raid when it reaches its victim, the per-stack amount times (stacks+1)/2. At 0 it re-picks a random player | Kite it the whole bloat; melee leave it at 2-3 stacks | Kite legs (`pp.kite`); melee 15 yd off it from 2 stacks |
| Slime Puddle 70341 | Every 35 s from 10 s, under 2 random players: a Growing Ooze Puddle 37690 hitting 70346/72456/72868/72869 every 1 s within 2.5 yd times its scale. 7 Grow stacks at spawn (6 yd), +1 every 1.5 s (+0.5 yd), 50 at most (27.5 yd) | Spread, drag him off; the abomination eats them | Dodge; the boss spot and slots move off them |
| Malleable Goo 70852 | P2 on, every 25-30 s: 1 player (25N 2, 25H 3), never his last victim nor within 7 yd plus both reaches (16.3 yd, 17.5 once he transforms to reach 9). A 6 yd/s missile to where the target stood; 5 yd impact 70853 with a 15 s cast slow | Dodge | The group sits inside the exclusion; the dodge clears every impact until it lands, timed from where he stood when it showed |
| Choking Gas Bomb 71255 | P2 on, every 35-40 s: 2 of 3 bombs 38159 within 6 yd of him for 10 s. Gas 71278/72460/72619/72620 within 3 yd every 1 s (-75% hit); explosion 71279/72459/72621/72622 within 10 yd on a 10 s period | Drag him away, step out | The spot moves; the dodge clears the gas, the blast from 8 s |
| Melee | Every 1.5 s, (177.07 + attack power 805 / 14 × attack time) × DamageModifier 87/176.4/118/243.4 to ×1.5 that: 10N 22.9-30.6k before armor | Tank cooldowns as needed, kept for P3 | Any tank under 40% |
| Mutated Strength 71603/72461 | P3 buff: +50% damage and attack speed (10N 30.6-42.2k a second before armor) | Tank cooldowns | Tank buttons |
| Mutated Plague 72451/72463/72671/72672 | P3, instant, every 10 s on his victim, each stack refreshing 180 s; Mutated Strength's melee-swing proc (71604/72673/72674/72675, `spell_proc` 10 s cooldown) adds stacks on its own clock, so two may land inside 10 s (untraced); every 3 s the raid takes 75 (10N) × 2.5^stacks. Its removal, death included, heals him 300k/1.7M/500k/2.1M a stack | Spread stacks over tanks and taunt-capable DPS, Hand of Protection on a DPS sharer; never 4 | The swap rotation (`pp.swap`), Hand of Protection on sharers |
| Unbound Plague 70911/72854/72855/72856 | Heroic, from 20 s every 90 s (3.5 s retry) on a random player within 45 yd but his victim, 60 s: 200 (10H) or 800 (25H) a second, ×1.25 a tick. Once its searcher 70917 (500 ms) has ticked twice it jumps to a random ally within 3 yd (70920) without bounce protection 70955 (5 s), restarting the ramp; the old carrier gets Plague Sickness 70953/73117, +250% from it a stack, 60 s | A pass line about 10 s each, out of melee to the healers and casters; or let the carrier die and soulstone | Pass line (`pp.plague`, `pp.receiver`) |
| Ooze/Gas Variable 70352/74118, 70353/74119 | 25H transitions only: half the raid deals no damage to the cloud, half none to the ooze, until he resumes | Each half on its add | The resolver follows the bot's own Variable |
| Mutated Abomination 37672 (25: 38285) | The Drink Me! table 201584 summons it while he is in P1-P2 and none exists; despawned when P3 resumes. A minion of its driver (vehicle 591): an exit dismisses it. 630k/945k/441k/441k health, energy 0, no regen (70385). Eat Ooze 70360/72527: needs the puddle tick's aura on it, eats the nearest puddle within 15 yd for 3 stacks (the whole puddle at 3 or fewer), +4 energy, 1 s. Regurgitated Ooze 70539/72457/72875/72876: 45 energy, 50 yd, -50% speed for 20 s, no mechanic. Mutated Slash 70542: melee, armor -4% a stack. While it lives 70402/72511/72512/72513 hits every player but its driver for 1950-2050/2925-3075/2925-3075/4388-4612 every 2 s | The off-tank rides all of P1-P2: puddles first, smallest first; slows both adds; then slashes him | The driver (`pp.driver`, `pp.abom`) |
| Berserk | At 10 min | | |

His combat reach is 7.8 (9 transformed): melee range 10.6/11.8 yd, a hunter's minimum range 15.6/16.8. Ooze
Tank Protection 71770 protects whoever he hits from both adds' picks. He obeys taunt diminishing returns
(`flags_extra` 0x80000). `CanAIAttack` takes only targets within 80 yd of (4356, 3211), z 388-410, y above
3157.1. `IccPutricidePhase` reads his health rather than `_phase`, which flips a tick or a cast later. He
turns passive only on the first damage past 80% or 35%, so a scan can read the new phase while he still
fights.

## Duties

- **Boss spot** (`pp.spot`): round the room's centre (the Tear Gas stalker, 4356.64, 3211.78, 389.40): 1 the
  centre, 2-9 at 8 yd, 10-17 at 16 yd from 22.5 degrees in steps of 45 (counterclockwise, east 0, his table
  north), 18 at 16 yd east (4372.64, 3211.78), the green side. A spot is fouled once a puddle reaches within
  11 yd of it or a bomb lies within 9. P1-P2 start on 18; a fouled spot moves to the nearest spot clear by a
  yard more, and back to 18 once that is clear by 3; with none clear, to the one the puddles leave widest,
  once that beats its own by 2 yd. P3 starts on 13 (top left), or the next clear one counterclockwise, and
  each fouling steps to the next clear 16 yd spot counterclockwise, else the widest.
- **Holder**: the bot tank he hits stands past the spot on the line he comes in along, 1.5 yd inside his
  melee range, so he stops on the spot. Not while he is passive at his table.
- **Group** (`pp.group`, `pp.slot`): healers and casters stand in one loose group on one side of the spot, a
  hex lattice 4.5 yd apart round an anchor 10 yd out, kept 6.5-16 yd from the spot: 19 slots, nearest the
  anchor first. Hunters and the overflow take a back row of 7 at 22 yd, 16 degrees apart, centred behind
  it. The core is the usable group slots nearest the anchor, one per healer and caster; a bot keeps a core
  slot, else takes the nearest free one. Unusable: under a puddle (with a yard of growth), a bomb's gas or
  armed blast, or goo in flight. The bearing, one of 16, is re-picked when the spot moves, or once the core
  reaches more than 2 slots past its size, counting every bomb armed and puddles 2 yd wider: the bearing
  nearest the room's middle in P1-P2, away from it in P3 (behind him, opposite the holder's stand, on the
  centre spot) among those within that bound, else the tightest, on an
  unmoved spot only if more than 2 slots tighter than the current. Reach and spell movers are held while a
  stand holds; healers keep heal reach. The slots (`pp.rings`) hold from his first coming within 10 yd of
  the spot, so the raid's own reach follows his drag from the table; then they let go while anyone but a
  bot tank holds him more than 15 yd off the spot, and hold again within 10.
- **Kite** (`pp.kite`): the bloated bot runs 10 yd legs, each planned 3 yd before the last ends so it
  never stops, straight away from its cloud, turning up to 120 degrees round puddles, bombs and goo,
  clamped to a 36 yd disk round the centre so it follows the wall, scored for continuing its last leg. It
  cuts a cast to move and uses Nitro Boosts.
- **Ooze stack** (`pp.stack`, `pp.stay`): ranged, healers and tanks holding nothing walk to 1.5 yd off the
  rooted victim toward his table (4356.19, 3262.90), until within 1.5 yd of that point, ignoring every
  hazard, as soon as the adhesive lands; 6 yd off it on the ooze's side when it carries Unbound Plague.
  Carriers, the driver and the kiter don't. After the eruption they, and a victim in those roles, stay
  where they stand (heal reach and dodges aside) until that ooze dies or they take another duty, then
  return to their slots; a healer past 34.5 yd (heal distance less 4) of the player he hits stays at that
  range on the line to it.
- **Abomination** (`pp.driver`, `pp.abom`): all of P1-P2, one bot not holding him, once a tank holds him:
  the assist tank, any free tank, else a damage dealer (melee first, since Mutated Slash replaces their
  swings, Death Knights and paladins last of them, their taunt kept to pick him up if the holder dies;
  then ranged), never a healer; a bot already riding keeps it, a driver holds no slot. It walks to
  (4356.60, 3265.74), below the table, and uses it: the drink's 5 s aura (70308) summons the abomination
  as it fades, and another drink would only restart it. Only that walk and the drive move the driver; it attacks only through the abomination or, still on foot, with a
  pickup taunt, and a plague it carries on foot is passed first. Riding, it never shows as moving, so its
  walk is read off the abomination.
  While he is off every tank and no other tank stands on foot, a riding tank exits (`exit`) and a tank
  driver on foot is dropped. Otherwise riding: Regurgitated Ooze (on a unit within 45 yd and in sight)
  with 45 energy on a cloud not slowed that chases a victim above 2 stacks and is free of Tear Gas
  71618, on an ooze only from 90 or with no spit held; else, unless its Unbound Plague pass is due, it eats
  the smallest puddle, latched until gone, from 1.5 yd inside its edge; else Mutated Slash and its swing on
  the ooze, the cloud or him (not him while the gate holds). It holds a spit with 45 energy until some
  cloud lives and every live one is covered: slowed for as long as its victim's bloat stays above 2 stacks
  at 2 s a stack, 16 s for a cloud re-picking. A refused vehicle cast answers true, so the energy is the
  receipt for the cooldown stamp: the longer of 1 s and a spit's flight (its distance, at least 5 yd, at
  20 yd/s, plus 0.5 s).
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
  button up by then it must survive bare or drops out to the tank. A handed taunter stays his victim for
  its taunt (`ThreatManager` suppresses an immune victim only when it isn't taunting), its swings land
  nothing, so neither does their Mutated Plague proc, and the 10 s cast still lands. A
  tank takes him back once the stack lands, inside the sharer's 3 s taunt aura: the latest taunt wins.
  Never at the immune level of taunt DR or while a taunt aura from anyone he isn't hitting is on him.
  Generic taunts are blocked, and Death Grip, which would drag the ooze or the cloud off its scripted
  path.
- **Brake** (`pp.brake`): while live, any bot but a healer, the holder and a rider, past 90% of the
  holder's threat until under 80%, or while the gate holds, holds damage on him and area spells within 18
  yd. Its resolver hands it nothing on him; pickers, follow and random moves are blocked; a bear stays a
  bear.
- **Gate** (`pp.gate`): from his 82% in P1 and 37% in P2, not passive: `1` while an ooze or cloud lives,
  `2` while an Unstable Experiment cast (read off his current spell) is under 8.5 s old or the next is due
  within 10 s, else `3`, push; `3` too 45 s after it opened. The next is due 30 s after his engage, else 35
  s after the last cast, plus 24 s (49 on heroic) when a transition came after it.
- **Unbound Plague** (`pp.plague`, `pp.receiver`): a bot carrier keeps everyone 4.5 yd off, stepping clear
  when crowded. From its 6th tick a receiver is elected (a bot without Plague Sickness, bounce protection,
  the plague, a vehicle or an add on it, not his victim; healers and ranged, then melee, tanks; nearest);
  from tick 8, or under 50%, with its searcher ticked twice and 3 s left, it walks onto the receiver. A
  carrier that can't walk (his holder, which keeps dragging him, the rooted ooze victim, a rider) has its
  receiver walk onto it (`receive`) instead. Others dodge a carrier but their own's receiver.
- **Dodge** (`pp.dodge`, emergency, forced): all but the holder, the driver, the kiter, stackers and the
  rooted victim: within half a yard of a puddle, gas, an armed blast, goo in flight, a carrier, or for melee
  a cloud re-picking within 15 yd, to the nearest spot clear by 2.5 yd (0.75 when nothing is), its walk
  across none, melee within his melee range first. Puddles, gas, blasts and goo landing within 2 s cut a
  cast. A stand walks back only once nothing covers it.
- **Feign Death** (`icc putricide feign`, emergency): a hunter bot rooted by an ooze within 12 yd of it
  feigns death.
- **Walks**: a stack, plague or kite walk takes over any walk the bot is still booked on at its own
  priority, the stand's walk back included; the stand waits out every other walk.
- **Targets** (`pp.target`): the holder stays on him unless he is passive; others take a player's skull,
  their 25H Variable's add, the ooze, the cloud (not melee while it re-picks), him. A ranged bot takes an add
  only within 30 yd (a hunter 35), its spell range from a slot.
- **Tank defensives** (`pp.defensive`): a P3 holder in the first 4 s of each hold (physical buttons only),
  any tank under 40%; class buttons held to 25%. A human tank gets the same as calls, and a call to taunt
  when a bot holder is due to hand him over and no bot can (`pp.humancall`).

Rings round the centre from 6 to 45 yd are on the floor (navprobe `--nav 0x09`, settled z 389.39-389.45), at
50 yd the north-east and north-west corners are not, and every ray from it to 42 yd is clear; ring slots at 12
and 22 yd round all 17 spots sat on the floor and saw their spot (`los`), probed on 2026-10-30. The drink
stand settles at 389.397, its 54 yd path from the centre is normal and in sight. The group and back-row slots
(at most 38 yd from the centre), the holder's, dodge, stack and receiver spots are derived inside that probed
disk, unprobed themselves; so are spot 18 (4372.64, 3211.78, 389.40), its ring slots and its holder stand
(about 4381.8, 3211.8 with him coming from the west). Gameobject collision isn't in navprobe's sight.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| P1-P2 on spot 18, 16 yd east, back once clear; moved only when a puddle or bomb fouls it | Video guide sheet: tanked at the green tank on the right, ranged in the room's middle; script: puddles land on random players, bombs within 6 yd of him | The room's centre (through `6e62e1cd2`); Wowhead's spot under the green tank, 32 yd east |
| P3 from spot 13 (top left), counterclockwise round the 16 yd ring, the group outward | Video guide sheet: kited counterclockwise along the edge from the top left; the group moving with him leaves P3's puddles behind | The nearest clear spot (through `6e62e1cd2`) |
| Casters and healers in one loose group 6.5-16 yd from the spot, hunters and overflow behind it at 22 | The user's choice; on `6fb528b18` ooze stackers within 10 yd of the victim as its adhesive landed reached it 96-98% of the time, 20-25 yd 57-58%, past 25 yd 6-41%; goo never picks within 16.3/17.5 yd of him; hunters can't shoot him from there; slots 4.5 yd apart for Unbound Plague's 3 yd jump | Rings round the spot at 12 and 22 yd (through `6fb528b18`); guides: ranged spread at range, dodging every goo |
| The group toward the room's middle in P1-P2, turned only when the spot moves or slots crowd out, bombs counted armed | Video guide sheet; the spot leaves a bomb at once, its blast arms at 8 s | Behind him, where melee stand (through `6e62e1cd2`); the bombs' current reach, which walks the group onto them and off again |
| Damage dealers hold off him from 82% and 37% while an add lives or an experiment lands or is due within 10 s, 45 s at most | Video guide: stop at about 82%, handle the add, never reach 80% with an ooze spawning; on `6e62e1cd2` each of the 3 newest pulls reaching 80% did so with a cloud up | Push through (through `6e62e1cd2`) |
| Slots let go past 15 yd off the spot unless a bot tank holds him | Lessons: a stand held round a boss who moves off; 15 + 22 yd stays inside a caster's 39 yd reach to him | Keep them, so a human tank's position leaves the casters idle |
| Kite straight away, then along the wall | WT: kite the whole bloat. The cloud reaches its kiter at 9.4 yd (77 catches on `d98c29b4a`); at that reach a pure-pursuit simulation of the 36 yd disk catches this rule and a farthest-endpoint rule alike in a median 7.4 s (9.6 s with Nitro Boosts), so only the slow saves a chase | The old scored open-space flee; legs to the endpoint farthest from the cloud |
| Stack on the rooted victim at once, hazards ignored | WT/Wowhead; the eruption's damage is shared within 10 yd of the ooze | Stack only once it is close |
| Stackers 1.5 yd off the victim toward his table | Video guide: the eruption then throws everyone the same way, toward the ranged; on `6e62e1cd2` stackers stood a median 74-114 degrees off that side | Within 3.5 yd on the stacker's own side (through `6e62e1cd2`) |
| A rooted hunter feigns death with the ooze within 12 yd | Video guide; the ooze AI re-picks off a feigning victim (`npc_putricide_oozeAI::UpdateAI`), 30 s cooldown against its 35-40 s | Stay rooted |
| Stackers stay where they stand until the ooze dies | The user's choice over a fifth healer; on `a0320f695`, with the raid under 80%, healers walked 70% (25N) and 72% (25H) of the time, healing about half as much a second, half of it back to their slots between eruptions; the ooze stops where it erupts and re-picks 4 s later | Back to the slots after each eruption (through `a0320f695`); heal from the slots, not stacking; a fifth healer |
| A staying healer keeps within 34.5 yd of the player he hits | [Lessons](../../engine/raid-mechanics-lessons.md): a healer stand keeps its heal targets in range, as the heal pick ranks a member past heal distance (38.5) 30 points healthier; on `b377e9b0b`, up to the first tank death, healers spent 9-12% of their time past it of the tank he hit (2-7% on `a0320f695`), 63-85% of it staying | Stay anywhere (`b377e9b0b`); a far healer back to its slot |
| Kill order ooze, cloud, him; the lowest health of one entry | WT/Wowhead | Cloud first |
| Melee leave a cloud at 2 stacks or with no victim | Wowhead: run at 2-3 stacks | none |
| Regurgitated Ooze on a cloud first, an ooze only from 90 energy or with no spit held | WT/Wowhead: the slow is worth most on a cloud; energy only from Eat Ooze | Spend on whatever is up |
| The cloud's spit waits for a chase above 2 stacks, never under Tear Gas | Slow and bloat both last 20 s; spat at a spawning cloud on `71cd04ca2`, the normal transition's Tear Gas held the cloud through the slow and the first phase 2 kite ran unslowed | Spit once a cloud is up |
| Stack, plague and kite walks take over a booking of their own priority | A booking refuses its own priority until it lapses ([pitfalls](../../engine/pitfalls.md)); on `71cd04ca2` the stand's walk back held 448 of 476 refused stack walks 1-3 s, the ooze reaching its victim in 1-4 s | Wait the booking out |
| Holds of 2 applications, ending at 3 stacks after one when a taker has fewer and DR is under level 3; DPS sharers of one | Wowhead's rotation, taunts 20 s apart clear DR; WT: never 4, delay 3; script: 3+3 costs 31% less a tick than 4+2 | Tanks only; the old swap on every application (immune by the fourth taunt); holds of 2 only (4 by the third hold) |
| Brake on every non-holder | Festergut's 90/80% | Tanks only |
| Unbound Plague pass line from tick 8 | WT: about 10 s each | Wowhead: let the carrier die, battle-res |
| Receivers healers and ranged first | Video guide: run it out of melee to the ranged, ideally a healer | Ranged DPS, melee, healers, tanks (through `6e62e1cd2`) |
| Tank buttons for P3 holds | WT/Wowhead: Mutated Strength | Also P1-P2 swings |
| Bomb blast from 8 s | 10 s period, 10 s summon | Gas only |
| No opening positions; slots from his first arrival | Pulled at his table 51 yd off the centre, he leaves centre slots out of reach | Pre-pull slots |
| A damage dealer drives when no bot tank is free | Gap lanes' one-tank rule; driving needs no taunt | Nobody drives; puddles fill the room by P3 |
| Drive despite the abomination's raid hit | Every guide drives; a puddle hits 4.4k+ a second and grows to 27.5 yd | No abomination |
| Drive all of P1-P2, at every difficulty | Video guide: the off-tank rides P1-P2, puddles first, slows, then him; the fifth healer at 25 carries the raid hit (90% of the time on 25N, 72% on 25H up to the first death on `3a80eba9f`); a ride gated on puddles cut Transformation deaths 391 to 311 but doubled Expunged Gas (308 to 614), and on `b377e9b0b` 73 of 117 heroic transition chases ran with nobody riding | Only while puddles crowd the spot, mounted while a spit is held, held on heroic from his 85% (through `6e62e1cd2`) |
| Eat the smallest puddle first | Video guide: when behind, small ones first | The puddle crowding the spot most (through `6e62e1cd2`) |
| A slow covers a cloud only through its chase above 2 stacks | The spit is a 20 yd/s missile slowing 20 s, the bloat loses a stack every 2 s; on `d98c29b4a` (icch30) a cloud re-picked at the end of its slow and the chase was caught at 6 stacks, 19 dead | Any slow on it |
| With no spot clear, the spot moves only for 2 yd more clearance | On `3a80eba9f` two puddles growing in turn swung the spot, and the group with it, between two spots every 0.5-1.5 s in 3 of 60 pulls | The widest spot on every scan |
| A riding tank exits when nobody else can tank him; with no tank alive a Death Knight or paladin damage dealer takes him | The exit dismisses the minion, so the table serves a new driver; Gap lanes' rule | A damage dealer holds him while the tank rides; he roams the healers |
| A sharer keeps 25% through two swings, button up by its taunt 1.2 s before the stack | A dead sharer heals him 300k-2.1M a stack; P3 swings run 30.6-42.2k a second before armor on 10N, twice that on 25-man; Wowhead taunts 1 s before | 80% and a button ready, taunt at 2.5 s |
| The tank takes a sharer's stack back inside the sharer's taunt aura | `ThreatManager::TauntUpdate`: the latest taunt wins; Wowhead's tank taunts back 2 s after the sharer | Wait out its 3 s aura, three or four P3 swings |
| A riding carrier stops eating while its pass is due | Eating parks it inside a puddle, which its receiver's dodge won't enter | The receiver stands in the puddle |
| Sharers stay Death Knights and Retribution paladins | Taunt needs Defensive Stance, Growl Bear Form, and encounter code changes neither | Wowhead's and the video guide's fury warriors and ferals |
| Hand of Protection on a DPS sharer before its taunt | Video guide: the Shield Wall warrior gets one to survive his stack; taunts are usable under its pacify (prevention type silence) | The sharer's own button only (through `6e62e1cd2`) |
| An anchored carrier's receiver walks to it; stackers keep 6 yd off a plagued ooze victim | Jump 3 yd plus reach; eruption 10 yd round the ooze, which erupts within 5 yd of its victim | The carrier waits or drags him |
| Goo timed from his position when the impact first showed, kept 16 s | A scan follows the cast within 200 ms; impacts live until the next cast | From where he stands now, dropped at 9 s |
| No kite slow but Regurgitated Ooze, no Hand of Freedom | Set -362 makes both adds immune to snares; nothing slows the kiter | Player snares |
| Healers keep heal reach on their slots | One walks to a kiter past 40 yd | A healer slot following the kiter |
| The driver ignores hazards | 441k-945k health, and standing in a puddle is its job | Dodges for the abomination |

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
- A plague landing in the melee cluster can jump before its carrier steps out (the searcher's second tick
  at 1 s); `--plague` carrier branches on 25H say how often.
- In P3 puddles fill the room; the route takes the next clear ring spot, else the least covered one. The
  guide's drag along the wall would move the slots off the probed disk and out of the goo exclusion;
  `--spread` shows when the slots run out.
- The gate's next experiment is the earliest the script allows (35 s, 40 at most), so a late one holds up
  to 5 s more; damage over time and pets keep hitting him through it.
- Raid covers: the guide's Divine Sacrifice on eruptions and P3 Divine Sacrifice and Aura Mastery (Shadow)
  in turn run only through the holy paladin's generic low-group trigger, both at once. `RaidDefensive`
  counts every member as hit, while an eruption hits only the stack within 10 yd.
- Mutated Plague holders get no heal priority (the guide heals them first).
- An Unbound Plague carrier inside the group puts its lattice neighbours (4.5 yd) inside the dodge's 5 yd
  trigger, so they leave their slots until it steps clear.
- The bomb blast timing is read off the DBC, unconfirmed (`--dodges` blast rows).
- A riding tank that exits picks him up only once within 30 yd of him; a dead holder in 10-man leaves him
  loose that long.
- A riding carrier slashing a target that stands in a puddle still draws its receiver into it.
- A pickup exit throws the abomination's energy away (a new one starts at 0; a spit costs 45, 12 eats).
  The full ride keeps the raid hit up through all of P1-P2.
- A released driver walks to the table from where it stands: with the 5 s drink and the drive back, a new
  pair lies uneaten for about 13-18 s.
- Humans hold no duty; carriers among them are avoided.

## Test runs

Scenario `icc-putricide` ([raid test runs](../../systems/raid-test-runs.md)): Festergut and Rotface set
done and despawned (a pull of theirs sends him to watch), his state back to not started so he resets
attackable; the raid drops in his lab at (4356.6, 3185, 389.4) and DC engages him on the main tank. Zone
buff off. Two tanks and five healers at 25, two and two at 10; 25N and 25H first, the 10-man checks after.

**Done** when, on one build, every pool of roster designs A, B and C has a valid pull and 8 of 10 per design
are clean: a kill with at most 5 deaths.

**Baseline** `6e62e1cd2`, 30 pulls at 25N and 30 at 25H, the group up, the drive gated on puddles, the spit
held, stackers staying, staying healers clamped to heal reach, four healers: 25N wiped every pull at
2:08-9:16 with 28-34 deaths, 7 reaching P3 (two kills and 14 on `b377e9b0b`, before the clamp); 25H wiped
every pull at 1:40-3:13 with 28-32, 22 of them in the heroic transition, reached at 1:18-1:54 with 0-10 dead
and losing a median 25 in its first 50 s. Deaths by the blow, 25N: Ooze Eruption 208, Expunged Gas 200, his
melee 191, Mutated Transformation 100, Mutated Slime 79, Gaseous Bloat 70; 25H: Expunged Gas 319, Eruption
274, Bloat 107, his melee 86, Transformation 73, Unbound Plague 22, Slime Puddle 16. First deaths come a
median 2:22-3:24 per design on 25N, in P2, and 1:00-1:09 on 25H, in P1. The ooze erupts a median 2 s after
its adhesive lands, and its next adhesive lands 4 s after the eruption. Healers never fell under 20% mana
alive and cast a median 93% (25N) and 100% (25H) of their time on `6fb528b18`, mostly group heals
(`a0320f695`), so they lack healing per second, not mana or heal choice. With the raid's mean health under
80% they walk 54-61% (25N) and 48-57% (25H) of the time (70% and 72% on `a0320f695`), healing about half as
much a second as standing. On `b377e9b0b`, up to the first death, the raid hit ticked 62-68% (25N) and 59-65%
(25H) of the time (44% and 40% on `d98c29b4a`, 90% and 72% driving all of P1-P2 on `3a80eba9f`), and
eruption deaths came at a median 42-57% (25N) and 44-52% (25H) health (28-34% and 39-43% on `a0320f695`).

**Open**, ranked:

1. Expunged Gas (519): an unslowed cloud catches its kiter in 7-10 s, and on 25N a catch at 6 stacks
   killed about 7, at 7 about 13 (`d98c29b4a`). On 25H 246 of 319 come in the heroic transition's first
   50 s, two thirds of its chases unslowed. On 25N 83 of 200 come in the minute after the normal
   transition in 5 of 30 pulls: the first ride spent its energy on the P1 ooze and the first P2 cloud,
   then exited under 45, and the next chase ran unslowed. The full ride and the gate answer both.
2. Ooze Eruption (482): stuck after four rounds. The stay cut 25N's from 241 to 102 (`b377e9b0b`), 208
   on the clamp's build, healers' 15 to 48, mostly while staying; 166 of 25H's 274 come in the transition's
   first 50 s, where one or two new oozes join.
3. His melee (277): the first tank death is his melee in P2 in 21 of 30 25N pulls, all four healers
   already dead in 12; in P1 in 10 of 30 25H pulls.
4. Gaseous Bloat (177; 25H 107): 25H kiters die to their own ticks.
5. 25N hazards and puddles (Mutated Slime 79, Malleable Goo 23, Choking Gas 21); on 25H melee die in grown
   puddles (Slime Puddle 16).
6. 25H Unbound Plague: a carrier dies 7-15 s into its hold.
7. Eruptions on a part stack: 62-69% of stackers are hit, 25-33% starting past 25 yd of the victim as its
   adhesive lands (76-83% and 15-25% on `a0320f695`, before the stay).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `pp.phase` | per bot | `1`, `2`, `3` from his health |
| `pp.target` | per bot | `skull`, `ooze`, `cloud`, `boss`, `brake`, `variable ooze`/`cloud`/`boss` |
| `pp.spot` | raid | The boss spot, 1-18 |
| `pp.gate` | raid | `0` off, `1` an add alive, `2` an experiment landing or due, `3` push |
| `pp.group` | raid | The group's bearing from the spot, 1-16 for 0-337.5 degrees |
| `pp.rings` | raid | `1` while the slots hold |
| `pp.slot` | per bot | 1-19 the group, nearest its anchor first; 20-26 the back row; `0` released |
| `pp.stack` | per bot | The rooted victim it stands on, `none` |
| `pp.stay` | per bot | The ooze whose victim it last stood on or was, held until it dies; `0` released |
| `pp.kite` | kiter | Leg branch `away`, `wall`, `cross`; `none`, `locked` |
| `pp.driver` | raid | The driver's guid, `0` none |
| `pp.abom` | driver | `drink`, `spit <unit>`, `eat <puddle>`, `slash <unit>`, `exit`, `none` |
| `pp.swap` | per tank, sharer, guard | `take`, `share`, `back`, `pickup`, `none` |
| `pp.sharehp` | would-be sharer | Health % its model keeps after one application, in 5s; under 25 passed over |
| `pp.sharedefensive` | sharer | The button it raises before taking him |
| `pp.brake` | per bot | Held past 90% of the holder's threat, or by the gate |
| `pp.plague` | per bot | Carrier `hold`, `clear`, `pass`; receiver `receive`; `none` |
| `pp.receiver` | carrier → bot | Heroic: the bot it walks onto, or that walks onto it; `0` released |
| `pp.dodge` | per bot | `<hazard> <branch> <yards>`; `hold`, `<hazard> none`, `<hazard> locked`, `pinned` |
| `pp.defensive` | per tank | The ladder's pick, `idle` outside a window |
| `pp.humancall` | per sender | The button or taunt a human tank was told to press |

`tools/botobs/bosses/professor_putricide.py`; its banner names declared keys the pull never wrote, sparing
`pp.receiver` on normal: `--phases`, `--bursts` (each Ooze Eruption and Expunged Gas with its hits,
deaths, damage range, victim and the bloat's stacks), `--wear` (up to the first death: damage taken a
second by source, healing, the raid hit's uptime; each eruption death's health before the blow; with
`--bursts` the `--summary`), `--healers` (up to the first death: each healer's time with the raid's mean
health under 80% and above, the share moving and the walks owning it, its healing a second standing and
moving; how much healers move, walk back to a slot and stay, between an eruption and the next adhesive;
up to the first tank death or the pull's end, their time past heal distance of the player he hits and
the share staying),
`--adds` (each ooze victim with its stack count, each bloat with its kite branches), `--abom` (driver,
duty switches with exits, each ride's span, peak and last energy and end, an
exit holding a spit marked, each Regurgitated Ooze cast with its cloud's chase, one an exit cancelled
marked), `--chases` (each bloat: the gap to its cloud as it landed, the spit, the abomination's energy,
caught, kiter dead, ran out or dropped; the gap at the catch), `--transition` (his 85%, 80% and
resuming, read off his first swing 10 s or more after 80%; the ride at 85% and 80% with its energy and end,
ooze spits before 80%, the chases and deaths of the transition's first 50 s), `--plague` (Mutated Plague
peaks, swap elections, each sharer's model range, braked bots, heroic carriers and their branches,
receivers walking in), `--dodges`, `--walks` (encounter walks refused behind another booking, by the walk
holding them; stackers per ooze victim and how many were held up), `--reach` (ooze stackers by their
distance to the victim as the adhesive landed, and how many the eruption hit), `--spread` (spot, group
bearing, slots' hold, slots), `--guide` (one line per video guide tactic, pass or FAIL against its rule:
adds or his own (untriggered) experiment cast at 80% and 35% with `pp.gate`'s hold time, the first ride by
30 s and its share of P1-P2 with spits by add, eats on the newest puddle, stackers' bearing off the table
side before each eruption, his share of P1-P2 8+ yd east and the ranged's distance to the middle, the P3
route, share taunts bare while the sharer was free of Forbearance and the Avenging Wrath marker and a living
paladin bot had cast no hand in 5 min, eruptions on hunters with no Feign Death in the 30 s before, heroic
receivers' roles), `--cheats`.

Next pull (the guide build, five healers): `--guide` passing every line the pull reaches, against
`6e62e1cd2`'s newest four (25N `631_216`, `631_215`; 25H `631_330`, `631_327`): a cloud up at 80% in each
of the 3 reaching it, first rides at 0:23 riding 51-73% of P1-P2, eats on the newest puddle 25/27, 22/24,
6/6, 7/7, stackers a median 74-114 degrees off the table side, him 8+ yd east 16-39% of P1-P2, both rooted
hunters erupted on without feigning,
heroic receivers all ranged. Expunged Gas (519) and eruption deaths (482) down, Transformation deaths
(173) watched with the full ride. `--healers` healers past heal distance of the player he hits under 5%
(25N) and 3% (25H) against `6e62e1cd2`'s 5.5-6.2% and 3.4-7.1%; `--reach` stackers hit at 70% or more;
Malleable Goo deaths, since stayers can sit outside the goo exclusion. 25N:
`--reach` stackers mostly within 15 yd and hit, every ooze victim with 5+ stackers, no bloat ending in a
death, no puddle older than 15 s in P1-P2, no Mutated Plague carrier above 3 stacks before the fifth
application, no sharer dying, `pp.sharehp` against the health sharers really kept, no goo cast in P2 while
everyone holds a group slot, slots held within 15 s of the pull. 25H: every Unbound Plague carrier passing
before tick 12, a holder or ooze victim's receiver reaching it, nobody dying with it.
