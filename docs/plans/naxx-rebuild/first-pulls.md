# First pulls of today's play

Window 228, 2026-12-26, build `984f04e1c`, 90 pulls on `os1`-`os30` (item level 213): 3 at 25N and 3 at 10N per boss, one per
roster design A, B, C. Traces `env/dist/logs/botobs/533_*.ndjson` of that morning. Where a finding here contradicts `audit/` or
`tactics/`, this file wins. Line numbers as of that build. "Likely" marks what no record proves.

| Boss | 25N kills, times, deaths | 10N kills, times, deaths |
|---|---|---|
| Patchwerk | 3/3, 1:47-1:53, 0-1 | 3/3, 2:16-2:22, 0 |
| Grobbulus | 3/3, 1:32-1:42, 0 | 3/3, 1:53-2:09, 0 |
| Gluth | 3/3, 1:13-1:52, 0 | 3/3, 1:34-2:18, 0 |
| Noth | 3/3, 1:23-1:37, 0 | 3/3, 1:23-1:44, 0 |
| Heigan | 3/3, 2:18-2:26, 0 | 3/3, 2:36-2:38, 0 |
| Loatheb | 3/3, 2:55-3:02, 0 | 3/3, 3:53-4:17, 0 |
| Anub'Rekhan | 3/3, 1:22-1:28, 0 | 3/3, 1:08-1:19, 0 |
| Faerlina | 3/3, 1:09-1:12, 0 | 3/3, 1:08-1:17, 0 |
| Maexxna | 3/3, 1:56-3:57, 0, 0 and 11 | 3/3, 2:08-3:46, 0, 0 and 5 |
| Thaddius | **2/3**, 9:09 and 23:44, 16-30 | **0/3**, all in phase 1 |
| Razuvious | 3/3, 1:38-1:52, 0-2 | 3/3, 2:19-2:30, 0-1 |
| Gothik | 3/3, 4:57, 0 | 3/3, 4:58-5:24, 0 |
| Four Horsemen | 3/3, 1:55-2:01, **6-7** | 3/3, 2:07-2:23, 0 |
| Sapphiron | **0/3**, best 31% | **0/3** |
| Kel'Thuzad | 3/3, 6:26-6:46, 2 | 3/3, 9:03-9:32, 0-1 |

**Never or hardly tested, the boss died first:** Noth's balcony (never), Anub'Rekhan's Locust Swarm (one swarm, 2 s before the
kill), Gluth's Decimate (2 of 6 pulls), Faerlina's Frenzy (4 of 6), high mark stacks (at most 4).

## The server, not the bots

`mod-individual-progression` registers scripts under the core's names. Modules load last, and the core then deletes its own script
(`ScriptMgr.h:860-915`). Read these spells in `modules/mod-individual-progression/src/naxx40Scripts/`, not in the core:

| Script | What it changes in the normal raid |
|---|---|
| `spell_sapphiron_frost_explosion` (`boss_sapphiron_40.cpp:429`) | **Ice blocks give no cover.** The filter returns at once for the normal Sapphiron, so Frost Breath hits everyone: 92 of 93 players not frozen were hit, and 54 of 55 who stood right behind a block. No play can win |
| `spell_four_horsemen_mark_aura` (`boss_four_horsemen_40.cpp`) | Marks hurt less: 0, 250, 1,000, 3,000, then 1,000 per stack; the core has 0, 500, 1,500, 4,000, 12,500, 20,000 |
| `spell_gen_consumption` (void zones), `spell_gluth_decimate`, `spell_thaddius_polarity_shift`, `spell_thaddius_pos_neg_charge`, `spell_web_wrap_damage`, `spell_grobbulus_*`, `spell_gothik_shadow_bolt_volley`, `spell_kelthuzad_*` | Nothing that matters for the play |

## Thaddius

1. **Both adds end up on one platform (6 of 6 pulls).** The raid starts at (3434, -3005). A tank takes the add whose platform is
   nearer to him (`Jobs/ThaddiusBossHelper.cpp:543`), so both take Stalagg and Feugen follows across. The adds were within 20 yd of
   each other for 65-95% of the phase.
