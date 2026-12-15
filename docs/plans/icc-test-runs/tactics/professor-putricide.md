# Professor Putricide: animated-guide tactics

Source: "From the animated guide" in `build-icc-wt/_guides/text/professor-putricide.video.md`; frames
(`0237` = `0237-puddles.jpg`) in `build-icc-wt/_guides/img/video/professor-putricide/`. Strategy paths
are under `src/Ai/Raid/ICC/Putricide/`; bare `:N` lines are in the core's
`boss_professor_putricide.cpp`. Evidence is window 156 (build `50b75b0cb`): 30 25N and 30 25H pulls, no
kill.

## Tactic table

| # | Guide tactic (frame) | Strategy now | Server fact | Outcome | Window 156 |
|---|---|---|---|---|---|
| 1 | The off-tank or a chosen player clicks the table and drives the abomination (0023, 0028) | Assist tank first, then tank, melee, taunting DPS, ranged (`Jobs/PutricideAbomination.cpp:140-149`); rows "Drive all of P1-P2", "A damage dealer drives when no bot tank is free" | One abomination at a time (`:1366-1368`) | same | Mutated Transformation killed 104 (25N, 27 pulls) and 129 (25H); a median 65% of the raid's damage taken up to the first death (`--wear`: 25N 35-72%, 25H 51-74%) |
| 2 | Eat Ooze for energy, +4 a bite (0246) | Smallest puddle first, the reserve last (`Jobs/PutricideAbomination.cpp:239-273`, `:386-415`) | A bite takes 3 growth stacks off the nearest puddle within 15 yd, the whole puddle at 3 or fewer (`:1546-1555`) | same | Eating 34.0% (25N) / 31.0% (25H) of the ride, the reserve another 26.7% / 31.8% |
| 3 | Mutated Slash alongside Eat Ooze: separate cooldowns (0252) | The eat branch returns before the slash branch (`Jobs/PutricideAbomination.cpp:386-443`); Known gaps | Separate 1 s cooldowns, no shared global cooldown (Spell.dbc) | missing: assumption 1 | Slashing 35.3% / 30.8% of the ride, never while eating |
| 4 | Warriors sunder the ooze the abomination is not hitting, and him in P3 (0622, 0626) | Arms and fury bots sunder their own target (`src/Ai/Class/Warrior/Strategy/ArmsWarriorStrategy.cpp:200`, `FuryWarriorStrategy.cpp:203`) | Mutated Slash is in no stacking group (no `spell_group` row for 70542), so it stacks with Sunder Armor | not applicable: server, nothing to split | none seen |
| 5 | The abomination slows the cloud with Regurgitated Ooze (0308, 0728) | Cloud first, held for a chase above 2 stacks; an ooze only from 90 energy or with no spit held (`Jobs/PutricideAbomination.cpp:318-384`) | Both adds are immune to other snares (row "No kite slow but Regurgitated Ooze") | same | 25H 80% transitions: every chase slowed |
| 6 | 90 energy before each transition, for two spits (0308) | No rule | A spit costs 45 | missing: assumption 2 | 25H: 90+ at 80% in 28 of 30 pulls (77 and 52 the others, which had spat on 2 and 3 oozes since his 85%; their transition chases were still all slowed) |
| 7 | A druid's Revitalize gives the abomination 8 energy (0310) | No healer on it (decision 181) | One puddle feeds many bites (`:1546-1555`) | not applicable: server, energy is not short | At 96+ energy for 25.7% (25N) / 23.0% (25H) of the ride |
| 8 | Tank him beside a puddle so it eats and slashes at once (0237) | His spot moves once a puddle comes within its radius + 11 yd (`Jobs/PutricideStands.cpp:55-56`, `:147-158`) | - | different: Q2 | Puddles killed 225 (25N, 29 pulls) and 204 (25H, 29) |
| 9 | P1-P2 raid stacked on him by his table (drawings 0237, 0348; the text names no layout) | Wall spot 18, 31 yd east; casters and healers 6.5-16 yd off it (decision 9); dragged along the walls (decision 122) | - | different: Q2 | Puddle victims mostly 30-40 yd off the centre: 118 of 225 (25N), 111 of 204 (25H) |
| 10 | Leave the first two puddles until the next two land, then eat them to a sliver that regrows (0237) | The opening pair is the reserve, eaten last and only past 10 yd radius, 5 under 45 energy (`Jobs/PutricideAbomination.cpp:39-41`, `:239-273`; decision 109) | Radius 2.5 + 0.5 a growth stack, 7 at spawn (6 yd), +1 every 1.5 s; pairs every 35 s (`:548-552`), about 17 yd by the next | different: Q1 | The opening pair killed 122 of 225 (25N, 28 pulls) and 111 of 204 (25H, 29); first death of the pull in 14 and 9 of 30 |
| 11 | Pass Unbound Plague at 10-12 ticks among 5-6 players, about four once out of melee (0053, 0125) | Pass from tick 8, healers and ranged first (`Jobs/PutricidePlague.cpp:36`, `:61-67`) | 25H tick 800 × 1.25 a second held; jumps to a random player within 3 yd (`:1232-1245`, `:1293`) | different: Q4 | 25H: killed 31 in 20 pulls; 45 carriers died holding it, 25 after 12 s or more (`--plague`) |
| 12 | Nobody retakes it before Plague Sickness falls off (0105, 0110) | Sick players are never receivers (`Jobs/PutricidePlague.cpp:53-59`) | Sickness +250% for 60 s; Bounce Protection 5 s | same | none seen |
| 13 | "YOLO": let it bounce inside a pack, decent in P3 (0200) | Not built (alternative in row "Heroic Unbound Plague") | As rows 11-12 | missing: Q4 | 25H reached P3 in 3 of 30 pulls |
| 14 | A soulstoned player takes it and dies (0210) | Built behind `Playerbots.IccPutricideSoulstone`, off (`Jobs/PutricidePlague.cpp:97-102`; decisions 75, 129, 132) | - | same | none seen (setting off) |
| 15 | Melee stand in the green ooze's face, backs to the table, so its throw sends them toward the ranged (0348) | Stackers 1.5 yd off its target toward his table (`Jobs/PutricideStack.cpp:29`, `:161-213`) | The eruption is split among everyone within 10 yd of the ooze | same | Eruptions killed 128 (25N, 23 pulls) and 146 (25H, 27) |
| 16 | Pets count toward the split (0342) | Pets but the imp attack the chasing ooze, so they share its eruption (`Jobs/PutricideStack.cpp:221-245`; decision 110) | The split counts every unit hit | same | none seen |
| 17 | Blink or Demonic Circle stretch the ooze's walk, at a risk (0335) | Toward its stackers when they are 20+ yd off, or the circle 10+ yd nearer them (`Jobs/PutricideStack.cpp:270-318`; decision 130) | Both leave the root on | different: Q6 | No per-Blink count |
| 18 | Feign Death just before impact: it recasts with no eruption (0335) | A rooted hunter feigns with the ooze within 12 yd (`Jobs/PutricideStack.cpp:33`, `:247-268`) | Re-pick after 1 s and a new 3 s cast (`:781`, `:805`) | same | none seen |
| 19 | Vanish just before impact (0335) | - | The ooze re-picks only on feign death, an invalid target or range (`:805`); stealth is ignored for a player in combat with the unit (`Unit.cpp:10716-10719`), and Vanish inside a dungeon resets threat but keeps combat (`SpellEffects.cpp:4220-4229`) | not applicable: server, likely no re-pick (unchecked in pulls) | none seen |
| 20 | Divine Shield, maybe Ice Block, makes it wander (0335) | - | Immunity is not checked (`:805`); the eruption search ignores immunity and still erupts (`:1158-1175`) | not applicable: server | none seen |
| 21 | Melee beat on a new cloud until its 3 s channel is half done (0520) | Melee leave a cloud with no target or at 2 stacks, and everyone but its target keeps 15 yd off it then (`State/PutricideState.cpp:100`, `Jobs/PutricideTargets.cpp:157-166`, `Jobs/PutricideDodge.cpp:90-93`) | Its pick takes a random player, only its own protection aura excluded (`:1110-1125`) | different: Q3 | Expunged Gas killed 151 (25N, 11 pulls) and 108 (25H, 12) |
| 22 | Kite the cloud the whole time, keep its target alive (0530, 0547) | Kite legs and heal-first on kiters (`Jobs/PutricideKite.cpp`; decisions 165, 180, 199) | The blast is the current tick × (stacks + 1) / 2 (`:1069-1081`) | same | Gaseous Bloat killed 52 (25N) and 64 (25H) |
| 23 | Vanish, Fade, Cloak or Ice Block make it retarget: advised against (0547) | Kiters never Ice Block (`PutricideDefinition.cpp:123`) | - | same | none seen |
| 24 | Push past 80% only with no ooze up; hold at 35% when one is due (0655) | Heroic hold from 82% and 37% while an add lives or one is due, 45 s cap (`Jobs/PutricideTargets.cpp:33-37`, `:169-192`; decision 182) | Normal's Tear Gas stuns the adds through the transition | same (heroic) | 25H: 114 deaths in the first 50 s of the 30 80% transitions, 69 of them in 3 pulls |
| 25 | The abomination has no color and hits either, the green first (0716) | Driver's kill pick: ooze, cloud, him (`Jobs/PutricideAbomination.cpp:417-420`) | The color debuff is read off the attacker's own auras, so the abomination carries none (`Unit.cpp:8411`, `Unit.cpp:10195`) | same | none seen |
| 26 | Each half of the raid is picked only by its own color's ooze (0716) | - | Adhesive and Gaseous Bloat exclude only their own protection aura (Spell.dbc ExcludeTargetAuraSpell 70530, 70812); the pick drops only those (`:1110-1125`) | not applicable: server | none seen |
| 27 | Everyone stacks on one spot before the oozes pick (0720) | Stack on the green's target once rooted; two healers stay at their spots (`Jobs/PutricideStack.cpp:39`, `:161-213`; decision 215) | - | missing: Q3 | One 25H transition lost 13 to eruptions |
| 28 | The cloud's target kites it through the stack as the green erupts (0728) | A slowed cloud's kiter keeps 15 yd off every other rooted target (`Jobs/PutricideKite.cpp:52`, `:126`) | On `72e8bfe59` an eruption threw a 25H kiter 9 yd toward its cloud, caught 1 s later | different: Q3 | A slowed cloud caught its kiter in 3 25H transitions (22, 23 and 3 dead) |
| 29 | Kill your color, then him (0720) | The bot's color picks ooze or cloud, then him; bursts on both adds (`Jobs/PutricideTargets.cpp:135-145`, `Jobs/PutricideScripts.cpp:42`) | - | same | none seen |
| 30 | Malleable Goo: leave its landing; melee kiting the cloud are its likeliest targets (0754) | Dodge its 5 yd landing (`Jobs/PutricideCommon.h:78`, `Jobs/PutricideDodge.cpp:67`) | 1 target on 10-man, 2 on 25N, 3 on 25H, never his last target or anyone within 7 yd plus both combat reaches (16.3 yd, 17.5 transformed; `:207-221`); one 5 yd radius (`:631-651`) | same | Goo killed 40 (25N, 11 pulls) and 73 (25H, 15) |
| 31 | Choking Gas Bombs: stand under him as he drops them, walk through him as the tank moves him (0812, 0845, 0900) | His spot keeps 9 yd off a bomb; blasts counted from 8 s (`Jobs/PutricideStands.cpp:57`, `Jobs/PutricideCommon.h:87`) | Each bomb explodes 10 yd with a knockback about 10 s after landing; one summon lands within 2 yd in any direction (`:382-384`, `:1311-1319`) | not applicable: server, the guide's bombs never explode (0930) | The explosion killed 47 (25N, 17 pulls) and 32 (25H, 11) |
| 32 | Mutated Plague order: a feral druid takes the first two, then main tank 2, off-tank 2, main 1, off 1 (1015) | Tanks hold 2 applications, Death Knight and Retribution taunters one each (`Jobs/PutricideTanks.cpp:39-40`, `:203-304`); row "Sharers stay Death Knights and Retribution paladins" | Growl needs Bear Form, which encounter code doesn't switch (`Jobs/PutricideTanks.cpp:117-118`) | different: Q5 | Mutated Plague killed 1 (25N) and 2 (25H); P3 in 4 and 3 of 30 pulls |
| 33 | Never 4 stacks (1015) | Ceiling 3 (`Jobs/PutricideTanks.cpp:40`) | 25H tick 250 × 2.5 a stack (`:1199`) | same | as row 32 |
| 34 | Hand of Protection lets a player with a taunt take a stack (1015) | A paladin's hand on the damage-dealer taunter first (`Jobs/PutricideTanks.cpp:66-90`) | Taunts work under its pacify | same | none seen |
| 35 | A fake tank with a cooldown takes the first, a cat druid under Pain Suppression the next two (1015) | Damage-dealer taunters take one; no Pain Suppression in Putricide's code, only the disc priest's generic emergency (`src/Ai/Class/Priest/Strategy/DiscPriestStrategy.cpp:203`) | - | missing (Pain Suppression): Q5 | as row 32 |
| 36 | Taunt diminishing returns reset after about 20 s (1015) | Holds end at 3 stacks only while the taunt count is under level 3 (row "Holds of 2 applications") | Reset 15 s after the last taunt ends (`Unit.cpp:11574-11578`, `Unit.cpp:11694-11695`) | same | none seen |
| 37 | P3: fight near his table or just behind him (1015) | Wait on spot 30 opposite the table, then counterclockwise round the 16 yd ring (`Jobs/PutricideStands.cpp:393-429`; decision 122) | Mutated Plague's 10 s cast lands at any range; his melee stack waits for his walk | different: Q5 | P3 puddle deaths 46 (25N, 4 pulls), 32 (25H, 3) |
| 38 | Bloodlust as the abomination dies in the last transition (narration, unclear) | Allowed from 35% (`Jobs/PutricideCommon.cpp:111`) | The abomination despawns as he resumes (`:608-617`); on normal Tear Gas stuns the raid up to 20 s from 35% (`:685`, spell 71615) | same (heroic); normal: assumption 3 | 25N: 3 lusts in P3, one (631_17) 1 s into Tear Gas's cast, half of it stunned; 25H: one in P3 (631_51), one at 3:08 while the bots' phase was 2 (631_34) |

