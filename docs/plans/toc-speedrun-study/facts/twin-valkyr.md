# Twin Val'kyr: what seven recorded 25H kills do differently

We kill them almost every time, so this is about speed. Research only. Times like `13:19` are time in the saved
video file; "fight" times count from the engage. **Inference** marks what the footage or trace doesn't show directly,
**Estimate** a figure derived from others or read off the camera.

- **Frames:** `build-toc-wt/_guides/img/video/twin-valkyr/<id>-MMSS.jpg` in the server repo. **Voice:**
  `build-toc-wt/_guides/text/video/<id>.srt`, quoted only where a frame agrees.
- **Ours:** 28 pulls of `9aed8c1b4` (`bin` 1797766558000, 2026-12-20), traces `649_109` to `649_145`
  `_val-kyr-twins_17977669xx-72xx`, joined to their Chronicle combat logs for damage. 27 kills; the one wipe
  (`649_138`) is left out of every average. No newer build has pulled them yet, and the boss's code hasn't changed
  since 2026-12-06.
- **Round 5** is `rt/polish-val-kyr-twins-r5` (`b263adb70`, decision 392): a tank steps toward the raid when its
  twin parks out of the melee's reach. Written before its test. **Window 209 since:** 29 of 30 kills at 3:23 from the engage
  (4:07 before), neither twin in reach 12% of the time (48% before).
- **Code** is under `src/Ai/Raid/ToC/TwinValkyr/`; "boss doc" is `docs/raids/trial-of-the-crusader/twin-valkyr.md`.

## Baseline correction

Our median kill is **4:07** (247 s from the trace reader, 246 s from the combat logs; 197-298 s), not 4:10. Divided by
1.3 that is 3:09. Other 25H builds, never mixed in below: `bin` 1797763002000 (same day, 6 kills of 13) 4:22, 1796545022000
4:09, 1796504507000 3:44, 1796420619000 3:52. 21 of the 27 kills had no death; 13 of the 22 deaths were one collapse
(`649_118`).

## TLDR

1. **Our melee can't reach a twin for half of the fight.** In every video both twins hover over the raid pile. Ours
   park beside their tanks, 11-12 yd off the stack at the median: the right twin is in melee reach 34% of the time, only
   the wrong one 16%, neither 49%. In reach our melee do 15.1k each, as much as players of the same item level; out
   of reach 3.4k. Costs **about 40 s a kill**, nearly all of the gap to equal gear.
2. **Round 5 should win back about 25 s of it, but it never steps during a Vortex or a Pact**, where reach is worst
   (21%). Standing the raid on the portal instead of 4 yd in front of it covers those too, with no tank walk.
3. **We change colour and camp 2.2 times a kill; five of the seven raids never change.** That costs us 9-10 s. Most of
   it can't be copied: those five were lucky with the order of the specials, or let people die.
4. **We open 4-5 s behind raids of our gear**, because the raid runs 39 yd first.
5. Our essence plan, soakers, Pact and Vortex answers are otherwise sound. Gear, seven or more death knights and a single
   tank explain the rest of the record kills' lead.

## Where the time goes

Boss health is 50.76M here and 39.05M in the videos; the Pact shield is 1.2M in both (`joardee-rsham-1203` 1174K,
`ash-tank-1450` 1104K a second in).

| Kill | Raw | × 1.3 | Raid damage | Remarks |
|---|---|---|---|---|
| `yep-solo` | 1:34 | 2:02 | 415k/s | ~9 death knights, one tank, Bloodlust at the pull |
| `yep` | 1:55 | 2:30 | 340k/s | 7 death knights, one tank, Bloodlust and pre-pot at the pull |
| `staedt` | 2:03 | 2:40 | 317k/s | 8 death knights, one tank, 20+ damage dealers |
| `sntt` | 2:04 | 2:41 | 315k/s | 3.3.5 client, Icecrown gear |
| `navion` | 2:31 | 3:16 | 259k/s | item level 243-245, two tanks, line-up like ours: **the fair comparison** |
| `joardee-rsham` | 2:32 | 3:18 | 257k/s | |
| `ash-tank` | 2:35 | 3:22 | 252k/s | two tanks; swapped colour for a Light Vortex |
| **ours** | **4:06** | - | **206k/s** | item level 242-249, 2 tanks, 4 healers, 9.3 melee, 9-10 ranged on average |

| Ours against | `navion` (151 s) | `yep` (115 s) | Kind |
|---|---|---|---|
| boss health × 1.3 | 45 s | 35 s | setting |
| melee out of reach | ~40 s | ~40 s | uptime |
| camp moves after colour changes | 9-10 s | 9-10 s | tactic, partly luck |
| slow opener (1.10M in 10 s against 1.96M and ~2.5M) | 4-5 s | 4-5 s | tactic |
| gear, class mix, one tank, Bloodlust and pre-pot at the pull | -5 s | ~41 s | raid damage |

