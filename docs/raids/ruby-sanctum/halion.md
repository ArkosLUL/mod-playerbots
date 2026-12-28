# Halion

Boss id 6, slug `halion`, prefix `hal.` ([README](README.md)). Code: `src/Ai/Raid/RS/Halion/`, nodes `rs
halion …`; core `boss_halion.cpp`. *Outside* is the physical realm, *inside* the twilight realm.

**Compass.** +x is north, +y is west; 0° points north and grows counter-clockwise. The room's centre C is
(3156.04, 533.27), its floor z 72.9 with direct paths and clear sight everywhere out to 50 yd (navprobe).
He stands at (3156, 533.8) facing south. "Off his facing" counts from his mouth, his left flank (east)
first.

## The fight (core)

Phase one is outside down to 75%, phase two inside down to 50%, phase three both at once. Values are 10N
/ 25N / 10H / 25H; those marked *est.* are computed and wait for a trace.

| Ability (ids) | Script |
|---|---|
| Both dragons | Health 11.2M / 40.4M / 15.3M / 58.6M, times the server's raid boss modifier. Reach 18: **a tank within 20.8 yd never moves him.** Past that he runs at about 10 yd/s, right into a walking tank, and rests within 0.4 s of the tank standing still in reach. Swing 1.5 s, about 7k (*est.*) / 14-22k, one in ten over 25-36k / 9k (*est.*) / 34-36k, one in ten over 40-48k, on a geared tank. **A second attacker on his tank makes him circle** (core `MoveCircleChecks`), unless that tank's melee target is Halion: he walks off about every 9 s and sweeps his mouth through the raid. Tauntable with diminishing returns; immune to control, roots and knockback. Berserk 8 min after the pull, in both realms |
| Breath 74525 fire, 74806 shadow | First after 10-15 s, then every 10-12 s, 2 s cast, no turning meanwhile: 17-22k / 26-34k / 26-34k / 39-51k in a 24° cone, 60° on 10N |
| Cleave 74524 | Every 8-10 s, 75% of a swing on the tank and 9 more within 10 yd of him, front half only |
| Tail Lash 74531 | Every 10 s, 82° behind him, 30 yd, 2 s stun. **95-130° off his facing nothing directional hits** |
| Meteor Strike 74638, outside | After 20-25 s, then every 40 s, on any player outside, tank included. Marker 40029 at once, impact 6.5 s later: 12 yd, 19-21k normal, 75-85k heroic. Then four arms of flames 8 yd apart, 46-48 yd long within 2.5 s, 25 s, 5k / 5k / 8.5k / 12k a second. The arms leave at 0/90/180/270° from the **marker's own facing**, readable through the whole warning; one flame in five turns 45° |
| Adds, 25H only | Each impact brings a Living Inferno 40681 (1.08M, 24-32k a swing, immune to taunt, passive 3 s) and up to 12 Living Embers 40683 (202k, 263k with the modifier; tauntable, passive 4 s). Every 2 s the Inferno burns everyone within 15 yd and gives each Ember there Awaken Flames, +30% damage and health a stack |
| Fiery Combustion 74562, outside; Soul Consumption 74792, inside | First after 15-18 s, then every 25 s; first 20 s, then every 20 s. Never on the dragon's victim. 4k every 2 s, a Mark (74567, 74795) that gains a stack a tick. **Any end of it, a magic or a curse dispel, leaving the realm or death,** hits everyone within 12 yd (Combustion throws them about 36 yd) and leaves a 60 s patch of 6 yd, +10% a stack. Heroic patches lie in both realms and burn on (Combustion) or snare by half (Consumption) |
| 75% | Halion is stunned and unselectable, portal 202794 opens under him, Twilight Halion 40142 appears at home with an empty threat list. **His timers run from then on, whenever the first player goes in** (0-30 s later, 19 pulls): the script asks only for a victim, and a pet will do |
| Dusk Shroud 75476, inside | 1.5k / 1.5k / 2k / 3k a second on everyone within 40 yd |
| Twilight Cutter 74768, inside | 21-23 s after 75%, whoever is inside (19 of 19 pulls), then every 29 s, for 9 s: one beam through the middle on normal, two at right angles on heroic, turning clockwise, 8.2° a second on average. The orbs walk a 15-point path at a steady 5.5 yd/s, 43.8 s a turn, so seen from the middle the beams turn at 6.7-9.3°. 14-16k normal, **42-48k heroic** every 0.3 s within 2.5 yd; a firing orb (46 yd out) 27-33k within 10 yd. The orbs show the angle all the time; one with aura 78861 fires |
| 50% | Halion wakes with an empty threat list and goes for whoever hits him first. Portals 202795 in, 35 yd north and south; 202796 out, 35 yd west and east |
| Corporeality 74826-74836 | [README](README.md#instance-script). It corrects itself: damage split within 1.4 : 1 stays at 40-60% with nobody stopping. **A realm that deals nothing in a 10 s window heals both dragons 2%** |

Dying inside puts the body outside. Every friendly dispel reaches 40 yd. The portals despawn about a
second after the boss state leaves `IN_PROGRESS` (`smart_scripts`).

## Who does what

`Split` (`HalionPlan.h`) deals the jobs at the pull and once more at 50%; after that nobody changes realm
except to replace the dead. A player keeps the job he is doing: a human tank who holds a dragon for 3 s
gets it, a human inside counts for the inside.

| | 10N | 10H | 25N | 25H |
|---|---|---|---|---|
| Raid it is built for: tanks, healers, damage | 2, 2, 6 | 2, 3, 5 | 2, 5, 18 | 3, 5, 17 |
| Outside in phase two | tank | tank | tank, healer | tank, Ember tank, healer |
| Inside in phase three | tank, 1, 3 | tank, 2, 2 | tank, 3, 9 | tank, 3, 7 |

- Main tank outside, first assist tank inside, second assist tank the Embers. Fewer tanks: the sturdiest
  plate damage dealer fills the missing job; a third tank on another size deals damage.
- Paladins and Discipline heal outside first, druids inside. **On 25-man the holy paladin goes in for
  phase two and Discipline stays out** (`StaysOut`), if the raid has both: outside there is next to nothing
  to heal, and his Beacon and big heals belong on the tank inside. At 50% he comes out again. In any other
  raid the first of the outside healers stays. Melee go inside, ranged stay out; rogues,
  death knights and cats leave first when there are too many melee, since they hit the Embers hardest.
- A dead tank's job goes to a spare tank, then the Ember tank, in phase two the outside tank, then a
  plate damage dealer. A raised player goes back in when the inside lacks a healer or has fewer than two
  damage dealers.
- When nobody alive belongs inside in phase two, everybody left goes in: the core ends the pull only once
  nobody lives in either realm, so one healer outside would hold it open for minutes.

## Keeping him home

Both dragons are fought where they appear, in the room's middle. The raid starts 35 yd east, so the pull
alone takes Halion about 20 yd off. `SteerHome` (`HalionPlan.h`, run by `HalionHoming.cpp`) brings him
back:

- **One lead.** When he rests more than 5 yd from home outside, 4 inside, or his tank has him in reach
  there, the tank runs to a spot 8-19 yd past home on the far side, farther the nearer the dragon is, and
  stops dead (`rs halion halt`) once the dragon passes within 3 yd of home. In simulation he rests within
  4 yd of home in under 10 s from anywhere up to 38 yd off, the pull included.
- **Only with time for it**: inside, a lead must end before the tank's walk for the next volley. Without
  the time, or off home by less, the tank stands still, so that he rests where he is.
- **The raid stands for the dragon at home** during a lead, else for the place he last rested, never for
  one on the run. The ball changes flank when the lead spot is within 14 yd of it, never while a meteor
  falls, and turns after his facing only when his victim has stood still for 5 s.
- **He sleeps through phase two where he stood at 75%.** Left over 5 yd off home, his tank must lead him right after
  50% and makes no threat meanwhile.
- A bot tank only: a human tank's dragon is followed, not steered.
- **A first lead** drags his mouth through the raid, so melee stand still until the tank has held him 3 s, no lead runs and he is
  within 5 yd of home, 9 s at most, bot tank only.
- **Nobody makes threat before the tank**: until a tank has held Halion 1.5 s or the opener ends, healers
  heal only below 80% health and no resistance aura goes up. Both turned him on a healer in the first
  second. At 50% the healers outside hold back the same way for 2.5 s after he wakes, shields and Penance ahead included (`IsHalionHealEarly`).
  Heals that answer or run ahead of a forecast hit still go: his first two swings can kill the tank.
- **For 12 s after a dragon wakes no other tank hits him** (`SPARE_TANK_HOLD_MS`) while his own lives. Their Icy Touch took him, his tank
  spent the taunt to get him back, and the next dealer he turned on died: 9 of 13, against 0 of 10 with the taunt ready.
- **With his taunt on cooldown a paladin tank casts Righteous Defense** on the damage dealer or healer his dragon has turned on
  (`GetHalionDefended`): 40 yd, no global cooldown. Death follows a turn by 0 to 1.4 s.

**The dragon of a dead tank** turns on whoever has the most threat, who stands in the ball or the clump.
That player runs to the tank's place (`rs halion lure`: 15 yd south of the dragon outside, 16 yd out on the
tank's bearing inside, never through a beam) until a tank has him. Only after a tank held him and died or
left the realm: at the pull and while a living tank taunts him back nobody runs. This comes before
carrying a Combustion or Consumption out and before a portal: a carrier would pull the dragon 40 yd away,
and at the tank's place the blast reaches nobody else.

## Outside

- **Tank** 15 yd south of the dragon's resting place, at home (3141.05, 532.55), alone in front.
- **Ball.** Everybody else stands within 5 yd of one point, 15 yd out and 112° off his facing, on his
  left at the pull; melee on his side of it. Hunters stand 27-33 yd out on the same flank: with his
  reach, anything under 26 yd is too close for their shots.
- **Meteor on the ball** (marker within 20 yd of it): it crosses under him to the other flank, 28 yd in
  about 4 s, and stays. Any other marker moves nobody. Each member keeps 3.5 yd off the four arm lines
  and 4 yd off live flames. Whoever can't get through before the impact walks round the mark.
- **The outside healers cross one after the other**: the one whose way is clear soonest casts on until 1 s more is left
  than he needs to be out of the blast and past the last arm line on his way. Later the arms cut him off.
  In a patch he goes at once. Beside a real player who heals, the bot crosses last.
- **Meteor on the tank**: 14 yd onto the diagonal away from the ball, 7 yd from the marker after the
  impact. His tail may point at the ball for 4 s, his mouth never does. A marker within 13.5 yd of the ball too, under
  a tank who has just taken over beside it, sends the ball across as well.
- **Combustion**: the carrier runs to a slot 40 yd out on his own flank, clear of patches, portals, the
  other carrier and by 13 yd of everybody else outside (hunters stand far out too). One who can't cure
  himself takes a slot within 36 yd of the ball, or no dispeller reaches him, and a new one when the ball
  changes flank. Its cures are vetoed until it stands there, then one named dispeller acts, the carrier
  itself first. After 8 s it is dispelled anywhere nobody is within 13 yd, after 12.5 s in any
  case; the ball changes flank for a carrier who won't leave it, never while a meteor falls. A Consumption that
  lands in the half second of leaving the realm stays on him outside and is carried out the same way.

## Adds (25H)

- Hunters misdirect the Inferno to **Halion's tank**, who spends a strong cooldown on its first 10 s and
  keeps his last one for it unless he is low. **Nobody else takes it as target until he has held it for 2 s**, or 14 s.
  Area spells may hit it meanwhile (§ Decisions). An Inferno that reached him later than 4.2 s killed 6 raiders on average, a
  prompt one 0.4.
- **Threat decides who gets a new Inferno, and at 4 s nearly all of it is Misdirection's.** Summed from the recorded hits it
  names the holder at 6 s in 96% of 221 waves: a prompt wave gives his tank 22k by 4 s, one later than 6 s nothing, the best other
  raider has 10k in both. Any hit starts Misdirection's 4 s, a shot still flying at Halion, an Explosive Shot's tick or a
  Combustion mark too: started by a hit on the Inferno, 7% of windows bring under 10k, by one of those 30 to 100%.
  - **In phase three hunters whose Misdirection is ready stop shooting 3 s before a landing** (`hal.hold` `aim`: `AIM_AHEAD`), cast it
    0.7 s before, and open on the Inferno. No Volley from the mark on, no Explosive Shot in the last 4 s. Only once an Inferno has been
    seen in the fight. Waiting after the landing instead costs more than it wins (replay).
  - While it runs, on every wave: no Hunter's Mark, trap, Volley or Aspect of the Viper, and no shot at anything else. A hunter
    with Combustion keeps it.
  - **Halion's tank pulls it from afar** (`rs halion pull`, up to 30 yd, not while Halion needs him): Avenger's Shield, Heroic Throw,
    Icy Touch, or Death Coil when that is out of reach or has no rune, Faerie Fire. In phase three he saves the first two while no Inferno lives.
- Hunters shoot earlier only under Misdirection. It runs to one and stops 10 yd off, under a bow's 11 yd, and the other often
  stands on the same spot: he steps up to 20 yd along his ring to a place 12 yd clear of it. The one it is after stays, it
  would only follow. At 50% one of them keeps it, or the first Inferno of phase three comes
  without one; every other spends it on Halion, or he turns to casters.
- **His abilities go to the Inferno until it dies, his swings stay on Halion** (`GetHalionSwing`, the generic melee
  node blocked meanwhile): it can't be taunted, so his damage is what holds it, and swings on it make Halion
  circle. He turns to Halion
  when somebody there reaches the dragon's brake (`BrakeOf`: 90% of his threat until 80% in Halion's first 20 s, then 100%
  until 95%). With a lower limit than the brake's he would stay on Halion for good. Damage on the Inferno stops at 90% of
  **his** threat, its victim's too, while it is within 15 yd of him; farther out only its victim's threat counts.