## Questions

Restart-interview items 1 (10-man healers) and 7 (numbers lanes may tune) stand as written; only
option B of Q6 would drop item 7's decision-130 row.

### Q1. The abomination's puddle reserve

Slime puddles kill more players than anything else in this fight, and about half of those deaths
come from the first two puddles of each pull. The guide keeps those two smaller than we do. The
abomination gets its energy by eating puddles. We keep the first two puddles as its energy reserve:
it eats them only when no other puddle is left, and only while they are bigger than 10 yd radius
(5 yd under 45 energy), so they seldom drop under 10 yd. In window 156 those two puddles
killed 122 of the 225 puddle deaths on 25-man normal (28 of 30 pulls) and 111 of 204 on 25-man heroic
(29 of 30), and were the pull's first death in 14 and 9 pulls. The guide leaves them only until the
next two land, then eats them down to a sliver that regrows, so energy is always waiting. Energy is
not short on our server: each bite takes only 3 of a puddle's growth stacks, the abomination sat at
96+ of its 100 energy for 26% (normal) and 23% (heroic) of its ride, and on heroic it reached the 80%
transition with 90+ energy in 28 of 30 pulls. A puddle grows from 6 yd to about 17 yd radius in the
35 s between pairs.

- **A (recommended): keep the reserve, but small.** The abomination eats the first two down to about
  5 yd radius whenever they are bigger, not only last and past 10 yd; other puddles are still eaten
  whole, smallest first. A 5 yd sliver regrows one bite every 4.5 s, so energy still waits, while
  the deadliest puddles stay half their size now.
