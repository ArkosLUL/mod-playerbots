#!/usr/bin/env python3
"""Read a Lich King pull from a RaidObs trace: his phases, every bot duty, and Frostmourne.

    the_lich_king.py <file>                every section
    the_lich_king.py <file> --phases       lk.phase: one, winter1, two, winter2, three, frostmourne, outro
    the_lich_king.py <file> --tanks        tank roles and holder swaps, area taunts near him, taunts by rule, the brake, tank buttons, human calls, externals before the first Soul Reaper and by target, Beacon of Light time by role, spirits on a new phase two holder, phase two's tank pickup, Soul Reaper takeovers
    the_lich_king.py <file> --stands       per bot: the stands and stacks it held, and the phase three side
    the_lich_king.py <file> --plague       Necrotic Plague: each carrier's steps, cures by rule, ticks taken, carries by end, 308 misses
    the_lich_king.py <file> --ghouls       Drudge Ghouls: samples by victim, time to their holder, pickups by rule
    the_lich_king.py <file> --adds         Shamblings: Enrage and Tranquilizing Shot, the stuns, each open Enrage's hunter reach, the hunters covering a Shambling
    the_lich_king.py <file> --shamblings   each Shambling's victims by role, Frenzy and focus DPS and end; the add brake, casts on the adds
    the_lich_king.py <file> --life         each phase one Shambling's life, the plague's share of it and where the plague was meanwhile; every jump by kind, dispels
    the_lich_king.py <file> --leftovers    Shamblings alive into the first winter: on a tank there or not, alive into phase two
    the_lich_king.py <file> --shockwave   Shockwave hits past the victim: inside the boundary or in the cone, deaths, by the victim's duty; how far the free tank's cones point off the camps, its far casts; boundary and cone steps; fetch walks; the free tank's stand moves refused
    the_lich_king.py <file> --redirects    Misdirection and Tricks windows by recipient; his and the adds' turns onto a recipient
    the_lich_king.py <file> --infest       each Infest: members hit, shielded, warded, cleared, dead with it on; healer mana; shield windows
    the_lich_king.py <file> --traps        heroic Shadow Traps: dodges, the walk before each fresh dodge, hits
    the_lich_king.py <file> --round        phase one's walk round the ring: each step and its cause, traps nobody stepped for, each group's distance to its place
    the_lich_king.py <file> --winters      each winter: guards, sphere and spirit picks, silence dispels, the Quake hold, what his strip, Shamblings, spirits and spheres took
    the_lich_king.py <file> --spirits      Raging Spirits: tank pickup, flips off a live tank, deaths by cause, spirit tank healing, brake
    the_lich_king.py <file> --shriek       Soul Shriek per phase: hits past the victim, deaths; phase two's spirit and victim spots
    the_lich_king.py <file> --valkyrs      each Val'kyr: its bucket, walks round puddles, stuns and slows; siphon taunts; each member let go
    the_lich_king.py <file> --defile       each Defile: its target and the runs, puddle step-outs, crowds by duty, hits
    the_lich_king.py <file> --vile         Vile Spirits: soakers, Frost Traps, side flips, bursts taken
    the_lich_king.py <file> --frostmourne  Harvest Soul duties, heroic bomb rules and hits
    the_lich_king.py <file> --ahead        phases one's, two's and three's heals cast ahead of a hit and spike answers, the first two's saves, tank deaths, paladin mana
    the_lich_king.py <file> --targets      per bot: the resolver rules it was handed
    the_lich_king.py <file> --cheats       this encounter's cheat uses
    the_lich_king.py <file> --guide        one line per guide tactic: its measured value against a stated threshold
    the_lich_king.py --window <report>...  --guide misses by composition and --life medians over every pull a window report lists (--traces <dir> for another log dir)

What the generic views miss here:

- **`lk.phase` is his script's own state**, per bot: `winter1` and `winter2` from his turn to passive
  at 70% and 40% until he turns aggressive after the Quake, `frostmourne` for a bot in heroic's
  Harvest Souls, `outro` once combat is disallowed at 10%: he is beaten there, so a pull that reached it is a kill
  whatever its end record says, and the deaths from then on, Fury of Frostmourne's, aren't counted by the window
  report. The banner names silent keys only for the
  phases the pull reached, spares `lk.trap`, `lk.siphon` and `lk.bombdodge` off heroic and
  `lk.harvest` on it, and never names `lk.winterinbound`, `lk.mtinbound`, `lk.rangedinbound` or
  `lk.sharedslot`, which no code writes.
- **`lk.tank` is a role per tank**: `1` the holder, `2` free, `3` the damage dealer holding the
  ghouls, `0` off. `--tanks` ends with each phase two holder change and the
  Raging Spirits whose first snapshot within 1 s has them on the new holder, with how long until each
  leaves it or dies, then phase two's pickup: the `1`/`2` tanks' deaths within 15 s of its start, their
  damage taken and the effective healing from `lk.healer`'s tank healers at the start in its first 8 s,
  and how many of those healers noted an `lk.stack` ending ` heal` (the stack walk held for a tank
  under the almost-full threshold in heal reach) within 15 s. Last, per Soul Reaper whose victim another
  tank took him from (its `lk.taunt` `reaper` span starting from 1 s before the aura to 3 s after),
  the taker's snapshot health at that span's start, a tank button of its own from 1.5 s before to 3 s
  after, its death within 15 s (timed from the Soul Reaper; his +100% haste runs 5-10 s after it), and
  the effective healing `lk.healer`'s tank healers put on it in the 5 s before the Soul Reaper.
  `lk.brake` is `1` while braked, past 90% of the holder's
  threat until under 80%. `--leftovers` and `winter adds` count a Shambling first seen after the first
  winter starts: only phase one summons them, so it came with the 70% crossing. Each one's first-winter
  snapshots split by its victim, a `lk.tank` 1 or 2 tank or anyone else, and it is alive into phase two
  with a living snapshot in phase two, the second winter or phase three. Traces before the plague kill
  (plan decision 323) carry `focus` picks and stands, which only `--shamblings` still reads, and name a
  Shambling in `lk.focus`; since decision 416 that is the one Val'kyr every damage dealer is on.
  `lk.side` is the raid's phase three side, `1` east, `2` west. `lk.healer` is a
  role per healer bot: `1` on the tanks, `2` free, `3` on the raid.
- **Phase one's walk is one per group**: `lk.outerstep`, `lk.middlestep` and `lk.innerstep` count the steps each took
  round the ring, and `lk.stepfor` names the Shadow Trap the newest one was for. A place that follows its Shamblings
  changes with no step. Traces with one raid-wide `lk.step` show no step at all.
  `lk.outer`, `lk.middle` and `lk.inner` are the places of him with the melee, the ranged and healers,
  and the held Shamblings, a place slid off a trap included. `--round` and the `386` guide lines measure
  against those, never against a table of stops.
- **The other per-bot keys note `none` when their duty ends**, and a value leads with its rule, which
  this reader counts. A unit in a value is its guid counter or its whole guid. `lk.stun`, `lk.enrage`,
  `lk.silence` and `lk.siphon` name the unit alone: the stunned add, the enraged Shambling, the
  silenced member, the Val'kyr.
- **Winter picks come from `lk.target`** by the picked unit's entry, Ice Sphere or Raging Spirit,
  whatever the rule is called. `lk.stand` names the winter group: `winter group N` or, for a sphere guard,
  `winter guard N`, `1` the middle one, `2` the one past the free tank's gap, `3` the one past the holder's. A
  spirit tank reads `gap` facing its pile out, `gap lead` bringing one to its gap, `gap fetch` walking to a
  Shambling it doesn't hold, `gap reach` walking into taunt reach. From the Quake's cast it reads `quake`
  standing still, `quake aside` the free tank taking the spirits off to their waiting place, `quake in` the walk to the
  phase two stack and `quake sphere` a stop on it to shoot an Ice Sphere; at the second Quake it is `quake`, and
  `quake aside` for the free tank. `lk.stack` goes on with `p2 aside` or `p3 aside` and a ` sphere` at the end of the
  stack's value. `lk.winterdeg` is the bearing the winter's groups stand on; the first winter's is picked in phase one.
- **The way out starts in phase one**: a `winter group N` or `winter guard N` stand before the first winter is a third
  of the camp set off, `gap way` the free tank on its way round the raid and any other `gap` stand on its way straight.
- **A winter's tolls are what decision 410 is judged by**, per winter in `--winters` and summed in `--aims` and
  `--window`: the members each Pain and Suffering hit (his strip; hits of one spell within 0.12 s are one cast,
  its ticks left out by their size) and its deaths; the deaths to Shamblings, each by the unit `lk.target` had the
  free tank on then, or `dead`; the deaths to Raging Spirits and to Ice Burst; and the spheres that burst against
  those killed, with how far those were off their target in their last snapshot. The second winter has a line of its own:
  all its deaths, those in its first 12 s, on the way out, a puddle's, the Raging Spirits' with two thirds of the raid up and by Soul Shriek, and the groups'
  bearings; then the pulls whose sixth death came after it, and Soul Shrieks up to 40 s from the second Quake.
- **Harvest Soul on normal** (`--frostmourne`, `--aims`): each victim dead in the 6 s drain (a priest that turns into a
  Spirit of Redemption there too), dead in his sword or back, and the tank deaths within 20 s of a lost one, while he
  carries Harvested Soul; the summed line takes those with 18 in 25 alive, and how many of the dead had their healers
  walk 10 yd or more in the drain's first 5 s, splits the way back by role and class, hunters and warlocks by spec,
  names the dead who gave him Harvested Soul, and counts the HARVEST_STOPS cast in there. `lk.harvest` is the duty
  inside: `warden`, `kick`, `maim`, `stun`, `inferno`, `cyclone`, `dispel`, `bear` and `rage` on the way to Bash, `caster` back out of a
  form, `stance` for Pummel,
  `heal` Terenas, `self`, `nuke` a healer on the warden. `lk.drainheal` is the healer kept on the victim, `lk.drainsave`
  the outside cooldown it gets, and `lk.defensive` `strong N` a tank's strongest button against his harder hits.
- **A Vile Spirits wave** (`--vile`, `--aims`) runs from its cast to the next, 45 s at most: who noted `soak`, the members
  each burst hit (one spirit's hits within 0.3 s), the deaths by one, the free tank dead in it, and of the Soul Reapers
  on his tank while the free tank soaks, which `reaper swap` leaves out, those it died within 10 s of. The second line
  takes the waves cast with 18 in 25 alive and counts a burst with the wave its spirit was first seen in: a soaker lost
  5 s in, the raid hit by old spirits after the next cast, and who has not crossed him 15 s after a cast. The third
  takes the soaked ones of those: the bursts before the next cast that hit a tank, the taunts on a Vile Spirit
  (`lk.taunt` `vile`) and the free tank killed by a burst.
- **`--aims` is what decisions 402, 403 and 410 are judged by**, and `--window` sums it over the pulls: per trap step,
  each living member 6 yd or more from its next place whose first trap walk set off over 60° off the way
  there; damage dealers with a unit to hit standing within 5 yd of an ice shard for 8 s without a cast; phase one Infest
  deaths, `late` for a cast landing within 6 s of the first winter; `lk.infeststop`, the time damage
  dealers left him alone at 71%; phase one time with two and three Shamblings alive, `lk.help` the weak
  one ranged were called onto, and those that left a living tank for a ranged bot; in the first winter
  the ranged without a unit in `lk.target` from 15 s in, each leftover Shambling's health at its end,
  and hunter and warlock pets (`lk.pet` `sent N` or `home`) from 8 s in; and Ice Burst deaths. Decision 433's lines: from
  7 s before phase two to 20 s after, the deaths, Soul Shriek hits on non-tanks, spheres that burst and pulls the free
  tank died in, pulls with a snapshot gap over 2 s in it left out; whom each Raging Spirit's first swing hit, and those a
  tank taunted within 3 s of its first snapshot, `lost` when that swing still hit a raider; and in phase one the time the
  free tank had no healer within 40 yd, its distance to `lk.inner` and the members Shockwave killed past its victim.
- **Round 58's lines in `--aims`** cover phase two: the health carriers lost past 50 yd from the middle, a pull; the
  Infests landing with 12 or more alive, in a carry and in the calm, how many had a raid cooldown within 1.5 s and whom
  they killed; when the first Heroism or Bloodlust went off, in which wave, and the passengers alive a full wave by
  its number; and in a carry the time on `lk.stack` `p2 camp leftover`, the leftover adds'
  Soul Shrieks and Shockwaves then with who they hit past the victim and killed, and the free tank's deaths with one on him.
- **Round 68's lines in `--aims`:** the two Bloodlusts: the pulls with one in the first two minutes, when the next
  went off and how long after a return, with the 2 to 3 minute damage cooldowns of the 20 s after it; what he loses from
  a heroic return with 20 or more to the next Harvest Souls, in a pull's first such window and in later ones, with a
  Bloodlust in it and without; the second winters begun with 20 or more alive; the deaths in the 45 s from the second
  full Val'kyr wave's grab. `lk.lustplace` is 0 held, 1 the pull, 2 a window open, 3 the last chance before his
  Berserk, 4 kept in phase one for a wave, 5 a wave open, 6 kept and let go in phase one for a slow pace, `lk.lustby`
  the shaman it is due from. The raiders healed up before an Infest that 12 or more live to see:
  those `lk.lift` (its text the raider, its bot the healer) gave a healer in the 8 s before, those still under 60% at
  the hit, how many died and how many had a healer, and the Infest deaths of phase two.
- **Round 63's lines in `--aims`** cover both phases with Infest: the members an Infest finds with a shield (Power Word:
  Shield up or an absorb on the hit), with a heal over time only or with neither, who died with it on and how long it
  stayed up; the healers' casts in the 8 s before it; the group heals that land within 2 s after it; and the living
  healers' mana, and the tank deaths in the first 6:15. The covers leave tanks and falls out.
- **Round 66's lines in `--aims`** are per heroic trip into his sword, its return 48.5 s after the Harvest Souls cast:
  who went in and is dead then (each gives him a Harvested Soul, whenever it died in there), the blasts that hit half of
  the living, the health at the cast, the druids with a Rebirth ready and who was raised, a Divine Hymn or Tranquility
  8 to 16 and 22 to 31 s after the cast, the casts of healers on the move, and snapshots under Z 1049 or past 28 yd from the room's
  middle. `lk.raise` is the member a druid raises in there, `lk.rebirths` how many Rebirths are ready, `lk.stack`
  `fm channel` a healer that stands for its raid heal. Then the warlocks the first Val'kyr wave grabs with no circle down
  (`lk.alone` `called circle`), and the free tank's own Shockwaves into the raid on the way out, where `lk.stand`
  `gap shock` is the stop for one.
- **Round 67's lines in `--aims`:** the second winter's one pile (what Raging Spirits lost by the Quake's landing, those
  left after a clean return); its first 8 s (the dead, those with a storm tick, and what a damage dealer deals from 41%);
  and between two trips, after a return of 15 or more with nobody dead, the walking, the changes of side and the Spirit Burst deaths. `lk.stack` `p3 <side> middle` is
  a caster's place beside the ring's middle, `lk.stand` `winter guard` a sphere shooter.
- **Round 69's lines in `--aims`:** the second winter's Ice Spheres burst before its Quake's cast and after it, and the
  members its storm hit three times or more in its first 8 s.
- **Round 71's lines in `--aims`** take phase two's snapshots with 12 or more alive. The seven are the hunter, mage and
  warlock damage dealers, however many a raid has. Who died with an Infest on, of them and of everybody else, with the
  living healers within 38.5 yd of each member as one lands; the seven's walking on foot, a passenger left out, and their
  time on an `apart` place; and what each of them deals a second alive, by its target in the snapshot before, theirs in a
  carry too. `lk.stack` `p2 apart N` is a place there and ` reach` at its end a step in to him.
- **Round 74's lines in `--aims`** cover phase two: its length in the pulls the second winter ends; the damage dealers'
  Blizzard, Hurricane, Volley, Mind Sear, Rain of Fire, Flamestrike, Fan of Knives and Swipe casts by class while no
  Val'kyr that has to be freed comes or is carried, with the siphoners in their reach, as traces log no damage on a
  creature; and each wave grabbed at 43.5% or less, `ignored` when `lk.focus` never names one of its Val'kyrs.
- **A Defile that lands on five or more** within 7 yd of its target, in `--aims`, is told with the target's own ability that
  moved it from 2.2 s before the cast on; one spot walked to or died at counts as `nothing`.
- **`--round`'s first camp stand** for the first winter is mostly the free tank's own healer, who leaves with it, so it is no
  measure of when the camp left.
- **`--ahead` is what decision 413 is judged by**, summed in `--aims` and `--window` too. `lk.ahead` is a tank healer's
  cast started before a hit: `cast <tank> by <attacker> size N left P`, P the health percent that hit would leave
  without it, then `through`, `let go` (nobody needed it 0.2 s before landing) or `broken`. `lk.spike` is a heal for a
  tank a next hit could kill: `<tank> with <spell> in <ms> short N`, N the health missing when it was asked. `lk.save`,
  on the tank, is the one save it gets: `death`, `frenzy` or `siphon`, in phase three what it is for
  (`strike`, `haste`, `landing`, `low`, `weak`), the spell and who gives it. The shares, deaths,
  mana and saves are read off records, so older builds give the before value. Decision 414 runs the same in phase two,
  told in lines of its own: his hits there with his Soul Reaper's apart, tank deaths while two thirds of the raid had
  not died, those within 10 s of a Soul Reaper (his haste lasts that long, whoever has him), and the Shamblings alive in
  phase two, their time on the free tank from 5 s in and whom they killed. A cast heal is under way from its cast
  row until its cast time is up, the healer's next cast or its note of a cast let go, on the tank or through a Beacon
  of Light on it; hits count from 5 s in at 25k or more, the killing ones too. Phase three
  (decision 443) has lines of its own, his hits there split by whether a healer who heals ahead stood in reach, as nobody
  is held for a tank there, with the healers a Defile or a burst killed within 4 s of such a cast; a save is a button's or external's aura
  on a tank, on top of another with a second or more of that one left. `--ahead`, `--aims` and `--window` end with how
  well both phases' heals ahead were spent (`quality_lines`, `raidobs/healing.py`) and the discipline priests' Power
  Word: Shield casts a minute alive with their part of the heals ahead. A window that ran with
  `Playerbots.RaidPredictiveHealing` on and off gets each half apart.
- **Phase three's tank buttons**, in `--aims` and `--window`: a strong one is an aura of `STRONG_AURAS` on the tank, so a Divine
  Sacrifice dropped for its Divine Guardian counts as none. A landing is three or more Vile Spirit bursts with no gap over 6 s,
  judged from the first that hits the free tank.
- **`lk.trap` also carries melee reach** round a trap: `reach` walks to a clear spot by the pick,
  `hold` waits with none. `step` leaves the trap the raid steps on for towards the bot's next place. `--traps` names, per fresh dodge (one after a value other than a dodge), the
  bot's last accepted walk in the 1.5 s before it, the dodge walk left out: the walk that led it back in.
- **`lk.pickup` is the ghoul holder's pickup**: the rule (`dnd`, `grip`, `boil`, `shield`, `defense`,
  `clap`, `throw`, `swipe`, `faerie`) with the ghoul or the member whose ghouls it taunts, or
  `walk <rule>` while it walks into that spell's reach. `--ghouls` splits phase one ghoul snapshots by their victim's duty
  (its `lk.tank` role, else the member's role) and times each ghoul from its first snapshot to its first
  on its holder: the `lk.tank` `3` member while there is one, else the free tank.
- **`--life` reads the plague off health and jumps**, since traces log no aura on an add: a Shambling's
  snapshot drop of 1.6% or more is a tick (a stack ticks 1.92% at both 25s, and a burst of splash can pass
  for one stack), and the plague counts as on it for 5.5 s from each. A jump's cast names only the unit it
  left, so where it went is the member its aura lands on, else the nearest living add in reach, one that
  passes a plague on within its 15 s before one that never does. Lives run to the first Remorseless Winter
  cast. `--window` gives the same line as medians over a report's pulls.
  `lk.valkyr` `round` is a melee chaser walking round a puddle, still in the bucket, and `edge` a warlock
  or hunter shooting its bucket's Val'kyr from 36 yd out, `ledge` a chaser walking to the floor's edge
  for one already past it, and `follow` a ranged bot walking with the stack after one over 27 yd off, until 15.
- **`lk.stand` `cover N` is a hunter bot covering Shambling N** in phase one, inside Tranquilizing Shot's
  reach on its C side. `--adds` gives each hunter's distance to it each second of the cover (share within
  30 yd), and per open Enrage each hunter's distance at the cast, counting those with every living hunter
  past the shot's 35 yd.
- **Decision 416's waves are read off the grips** (spell 68985, cast by the passenger on the Val'kyr, its aura on the
  passenger): per Val'kyr its first passenger and her place as the aura goes. `freed` is a let-go at 50.5% health or
  less on heroic, at 15% or less on normal, where only her death frees him: the lowest from the snapshot before it to
  1.5 s after, wherever she is; `near` is one within 50 yd of the middle and `lived` tells the rest apart. Waves split at first
  sightings 20 s apart. `--aims` and `--window` add the damage dealers' targets and walking while one is carried and the
  damage cooldowns cast then and in the rest of phase two, and split the full waves' freed by the damage dealers alive
  at the grabs. Round 53's lines beside them: carriers without a Hammer of Justice in 9 s of the grab, the time a Val'kyr
  stood still after her first 1.1 s with a passenger, and the living ranged aiming at one of a wave 1.5 s after it appears.
- **Decision 445's line, before the first wave**, in `--aims` and `--window`: the deaths before the first grab, and the
  Shamblings and Raging Spirits first seen 9 s or more before it that a tank held and that went to somebody who is no
  tank within 16 s of that first sight.
- **Decision 423's two lines are in `--aims`, `--window` and `--guide`.** Shockwaves on a move are those whose cast
  starts up to 1.25 s before or during one: 12 s from 70% (`out`), 14 s from a Quake cast (`in`), 8 s from a step of
  the walk round the ring (`step`). One is into the raid when it hits past its victim, or, stopped as an Enrage is
  read, when a living member stood in its front at the landing. `lk.stunkeep`, raid-wide, is the melee keeping its
  stun for one, `0` nobody. The first winter's held cooldowns are the `icc lich king wave hold` vetoes, a bot and a
  name counted once, and one went on the first wave when that bot cast it, or noted it in `lk.burst`, from its first
  grip to its last let-go; the 2-3 minute ones cast in the winter are the figure older builds have too.
- **Phase two's `lk.stack` reads `p2 drag N`** for the tanks and melee while they follow a carrying Val'kyr,
  `p2 apart N` for a hunter, mage or warlock on the places apart from the pile (up to round 70 `p2 far N` for a hunter on
  the pile's far side, as `p2 edge far N` still is), `p2 circle` for a warlock walking to the
  place of its Demonic Circle, and `p2 edge N` from 43% to 40%. `lk.target` `walkback` is him walking back to C before a winter.
- **`lk.defile` is the Defile listener's**, one note per cast on its target; `lk.defilerun` is what
  each bot did about it, `clear` a step off its landing spot, `spread` a bot leaving the stack for a target
  that does not run. `--defile` counts the others hit in the 1.5 s after each landing and the yards a member
  walked round it. `lk.vile` `sacrifice` is the paladin picked for Divine Sacrifice.
- **`lk.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window. `lk.humancall`
  is a call to a human tank. `--tanks` also counts Pain Suppression, Hand of Sacrifice and Guardian
  Spirit casts by their target's `lk.tank` role at the cast, the holder split by a Soul Reaper cast on
  it from 5 s before the external to 1 s after, and sums each Beacon of Light aura's time by its
  target's role.
- **`--shamblings` reads victims and ends off the snapshots**: each Shambling's time on a tank, on
  another member and on anything else (a pet, Army of the Dead ghouls), the DPS `lk.target` sent to it
  (`frenzy`, heroic melee on a Frenzy; `focus`, under `lk.focus`), its last snapshot (`gone` before the
  pull's end: killed or out of reach), how many first had a victim with any earlier one still alive
  (its last snapshot at or after that), `lk.addbrake` (a DPS bot at 90% of a Shambling's tank's
  threat until 80%), and the casts non-tank members aimed at Shamblings and ghouls (ghouls are
  plague fodder). `--summary` prints it.
- **`--shockwave` places each hit off the snapshots**: per Shambling cast, its victim when it landed and
  how far apart the two stood (a Shambling pinned away from its tank fires across the raid), every other
  member hit, counted inside its 2 yd boundary (the core's cone takes those at any bearing) or in its
  cone, and how many died within 1 s; then those hits summed by the victim's `lk.tank` duty, the cone
  ones split at 8 yd from the Shambling (melee reach and a little more); then the free tank's casts by
  how far the Shambling's snapshot facing at the landing pointed off the nearer of its lines to him and to
  the median living ranged or healer (up to 60°, 60-120°, past 120°) and those landing with it more than
  8 yd off, with their hits and deaths; then `lk.boundary`, the
  melee DPS that stepped out of a Shambling's boundary (`step`) or its cone (`cone`), from in front
  of him to behind him (`front`), or out from behind an ice shard (`sight`); then `lk.stand`
  `addtank fetch`, the free tank's walks to its own Shambling standing over 8 yd off; then its turns
  between `addtank` and `addtank face` and those within 3 s of the last one; then the free
  tank's `icc lich king stand` moves, issued and refused by the movement lock (`wait`) while its last
  one ran. `--summary` prints it.
- **`--redirects` reads the proc auras**, no probe: a Misdirection window opens with the hunter's proc and
  goes to the target of its last Misdirection cast, a Tricks of the Trade window opens with the buff on its
  recipient. Windows count by recipient, `holder` for the tank `lk.tank` held at `1`. A turn is him, a
  Shambling or a Raging Spirit leaving one member for a window's recipient from 0.5 s before it opens to
  1.5 s after it closes. `412 redirects` counts the winter spirits and Shamblings a hunter shot under its own
  window: its `lk.target` reads `redirect N` while the window is open.
- **`--spirits` reads victims off the snapshots**: per Raging Spirit how long until a tank first held it,
  how long until `lk.target` first handed it to a DPS bot and to how many, each time it left a live tank
  for another member (by that member's role; a tank alive reads off its snapshot health), and its last
  snapshot; then the members a spirit's blow killed, by where that
  spirit stood with its tanks; per winter each spirit tank bot's healing from healers until its death or
  the winter's end and its median distance to the nearest living healer; then `lk.spiritbrake` (a DPS
  bot at 90% of a spirit's tank's threat until 80%) and `lk.spiritwait` (a DPS bot held off a spirit
  until it has stood 3 s at a tank). `--summary` prints it.
- **`--shriek` places each Soul Shriek off the snapshots**: per cast, its spirit's victim when it lands,
  where both stood, every other member it hit and how many of those died within 1 s, summed per phase;
  phase two adds the median spot of the spirit and its victim (the free tank's leftover spot shows
  there). `--summary` prints it.
- **`--infest` reads the aura rows**: per cast that killed or was still held at the end, the
  members it landed on, those carrying Power Word: Shield at the hit (a shield the hit used up is
  gone a few ms before the Infest aura, so an absorb on the hit's stamp counts too), the members
  carrying Anti-Magic Shell or Shadow Ward at the landing (`warded`; Anti-Magic Shell keeps the aura
  off, so its carriers are not among those hit), how long each held
  it before a heal past 90% cleared it, who died with it on, and the lowest and highest mana among the
  living healers at the cast; the casts everyone cleared fold into one line. Then `lk.infest` `1`, the
  shield window before each phase one or two Infest, and `2`, the one before each Harvest Souls or Harvest Soul,
  with the shields priests cast on members inside each. `--summary` prints it.
- **`--guide` measures each video guide tactic off casts, auras and snapshots**, never off the probes
  that order it: each Enrage cut short in its 1 s cast (a Shambling snapshot without the cast before
  its cast time is up, or a stun cast on it inside the cast after its last snapshot still casting, it
  still alive), else Tranquilized or stunned while it lasts, gone, or open;
  each Soul Reaper on a member with another tank alive and holding `lk.tank` 1 or 2 at it followed
  within 3 s by his target on another `lk.tank` tank (leaving out one whose 3 s reach a phase step: his
  walk to C makes the swap moot); tank deaths within 10 s of a Soul Reaper while two thirds of the raid had not
  died; each phase
  one or two Infest with a raid cooldown cast within 1.5 s of its landing, each heroic return from
  Frostmourne with one from 1 s before to 2.5 s after; Heroism or Bloodlust in phase one, or while a Val'kyr carries
  somebody where `lk.lustplace` 4 kept it, and once more within 30 s of `lk.lustplace` 2 or 3 (a trace without that key: again in phase three once Sated, the phase's start and
  every Raging Spirit seen by then are past); the first holder's
  class; deaths in phase two whose last snapshot
  sat under Z 835 or past 60 yd from C; how many DPS kept a Val'kyr bucket 0.5 s past his first
  snapshot at 41% in phase two; and his median distance from C in phase three. Then the healing
  `lk.healer`'s tank healers put on `lk.tank` tanks and its raid healers on everyone else; soulstones
  seen (an aura row or a death's auras) off the tanks and healers; Drudge Ghouls gone 1 s before the
  end; deaths within 1 s of a Shockwave hit past its victim; his median distance in phase two to the
  Val'kyr `lk.focus` names, else the nearest; Val'kyr waves (first sightings 20 s apart) with a Demonic Circle:
  Teleport or Disengage by 3 s past their last snapshot, judged only for waves ending 3 s before the pull's end
  with a warlock or hunter alive and an `edge` call in them; his distance from C at his first snapshot at 40%;
  at each Defile landing the median living member's distance to its nearest neighbour on the
  platform, the median over landings; phase three Vile Spirits
  waves with a Divine Sacrifice before the next; and Nitro Boosts used outside a winter, a Necrotic
  Plague and a Defile on the user. The lines named by a decision number follow: phase one's fresh
  plagues that landed on an add; a plague landed on the member whose
  jump aura was applied within 0.25 s of its removal, else on the carrier's nearest living add within
  10 yd and its combat reach at the samples closest to the removal (the core casts the jump on every removal, reach or not,
  so its cast row can't tell them apart, and traces log no aura on an add), and one whose carrier's
  sample nearest the cast stood over 35 yd from every living add on the free tank (every
  living add while it holds none), past a run before its first tick, judged far and wanted on nobody; the
  share of phase one DPS
  casts on him or an add that went to him, triggered ones (procs, area ticks,
  disease spreads) left out; phase two Infest hits shielded; per winter with a hunter or
  rogue alive, a Misdirection or Tricks window opening on a tank a Raging Spirit's snapshot names its
  victim from 0.5 s before to the window's end; Inferno casts by
  Val'kyr wave and warlock; second winter deaths whose
  rewind ends in Remorseless Winter; per heroic Frenzy on a tank, a tank button from it from 1 s before
  to 5 s after; Ice Burst hits on anyone but the sphere's snapshot victim; phase two Soul Shriek hits
  past the victim; living members carrying Power Word: Shield at each heroic Harvest Souls cast; and a
  raid cooldown around the landing in Frostmourne 6.25 s after it. Then decisions 347-351: each melee DPS's
  first sample within 8 yd of him after his first snapshot with a victim; phase one melee DPS samples
  within 10 yd of him (his victim left out) within 60° of his facing, or within 3 yd of a Shambling or
  22 yd and 60° of its facing while it has another victim; phase one Blizzard, Hurricane, Volley, Mind
  Sear and Rain of Fire casts, triggered ones left out; and the living members past 45 yd from C 5.5 s
  after his first Remorseless Winter cast. Then decision 373, each fresh phase one plague by where it
  ended, `lost` onto nobody, `open` never removed or unsampled. Then decision 386: whether the
  Shamblings born in the first two minutes were dead by the first winter; him and the median living ranged
  or healer within 5 yd of their place and the mean held Shambling within 10 yd of its own (he and an add stop
  7.5 yd short of a tank, and the free tank faces one away wherever it stands that near), from 15 s after his
  first victim and 8 s after each change of that place; per trap landing within 10.5 yd of a group's place with a step still
  ahead, a step within 3 s, and per step its cause, a trap, his health (85% to 71.5% over the nine steps)
  or neither; the phase one traps members crossed; the step reached and the three distances at the
  last snapshot before the first winter; ghoul samples on their holder; phase one samples of a Shambling
  on the free tank with another living member in that cone or boundary, with the Shockwave hits past the
  tank. Then decision 390: his holder's phase one deaths within 4 s of a step of the walk, its walking
  samples with him over 90° off its facing (no dodge, parry or block from there), and the living healers'
  samples walking while it walks a step that moves his place; and each Shambling formed with the free tank
  alive on it within 3 s, with the other members it killed before that. Then decision 405, the platform's
  floor and Frostmourne's: deaths whose last height lay under it, and dips, a living member's height going
  under it, by phase (`gap` for the second winter's 1.5 s without a floor) and by the last walk or leap before each, neither judging
  a phase two member a Val'kyr held just before; the members on the floor as it goes, the first walk each
  got in the gap and how many sank with and without one; and in phase two the ranged DPS samples with their
  `lk.valkyr` bucket's Val'kyr past 39.5 yd, again for her past 41 yd from C alone. Then decision 409: the
  living members a Val'kyr let go past the edge, dead within 16 s, how many cast or got a walk before that and
  how many lived again before the outro, where Terenas raises everyone (a priest's Spirit of Redemption is no
  life); those let go over floor that died under
  it; and his dips under the floor in phase two, with a member let go past the edge up to 20 s before as his
  victim or without. Then decisions 414 and 416 as `--ahead` and `--aims` read them: phase two's tank deaths, the heals
  under way at his hits and members killed by a leftover Shambling; the damage dealers on one Val'kyr, the first wave's
  let go in time and those dropped past the edge. Not in `--summary`.
- **`lk.drop` is what became of a carried bot**: `carried`, then `floor` or `fall` as she lets go, by the
  floor's collision under it, or `body` for one that died in her arms. A death within 16 s of `fall` is the drop's whatever landed the last blow: the
  window report names it so, and the Infest, Soul Shriek, spirit and winter counts leave it out. Without the
  note (a real player, builds before it) `--valkyrs` and `--guide` read a release off the snapshots: a living
  member within 1 yd of a Val'kyr, then not, past the edge from 58 yd of C, the farthest the broken floor
  reaches.
- **Warlocks, hunters and mages come back from a drop alone** (decision 463). `lk.alone` on the carried bot is its spell
  (`teleport`, `disengage`, `blink`) while nobody is called onto its Val'kyr, or `called` and why: `cooldown`, `cost`,
  `form`, `spell` it doesn't know, `circle` missing or running out, the drop out of its `reach`, no `floor` to land on.
  `lk.back` is the way back: `cast` and the spell, the spell alone once it stands on the floor, or `failed` and why:
  `not ready`, `out of reach`, `too late`, `refused` by the core, `short` for one cast that ended off the floor, by the
  falling flag, the facing or a wall. A drop with a way back is no drop's death and no `409` miss.
  `--aims` has per class the grabs, calls and ends, the deaths by a drop up to wave six, who was freed beside one left alone,
  and the hunters' Steady Shots and distance to him in phase two while they aim at him with nobody carried: on a
  siphoner they cast Volley instead.
- **`--aims` splits his phase two loss by the siphoners up**, between waves only (no living Val'kyr below them), with the share
  of living ranged damage dealers aiming at one and Life Siphon's kills, those with 12 or more of the raid alive apart
  (decision 463's round two is judged by it). A Soul Reaper that kills leaves no aura, so its strikes are counted by his casts.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import math
import pathlib
import re
import statistics
import sys
from concurrent.futures import ProcessPoolExecutor

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.cooldowns import BURST_SPELLS  # noqa: E402
from raidobs.corpus import low_priority, readers  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import NEAREST, anchor, at, dist2, track  # noqa: E402
from raidobs.healing import (  # noqa: E402
    BEACON_OF_LIGHT, UnderWay, ahead_line, by_switch, prediction_row, quality_lines, quality_row, spike_line,
    switch_of)
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.records import STRIP_AT_DEATH_MS  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402
from raidobs.areas import Area, around, circle, cone  # noqa: E402

ENCOUNTER = "the-lich-king"
TITLE = "Lich King"
PHASE = "lk.phase"
PHASES = ("one", "winter1", "two", "winter2", "three", "frostmourne", "outro")
WINTERS = ("winter1", "winter2")
HEROIC = (2, 3)
# IccInstanceState members that no code writes
UNUSED_KEYS = frozenset({"lk.winterinbound", "lk.mtinbound", "lk.rangedinbound", "lk.sharedslot"})
HEROIC_ONLY = frozenset({"lk.trap", "lk.siphon", "lk.bombdodge"})
NORMAL_ONLY = frozenset({"lk.harvest", "lk.drainheal", "lk.drainsave"})
# the phases a key's duty runs in; a key missing here runs in all of them
KEY_PHASES = {
    "lk.brake": frozenset({"one", "two", "three"}),
    "lk.addbrake": frozenset({"one"}),
    "lk.spiritbrake": frozenset({*WINTERS, "two", "three"}),
    "lk.spiritwait": frozenset({*WINTERS, "two", "three"}),
    "lk.boundary": frozenset({"one"}),
    "lk.infest": frozenset({"one", "two", "three"}),
    "lk.hot": frozenset({"one", "two"}),
    "lk.lift": frozenset({"one", "two"}),
    "lk.stand": frozenset({"one", *WINTERS}),
    "lk.winterdeg": frozenset({"one", *WINTERS}),
    "lk.plague": frozenset({"one"}),
    "lk.cure": frozenset({"one"}),
    "lk.enrage": frozenset({"one"}),
    "lk.stun": frozenset({"one"}),
    "lk.stunkeep": frozenset({"one"}),
    "lk.cover": frozenset({"one", "two"}),
    "lk.external": frozenset({"two", "three"}),
    "lk.trap": frozenset({"one"}),
    "lk.silence": frozenset(WINTERS),
    "lk.stack": frozenset({"two", "three", "frostmourne"}),
    "lk.defile": frozenset({"two", "three"}),
    "lk.defilerun": frozenset({"two", "three"}),
    "lk.valkyr": frozenset({"two"}),
    "lk.siphon": frozenset({"two"}),
    "lk.drop": frozenset({"two"}),
    "lk.alone": frozenset({"two"}),
    "lk.back": frozenset({"two"}),
    "lk.side": frozenset({"three"}),
    "lk.vile": frozenset({"three"}),
    "lk.harvest": frozenset({"three"}),
    "lk.drainheal": frozenset({"three"}),
    "lk.drainsave": frozenset({"three"}),
    "lk.bombdodge": frozenset({"frostmourne"}),
    "lk.healer": frozenset({"one"}),
    "lk.outerstep": frozenset({"one"}),
    "lk.middlestep": frozenset({"one"}),
    "lk.innerstep": frozenset({"one"}),
    "lk.stepfor": frozenset({"one"}),
    "lk.outer": frozenset({"one"}),
    "lk.middle": frozenset({"one"}),
    "lk.inner": frozenset({"one"}),
    "lk.pickup": frozenset({"one"}),
    "lk.help": frozenset({"one"}),
    "lk.infeststop": frozenset({"one"}),
    "lk.pet": frozenset(WINTERS),
    "lk.focus": frozenset({"two"}),
    "lk.lustby": frozenset({"two", "three"}),
    "lk.burst": frozenset({"two"}),
    "lk.ahead": frozenset({"one", "two"}),
    "lk.spike": frozenset({"one", "two"}),
    "lk.save": frozenset({"one", "two", "three"}),
}
OFF = ("none", "0")
LIST_LIMIT = 8
COUNTER_MASK = 0xFFFFFFFF
TANK_ROLES = {"1": "holder", "2": "free", "3": "ghouls", "0": "off"}
SIDES = {"1": "east", "2": "west"}
DEFENSIVE_OFF = "idle"
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
DEFILE_CAST_MS = 2000
# the duty tick that notes a run can trail the cast's end
DEFILE_TAIL_MS = 1000
TRAP_RETURN_MS = 1500
TRAP_DODGE_WALK = "icc lich king shadow trap"
STAND_WALK = "icc lich king stand"
MOVE_WAITING = "wait"
FLIP_LOOK_MS = 1000

ICE_SHARDS = ((473.748, -2096.48), (473.748, -2152.83), (533.56, -2152.83), (533.56, -2096.48))
SHARD_YD = 5.0
FROZEN_MS = 8000
FROZEN_FROM_MS = 15000
STOOD_YD = 0.7
STEP_PLACES_MS = 60
STEP_WALK_YD = 6.0
STEP_LINES = {"melee": "outer", "ranged": "middle", "heal": "middle"}
STEP_LEAD_MS = 700
STEP_BEGIN_MS = 3500
AWAY_DEG = 60
LATE_INFEST_MS = 6000
SNAP_GAP_MS = 1000
WINTER_SETTLED_MS = 15000
PETS_SETTLED_MS = 8000
PERMANENT_PET = 2

DRUDGE_GHOUL = 37695
SHAMBLING_HORROR = 37698
SNAP_VICTIM = 7
SNAP_MANA = 6
SNAP_HEALTH = 5
SNAP_MOVING = 8
ADD_CAST_LIMIT = 4
SHAMBLING_GONE_MS = 1000
LEFTOVER_FROM_MS = 5000
SHOCKWAVE = (72149, 73794, 73795, 73796)
SHOCKWAVE_CAST_MS = 1250
SHOCKWAVE_HIT_MS = 1000
QUAKE = 72262
MOVE_MS = {"out": 12000, "in": 14000, "step": 8000}
STUN_KEEP = "lk.stunkeep"
CONE_BOUNDARY = 2.0
NEAR_CONE_YD = 8.0
FETCH_FROM_YD = 8.0
FETCH_NOTE = "addtank fetch"
FACE_NOTES = frozenset({"addtank", "addtank face"})
FACE_TURN_MS = 3000
OUTWARD_MIN_YD = 1.0
CONE_TURNS = (60, 120)
DEATH_AFTER_HIT_MS = 1000
INFEST = (70541, 73779, 73780, 73781)
INFEST_LAND_MS = 1500
INFEST_CAST_MS = 2000
POWER_WORD_SHIELD = (17, 592, 600, 3747, 6065, 6066, 10898, 10899, 10900, 10901, 25217, 25218, 48065, 48066)
INFEST_WARDS = (48707, 6229, 11739, 11740, 28610, 47890, 47891)
SHIELD_HIT_MS = 100
INFEST_HOTS = (48441, 53251, 61301, 48068, 48443, 48450, 48451, 33763)
INFEST_COVERS = (("shield", "a shield"), ("heal", "a heal over time only"), ("neither", "neither"))
INFEST_PREPS = ("Rejuvenation", "Renew", "Riptide", "Power Word: Shield", "Wild Growth", "Circle of Healing",
                "Chain Heal", "Nourish", "Shoot")
INFEST_PREP_MS = 8000
INFEST_AGAIN_MS = 10000
INFEST_APART_MS = 4000
INFEST_LANDS_NEAR_MS = 1000
GROUP_HEALS = ("Wild Growth", "Circle of Healing", "Chain Heal")
GROUP_HEAL_LAND_MS = 2000
PRIEST_DISCIPLINE = 0
TANK_DEATHS_UNTIL_MS = 375000
ICE_SPHERE = 36633
RAGING_SPIRIT = 36701
SPIRIT_TANK_SPOT_MS = 20000
SPIRIT_TANK_SETTLE_MS = 5000
SPIRIT_TANK_SAMPLE_MS = 2000
SOUL_SHRIEK = (69242, 73800, 73801, 73802)
SHRIEK_CAST_MS = 500
SHRIEK_HIT_MS = 1000
SHRIEK_AFTER_QUAKE_MS = 40000
SHRIEK_AT_QUAKE_MS = 4000
SHRIEK_QUAKE_LEAD_MS = 500
VILE_SPIRIT = 37799
WICKED_SPIRIT = 39190
NECROTIC_PLAGUE = (70337, 73912, 73913, 73914)
PLAGUE_JUMPED = (70338, 73785, 73786, 73787)
ENRAGE = (72143, 72146, 72147, 72148)
FRENZY = (28747,)
TRANQUILIZING_SHOT = (19801,)
SHADOW_TRAP = (73529,)
DEFILE = (72754, 73708, 73709, 73710)
VILE_SPIRITS = (70498,)
VILE_WAVE_MS = 45000
BURST_TOGETHER_MS = 300
BURST_MANY = 3
SPIRIT_WAKE_MS = 15000
SOAK_LOST_MS = SPIRIT_WAKE_MS + 3000
SOAK_NEW_MS = 5000
BURST_KILLS_MS = 100
CROSSING_SHARE = 0.25
# Vile and Wicked Spirits both burst with it, so hits are told apart by their source
SPIRIT_BURST = (70503, 73806, 73807, 73808)
SPIRIT_BOMB = (73576, 73803, 73804, 73805)
BOMB_KILL_MS = 1000
BOMB_PAIR_MS = 2000
TRIP_RETURN_MS = 48500
BERSERK = (47008,)
RETURN_RAID = 17
RETURN_SIDE_MS = 2500
RETURN_OVER_YD = 8.0
RETURN_LATE_S = 6.0
RETURN_TANK_MS = 13000
TRIP_FULL = 15
BLAST_MS = 300
BLAST_SHARE = 0.5
TRIP_HEALS = frozenset({"Divine Hymn", "Tranquility"})
TRIP_HEALS_S = ((8, 16), (22, 31))
TRIP_SPOT_YD = 28.0
TRIP_SPOT_SLACK_YD = 1.0
TRIP_SINK_Z = 1049.0
REBIRTH = frozenset({"Rebirth"})
REBIRTH_COOLDOWN_MS = 600000
SHADOWFURY = (30283, 30413, 30414, 47846, 47847)
SHADOWFURY_MS = 20000
FURY_CALL_MS = 100
HARVEST_SOUL = (68980, 74325)
HARVESTED_SOUL = (72679, 74318, 74319, 74320)
HARVESTED_MS = 3000
HARVEST_BACK_MS = 75000
HARVEST_INSIDE_MS = 1500
HARVEST_TANK_MS = 20000
HARVEST_UP = (18, 25)
HARVEST_STOPS = {19577: "Intimidation", 1122: "Inferno", 33786: "Cyclone", 10308: "Hammer of Justice", 48817: "Holy Wrath",
                 **dict.fromkeys((19386, 24132, 24133, 27068, 49011, 49012), "Wyvern Sting")}
SPLIT_SPECS = {3: ("beast mastery", "marksmanship", "survival"), 9: ("affliction", "demonology", "destruction")}
INTIMIDATED = 24394
DRAIN_LOOK_MS = 5000
DRAIN_WALK_YD = 10.0
WINTER_RUN_MS = 12000
THE_LICH_KING = 36597
MISDIRECTION = 34477
REDIRECT_PROCS = {35079: ("Misdirection", 4000), 57933: ("Tricks of the Trade", 6000)}
REDIRECT_LEAD_MS = 500
REDIRECT_TAIL_MS = 1500
TURNERS = (THE_LICH_KING, SHAMBLING_HORROR, RAGING_SPIRIT)
SNAP_CASTING = 10
SNAP_DEALT = 11
LK_CENTRE = (503.63, -2124.66)
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight", 7: "shaman",
               8: "mage", 9: "warlock", 11: "druid"}
ENRAGE_CAST_MS = 1000
ENRAGE_MS = 5000
ENRAGE_TEN_NORMAL_MS = 6000
ENRAGE_GONE_MS = 1500
ENRAGE_SHOT_SLACK_MS = 300
TRANQ_REACH_YD = 35.0
COVER_REACH_YD = 30.0
COVER_SAMPLE_MS = 1000
CONTROL_NAMES = frozenset({"Hammer of Justice", "Concussion Blow", "Bash", "Kidney Shot", "Shockwave", "Holy Wrath",
                           "Shadowfury", "War Stomp", "Intimidation", "Gnaw"})
SOUL_REAPER = (69409, 73797, 73798, 73799)
REAPER_HIT_MS = 5000
REAPER_SWAP_MS = 3000
EXTERNAL_LEAD_MS = 1000
REAPER_EXTERNALS = {33206: "Pain Suppression", 6940: "Hand of Sacrifice", 47788: "Guardian Spirit"}
REAPER_DEATH_MS = 10000
STRIKE_LEAD_MS = 50
STRIKE_DEATH_MS = 300
COVER_NAMES = frozenset({"Aura Mastery", "Divine Sacrifice", "Anti-Magic Zone", "Divine Hymn", "Tranquility"})
COVER_LEAD_MS = 1500
COVER_LATE_MS = 1500
RETURN_LEAD_MS = 1000
RETURN_LATE_MS = 2500
LIFT_PCT = 60.0
LUST_NAMES = frozenset({"Heroism", "Bloodlust"})
LUST_DUE = frozenset({"2", "3"})
LUST_KEPT = "4"
LUST_LET_GO = "6"
LUST_WAVE = 2
LUST_RAID = 20
LUST_LATE_MS = 30000
LUST_LASTS_MS = 40000
PULL_LUST_MS = 120000
SECOND_WAVE_MS = 45000
COOLDOWN_WITH_MS = 20000
SATED_MS = 600000
VALKYR_WAVE_MS = 20000
WAVE_HOLD = "icc lich king wave hold"
WAVE_HOLD_SHARE = 0.75
HELD_COOLDOWNS = frozenset(BURST_SPELLS) - {54758, 1719, 42650, 2894, 53908, 53909} | {14177, 51533, 49796, 49016}
VALKYR_BUCKET_RULES = ("dps", "round", "edge", "ledge", "follow")
VALKYR_CONTROL_RULES = ("stun", "slow")
FLOOR_Z = 835.0
DROP_REACH_YD = 60.0
PUSH_PCT = 41
SIDE_MIN_YD = 28.0
HEALER_ROLES = {"1": "tank", "2": "free", "3": "raid"}
HEAL_SHARE = 0.5
SOULSTONES = (20707, 20762, 20763, 20764, 20765, 27239, 47883)
DIVINE_SACRIFICE = (64205,)
DEFILE_CAST = (72762,)
VALKYR_SHADOWGUARD = 36609
DRAG_YD = 10.0
CARRY = 68985
FREED_PCT = 50.5
FREED_NORMAL_PCT = 15.0
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight", 7: "shaman",
               8: "mage", 9: "warlock", 11: "druid"}
FREED_LATE_MS = 1500
FREED_NEAR_YD = 50.0
HAMMER_OF_JUSTICE = 10308
HAMMER_IN_MS = 9000
HOVER_MS = 1100
STAND_YD_S = 0.7
STAND_JOIN_MS = 260
STAND_MIN_MS = 400
EARLY_AIM_MS = 1500
FRESH_LOSS_MS = 16000
FRESH_LEAD_MS = 9000
OVER_EDGE = 5
# npc_valkyr_shadowguard's EVENT_CHARGE sends her to the World Trigger nearest the grab
DROP_SPOTS = ((466.25, -2071.3), (470.72, -2183.84), (486.092, -2061.76), (500.323, -2188.93), (515.104, -2058.46),
              (530.698, -2182.86), (542.776, -2071.84), (554.196, -2166.77), (567.837, -2144.41), (568.533, -2106.96))
FULL_WAVE = 3
LINE_LOOK_MS = 600
LINE_FLOWN_YD = 8.0
SIPHON_Z = 850.0
SIPHONERS_MANY = 6
SIPHONER_BANDS = ((0, "up to 6"), (7, "7 to 12"), (13, "13 or more"))
AREA_SPELLS = frozenset({"Blizzard", "Hurricane", "Volley", "Mind Sear", "Rain of Fire", "Flamestrike", "Fan of Knives",
                         "Swipe (Cat)"})
AREA_REACH_YD = 16.0
VALKYR_COMES_MS = 2900
LAST_WAVE_PCT = 43.5
LIFE_SIPHON = (73488, 73782, 73783, 73784)
COVER_ALIVE = 12
CAMP_LEFTOVER = "p2 camp leftover"
APART_SEAT = "p2 apart"
LEFTOVER_LEAD_MS = 1000
LEFTOVER_TAIL_MS = 2000
WAVE_DEALERS = (14, 10, 0)
SIXTH = 6
DEFILE_BEFORE_MS = 4300
DEFILE_AFTER_MS = 7000
DEFILE_FIRST_MS = 1500
DEFILE_KILLS_MS = 1000
DEFILE_OTHERS = 1
DEFILE_WALK = "icc lich king defile"
DEFILE_START_MS = 5000
CROWD_YD = 7.0
CROWD = 5
CROWD_LEAD_MS = 2200
CARRIED_BACK = {51690: "Killing Spree", 48020: "Demonic Circle: Teleport", 781: "Disengage", 1953: "Blink", 36554: "Shadowstep"}
RIDER_LEAD_MS = 1000
RIDER_DEATH_MS = 20000
FOCUS_SHARE = 0.8
EDGE_RETURNS = (48020, 781)
EDGE_BACK_MS = 3000
EDGE_WALK_PCT = 40
EDGE_WALK_YD = 25.0
NITRO_BOOSTS = (55004,)
AREA_TAUNTS = (1161, 5209)
AREA_TAUNT_YD = 15.5
PLAGUE_JUMP_YD = 10.0
PLAGUE_FAR_YD = 35.0
PLAGUE_SAMPLE_MS = 1000
PLAGUE_LAND_MS = 250
DPS_ON_HIM = 0.9
FOCUS_STAND = "focus"
LATER_PHASES = ("two", "winter2", "three")
COVER_STAND = "cover"
GHOUL_HOLD_SHARE = 0.75
PLAGUE_LOST_SHARE = 0.25
SHADOW_TRAP_UNIT = 39137
TAKEN_MS = 3000
STEP_DEATH_MS = 4000
HOLDER_WALK_MS = 8000
BACK_DEG = 90.0
BACK_SHARE = 0.2
RING_KEYS = {"outer": "lk.outer", "middle": "lk.middle", "inner": "lk.inner"}
RING_GROUPS = {"outer": "him", "middle": "ranged and healers", "inner": "held Shamblings"}
RING_STEPS = {"outer": "lk.outerstep", "middle": "lk.middlestep", "inner": "lk.innerstep"}
SIDE_ARC_DEG = 40.0
STEP_LATE_MS = 3000
TRAP_PLACE_YD = 10.5
PLACE_YD = 5.0
PILE_YD = 10.0
PLACE_SHARE = 0.75
REDIRECT_SHARE = 0.6
PLACE_OPEN_MS = 15000
PLACE_WALK_MS = 8000
WAVE_MS = 60000
TICK_PCT = 1.6
STACK_PCT = 1.92
TICK_HOLDS_MS = 5500
PLAGUE_LASTS_MS = 15300
PLAGUE_TIE_MS = 20
PLAGUE_NEXT_YD = 4.0
PLAGUE_STEP_MS = 100
PLAGUE_ADD_REACH = {SHAMBLING_HORROR: 4.5, DRUDGE_GHOUL: 3.5}
DISPEL_LATE_S = 1.0
REPORT_PULL = re.compile(r"\((\w)\) \|.*?(631_\d+_the-lich-king_\d+\.ndjson)")
MELEE_REACH_YD = 8.0
MELEE_REACH_S = 3.0
FRONT_NEAR_YD = 10.0
FRONT_DEG = 60.0
FRONT_SHARE = 0.1
SHAMBLING_CONE_YD = 22.0
SHAMBLING_CONE_DEG = 60.0
SHAMBLING_INSIDE_YD = 3.0
HELD_FACING_SHARE = 0.05
DEFILE_UNIT = 38757
DEFILE_YD = 10.0
DEFILE_GROWS = {0: 0.10, 1: 0.05, 2: 0.10, 3: 0.05}
TRAP_YD = 3.0
TRAP_ARMS_MS = 5000
SHRIEK_CONE_YD = 16.5
SHRIEK_CONE_DEG = 104.0
ICE_BURST = (69108, 73773, 73774, 73775)
ICE_BURST_YD = 10.0
SPIRIT_BURST_YD = 5.0
WINTER_YD = 45.0
WINTER_CAST_MS = 2500
EDGE_YD = 44.0
EDGE_FALLS_MS = 6500
CHANNELS = frozenset({"Blizzard", "Hurricane", "Volley", "Mind Sear", "Rain of Fire"})
FIRST_WINTER = (68981, 74270, 74271, 74272)
SECOND_WINTER = (72259, 74273, 74274, 74275)
GAP_FROM_MS = 2500
GAP_MS = 1500
GAP_LATE_MS = 400
GAP_EARLY_MS = 100
PLATFORM_YD = 120.0
UNDER_Z = 839.0
FM_CENTRE = (495.71, -2523.76)
FM_ROOM_YD = 60.0
FM_UNDER_Z = 1048.0
CARRIED_Z = 844.0
CARRIED_DIP_MS = 4000
CARRIED_DEATH_MS = 10000
DROP = "lk.drop"
DROP_MECHANIC = "dropped past the edge by a Val'kyr"
ALONE = "lk.alone"
BACK = "lk.back"
RETURNS = ("teleport", "disengage", "blink")
RETURN_CLASSES = ("warlock", "hunter", "mage")
NO_CIRCLE = "called circle"
HEAL_CAST_YD = 38.5
HEALERS_FEW = 3
STEADY_SHOT = frozenset({"Steady Shot"})
HUNTER_NEAR_YD = 10.0
HELD_YD = 1.0
HELD_BREAK_MS = 1500
PAST_YD = 58.0
FALL_MS = 16000
ACT_GRACE_MS = 500
DROPPED_VICTIM_MS = 20000
LEAPS = frozenset({"Charge", "Intercept", "Feral Charge - Bear", "Feral Charge - Cat", "Disengage", "Blink",
                   "Killing Spree", "Intervene"})
RANGED_REACH_YD = 39.5
FLOOR_EDGE_YD = 41.0
OUT_OF_RANGE_SHARE = 0.1
WINTER_OUT_YD = 45.0
WINTER_OUT_MS = 5500
WINTER_OUT_SHARE = 0.9
INFERNO = (1122,)
INFERNO_WAVES = 3
FRENZY_LEAD_MS = 1000
FRENZY_ANSWER_MS = 5000
ICE_BURST = (69108, 73773, 73774, 73775)
PAIN_AND_SUFFERING = (72133, 73788, 73789, 73790)
STRIP_CAST_MS = 120
STRIP_HIT_MIN = 4000
STRIP_HIT_MIN_TEN_NORMAL = 2600
FREE_ON = {SHAMBLING_HORROR: "a Shambling", RAGING_SPIRIT: "a spirit", DRUDGE_GHOUL: "a ghoul"}
SPIRIT_OF_REDEMPTION = 27827
REDEEMED_MS = 500
HARVEST_SOULS = (73654, 74295, 74296, 74297)
HARVEST_LAND_MS = 6250
PICKUP_DEATH_MS = 15000
PICKUP_HEAL_MS = 8000
STACK_HEAL = " heal"
TAKER_TAUNT_LEAD_MS = 1000
TAKER_BUTTON_TAIL_MS = 3000
TAKER_HEAL_LEAD_MS = 5000
TAKER_DEATH_MS = 15000
AHEAD = "lk.ahead"
SPIKE = "lk.spike"
SAVE = "lk.save"
AHEAD_FROM_MS = 5000
BIG_HIT = 25000
UNDER_WAY_SHARE = 0.75
TANK_DEATH_WAKE_MS = 6000
SHOCKWAVE_WIPE = 5
PALADIN_MANA_PCT = 25.0
SAVE_AURAS = frozenset({871, 498, 22812, 22842, 61336, 12976, 55233, 48792, 33206, 6940, 47788})
STRONG_AURAS = frozenset({871, 498, 61336, 12976, 48792, 33206, 6940, 47788, 64205})
STRIKE_HALF_PCT = 50
LANDING_BURSTS = 3
LANDING_GAP_MS = 6000
LANDING_BUTTON_MS = 1500
CROSS_SHRIEK_MS = 13000
CROSS_KEPT_MS = 14000
SAVE_OVERLAP_MS = 1000
SAVE_RECENT_MS = 10000
SPIKE_LOOK_MS = 3000
RAID_DEATHS = 4
RAID_UP = (2, 3)
UNDER_WAY_TWO = 0.6
AHEAD_QUALITY = {"pairs": "was 10.4% and 43% at 25H, 9.3% and 36% at 25N; aim under 4%",
                 "let go": "was 3 of 558, 10 of 791", "strays": "was 33 of 1591, 111 of 2684, 14 let go; aim none",
                 "broken": "was 67 in 16 pulls and 6 dead, 35 in 23 and none; aim none under 25%",
                 "big": "was 59%, 53%; back out under 55%, 49%",
                 "Shockwave": "was 19% and 30%, 27% and 35%; aim half with any cast heal"}
SHIELDS_WAS = "was 19.7 at 25H, 19.2 at 25N, before them 25.8 and 21.6; aim 24 at 25H"
DISCIPLINE = ("priest", 0)
ENTRANCE_LEAD_MS = 7000
ENTRANCE_TAIL_MS = 20000
SPIRIT_ROOT_MS = 3000
TAUNTS = frozenset({355, 6795, 56222, 62124})
HEAL_REACH_YD = 40.0
TANK_PLAGUE_YD = 8.0
TANK_PLAGUE_MS = 2000
TWO_OPENS_MS = 60000
SNAP_GAP_MS = 2000
CAUGHT_MS = 4000
STANDING_LOOK_MS = 1000


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def heroic(trace: Trace) -> bool:
    return trace.header.get("diff") in HEROIC


def reached(trace: Trace) -> set[str]:
    """Every lk.phase value any bot noted."""
    return {value for value, _, _ in latch_spans(trace, PHASE)}


def outro_deaths(trace: Trace) -> set[tuple[int, int]]:
    """`(guid, t)` of each death from his outro on, Fury of Frostmourne's: he is beaten and the script kills everyone."""
    began = next((start for value, start, _ in icc.phase_steps(trace) if value == "outro"), None)
    return set() if began is None else {(rec["g"], rec["t"]) for rec in combat_deaths(trace) if rec["t"] >= began}


def pull_outcome(trace: Trace) -> tuple[str, str | None]:
    """A kill once his outro was reached, whatever ended the trace during it, and the end record it overrules."""
    ends = trace.of("end")
    recorded = ends[-1].get("out", "?") if ends else "?"
    if "outro" in reached(trace) and recorded != "kill":
        return "kill", recorded
    return recorded, None


def spared(trace: Trace, key: str, phases: set[str]) -> bool:
    """Whether the banner leaves a silent key unnamed: no code writes it, this difficulty has no such
    duty, or it runs only in phases the pull never reached."""
    if key in UNUSED_KEYS or key in (NORMAL_ONLY if heroic(trace) else HEROIC_ONLY):
        return True
    wanted = KEY_PHASES.get(key)
    return wanted is not None and not wanted & phases


def missing_probes(trace: Trace) -> list[str]:
    phases = reached(trace)
    return [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER) if not spared(trace, key, phases)]


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    out, recorded = pull_outcome(trace)
    if recorded:
        print(f"  outcome {out}: his outro was reached, which overrules the end record's {recorded};"
              f" {len(outro_deaths(trace))} of the deaths are the outro's")
    phases = reached(trace)
    if not phases:
        print(f"{PHASE} never written, so no probe is called absent")
        return
    gone = missing_probes(trace)
    found = f"probes absent from this trace: {', '.join(gone)}" if gone else "all its lk.* probes present"
    order = [phase for phase in PHASES if phase in phases] + sorted(phases - set(PHASES))
    print(f"reached {', '.join(order)}; {found}")


def off(value: str) -> bool:
    return value in OFF


def rule_of(value: str) -> str:
    return value.split(" ", 1)[0]


def spans_of(trace: Trace, key: str) -> dict[int, list[tuple[str, int, int]]]:
    return holder_spans(trace, key, icc.pull_end(trace))


def creature_counters(trace: Trace) -> dict[int, int]:
    """Per guid counter that exactly one non-player unit carries: that unit's whole guid."""
    cached = getattr(trace, "_lk_counters", None)
    if cached is None:
        units = [guid for guid in trace.names if guid >> 32]
        seen = collections.Counter(guid & COUNTER_MASK for guid in units)
        cached = {guid & COUNTER_MASK: guid for guid in units if seen[guid & COUNTER_MASK] == 1}
        trace._lk_counters = cached
    return cached


def unit_of(trace: Trace, word: str, creature: bool = True) -> int | None:
    """The unit a value's word names: a whole guid, or a bare counter, read as a creature's first when
    `creature` and as a player's first otherwise."""
    if not word.isdigit():
        return None
    number = int(word)
    if number >> 32:
        return number if number in trace.names else None
    mob = creature_counters(trace).get(number)
    if creature and mob is not None:
        return mob
    return number if number in trace.names else mob


def described(trace: Trace, value: str, creature: bool = True) -> str:
    """A value's rule, then the words after it with every unit named."""
    rule, _, rest = value.partition(" ")
    words = [rule]
    for word in rest.split():
        unit = unit_of(trace, word, creature)
        words.append(icc.who(trace, unit) if unit is not None else word)
    return " ".join(words)


def unit_names(trace: Trace, units: list[int]) -> str:
    """The units' names in order, each name once: Raging Spirits and Val'kyrs share theirs."""
    return ", ".join(dict.fromkeys(icc.who(trace, unit) for unit in units))


def counted(counts: collections.Counter) -> str:
    return ", ".join(f"{key} {counts[key]}" for key in sorted(counts)) or "-"


def joined(values: list[str], sep: str) -> str:
    """`values` joined, cut after LIST_LIMIT with a count of the rest."""
    rest = len(values) - LIST_LIMIT
    return (sep.join(values[:LIST_LIMIT]) or "-") + (f" ... {rest} more" if rest > 0 else "")


def held_values(spans: list[tuple[str, int, int]]) -> tuple[list[str], int]:
    """The distinct values held in order, `none` and `0` left out, and how often one went straight to
    another."""
    held: list[str] = []
    moves = 0
    last = None
    for value, _, _ in spans:
        if off(value):
            last = None
            continue
        if value not in held:
            held.append(value)
        moves += last is not None and last != value
        last = value
    return held, moves


def episodes(spans: list[tuple[str, int, int]]) -> list[list[str]]:
    """The values of each duty in order, a duty running until `none` or `0`."""
    runs: list[list[str]] = []
    run: list[str] = []
    for value, _, _ in spans:
        if off(value):
            if run:
                runs.append(run)
            run = []
            continue
        run.append(value)
    if run:
        runs.append(run)
    return runs


def notes_inside(trace: Trace, key: str, start: int, stop: int) -> dict[int, list[str]]:
    """Per guid: the values it noted under `key` from `start` until before `stop`, repeats folded,
    `none` and `0` left out."""
    out: dict[int, list[str]] = {}
    for rec in sorted(notes(trace, key), key=lambda rec: rec["t"]):
        value = str(rec.get("txt", ""))
        if not start <= rec["t"] < stop or off(value):
            continue
        held = out.setdefault(rec.get("g", 0), [])
        if not held or held[-1] != value:
            held.append(value)
    return out


def duties(trace: Trace, key: str, ruled: bool = True,
           creature: bool = True) -> dict[int, tuple[collections.Counter, list[int]]]:
    """Per guid: how many spans each rule of `key` started, and the units its values named, first
    mention first, `none` and `0` left out. Without `ruled` a value names units alone and every span
    counts under one blank rule."""
    out = {}
    for guid, spans in spans_of(trace, key).items():
        rules: collections.Counter = collections.Counter()
        units: list[int] = []
        for value, _, _ in spans:
            words = value.split()
            if off(value) or not words:
                continue
            rules[words[0] if ruled else ""] += 1
            for word in words[1:] if ruled else words:
                unit = unit_of(trace, word, creature)
                if unit is not None and unit not in units:
                    units.append(unit)
        if rules:
            out[guid] = (rules, units)
    return out


def show_duty(trace: Trace, key: str, what: str, ruled: bool = True, creature: bool = True) -> None:
    rows = duties(trace, key, ruled, creature)
    if not rows:
        print(f"  {key} noted no duty")
        return
    print(f"  {key} per bot: {what}")
    for guid in sorted(rows, key=trace.name):
        rules, units = rows[guid]
        told = counted(rules) if ruled else str(sum(rules.values()))
        on = f"  on {unit_names(trace, units)}" if units else ""
        print(f"    {icc.who(trace, guid)}  {told}{on}")


def hits(trace: Trace, spells, source_entry: int | None = None) -> collections.Counter:
    """Per roster player: the `dmg` rows of `spells` it took, only from units of `source_entry` when
    given."""
    roster = roster_guids(trace)
    return collections.Counter(
        rec["d"] for rec in trace.of("dmg")
        if rec.get("sp") in spells and rec.get("d") in roster
        and (source_entry is None or trace.entries.get(rec.get("s")) == source_entry))


def applied(trace: Trace, spells, on_roster: bool) -> collections.Counter:
    """Per unit: the `aura` rows that gave it one of `spells`, on roster players or on everyone else."""
    roster = roster_guids(trace)
    return collections.Counter(rec["d"] for rec in trace.of("aura")
                               if rec.get("sp") in spells and not rec.get("r")
                               and (rec.get("d") in roster) == on_roster)


def cast_count(trace: Trace, spells, roster_only: bool = False) -> int:
    roster = roster_guids(trace)
    return sum(1 for rec in trace.of("cast")
               if rec.get("sp") in spells and (not roster_only or rec.get("s") in roster))


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace, key: str) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `key` values of one tank."""
    end = icc.pull_end(trace)
    out = []
    for guid, spans in holder_spans(trace, key, end).items():
        run: list[tuple[str, int, int]] = []
        for span in spans + [(DEFENSIVE_OFF, end, end)]:
            if span[0] != DEFENSIVE_OFF:
                run.append(span)
            elif run:
                out.append((run[0][1], run[-1][2], guid, [value for value, _, _ in run]))
                run = []
    return sorted(out)


def show_buttons(trace: Trace, key: str, call_key: str) -> None:
    windows = tank_windows(trace, key)
    if windows:
        print(f"  {key}, each window: the tank, how long, what it offered and cast")
    else:
        print(f"  {key} never offered a button")
    casts = casts_named(trace, TANK_BUTTONS)
    for start, stop, tank, values in windows:
        low, high = start - WINDOW_LEAD_MS, stop + WINDOW_TAIL_MS
        spent = [cast for cast in casts if cast[1] == tank and low <= cast[0] <= high]
        offered = ", ".join(dict.fromkeys(values))
        cast = ", ".join(f"{name} {(when - start) / 1000:+.1f}s" for when, _, name in spent) or "none"
        print(f"    {clock(start)}  {trace.name(tank):<10} {clock(stop - start):>9}  offered {offered}; cast {cast}")
    calls = notes(trace, call_key)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{resolve_guids(trace, str(rec['txt']))} {clock(rec['t'])}"
                                                    for rec in calls))


def show_brakes(trace: Trace, key: str) -> None:
    rows = spans_of(trace, key)
    if not rows:
        print(f"  {key} never written")
        return
    print(f"  {key} per bot: times braked, time held")
    for guid in sorted(rows, key=trace.name):
        runs = [stop - start for value, start, stop in rows[guid] if value == "1"]
        print(f"    {icc.who(trace, guid)}  {len(runs)}, {clock(sum(runs))}")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print(f"  {PHASE} never written")
        return
    print(f"  {PHASE}, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def holder_swaps(trace: Trace) -> int:
    steps = icc.phase_steps(trace)
    return sum(1 for spans in spans_of(trace, "lk.tank").values()
               for (was, _, _), (now, start, _) in zip(spans, spans[1:])
               if was == "1" and now == "2" and phase_at(steps, start) == "one")


def area_taunts(trace: Trace) -> tuple[int, int]:
    roster = roster_guids(trace)
    him = [guid for guid, entry in trace.entries.items() if entry == THE_LICH_KING]
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in AREA_TAUNTS and rec.get("s") in roster]
    near = 0
    for rec in casts:
        here = at(trace, rec["s"], rec["t"])
        there = next((spot for guid in him for spot in [at(trace, guid, rec["t"])] if spot), None)
        near += bool(here and there and dist2(here, there) <= AREA_TAUNT_YD)
    return len(casts), near


def reaper_lead_externals(trace: Trace) -> tuple[int | None, dict[str, collections.Counter]]:
    first = min((rec["t"] for rec in trace.of("cast") if rec.get("sp") in SOUL_REAPER), default=None)
    roster = roster_guids(trace)
    steps = icc.phase_steps(trace)
    casts = {(rec["t"], rec.get("s"), rec["sp"]) for rec in trace.of("cast")
             if rec.get("sp") in REAPER_EXTERNALS and rec.get("s") in roster and (first is None or rec["t"] < first)}
    spent: dict[str, collections.Counter] = {}
    for when, _, spell in sorted(casts):
        spent.setdefault(REAPER_EXTERNALS[spell], collections.Counter())[phase_at(steps, when)] += 1
    return first, spent


def show_reaper_lead(trace: Trace) -> None:
    first, spent = reaper_lead_externals(trace)
    text = "; ".join(f"{name} " + ", ".join(f"{phase} {count}" for phase, count in phases.items())
                     for name, phases in sorted(spent.items())) or "none"
    if first is None:
        print(f"  no Soul Reaper cast; externals cast by phase: {text}")
    else:
        print(f"  externals cast before the first Soul Reaper ({clock(first)}), by phase: {text}")


def role_at(spans: dict[int, list[tuple[str, int, int]]], guid: int, when: int) -> str:
    value = next((value for value, start, stop in spans.get(guid, []) if start <= when < stop), None)
    return TANK_ROLES.get(value, value) if value is not None else "non-tank"


def external_targets(trace: Trace) -> collections.Counter:
    roster = roster_guids(trace)
    roles = spans_of(trace, "lk.tank")
    reaped: dict[int, list[int]] = {}
    for rec in trace.of("cast"):
        if rec.get("sp") in SOUL_REAPER:
            reaped.setdefault(rec.get("tgt"), []).append(rec["t"])
    counts = collections.Counter()
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if rec.get("sp") not in REAPER_EXTERNALS or rec.get("s") not in roster or target not in roster:
            continue
        role = role_at(roles, target, rec["t"])
        if role == "holder":
            reaper = any(-EXTERNAL_LEAD_MS <= rec["t"] - when <= REAPER_HIT_MS for when in reaped.get(target, []))
            role = "holder under Soul Reaper" if reaper else "holder otherwise"
        counts[role] += 1
    return counts


def show_external_targets(trace: Trace) -> None:
    counts = external_targets(trace)
    print("  externals by their target's lk.tank role: " +
          (", ".join(f"{role} {count}" for role, count in counts.most_common()) or "none"))


def beacon_time(trace: Trace) -> collections.Counter:
    roster = roster_guids(trace)
    end = icc.pull_end(trace)
    held: dict[tuple[int, int], int] = {}
    spans = []
    for rec in trace.of("aura"):
        if rec.get("sp") != BEACON_OF_LIGHT or rec.get("d") not in roster:
            continue
        key = (rec.get("s"), rec["d"])
        if not rec.get("r"):
            held.setdefault(key, rec["t"])
        elif key in held:
            spans.append((rec["d"], held.pop(key), rec["t"]))
    spans += [(guid, start, end) for (_, guid), start in held.items() if start < end]
    roles = spans_of(trace, "lk.tank")
    time = collections.Counter()
    for guid, start, stop in spans:
        covered = 0
        for value, low, high in roles.get(guid, []):
            part = max(0, min(stop, high) - max(start, low))
            if part:
                time[TANK_ROLES.get(value, value)] += part
                covered += part
        if stop - start > covered:
            time["non-tank"] += stop - start - covered
    return time


def phase_two_pickup(trace: Trace) -> dict | None:
    two = next((start for value, start, _ in icc.phase_steps(trace) if value == "two"), None)
    if two is None:
        return None
    tanks = tank_guids(trace)
    healers = {guid for guid, spans in spans_of(trace, "lk.healer").items()
               if any(value == "1" and start <= two < stop for value, start, stop in spans)}
    deaths = sorted(death["t"] for death in combat_deaths(trace)
                    if death["g"] in tanks and two <= death["t"] <= two + PICKUP_DEATH_MS)
    taken = sum(rec.get("a", 0) for rec in trace.of("dmg")
                if rec.get("d") in tanks and two <= rec["t"] <= two + PICKUP_HEAL_MS)
    healed = sum(max(0, rec.get("a", 0) - rec.get("oh", 0)) for rec in trace.of("heal")
                 if rec.get("s") in healers and rec.get("d") in tanks and two <= rec["t"] <= two + PICKUP_HEAL_MS)
    held = {rec.get("g") for rec in notes(trace, "lk.stack")
            if rec.get("g") in healers and two <= rec["t"] <= two + PICKUP_DEATH_MS
            and str(rec.get("txt", "")).endswith(STACK_HEAL)}
    return {"t": two, "deaths": deaths, "taken": taken, "healed": healed, "held": len(held),
            "healers": len(healers)}


def show_phase_two_pickup(trace: Trace) -> None:
    row = phase_two_pickup(trace)
    if row is None:
        return
    first = f", the first at +{(row['deaths'][0] - row['t']) / 1000:.1f} s" if row["deaths"] else ""
    print(f"  phase two pickup from {clock(row['t'])}: {len(row['deaths'])} tank death(s) within "
          f"{PICKUP_DEATH_MS // 1000} s{first}; in {PICKUP_HEAL_MS // 1000} s the tanks took {row['taken'] // 1000}k "
          f"and tank healers healed them {row['healed'] // 1000}k; {row['held']} of {row['healers']} tank "
          f"healer(s) held the stack walk to heal")


def reaper_takers(trace: Trace) -> list[dict]:
    tanks = tank_guids(trace)
    taunts = sorted((start, guid) for guid, spans in spans_of(trace, "lk.taunt").items() if guid in tanks
                    for value, start, _ in spans if rule_of(value) == "reaper")
    health: dict[int, list[tuple[int, float]]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in tanks and len(row) > SNAP_HEALTH:
                health.setdefault(row[0], []).append((rec["t"], row[SNAP_HEALTH]))
    healers = {guid: [(start, stop) for value, start, stop in spans if value == "1"]
               for guid, spans in spans_of(trace, "lk.healer").items()}
    heals = [(rec["t"], rec.get("d"), max(0, rec.get("a", 0) - rec.get("oh", 0))) for rec in trace.of("heal")
             if rec.get("d") in tanks and any(start <= rec["t"] < stop for start, stop in healers.get(rec.get("s"), []))]
    buttons = casts_named(trace, TANK_BUTTONS)
    dropped = falls(trace)
    deaths = [(death["t"], death["g"]) for death in combat_deaths(trace)
              if (death["g"], death["t"]) not in dropped]
    rows = []
    for reaper in reaper_rows(trace):
        when = reaper["t"]
        taunt, taker = next(((start, guid) for start, guid in taunts if guid != reaper["victim"]
                             and when - TAKER_TAUNT_LEAD_MS <= start <= when + REAPER_SWAP_MS), (None, None))
        if taker is None:
            continue
        samples = health.get(taker, [])
        index = bisect.bisect_right(samples, (taunt, math.inf)) - 1
        rows.append({
            "t": when, "taker": taker, "taunt": taunt,
            "pct": samples[index][1] if index >= 0 else None,
            "button": next((name for stamp, guid, name in buttons if guid == taker
                            and taunt - WINDOW_LEAD_MS <= stamp <= taunt + TAKER_BUTTON_TAIL_MS), None),
            "died": next((stamp - when for stamp, guid in deaths
                          if guid == taker and taunt <= stamp <= taunt + TAKER_DEATH_MS), None),
            "healed": sum(amount for stamp, target, amount in heals
                          if target == taker and when - TAKER_HEAL_LEAD_MS <= stamp <= when),
        })
    return rows


def show_reaper_takers(trace: Trace) -> None:
    rows = reaper_takers(trace)
    if not rows:
        return
    print("  Soul Reaper takeovers: the taker's health at its reaper taunt, its button, its death within "
          f"{TAKER_DEATH_MS // 1000} s, tank healers' healing on it in the {TAKER_HEAL_LEAD_MS // 1000} s before")
    for row in rows:
        pct = "?" if row["pct"] is None else f"{row['pct']:.0f}%"
        died = "" if row["died"] is None else f", died at +{row['died'] / 1000:.1f} s"
        print(f"    {clock(row['taunt'])}  {trace.name(row['taker']):<10} {pct:>4}  {row['button'] or 'no button'}"
              f"{died}; healed {row['healed'] // 1000}k")


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    roles = spans_of(trace, "lk.tank")
    if roles:
        print("  lk.tank per tank: its role, from when")
        for guid in sorted(roles, key=trace.name):
            held = ", ".join(f"{TANK_ROLES.get(value, value)} {clock(start)}" for value, start, _ in roles[guid])
            print(f"    {icc.who(trace, guid)}  {held}")
    else:
        print("  lk.tank never written")
    casts, near = area_taunts(trace)
    print(f"  phase one holder swaps to the free tank: {holder_swaps(trace)}")
    print(f"  Challenging Shout and Roar: {casts} cast(s), {near} with him within {AREA_TAUNT_YD:.1f} yd")
    show_duty(trace, "lk.taunt", "taunts by rule, the units taunted")
    show_brakes(trace, "lk.brake")
    show_buttons(trace, "lk.defensive", "lk.humancall")
    show_reaper_lead(trace)
    show_external_targets(trace)
    time = beacon_time(trace)
    print("  Beacon of Light time by its target's lk.tank role: " +
          (", ".join(f"{role} {clock(ms)}" for role, ms in time.most_common()) or "none"))
    flips = holder_flips(trace)
    if flips:
        print("  phase two holder flips: the Raging Spirits on the new holder, how long until each left it or died")
    for row in flips:
        lags = ", ".join("never" if lag is None else f"{lag / 1000:.1f} s" for lag in row["lags"]) or "none"
        print(f"    {clock(row['t'])}  {icc.who(trace, row['holder'])}  {lags}")
    show_phase_two_pickup(trace)
    show_reaper_takers(trace)


def side_steps(trace: Trace) -> list[tuple[str, int]]:
    """`(side, from)` per lk.side value, the unset `0` left out."""
    return [(value, start) for value, start, _ in latch_spans(trace, "lk.side") if not off(value)]


def show_stands(trace: Trace) -> None:
    if refuse(trace, "STANDS"):
        return
    for key, what in (("lk.stand", "phase one and winter stands"),
                      ("lk.stack", "phase two, three and Frostmourne stacks")):
        rows = spans_of(trace, key)
        if not rows:
            print(f"  {key} never written")
            continue
        print(f"  {key} per bot: the {what} held in order (moves between two)")
        for guid in sorted(rows, key=trace.name):
            held, moves = held_values(rows[guid])
            print(f"    {icc.who(trace, guid)}  {joined(held, '/')} (moved {moves})")
    sides = " -> ".join(f"{SIDES.get(side, side)} {clock(start)}" for side, start in side_steps(trace))
    print(f"  lk.side, the phase three side: {sides or 'never set'}")


def show_plague(trace: Trace) -> None:
    if refuse(trace, "PLAGUE"):
        return
    carriers = {guid: episodes(spans) for guid, spans in spans_of(trace, "lk.plague").items()}
    carriers = {guid: runs for guid, runs in carriers.items() if runs}
    if carriers:
        print("  lk.plague per carrier: each plague's steps")
        for guid in sorted(carriers, key=trace.name):
            steps = [" -> ".join(described(trace, value) for value in run) for run in carriers[guid]]
            print(f"    {icc.who(trace, guid)}  {joined(steps, '; ')}")
    else:
        print("  lk.plague noted no carrier")
    show_duty(trace, "lk.cure", "cures by rule, the carriers", creature=False)
    ticks = hits(trace, NECROTIC_PLAGUE + PLAGUE_JUMPED)
    print(f"  Necrotic Plague ticks taken: {icc.ranked(trace, ticks) or 'none'}")
    ends = plague_ends(trace)
    if ends:
        print("  phase one plague carries by end: " + ", ".join(f"{kind} {ends[kind]}" for kind in PLAGUE_ENDS))
    show_plague_misses(trace)


def show_adds(trace: Trace) -> None:
    if refuse(trace, "ADDS"):
        return
    enrages = cast_count(trace, ENRAGE)
    shots = cast_count(trace, TRANQUILIZING_SHOT, roster_only=True)
    frenzies = cast_count(trace, FRENZY)
    print(f"  Shambling Enrage {enrages} time(s), Tranquilizing Shot cast {shots} time(s), Frenzy {frenzies} time(s)")
    show_duty(trace, "lk.enrage", "Enrage calls, the Shamblings", ruled=False)
    show_duty(trace, "lk.stun", "stuns called on an Enrage cast, an unanswered Enrage or Frenzy, the units", ruled=False)
    show_open_reach(trace)
    show_hunter_cover(trace)


def hunter_guids(trace: Trace) -> list[int]:
    return sorted((guid for guid in roster_guids(trace) if class_of(trace, guid) == "hunter"), key=trace.name)


def open_reach_rows(trace: Trace) -> list[dict]:
    hunters = hunter_guids(trace)
    alive = alive_check(trace, set(hunters))
    rows = []
    for row in enrage_rows(trace):
        if row["outcome"] != "open":
            continue
        here = at(trace, row["unit"], row["t"])
        seen = []
        for guid in hunters:
            spot = at(trace, guid, row["t"])
            seen.append((guid, dist2(here, spot) if here and spot else None, alive(guid, row["t"])))
        rows.append({"t": row["t"], "out": math.hypot(here[0] - LK_CENTRE[0], here[1] - LK_CENTRE[1]) if here else None,
                     "hunters": seen})
    return rows


def out_of_reach(row: dict) -> bool:
    living = [distance for _, distance, alive in row["hunters"] if alive]
    return bool(living) and all(distance is not None and distance > TRANQ_REACH_YD for distance in living)


def show_open_reach(trace: Trace) -> None:
    rows = open_reach_rows(trace)
    if not rows:
        return
    far = sum(out_of_reach(row) for row in rows)
    print(f"  open Enrages: when, the Shambling's distance from C, each hunter's distance at the cast;"
          f" {far} of {len(rows)} with every living hunter past {TRANQ_REACH_YD:.0f} yd")
    for row in rows:
        out = f"{row['out']:.0f} yd from C" if row["out"] is not None else "unplaced"
        hunters = ", ".join(trace.name(guid) + (f" {distance:.0f} yd" if distance is not None else " ?")
                            + ("" if alive else " dead") for guid, distance, alive in row["hunters"])
        print(f"    {clock(row['t'])}  {out}; {hunters or 'no hunter'}")


def hunter_cover_rows(trace: Trace) -> dict[int, tuple[int, list[float]]]:
    out: dict[int, tuple[int, list[float]]] = {}
    for guid, spans in spans_of(trace, "lk.stand").items():
        count, distances = 0, []
        for value, start, stop in spans:
            words = value.split()
            if not words or words[0] != COVER_STAND:
                continue
            count += 1
            unit = unit_of(trace, words[1]) if len(words) > 1 else None
            for when in range(start, stop, COVER_SAMPLE_MS):
                mine, its = at(trace, guid, when), at(trace, unit, when) if unit else None
                if mine and its:
                    distances.append(dist2(mine, its))
        if count:
            out[guid] = (count, distances)
    return out


def show_hunter_cover(trace: Trace) -> None:
    rows = hunter_cover_rows(trace)
    if not rows:
        print("  lk.stand cover: no hunter covered a Shambling")
        return
    print(f"  lk.stand cover per hunter: covers, its distance to the Shambling each second while covering"
          f" (median, share within {COVER_REACH_YD:.0f} yd)")
    for guid in sorted(rows, key=trace.name):
        count, distances = rows[guid]
        spread = (f"median {median(distances):.0f} yd, "
                  f"{100 * sum(d <= COVER_REACH_YD for d in distances) / len(distances):.0f}% within"
                  if distances else "unplaced")
        print(f"    {icc.who(trace, guid)}  {count} cover(s), {spread}")


def victims_of(trace: Trace, entries: tuple[int, ...]) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) > SNAP_VICTIM and trace.entries.get(row[0]) in entries:
                out.setdefault(row[0], []).append((rec["t"], row[SNAP_VICTIM]))
    return out


def shambling_victims(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    return victims_of(trace, (SHAMBLING_HORROR,))


def shambling_ends(trace: Trace) -> dict[int, tuple[int, float]]:
    out: dict[int, tuple[int, float]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) > SNAP_HEALTH and trace.entries.get(row[0]) == SHAMBLING_HORROR:
                out[row[0]] = (rec["t"], row[SNAP_HEALTH])
    return out


def dps_pickers(trace: Trace, wanted: str) -> dict[int, tuple[set[int], int]]:
    out: dict[int, tuple[set[int], int]] = {}
    for rec in sorted(notes(trace, "lk.target"), key=lambda rec: rec["t"]):
        rule, _, word = str(rec.get("txt", "")).partition(" ")
        if rule != wanted or trace.role(rec.get("g", 0)) not in ("melee", "ranged"):
            continue
        unit = unit_of(trace, word)
        if unit is not None:
            out.setdefault(unit, (set(), rec["t"]))[0].add(rec.get("g", 0))
    return out


def shambling_pickers(trace: Trace) -> dict[int, tuple[set[int], int]]:
    out: dict[int, tuple[set[int], int]] = {}
    for rule in ("frenzy", FOCUS_STAND):
        for unit, (bots, since) in dps_pickers(trace, rule).items():
            known, first = out.get(unit, (set(), since))
            out[unit] = (known | bots, min(first, since))
    return out


def shambling_end(trace: Trace, unit: int, ends: dict[int, tuple[int, float]]) -> str:
    when, health = ends[unit]
    if when + SHAMBLING_GONE_MS < icc.pull_end(trace):
        return f"gone {clock(when)} at {health:.0f}%"
    return f"{health:.0f}% at the end"


def show_holds(trace: Trace, key: str, what: str) -> None:
    spans = spans_of(trace, key)
    runs = [stop - start for rows in spans.values() for value, start, stop in rows if value == "1"]
    if runs:
        held = sum(1 for rows in spans.values() if any(value == "1" for value, _, _ in rows))
        print(f"  {key}: {held} DPS {what} {len(runs)} time(s), {clock(sum(runs))} in all")
    else:
        print(f"  {key}: no DPS {what}")


def victim_kind(trace: Trace, victim: int) -> str:
    if victim not in roster_guids(trace):
        return "other"
    return "tank" if trace.role(victim) == "tank" else "non-tank"


def victim_label(trace: Trace, victim: int) -> str:
    kind = victim_kind(trace, victim)
    return f"{icc.who(trace, victim)} ({trace.role(victim) if kind != 'other' else 'not a member'})"


def add_casts(trace: Trace, entry: int) -> collections.Counter:
    roster = roster_guids(trace)
    return collections.Counter(
        (rec["s"], rec.get("sp")) for rec in trace.of("cast")
        if rec.get("s") in roster and trace.role(rec["s"]) != "tank"
        and trace.entries.get(rec.get("tgt")) == entry)


def show_add_casts(trace: Trace, entry: int, what: str, top: bool) -> None:
    casts = add_casts(trace, entry)
    by_role: collections.Counter = collections.Counter()
    for (caster, _), count in casts.items():
        by_role[trace.role(caster)] += count
    print(f"  non-tank casts on {what}: {counted(by_role)}")
    if not top or not casts:
        return
    most = sorted(casts.items(), key=lambda item: (-item[1], trace.name(item[0][0]), item[0][1] or 0))
    print("    most: " + ", ".join(f"{trace.name(caster)} {trace.spells.get(spell, spell)} {count}"
                                   for (caster, spell), count in most[:ADD_CAST_LIMIT]))


def show_shamblings(trace: Trace) -> None:
    if refuse(trace, "SHAMBLINGS"):
        return
    rows = shambling_victims(trace)
    ends = shambling_ends(trace)
    pickers = shambling_pickers(trace)
    if rows:
        print("  each Shambling: its first victim, time on tanks / non-tanks / others, victim changes;"
              " then the DPS bots that picked it, and its end")
    else:
        print("  no Shambling in the snapshots")
    emerges: list[tuple[int, int]] = []
    for unit, samples in sorted(rows.items(), key=lambda item: item[1][0][0]):
        held: collections.Counter = collections.Counter()
        first = emerged = changes = last = 0
        for (when, victim), (after, _) in zip(samples, samples[1:] + [samples[-1]]):
            if not victim:
                continue
            if not first:
                first = victim
                emerged = when
            changes += bool(last) and victim != last
            last = victim
            held[victim_kind(trace, victim)] += after - when
        name = f"{trace.name(unit)} {unit & COUNTER_MASK}"
        if not first:
            print(f"    {name}  never had a victim")
            continue
        spent = " / ".join(clock(held[kind]) for kind in ("tank", "non-tank", "other"))
        print(f"    {clock(emerged)}  {name}  first {victim_label(trace, first)}; {spent}; {changes} change(s)")
        bots, since = pickers.get(unit, (set(), 0))
        picked = f"{len(bots)} DPS from {clock(since)}" if bots else "no DPS"
        print(f"      {picked}; {shambling_end(trace, unit, ends)}")
        emerges.append((emerged, unit))
    emerges.sort()
    if len(emerges) > 1:
        overlaps = sum(any(ends[unit][0] >= after for _, unit in emerges[:index])
                       for index, (after, _) in enumerate(emerges) if index)
        print(f"  emerges with an earlier Shambling still alive: {overlaps} of {len(emerges) - 1}")
    show_holds(trace, "lk.addbrake", "braked on a Shambling")
    show_add_casts(trace, SHAMBLING_HORROR, "Shamblings", True)
    show_add_casts(trace, DRUDGE_GHOUL, "ghouls", False)


def facing_at(facings: list[tuple], when: int) -> tuple | None:
    index = bisect.bisect_right([sample[0] for sample in facings], when)
    return facings[index - 1] if index else None


def line_turn(sample: tuple | None, start: tuple[float, float], end: tuple[float, float]) -> float | None:
    if not sample or len(sample) < 4 or sample[3] is None:
        return None
    if math.hypot(end[0] - start[0], end[1] - start[1]) < OUTWARD_MIN_YD:
        return None
    line = math.atan2(end[1] - start[1], end[0] - start[0])
    return abs(math.degrees((sample[3] - line + math.pi) % (2 * math.pi) - math.pi))


def camp_middle(trace: Trace, when: int, standers: set[int], alive) -> tuple[float, float] | None:
    spots = [spot for spot in (at(trace, guid, when) for guid in standers if alive(guid, when)) if spot]
    if not spots:
        return None
    return statistics.median(spot[0] for spot in spots), statistics.median(spot[1] for spot in spots)


def shockwave_rows(trace: Trace) -> list[dict]:
    victims = shambling_victims(trace)
    hits_of: dict[int, list[dict]] = {}
    for rec in trace.of("dmg"):
        if rec.get("sp") in SHOCKWAVE:
            hits_of.setdefault(rec.get("s"), []).append(rec)
    deaths: dict[int, list[int]] = {}
    for rec in trace.of("death"):
        deaths.setdefault(rec.get("g"), []).append(rec["t"])
    tanks = spans_of(trace, "lk.tank")
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in SHOCKWAVE]
    facings = track(trace, {rec["s"] for rec in casts}, cols=("t", "x", "y", "o"))
    him = his_guid(trace)
    standers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("ranged", "heal")}
    alive = alive_check(trace, standers)

    rows = []
    for rec in casts:
        unit = rec["s"]
        land = rec["t"] + (rec.get("ct") or SHOCKWAVE_CAST_MS)
        victim = next((guid for when, guid in reversed(victims.get(unit, [])) if when <= land), 0)
        here, there = at(trace, unit, land), at(trace, victim, land) if victim else None
        camps = [at(trace, him, land) if him else None, camp_middle(trace, land, standers, alive)]
        duty = next((value for value, start, stop in tanks.get(victim, []) if start <= land < stop), None)
        facing = facing_at(facings.get(unit, []), land)
        turns = [line_turn(facing, facing[1:3], camp) for camp in camps if facing and camp]
        row = {"cast": rec["t"], "unit": unit, "victim": victim,
               "apart": dist2(here, there) if here and there else None, "inside": 0, "cone": 0, "near": 0,
               "died": 0, "duty": TANK_ROLES.get(duty, "non-tank") if victim in roster_guids(trace) else "other",
               "turn": min((turn for turn in turns if turn is not None), default=None)}
        for hit in hits_of.get(unit, []):
            if not rec["t"] <= hit["t"] <= land + SHOCKWAVE_HIT_MS or hit.get("d") == victim:
                continue
            spot = at(trace, hit["d"], hit["t"])
            apart = dist2(here, spot) if here and spot else None
            row["inside" if apart is not None and apart < CONE_BOUNDARY else "cone"] += 1
            row["near"] += apart is not None and CONE_BOUNDARY <= apart < NEAR_CONE_YD
            row["died"] += any(0 <= died - hit["t"] <= DEATH_AFTER_HIT_MS for died in deaths.get(hit["d"], []))
        rows.append(row)
    return rows


def his_health(trace: Trace) -> tuple[list[int], list[float]]:
    rows = [(when, row[SNAP_HEALTH]) for when, row in samples_of(trace, THE_LICH_KING) if len(row) > SNAP_HEALTH]
    return [when for when, _ in rows], [pct for _, pct in rows]


def health_at(health: tuple[list[int], list[float]], when: int) -> str:
    stamps, pcts = health
    if not stamps:
        return "?"
    return f"{pcts[max(bisect.bisect_right(stamps, when) - 1, 0)]:.1f}%"


def winter_shamblings(trace: Trace, first: int) -> set[int]:
    return {row[0] for when, row in samples_of(trace, SHAMBLING_HORROR)
            if when >= first + SHAMBLING_GONE_MS and len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0}


def first_winter(trace: Trace) -> int | None:
    return next((start for value, start, _ in icc.phase_steps(trace) if value == "winter1"), None)


def leftover_rows(trace: Trace, first: int) -> list[dict]:
    """Per Shambling alive into the first winter: `unit`, `seen` (its first snapshot), `tank` and `other` (its
    first-winter snapshots with a `lk.tank` 1 or 2 victim and with any other), `later` (a living snapshot in
    phase two, the second winter or phase three)."""
    steps = icc.phase_steps(trace)
    roles = spans_of(trace, "lk.tank")
    shamblings = samples_of(trace, SHAMBLING_HORROR)
    seen: dict[int, int] = {}
    for when, row in shamblings:
        seen.setdefault(row[0], when)
    rows = {unit: {"unit": unit, "seen": seen[unit], "tank": 0, "other": 0, "later": False}
            for unit in winter_shamblings(trace, first)}
    for when, row in shamblings:
        entry = rows.get(row[0])
        if entry is None or len(row) <= SNAP_HEALTH or row[SNAP_HEALTH] <= 0:
            continue
        phase = phase_at(steps, when)
        if phase == "winter1" and len(row) > SNAP_VICTIM and row[SNAP_VICTIM]:
            entry["tank" if role_at(roles, row[SNAP_VICTIM], when) in ("holder", "free") else "other"] += 1
        elif phase in LATER_PHASES:
            entry["later"] = True
    return sorted(rows.values(), key=lambda row: row["seen"])


def show_leftovers(trace: Trace) -> None:
    if refuse(trace, "LEFTOVERS"):
        return
    first = first_winter(trace)
    if first is None:
        print("  first winter not reached")
        return
    health = his_health(trace)
    rows = leftover_rows(trace, first)
    print(f"  first winter at {clock(first)}: {len(rows)} Shambling(s) alive into it; each: first seen, him then,"
          f" its first-winter snapshots on a tank and on anyone else, alive into phase two")
    for row in rows:
        print(f"    {trace.name(row['unit'])} {row['unit'] & COUNTER_MASK} first seen {clock(row['seen'])}, him at"
              f" {health_at(health, row['seen'])}; on a tank {row['tank']}, else {row['other']};"
              f" {'alive' if row['later'] else 'not seen'} in phase two")


def show_shockwave(trace: Trace) -> None:
    if refuse(trace, "SHOCKWAVE"):
        return
    rows = shockwave_rows(trace)
    if not rows:
        print("  no Shockwave cast")
    else:
        print("  each Shockwave past its victim: the victim and its distance, others hit inside the 2 yd boundary"
              " and in the cone, deaths")
    for row in rows:
        if not row["inside"] + row["cone"]:
            continue
        victim = victim_label(trace, row["victim"]) if row["victim"] else "no victim"
        apart = f" {row['apart']:.1f} yd off" if row["apart"] is not None else ""
        print(f"    {clock(row['cast'])}  {trace.name(row['unit'])} {row['unit'] & COUNTER_MASK} on {victim}{apart};"
              f" {row['inside']} inside, {row['cone']} in the cone, {row['died']} died")
    clean = sum(1 for row in rows if not row["inside"] + row["cone"])
    if clean:
        print(f"    {clean} more hit only its victim")
    show_shockwave_duties(rows)
    boundary = spans_of(trace, "lk.boundary")
    counts = {rule: {bot: sum(1 for value, _, _ in spans if rule_of(value) == rule) for bot, spans in boundary.items()}
              for rule in ("step", "cone")}
    steppers = {bot for rule in counts.values() for bot, count in rule.items() if count}
    if steppers:
        print(f"  lk.boundary: {len(steppers)} melee DPS stepped out of a Shambling's boundary"
              f" {sum(counts['step'].values())} time(s), out of its cone {sum(counts['cone'].values())} time(s)")
    else:
        print("  lk.boundary: no melee DPS stepped out of a Shambling's boundary or cone")
    fronts = {bot: sum(1 for value, _, _ in spans if value == "front") for bot, spans in boundary.items()}
    if any(fronts.values()):
        print(f"  lk.boundary front: {sum(1 for count in fronts.values() if count)} melee DPS stepped from in front"
              f" of him to behind him {sum(fronts.values())} time(s)")
    sights = {bot: sum(1 for value, _, _ in spans if value == "sight") for bot, spans in boundary.items()}
    if any(sights.values()):
        print(f"  lk.boundary sight: {sum(1 for count in sights.values() if count)} melee DPS walked out from behind"
              f" an ice shard {sum(sights.values())} time(s)")
    fetches = sum(1 for spans in spans_of(trace, "lk.stand").values() for value, _, _ in spans if value == FETCH_NOTE)
    print(f"  lk.stand {FETCH_NOTE} walks: {fetches}")
    turned, quick = face_turns(trace)
    print(f"  the free tank's turns between {' and '.join(sorted(FACE_NOTES))}: {turned},"
          f" {quick} within {FACE_TURN_MS // 1000} s of the last")
    issued, refused = free_stand_moves(trace)
    print(f"  the free tank's stand moves: {issued} issued, {refused} refused while its last one ran")


def face_turns(trace: Trace) -> tuple[int, int]:
    """The free tank's phase one turns between its two stands by the inner place, and those within FACE_TURN_MS
    of its last one."""
    tanks = spans_of(trace, "lk.tank")
    turned = quick = 0
    for bot, spans in spans_of(trace, "lk.stand").items():
        last = None
        for (before, _, _), (value, when, _) in zip(spans, spans[1:]):
            if {before, value} != FACE_NOTES or role_at(tanks, bot, when) != "free":
                continue
            turned += 1
            quick += last is not None and when - last <= FACE_TURN_MS
            last = when
    return turned, quick


def free_stand_moves(trace: Trace) -> tuple[int, int]:
    tanks = spans_of(trace, "lk.tank")
    issued = refused = 0
    for rec in trace.of("move"):
        if rec.get("by") != STAND_WALK or role_at(tanks, rec.get("g"), rec["t"]) != "free":
            continue
        issued += bool(rec.get("ok"))
        refused += not rec.get("ok") and rec.get("r") == MOVE_WAITING
    return issued, refused


def show_shockwave_duties(rows: list[dict]) -> None:
    if not rows:
        return
    parts = []
    for duty in ("free", "holder", "ghouls", "off", "non-tank", "other"):
        casts = [row for row in rows if row["duty"] == duty]
        if not casts:
            continue
        inside = sum(row["inside"] for row in casts)
        near = sum(row["near"] for row in casts)
        far = sum(row["cone"] for row in casts) - near
        hit = inside + near + far
        parts.append(f"{duty} {len(casts)} cast(s), {hit} hit" +
                     (f" ({inside} inside, {near} in it within {NEAR_CONE_YD:.0f} yd, {far} past)" if hit else ""))
    print("  hits past the victim by its victim's lk.tank duty: " + "; ".join(parts))
    turns = [row["turn"] for row in rows if row["duty"] == "free" and row["turn"] is not None]
    if turns:
        low, high = CONE_TURNS
        print(f"  the free tank's casts by how far the cone points off the nearer camp in degrees: up to {low}"
              f" {sum(1 for turn in turns if turn <= low)}, {low}-{high} {sum(1 for turn in turns if low < turn <= high)},"
              f" past {high} {sum(1 for turn in turns if turn > high)}")
    if any(row["duty"] == "free" for row in rows):
        far = [row for row in rows
               if row["duty"] == "free" and row["apart"] is not None and row["apart"] > FETCH_FROM_YD]
        print(f"  free tank casts over {FETCH_FROM_YD:.0f} yd off it: {len(far)},"
              f" {sum(row['inside'] + row['cone'] for row in far)} hit past it, {sum(row['died'] for row in far)} died")


def redirect_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    aimed: dict[int, int] = {}
    rows = []
    for rec in sorted(trace.of("cast", "aura"), key=lambda rec: rec["t"]):
        spell = rec.get("sp")
        if rec.get("e") == "cast":
            if spell == MISDIRECTION and rec.get("s") in roster:
                aimed[rec["s"]] = rec.get("tgt")
            continue
        if spell not in REDIRECT_PROCS or rec.get("r"):
            continue
        name, lasts = REDIRECT_PROCS[spell]
        if name == "Misdirection":
            caster, recipient = rec.get("d"), aimed.get(rec.get("d"))
        else:
            caster, recipient = rec.get("s"), rec.get("d")
        if caster not in roster or recipient not in roster:
            continue
        duration = rec.get("dur") or 0
        rows.append({"start": rec["t"], "stop": rec["t"] + (duration if duration > 0 else lasts), "spell": name,
                     "caster": caster, "recipient": recipient})
    return rows


def redirect_turns(trace: Trace, windows: list[dict]) -> list[dict]:
    roster = roster_guids(trace)
    last: dict[int, int] = {}
    turns = []
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) <= SNAP_VICTIM or trace.entries.get(row[0]) not in TURNERS or not row[SNAP_VICTIM]:
                continue
            unit, victim = row[0], row[SNAP_VICTIM]
            before, last[unit] = last.get(unit), victim
            if not before or victim == before or victim not in roster:
                continue
            window = next((window for window in windows if window["recipient"] == victim
                           and window["start"] - REDIRECT_LEAD_MS <= rec["t"] <= window["stop"] + REDIRECT_TAIL_MS),
                          None)
            if window:
                turns.append({"t": rec["t"], "unit": unit, "victim": victim, "window": window})
    return turns


def show_redirects(trace: Trace) -> None:
    if refuse(trace, "REDIRECTS"):
        return
    windows = redirect_rows(trace)
    if not windows:
        print("  no Misdirection or Tricks of the Trade window")
        return
    tanks = spans_of(trace, "lk.tank")

    def recipient(guid: int, when: int) -> str:
        held = any(value == "1" and start <= when < stop for value, start, stop in tanks.get(guid, []))
        return "holder" if held else trace.role(guid)

    by_spell: dict[str, collections.Counter] = {}
    for window in windows:
        by_spell.setdefault(window["spell"], collections.Counter())[recipient(window["recipient"],
                                                                                window["start"])] += 1
    print("  windows by recipient: " + "; ".join(f"{spell} {counted(counts)}"
                                                 for spell, counts in sorted(by_spell.items())))
    turns = redirect_turns(trace, windows)
    if not turns:
        print("  no turn of him, a Shambling or a Raging Spirit onto a window's recipient")
        return
    print("  turns of him, a Shambling or a Raging Spirit onto a window's recipient:")
    for turn in turns[:LIST_LIMIT]:
        unit, window = turn["unit"], turn["window"]
        name = trace.name(unit) + ("" if trace.entries.get(unit) == THE_LICH_KING else f" {unit & COUNTER_MASK}")
        print(f"    {clock(turn['t'])}  {name} onto {icc.who(trace, turn['victim'])}"
              f" ({recipient(turn['victim'], window['start'])}), {trace.name(window['caster'])}'s {window['spell']}")
    if len(turns) > LIST_LIMIT:
        print(f"    {len(turns) - LIST_LIMIT} more")


def infest_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    rows = [{"cast": rec["t"], "land": rec["t"] + (rec.get("ct") or INFEST_CAST_MS), "hit": 0, "shielded": 0,
             "warded": 0, "cleared": [], "died": 0, "dead": [], "held": 0, "mana": []}
            for rec in trace.of("cast") if rec.get("sp") in INFEST]
    if not rows:
        return rows

    dropped = falls(trace)
    deaths: dict[int, list[int]] = {}
    for rec in trace.of("death"):
        deaths.setdefault(rec.get("g"), []).append(rec["t"])
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    mana: dict[int, float] = {}
    shields: set[int] = set()
    wards: set[int] = set()
    absorbed: dict[int, int] = {}
    pending = iter(rows)
    waiting = next(pending, None)
    landings = iter(rows)
    landing = next(landings, None)
    infested: dict[int, tuple[int, dict]] = {}
    for rec in trace.records:
        while waiting and rec.get("t", 0) > waiting["cast"]:
            waiting["mana"] = sorted(mana.values())
            waiting = next(pending, None)
        while landing and rec.get("t", 0) > landing["land"]:
            landing["warded"] = len(wards)
            landing = next(landings, None)
        event = rec.get("e")
        if event == "snap":
            for unit in rec.get("u", []):
                if unit[0] in healers and len(unit) > SNAP_MANA:
                    if unit[SNAP_HEALTH] > 0:
                        mana[unit[0]] = unit[SNAP_MANA]
                    else:
                        mana.pop(unit[0], None)
        elif event in ("aura", "abs") and rec.get("sp") in POWER_WORD_SHIELD and rec.get("d") in roster:
            if event == "abs":
                absorbed[rec["d"]] = rec["t"]
            elif rec.get("r"):
                shields.discard(rec["d"])
            else:
                shields.add(rec["d"])
        elif event == "aura" and rec.get("sp") in INFEST_WARDS and rec.get("d") in roster:
            if rec.get("r"):
                wards.discard(rec["d"])
            else:
                wards.add(rec["d"])
        elif event == "aura" and rec.get("sp") in INFEST and rec.get("d") in roster:
            guid = rec["d"]
            if not rec.get("r"):
                owner = next((row for row in reversed(rows)
                              if row["land"] - INFEST_LAND_MS <= rec["t"] <= row["land"] + INFEST_LAND_MS), None)
                if owner and guid not in infested:
                    infested[guid] = (rec["t"], owner)
                    owner["hit"] += 1
                    if guid in shields or rec["t"] - absorbed.get(guid, -SHIELD_HIT_MS - 1) <= SHIELD_HIT_MS:
                        owner["shielded"] += 1
            elif guid in infested:
                start, owner = infested.pop(guid)
                died = next((when for when in deaths.get(guid, [])
                             if abs(when - rec["t"]) <= STRIP_AT_DEATH_MS), None)
                if died is None:
                    owner["cleared"].append(rec["t"] - start)
                elif (guid, died) not in dropped:
                    owner["dead"].append(guid)
        elif event == "death" and rec.get("g") in infested:
            owner = infested.pop(rec["g"])[1]
            if (rec["g"], rec["t"]) not in dropped:
                owner["dead"].append(rec["g"])
    while waiting:
        waiting["mana"] = sorted(mana.values())
        waiting = next(pending, None)
    while landing:
        landing["warded"] = len(wards)
        landing = next(landings, None)
    for _, owner in infested.values():
        owner["held"] += 1
    for row in rows:
        row["died"] = len(row["dead"])
    return rows


def show_infest(trace: Trace) -> None:
    if refuse(trace, "INFEST"):
        return
    rows = infest_rows(trace)
    if not rows:
        print("  no Infest cast")
        return
    print("  each Infest that killed or was held at the end: when it landed, members hit and shielded at the hit,"
          " members warded at the landing, cleared past 90% (median and longest hold), died with it on, healer mana"
          " at the cast")

    def hold(cleared: list[int]) -> str:
        cleared = sorted(cleared)
        return f" ({cleared[len(cleared) // 2] / 1000:.1f} s, {cleared[-1] / 1000:.1f} s)" if cleared else ""

    def spread(mana: list[float]) -> str:
        return f"{min(mana):.0f}-{max(mana):.0f}%" if mana else "-"

    clean = []
    for row in rows:
        if not row["hit"]:
            continue
        if not row["died"] and not row["held"]:
            clean.append(row)
            continue
        still = f", {row['held']} held it at the end" if row["held"] else ""
        print(f"    {clock(row['land'])}  {row['hit']} hit, {row['shielded']} shielded, {row['warded']} warded,"
              f" {len(row['cleared'])} cleared{hold(row['cleared'])}, {row['died']} died with it{still};"
              f" healer mana {spread(row['mana'])}")
    if clean:
        cleared = [held for row in clean for held in row["cleared"]]
        mana = [pct for row in clean for pct in row["mana"]]
        shielded = sum(row["shielded"] for row in clean)
        warded = sum(row["warded"] for row in clean)
        print(f"    {len(clean)} more everyone cleared{hold(cleared)}, {shielded} shielded, {warded} warded;"
              f" healer mana {spread(mana)}")
    show_shield_windows(trace)


def show_shield_windows(trace: Trace) -> None:
    spans = latch_spans(trace, "lk.infest", icc.pull_end(trace))
    roster = roster_guids(trace)
    harvest = "heroic Harvest Souls" if heroic(trace) else "Harvest Soul"
    for wanted, what in (("1", "Infest"), ("2", harvest), ("3", "landing of the Vile Spirits")):
        windows = [(start, stop) for value, start, stop in spans if value == wanted]
        if not windows:
            if wanted == "1":
                print(f"  lk.infest, the shield window before each {what}: never")
            continue
        casts = sum(1 for rec in trace.of("cast")
                    if rec.get("sp") in POWER_WORD_SHIELD and rec.get("s") in roster and rec.get("tgt") in roster
                    and any(start <= rec["t"] < stop for start, stop in windows))
        print(f"  lk.infest {wanted}, the shield window before each {what}: {len(windows)} window(s),"
              f" {casts} Power Word: Shield cast(s) on members inside")


def show_traps(trace: Trace) -> None:
    if refuse(trace, "TRAPS"):
        return
    if not heroic(trace) and "lk.trap" not in emitted_keys(trace):
        print("  Shadow Traps are heroic only")
        return
    show_duty(trace, "lk.trap", "dodges, walks on for a step, reach walks and holds, the traps")
    returns = trap_returns(trace)
    print(f"  fresh dodges by the last walk in the {TRAP_RETURN_MS / 1000:.1f} s before: "
          + (", ".join(f"{by} {count}" for by, count in returns.most_common()) or "none"))
    print(f"  Shadow Trap hits: {icc.ranked(trace, hits(trace, SHADOW_TRAP)) or 'none'}")


def trap_returns(trace: Trace) -> collections.Counter:
    """Per lk.trap `dodge` that follows a value other than a dodge: the `by` of the bot's last accepted move in the
    TRAP_RETURN_MS before it, the dodge walk itself left out, `none` with no such move. A walk that keeps
    leading bots back into a trap's reach shows here."""
    moves: dict[int, list[tuple[int, str]]] = {}
    for rec in trace.of("move"):
        if rec.get("ok") and TRAP_DODGE_WALK not in str(rec.get("by", "")):
            moves.setdefault(rec.get("g"), []).append((rec["t"], str(rec.get("by", "?"))))
    out: collections.Counter = collections.Counter()
    last: dict[int, str] = {}
    for rec in sorted(notes(trace, "lk.trap"), key=lambda rec: rec["t"]):
        guid = rec.get("g")
        value = str(rec.get("txt", ""))
        before = last.get(guid)
        last[guid] = value
        if rule_of(value) != "dodge" or before is None or rule_of(before) == "dodge":
            continue
        walks = [(when, by) for when, by in moves.get(guid, []) if rec["t"] - TRAP_RETURN_MS <= when < rec["t"]]
        out[max(walks)[1] if walks else "none"] += 1
    return out


def winter_rows(trace: Trace) -> list[dict]:
    """Per winter in lk.phase: `phase`, `start`, `stop`, the lk.target spans started on a `sphere` and on
    a `spirit` per bot, `silence` as (dispeller, members) from lk.silence, `guard`, the bots whose
    lk.stand took `winter guard`, and `quake` as (from, bot) per bot whose lk.stand took `quake`."""
    targets = spans_of(trace, "lk.target")
    stands = spans_of(trace, "lk.stand")
    rows = []
    for phase, start, stop in icc.phase_steps(trace):
        if phase not in WINTERS:
            continue
        picks = {ICE_SPHERE: collections.Counter(), RAGING_SPIRIT: collections.Counter()}
        for guid, spans in targets.items():
            for value, at, _ in spans:
                if not start <= at < stop or off(value):
                    continue
                entries = {trace.entries.get(unit_of(trace, word)) for word in value.split()[1:]}
                for entry in entries & set(picks):
                    picks[entry][guid] += 1
        silence = []
        for guid, values in notes_inside(trace, "lk.silence", start, stop).items():
            members = [unit_of(trace, word, creature=False) for value in values for word in value.split()]
            silence.append((guid, [unit for unit in members if unit is not None]))
        quake = []
        guard = []
        for guid, spans in stands.items():
            inside = [value for value, at, _ in spans if start <= at < stop]
            at = next((at for value, at, _ in spans if start <= at < stop and rule_of(value) == "quake"), None)
            if at is not None:
                quake.append((at, guid))
            if any(value.startswith("winter guard") for value in inside):
                guard.append(guid)
        rows.append({"phase": phase, "start": start, "stop": stop, "sphere": picks[ICE_SPHERE],
                     "spirit": picks[RAGING_SPIRIT], "silence": sorted(silence, key=lambda pair: trace.name(pair[0])),
                     "guard": sorted(guard, key=trace.name),
                     "quake": sorted(quake, key=lambda pair: (pair[0], trace.name(pair[1])))})
    return rows


def strip_casts(trace: Trace) -> list[tuple[int, int]]:
    """`(t, members hit)` per Pain and Suffering. Its ticks share the hit's id, so only their size tells them apart."""
    least = STRIP_HIT_MIN if trace.header.get("diff") else STRIP_HIT_MIN_TEN_NORMAL
    roster = roster_guids(trace)
    casts: list[tuple[int, set[int]]] = []
    for rec in trace.of("dmg"):
        if (rec.get("sp") not in PAIN_AND_SUFFERING or rec.get("d") not in roster
                or rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0) < least):
            continue
        if not casts or rec["t"] - casts[-1][0] > STRIP_CAST_MS:
            casts.append((rec["t"], set()))
        casts[-1][1].add(rec["d"])
    return [(when, len(hit)) for when, hit in casts]


def free_tank_on(trace: Trace, when: int) -> str:
    """What `lk.target` had the free tank on, `dead` without a living one."""
    roles = spans_of(trace, "lk.tank")
    free = next((guid for guid in roles if (held := span_at(roles[guid], when)) and held[0] == "2"), None)
    if free is None or not alive_check(trace, {free})(free, when):
        return "dead"
    held = span_at(spans_of(trace, "lk.target").get(free, []), when)
    unit = unit_of(trace, held[0].split()[1]) if held and " " in held[0] else None
    return FREE_ON.get(trace.entries.get(unit), "nothing")


def sphere_ends(trace: Trace) -> list[tuple[int, bool, float | None, int]]:
    """Per Ice Sphere `(born, burst, how far off its target in its last snapshot, when that was)`."""
    burst = {rec.get("s") for rec in trace.of("dmg") if rec.get("sp") in ICE_BURST}
    born: dict[int, int] = {}
    last: dict[int, float | None] = {}
    seen: dict[int, int] = {}
    for rec in trace.of("snap"):
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > SNAP_HEALTH}
        for guid, row in rows.items():
            if trace.entries.get(guid) != ICE_SPHERE or row[SNAP_HEALTH] <= 0:
                continue
            target = rows.get(row[SNAP_VICTIM]) if len(row) > SNAP_VICTIM else None
            born.setdefault(guid, rec["t"])
            last[guid] = dist2(row[1:3], target[1:3]) if target else last.get(guid)
            seen[guid] = rec["t"]
    return [(when, guid in burst, last[guid], seen[guid]) for guid, when in born.items()]


def winter_tolls(trace: Trace) -> list[dict]:
    """What decision 410 is judged by, per winter: `strips` (members hit per Pain and Suffering), `strip` (its deaths),
    `shambling` (deaths to one by free_tank_on), `spirit`, `burst`, `puddle` and `all` (deaths), `run` (those within
    WINTER_RUN_MS of its start), `shriek` and `up` (the spirit deaths by Soul Shriek and those by raid_up), `side` (its `lk.winterdeg`), `burst_spheres` and `killed` (how
    far off its target each other sphere was in its last snapshot), `late` (the spheres seen past its Quake's cast, and
    those of them that burst)."""
    rows = []
    strips = None
    up = raid_up(trace)
    sides = sorted((at, value) for spans in spans_of(trace, "lk.winterdeg").values() for value, at, _ in spans)
    for phase, start, stop in icc.phase_steps(trace):
        if phase not in WINTERS:
            continue
        if strips is None:
            strips, spheres = strip_casts(trace), sphere_ends(trace)
        row = {"phase": phase, "strips": [hit for when, hit in strips if start <= when < stop], "strip": 0,
               "shambling": collections.Counter(), "spirit": 0, "shriek": 0, "up": 0, "burst": 0, "puddle": 0, "all": 0, "run": 0,
               "side": next((value for at, value in reversed(sides) if at < stop), None) if phase == "winter2" else None,
               "burst_spheres": sum(burst for born, burst, *_ in spheres if start <= born < stop),
               "killed": [gap for born, burst, gap, _ in spheres if start <= born < stop and not burst]}
        quake = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") == QUAKE and start <= rec["t"] <= stop), None)
        late = [burst for born, burst, _, end in spheres if quake is not None and start <= born < stop and end > quake]
        row["late"] = (len(late), sum(late))
        for death in combat_deaths(trace):
            if not start <= death["t"] < stop:
                continue
            killer = trace.entries.get(death.get("killer"))
            rewind = sorted(death.get("rewind") or [], key=lambda blow: blow[0])
            last = rewind[-1][2] if rewind and len(rewind[-1]) > 2 else None
            row["all"] += 1
            row["run"] += death["t"] <= start + WINTER_RUN_MS
            if killer == SHAMBLING_HORROR:
                row["shambling"][free_tank_on(trace, death["t"])] += 1
            elif killer == RAGING_SPIRIT:
                row["spirit"] += 1
                row["shriek"] += last in SOUL_SHRIEK
                row["up"] += up(death["t"])
            elif killer == DEFILE_UNIT or last in DEFILE:
                row["puddle"] += 1
            elif killer == ICE_SPHERE:
                row["burst"] += 1
            elif last in PAIN_AND_SUFFERING:
                row["strip"] += 1
        rows.append(row)
    return rows


def toll_text(rows: list[dict]) -> str:
    strips = [hit for row in rows for hit in row["strips"]]
    killed = [gap for row in rows for gap in row["killed"]]
    gaps = [gap for gap in killed if gap is not None]
    burst = sum(row["burst_spheres"] for row in rows)
    shambling = sum((row["shambling"] for row in rows), collections.Counter())
    free = ", ".join(f"{what} {count}" for what, count in shambling.most_common())
    return (f"his strip hit a median {statistics.median(strips) if strips else 0:.0f} over {len(strips)} cast(s), killed"
            f" {sum(row['strip'] for row in rows)}; Shamblings killed {sum(shambling.values())}"
            + (f" (free tank then: {free})" if free else "")
            + f", spirits {sum(row['spirit'] for row in rows)}, Ice Burst {sum(row['burst'] for row in rows)};"
            f" {burst} of {burst + len(killed)} sphere(s) burst"
            + (f", the others died a median {statistics.median(gaps):.0f} yd off their target" if gaps else ""))


def second_winter_text(rows: list[dict]) -> str:
    """Round 48's figures over the second winters' tolls."""
    sides = collections.Counter(row["side"] for row in rows if row["side"] is not None)
    told = ", ".join(f"{side} deg {count}" for side, count in sorted(sides.items(), key=lambda item: int(item[0])))
    late, late_burst = (sum(row["late"][index] for row in rows) for index in (0, 1))
    early = sum(row["burst_spheres"] + len(row["killed"]) for row in rows) - late
    return (f"second winter deaths {sum(row['all'] for row in rows) / len(rows):.1f} each, {sum(row['run'] for row in rows)} in its"
            f" first {WINTER_RUN_MS // 1000} s, a puddle's {sum(row['puddle'] for row in rows)}; Raging Spirits killed {sum(row['spirit'] for row in rows)},"
            f" {sum(row['up'] for row in rows)} with two thirds of the raid up, {sum(row['shriek'] for row in rows)} by"
            f" Soul Shriek; {sum(row['burst_spheres'] for row in rows) - late_burst} of {early} sphere(s) burst before the"
            f" Quake, {late_burst} of {late} after it; groups at {told or 'no lk.winterdeg'}")


WINTER_STORM = frozenset({68983, 73791, 73792, 73793})
STORM_FIRST_MS = 8000
STORM_KILLS_MS = 2000
STORM_LATE_TICKS = 3
AHEAD_PCT = 41.0


def storm_row(trace: Trace) -> dict | None:
    """The second winter's first seconds: `dead`, the deaths in its first STORM_FIRST_MS, `storm`, those with a tick of it
    in the STORM_KILLS_MS before, `late`, the members with STORM_LATE_TICKS ticks or more of it by then, and from his AHEAD_PCT to it `ms` and `rate`, the damage he lost a second for each
    damage dealer alive as it starts, None without a drop; None without that winter."""
    start = next((start for value, start, _ in icc.phase_steps(trace) if value == "winter2"), None)
    if start is None:
        return None
    ticks: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in WINTER_STORM and start <= rec["t"] <= start + STORM_FIRST_MS:
            ticks[rec.get("d")].append(rec["t"])
    dead = [rec for rec in combat_deaths(trace) if start <= rec["t"] <= start + STORM_FIRST_MS]
    alive = alive_check(trace, roster_guids(trace))
    dealers = sum(alive(guid, start) for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged"))
    him = next((row[0] for _, row in samples_of(trace, THE_LICH_KING)), None)
    band = [(when, pct) for when, pct in zip(*his_health(trace)) if when <= start and pct <= AHEAD_PCT]
    ms = start - band[0][0] if band else 0
    lost = (band[0][1] - band[-1][1]) / 100 * trace.maxhp.get(him, 0) if band else 0.0
    return {"dead": len(dead), "late": sum(len(hits) >= STORM_LATE_TICKS for hits in ticks.values()), "ms": ms, "rate": lost / ms * 1000 / dealers if lost > 0 and ms and dealers else None,
            "storm": sum(any(0 <= rec["t"] - at <= STORM_KILLS_MS for at in ticks[rec["g"]]) for rec in dead)}


def storm_text(rows: list[dict]) -> str:
    rates = [row["rate"] for row in rows if row["rate"]]
    return (f"second winter's first {STORM_FIRST_MS // 1000} s, {len(rows)} pull(s): {sum(row['dead'] for row in rows)} dead,"
            f" {sum(row['storm'] for row in rows)} in the storm, {sum(row['late'] for row in rows)} hit by it"
            f" {STORM_LATE_TICKS} times or more; from {AHEAD_PCT:.0f}% to it a"
            f" median {median([row['ms'] / 1000 for row in rows]):.1f} s, {median(rates) / 1000 if rates else 0:.1f}k a second"
            f" a damage dealer (10.5k before)")


def late_shrieks(trace: Trace) -> dict | None:
    """Soul Shrieks from the second Quake's cast to SHRIEK_AFTER_QUAKE_MS later: `casts`, `hit` and `died` past the
    victim, `opens` the same three to SHRIEK_AT_QUAKE_MS after it; None without that Quake."""
    winters = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "winter2"]
    quake = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") == QUAKE
                  and any(start <= rec["t"] <= stop for start, stop in winters)), None)
    if quake is None:
        return None
    every = shriek_rows(trace)
    rows = [row for row in every if quake <= row["cast"] <= quake + SHRIEK_AFTER_QUAKE_MS]
    opens = [row for row in every if -SHRIEK_QUAKE_LEAD_MS <= row["cast"] - quake <= SHRIEK_AT_QUAKE_MS]
    return {"casts": len(rows), "hit": sum(row["hit"] for row in rows), "died": sum(row["died"] for row in rows),
            "opens": [len(opens), sum(row["hit"] for row in opens), sum(row["died"] for row in opens)]}


def show_winters(trace: Trace) -> None:
    if refuse(trace, "WINTERS"):
        return
    rows = winter_rows(trace)
    if not rows:
        print(f"  no winter in {PHASE}")
        return
    print(f"  {len(rows)} winter(s): sphere guards, sphere and spirit picks per bot from lk.target, silence dispels, "
          "the Quake hold")
    for row, toll in zip(rows, winter_tolls(trace)):
        print(f"\n  {row['phase']}  {clock(row['start'])}  held {clock(row['stop'] - row['start'])}")
        print(f"    sphere guards  {', '.join(icc.who(trace, guid) for guid in row['guard']) or 'none'}")
        print(f"    sphere picks  {icc.ranked(trace, row['sphere']) or 'none'}")
        print(f"    spirit picks  {icc.ranked(trace, row['spirit']) or 'none'}")
        dispels = "; ".join(f"{icc.who(trace, guid)} on {unit_names(trace, members) or '-'}"
                            for guid, members in row["silence"])
        print(f"    silence dispels  {dispels or 'none'}")
        held = ", ".join(f"{icc.who(trace, guid)} {clock(at)}" for at, guid in row["quake"])
        print(f"    Quake hold  {held or 'nobody'}")
        print(f"    tolls  {toll_text([toll])}")


def spirit_samples(trace: Trace) -> dict[int, list[tuple[int, int, float]]]:
    out: dict[int, list[tuple[int, int, float]]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) > SNAP_VICTIM and trace.entries.get(row[0]) == RAGING_SPIRIT:
                out.setdefault(row[0], []).append((rec["t"], row[SNAP_VICTIM], row[SNAP_HEALTH]))
    return dict(sorted(out.items(), key=lambda item: item[1][0][0]))


def alive_check(trace: Trace, guids: set[int]):
    rows = track(trace, guids, ("t", "hp"))
    stamps = {guid: [stamp for stamp, _ in samples] for guid, samples in rows.items()}

    def alive(guid: int, when: int) -> bool:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return not index or rows[guid][index - 1][1] > 0

    return alive


def spirit_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    alive = alive_check(trace, tanks)
    pickers = dps_pickers(trace, "spirit")
    rows = []
    for unit, samples in spirit_samples(trace).items():
        held = next((when for when, victim, _ in samples if victim in tanks), None)
        flips: collections.Counter = collections.Counter()
        last = 0
        for when, victim, _ in samples:
            if not victim:
                continue
            if last in tanks and victim != last and victim in roster and victim not in tanks and alive(last, when):
                flips[trace.role(victim)] += 1
            last = victim
        bots, since = pickers.get(unit, (set(), None))
        rows.append({"unit": unit, "seen": samples[0][0], "held_after": held - samples[0][0] if held is not None
                     else None, "dps": len(bots), "dps_after": max(since - samples[0][0], 0) if bots else None,
                     "flips": flips, "end": samples[-1][0], "health": samples[-1][2]})
    return rows


def spirit_death_causes(trace: Trace) -> collections.Counter:
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    alive = alive_check(trace, tanks)
    samples = spirit_samples(trace)
    causes: collections.Counter = collections.Counter()
    dropped = falls(trace)
    for death in combat_deaths(trace):
        if (death.get("g"), death["t"]) in dropped:
            continue
        rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
        source = rewind[-1][1] if rewind and len(rewind[-1]) > 1 else None
        if death.get("g") not in roster or source not in samples:
            continue
        victims = [victim for when, victim, _ in samples[source] if when <= death["t"] and victim]
        tanked = [victim for victim in victims if victim in tanks]
        if not tanked:
            causes["before a tank held it"] += 1
        elif victims[-1] in tanks:
            causes["while a tank held it"] += 1
        elif alive(tanked[-1], death["t"]):
            causes["after it left a live tank"] += 1
        else:
            causes["after its tank died"] += 1
    return causes


def spirit_tank_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    alive = alive_check(trace, healers)
    stands = spans_of(trace, "lk.stand")
    deaths = {}
    for death in combat_deaths(trace):
        deaths.setdefault(death["g"], []).append(death["t"])
    rows = []
    for phase, start, stop in icc.phase_steps(trace):
        if phase not in WINTERS:
            continue
        for tank in sorted(guid for guid in roster if trace.role(guid) == "tank"):
            if not any(rule_of(value) == "gap" and start <= began < stop for value, began, _ in stands.get(tank, [])):
                continue
            died = next((when for when in deaths.get(tank, []) if start <= when < stop), None)
            until = died if died is not None else stop
            spot = at(trace, tank, min(start + SPIRIT_TANK_SPOT_MS, until))
            healed = sum(rec.get("a", 0) - rec.get("oh", 0) for rec in trace.of("heal")
                         if rec.get("d") == tank and rec.get("s") in healers and start <= rec["t"] < until)
            gaps = []
            for when in range(start + SPIRIT_TANK_SETTLE_MS, until, SPIRIT_TANK_SAMPLE_MS):
                here = at(trace, tank, when)
                near = [dist2(here, there) for healer in healers if alive(healer, when)
                        for there in [at(trace, healer, when)] if here and there]
                if near:
                    gaps.append(min(near))
            gaps.sort()
            rows.append({"phase": phase, "tank": tank, "spot": spot, "died": died,
                         "hps": healed / max(until - start, 1), "healer": gaps[len(gaps) // 2] if gaps else None})
    return rows


def polar(spot) -> str:
    centre = anchor("LK_CENTER")
    dx, dy = spot[0] - centre[0], spot[1] - centre[1]
    return f"({math.degrees(math.atan2(dy, dx)):.0f}, {math.hypot(dx, dy):.0f})"


def show_spirits(trace: Trace) -> None:
    if refuse(trace, "SPIRITS"):
        return
    rows = spirit_rows(trace)
    if not rows:
        print("  no Raging Spirit in the snapshots")
    else:
        print("  each Raging Spirit: how long until a tank held it and until the first DPS bot picked it, the members"
              " it left a live tank for, its end")
    for row in rows:
        after = row["held_after"]
        held = f"on a tank after {after / 1000:.1f} s" if after is not None else "never on a tank"
        dps = f"{row['dps']} DPS after {row['dps_after'] / 1000:.1f} s" if row["dps"] else "no DPS"
        flips = sum(row["flips"].values())
        left = f"{flips} flip(s) to {counted(row['flips'])}" if flips else "no flip"
        end = (f"gone {clock(row['end'])}" if row["end"] + SHAMBLING_GONE_MS < icc.pull_end(trace)
               else f"{row['health']:.0f}% at the end")
        print(f"    {clock(row['seen'])}  {trace.name(row['unit'])} {row['unit'] & COUNTER_MASK}  {held}; {dps}; {left};"
              f" {end}")
    causes = spirit_death_causes(trace)
    order = ("before a tank held it", "after it left a live tank", "after its tank died", "while a tank held it")
    print("  deaths to spirits: " + (", ".join(f"{causes[cause]} {cause}" for cause in order if causes[cause])
                                     or "none"))
    tanks = spirit_tank_rows(trace)
    if tanks:
        print("  spirit tanks per winter: healing from healers, the nearest living healer (median), death")
    for phase in WINTERS:
        told = []
        for row in (row for row in tanks if row["phase"] == phase):
            where = f" at {polar(row['spot'])}" if row["spot"] else ""
            near = f", healer {row['healer']:.0f} yd" if row["healer"] is not None else ", no healer"
            died = f", died {clock(row['died'])}" if row["died"] is not None else ""
            told.append(f"{icc.who(trace, row['tank'])}{where} {row['hps']:.1f}k/s{near}{died}")
        if told:
            print(f"    {phase}  " + "; ".join(told))
    show_holds(trace, "lk.spiritbrake", "braked on a spirit")
    show_holds(trace, "lk.spiritwait", "waited for a spirit to settle")


def holder_flips(trace: Trace) -> list[dict]:
    """Per phase two change of the lk.tank holder (`1`): `t`, the new `holder`, and `lags`, per Raging Spirit
    whose first snapshot within FLIP_LOOK_MS of the flip has it on the new holder, the ms until a snapshot shows
    it on someone else or dead, None when none does."""
    steps = icc.phase_steps(trace)
    holds = sorted((start, guid) for guid, spans in spans_of(trace, "lk.tank").items()
                   for value, start, _ in spans if value == "1")
    samples = spirit_samples(trace)
    rows = []
    for (_, before), (when, holder) in zip(holds, holds[1:]):
        if holder == before or phase_at(steps, when) != "two":
            continue
        lags = []
        for rows_of in samples.values():
            first = next((row for row in rows_of if when <= row[0] <= when + FLIP_LOOK_MS), None)
            if not first or first[1] != holder or first[2] <= 0:
                continue
            lags.append(next((stamp - when for stamp, victim, health in rows_of
                              if stamp > when and (victim != holder or health <= 0)), None))
        rows.append({"t": when, "holder": holder, "lags": lags})
    return rows


def shriek_rows(trace: Trace) -> list[dict]:
    samples = spirit_samples(trace)
    steps = icc.phase_steps(trace)
    hits_of: dict[int, list[dict]] = {}
    for rec in trace.of("dmg"):
        if rec.get("sp") in SOUL_SHRIEK:
            hits_of.setdefault(rec.get("s"), []).append(rec)
    dropped = falls(trace)
    deaths: dict[int, list[int]] = {}
    for rec in trace.of("death"):
        if (rec.get("g"), rec["t"]) not in dropped:
            deaths.setdefault(rec.get("g"), []).append(rec["t"])

    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in SOUL_SHRIEK:
            continue
        unit = rec["s"]
        land = rec["t"] + (rec.get("ct") or SHRIEK_CAST_MS)
        victim = next((guid for when, guid, _ in reversed(samples.get(unit, [])) if when <= land and guid), 0)
        row = {"cast": rec["t"], "unit": unit, "victim": victim,
               "phase": next((value for value, start, stop in steps if start <= rec["t"] < stop), None),
               "spot": at(trace, unit, land), "victim_spot": at(trace, victim, land) if victim else None,
               "hit": 0, "died": 0}
        for hit in hits_of.get(unit, []):
            if not rec["t"] <= hit["t"] <= land + SHRIEK_HIT_MS or hit.get("d") == victim:
                continue
            row["hit"] += 1
            row["died"] += any(0 <= died - hit["t"] <= DEATH_AFTER_HIT_MS for died in deaths.get(hit["d"], []))
        rows.append(row)
    return rows


def median_spot(spots: list) -> tuple[float, float] | None:
    spots = [spot for spot in spots if spot]
    if not spots:
        return None
    xs, ys = sorted(spot[0] for spot in spots), sorted(spot[1] for spot in spots)
    return xs[len(xs) // 2], ys[len(ys) // 2]


def show_shriek(trace: Trace) -> None:
    if refuse(trace, "SHRIEK"):
        return
    rows = shriek_rows(trace)
    if not rows:
        print("  no Soul Shriek cast")
        return
    print("  per phase: casts, those past the victim, members hit past it and dead within 1 s; phase two's median"
          " spirit and victim spots")
    for phase in PHASES:
        mine = [row for row in rows if row["phase"] == phase]
        if not mine:
            continue
        past = sum(1 for row in mine if row["hit"])
        line = (f"    {phase}  {len(mine)} cast(s), {past} past the victim: {sum(row['hit'] for row in mine)} hit,"
                f" {sum(row['died'] for row in mine)} died")
        spirit, victim = median_spot([row["spot"] for row in mine]), median_spot([row["victim_spot"] for row in mine])
        if phase == "two" and spirit and victim:
            line += f"; spirit {polar(spirit)}, victim {polar(victim)}"
        print(line)


def valkyr_rows(trace: Trace) -> list[dict]:
    """Per Val'kyr lk.valkyr named, first named first: `t`, `valkyr` (its guid, else the word naming it),
    `dps`, the bots bucketed on it, and `round`, `stun` and `slow`, per bot the spans of each it was
    handed. A bot walking round a puddle is in the bucket too."""
    rows: dict = {}
    for guid, spans in spans_of(trace, "lk.valkyr").items():
        for value, at, _ in spans:
            rule, _, word = value.partition(" ")
            if off(value) or not word:
                continue
            valkyr = unit_of(trace, word) or word
            row = rows.setdefault(valkyr, {"t": at, "valkyr": valkyr, "dps": set(), "round": collections.Counter(),
                                           "stun": collections.Counter(), "slow": collections.Counter()})
            row["t"] = min(row["t"], at)
            if rule in VALKYR_BUCKET_RULES:
                row["dps"].add(guid)
            if rule in ("round", "stun", "slow"):
                row[rule][guid] += 1
    return sorted(rows.values(), key=lambda row: (row["t"], str(row["valkyr"])))


def valkyr_label(trace: Trace, valkyr) -> str:
    """The Val'kyr's name and guid counter, since every Val'kyr carries the same name."""
    return f"{trace.name(valkyr)} {valkyr & COUNTER_MASK}" if isinstance(valkyr, int) else valkyr


def show_valkyrs(trace: Trace) -> None:
    if refuse(trace, "VALKYRS"):
        return
    rows = valkyr_rows(trace)
    if rows:
        print("  lk.valkyr, each Val'kyr from its first call: its DPS bucket, then the walks round puddles, stuns and "
              "slows per bot")
        for row in rows:
            bucket = ", ".join(sorted(icc.who(trace, guid) for guid in row["dps"])) or "-"
            print(f"    {clock(row['t']):>9}  {valkyr_label(trace, row['valkyr'])}  dps {bucket}  "
                  f"round {icc.ranked(trace, row['round']) or '-'}  "
                  f"stun {icc.ranked(trace, row['stun']) or '-'}  slow {icc.ranked(trace, row['slow']) or '-'}")
    else:
        print("  lk.valkyr never named a Val'kyr")
    if heroic(trace) or "lk.siphon" in emitted_keys(trace):
        show_duty(trace, "lk.siphon", "siphon taunts, the Val'kyrs", ruled=False)
    drops = valkyr_drops(trace)
    if drops:
        print("  lk.drop, each living member a Val'kyr let go: yards from C, whether it had floor under it, its death")
        for drop in drops:
            told = {"fall": "no floor", "floor": "floor"}.get(drop["judged"], "not judged")
            far = f"{drop['r']:.0f} yd" if drop["r"] is not None else "?"
            died = "alive" if drop["died"] is None else f"dead {drop['died'] / 1000:.1f} s later"
            if drop["back"]:
                died = f"back by {drop['back']}, {died}" if drop["back"] in RETURNS else f"{died}, {drop['back']}"
            print(f"    {clock(drop['t']):>9}  {icc.who(trace, drop['g'])}  {far}  {told}  {died}")


def defile_rows(trace: Trace) -> list[dict]:
    """Per lk.defile cast: `t`, `target`, `steps`, the target's lk.defilerun rules until the cast lands,
    and `cleared`, the other bots that noted `clear` then."""
    rows = []
    for rec in sorted(notes(trace, "lk.defile"), key=lambda rec: rec["t"]):
        start = rec["t"]
        target = rec.get("g", 0)
        runs = notes_inside(trace, "lk.defilerun", start, start + DEFILE_CAST_MS + DEFILE_TAIL_MS)
        cleared = [guid for guid, values in runs.items()
                   if guid != target and any(rule_of(value) == "clear" for value in values)]
        rows.append({"t": start, "target": target, "steps": [rule_of(value) for value in runs.get(target, [])],
                     "cleared": sorted(cleared, key=trace.name)})
    return rows


def show_defile(trace: Trace) -> None:
    if refuse(trace, "DEFILE"):
        return
    rows = defile_rows(trace)
    if rows:
        print(f"  {len(rows)} Defile cast(s): the target, its lk.defilerun steps, the others who cleared off it")
        for row in rows:
            cleared = ", ".join(icc.who(trace, guid) for guid in row["cleared"]) or "nobody"
            print(f"    {clock(row['t']):>9}  {icc.who(trace, row['target'])}  "
                  f"{' -> '.join(row['steps']) or 'no run'}  cleared {cleared}")
    else:
        print("  lk.defile never noted a cast")
    puddles = collections.Counter({guid: rules["puddle"] for guid, (rules, _) in duties(trace, "lk.defilerun").items()
                                   if rules["puddle"]})
    print(f"  puddle step-outs: {icc.ranked(trace, puddles) or 'none'}")
    lands = defile_lands(trace)
    yards = [land["yards"] for land in lands if land["yards"] is not None]
    if lands:
        print(f"  others hit as each lands: {' '.join(str(land['others']) for land in lands)};"
              f" yards walked a member round it: {' '.join(f'{yard:.0f}' for yard in yards) or '-'}")
    print(f"  Defile hits: {icc.ranked(trace, hits(trace, DEFILE)) or 'none'}")


def side_flips(trace: Trace) -> int:
    sides = [side for side, _ in side_steps(trace)]
    return sum(1 for before, after in zip(sides, sides[1:]) if before != after)


def vile_casts(trace: Trace) -> list[int]:
    steps = icc.phase_steps(trace)
    return [rec["t"] for rec in trace.of("cast") if rec.get("sp") in VILE_SPIRITS and phase_at(steps, rec["t"]) == "three"]


def spirit_bursts(trace: Trace) -> list[tuple[int, int, set[int]]]:
    """`(spirit, when, members hit)` per Vile Spirit that burst."""
    roster = roster_guids(trace)
    bursts: list[tuple[int, int, set[int]]] = []
    for rec in trace.of("dmg"):
        if (rec.get("sp") not in SPIRIT_BURST or rec.get("d") not in roster
                or trace.entries.get(rec.get("s")) != VILE_SPIRIT):
            continue
        burst = next((row for row in reversed(bursts) if row[0] == rec["s"] and rec["t"] - row[1] <= BURST_TOGETHER_MS),
                     None)
        if burst is None:
            burst = (rec["s"], rec["t"], set())
            bursts.append(burst)
        burst[2].add(rec["d"])
    return bursts


def vile_crossings(trace: Trace) -> list[dict]:
    """Per Vile Spirits cast in phase three with HARVEST_UP of the raid alive: `soaked`, a tank on `soak` from SOAK_NEW_MS
    to SOAK_LOST_MS in, `lost`, nobody though two tanks live and neither his Harvest Souls nor the pull's end came first, `early`, whether each burst of its spirits before the next cast hit a tank,
    `late`, the non-tanks hit by each after it, `died`, the members those killed, `taunts`, a tank's on its spirits,
    `free`, the free tank killed by a burst before the next cast, and `crossing`, the share of the non-tanks still on the old side as its
    spirits wake, None for a pull over by then."""
    casts = vile_casts(trace)
    if not casts:
        return []
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    alive = alive_check(trace, roster)
    duties_of = spans_of(trace, "lk.vile")
    roles = spans_of(trace, "lk.tank")
    taunts = [rec for rec in trace.of("cast") if rec.get("s") in tanks and rec.get("sp") in TAUNTS]
    sides = side_steps(trace)
    deaths = combat_deaths(trace)
    born: dict[int, int] = {}
    for when, row in samples_of(trace, VILE_SPIRIT):
        born.setdefault(row[0], when)
    bursts = spirit_bursts(trace)
    harvests, over = harvest_casts(trace), icc.pull_end(trace)
    places = track(trace, roster - tanks, ("t", "x", "y"))
    part, whole = HARVEST_UP
    out = []
    for start, after in zip(casts, [*casts[1:], math.inf]):
        when = start + SOAK_LOST_MS
        if sum(alive(guid, when) for guid in roster) * whole < len(roster) * part:
            continue
        up = {guid for guid in tanks if alive(guid, when)}
        soaked = any(rule_of(value) == "soak" and at <= when and until > start + SOAK_NEW_MS
                     for guid in up for value, at, until in duties_of.get(guid, []))
        cut = when >= over or any(start < at < when for at in harvests)
        early = [bool(hit & tanks) for spirit, at, hit in bursts if start <= born.get(spirit, -1) <= at < after]
        late = [(at, hit - tanks) for spirit, at, hit in bursts if start <= born.get(spirit, -1) < after <= at]
        wake = start + SPIRIT_WAKE_MS
        side = next((value for value, since in reversed(sides) if since <= wake), None)
        seen = [rows[index - 1] for guid, rows in places.items()
                if alive(guid, wake) and (index := bisect.bisect_right(rows, wake, key=lambda row: row[0]))]
        seen = [row for row in seen if math.hypot(row[1] - LK_CENTRE[0], row[2] - LK_CENTRE[1]) <= PLATFORM_YD]
        out.append({
            "soaked": soaked, "lost": len(up) > 1 and not soaked and not cut, "early": early,
            "taunts": sum(start <= born.get(rec.get("tgt"), -1) < after for rec in taunts),
            "free": any(start <= rec["t"] < after and last_blow(rec) in SPIRIT_BURST
                        and role_at(roles, rec["g"], rec["t"] - 1) == "free" for rec in deaths),
            "late": [len(hit) for _, hit in late],
            "died": sum(any(rec["g"] in hit and 0 <= rec["t"] - at <= BURST_KILLS_MS for at, hit in late) for rec in deaths),
            "crossing": sum((row[2] < LK_CENTRE[1]) != (side == "1") for row in seen) / len(seen)
            if seen and side and wake < icc.pull_end(trace) else None})
    return out


def crossing_text(rows: list[list[dict]]) -> str:
    """Round 50's figures over the Vile Spirits waves of `rows`' pulls."""
    waves = [wave for row in rows for wave in row]
    soaked = [wave for wave in waves if wave["soaked"]]
    late = [hit for wave in soaked for hit in wave["late"]]
    judged = [wave["crossing"] for wave in waves if wave["crossing"] is not None]
    part, whole = HARVEST_UP
    return (f"Vile Spirits waves with {part} in {whole} of the raid alive: {sum(wave['lost'] for wave in waves)} of"
            f" {len(waves)} without a soaker {SOAK_LOST_MS // 1000} s in though two tanks live; {len(soaked)} soaked:"
            f" {len(late)} burst(s) after the next cast hit {sum(late) / max(len(late), 1):.2f} of the raid each and killed"
            f" {sum(wave['died'] for wave in soaked)}; a quarter of it still crossing as the spirits wake in"
            f" {sum(part_left >= CROSSING_SHARE for part_left in judged)} of {len(judged)}")


def soaked_text(rows: list[list[dict]]) -> str:
    """Round 52's figures over the soaked Vile Spirits waves of `rows`' pulls."""
    waves = [wave for row in rows for wave in row if wave["soaked"]]
    early = [on_tank for wave in waves for on_tank in wave["early"]]
    return (f"their {len(early)} burst(s) before the next cast: {share(sum(early), len(early))} on a tank;"
            f" {sum(wave['taunts'] for wave in waves)} taunt(s) on a Vile Spirit; the free tank killed by a burst in"
            f" {sum(wave['free'] for wave in waves)} of {len(waves)}")


def vile_waves(trace: Trace) -> list[dict]:
    """Per Vile Spirits cast in phase three, to the next one or VILE_WAVE_MS: `soaker`, the role of who noted `soak`,
    `bursts`, the members each burst hit, `died`, the deaths by one, `free`, the free tank dead in it, and `covered`,
    per Soul Reaper on his tank while the free tank soaks whether it died within REAPER_DEATH_MS."""
    casts = vile_casts(trace)
    if not casts:
        return []
    roles = spans_of(trace, "lk.tank")
    duties_of = spans_of(trace, "lk.vile")
    deaths = combat_deaths(trace)
    reapers = reaper_rows(trace)
    bursts = spirit_bursts(trace)
    out = []
    for start, after in zip(casts, [*casts[1:], math.inf]):
        stop = min(after, start + VILE_WAVE_MS)
        soaker = next((guid for guid, spans in duties_of.items()
                       if any(rule_of(value) == "soak" and at < stop and until > start for value, at, until in spans)), None)
        dead = [rec for rec in deaths if start <= rec["t"] < stop]
        out.append({
            "soaker": None if soaker is None else trace.role(soaker),
            "bursts": [len(hit) for _, when, hit in bursts if start <= when < stop],
            "died": sum(last_blow(rec) in SPIRIT_BURST for rec in dead),
            "free": any(role_at(roles, rec["g"], rec["t"] - 1) == "free" for rec in dead),
            "covered": [any(rec["g"] == row["victim"] and 0 <= rec["t"] - row["t"] <= REAPER_DEATH_MS for rec in deaths)
                        for row in reapers if row["covered"] and start <= row["t"] < stop]})
    return out


def last_blow(death: dict) -> int | None:
    """The spell of a death's last blow."""
    rewind = max(death.get("rewind") or [], key=lambda blow: blow[0], default=[])
    return rewind[2] if len(rewind) > 2 else None


def vile_text(rows: list[list[dict]]) -> str:
    """Round 48's figures over the Vile Spirits waves of `rows`' pulls."""
    waves = [wave for row in rows for wave in row]
    bursts = [hit for wave in waves for hit in wave["bursts"]]
    covered = [lost for wave in waves for lost in wave["covered"]]
    soakers = collections.Counter(wave["soaker"] or "nobody" for wave in waves)
    return (f"Vile Spirits, {len(waves)} wave(s) in {sum(map(bool, rows))} pull(s): soaked by {counted(soakers)};"
            f" {len(bursts)} burst(s), {sum(hit >= BURST_MANY for hit in bursts)} on {BURST_MANY} or more at once,"
            f" {sum(wave['died'] for wave in waves)} killed"
            f" ({sum(wave['died'] for wave in waves) / max(len(rows), 1):.1f} a pull,"
            f" {sum(wave['died'] for wave in waves) / max(len(waves), 1):.2f} a wave); the free tank dead in"
            f" {sum(wave['free'] for wave in waves)}, his tank in {sum(covered)} of {len(covered)} Soul Reaper(s) it kept"
            f" him for")


def show_vile(trace: Trace) -> None:
    if refuse(trace, "VILE"):
        return
    casts = cast_count(trace, VILE_SPIRITS)
    print(f"  Vile Spirits cast {casts} time(s), lk.side flipped {side_flips(trace)} time(s)")
    show_duty(trace, "lk.vile", "duties by rule")
    print(f"  Vile Spirit bursts taken: {icc.ranked(trace, hits(trace, SPIRIT_BURST, VILE_SPIRIT)) or 'none'}")
    waves = vile_waves(trace)
    if waves:
        print(f"  {vile_text([waves])}")
        crossings = vile_crossings(trace)
        print(f"  {crossing_text([crossings])}")
        print(f"  {soaked_text([crossings])}")


def harvest_rows(trace: Trace) -> list[dict]:
    """Per Harvest Soul on a member, normal only: `t`, `g`, `role`, `up`, HARVEST_UP of the raid alive then, `end`, `drain`
    for a victim dead before it entered his sword, `inside`, `back`, or None with the pull over first, `lost`, when a
    dead one died, `fed`, its HARVESTED_SOUL cast on him within HARVESTED_MS of that, `tank`, a tank dead within
    HARVEST_TANK_MS of it, `walked`, the mean yards its `lk.drainheal`
    healers walk in the DRAIN_LOOK_MS from its start or until it dies, None without one, and `stops`, the HARVEST_STOPS it
    cast in there."""
    roster = roster_guids(trace)
    taken: dict[int, int] = {}
    begun = []
    for rec in trace.of("aura"):
        if rec.get("sp") in HARVEST_SOUL and not rec.get("r") and rec.get("d") in roster:
            if rec["t"] - taken.get(rec["d"], -HARVEST_BACK_MS) > HARVEST_LAND_MS:
                begun.append((rec["t"], rec["d"]))
            taken[rec["d"]] = rec["t"]
    if not begun:
        return []
    tanks, steps = tank_guids(trace), floor_rows(trace)
    gone = outro_deaths(trace)
    deaths = [(rec["t"], rec["g"]) for rec in combat_deaths(trace) if (rec["g"], rec["t"]) not in gone]
    redeemed = [(rec["t"], rec["d"]) for rec in trace.of("aura")
                if rec.get("sp") == SPIRIT_OF_REDEMPTION and not rec.get("r")]
    held = spans_of(trace, "lk.drainheal")
    places = track(trace, set(held), ("t", "x", "y"))
    part, whole = HARVEST_UP
    out = []
    for when, guid in begun:
        until = when + HARVEST_BACK_MS
        lost = min((at for at, who in deaths + redeemed if who == guid and when <= at <= until), default=None)
        rows = [(at, in_frostmourne(row)) for at, row in steps.get(guid, [])
                if when < at <= (until if lost is None else lost) and row[SNAP_HEALTH] > 0]
        inside = [at for at, sword in rows if sword]
        if lost is not None and not inside:
            end = "drain"
        elif lost is not None and lost - inside[-1] <= HARVEST_INSIDE_MS:
            end = "inside"
        elif inside and (lost is not None or any(at > inside[-1] for at, _ in rows)):
            end, lost = "back", None
        else:
            end, lost = None, None
        alive = len(roster) - len({who for at, who in deaths if at < when})
        look = min(when + DRAIN_LOOK_MS, until if lost is None else lost)
        paths = [[row[1:] for row in places.get(healer, []) if when <= row[0] <= look] for healer, spans in held.items()
                 if any(not off(value) and start < look and stop > when for value, start, stop in spans)]
        yards = [sum(map(dist2, path, path[1:])) for path in paths]
        klass, spec = trace.classes.get(guid), trace.specs.get(guid)
        name = CLASS_NAMES.get(klass, str(klass))
        if klass in SPLIT_SPECS and spec in range(3):
            name = f"{SPLIT_SPECS[klass][spec]} {name}"
        out.append({"t": when, "g": guid, "role": trace.role(guid), "class": name,
                    "stops": collections.Counter(HARVEST_STOPS[rec["sp"]] for rec in trace.of("cast")
                                                 if inside and rec["s"] == guid and rec.get("sp") in HARVEST_STOPS
                                                 and inside[0] <= rec["t"] <= inside[-1]),
                    "up": alive * whole >= len(roster) * part,
                    "end": end, "lost": lost,
                    "fed": lost is not None and any(rec.get("sp") in HARVESTED_SOUL and rec.get("s") == guid
                                                    and lost - HARVESTED_MS <= rec["t"] <= lost + HARVESTED_MS
                                                    for rec in trace.of("cast")), "walked": sum(yards) / len(yards) if yards else None,
                    "tank": lost is not None and any(who in tanks and lost <= at <= lost + HARVEST_TANK_MS
                                                     for at, who in deaths)})
    return out


def harvest_text(rows: list[dict]) -> str:
    ended = [row for row in rows if row["up"] and row["end"]]
    entered = [row for row in ended if row["end"] != "drain"]
    lost = [row for row in ended if row["end"] != "back"]
    kinds: dict[tuple, list[bool]] = {}
    for row in entered:
        kinds.setdefault((row["role"], row["class"]), []).append(row["end"] == "back")
    told = ", ".join(f"{role} {klass} {sum(back)} of {len(back)}" for (role, klass), back in sorted(kinds.items()))
    away = [row["end"] == "drain" for row in ended if row["walked"] is not None and row["walked"] >= DRAIN_WALK_YD]
    part, whole = HARVEST_UP
    return (f"Harvest Souls with {part} in {whole} of the raid alive: {len(ended) - len(entered)} of {len(ended)} dead in"
            f" the drain, {sum(away)} of the {len(away)} whose healers walked {DRAIN_WALK_YD:.0f} yd or more in its first"
            f" {DRAIN_LOOK_MS // 1000} s; back out of his sword {sum(row['end'] == 'back' for row in entered)} of {len(entered)}"
            f" ({told or 'nobody entered'}); Harvested Soul on him after"
            f" {counted(collections.Counter(row['role'] + ' ' + row['class'] for row in lost if row['fed']))};"
            f" a tank dead within {HARVEST_TANK_MS // 1000} s of"
            f" {sum(row['tank'] for row in lost)} of {len(lost)} lost ones; cast in there"
            f" {counted(sum((row['stops'] for row in ended), collections.Counter()))}")


def vile_intimidations(trace: Trace) -> int:
    return sum(rec.get("sp") == INTIMIDATED and trace.entries.get(rec.get("tgt")) == VILE_SPIRIT for rec in trace.of("cast"))


def show_frostmourne(trace: Trace) -> None:
    if refuse(trace, "FROSTMOURNE"):
        return
    if not heroic(trace):
        rows = harvest_rows(trace)
        for row in rows:
            how = {"drain": "dead in the drain", "inside": "dead in his sword", "back": "back"}.get(row["end"], "open")
            print(f"    {clock(row['t'])}  {icc.who(trace, row['g'])}: {how}"
                  + (f" {(row['lost'] - row['t']) / 1000:.1f} s in" if row["lost"] is not None else "")
                  + (", a tank dead after it" if row["tank"] else ""))
        print(f"  {harvest_text(rows)}" if rows else "  nobody was taken")
        show_duty(trace, "lk.harvest", "duties by rule")
        return
    trips = [(start, stop) for phase, start, stop in icc.phase_steps(trace) if phase == "frostmourne"]
    print(f"  heroic Harvest Souls in {PHASE}: "
          + (", ".join(f"{clock(start)} for {clock(stop - start)}" for start, stop in trips) or "none"))
    show_duty(trace, "lk.bombdodge", "bomb rules")
    followers = sorted((guid for guid, spans in spans_of(trace, "lk.stack").items()
                        if any(rule_of(value) == "fm" for value, _, _ in spans)), key=trace.name)
    print("  lk.stack fm, the bots that followed a leader: "
          + (", ".join(icc.who(trace, guid) for guid in followers) or "none"))
    print(f"  Spirit Bomb hits: {icc.ranked(trace, hits(trace, SPIRIT_BOMB)) or 'none'}")
    print(f"  Wicked Spirit bursts taken: {icc.ranked(trace, hits(trace, SPIRIT_BURST, WICKED_SPIRIT)) or 'none'}")


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    rows = spans_of(trace, "lk.target")
    if not rows:
        print("  lk.target never written")
        return
    print("  lk.target per bot: spans of each resolver rule")
    for guid in sorted(rows, key=trace.name):
        rules = collections.Counter(rule_of(value) for value, _, _ in rows[guid])
        print(f"    {icc.who(trace, guid)}  {counted(rules)}")


def show_cheats(trace: Trace) -> None:
    if refuse(trace, "CHEATS"):
        return
    if (trace.header.get("v") or 0) < icc.CHEAT_SCHEMA:
        print(f"  schema v{trace.header.get('v') or 0} predates the cheat record (v{icc.CHEAT_SCHEMA})")
        return
    rows = icc.cheat_rows(trace)
    own = [row for row in rows if row["own"]]
    if not own:
        print("  no cheat of this encounter fired")
    for row in own:
        print(f"  {row['key']}  {row['n']} use(s) from {clock(row['first'])}")
        print(f"    by  {icc.ranked(trace, row['bots'])}")
        print(f"    on  {icc.named(trace, row['targets'])}")
    others = sum(row["n"] for row in rows if not row["own"])
    if others:
        print(f"  {others} use(s) under other encounters' keys: icecrown_citadel.py --cheats")


def phase_at(steps: list[tuple[str, int, int]], when: int) -> str:
    """The lk.phase value of the step running at `when`, `?` before the first."""
    current = "?"
    for value, start, _ in steps:
        if start > when:
            break
        current = value
    return current


def samples_of(trace: Trace, entry: int) -> list[tuple[int, list]]:
    """`(t, row)` per snapshot row of a unit of `entry`, in time order."""
    return [(rec["t"], row) for rec in trace.of("snap") for row in rec.get("u", [])
            if trace.entries.get(row[0]) == entry]


def last_seen(trace: Trace, entry: int) -> dict[int, int]:
    out: dict[int, int] = {}
    for when, row in samples_of(trace, entry):
        out[row[0]] = when
    return out


def class_of(trace: Trace, guid: int) -> str:
    for member in trace.header.get("roster", []):
        if member["g"] == guid:
            cls = member.get("c")
            return CLASS_NAMES.get(cls, str(cls)) if isinstance(cls, int) else str(cls)
    return "?"


def median(values: list) -> float:
    ordered = sorted(values)
    return ordered[len(ordered) // 2]


def cut_casts(trace: Trace, spells: tuple[int, ...], cast_ms: int) -> dict[tuple[int, int], tuple[bool, bool]]:
    """Per Shambling cast of `spells`, by its unit and time: whether it was stopped, its cast ended early or a stun
    cast on it inside the cast after its last snapshot still casting, with the Shambling alive past it; and whether a
    stun was cast on it during the cast."""
    casting: dict[int, list[tuple[int, int]]] = {}
    for when, row in samples_of(trace, SHAMBLING_HORROR):
        casting.setdefault(row[0], []).append((when, row[SNAP_CASTING] if len(row) > SNAP_CASTING else 0))
    seen = last_seen(trace, SHAMBLING_HORROR)
    casts = trace.of("cast")
    stuns = [(rec["t"], rec.get("tgt")) for rec in casts
             if trace.spells.get(rec.get("sp"), "") in CONTROL_NAMES
             and trace.entries.get(rec.get("s")) != SHAMBLING_HORROR]
    cut = {}
    for rec in casts:
        if rec.get("sp") not in spells:
            continue
        unit, start = rec.get("s"), rec["t"]
        end = start + (rec.get("ct") or cast_ms)
        stop = next((when for when, spell in casting.get(unit, []) if when > start and spell != rec["sp"]), None)
        running = max((when for when, spell in casting.get(unit, []) if start <= when < end and spell == rec["sp"]),
                      default=start - 1)
        landed = any(target == unit and running < when < end for when, target in stuns)
        cut[unit, start] = ((stop is not None and stop < end and seen.get(unit, 0) > stop)
                            or (landed and seen.get(unit, 0) > end),
                            any(target == unit and start <= when < end for when, target in stuns))
    return cut


def enrage_rows(trace: Trace) -> list[dict]:
    """Per Shambling Enrage cast: `t`, `unit`, `outcome` (`stopped` when its cast ended early, or a stun
    was cast on it inside the cast after its last snapshot still casting, with the Shambling alive past
    it; `tranquilized`, `stunned` while enraged, `gone` before it could land, else `open`), `lag` from
    the cast to the first Tranquilizing Shot, and `stun`, a stun cast on it during the cast."""
    cut = cut_casts(trace, ENRAGE, ENRAGE_CAST_MS)
    seen = last_seen(trace, SHAMBLING_HORROR)
    casts = trace.of("cast")
    shots = [(rec["t"], rec.get("tgt")) for rec in casts if rec.get("sp") in TRANQUILIZING_SHOT]
    stuns = [(rec["t"], rec.get("tgt")) for rec in casts
             if trace.spells.get(rec.get("sp"), "") in CONTROL_NAMES
             and trace.entries.get(rec.get("s")) != SHAMBLING_HORROR]
    lasting = ENRAGE_TEN_NORMAL_MS if trace.header.get("diff") == 0 else ENRAGE_MS
    rows = []
    for rec in casts:
        if rec.get("sp") not in ENRAGE:
            continue
        unit, start = rec.get("s"), rec["t"]
        end = start + (rec.get("ct") or ENRAGE_CAST_MS)
        stopped, stun_in = cut[unit, start]
        shot = next((when for when, target in shots
                     if target == unit and start <= when <= end + lasting + ENRAGE_SHOT_SLACK_MS), None)
        stunned = any(target == unit and end <= when <= end + lasting for when, target in stuns)
        if stopped:
            outcome = "stopped"
        elif shot is not None:
            outcome = "tranquilized"
        elif stunned:
            outcome = "stunned"
        elif seen.get(unit, 0) < end + ENRAGE_GONE_MS:
            outcome = "gone"
        else:
            outcome = "open"
        rows.append({"t": start, "unit": unit, "outcome": outcome, "lag": None if shot is None else shot - start,
                     "stun": stun_in})
    return rows


def guide_enrage(trace: Trace) -> tuple[str, bool | None]:
    rows = enrage_rows(trace)
    if not rows:
        return "no Enrage cast", None
    outcomes = collections.Counter(row["outcome"] for row in rows)
    lags = [row["lag"] for row in rows if row["outcome"] == "tranquilized"]
    lag = f" (median {median(lags) / 1000:.1f} s)" if lags else ""
    stunned = sum(row["stun"] for row in rows if row["outcome"] == "stopped")
    return (f"{len(rows)} Enrages: stopped {outcomes['stopped']} ({stunned} with a stun cast in it), "
            f"tranquilized {outcomes['tranquilized']}{lag}, stunned {outcomes['stunned']}, gone {outcomes['gone']}, "
            f"open {outcomes['open']}"), outcomes["open"] == 0


def tank_guids(trace: Trace) -> set[int]:
    return {guid for guid, spans in spans_of(trace, "lk.tank").items()
            if any(value in ("1", "2") for value, _, _ in spans)}


def reaper_rows(trace: Trace) -> list[dict]:
    """Per Soul Reaper on a roster member: `t`, `victim`, `swap` (his target a tank other than the victim
    within REAPER_SWAP_MS), `spare` (another tank alive and holding `lk.tank` 1 or 2), `moot` (a phase step
    inside that window), `covered` (another tank on the Vile Spirits, so he stays), `external` (its name, or None)."""
    roster = roster_guids(trace)
    tanks = tank_guids(trace)
    roles = spans_of(trace, "lk.tank")
    viles = spans_of(trace, "lk.vile")
    steps = icc.phase_steps(trace)
    targets = [(when, row[SNAP_VICTIM]) for when, row in samples_of(trace, THE_LICH_KING) if len(row) > SNAP_VICTIM]
    health: dict[int, list[tuple[int, float]]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in tanks and len(row) > SNAP_HEALTH:
                health.setdefault(row[0], []).append((rec["t"], row[SNAP_HEALTH]))

    def alive(tank: int, when: int) -> bool:
        rows = health.get(tank, [])
        index = bisect.bisect_right(rows, (when, math.inf)) - 1
        return index >= 0 and rows[index][1] > 0

    auras = trace.of("aura")
    externals = [(rec["t"], rec.get("d"), REAPER_EXTERNALS[rec["sp"]]) for rec in auras
                 if rec.get("sp") in REAPER_EXTERNALS and not rec.get("r")]
    rows = []
    last: dict[int, int] = {}
    for rec in auras:
        victim, when = rec.get("d"), rec["t"]
        if rec.get("sp") not in SOUL_REAPER or rec.get("r") or victim not in roster:
            continue
        if when - last.get(victim, -REAPER_HIT_MS) < REAPER_HIT_MS:
            continue
        last[victim] = when
        rows.append({
            "t": when, "victim": victim,
            "swap": any(when < stamp <= when + REAPER_SWAP_MS and target != victim and target in tanks
                        for stamp, target in targets),
            "spare": any(tank != victim and alive(tank, when) and role_at(roles, tank, when) in ("holder", "free")
                         for tank in tanks),
            "moot": phase_at(steps, when) != phase_at(steps, when + REAPER_SWAP_MS),
            "covered": any(tank != victim and (held := span_at(viles.get(tank, []), when)) and rule_of(held[0]) == "soak"
                           for tank in tanks),
            "external": next((name for stamp, member, name in externals
                              if member == victim and when - EXTERNAL_LEAD_MS <= stamp <= when + REAPER_HIT_MS),
                             None),
        })
    return rows


def guide_reaper_swap(trace: Trace) -> tuple[str, bool | None]:
    rows = [row for row in reaper_rows(trace) if row["spare"] and not row["moot"] and not row["covered"]]
    if not rows:
        return "no Soul Reaper with a second tank alive", None
    swapped = sum(row["swap"] for row in rows)
    return f"swapped on {swapped} of {len(rows)} Soul Reapers within {REAPER_SWAP_MS // 1000} s", swapped == len(rows)


def berserk_at(trace: Trace) -> float:
    """When his Berserk falls, infinity without one."""
    return next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in BERSERK), math.inf)


def raid_up(trace: Trace):
    """Whether RAID_UP of the raid had not died yet at a time, a battle resurrection left out."""
    first: dict[int, int] = {}
    for rec in combat_deaths(trace):
        first.setdefault(rec["g"], rec["t"])
    roster = roster_guids(trace)
    stamps = sorted(when for guid, when in first.items() if guid in roster)
    part, whole = RAID_UP
    return lambda when: (len(roster) - bisect.bisect_left(stamps, when)) * whole >= len(roster) * part


def strike_rows(trace: Trace) -> list[dict]:
    """Per Soul Reaper cast of his on a tank: `t`, `tank`, `phase`, `died` on the strike itself, `up` as raid_up tells."""
    tanks = tank_guids(trace)
    steps = icc.phase_steps(trace)
    up = raid_up(trace)
    deaths = [(rec["t"], rec["g"]) for rec in combat_deaths(trace) if rec["g"] in tanks]
    return [{"t": rec["t"], "tank": rec["tgt"], "phase": phase_at(steps, rec["t"]), "up": up(rec["t"]),
             "died": any(guid == rec["tgt"] and -STRIKE_LEAD_MS <= when - rec["t"] <= STRIKE_DEATH_MS
                         for when, guid in deaths)}
            for rec in trace.of("cast") if rec.get("sp") in SOUL_REAPER and trace.entries.get(rec.get("s")) == THE_LICH_KING
            and rec.get("tgt") in tanks]


def reaper_times(trace: Trace) -> list[int]:
    """Every Soul Reaper on the raid, those that killed on the strike and so left no aura too."""
    return sorted([row["t"] for row in reaper_rows(trace)]
                  + [row["t"] - STRIKE_LEAD_MS for row in strike_rows(trace) if row["died"]])


def strike_text(rows: list[dict]) -> str:
    told = []
    for phase in ("two", "three"):
        struck = [row for row in rows if row["phase"] == phase]
        told.append(f"phase {phase} {len(struck)}, {sum(row['died'] for row in struck)} killed by it,"
                    f" {sum(row['died'] and row['up'] for row in struck)} with the raid up")
    return f"Soul Reaper strikes on a tank: {'; '.join(told)}"


def landing_rows(trace: Trace) -> list[dict]:
    """Per landing of Vile Spirits in phase three, LANDING_BURSTS or more bursts with no gap over LANDING_GAP_MS: `strong`,
    whether a strong button ran on the free tank within LANDING_BUTTON_MS of the first burst that hit it, None if none did,
    `only`, whether each burst hit tanks only, `full` with HARVEST_UP of the raid alive, `dead`, the non-tanks a burst killed
    in it, and `free`, the free tank dead in it, by anything."""
    steps, roster = icc.phase_steps(trace), roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    roles, spans, alive = spans_of(trace, "lk.tank"), save_spans(trace, STRONG_AURAS), alive_check(trace, roster)
    deaths = combat_deaths(trace)
    groups: list[list[tuple[int, int, set[int]]]] = []
    for burst in spirit_bursts(trace):
        if phase_at(steps, burst[1]) != "three":
            continue
        if groups and burst[1] - groups[-1][-1][1] < LANDING_GAP_MS:
            groups[-1].append(burst)
        else:
            groups.append([burst])
    part, whole = HARVEST_UP
    rows = []
    for group in groups:
        if len(group) < LANDING_BURSTS:
            continue
        start, stop = group[0][1], group[-1][1]
        free = next((guid for guid in tanks if role_at(roles, guid, start) == "free"), None)
        first = next((when for _, when, hit in group if free in hit), None)
        rows.append({
            "t": start, "full": sum(alive(guid, start) for guid in roster) * whole >= len(roster) * part,
            "strong": None if first is None else any(at <= first + LANDING_BUTTON_MS and until > first
                                                     for at, until, _ in spans.get(free, [])),
            "only": [hit <= tanks for _, _, hit in group],
            "dead": sum(rec["g"] not in tanks and last_blow(rec) in SPIRIT_BURST
                        and start <= rec["t"] <= stop + DEATH_AFTER_HIT_MS for rec in deaths),
            "free": any(rec["g"] == free and start <= rec["t"] <= stop + LANDING_BUTTON_MS for rec in deaths)})
    return rows


def crossing_shrieks(trace: Trace) -> list[dict]:
    """Per Vile Spirits cast the raid changes sides at: `hit` and `died`, by Soul Shrieks past their victim in
    CROSS_SHRIEK_MS, `led`, the Raging Spirits on a tank at the cast, and `lost`, those alive on nobody's tank
    CROSS_KEPT_MS later."""
    casts = vile_casts(trace)
    if not casts:
        return []
    shrieks, samples = shriek_rows(trace), spirit_samples(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    sides = [when for _, when in side_steps(trace)]

    def victim(rows: list, when: int) -> int | None:
        return next((guid for at, guid, health in reversed(rows) if at <= when and when - at <= SNAP_GAP_MS and health > 0), None)

    out = []
    for start in casts:
        if not any(start <= when <= start + CROSS_SHRIEK_MS for when in sides):
            continue
        mine = [row for row in shrieks if start <= row["cast"] <= start + CROSS_SHRIEK_MS]
        led = [rows for rows in samples.values() if victim(rows, start) in tanks]
        after = [victim(rows, start + CROSS_KEPT_MS) for rows in led]
        out.append({"hit": sum(row["hit"] for row in mine), "died": sum(row["died"] for row in mine), "led": len(led),
                    "lost": sum(guid is not None and guid not in tanks for guid in after)})
    return out


def moment_row(trace: Trace) -> dict:
    """What round 73 is judged by, one pull. A strike's `strong` is a strong button running on its tank then, `health` the
    tank's in the snapshot before it."""
    spans = save_spans(trace, STRONG_AURAS)
    seen = track(trace, tank_guids(trace), ("t", "hp"))
    strikes = []
    for row in strike_rows(trace):
        if row["phase"] != "three":
            continue
        rows = seen.get(row["tank"], [])
        index = bisect.bisect_left(rows, row["t"], key=lambda sample: sample[0])
        strikes.append({"died": row["died"], "health": rows[index - 1][1] if index else None,
                        "strong": any(at <= row["t"] < until + STRIKE_LEAD_MS for at, until, _ in spans.get(row["tank"], []))})
    return {"strikes": strikes, "landings": landing_rows(trace), "crossed": crossing_shrieks(trace),
            "booked": save_reasons(trace, "three")}


def moment_text(rows: list[dict]) -> list[str]:
    strikes = [strike for row in rows for strike in row["strikes"]]
    landings = [landing for row in rows for landing in row["landings"]]
    crossed = [cross for row in rows for cross in row["crossed"]]
    booked = sum((row["booked"] for row in rows), collections.Counter())
    fit = [strike for strike in strikes if strike["health"] is not None and strike["health"] >= STRIKE_HALF_PCT]
    met = [landing for landing in landings if landing["strong"] is not None]
    full = [landing for landing in landings if landing["full"]]
    only = [on_tanks for landing in full for on_tanks in landing["only"]]

    def killed(of: list[dict], strong: bool) -> str:
        mine = [strike for strike in of if strike["strong"] == strong]
        return f"{sum(strike['died'] for strike in mine)} of {len(mine)}"

    part, whole = HARVEST_UP
    return [
        f"phase three buttons: a strong one on the tank at {sum(strike['strong'] for strike in strikes)} of {len(strikes)}"
        f" Soul Reaper strike(s) and at {sum(landing['strong'] for landing in met)} of {len(met)} landing(s) that hit the"
        f" free tank; the strike killed {killed(strikes, True)} with one and {killed(strikes, False)} without, from"
        f" {STRIKE_HALF_PCT}% health up {killed(fit, True)} and {killed(fit, False)}; booked {counted(booked)}",
        f"landings of Vile Spirits, {len(landings)}: {sum(landing['dead'] for landing in landings)} killed by a burst besides"
        f" tanks, the free tank dead in {sum(landing['free'] for landing in landings)}; {len(full)} with {part} in {whole}"
        f" of the raid alive: {share(sum(only), len(only))} of {len(only)} burst(s) hit tanks only,"
        f" {sum(landing['dead'] for landing in full) / max(len(full), 1):.2f} killed each",
        f"crossings at a Vile Spirits cast, {len(crossed)}: Soul Shrieks in the first {CROSS_SHRIEK_MS // 1000} s hit"
        f" {sum(cross['hit'] for cross in crossed)} past their victim and killed {sum(cross['died'] for cross in crossed)};"
        f" {sum(cross['lost'] for cross in crossed)} of {sum(cross['led'] for cross in crossed)} Raging Spirit(s) a tank had"
        f" at the cast on somebody else {CROSS_KEPT_MS // 1000} s later"]


def guide_reaper_deaths(trace: Trace) -> tuple[str, bool | None]:
    rows, times = reaper_rows(trace), reaper_times(trace)
    if not times:
        return "no Soul Reaper", None
    up = raid_up(trace)
    tanks = tank_guids(trace)
    deaths = [rec["t"] for rec in combat_deaths(trace) if rec["g"] in tanks and up(rec["t"])]
    lost = sum(any(0 <= when - start <= REAPER_DEATH_MS for when in deaths) for start in times)
    used = collections.Counter(row["external"] for row in rows if row["external"])
    return (f"a tank dead within {REAPER_DEATH_MS // 1000} s of {lost} of {len(times)} Soul Reapers with the raid up;"
            f" externals {counted(used)}", not lost)


def cover_rows(trace: Trace) -> list[dict]:
    """Per Infest cast in phases one and two: `t` and `covers`, the raid cooldowns cast round its landing."""
    steps = icc.phase_steps(trace)
    covers = casts_named(trace, COVER_NAMES)
    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in INFEST or phase_at(steps, rec["t"]) not in ("one", "two"):
            continue
        land = rec["t"] + (rec.get("ct") or INFEST_CAST_MS)
        rows.append({"t": rec["t"], "covers": [name for when, _, name in covers
                                               if land - COVER_LEAD_MS <= when <= land + COVER_LATE_MS]})
    return rows


def guide_infest_cover(trace: Trace) -> tuple[str, bool | None]:
    rows = cover_rows(trace)
    if not rows:
        return "no Infest in phases one and two", None
    covered = [row for row in rows if row["covers"]]
    used = collections.Counter(row["covers"][0] for row in covered)
    elected = sum(rec.get("txt") != "0" for rec in notes(trace, "lk.cover"))
    return (f"{len(covered)} of {len(rows)} Infests with a raid cooldown ({counted(used)}); "
            f"{elected} lk.cover note(s)"), len(covered) * 2 >= len(rows)


def guide_return_cover(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    returns = [start for (before, _, _), (after, start, _) in zip(steps, steps[1:])
               if before == "frostmourne" and after != "frostmourne"]
    if not returns:
        return "no return from Frostmourne", None
    covers = casts_named(trace, COVER_NAMES)
    covered = sum(any(start - RETURN_LEAD_MS <= when <= start + RETURN_LATE_MS for when, _, _ in covers)
                  for start in returns)
    return f"{covered} of {len(returns)} returns with a raid cooldown", covered == len(returns)


def guide_lust(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    lusts = [when for when, _, _ in casts_named(trace, LUST_NAMES)]
    first = [when for when in lusts if phase_at(steps, when) == "one"]
    places = [(rec["t"], rec.get("txt")) for rec in notes(trace, "lk.lustplace")]
    if places:
        due = next((when for when, place in places if place in LUST_DUE), None)
        later = [when for when in lusts if when > PULL_LUST_MS]
        said, opened = f"at the pull {clock(first[0]) if first else 'none'}", bool(first)
        values = {place for _, place in places}
        if LUST_KEPT in values and LUST_LET_GO not in values:
            carries = carry_rows(trace)
            rides = [when for when in lusts if any(row["t"] <= when < row["stop"] for row in carries)]
            waves = max((row["wave"] for row in carries), default=0)
            said = (f"kept, wave {wave_at(carries, rides[0])} at {clock(rides[0])}" if rides
                    else f"kept, not cast in {waves} wave(s)")
            opened = bool(rides) if rides or waves >= LUST_WAVE else None
            later = [when for when in later if not rides or when > rides[0] + LUST_LASTS_MS]
        ok = opened if due is None else opened is not False and any(when <= due + LUST_LATE_MS for when in later)
        return (f"{said}; second {clock(later[0]) if later else 'none'},"
                f" {'not due' if due is None else 'due from ' + clock(due)}"), ok
    threes = [(start, stop) for value, start, stop in steps if value == "three"]
    said = f"phase one {'at ' + clock(first[0]) if first else 'none'}"
    if not threes:
        return said + "; phase three not reached", bool(first)
    start, stop = threes[0][0], threes[-1][1]
    born: dict[int, int] = {}
    for stamp, row in samples_of(trace, RAGING_SPIRIT):
        born.setdefault(row[0], stamp)
    spirits = [when for unit, when in last_seen(trace, RAGING_SPIRIT).items() if born[unit] <= start]
    due = max([start, *spirits, *(when + SATED_MS for when in lusts if when < start)])
    late = [when for when in lusts if when >= start and phase_at(steps, when) == "three"]
    if late:
        return said + f"; phase three at {clock(late[0])}", bool(first)
    if due >= stop:
        return said + f"; phase three none, not due before {clock(due)}", bool(first)
    return said + f"; phase three none, due from {clock(due)}", False


def guide_tanks(trace: Trace) -> tuple[str, bool | None]:
    firsts: dict[str, tuple[int, int]] = {}
    for guid, spans in spans_of(trace, "lk.tank").items():
        for value, start, _ in spans:
            if value in ("1", "2") and (value not in firsts or start < firsts[value][0]):
                firsts[value] = (start, guid)
    if "1" not in firsts:
        return "lk.tank never named a holder", None
    holder = firsts["1"][1]
    free = firsts["2"][1] if "2" in firsts else None
    said = f"first holder {icc.who(trace, holder)} ({class_of(trace, holder)})"
    if free is not None:
        said += f", free tank {icc.who(trace, free)} ({class_of(trace, free)})"
    tanks = tank_guids(trace)
    other = any(class_of(trace, tank) != "paladin" for tank in tanks)
    return said, class_of(trace, holder) != "paladin" or not other


def valkyr_waves(trace: Trace) -> list[list[tuple[int, int, str, int, object]]]:
    """lk.valkyr's bucket, stun and slow spans, `(start, stop, rule, bot, valkyr)`, grouped by wave."""
    spans = []
    for guid, held in spans_of(trace, "lk.valkyr").items():
        for value, start, stop in held:
            rule, _, word = value.partition(" ")
            if rule in VALKYR_BUCKET_RULES + VALKYR_CONTROL_RULES and word:
                spans.append((start, stop, rule, guid, unit_of(trace, word) or word))
    waves: list[list] = []
    for span in sorted(spans, key=lambda span: span[0]):
        if not waves or span[0] - waves[-1][0][0] > VALKYR_WAVE_MS:
            waves.append([])
        waves[-1].append(span)
    return waves


def stood_ms(rows: list[tuple[int, list]], start: int, stop: int) -> int:
    """The ms inside `start` to `stop` the unit of `rows` stood still, in stretches of STAND_MIN_MS or more."""
    inside = [(when, row) for when, row in rows if start <= when <= stop]
    stretches: list[list[int]] = []
    for (when, row), (after, moved) in zip(inside, inside[1:]):
        if after <= when or dist2(row[1:3], moved[1:3]) * 1000 / (after - when) >= STAND_YD_S:
            continue
        if stretches and when - stretches[-1][1] <= STAND_JOIN_MS:
            stretches[-1][1] = after
        else:
            stretches.append([when, after])
    return sum(until - since for since, until in stretches if until - since >= STAND_MIN_MS)


def carry_rows(trace: Trace) -> list[dict]:
    """Per Val'kyr with a passenger, first seen first: `wave`, from first sightings VALKYR_WAVE_MS apart, its first
    passenger `g`, the carry's `t` and `stop`, her lowest health `hp` from the last snapshot before the let-go to
    FREED_LATE_MS after it, yards `r` from C at the let-go, `freed`, that at FREED_PCT or less, on normal, where she has
    to die, at FREED_NORMAL_PCT, `near`, freed within FREED_NEAR_YD of C, `hammer`, a Hammer of Justice on her within
    HAMMER_IN_MS of the grab, `stood`, the ms she stood still after her hover, `lived`, no death of the passenger's round the let-go, and `dealers`, the damage dealers
    alive as it began."""
    seen = valkyr_lives(trace)
    began: dict[int, tuple[int, int]] = {}
    for rec in trace.of("cast"):
        if rec.get("sp") == CARRY:
            began.setdefault(rec.get("tgt"), (rec["t"], rec.get("s")))
    ended: dict[int, list[int]] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") == CARRY and rec.get("r"):
            ended.setdefault(rec.get("d"), []).append(rec["t"])
    hammers = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast") if rec.get("sp") == HAMMER_OF_JUSTICE]
    deaths = [(rec["t"], rec.get("g")) for rec in trace.of("death")]
    dealers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    alive = alive_check(trace, dealers)
    limit = FREED_PCT if heroic(trace) else FREED_NORMAL_PCT
    out = []
    wave, born = 0, -math.inf
    for valkyr, rows in sorted(seen.items(), key=lambda item: item[1][0][0]):
        if rows[0][0] - born > VALKYR_WAVE_MS:
            wave, born = wave + 1, rows[0][0]
        if valkyr not in began:
            continue
        start, guid = began[valkyr]
        stop = next((when for when in ended.get(guid, []) if when > start), rows[-1][0])
        last, row = next(((when, row) for when, row in reversed(rows) if when <= stop), rows[0])
        far = dist2((row[1], row[2]), LK_CENTRE)
        health = min(row[SNAP_HEALTH] for when, row in rows if last <= when <= max(last, stop + FREED_LATE_MS))
        freed = health <= limit
        out.append({"valkyr": valkyr, "wave": wave, "g": guid, "role": trace.role(guid), "t": start, "stop": stop,
                    "hp": health, "r": far, "freed": freed, "near": freed and far <= FREED_NEAR_YD,
                    "hammer": any(target == valkyr and start <= when <= start + HAMMER_IN_MS
                                  for when, target in hammers),
                    "stood": stood_ms(rows, start + HOVER_MS, stop),
                    "dealers": sum(alive(dealer, start) for dealer in dealers),
                    "lived": not any(who == guid and stop - RIDER_LEAD_MS <= when <= stop + RIDER_DEATH_MS
                                     for when, who in deaths)})
    return out


def wave_at(carries: list[dict], when: int) -> int:
    """The number of the last wave grabbed by `when`, 0 before the first."""
    return max((row["wave"] for row in carries if row["t"] <= when), default=0)


def wave_row(trace: Trace) -> dict | None:
    """Round 58's figures, one pull that reached phase two: `past`, the health carriers lost past FREED_NEAR_YD from C;
    `infests`, `[in a carry, covered, died]` per Infest landing in phase two with COVER_ALIVE or more alive; `lust`, the
    phase and the wave of the first Heroism or Bloodlust, None without one; `waves`, the passengers alive per wave with
    FULL_WAVE carried; `camp`, the ms on CAMP_LEFTOVER in a carry; `opens`, `[casts, hit, died]` of the Soul Shrieks and
    Shockwaves in a carry and a stand there, both from LEFTOVER_LEAD_MS before to LEFTOVER_TAIL_MS after; `free`, his deaths then with a leftover add on him."""
    steps = icc.phase_steps(trace)
    if not any(value == "two" for value, _, _ in steps):
        return None
    carries = carry_rows(trace)

    def carried(when: int) -> bool:
        return any(row["t"] <= when < row["stop"] for row in carries)

    lives = valkyr_lives(trace)
    past = 0.0
    for row in carries:
        rows = [(when, unit) for when, unit in lives[row["valkyr"]] if row["t"] <= when <= row["stop"]]
        past += sum(max(before[SNAP_HEALTH] - after[SNAP_HEALTH], 0.0) / 100 * trace.maxhp.get(row["valkyr"], 0)
                    for (_, before), (_, after) in zip(rows, rows[1:])
                    if dist2(before[1:3], LK_CENTRE) > FREED_NEAR_YD)

    roster = roster_guids(trace)
    alive = alive_check(trace, roster)
    covered = {row["t"]: bool(row["covers"]) for row in cover_rows(trace)}
    infests = [[carried(row["land"]), covered.get(row["cast"], False), row["died"]] for row in infest_rows(trace)
               if phase_at(steps, row["land"]) == "two"
               and sum(alive(guid, row["land"]) for guid in roster) >= COVER_ALIVE]

    lusts = [when for when, _, _ in casts_named(trace, LUST_NAMES)]
    waves: dict[int, list[bool]] = {}
    for row in carries:
        waves.setdefault(row["wave"], []).append(row["lived"])

    roles = spans_of(trace, "lk.tank")
    camps = [(start, stop) for spans in spans_of(trace, "lk.stack").values() for value, start, stop in spans
             if value.startswith(CAMP_LEFTOVER)]
    stamps = [rec["t"] for rec in trace.of("snap") if carried(rec["t"])]
    camp = sum(min(after - when, SNAP_GAP_MS) for when, after in zip(stamps, stamps[1:])
               if any(start <= when < stop for start, stop in camps))
    casts = [(row, row["hit"]) for row in shriek_rows(trace)]
    casts += [(row, row["inside"] + row["cone"]) for row in shockwave_rows(trace)]
    opens = [0, 0, 0]
    for row, hit in casts:
        if all(any(start - LEFTOVER_LEAD_MS <= row["cast"] < stop + LEFTOVER_TAIL_MS for start, stop in spans)
               for spans in (camps, [(held["t"], held["stop"]) for held in carries])):
            opens = [opens[0] + 1, opens[1] + hit, opens[2] + row["died"]]
    held = {row[SNAP_VICTIM]: when for entry in (SHAMBLING_HORROR, RAGING_SPIRIT) for when, row in samples_of(trace, entry)
            if len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0 and row[SNAP_VICTIM] in roster
            and carried(when) and role_at(roles, row[SNAP_VICTIM], when) == "free"}
    free = sum(carried(rec["t"]) and 0 <= rec["t"] - held.get(rec["g"], -math.inf) <= SNAP_GAP_MS
               for rec in combat_deaths(trace))
    return {"past": past, "infests": infests, "camp": camp, "opens": opens, "free": free,
            "lust": (phase_at(steps, lusts[0]), wave_at(carries, lusts[0])) if lusts else None,
            "waves": {wave: sum(lived) for wave, lived in waves.items() if len(lived) >= FULL_WAVE}}


def wave_text(rows: list[dict]) -> list[str]:
    """Round 58's figures over `rows`' pulls."""
    count = max(len(rows), 1)
    told = []
    for name, wanted in (("in a carry", True), ("in the calm", False)):
        infests = [infest for row in rows for infest in row["infests"] if infest[0] is wanted]
        told.append(f"{name} {share(sum(row[1] for row in infests), len(infests))} of {len(infests)} covered,"
                    f" {sum(row[2] for row in infests)} died")
    lusts = collections.Counter(f"phase {row['lust'][0]}" + (f" wave {row['lust'][1]}" if row["lust"][0] == "two" else "")
                                if row["lust"] else "none" for row in rows)
    waves: dict[int, list[int]] = {}
    for row in rows:
        for wave, lived in row["waves"].items():
            waves.setdefault(wave, []).append(lived)
    alive = ", ".join(f"wave {wave} {sum(lived) / len(lived):.2f} in {len(lived)}" for wave, lived in sorted(waves.items()))
    casts, hit, died = (sum(row["opens"][index] for row in rows) for index in range(3))
    return [f"carriers past {FREED_NEAR_YD:.0f} yd lost {sum(row['past'] for row in rows) / count / 1e6:.2f}M a pull",
            f"phase two Infests with {COVER_ALIVE} or more alive: {'; '.join(told)}",
            f"first Bloodlust: {counted(lusts)}; passengers alive a wave of {FULL_WAVE}: {alive or '-'}",
            f"the free tank in a carry: {sum(row['camp'] for row in rows) / 1000 / count:.1f} s a pull at the camp with"
            f" leftover adds, their {casts} Soul Shrieks and Shockwaves hit {hit} past the victim, {died} died;"
            f" {sum(row['free'] for row in rows)} death(s) of his with one on him"]


def lost_over(drop: dict) -> bool:
    return drop["past"] and drop["back"] not in RETURNS


def ride_calls(trace: Trace, carries: list[dict]) -> dict[int, str]:
    """Per Val'kyr whose passenger could come back alone, what its `lk.alone` said last before she let it go."""
    spans = spans_of(trace, ALONE)
    out = {}
    for carry in carries:
        held = [value for value, start, stop in spans.get(carry["g"], [])
                if start <= carry["stop"] and stop > carry["t"] and not off(value)]
        if held:
            out[carry["valkyr"]] = held[-1]
    return out


def returns_row(trace: Trace) -> dict | None:
    """What decision 463 is judged by, one pull that reached phase two: `rides`, per carry its `wave`, `cls` for a
    damage dealing warlock, hunter or mage bot, `call` its `lk.alone`, `end` and `why`, a failed way back's reason, and
    `freed`; `six`, the living and his health as wave SIXTH is grabbed; and of the living hunters aiming at him with
    nobody carried `shots` and `ms`, their Steady Shots and time, `[under HUNTER_NEAR_YD of him, else]`, and `yards`."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos:
        return None
    carries = carry_rows(trace)
    calls = ride_calls(trace, carries)
    drops = valkyr_drops(trace)
    roster = roster_guids(trace)
    rides = []
    for carry in carries:
        drop = next((drop for drop in drops if drop["g"] == carry["g"]
                     and abs(drop["t"] - carry["stop"]) <= HELD_BREAK_MS), None)
        cls = class_of(trace, carry["g"])
        why = drop["back"] if drop and drop["past"] else None
        if not drop or not drop["past"]:
            end = "freed" if carry["lived"] else "dead before"
        elif why in RETURNS:
            end = why
        else:
            end = "alive" if drop["died"] is None else "dead"
        rides.append({"wave": carry["wave"], "call": calls.get(carry["valkyr"]), "end": end, "freed": carry["freed"],
                      "cls": cls if cls in RETURN_CLASSES and carry["role"] == "ranged"
                      and carry["g"] not in trace.humans else None,
                      "why": why.removeprefix("failed ") if why and end == "dead" else None})

    six = min((carry["t"] for carry in carries if carry["wave"] == SIXTH), default=None)
    alive = alive_check(trace, roster)
    hunters = {guid for guid in roster if class_of(trace, guid) == "hunter"}

    def calm(when: int) -> bool:
        return (any(start <= when < stop for start, stop in twos)
                and not any(carry["t"] <= when < carry["stop"] for carry in carries))

    snaps = [rec for rec in trace.of("snap") if hunters and calm(rec["t"])]
    shots, ms, yards = [0, 0], [0, 0], []
    stood: dict[int, list[tuple[int, int | None]]] = {guid: [] for guid in hunters}
    for rec, after in zip(snaps, snaps[1:]):
        rows = rec.get("u", [])
        him = next((row for row in rows if trace.entries.get(row[0]) == THE_LICH_KING), None)
        for row in rows:
            if row[0] not in hunters:
                continue
            on_him = him and len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0 and row[SNAP_VICTIM] == him[0]
            band = int(dist2(row[1:3], him[1:3]) >= HUNTER_NEAR_YD) if on_him else None
            stood[row[0]].append((rec["t"], band))
            if on_him:
                ms[band] += min(after["t"] - rec["t"], SNAP_GAP_MS)
                yards.append(dist2(row[1:3], him[1:3]))
    for when, guid, _ in casts_named(trace, STEADY_SHOT):
        last = next(((stamp, band) for stamp, band in reversed(stood.get(guid, [])) if stamp <= when), None)
        if last and last[1] is not None and when - last[0] <= SNAP_GAP_MS:
            shots[last[1]] += 1
    return {"rides": rides, "ms": ms, "yards": yards, "shots": shots,
            "six": None if six is None else (sum(alive(guid, six) for guid in roster),
                                             float(health_at(his_health(trace), six).rstrip("%").replace("?", "nan")))}


def returns_text(rows: list[dict]) -> list[str]:
    """Decision 463's figures over `rows`' pulls."""
    rides = [ride for row in rows for ride in row["rides"]]
    lines = []
    for cls in RETURN_CLASSES:
        own = [ride for ride in rides if ride["cls"] == cls]
        if not own:
            continue
        calls = collections.Counter(ride["call"].removeprefix("called ") for ride in own
                                    if ride["call"] and ride["call"].startswith("called"))
        alone = sum(ride["call"] in RETURNS for ride in own)
        fell = [ride for ride in own if ride["end"] in (*RETURNS, "dead", "alive")]
        back = sum(ride["end"] in RETURNS for ride in fell)
        whys = collections.Counter(ride["why"] or "no way back tried" for ride in fell if ride["end"] == "dead")
        lines.append(f"{cls}s carried: {len(own)}, {alone} left alone, {sum(calls.values())} called"
                     + (f" ({counted(calls)})" if calls else "")
                     + f"; {sum(ride['end'] == 'freed' for ride in own)} freed before, {len(fell)} dropped past the edge,"
                     f" {back} back on the floor ({share(back, len(fell))}), {sum(whys.values())} dead"
                     + (f" ({counted(whys)})" if whys else ""))
    count = max(len(rows), 1)
    dead = sum(ride["end"] == "dead" and ride["wave"] <= SIXTH for ride in rides)
    six = [row["six"] for row in rows if row["six"]]
    then = (f"{len(six)} pull(s) reach wave {SIXTH} with a median {median([up for up, _ in six])} alive and him at"
            f" {median([pct for _, pct in six]):.1f}%" if six else f"no pull reaches wave {SIXTH}")
    lines.append(f"deaths by a drop in waves 1 to {SIXTH}: {dead / count:.1f} a pull; {then}")

    waves: dict[tuple[int, int], list[dict]] = {}
    for index, row in enumerate(rows):
        for ride in row["rides"]:
            waves.setdefault((index, ride["wave"]), []).append(ride)
    told = []
    for name, wanted in (("beside one left alone", True), ("else", False)):
        others = [[ride["freed"] for ride in held if ride["call"] not in RETURNS] for held in waves.values()
                  if any(ride["call"] in RETURNS for ride in held) is wanted]
        freed = sum(map(sum, others))
        told.append(f"{name} {freed / len(others):.2f} of {sum(map(len, others)) / len(others):.2f} in {len(others)}"
                    if others else f"{name} -")
    lines.append(f"called passengers freed a wave: {', '.join(told)}")
    shots, ms = ([sum(row[key][band] for row in rows) for band in (0, 1)] for key in ("shots", "ms"))
    yards = [far for row in rows for far in row["yards"]]

    def rate(count: int, time: int) -> str:
        return f"{count * 60000 / time:.1f}" if time else "-"

    if yards:
        lines.append(f"hunters on him with nobody carried: {rate(sum(shots), sum(ms))} Steady Shots a minute"
                     f" ({rate(shots[0], ms[0])} under {HUNTER_NEAR_YD:.0f} yd, {rate(shots[1], ms[1])} from there on), a"
                     f" median {median(yards):.1f} yd from him,"
                     f" {share(sum(far < HUNTER_NEAR_YD for far in yards), len(yards))} under {HUNTER_NEAR_YD:.0f}")
    return lines


def carry_aims(trace: Trace, carries: list[dict]) -> collections.Counter:
    """The living damage dealers on foot, in snapshots while somebody is carried: `all`, on a `valkyr`, on the `one` the
    most of them are on, on `him`, and per role `melee` and `ranged` with those `melee walk` and `ranged walk`."""
    out: collections.Counter = collections.Counter()
    dealers = {guid: trace.role(guid) for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    for rec in trace.of("snap"):
        aboard = {row["g"] for row in carries if row["t"] <= rec["t"] < row["stop"]}
        if not aboard:
            continue
        on: collections.Counter = collections.Counter()
        for row in rec.get("u", []):
            if row[0] not in dealers or row[0] in aboard or len(row) <= SNAP_MOVING or row[SNAP_HEALTH] <= 0:
                continue
            role, target = dealers[row[0]], trace.entries.get(row[SNAP_VICTIM])
            out.update(["all", role] + ([f"{role} walk"] if row[SNAP_MOVING] else []))
            out["him"] += target == THE_LICH_KING
            if target == VALKYR_SHADOWGUARD:
                on[row[SNAP_VICTIM]] += 1
        out["valkyr"] += sum(on.values())
        out["one"] += max(on.values(), default=0)
    return out


def early_aims(trace: Trace) -> list[tuple[int, int]]:
    """Per Val'kyr wave, the living ranged damage dealers aiming at one of its own EARLY_AIM_MS after the first of them
    appears, and all of them."""
    waves: list[tuple[int, set[int]]] = []
    for when, valkyr in sorted((rows[0][0], valkyr) for valkyr, rows in valkyr_lives(trace).items()):
        if not waves or when - waves[-1][0] > VALKYR_WAVE_MS:
            waves.append((when, set()))
        waves[-1][1].add(valkyr)
    ranged = {guid for guid in roster_guids(trace) if trace.role(guid) == "ranged"}
    out = []
    for start, hers in waves:
        due = start + EARLY_AIM_MS
        snap = next((rec for rec in trace.of("snap") if due <= rec["t"] <= due + SNAP_GAP_MS), None)
        rows = [row for row in (snap or {}).get("u", []) if row[0] in ranged and len(row) > SNAP_VICTIM
                and row[SNAP_HEALTH] > 0]
        if rows:
            out.append((sum(row[SNAP_VICTIM] in hers for row in rows), len(rows)))
    return out


def valkyr_lives(trace: Trace) -> dict[int, list[tuple[int, list]]]:
    """Every Val'kyr's snapshots."""
    out: dict[int, list[tuple[int, list]]] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        if len(row) > SNAP_HEALTH:
            out.setdefault(row[0], []).append((when, row))
    return out


def fresh_losses(trace: Trace, entry: int, before: float) -> tuple[int, int]:
    """Of the adds of `entry` first seen FRESH_LEAD_MS or more before `before` that a tank held, how many went to
    somebody who is no tank within FRESH_LOSS_MS of that first sight, and all of them."""
    seen: dict[int, int] = {}
    held: set[int] = set()
    lost: set[int] = set()
    for when, row in samples_of(trace, entry):
        if len(row) <= SNAP_VICTIM:
            continue
        born = seen.setdefault(row[0], when)
        role = trace.role(row[SNAP_VICTIM]) if row[SNAP_VICTIM] else None
        if when > born + FRESH_LOSS_MS or born + FRESH_LEAD_MS >= before:
            continue
        if role == "tank":
            held.add(row[0])
        elif row[0] in held and role in ("melee", "ranged", "heal"):
            lost.add(row[0])
    return len(lost), len(held)


def wave_ready_row(trace: Trace) -> dict:
    """What decision 445 is judged by before the first Val'kyr wave, one pull: `dead`, the deaths before the first
    grab, None where nobody was grabbed, `shamblings` and `spirits` as fresh_losses counts them, and `early`."""
    first = min((rec["t"] for rec in trace.of("cast") if rec.get("sp") == CARRY), default=None)
    until = math.inf if first is None else first
    return {"dead": None if first is None else sum(rec["t"] < first for rec in combat_deaths(trace)),
            "shamblings": fresh_losses(trace, SHAMBLING_HORROR, until),
            "spirits": fresh_losses(trace, RAGING_SPIRIT, until), "early": early_aims(trace)}


def wave_ready_text(rows: list[dict]) -> list[str]:
    """Decision 445's figures before the first Val'kyr wave over `rows`' pulls."""
    dead = [row["dead"] for row in rows if row["dead"] is not None]
    lost = {key: [sum(row[key][index] for row in rows) for index in (0, 1)] for key in ("shamblings", "spirits")}
    aims = [aim for row in rows for aim in row["early"]]
    return [
        f"before the first Val'kyr wave: {sum(dead)} death(s) in {sum(bool(count) for count in dead)} of {len(dead)}"
        f" pull(s) that reached it; fresh adds lost by their tank within {FRESH_LOSS_MS // 1000} s:"
        f" {lost['shamblings'][0]} of {lost['shamblings'][1]} Shamblings, {lost['spirits'][0]} of {lost['spirits'][1]}"
        f" Raging Spirits",
        f"ranged aiming at a Val'kyr {EARLY_AIM_MS / 1000:.1f} s after a wave appears:"
        f" {share(sum(on for on, _ in aims), sum(whole for _, whole in aims))} in {len(aims)} wave(s)"]


def carry_row(trace: Trace) -> dict | None:
    """What decision 416 is judged by, one pull that reached phase two."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos:
        return None
    carries = carry_rows(trace)
    roster = roster_guids(trace)
    bursts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in BURST_SPELLS and rec.get("s") in roster
              and any(start <= rec["t"] < stop for start, stop in twos)]
    held = sum(any(row["t"] <= when < row["stop"] for row in carries) for when in bursts)
    return {"carries": carries, "aims": carry_aims(trace, carries), "bursts": (held, len(bursts) - held),
            "past": [trace.role(drop["g"]) for drop in valkyr_drops(trace) if drop["past"]]}


def dealers_text(rows: list[dict]) -> str:
    """Freed a wave by the damage dealers alive as it was grabbed, waves with FULL_WAVE carried, and the unfreed's time."""
    waves: dict[tuple[int, int], list[dict]] = {}
    for index, row in enumerate(rows):
        for carry in row["carries"]:
            waves.setdefault((index, carry["wave"]), []).append(carry)
    full = [carries for carries in waves.values() if len(carries) >= FULL_WAVE]
    told = []
    for least, most in zip(WAVE_DEALERS, (math.inf, *WAVE_DEALERS)):
        band = [carries for carries in full if least <= max(carry["dealers"] for carry in carries) < most]
        label = f"under {most}" if not least else f"{least} or more" if most == math.inf else f"{least} to {most - 1}"
        freed = sum(carry["freed"] for carries in band for carry in carries)
        told.append(f"{label} {f'{freed / len(band):.2f} in {len(band)}' if band else '-'}")
    kept = [(carry["stop"] - carry["t"]) / 1000 for row in rows for carry in row["carries"] if not carry["freed"]]
    return (f"Val'kyrs freed a wave by living damage dealers: {', '.join(told)}; the unfreed carried a median"
            f" {f'{median(kept):.1f} s' if kept else '-'}")


def carry_text(rows: list[dict]) -> list[str]:
    """Decision 416's figures over `rows`' pulls."""
    carries = [carry for row in rows for carry in row["carries"]]
    if not carries:
        return ["Val'kyrs: nobody carried"]
    waves = [[carry["freed"] for carry in row["carries"] if carry["wave"] == 1] for row in rows]
    first = [freed for wave in waves for freed in wave]
    by_pull = collections.Counter(sum(wave) for wave in waves if wave)
    past = [role for row in rows for role in row["past"]]
    aims = sum((row["aims"] for row in rows), collections.Counter())
    inside, outside = (sum(row["bursts"][index] for row in rows) for index in (0, 1))
    walking = ", ".join(f"{role} {share(aims[f'{role} walk'], aims[role])}" for role in ("melee", "ranged"))
    opening = [carry for carry in carries if carry["wave"] == 1]
    three = [carry for carry in carries if carry["wave"] <= 3]

    def stood(held: list[dict]) -> str:
        spans = [carry["stood"] / 1000 for carry in held]
        return f"{median(spans):.1f} s ({sum(spans) / len(spans):.1f} on average)" if spans else "-"

    return [
        f"Val'kyrs, first wave: {sum(first)} of {len(first)} freed; by pull "
        + ", ".join(f"{freed} in {pulls}" for freed, pulls in sorted(by_pull.items()))
        + f"; {sum(carry['lived'] for carry in opening)} passengers lived",
        f"Val'kyrs freed: {sum(carry['freed'] for carry in carries)} of {len(carries)},"
        f" {sum(carry['near'] for carry in carries)} within {FREED_NEAR_YD:.0f} yd of the middle,"
        f" {sum(carry['near'] for carry in opening)} of {len(opening)} in the first wave; no Hammer of Justice"
        f" within {HAMMER_IN_MS // 1000} s on {sum(not carry['hammer'] for carry in opening)} of {len(opening)} in the"
        f" first wave, {sum(not carry['hammer'] for carry in three)} of {len(three)} in the first three; stood still a"
        f" median {stood(opening)} in the first wave, {stood([carry for carry in carries if carry['wave'] > 1])} later",
        f"Val'kyrs, every wave: {len(past) / len(rows):.1f} a pull dropped past the edge"
        f" ({counted(collections.Counter(past))}), {sum(carry['lived'] for carry in carries)}"
        f" of {len(carries)} passengers lived; a median {median([(row['stop'] - row['t']) / 1000 for row in carries]):.1f}"
        f" s carried, she at a median {median([carry['hp'] for carry in carries]):.0f}% as she lets go",
        f"damage dealers while one is carried: {share(aims['valkyr'], aims['all'])} on a Val'kyr,"
        f" {share(aims['one'], aims['valkyr'])} of them on the same one, {share(aims['him'], aims['all'])} on him;"
        f" walking {walking}; damage cooldowns {inside / len(rows):.1f} a pull then, {outside / len(rows):.1f} else in"
        f" phase two",
        dealers_text(rows),
    ]


def flight_line(rows: list[tuple[int, list]], start: int, stop: int) -> tuple[float, float] | None:
    """The drop spot a carry from `start` to `stop` flies to by the way she moved, else the nearest to the grab."""
    flown = [row for when, row in rows if start - LINE_LOOK_MS <= when <= stop]
    if not flown:
        return None
    first, last = flown[0], flown[-1]
    if dist2((first[1], first[2]), (last[1], last[2])) < LINE_FLOWN_YD:
        return min(DROP_SPOTS, key=lambda spot: dist2(spot, (first[1], first[2])))
    way = math.atan2(last[2] - first[2], last[1] - first[1])
    return min(DROP_SPOTS, key=lambda spot: abs(math.remainder(
        math.atan2(spot[1] - first[2], spot[0] - first[1]) - way, math.tau)))


def full_waves(trace: Trace) -> list[dict]:
    """Per wave with FULL_WAVE carried: `lines`, how many drop spots they fly to, `freed`, and `apart`, the most yards
    between two of them at their grabs."""
    seen: dict[int, list[tuple[int, list]]] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        seen.setdefault(row[0], []).append((when, row))
    waves: dict[int, list[dict]] = {}
    for carry in carry_rows(trace):
        waves.setdefault(carry["wave"], []).append(carry)
    out = []
    for carries in waves.values():
        if len(carries) < FULL_WAVE:
            continue
        lines = {flight_line(seen[carry["valkyr"]], carry["t"], carry["stop"]) for carry in carries} - {None}
        spots = [spot for carry in carries for spot in [at(trace, carry["g"], carry["t"])] if spot]
        out.append({"lines": len(lines), "freed": sum(carry["freed"] for carry in carries),
                    "apart": max((dist2(one, other) for one in spots for other in spots), default=0.0)})
    return out


def walked(trace: Trace, roster: set[int], start: int, stop: int) -> float | None:
    """The yards a living member on foot walks from `start` to `stop`, a mean over them."""
    aboard = {row["g"] for row in carry_rows(trace) if row["t"] < stop and row["stop"] > start}
    was: dict[int, list] = {}
    yards: dict[int, float] = {}
    for rec in trace.of("snap"):
        if not start <= rec["t"] <= stop:
            continue
        for row in rec.get("u", []):
            if row[0] not in roster or row[0] in aboard or len(row) <= SNAP_HEALTH or row[SNAP_HEALTH] <= 0:
                continue
            if row[0] in was:
                yards[row[0]] = yards.get(row[0], 0.0) + dist2(was[row[0]], row[1:3])
            was[row[0]] = row[1:3]
    return sum(yards.values()) / len(yards) if yards else None


def defile_hits(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    return [rec for rec in trace.of("dmg") if rec.get("sp") in DEFILE and rec.get("d") in roster]


def defile_lands(trace: Trace) -> list[dict]:
    """Per Defile cast: `t`, its `land`, `others`, the members but its target hit in the DEFILE_FIRST_MS after it, and
    `yards`, what a member walked from DEFILE_BEFORE_MS before the cast to DEFILE_AFTER_MS after the landing."""
    roster = roster_guids(trace)
    puddles = defile_hits(trace)
    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in DEFILE_CAST:
            continue
        land = rec["t"] + (rec.get("ct") or DEFILE_CAST_MS)
        struck = {hit["d"] for hit in puddles if land <= hit["t"] <= land + DEFILE_FIRST_MS}
        out.append({"t": rec["t"], "land": land, "others": len(struck - {rec.get("tgt")}),
                    "yards": walked(trace, roster, rec["t"] - DEFILE_BEFORE_MS, land + DEFILE_AFTER_MS)})
    return out


def defile_starts(trace: Trace) -> list[tuple[bool, int]]:
    """Per Defile cast whose target walks off within DEFILE_START_MS: whether the cast caught it casting, and the ms from
    the cast to its first accepted defile walk."""
    casts: dict[int, list[tuple[int, int]]] = {}
    for rec in trace.of("cast"):
        if rec.get("ct") and not rec.get("tr"):
            casts.setdefault(rec.get("s"), []).append((rec["t"], rec["t"] + rec["ct"]))
    walks: dict[int, list[int]] = {}
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("by") == DEFILE_WALK:
            walks.setdefault(rec.get("g"), []).append(rec["t"])
    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in DEFILE_CAST:
            continue
        when, target = rec["t"], rec.get("tgt")
        first = next((at for at in walks.get(target, []) if when <= at <= when + DEFILE_START_MS), None)
        if first is not None:
            out.append((any(start <= when < stop for start, stop in casts.get(target, [])), first - when))
    return out


def defile_crowds(trace: Trace) -> list[dict]:
    """Per Defile cast: `t`, its `target`, `crowd`, the living members within CROWD_YD of it as the cast lands, and `by`,
    its own CARRIED_BACK ability from CROWD_LEAD_MS before the cast until then."""
    roster = roster_guids(trace)
    places = track(trace, roster, ("t", "x", "y", "hp"))
    stamps = {guid: [row[0] for row in rows] for guid, rows in places.items()}
    moves = [(rec["t"], rec["s"], CARRIED_BACK[rec["sp"]]) for rec in trace.of("cast") if rec.get("sp") in CARRIED_BACK]

    def at(guid: int, when: int) -> tuple | None:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return places[guid][index - 1] if index else None

    out = []
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if rec.get("sp") not in DEFILE_CAST or target not in roster:
            continue
        land = rec["t"] + (rec.get("ct") or DEFILE_CAST_MS)
        spot = at(target, land)
        near = [row for guid in roster - {target} if (row := at(guid, land)) and row[3] > 0
                and spot and dist2(row[1:3], spot[1:3]) < CROWD_YD]
        by = [name for when, guid, name in moves if guid == target and rec["t"] - CROWD_LEAD_MS <= when <= land]
        out.append({"t": rec["t"], "target": target, "crowd": len(near), "by": by[-1] if by else None})
    return out


def defile_crowd_text(rows: list[dict]) -> str:
    crowded = [row for row in rows if row["crowd"] >= CROWD]
    return (f"Defiles landing with {CROWD} or more members within {CROWD_YD:.0f} yd of the target: {len(crowded)} of"
            f" {len(rows)}, moved by its own"
            f" {counted(collections.Counter(row['by'] or 'nothing' for row in crowded))}")


def defile_start_text(rows: list[list[tuple[bool, int]]]) -> str:
    starts = {busy: [ms for row in rows for caught, ms in row if caught == busy] for busy in (True, False)}
    told = [f"{len(late)} caught casting a median {median(late):.0f} ms after it, {max(late)} at most" if busy else
            f"the other {len(late)} after {median(late):.0f} ms" for busy, late in starts.items() if late]
    return f"Defile targets start their run: {', '.join(told) or 'none'}"


def still_row(trace: Trace) -> dict | None:
    """What decision 433's second build is judged by, one pull that reached phase two."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos:
        return None

    def inside(when: int) -> bool:
        return any(start <= when < stop for start, stop in twos)

    puddles = [rec for rec in defile_hits(trace) if inside(rec["t"])]
    defiles = [land for land in defile_lands(trace) if inside(land["t"]) and inside(land["land"] + DEFILE_AFTER_MS)]
    siphoners: dict[int, int] = collections.Counter()
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        if inside(when) and row[3] >= SIPHON_Z and row[SNAP_HEALTH] > 0:
            siphoners[when] += 1
    stamps = [rec["t"] for rec in trace.of("snap") if inside(rec["t"])]
    crowded = [when for when in stamps if siphoners[when] > SIPHONERS_MANY]
    infests = [row for row in infest_rows(trace) if inside(row["land"])]
    his = [(when, row[0], row[SNAP_HEALTH]) for when, row in samples_of(trace, THE_LICH_KING) if inside(when)]
    lost = sum(max(before[2] - after[2], 0.0) for before, after in zip(his, his[1:]))
    gaps = {when: min(after - when, SNAP_GAP_MS) for when, after in zip(stamps, stamps[1:])}
    return {"waves": full_waves(trace), "defiles": defiles, "puddles": len(puddles),
            "killed": sum(any(hit["d"] == death.get("g") and 0 <= death["t"] - hit["t"] <= DEFILE_KILLS_MS
                              for hit in puddles) for death in combat_deaths(trace)),
            "damage": lost / 100 * trace.maxhp.get(his[0][1], 0) if his else 0.0,
            "ms": sum(stop - start for start, stop in twos), "crowded": sum(gaps.get(when, 0) for when in crowded),
            "infests": [(row["died"], any(abs(when - row["land"]) <= SNAP_GAP_MS for when in crowded)) for row in infests],
            "tanks": sum(death["up"] for death in tank_deaths(trace, "two")[0])}


def siphoner_row(trace: Trace) -> dict | None:
    """Decision 463's second round, one heroic pull that reached phase two: `bands`, `[ms, damage on him]` between waves by the
    siphoners up; `aims`, the living ranged damage dealers' snapshots there with a target and those on a siphoner; `kills` and
    `early`, Life Siphon's, and those with COVER_ALIVE or more alive."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos or not heroic(trace):
        return None

    roster = roster_guids(trace)
    ranged = {guid for guid in roster if trace.role(guid) == "ranged"}
    bands = {least: [0, 0.0] for least, _ in SIPHONER_BANDS}
    aims = [0, 0]
    before = None
    for rec in trace.of("snap"):
        if not any(start <= rec["t"] < stop for start, stop in twos):
            before = None
            continue
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0]
        his = next((row for row in rows if trace.entries.get(row[0]) == THE_LICH_KING), None)
        valkyrs = [row for row in rows if trace.entries.get(row[0]) == VALKYR_SHADOWGUARD]
        siphoners = {row[0] for row in valkyrs if row[3] >= SIPHON_Z}
        if not his or len(siphoners) < len(valkyrs):
            before = None
            continue
        if before and rec["t"] - before[0] <= SNAP_GAP_MS:
            band = bands[max(least for least in bands if least <= len(siphoners))]
            band[0] += rec["t"] - before[0]
            band[1] += max(before[1] - his[SNAP_HEALTH], 0.0) / 100 * trace.maxhp.get(his[0], 0)
        before = (rec["t"], his[SNAP_HEALTH])
        targets = [row[SNAP_VICTIM] for row in rows if row[0] in ranged and row[SNAP_VICTIM]] if siphoners else []
        aims = [aims[0] + len(targets), aims[1] + sum(target in siphoners for target in targets)]

    alive = alive_check(trace, roster)
    kills = [sum(alive(guid, rec["t"]) for guid in roster) >= COVER_ALIVE
             for rec in combat_deaths(trace) if last_blow(rec) in LIFE_SIPHON and rec["g"] in roster]
    return {"bands": bands, "aims": aims, "kills": len(kills), "early": sum(kills)}


def siphoner_text(rows: list[dict]) -> str:
    told = []
    for least, name in SIPHONER_BANDS:
        ms, lost = (sum(row["bands"][least][index] for row in rows) for index in (0, 1))
        told.append(f"{name} {f'{lost / ms:.0f}k' if ms else '-'} ({ms / 60000:.1f} min)")
    every, on = (sum(row["aims"][index] for row in rows) for index in (0, 1))
    return (f"phase two between waves, damage a second on him by siphoners up: {', '.join(told)}; ranged aim at a siphoner"
            f" {share(on, every)}; Life Siphon kills {sum(row['kills'] for row in rows)},"
            f" {sum(row['early'] for row in rows)} with {COVER_ALIVE} or more alive")


def owed_carries(trace: Trace) -> list[dict]:
    """`carry_rows` whose passenger the raid has to free, so not one left alone with its own way back."""
    carries = carry_rows(trace)
    calls = ride_calls(trace, carries)
    return [carry for carry in carries if calls.get(carry["valkyr"]) not in RETURNS]


def area_row(trace: Trace) -> dict | None:
    """What round 74 is judged by, one pull that reached phase two: `ms`, its length, `won`, the second winter ended it,
    `calm`, its ms with no Val'kyr to be freed coming or carried; `casts`, `(class, calm, siphoners within AREA_REACH_YD of
    him, leftover adds alive)` per AREA_SPELLS cast of a damage dealer; and `waves`, per wave with somebody to free grabbed
    at LAST_WAVE_PCT or less `pct`, his health then, `ignored`, never in lk.focus, `ms` from the grab to the phase's end and
    `dead`, its passengers that did not live."""
    steps = icc.phase_steps(trace)
    twos = [(start, stop) for value, start, stop in steps if value == "two"]
    if not twos:
        return None

    owed = owed_carries(trace)

    def calm(when: int) -> bool:
        return not any(carry["t"] - VALKYR_COMES_MS <= when < carry["stop"] for carry in owed)

    dealers = {guid: class_of(trace, guid) for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    stamps, seen = [], []
    for rec in trace.of("snap"):
        if not any(start <= rec["t"] < stop for start, stop in twos):
            continue
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0]
        his = next((row for row in rows if trace.entries.get(row[0]) == THE_LICH_KING), None)
        near = sum(trace.entries.get(row[0]) == VALKYR_SHADOWGUARD and row[3] >= SIPHON_Z
                   and math.dist(row[1:4], his[1:4]) <= AREA_REACH_YD for row in rows) if his else 0
        adds = sum(trace.entries.get(row[0]) in (SHAMBLING_HORROR, RAGING_SPIRIT, DRUDGE_GHOUL) for row in rows)
        stamps.append(rec["t"])
        seen.append((near, adds, his[SNAP_HEALTH] if his else None))

    def seen_at(when: int) -> tuple[int, int, float | None]:
        index = bisect.bisect_right(stamps, when)
        return seen[index - 1] if index else (0, 0, None)

    casts = [(dealers[rec["s"]], calm(rec["t"]), *seen_at(rec["t"])[:2]) for rec in trace.of("cast")
             if rec.get("s") in dealers and not rec.get("tr") and trace.spells.get(rec.get("sp"), "") in AREA_SPELLS
             and any(start <= rec["t"] < stop for start, stop in twos)]
    end = twos[-1][1]
    called = {unit_of(trace, value) for value, _, _ in latch_spans(trace, "lk.focus", icc.pull_end(trace))
              if not off(value)}
    waves = []
    for number in sorted({carry["wave"] for carry in owed}):
        own = [carry for carry in owed if carry["wave"] == number]
        first = min(carry["t"] for carry in own)
        pct = seen_at(first)[2]
        if pct is not None and pct <= LAST_WAVE_PCT and first < end:
            waves.append({"pct": pct, "ignored": not any(carry["valkyr"] in called for carry in own), "ms": end - first,
                          "dead": sum(not carry["lived"] for carry in own)})
    return {"ms": sum(stop - start for start, stop in twos), "won": any(value == "winter2" for value, _, _ in steps),
            "calm": sum(min(after - when, SNAP_GAP_MS) for when, after in zip(stamps, stamps[1:]) if calm(when)),
            "casts": casts, "waves": waves}


def area_text(rows: list[dict]) -> list[str]:
    """Round 74's figures over `rows`' pulls."""
    count = max(len(rows), 1)
    won = [row["ms"] / 1000 for row in rows if row["won"]]
    casts = [cast for row in rows for cast in row["casts"]]
    calm = [cast for cast in casts if cast[1]]
    minutes = max(sum(row["calm"] for row in rows) / 60000, 1 / 60)
    classes = collections.Counter(cast[0] for cast in calm)
    told = ", ".join(f"{name} {seen / count:.1f}" for name, seen in classes.most_common())
    lines = [f"phase two's length: {f'a median {median(won):.0f} s, {sum(won) / len(won):.0f} on average,' if won else '-'}"
             f" in the {len(won)} of {len(rows)} pull(s) the second winter ends it in",
             f"phase two area spells, nobody to be freed coming or carried: {len(calm) / count:.1f} a pull"
             f" ({told or 'none'}), {len(calm) / minutes:.1f} a minute; {share(sum(cast[2] >= 2 for cast in calm), len(calm))}"
             f" with two or more siphoners within {AREA_REACH_YD:.0f} yd of him, {sum(cast[3] > 0 for cast in calm)} with a"
             f" leftover add alive; else {(len(casts) - len(calm)) / count:.1f} a pull"]
    waves = [(wave, row["won"]) for row in rows for wave in row["waves"]]
    parts = []
    for name, held in ((f"ignored at {PUSH_PCT}% or less", [pair for pair in waves if pair[0]["ignored"]
                                                             and pair[0]["pct"] <= PUSH_PCT]),
                       ("ignored above it", [pair for pair in waves if pair[0]["ignored"] and pair[0]["pct"] > PUSH_PCT]),
                       ("fought", [pair for pair in waves if not pair[0]["ignored"]])):
        times = [wave["ms"] / 1000 for wave, over in held if over]
        dead = sum(wave["dead"] for wave, _ in held)
        parts.append(f"{name} {len(held)}" + (f", {f'a median {median(times):.0f} s to the winter, ' if times else ''}"
                                              f"{dead} dead ({dead / len(held):.2f} each)" if held else ""))
    return [*lines, f"Val'kyr waves grabbed at {LAST_WAVE_PCT}% or less with somebody to free: {'; '.join(parts)}"]


def still_text(rows: list[dict]) -> list[str]:
    """Decision 433's second build over `rows`' pulls."""
    waves = [wave for row in rows for wave in row["waves"]]
    defiles = [defile for row in rows for defile in row["defiles"]]
    minutes = max(sum(row["ms"] for row in rows) / 60000, 1 / 60)
    crowded = sum(row["crowded"] for row in rows) / 60000
    numbers: dict[int, list[int]] = {}
    for row in rows:
        for number, (died, _) in enumerate(row["infests"], 1):
            numbers.setdefault(number, []).append(died)
    died = sum(sum(deaths) for deaths in numbers.values())
    thick = sum(count for row in rows for count, many in row["infests"] if many)
    lines = []
    if waves:
        lines.append(f"Val'kyr waves with {FULL_WAVE} carried: {share(sum(wave['lines'] == 1 for wave in waves), len(waves))}"
                     f" of {len(waves)} on one line, {sum(wave['freed'] for wave in waves) / len(waves):.2f} freed a wave,"
                     f" the grabbed a median {median([wave['apart'] for wave in waves]):.1f} yd apart")
    yards = [defile["yards"] for defile in defiles if defile["yards"] is not None]
    if defiles:
        lines.append(f"phase two Defiles: {len(defiles)}, {sum(defile['others'] for defile in defiles) / len(defiles):.2f}"
                     f" others hit as one lands, {sum(yards) / max(len(yards), 1):.0f} yd walked a member round it; puddles"
                     f" hit {sum(row['puddles'] for row in rows) / len(defiles):.1f} times a Defile and killed"
                     f" {sum(row['killed'] for row in rows)}")
    lines.append(f"phase two: {sum(row['damage'] for row in rows) / minutes / 60000:.0f}k damage a second on him;"
                 f" {sum(row['tanks'] for row in rows) / minutes:.2f} tank deaths a minute; Infest deaths"
                 f" {died / minutes:.2f} a minute, {f'{thick / crowded:.2f}' if crowded else '-'} with more than"
                 f" {SIPHONERS_MANY} siphoners up ({crowded:.1f} min)")
    if numbers:
        lines.append("phase two Infest deaths by number: "
                     + ", ".join(f"{number}: {sum(deaths)} in {len(deaths)}" for number, deaths in sorted(numbers.items())))
    return lines


def guide_focus(trace: Trace) -> tuple[str, bool | None]:
    aims = carry_aims(trace, carry_rows(trace))
    if not aims["valkyr"]:
        return "nobody on a Val'kyr with a passenger", None
    return (f"{share(aims['one'], aims['valkyr'])} of the damage dealers on a Val'kyr on the same one",
            aims["one"] >= FOCUS_SHARE * aims["valkyr"])


def guide_freed(trace: Trace) -> tuple[str, bool | None]:
    first = [row for row in carry_rows(trace) if row["wave"] == 1]
    if not first:
        return "nobody carried", None
    calls = ride_calls(trace, first)
    called = [row for row in first if calls.get(row["valkyr"]) not in RETURNS]
    freed = sum(row["freed"] for row in called)
    alone = f", {len(first) - len(called)} left alone" if len(called) < len(first) else ""
    return (f"{freed} of the first wave's {len(called)} freed{alone}",
            freed >= (min(1, len(called)) if heroic(trace) else len(called)))


def guide_over_edge(trace: Trace) -> tuple[str, bool | None]:
    rows = carry_rows(trace)
    if not rows:
        return "nobody carried", None
    past = sum(lost_over(drop) for drop in valkyr_drops(trace))
    return f"{past} dropped past the edge, {len(rows)} carried", past <= OVER_EDGE


def guide_valkyr_drops(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    if "two" not in {value for value, _, _ in steps}:
        return "phase two not reached", None
    roster = roster_guids(trace)
    rows: dict[int, list] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in roster:
                rows.setdefault(row[0], []).append((rec["t"], row))
    dropped = []
    for rec in trace.of("death"):
        if phase_at(steps, rec["t"]) != "two":
            continue
        before = [row for when, row in rows.get(rec.get("g"), []) if when <= rec["t"]]
        if before and (before[-1][3] < FLOOR_Z
                       or math.hypot(before[-1][1] - LK_CENTRE[0], before[-1][2] - LK_CENTRE[1]) > DROP_REACH_YD):
            dropped.append(rec.get("g"))
    names = f" ({icc.named(trace, set(dropped))})" if dropped else ""
    return f"{len(dropped)} died off the platform in phase two{names}", not dropped


def guide_push(trace: Trace) -> tuple[str, bool | None]:
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    health = [(when, row[SNAP_HEALTH]) for when, row in samples_of(trace, THE_LICH_KING) if len(row) > SNAP_HEALTH]
    for start, stop in twos:
        low = next((when for when, pct in health if start <= when < stop and pct <= PUSH_PCT), None)
        if low is None:
            continue
        after = [row for row in carry_rows(trace) if row["t"] < stop and row["stop"] > low]
        lost = sum(not row["lived"] for row in after)
        return (f"{PUSH_PCT}% at {clock(low)}, phase two over {(stop - low) / 1000:.1f} s later; "
                f"{lost} of the {len(after)} still carried then or after dead"), not lost
    return f"phase two never reached {PUSH_PCT}%", None


def guide_side(trace: Trace) -> tuple[str, bool | None]:
    threes = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "three"]
    yards = [math.hypot(row[1] - LK_CENTRE[0], row[2] - LK_CENTRE[1]) for when, row in samples_of(trace, THE_LICH_KING)
             if any(start <= when < stop for start, stop in threes)]
    if not yards:
        return "phase three not reached", None
    return f"him a median {median(yards):.1f} yd from C in phase three", median(yards) >= SIDE_MIN_YD


def guide_healers(trace: Trace) -> tuple[str, bool | None]:
    spans = spans_of(trace, "lk.healer")
    if not spans:
        return "lk.healer named no healer", None
    tanks = tank_guids(trace)
    healed = {"1": collections.Counter(), "3": collections.Counter()}
    for rec in trace.of("heal"):
        role = next((value for value, start, stop in spans.get(rec.get("s"), []) if start <= rec["t"] < stop), None)
        if role in healed:
            healed[role][rec.get("d") in tanks] += max(0, rec.get("a", 0) - rec.get("oh", 0))
    shares = {role: counts[role == "1"] / sum(counts.values()) for role, counts in healed.items()
              if sum(counts.values())}
    if not shares:
        return "no heal from a tank or raid healer", None
    said = ", ".join(f"{HEALER_ROLES[role]} healers {share:.0%} on {'tanks' if role == '1' else 'the rest'}"
                     for role, share in sorted(shares.items()))
    return said, all(share >= HEAL_SHARE for share in shares.values())


def guide_soulstones(trace: Trace) -> tuple[str, bool | None]:
    held = {rec.get("d") for rec in trace.of("aura") if rec.get("sp") in SOULSTONES}
    held |= {rec.get("g") for rec in trace.of("death")
             if any(entry and entry[0] in SOULSTONES for entry in rec.get("auras") or [])}
    held &= roster_guids(trace)
    if not held:
        return "no soulstone seen", None
    tanks = tank_guids(trace)
    stray = {guid for guid in held if guid not in tanks and trace.role(guid) != "heal"}
    names = f" ({icc.named(trace, stray)})" if stray else ""
    return f"stones on {len(held)} member(s), {len(stray)} off the tanks and healers{names}", not stray


def guide_ghouls(trace: Trace) -> tuple[str, bool | None]:
    seen = last_seen(trace, DRUDGE_GHOUL)
    if not seen:
        return "no Drudge Ghoul", None
    end = icc.pull_end(trace)
    killed = sum(when + SHAMBLING_GONE_MS < end for when in seen.values())
    return f"{killed} of {len(seen)} Drudge Ghouls gone before the end", killed * 2 >= len(seen)


def guide_add_tank(trace: Trace) -> tuple[str, bool | None]:
    rows = shockwave_rows(trace)
    if not rows:
        return "no Shockwave cast", None
    hits = sum(row["inside"] + row["cone"] for row in rows)
    died = sum(row["died"] for row in rows)
    return f"{died} died of {hits} Shockwave hits past the victim over {len(rows)} casts", died == 0


def holder_turns(trace: Trace) -> list[tuple[int, int]]:
    steps = icc.phase_steps(trace)
    tanks = spans_of(trace, "lk.tank")
    deaths: dict[int, list[int]] = {}
    for rec in trace.of("death"):
        deaths.setdefault(rec.get("g"), []).append(rec["t"])

    def role(guid: int, when: int) -> str | None:
        return next((value for value, start, stop in tanks.get(guid, []) if start <= when < stop), None)

    turns = []
    for unit, seq in shambling_victims(trace).items():
        seq = sorted(seq)
        for (before, was), (when, now) in zip(seq, seq[1:]):
            if (phase_at(steps, when) == "one" and was and now and was != now
                    and role(was, before) == "2" and role(now, when) == "1"
                    and not any(before <= died <= when for died in deaths.get(was, []))):
                turns.append((when, unit))
    return turns


def guide_holder_adds(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    if not any(phase_at(steps, when) == "one" for when, _ in samples_of(trace, SHAMBLING_HORROR)):
        return "no Shambling in phase one", None
    turns = holder_turns(trace)
    return f"{len(turns)} Shambling turn(s) from the free tank onto the holder in phase one", not turns


def guide_winter_adds(trace: Trace) -> tuple[str, bool | None]:
    first = first_winter(trace)
    if first is None:
        return "first winter not reached", None
    rows = leftover_rows(trace, first)
    loose = sum(1 for row in rows if row["other"])
    later = sum(1 for row in rows if row["later"])
    return (f"{len(rows)} Shambling(s) alive into the first winter, {loose} on anyone but a tank there,"
            f" {later} alive into phase two"), not loose and not later


def valkyr_sightings(trace: Trace) -> dict[int, list]:
    """Per snapshot stamp, the rows of the living Val'kyrs in it."""
    out: dict[int, list] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0:
            out.setdefault(when, []).append(row)
    return out


def guide_drag(trace: Trace) -> tuple[str, bool | None]:
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    sightings = valkyr_sightings(trace)
    called = [(unit_of(trace, value), start, stop) for value, start, stop
              in latch_spans(trace, "lk.focus", icc.pull_end(trace)) if not off(value)]
    yards = []
    for when, row in samples_of(trace, THE_LICH_KING):
        if when not in sightings or not any(start <= when < stop for start, stop in twos):
            continue
        focus = next((unit for unit, start, stop in called if start <= when < stop), None)
        hers = [other for other in sightings[when] if other[0] == focus] or sightings[when]
        yards.append(min(dist2(row[1:3], other[1:3]) for other in hers))
    if not yards:
        return "no Val'kyr seen beside him in phase two", None
    return (f"him a median {median(yards):.1f} yd from the Val'kyr called, else the nearest, in phase two",
            median(yards) <= DRAG_YD)


def guide_edge_casters(trace: Trace) -> tuple[str, bool | None]:
    roster = roster_guids(trace)
    casters = {guid for guid in roster if class_of(trace, guid) in ("warlock", "hunter")}
    if not casters:
        return "no warlock or hunter", None
    born: dict[int, int] = {}
    seen: dict[int, int] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        born.setdefault(row[0], when)
        seen[row[0]] = when
    waves: list[list[int]] = []
    for unit in sorted(born, key=born.get):
        if not waves or born[unit] - waves[-1][0] > VALKYR_WAVE_MS:
            waves.append([born[unit], seen[unit]])
        waves[-1][1] = max(waves[-1][1], seen[unit])
    if not waves:
        return "no Val'kyr seen", None
    end = icc.pull_end(trace)
    alive = alive_check(trace, casters)
    walks = [start for spans in spans_of(trace, "lk.valkyr").values() for value, start, _ in spans
             if rule_of(value) == "edge"]
    judged = [(start, stop) for start, stop in waves
              if stop + EDGE_BACK_MS <= end and any(alive(guid, stop) for guid in casters)
              and any(start <= when <= stop for when in walks)]
    skipped = len(waves) - len(judged)
    tail = f" ({skipped} cut off by the wipe, without a walk out or with no warlock or hunter left)" if skipped else ""
    if not judged:
        return f"no Val'kyr wave to judge{tail}", None
    fell = [(drop["g"], drop["t"]) for drop in valkyr_drops(trace) if drop["past"]]
    backs = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in EDGE_RETURNS and rec.get("s") in roster
             and not any(rec["s"] == guid and when <= rec["t"] <= when + FALL_MS for guid, when in fell)]
    covered = sum(any(start <= when <= stop + EDGE_BACK_MS for when in backs) for start, stop in judged)
    return (f"{covered} of {len(judged)} Val'kyr waves with a Circle Teleport or Disengage back{tail}",
            covered == len(judged))


def guide_edge_walk(trace: Trace) -> tuple[str, bool | None]:
    low = next(((when, row) for when, row in samples_of(trace, THE_LICH_KING)
                if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] <= EDGE_WALK_PCT), None)
    if low is None:
        return f"never at {EDGE_WALK_PCT}%", None
    when, row = low
    yards = math.hypot(row[1] - LK_CENTRE[0], row[2] - LK_CENTRE[1])
    return f"him {yards:.1f} yd from C at {EDGE_WALK_PCT}% ({clock(when)})", yards >= EDGE_WALK_YD


def guide_defile_others(trace: Trace) -> tuple[str, bool | None]:
    others = [land["others"] for land in defile_lands(trace)]
    if not others:
        return "no Defile cast", None
    return (f"{sum(others)} others hit as {len(others)} Defile(s) land", sum(others) <= DEFILE_OTHERS * len(others))


def guide_sacrifice(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    waves = sorted(rec["t"] for rec in trace.of("cast")
                   if rec.get("sp") in VILE_SPIRITS and phase_at(steps, rec["t"]) == "three")
    if not waves:
        return "no Vile Spirits in phase three", None
    roster = roster_guids(trace)
    if not any(class_of(trace, guid) == "paladin" for guid in roster):
        return "no paladin", None
    sacrifices = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in DIVINE_SACRIFICE and rec.get("s") in roster]
    bounds = [*waves[1:], icc.pull_end(trace)]
    covered = sum(any(start <= when < stop for when in sacrifices) for start, stop in zip(waves, bounds))
    return f"{covered} of {len(waves)} Vile Spirits waves with a Divine Sacrifice", covered > 0


def guide_nitro(trace: Trace) -> tuple[str, bool | None]:
    roster = roster_guids(trace)
    boosts = [rec for rec in trace.of("cast") if rec.get("sp") in NITRO_BOOSTS and rec.get("s") in roster]
    if not boosts:
        return "no Nitro Boosts", None
    end = icc.pull_end(trace)
    plagues: dict[int, list[list[int]]] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") not in NECROTIC_PLAGUE:
            continue
        spans = plagues.setdefault(rec.get("d"), [])
        if not rec.get("r"):
            spans.append([rec["t"], end])
        elif spans:
            spans[-1][1] = rec["t"]
    defiles = [(rec.get("tgt"), rec["t"]) for rec in trace.of("cast") if rec.get("sp") in DEFILE_CAST]
    steps = icc.phase_steps(trace)
    why: collections.Counter = collections.Counter()
    for rec in boosts:
        guid, when = rec["s"], rec["t"]
        if phase_at(steps, when) in WINTERS:
            why["winter"] += 1
        elif any(start <= when <= stop for start, stop in plagues.get(guid, [])):
            why["plague"] += 1
        elif any(target == guid and cast <= when <= cast + DEFILE_CAST_MS + DEFILE_TAIL_MS
                 for target, cast in defiles):
            why["Defile"] += 1
        else:
            why["other"] += 1
    return (f"{len(boosts)} Nitro Boosts: winter {why['winter']}, plague {why['plague']}, "
            f"Defile {why['Defile']}, other {why['other']}"), why["other"] == 0


def plague_landing(trace: Trace, carrier: int, when: int, adds: set[int], alive,
                   caught: list[tuple[int, int]]) -> tuple[bool, int | None]:
    member = next((guid for stamp, guid in caught if when <= stamp <= when + PLAGUE_LAND_MS and guid != carrier), None)
    if member is not None:
        return True, member
    origin = at(trace, carrier, when, NEAREST, PLAGUE_SAMPLE_MS)
    if origin is None:
        return False, None
    best = None
    for guid in adds:
        if guid == carrier or not alive(guid, when):
            continue
        spot = at(trace, guid, when, NEAREST, PLAGUE_SAMPLE_MS)
        gap = dist2(origin, spot) if spot else None
        reach = PLAGUE_JUMP_YD + PLAGUE_ADD_REACH[trace.entries[guid]]
        if gap is not None and gap <= reach and (best is None or gap < best[0]):
            best = (gap, guid)
    return True, best[1] if best else None


def pile_gap(trace: Trace, carrier: int, when: int, adds: set[int], alive,
             victims: dict[int, list[tuple[int, int]]], tanks: dict) -> float | None:
    origin = at(trace, carrier, when, NEAREST, PLAGUE_SAMPLE_MS)
    if origin is None:
        return None
    spots = []
    for guid in adds:
        spot = at(trace, guid, when, NEAREST, PLAGUE_SAMPLE_MS) if alive(guid, when) else None
        if spot:
            victim = next((held for stamp, held in reversed(victims.get(guid, [])) if stamp <= when), 0)
            spots.append((spot, role_at(tanks, victim, when) == "free"))
    pile = [spot for spot, held in spots if held] or [spot for spot, _ in spots]
    return min((dist2(origin, spot) for spot in pile), default=None)


def guide_plague(trace: Trace) -> tuple[str, bool | None]:
    rows = plague_rows(trace)
    if not rows:
        return "no phase one Necrotic Plague", None
    onto = collections.Counter(row["onto"] for row in rows)
    far = [row for row in rows if row["kind"] == "far"]
    return (f"{len(rows)} plagues: {onto['add']} onto an add, {onto['member']} onto a member, {len(far)} far"
            f" ({sum(1 for row in far if row['ok'])} onto nobody)", all(row["ok"] for row in rows))


def plague_rows(trace: Trace) -> list[dict]:
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace)
    fresh = sorted((rec["t"], rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("sp") in NECROTIC_PLAGUE and rec.get("tgt") in roster and phase_at(steps, rec["t"]) == "one")
    removed: dict[int, list[int]] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") in NECROTIC_PLAGUE and rec.get("r") and rec.get("d") in roster:
            removed.setdefault(rec["d"], []).append(rec["t"])
    caught = sorted((rec["t"], rec["d"]) for rec in trace.of("aura")
                    if rec.get("sp") in PLAGUE_JUMPED and not rec.get("r") and rec.get("d") in roster)
    adds = {guid for guid, entry in trace.entries.items() if entry in (SHAMBLING_HORROR, DRUDGE_GHOUL)}
    alive = alive_check(trace, adds)
    victims = victims_of(trace, (SHAMBLING_HORROR, DRUDGE_GHOUL))
    tanks = spans_of(trace, "lk.tank")
    rows = []
    for when, carrier in fresh:
        end = next((stamp for stamp in removed.get(carrier, []) if stamp >= when), None)
        sampled, landing = (plague_landing(trace, carrier, end, adds, alive, caught) if end is not None
                            else (False, None))
        gap = pile_gap(trace, carrier, when, adds, alive, victims, tanks)
        onto = "add" if landing in adds else "member" if landing in roster else "nobody" if sampled else "unsampled"
        if gap is not None and gap > PLAGUE_FAR_YD:
            kind, ok = "far", onto == "nobody"
        else:
            kind, ok = "pile", onto == "add"
        apart = None
        if landing:
            here, there = at(trace, carrier, end, NEAREST, PLAGUE_SAMPLE_MS), at(trace, landing, end, NEAREST,
                                                                               PLAGUE_SAMPLE_MS)
            apart = dist2(here, there) if here and there else None
        rows.append({"cast": when, "carrier": carrier, "kind": kind, "end": end, "landing": landing,
                     "onto": onto, "apart": apart, "ok": ok})
    return rows


PLAGUE_ENDS = ("ghoul", "Shambling", "member", "lost", "open")


def plague_ends(trace: Trace) -> collections.Counter:
    """Per phase one plague in `plague_rows`, where it ended: `ghoul`, `Shambling`, `member`, `lost` (onto
    nobody) or `open` (never removed, or no snapshot at its end)."""
    ends: collections.Counter = collections.Counter()
    for row in plague_rows(trace):
        if row["onto"] == "add":
            ends["ghoul" if trace.entries.get(row["landing"]) == DRUDGE_GHOUL else "Shambling"] += 1
        else:
            ends[{"member": "member", "nobody": "lost"}.get(row["onto"], "open")] += 1
    return ends


def guide_plague_ends(trace: Trace) -> tuple[str, bool | None]:
    ends = plague_ends(trace)
    total = sum(ends.values())
    if not total:
        return "no phase one Necrotic Plague", None
    listed = ", ".join(f"{kind} {ends[kind]}" for kind in PLAGUE_ENDS)
    return f"{total} plague carries by end: {listed}", ends["lost"] <= PLAGUE_LOST_SHARE * total


def ghoul_duty(tanks: dict[int, list[tuple[str, int, int]]], when: int) -> str:
    """Whose the ghouls are then: the `lk.tank` 3 member while there is one, else the free tank."""
    return "ghouls" if any(role_at(tanks, guid, when) == "ghouls" for guid in tanks) else "free"


def ghoul_rows(trace: Trace) -> tuple[collections.Counter, int, dict[int, int | None]]:
    """Over phase one snapshots of living Drudge Ghouls: the samples by their victim's duty (its lk.tank role,
    else the member's role, `none` with no victim), how many of them were on `ghoul_duty`'s holder, and per
    ghoul the ms from its first sample to its first there, None if never."""
    steps = icc.phase_steps(trace)
    tanks = spans_of(trace, "lk.tank")
    victims: collections.Counter = collections.Counter()
    onto = 0
    first: dict[int, int] = {}
    piled: dict[int, int | None] = {}
    for when, row in samples_of(trace, DRUDGE_GHOUL):
        if len(row) <= SNAP_VICTIM or row[SNAP_HEALTH] <= 0 or phase_at(steps, when) != "one":
            continue
        first.setdefault(row[0], when)
        piled.setdefault(row[0], None)
        victim = row[SNAP_VICTIM]
        duty = role_at(tanks, victim, when) if victim else "none"
        if duty in ("non-tank", "off"):
            duty = trace.role(victim) or "other"
        victims[duty] += 1
        if duty == ghoul_duty(tanks, when):
            onto += 1
            if piled[row[0]] is None:
                piled[row[0]] = when - first[row[0]]
    return victims, onto, piled


def ghoul_share(victims: collections.Counter) -> str:
    total = sum(victims.values())
    return ", ".join(f"{duty} {victims[duty] / total:.0%}"
                     for duty in sorted(victims, key=lambda duty: (-victims[duty], duty)))


def guide_ghoul_hold(trace: Trace) -> tuple[str, bool | None]:
    victims, onto, piled = ghoul_rows(trace)
    total = sum(victims.values())
    if not total:
        return "no Drudge Ghoul in phase one", None
    times = [ms / 1000 for ms in piled.values() if ms is not None]
    lead = f", a median {median(times):.1f} s from spawn" if times else ""
    return (f"{onto / total:.0%} of {total} phase one ghoul samples on their holder;"
            f" {len(times)} of {len(piled)} ghouls reached it{lead}"), onto >= GHOUL_HOLD_SHARE * total


def show_ghouls(trace: Trace) -> None:
    if refuse(trace, "GHOULS"):
        return
    victims, _, piled = ghoul_rows(trace)
    if not victims:
        print("  no Drudge Ghoul in phase one")
        return
    times = sorted(ms / 1000 for ms in piled.values() if ms is not None)
    print(f"  ghoul samples by victim: {ghoul_share(victims)}")
    print(f"  ghouls reaching their holder: {len(times)} of {len(piled)}, seconds from spawn: "
          + (joined([f"{t:.1f}" for t in times], ", ") if times else "none"))
    show_duty(trace, "lk.pickup", "ghoul pickups by rule, the units")


def show_plague_misses(trace: Trace) -> None:
    misses = [row for row in plague_rows(trace) if not row["ok"]]
    if not misses:
        return
    wanted = {"pile": "onto an add", "far": "onto nobody"}
    print("  308 misses: each phase one plague not ending where 308 wants: its kind, end, and where it landed")
    for row in misses:
        end = clock(row["end"]) if row["end"] is not None else "never"
        landing = row["onto"]
        if row["landing"]:
            landing = (victim_label(trace, row["landing"]) if row["onto"] == "member"
                       else f"{trace.name(row['landing'])} {row['landing'] & COUNTER_MASK}")
            landing += f" {row['apart']:.1f} yd off" if row["apart"] is not None else ""
        print(f"    {clock(row['cast'])}  {victim_label(trace, row['carrier'])} {row['kind']}, wants"
              f" {wanted[row['kind']]}; ended {end}, {landing}")


def span_at(spans: list[tuple[str, int, int]], when: int) -> tuple[str, int, int] | None:
    return next((span for span in spans if span[1] <= when < span[2]), None)


def phase_one_dps_casts(trace: Trace) -> list[tuple[int, int]]:
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace)
    return [(rec["t"], trace.entries.get(rec.get("tgt"))) for rec in trace.of("cast")
            if rec.get("s") in roster and trace.role(rec["s"]) in ("melee", "ranged") and not rec.get("tr")
            and phase_at(steps, rec["t"]) == "one"
            and trace.entries.get(rec.get("tgt")) in (THE_LICH_KING, SHAMBLING_HORROR, DRUDGE_GHOUL)]


def guide_dps(trace: Trace) -> tuple[str, bool | None]:
    aimed = collections.Counter(entry for _, entry in phase_one_dps_casts(trace))
    total = sum(aimed.values())
    if not total:
        return "no phase one DPS cast on him or an add", None
    share = aimed[THE_LICH_KING] / total
    return f"{share:.0%} of {total} phase one DPS casts on him", share >= DPS_ON_HIM


def guide_p2_shields(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    rows = [row for row in infest_rows(trace) if phase_at(steps, row["cast"]) == "two"]
    hit = sum(row["hit"] for row in rows)
    if not hit:
        return "no phase two Infest hit", None
    shielded = sum(row["shielded"] for row in rows)
    return f"{shielded} of {hit} phase two Infest hits shielded", shielded * 3 >= hit


def guide_spirit_redirects(trace: Trace) -> tuple[str, bool | None]:
    roster = roster_guids(trace)
    casters = {guid for guid in roster if class_of(trace, guid) in ("hunter", "rogue")}
    winters = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value in WINTERS]
    if not casters or not winters:
        return "no winter" if casters else "no hunter or rogue", None
    alive = alive_check(trace, casters)
    judged = [(start, stop) for start, stop in winters if any(alive(guid, start) for guid in casters)]
    if not judged:
        return "no hunter or rogue alive at a winter", None
    victims = [(when, victim) for samples in spirit_samples(trace).values() for when, victim, _ in samples if victim]
    windows = [window for window in redirect_rows(trace) if trace.role(window["recipient"]) == "tank"
               and any(victim == window["recipient"] and window["start"] - REDIRECT_LEAD_MS <= when <= window["stop"]
                       for when, victim in victims)]
    covered = sum(any(start <= window["start"] < stop for window in windows) for start, stop in judged)
    onto = sum(any(start <= window["start"] < stop for start, stop in judged) for window in windows)
    return f"{onto} onto a spirit's tank, in {covered} of {len(judged)} winter(s)", covered == len(judged)


def winter_redirects(trace: Trace) -> dict[int, int]:
    """Per winter spirit or Shambling a hunter's Misdirection window was spent on: when the first one opened."""
    windows = [window for window in redirect_rows(trace) if window["spell"] == "Misdirection"
               and trace.role(window["recipient"]) == "tank"]
    out: dict[int, int] = {}
    for guid, spans in spans_of(trace, "lk.target").items():
        for value, start, stop in spans:
            unit = unit_of(trace, value.partition(" ")[2]) if rule_of(value) == "redirect" else None
            opened = [window["start"] for window in windows if window["caster"] == guid
                      and window["start"] < stop and start < window["stop"]]
            if unit is not None and opened:
                out[unit] = min([out.get(unit, opened[0]), *opened])
    return out


def guide_winter_redirects(trace: Trace) -> tuple[str, bool | None]:
    hunters = {guid for guid in roster_guids(trace) if class_of(trace, guid) == "hunter"}
    if not hunters:
        return "no hunter", None
    alive = alive_check(trace, hunters)
    winters = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value in WINTERS]
    seen = {unit: samples[0][0] for unit, samples in spirit_samples(trace).items()
            if any(start <= samples[0][0] < stop for start, stop in winters)
            and any(alive(guid, samples[0][0]) for guid in hunters)}
    shot = winter_redirects(trace)
    adds = sum(trace.entries.get(unit) == SHAMBLING_HORROR for unit in shot)
    if not seen:
        return f"no winter spirit with a hunter alive; {adds} Shambling(s)", None
    after = [(shot[unit] - when) / 1000 for unit, when in seen.items() if unit in shot]
    late = f", a median {median(after):.1f} s after it appeared" if after else ""
    return (f"{len(after)} of {len(seen)} winter spirits shot under a hunter's Misdirection{late};"
            f" {adds} Shambling(s)"), len(after) >= REDIRECT_SHARE * len(seen)


def ring_spots(trace: Trace) -> dict[str, list[tuple[tuple[float, float], int, int]]]:
    """Per camp line, every place it held in order: `((x, y), from, until)`."""
    end = icc.pull_end(trace)
    return {line: [((float(value.split(",")[0]), float(value.split(",")[1])), start, stop)
                   for value, start, stop in latch_spans(trace, key, end)] for line, key in RING_KEYS.items()}


def place_at(spots: list[tuple[tuple[float, float], int, int]], when: int) -> tuple[float, float] | None:
    return next((spot for spot, start, stop in spots if start <= when < stop), None)


def pct_at(health: tuple[list[int], list[float]], when: int) -> float | None:
    stamps, pcts = health
    index = bisect.bisect_right(stamps, when)
    return pcts[index - 1] if index else None


def trap_landings(trace: Trace) -> list[dict]:
    """Per phase one Shadow Trap, in order: `trap`, `t` (its first snapshot) and `spot`."""
    steps = icc.phase_steps(trace)
    first: dict[int, dict] = {}
    for when, row in samples_of(trace, SHADOW_TRAP_UNIT):
        if row[0] not in first and phase_at(steps, when) == "one":
            first[row[0]] = {"trap": row[0], "t": when, "spot": (row[1], row[2])}
    return sorted(first.values(), key=lambda row: row["t"])


def ring_steps(trace: Trace) -> list[dict]:
    """Per step a group took round the ring, in order: `t`, `line`, `step` (its count), `pct` (his health then) and
    `cause`: `trap` when lk.stepfor names one, else `none`."""
    end = icc.pull_end(trace)
    health = his_health(trace)
    causes = latch_spans(trace, "lk.stepfor", end)
    rows = []
    for line, key in RING_STEPS.items():
        for value, start, _ in latch_spans(trace, key, end):
            if off(value):
                continue
            named = next((held for held, since, until in causes if since <= start < until), "0")
            rows.append({"t": start, "line": line, "step": int(value), "pct": pct_at(health, start),
                         "cause": "none" if off(named) else "trap"})
    return sorted(rows, key=lambda row: row["t"])


def step_times(trace: Trace, line: str | None = None) -> list[int]:
    """When the groups stepped, or only `line`'s, groups that stepped together once."""
    return sorted({step["t"] for step in ring_steps(trace) if line in (None, step["line"])})


def way_out(trace: Trace) -> dict:
    """The first winter's side and who set off for it in phase one: `side` (lk.winterdeg), `groups` (each winter
    group's first stand there), `tank` and `round` (the free tank's first `gap` stand, and whether it began with
    `gap way`)."""
    first = first_winter(trace)
    steps = icc.phase_steps(trace)
    sides = sorted((at, value) for spans in spans_of(trace, "lk.winterdeg").values() for value, at, _ in spans)
    out = {"side": next((float(value) for at, value in reversed(sides) if first is not None and at <= first), None),
           "groups": {}, "tank": None, "round": False}
    for spans in spans_of(trace, "lk.stand").values():
        for value, start, _ in spans:
            if phase_at(steps, start) != "one":
                continue
            if value.startswith(("winter group ", "winter guard ")):
                group = value.split()[2]
                out["groups"][group] = min(start, out["groups"].get(group, start))
            elif value.split()[0] == "gap" and (out["tank"] is None or start < out["tank"]):
                out["tank"], out["round"] = start, value == "gap way"
    return out


def left_at(trace: Trace) -> dict[str, int]:
    """Per camp line, when it first left its phase one place for the winter."""
    out = way_out(trace)
    left = {"middle": min(out["groups"].values(), default=None), "inner": out["tank"]}
    return {line: when for line, when in left.items() if when is not None}


def unstepped_traps(trace: Trace) -> tuple[int, list[dict]]:
    """Per group, the traps that landed within a throw of its place, and those of them it took no step for from
    STEP_LATE_MS before to after the landing."""
    spots = ring_spots(trace)
    fouling, missed = 0, []
    for line in RING_KEYS:
        steps = step_times(trace, line)
        for trap in trap_landings(trace):
            stepped = any(abs(step - trap["t"]) <= STEP_LATE_MS for step in steps)
            place = place_at(spots[line], trap["t"])
            near = dist2(trap["spot"], place) if place else None
            if not stepped and (near is None or near > TRAP_PLACE_YD):
                continue
            fouling += 1
            if not stepped:
                missed.append({**trap, "line": line, "near": near})
    return fouling, sorted(missed, key=lambda row: row["t"])


def guide_ring_steps(trace: Trace) -> tuple[str, bool | None]:
    steps = ring_steps(trace)
    fouling, missed = unstepped_traps(trace)
    if not steps and not fouling:
        return "no step and no trap at a group's place", None
    lines = collections.Counter(step["line"] for step in steps)
    idle = sum(step["cause"] == "none" for step in steps)
    return (f"{fouling - len(missed)} of {fouling} groups with a trap at their place stepped within"
            f" {STEP_LATE_MS // 1000} s; steps: "
            + ", ".join(f"{RING_GROUPS[line]} {lines[line]}" for line in RING_KEYS)
            + f"; {idle} for no trap"), not missed and not idle


def group_centres(trace: Trace, rec: dict, tanks: dict) -> dict[str, tuple[float, float]]:
    """Per camp line, where its group stood in a snapshot: him, the median of the living ranged and healers,
    the mean of the living Shamblings on the free tank."""
    rows = [row for row in rec.get("u", []) if len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0]
    him = [row for row in rows if trace.entries.get(row[0]) == THE_LICH_KING and row[SNAP_VICTIM]]
    camp = [row for row in rows if trace.role(row[0]) in ("ranged", "heal") and row[0] in roster_guids(trace)]
    held = [row for row in rows if trace.entries.get(row[0]) == SHAMBLING_HORROR
            and role_at(tanks, row[SNAP_VICTIM], rec["t"]) == "free"]
    centres = {}
    if him:
        centres["outer"] = (him[0][1], him[0][2])
    if camp:
        centres["middle"] = (statistics.median(row[1] for row in camp), statistics.median(row[2] for row in camp))
    if held:
        centres["inner"] = (statistics.mean(row[1] for row in held), statistics.mean(row[2] for row in held))
    return centres


def ring_gaps(trace: Trace) -> dict[str, list[tuple[int, float]]]:
    """Per camp line, `(t, yards from its place)` over phase one snapshots, left out: PLACE_OPEN_MS from his
    first victim, PLACE_WALK_MS from each change of that line's place, and all from its way out to the winter."""
    phases = icc.phase_steps(trace)
    tanks = spans_of(trace, "lk.tank")
    spots = ring_spots(trace)
    left = left_at(trace)
    start = next((when for when, row in samples_of(trace, THE_LICH_KING)
                  if len(row) > SNAP_VICTIM and row[SNAP_VICTIM]), None)
    gaps: dict[str, list[tuple[int, float]]] = {line: [] for line in RING_KEYS}
    if start is None or not any(spots.values()):
        return gaps
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < start + PLACE_OPEN_MS or phase_at(phases, when) != "one":
            continue
        for line, centre in group_centres(trace, rec, tanks).items():
            held = next(((spot, since) for spot, since, until in spots[line] if since <= when < until), None)
            if held and when >= held[1] + PLACE_WALK_MS and when < left.get(line, when + 1):
                gaps[line].append((when, dist2(centre, held[0])))
    return gaps


def line_reach(line: str) -> float:
    return PILE_YD if line == "inner" else PLACE_YD


def guide_ring_places(trace: Trace) -> tuple[str, bool | None]:
    gaps = {line: rows for line, rows in ring_gaps(trace).items() if rows}
    if not gaps:
        return "no place of theirs in the trace", None
    shares = {line: sum(gap <= line_reach(line) for _, gap in rows) / len(rows) for line, rows in gaps.items()}
    return (", ".join(f"{RING_GROUPS[line]} {share:.0%} of {len(gaps[line])}" for line, share in shares.items())
            + f" samples within {PLACE_YD:.0f} yd of their place, the Shamblings {PILE_YD:.0f}",
            min(shares.values()) >= PLACE_SHARE)


def off_side(side: float, spot) -> float:
    """Degrees between a winter side's bearing and a spot's."""
    bearing = math.degrees(math.atan2(spot[1] - LK_CENTRE[1], spot[0] - LK_CENTRE[0]))
    return abs((bearing - side + 180) % 360 - 180)


def side_row(trace: Trace) -> dict | None:
    """The camp and the first winter's side as Remorseless Winter lands: `side`, `him` (degrees his last place lies
    off it), `there` (living ranged and healers past WINTER_YD and within SIDE_ARC_DEG of it) and `camp` (all of
    them); None with no side or no cast."""
    side = way_out(trace)["side"]
    cast = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in FIRST_WINTER), None)
    if side is None or cast is None:
        return None
    when = cast + WINTER_CAST_MS
    camp = {guid for guid in roster_guids(trace) if trace.role(guid) in ("ranged", "heal")}
    alive = alive_check(trace, camp)
    spots = [spot for spot in (at(trace, guid, when) for guid in camp if alive(guid, when)) if spot]
    outer = [spot for spot, start, _ in ring_spots(trace)["outer"] if start <= when]
    return {"side": side, "him": off_side(side, outer[-1]) if outer else None, "camp": len(spots),
            "there": sum(dist2(spot, LK_CENTRE) > WINTER_YD and off_side(side, spot) <= SIDE_ARC_DEG for spot in spots)}


def guide_ring_end(trace: Trace) -> tuple[str, bool | None]:
    if first_winter(trace) is None:
        return "first winter not reached", None
    row = side_row(trace)
    if row is None or not row["camp"]:
        return "no lk.winterdeg, no first Remorseless Winter or nobody in the camp", None
    him = f", {row['him']:.0f} off his last place" if row["him"] is not None else ""
    return (f"side {row['side']:.0f}{him}; {row['there']} of {row['camp']} ranged and healers on it as Remorseless"
            f" Winter lands"), row["there"] >= WINTER_OUT_SHARE * row["camp"]


def show_way_out(trace: Trace) -> None:
    first = first_winter(trace)
    out = way_out(trace)
    if first is None or out["side"] is None:
        return
    left = [f"group {group} {(first - when) / 1000:.1f} s" for group, when in sorted(out["groups"].items())]
    if out["tank"] is not None:
        left.append(f"the free tank {(first - out['tank']) / 1000:.1f} s" + (" round the raid" if out["round"] else ""))
    print(f"  the first winter's side {out['side']:.0f}; set off ahead of it: " + (", ".join(left) or "nobody"))


def show_round(trace: Trace) -> None:
    if refuse(trace, "ROUND"):
        return
    if not any(ring_spots(trace).values()):
        print("  lk.outer, lk.middle and lk.inner never written")
        return
    print("  each group's steps, with his health and `none` for a step no trap caused")
    for line, group in RING_GROUPS.items():
        print(f"    {group}  " + (", ".join(
            clock(step["t"]) + (f" {step['pct']:.0f}%" if step["pct"] is not None else "")
            + (" none" if step["cause"] == "none" else "")
            for step in ring_steps(trace) if step["line"] == line) or "none"))
    fouling, missed = unstepped_traps(trace)
    print(f"  groups with a trap at their place: {fouling}, no step within {STEP_LATE_MS // 1000} s: "
          + (joined([f"{RING_GROUPS[trap['line']]} {clock(trap['t'])} {trap['near']:.0f} yd off" for trap in missed],
                    ", ") if missed else "none"))
    show_way_out(trace)
    print(f"  yards from their place, the walk to it left out: median, share within {PLACE_YD:.0f} yd,"
          f" the Shamblings {PILE_YD:.0f}")
    for line, rows in ring_gaps(trace).items():
        if rows:
            gaps = [gap for _, gap in rows]
            print(f"    {RING_GROUPS[line]}  {statistics.median(gaps):.1f},"
                  f" {sum(gap <= line_reach(line) for gap in gaps) / len(gaps):.0%} of {len(gaps)}")
    walk = holder_walk(trace)
    print("  his holder's phase one deaths: "
          + (joined([clock(when) + (f" {since / 1000:.1f} s after a step" if since is not None else "")
                     for when, since in walk["deaths"]], ", ") if walk["deaths"] else "none"))


def holder_walk(trace: Trace) -> dict:
    """Phase one's `lk.tank` holder: `walking`, its samples on the move with him on it, `back` of them with him
    over BACK_DEG off its facing; `heal`, living healers' samples while it walks a step that moved his place, and
    `healmoving` of them on the move; `deaths`, `(t, ms since his group's last step or None)`."""
    phases = icc.phase_steps(trace)
    tanks = spans_of(trace, "lk.tank")
    steps = step_times(trace, "outer")
    moved = [start for _, start, _ in ring_spots(trace)["outer"][1:]]
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    out = {"walking": 0, "back": 0, "heal": 0, "healmoving": 0, "deaths": []}
    for rec in trace.of("snap"):
        when = rec["t"]
        if phase_at(phases, when) != "one":
            continue
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > SNAP_MOVING}
        him = next((row for guid, row in rows.items() if trace.entries.get(guid) == THE_LICH_KING), None)
        holder = rows.get(him[SNAP_VICTIM]) if him else None
        if not holder or not holder[SNAP_MOVING] or role_at(tanks, holder[0], when) != "holder":
            continue
        out["walking"] += 1
        out["back"] += off_facing(holder, him) > BACK_DEG
        if any(start <= when < start + HOLDER_WALK_MS for start in moved):
            living = [row for guid, row in rows.items() if guid in healers and row[SNAP_HEALTH] > 0]
            out["heal"] += len(living)
            out["healmoving"] += sum(1 for row in living if row[SNAP_MOVING])
    for rec in combat_deaths(trace):
        when = rec["t"]
        if (rec.get("g") in tank_guids(trace) and phase_at(phases, when) == "one"
                and role_at(tanks, rec["g"], when - STRIP_AT_DEATH_MS) == "holder"):
            out["deaths"].append((when, min((when - step for step in steps if step <= when), default=None)))
    return out


def guide_holder_walk(trace: Trace) -> tuple[str, bool | None]:
    walk = holder_walk(trace)
    if not walk["walking"]:
        return "no walk of his holder in phase one", None
    near = sum(1 for _, since in walk["deaths"] if since is not None and since <= STEP_DEATH_MS)
    healed = f"; healers walking in {walk['healmoving'] / walk['heal']:.0%} of its steps' samples" if walk["heal"] else ""
    return (f"{near} holder death(s) within {STEP_DEATH_MS // 1000} s of a step; its back to him in"
            f" {walk['back'] / walk['walking']:.0%} of {walk['walking']} walking samples{healed}",
            not near and walk["back"] <= BACK_SHARE * walk["walking"])


def phase_one_trap_hits(trace: Trace) -> tuple[int, collections.Counter]:
    """The phase one Shadow Traps that went off on a member, and the hits by the member's role."""
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace)
    rows = [rec for rec in trace.of("dmg") if rec.get("sp") in SHADOW_TRAP and rec.get("d") in roster
            and phase_at(steps, rec["t"]) == "one"]
    return len({rec.get("s") for rec in rows}), collections.Counter(trace.role(rec["d"]) or "?" for rec in rows)


def guide_trap_hits(trace: Trace) -> tuple[str, bool | None]:
    if not heroic(trace):
        return "Shadow Traps are heroic only", None
    if not any(value == "one" for value, _, _ in icc.phase_steps(trace)):
        return "phase one not reached", None
    crossed, struck = phase_one_trap_hits(trace)
    roles = f" ({counted(struck)})" if struck else ""
    return f"{crossed} trap(s) crossed, {sum(struck.values())} hit(s) on members{roles}", not struck


def shambling_waves(trace: Trace) -> list[dict]:
    """Per phase one Shambling, in order: `unit`, `born` (its first snapshot), `formed` (its first with a
    victim, None if never) and `led` (its first on the free tank)."""
    steps = icc.phase_steps(trace)
    tanks = spans_of(trace, "lk.tank")
    rows: dict[int, dict] = {}
    for when, row in samples_of(trace, SHAMBLING_HORROR):
        if len(row) <= SNAP_VICTIM or row[SNAP_HEALTH] <= 0 or phase_at(steps, when) != "one":
            continue
        wave = rows.setdefault(row[0], {"unit": row[0], "born": when, "formed": None, "led": None})
        if row[SNAP_VICTIM] and wave["formed"] is None:
            wave["formed"] = when
        if wave["led"] is None and role_at(tanks, row[SNAP_VICTIM], when) == "free":
            wave["led"] = when
    return sorted(rows.values(), key=lambda wave: wave["born"])


def guide_taken(trace: Trace) -> tuple[str, bool | None]:
    tanks = tank_guids(trace)
    alive = alive_check(trace, tanks)
    roles = spans_of(trace, "lk.tank")
    waves = [wave for wave in shambling_waves(trace) if wave["formed"] is not None
             and any(alive(tank, wave["formed"]) and role_at(roles, tank, wave["formed"]) == "free" for tank in tanks)]
    if not waves:
        return "no Shambling with the free tank alive", None
    loose = {wave["unit"]: (wave["formed"], wave["led"] if wave["led"] is not None else phase_one_stop(trace))
             for wave in waves}
    killed = 0
    for rec in combat_deaths(trace):
        start, stop = loose.get((rec.get("blow") or [None])[0], (0, -1))
        killed += start <= rec["t"] <= stop and rec.get("g") not in tanks
    taken = [wave["led"] - wave["formed"] for wave in waves if wave["led"] is not None]
    soon = sum(1 for wait in taken if wait <= TAKEN_MS)
    lead = f", a median {statistics.median(taken) / 1000:.1f} s after forming" if taken else ""
    return (f"{soon} of {len(waves)} Shamblings on the free tank within {TAKEN_MS // 1000} s{lead};"
            f" {killed} other member(s) killed by one before that", soon == len(waves) and not killed)


def his_guid(trace: Trace) -> int | None:
    return next((guid for guid, entry in trace.entries.items() if entry == THE_LICH_KING), None)


def melee_dps(trace: Trace) -> set[int]:
    return {guid for guid in roster_guids(trace) if trace.role(guid) == "melee"}


def off_facing(unit: list, spot: list) -> float:
    """Degrees between a snapshot row's facing and the line from it to `spot`."""
    line = math.atan2(spot[2] - unit[2], spot[1] - unit[1])
    return abs(math.degrees((line - unit[4] + math.pi) % (2 * math.pi) - math.pi))


def in_shambling_cone(add: list, row: list) -> bool:
    if add[SNAP_VICTIM] in (0, row[0]):
        return False
    apart = math.hypot(row[1] - add[1], row[2] - add[2])
    return apart < SHAMBLING_INSIDE_YD or (apart <= SHAMBLING_CONE_YD and off_facing(add, row) < SHAMBLING_CONE_DEG)


def raid_moves(trace: Trace) -> list[tuple[str, int, int]]:
    """When the raid runs past the Shamblings, `(way, from, until)`: `out` to the winter's edge from 70%, or from
    whoever left first, `in` from the Quake that ends it, and each `step` of a group round the ring."""
    first = first_winter(trace)
    moves = []
    if first is not None:
        moves.append(("out", min([first, *left_at(trace).values()]), first + MOVE_MS["out"]))
    starts = [("in", rec["t"]) for rec in trace.of("cast") if rec.get("sp") == QUAKE]
    starts += [("step", when) for when in step_times(trace)]
    return moves + [(way, start, start + MOVE_MS[way]) for way, start in starts]


def caught_by(trace: Trace, unit: int, when: int) -> int:
    """The living members but its victim in Shambling `unit`'s front in the snapshot nearest `when`."""
    snaps = trace.of("snap")
    if not snaps:
        return 0
    rows = min(snaps, key=lambda rec: abs(rec["t"] - when)).get("u", [])
    add = next((row for row in rows if row[0] == unit and len(row) > SNAP_VICTIM), None)
    roster = roster_guids(trace)
    return sum(row[0] in roster and row[SNAP_HEALTH] > 0 and in_shambling_cone(add, row)
               for row in rows if len(row) > SNAP_HEALTH) if add else 0


def move_shockwaves(trace: Trace) -> list[dict]:
    """Per Shockwave cast while the raid runs past the Shamblings: `t`, `way`, `stopped`, `raid` (it hit past its
    victim, or would have at its landing when stopped), `died`, `kept`, somebody holding a stun for it, and `own`, its
    victim the free tank."""
    moves = raid_moves(trace)
    cut = cut_casts(trace, SHOCKWAVE, SHOCKWAVE_CAST_MS)
    keeps = latch_spans(trace, STUN_KEEP, icc.pull_end(trace))
    rows = []
    for row in shockwave_rows(trace):
        cast = row["cast"]
        way = next((way for way, start, stop in moves if start - SHOCKWAVE_CAST_MS <= cast < stop), None)
        if way is None:
            continue
        hits = row["inside"] + row["cone"]
        stopped = cut[row["unit"], cast][0] and not hits
        rows.append({"t": cast, "way": way, "stopped": stopped, "died": row["died"],
                     "raid": bool(hits or stopped and caught_by(trace, row["unit"], cast + SHOCKWAVE_CAST_MS)),
                     "kept": any(not off(value) for value, start, stop in keeps if start <= cast < stop),
                     "own": row["duty"] == TANK_ROLES["2"]})
    return rows


def move_text(rows: list[dict]) -> str:
    raid = [row for row in rows if row["raid"]]
    rest = [row for row in rows if not row["raid"]]
    own = [row for row in raid if row["own"] and row["way"] == "out" and not row["stopped"]]
    ways = collections.Counter(row["way"] for row in raid)
    return (f"Shockwaves into the raid on a move: {len(raid)} ({', '.join(f'{way} {ways[way]}' for way in MOVE_MS)}),"
            f" stopped {sum(row['stopped'] for row in raid)}, a stun kept at {sum(row['kept'] for row in raid)},"
            f" {sum(row['died'] for row in raid)} dead; {len(rest)} more on a move caught nobody,"
            f" stopped {sum(row['stopped'] for row in rest)}; the free tank's own on the way out"
            f" {len(own)} into the raid, {sum(row['died'] for row in own)} dead")


def guide_move_stuns(trace: Trace) -> tuple[str, bool | None]:
    raid = [row for row in move_shockwaves(trace) if row["raid"]]
    if not raid:
        return "no Shockwave into the raid on a move", None
    stopped = sum(row["stopped"] for row in raid)
    return f"{stopped} of {len(raid)} Shockwave(s) into the raid on a move stopped", stopped == len(raid)


def cooldown_row(trace: Trace) -> dict | None:
    """The first winter's damage cooldowns, one pull: `held`, each bot's once by name, `kept` and `wave` those of a pull
    whose first Val'kyr wave carried somebody and how many of them went on it, and `cast`, the 2-3 minute ones cast in
    the winter."""
    winter = next(((start, stop) for value, start, stop in icc.phase_steps(trace) if value == "winter1"), None)
    if winter is None:
        return None
    dealers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    held = {(rec.get("g"), rec.get("a")) for rec in trace.of("veto")
            if rec.get("m") == WAVE_HOLD and winter[0] <= rec["t"] < winter[1]}
    casts = [rec for rec in trace.of("cast") if rec.get("s") in dealers and not rec.get("tr")]
    wave = [row for row in carry_rows(trace) if row["wave"] == 1]
    used = set()
    if wave:
        start, stop = min(row["t"] for row in wave), max(row["stop"] for row in wave)
        used = {(rec["s"], trace.spells.get(rec.get("sp"), "").lower()) for rec in casts if start <= rec["t"] < stop}
        used |= {(rec.get("g"), rec.get("txt")) for rec in notes(trace, "lk.burst") if start <= rec["t"] < stop}
    return {"held": collections.Counter(name for _, name in held), "kept": len(held) if wave else 0,
            "wave": len(held & used),
            "cast": collections.Counter(trace.spells[rec["sp"]].lower() for rec in casts
                                        if winter[0] <= rec["t"] < winter[1] and rec.get("sp") in HELD_COOLDOWNS)}


def cooldown_text(rows: list[dict]) -> str:
    held, cast = (sum((row[key] for row in rows), collections.Counter()) for key in ("held", "cast"))
    return (f"first winter cooldowns: {sum(held.values())} held for the first wave ({counted(held)}),"
            f" {sum(row['wave'] for row in rows)} of the {sum(row['kept'] for row in rows)} whose wave came cast on it;"
            f" {sum(cast.values())} of 2-3 minutes cast in it ({counted(cast)})")


def guide_wave_cooldowns(trace: Trace) -> tuple[str, bool | None]:
    row = cooldown_row(trace)
    if not row or not row["kept"]:
        return "no cooldown held for a first wave that came", None
    return (f"{row['wave']} of {row['kept']} cooldowns held in the first winter cast on the first wave",
            row["wave"] >= WAVE_HOLD_SHARE * row["kept"])


def guide_melee_reach(trace: Trace) -> tuple[str, bool | None]:
    him = his_guid(trace)
    start = next((when for when, row in samples_of(trace, THE_LICH_KING)
                  if len(row) > SNAP_VICTIM and row[SNAP_VICTIM]), None)
    melee = melee_dps(trace)
    if him is None or start is None or not melee:
        return "no melee DPS or no victim for him", None
    rows = track(trace, melee, cols=("t", "x", "y"))
    times = []
    for guid in sorted(melee):
        for when, x, y in rows.get(guid, []):
            his = at(trace, him, when) if when >= start else None
            if his and math.hypot(x - his[0], y - his[1]) <= MELEE_REACH_YD:
                times.append((when - start) / 1000)
                break
    if not times:
        return f"no melee DPS within {MELEE_REACH_YD:.0f} yd of him", False
    return (f"{len(times)} of {len(melee)} melee DPS within {MELEE_REACH_YD:.0f} yd of him a median"
            f" {median(times):.1f} s after he took a victim, the last {max(times):.1f} s"), median(times) <= MELEE_REACH_S


def guide_melee_front(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    melee = melee_dps(trace)
    fouled = total = 0
    for rec in trace.of("snap"):
        if phase_at(steps, rec["t"]) != "one":
            continue
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_VICTIM]
        him = next((row for row in rows if trace.entries.get(row[0]) == THE_LICH_KING and row[SNAP_VICTIM]), None)
        if not him:
            continue
        adds = [row for row in rows if trace.entries.get(row[0]) == SHAMBLING_HORROR and row[SNAP_HEALTH] > 0]
        for row in rows:
            if (row[0] not in melee or row[SNAP_HEALTH] <= 0 or row[0] == him[SNAP_VICTIM]
                    or math.hypot(row[1] - him[1], row[2] - him[2]) > FRONT_NEAR_YD):
                continue
            total += 1
            fouled += off_facing(him, row) < FRONT_DEG or any(in_shambling_cone(add, row) for add in adds)
    if not total:
        return f"no phase one melee DPS sample within {FRONT_NEAR_YD:.0f} yd of him", None
    return (f"{fouled / total:.0%} of {total} phase one melee DPS samples within {FRONT_NEAR_YD:.0f} yd of him"
            f" in front of him or in a Shambling's cone"), fouled <= FRONT_SHARE * total


def guide_channels(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    if not any(value == "one" for value, _, _ in steps):
        return "phase one not reached", None
    roster = roster_guids(trace)
    casts = collections.Counter(trace.spells.get(rec.get("sp"), "") for rec in trace.of("cast")
                                if rec.get("s") in roster and not rec.get("tr") and phase_at(steps, rec["t"]) == "one"
                                and trace.spells.get(rec.get("sp"), "") in CHANNELS)
    listed = ", ".join(f"{name} {count}" for name, count in sorted(casts.items()))
    return (f"{sum(casts.values())} channelled area cast(s) in phase one" + (f" ({listed})" if listed else ""),
            not casts)


def held_samples(trace: Trace) -> tuple[int, int]:
    """`(in front, total)` over phase one samples of a Shambling on the `lk.tank` free tank, in front with
    another living member in its cone or boundary."""
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace)
    tanks = spans_of(trace, "lk.tank")
    front = total = 0
    for rec in trace.of("snap"):
        if phase_at(steps, rec["t"]) != "one":
            continue
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0]
        members = [row for row in rows if row[0] in roster]
        for add in rows:
            if (trace.entries.get(add[0]) != SHAMBLING_HORROR
                    or role_at(tanks, add[SNAP_VICTIM], rec["t"]) != "free"):
                continue
            total += 1
            front += any(in_shambling_cone(add, member) for member in members)
    return front, total


def guide_held_front(trace: Trace) -> tuple[str, bool | None]:
    rows = [row for row in shockwave_rows(trace) if row["duty"] == "free"]
    front, total = held_samples(trace)
    if not rows and not total:
        return "no Shambling on the free tank", None
    past = sum(row["inside"] + row["cone"] for row in rows)
    share = f" ({front / total:.0%})" if total else ""
    return (f"a member in a held Shambling's front in {front} of {total} samples{share}; {past} hit(s) past the"
            f" free tank over {len(rows)} Shockwave cast(s) at it"), past == 0 and front <= HELD_FACING_SHARE * total


def guide_winter_out(trace: Trace) -> tuple[str, bool | None]:
    him = his_guid(trace)
    cast = next((rec["t"] for rec in trace.of("cast") if rec.get("s") == him and rec.get("sp") in FIRST_WINTER), None)
    if cast is None:
        return "no first Remorseless Winter cast", None
    when = cast + WINTER_OUT_MS
    roster = roster_guids(trace)
    alive = alive_check(trace, roster)
    spots = [spot for spot in (at(trace, guid, when) for guid in roster if alive(guid, when)) if spot]
    if not spots:
        return "nobody alive at the first winter", None
    out = sum(math.hypot(spot[0] - LK_CENTRE[0], spot[1] - LK_CENTRE[1]) > WINTER_OUT_YD for spot in spots)
    return (f"{out} of {len(spots)} living members past {WINTER_OUT_YD:.0f} yd from C"
            f" {WINTER_OUT_MS / 1000:.1f} s after the first Remorseless Winter cast"), out >= WINTER_OUT_SHARE * len(spots)


def guide_inferno(trace: Trace) -> tuple[str, bool | None]:
    born: dict[int, int] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        born.setdefault(row[0], when)
    starts: list[int] = []
    for when in sorted(born.values()):
        if not starts or when - starts[-1] > VALKYR_WAVE_MS:
            starts.append(when)
    if not starts:
        return "no Val'kyr seen", None
    roster = roster_guids(trace)
    infernos = [(rec["t"], rec["s"]) for rec in trace.of("cast") if rec.get("sp") in INFERNO and rec.get("s") in roster]
    waves = [bisect.bisect_right(starts, when) for when, _ in infernos]
    casters = {guid for _, guid in infernos}
    early = sum(1 <= wave <= INFERNO_WAVES for wave in waves)
    return (f"{len(infernos)} Inferno(s) by {len(casters)} warlock(s), {early} in waves 1-{INFERNO_WAVES}"
            f" of {len(starts)} wave(s)"), bool(infernos) and early == len(infernos) == len(casters)


def guide_spurs(trace: Trace) -> tuple[str, bool | None]:
    steps = icc.phase_steps(trace)
    if not any(value == "winter2" for value, _, _ in steps):
        return "second winter not reached", None
    died = 0
    dropped = falls(trace)
    for death in combat_deaths(trace):
        if (death.get("g"), death["t"]) in dropped:
            continue
        rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
        spell = rewind[-1][2] if rewind and len(rewind[-1]) > 2 else None
        died += phase_at(steps, death["t"]) == "winter2" and trace.spells.get(spell, "") == "Remorseless Winter"
    return f"{died} died to Remorseless Winter in the second winter", died == 0


def in_frostmourne(row: list) -> bool:
    return math.hypot(row[1] - FM_CENTRE[0], row[2] - FM_CENTRE[1]) <= FM_ROOM_YD


def under_floor(row: list) -> bool:
    return row[3] < (FM_UNDER_Z if in_frostmourne(row) else UNDER_Z)


def floor_rows(trace: Trace) -> dict[int, list[tuple[int, list]]]:
    """Each member's snapshot rows on, over or under the platform's floor or Frostmourne's, in time order."""
    roster = roster_guids(trace)
    out: dict[int, list[tuple[int, list]]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in roster and len(row) > SNAP_HEALTH and (
                    math.hypot(row[1] - LK_CENTRE[0], row[2] - LK_CENTRE[1]) <= PLATFORM_YD or in_frostmourne(row)):
                out.setdefault(row[0], []).append((rec["t"], row))
    return out


def floor_gap(trace: Trace) -> tuple[int, int] | None:
    """The time the platform has no collision, from the landing of the second Remorseless Winter's cast."""
    start = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in SECOND_WINTER), None)
    return None if start is None else (start + GAP_FROM_MS, start + GAP_FROM_MS + GAP_MS)


def accepted_walks(trace: Trace) -> dict[int, list[tuple[int, str]]]:
    out: dict[int, list[tuple[int, str]]] = {}
    for rec in trace.of("move"):
        if rec.get("ok"):
            out.setdefault(rec.get("g"), []).append((rec["t"], rec.get("by") or "?"))
    return out


def valkyrs_carry(phase: str, gap: tuple[int, int] | None, when: int) -> bool:
    """Phase two, and the second winter until its cast lands: his 40% leaves the Val'kyrs up."""
    return phase == "two" or (phase == "winter2" and gap is not None and when < gap[0])


def carried_before(rows: list[tuple[int, list]], when: int, back: int) -> bool:
    """Above the floor up to `back` ms before; ask only while `valkyrs_carry`, since an Ice Burst throws members as
    high in a winter."""
    return any(when - back <= stamp <= when and row[3] > CARRIED_Z for stamp, row in rows)


def gap_rows(trace: Trace) -> list[dict]:
    """Per member alive on the floor as it goes: whether it sank, and the first walk it got before the floor was back.
    The server's timer strays: a walk in the last 0.1 s counts only for a sunk one, and for that one up to 0.4 s after."""
    gap = floor_gap(trace)
    if gap is None:
        return []
    walks = accepted_walks(trace)
    out = []
    for guid, rows in floor_rows(trace).items():
        before = [row for when, row in rows if when <= gap[0]]
        if not before or before[-1][SNAP_HEALTH] <= 0 or under_floor(before[-1]):
            continue
        sunk = any(gap[0] <= when < gap[1] + GAP_MS and row[SNAP_HEALTH] > 0 and under_floor(row) for when, row in rows)
        end = gap[1] + GAP_LATE_MS if sunk else gap[1] - GAP_EARLY_MS
        out.append({"g": guid, "sunk": sunk,
                    "by": next((by for when, by in walks.get(guid, []) if gap[0] <= when < end), None)})
    return out


def floor_dips(trace: Trace) -> list[dict]:
    """Each time a living member's height goes under the floor: when, who, the phase (`gap` for the second winter's,
    `frostmourne` for anyone inside) and the last walk or leap before it, `carried` for one a Val'kyr held up to 4 s
    before."""
    steps = icc.phase_steps(trace)
    gap = floor_gap(trace)
    orders = accepted_walks(trace)
    roster = roster_guids(trace)
    for rec in trace.of("cast"):
        if rec.get("s") in roster and not rec.get("tr") and trace.spells.get(rec.get("sp")) in LEAPS:
            orders.setdefault(rec["s"], []).append((rec["t"], trace.spells[rec["sp"]]))
    out = []
    for guid, rows in floor_rows(trace).items():
        mine_first = sorted(orders.get(guid, []))
        stamps = [when for when, _ in mine_first]
        under = False
        for when, row in rows:
            low = row[SNAP_HEALTH] > 0 and under_floor(row)
            if low and not under:
                last = bisect.bisect_right(stamps, when)
                phase = ("frostmourne" if in_frostmourne(row) else
                         "gap" if gap and gap[0] <= when < gap[1] + GAP_MS else phase_at(steps, when))
                out.append({"t": when, "g": guid, "phase": phase,
                            "by": "carried" if valkyrs_carry(phase, gap, when)
                            and carried_before(rows, when, CARRIED_DIP_MS)
                            else mine_first[last - 1][1] if last else "no walk"})
            under = low
    return sorted(out, key=lambda dip: dip["t"])


def floor_deaths(trace: Trace) -> list[dict]:
    """Deaths under the floor, `carried` for a member a Val'kyr held up to 10 s before or one falling from its
    drop."""
    steps = icc.phase_steps(trace)
    gap = floor_gap(trace)
    rows = floor_rows(trace)
    dropped = falls(trace)
    out = []
    for rec in trace.of("death"):
        mine_rows = rows.get(rec.get("g"), [])
        before = [row for when, row in mine_rows if when <= rec["t"]]
        if rec.get("cause") == "reset" or not before or not under_floor(before[-1]):
            continue
        phase = "frostmourne" if in_frostmourne(before[-1]) else phase_at(steps, rec["t"])
        out.append({"g": rec["g"], "phase": phase,
                    "carried": (rec["g"], rec["t"]) in dropped
                    or valkyrs_carry(phase, gap, rec["t"]) and carried_before(mine_rows, rec["t"], CARRIED_DEATH_MS)})
    return out


def way_back(trace: Trace, guid: int, when: int) -> str | None:
    """The last `lk.back` of a member dropped at `when`, before it is carried again; None for one that tried nothing."""
    last = None
    for rec in sorted((rec for rec in notes(trace, BACK) if rec.get("g") == guid), key=lambda rec: rec["t"]):
        if when <= rec["t"] <= when + FALL_MS:
            if off(rec["txt"]):
                break
            last = rec["txt"]
    return last


def falls(trace: Trace) -> set[tuple[int, int]]:
    """`(guid, t)` of each death of a member falling from a Val'kyr's drop, whatever landed the last blow in the air."""
    began: dict[int, list[int]] = {}
    for rec in notes(trace, DROP):
        if rec["txt"] == "fall" and way_back(trace, rec.get("g"), rec["t"]) not in RETURNS:
            began.setdefault(rec.get("g"), []).append(rec["t"])
    return {(rec["g"], rec["t"]) for rec in trace.of("death") if rec.get("cause") != "reset"
            and any(start <= rec["t"] <= start + FALL_MS for start in began.get(rec.get("g"), []))}


def death_mechanics(trace: Trace) -> dict[tuple[int, int], str | None]:
    """The window report's name for the deaths it can't tell from their records, by `(guid, t)`; None for the outro's,
    which it doesn't count."""
    return {**{death: DROP_MECHANIC for death in falls(trace)}, **dict.fromkeys(outro_deaths(trace))}


def valkyr_releases(trace: Trace) -> list[dict]:
    """Each time a Val'kyr let go of a living member, off the snapshots: `t` its first one off her, `g`, and `r`, how
    far from C."""
    carriers: dict[int, list[list]] = {}
    for when, row in samples_of(trace, VALKYR_SHADOWGUARD):
        carriers.setdefault(when, []).append(row)
    out = []
    for guid, rows in floor_rows(trace).items():
        mine: list[dict] = []
        held = False
        for when, row in rows:
            if (row[3] > CARRIED_Z and row[SNAP_HEALTH] > 0
                    and any(math.dist(her[1:4], row[1:4]) < HELD_YD for her in carriers.get(when, []))):
                if not held and mine and when - mine[-1]["t"] < HELD_BREAK_MS:
                    mine.pop()
                held = True
            elif held:
                held = False
                if row[SNAP_HEALTH] > 0:
                    mine.append({"t": when, "g": guid, "r": math.hypot(row[1] - LK_CENTRE[0], row[2] - LK_CENTRE[1])})
        out += mine
    return out


def valkyr_drops(trace: Trace) -> list[dict]:
    """Each living member a Val'kyr let go: `t`, `g`, `r`, `judged`, what its `lk.drop` said (`fall`, `floor`, None
    without one: a real player, or a build before the note), `past`, dropped with no floor under it (past the farthest
    the broken floor reaches when nothing judged it), `died`, ms until its death within FALL_MS, else None, and `back`,
    its way_back."""
    out = [{"t": rec["t"], "g": rec.get("g"), "r": None, "judged": rec["txt"]} for rec in notes(trace, DROP)
           if rec["txt"] in ("fall", "floor")]
    judged = list(out)
    for release in valkyr_releases(trace):
        same = next((drop for drop in judged if drop["g"] == release["g"]
                     and abs(drop["t"] - release["t"]) <= HELD_BREAK_MS), None)
        if same:
            same["r"] = release["r"]
        else:
            out.append({**release, "judged": None})
    deaths = [(rec["t"], rec.get("g")) for rec in trace.of("death") if rec.get("cause") != "reset"]
    for drop in out:
        drop["past"] = drop["judged"] == "fall" or (drop["judged"] is None and drop["r"] > PAST_YD
                                                    and drop["g"] not in trace.humans)
        drop["died"] = next((when - drop["t"] for when, guid in deaths
                             if guid == drop["g"] and drop["t"] <= when <= drop["t"] + FALL_MS), None)
        drop["back"] = way_back(trace, drop["g"], drop["t"])
    return sorted(out, key=lambda drop: drop["t"])


def guide_drops(trace: Trace) -> tuple[str, bool | None]:
    if "two" not in reached(trace):
        return "phase two not reached", None
    past = [drop for drop in valkyr_drops(trace) if lost_over(drop)]
    end = icc.pull_end(trace)
    told = [drop for drop in past if drop["died"] is not None or drop["t"] + FALL_MS <= end]
    if not told:
        return "nobody dropped past the edge with time left to die", None
    steps = icc.phase_steps(trace)
    rows = floor_rows(trace)
    walks = accepted_walks(trace)
    casts: dict[int, list[int]] = {}
    for rec in trace.of("cast"):
        if not rec.get("tr"):
            casts.setdefault(rec.get("s"), []).append(rec["t"])
    redeemed = {rec["d"]: rec["t"] for rec in trace.of("aura")
                if rec.get("sp") == SPIRIT_OF_REDEMPTION and not rec.get("r")}
    alive, acted, up = set(), 0, set()
    for drop in told:
        start, guid = drop["t"], drop["g"]
        until = start + (FALL_MS if drop["died"] is None else drop["died"])
        stamps = [when for when, _ in walks.get(guid, [])] + casts.get(guid, [])
        acted += any(start + ACT_GRACE_MS < when < until for when in stamps)
        if drop["died"] is None:
            alive.add(guid)
        elif (abs(redeemed.get(guid, -FALL_MS) - until) > REDEEMED_MS
              and any(when > until + SNAP_GAP_MS and row[SNAP_HEALTH] > 0 and phase_at(steps, when) != "outro"
                      for when, row in rows.get(guid, []))):
            up.add(guid)
    waits = [drop["died"] for drop in told if drop["died"] is not None]
    later = f", a median {statistics.median(waits) / 1000:.1f} s later" if waits else ""
    lived = f" (alive {icc.named(trace, alive)})" if alive else ""
    back = f" ({icc.named(trace, up)})" if up else ""
    return (f"{len(waits)} of {len(told)} dropped past the edge dead{later}{lived}; {acted} acted in the air,"
            f" {len(up)} back up after{back}"), not alive and not acted and not up


def guide_drops_over_floor(trace: Trace) -> tuple[str, bool | None]:
    kept = [drop for drop in valkyr_drops(trace) if drop["judged"] == "floor"]
    if not kept:
        return "nobody dropped over floor", None
    rows = floor_rows(trace)
    fell = set()
    for drop in kept:
        before = [row for when, row in rows.get(drop["g"], []) if when <= drop["t"] + (drop["died"] or 0)]
        if drop["died"] is not None and before and under_floor(before[-1]):
            fell.add(drop["g"])
    names = f" ({icc.named(trace, fell)})" if fell else ""
    return f"{len(fell)} of {len(kept)} dropped over floor died under it{names}", not fell


def his_dips(trace: Trace) -> list[dict]:
    """Each time he goes under the floor in phase two: `t`, `low`, and `victims`, his from the snapshot before on."""
    steps = icc.phase_steps(trace)
    out: list[dict] = []
    under = False
    last = 0
    for when, row in samples_of(trace, THE_LICH_KING):
        if len(row) <= SNAP_VICTIM:
            continue
        low = phase_at(steps, when) == "two" and row[3] < UNDER_Z
        if low and not under:
            out.append({"t": when, "low": row[3], "victims": {last}})
        if low:
            out[-1]["low"] = min(out[-1]["low"], row[3])
            out[-1]["victims"].add(row[SNAP_VICTIM])
        under, last = low, row[SNAP_VICTIM]
    return out


def guide_his_dips(trace: Trace) -> tuple[str, bool | None]:
    if "two" not in reached(trace):
        return "phase two not reached", None
    dips = his_dips(trace)
    drops = valkyr_drops(trace)
    chased = [dip for dip in dips if any(drop["g"] in dip["victims"] and drop["past"]
                                         and -HELD_BREAK_MS <= dip["t"] - drop["t"] <= DROPPED_VICTIM_MS
                                         for drop in drops)]
    low = f", down to {min(dip['low'] for dip in dips):.0f}" if dips else ""
    return (f"{len(dips)} dip(s) of his under the floor{low}, {len(chased)} with a dropped member as his victim",
            not chased)


def by_phase(rows: list[dict]) -> str:
    counts = collections.Counter(row["phase"] for row in rows)
    return ", ".join(f"{phase} {n}" for phase, n in counts.most_common())


def guide_floor_deaths(trace: Trace) -> tuple[str, bool | None]:
    if not reached(trace) & set(LATER_PHASES):
        return "phase two not reached", None
    rows = floor_deaths(trace)
    own = [row for row in rows if not row["carried"]]
    said = f" ({by_phase(own)}: {icc.named(trace, {row['g'] for row in own})})" if own else ""
    return (f"{len(own)} died under the floor{said}; {len(rows) - len(own)} more within"
            f" {CARRIED_DEATH_MS // 1000} s of a Val'kyr's grip"), not own


def guide_floor_dips(trace: Trace) -> tuple[str, bool | None]:
    if not reached(trace) & set(LATER_PHASES):
        return "phase two not reached", None
    dips = floor_dips(trace)
    said = []
    for phase in dict.fromkeys(dip["phase"] for dip in dips):
        causes = collections.Counter(dip["by"] for dip in dips if dip["phase"] == phase)
        said.append(f"{phase} {sum(causes.values())} ({counted(causes)})")
    return f"{len(dips)} dip(s) under the floor" + (": " + "; ".join(said) if said else ""), all(
        dip["by"] == "carried" for dip in dips)


def guide_floor_gap(trace: Trace) -> tuple[str, bool | None]:
    rows = gap_rows(trace)
    if not rows:
        return "no second Remorseless Winter cast", None
    walked = [row for row in rows if row["by"]]
    still = [row for row in rows if not row["by"]]
    causes = f" ({counted(collections.Counter(row['by'] for row in walked))})" if walked else ""
    return (f"{len(walked)} of {len(rows)} members got a walk while the floor was gone{causes}, "
            f"{sum(row['sunk'] for row in walked)} of them sank; {sum(row['sunk'] for row in still)} sank without one"), (
        not walked and not any(row["sunk"] for row in still))


def valkyr_range(trace: Trace) -> dict[str, list[int]]:
    """`[out of range, all]` samples of ranged DPS bots with a bucket and its living Val'kyr in phase two, `all` of them
    and those with her `past` the broken ring."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    held = {guid: [(unit_of(trace, value.partition(" ")[2]), start, stop) for value, start, stop in spans
                   if rule_of(value) in VALKYR_BUCKET_RULES]
            for guid, spans in spans_of(trace, "lk.valkyr").items() if trace.role(guid) == "ranged"}
    out = {"all": [0, 0], "past": [0, 0]}
    for rec in trace.of("snap"):
        when = rec["t"]
        if not any(start <= when < stop for start, stop in twos):
            continue
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0}
        for guid, spans in held.items():
            her = next((rows.get(unit) for unit, start, stop in spans if start <= when < stop), None)
            if guid not in rows or not her:
                continue
            far = math.dist(rows[guid][1:4], her[1:4]) > RANGED_REACH_YD
            past = math.hypot(her[1] - LK_CENTRE[0], her[2] - LK_CENTRE[1]) > FLOOR_EDGE_YD
            for key in ("all", "past") if past else ("all",):
                out[key][0] += far
                out[key][1] += 1
    return out


def guide_valkyr_range(trace: Trace) -> tuple[str, bool | None]:
    shares = valkyr_range(trace)
    far, seen = shares["all"]
    if not seen:
        return "no ranged DPS bucketed on a Val'kyr", None
    out, over = shares["past"]
    past = f", {out / over:.0%} with her past {FLOOR_EDGE_YD:.0f} yd" if over else ""
    return f"ranged out of range of their Val'kyr {far / seen:.0%} of the time{past}", far / seen <= OUT_OF_RANGE_SHARE


def guide_frenzy(trace: Trace) -> tuple[str, bool | None]:
    if not heroic(trace):
        return "heroic only", None
    victims = shambling_victims(trace)
    buttons = casts_named(trace, TANK_BUTTONS)
    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in FRENZY or trace.entries.get(rec.get("s")) != SHAMBLING_HORROR:
            continue
        victim = next((guid for when, guid in reversed(victims.get(rec["s"], [])) if when <= rec["t"] and guid), 0)
        if trace.role(victim) == "tank":
            rows.append(any(guid == victim and rec["t"] - FRENZY_LEAD_MS <= when <= rec["t"] + FRENZY_ANSWER_MS
                            for when, guid, _ in buttons))
    if not rows:
        return "no Frenzy on a tank", None
    return f"{sum(rows)} of {len(rows)} Frenzies on a tank answered by a tank button", all(rows)


def guide_ice_burst(trace: Trace) -> tuple[str, bool | None]:
    roster = roster_guids(trace)
    targets: dict[int, list[tuple[int, int]]] = {}
    for when, row in samples_of(trace, ICE_SPHERE):
        if len(row) > SNAP_VICTIM:
            targets.setdefault(row[0], []).append((when, row[SNAP_VICTIM]))
    bursts: set[int] = set()
    past = 0
    for rec in trace.of("dmg"):
        if rec.get("sp") not in ICE_BURST or rec.get("d") not in roster:
            continue
        sphere = rec.get("s")
        bursts.add(sphere)
        victim = next((guid for when, guid in reversed(targets.get(sphere, [])) if when <= rec["t"] and guid), 0)
        past += rec["d"] != victim
    if not bursts:
        return "no Ice Burst hit", None
    return f"{past} Ice Burst hit(s) past the target over {len(bursts)} burst(s)", past == 0


def guide_p2_shriek(trace: Trace) -> tuple[str, bool | None]:
    rows = [row for row in shriek_rows(trace) if row["phase"] == "two"]
    if not rows:
        return "no phase two Soul Shriek", None
    hit = sum(row["hit"] for row in rows)
    return f"{hit} hit past the victim over {len(rows)} phase two Soul Shriek(s)", hit == 0


def harvest_casts(trace: Trace) -> list[int]:
    return sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") in HARVEST_SOULS)


def guide_harvest_shields(trace: Trace) -> tuple[str, bool | None]:
    casts = harvest_casts(trace) if heroic(trace) else []
    if not casts:
        return "no heroic Harvest Souls" if heroic(trace) else "heroic only", None
    roster = roster_guids(trace)
    alive = alive_check(trace, roster)
    shields: dict[int, list[tuple[int, bool]]] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") in POWER_WORD_SHIELD and rec.get("d") in roster:
            shields.setdefault(rec["d"], []).append((rec["t"], not rec.get("r")))
    living = shielded = 0
    for cast in casts:
        for guid in roster:
            if not alive(guid, cast):
                continue
            living += 1
            last = [held for when, held in shields.get(guid, []) if when <= cast]
            shielded += bool(last) and last[-1]
    return f"{shielded} of {living} living members shielded at {len(casts)} Harvest Souls", shielded * 3 >= living


def guide_harvest_cover(trace: Trace) -> tuple[str, bool | None]:
    casts = harvest_casts(trace) if heroic(trace) else []
    if not casts:
        return "no heroic Harvest Souls" if heroic(trace) else "heroic only", None
    covers = casts_named(trace, COVER_NAMES)
    covered = sum(any(cast + HARVEST_LAND_MS - RETURN_LEAD_MS <= when <= cast + HARVEST_LAND_MS + RETURN_LATE_MS
                      for when, _, _ in covers) for cast in casts)
    return f"{covered} of {len(casts)} Harvest Souls landings with a raid cooldown", covered == len(casts)


def phase_one_stop(trace: Trace) -> int:
    return next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in FIRST_WINTER), icc.pull_end(trace))


def plague_holds(trace: Trace) -> list[dict]:
    """Every phase one hold of the plague, member or add: `unit`, `from`, `until` (None while still on it at
    the first winter), `fresh`, and `next`, the unit it jumped to, None for nobody. A jump's cast names only the
    unit it left, so the next is the member its aura lands on, else the nearest living add in reach, one that
    passes a plague on within its 15 s before one that never does."""
    stop = phase_one_stop(trace)
    adds = {guid for guid, entry in trace.entries.items() if entry in PLAGUE_ADD_REACH}
    alive = alive_check(trace, adds)
    jumps = sorted((rec["t"], rec["s"]) for rec in trace.of("cast")
                   if rec.get("sp") in PLAGUE_JUMPED and rec["t"] <= stop)
    caught = sorted((rec["t"], rec["d"]) for rec in trace.of("aura")
                    if rec.get("sp") in PLAGUE_JUMPED and not rec.get("r") and rec["t"] <= stop + PLAGUE_LAND_MS)
    fresh = sorted((rec["t"], rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("sp") in NECROTIC_PLAGUE and rec["t"] <= stop)

    def landed(when: int, left: int) -> int | None:
        member = next((guid for stamp, guid in caught
                       if when - PLAGUE_TIE_MS <= stamp <= when + PLAGUE_LAND_MS and guid != left), None)
        origin = at(trace, left, when, NEAREST, PLAGUE_SAMPLE_MS)
        if member is not None or origin is None:
            return member
        near = []
        for guid in adds - {left}:
            spot = at(trace, guid, when, NEAREST, PLAGUE_SAMPLE_MS) if alive(guid, when) else None
            gap = dist2(origin, spot) if spot else math.inf
            if gap <= PLAGUE_JUMP_YD + PLAGUE_ADD_REACH[trace.entries[guid]]:
                near.append((gap, guid))
        near.sort()
        passing = [guid for gap, guid in near if gap <= near[0][0] + PLAGUE_NEXT_YD
                   and any(source == guid and when < stamp <= when + PLAGUE_LASTS_MS for stamp, source in jumps)]
        return passing[0] if passing else near[0][1] if near else None

    holds: list[dict] = []
    running: dict[int, dict] = {}

    def take(unit: int, when: int, new: bool) -> None:
        running[unit] = {"unit": unit, "from": when, "until": None, "next": None, "fresh": new}
        holds.append(running[unit])

    for when, _, unit, new in sorted([(when, 0, unit, True) for when, unit in fresh]
                                     + [(when, 1, unit, False) for when, unit in jumps]):
        if new:
            take(unit, when, True)
            continue
        hold = running.pop(unit, None)
        goes = landed(when, unit)
        if hold:
            hold["until"], hold["next"] = when, goes
        if goes is not None and goes not in running:
            take(goes, when, False)
    return holds


def plague_unit_kind(trace: Trace, unit: int | None) -> str:
    if unit is None:
        return "nobody"
    return {SHAMBLING_HORROR: "Shambling", DRUDGE_GHOUL: "ghoul"}.get(trace.entries.get(unit), "member")


def plague_elsewhere(trace: Trace, holds: list[dict], unit: int, born: int, last: int) -> collections.Counter:
    """How many ms of `born` to `last` the plague spent off `unit`, by what carried it then."""
    where: collections.Counter = collections.Counter()
    first = min((hold["from"] for hold in holds), default=last)
    for when in range(born, last, PLAGUE_STEP_MS):
        carriers = [hold["unit"] for hold in holds
                    if hold["from"] <= when and (hold["until"] is None or when < hold["until"])]
        if unit in carriers:
            continue
        kinds = {plague_unit_kind(trace, carrier) for carrier in carriers}
        where["before the first" if when < first else
              next((kind for kind in ("Shambling", "ghoul", "member") if kind in kinds), "nobody")] += PLAGUE_STEP_MS
    return where


def life_rows(trace: Trace) -> list[dict]:
    """Per phase one Shambling until the first winter, in order: `wave` (1 for one born in the first minute),
    `born`, `life` in ms, `left` (health, 0 once gone), `ticks` (`(t, pct)` per snapshot drop of TICK_PCT or
    more), `up` (the share of its life with a tick inside the 5.5 s before), `other` (health lost to anything
    else) and `where` (`plague_elsewhere`)."""
    stop = phase_one_stop(trace)
    samples: dict[int, list[tuple[int, float]]] = {}
    for when, row in samples_of(trace, SHAMBLING_HORROR):
        if when <= stop and row[SNAP_HEALTH] > 0:
            samples.setdefault(row[0], []).append((when, row[SNAP_HEALTH]))
    holds = plague_holds(trace)
    rows = []
    for unit, seen in sorted(samples.items(), key=lambda item: item[1][0]):
        (born, full), (last, left) = seen[0], seen[-1]
        life = max(last - born, 1)
        ticks = [(when, was - now) for (_, was), (when, now) in zip(seen, seen[1:]) if was - now >= TICK_PCT]
        ends = [when for when, _ in ticks[1:]] + [last]
        up = sum(min(end - when, TICK_HOLDS_MS) for (when, _), end in zip(ticks, ends))
        rows.append({"unit": unit, "wave": born // WAVE_MS + 1, "born": born, "life": life,
                     "left": 0.0 if last < stop - SHAMBLING_GONE_MS else left, "ticks": ticks,
                     "up": min(up / life, 1.0), "other": full - left - sum(pct for _, pct in ticks),
                     "where": plague_elsewhere(trace, holds, unit, born, last)})
    return rows


def life_text(rows: list[dict]) -> str:
    """One line over Shamblings of the same wave, of one pull or of many."""
    dead = [row["life"] / 1000 for row in rows if not row["left"]]
    living = [row["left"] for row in rows if row["left"]]
    first = [(row["ticks"][0][0] - row["born"]) / 1000 for row in rows if row["ticks"]]
    stacks = [pct / STACK_PCT for row in rows for _, pct in row["ticks"]]
    where = sum((row["where"] for row in rows), collections.Counter())
    total = sum(row["life"] for row in rows)
    parts = [f"{len(dead)} of {len(rows)} dead by the winter"
             + (f" after {statistics.median(dead):.0f} s" if dead else "")]
    if living:
        parts.append(f"the living {statistics.median(living):.0f}% left")
    ticks = statistics.median(len(row["ticks"]) for row in rows)
    told = (f"first tick {statistics.median(first):.0f} s in, {ticks:.0f} ticks of {statistics.median(stacks):.1f} stacks"
            if first else "no tick")
    if first and len(first) < len(rows):
        told += f", none on {len(rows) - len(first)}"
    parts.append(f"plague on it {statistics.median(row['up'] for row in rows):.0%} of its life, {told}")
    parts.append(f"{statistics.median(row['other'] for row in rows):.0f}% lost to anything else")
    if where:
        parts.append("off it the plague was on "
                     + ", ".join(f"{kind} {ms / total:.0%}" for kind, ms in where.most_common()))
    return "; ".join(parts)


def plague_hops(trace: Trace) -> collections.Counter:
    """Phase one plagues by `(from, to)`: `fresh` or the kind it left, then the kind it went to."""
    return collections.Counter(
        ("fresh" if hold["fresh"] else plague_unit_kind(trace, hold["unit"]), plague_unit_kind(trace, hold["next"]))
        for hold in plague_holds(trace) if hold["until"] is not None)


def dispel_waits(trace: Trace) -> list[float]:
    """Seconds from each `delivered` lk.plague note of a carrier to the plague leaving it."""
    notes_of = spans_of(trace, "lk.plague")
    waits = []
    for hold in plague_holds(trace):
        if hold["until"] is None or trace.entries.get(hold["unit"]) in PLAGUE_ADD_REACH:
            continue
        ready = next((start for value, start, _ in notes_of.get(hold["unit"], [])
                      if rule_of(value) == "delivered" and hold["from"] <= start <= hold["until"]), None)
        if ready is not None:
            waits.append((hold["until"] - ready) / 1000)
    return waits


def show_hops(hops: collections.Counter, waits: list[float]) -> None:
    for kind in ("fresh", "Shambling", "ghoul", "member"):
        went = collections.Counter({to: count for (left, to), count in hops.items() if left == kind})
        if went:
            print(f"    {'a fresh plague' if kind == 'fresh' else f'off a {kind}'} went to: "
                  + ", ".join(f"{to} {count}" for to, count in went.most_common()))
    if waits:
        print(f"    dispelled a median {statistics.median(waits):.1f} s after the carrier read delivered,"
              f" {sum(wait > DISPEL_LATE_S for wait in waits)} of {len(waits)} later than {DISPEL_LATE_S:.0f} s")


def show_life(trace: Trace) -> None:
    if refuse(trace, "LIFE"):
        return
    rows = life_rows(trace)
    if not rows:
        print("  no Shambling in phase one")
        return
    print(f"  each Shambling until the first winter or the end at {clock(phase_one_stop(trace))}")
    for row in rows:
        print(f"    wave {row['wave']} from {clock(row['born'])}: {life_text([row])}")
    print("  the plague's way")
    show_hops(plague_hops(trace), dispel_waits(trace))


def guide_first_two(trace: Trace) -> tuple[str, bool | None]:
    rows = [row for row in life_rows(trace) if row["wave"] <= 2]
    if not rows:
        return "no Shambling in phase one", None
    listed = "; ".join((f"dead after {row['life'] / 1000:.0f} s" if not row["left"] else f"{row['left']:.0f}% left")
                       + f", plague on it {row['up']:.0%}" for row in rows)
    return listed, all(not row["left"] for row in rows)


def shard_near(spot) -> bool:
    return any(dist2(spot, shard) <= SHARD_YD for shard in ICE_SHARDS)


def step_walks(trace: Trace) -> dict[str, collections.Counter]:
    """Per role, the walks of 6 yd or more to the place a trap's step moved their group to: `walks`, those that `began`
    with the trap walk, and those of them that set off more than AWAY_DEG off the way (`away`)."""
    spots = ring_spots(trace)
    alive = track(trace, roster_guids(trace), ("t", "x", "y", "hp"))
    moves: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("x") is not None and rec.get("by") == TRAP_DODGE_WALK:
            moves[rec["g"]].append(rec)
    out: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for step in ring_steps(trace):
        when = step["t"]
        if step["cause"] != "trap":
            continue
        for guid, rows in alive.items():
            role = trace.role(guid)
            if role not in STEP_LINES or STEP_LINES[role] != step["line"]:
                continue
            goal = place_at(spots[step["line"]], when + STEP_PLACES_MS)
            now = next((row for row in reversed(rows) if row[0] <= when), None)
            if not goal or not now or now[3] <= 0:
                continue
            here = now[1:3]
            if dist2(here, goal) < STEP_WALK_YD:
                continue
            out[role]["walks"] += 1
            first = next((rec for rec in moves[guid] if when - STEP_LEAD_MS <= rec["t"] <= when + STEP_BEGIN_MS), None)
            if first is None:
                continue
            out[role]["began"] += 1
            out[role]["away"] += off_facing([0, *here, 0, math.atan2(goal[1] - here[1], goal[0] - here[0])],
                                            [0, first["x"], first["y"]]) > AWAY_DEG
    return out


def shard_freezes(trace: Trace) -> list[tuple[int, int, int]]:
    """Phase one stretches of FROZEN_MS or more in which a living damage dealer sent at a unit stood beside an
    ice shard without a cast: `(guid, from, until)`."""
    stop = phase_one_stop(trace)
    dealers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    casts: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in dealers:
            casts[rec["s"]].append(rec["t"])
    picks = spans_of(trace, "lk.target")
    out = []
    for guid, rows in track(trace, dealers, ("t", "x", "y", "hp")).items():
        run = None
        for when, x, y, health in [row for row in rows if row[0] <= stop] + [(stop, 0.0, 0.0, 0)]:
            broken = run and (health <= 0 or dist2(run[1], (x, y)) > STOOD_YD
                              or any(run[0] < cast <= when for cast in casts[guid]))
            if broken:
                held = span_at(picks.get(guid, []), (run[0] + run[2]) // 2)
                if run[2] - run[0] >= FROZEN_MS and held and " " in held[0]:
                    out.append((guid, run[0], run[2]))
                run = None
            if health > 0 and when >= FROZEN_FROM_MS and shard_near((x, y)):
                run = (run[0], run[1], when) if run else (when, (x, y), when)
    return out


def phase_one_infests(trace: Trace) -> list[dict]:
    """Per phase one Infest: `died` with it on, and `late`, landed within LATE_INFEST_MS of the first winter."""
    first = first_winter(trace)
    stop = phase_one_stop(trace)
    return [{"died": row["died"], "late": first is not None and row["land"] >= first - LATE_INFEST_MS}
            for row in infest_rows(trace) if row["cast"] <= stop]


def shamblings_up(trace: Trace) -> dict[int, int]:
    """Phase one time in ms with that many or more Shamblings alive, for two and three."""
    stop = phase_one_stop(trace)
    up = {2: 0, 3: 0}
    before = None
    for rec in trace.of("snap"):
        when = rec["t"]
        if not 0 <= when <= stop:
            continue
        lasted = min(when - before, SNAP_GAP_MS) if before is not None else 0
        before = when
        alive = sum(trace.entries.get(row[0]) == SHAMBLING_HORROR and len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0
                    for row in rec.get("u", []))
        for count in up:
            up[count] += lasted * (alive >= count)
    return up


def ranged_pulls(trace: Trace) -> int:
    """Phase one Shamblings that left a living tank for a ranged damage dealer."""
    stop = phase_one_stop(trace)
    alive = alive_check(trace, roster_guids(trace))
    out = 0
    for rows in shambling_victims(trace).values():
        for (_, was), (when, now) in zip(rows, rows[1:]):
            out += (when <= stop and trace.role(was) == "tank" and trace.role(now) == "ranged" and alive(was, when))
    return out


def winter_targets(trace: Trace) -> collections.Counter:
    """The first winter's living ranged damage dealers, in snapshots from WINTER_SETTLED_MS in: `all`, `idle` with no
    unit in lk.target, and each rule that named one."""
    first = first_winter(trace)
    out: collections.Counter = collections.Counter()
    if first is None:
        return out
    stop = next(until for value, _, until in icc.phase_steps(trace) if value == "winter1")
    ranged = {guid for guid in roster_guids(trace) if trace.role(guid) == "ranged"}
    picks = spans_of(trace, "lk.target")
    for guid, rows in track(trace, ranged, ("t", "hp")).items():
        spans = iter(picks.get(guid, []))
        held = next(spans, None)
        for when, health in rows:
            while held and held[2] <= when:
                held = next(spans, None)
            if not first + WINTER_SETTLED_MS <= when < stop or health <= 0:
                continue
            value = held[0] if held and held[1] <= when else "none"
            out["all"] += 1
            out[rule_of(value) if " " in value else "idle"] += 1
    return out


def leftover_ends(trace: Trace) -> list[tuple[float, float]]:
    """Per Shambling alive into the first winter, its health then and at that winter's end, 0 for one that died."""
    first = first_winter(trace)
    if first is None:
        return []
    stop = next(until for value, _, until in icc.phase_steps(trace) if value == "winter1")
    out = []
    for unit in winter_shamblings(trace, first):
        rows = [(when, row[SNAP_HEALTH]) for when, row in samples_of(trace, SHAMBLING_HORROR) if row[0] == unit]
        start = next(health for when, health in rows if when >= first)
        last, health = [pair for pair in rows if pair[0] <= stop][-1]
        out.append((start, health if last >= stop - SHAMBLING_GONE_MS else 0.0))
    return out


def winter_pets(trace: Trace) -> collections.Counter:
    """Living hunter and warlock pets in snapshots from PETS_SETTLED_MS into the first winter: `all`, `storm`
    inside it, `him`, `sphere` by the unit each is on."""
    first = first_winter(trace)
    out: collections.Counter = collections.Counter()
    if first is None:
        return out
    stop = next(until for value, _, until in icc.phase_steps(trace) if value == "winter1")
    wanted = {THE_LICH_KING: "him", ICE_SPHERE: "sphere"}
    for rec in trace.of("snap"):
        if not first + PETS_SETTLED_MS <= rec["t"] < stop:
            continue
        for row in rec.get("u", []):
            if (row[0] >> 32 != PERMANENT_PET or row[0] not in trace.owners or len(row) <= SNAP_VICTIM
                    or row[SNAP_HEALTH] <= 0):
                continue
            out["all"] += 1
            out["storm"] += dist2((row[1], row[2]), LK_CENTRE) <= WINTER_OUT_YD
            out[wanted.get(trace.entries.get(row[SNAP_VICTIM]), "other")] += 1
    return out


def frozen_inside(trace: Trace, start: int, stop: int) -> bool:
    """Whether two snapshots in a row stand more than SNAP_GAP_MS apart between `start` and `stop`."""
    stamps = [rec["t"] for rec in trace.of("snap") if start - SNAP_GAP_MS <= rec["t"] <= stop + SNAP_GAP_MS]
    return any(after - before > SNAP_GAP_MS and before < stop and after > start
               for before, after in zip(stamps, stamps[1:]))


def entrance_row(trace: Trace) -> dict | None:
    """What the walk into phase two took, from ENTRANCE_LEAD_MS before it to ENTRANCE_TAIL_MS after: `deaths`,
    `shrieks` (Soul Shriek hits on anyone but a tank), `bursts` (Ice Spheres), `tank` (a death of the free tank) and
    `frozen`. None without a phase two, or when the pull ends inside the stretch with less than half the raid dead."""
    two = next((start for value, start, _ in icc.phase_steps(trace) if value == "two"), None)
    if two is None:
        return None
    start, stop = two - ENTRANCE_LEAD_MS, two + ENTRANCE_TAIL_MS
    roster = roster_guids(trace)
    roles = spans_of(trace, "lk.tank")
    dropped = falls(trace)
    deaths = [death for death in combat_deaths(trace)
              if start <= death["t"] <= stop and (death.get("g"), death["t"]) not in dropped]
    lost = {death.get("g") for death in combat_deaths(trace) if death["t"] <= stop}
    if icc.pull_end(trace) < stop and len(lost) * 2 < len(roster):
        return None
    hits = [rec for rec in trace.of("dmg") if start <= rec["t"] <= stop and rec.get("d") in roster]
    return {"deaths": len(deaths),
            "shrieks": sum(rec.get("sp") in SOUL_SHRIEK and trace.role(rec["d"]) != "tank" for rec in hits),
            "bursts": len({rec.get("s") for rec in hits if rec.get("sp") in ICE_BURST}),
            "tank": any(role_at(roles, death.get("g"), death["t"] - 1) == "free" for death in deaths),
            "frozen": frozen_inside(trace, start, stop)}


def first_swings(trace: Trace) -> list[dict]:
    """Per Raging Spirit that swung: `t`, `raider` (its first swing hit no tank), `died` (and killed within
    DEATH_AFTER_HIT_MS), `early` (a tank's taunt landed inside its root), `frozen` (from its call to that swing)."""
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"} | tank_guids(trace)
    swings: dict[int, dict] = {}
    for rec in trace.of("dmg"):
        if not rec.get("sp") and rec.get("d") in roster and trace.entries.get(rec.get("s")) == RAGING_SPIRIT:
            swings.setdefault(rec["s"], rec)
    deaths: dict[int, list[int]] = {}
    for rec in trace.of("death"):
        deaths.setdefault(rec.get("g"), []).append(rec["t"])
    taunts = [rec for rec in trace.of("cast") if rec.get("sp") in TAUNTS and rec.get("s") in tanks]
    rows = []
    for unit, samples in spirit_samples(trace).items():
        swing = swings.get(unit)
        if swing is None:
            continue
        born, when, raider = samples[0][0], swing["t"], swing["d"] not in tanks
        rows.append({"t": when, "raider": raider,
                     "died": raider and any(0 <= died - when <= DEATH_AFTER_HIT_MS for died in deaths.get(swing["d"], [])),
                     "early": any(rec.get("tgt") == unit and born <= rec["t"] <= min(born + SPIRIT_ROOT_MS, when)
                                  for rec in taunts),
                     "frozen": frozen_inside(trace, born, when)})
    return rows


def unhealed_row(trace: Trace) -> dict:
    """The free tank in phase one from his first victim: `alone`, the ms no living healer stood within HEAL_REACH_YD,
    `off`, its yards from its place, PLACE_WALK_MS after each change of it, and `shockwave`, the members other than
    the victim a Shambling's Shockwave killed."""
    steps = icc.phase_steps(trace)
    roles = spans_of(trace, "lk.tank")
    spots = ring_spots(trace)["inner"]
    left = left_at(trace).get("inner", icc.pull_end(trace) + 1)
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    first = next((when for when, row in samples_of(trace, THE_LICH_KING)
                  if len(row) > SNAP_VICTIM and row[SNAP_VICTIM]), None)
    out = {"alone": 0, "off": [], "shockwave": sum(row["died"] for row in shockwave_rows(trace)
                                                   if phase_at(steps, row["cast"]) == "one")}
    snaps = [rec for rec in trace.of("snap") if first is not None and rec["t"] >= first
             and phase_at(steps, rec["t"]) == "one"]
    for rec, after in zip(snaps, snaps[1:]):
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0]
        tank = next((row for row in rows if role_at(roles, row[0], rec["t"]) == "free"), None)
        near = [dist2(tank[1:3], row[1:3]) for row in rows if row[0] in healers] if tank else []
        if near and min(near) > HEAL_REACH_YD:
            out["alone"] += min(after["t"] - rec["t"], SNAP_GAP_MS)
        held = next(((spot, since) for spot, since, until in spots if since <= rec["t"] < until), None)
        if tank and held and held[1] + PLACE_WALK_MS <= rec["t"] < left:
            out["off"].append(dist2(tank[1:3], held[0]))
    return out


def entrance_text(rows: list[dict]) -> list[str]:
    """What decision 433's first build is judged by."""
    lines = []
    told = [row["entrance"] for row in rows if row["entrance"]]
    clean = [row for row in told if not row["frozen"]]
    if told:
        count = max(len(clean), 1)
        lines.append(f"into phase two, {len(clean)} pull(s), {len(told) - len(clean)} more with a freeze left out: a pull"
                     f" {sum(row['deaths'] for row in clean) / count:.1f} deaths,"
                     f" {sum(row['shrieks'] for row in clean) / count:.1f} Soul Shriek hits on non-tanks,"
                     f" {sum(row['bursts'] for row in clean) / count:.2f} Ice Bursts (in"
                     f" {sum(row['bursts'] > 0 for row in clean)}); the free tank died in"
                     f" {sum(row['tank'] for row in clean)}")
    swings = [swing for row in rows for swing in row["swings"] if not swing["frozen"]]
    if swings:
        early = [swing for swing in swings if swing["early"]]
        lines.append(f"Raging Spirits' first swing: at a raider {sum(swing['raider'] for swing in swings)} of"
                     f" {len(swings)}, {sum(swing['died'] for swing in swings)} killed; taunted inside the root"
                     f" {len(early)}, {sum(swing['raider'] for swing in early)} of them lost")
    off = sorted(gap for row in rows for gap in row["unhealed"]["off"])
    lines.append(f"free tank in phase one: no healer within {HEAL_REACH_YD:.0f} yd"
                 f" {sum(row['unhealed']['alone'] for row in rows) / 1000 / max(len(rows), 1):.1f} s a pull"
                 + (f", {off[len(off) // 2]:.1f} yd off its place, 95% within {off[len(off) * 19 // 20]:.1f}" if off else "")
                 + f"; Shockwave killed {sum(row['unhealed']['shockwave'] for row in rows)} past its victim")
    return lines


def ice_burst_deaths(trace: Trace) -> int:
    return sum(trace.entries.get(death.get("killer")) == ICE_SPHERE for death in combat_deaths(trace))


def tank_blows(trace: Trace, phase: str = "one") -> list[dict]:
    """Every melee hit of BIG_HIT or more on an `lk.tank` tank in `phase`, his Soul Reaper's too: `t`, `tank`, its
    `duty`, `reaper`, `his`, and `healed`, whether a cast heal for it was under way, a Beacon of Light on it counted."""
    steps = icc.phase_steps(trace)
    roles = spans_of(trace, "lk.tank")
    healed = UnderWay(trace, AHEAD, icc.pull_end(trace))
    out = []
    for rec in trace.of("dmg"):
        reaper = rec.get("sp") in SOUL_REAPER
        if (rec.get("sp") and not reaper or rec.get("a", 0) < BIG_HIT or rec["t"] < AHEAD_FROM_MS
                or phase_at(steps, rec["t"]) != phase):
            continue
        if trace.entries.get(rec.get("s")) not in (THE_LICH_KING, SHAMBLING_HORROR, RAGING_SPIRIT):
            continue
        duty = role_at(roles, rec.get("d"), rec["t"] - 1)
        if duty not in ("holder", "free"):
            continue
        out.append({"t": rec["t"], "tank": rec["d"], "duty": duty, "healed": healed(rec["d"], rec["t"]),
                    "his": trace.entries.get(rec.get("s")) == THE_LICH_KING, "reaper": reaper})
    return out


def save_spans(trace: Trace, auras: frozenset = SAVE_AURAS) -> dict[int, list[tuple[int, int, int]]]:
    """Per tank: `(start, stop, spell)` of each button or external of `auras` on it, in order."""
    tanks = tank_guids(trace)
    began: dict[tuple[int, int], int] = {}
    out: dict[int, list[tuple[int, int, int]]] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") not in auras or rec.get("d") not in tanks:
            continue
        key = (rec["d"], rec["sp"])
        if not rec.get("r"):
            began.setdefault(key, rec["t"])
        elif key in began:
            out.setdefault(rec["d"], []).append((began.pop(key), rec["t"], rec["sp"]))
    for (tank, spell), start in began.items():
        out.setdefault(tank, []).append((start, icc.pull_end(trace), spell))
    return {tank: sorted(spans) for tank, spans in out.items()}


def doubled_saves(trace: Trace, phase: str = "one") -> tuple[int, int]:
    """A phase's saves on a tank, and those begun with another still on it for SAVE_OVERLAP_MS more."""
    steps = icc.phase_steps(trace)
    total = doubled = 0
    for spans in save_spans(trace).values():
        for index, (start, _, _) in enumerate(spans):
            if phase_at(steps, start) != phase:
                continue
            total += 1
            doubled += any(stop > start + SAVE_OVERLAP_MS for _, stop, _ in spans[:index])
    return total, doubled


def tank_deaths(trace: Trace, phase: str = "one") -> tuple[list[dict], int]:
    """A phase's tank deaths, each with its `duty` at the blow, `healed`, whether its last big hit had a heal under
    way, `up`, whether RAID_UP of the raid had not died yet, and `wake`, the most members one Shockwave killed within
    TANK_DEATH_WAKE_MS; and every other member's deaths."""
    steps = icc.phase_steps(trace)
    roles = spans_of(trace, "lk.tank")
    blows = tank_blows(trace, phase)
    up = raid_up(trace)
    waves = shockwave_rows(trace)
    rows = []
    others = 0
    for rec in combat_deaths(trace):
        if phase_at(steps, rec["t"]) != phase:
            continue
        duty = role_at(roles, rec.get("g"), rec["t"] - 50)
        if duty not in ("holder", "free"):
            others += 1
            continue
        last = [blow for blow in blows if blow["tank"] == rec["g"] and blow["t"] <= rec["t"]]
        rows.append({"t": rec["t"], "tank": rec["g"], "duty": duty, "healed": last[-1]["healed"] if last else None,
                     "up": up(rec["t"]),
                     "wake": max((wave["died"] for wave in waves if 0 <= wave["cast"] - rec["t"] <= TANK_DEATH_WAKE_MS),
                                 default=0)})
    return rows, others


def paladin_mana(trace: Trace, phase: str = "one") -> float | None:
    """The living healing paladins' lowest mana in the last snapshot of them before `phase` ends."""
    stop = next((until for value, _, until in icc.phase_steps(trace) if value == phase), icc.pull_end(trace))
    paladins = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal" and class_of(trace, guid) == "paladin"}
    mana: dict[int, float] = {}
    for rec in trace.of("snap"):
        if rec["t"] > stop:
            break
        for row in rec.get("u", []):
            if row[0] in paladins and len(row) > SNAP_MANA:
                if row[SNAP_HEALTH] > 0:
                    mana[row[0]] = row[SNAP_MANA]
                else:
                    mana.pop(row[0], None)
    return min(mana.values(), default=None)


def spell_name(trace: Trace, spell: int) -> str:
    return trace.spells.get(spell, f"spell {spell}")


def save_reasons(trace: Trace, phase: str) -> collections.Counter:
    steps = icc.phase_steps(trace)
    return collections.Counter(str(rec.get("txt", "")).split()[0] for rec in notes(trace, SAVE)
                               if phase_at(steps, rec["t"]) == phase)


def ahead_row(trace: Trace) -> dict:
    """What decision 413 is judged by, one pull."""
    steps = icc.phase_steps(trace)
    blows = tank_blows(trace)
    his = [blow for blow in blows if blow["his"] and blow["duty"] == "holder"]
    free = [blow for blow in blows if blow["duty"] == "free"]
    deaths, others = tank_deaths(trace)
    ones = [(start, stop) for value, start, stop in steps if value == "one"]
    return {**prediction_row(trace, AHEAD, SPIKE, ones), "one": sum(stop - start for start, stop in ones),
            "his": (sum(blow["healed"] for blow in his), len(his)),
            "free": (sum(blow["healed"] for blow in free), len(free)), "deaths": deaths, "others": others,
            "saves": save_reasons(trace, "one"), "doubled": doubled_saves(trace), "mana": paladin_mana(trace),
            "winter": first_winter(trace) is not None}


def ahead_text(rows: list[dict]) -> list[str]:
    """Decision 413's figures over `rows`' pulls."""
    saves = sum((row["saves"] for row in rows), collections.Counter())
    minutes = max(sum(row["one"] for row in rows) / 60000, 1 / 60)
    mana = [row["mana"] for row in rows if row["mana"] is not None]
    under = {key: (sum(row[key][0] for row in rows), sum(row[key][1] for row in rows)) for key in ("his", "free")}
    lost = {duty: [death for row in rows for death in row["deaths"] if death["duty"] == duty]
            for duty in ("holder", "free")}
    pulls = {duty: sum(any(death["duty"] == duty for death in row["deaths"]) for row in rows) for duty in lost}
    wakes = [death["wake"] for deaths in lost.values() for death in deaths if death["wake"] >= SHOCKWAVE_WIPE]
    return [
        ahead_line(rows, minutes),
        f"a cast heal under way at {share(*under['his'])} of his {under['his'][1]} hits of {BIG_HIT // 1000}k or more on"
        f" his tank, {share(*under['free'])} of {under['free'][1]} on the free tank",
        spike_line(rows),
        f"saves: {counted(saves)}; {sum(row['doubled'][1] for row in rows)} of {sum(row['doubled'][0] for row in rows)}"
        f" on top of another",
        f"phase one deaths: his tank {len(lost['holder'])} in {pulls['holder']} of {len(rows)} pull(s), the free tank"
        f" {len(lost['free'])} in {pulls['free']}, others {sum(row['others'] for row in rows)}"
        f" ({sum(row['others'] for row in rows if row['winter'])} in pulls that reached the winter);"
        f" {len(wakes)} Shockwave(s) killing {SHOCKWAVE_WIPE} or more within {TANK_DEATH_WAKE_MS // 1000} s of one,"
        f" {sum(wakes)} dead",
        f"the winter reached in {sum(row['winter'] for row in rows)} of {len(rows)}; paladin mana at phase one's end"
        f" {f'{sum(mana) / len(mana):.0f}% on average, {min(mana):.0f}% at the lowest' if mana else '-'}",
    ]


def spent_row(trace: Trace) -> dict:
    """How well one pull's heals ahead were spent in phases one and two, and what its discipline priests did there:
    `shields` cast over `alive` ms, and `theirs` of the heals ahead."""
    spans = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value in ("one", "two")]
    inside = lambda when: any(start <= when < stop for start, stop in spans)
    priests = {member["g"] for member in trace.header.get("roster", [])
               if (class_of(trace, member["g"]), member.get("s")) == DISCIPLINE and trace.role(member["g"]) == "heal"}
    seen: dict[int, tuple[int, bool]] = {}
    alive = 0
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] not in priests:
                continue
            last, up = seen.get(row[0], (rec["t"], False))
            alive += min(rec["t"] - last, SNAP_GAP_MS) if up else 0
            seen[row[0]] = (rec["t"], row[SNAP_HEALTH] > 0 and inside(rec["t"]))
    shields = sum(rec.get("s") in priests and rec.get("sp") in POWER_WORD_SHIELD and inside(rec["t"])
                  for rec in trace.of("cast"))
    theirs = [rec.get("g") in priests for rec in notes(trace, AHEAD)
              if str(rec.get("txt")).startswith("cast ") and inside(rec["t"])]
    return {**quality_row(trace, AHEAD, SPIKE, spans, {"Shockwave": SHOCKWAVE}), "alive": alive, "shields": shields,
            "theirs": (sum(theirs), len(theirs))}


def spent_text(rows: list[dict]) -> list[str]:
    alive = sum(row["alive"] for row in rows)
    theirs = [sum(row["theirs"][index] for row in rows) for index in (0, 1)]
    rate = f"{sum(row['shields'] for row in rows) * 60000 / alive:.1f}" if alive else "-"
    return [*quality_lines(rows, AHEAD_QUALITY),
            f"discipline priests: {rate} Power Word: Shield a minute alive; {SHIELDS_WAS}; {share(*theirs)} of the"
            f" {theirs[1]} heals ahead"]


def leftovers_two(trace: Trace) -> dict:
    """The Shamblings alive in phase two: `units`, their living snapshots `on` the free tank and `all` from
    LEFTOVER_FROM_MS in, and the members they `killed`."""
    steps = icc.phase_steps(trace)
    start = next(begin for value, begin, _ in steps if value == "two")
    roles = spans_of(trace, "lk.tank")
    units: set[int] = set()
    on = seen = 0
    for when, row in samples_of(trace, SHAMBLING_HORROR):
        if len(row) <= SNAP_VICTIM or row[SNAP_HEALTH] <= 0 or phase_at(steps, when) != "two":
            continue
        units.add(row[0])
        if when >= start + LEFTOVER_FROM_MS:
            seen += 1
            on += role_at(roles, row[SNAP_VICTIM], when) == "free"
    killed = sum(rec.get("killer") in units and phase_at(steps, rec["t"]) == "two" for rec in combat_deaths(trace))
    return {"units": len(units), "on": on, "all": seen, "killed": killed}


def two_row(trace: Trace) -> dict | None:
    """What decisions 414 a and b are judged by, one pull that reached phase two."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos:
        return None
    blows = tank_blows(trace, "two")
    under = {"his": [blow["healed"] for blow in blows if blow["duty"] == "holder" and blow["his"] and not blow["reaper"]],
             "reaper": [blow["healed"] for blow in blows if blow["reaper"]],
             "free": [blow["healed"] for blow in blows if blow["duty"] == "free" and not blow["reaper"]]}
    reapers = reaper_times(trace)
    deaths = [{**death, "reaper": any(0 <= death["t"] - when <= REAPER_DEATH_MS for when in reapers)}
              for death in tank_deaths(trace, "two")[0] if death["up"]]
    return {**prediction_row(trace, AHEAD, SPIKE, twos), "ms": sum(stop - start for start, stop in twos),
            "under": {key: (sum(healed), len(healed)) for key, healed in under.items()}, "deaths": deaths,
            "saves": save_reasons(trace, "two"), "doubled": doubled_saves(trace, "two"),
            "mana": paladin_mana(trace, "two"), "loose": leftovers_two(trace)}


def two_text(rows: list[dict]) -> list[str]:
    """Decisions 414 a's and b's figures over `rows`' pulls."""
    under = {key: [sum(row["under"][key][index] for row in rows) for index in (0, 1)] for key in ("his", "reaper", "free")}
    lost = {duty: [death for row in rows for death in row["deaths"] if death["duty"] == duty]
            for duty in ("holder", "free")}
    pulls = {duty: sum(any(death["duty"] == duty for death in row["deaths"]) for row in rows) for duty in lost}
    mana = [row["mana"] for row in rows if row["mana"] is not None]
    left = [row["loose"] for row in rows if row["loose"]["units"]]
    minutes = max(sum(row["ms"] for row in rows) / 60000, 1 / 60)
    return [
        ahead_line(rows, minutes),
        f"a cast heal under way at {share(*under['his'])} of his {under['his'][1]} hits of {BIG_HIT // 1000}k or more on"
        f" his tank, {share(*under['reaper'])} of {under['reaper'][1]} Soul Reapers, {share(*under['free'])} of"
        f" {under['free'][1]} on the free tank",
        spike_line(rows),
        f"saves: {counted(sum((row['saves'] for row in rows), collections.Counter()))};"
        f" {sum(row['doubled'][1] for row in rows)} of {sum(row['doubled'][0] for row in rows)} on top of another",
        f"tank deaths with the raid up: his {len(lost['holder'])} in {pulls['holder']} of {len(rows)} pull(s),"
        f" {sum(death['reaper'] for death in lost['holder'])} within {REAPER_DEATH_MS // 1000} s of a Soul Reaper, the"
        f" free one {len(lost['free'])} in {pulls['free']}; paladin mana at its end"
        f" {f'{sum(mana) / len(mana):.0f}% on average, {min(mana):.0f}% at the lowest' if mana else '-'}",
        f"leftover Shamblings: {sum(row['units'] for row in left)} in {len(left)} pull(s), on the free tank"
        f" {share(sum(row['on'] for row in left), sum(row['all'] for row in left))} of the time,"
        f" {sum(row['killed'] for row in left)} killed by one",
    ]


def standing_check(trace: Trace):
    """Whether one of the living healers `lk.healsahead` names stood still within HEAL_REACH_YD of a tank at a time."""
    named = spans_of(trace, "lk.healsahead")
    places = track(trace, roster_guids(trace), ("t", "x", "y", "hp"))

    def spot(guid: int, when: int) -> tuple | None:
        rows = places.get(guid, [])
        index = bisect.bisect_right(rows, when, key=lambda row: row[0])
        return rows[index - 1] if index and rows[index - 1][3] > 0 else None

    def standing(tank: int, when: int) -> bool:
        at = spot(tank, when)
        for guid, spans in named.items():
            held = span_at(spans, when)
            now, before = spot(guid, when), spot(guid, when - STANDING_LOOK_MS)
            if (held and not off(held[0]) and at and now and before and dist2(now[1:3], before[1:3]) < 1
                    and dist2(now[1:3], at[1:3]) <= HEAL_REACH_YD):
                return True
        return False

    return standing


def three_pace(trace: Trace, spans: list[tuple[int, int]]) -> dict:
    """While HARVEST_UP of the raid lives in phase three: `lost`, the damage he took, `ms`, how long, and `aims`, what
    the living ranged damage dealers aimed at, a snapshot each: `him`, `vile` or `else`."""
    roster = roster_guids(trace)
    ranged = {guid for guid in roster if trace.role(guid) == "ranged"}
    part, whole = HARVEST_UP
    held = {guid: (100.0, 0) for guid in roster}
    aims: collections.Counter = collections.Counter()
    lost, ms, last = 0.0, 0, None
    for rec in trace.of("snap"):
        rows = rec.get("u", [])
        held.update((row[0], (row[SNAP_HEALTH], row[SNAP_VICTIM])) for row in rows if len(row) > SNAP_VICTIM)
        up = sum(held[guid][0] > 0 for guid in roster) * whole >= len(roster) * part
        if not up or not any(start <= rec["t"] < stop for start, stop in spans):
            last = None
            continue
        seen = {row[0] for row in rows}
        for guid in ranged & seen:
            health, victim = held[guid]
            if health > 0:
                entry = trace.entries.get(victim)
                aims["him" if entry == THE_LICH_KING else "vile" if entry == VILE_SPIRIT else "else"] += 1
        him = next((guid for guid in seen & held.keys() if trace.entries.get(guid) == THE_LICH_KING), None)
        if him is None:
            continue
        if last and rec["t"] - last[0] <= SNAP_GAP_MS:
            lost += max(last[1] - held[him][0], 0.0) / 100 * trace.maxhp.get(him, 0)
            ms += rec["t"] - last[0]
        last = (rec["t"], held[him][0])
    return {"lost": lost, "ms": ms, "aims": aims}


def three_row(trace: Trace) -> dict | None:
    """What decision 443 d is judged by, one pull that got to phase three: `blows`, per hit of his on his tank, his Soul
    Reapers left out, whether a healer who heals ahead stood in reach and whether a cast heal was under way; `deaths`,
    his tank dead with RAID_UP of the raid not dead yet, `raged` of them after his Berserk; and `caught`, the healers killed by a Defile or a Spirit Burst
    within CAUGHT_MS of a heal they cast ahead."""
    spans = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "three"]
    if not spans:
        return None
    standing, rage = standing_check(trace), berserk_at(trace)
    lost = [death["t"] for death in tank_deaths(trace, "three")[0] if death["up"] and death["duty"] == "holder"]
    casts = [(rec["t"], rec.get("g")) for rec in notes(trace, AHEAD) if str(rec.get("txt")).startswith("cast ")
             and any(start <= rec["t"] < stop for start, stop in spans)]
    return {**prediction_row(trace, AHEAD, SPIKE, spans), "ms": sum(stop - start for start, stop in spans),
            "blows": [(standing(blow["tank"], blow["t"]), blow["healed"]) for blow in tank_blows(trace, "three")
                      if blow["duty"] == "holder" and blow["his"] and not blow["reaper"]],
            "deaths": len(lost), "raged": sum(when >= rage for when in lost),
            "caught": sum(last_blow(rec) in SPIRIT_BURST + DEFILE
                          and any(guid == rec["g"] and 0 <= rec["t"] - when <= CAUGHT_MS for when, guid in casts)
                          for rec in combat_deaths(trace)),
            "pace": three_pace(trace, spans)}


def three_text(rows: list[dict]) -> list[str]:
    blows = [blow for row in rows for blow in row["blows"]]
    told = {stood: [healed for standing, healed in blows if standing == stood] for stood in (True, False)}
    minutes = max(sum(row["ms"] for row in rows) / 60000, 1 / 60)
    aims = sum((row["pace"]["aims"] for row in rows), collections.Counter())
    part, whole = HARVEST_UP
    return [
        f"{ahead_line(rows, minutes)}; {sum(row['caught'] for row in rows)} healer(s) killed by a Defile or a Spirit"
        f" Burst within {CAUGHT_MS // 1000} s of casting one",
        f"a cast heal under way at {share(sum(healed for _, healed in blows), len(blows))} of his {len(blows)} hits of"
        f" {BIG_HIT // 1000}k or more on his tank, {share(sum(told[True]), len(told[True]))} of the {len(told[True])} with"
        f" a healer ahead standing in reach, {share(sum(told[False]), len(told[False]))} of the others; his tank dead with"
        f" the raid up {sum(row['deaths'] for row in rows)} time(s) in {sum(row['deaths'] > 0 for row in rows)} of"
        f" {len(rows)} pull(s), {sum(row['raged'] for row in rows)} of them after his Berserk",
        spike_line(rows),
        f"with {part} in {whole} of the raid alive he takes"
        f" {sum(row['pace']['lost'] for row in rows) / max(sum(row['pace']['ms'] for row in rows), 1):.0f}k damage a second;"
        f" the living ranged aim at him {share(aims['him'], aims.total())} of the time, at a Vile Spirit"
        f" {share(aims['vile'], aims.total())}"]


def show_ahead(trace: Trace) -> None:
    if refuse(trace, "AHEAD"):
        return
    row = ahead_row(trace)
    for line in ahead_text([row]):
        print(f"  {line}")
    later = two_row(trace)
    if later:
        for line in two_text([later]):
            print(f"  phase two, {line}")
    last = three_row(trace)
    if last:
        for line in three_text([last]):
            print(f"  phase three, {line}")
    for line in spent_text([spent_row(trace)]):
        print(f"  {line}")
    if row["healers"]:
        print("  casts ahead by healer: " + ", ".join(f"{trace.name(guid)} {count}"
                                                      for guid, count in row["healers"].most_common()))
    saves = save_spans(trace)
    for death in row["deaths"]:
        near = ", ".join(f"{spell_name(trace, spell)} {(start - death['t']) / 1000:+.1f} s" for start, _, spell
                         in saves.get(death["tank"], []) if death["t"] - SAVE_RECENT_MS <= start <= death["t"])
        answers = sum(death["t"] - SPIKE_LOOK_MS <= rec["t"] <= death["t"] for rec in notes(trace, SPIKE))
        healed = {None: "no big hit before it", True: "a heal under way", False: "no heal under way"}[death["healed"]]
        print(f"    {clock(death['t'])}  {trace.name(death['tank'])}, {death['duty']}: {healed}; {answers} spike"
              f" answer(s) in {SPIKE_LOOK_MS // 1000} s, saves {near or 'none'}; a Shockwave then killed {death['wake']}")


def phase_one_seen(trace: Trace) -> bool:
    return any(value == "one" for value, _, _ in icc.phase_steps(trace))


def tank_lives(trace: Trace, duty: str, what: str) -> tuple[str, bool | None]:
    if not phase_one_seen(trace):
        return "phase one not reached", None
    lost = [death for death in tank_deaths(trace)[0] if death["duty"] == duty]
    return f"{len(lost)} death(s) of {what} in phase one", not lost


def guide_holder_lives(trace: Trace) -> tuple[str, bool | None]:
    return tank_lives(trace, "holder", "his tank")


def guide_free_lives(trace: Trace) -> tuple[str, bool | None]:
    return tank_lives(trace, "free", "the free tank")


def guide_heals_ahead(trace: Trace) -> tuple[str, bool | None]:
    his = [blow["healed"] for blow in tank_blows(trace) if blow["his"] and blow["duty"] == "holder"]
    if not his:
        return f"no hit of {BIG_HIT // 1000}k on his tank", None
    return f"a cast heal under way at {share(sum(his), len(his))} of his {len(his)} hits", sum(his) >= UNDER_WAY_SHARE * len(his)


def guide_death_wake(trace: Trace) -> tuple[str, bool | None]:
    deaths = tank_deaths(trace)[0]
    if not deaths:
        return "no tank died in phase one", None
    worst = max(death["wake"] for death in deaths)
    return (f"the worst Shockwave within {TANK_DEATH_WAKE_MS // 1000} s of a tank's death killed {worst}",
            worst < SHOCKWAVE_WIPE)


def guide_paladin_mana(trace: Trace) -> tuple[str, bool | None]:
    mana = paladin_mana(trace) if first_winter(trace) is not None else None
    if mana is None:
        return "no healing paladin alive at the winter", None
    return f"{mana:.0f}% left at phase one's end", mana >= PALADIN_MANA_PCT


def guide_single_saves(trace: Trace) -> tuple[str, bool | None]:
    total, doubled = doubled_saves(trace)
    if not total:
        return "no save on a tank in phase one", None
    return f"{doubled} of {total} saves on top of another", not doubled


def guide_winter_reached(trace: Trace) -> tuple[str, bool | None]:
    if not phase_one_seen(trace):
        return "phase one not reached", None
    seen = first_winter(trace) is not None
    return "the winter reached" if seen else "the pull ended in phase one", seen


def guide_raid_lives(trace: Trace) -> tuple[str, bool | None]:
    if not phase_one_seen(trace):
        return "phase one not reached", None
    others = tank_deaths(trace)[1]
    return f"{others} death(s) off the tanks in phase one", others <= RAID_DEATHS


def guide_two_lives(trace: Trace) -> tuple[str, bool | None]:
    row = two_row(trace)
    if row is None:
        return "phase two not reached", None
    lost = collections.Counter(death["duty"] for death in row["deaths"])
    return f"his tank {lost['holder']}, the free tank {lost['free']} dead in phase two with the raid up", not lost


def guide_two_ahead(trace: Trace) -> tuple[str, bool | None]:
    his = [blow["healed"] for blow in tank_blows(trace, "two") if blow["his"]]
    if not his:
        return f"no hit of his of {BIG_HIT // 1000}k in phase two", None
    return (f"a cast heal under way at {share(sum(his), len(his))} of his {len(his)} phase two hits",
            sum(his) >= UNDER_WAY_TWO * len(his))


def guide_leftover_two(trace: Trace) -> tuple[str, bool | None]:
    left = leftovers_two(trace) if "two" in reached(trace) else None
    if not left or not left["units"]:
        return "no Shambling alive in phase two", None
    return (f"{left['units']} Shambling(s) alive in phase two, on the free tank {share(left['on'], left['all'])} of the"
            f" time, {left['killed']} killed by one"), not left["killed"]


def sixth_after_winter(trace: Trace) -> bool | None:
    """Whether the second winter ended with fewer than SIXTH members dead; None where the pull never reached it."""
    stop = next((stop for value, _, stop in icc.phase_steps(trace) if value == "winter2"), None)
    if stop is None:
        return None
    dead = {rec["g"] for rec in combat_deaths(trace) if rec["t"] < stop}
    return stop < icc.pull_end(trace) and len(dead) < SIXTH


def round_text(rows: list[dict]) -> str:
    """Round 55's figures: each group's steps a pull, the way out ahead of the first winter and the camp on its side."""
    count = max(len(rows), 1)
    steps = sum((row["steps"] for row in rows), collections.Counter())
    told = "ring steps a pull: " + ", ".join(f"{RING_GROUPS[line]} {steps[line] / count:.1f}" for line in RING_KEYS)
    outs = [row for row in rows if row["first"] is not None and row["side"] is not None]
    if not outs:
        return told
    camp = [(row["first"] - left) / 1000 for row in outs if (left := row["left"].get("middle")) is not None]
    tank = [(row["first"] - left) / 1000 for row in outs if (left := row["left"].get("inner")) is not None]
    sides = collections.Counter(row["side"]["side"] for row in outs)
    return (f"{told}; off for the first winter ahead of it: the camp in {len(camp)}"
            + (f", a median {median(camp):.1f} s" if camp else "") + f", the free tank in {len(tank)}"
            + (f", {median(tank):.1f} s" if tank else "")
            + f"; {sum(row['side']['there'] for row in outs)} of {sum(row['side']['camp'] for row in outs)} ranged and"
            " healers on its side as it lands; sides "
            + ", ".join(f"{side:.0f} deg {seen}" for side, seen in sorted(sides.items())))


def leftover_tank_row(trace: Trace) -> dict:
    """Round 56's figures: `dead`, whether the free tank died before phase two; `unhealed` and `uncalmed`, the ms from
    its setting off to Remorseless Winter's cast with no living healer within HEAL_REACH_YD of it, and no living hunter
    within TRANQ_REACH_YD of any Shambling on it; `plagues`, the ms each plague stayed on a tank in the first winter with
    a Shambling on it within TANK_PLAGUE_YD; `opens`, `[casts, hit, died]` of the Soul Shrieks and Shockwaves on a tank
    in phase two's first TWO_OPENS_MS, those past their victim."""
    steps = icc.phase_steps(trace)
    first = first_winter(trace)
    two = next((start for value, start, _ in steps if value == "two"), None)
    until = two if two is not None else icc.pull_end(trace)
    roles = spans_of(trace, "lk.tank")
    roster = roster_guids(trace)
    out = {"unhealed": 0, "uncalmed": 0, "plagues": [], "opens": [0, 0, 0],
           "dead": any(rec["t"] < until and rec.get("g") in roster and role_at(roles, rec["g"], rec["t"] - 1) == "free"
                       for rec in combat_deaths(trace))}

    left, stop = way_out(trace)["tank"], phase_one_stop(trace)
    hunters = {rec["s"] for rec in trace.of("cast") if rec.get("sp") in TRANQUILIZING_SHOT and rec["s"] in roster}
    snaps = [rec for rec in trace.of("snap") if left is not None and left <= rec["t"] <= stop]
    for rec, after in zip(snaps, snaps[1:]):
        rows = [row for row in rec.get("u", []) if len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0]
        tank = next((row for row in rows if role_at(roles, row[0], rec["t"]) == "free"), None)
        if not tank:
            continue
        for key, helpers, wards, reach in (
                ("unhealed", {guid for guid in roster if trace.role(guid) == "heal"}, [tank], HEAL_REACH_YD),
                ("uncalmed", hunters, [row for row in rows if trace.entries.get(row[0]) == SHAMBLING_HORROR
                                       and row[SNAP_VICTIM] == tank[0]], TRANQ_REACH_YD)):
            gaps = [dist2(ward[1:3], row[1:3]) for row in rows if row[0] in helpers for ward in wards]
            if gaps and min(gaps) > reach:
                out[key] += min(after["t"] - rec["t"], SNAP_GAP_MS)

    landed: dict[int, int] = {}
    held = [(when, row) for when, row in samples_of(trace, SHAMBLING_HORROR)
            if first is not None and when >= first and len(row) > SNAP_VICTIM and row[SNAP_HEALTH] > 0]
    for rec in trace.of("aura"):
        if (first is None or rec.get("sp") not in NECROTIC_PLAGUE + PLAGUE_JUMPED or not first <= rec["t"] < until
                or trace.role(rec["d"]) != "tank"):
            continue
        if not rec.get("r"):
            landed.setdefault(rec["d"], rec["t"])
        elif (since := landed.pop(rec["d"], None)) is not None:
            spot = at(trace, rec["d"], since)
            if spot and any(abs(when - since) <= SNAP_GAP_MS and row[SNAP_VICTIM] == rec["d"]
                            and dist2(spot, row[1:3]) <= TANK_PLAGUE_YD for when, row in held):
                out["plagues"].append(rec["t"] - since)

    rows = [(row, row["hit"]) for row in shriek_rows(trace)]
    rows += [(row, row["inside"] + row["cone"]) for row in shockwave_rows(trace)]
    for row, hit in rows:
        if two is not None and two <= row["cast"] <= two + TWO_OPENS_MS and trace.role(row["victim"]) == "tank":
            out["opens"] = [out["opens"][0] + 1, out["opens"][1] + hit, out["opens"][2] + row["died"]]
    return out


def leftover_tank_text(rows: list[dict]) -> str:
    count = max(len(rows), 1)
    stays = [stay for row in rows for stay in row["plagues"]]
    casts, hit, died = (sum(row["opens"][index] for row in rows) for index in range(3))
    return (f"the free tank dead before phase two in {sum(row['dead'] for row in rows)} of {len(rows)} pull(s); on its way"
            f" out no healer within {HEAL_REACH_YD:.0f} yd {sum(row['unhealed'] for row in rows) / 1000 / count:.1f} s a"
            f" pull, no hunter within {TRANQ_REACH_YD:.0f} yd of its Shamblings"
            f" {sum(row['uncalmed'] for row in rows) / 1000 / count:.1f} s; first winter plagues on a tank beside its"
            f" Shambling {len(stays)}, {sum(stay >= TANK_PLAGUE_MS for stay in stays)} for {TANK_PLAGUE_MS // 1000} s or"
            f" more; Soul Shrieks and Shockwaves on a tank in phase two's first {TWO_OPENS_MS // 1000} s: {casts} cast(s),"
            f" {hit} hit past it, {died} died")


def fury_row(trace: Trace) -> dict:
    """Round 62's stun: phase one's Shadowfury casts, `duty` those called by lk.stun and `spare` the rest, `ready` whether
    a warlock that casts it lived with it off cooldown as the free tank left for the first winter, None without both."""
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace)
    duties = spans_of(trace, "lk.stun")
    every = [rec for rec in trace.of("cast") if rec.get("sp") in SHADOWFURY and rec.get("s") in roster]
    casts = [rec for rec in every if phase_at(steps, rec["t"]) == "one"]
    duty = sum(any(not off(value) and start - FURY_CALL_MS <= rec["t"] <= stop + FURY_CALL_MS
                   for value, start, stop in duties.get(rec["s"], [])) for rec in casts)
    left = left_at(trace).get("inner") if first_winter(trace) is not None else None
    casters = {rec["s"] for rec in every}
    if left is None or not casters:
        return {"duty": duty, "spare": len(casts) - duty, "ready": None}
    dead = {rec["g"] for rec in combat_deaths(trace) if rec["t"] <= left}
    spent = {rec["s"] for rec in every if 0 <= left - rec["t"] < SHADOWFURY_MS}
    return {"duty": duty, "spare": len(casts) - duty, "ready": bool(casters - dead - spent)}


def fury_text(rows: list[dict]) -> str:
    outs = [row["ready"] for row in rows if row["ready"] is not None]
    return (f"Shadowfury in phase one: {sum(row['duty'] for row in rows)} called, {sum(row['spare'] for row in rows)} not;"
            f" ready as the free tank leaves for the first winter in {sum(outs)} of {len(outs)} pull(s)")


def bomb_rows(trace: Trace) -> list[dict]:
    """Per heroic trip into his sword: `alive` in its first snapshot, `died`, `bombs` of them within BOMB_KILL_MS of a
    Spirit Bomb on them, `spirits` to a Wicked Spirit's burst, `pairs` the raiders two blasts hit within BOMB_PAIR_MS,
    and `walked` and `stood`, the snapshots of the living on the move and still."""
    if not heroic(trace):
        return []
    roster = roster_guids(trace)
    out = []
    for phase, start, stop in icc.phase_steps(trace):
        if phase != "frostmourne":
            continue
        blasts: dict[int, list[int]] = collections.defaultdict(list)
        for rec in trace.of("dmg"):
            if rec.get("sp") in SPIRIT_BOMB and rec.get("d") in roster and start <= rec["t"] < stop + BOMB_KILL_MS:
                blasts[rec["d"]].append(rec["t"])
        dead = [rec for rec in combat_deaths(trace) if start <= rec["t"] < stop + BOMB_KILL_MS]
        moves: collections.Counter = collections.Counter()
        alive = None
        for rec in trace.of("snap"):
            if start <= rec["t"] < stop:
                living = [row for row in rec.get("u", [])
                          if row[0] in roster and len(row) > SNAP_MOVING and row[SNAP_HEALTH] > 0]
                alive = len(living) if alive is None else alive
                moves.update(bool(row[SNAP_MOVING]) for row in living)
        out.append({
            "alive": alive or 0, "died": len(dead),
            "bombs": sum(any(0 <= rec["t"] - when <= BOMB_KILL_MS for when in blasts.get(rec["g"], [])) for rec in dead),
            "spirits": sum(last_blow(rec) in SPIRIT_BURST for rec in dead),
            "pairs": sum(any(after - before <= BOMB_PAIR_MS for before, after in zip(hits, hits[1:]))
                         for hits in blasts.values()),
            "walked": moves[True], "stood": moves[False]})
    return out


def bomb_text(trips: list[dict]) -> str:
    alive = sum(trip["alive"] for trip in trips)
    walked = sum(trip["walked"] for trip in trips)
    return (f"heroic trips into his sword: {len(trips)}, {alive} in, {sum(trip['died'] for trip in trips)} died,"
            f" {sum(trip['bombs'] for trip in trips)} to Spirit Bombs ({sum(trip['bombs'] for trip in trips) / len(trips):.1f}"
            f" a trip), {sum(trip['spirits'] for trip in trips)} to Wicked Spirits; two blasts within"
            f" {BOMB_PAIR_MS // 1000} s on {share(sum(trip['pairs'] for trip in trips), alive)} of them; walking"
            f" {share(walked, walked + sum(trip['stood'] for trip in trips))} of the time")


def trip_rows(trace: Trace) -> list[dict]:
    """Per heroic Harvest Souls that puts somebody into his sword: `t`, `alive`, who went in, `health`, their mean at the
    cast, `lost`, those of them dead at the return, None with the pull over first, `fed`, his Harvested Souls then,
    `blasts` that hit BLAST_SHARE of the living at once, `ready`, the living druids with a Rebirth, `raised` and `again`,
    those raised inside and the ones of them dead at the return, `heals`, a raid heal in each of TRIP_HEALS_S, `casts`
    and `minutes` of the healers on the move inside, `sunk` under TRIP_SINK_Z and `out`, those past TRIP_SPOT_YD."""
    if not heroic(trace):
        return []
    roster = roster_guids(trace)
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    druids = {guid for guid in roster if class_of(trace, guid) == "druid"}
    alive, end, steps = alive_check(trace, roster), icc.pull_end(trace), floor_rows(trace)
    raises = [(when, guid) for when, guid, _ in casts_named(trace, REBIRTH)]
    begun: list[int] = []
    for when in harvest_casts(trace):
        if not begun or when - begun[-1] > TRIP_RETURN_MS:
            begun.append(when)

    out = []
    for when in begun:
        land, back = when + HARVEST_LAND_MS, when + TRIP_RETURN_MS
        inside = {guid: [(at, row) for at, row in rows if land - SNAP_GAP_MS <= at < back and in_frostmourne(row)]
                  for guid, rows in steps.items()}
        went = {guid for guid, rows in inside.items() if any(row[SNAP_HEALTH] > 0 for _, row in rows)}
        if not went:
            continue
        before = [last[-1] for guid in went
                  if (last := [row[SNAP_HEALTH] for at, row in steps[guid] if at <= when and row[SNAP_HEALTH] > 0])]
        hits: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
        for rec in trace.of("dmg"):
            if rec.get("sp") in SPIRIT_BOMB and rec.get("d") in went and land <= rec["t"] < back:
                hits[rec.get("s")].append((rec["t"], rec["d"]))
        blasts = 0
        for rows in hits.values():
            first = min(at for at, _ in rows)
            struck = {guid for at, guid in rows if at - first <= BLAST_MS}
            blasts += len(struck) >= BLAST_SHARE * sum(alive(guid, first - 1) for guid in went)
        risen = {guid for guid in went
                 if any(earlier[1][SNAP_HEALTH] <= 0 < later[1][SNAP_HEALTH]
                        for earlier, later in zip(inside[guid], inside[guid][1:]))}
        over = end < back
        heals = [at for at, _, _ in casts_named(trace, TRIP_HEALS)]
        walks = {guid: [(at, after) for (at, row), (after, _) in zip(inside[guid], inside[guid][1:])
                        if row[SNAP_HEALTH] > 0 and row[SNAP_MOVING] and after - at <= SNAP_GAP_MS]
                 for guid in healers & went}
        spots = [row for guid in went for at, row in inside[guid] if at >= land + SNAP_GAP_MS and row[SNAP_HEALTH] > 0]
        out.append({
            "t": when, "alive": len(went), "health": sum(before) / len(before) if before else 0.0,
            "lost": None if over else sum(not alive(guid, back) for guid in went),
            "fed": sum(rec.get("sp") in HARVESTED_SOUL and abs(rec["t"] - back) <= HARVESTED_MS
                       for rec in trace.of("cast")),
            "blasts": blasts,
            "ready": sum(alive(guid, when) and not any(guid == who and 0 < when - at < REBIRTH_COOLDOWN_MS
                                                       for at, who in raises) for guid in druids),
            "raised": len(risen), "again": 0 if over else sum(not alive(guid, back) for guid in risen),
            "heals": [any(when + start * 1000 <= at < when + stop * 1000 for at in heals) for start, stop in TRIP_HEALS_S],
            "casts": sum(not rec.get("tr") and any(at <= rec["t"] < after for at, after in walks.get(rec.get("s"), []))
                         for rec in trace.of("cast")),
            "minutes": sum(after - at for spans in walks.values() for at, after in spans) / 60000,
            "sunk": sum(row[3] < TRIP_SINK_Z for row in spots),
            "out": sum(math.hypot(row[1] - FM_CENTRE[0], row[2] - FM_CENTRE[1]) > TRIP_SPOT_YD + TRIP_SPOT_SLACK_YD
                       for row in spots)})
    return out


def trip_text(trips: list[dict]) -> list[str]:
    full = [trip for trip in trips if trip["alive"] >= TRIP_FULL and trip["lost"] is not None]
    clean = sum(not trip["lost"] for trip in full)
    count = max(len(full), 1)
    minutes = sum(trip["minutes"] for trip in trips)
    early, late = (sum(trip["heals"][index] for trip in trips) for index in (0, 1))
    return [f"trips into his sword with {TRIP_FULL} or more: {clean} of {len(full)} with nobody dead at the return"
            f" (aim 8 in 10), {sum(trip['lost'] for trip in full) / count:.1f} dead a trip, {sum(trip['fed'] for trip in full)}"
            f" Harvested Soul(s); blasts on half the raid {sum(trip['blasts'] for trip in full) / count:.2f} a trip;"
            f" in at {sum(trip['health'] for trip in full) / count:.0f}% health",
            f"in his sword, {len(trips)} trip(s): a Rebirth ready in {sum(trip['ready'] > 0 for trip in trips)},"
            f" {sum(trip['raised'] for trip in trips)} raised, {sum(trip['again'] for trip in trips)} of them dead again; a raid"
            f" heal at {TRIP_HEALS_S[0][0]} to {TRIP_HEALS_S[0][1]} s in {early}, at {TRIP_HEALS_S[1][0]} to"
            f" {TRIP_HEALS_S[1][1]} s in {late}; {sum(trip['casts'] for trip in trips) / minutes if minutes else 0:.0f} casts a"
            f" minute by a healer that walks; snapshots under Z {TRIP_SINK_Z:.0f} {sum(trip['sunk'] for trip in trips)}, past"
            f" {TRIP_SPOT_YD:.0f} yd {sum(trip['out'] for trip in trips)} (back out over 0)"]


PILE_WEAK_PCT = 60.0


def pile_row(trace: Trace) -> dict:
    """What the second winter's one pile is judged by, one pull. `into`, the damage Raging Spirits lost from that winter's
    start to the Quake's landing, None without that Quake or with fewer than TRIP_FULL alive at the start; `left`, per
    return of TRIP_FULL or more with nobody dead, `(health of each Raging Spirit alive then, ms until the last of those
    is dead or None)`."""
    roster = roster_guids(trace)
    alive, end = alive_check(trace, roster), icc.pull_end(trace)
    lives: dict[int, list[tuple[int, float]]] = {}
    for when, row in samples_of(trace, RAGING_SPIRIT):
        lives.setdefault(row[0], []).append((when, row[SNAP_HEALTH]))

    into = None
    for value, start, stop in icc.phase_steps(trace):
        quake = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") == QUAKE and start <= rec["t"] <= stop), None)
        if value != "winter2" or quake is None or sum(alive(guid, start) for guid in roster) < TRIP_FULL:
            continue
        into = 0.0
        for guid, samples in lives.items():
            seen = [health for when, health in samples if start <= when <= quake + EDGE_FALLS_MS]
            into += (100.0 - min(seen)) / 100 * trace.maxhp.get(guid, 0) if seen else 0.0

    left = []
    for trip in trip_rows(trace):
        back = trip["t"] + TRIP_RETURN_MS
        if trip["alive"] < TRIP_FULL or trip["lost"] != 0:
            continue
        up = {guid: samples for guid, samples in lives.items()
              if any(back - SNAP_GAP_MS <= when <= back + SNAP_GAP_MS and health > 0 for when, health in samples)}
        healths = [next(health for when, health in reversed(samples) if when <= back + SNAP_GAP_MS) for samples in up.values()]
        ends = [next((when for when, health in samples if when > back and health <= 0), samples[-1][0]) for samples in up.values()]
        last = max(ends, default=None)
        window = next((when for when in harvest_casts(trace) if when > back), end)
        left.append((healths, None if last is None or last >= window - SNAP_GAP_MS else last - back))
    return {"into": into, "left": left}


def pile_text(rows: list[dict]) -> str:
    into = [row["into"] / 1e6 for row in rows if row["into"] is not None]
    left = [pair for row in rows for pair in row["left"]]
    weak = [sum(health < PILE_WEAK_PCT for health in healths) for healths, _ in left]
    held = [pair for pair in left if pair[0]]
    gone = [until / 1000 for _, until in held if until is not None]
    return (f"second winter's one pile: a median {median(into) if into else 0:.1f}M into Raging Spirits by the Quake's landing in"
            f" {len(into)} winter(s) with {TRIP_FULL} or more up (5.8M before, aim 8M); {len(left)} clean return(s) with"
            f" {sum(len(healths) for healths, _ in left)} spirit(s), over one under {PILE_WEAK_PCT:.0f}% in"
            f" {sum(count > 1 for count in weak)}; all dead in {len(gone)} of {len(held)} window(s),"
            f" {f'a median {median(gone):.0f} s' if gone else 'none'} after the return (aim 21 s)")


def stretch_rows(trace: Trace) -> list[dict]:
    """What the one crossing between two trips is judged by, per return of TRIP_FULL or more with nobody dead: `first`, the
    fight's first return, `aims`, the living damage dealers' snapshots from it to the next Harvest Souls by role with those
    on the move, `sides`, how often the raid changed sides in it, `bursts`, the deaths by a Vile Spirit's burst, `raged`,
    those of them after his Berserk, and `ms`."""
    trips = trip_rows(trace)
    if not trips:
        return []
    dealers = {guid: trace.role(guid) for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    begun, end, deaths = harvest_casts(trace), icc.pull_end(trace), combat_deaths(trace)
    steps, rage = side_steps(trace), berserk_at(trace)
    out = []
    for trip in trips:
        if trip["alive"] < TRIP_FULL or trip["lost"] != 0:
            continue
        back = trip["t"] + TRIP_RETURN_MS
        stop = next((when for when in begun if when > back), end)
        aims: collections.Counter = collections.Counter()
        for rec in trace.of("snap"):
            if not back <= rec["t"] < stop:
                continue
            for row in rec.get("u", []):
                if row[0] in dealers and len(row) > SNAP_MOVING and row[SNAP_HEALTH] > 0:
                    aims.update([dealers[row[0]]] + ([f"{dealers[row[0]]} walk"] if row[SNAP_MOVING] else []))
        out.append({"first": trip is trips[0], "aims": aims, "ms": stop - back,
                    "sides": sum(before != after and back - SNAP_GAP_MS <= when < stop
                                 for (before, _), (after, when) in zip(steps, steps[1:])),
                    "bursts": sum(back <= rec["t"] < stop and last_blow(rec) in SPIRIT_BURST for rec in deaths),
                    "raged": sum(max(back, rage) <= rec["t"] < stop and last_blow(rec) in SPIRIT_BURST for rec in deaths)})
    return out


def lust_row(trace: Trace) -> dict:
    """What the two Bloodlusts of decision 470 are judged by, one pull. `casts`, the time of each Heroism or Bloodlust,
    those within LUST_LASTS_MS of the one before left out; `windows`, per heroic return with LUST_RAID or more alive that
    a next Harvest Souls ends, `(the fight's first, the health he lost to it, ms from the return to a Bloodlust in it or
    None, the damage dealers' HELD_COOLDOWNS cast within COOLDOWN_WITH_MS after that Bloodlust)`; `forty`,
    LUST_RAID or more alive as the second winter starts, None without one; `second`, the deaths of the second full
    Val'kyr wave in the SECOND_WAVE_MS from its grab, falls too, None without one or with fewer than COVER_ALIVE up."""
    roster = roster_guids(trace)
    alive, begun = alive_check(trace, roster), harvest_casts(trace)
    casts: list[int] = []
    for when, _, _ in casts_named(trace, LUST_NAMES):
        if not casts or when - casts[-1] > LUST_LASTS_MS:
            casts.append(when)

    his = [(when, row[SNAP_HEALTH]) for when, row in samples_of(trace, THE_LICH_KING)]
    dealers = {guid for guid in roster if trace.role(guid) in ("melee", "ranged")}
    held = [rec["t"] for rec in trace.of("cast")
            if rec.get("s") in dealers and rec.get("sp") in HELD_COOLDOWNS and not rec.get("tr")]
    windows = []
    for index, trip in enumerate(trip_rows(trace)):
        back = trip["t"] + TRIP_RETURN_MS
        stop = next((when for when in begun if when > back), None)
        if stop is None or sum(alive(guid, back + SNAP_GAP_MS) for guid in roster) < LUST_RAID:
            continue
        healths = [health for when, health in his if back <= when <= stop]
        lust = next((when for when in casts if back <= when < stop), None)
        windows.append((index == 0, healths[0] - healths[-1] if healths else 0.0, None if lust is None else lust - back,
                        0 if lust is None else sum(lust <= when <= lust + COOLDOWN_WITH_MS for when in held)))

    winter = next((start for value, start, _ in icc.phase_steps(trace) if value == "winter2"), None)
    wave = [row for row in carry_rows(trace) if row["wave"] == 2]
    second = None
    grab = min((row["t"] for row in wave), default=0)
    if len(wave) >= FULL_WAVE and sum(alive(guid, grab) for guid in roster) >= COVER_ALIVE:
        second = sum(rec.get("g") in roster and grab <= rec["t"] <= grab + SECOND_WAVE_MS for rec in trace.of("death"))
    return {"casts": casts, "windows": windows, "second": second,
            "forty": None if winter is None else sum(alive(guid, winter) for guid in roster) >= LUST_RAID}


def lust_text(rows: list[dict]) -> list[str]:
    pull = [row["casts"][0] for row in rows if row["casts"] and row["casts"][0] <= PULL_LUST_MS]
    later = [next((when for when in row["casts"] if when > PULL_LUST_MS), None) for row in rows]
    cast = [when for when in later if when is not None]
    told = []
    for label, first in (("first", True), ("later", False)):
        for name, wanted in (("with", True), ("without", False)):
            lost = [window[1] for row in rows for window in row["windows"]
                    if window[0] is first and (window[2] is not None) is wanted]
            told.append(f"{label} {name} one {f'{median(lost):.1f}%' if lost else '-'} in {len(lost)}")
    after = [window[2] / 1000 for row in rows for window in row["windows"] if window[2] is not None]
    helds = [window[3] for row in rows for window in row["windows"] if window[2] is not None]
    seconds = [row["second"] for row in rows if row["second"] is not None]
    forty = sum(row["forty"] is True for row in rows)
    return [f"Bloodlust: at the pull in {len(pull)} of {len(rows)}; a later one in {len(cast)},"
            f" {f'a median {clock(median(cast))}' if cast else 'none'}"
            f"{f', {median(after):.0f} s after the return with {statistics.fmean(helds):.1f} long cooldowns' if after else ''}"
            f"; two or more later in {sum(sum(when > PULL_LUST_MS for when in row['casts']) > 1 for row in rows)}",
            f"what he loses from a return with {LUST_RAID} or more to the next Harvest Souls, median: {', '.join(told)}"
            " (first without one 4.2% before, aim 5.5% with one)",
            f"the second winter begun with {LUST_RAID} or more alive in {forty} of {len(rows)} (17 of 30 before, out under"
            f" 13 of 30); dead in the second full Val'kyr wave {sum(seconds) / max(len(seconds), 1):.2f} in {len(seconds)}"
            " (0.13 before, out over 0.75)"]


def return_rows(trace: Trace) -> list[tuple[float | None, bool]]:
    """Per heroic return of RETURN_RAID or more before his Berserk that the raid crosses at: the seconds until half the
    healers alive then are RETURN_OVER_YD past the middle, None if they never are within RETURN_TANK_MS, and whether his
    tank died within RETURN_TANK_MS."""
    roster, sides, steps = roster_guids(trace), side_steps(trace), floor_rows(trace)
    alive, rage = alive_check(trace, roster), berserk_at(trace)
    lost = [death["t"] for death in tank_deaths(trace, "three")[0] if death["duty"] == "holder"]
    out = []
    for trip in trip_rows(trace):
        back = trip["t"] + TRIP_RETURN_MS
        side = next((side for side, when in sides if abs(when - back) <= RETURN_SIDE_MS), None)
        if side is None or back + RETURN_TANK_MS > rage or sum(alive(guid, back + SNAP_GAP_MS) for guid in roster) < RETURN_RAID:
            continue
        toward = -1 if SIDES.get(side) == "east" else 1
        over = []
        for guid in roster:
            if trace.role(guid) == "heal" and alive(guid, back + SNAP_GAP_MS):
                over.append(next((when - back for when, row in steps.get(guid, []) if back <= when <= back + RETURN_TANK_MS
                                  and not in_frostmourne(row) and toward * (row[2] - LK_CENTRE[1]) >= RETURN_OVER_YD),
                                 math.inf))
        half = median(over) if over else math.inf
        out.append((None if half == math.inf else half / 1000, any(back <= when <= back + RETURN_TANK_MS for when in lost)))
    return out


def return_text(rows: list[tuple[float | None, bool]]) -> str:
    over = [seconds for seconds, _ in rows if seconds is not None]
    late = [lost for seconds, lost in rows if seconds is None or seconds > RETURN_LATE_S]
    return (f"returns the raid crosses at, {len(rows)} with {RETURN_RAID} or more alive before his Berserk: half the healers over"
            f" the middle a median {f'{median(over):.1f} s' if over else '-'} after it, later than {RETURN_LATE_S:.0f} s in"
            f" {len(late)}; his tank dead within {RETURN_TANK_MS // 1000} s in {sum(lost for _, lost in rows)}, {sum(late)} of"
            " them after a late one")


def stretch_text(rows: list[dict]) -> str:
    aims = sum((row["aims"] for row in rows), collections.Counter())
    walks = ", ".join(f"{role} {share(aims[f'{role} walk'], aims[role])}" for role in ("melee", "ranged"))
    count = max(len(rows), 1)
    return (f"between two trips, {len(rows)} clean return(s), {sum(row['ms'] for row in rows) / 1000 / count:.0f} s each:"
            f" dealers walk {walks} of it (47% and 33% before, aim under 30%); {sum(row['sides'] for row in rows) / count:.1f}"
            f" change(s) of side each; {sum(row['bursts'] for row in rows)} killed by a Spirit Burst,"
            f" {sum(row['bursts'] for row in rows) / count:.1f} each (3.5 before), {sum(row['raged'] for row in rows)} of them"
            " after his Berserk")


def circle_text(rows: list[dict]) -> str:
    """The warlocks grabbed in wave one, over `rows` of returns_row."""
    rides = [ride for row in rows for ride in row["rides"] if ride["wave"] == 1 and ride["cls"] == "warlock"]
    without = sum(ride["call"] == NO_CIRCLE for ride in rides)
    return f"warlocks grabbed in wave one: {len(rides)}, {without} called for want of a circle (aim 2 in 30 pulls, out over 5)"


def apart_row(trace: Trace) -> dict | None:
    """What decision 463's third round is judged by, one pull that reached phase two, over its snapshots with COVER_ALIVE or
    more alive: `ms`, and of the hunter, mage and warlock damage dealers `alive`, `foot` and `walk`, the ms they lived,
    did so on foot and moved then, `seat`, those on a `p2 apart` place, and `him`, `valkyr` and `else`, the damage they
    dealt by what they aimed at. `dead`, `hits`, `healers` and `few` are `[theirs, the others']` of the Infests landing
    then: who died with it on, the members it hit, the living healers within HEAL_CAST_YD of those, a healer not
    counting itself, and the hits with fewer than HEALERS_FEW; a tank's hits are left out."""
    twos = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "two"]
    if not twos:
        return None

    roster = roster_guids(trace)
    seven = {guid for guid in roster if trace.role(guid) == "ranged" and class_of(trace, guid) in RETURN_CLASSES}
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    rides = [(row["g"], row["t"], row["stop"]) for row in carry_rows(trace)]
    out = {"ms": 0, "alive": 0, "foot": 0, "walk": 0, "seat": 0, "him": 0, "valkyr": 0, "else": 0,
           "dead": [0, 0], "hits": [0, 0], "healers": [0, 0], "few": [0, 0]}
    before: tuple[int, dict[int, list]] | None = None
    for rec in trace.of("snap"):
        rows = {row[0]: row for row in rec.get("u", []) if row[0] in roster and len(row) > SNAP_DEALT}
        up = sum(row[SNAP_HEALTH] > 0 for row in rows.values()) >= COVER_ALIVE
        if not up or not any(start <= rec["t"] < stop for start, stop in twos):
            before = None
            continue
        if before and rec["t"] - before[0] <= SNAP_GAP_MS:
            ms = rec["t"] - before[0]
            out["ms"] += ms
            aboard = {guid for guid, start, stop in rides if start <= before[0] < stop}
            for guid in seven & rows.keys() & before[1].keys():
                was = before[1][guid]
                if was[SNAP_HEALTH] <= 0:
                    continue
                out["alive"] += ms
                if guid not in aboard:
                    out["foot"] += ms
                    out["walk"] += ms if was[SNAP_MOVING] else 0
                aim = {THE_LICH_KING: "him", VALKYR_SHADOWGUARD: "valkyr"}.get(trace.entries.get(was[SNAP_VICTIM]), "else")
                out[aim] += max(rows[guid][SNAP_DEALT] - was[SNAP_DEALT], 0)
        before = (rec["t"], rows)

    for guid, spans in spans_of(trace, "lk.stack").items():
        if guid in seven:
            out["seat"] += sum(min(stop, until) - max(start, since) for value, start, stop in spans
                               if value.startswith(APART_SEAT) for since, until in twos if start < until and stop > since)

    alive = alive_check(trace, roster)
    spots = track(trace, roster, ("t", "x", "y"))
    stamps = {guid: [row[0] for row in samples] for guid, samples in spots.items()}

    def spot(guid: int, when: int) -> tuple | None:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return spots[guid][index - 1][1:] if index and alive(guid, when) else None

    for infest in infest_rows(trace):
        when = infest["land"]
        if not any(start <= when < stop for start, stop in twos) or sum(alive(guid, when) for guid in roster) < COVER_ALIVE:
            continue
        for guid in infest["dead"]:
            out["dead"][guid not in seven] += 1
        able = {guid: spot(guid, when) for guid in healers}
        for guid in roster:
            here = spot(guid, when) if trace.role(guid) != "tank" else None
            if here is None or any(rider == guid and start <= when < stop for rider, start, stop in rides):
                continue
            near = sum(dist2(here, there) <= HEAL_CAST_YD for healer, there in able.items() if there and healer != guid)
            for key, value in (("hits", 1), ("healers", near), ("few", near < HEALERS_FEW)):
                out[key][guid not in seven] += value
    return out


def apart_text(rows: list[dict]) -> list[str]:
    """The figures of `rows` of apart_row."""
    total = {key: sum(row[key] for row in rows) for key in ("ms", "alive", "foot", "walk", "seat", "him", "valkyr", "else")}
    dead, hits, healers, few = ([sum(row[key][index] for row in rows) for index in (0, 1)]
                                for key in ("dead", "hits", "healers", "few"))
    reach = [f"{healers[index] / hits[index]:.1f}, fewer than {HEALERS_FEW} for {share(few[index], hits[index])}" if hits[index]
             else "-" for index in (0, 1)]
    count, dealt = max(len(rows), 1), total["him"] + total["valkyr"] + total["else"]
    each = {key: f"{total[key] / total['alive']:.1f}k" if total["alive"] else "-" for key in ("him", "valkyr", "else")}
    return [f"phase two Infests with {COVER_ALIVE} or more alive killed {dead[0]} hunters, mages and warlocks and {dead[1]}"
            f" others in {len(rows)} pull(s) (out over 5 more of the first in 30); healers within {HEAL_CAST_YD} yd of one as it"
            f" lands: {reach[0]}; of the others: {reach[1]}",
            f"phase two, hunters, mages and warlocks walk {share(total['walk'], total['foot'])} of their time on foot,"
            f" {total['walk'] / 1000 / count:.0f} s a pull together of {total['foot'] / 1000 / count:.0f};"
            f" {share(total['seat'], total['alive'])} of it on a place apart",
            f"phase two, a hunter, mage or warlock deals {f'{dealt / total["alive"]:.1f}k' if total['alive'] else '-'} a second"
            f" alive: {each['him']} on him, {each['valkyr']} on the Val'kyrs, {each['else']} on the rest;"
            f" together {f'{dealt / total["ms"]:.0f}k' if total['ms'] else '-'} a second over"
            f" {total['ms'] / 1000 / count:.0f} s a pull"]


def healer_kind(trace: Trace, guid: int) -> str:
    """Its class, a priest's with its spec."""
    cls = class_of(trace, guid)
    spec = next((member.get("s") for member in trace.header.get("roster", []) if member["g"] == guid), None)
    return f"{'discipline' if spec == PRIEST_DISCIPLINE else 'holy'} {cls}" if cls == "priest" else cls


def mana_check(trace: Trace, guids: set[int]):
    rows = track(trace, guids, ("t", "hp", "mana"))
    stamps = {guid: [row[0] for row in samples] for guid, samples in rows.items()}

    def mana(guid: int, when: int) -> float | None:
        """Its mana in the last snapshot by `when`, None for the dead."""
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return rows[guid][index - 1][2] if index and rows[guid][index - 1][1] > 0 else None

    return mana


def prep_row(trace: Trace) -> dict:
    """Round 63's figures, one pull. `infests`, per Infest that hit a member who is no tank: its first hit `t`, the
    members `alive`, `hits`, `[cover, died, ms Infest was up or None]` per member of `who` with INFEST_COVERS' cover as it hit,
    `casts`, the healers' and priests' INFEST_PREPS in the INFEST_PREP_MS before, `after`, per GROUP_HEALS whose caster
    lives whether one landed within GROUP_HEAL_LAND_MS after, and `mana`, `(healer_kind, before, at the hit)` per living
    healer. `mana`, the living healers' mean mana at the first Quake, each Val'kyr wave and phase two's end, `ends` that
    by healer_kind, and `tanks`, the tank deaths by TANK_DEATHS_UNTIL_MS."""
    roster = roster_guids(trace)
    dropped = falls(trace)
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    alive, mana = alive_check(trace, roster), mana_check(trace, healers)
    hots: dict[int, set[int]] = collections.defaultdict(set)
    shields: set[int] = set()
    infests: list[dict] = []
    struck: dict[int, tuple[int, list]] = {}
    lands = [row["land"] for row in infest_rows(trace)]
    for rec in trace.records:
        event, spell, guid = rec.get("e"), rec.get("sp"), rec.get("d")
        if event == "aura" and guid in roster:
            if spell in INFEST_HOTS:
                (hots[guid].discard if rec.get("r") else hots[guid].add)(spell)
            elif spell in POWER_WORD_SHIELD:
                (shields.discard if rec.get("r") else shields.add)(guid)
            elif spell in INFEST and rec.get("r") and guid in struck and struck[guid][1][2] is None:
                struck[guid][1][2] = rec["t"] - struck[guid][0]
        elif event == "death" and rec.get("g") in struck:
            start, hit = struck.pop(rec["g"])
            if (hit[2] is None or rec["t"] - start - hit[2] <= STRIP_AT_DEATH_MS) and (rec["g"], rec["t"]) not in dropped:
                hit[1:] = [True, None]
        elif event == "dmg" and spell in INFEST and guid in roster and trace.role(guid) != "tank":
            landed = not lands or any(abs(rec["t"] - land) <= INFEST_LANDS_NEAR_MS for land in lands)
            if guid in struck and (rec["t"] - struck[guid][0] <= INFEST_AGAIN_MS or not landed):
                continue
            if not infests or rec["t"] - infests[-1]["t"] > INFEST_APART_MS:
                infests.append({"t": rec["t"], "alive": sum(alive(member, rec["t"]) for member in roster), "hits": [], "who": []})
            cover = "shield" if guid in shields or rec.get("ab") else "heal" if hots[guid] else "neither"
            hit = [cover, False, None]
            infests[-1]["hits"].append(hit)
            infests[-1]["who"].append(guid)
            struck[guid] = (rec["t"], hit)

    casts = [(rec["t"], rec["s"], spell_name(trace, rec.get("sp"))) for rec in trace.of("cast")
             if rec.get("s") in roster and (rec["s"] in healers or class_of(trace, rec["s"]) == "priest")]
    casters = {name: {guid for _, guid, cast in casts if cast == name} for name in GROUP_HEALS}
    for infest in infests:
        when = infest["t"]
        infest["casts"] = collections.Counter(name for start, _, name in casts
                                              if name in INFEST_PREPS and when - INFEST_PREP_MS <= start < when)
        infest["after"] = {name: any(cast == name and when <= start <= when + GROUP_HEAL_LAND_MS for start, _, cast in casts)
                           for name in GROUP_HEALS if any(alive(guid, when) for guid in casters[name])}
        spans = [(healer_kind(trace, guid), mana(guid, when - INFEST_PREP_MS), mana(guid, when)) for guid in sorted(healers)]
        infest["mana"] = [span for span in spans if None not in span]

    marks = {"first Quake": next((rec["t"] for rec in trace.of("cast") if rec.get("sp") == QUAKE), None)}
    for carry in carry_rows(trace):
        marks.setdefault(f"wave {carry['wave']}", carry["t"])
    end = next((stop for value, _, stop in icc.phase_steps(trace) if value == "two"), None)
    marks["phase two's end"] = end
    told = {}
    for name, when in marks.items():
        left = [mana(guid, when) for guid in healers] if when is not None else []
        if any(value is not None for value in left):
            told[name] = statistics.fmean(value for value in left if value is not None)
    ends = {healer_kind(trace, guid): mana(guid, end) for guid in sorted(healers) if end is not None}
    tanks = sum(trace.role(rec["g"]) == "tank" and rec["t"] <= TANK_DEATHS_UNTIL_MS for rec in combat_deaths(trace))
    return {"infests": infests, "tanks": tanks, "mana": told, "ends": {name: value for name, value in ends.items() if value is not None}}


def lift_row(trace: Trace, infests: list[dict]) -> dict:
    """The raiders healed up before the `infests` of prep_row, one pull: `weak`, `(died with it on, a healer named)` per member who is no
    tank that it hit under LIFT_PCT with COVER_ALIVE or more alive, and `named`, the members an `lk.lift` named in the
    INFEST_PREP_MS before such an Infest."""
    roster = roster_guids(trace)
    rows = track(trace, roster, ("t", "hp"))
    stamps = {guid: [row[0] for row in samples] for guid, samples in rows.items()}
    lifts = [(value, start, stop) for spans in spans_of(trace, "lk.lift").values() for value, start, stop in spans
             if not off(value)]
    weak, named = [], 0
    for infest in infests:
        if infest["alive"] < COVER_ALIVE:
            continue
        lifted = {value for value, start, stop in lifts if start < infest["t"] and stop > infest["t"] - INFEST_PREP_MS}
        named += len(lifted)
        for guid, hit in zip(infest["who"], infest["hits"]):
            index = bisect.bisect_left(stamps.get(guid, []), infest["t"])
            if index and 0 < rows[guid][index - 1][1] < LIFT_PCT:
                weak.append((hit[1], str(guid) in lifted))
    return {"weak": weak, "named": named}


def lift_text(rows: list[dict], waves: list[dict]) -> str:
    """The lifts over `rows` of lift_row, with the Infest deaths of `waves`, rows of wave_row."""
    weak = [pair for row in rows for pair in row["weak"]]
    dead = sum(infest[2] for row in waves for infest in row["infests"])
    return (f"healed up before an Infest with {COVER_ALIVE} or more alive: {sum(row['named'] for row in rows)} raider(s) given"
            f" a healer; {len(weak)} still under {LIFT_PCT:.0f}% at the hit (29 in 30 pulls before, aim 15),"
            f" {sum(died for died, _ in weak)} of them died, {sum(lifted for _, lifted in weak)} had a healer; phase two's"
            f" Infests killed {dead} (87 before, out over 110)")


def prep_text(rows: list[dict]) -> list[str]:
    """Round 63's figures over `rows`' pulls."""
    every = [infest for row in rows for infest in row["infests"]]
    if not every:
        return ["Infest covers: no Infest"]
    full = [infest for infest in every if infest["alive"] >= COVER_ALIVE]
    out = []
    for label, infests in (("every Infest", every), (f"{COVER_ALIVE} or more alive", full)):
        count = max(len(infests), 1)
        told = []
        for cover, name in INFEST_COVERS:
            hits = [hit for infest in infests for hit in infest["hits"] if hit[0] == cover]
            up = [hit[2] / 1000 for hit in hits if hit[2] is not None]
            dead = sum(hit[1] for hit in hits)
            told.append(f"{name} {len(hits) / count:.1f}, {dead} of {len(hits)} died"
                        f" ({f'{dead / len(hits):.2%}' if hits else '-'}), up a median"
                        f" {f'{median(up):.1f} s' if up else '-'}")
        out.append(f"Infest covers, {label}, {len(infests)} landing(s), members an Infest, no tanks: {'; '.join(told)}")
    count = max(len(full), 1)
    casts = sum((infest["casts"] for infest in full), collections.Counter())
    landed = {name: [infest["after"][name] for infest in full if name in infest["after"]] for name in GROUP_HEALS}
    out.append(f"casts in the {INFEST_PREP_MS // 1000} s before an Infest: "
               + ", ".join(f"{name} {casts[name] / count:.1f}" for name in INFEST_PREPS)
               + f"; within {GROUP_HEAL_LAND_MS // 1000} s after it: "
               + ", ".join(f"{name} {share(sum(hits), len(hits))}" for name, hits in landed.items())
               + f"; tank deaths by {clock(TANK_DEATHS_UNTIL_MS)} {sum(row['tanks'] for row in rows)}")

    marks: dict[str, list[float]] = {}
    ends: dict[str, list[float]] = {}
    for row in rows:
        for held, into in ((row["mana"], marks), (row["ends"], ends)):
            for name, value in held.items():
                into.setdefault(name, []).append(value)
    spent: dict[str, list[tuple[float, float]]] = {}
    for infest in full:
        for cls, before, at_hit in infest["mana"]:
            spent.setdefault(cls, []).append((before, at_hit))
    order = sorted(marks, key=lambda name: (name == "phase two's end", name.startswith("wave"), len(name), name))
    out.append("healer mana: " + (", ".join(f"{name} {statistics.fmean(marks[name]):.0f}% in {len(marks[name])}"
                                            for name in order) or "-")
               + "; by class at phase two's end " + (", ".join(f"{cls} {statistics.fmean(held):.0f}%"
                                                               for cls, held in sorted(ends.items())) or "-")
               + f"; over the {INFEST_PREP_MS // 1000} s before an Infest "
               + (", ".join(f"{cls} {statistics.fmean(a for a, _ in held):.1f} to {statistics.fmean(b for _, b in held):.1f}%"
                            for cls, held in sorted(spent.items())) or "-"))
    return out


def aims_row(trace: Trace) -> dict:
    """What decisions 402, 403, 410, 413, 414, 416, 423, 433, 445, 447 and 463 and rounds 48 to 74 are judged by, one
    pull."""
    first = first_winter(trace)
    end, prep = icc.pull_end(trace), prep_row(trace)
    born = [row for row in life_rows(trace) if first is None or row["born"] <= first]
    return {"round": {"steps": collections.Counter(step["line"] for step in ring_steps(trace)), "first": first,
                      "left": left_at(trace), "side": side_row(trace)}, "leftover_tank": leftover_tank_row(trace),
            "walks": step_walks(trace), "frozen": len(shard_freezes(trace)), "infest": phase_one_infests(trace),
            "stop": sum(until - start for value, start, until in latch_spans(trace, "lk.infeststop", end) if not off(value)),
            "help": sum(until - start for value, start, until in latch_spans(trace, "lk.help", end) if not off(value)),
            "up": shamblings_up(trace), "seventy": first, "born": len(born), "pulled": ranged_pulls(trace),
            "ranged": winter_targets(trace), "leftover": leftover_ends(trace), "burst": ice_burst_deaths(trace),
            "pets": winter_pets(trace), "tolls": winter_tolls(trace), "ahead": ahead_row(trace),
            "two": two_row(trace), "three": three_row(trace), "defiles": defile_starts(trace),
            "crowds": defile_crowds(trace), "fury": fury_row(trace), "bombs": bomb_rows(trace),
            "trips": trip_rows(trace), "pile": pile_row(trace), "stretches": stretch_rows(trace), "crossed": return_rows(trace),
            "storm": storm_row(trace),
            "prep": prep, "lift": lift_row(trace, prep["infests"]),
            "carry": carry_row(trace), "ready": wave_ready_row(trace), "still": still_row(trace),
            "siphoners": siphoner_row(trace), "strikes": strike_rows(trace), "moments": moment_row(trace), "moves": move_shockwaves(trace),
            "area": area_row(trace),
            "wave": wave_row(trace), "returns": returns_row(trace), "apart": apart_row(trace),
            "lust": lust_row(trace), "cooldowns": cooldown_row(trace), "spent": spent_row(trace), "entrance": entrance_row(trace),
            "swings": first_swings(trace), "unhealed": unhealed_row(trace), "vile": vile_waves(trace),
            "crossings": vile_crossings(trace),
            "shrieks": late_shrieks(trace), "sixth": sixth_after_winter(trace),
            "harvests": [] if heroic(trace) else harvest_rows(trace), "intimidated": vile_intimidations(trace)}


def share(part: int, whole: int) -> str:
    return f"{part / whole:.0%}" if whole else "-"


def aims_text(rows: list[dict]) -> list[str]:
    count = max(len(rows), 1)
    walks: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for row in rows:
        for role, counts in row["walks"].items():
            walks[role].update(counts)
    casts = [cast for row in rows for cast in row["infest"]]
    late = [cast for cast in casts if cast["late"]]
    winters = [row for row in rows if row["seventy"] is not None]
    ranged = sum((row["ranged"] for row in rows), collections.Counter())
    pets = sum((row["pets"] for row in rows), collections.Counter())
    left = [pair for row in rows for pair in row["leftover"]]
    picks = ", ".join(f"{rule} {share(seen, ranged['all'])}" for rule, seen in ranged.most_common()
                      if rule not in ("all", "idle"))
    lines = ["trap steps: " + ("; ".join(
        f"{role} {counts['away']} of {counts['walks']} walks to the next place set off over {AWAY_DEG} degrees off it"
        f" ({counts['began']} with the trap walk)" for role, counts in sorted(walks.items())) or "no walk")]
    lines.append(round_text([row["round"] for row in rows]))
    lines.append(f"shards: {sum(bool(row['frozen']) for row in rows)} of {len(rows)} pull(s) with a damage dealer frozen"
                 f" beside one for {FROZEN_MS // 1000} s, {sum(row['frozen'] for row in rows)} stretch(es)")
    lines.append(f"phase one Infest: {sum(cast['died'] for cast in casts)} deaths in {len(casts)} casts,"
                 f" {sum(cast['died'] for cast in late)} in the {len(late)} within {LATE_INFEST_MS // 1000} s of 70%;"
                 f" stopped for it {sum(row['stop'] for row in rows) / 1000 / count:.1f} s a pull, at most"
                 f" {max((row['stop'] for row in rows), default=0) / 1000:.1f}")
    lines.append(f"Shamblings: two or more up {sum(row['up'][2] for row in rows) / 1000 / count:.0f} s a pull, three"
                 f" {sum(row['up'][3] for row in rows) / 1000 / count:.0f}; ranged called onto one"
                 f" {sum(row['help'] for row in rows) / 1000 / count:.0f} s, pulled off a tank by one"
                 f" {sum(row['pulled'] for row in rows)}")
    if winters:
        lines.append(leftover_tank_text([row["leftover_tank"] for row in rows]))
        lines.append(f"70%: median {clock(median([row['seventy'] for row in winters]))}, after the fourth Shambling in"
                     f" {sum(row['born'] >= 4 for row in winters)} of {len(winters)}")
        lines.append(f"first winter: ranged with no target {share(ranged['idle'], ranged['all'])} ({picks or 'no pick'});"
                     f" {sum(not end for _, end in left)} of {len(left)} leftover Shambling(s) dead in it,"
                     f" the others at {', '.join(f'{end:.0f}%' for _, end in left if end) or '-'}")
        lines.append(f"first winter pets: {share(pets['storm'], pets['all'])} of their time in the storm,"
                     f" {share(pets['him'], pets['all'])} on him, {share(pets['sphere'], pets['all'])} on a sphere")
    for phase in WINTERS:
        tolls = [toll for row in rows for toll in row["tolls"] if toll["phase"] == phase]
        if tolls:
            lines.append(f"{phase}, {len(tolls)} pull(s): {toll_text(tolls)}")
        if tolls and phase == "winter2":
            lines.append(second_winter_text(tolls))
            lines.append(pile_text([row["pile"] for row in rows]))
            lines.append(storm_text([row["storm"] for row in rows if row["storm"]]))
    lines.append(f"sixth death after the second winter in {sum(row['sixth'] is True for row in rows)} of {len(rows)} pull(s)")
    shrieks = [row["shrieks"] for row in rows if row["shrieks"]]
    if shrieks:
        lines.append(f"Soul Shrieks within {SHRIEK_AFTER_QUAKE_MS // 1000} s of the second Quake, {len(shrieks)} pull(s):"
                     f" {sum(row['casts'] for row in shrieks)} cast(s), {sum(row['hit'] for row in shrieks)} hit past the"
                     f" victim, {sum(row['died'] for row in shrieks)} died; in its first {SHRIEK_AT_QUAKE_MS // 1000} s"
                     " {} cast(s), {} hit, {} died".format(*(sum(row["opens"][index] for row in shrieks) for index in range(3))))
    if any(row["vile"] for row in rows):
        lines.append(vile_text([row["vile"] for row in rows]))
        lines.append(crossing_text([row["crossings"] for row in rows]))
        lines.append(soaked_text([row["crossings"] for row in rows]))
    harvests = [harvest for row in rows for harvest in row["harvests"]]
    if harvests:
        lines.append(harvest_text(harvests))
    if any(row["vile"] for row in rows):
        lines.append(f"Vile Spirits stunned by Intimidation {sum(row['intimidated'] for row in rows)}")
    lines.append(f"Ice Burst deaths {sum(row['burst'] for row in rows)}")
    lines.append(move_text([move for row in rows for move in row["moves"]]))
    trips = [trip for row in rows for trip in row["bombs"]]
    if trips:
        lines.append(bomb_text(trips))
        lines += trip_text([trip for row in rows for trip in row["trips"]])
        lines.append(stretch_text([stretch for row in rows for stretch in row["stretches"]]))
        lines.append(return_text([crossed for row in rows for crossed in row["crossed"]]))
    if winters:
        lines.append(fury_text([row["fury"] for row in rows]))
        lines.append(cooldown_text([row["cooldowns"] for row in winters]))
    lines += lust_text([row["lust"] for row in rows])
    lines += prep_text([row["prep"] for row in rows])
    lines.append(lift_text([row["lift"] for row in rows], [row["wave"] for row in rows if row["wave"]]))
    lines += entrance_text(rows)
    lines += ahead_text([row["ahead"] for row in rows])
    lines += wave_ready_text([row["ready"] for row in rows])
    twos = [row["two"] for row in rows if row["two"]]
    if twos:
        lines += [f"phase two, {line}" for line in two_text(twos)]
        lines += carry_text([row["carry"] for row in rows if row["carry"]])
        lines += still_text([row["still"] for row in rows if row["still"]])
        lines.append(strike_text([strike for row in rows for strike in row["strikes"]]))
        if any(row["siphoners"] for row in rows):
            lines.append(siphoner_text([row["siphoners"] for row in rows if row["siphoners"]]))
        lines += area_text([row["area"] for row in rows if row["area"]])
        lines += wave_text([row["wave"] for row in rows if row["wave"]])
        lines += returns_text([row["returns"] for row in rows if row["returns"]])
        lines.append(circle_text([row["returns"] for row in rows if row["returns"]]))
        lines += apart_text([row["apart"] for row in rows if row["apart"]])
        lines.append(defile_start_text([row["defiles"] for row in rows]))
        lines.append(defile_crowd_text([crowd for row in rows for crowd in row["crowds"]]))
    threes = [row["three"] for row in rows if row["three"]]
    if threes:
        lines += [f"phase three, {line}" for line in three_text(threes)]
        lines += moment_text([row["moments"] for row in rows])
    return lines + spent_text([row["spent"] for row in rows])


def show_aims(trace: Trace) -> None:
    if refuse(trace, "AIMS"):
        return
    for line in aims_text([aims_row(trace)]):
        print(f"  {line}")


def window_row(path: pathlib.Path) -> dict:
    trace = Trace(path)
    return {"guide": [(name, measure(trace)[1]) for name, _, measure in GUIDE], "life": life_rows(trace),
            "hops": plague_hops(trace), "waits": dispel_waits(trace), "aims": aims_row(trace),
            "switch": switch_of(trace)}


def show_pulls(pulls: dict[str, dict], comps: dict[str, str]) -> None:
    names = sorted(pulls)
    print("  --guide misses of the pulls it applied to, by composition")
    for index, (name, _, _) in enumerate(GUIDE):
        told = {comp: [pulls[pull]["guide"][index][1] for pull in names if comps[pull] == comp]
                for comp in sorted(set(comps.values()))}
        judged = {comp: [ok for ok in oks if ok is not None] for comp, oks in told.items()}
        print(f"    {name:<13} {sum(oks.count(False) for oks in judged.values())} of"
              f" {sum(map(len, judged.values()))}  "
              + "  ".join(f"{comp} {oks.count(False)}/{len(oks)}" for comp, oks in judged.items()))
    print("  phase one Shamblings by wave, medians over the pulls")
    rows = [row for pull in pulls.values() for row in pull["life"]]
    for wave in sorted({row["wave"] for row in rows}):
        print(f"    wave {wave}: {life_text([row for row in rows if row['wave'] == wave])}")
    print("  the plague's way")
    show_hops(sum((pull["hops"] for pull in pulls.values()), collections.Counter()),
              [wait for pull in pulls.values() for wait in pull["waits"]])
    print("  --aims over the pulls")
    for line in aims_text([pull["aims"] for pull in pulls.values()]):
        print(f"    {line}")


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(description="--guide misses and --life medians over a window report's pulls")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor(readers(), initializer=low_priority) as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        for label, half in by_switch(list(pulls.items()), lambda pull: pull[1]["switch"]):
            if label:
                print(f"  {label}: {len(half)} pulls")
            show_pulls(dict(half), comps)
    return 0


GUIDE = (
    ("enrage", "open 0", guide_enrage),
    ("reaper swap", "every one", guide_reaper_swap),
    ("reaper deaths", "0", guide_reaper_deaths),
    ("infest cover", "half", guide_infest_cover),
    ("return cover", "every one", guide_return_cover),
    ("lust", "at the pull or in a wave, and once more when due", guide_lust),
    ("tanks", "no paladin holder beside another tank", guide_tanks),
    ("healer split", f"{HEAL_SHARE:.0%} each", guide_healers),
    ("soulstones", "tanks and healers only", guide_soulstones),
    ("ghouls", "half", guide_ghouls),
    ("add tank", "0", guide_add_tank),
    ("holder adds", "0", guide_holder_adds),
    ("winter adds", "on a tank, none into phase two", guide_winter_adds),
    ("valkyr drops", "0", guide_valkyr_drops),
    ("valkyr drag", f"{DRAG_YD:.0f} yd or less", guide_drag),
    ("edge casters", "every wave", guide_edge_casters),
    ("push", "0", guide_push),
    ("edge walk", f"{EDGE_WALK_YD:.0f} yd or more", guide_edge_walk),
    ("defile others", f"{DEFILE_OTHERS} a Defile or fewer", guide_defile_others),
    ("sacrifice", "one or more", guide_sacrifice),
    ("side", f"{SIDE_MIN_YD:.0f} yd or more", guide_side),
    ("nitro", "other 0", guide_nitro),
    ("308 plague", f"each onto an add, onto nobody if landing over {PLAGUE_FAR_YD:.0f} yd off the pile",
     guide_plague),
    ("323 dps", f"{DPS_ON_HIM:.0%} on him", guide_dps),
    ("227 p2 shield", "a third", guide_p2_shields),
    ("228 redirects", "every winter", guide_spirit_redirects),
    ("231 inferno", f"one or more, each warlock once, waves 1-{INFERNO_WAVES}", guide_inferno),
    ("232 spurs", "0", guide_spurs),
    ("233a frenzy", "every one", guide_frenzy),
    ("233b burst", "0", guide_ice_burst),
    ("233c shriek", "0", guide_p2_shriek),
    ("233d harvest", "a third", guide_harvest_shields),
    ("233e fm cover", "every one", guide_harvest_cover),
    ("347 reach", f"median {MELEE_REACH_S:.0f} s or less", guide_melee_reach),
    ("348 front", f"{FRONT_SHARE:.0%} or less", guide_melee_front),
    ("349 channels", "0", guide_channels),
    ("351 winter", f"{WINTER_OUT_SHARE:.0%} past {WINTER_OUT_YD:.0f} yd", guide_winter_out),
    ("373 plague", f"lost {PLAGUE_LOST_SHARE:.0%} or less", guide_plague_ends),
    ("386 two dead", "the first two dead by the first winter", guide_first_two),
    ("386 places", f"{PLACE_SHARE:.0%} each", guide_ring_places),
    ("386 steps", "every one, 0 for no trap", guide_ring_steps),
    ("386 traps", "0 hits", guide_trap_hits),
    ("386 end", f"{WINTER_OUT_SHARE:.0%} there", guide_ring_end),
    ("386 ghouls", f"{GHOUL_HOLD_SHARE:.0%} on their holder", guide_ghoul_hold),
    ("386 front", f"0 hits, {HELD_FACING_SHARE:.0%} of samples or less", guide_held_front),
    ("390 holder", f"0 deaths, its back {BACK_SHARE:.0%} or less", guide_holder_walk),
    ("390 taken", "every one, 0 killed", guide_taken),
    ("405 deaths", "0 but the carried", guide_floor_deaths),
    ("405 dips", "0 but the carried", guide_floor_dips),
    ("405 gap", "0 walks, 0 sunk", guide_floor_gap),
    ("405 valkyr", f"{OUT_OF_RANGE_SHARE:.0%} or less", guide_valkyr_range),
    ("409 drops", "every one, 0 acted, 0 back up", guide_drops),
    ("409 floor", "0", guide_drops_over_floor),
    ("409 his dips", "0 on a dropped member", guide_his_dips),
    ("412 redirects", f"{REDIRECT_SHARE:.0%}", guide_winter_redirects),
    ("413 holder", "0", guide_holder_lives),
    ("413 free tank", "0", guide_free_lives),
    ("413 ahead", f"{UNDER_WAY_SHARE:.0%}", guide_heals_ahead),
    ("413 wake", f"under {SHOCKWAVE_WIPE}", guide_death_wake),
    ("413 mana", f"{PALADIN_MANA_PCT:.0f}%", guide_paladin_mana),
    ("413 saves", "0", guide_single_saves),
    ("413 winter", "reached", guide_winter_reached),
    ("413 raid", f"{RAID_DEATHS} or fewer", guide_raid_lives),
    ("414 tanks", "0", guide_two_lives),
    ("414 ahead", f"{UNDER_WAY_TWO:.0%}", guide_two_ahead),
    ("414 leftover", "0 killed", guide_leftover_two),
    ("416 focus", f"{FOCUS_SHARE:.0%}", guide_focus),
    ("416 freed", "one, every one on normal", guide_freed),
    ("416 edge", f"{OVER_EDGE} or fewer", guide_over_edge),
    ("423 stuns", "every one", guide_move_stuns),
    ("423 cooldowns", f"{WAVE_HOLD_SHARE:.0%}", guide_wave_cooldowns),
)


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  one line per guide tactic: what the pull did [the threshold] PASS, FAIL, or - where it never got there")
    for name, threshold, measure in GUIDE:
        value, ok = measure(trace)
        verdict = "-" if ok is None else "PASS" if ok else "FAIL"
        print(f"    {name:<13} {value}  [{threshold}]  {verdict}")


WALK_JOBS = {"icc lich king plague walk": "carries the plague", "icc lich king frostmourne": "inside Frostmourne",
             "icc lich king defile": "clears a Defile"}


def walk_areas(trace: Trace) -> list[Area]:
    """What hits a bot for where it stands: Remorseless Winter, the edge the Quake drops, armed Shadow Traps within
    the reach that sets one off, Defiles as they grow, Shockwave, Soul Shriek, and the bursts of Ice Spheres and Vile
    Spirits."""
    end = icc.pull_end(trace)
    out = []
    casts = trace.of("cast")
    winters = [rec["t"] for rec in casts if rec.get("sp") in FIRST_WINTER + SECOND_WINTER]
    quakes = [rec["t"] for rec in casts if rec.get("sp") == QUAKE]
    him = his_guid(trace)
    out += [around(trace, "Remorseless Winter", start + WINTER_CAST_MS,
                   next((quake for quake in quakes if quake > start), end), him, WINTER_YD) for start in winters]
    out += [Area("fallen edge", quake + EDGE_FALLS_MS, next((start for start in winters if start > quake), end),
                 lambda point, when: dist2(point, LK_CENTRE) > EDGE_YD) for quake in quakes]

    lives: dict[int, list] = {}
    for when, row in samples_of(trace, SHADOW_TRAP_UNIT) + samples_of(trace, DEFILE_UNIT):
        lives.setdefault(row[0], [when, when, (row[1], row[2])])[1] = when
    grown: dict[int, list[int]] = {}
    for rec in trace.of("dmg"):
        if rec.get("sp") in DEFILE:
            grown.setdefault(rec.get("s"), []).append(rec["t"])
    step = DEFILE_GROWS.get(trace.header.get("diff"), DEFILE_GROWS[3])
    for guid, (start, stop, spot) in lives.items():
        if trace.entries.get(guid) == SHADOW_TRAP_UNIT:
            out.append(circle("Shadow Trap", start + TRAP_ARMS_MS, stop, spot, TRAP_YD))
            continue
        out.append(Area("Defile", start, stop, lambda point, when, spot=spot, hit=tuple(sorted(grown.get(guid, ()))):
                        dist2(point, spot) <= DEFILE_YD * (1 + step * bisect.bisect_right(hit, when))))

    cones = {**dict.fromkeys(SHOCKWAVE, ("Shockwave", SHOCKWAVE_CAST_MS, SHAMBLING_CONE_YD, 2 * SHAMBLING_CONE_DEG)),
             **dict.fromkeys(SOUL_SHRIEK, ("Soul Shriek", SHRIEK_CAST_MS, SHRIEK_CONE_YD, SHRIEK_CONE_DEG))}
    turning = [rec for rec in casts if rec.get("sp") in cones]
    facings = track(trace, {rec["s"] for rec in turning}, cols=("t", "x", "y", "o"))
    cut = cut_casts(trace, SHOCKWAVE, SHOCKWAVE_CAST_MS)
    for rec in turning:
        name, cast_ms, yards, degrees = cones[rec["sp"]]
        land = rec["t"] + (rec.get("ct") or cast_ms)
        facing = facing_at(facings.get(rec["s"], []), land)
        if facing and not cut.get((rec["s"], rec["t"]), (False,))[0]:
            out.append(cone(name, land, facing[1:3], facing[3], yards, degrees))

    bursts = {}
    for rec in trace.of("dmg"):
        burst = rec.get("sp") in ICE_BURST and ("Ice Burst", ICE_BURST_YD) or \
            rec.get("sp") in SPIRIT_BURST and ("Spirit Burst", SPIRIT_BURST_YD)
        spot = at(trace, rec.get("s"), rec["t"]) if burst else None
        if spot:
            bursts.setdefault((rec["s"], burst[0]), circle(burst[0], rec["t"], rec["t"], spot, burst[1]))
    return out + list(bursts.values())


SECTIONS = (
    ("phases", "lk.phase: one, winter1, two, winter2, three, frostmourne, outro", show_phases),
    ("tanks", "tank roles and holder swaps, area taunts near him, taunts by rule, the brake, tank buttons, human calls,"
     " externals before the first Soul Reaper, spirits on a new phase two holder, phase two's tank pickup,"
     " Soul Reaper takeovers",
     show_tanks),
    ("stands", "per bot: the stands and stacks it held, and the phase three side", show_stands),
    ("plague", "Necrotic Plague: each carrier's steps, cures by rule, ticks taken, carries by end, 308 misses",
     show_plague),
    ("ghouls", "Drudge Ghouls: samples by victim, time to their holder, pickups by rule", show_ghouls),
    ("adds", "Shamblings: Enrage and Tranquilizing Shot, the stuns", show_adds),
    ("shamblings", "each Shambling's victims by role, Frenzy and focus DPS and end; the add brake, casts on the adds",
     show_shamblings),
    ("life", "each phase one Shambling's life, the plague's share of it and where the plague was meanwhile; every"
     " jump by kind, dispels", show_life),
    ("leftovers", "Shamblings alive into the first winter: on a tank there or not, alive into phase two",
     show_leftovers),
    ("shockwave", "Shockwave hits past the victim: inside the boundary or in the cone, deaths; boundary steps",
     show_shockwave),
    ("redirects", "Misdirection and Tricks windows by recipient; his and the adds' turns onto a recipient",
     show_redirects),
    ("infest", "each Infest: members hit, shielded, cleared, dead with it on; healer mana; shield windows",
     show_infest),
    ("traps", "heroic Shadow Traps: dodges, the walk before each fresh dodge, hits", show_traps),
    ("round", "phase one's walk round the ring: each group's steps, traps it did not step for, the way out to the first"
     " winter, each group's distance to its place", show_round),
    ("winters", "each winter: guards, sphere and spirit picks, silence dispels, the Quake hold, what his strip,"
     " Shamblings, spirits and spheres took", show_winters),
    ("spirits", "Raging Spirits: tank pickup, flips off a live tank, deaths by cause, spirit tank healing, brake",
     show_spirits),
    ("shriek", "Soul Shriek per phase: hits past the victim, deaths; phase two's spirit and victim spots",
     show_shriek),
    ("valkyrs", "each Val'kyr: its bucket, walks round puddles, stuns and slows; siphon taunts; each member let go",
     show_valkyrs),
    ("defile", "each Defile: its target and the runs, puddle step-outs, crowds by duty, hits", show_defile),
    ("vile", "Vile Spirits: soakers, Frost Traps, side flips, bursts taken", show_vile),
    ("frostmourne", "Harvest Soul duties, heroic bomb rules and hits", show_frostmourne),
    ("targets", "per bot: the resolver rules it was handed", show_targets),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("ahead", "phases one's and two's heals cast ahead of a hit, spike answers and saves, tank deaths, paladin mana",
     show_ahead),
    ("aims", "trap steps, each group's ring steps and the way out to the first winter, shard freezes, phase one Infest"
     " deaths, Shamblings up, when he crosses 70, ranged and pets in the first winter, each winter's tolls, Ice Burst"
     " deaths, phase two's tanks, the Val'kyr waves", show_aims),
    ("guide", "one line per guide tactic: its measured value against a stated threshold", show_guide),
)
SUMMARY = ("shamblings", "shockwave", "spirits", "shriek", "infest")


def main() -> int:
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