- **In phase three a loose one burns**: off him for 2 s and more than 15 yd away, all ranged shoot it without that
  brake or the 14 s wait. He can't fetch it back, and held back it lived 38 s among the raid instead of 20.
- The **Ember tank** stands in the ball and collects with area threat and taunts; in phase one the
  twilight tank helps. Rogues outside keep Tricks for it. **No area taunt within 30 yd of Halion**: the
  core adds his reach to its 10 yd, so from the ball it always turns him, and his next cone hits the ball. **In phase
  three he uses nothing that hits more than one target** until Halion's tank has the Inferno or it is 8 s old, and
  until 14 s while it is within 14 yd of him (`RsHalionCollectMultiplier`, area and chain targets, glyphs and Berserk
  counted): a bear's Maul and Swipe took it 20 yd from Halion's tank, 36 dead in 3 waves, and once more on its way to
  him, the moment after it had turned on him.
- **In phase three he stands 3 yd past the ball's middle, away from Halion's tank** (`BallSlotAwayFrom`): with an
  Inferno within 15 yd an Ember needs 1.58 times its health. No farther, and in phase one not at all: at the ball's edge
  the melee have one in reach for 48% of the time instead of 92 (phase three 62 instead of 95, at 3 yd 77).
- **Death Grip** (`hal.grip`), one at a time, on an Ember within 16 yd of the Inferno or out of the Ember
  tank's taunt. The tank grips himself if he can, else a death knight in the ball whose Ember the tank's
  ready taunt takes over; the twilight tank leaves that one alone. It lands 17 yd or more from every
  Inferno, never nearer to one than it was. `rs halion taunts` keeps every class node off Grip.