- **B: the guide as written.** Leave the first two uneaten until the next two land (about 17 yd by
  then), then eat them down to slivers; the same for every later pair.
- **C: no reserve.** Every puddle is eaten whole, smallest first. Energy then comes only from puddles
  as they land: a fresh puddle gives about 12 (three bites), and a spit costs 45.
- **D: keep as built.**

Replaces: the reserve half of decision 109 and the boss doc row "Eat the smallest puddle first, the
reserve last and only past 10 yd (5 under 45 energy)"; C also the reserve clause of "The pull on wall
spot 20". Decision 217 stays under every option: while the abomination is full, no puddle shrinks. May
lanes tune the sliver size (A, B)? Recommended: yes.

### Q2. Tanking him beside a puddle

The guide tanks him right next to a puddle so the abomination can eat it and hit him at the same
time, with the whole raid stacked on him near his table (drawings 0237 and 0348). We keep him on wall
spot 18, 31 yd east of the room centre, and move him as soon as a puddle comes within its radius +
11 yd of his spot, so the tank and melee never stand next to one. Casters and healers stand in one
loose group 6.5-16 yd from his spot (decision 9), and he is dragged along the walls (decision 122). Our
abomination never hits while it eats: in window 156 it spent 61% (normal) and 63% (heroic) of its ride
eating and 35% and 31% hitting. Puddles are the top killer: 225 deaths on normal, 204 on heroic.