2. **The split before the pull never fired** (`IsPrepullStagingUsable`, `:159`). Which of its conditions fails is open.
3. **Half the ranged and healers stand at the empty platform**, up to 97 yd from their add (`Classes/ThaddiusActions.cpp:90-94,115-118`).
   They were in range 5-38% of the time. `ReachPartyMemberToHealAction` is off, so the healers there heal almost nothing.
4. **The adds die far apart and heal each other up:** 1, 9 and 1 revivals at 25N, 1, 3 and 3 at 10N. The damage stop for the lower add
   leaks: auto shots, swing procs, pets (likely) and tanks go on.
5. Raid damage in the phase was 16-39k a second at 25N (Patchwerk: about 150k).
6. **A dead off-tank parks half the raid:** `ThaddiusActions.cpp:83-87` sends the second half to its waiting spot while the off-tank
   holds nothing, "reach melee" walks them back (up to 770 turns in 5 minutes).
7. His own phase: ranged and healers run 32 yd and arrive after 6.0-6.3 s (median), 61-67% too late; melee 1.7 s, none late. With a
   `flee` move in the first 5 s 43 of 43 were late, without it 4 of 31. "Enemy too close for spell" starts the flee as soon as a
   repeated polarity move reports failure (`:249`). 28 of 32 deaths with charge damage had such a flee.

## Sapphiron

Once cover works, these will kill: damage dealers go on attacking (19 of 22 in one pull), and who melees within 24.8 yd has no
cover; the tolerance to the line is 2.5 yd, cover is about 1.5; the code hides behind the frozen **player**, who ended up to 6.5 yd from the
block in 10 of 31 cases. Use game object 181247. Nobody was late, and the frozen players always live.

## Four Horsemen, 25N

20 deaths to Holy Wrath, all after Lady died (1:22), Zeliek alone alive. First chain (1:28): the raid walks to him in one bunch.
Second (1:45): tanks and melee in a heap 0-4 yd from him. Ten jumps, up to 123k. The ranged at 21-31 yd were not hit. On 10N the heap is five players
and takes 5.3k at most.

## Maexxna