The same 45 s special timer runs everywhere, so the script costs both sides the same. **In reach our bots keep up**:
10-20 s after the pull our melee do 17.1k each and the raid 270-287k/s, above `navion`'s average. By spec in reach they do
13.4-16.5k; `navion`'s rogue does 18.7k, ret 16.0k and unholy 14.6-16.2k (`navion-1407`, `navion-1612`). Our casters
do 14-16k against his 15-17k.

## What the raids do

**Essence.** The raid holds Dark and hits Fjola from the pull in all seven. `yep`, `yep-solo`, `staedt`, `navion`
and `joardee-rsham` stay Dark to the end; `ash-tank` and `sntt` change only for a special, nobody for damage. `yep`
stays Dark through Eydis's shield: "swap" there means the target (`yep-1320` "Switch target", raid still Dark).

**Position.** One pile, tanks included, both twins over it: beside the Light portal in six (`yep-1251`, `navion-1407`,
`ash-tank-1258`, `joardee-rsham-1206`), at the arena centre in `yep-solo` (`yep-solo-0638`), 15-25 yd from any portal in two
kills seen later (`warmane-tank-1312-pile-sheet`, `katsa-disc-1608-pile-sheet`). So the portal is not what holds the twins there:
tanks inside the pile are common to them (seen in `warmane-tank`, **Inference** in `katsa-disc`), and nobody steps after 20 s. `ash-tank`'s tank stands
within about 5 yd of the pile (**Estimate**, `ash-tank-1322`). `yep`, `yep-solo` and `staedt` use one protection
paladin for both twins (`yep-1332`: Fjola on Superpalaa with Eydis beside her).

**Pull.** `yep` waits stacked by the Light portal right next to Fjola and calls pre-pots at 3 s (`yep-1234`).
`navion` waits at a Dark portal and runs to the Light one, as we do (`navion-1346`, `navion-1407`).

**Soakers.** Three or four Light holders at fixed places 15-25 yd out in `yep`, `staedt`, `navion` and
`joardee-rsham` ("goalies"; `yep-1323`, `staedt-1329`, `joardee-rsham-1213`). `yep-solo` shows none. One
healer is among `yep`'s three. Nobody chases orbs: `yep`'s player ends at 64 stacks of Powering Up, `yep-solo`'s at
76, so neither is ever Empowered (`yep-1417`, `yep-solo-0750`).

**Pact.** Everyone turns on the shielded twin and the shield must break inside 15 s:

| Kill | Shield | Colour | Broken after |
|---|---|---|---|
| `yep` 13:19 | Eydis | stays Dark (half damage) | 11-12 s, no Bloodlust: 1118K at 13:20, 493K at 13:26 (`yep-1320`, `-1326`, `-1332`) |
| `staedt` 14:06 | Eydis | stays Dark | gone by 14:18 (`staedt-1409`, `-1417`) |
| `joardee-rsham` 12:02 | Eydis | stays Dark, ignoring the addon's "Change to Light" | **~13 s of 15**: 231K left at 12:13 (`joardee-rsham-1213`) |
| `navion` 15:22, `ash-tank` 14:04 | Fjola | Dark, bonus damage | easy |
| `ash-tank` 14:49 | Eydis | swaps to Light, 10.6% health | ~11 s (`ash-tank-1450`) |
| `sntt` 11:08, 11:53 | Eydis, Fjola | swaps both times, 22 of 25 within ~5 s | `sntt-1104`, `-1114`, `-1155`, `-1159` |

**Vortex.** Of the raid's own colour (Dark, five kills): the raid stands still and hits on. The soakers keep Light and
survive on personals: `yep` calls "soaker personals" and Divine Sacrifice, `joardee-rsham` "goalies… immune now",
`staedt`'s hunter sits at full health under Deterrence (`yep-1411`, `joardee-rsham-1250`, `staedt-1459`). A Light Vortex
came in only two kills. `ash-tank` swaps the whole raid in place in 4-6 s, loses 3, runs back to a Dark portal and is Dark
again 18 s later: about 1.5M or 5-6 s lost (`ash-tank-1319` to `-1337`). `navion` gets it at 10%, most
stay Dark under Divine Guardian and Aura Mastery and kill her through it (`navion-1612`, `-1615`).

