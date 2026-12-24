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
| Both dragons | Health 11.2M / 40.4M / 15.3M / 58.6M, times the server's raid boss modifier. Reach 18: **a tank within 20.8 yd never moves him.** Swing 1.5 s, about 7k / 20k / 9k / 35k on a geared tank (*est.*). Tauntable with diminishing returns; immune to control, roots and knockback. Berserk 8 min after the pull, in both realms |
| Breath 74525 fire, 74806 shadow | First after 10-15 s, then every 10-12 s, 2 s cast, no turning meanwhile: 17-22k / 26-34k / 26-34k / 39-51k in a 24° cone, 60° on 10N |
| Cleave 74524 | Every 8-10 s, 75% of a swing on the tank and 9 more within 10 yd of him, front half only |
| Tail Lash 74531 | Every 10 s, 82° behind him, 30 yd, 2 s stun. **95-130° off his facing nothing directional hits** |
| Meteor Strike 74638, outside | After 20-25 s, then every 40 s, on any player outside, tank included. Marker 40029 at once, impact 6.5 s later: 12 yd, 19-21k normal, 75-85k heroic. Then four arms of flames 8 yd apart, 46-48 yd long within 2.5 s, 25 s, 5k / 5k / 8.5k / 12k a second. The arms leave at 0/90/180/270° from the **marker's own facing**, readable through the whole warning; one flame in five turns 45° |
| Adds, 25H only | Each impact brings a Living Inferno 40681 (1.08M, 24-32k a swing, immune to taunt, passive 3 s) and up to 12 Living Embers 40683 (202k, 263k with the modifier: *est.*; tauntable, passive 4 s). Every 2 s the Inferno burns everyone within 15 yd and gives each Ember there Awaken Flames, +30% damage and health a stack |
| Fiery Combustion 74562, outside; Soul Consumption 74792, inside | First after 15-18 s, then every 25 s; first 20 s, then every 20 s. Never on the dragon's victim. 4k every 2 s, a Mark (74567, 74795) that gains a stack a tick. **Any end of it, a magic or a curse dispel, leaving the realm or (by the code) death,** hits everyone within 12 yd (Combustion throws them about 36 yd) and leaves a 60 s patch of 6 yd, +10% a stack. Heroic patches lie in both realms and burn on (Combustion) or snare by half (Consumption) |
| 75% | Halion is stunned and unselectable, portal 202794 opens under him, Twilight Halion 40142 appears at home with an empty threat list. **His timers run only while he has a victim in his realm, from the first one on**: an empty realm waits, only the berserk clock runs |
| Dusk Shroud 75476, inside | 1.5k / 1.5k / 2k / 3k a second on everyone within 40 yd |
| Twilight Cutter 74768, inside | 21 s after his first victim, then every 29 s, for 9 s: one beam through the middle on normal, two at right angles on heroic, turning clockwise at 7.5-9° a second. 14-16k normal, **42-48k heroic** every 0.3 s within 2.5 yd; a firing orb (46 yd out) 27-33k within 10 yd. The orbs show the angle all the time; one with aura 78861 fires |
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
| Inside in phase three | tank, 1, 3 | tank, 2, 2 | tank, 3, 9 | tank, 3, 6 |

- Main tank outside, first assist tank inside, second assist tank the Embers. Fewer tanks: the sturdiest
  plate damage dealer fills the missing job; a third tank on another size deals damage.
- Paladins and Discipline heal outside first, druids inside. Melee go inside, ranged stay out; rogues,
  death knights and cats leave first when there are too many melee, since they hit the Embers hardest. A
  shaman dealing damage changes sides so that each realm has a Heroism.
- A dead tank's job goes to a spare tank, then the Ember tank, in phase two the outside tank, then a
  plate damage dealer. A raised player goes back in when the inside lacks a healer or has fewer than two
  damage dealers.

## Outside

- **Tank** 15 yd south of C, (3141.05, 532.55), alone in front. If Halion has left his home by 3 yd, his
  tank walks him back.
- **Ball.** Everybody else stands within 5 yd of one point, 15 yd out and 112° off his facing, on his
  left at the pull; melee on his side of it. Hunters stand 27-33 yd out on the same flank: with his
  reach, anything under 26 yd is too close for their shots.
- **Meteor on the ball** (marker within 20 yd of it): it crosses under him to the other flank, 28 yd in
  about 4 s, and stays. Any other marker moves nobody. Each member keeps 3.5 yd off the four arm lines
  and 4 yd off live flames.