- **A (recommended): keep his spot clear of puddles,** and let the abomination hit its target while
  eating whenever the target is in reach (assumption 1). It gets most of the guide's gain without
  parking the tank and melee next to the top killer.
- **B: tank him at the edge of the puddle being eaten.** The spot rule ignores that one puddle. The
  tank and melee then stand beside a puddle that regrows whenever the abomination stops eating, as it
  must at 100 energy (decision 217).
- **C: the guide's layout in full.** B, with the raid stacked on him near his table instead of the
  east wall and the loose group. A rebuild of the stands; any new stand coordinate needs navprobe.

Replaces: B the puddle clause of the boss doc row "P1-P2 on wall spot 18"; C also decision 9, the
P1-P2 half of decision 122, and the rows "Casters and healers in one loose group" and "The group
toward the room's middle in P1-P2".

### Q3. Heroic transitions: stack before the oozes pick, kite the cloud through the stack

We recommend keeping our transition handling: the guide's plan rests on a color rule our server does
not have. On heroic, at 80% and 35% he releases both oozes at once, and on 25-man every player gets a
color debuff that lets them hurt only one of them. The guide's plan: everyone stacks on one spot
before the oozes pick targets, the green ooze's long walk is free damage time, the gas cloud's target
kites the slowed cloud through the stack while the green erupts, and melee hit a new cloud until
halfway through its 3 s pick. Its premise, that each ooze picks only players of its own color, is
false here: both pick any player. We play the transitions like the rest of the fight: everyone but two
healers stacks on the green's target the moment it is rooted, the cloud's target keeps 15 yd from any
rooted green target, and nobody stands within 15 yd of a cloud that has no target yet. In window 156
the 30 heroic 80% transitions cost 114 deaths in their first 50 s, 69 of them in 3 pulls; a slowed
cloud caught its kiter in 3 transitions (22, 23 and 3 dead), and one transition lost 13 to
eruptions.