- Ranged kill the Inferno, then Embers, the most Awaken Flames first.
- **Melee stay on Halion through a wave** (`StaysOnDragon`) and hit the Embers with what reaches several: with three awake
  within 8 yd of the bot the `rs halion pile …` rows start Whirlwind, Divine Storm, Consecration, Fan of Knives and the cat's
  Swipe, `rs halion decay` puts Death and Decay on the pile's middle. The class's own rows count enemies round the
  **target**, and the Embers stand about 12 yd from Halion's middle, so on him they never fire. Melee take an Ember within
  8 yd only while he can't be hit (after 75%), while they are held back from him, or in phase three at step 4 or lower.
  Held back, no death knight places it: it reaches Halion too.
- **The wave nearest to 6:35, and every later one, is left to the Ember tank** (`IsLeft`, seen from 6:15 on, in phase three with
  an Ember tank alive): the Berserk comes before those Embers go berserk themselves, 120 s after they
  appear. Nobody else outside takes one, aims a damage spell at one, or casts an area spell with fewer than three other
  targets round it (`RsHalionEmberMultiplier`), unless a player's skull is on it. The Inferno is killed as ever.
  Waves come at any time in phase three, so no two clock times name them.
- At 75% everybody stays out until the Inferno is dead and three Embers live, 20 s at most. **In the last 1.5 s in
  which all still fit before the first volley the tank and his healers go ahead** if the Inferno is at 45% or less with
  seven Embers at most; the raid shoots on from the portal and follows once it is dead and five Embers live. Waiting for
  its death instead missed the volley by 1-3 s in 10 of 30 pulls, and 20 s more were lost.
- **A meteor still falling at 75% counts as adds, on every size**, until 1 s after it lands: nobody goes to the portal under
  it and its wave is killed first. On 25H the entry is then after the first volley. Before, two raids walked into it (11 hit,
  most of them healers), and three left its wave alive outside: 6 Embers and the Inferno at 50%, 13 to 17 dead in the next minute.

## Inside

- **Going in**: the twilight tank with one external, HoTs and a shield; his healers 1 s after him (the one
  who heals outside later only once the adds are done), the raid 2 s. Without adds he enters within 0.4 s of 75%, so the HoTs start 6 s and the external 2 s before
  it (with adds: no Inferno, no falling meteor and three Embers at most, else at the portal). An external dealt to him but
  not up yet holds him at the portal, 1.5 s at most. If he isn't in after 15 s, the next tank goes.
  - **All or nobody before a volley**, but for a raid still killing the last adds on 25H: he goes only when his walk and 9.5 s more fit before it (the raid's
    longest wait, its own 4 s, 1 s to walk; heroic 8.5 s, whoever stands at his place there needs no walk), else
    after it, 35 s after 75% at the latest. A tank who went
    in 5-8 s before one was alone for 15 s, because healers and raid can't come out under the beams, and
    died. A human tank who goes in earlier is followed without that wait.
  - The raid waits until no breath runs and the dragon rests within 5 yd of home, 4.5 s after the tank at most:
    they come out beside a dragon being led.
  - **Heroic: nobody arrives in front of him.** Both realms share their coordinates and the portal works from up
    to 18 yd, so a bot that takes it on the way comes out where the ball stood, four of five in his front
    half. From the tank's step on everybody waits 11 yd from the portal on the clump's bearing (never in
    flames) and goes in only within 20° of it. But for the twilight tank nobody goes in during a breath, in
    phase three either, nor in his first 4.5 s inside while the dragon is led or faces within 60° of that bearing: a tank who
    comes from the ball often comes out on the raid's side and drags the mouth past it (14 of 16 deaths on arrival, in
    two pulls).
- **Tank** 16 yd out (14 to 19), always 47° or more ahead of the beam that comes after him
  (`TANK_REST_LEAD`): during a volley he steps on as it closes in, no farther than its end asks. Between
  volleys he stands wherever the next one will start 30 to 62° behind him, else he goes to 58°
  (`TankWaitBearing`, 1-2 yd of the 17 he walks a cycle) right after a volley, the nearer way: the clump
  stands for it already, so until he is there it stands in the dragon's mouth. **At 30° the clump, held
  between the same beams, had its melee in front of the mouth** for 60% of their time. 47° alone isn't
  enough: the wait window, the flank and the melee columns moved with it. For a human tank the clump
  follows where he stands until 4 s before.
- **Clump** on the dragon's left flank, 97° from the tank's bearing: melee 14.5 to 19.5 yd out in columns 4°
  apart, 2° to the tail, since Cleave ends at 90° and Tail Lash starts at 139° (138° at worst in simulation);
  ranged and healers 19.5 to 24.5, hunters 27.5. It stands and casts while its gap holds, and moves on in
  short steps, no farther than the rest of the volley asks. On heroic it stands in the gap beside the
  tank's. Its gap is chosen from where the tank **will** stand when the beams start; chosen from where
  he stands now, members end up in the wrong gap. In simulation it stays 2.5 yd or more off every beam
  with the dragon up to 4 yd from home, and nobody stands in the Cleave between volleys. **A patch may move the flank
  by up to 25°, but never into the tank's own gap** (`LeadBehindTank`, `FitsBehindTank`): there the clump keeps clear of
  the beams before his mouth for 9 s, and one Cleave killed up to eight. A place no other spot fits stays in the patch.