- **Meteor on the tank**: 14 yd onto the diagonal away from the ball, 7 yd from the marker after the
  impact. His tail may point at the ball for 4 s, his mouth never does.
- **Combustion**: the carrier runs to a slot 40 yd out on his own flank, clear of patches, portals and
  the other carrier. Its cures are vetoed until it stands there, then one named dispeller acts, the
  carrier itself first. After 8 s it is dispelled anywhere nobody is within 13 yd, after 12.5 s in any
  case; the ball changes flank for a carrier who won't leave it.

## Adds (25H)

- Hunters misdirect the Inferno to **Halion's tank**, who spends a strong cooldown on its first 10 s and
  keeps his last one for it. Other ranged wait until he has held it for 2 s, or 14 s.
- The **Ember tank** stands in the ball and collects with area threat and taunts; in phase one the
  twilight tank helps. Rogues outside keep Tricks for it.
- **Death Grip** (`hal.grip`), one at a time, on an Ember within 16 yd of the Inferno or out of the Ember
  tank's taunt. The tank grips himself if he can, else a death knight in the ball whose Ember the tank's
  ready taunt takes over; the twilight tank leaves that one alone. It lands 17 yd or more from every
  Inferno, never nearer to one than it was. `rs halion taunts` keeps every class node off Grip.
- Ranged kill the Inferno, then Embers. Melee kill Embers within 8 yd, the most Awaken Flames first, else
  hit Halion.
- At 75% the raid stays out until the Inferno is dead and three Embers live, 20 s at most.

## Inside

- **Going in**: the twilight tank with one external, HoTs and a shield; the raid 2 s after him. If he
  isn't in after 15 s, the next tank goes. No beam comes for 21 s.
- **Tank** 16 yd out (14 to 19). From 4 s before a volley, once an orb gap has him in its middle, he
  walks with it until the beams end.
- **Clump** on the dragon's left flank, 90° from the tank's bearing: melee 14.5 to 19.5 yd out, ranged
  and healers 19.5 to 24.5, hunters 27.5. It stands and casts while its gap holds, and moves on in short
  steps. On heroic it stands in the gap beside the tank's. Its gap is chosen from where the tank **will**
  stand when the beams start; chosen from where he stands now, members end up in the wrong gap. In
  simulation it stays 3.2 yd or more off every beam and walks 35-43% of a volley.
- **A volley is never called late.** A breath can hold one back 2 s, and the next then follows in 27, so
  it is timed from when that one was due (`NextShot`). In simulation beams 2 s after the call miss the
  clump; 1 s before it they hit it on heroic.
- **No path crosses a firing beam**: every walk inside is tested against the beams' coming places, and a
  bot that can't reach its place holds its own gap.
- **Consumption**: to 32-40 yd in its own gap, 35 at most under beams, alone within 4 s on average and
  6.8 s at worst (simulated). Dispelled once nobody is within 13 yd. Heroic: Hand of Freedom from an
  inside paladin, a HoT or shield from the nearest healer.
- **Snare**: a walking druid shifts out of a heroic Consumption patch (`hal.shift`), a tank only while
  nothing is on him. Taking any form removes the snare. The core lets a tree or moonkin recast his own;
  a cat or bear leaves his and takes it back in the same tick. The patch snares anew every second, so a
  shift that would buy under 0.4 s waits for the next pulse.
- **Raid cover** (`hal.cover`), one a volley: Aura Mastery, Divine Sacrifice, Divine Hymn, Tranquility.
  The channels start as the volley ends. On 10-man only while a Consumption is out; at any time when the
  inside is under half health.

## 50% and phase three

- The outside tank stands ready with HoTs from 52.5%, hits first and opens with a cooldown: 3 s on
  25-man, one after the other for 16 s on 10-man, where no healer is with him yet.
- Leavers take the nearer portal if they reach it 1.2 s before a volley, else walk the volley first; a
  Consumption carrier goes once clean. The ball forms on the flank most come out on.
- **Heroism** (`hal.lust`): one shaman a realm, once the dragon is on its tank and 80% of the realm's
  people are there (15 s at most), inside with no volley within 5 s. A lone shaman casts inside at 52%.
  Class nodes never cast it here.
- **Corporeality**: while a realm's own dragon stands at step 3 or lower, every second damage dealer
  there leaves him alone until step 4. Tanks spend a cooldown at step 7.
- **Burn** (`hal.burn`): below 4%, or in the last 40 s before the berserk, damage dealers ignore the
  adds.

## Holding back, cooldowns, movement

- `hal.hold`: `opener` until a tank has held the dragon for 2 s (5 s after its first victim, 8 s at
  most), `threat` from 90% of the tank's threat until 80%, `balance` for corporeality. Misdirection and
  Tricks run through the opener.
