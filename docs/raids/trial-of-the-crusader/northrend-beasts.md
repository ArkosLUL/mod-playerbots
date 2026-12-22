# Northrend Beasts

One continuous fight in three stages; raid-wide facts and code layout in [README.md](README.md).
Mechanics from `boss_northrend_beasts.cpp`, `instance_trial_of_the_crusader.cpp`, the DBC and
`SpellInfoCorrections.cpp`.

## Stages

- **Normal is kill-driven.** Gormok's death starts the worms' scene at once, and they attack 14.8 s
  into it; the second worm's death starts Icehowl's, and he attacks 11.3 s into it. No beast is in
  combat during a walk-in, so `ToCEncounterIsLive` drops between beasts; the raid stays in combat, a
  stalker (36549) holding it there from the gate's opening to the last kill.
- **Heroic runs on timers**, counted from Gormok's attack, 24.15 s after the intro's end (stage 1):
  the worms at 164.8 s (scene at 150), Icehowl at 351.3 s (scene at 340), and Berserk 26662 lands on
  every live beast at 520 s. A kill before its timer starts that scene at once; a timer that fires
  first stops the kill from summoning. So a slow stage overlaps the next beast, and the tank model
  has to hold Gormok with the worms, or the worms with Icehowl.
- Stage 2 is set only once all three are dead.
- All four beasts carry `CREATURE_FLAG_EXTRA_OBEYS_TAUNT_DIMINISHING_RETURNS` (0x80000): repeated
  taunts on one beast diminish.

## Stage model and tank duties

The encounter tick (`e.Tick` on the `NorthrendBeasts` definition) reads the world once per instance
per ms into a `RaidInstanceState`, so every bot gets one answer: the beasts scan, Icehowl's charge,
the worms, his breath, Gormok, then the Toxin heals, each reading those before it. Queries write
only their bot's latches; state no tick refreshed for 2 s reads as missing. Nothing resolves off
map 649.

- **Beasts.** Gormok, Dreadscale and Acidmaw by `GetGuidData` 5, 6, 7; Icehowl by entry within 200 yd
  of the reading bot (his script slot, 8, only the gate and staging read), his guid cached while it resolves and re-searched at most once a second
  (he walks in for 11.3 s first). Engaged = alive and in combat. The mask of engaged beasts,
  1 Gormok, 2 a worm, 4 Icehowl, is `nb.stage`.
- **Worm form** by native display id (`IsWormMobile`; Submerge's transform shows an invisible
  model). Under ground (`IsWormSubmerged`, `NOT_SELECTABLE`) a worm reads the form it comes up in:
  every emerge swaps the form, and a duty dealt by the display would send each holder to the wrong
  worm for 8.5 s. While the other is still up, it reads the opposite of that one's display (the two
  always differ), so the duties swap once both are under, not at each worm's own submerge. With
  neither mobile, Acidmaw counts as the mobile one. A lone survivor is the mobile one whatever its
  form, so one holder keeps it, and under ground reads the flip of its last form.
- **Duties**, in priority order `Gormok`, `Icehowl`, `WormMobile`, `GormokSwap`, `WormStationary`,
  each only while its beast is engaged (`GormokSwap` with Gormok).
- **Roster**: living bot tanks on the instance, by strategy or spec, the group's flagged main tank
  first, then by guid.
- **Pass 1** leaves a duty on its beast's current victim when that is a tank (bot or human) holding
  no duty yet, so a swap or a form change moves only the tanks that must move. A human gets a duty
  only this way: bots can't hand him one.
- **Pass 2**: each unfilled duty, in order, takes the first free roster tank; with none left, the
  bot on the lowest-priority filled duty below it, skipping any a human holds.

One deal covers 10- and 25-man tank counts and the heroic overlap, where `IsMainTank` and the assist
index gave the main tank Gormok and the mobile worm at once. The hold, swap and worm-hold triggers
key on their duty.

- **`northrend beasts taunt guard`** zeroes a class taunt (`IsTauntAction`) while the encounter is
  live and the bot's current target is a beast whose duty holder is someone else: a generic taunt
  fights the deal and burns diminishing returns ([thorim.md](../ulduar/thorim.md)). It also zeroes the
  holder's own on a worm spewing at another tank: a flagged main tank's `lose aggro` fires whenever
  another tank has its target. The encounter's own taunts cast inside `Execute` and pass.
- **`northrend beasts control tank movement multiplier`** zeroes `CombatFormationMoveAction` for a
  tank whose victim is an engaged beast.

## Targeting

