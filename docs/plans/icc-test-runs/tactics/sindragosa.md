# Sindragosa: animated-guide tactics

Research for reworking Sindragosa toward the animated 25H guide: section "From the animated guide" of
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/text/sindragosa.video.md`, frames in
`../img/video/sindragosa/` beside it, cited here by their 4-digit prefix (`0125` is
`0125-p1-spread.jpg`).

Conventions:

- Code paths are under `src/Ai/Raid/ICC/Sindragosa/`; core lines are `boss_sindragosa.cpp`; "facts" is
  `facts/sindragosa.md`; "boss doc" is `docs/raids/icecrown-citadel/sindragosa.md`; bare numbers like
  "decision 84" are `icc-test-runs.PLAN.md` § Decisions.
- H is her hold spot (4426.0, 2484.57) on the far side, facing north. Stands are angle and distance from
  her, 0° her front (`Jobs/SindragosaCommon.h:75-82`): holder T 0°/18, melee M 257°/17, ranged and
  healers S 270°/30.
- Window 156 is build `50b75b0cb`: 30 pulls at 25N (pools iccn1-30), 30 at 25H (icch1-30), no kill. Pass
  and fail counts are the reader's `--guide` lines (`tools/botobs/bosses/sindragosa.py`) over all 60
  traces; "graded" leaves out the pulls a line did not apply to. 26 pulls at 25N and 10 at 25H reached
  the last phase (her final 35%).

## 1. Tactic table

| # | Guide tactic (frame) | Strategy now | Server fact | Outcome | Window 156 evidence |
|---|---|---|---|---|---|
| 1 | Melee stop hitting her at about 5-8 Chilled to the Bone stacks in phases 1-2, 2-4 in the last phase (`0036`) | Stop at 6, at 4 in the last phase, and at 1 on the ground from 38% so none is left at 35% (`Jobs/SindragosaUnchained.cpp:38-41`; boss doc Decisions) | Permeating Chill 70107 has no proc cooldown and ranged auto attacks proc it too (boss doc Mechanics; facts 70107) | same | "chilled ground" passes 30/30 at 25N and 25H; "chilled last" fails 6 of 26 graded at 25N (worst 12 stacks, iccn25), 1 of 10 at 25H; Chilled killed 51 at 25N (21 pulls), 22 at 25H (15 pulls) |
| 2 | Rogues clear Chilled to the Bone with Cloak of Shadows instead of stopping (`0036`) | Nothing (boss doc Known gaps: no duty spends Cloak on Chilled) | Cloak purges Chilled (boss doc Mechanics, lines 34-35; its trigger 35729 is a magic school immunity that purges, core `SpellAuraEffects.cpp:4064-4081`). Rogues: assassination and combat in every 25-man design; combat is each design's first damage dealer in roster order, so every 10-man comp has it too (`dc_roster_icc*.conf`, `DcRosterPick.cpp:216-220` in mod-dungeon-clear) | missing: Assumption 1 | Chilled deaths as row 1; rogues not split out |
| 3 | Tombs give no stacks: melee hit them freely, pooling on them when they fall too fast (`0036`) | Air phase and after landing: chilled or braked melee keep air tombs open; last phase: melee DPS never take a last-phase tomb, so a chilled or Buffet-hiding melee bot idles (`Jobs/SindragosaTargets.cpp:43-46`, `:125-141`, `:262-272`, air tombs `:145-188`); tomb floor and wear line (`Classes/SindragosaMultipliers.cpp:103-137`) | Permeating Chill procs only on hits on her (core `:893`) | different (last phase): Q5 | "tomb pace" fails 14 of 20 graded at 25N, 0 of 1 at 25H |
| 4 | Cleave must hit nobody but the tank (`0052`) | Only the holder in front (T 0°/18); melee on her flank (M 257°/17) | Cleave hits up to 10 targets (facts, Gaps 2), each within 10 yd of her victim and in her front 180° (core `Spell.cpp:2246-2248`, `:2277-2283`), so M at 103° is outside it | same | "melee flank" fails 3/30 at 25N, 7/30 at 25H; Cleave killed 67 at 25N (20 pulls), 60 at 25H (23 pulls); healers died to Cleave at 0:41-0:47, just after the first Blistering Cold, in 25H pulls 3, 9, 12, 16, 18, 21, 24 and 25N pull 18 (a botched mechanic for a lane, decision 131) |
| 5 | Cast into an instant so both count as one Instability stack (`0101`) | Not done | Unchained Magic's `spell_proc` cooldown is 100 ms, so a cast then an instant probably adds two stacks (facts, UNCHAINED_MAGIC; untested) | not applicable: the server works differently | none seen |
| 6 | Phases 1-2: build 3-5 Instability, step out, let it explode, repeat (`0109`) | Hold at 3 (decision 83, `Jobs/SindragosaUnchained.cpp:30`); heroic carriers on a navprobed grid 24 yd off the raid and 25 yd apart, healers picking first (decisions 119, 219; `:122-273`); heroic healers to 5 stacks waits (decision 211) | Backlash, 2,000 arcane per stack when Instability runs out, hits everyone within 20 yd only on 10H/25H (facts, BACKLASH) | same | "unchained hold" passes 29/30 at 25N and 25H; "backlash" fails 12/30 at 25H (1-3 hits on non-carriers each); Backlash killed 18 at 25H (13 pulls), 7 at 25N (2 pulls) |
| 7 | Talent choice decides who can get Unchained Magic (`0101`, narration) | Fixed roster designs | At most 3 healers and 3 casters at 25 (1 and 1 at 10), picked by their most-points tree (`:836-876`) | not applicable: fixed rosters, respecs left out (decision 119) | none seen |
| 8 | She stands broadside, breath cone away from the raid, the raid packed at her side, the six carriers fanned out with their 20 yd rings clear (`0125`) | Same picture on the far side (decisions 120, 124): she faces north at H, the raid on her flank at M and S; heroic carriers as row 6; normal carriers stay in place | Frost Breath cone 24° at 25N, 10H, 25H, 75° at 10N (facts) | same | Frost Breath killed 106 outside the last phase over 60 pulls (31 at 25N in 11 pulls; 75 at 25H in 25 pulls, median 3:30). 14 were prisoners in air tombs on her breath line; of the other 92, 82 stood within 30° of her snapshot facing and 66 east of H, on the raid's side, mostly while she faced 251-275° (toward M): she had turned onto the raid. Why she turned is not traced |
| 9 | Run out of Blistering Cold's 25 yd after Icy Grip (`0201`, `0206`) | Run to 29.5 yd; the holder steps to 0°/27; healers' escapes 27-32 yd from the holder (decision 209; `Jobs/SindragosaWalks.cpp:225-330`) | Grip skips the tank and anyone out of her sight (`:935`) | same | "cold hits" fails 12/30 at 25N, 3/30 at 25H; Blistering Cold killed 12 at 25N (12 pulls), 4 at 25H; at 25H "cold healers" fails 22/30, "cold cover" 27/30, "cold button" 30/30 (decision 209, lane work) |
| 10 | Instability explodes only clear of her and the raid before the grip (`0211`) | Heroic carriers stop casting 6.5 s before each grip until the Cold ends (decision 141; `State/SindragosaTick.cpp:45-47`) | Normal Backlash hits only the carrier (facts) | same | "unchained grip" passes 30/30 at 25H |
| 11 | Divine Shield or Ice Block removes Unchained Magic and Instability (`0434`) | Nothing (boss doc Known gaps) | The removal casts no Backlash: only running out does (`:913`). Holy paladin healer in every 25-man design and 10-man designs A and B; arcane mage in every comp at 10 and 25 | missing: Q1 | see row 26 |
| 12 | A Frost Beacon target leaves the raid; others keep 10 yd off it (`0217`) | Beacons walk to the air spots, nearest pairing (`Jobs/SindragosaBeacons.cpp:85-117`) | Ice Tomb takes everyone within 10 yd (facts) | same | "air tombs" passes 29/30 at 25N, 30/30 at 25H |
| 13 | Six tombs alone in two rows of three (`0230`; `0222`, `0226` show pairs) | Two columns at x 4426 and 4439, rows at y 2471.57, 2484.57, 2497.57 (decision 117; `Jobs/SindragosaCommon.h:45-53`) | - | same | as row 12 |
| 14 | Shields, HoTs and a top-off on beacon targets before the tombs land (`0217`, `0248` text) | Priest Renew or Power Word: Shield, druid Rejuvenation, shaman Riptide (`Jobs/SindragosaSupport.cpp:436-477`); a beaconed non-tank healed first (`Jobs/SindragosaHeals.cpp:105-109`) | Asphyxiation starts about 22.5 s after the tomb lands (facts) | same | no check grades it; Asphyxiation as row 17 |
| 15 | Aura Mastery or Divine Sacrifice just before air tombs land (`0217` text) | Aura Mastery, else Divine Sacrifice, per air tomb set (`Jobs/SindragosaSupport.cpp:295-340`) | - | same | "air covers" passes 29/30 at 25N and 25H |
| 16 | Hide behind a tomb from each Frost Bomb, at any distance (`0238`, `0250`, `0518`) | Hides spread over every held tomb (decision 142; `Jobs/SindragosaWalks.cpp:396-483`) | Frost Bomb hits everyone in its line of sight, 188.5-211.5k on heroic (facts) | same | Frost Bomb killed 10 at 25H (10 pulls) |
| 17 | Wear the air tombs down but keep them all up until the last bomb lands (`0248`) | After the 3rd bomb blasts, break every tomb not needed as a hide for the 4th, keeping two or three (decision 171); tomb floor 20% at 25, 40% at 10 (`Jobs/SindragosaTargets.cpp:33-35`) | Asphyxiation, 8% of max health a second, starts about 22.5 s after the tomb lands, around the 4th bomb (facts) | different: Q4 | "asphyxiation" fails 30/30 at 25N and 25H; "spare tombs" fails 24/30 at 25N, 28/30 at 25H; Asphyxiation killed 182 at 25N, 178 at 25H (29 pulls each, first at a median 1:36 at 25N) |
| 18 | Last phase: everyone, tanks at staggered times, drops Mystic Buffet stacks behind a tomb at a pulse (`0311`, `0316`) | Free tank and healers hide at 1 stack, others at 3, behind the newest tomb; the holder and the swapping tank never hide; a heroic bot holding Instability starts no hide (`Jobs/SindragosaWalks.cpp:485-521`) | A player meleeing her in melee range takes every pulse (`:1114-1115`) | same | "buffet peak" (no non-tank past 4 stacks) fails 18 of 26 graded at 25N (worst 14, iccn3; 10 in iccn2, 13, 15), 6 of 10 at 25H (worst 9, icch15); Frost Aura, which Buffet stacks multiply, was the top last-phase killer: 260 of its 373 deaths at 25N, 106 of its 366 at 25H (killing blow, scratch count) |
| 19 | A tomb blocks Buffet only within about 5 yd behind it (`0510`) | Hides 4 yd behind (`Jobs/SindragosaCommon.h:63`) | No distance limit: only whether the tomb blocks the line from her (`:1108-1116`) | not applicable: the server works differently | none seen |
| 20 | Last-phase tombs just outside Blistering Cold's 25 yd, first to the raid's right (her head), then left (her tail), alternating (`0308`, `0330`, `0335`) | Spot A 310°/31 (head side) unless a tomb stands within 6 yd of it, then B 235°/31 (tail side) (`Jobs/SindragosaBeacons.cpp:120-130`; boss doc Decisions, from Wowhead) | Beacons every 18-22 s, the first 7-10 s in (`:640-656`); never on her target, anyone she hit in melee in the last 30 s (Tank Marker), a Frost-Imbued Blade holder, an immune player or anyone beyond 80 yd (`:236-262`) | different: Q2 | "last beacons" passes 25 of 26 graded at 25N, 10/10 at 25H; iccn2's five went A, B, A, A, A |
| 21 | Top up and HoT each last-phase beacon at once: a dead target leaves no tomb (`0308` text) | As row 14 (`Jobs/SindragosaHeals.cpp:105-109`, `Jobs/SindragosaSupport.cpp:436-477`) | Ice Tomb deals 15.6-16.4k to its target (facts) | same | "tomb victim" fails 8/30 at 25N, 7/30 at 25H; Ice Tomb killed 28 at 25N (19 pulls), 9 at 25H (7 pulls) |
| 22 | Tanks swap at 0-1 Buffet stacks just before each breath (`0342`) | The free tank taunts 16 s after each breath, 4-9 s before the next, at 1 stack or fewer; a missed swap goes back to M (`Jobs/SindragosaTanks.cpp:32-36`, `:115-154`) | Breath every 20-25 s (facts) | same | "swap stacks" fails 4 of 26 graded at 25N (worst 9, iccn6), 0 of 10 at 25H; last-phase Frost Breath killed 87 at 25N (23 pulls, median 7:13), 23 at 25H (6 pulls) |
| 23 | A tank taking a breath at 3+ Buffet stacks uses a cooldown (`0342`) | Tank buttons from 5 stacks, healer externals from 5 (`Jobs/SindragosaTanks.cpp:36`, `:269-292`; `Jobs/SindragosaSupport.cpp:31-32`; boss doc Decisions, from the kill video) | Buffet adds 10/15/20/20% magic damage taken per stack at 10N/25N/10H/25H (facts) | different: Q3 | From the breath damage rows: 79 last-phase breaths at 25N; 24 at 3-4 stacks killed their victim 7 times (29%), 47 at 0-2 stacks 8 times (17%), 8 at 5+ once; 25H had 13: 2 at 3-4 killed nobody, 10 at 0-2 killed 5 times. "breath buttons" reads n/a in all 60 pulls (reader bug, Q3) |
| 24 | Healers take turns per tomb so one always reaches the tank (`0342` text) | Healers hide only where the holder stays within 38 yd, which is behind A tombs only; B's hide lies 44-48 yd from T (`Jobs/SindragosaWalks.cpp:485-521`, `HEAL_REACH` `Jobs/SindragosaCommon.h:64`); 3 tank healers, 2 raid healers (decision 85) | - | different: Q2 | "healer hide" (starts at 2 stacks or fewer) fails 5 of 21 graded at 25N (worst 9, iccn2; 6, iccn6), 1 of 6 at 25H |
| 25 | A tank whose tomb is behind her taunts her from there; she turns, harmlessly (`0342` text) | Not done: taunts need line of sight to her and 30 yd (`Jobs/SindragosaTanks.cpp:219-246`); generic taunts blocked (`SindragosaDefinition.cpp:129`) | A tomb that hides from Buffet blocks the same line from her (`:1108-1116`); she chases a target about 35 yd off (4 yd behind a 31 yd tomb), and Cleave chains 10 yd round it (row 4) | missing: Q3 | none seen |
| 26 | Last phase: anyone with Unchained Magic stops at 2-3 Instability and explodes away from everyone (text) | Every carrier stops casting at once in the last phase, healers too (decision 84; `Jobs/SindragosaUnchained.cpp:309-338`) | As rows 6 and 10: the 20 yd splash exists only on heroic | different: Q1 | Three of five healers carried it (so stopped) 60% of the 25N last phase, two or more 73%; at 25H 36% and 61%; "unchained last" passes 26/26 and 10/10 (the stop works) |
| 27 | Seven healers, so Unchained Magic cannot shut down all healing (text) | Five at 25H (decision 220 over 210; decision 61) | At most 3 healers get it at 25, 1 at 10 (`:836-876`); every heroic pool has exactly five healers | different: Q1 | as row 26 |
| 28 | The fight can be done on the far ("roof") side (`0615`) | Far side (decisions 120, 124) | - | same | "far side" fails 1/30 at 25N, 3/30 at 25H |
| 29 | Last seconds: once she will die within 30 s (below 8-9%), carriers stack Instability freely (text) | Not done | Her death does not remove Instability (`:295-308`), so it still explodes after the kill | missing: Q1 | none seen: no pull got her below 18% (25N) or 27% (25H) |

Outcomes: 15 same, 7 different, 4 missing, 3 not applicable.

## 2. Questions

### Q1. Unchained Magic in the last phase: who may still cast?

Recommended: on normal, carriers cast up to 2 Instability stacks and then wait for the stacks to drop;
on heroic they stay silent; at every difficulty a holy paladin carrier uses Divine Shield, and a mage
carrier Ice Block, once in the last phase to clear it.

Why it matters: today every player with Unchained Magic stops casting in the last phase (decision 84).
The server puts it on up to 3 healers at 25-man and 1 of 2 at 10-man, so the raid often heals with 2
of its 5 healers. In window 156, three healers were silenced 60% of the 25N last phase and two or more
73% (26 pulls reached it); at 25H 36% and 61% (10 pulls). Frost Aura, raid-wide damage that healing
has to answer, was the top killer in the last phase: 260 deaths at 25N, 106 at 25H.

What the animated guide does, and what our server allows:

- **Cast to 2-3 stacks, then let them explode away from everyone.** Backlash, 2,000 arcane per stack
  when Instability runs out, hits only the carrier on normal but everyone within 20 yd on heroic. A
  heroic carrier would have to leave the tomb hides to explode alone, so heroic keeps the stop.
  Decision 30 allows this split because the splash exists only on heroic.
- **Divine Shield or Ice Block.** Removing Instability this way casts no Backlash on our server, since
  only running out does (core `:913`). Every comp has an arcane mage; a holy paladin healer is in every
  25-man design and in 10-man designs A and B. The cost: that paladin or mage loses its emergency use
  of the spell at critical health for 5 minutes.
- **Seven healers** (decision 210, set aside for now by decision 220). The server never silences more
  than 3 healers, so seven leaves 4 free instead of 2. Every heroic pool holds exactly five healer
  characters, so each of the 30 pools needs two new healer characters first, each replacing a damage
  dealer in the comp.
- **Last seconds.** Once she will die within 30 s (below 8-9%), the guide lets carriers cast freely.
  Her death does not remove Instability (core `:295-308`), so it still explodes after the kill, which
  harms nothing then. No window 156 pull got her below 18% (25N) or 27% (25H), so this cannot be
  checked yet.

Options:

1. **(Recommended) The normal cap of 2 stacks, the heroic stop, and Divine Shield or Ice Block once
   each.** Five healers stay at 25H. It adds healing where the raid dies without new Backlash risk on
   heroic. Replaces decision 84 on normal; keeps decision 220 over 210.
2. **Option 1 plus the last-seconds rule:** below 8% of her health, every carrier casts without a cap,
   at every difficulty.
3. **Option 1 plus seven healers at 25H:** decision 210 back over 220; each heroic pool gets two new
   healer characters, who replace two damage dealers in the comp.
4. **Divine Shield and Ice Block only;** decision 84 stays.

May lanes tune the cap of 2 stacks within the guide's 2-3? Recommended: yes.

### Q2. Last-phase tombs: how far out, and which healers hide behind them?

Recommended: put the two last-phase tomb spots 27 yd from her instead of 31, and let the raid healers
hide behind every tomb; tank healers keep hiding only behind tombs from where they still reach the
tank.

Why it matters: in the last phase she entombs one player every 18-22 s. The tomb is the only cover
from Mystic Buffet, a pulse every 6 s that adds 10-20% magic damage taken per stack, by difficulty;
standing behind a tomb at a pulse clears the stacks. Our bots send each tombed player to spot A
(31 yd out, toward her head) or spot B (31 yd out, toward her tail): A unless a tomb still stands
there. Healers hide only where they still reach the tank (38 yd). Behind B they would be 44-48 yd from
the tank, so no healer ever hides there. The animated guide puts each tomb just outside Blistering
Cold's 25 yd, alternating right and left, and its healers take turns per tomb so one always reaches
the tank.

In window 156, the check that no non-tank passes 4 Buffet stacks failed 18 of 26 graded pulls at 25N
(worst 14 stacks, iccn3) and 6 of 10 at 25H (worst 9, icch15). The check that healers start each hide
at 2 stacks or fewer failed 5 of 21 at 25N (worst 9, iccn2) and 1 of 6 at 25H.

What each change does:

- **27 yd** stays outside the Cold's 25 yd and cuts each walk to a hide by about 2-4 yd from the melee
  and ranged stands (geometry, not measured). A tombed player at 27 yd stands inside our 29.5 yd Cold
  run, so the run must let it stay. The new spots need a navprobe floor check.
- **Raid healers hiding at B:** the raid healers (2 of 5 at 25-man, 1 of 2 at 10-man, by decision 85's
  split) heal the raid, which stands near the tombs, so they lose no reach by hiding at B.
- **Sides stay as they are in every option:** the guide alternates right and left; our bots reuse A
  whenever A's previous tomb is gone (in iccn2 the five tombs went A, B, A, A, A). Only A's hides keep
  the tank healers in reach, so strict alternation would put every second tomb out of their reach.

Options:

1. **(Recommended) Both changes.** Closer to the guide, and more hides for the healers whose targets
   stand near the tombs anyway.
2. **The healer change only;** the spots stay at 31 yd.
3. **The distance change only.**
4. **Keep both as they are.**

May lanes tune the 27 yd within 26-31? Recommended: yes.

Replaces no numbered decision: it changes the boss doc's lane choices on the last-phase tomb spots
(31 yd, from Wowhead) and on healer hides.

### Q3. Tank cooldowns on last-phase Frost Breath: from 3 Buffet stacks, or 5?

Recommended: a tank about to take a last-phase Frost Breath at 3 or more Mystic Buffet stacks uses its
own defensive cooldown; healers' externals stay at 5; no taunting from behind a tomb.

Why it matters: each Buffet stack makes her breath hit harder. Our tanks use their own cooldown only
from 5 stacks, a line taken from the kill video; the animated guide says from 3. In window 156, by
the breath damage rows, 79 last-phase breaths at 25N had a first victim. The 24 that hit at 3-4
stacks killed it 7 times (29%), against 8 of 47 at 0-2 stacks (17%) and 1 of 8 at 5 or more. Only 10
of those 24 met a tank cooldown or external from 8 s before the cast to 2 s after. 25H reached the
last phase in 10 pulls: 13 breaths, 2 at 3-4 stacks, which killed nobody, while 5 of the 10 at 0-2
stacks killed their victim; so at 25H the 3-stack line would not have reached most breath deaths.
Last-phase breath killed 87 at 25N (23 of 30 pulls) and 23 at 25H (6 pulls).

The cost: a tank cooldown comes back after 45 s to 5 minutes (Anti-Magic Shell to Shield Wall), so
spending it at 3 stacks can leave none for a later, higher climb.

The guide's taunt from a tomb behind her does not fit our server. Our taunts need line of sight to her,
and a tomb that hides the tank from Buffet blocks that same line. A taunt from behind spot B's tomb,
about 35 yd off her, would also pull her off her spot toward the raid's side, and her Cleave chains
10 yd round the tank, onto the players hiding behind B.

Options:

1. **(Recommended) Tank cooldowns from 3 stacks;** externals stay at 5; no taunt from a tomb.
2. **Option 1 plus the taunt from a tomb behind her.**
3. **Keep 5.**

May lanes tune the 3 within 3-5? Recommended: yes.

Replaces no numbered decision: it changes the boss doc's lane choice "tank buttons from 5". The reader
cannot measure it yet: its "breath buttons" line showed n/a in all 60 pulls, because it takes the
breath's victim from the cast row, which carries no target (`tools/botobs/bosses/sindragosa.py:1590`).
A lane must read the victim from the damage row first.

### Q4. Air-phase tombs: break the spares after the 3rd Frost Bomb, or keep all of them to the 4th?

Recommended: keep decision 171. After the 3rd bomb blasts, bots break every held tomb not needed as a
hide from the 4th, keeping two or three.

Why it matters: each air phase entombs six players, and the tombs are the cover from four Frost Bombs.
The animated guide keeps every tomb until the last bomb lands, which leaves the 4th bomb more cover;
Frost Bomb killed 10 at 25H in window 156 (10 pulls, which bomb not checked) and none at 25N. On our
server Asphyxiation, 8% of the prisoner's max health a second, starts about 22.5 s after the tomb
lands, around the 4th bomb. In
window 156 Asphyxiation already killed 182 at 25N and 178 at 25H (29 of 30 pulls each), the second
killer after Frost Aura. The reader's Asphyxiation check failed all 60 pulls, and its spare-tomb check
24 of 30 at 25N and 28 of 30 at 25H. Holding every tomb longer would add to those deaths.

Options:

1. **(Recommended) Keep decision 171:** the spares break early so their prisoners live.
2. **The guide:** every tomb stays until the 4th bomb lands; replaces decision 171.

### Q5. Last phase: do melee hit the newest tomb while they wait out Chilled to the Bone?

Recommended: yes. In the last phase, a melee damage dealer that has stopped hitting her for Chilled to
the Bone, or that hides from Mystic Buffet behind the newest tomb, hits that tomb down to its floor
(20% at 25-man, 40% at 10-man), then goes back to her once its stacks are gone.

Why it matters: hits on her can add Chilled to the Bone stacks, 1,000 frost damage every 2 s each, so
in the last phase our melee stop hitting her at 4 stacks and wait about 8 s for them to drop. Hits on
a tomb add no stacks, so the animated guide's melee hit the tombs meanwhile. Our ranged wear each
last-phase tomb down, but our melee never hit one, so they stand idle. The tombs need that damage: in
window 156 the check that each last-phase tomb is down to 30% when the next one lands failed 14 of 20
graded pulls at 25N (0 of 1 at 25H).

The cost: the tomb lies 31 yd from her, so a chilled melee walks about 11 yd (spot B) or 20 yd (spot
A) from its stand to the tomb and back, and reaches her again about 2-3 s after its stacks are gone
(geometry, not measured). The walk and the tomb stay out of her breath and Cleave. A melee hiding
behind the tomb already stands next to it; whether its sight to the tomb through the ice block allows
the attack is untested.

Options:

1. **(Recommended) Chilled and hiding melee hit the newest tomb,** down to its floor, at every
   difficulty: both mechanics exist at all four.
2. **Only melee already hiding behind the tomb hit it;** chilled ones keep waiting at their stand.
3. **Keep today's rule:** only ranged hit last-phase tombs.

Replaces no numbered decision and sets no new number: it adds melee to the boss doc's last-phase tomb
wear, which ranged do alone today.

### Restart-interview item 9, rewritten (replaces `restart-interview.md` Batch 3 item 9)

Row 220 (five healers at 25H) leaves this list: Q1 option 3 now asks it. The new numbers (Q1's 2
stacks, Q2's 27 yd, Q3's 3 stacks) are asked in their own questions. Row 171 drops if Q4 takes the
guide.

9. **Sindragosa: which numbers may lanes tune without asking?**

   | Decision | Number | Recommended |
   |---|---|---|
   | 83 | carriers hold at 3 Instability in phases 1-2 | tune, within the guides' 2-5 |
   | 211 | heroic healer carriers heal to 5 stacks | tune |
   | 117 | air tomb columns 10 yd apart | tune |
   | 141 | heroic carriers stop casting about 6.5 s before each Icy Grip | tune |
   | 171 | two or three held tombs kept for the 4th bomb | tune |
   | 197 | a healer stops its walk for a tank under 50% | tune |
   | 209 | the Cold escape 27-32 yd from the holder | tune |

   Options: all rows (Recommended); none; name the rows.

## 3. Assumptions

1. A rogue that reaches its Chilled to the Bone stop casts Cloak of Shadows if it is ready and keeps
   attacking instead of stopping (Cloak purges Chilled, row 2); every comp at 10 and 25 has a combat
   rogue, the 25-man ones an assassination rogue too.