- **A (recommended): keep as built.** The worst transitions were lost to a cloud catching its kiter,
  which neither change prevents. A kite through an erupting stack invites the throw that caught a
  kiter on build `72e8bfe59` (9 yd toward its cloud, caught 1 s later), and a new cloud picks a
  random player: on build `f094c7a60` 6 new clouds picked a player within 15 yd of them.
- **B: stack first.** When the transition starts, everyone but the two healers at their spots gathers
  on his spot before the oozes pick; the cloud's target leaves at once and keeps its 15 yd.
- **C: the guide in full.** B, plus the cloud's target kites through the stack and melee hit every
  new cloud for the first 1.5 s of its pick.

Replaces: B the boss doc row "Stack on the rooted victim at once" during heroic transitions; C also
the rows "A slowed cloud's kiter keeps 15 yd off every other rooted ooze victim", "Melee leave a
cloud at 2 stacks or with no victim" and the melee half of "Every dodger keeps 15 yd off a
re-picking cloud". Heroic only (decision 30): only heroic transitions bring oozes. May lanes tune C's
1.5 s? Recommended: yes.

### Q4. Unbound Plague: when to pass it, and whether to let it bounce in phase 3

We recommend passing it at 8 s as now, with no bounce. On heroic he puts Unbound Plague on a player,
and its damage grows 25% every second it is held: on 25-man about 4,800 a second at 8 s, 7,450 at
10 s and 11,600 at 12 s. A carrier passes it by standing within 3 yd of someone, and is then hurt
250% more by it for 60 s (Plague Sickness). We pass from the 8th second, to healers and ranged first,
never to a player with Sickness. The guide passes at 10-12 s among 5-6 players, and in phase 3 lets
it bounce freely inside the pack, so everyone takes an early tick but piles up Sickness; it calls
that decent for damage in phase 3, risky in phase 1, unwise in phase 2. In window 156 heroic the
plague killed 31 in 20 of 30 pulls; carriers held it a median 9 s; 45 carriers died while holding it,
25 of them after 12 s or more, well past their pass. Phase 3 came in 3 of 30 pulls.