**Bloodlust.** At or soon after the pull in `yep`, `yep-solo`, `staedt` and `sntt` (~16 s in); near the end in
`navion`, whose leader says afterwards they should start with it. Not seen in `joardee-rsham` and `ash-tank`.

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| Colour | Dark all fight 5 of 7 | Dark at the pull; swaps for the other Vortex, and for a shield of its own colour when lust isn't ready or the cycle says so (`State/TwinValkyrTick.cpp:161-174`) | 2.2 camp moves a kill, ~1.0M each |
| Twins and pile | twins over the pile | stack 4 yd in front of the portal, tanks 9 yd behind it, 13 yd apart (`Jobs/TwinValkyrCamp.cpp:41-44`); right twin at a median 7 yd behind the portal | **melee out of reach 49%** |
| Melee target out of reach | doesn't arise | falls back to the sister at half damage within 10 yd (`Jobs/TwinValkyrTargets.cpp:36`, `:86-90`), else idles | 16% of the time on the wrong twin |
| Soakers | 3-4 fixed places | 4, 12 yd round the stack plus one behind the tanks (`TwinValkyrCamp.cpp:45-48`) | none; 2.5 harmful blasts on the stack a pull |
| Empowered | not chased, not reached in the two we can read | 1-2 times a kill, ~16% uptime; the stack catches a median 12 same-colour orbs a pull | ours better |
| Shield, half damage | 11-13 s, no lust needed | only with lust (`TwinValkyrTick.cpp:171`), median 11.1 s; 8.5 s at bonus damage, 9.4 s after a swap | our melee do 2.8k each meanwhile |
| Soakers in a Dark Vortex | hold Light on personals | walk to Dark and back | ~0.7 s a Vortex |
| Bloodlust | pull (4), near the end (1), not seen (2) | first own-colour shield at 0:45 (8 kills) or the third special at 2:13 (19) (`TwinValkyrTick.cpp:180`) | medians 250 s and 245 s: none measured |
| Personal cooldowns | with lust at the pull | held until lust (`Jobs/TwinValkyrLust.cpp:106`), so unused for 2:13 in 19 of 27 kills; no pre-pot | 1-2 s |
| Opener | next to Fjola, or a short run | stack waits 39 yd from its fighting place, at the Dark camp | 4-5 s |

Our raid damage over the 35 s from a special: Vortex 217k/s, swapped shield 159k/s, bonus shield 161k/s, lust-backed
shield 178k/s. Steady damage is 230k/s as Dark and 257k/s as Light.

### Where the melee could stand

Replayed on the twins' real positions in the 27 kills (10 s after the engage and after each camp change left out,
11.83 yd in 3D). 28% of that time is a special. Round 5's own reader finds the same 48% with neither twin in reach.

| Stack, yd in front of the portal | Right twin in reach | Only the wrong one | Neither | In reach during specials | Behind her |
|---|---|---|---|---|---|
| **+4 (now)** | 34% | 18% | 48% | 21% | 93% |
| +2 | 59% | 20% | 21% | 51% | 90% |
| **0 (on the portal)** | 78% | 15% | 7% | 75% | 80% |
| -1 | 87% | 8% | 5% | 86% | 71% |
| -2 | 90% | 7% | 3% | 91% | 69% |

## Proposals, ranked

Gains are **Estimates** from 15.1k / 7.8k / 3.4k per melee (right twin / wrong / none), 9.3 melee and 206k/s, and assume the
twins park where they do now.

**1. Let round 5 run, then stand the stack on the portal if window 209 still has neither twin in reach for over 10% of the
time.** `TWIN_STACK_IN` 4 to 0. By its design I expect round 5 to leave about 22% (**Estimate**), most of it in specials.

- *After window 209:* 12% is just over that line, but this gain was reckoned from 22%, so about half of its 16 s is left at
  most. With the user; the polish loop recommends leaving it.
- *Bots do:* everyone on the stack stands on the portal; tanks, soakers' ring radius and camps stay as they are.
- *Evidence:* the pile is under the twins in 7 of 7 kills; the table above.
- *Gain:* round 5 alone, if it reaches its own target of under 10% out of reach outside specials: 206k to ~230k/s, **~25 s**.
  The stack move alone: ~245k/s, **~38 s**. Both: ~248k/s, ~41 s, so **~16 s on top of a round 5 that works**. Confidence: high
  that reach is the loss, medium on the size.
- *Fits round 5:* same goal, not additive. Round 5 waits through every Vortex, Pact and colour mismatch; this covers
  them. With the stack nearer, the twins pass its 10 yd trigger less often, so the tanks step less. Its lane end and its
  reader both read `TWIN_STACK_IN`, so they follow by themselves.
- *Conflict:* round 5's log (`docs/plans/icc-test-runs/polish/val-kyr-twins.md` on the branch) reads decision 392 as
  leaving the stack, soakers and tank spots where they are. So this needs the user (question 1).