Direct, no raid icons ([README.md](README.md#targeting-is-direct-no-raid-icons)).

- **DPS** (`gormok dps target`, `northrend worms dps target`, `icehowl dps target`, trigger and action
  under one name, `ACTION_RAID + 2`): `GetBeastsDpsTarget`, first match:
  1. a player's skull on a beast or snobold (`GetToCHumanSkull`);
  2. the bot's snobold pick (below);
  3. Gormok;
  4. Acidmaw while up (`acidmaw`): every ranged DPS in either form, a melee only while Acidmaw is
     mobile or the raid's melee switch is on (below);
  5. the mobile worm while up, by form (`GetBeastOfDuty(WormMobile)`), never by its holder: a human
     holder doesn't move the DPS;
  6. Icehowl.

  Every branch needs a unit in combat, the pre-pull guard (a direct `Attack()` reaches 100 yd), and
  there's no live test, so a snobold outliving the kill still resolves. No stationary-worm branch:
  both worms go under within 1.5 s, and `dps assist` covers that gap. One node per stem, since the
  naming contract has no Beasts-wide prefix; each fires only for its own units (Gormok and snobolds,
  the worms, Icehowl) while `current target` or the pet's victim differs. `icehowl dps target` sits
  ahead of the breath stand at the same relevance: a stand walk in flight holds the tick until it
  lands. `nb.dps`.
- **`northrend beasts dps target guard`** zeroes `dps assist` while `GetBeastsDpsTarget` has a pick.
- **`northrend beasts tank target guard`** zeroes `tank assist` for a tank whose duty's beast is
  engaged; each hold `Attack()`s its own beast.

## Arena bounds

The floor reaches 46 yd toward the main gate (north, +y) and 48-60 yd elsewhere
([README.md](README.md#arena-floor)). Icehowl lands 50 yd from the centre (46 toward the gate), the
gate front sits 38.8 yd north, and the worms surface 10-35 yd out in any direction.

## Gormok the Impaler

Combat reach 10.5 (display 29614; 6.5 before core DB update `2026_11_06_01`), so melee stand within
13.3 yd of his centre, at about 11.3 on 2026-11-09.

- **Impale** (66331 / 67477 / 67478 / 67479) on his victim at 11 s, then every 11 s (2.5 s retries
  while disarmed). Stacks to 10; duration 30 / 40 / 30 / 45 s, refreshed by every application, so
  stacks never decay while tanking and drop all at once a full duration after the last hit. Bleed per
  stack per 2 s: 1.4-1.8k / 2.2-2.8k / 2.6-3.4k / 3.9-5.1k. **A taunter still carrying Impale resumes
  from its stacks**, so a swap resets nothing until the taunter's has expired — at that cadence the
  holder is at 2 stacks on 10-man, 3 on 25N and 4 on 25H by then.
- **Staggering Stomp**, first at 16 s then every 21 s: the script casts 67648, the 10H member of
  row 66330 / 67647 / 67648 / 67649, which remaps like any other. 0.5 s cast, 15 yd damage and a 20 yd
  8 s school lockout, both centre to centre. Melee eat it; casters stand past 20 yd.
- **Snobold Vassals** (34800): four on his seats on every difficulty (`vehicle_template_accessory`).
  At 21 s, then every 21 s, he takes one in hand and 2.5 s later seats it on a random alive player,
  any role, not mounted, on a vehicle or carrying one already, stacking Rising Anger 66636 on himself
  (+15% damage each). The rider carries Snobolled! 66406 from 1.5 s after (removed when the snobold dies) and takes
  Batter 66408 every 6-8 s (5 s lockout) and Head Crack 66407 every 30-35 s (2 s stun). A rider's
  death sends the snobold back to a free seat at full health, to be thrown again. When Gormok dies
  the riding ones live on and the seated ones are ejected: passive for 5 s, a first Fire Bomb 1-12 s
  in, then they attack. One is 6.2-7.1% of his health on every difficulty.
- **Fire Bomb**: while he lives only a snobold on him throws, every 20-30 s, at a random alive player
  outside his melee range. NPC 34854 (`TEMPSUMMON_TIMED_DESPAWN` 60 s, so its age is `60000 - GetTimer()`)
  appears at the player, and the snobold fires two 14 yd/s missiles at it: the triggered aura 66318
  (`SpellInfoCorrections` gives it the speed) lands after the flight, the 1 s cast 66313 a second
  later, when 66317 hits 8 yd round the NPC, centre to centre (4.8-6.2k, no difficulty row). Impact
  is thus `1 s + distance / 14` after the spawn, measured from the snobold's seat: 1.7 s for a player
  just outside his melee, 2.8 s at 25 yd. 66318 then pulses 66320 (67472 / 67473 / 67475) every
  second, the first tick with the impact, at **2 yd** — `SpellInfoCorrections` cuts the DBC's 5 — and
  on heroic adds a stacking 1k / 2k DoT per 2 s (20 s). The NPC (combat reach 1) is non-selectable
  with that aura, so the generic `avoid aoe` sees it from the aura's landing, fires within 4.5 yd
  (2 yd plus both reaches) and steps 3 yd: it flees the pulse, never the impact.

**What the bots do.**

- **Hold** (`gormok tank duty` → `gormok tank hold boss`): duty `Gormok`; class taunt only while his
  victim isn't a tank (the swap taunts on its own node, and a hold that took him back off a tank would
  undo every swap); `DragBossToAnchor` toward `ARENA_CENTER`, so ranged can spread and melee have
  room, except while an Icehowl charge is latched: every charge line crosses the centre.
- **Swap** (`gormok tank swap needed` → `gormok tank swap taunt`): duty `GormokSwap`, his victim the
  `Gormok` holder at ≥ 3 Impale stacks (`GORMOK_IMPALE_SWAP_STACKS`, every difficulty; guide: 3,
  heroic 2-3), the bot at 0, since a taunter resumes its stacks; a failed taunt attacks him.
  `nb.swap`.
- **Swap hold** (`gormok swap tank duty` → `gormok swap tank hold`, `ACTION_RAID + 1`): the
  `GormokSwap` holder attacks him while he isn't its or its pet's target, its only target source
  with `tank assist` off. No taunt, which would pull him off the holder between swaps, and no drag.
- **Defensive** (`gormok tank defensive`): the `Gormok` holder he is hitting, at ≥ 5 stacks or ≥ 3 with
  no `GormokSwap` holder, casts `NextTankDefensive` (guide: rotate defensives at high stacks).
  `nb.defensive`.
- **Impale reset** (`gormok impale reset` → `gormok hand of protection`, `ACTION_RAID + 5`): Hand of
  Protection's physical immunity carries `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT` and Impale has no
  immunity bypass, so it strips every stack; it also suppresses the target's threat until it hits
  or taunts again, so it never lands on a beast's victim. One deal per instance (latched 3 s): the
  tank, bot or human (user's call), with ≥ 2 stacks (`GORMOK_HOP_RESET_STACKS`) that no engaged
  beast is hitting, so the one just swapped off, or the last holder once Gormok is dead, before the
  worms; no Forbearance, no physical immunity. Caster: a free bot paladin with HoP ready, in 30 yd
  and sight, not a beast's victim: the tank itself, then Retribution, Protection, Holy (a healer's
  global cooldown costs the most). A bot tank carrying HoP and no Impale cancels it (`gormok cancel
  hand of protection`, `ACTION_EMERGENCY + 1`), since it pacifies. The swap keeps its 3 stacks and
  `wait mine`, cleared within a GCD instead of Impale's 45 s (25H 2026-10-28: the human held to 6
  stacks while the bot waited). The user declined one-tanking with HoP and a fixate taunt.
  `northrend gormok hand of protection reserve` blocks the class `hand of protection on party` while
  Gormok is engaged, keeping the hand for this deal.
  Forbearance costs a paladin tank its Divine Protection for 2 min. `nb.hop`.
- **Snobolds**, the DPS resolver's second branch (`GetGormokSnoboldPick`): one pick per DPS, ranked
  by rider healer > ranged > melee > tank, then snobold guid. Healer and ranged riders' snobolds are
  for every DPS, melee and tank riders' for melee only (those riders already stand by the melee, so
  ranged stay on Gormok); once Gormok isn't engaged, every rider's for every DPS (guide: free healers
  first, both DPS roles attack them). While he is, a ranged DPS takes only one in spell range
  (`IsWithinCombatRange`, as `reach spell` tests), 2 yd inside it to switch, the full range to keep
  its target, else stays on Gormok: on 25H (2026-12-02) ranged 32-73 yd off walked at the snobold
  and the stomp walk sent them back, 2-3 times a snobold. A candidate is alive and rides a living
  player: the seated ones never count, and a dead rider's snobold returns to Gormok. Once he is dead
  a loose one in combat counts too, ranked last. `nb.snobold`.
- **The last two wait for his death** (`LeavesLastSnobolds`; the user's call), since the walk-in is
  dead time: with two or fewer alive, seated ones included, him at 45% or less and no worm summoned,
  DPS stay on him unless a healer carries one. Melee turn to one inside his melee range at 9%, to
  have both dead 9 s after him. Later costs the worms' pull: staging frees a tank only once nothing
  alive fights it, and the duty tanks then walk up to 29 yd (25H: freed at +9.3 s, on their stands
  at +14, worms at +15.2). Above 45% a slow raid kills them as they land.
- **Carrier** (`gormok snobolled` → `gormok bring snobold to melee`): a ranged DPS or healer carrying
  one (Snobolled!, or the seat for the 1.5 s before it lands) while Gormok is engaged walks in once
  past 10 yd of his centre (inside his melee's 13.3) for melee to free it (guide), aiming at 7 since
  it stops short and he drifts with the drag; a latched spot holds within 9.
  `GormokSnoboldCarrierMultiplier` holds its other movers until the snobold dies, `blink` and
  `disengage` included (both fire that close to him), except `AttackAction`, `avoid aoe` and every
  Beasts-prefixed node, so a heroic carrier still dodges the worms and Icehowl's charge. A ranged
  rider of one that waits counts as no carrier, stomp and bomb rules included, until he is at 14%.
- **Stomp** (`gormok stomp range` → `gormok leave stomp range`): a ranged DPS or healer with no
  snobold inside 22 yd of his centre steps out to 24, searched within 30, near his victim so healers
  stay in reach of whoever they keep up: the lockout is 20 yd centre to centre, and `spellDistance`
  28.5 alone doesn't keep casters past it. Its spot also clears young bombs (below) by 11 yd where
  one can, so stomp and dodge don't trade a caster until the impact; a bomb landing within 11 of
  that spot mid walk re-plans it.
- **Fire Bomb** (`gormok fire bomb incoming` → `gormok dodge fire bomb`, `ACTION_EMERGENCY + 2`):
  - **Model**, per instance: a grid scan every 200 ms while Gormok is engaged or a bomb is young:
    short of the impact above plus 0.5 s, the distance taken on first sight from its summoner, else
    Gormok, else a flat 5 s.
  - **Who**: a living bot within 9 yd (2D) of a young bomb, unless an engaged beast is hitting it:
    moving his victim drags the beast and its melee, and 5-6k on a tank is healable.
  - **Where**: the nearest spot within 20 yd clear of young bombs by 11, landed bombs by 6 (past
    `avoid aoe`'s 4.5, whose flee can step back into a young bomb's trigger) and, for a ranged DPS
    or healer with no snobold, Gormok by the stomp's 24 (else the stomp walk pulls it straight
    back). Ties go near Gormok for melee DPS and carriers, else near his victim. With no spot it
    drops Gormok's circle, then the landed bombs, then takes young bombs alone at 9.5 (`tight`).
    66317 is a creature's 8 yd area, centre to centre, and a dodge lands past its own trigger
    ([pitfalls.md](../../engine/pitfalls.md)).
  - **`MOVEMENT_FORCED`**, to beat a combat walk in flight (stomp, carrier, reach, `avoid aoe`)
    inside the 1.7-3 s budget; its own walk in flight is left alone (`hold`) while its spot clears
    every young bomb by 9.5. `icehowl charge guard` still zeroes it. `nb.bomb`.
- All three walks wait out a pinning cast rather than interrupt it (none is lethal), and re-issue one
  that Head Crack or a channel stopped short ([pitfalls.md](../../engine/pitfalls.md)).

## Acidmaw & Dreadscale

Combat reach follows the form's display (mobile 24564 / 29816, stationary 26935 / 29815; 6.5 for
both before `2026_11_06_01`): mobile 12, so melee range 14.8 and a hunter's dead zone 19.8
(`Spell::CheckRange`: 5 + melee range); stationary 5, so 7.8 and 12.8 (`WormMeleeRange` reads a
submerged worm's coming form, since the under-ground model has its own reach). A mobile worm settles
7-10 yd from a tank that walked, not the 14 of contact + reaches
([pitfalls.md](../../engine/pitfalls.md)): measured median 7.4/8.3, max 12 (25H 2026-11-16, -09), so
`WORM_TANK_OFFSET` is 10; `--worms` prints it. They run 9.45 yd/s, faster than a player. Neither
carries a `NO_PARRY` bit (`flags_extra` 0x80001), so melee in a worm's front half are parried and
haste its next swing. Dreadscale (34799) walks in mobile, Acidmaw (35144) comes up stationary by the
gate. Timers restart at every emerge (AC #28181, solo-sniffed; group and heroic unverified).

- **Mobile**: chases its victim, melee every 2 s.
  - Bite on the victim at 6 s, then every 16 s.
  - Spew 11 s after the engage or a mobile emerge, then 22 s after each cast's start: a 1 s
    cast (66818 / 66821, no row), then a 2.5 s aura ticking every 250 ms in a 55 yd cone along his
    facing, which follows his victim: **60° on 10N** (`spell_cone`), 24° on the other three
    (`TARGET_UNIT_CONE_ENEMY_24`). Ten ticks. A player counts in out to 56.5, the range plus its
    combat reach (`IsWithinDist3d`): on 25H (2026-11-21) 99 of 385 non-tank ticks landed 55-56.7 yd
    out, on bots parked just past 55. He stands rooted through it, so his victim walking or a taunt
    sweeps the cone: on 25H a drag and a taunt swung it 52° and 41° across the casters and killed 7.
    During the 3 s Emerge cast the threat wipe swings his facing between whoever threatens him.
  - Slime Pool at 15-16 s, then every 13 s: summon 66883 (row 613) puts NPC 35176 at his feet for
    the summon's duration, 30 s on normal, 45 s on 10H, 60 s on 25H, so up to 4 live at once. Its
    aura 66882 (60 s) ticks every second and `SpellAuraEffects.cpp` casts each tick with a radius
    mod, so the pool **grows** `2 + 0.3 × tick` yd centre to centre till it despawns: 11 yd on
    normal, 15.5 on 10H, 20 on 25H. `avoid aoe` reads the DBC's 30, past `MaxAoeAvoidRadius` 15,
    so it skips the pool.
  - The pool shows only through 66882's spell-go (an InstantAreaKit; model 11686 is invisible).
    Core SmartAI casts it on `JUST_CREATED`, before any client has the pool, so players never saw
    it; TrinityCore waits 1 s. Local fix, not upstream:
    `data/sql/custom/db_world/2026_10_25_00_slime_pool_visual.sql` casts it on a one-shot 1 s
    `UPDATE` (applied by recreating `ac-db-import`).
- **Stationary**: rooted, Spit on its victim every 1.5 s swing (1.1 s cast).
  - Spray (Paralytic 66901, row 604; Burning 66902, row 608), first at 8-10 s (Acidmaw) or 19-21 s
    (Dreadscale) after the engage or emerge, then every 17-18 s (Acidmaw) or 22-23 s (Dreadscale),
    slipping when another cast delays the event: a 1.1 s cast at a random player within 100 yd, any
    role.
    `Spell::_cast` fixes the spot on the target (`TARGET_DEST_TARGET_ENEMY`) and picks everyone within
    10 yd of it (centre to centre) as the cast ends, so the cast bar is the whole reaction window; the
    30 yd/s missile only delays the hit.
  - Sweep, first at 16-18 s then every 17-18 s: 1.5 s cast, a **15 yd circle round the worm**
    (`TARGET_UNIT_SRC_AREA_ENEMY`, centre to centre) with a knockback, not the guide's "behind the
    stationary worm": everyone in melee range eats it.

| Spell | 10N | 25N | 10H | 25H |
|---|---|---|---|---|
| Paralytic / Burning Bite | 66824 / 66879, 7.9-9.1k | 67612 / 67624, 11.1-12.9k / 13-15k | 67613 / 67625, 13-15k / 11.1-12.9k | 67614 / 67626, 18.5-21.5k |
| Acidic / Molten Spew tick | 66819 / 66820, 2.8-3.2k | 67609 / 67635, 3.7-4.3k | 67610 / 67636, 3.7-4.3k | 67611 / 67637, 4.6-5.4k |
| Slime Pool, per second | 66881, 5.1-5.9k | 67638, 5.1-5.9k | 67639, 6.5-7.5k | 67640, 8.3-9.7k |
| Acid / Fire Spit | 66880 / 66796, 5.1-5.9k | 67606 / 67632, 6.5-7.5k | 67607 / 67633, 6.9-8.1k | 67608 / 67634, 10.2-11.8k |
| Paralytic / Burning Spray | 66901 / 66902, 6.9-8.1k | 67615 / 67627, 6.9-8.1k | 67616 / 67628, 8.3-9.7k | 67617 / 67629, 13-15k |
| Sweep | 66794, 6.9-8.1k | 67644, 6.9-8.1k | 67645, 8.3-9.7k | 67646, 10.2-11.8k |
| Burning Bile pulse, per 2 s | 66870, 3.2-3.8k | 67621, 3.2-3.8k | 67622, 5.6-6.5k | 67623, 8.3-9.7k |
| Paralytic Toxin tick | 66823, 3k / 2 s | 67618, 3k / 2 s | 67619, 3k / 1.5 s | 67620, 5k / 1.5 s |

**Submerge.** 45-50 s after each emerge one worm submerges and the other follows 1.5 s later. From
the start of a 2 s cast (53421, a stun) the worm is `NOT_SELECTABLE|NON_ATTACKABLE`.
2.5 s in it moves under ground to 10-35 yd from `ARENA_CENTER`, on the far side of the centre from
where it went down, and `DoResetThreatList` zeroes its whole threat list. 6 s later it comes up in the
other form, attackable at once, casting Emerge (66947) for 3 s before it acts. A stunned creature takes
no heal assist threat (`ThreatManager::ForwardThreatForAssistingMe`), so it comes up on whoever
threatens it first: DoTs, which keep ticking under ground (guide), or the first heals. So the forms
alternate: Dreadscale mobile and Acidmaw stationary, swapped after every submerge. The Churning Ground
trail (66969) is a visual only.

**Toxin and Bile.** Bite and Spray carry no aura: Bite triggers the debuff (`EffectTriggerSpell`),
each Spray id links it in `spell_linked_spell`. Acidmaw's give Paralytic Toxin, Dreadscale's Burning
Bile, so the mobile Dreadscale keeps Bile on its tank, the mobile Acidmaw Toxin on its tank, and the
stationary one sprays its debuff on a random player and everyone within 10 yd.

- **Paralytic Toxin** (row above), 60 s, no dispel type: a snare that starts at 10% and deepens 10% a
  tick (`SpellAuraEffects.cpp`) to a full stop after 18 s, 13.5 s on heroic, then Paralysis 66830, a
  mechanic-less stun only Toxin's removal ends. A refresh keeps the snare reached (core #27975 locks
  the amount). Only a Bile pulse removes it; Divine Shield and Ice Block purge it by school immunity.
- **Burning Bile** 66869 (24 s, no row) casts its pulse every 2 s on every ally within 10 yd, the
  carrier and pets included, exact distance (a player caster adds no reach against players). A
  `spell_linked_spell` row strips Paralytic Toxin from each one it hits, so a Toxin carrier within
  10 yd of a Bile carrier is cured on the next pulse. Carriers within 10 yd take each other's pulses:
  six 25H casters given Bile by one Spray took three or four 6.2-6.6k pulses each at the first tick,
  on top of the Spray's ~10k, and three died.

**First death.** The survivor gets Enrage 68335 (+50% damage done, permanent) 2.2 s later, on the
script's scheduler, so its submerge and emerge don't drop it; the 10 s in
`instance_trial_of_the_crusader.cpp` only times the achievement. It keeps its 45-50 s submerge and
flips form at every emerge, so a stationary survivor stays up 45-50 s and Sprays 2-3 times. Toxin
from a lone Acidmaw has no Bile left to cure it: on 25H (2026-10-24) its Spray 4 s after Dreadscale
died killed both victims 40-45 s later.

**Heroic** has no worm branch of its own beyond the ids: they attack on the 150 s timer with Gormok
alive or not, and Berserk lands at 520 s. Health each before `mod-dungeon-scale`: 1.26M, 5.02M,
1.67M, 6.69M (the trace's `unit` row has the real figure, [pitfalls.md](../../engine/pitfalls.md)).

**What the bots do.**

- **Kill target**: Acidmaw first (the resolver's `acidmaw` branch), by the user's call, for its
  uncurable lone Toxin (First death; 25H 2026-10-28: its Spray 10 s after Dreadscale died paralysed
  the bot tank into Icehowl). Ranged hit it in either form; melee stay on the mobile worm, out of the
  stationary one's Sweep, so Dreadscale takes their damage meanwhile and reaches its enraged solo
  phase lower. One per-instance switch moves all melee to Acidmaw once Dreadscale's health % is 5
  points under it and back once it's 5 over: melee on one and ranged on the other keep the two
  within ~1.5, and a bare `≤` flipped every melee bot 20-34 times in the first 41 s on 25H
  (2026-10-29), starting on Acidmaw at 100/100. A melee on a stationary worm dodges only the Sweep
  cast. The stationary holder keeps the worm under all ranged DPS, the threat brake capping them.
- **Holds** (`northrend worms mobile tank duty` → `northrend worms tank hold mobile worm`, `… stationary
  tank duty` → `… tank hold stationary worm`, `ACTION_RAID + 1`) take the worm from `GetBeastOfDuty`.
  - Under ground, the holder closes to 20 yd of a worm coming up mobile and into melee of one coming
    up stationary (it's rooted; a lone survivor's holder keeps the mobile duty through both), at
    `MOVEMENT_COMBAT`, re-issued only once the worm stands 3 yd off where it was at the last issue
    (it moves once, 2.5 s in): the worm walks to its taunter ([xt002.md](../ulduar/xt002.md)). Not
    while an Icehowl charge is latched: the charge guard spares attack actions. `nb.wormmove`
    `approach`.
  - Up, a holder the worm isn't hitting taunts, then attacks; the mobile holder not while it spews
    at another tank (the taunt guard holds its class taunts then too). There's no swap duty, and
    pass 1 gives each tank the worm it already holds, so no holder taunts another's worm. The taunt
    waits for cooldown and range: `CastSpell` turns the bot to its target even when the cast fails.
  - Duties across a submerge stay with the deal, no per-worm latch: the threat wipe keeps the old
    victim until someone gains threat, and a stunned worm takes no heal assist threat, so pass 1
    keeps a tank on its worm unless a DoT took it.
  - A lone living tank holds only the mobile worm: nothing ranks below `WormStationary`, and the
    guide lets any ranged class tank the stationary one.
  - **Drag**: the mobile holder, while its worm's victim, in mobile form, and no Icehowl charge is
    latched, walks the worm on once melee at it would stand in a pool 5 s on (the worm within that
    radius + 9.3, the melee ring `WORM_MELEE_RING`) or in Sweep (within 27.3 of the stationary worm).
    It takes the clear spot nearest a point 10 yd ahead, searched within 30 yd, off every pool by its
    radius 15 s on (capped at its despawn) + 21.3 and 39.3 off the stationary worm (else off pools
    only), latched until it arrives. Each new pool drops at the worm's feet and fires the next drag, so
    the far future doesn't count. Both clearances carry a 2 yd pad, so the worm, settling 10 yd behind
    its tank, ends past the trigger instead of firing it again. Walking on keeps the worm's front
    pointing the same way (guide: drag him off the pool so melee can attack). No drag while he
    spews, and one in flight stops. `nb.wormmove` `drag`.
    - **Wait**: before starting a drag, the holder stays put up to 6 s from when it became needed
      while a Toxin carrier (no Bile, not stuck) whose nearest Bile carrier is the holder stands past
      8 yd of it (`nb.wormmove` `drag wait`). A pool at the worm's feet reaches its 8.3 yd melee after
      ~21 s. On 25H (2026-11-16) a 26 yd drag the moment five carriers walked to the holder left one
      paralysed on the way.
  - **Edge** (heroic, whose pools outlive the 13 s between them): the drag looks 36-42 yd from
    `ARENA_CENTER` first, so the pools line the wall (guide), and also fires on a worm under 24 yd
    out. Order: edge clear of everything, floor clear of everything, edge clear of pools, floor
    clear of pools; off the stationary worm beats the edge, since its melee would stand in Sweep.
    `nb.wormmove` `drag edge`.
- **Redirect** (`northrend worms redirect threat`, `ACTION_RAID + 1`): rogues serve the `WormMobile`
  holder, since Tricks moves the threat off whatever the rogue hits and DPS hit that worm. Living
  hunters alternate by index among hunters (read once per group per ms,
  [`ToCGroupMemo`](README.md#code-layout)), even to `WormMobile`, odd to `WormStationary` (mobile
  without one). It fires while that holder lives and the worm is under ground or hitting someone
  else, or while a hunter holds Misdirection charges (35079), spent on its worm, not its DPS target.
  Misdirection and Tricks go out from the submerge, the shots wait for the emerge.
  `northrend worms redirect guard` zeroes the generic main-tank Misdirection and Tricks while a worm
  is engaged. The threat wipe is the moment and the holders the targets
  ([README.md](../README.md#threat-redirect--the-rubric): multi-tank assignment at a phase
  transition).
- **Threat brake** (`northrend worms threat brake`, Spell and Melee families): a DPS bot stops
  damaging a worm at 90% of its duty holder's threat, area damage within 30 yd included, and resumes
  under 80% (Jaraxxus' latch); white swings, DoTs and pets run on. Blind while the holder has no
  threat, as after the threat wipe. On 25H (2026-11-21) every worm swing at a non-tank killed it, 24
  in 15 pulls: melee past 110% while the holder dragged or lay paralysed, ranged past 130%. `nb.brake`.
  Tried first, dropped: no drag on a thin threat lead or while the holder is snared, which traded
  pools under the melee for the hold.
- **Reposition** (`northrend worms misplaced` → `northrend worms reposition`,
  `ACTION_EMERGENCY + 6`): one mover per bot for every worm hazard and the cure walk, since two
  movers clear each other's MotionMaster ([xt002.md](../ulduar/xt002.md),
  [pitfalls.md](../../engine/pitfalls.md)). Holders sit it out unless they're runners; everyone does
  while an Icehowl charge is latched. First match:
  - **Run**: a runner past 8 yd of its stuck carrier. **Cure**: a Toxin carrier, neither stuck nor
    carrying Bile, past 8 yd of the nearest Bile carrier, keeping its partner while that one carries
    Bile and is within 8 yd or no carrier is, so it doesn't flip between two. Both walk to 6 yd of
    the partner (the pulse reaches 10 exact); a runner to a carrier snared 70% or more, which no
    longer moves, triggers past 9 and walks to 8.5, so it still finds a spot round one standing in a
    pool (25H: two carriers paralysed inside 14-15 yd pools had their nearest clear spot 7.6-10 yd
    off). A walk past 15 yd spends Nitro Boosts once issued (+150% multiplies with the snare; on 25H
    two carriers 47-49 yd out were paralysed on the way and kept Toxin 17.5 s, the 28 yd walks were
    cured in 3.5-5.4), clear of pools and, but for the `WormStationary` holder, Sweep. Only that
    holder pairs with a member within 11 yd of the up stationary worm, whose cure spots all lie
    inside the Sweep path's 16: others take the next carrier, a Toxin'd stationary holder waits for
    the submerge. When the ring search misses that disc (its rays fan 22.5° apart), they take the
    nearest safe of 16 points a yard inside the partner reach, since the partner keeps moving: 5 yd round
    it for a cure walk, 7.5 for a run to a snared carrier (`direct`); when every straight walk to those crosses a pool or Sweep, the first leg of the
    shortest two-leg walk to one, turning on 6 yd rings out to 30 (`detour`): on heroic the mobile
    holder stands at the wall in front of its worm, the newest pool between them and the raid, and
    on 25H (2026-11-21) a runner found no straight walk for 20 s while the paralysed tank lost
    Acidmaw to the casters; with none and the partner past 30 yd, a 25 yd leg toward it, turned
    ±22.5° then ±45° when blocked (`partial`). Their spots clear only the real Spew cone, and a pair
    within 8 yd triggers on it unpadded: the partner is often a mobile worm's tank, 7-10 yd ahead of
    it, and on 10N the 60° cone plus the 12° pad covers the whole 6 yd disc round it. Every spot
    choice and the urgent test while it spews also refuse the armed worm's front half within
    `WORM_TANK_OFFSET` (`InSpewDanger`):
    the angle test passes a spot on the worm itself (the core's cone takes anyone within 2 yd from
    any bearing), and on 25H a cure walk to a Bile carrier at Dreadscale's head took 5 Spew ticks.
    Out to its 14.8 melee range it covered every spot round the tank for ~7.5 s of each 22, and on
    25H (2026-11-16) no runner reached the paralysed tank. The trigger keeps the plain cone, so melee
    chasing a walking worm aren't sent round it.
  - **Bile scatter** (`DealBileScatter`): held-out bot carriers whose Bile is under 2 s old and
    within 12 yd of another carrier are dealt spots in guid order, each 12 clear of every carrier
    but those later in the deal, of pools 5 s on, Sweep (18), armed Spew danger and the floor; clean
    bots too where a spot exists; in heal reach of a healer bot (below), a ranged one in spell range
    too, where it can be; the first keeps its place when clear. The spot is the carrier's stand
    (`move <yd> bile stand`) and its held spot for the others' circles, for 6 s or till the Bile ends or the spot turns unsafe; a failed search
    isn't retried for that Bile. One Burning Spray on the 25H melee gave Bile to 8, who searched one
    by one, took 3 pulses each at the first tick and lost two.
  - A **stuck** carrier, a holder or snared 70% or more, takes the nearest free runner: a bot
    Bile carrier (a human never answers) holding no duty, or a holder whose worm is under ground. A
    runner already within its trigger (8 yd, 9 for a carrier that no longer moves) serves that
    carrier, then last pairs hold while both qualify, so two runners don't trade carriers. Guide:
    free them while the worms are submerged; script: every Bite refreshes it, so a mobile Acidmaw's
    tank is never cured otherwise. One holding no beast with no runner walks to the nearest Bile
    carrier, a human too (`nb.cure` `seek`): on 25N three melee kept Toxin 60 s with only the human
    tank carrying Bile. Holders still wait: a walking
    holder drags its worm and turns its Spew.
  - Otherwise the first rule the spot fails, centre to centre. A circle on another member sits on
    that member's held spot while it has one, else on the member, not both: a carrier walking past a
    held spot would release it in turn.

    | Rule | Who keeps clear | Trigger / clearance | Why |
    |---|---|---|---|
    | Pool | everyone | radius now + 1 / radius 5 s on + 2, capped at its despawn (the summon's timer) | its end size would keep melee off the worm for its whole life. Capped at the old 11, 25H bots died 11-17 yd from 31-58 s pools: 13 pool killing blows a wipe |
    | Spray | all but a cure walk, of the target of a Spray being cast where it stands; the target, of every other member within 24 yd where they stand; both Sprays, urgent | 12 / 13 | the splash takes everyone within 10 yd of the target as the cast ends; on 25H most casters hit stood 4-7.4 yd from it at the cast's start, melee 0-3, so only both walking opens 10 yd within the 1.1 s cast |
    | Bile | a bot without Toxin, of every other carrier; a carrier holding no beast and not sent as a runner, of everyone but Toxin carriers | 10.5 / 12 | the pulse's 10 yd exact; guide: spread from everyone, melee too. Fresh carriers sharing a pulse are dealt spots (below) |
    | Sweep | all but the holder, of a stationary worm that is up; a melee whose target isn't a worm (Gormok in a heroic overlap) or is a stationary worm only during the cast, since `reach melee` would walk it back | 16 / 18 | its 15 yd circle |
    | Clump | ranged and healers carrying neither debuff, not on a cure walk, of the up mobile worm; kept in every tier, `nospread` and the Spray dodge included | 9.3 / 11.3 | pools drop at its feet: on 25H a caster's `nospread` spots ended 3.7 yd from it, and paralysed there it died in the growing pool |
    | Spew | everyone, of the up mobile worm's cone while armed: spewing, or within 4 s of its next Spew (11 s past its engage or emerge, 22 s past its last cast start) | cone + 5° / + 12°, out to 57.5 yd | a 1 s cast leaves no time to clear 55 yd; guide: never stand in front of the mobile worm. A cone kept up all the time turns with the Emerge cast's 40-80° facing swings, which beat any hysteresis |
    | Spread | ranged and healers carrying neither debuff, of each other carrying neither (below), and of the up mobile worm's melee as one 19.3 / 22.3 circle on it; while a stationary worm is up, a lone survivor too | 10 / 13 | the Spray's 10 yd splash, centre to centre, cast only by the stationary worm; guide `/range 10`. Spacing off all 24, melee and tanks included, fed the 25N oscillation. Carriers keep their Bile and cure rules |
    | Melee | a melee bot (not a tank) with neither debuff whose target is the up mobile worm, held to its stand | 2.5 off it / — | worms parry from the front |
    | Reach | a bot holding no beast whose `reach melee` or `reach spell` walk to its stop point, 30 yd at most, would cross a pool or end in one, or (neither debuff) in a Bile pulse | — | the reposition goes round it |

  - **Melee stands**: 8.3 yd from the mobile worm's centre (inside its 14.8, and the 9.3 ring the
    casters and drag clear; median 8.3 on 2026-11-08 and -09), 54° either side of its back by guid
    parity among the roster's melee bots, two groups 13.4 yd apart; any spot such a bot takes sits
    at least 108° off the worm's facing (`set behind`'s 3π/5). ±39° is the 10.5 yd minimum, and ±72°
    leaves no margin for its turn. Stand and rear arc apply only once the worm has stood 500 ms
    (under 0.5 yd and 5° off its last stamp): off a walking worm both are stale by the next tick, so
    generic reach follows it until then.
  - **Spread test**: of the casters whose spots (held spots where held) lie within 10 yd of each
    other, only the highest-guid bot fails, so one moves and the rest keep their spots; a lone pair
    may also hold (`pair`, below). The peer circles only steer the search. On 25H most caster holds
    parked on `nospread`, which skips the test: 14-15 pairs stood within 10 yd for 14 s, and one
    Burning Spray gave Bile to six.
  - Casters' spots also clear Gormok's stomp while he's engaged, so the two nodes don't alternate in
    a heroic overlap.
  - **Every spot** stays within 44 yd of `ARENA_CENTER`, 2 inside Icehowl's gate-side charge end
    (the floor reaches past 46 everywhere, [Arena bounds](#arena-bounds); at one 25H moment 44 gave
    the casters 626 yd² of floor in reach to 35's 432); the drag keeps 35, where the worms surface.
    No coordinates: the stand, `direct`, `detour` and `partial` points go unclipped, the floor test
    keeping them inside the wall. Spots stay outside an armed mobile
    worm's cone + 12°, its width from `GetSpellCone` on the remapped tick, else 24°. Its straight
    walk (a `detour`'s second leg from its turn) crosses no pool at its radius when the walk ends + 1,
    but for the `WormStationary` holder no up stationary worm within 16, and no armed Spew danger
    (the spot's cone + 12° and front disc; a cure or run walk only a Spew under way, since it races
    Toxin); a circle the bot starts in only has to be left, heading out, and a cone left for good,
    inside no longer than a straight step off its axis + 4 (deep in a 25-man cone the search's 22.5°
    bearings miss that step by up to 2 yd). A `cross` spot skips this. Checked only at its end, a 25N
    Bile carrier's spot ran its walk 2 yd from a pool's centre and killed it; with no cone in it, four
    25H melee dodged Dreadscale's emerge Spew, then walked 59-65 yd through it to their stands
    behind him and died (2026-11-21).
  - **Role reach**, in combat-reach terms 1 yd inside the generic trigger: ranged within spell range
    of the target (`reach spell` fires past ~37 yd, not the raw 28.5), a hunter also past its dead
    zone + 1 off every up worm (20.8 mobile, 13.8 stationary; the old flat 15.3 left Trueshot 20% of
    mobile Acidmaw inside it on 2026-11-09); melee and tanks within the target's melee range − 1
    (13.8 on a mobile worm, 6.8 on a stationary one: the old 8.3 left melee a median 8.5-9.9 off a
    lone stationary Dreadscale, out of reach); healers within heal range of both holders and their
    `party member to heal`. A Bile carrier held off the stack (no healer itself) needs heal reach of some
    living, non-stuck healer bot's held spot, less 2 for its drift, a ranged one its spell range
    too; with no healer bot, nothing. On 25H (2026-11-16) a melee carrier's `bile full` spot sat
    41-60 yd from all four healers and its own pulses killed it.
  - **Search**, over 30 yd in 2 yd and 22.5° steps, the first tier with a spot (`nb.wormmove`):
    `stand`; `escape` first from inside a pool; `full` (every circle and reach); `pair`, spread from
    every caster but one with no other within 10 yd, the nearest such (guide: "okay if you are in
    range of one other player"; at one 25H moment before any Bile the floor in reach fit 6 casters
    13 yd apart and 12 as pairs, 8 and 16 with the 44 yd floor, against 14); `nospread`, except on
    heroic while Dreadscale is the stationary worm, where a shared Burning Bile kills at the first
    pulse; for a cure or run `partner` (no reach); urgent only, `escape` (urgent circles, floor,
    cones, path), then `loose`; for a cure or run `direct`, `detour`, then `partial`; last, urgent
    only, `cross`: the escape's, then loose's circles without the path test, since near the floor edge,
    beside the up stationary worm or between two pools every way out can fail it, and standing in
    the damage is worse than walking through. So spread relaxes before reach, and a non-urgent move
    never drops reach: with no spot it backs off 1 s (a search is up to 240 collision checks). A
    held-out Bile carrier's escape still keeps off clean bots and only `loose` drops them: on 25N
    five carriers took one spot within 90 ms. It prefers spots near the stand, a melee's point 6 yd
    behind its worm, or a cure walk's partner, else near the bot shifted 0.5 yd along a bearing set
    by guid, so bots in one ring of equal walks take different spots.
  - **Held spot**, per bot (`nb.wormhold`): every walk latches its spot, parked within 1 yd and
    walked back past 2.5, or past 1 when its own spot is urgent or it owes a cure walk
    ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md): latch split by edge). The
    trigger is off while the bot stands on it. Holds, with member circles on them, stand in for a
    dealt caster layout: sticky, and found again on emerge and drift. The bot's own tick checks its
    hold and builds its move plan, which `northrend worms misplaced` and the reposition read. A hold
    releases when
    - a rule breaks at the spot. Walking: the urgent circles, floor, cones and path, plus partner
      reach and rear arc unless urgent. Parked: every trigger its tier honoured (`pair` tolerates its
      lone partner, `nospread` skips spread, `partner` and `direct` skip spread and reach), and the
      role reach at the generic trigger itself, or a stand on the reach edge would let go on the
      worm's first step;
    - `nb.worm` changes, or, but for a cure or run hold, the target changes (not healers), the anchor
      (the up mobile worm, else the stationary one) moves 2.5 yd or turns 20° from where it stood at
      the first set for melee and tanks or moves 6 yd for the rest, judged once it has stood 500 ms
      (gone or under ground releases at once), a healer's heal target leaves reach of the spot, or a
      cure walk is owed. A walking worm passed the deadband every tick: on 25H 85-94% of melee drift
      releases came while a worm walked, 10-15% of its time;
    - a cure or run hold's partner changes, or a parked one's leaves 8 yd of the spot (the cure
      trigger, so a partner shifting a yard sends nothing).

    Escape, loose, detour, partial and cross walks answer to the walking test alone (a detour or
    partial one also to its partner, a cross one without the path) and release on arrival, never
    parked: they ignore
    reach, and the spot guard would strand the bot there ([pitfalls.md](../../engine/pitfalls.md)).
    A Spray dodge does too, so melee walk back to their stand after the cast instead of merging with
    the other group. Any of these begun before a cure walk is owed releases (`cure`) once one is,
    unless the bot is urgent: on 25H (2026-11-21) Spray dodges ran on 0.2-3 s after their Bile made
    the bot a runner, one from 14 yd of its tank to a spot with no straight walk to it.
  - **Urgent**, inside a pool or one that reaches the bot before its pinning cast or channel ends,
    within the Spray trigger (not on a cure walk), without Toxin within 10 yd of a Bile carrier,
    inside a Sweep being cast or a Spew cone during the spew: `MOVEMENT_FORCED`; any other move
    waits a pinning cast out. A cure walk moves forced too, the rest at `MOVEMENT_COMBAT`
    ([pitfalls.md](../../engine/pitfalls.md): frequency decides forced ties; interrupt per
    mechanic). Either first drops another node's booking at `MOVEMENT_COMBAT` or below, which a
    combat walk would wait out. `nb.cure`.
    - The urgent move breaks a pinning channel itself. A bot mid hard cast runs no triggers, so any
      other bot's tick calls `RequestSpellInterrupt` on it; that tick can't tell a cure walk, so it
      counts the Spray for one too, which then walks its cure.
    - When no cure spot is safe, the escape drops the partner reach, and a run's escape also clears
      the other Bile carriers the walk ignores; the walk resumes once the bot is clear.
  - **`northrend worms move guard`**, while the walk to the held spot is in flight (under 5 s),
    zeroes every other mover but attacks, `avoid aoe` and Beasts nodes, spell movers included:
    charge, Intercept, Feral Charge, `blink`, `disengage`.
  - **`northrend worms spot hold`**, while the plan confirmed the hold within 1 s, zeroes
    `reach melee`, `reach spell`, `set behind`, rear flank, combat formation, follow, flee, run
    away, move random, charge, blink and disengage; attacks, reach to heal and to resurrect (a
    battle res) and `avoid aoe` run, so reach goes by name, not the Reach family. Flee, run away and
    move random go since class escapes outrank `ACTION_MOVE`
    ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md)); the hunter floor already
    keeps a hunter past minimum range.
  - **`northrend worms pool reach guard`** zeroes `reach melee` and `reach spell` while the Reach
    rule's test holds, and that rule's move takes the bot round: zeroing reach alone would strand it
    ([pitfalls.md](../../engine/pitfalls.md)). So neither holds with the stop point past the 30 yd
    search radius, nor while the search backs off, unless the stop point lies in the hazard: then
    for 4 s (`WORM_REACH_HOLD_MS`) per streak, after which generic reach walks it in. Otherwise an
    escape released on arrival walked back into its pool or pulse every ~1.4 s (25H 2026-10-28, two
    ranged for 24 s). A held-out melee Bile carrier is the Bile guard's.
  - **`northrend worms spew reach guard`** zeroes `reach melee`, `reach spell` and the charges for a
    bot holding no beast while that walk to its stop point fails the Spew path test (armed cone
    + 12°), at any distance and with no way round: the cone disarms within seconds. Once the
    reposition backed off, 25H melee out front walked 18-20 yd into a spewing cone (2026-11-21).
  - **`northrend worms follow guard`** zeroes follow for every bot while a worm is engaged: a
    submerge drops every target, and the out-of-combat `follow` fought the spread every 0.3-1 s
    (Malygos and Yogg-Saron precedent).
  - **`northrend worms bile reach guard`** zeroes `reach melee` and the charges for a Bile carrier
    that holds no beast, runners too, so a melee walked off the stack stays off for the Bile's 24 s
    (guide: spread even as melee), and a runner whose search finds nothing stands still instead of
    trading its escape for `reach melee` every ~1.1 s (25H 2026-11-16). Without it the Bile rule and
    `reach melee` trade the bot all Bile long ([pitfalls.md](../../engine/pitfalls.md), the Hodir
    case); leaving melee out of the rule instead would put the pulse, up to 9.7k every 2 s, on the
    whole stack.
- **Pools outlive the worms** (25H: 60 s, into Icehowl). The pool list stays read while the Beasts
  gate is open, engaged or not, rescanned every 500 ms (a new pool starts at 2 yd, so a late find
  costs nothing); on 25H 2026-10-28 a pool from Dreadscale's last seconds killed 6 once the breath
  stands walked 17 bots into it.
  - `northrend worms pool after worms` → `northrend worms leave pool` (`ACTION_EMERGENCY + 6`): with
    no worm engaged, a bot inside a pool's radius + 1 (as big as it grows before its pinned cast
    ends) walks to the nearest spot clear of every pool 5 s on + 2, on the floor, path-tested
    (dropped last: walking through a pool beats standing in one), in reach of its target first, off
    a latched charge lane, `MOVEMENT_FORCED`, latched till arrival. `icehowl charge guard` spares
    it: the crash stuns a bot in a pool there. Any bot's tick breaks a pinning cast in a pool for
    it. `nb.poolmove`.
  - Breath bearings lose room at their ray's first pool (5 s on + 2), re-read every tick so a
    growing pool re-latches; a stand inside one takes the nearest clear distance in its band, else
    none. The charge dodge searches clear of pools first, then lane-only (Trample 50k beats a pool
    tick). Staging pushes a dealt stand out to a pool's edge.
  - A self-res (Reincarnation, Soulstone) waits while the corpse lies in a pool (3 s on + 1): it
    stands the bot up there, and on 25H a Reincarnation died again 1 s later. A battle res lands
    the target at the caster, so it needs no check.
- **Toxin no Bile can cure**: with no worm engaged (the worm state, cure pairing included, drops
  then) or nobody carrying Bile, while the Beasts gate is open, so through the gap and Icehowl.
  - Each carrier gets one healer bot without Toxin, nearest first (guid ties), latched till the
    Toxin ends (`nb.toxinheal`): `northrend worms toxin carrier hurt` → `northrend worms heal toxin
    carrier` under 80%, in heal reach and sight, `ACTION_RAID + 3`, above the staging and breath
    stand walks, which hold the tick while in flight. Heals in throughput order, HoTs last, one
    already ticking skipped (`CastRaidThroughputHeal`, as Jaraxxus' Incinerate heals). On 25H the
    victims held 40 s on HoTs, then healing went to Icehowl's tank.
  - A non-tank paladin or mage carrier snared 70% or more casts Divine Shield or Ice Block
    (`northrend worms toxin stuck` → `northrend worms purge toxin`, `ACTION_EMERGENCY + 5`), before
    Paralysis: `CanCastSpell` refuses everything under lost control. Tanks' immunities stay with
    their defensive chain. Cloak of Shadows has no school immunity, so rogues get nothing.
  - Not done: keeping the cure pairing past the worms. The gate stops being live with no worm
    engaged, and Bile outlives Dreadscale by 24 s at most.

## Icehowl

Combat reach 14 (display 21601; 12 before `2026_11_06_01`), so melee range is 16.8 yd and a hunter's
dead zone 21.8. He runs 16 yd/s (`speed_run` 2.29), so he closes a Whirl throw in about 2 s.

- **Whirl** (67345 / 67663 / 67664 / 67665), first at 16 s then every 16 s: 15 yd centre to
  centre, 3D (a creature's area spell adds no reach for players), knockback ~31 yd. Melee at
  15.3-16.5 hit him from outside it, as the guide says; on the old 8-13 band it hit melee 35-44 times
  a pull, always at 13 yd or closer. Ranged already stand outside. He follows a thrown tank: on 25H
  nearly every Whirl moved him 24-44 yd within 4 s, and since he catches the tank in flight his
  victim stayed mostly inside his reach throughout.
- **Ferocious Butt** (66770 / 67654 / 67655 / 67656) on his victim at 8.5-9 s, then every 14-17 s:
  2.5-3 s stun and 42k / 69k / 55k / 83k.
- **Arctic Breath** (66689 / 67650 / 67651 / 67652, started by 66688's script effect), first at
  17-20 s then every 20-30 s, and after a charge (below) at 5-8 s or 15-16 s, at a random player
  within 90 yd off his threat list, tank included. An instant 5 s
  channel, cast triggered: 66688's `Spell::_cast` faces him to the target, then the channel picks the
  cone's victims once, so nothing telegraphs it and only standing apart beforehand helps. The cone
  reaches 100 yd from his centre and is **60° wide on 10N only** (`spell_cone` row 66689; the other
  three ids have no row, so `TARGET_UNIT_CONE_ENEMY_24` makes it 24°). Its bisector is the target's
  bearing, so another player is hit only within half the width of it, 30° or 12°, at any distance.
  5 s stun and 3k / 4k / 4k / 6k a second, 15k / 20k / 20k / 30k in all.

**The charge**, 35 s after the pull, then 30-50 s after a rage or 44-47 s after a daze. He is
`REACT_PASSIVE` while in combat only during this cycle, which makes that an exact read.

1. He jumps to `ARENA_CENTER`, drops his victim and clears his target.
2. 0.9 s after landing, Massive Crash (66683 / 67660 / 67661 / 67662), 1 s cast: 150 yd, knockback
   40 yd/s out and 15 up, damage and a 6.5 s stun. The knockback moved no bot in six 25H crashes
   (2026-11-21): they're stunned where they stand.
3. 3.9 s after the crash he gazes at a random player off his threat list: `UNIT_FIELD_TARGET` holds
   it. The charge ends 50 yd out along his line to that player (46 when its angle falls in (1, 2)
   rad, the gate).
4. 1.8 s later Roar, 1.5 s cast; the crash stun comes off about then. Normal also grants Surge of
   Adrenaline 68667 (+50% speed, 8 s), heroic does not.
5. 2.8 s after Roar starts he jumps ~36 yd back off the line, and 2 s later charges at
   65 yd/s, ~1.3 s end to end, target cleared.

**Contact is tested twice, not along the path**: any living player within 12 yd (3D, centre to
centre) about 100 ms into the charge, and again on arrival (`DoTrampleIfValid`). The first check runs
once — `EventMap::ExecuteEvent` erases it, the "no PopEvent" comment is stale — and with a 100 ms map
update (`AC_MAP_UPDATE_INTERVAL`) it lands 100-200 ms in, 6.5-13 yd past his start. A hit casts
Trample 66734 (50k, 12 yd, no difficulty row) and Frothing Rage (66759 / 67657 / 67658 / 67659: +50 /
50 / 75 / 100% damage and haste, 15 s, enrage) and he fights from there. A clean charge ends in
Staggered Daze 66758 (15 s stun, +100% damage taken, no difficulty row): the burn window. A rage
schedules Whirl at 2-5 s, the breath at 5-8 s and Ferocious Butt at 5-15 s; a daze schedules Whirl
and the breath both at 15-16 s, as it fades, in either order, and Ferocious Butt at 21-23 s. So the
post-daze breath lands 0-1 s after the stun, from where he stood in it unless the Whirl beat it and
he is following the thrown tank.

Tranquilizing Shot removes Frothing Rage on every difficulty (core `69ac8258c` dropped his heroic
immunity to dispels), through the hunters' generic `tranquilizing shot enrage` node. Not yet seen in
play: every charge was clean in the 30 pulls on `9aed8c1b4`.

**What the bots do.**

- **Charge state**, per instance, active while he is engaged and passive. Phase 1 has no target; 2
  (gaze) while `GetTarget()` names a living player and he is within 3 yd of `ARENA_CENTER`, the line
  running centre → that player, left where it was if that player dies mid gaze (the script still
  charges at a dead one); 3 once he is further out, the line his position → centre, frozen to the
  cycle's end. Not his facing: after the jump back he faces away from the line. The lane runs from
  35 yd behind the centre to 50 ahead (46 for an angle in (1, 2) rad). Leaving passive writes 4 under
  the daze, 5 under Frothing Rage, else 0; a latch older than 12 s drops, or a charge that never
  arrives would hold every bot's movers for the rest of the pull. 20 s with no passive read starts a
  new cycle (he spends 30+ s out of each), since the last one's end went unseen. `nb.charge`,
  `nb.gaze`, a `lane` hazard row.
- **Dodge** (`icehowl charge incoming` → `icehowl clear charge path`, `ACTION_EMERGENCY + 8`): a bot
  within 14 yd of the lane walks to the nearest spot 16 yd clear of it (13 if none within 30 yd; a
  bot already 13 clear stays put, since a 13 yd spot sits inside the trigger and re-fires it), at
  `MOVEMENT_FORCED`, interrupting a cast that pins it, destination latched up to 5 s, so a bot rooted
  mid walk still gets a fresh spot ([pitfalls.md](../../engine/pitfalls.md): movement lock, cast
  pin). The whole lane, not the two contact points: a server stall moves the first test along it
  (guide: strafe out of the way). `nb.dodge`.
- **`icehowl charge guard`**, from his jump to the centre (at most 12 s before the gaze) to the
  charge's end, every bot: zeroes every mover but attacks, the dodge and the two pool walks, and gap
  closers, `blink` and `disengage` too. Melee chasing his start point meet the first contact test;
  on 25H (2026-11-21) two hunters he landed beside disengaged into a pool and the crash stunned them
  there.
- **Arctic Breath spread** (`icehowl breath spread` → `icehowl move to breath stand`,
  `ACTION_RAID + 2`), by bearing round him, since the cone ignores distance (guide: a half circle
  behind him, healers apart). Per instance, read once per ms by a living bot's tick:
  - **On** while he is the only beast engaged, not passive, no charge is latched, no Staggered Daze
    but its last 5 s (below), and his victim is a player in his melee range; a heroic overlap is the worm rules'. A victim that
    isn't a player turns it off at once. Off keeps the deal; Icehowl disengaged clears it.
    - **Grace**: standing with his victim out of reach, a latched layout holds without re-latching
      for 1 s from the first such read until it is back: a tank at the edge of his reach flipped
      `nb.arc` every ~100 ms on 25N.
    - **Moving**: while he `isMoving()` and 500 ms after, a latched layout holds, deal and guard
      included, with no re-latch and no new stand walk (one in flight finishes); unlatched it stays
      off, and the grace doesn't run. Chasing a Whirl-thrown tank he keeps it mostly in his reach,
      so a reach test misses the walk: in one 4 s chase on 25H `nb.arc` moved three times and 24
      stand walks went out. The stamp is taken on every read, so the first latch after a rage also
      waits for him to stand.
    - **Daze**: off, latch dropped, until 5 s are left (`ICEHOWL_SPREAD_DAZE_LEAD_MS`); ranged and
      healers cast where the dodge left them, and generic `reach spell` and heal reach close only
      what they must. Then it runs as above, his spot fixed by the stun, so healers and melee reach
      their bearings before the breath 0-1 s after the stun (above); 5 s is a 35 yd walk. Ranged DPS
      walk to theirs only once the stun ends (user's call: the doubled damage comes first). On 25H
      the lead walked them 19 yd on average (80 dazes), and a random target of the post-daze breath
      freezes 5.95 with them left where they stood, against 5.05 with the lead and 7.57 with none.
      Kept up the whole stun on 25H, the stand walk kept ranged and healers moving 34-51% of it, and
      a bot did 30-50% more damage in the daze it moved less.
  - **Bearings** step by half the cone plus 6° (18°, 36° on 10N; the cone from the remapped id's
    `spell_cone`, else 24°), the 6° covering 3° of stand error either side. They run outward from
    straight behind him, `k` = 0, 1, -1, 2, …, never within a step plus the 30° re-latch turn of his
    front (±126° at most, ±108° on 10N), so a breath on the tank misses them. Each is probed 34 yd
    out (the ranged band's 26.5, his 8 yd re-latch drift, 1 spare) along the player collision path
    (the floor is a GO, [README.md](README.md#arena-floor)) and kept with 24 yd of room, up to 11
    (5 on 10N), a half circle; a walled one is replaced further round. Within the melee arc (below)
    one with 17.5 yd of room, the melee band plus 1, is kept for melee alone and outside that count: at
    the wall those are often the only bearings near his back. The probe works on the GO floor: on
    25N it kept 11 near the centre, 9 with him 26.5 yd out and 3-4 at 44-50, as a 48-50 yd wall
    round `ARENA_CENTER` predicts. So few survive only at the wall with his back to it: a charge
    ends there and his tank arrives from the centre, the reverse of the guide's tank with *its* back
    to a wall. They re-latch, `k` kept, when he moves 8 yd, his victim's bearing turns 30° (Whirl
    throws the tank ~31 yd every 16 s and he follows), or his drift cuts a kept bearing's room
    under its own floor. Walled in on every bearing, the empty layout still latches, or the walls
    would be probed again every ms until he moves.
  - **Deal**: living non-tank bots of the group (humans can't be moved, tanks hold him), rebuilt
    each second, dealt healers, melee, then ranged, each by guid, or ranged fill the few bearings
    near his back first. Sticky while its bearing is kept and holds fewer than 2 bots over the
    emptiest one its role may take (moving a bot at a gap of 1 would only swap which bearing holds
    the extra one); past that, bots leave it last in deal order first and are dealt again. On 25N
    every melee held −3, the only rear bearing at the latch, and stayed there after re-latches added
    more. A healer takes the bearing with fewest healers, then nearest 60° off his back (~27 yd from
    the tank at 17 yd out, ~30 straight behind), then fewest bots; anyone else the fewest bots
    nearest his back. About two share a bearing on 25-man, melee inside ranged: victims
    per breath step with spacing ([pitfalls.md](../../engine/pitfalls.md)), and 20 bots spaced
    evenly, closer than the half-width, would freeze three. Melee take only bearings within 57° of
    his back (90° less the 30° turn and 3° of stand error): past 90° he parries them and hastes his
    next swing, carrying neither `NO_PARRY` flag; healers and ranged take no melee-only one. A melee
    with none kept gets no bearing, and `set behind` places it.
  - **Stand**: his spot plus the bot's own distance clamped into its band, capped at the bearing's
    room − 1, less his drift along it since the probe
    ([raid-mechanics-lessons.md](../../engine/raid-mechanics-lessons.md): clamp, don't chase).
    Judged in his frame, as the breath aims: fires 3° off the bearing (the margin's share) or 1 yd
    outside the band, arrives at 1.5° and 0.5; melee at 0.3 and 0.15, since their band 15.5-16.2
    sits between Whirl's 15 and his 16.8 reach. Healers 16.5-18.5 (heal reach to the tank and the
    flank ranged), ranged 23-26.5; the healer and ranged floors clear Whirl and a hunter's 21.8 dead
    zone by more than that 1 yd (park tolerance, same doc). All `static_assert`ed.
    `MOVEMENT_COMBAT` and no interrupt: 15-30k over 5 s is healable, and the first breath after a
    charge comes 5-8 s after the stands return, from a rage, or 5-6 s, in a daze.
  - **Healer yield**: a healer holds off while its `party member to heal` is out of heal reach of
    its stand, by `PartyMemberToHealOutOfSpellRangeTrigger`'s test. Heal picks go out to 38.5 yd and
    `reach party member to heal` walks past heal range + 1, so a stand fighting it stops the
    healing; measured from the bot, the reach walk's arrival would end the yield and walk it back.
  - **`icehowl breath spread guard`** zeroes `CombatFormationMoveAction` for a bot holding a bearing
    while the encounter is live: `set behind` moves melee in his front half to ±108° off his facing,
    off a wrapped bearing, and he faces each breath target for 5 s.
  - `nb.spread`, `nb.arc`, `nb.breath`.
- **Hold** (`icehowl tank duty` → `icehowl tank hold boss`): taunt only while his victim isn't a tank
  and he isn't passive; no drag, since every charge starts at the centre and ends at the wall
  (guide: tank him at a wall).
- **Defensive** (`icehowl frothing rage` → `icehowl tank defensive`): his victim under Frothing Rage
  casts `NextTankDefensive`, for the rage a hunter doesn't strip. `nb.defensive`.
- **Nitro into the daze** (`icehowl daze nitro`, `ACTION_RAID + 3`): a melee bot or tank free to
  move, Nitro Boosts ready, 10+ yd short of his melee range with 3+ s of Staggered Daze left uses
  them, and `reach melee` walks inside the boost. One try per daze, so a use that fails can't hold
  the tick. On 25H melee spent 3-5 s of each daze walking 23-31 yd. `nb.nitro`.
- **Burst row.** Lust, one 10-minute cooldown, is held through Gormok and the worms, then goes at the
  daze or Icehowl ≤ 50%. Other burst cooldowns during Icehowl only in the daze or ≤ 30%, free
  before. The guide spends everything in the stun; the health floors cover a raid that never lands a
  clean charge. The base tank-held gate still ANDs: his victim clears at the jump, so it re-arms
  3-5 s into the daze.
- **Burst from the daze's start**: two nodes cast inside their own action, since the base gate zeroes
  a cooldown by its action name and no multiplier lifts another's zero. They live here, not in the
  shared gate, by the user's call. `nb.burst`.
  - `icehowl daze lust` (`ACTION_EMERGENCY + 1`): any shaman bot with Heroism or Bloodlust ready and
    neither Sated nor Exhaustion on it, so the first cast shuts out the rest.
  - `icehowl daze burst` (`ACTION_RAID + 4`): a DPS bot with him targeted and in reach (melee or spell
    range) runs one class, racial, trinket or tinker cooldown a tick (`IcehowlDazeCooldowns`), each
    once a daze. The rotation keeps Army of the Dead (its channel would eat the stun), Readiness,
    Fire Elemental Totem, potions and the tanks' own.

## Known gaps

- No Hand of Freedom or defensive for a Toxin-snared tank, and no raid cooldown when a Spray lands
  on several players.
- Melee whose only kept bearing near Icehowl's back is one all share it: on 25H six did, and one
  breath froze nine.
- Melee stand in two groups and the Spray dodge needs ~0.9 s of the cast, so a Spray on a pinned,
  stacked group can still splash it.
- The Spray target keeps off members within 24 yd only, so its walk can end inside 10 yd of one
  further out; a targeted holder holds still and its neighbours walk.
- On heroic with Dreadscale stationary, a caster with no `full` or `pair` spot stays where it stands.
- Ranged reach binds to their target, Acidmaw in either form, so with it at the arena edge the floor
  in reach stays small.
- While the mobile worm walks, melee follow it by generic reach and take their stand once it stops.
- DoTs aren't refreshed on both worms before a submerge (guide), and nothing chases the achievement
  (both worms within 10 s).
- A healer needs heal reach of both holders and its heal target: with the worms far apart no spot
  may have it, and the healer stays put, or escapes out of reach when urgent.
- Melee split by guid parity, so the groups are uneven when some melee hit another target.
- The path test covers pools, Sweep and Spew, not Bile carriers on the way, a `cross` walk takes no
  path test, and `reach party member to heal` still walks healers through pools, as generic reach
  does past the search radius or while the search backs off.
- A Toxin'd `WormStationary` holder gets no runner until its worm submerges.
- Burning Bile keeps pulsing after the worms, with no Bile rule left (25H: 337k on clean bots in the
  40 s after the kill).
- Nitro Boosts (3 min) spent on a cure walk are usually still cooling at Icehowl's first daze;
  nothing reserves them. Ranged out of spell range at the daze don't boost.
- A hunter that can't Steady Shot (moving, or too close) leaves held Misdirection charges to its
  rotation, which can spend them on its DPS target, the mobile worm, and hand the `WormStationary`
  holder threat on it: the mobile holder re-taunts, at the cost of taunt diminishing returns.
- No Hand of Protection on a snobolled healer or caster, no external on Ferocious Butt (guide).
- No external on a Frothing Rage victim: offered after a 25H wipe (2026-10-24: a trampled human
  tank, both tanks dead in 10 s) and declined by the user.
- Melee walking in or chasing a thrown tank still eat Whirl; a 0.3 yd margin each side of the band
  is all the reach leaves.
- The Spray target and its neighbours each walk off the other's start, so they can walk the same way
  and stay within 10 yd (25H: one Paralytic Spray on five ranged).
- With the mobile worm up and its holder carrying the only Bile, a paralysed carrier gets no runner
  until the submerge.
- No taunt swap off a paralysed mobile holder.
- `reach party member to heal` can walk a healer into the melee group, where a Spray on it gave six
  Bile (25H).
- No spread against Fire Bomb in Gormok's stage (guide: stay spread); the impact dodge is the only
  answer.
- A caster pinned by its own cast waits it out and can eat the impact.
- The bomb dodge ignores worm hazards in a heroic Gormok + worms overlap.
- No raid cooldown on Arctic Breath (Divine Sacrifice, Aura Mastery with Frost Resistance Aura).
- Humans and tanks hold no bearing, so a breath on one can catch the bots on that bearing, and with
  about two to a bearing on 25-man a breath still freezes two.
- No spread in a heroic worms + Icehowl overlap.
- No tank turns his back to the open floor (guide: the tank's back to a wall), so at the wall he
  keeps 3-4 bearings. Melee with every bearing within 57° of his back walled under 14 yd hold none,
  and `set behind` stacks them behind him, so a breath on one freezes them all.
- With no wall tanking, Whirl moves him every 16 s and the whole spread walks after him once he
  stands; a post-daze breath that comes after the Whirl catches the raid compressed behind him (17
  frozen on 25H). Only a tank with its back to a wall, so no throw, avoids it.
- The 5 s daze lead is a walk estimate: `--breath`'s line on a daze's first breath and `--charge`'s
  daze table measure whether it gets the bots onto their bearings and what it costs in the stun.
- The stomp and carrier walks (`MOVEMENT_COMBAT`) can't re-aim while their own walk is in flight
  until the booking runs out or the stall clear fires; a dodge spot `MoveTo` refuses (no path) while
  an earlier dodge walk is in flight notes `locked` until that booking expires.
- Staging ([README.md](README.md#pre-pull-staging)): Gormok's closest caster stands are 7.1 yd
  apart, under Fire Bomb's 8; a worm healer stand rarely reaches both tank stands within 30 yd.
  Every non-tank stand waits past its beast's release clearance, so melee walk 7-14 yd in after the
  release.

## Test runs

Scenario `totc-beasts` ([raid test runs](../../systems/raid-test-runs.md)): Barrett's gossip
([README.md](README.md#test-runs)), heroic's first-pull option shown only because DC grants the
clicker Call of the Crusade. Three tanks and four healers at 25, two and two at 10; the pick needs a
paladin for the Impale reset.

**Done** at 25H under the 8-of-10 rule, the 10H check passed before round 5 (three kills, 0 deaths),
none after it. Reopened for the user's manual-raid notes (round 5: ranged snobold picks in spell
range, ranged hitting him through the daze) and for a faster kill (round 6: the last two snobolds left
for the walk-in, lust and cooldowns from the daze's start), done again after each.

**Baseline**, 25H on `9840f4b4f` (round 6), before it on `9aed8c1b4`; 30 kills of 30 and clean 10/9/10
of 10 per roster design on both:

| | before | round 6 |
|---|---|---|
| median kill, deaths | 6:44, 40 | 6:31, 26 |
| Gormok dead | 105.6 s | 97.2 s |
| snobolds outliving him | one in 6 pulls | one in 17, two in 13 |
| last of them dead | by +9.3 s | by +11.3 s, the worms attacking at +15.2 |
| worm stage | 146.9 s | 144.3 s |
| first daze: lust, a DPS bot's first cooldown | +3.5, +5.7 s | +0.1, +1.1 s |
| first daze: his health lost | 23.6% | 26.9% |

**Open** (round 4's ranking, none picked since):

1. Worm holders die: Acidmaw's under Toxin, Bite and Spew, the enraged lone worm's, Dreadscale's
   mobile holder with Bile (5 in one window). Needs a healing and defensive read.
2. A ranged under Spray's Toxin waited 34.8 s with no runner.
3. Impale on a Gormok tank (4 stacks at 1:54; 1 stack after a 21.5k swing).
4. Melee DPS walk across the room to a ranged or healer rider's snobold: the melee pick has no range
   test, and the carrier walks it in meanwhile. Untested whether it costs.

## What a trace answers

Position, verdicts and movement come from the raid-agnostic streams. The Beasts rows, under
`postmortem.py <file> --notes nb.`:

| Key | Says |
|---|---|
| `stage` | Engaged beasts as a mask, 1 Gormok, 2 a worm, 4 Icehowl; 0 between them. Per instance |
| `tank` | A tank bot's duty, `gormok`, `swap`, `wormmobile`, `wormstationary`, `icehowl` or `none`, then the beast's guid. Written when a trigger asks. Can move during a charge: Icehowl has no victim then, so pass 1 keeps nothing |
| `swap` | The `GormokSwap` tank's read: `go v=<holder stacks>`, `wait mine=<own stacks>`, `wait v=<holder stacks>` |
| `hop` | A paladin bot's Impale reset deal: `cast <tank guid>` or `none` |
| `poolmove` | The walk out of a pool with no worm engaged: `move <yd>`, `hold`, `clear`, `none`, `locked`, `stunned` |
| `nitro` | An event per Nitro Boosts use: `cure <walk yd>`, `daze <yd short of his melee range>` |
| `burst` | An event per lust or cooldown the daze nodes cast: its action name. No Death Wish or Recklessness: their actions return `false` on a cast too |
| `defensive` | The tank defensive picked, `covered` (one running) or `none` |
| `snobold` | A DPS's pick, `<rider guid> <rider role>` or `<snobold guid> free`, `left` (one waits for Gormok's death), `far` (a ranged DPS with every candidate out of spell range, Gormok engaged) or `none`; kept current under a skull |
| `dps` | A DPS bot's target, `<branch> <guid>` with branch `skull`, `snobold`, `gormok`, `acidmaw`, `mobile` or `icehowl`, or `none`. Written when a trigger or the rule asks |
| `charge` | 0 none, 1 crash, 2 gaze, 3 charge, 4 daze, 5 rage. Per instance |
| `gaze` | The gaze target. Per instance |
| `dodge` | The charge dodge's branch: `move <yd>` walk issued, its length; `tight` walk to a 13 yd spot; `hold` its own walk in flight; `clear` arrived, already there, or parked past 13; `stunned` can't move; `locked` another forced walk holds movement; `none` no spot within 30 yd |
| `worm` | 0 no worm engaged, 1 Dreadscale mobile, 2 Acidmaw mobile, 3 a worm under ground, 4 lone Dreadscale, 5 lone Acidmaw. Per instance |
| `cure` | A bot's pairing: `seek <Bile carrier>`, `run <Toxin carrier>` as its runner, `wait <runner>` or `wait` stuck with no runner, `none` |
| `toxinheal` | A healer bot's carrier of Toxin no Bile can cure, `0` when the duty ends |
| `brake` | The worms a DPS bot's threat brake holds it off, a bit each: 1 Acidmaw, 2 Dreadscale; `0` none |
| `wormmove` | The reposition branch, as `dodge` with a reason (`cure`, `run`, `pool`, `spray`, `bile`, `sweep`, `spew`, `spread`, `melee`, `reach`) and the search tier that found the spot (`stand`, `full`, `pair`, `nospread`, `partner`, `direct`, `detour`, `partial`, `escape`, `loose`, `cross`): `move <yd> <reason> <tier>`, `hold <reason>` its walk to the held spot in flight, `clear` already there, `none <reason>` (not urgent: a 1 s backoff), `locked` (also a cast pinning a non-urgent move), `stunned`. Holders: `approach <yd>` under ground, `drag <yd>` |
| `wormhold` | A bot's held spot: `set <reason> <tier>` latched by a walk or an arrival (a walk back to it writes none), `park` within 1 yd, `unpark` pushed off it, walking back, `release <cause>`. Cause: a rule (`pool`, `spray`, `bile`, `sweep`, `spew`, `spread`), `melee` the rear arc, `reach` the role reach at a parked spot, `path` off the floor or across a pool or Sweep, `target` the target or a cure or run partner changed, left or drifted out of 8 yd, `cure` a cure walk owed, `phase` `worm` changed, 0 included, `drift` the anchor worm moved or turned, `heal` the heal target out of reach, `arrived` an escape, loose, detour, partial, cross or Spray walk ended, `gone` the bot died or left |
| `spread` | A non-tank bot's bearing `k` from straight behind Icehowl (`0`, `1`, `-1`, …), kept while the layout holds through his walk, or `none` while it is off (the daze before its last 5 s included) or the bot holds none. Written when a trigger asks |
| `arc` | Bearings the layout kept, melee-only ones included, 0 while it is off. Per instance |
| `breath` | The breath spread: 0 off, 1 up, 2 grace, 3 moving, 4 daze (its last 5 s read as the rest). Per instance; `arc` can't tell a held layout from a live one, nor the daze from off |
| `bomb` | The Fire Bomb dodge's branch: `move <yd>` walk issued, its length; `tight` walk issued to a 9.5 yd spot; `hold` its own walk in flight; `pinned` a cast pins its feet; `stunned` can't move; `none` no spot within 20 yd; `locked` `MoveTo` refused the walk (a walk at `MOVEMENT_FORCED` or higher holds movement, or no path to the spot); `clear` outside every young bomb's trigger, or a beast is hitting it |

The lane is a `haz` row, 66734, shape `lane`: origin 35 yd behind the centre, `ex`/`ey` its end,
`half` 12. Written at the gaze and again when the line freezes at the jump back; the last in a
cycle is his path. It never reaches `snap.hz`, so no death block says STOOD IN for Trample. Nor do
the worms' hazards: Spew is a `haz` row on the remapped tick, shape `wedge`, origin the worm,
`facing` in radians at the cast's start, `arc` degrees either side, `range` 56.5, once per cast; a
Slime Pool is a creature (35176) whose radius only the reader rebuilds.

Each Fire Bomb is one `haz` row, 66317, shape `circle`, `rad` 8, at the bomb, written by the first
bot to see it young; `ttl` is the modelled time left to the impact, not a measured one. It never reaches
`snap.hz` either.

`tools/botobs/bosses/northrend_beasts.py <file>` reads the rest. On heroic its banner gives Berserk
26662 from its triggered `cast` row on a beast, else due 520 s after Gormok's attack: 520 s into a
trace opened at his engage, 544.15 s into one whose first `pull` is `bossstate`, the intro's end
24.15 s before it. Or `not reached`, with each beast's health from its last living snapshot row within
1.5 s, else `dead`: a dead creature leaves the snapshot without a 0% row.

- `--stage`: stage spans with the deaths in each, and when each beast first targeted someone.
- `--tanks`: duties per tank, every change of Gormok's victim with both holders' Impale stacks, peak
  stacks, `nb.swap` branches, `gormok tank swap taunt` verdicts, `nb.hop` deals and defensive picks.
- `--targets`: per DPS bot (melee or ranged, no human) and `nb.dps` branch, the sampled living
  seconds its target sat on the pick, on another beast or snobold, or on neither (an empty target
  column, as a caster's, reads its last own cast within 2 s), then the raid's on-pick share per
  branch.
- `--charge`: per charge the gaze target, lane, outcome, who stood within 12 yd of the lane's end at
  it (nearest snapshot), dodge branches per bot and Trample victims; per daze each bot's 15 s from
  it, by share of its living snapshots moving: yards walked, the action owning most accepted `move`
  rows and its own casts (triggered ones left out since procs outnumber them several times over),
  its `nitro daze` uses, and the raid's burst: seconds from the daze to lust and to each DPS bot's
  first cooldown (the rotation's `act` rows, `burst`, and Death Wish's and Recklessness' `cast` rows),
  and his health at both ends; then every lust cast, in a daze or not.
- `--breath`: per Arctic Breath its target, who froze (applies within 1 s) with their `nb.spread`,
  who the cone held in the snapshot nearest the cast (30° or 12° off the target's bearing),
  `nb.arc`, `nb.breath`, the bots holding a bearing, seconds since his last Whirl `cast` row and
  his walk over the 4 s before, on a daze's first breath within 10 s of its end the seconds since
  that end, and times frozen per bot, those first breaths' freezes set beside the rest's; with no
  `cast` row (25N) his `aura` applies grouped into breaths, target
  `?` and no cone.
- `--snobold`: Snobolled! 66406 spans per rider with role and seconds carried; per throw Gormok's
  health and how long the snobold lived; the snobolds alive at his death with their health, when the
  last one died and the worms attacked, counted from it, and who died up to 20 s into the worms; each
  DPS's picks by rider role, and per ranged DPS its `reach spell` and stomp walks (count, yards) on a
  snobold pick with Gormok engaged. Only `reach spell` rows are a far chase; a stomp walk alone is a ranged
  already in reach standing inside his 22 yd.
- `--bomb`: per bomb its target (the nearest member), the 66317 hits up to 1.5 s past the modelled
  impact, each given to the nearest bomb whose window holds it, who stood within 8 yd at the impact,
  and `nb.bomb` branches per bot, `clear` included.
- `--worms`:
  - `worm` spans with their deaths; per emerge the seconds from each worm's own Emerge cast 66947
    (the first engage: `worm` leaving 0) until it targeted a tank, and the non-tanks it targeted
    first;
  - per wedge the non-tanks inside at the nearest snapshot, the Spew tick victims by role over
    3.5 s, how far the worm's facing swung and each victim in turn with the yards it walked;
  - per pool the bot-seconds inside its radius (`2 + 0.3 ×` whole seconds from its first snapshot,
    20 at most) and its hits; Sweep victims by role;
  - the mobile worm's gap to its target column per victim (count, median, max) over snapshots where
    neither moved; every worm melee `dmg` row on a non-tank (its swing can fall between snapshots)
    with the hit, a death within 50 ms and the victim's `brake` then; seconds braked per worm and bot
    up to its death;
  - per Spray (the eight ids, from a worm) its target, who stood within 10 yd of it in the snapshot
    nearest its row plus `ct` (the cast's end), who took its debuff from that worm (the first 400 ms
    of applies 0.8-4 s after the row) and `spray` `wormmove` branches during the cast;
  - the caster spread over snapshots with both worms up (pairs of ranged and healers, humans
    included, carrying neither debuff within 10 yd: median, max, and the share with one beside two
    others); `wormhold` releases by cause and role, `wormmove` and `wormhold` branches.
- `--cure`: Paralytic Toxin spans per carrier, ended `cured` (a Bile pulse on it within 250 ms of the
  removal), `died`, `expired` (59 s or more), `other` or `open`, with seconds carried, `stuck` past
  18 s (13.5 heroic), `outlived the worms` past the last `nb.stage` span with a worm, and seconds its
  walk (`none cure`) or a runner sent to it (`none run`) found no spot; Burning Bile spans with the
  pulse hits on bots carrying neither debuff, each given to the carrier nearest its victim within
  10 yd in the nearest snapshot, their damage and the raid's total; `nitro cure` uses and `cure`
  branches.

Still invisible: creature auras, so Staggered Daze, Frothing Rage, Rising Anger and a lone worm's
Enrage never get an aura row: `charge` 4 and 5 are the only record of how a charge ended, `worm` 4
and 5 of the Enrage. Icehowl's casts (Whirl, Ferocious Butt, Arctic Breath with its target) reached
the `cast` stream on the 2026-10-16 25H pulls but not on the 2026-10-15 25N one, where an Arctic
Breath is only its `aura` applies (caster Icehowl) and damage. A Bile pulse's `dmg` row always names
Dreadscale as its source, never the carrier.