- **A (recommended): keep the pass at 8 s, no bounce.** Failed passes already kill, and a pass at
  10-12 s makes the tick that kills a failed pass 1.6-2.4 times bigger. Phase 3 is too rare to test
  a bounce.
- **B: pass at 10-12 s,** as the guide.
- **C: keep 8 s, and let it bounce inside the stack in phase 3 only.**

Replaces: B the boss doc row "Unbound Plague pass line from tick 8"; C the bounce alternative in row
"Heroic Unbound Plague: pass line by default, soulstones by setting". Heroic only: the plague exists
only there (decision 30). May lanes tune the pass second, within 6-10? Recommended: yes.

### Q5. Phase 3: where to fight, and who takes the Mutated Plague stacks

We recommend keeping phase 3 as built until more pulls reach it. In phase 3 his hits put Mutated
Plague stacks on his target; the stacks hurt the whole raid, 2.5 times more per stack, so tanks and
taunting damage dealers take turns. We wait for him on wall spot 30, opposite his table, so his walk
delays his first hit, then move him counterclockwise round the room. Each tank takes 2 stacks; Death
Knight and Retribution paladin damage dealers taunt and take one each, under a paladin's Hand of
Protection when one is free; nobody reaches 4. The guide fights near his table or just behind him,
since puddles can no longer be eaten, and starts with a feral druid taking two stacks under every defensive, or a stand-in tank taking one
and a cat druid under Pain Suppression two. In window 156 phase 3 came in 4 of 30 normal and 3 of 30
heroic pulls; puddles killed 46 and 32 in phase 3, many in the final collapse (one normal pull lost 12
within 3 s), and Mutated Plague killed 1 and 2.

- **A (recommended): keep as built.** Seven pulls are too few to judge a move, and the stack plan
  already loses almost nobody.
- **B: fight by his table.** The tank waits by the table (`ICC_PP_DRINK_STAND`, already in code)
  instead of on spot 30 and stays there; a stand offset from it needs navprobe.
- **C: add Pain Suppression.** A discipline priest casts it on the damage dealer about to taunt. Every
  roster design has a discipline priest; a 10-man comp without one skips it. A feral druid stays
  out: its taunt needs Bear Form, which encounter code doesn't switch, and design B's only feral is
  its bear tank.
- **D: B and C together.**

Replaces: B the phase-3 half of decision 122 and the boss doc row "P3 waits on wall spot 30"; C adds
to the row "Hand of Protection on a DPS sharer before its taunt" and replaces nothing.

### Q6. Which way the green ooze's target blinks

We recommend keeping the Blink toward the stack. The green ooze roots one player, walks to them and
erupts; the damage is split among everyone within 10 yd. A rooted mage of ours Blinks toward the
players coming to stack on them, and a warlock uses Demonic Circle the same way (decision 130), since
the root stays on. The guide uses them the other way, away from the ooze, to stretch its walk and buy
damage time, "at the risk of killing yourself or others". Distance decides who shares: on build
`6fb528b18` stackers within 10 yd of the target reached it 96-98% of the time, those 20-25 yd away
57-58%. In window 156 eruptions killed 128 on normal (23 of 30 pulls) and 146 on heroic (27 of 30);
the traces give no count per Blink.

- **A (recommended): keep decision 130.** A 20 yd Blink away from the stack puts most stackers 20 yd
  or more away, and each one who misses makes everyone else's share bigger.
- **B: the guide.** Blink and Demonic Circle away from the ooze.

Replaces: B decision 130, its row in restart-interview item 7, and the boss doc row "A rooted mage
blinks toward its stackers".

## Assumptions

1. While eating, the abomination also casts Mutated Slash on its kill pick whenever that target is in
   melee reach, biting from the spot inside its puddle nearest that target (separate cooldowns;
   closes the Known gaps line "The driver slashes only with nothing to eat").
2. On heroic, while the 82%/37% hold is on, the abomination spits on no green ooze, so it meets the
   transition with 90+ energy for two spits (the guide's 90; at its 100 cap any ooze spit leaves it
   under 90). It costs the ooze's slow during the hold, from 82%: 20 of 30 25H pulls spat on 1-3
   oozes between his 85% and 80%; 28 of 30 still reached 80% with 90+, and the other two kept every
   transition chase slowed.
3. Bloodlust waits while Tear Gas stuns the raid on a normal transition, so it starts as he resumes
   and the abomination despawns (25N 631_17 spent half of it stunned).