- **Wrapped players hang about 18 yd straight above their place**, not at the wall (39 of 39). The core pulls with a negative
  horizontal speed (`boss_maexxna.cpp:191`), `src/Bot/PlayerbotAI.cpp:1484` raises every speed under 0.1 to 0.11. Fixed in two
  steps, see [window 231](#window-231-item-level-200).
- **Ranged flip between cocoon and boss and shoot neither:** `maexxna attack web wrap` returns false once the cocoon is the target
  (`MaexxnaActions.cpp:50`), then `dps assist` takes the boss again. 23 of 38 cocoons never had a spell cast at them. Without the flip
  a cocoon dies in 2.6-5.5 s.
- **Bots fall below the floor** (z 159-275) and deal almost nothing there: the slow pulls. 21 of 44 first falls come within 2 s after a
  `rear flank` move, 23 after no logged move. Cause open.
- No tank died in any pull, the Web Sprays below 30% included.

## The other kills

- **Razuvious 25N:** 15-19 players shoot before an Understudy holds him (8-9 s). He kills one or two of them at 0:06-0:08 (32-37k a hit). No
  damage before an Understudy has him.
- **Patchwerk 25N:** a melee took a Hateful Strike at 0:05 while both off-tanks were still walking. Off-tanks first, then melee.
- **Kel'Thuzad 25N:** the four deaths around 5:20 are splash of mind-controlled players (Consecration, Death and Decay, Windfury). No
  Cyclone was cast: the one druid is out of reach or in Cat Form (`KelthuzadActions.cpp:461-519`).
- **Kel'Thuzad 10N:** 5 minutes for phase 2 and 3: melee move 50-67% of the time, three movers in turn (`kel'thuzad position`, the
  fissure flee, `reach melee`).
- **Faerlina 10N:** all four worshippers die to splash in the first 15 s, so none is left for the Frenzy. **25N:** the Embrace never happens.
- **Loatheb 10N:** the spore was cast 7 times a pull and its buff reached nobody; at 25N 6, 6 and 0 players got it.
- **Gothik:** the gate opened at 2:00 as computed (from the positions; nothing logs the gate). No player ever crossed it: the raid
  stands idle for half the last phase.

## Window 231, item level 200

2026-12-26, build `f7be4cbe4` with the three server fixes (Faerlina, whose fix is one of them, was not pulled), still today's play, pools `naxx1`-`naxx30`.

| Boss | 25N kills, times | 10N kills, times | What kills |
|---|---|---|---|
| Sapphiron | 12/15, about 3:00, 2 clean | **3/15**, 4:38, only design C | Frost Breath, 171 deaths at 25 and 82 at 10, from the first flight (1:06) on; at 10 also Frost Aura 22, his melee 21, Cleave 18 |
| Maexxna | 4/6, 1:44-1:55, design C wiped twice | 6/6, 2:30-2:59 | at 25 Web Wrap 27, her melee 27, Web Spray 8 |
| Four Horsemen | 15/15, 2:03-2:17, 3 clean | 12/15, 2:29-3:07 | at 25 Holy Wrath, 90 of 92; at 10 Condemnation 21, Unyielding Pain 12, Holy Bolt 9, two wipes on Lady |

- **Sapphiron's ice blocks give cover now:** the `540126e` fix works, before it he won 6 of 6.
- **Why Frost Breath still kills** (all 253 deaths of the 30 pulls sorted by an analyst; line numbers in `Sapphiron/`):
  - 125 stood in a block's shadow but in his melee range (26 yd): the server hits whoever is still in the melee attack state there, cover or not
    (`boss_sapphiron_40.cpp:455`), and hiding never stops the attack. Tanks and melee in the shadow: hit 105 of 125 within 26 yd, 0 of
    151 beyond.
  - 124 stood still beside the shadow, 2.8 yd off the line (median). The code took them as hidden: `SapphironBossHelper.cpp:288` measures the
    **frozen player's** distance to the line from the boss to the bot, `:289` measures from edge to edge (1.5 yd too generous), `:254-259` adds
    1.5 yd to the side. Cover holds up to 1.75 yd off the line and at any distance behind the block (seen up to 19 yd).
  - 4 were late; three were warlocks who went on channelling Drain Soul for 10-12 s. The breath lands 9.5-10.3 s after the last block stands.
- **At 10 the bots interrupt the Icebolts:** 21 of 71 never landed, each with a Kick or the like during its 2 s cast, so 20 of 46 flights had
  too few blocks or none. 10N Sapphiron (15989) can be interrupted, 25N (29991) can't.
- **The rest at 10 follows from the breath** (likely): no other death came while all three healers and both tanks lived. In phases on the
  ground without a death the healers had a third of their healing to spare.
- **`sapphiron ground position` makes 88-98% of the walking on the ground** and fights `reach melee`, `avoid aoe` (it ignores Chill) and
  `reach party member to heal`: 150-560 changes of mind within 3 s per role over the 15 pulls.
- **The Horsemen's marks have their full damage** (`17703b1`): 2 to 5 stacks hit for about 430, 1450, 3900 and 11600 before resists.
- **Maexxna's tanks die in Frenzy** within seconds of a Web Spray: 4 of 6 pulls at 25, 1 of 6 at 10, with no tank cooldown in the
  play yet.
- **Maexxna's throw moves one bot in four.** The throw aims about 1.9 times as far as the wall. For wall points 2-6 that spot lies
  outside the building, without navmesh or floor, and the bot stays where it stands: 41 of 41 such throws, against 13 of 13 thrown
  where the spot has a floor. Merge `3fcca8e26` halves a throw that goes nowhere; at half the distance all 54 spots have a floor. The
  thrown bots hang 14-30 yd above their place when the stun catches them at 2 s, not at the foot of the wall as assumed before.
- **Bots still fall below Maexxna's floor:** first falls in groups near (3507, -3924) and (3515, -3915), on the steep rim by her spawn,
  not after a wrap. Cause, found by `b-spider`: row `rear flank` sends them to a point at her height, not the floor's. All 53 falls of the
  first pulls came 1.3-2.9 s after such a move; the new play has none.