- **The beams' speed is a constant** (`ORB_RATE`). Measured over a second and carried 16 s ahead it was
  up to 18° wrong, the planned places went back and forth between volleys, and all inside with them.
- **No Killing Spree** from 6 s before a volley to 10 s after its start: it throws the rogue through the
  beams, and one still hits 0.1 s after the 9 s.
- **A volley is never called late.** A breath can hold one back 2 s, and the next then follows in 27, so
  it is timed from when that one was due (`NextShot`). In simulation beams 2 s after the call miss the
  clump; 1 s before it they hit it on heroic.
- **No path crosses a firing beam**: every walk inside is tested against the beams' coming places, and a
  bot that can't reach its place holds its own gap.
- **No path crosses a patch or his mouth** (`AroundFires`), except from 6 s before a volley: a carrier who dies near
  the ball leaves one where the clump will stand. The walks to a portal, in either realm, go round too. The mouth is a 13 yd circle
  round the tank, or the dealer standing in for one, who holds him (`WithTheMouth`): Cleave jumps up to 11 yd from the tank to whoever is before the dragon.
  A meteor's crossing goes straight.
- **Whoever stands in a patch under beams leaves it** (`StepOutOfFire`) for the nearest clear spot no beam reaches on the way. Holding
  one's own gap alone kept carriers in the patch they had just left behind.
- **Consumption**: to 32-40 yd in its own gap, 35 at most under beams, alone within 4 s on average and
  6.8 s at worst (simulated). Dispelled once nobody is within 13 yd. The patch burns on after 50%, so the
  slot keeps 12 yd off the exit portals from 75% on, off all four in phase three. That is a wish only:
  as a hard rule it pushed carriers within 3.2 yd of a beam.
- **Consumption, heroic**: the patch hits its own carrier for 9-10k at once and again each second, so he is
  dispelled from 75% health, a healer from 90%, or after 8 s. The nearest healer heals him meanwhile, on top
  of a HoT or shield. **A healer heals himself first until he is fit** (`rs halion self heal`, instants on the walk; the
  prediction counts him as busy), else he keeps healing the tank and waits. Hand of Freedom from an inside paladin comes first,
  to a healer once he stands at his slot, healers before others; the dispel
  waits up to 1.5 s for it. Freedom doesn't lower the 90%: under it 3 of 22 healers dispelled at 60-90% died, 1 of 26 from
  90%.
- **Snare**: a walking druid shifts out of a heroic Consumption patch (`hal.shift`), a tank only while
  nothing is on him. Taking any form removes the snare. The core lets a tree or moonkin recast his own;
  a cat or bear leaves his and takes it back in the same tick. The patch snares anew every second, so a
  shift that would buy under 0.4 s waits for the next pulse.
- **Raid cover** (`hal.cover`), one a volley: Aura Mastery, Divine Sacrifice, Divine Hymn, Tranquility.
  The channels start as the volley ends. On 10-man only while a Consumption is out; at any time when the
  inside is under half health.

## 50% and phase three

- The outside tank stands ready with HoTs from 52.5% and hits first. His cooldown goes up 2 s **before** 50%,
  one that cuts hits first, because Halion strikes 0.2 s after waking: for 3 s on 25-man, one after the other
  for 16 s on 10-man, where no healer is with him yet.
- **When the inside tank dies the next one walks to the nearer portal at once**, waits 6 yd from it clear of patches
  (`WaitsAtGate`) and crosses with the first 4 s without a beam. The raid's Embers have no tank from then on.
- Leavers take the nearer portal if they reach it 1.2 s before a volley, else walk the volley first; a
  Consumption carrier goes once clean. The ball forms on the flank most come out on.
- **Damage on one dragon makes threat on the other once its dealer stands in that realm** (`SPELL_COPY_DAMAGE` deals it again), so a
  bolt in flight, a dot or an Ignite takes Halion off his tank whatever `hal.hold` says. Dealers therefore stay inside and cast until the tank
  outside has held him (`WaitsForOutsideTank`), 8 s at most, never past the last chance before a volley; those with Misdirection or Tricks
  ready go at once. A mage's Ignite adds up while he crits and pays 45 to 190k in one tick 2 s after his last crit: with 20k a tick or more he
  stops casting and waits at the exit until it is gone (`WaitsForIgnite`).
- **Group heals inside** (`rs halion group heal`, `rs halion chain heal`): with three raiders under 85% the holy priest
  casts Circle of Healing and Prayer of Mending before his heals ahead, the druid Wild Growth before single heals, the
  shaman Chain Heal after his heals ahead. A spike on the tank and a hurt Consumption carrier come first. The class
  nodes fail here: `PartyMemberToHeal` often names somebody outside, and then `rs halion realm heal` casts single heals.
  Under 40% mana the shaman's node casts Mana Tide first: the class node sits below the heals and came up to 72 s late.
- **Innervate from 50% on** (`rs halion innervate`): to the healer of the druid's own realm with the least mana, under
  50%. The class node, blocked meanwhile, gives it to the druid himself.
- **Judgement of Light inside** (`rs halion light`): one retribution paladin of the inside judges Light in phase three
  while nobody else's is on the dragon; his Judgement of Wisdom is blocked meanwhile. Else nobody keeps it up there (7% of
  the time).
- **Corporeality**, not in the burn. Tanks die ten times as often under a dragon at step 7 or higher as at 5. **The
  outside dealers balance it by what they shoot**: their dragon at 5 or higher, nobody of them takes an Ember; at 6 every second
  ranged leaves a held Inferno for him too. Each wave takes them off him for 20 to 30 s, two or three checks in a row, so an answer from 6 comes too late. At 4 or lower no more of them on Halion than dealers live inside, at most 6, at 3 or
  lower 4 (`DealersOnTheDragon`, `UpdateBalance`); the others take an Ember, or stop when there is none (`hal.hold` `balance`).
  **The inside slows down when the outside dragon grows** (`DealersToStopInside`, `StopInside`): with him at 6 one in three of its
  dealers stops, at 7 or higher two in three, nobody where fewer than three live. Paladins and rogues stop last, for Judgement of Light and
  Expose Armor. Tanks spend a cooldown at step 7.
- **Burn** (`hal.burn`): below 4%, or in the last 40 s before the berserk, damage dealers ignore the
  Embers. Ranged still kill a living Inferno first: with one up half the raid was dead within 30 s.

## Keeping a tank alive