- *Risk:* the stack is 9.3 yd from the tanks instead of 13.2. A same-colour orb caught on the near edge can then hit the
  tank of the other colour (6 yd blast), and a tank on its lead point comes within the 7 yd at which the stack dodges its own
  orbs. Hits from behind fall from 93% to 80%, about 2% melee damage (counted). Kills are clean now; don't stack this with
  another change.
- *Code:* `Jobs/TwinValkyrCamp.cpp:41`; lower `TWIN_SOAK_WALL_OUT` (`:46`) from 18 to 14 with it, or that soaker moves 4 yd
  outward too. New stack spots are the portals themselves, (586.2, 162.1) and (586.1, 117.5); the ring slots move 4 yd
  with them. `navprobe` all of them.
- *A window shows it by:* right twin in reach over 70%, specials included; median 25H kill under 3:45; harmful blasts on
  the stack still about 2.5 a pull (`--orbs`: 70 in 28 pulls now) and 27 of 28 kills. Back out at 4+ blasts a pull or if tank
  deaths outside a collapse rise.

**2. Break the half-damage shield without Bloodlust, once melee reach is fixed.** Saves the swap and its camp move.

- *Evidence:* `yep` and `staedt` do it with their lust long over. `joardee-rsham` (lust not seen), at 257k/s, needed 13
  of 15 s.
- *Gain:* 29 of our 70 Pacts were swaps; dropping most saves ~4-5 s a kill. A failure heals them: our one wipe here
  had a 7.4M Pact heal and then met the berserk at 6:00.
- *Condition:* a window that shows 280k/s or more in the first 10 s of a shield. We do 159-178k/s over the 35 s from
  one today, so **not now**. Code: `State/TwinValkyrTick.cpp:171`.

**3. Small ones, low priority.**

- *Shorter run at the pull*, **2-3 s**: after taking Dark, wait 29 yd from Fjola near (583, 141) (**Estimate**, 47 yd from
  Eydis), which leaves an 18 yd run instead of 39. Risk: her 23 yd aggro range. Code: the `staging` camp in
  `Jobs/TwinValkyrCamp.cpp`.
- *Personal cooldowns and a potion at the pull, only Bloodlust held*, **1-2 s**, low confidence: those of 2 minutes or
  less come back before the 2:13 lust. Code: `Jobs/TwinValkyrLust.cpp:106`.
- *No camp move when the twins are about to die*, **~1.3 s** on average: 8 of our 60 moves came in the last 20 s. Code:
  where `State/TwinValkyrTick.cpp` sets `pull.camp`.

## Not worth copying

- **One tank for both twins** (3 of 7). Worth a damage dealer, ~12 s at best, but the raid needs its second tank on
  other bosses and a lone tank loses a twin to the Pact (boss doc, Known gaps).
- **A centre stack without soakers** (`yep-solo`): tried in 2026-10, 56 orb hits in one kill.
- **Staying Dark through a Light Vortex** (`navion`): only works on a kill seconds away, with raid cooldowns.
- **Running straight back to Dark after a Light Vortex** (`ash-tank`): cost them 1.5M, our camp move costs 1.0M.
- **Soakers holding Light through a Dark Vortex**: worth 0.7 s, and needs an immunity each time.
- **Collecting orbs for Empowered**: no fast kill plans for it; our stack already gets it 1-2 times without walking.
- **Bloodlust at the pull, for now**: our 8 early and 19 late kills end within 5 s of each other. The early ones spent it on
  a shield with the melee out of reach, so this doesn't settle a pull lust (question 2).
- **Stacking death knights to cleave both twins**: class mix, not tactics.

## Questions for the user

1. **May the raid's standing place move if round 5 isn't enough?** Round 5 makes the tank walk to bring a twin back. By
   design it does nothing while a twin casts her Vortex or Pact, and that is when our melee are out of reach the most.
   Moving the whole group 4 yards, from in front of the portal onto it, would fix that too, but round 5 was built to leave
   the group where it is. **I recommend:** wait for window 209, which tests round 5. If our melee still can't reach either
   twin for more than a tenth of the fight, move the group.
2. **Should we test Bloodlust at the pull?** Four of the seven raids use it there. We save it for a shield or the third
   special ability, and in our kills the moment made no difference. **I recommend:** not now. Try it in one window after
   the reach problem is solved, because Bloodlust is wasted on melee who can't hit anything.

## Not established

- Normal difficulty: these twins were never pulled at 25N, so every figure is 25H.
- The single tanks' own essence and exact spots, and when `joardee-rsham` and `ash-tank` used Bloodlust.
- Whether Deterrence stops Vortex ticks on our core.
- Whether the tanks' twins would park further out if the stack moved; the replay keeps their recorded positions.