- `hal.burst`: a damage cooldown or potion waits when a change would cost 3 s or more of its usual 15.
  How soon comes from the dragon's health loss over the last 10 s, how long the bot is then without a
  dragon from the walks, the portal's order and the adds. So before 75% all who go in wait about 12 s,
  before 50% only those the coming split sends out with a walk that long; in phase three nobody. The
  hold runs on until he is over, then the usual 5 s of tank contact count. A cooldown that would lose a
  use before the berserk or the kill by waiting goes at once (`hal.burstlet`). Hysteria waits for the one
  it is cast on. Heroism is exempt.
- A tank's own cooldowns come one at a time: under 40% health, during a breath when under 70% (normal
  50%), within 3 s of a volley, and in the windows above. An external follows when none is ready, or
  under 30%. Human tanks are called.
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
| Inferno on Halion's tank, Embers on another | they must stay 15 yd apart; 7 of 7 kills | One add tank |
| Ranged on the Inferno, melee on the Embers | the kills; guides disagree | |
| Up to 20 s of adds at 75% | the empty realm waits; both filmed wipes had old Embers at the next meteor | In at once, as filmed: here two tanks would need over a minute for an Inferno |
| Left flank inside | both flanks kill; a bot that lags drifts to the tail, which stuns, not to the mouth | Right |
| Heroism in phase three | every filmed kill where it shows | Phase two, as most guides say; it needs none |
| No damage stop for corporeality | the script balances itself, a full stop heals him | Stopping at 40% |
| Three tanks on 25H, three healers on 10H | the user | Two and two |
| Heroic without a zone buff or less health, in its own test gear | the user; 25H needs about 230k damage a second with the adds, 10H 42k | Icecrown's 30% buff in tests, or no health modifier: back to the user when clean pulls run out of time |
| Bots read the marker's facing and the orbs' angle | players see the first arms and the orbs | |

No cheat is left, not even a gated one.

## Known gaps

- **Nothing here has run in a pull.** The planner (`HalionPlan.h`) is tested natively, the rest compiles.
- The Inferno and Halion on one tank: if he dies there with cooldowns used, the twilight tank takes the
  Inferno in phase one, 15 yd from the ball; phase three then needs a new answer.
- An Inferno loose on a damage dealer isn't brought to the tank; without a hunter he meets it with area
  threat only.
- Without a shaman there is no Heroism.

## What a trace answers

`tools/botobs/bosses/halion.py`; `--summary` prints clock, phases, adds and deaths.

| Question | Section | Keys |
|---|---|---|
| Where the 8 min went: damage per phase and realm, share into adds, seconds lost at 75% and 50% | `--clock` | `hal.phase`, `hal.realm` |
| Swing sizes against the estimate, breath on others, each tank's lowest health and buttons | `--tanks` | `hal.tank`, `hal.twitank`, `hal.defensive` |
| Whom each meteor marked, hit and burned | `--meteors` | `hal.meteor` (1 ball, 2 tank, 3 elsewhere) |
| Adds alive at each meteor, how long a wave lived, on whom the Inferno was, Ember health against 263k, each Grip and when the Ember tank had it | `--adds` | `hal.embers`, `hal.infernos`, `hal.grip` |
| Each carrier: seconds, stacks, distance, dispeller, whom the blast caught, who stood in a patch, how long druids and others stayed slowed | `--carriers` | `hal.dispel`, `hal.shift` |
| Who crossed when, who never reached his realm | `--realms` | `hal.side`, `hal.entry` |
| Whom each volley hit, and what he was doing | `--cutter` | `hal.cutter`, `hal.walk` |
| Heroism, covers, externals, Freedom, auras: told and cast | `--covers` | `hal.lust`, `hal.cover`, `hal.external`, `hal.freedom`, `hal.aura` |
| Damage held back, how long cooldowns waited at each change, share of time on the move | `--holds` | `hal.hold`, `hal.burst`, `hal.burstlet`, `hal.walk`, `hal.burn` |
| Corporeality steps, 5 balanced | `--corporeality` | `hal.corpphys`, `hal.corptwi` |
| Killing blows by phase and realm | `--deaths` | |

No section reads `hal.duty` (the job dealt), `hal.ball` and `hal.clump` (the flank), `hal.slot` (a
carrier's spot) or `hal.humancall`.

The first pull settles: the 25H swing (35k) and Embers (263k), the marker's facing against its arms, the
beams' speed, whether a carrier's death leaves a patch, how far Combustion throws.