- **Predictive healing** ([shared part](../README.md#predictive-tank-healing-raidpredictivehealingh)), heroic only,
  from 75% on, one prediction a realm (`HalionPredict.cpp`): on normal no tank dies in one burst. It counts
  the dragon's swings and the breath during its 2 s cast, the Infernos', and a Cleave 8 s after the last
  (`dragon.cleaveMs`, from the cast script), 0.6 s ahead while it is overdue. The paladin, the shaman and the
  holy priest heal ahead, Discipline and the druid answer spikes only: heals ahead need long casts. A healer
  standing with the clump may give instants on the move; one on any other walk is not counted.
- **A death no heal stops** (`IsHalionDeathDue`: short by more than the 23% the hits can roll lower) presses
  the tank's button, one that cuts hits first, then an external of his realm even on top of a running
  cooldown; its caster drops the heal it is casting. The health limits below stay as the fallback.
- **Beacon of Light, Sacred Shield and Earth Shield sit on the tank of their caster's own realm**
  (`rs halion tank buff`, `HalionBuffs.cpp`), on the twilight tank already while both still wait outside. The
  class nodes, held here, pick the main tank or go by distance, and both realms share their coordinates.
  Sacred Shield is on one target at a time: the one put on the twilight tank before he goes in stays there,
  and a paladin gives none to a slowed carrier, else two rows pull it back and forth every second.
- **A warrior tank keeps Demoralizing Shout on his dragon** (`rs halion demoralize`), above Shield Slam, Revenge
  and Devastate, unless Demoralizing Roar, Curse of Weakness or Vindication is on it.
- **A warlock a realm keeps Curse of Weakness on the other dragons** (`rs halion curse`, `HalionCurse.cpp`), affliction first, else
  demonology; whatever he is shooting at. His Agony and Doom are blocked meanwhile, for a warlock's curses replace each other on a target.
  A destruction warlock keeps Curse of the Elements. Never under a warrior tank: of Shout and Roar (411 attack power each), the curse (478) and
  Vindication (574) the core keeps the strongest (spell group 1062), whichever came first, so the curse would lock out his shout.
  Vindication throws the curse off and lasts 10 s: he casts again in each gap. Inside he renews it at 52%, so it runs up to 2 min on.
  Halion is immune to neither, in no size.
- Lay on Hands stays with the class nodes (the user).

## Holding back, cooldowns, movement

- **Heroism** (`hal.lust`) once a tank has held Halion for 5 s at the pull, every size; one shaman, none later in the fight.
  Class nodes never cast it here.
- `hal.hold`: `opener` until a tank has held the dragon for 2 s (5 s after its first victim, 8 s at
  most; from 50% on a lead home doesn't count as held), `threat` from 90% of the tank's threat until 80% in the first
  20 s after a dragon wakes, then from 100% until 95%. He turns only at 110% (melee) or 130%; early on 15 of 72 stopped
  climbed more than 0.1 further, later 2 of 273. **While the dragon is on somebody else, `threat` counts against
  his tank in that realm**, else everybody goes on and he goes from one to the next until the next taunt. A tank just
  raised has no threat, so all stop until he taunts. Misdirection and Tricks run through the opener.
- **Inside, every ready Tricks and Misdirection goes to the tank** (`GetHalionRedirectTank`), Tricks within 20 yd;
  the class node, which gives Tricks to a damage dealer, is blocked there. Those who go out at 50% save theirs from
  57% on, for Halion's tank, the first Inferno and the Embers.
- **Expose Armor** (`rs halion expose`), phases two and three: the class trigger leaves it out when a warrior or a
  hunter's worm is anywhere in the raid. Here one rogue a realm keeps it on the dragon when his own realm has neither.
  From 11 s before it ends he saves his points for it: Rupture and Eviscerate wait, Slice and Dice while it runs.
- `hal.burst`: a damage cooldown or potion waits when a change would cost 3 s or more of its usual 15.
  How soon comes from the dragon's health loss over the last 10 s, how long the bot is then without a
  dragon from the walks, the portal's order and the adds. So before 75% all who go in wait about 12 s,
  before 50% only those the coming split sends out with a walk that long; in phase three nobody. The
  hold runs on until he is over, then the usual 5 s of tank contact count. A cooldown that would lose a
  use before the berserk or the kill by waiting goes at once (`hal.burstlet`). Hysteria waits for the one
  it is cast on. Heroism is exempt.
- A tank's own cooldowns come one at a time: under 40% health, during a breath when under 70% (normal
  50%), within 3 s of a volley, and in the windows above. An external follows when none is ready, or
  under 30%. **25H, in the first 10 s and from phase two on:** under 65%, at every breath, and the
  external on top under 45%, because two or three hits (swing, Cleave, breath, 25-42k each) kill a full
  tank within 2-4 s; an external for a breath still only under 70%, for a volley or an
  Inferno under 80%. There a button that only adds health (Last Stand) doesn't count as cover for "low": the next one goes on top, unless an external runs. "Low"
  spends the last cooldown too, so the outside tank may miss it at an Inferno. Human tanks are called.
- **On heroic a healing paladin gives Hand of Sacrifice only from 90% of his own health**, others from 50%: the 32-34k that
  come back in phase two are more than his 29k. The class node for someone nearly dead keeps to it too.
- Paladin tanks never cast Avenging Wrath here: it locks Divine Protection for 30 s.
- Druid tanks keep bear form: between two targets their class strategy would shift them out.
- One paladin a realm holds the resistance aura, fire outside and shadow inside (`hal.aura`). The shared
  `RaidResistAura`, opener and cover helpers know one realm only, so Halion deals his own.
- Each bot has one planned walk (`hal.walk`), written by the tick. **A bot in a cast gets no tick**, so
  any other bot's tick plans for it and interrupts the cast when it would run past the time the walk can
  wait (`HurryCasters`).
- `PartyMemberToHeal` offers members of the other realm. `rs halion realm heal` finds the healer a target
  in its own.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Middle of the room, dragon never moved | all 9 filmed kills | The edge (seven guides): the tank stands in the flame ring |
| Raid crosses under him at a meteor, every size | 7 of 7 filmed 25H kills | A 17 yd sidestep: 1 s shorter, but melee lose him |
| One outside healer stands while the other crosses | with both walking the outside tank got a third of his healing and died 1.06 times a minute, 0.07 with both standing | Both at once: they stood 2.6 s before the impact for nothing |
| Inferno on Halion's tank, Embers on another | they must stay 15 yd apart; 7 of 7 kills | One add tank |
| Halion's tank uses his abilities on the Inferno, swings at Halion | guides: no taunt works on it, one aggro pull wipes the raid; it stayed on him 80% of the time in half the waves without | All on Halion, for his threat there; all on the Inferno: Halion circles |
| Ranged on the Inferno, melee on Halion with area damage on the Embers | the user, from the second study | Melee on the Embers, as in the kills: they were on Halion 8% of a wave |
| The last waves of Embers left to their tank | the user, from the second study: 7 to 10 s sooner in replays | All killed: the raid's damage goes into adds the Berserk outruns |
| Area spells may hit a fresh Inferno | with a hold on them within 30 yd the waves lived longer and he had 2% more health at 1:45; Infernos came late as often (20%, 17% before) | |
| The first tank leads him home on the run | 1 of 90 pulls had him off home past 12 s | Standing until Halion rests: none of 60, for 0.06 to 0.09M of damage in the opening |
| Up to 20 s of adds at 75% | both filmed wipes had old Embers at the next meteor; the clock inside runs on meanwhile | In at once, as filmed: here two tanks would need over a minute for an Inferno |
| Left flank inside | both flanks kill; a bot that lags drifts to the tail, which stuns, not to the mouth | Right |
| A dead tank's dragon is run to the tank's place | the user | Standing still: one breath killed nine |
| Paladin inside for phase two, Discipline out | the user, from the video study: with both inside, the outside tank lived through the first 25 s after 50% in 51% of replays, against 88% when they change places | The paladin inside to the end: the outside tank falls lower |
| The bots' default talents stay | the user | Improved Demoralizing Shout and the like for a gain here |
| Heroism at the pull | the user, once 75% came at 1:48: 10 s less brings it ahead of the third meteor's mark (1:44), as in three real kills | Phase three, as in most filmed kills. At the pull with 75% at 2:05 it fell on the third meteor and won nothing |
| Outside dealers balance the dragons by their targets | guides: stay near balance, switching between Inferno, Halion and Embers. Replayed over 60 pulls: step 7 or higher 0.8% outside and 3.2% inside of phase three, from 7.0 and 8.4 | A stop for every second one at step 2 or 3 in both realms: a dragon stood at 7 or higher for 15% of phase three. No stop: worse |
| Inside dealers stop from outside step 6 on, every size | [guides](../../plans/icc-test-runs/polish/plans/halion-r16-tactics.md): stop in a realm until the other is back at 50%. Outside, tanks die 0.13, 0.29 and 0.69 times a minute at step 5, 6 and 7. Replayed: a fifth fewer tank deaths for 6 to 8% of phase three's damage | Every second one from inside step 2 or lower only: 3 s a pull, the outside dragon at 6 or higher half the time |
| Outside dealers leave the Embers at step 5, an Inferno at 6 | replayed: step 7 or higher 5.7% of phase three, 20% with 6 and 7 | The cap at 4 one lower too: the same, with more damage on Embers. A melee out and a ranged in: 17% |
| Seven dealers inside and ten outside in phase three, dealt at 50% | the user: with 11 against 6 outside dealers stood idle to keep the dragons level | One melee more from 6:15 |
| Tricks and Misdirection inside always on the tank | the user's rule at [Festergut](../icecrown-citadel/festergut.md) | On a damage dealer: 31 stops began within 9 s of one |
| Three tanks on 25H, three healers on 10H | the user | Two and two |
| Heroic without a zone buff or less health, in its own test gear | the user; 25H needs about 230k damage a second with the adds, 10H 42k | Icecrown's 30% buff in tests, or no health modifier: back to the user when clean pulls run out of time |
| Bots read the marker's facing and the orbs' angle | players see the first arms and the orbs | |

No cheat is left, not even a gated one.

## Known gaps

- 25H was killed in 109 of 596; 10-man has never been pulled. In phase three a tank dies and his dragon takes the raid.
- A damage dealer who opens too hard turns Halion on the ball within the first minute (1 of 30, eight dead): the brake
  can't stop a cast under way.
- **An Inferno not on his tank by 5.5 s is lost**: it stands over 15 yd off him (16 of 19), all ranged burn it, and he can't walk to it
  with Halion on him.
- With 7 or fewer alive and one realm empty he heals 0.2% a second: a late wipe's last health says nothing about the raid's damage.
- With the adds dead more damage dealers hit outside (10) than inside (7), so the inside dragon grows in those lulls and outside
  dealers stop; under a wave it is the other way round. The core compares both dragons' damage every 10 s, 2% apart is enough for a step.
- The heals ahead count no hit of an Ember, for no tank. A death knight who stands in as the Ember tank dies to them (5 of 60 pulls).
- **A raid that loses nobody is barely in time**: at its pace he dies at a median 7:46 with setup A, 8:02 with B, 8:03 with
  C, and 22 of 42 such raids make 8:00.
- With both hunters dead or out of range the tank's pull is all a new Inferno gets.
- Halion's tank goes from 60% or more to dead within 4 s in 23 of 60 pulls. No single cause: more hits than his pool, an external up in 6% of
  them, healing between the hits 0.31 of his pool (0.70 when he lives).
- Outside, a warrior dies three times as often as a paladin (0.37 a minute, 0.12) under the same damage: Ardent Defender
  saved the paladin 31 times in 60 pulls.
- A dealer or tank who turns him opens a Cleave no spot is safe from: about half the deaths by it.
- **Ranged pull the Inferno off Halion's tank 8-13 s into a wave**, at 44-85% of its health (4 of 12 loose waves): one mage or
  warlock dealt 100k by then, the tank 5-8k, and its brake at 90% can't stop a cast under way. A lower brake would
  kill it later; threat isn't in the trace.
- **A heroic tank dies faster than a healer reacts**, two hits, 74k together, within 1.8 s (median).
  Predictive healing answers it, but could have reached at most 57 of 114 tank deaths on 25H: for the
  others no healer was alive in range.
- The dragon of a death knight tank has its full attack power again once the leaving warlock's curse runs out, 2 min after 50%.
- Of 28 tanks who died with the raid up, 2 had an external of their realm ready. Saving those cast at 80% health or more
  gives 6 more one (replay); 20 die with none left.
- A lead can sweep a breath over hunters 36-44 yd out (seen once).
- The Inferno and Halion on one tank: if he dies there with cooldowns used, the twilight tank takes the
  Inferno in phase one, 15 yd from the ball; phase three then needs a new answer.
- An Inferno loose on a damage dealer isn't brought to the tank; without a hunter he meets it with area
  threat only. The Ember tank can take it by area damage alone, and then it stands in the ball.
- Without a shaman there is no Heroism. Its debuff ends at death, so a wipe clears it.

## What a trace answers

`tools/botobs/bosses/halion.py`; `--summary` prints clock, cones, falls, adds and deaths, `--guide` grades
the settled tactics until half the raid is dead.

| Question | Section | Keys |
|---|---|---|
| Where the 8 min went: damage per phase and realm, share into adds, seconds lost at 75% and 50% | `--clock` | `hal.phase`, `hal.realm` |
| Each Cleave or breath on others, who held him then, how far he was from home and how long, how often he was led back | `--cones` | `hal.tank`, `hal.twitank`, `hal.lead` (1 outside, 2 inside, 3 both) |
| Who had Halion in the first 9 s, whom he hit there, each area shout and whom it turned him on, who followed the first tank inside and how late | `--opening` | `hal.tank`, `hal.entry` |
| Swing sizes against the estimate, breath on others, each tank's lowest health and buttons | `--tanks` | `hal.tank`, `hal.twitank`, `hal.defensive` |
| Each tank who fell with a dragon on him: his last hits, the cooldowns he had left (a Divine Protection locked by Avenging Wrath counts as left), whom the dragon took, who ran, whom his cones then killed | `--falls` | `hal.walk` (`lure`) |
| Heals ahead and spike answers, and the figures heroic is judged by: a big hit finding the tank under 80%, the first tank inside dead before 50%, the paladin's casts, Beacon, Earth Shield, a dragon's attack power lowered, melee in the front half, beams and Tail Lash; Infernos on Halion's tank, deaths on going in, late entries, how often Halion circles, carriers dead or held long, 75% before the third meteor, the burn, deaths a minute with 20 up, group heals inside, what each Inferno cost and who took it, the shaman's mana, how the raid got in at 75% and adds left alive at 50%; tanks dead in one burst before 8:00 and at the Berserk, raiders killed by a Cleave under a tank, time at step 8 or higher, externals spent on a healthy tank, paladins killed by their Sacrifice; time at step 7 or higher and first tanks dead there, dealers' time stopped for corporeality, Infernos late on Halion's tank and whom they killed, how many hunters' Misdirection put 10k or more on a new Inferno and whether a tank pulled it, how soon the next tank came in, healers with Consumption dead or held long; melee on Halion while Embers of phase one live, damage on Embers by those with another target, how long an Ember lived, his health at 0:20, 1:00, 1:45 and 4:00, his pace a living dealer from 6:00 and from 7:20, the Ember tank dead from 6:35, Judgement of Light inside; whether another tank, a healer or a dealer took Halion in the first 20 s of a phase, carriers held in their own patch under beams, Cleave deaths on a walk, dealers planned inside; when dealers left the inside dragon and what still landed after it, Righteous Defense, tanks lost a minute by dragon and class; time both outside healers cross at once and tanks dead then, dead by meteors; Curse of Weakness casts; the race: seconds stopped for threat, where Tricks and Misdirection went inside, how long the inside dragon wore an armor debuff, health an Ember took, what a full raid had left at 8:00. `--ahead --window <reports or traces>` sums them up over many pulls | `--ahead` | `hal.ahead`, `hal.spike`, `hal.left` (Embers left to their tank) |
| Whom each meteor marked, hit and burned | `--meteors` | `hal.meteor` (1 ball, 2 tank, 3 elsewhere) |
| Adds alive at each meteor, how long a wave lived, on whom the Inferno was, Ember health against 263k, each Grip and when the Ember tank had it | `--adds` | `hal.embers`, `hal.infernos`, `hal.grip` |
| Each carrier: seconds, stacks, distance, dispeller, whom the blast caught, who stood in a patch, how long druids and others stayed slowed | `--carriers` | `hal.dispel`, `hal.shift` |
| Who crossed when, who never reached his realm | `--realms` | `hal.side`, `hal.entry` |
| Whom each volley hit, what he was doing, how far the planned facing turned back and forth between volleys | `--cutter` | `hal.cutter`, `hal.walk`, `hal.face` (the facing the clump is planned for, in steps of 10°) |
| Heroism, covers, externals, Freedom, auras: told and cast | `--covers` | `hal.lust`, `hal.cover`, `hal.external`, `hal.freedom`, `hal.aura` |
| Damage held back, how long cooldowns waited at each change, share of time on the move | `--holds` | `hal.hold` (`opener`, inside after 50% a mage waiting for his Ignite; `threat`, `balance`, `aim`), `hal.burst`, `hal.burstlet`, `hal.walk`, `hal.burn` |
| Corporeality steps, 5 balanced | `--corporeality` | `hal.corpphys`, `hal.corptwi` |
| Killing blows by phase and realm | `--deaths` | |

No section reads `hal.duty` (the job dealt), `hal.ball` and `hal.clump` (the flank), `hal.slot` (a
carrier's spot) or `hal.humancall`. `walk_areas` gives the shared walking table a meteor's impact and
the beams, from `hal.beam` (one beam's bearing in degrees as a volley begins).

Still open: the marker's facing against its arms, how far Combustion throws.

## Test runs

Scenario `rs-halion` ([raid test runs](../../systems/raid-test-runs.md)): Baltharus, Saviana and
Zarithrian set done in that order, the trash and all three despawned. The raid drops at (3156, 498.3,
72.7), the first pull comes 45 s after it is ready. Tanks and healers: 25N 2 and 5, 10N 2 and 2, 25H 3
and 5, 10H 2 and 3. Every 25-man raid has two shamans and two hunters, 10H two shamans, 10N neither for
certain. Raid `rsn` (25N, 10N) wears what the heroic ICC pool wears, `rsh` (25H, 10H) everything but
heroic Ruby Sanctum loot; no zone buff on any size.

**Done** by the rule: 8 of 10 clean per roster design at 25N, then the same at 25H and the 10-man checks.
**If clean heroic pulls run out of time, back to the user with the numbers** (§ Decisions).

Baseline (25N, `0cbe79887`, one pull per design, three more spoiled by a server freeze): no kill, all
wipes with 31-33 deaths; closest 34% (A), 26% (B), 49% (C); phase two after 1:18-1:42, phase three after
2:38-3:30. Deaths over all six: Cleave 100, his swings 44, Dark Breath 22, Dusk Shroud 12, Consumption
patches 4, a beam 1. Between volleys 26 twilight Cleaves reached the clump although a tank held him (59
deaths): the clump already stood for the next volley, 14-52° off his mouth where 90° is planned, and the
tank still had 30° or more to walk in all but one. He was dragged up to 21 yd off home outside and 39
inside.

`3d49bc45e` (either dragon led home and held there, the tank waiting for the next volley, external and
HoTs before the entry): **25N 12 of 13 clean** (A 4 of 4, B 4 of 4, C 4 of 5). **25H no kill in 5 valid
pulls**, at 50-73% left. Phase one goes at 220-233k a second, what the berserk asks; the raid is lost
once the first tank inside is dead (2:59-4:00). Three pulls with one survivor outside ran on to 14-15 min.

`5f85eeacb` (tank buttons earlier on 25H, the lure, constant beam speed): **25N 23 of 23 clean** (A 8, B 8,
C 7), median 4:34-4:36. **25H no kill in 22 valid pulls** (A 8, B 7, C 7). In 9 the Ember tank's area shout
turned Halion on the ball at 0:35-0:48, 86 dead by his cones. In 6 the entry went wrong: the first tank
alone under a volley, or the raid stepping out into a breath or a Cleave. While the raid lives he loses
0.218% of his health a second in phase one, 0.216% in phase two and 0.191% in phase three; the berserk
asks for 0.208%.

`d7d266eda` (no area taunt by Halion, all or nobody at the entry): **25N 30 of 30**; 25H no kill in 29 valid pulls. No
first tank inside died within 15 s of the entry any more, but one died before 50% in 12, in one burst.

`79cf53b7c` (predictive tank healing, paladin inside for phase two): **25N 30 of 30**; **25H no kill in 30**, best 10-14%
left. The first tank inside dies before 50% in 4. No phase is slow while the raid lives (227k, 187k and 228k a second),
but all 30 were below 20 alive by 7:35, by an Inferno off Halion's tank in phase three (134 dead), his mouth on those
going in at 75% (41) and Consumption patches (22). At the pace of 23 alive he would die at a median 8:27.

`f7be4cbe4` (tank on the Inferno, arrival beside the clump, carriers healed first): **25N 30 of 30**; **25H no kill in 30**,
best 11% left. 22 pulls still ran at 7:30, with a median 6 alive. The first tank inside dies before 50% in 1. The tank's
swings on the Inferno made Halion circle: 32 dead by his cones in phase one, none before. After 50% he was on a player who
is no tank for 1.21 s a minute, 0.08 before.

`be4cc1a46` (tank's swings back on Halion, Misdirection split, brake against his tank): **25N 30 of 30**, median 4:53; **25H 2 kills in
30**, both design A, at 8:00 and 8:14, best wipe 3.3%. Only 3 pulls had 20 up at 7:30. Raid deaths a minute with 20 up: 0.25, 0.50 and 4.03
in the three phases. Of 24 pulls that reached phase three strong, 11 broke by Dusk Shroud inside, which outpaced the
healing by 1k a second, 9 by a loose Inferno: 11 of 73 waves killed three or more.

`748899009` (group heals inside, a loose Inferno burned, Innervate, Heroism at the pull): **25N 30 of 30**, median 4:48; **25H no
kill in 30**, 7 pulls under 10%. 75% at 1:55, 50% at 4:08 (2:05 and 3:57 before). The tank went in after the first volley in
10, a meteor was falling at 75% in 6, those ended at 43-70%. Deaths a minute with 20 up in the three phases: 0.30, 1.28 and
2.89; Dusk Shroud 13, from 65.

`3a9b15526` (falling meteors count as adds, tank ahead at the last moment, no arrival before his mouth, Heroism back in phase
three): **25H no kill in 30**, 28 ended by the Berserk, best 2.3%, median 18%. 75% at 2:05, 50% at 4:01.5. The way in is
mended: tank late in 2, nobody dead at the mouth. Four raids with 22 or more up at 8:00 had 2.9 to 7.5% left, so even a clean
raid was too slow: 109 s of stops for threat in phase two and 129 s for corporeality.

`a5e750673` (nobody stops for corporeality, threat brake at 100/95%, redirects inside to the tank, Expose Armor a realm, Ember tank
3 yd out): **25N 30 of 30**, median 4:30; **25H 8 kills in 30** (A 4, B 1, C 3), 5 clean, 7:16 to 8:01. 75% at 1:58, 50% at 3:52. Six more raids with 22 or more up at 8:00 had 0.2 to 4.7% left. Deaths a minute with 20 up: 0.26, 0.58 and
1.91 in the three phases. What cost the others most: a Cleave through the clump standing in the tank's gap after a
patch had moved its flank (4 pulls), a holy paladin killed by his Hand of Sacrifice in phase two (2), a tank dead in two hits (6).

`1a067e078` and `cae373483` (clump out of the tank's gap, points saved for Expose Armor, narrow stop for corporeality, externals
and Sacrifice later, dispel from 75%; every second pull with the raid countdown): **25N 29 of 30**, median 4:30; **25H 8 and 3 kills in
30 each** (A 5, B 3, C 3), median 7:45 and 8:02. 50% at 3:56. Deaths a minute with 20 up in phase three 2.44 and 2.77. Cleaves
through the clump halved (19 and 18). What cost the others most: a tank dead under a dragon at step 7 or higher (16 of 37 first tank deaths), an Inferno late
on Halion's tank (35 of 210, 217 of their 288 dead), 22 of 146 healers with Consumption. The 25N loss: one Cleave at 2:51, eight ranged.

`b57adc3b1` (no area spell on a fresh Inferno, dealers balance the dragons by their targets, next inside tank at the portal, first
tank stands): **25N 29 of 30**, median 4:34; **25H 3 kills in 60** (A 2, B 1, C 0). 75% at 2:16, 50% at 3:58: phase one dealt 8%
less, nearly all of it round the first two waves, where Seed of Corruption, Blizzard, Mind Sear and Hurricane were missing.
Step 7 or higher fell from 15.1 to 8.7% of phase three, first tank deaths there from 16 of 37 to 5 of 37. Deaths a minute with 20 up in phase
three 2.77.

`cbb942fba` (melee stay on Halion with area damage on the Embers, last waves left to their tank, Light inside, round 11's lost damage back):
**25N 29 of 30**, median 4:34; **25H 23 kills in 60** (A 11, B 7, C 5). 75% at 1:49, Halion at 85.4, 74.9 and 47.6% at 1:00, 1:45 and 4:00.
Deaths a minute with 20 up in phase three 2.0 to 2.3. No raid with an Inferno late on his tank that killed three or more won (17 pulls);
the other 43 won 23. Design C is as fast as the others and had 9 of the 17.

`a008c11cb` (Heroism at the pull, Misdirection readied before a landing, tank's ranged pull): **25N 30 of 30**; **25H 22 kills in 60**
(A 8, B 8, C 6), median 7:28. 75% before the third meteor in 57 (17), 50% at 3:20 (3:58), late Infernos 2% (20). Deaths a minute with 20 up:
0.25, 0.14 and 2.13 in the three phases. All three designs are fast enough until their raid dies. What cost them most: Halion's tank dead in
one burst (23 pulls), Cleaves (43 dead, 24 on a walk past his mouth), dealers killed by his swings right after 50% (11), carriers held in
their own patch by the beams (17).

`cc967baf5` (a melee more inside from 50%, other tanks and healers off a waking dragon, walks round his mouth, out of a patch under beams):
**25N 30 of 30**; **25H 21 kills in 60** (A 8, B 6, C 7), median 7:14. No other tank takes him any more, Cleave deaths on a walk 7 (24), dead in
their own patch 5 (17). What cost them most: a tank dead in one burst (31), a dragon at step 7 or higher for 19.9% of phase three (9.3), dealers
killed by his swings right after 50% (16), by threat they brought out of the twilight realm.

`ec1f000a6` (dealers leave once the outside tank holds, mages after their Ignite, Righteous Defense, Embers left at step 5): **25N 30 of
30**, 4:24; **25H 19 kills in 60** (A 7, B 4, C 5 clean), median 7:15. Killed by his swings after 50%: 5 (16). A dragon stood at step 7 or
higher for 12.8% (19.9). What cost them most: a tank dead in phase three (47 pulls), outside 0.28 a minute held, inside 0.08; 42 of the 49
killed by a Cleave fell within 12 s after a tank died, as he turned.

`c534348a3` (the same, with newer shared code): **25H 27 kills in 60** (A 8, B 9, C 10), median 7:09. Outside 0.23 tanks lost a minute held, 50 dead by a Cleave
under a tank.

`ec5f27c32` (inside dealers stop from outside step 6 on, a warlock keeps Curse of Weakness on Halion): **25N 30 of 30**, 4:32; **25H 27
kills in 60** (A 13, B 7, C 7), median 7:22. Step 7 or higher 4.3% of phase three, outside 0.20 tanks lost a minute held, 22 dead by a Cleave under a tank.
What cost them most: a tank dead in phase three (40 pulls), 13 of 40 outside while both his healers crossed under a meteor; Ember swings (59 dead).
