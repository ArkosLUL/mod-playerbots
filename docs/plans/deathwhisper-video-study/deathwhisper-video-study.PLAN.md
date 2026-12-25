# Lady Deathwhisper 25 heroic: how real raids beat her

The user's ask (2026-12-25): "Let's do the same research for Lady Deathwhisper", the same being [Valithria](../valithria-video-study/valithria-video-study.PLAN.md),
[Blood Prince Council](../council-video-study/council-video-study.PLAN.md) and [Putricide](../putricide-video-study/putricide-video-study.PLAN.md).
Research only: no code changes, the user picks what gets built.

**Status:** research finished 2026-12-25, all four sheets done. **Picked by the user the same day: 1 to 11, with 2a for the waves.** 12 was not picked. Sent to the raid
polish loop, which builds and tests them on the user's order there; its plan and log hold what came of each.

**Questions, in this order**
1. Where does our time go? Which seconds of the first look below are needed, which rule costs the others, and what would a replay of our own pulls win?
2. Where do real raids stand and what do they hit, in each part of the fight: who leaves her for a wave, who never does, when do they push her into phase 2?
3. Which of our walks are not needed, and which rule orders them? ("I still want to cut the unnecessary walks, I think currently bots move too much", the user on
   Putricide; Valithria's ask was the same.)
4. What kills people, and what do real raids do about it: her first seconds loose, fanatics on non-tanks, shades, Dominate Mind?

Every proposal says what it does to walking.

**Our bots win this one:** 25H 27 of 30 kills in window 199 (2026-12-20). Kills take 6:55 to 9:37, a median 7:44, and her berserk at 10:00 is what wipes us. So the
levers are length, walking and the deaths that remain.

## Results (2026-12-25): nineteen kills on video and eight guides against our 30 pulls

**The answer.** In phase 2 our whole damage group leaves her for every wave of three adds and runs back; no raid on video does that. A wave costs us 18 s of the raid,
the four raids with our boss health and about our damage 3 to 8 s. The second loss is a crowd that walks away from every shade that still stands rooted at its spawn,
30% of all phase 2 yards for very little. Behind both waits threat: dealers who stay on her reach our 90% stop, so the wave change pays only with threat drops. Phase 1 is as long
as the fourth wave lives; its losses are pushes into a fresh wave and walks nobody needs.

| Part | Real raids | Ours |
|---|---|---|
| Length | 5:29 to 6:35 (Lordaeron: our boss health and mana, about our damage) | 7:44: 3:04 and 4:41 |
| A phase 2 wave costs | 3 to 8 s of the raid; in the eight kills elsewhere she takes 85 to 126% of the mean in its first 15 s | 18 s; 13% |
| Who goes to a wave | one tank and a few dealers | all dealers, melee 21.7 s off her, ranged 19.5 s |
| Where a wave dies | at her or beside her in 11 raids: she is taken to it in 5, it is brought to her in 6; on the side steps in 7 | 33 to 37 yd from her |
| Rooted shade next to somebody else | bystanders stay; ranged move 20% of its first 2 s | 14 bots leave; ranged 48% |
| Dealers' threat | up to 92 to 109% of her tank's in six raids, she stays on him | stop at 90%; her tank has 5 Touch stacks 71% of the time |
| Push | 17 of 19 break 2 to 17 s before the next wave, one into a fresh one | 7 of 30 break into a fresh one |
| Damage on her while the last wave dies | half or more of the usual | 25k a second, dots only |
| Phase 1 melee | on her until the adds arrive, 7 to 10 s | run out at the spawn |
| Second fanatic of a wave | on the same tank within 3 s (three raids), on a dealer (T, M; 5 dead in M) | waits 6.3 s for a tank |
| Phase 2 walking, yards a minute | hunter 17, warlock 52, priest 81, mage 91; melee 60 and 104 (Classic), 171 and 217 (Warmane) | ranged 101, melee 202, healers 133 |

### Proposals

Seconds are replay estimates on our own pulls (today's phase 2 replays as 292 s, real 281); under 10 s is noise. Yards are for all 25, of about 28,000 a pull. Raids go by the short names of the two video sheets.

| # | Now | Change | Why | Walking | Touches |
|---|---|---|---|---|---|
| **1** | Everybody clears 22.5 yd round a shade's victim from its spawn, while it is still rooted (`Jobs/DeathwhisperHazards.cpp:153`) | The circle for others appears once the shade is unrooted; the victim runs as today | -21 s. Price: about 25 more hits of 18k on bystanders and one death in 30 pulls (12 blasts, replayed 2 s later). No raid does it. **Victims must keep running from the spawn:** where they start late (P), 7 blasts in 103 s hit 2 to 12 players each and kill four | **-5,000 yd** | row "Heroic blast clearance stays at the shade within 10 yd" |
| **2** | All dealers take every phase 2 wave (`DpsPick`, `Jobs/DeathwhisperTargets.cpp:126`), the add tank holds it at its door | **2a, picked** (below, beside 2b and 2c); interrupts and stuns keep their duties, everybody helps if two fanatics are loose | with 1 and 3: phase 2 from 292 s to about 210 (2a, 2b) or 240 (2c) | 2a -3,500, 2b about -600, 2c -1,500 to -2,000 yd (Estimate) | row "the add tank waits at the door", decision 13, phase 2 part of "Kill order by school" |
| **3** | Every dealer stops at 90% of her tank's threat, free under 80% (`Jobs/DeathwhisperBrake.cpp:65`), with Soulshatter ready in 93% of the warlocks' stopped time | **3a** ranged over 10.5 yd from her stop at 100%, free under 90%. **3b** a stopped warlock uses Soulshatter, hunter Feign Death, rogue Vanish; paladins' Hand of Salvation goes to who is nearest the stop | 3a: -11 s on top of 1, as much as 105% or 3b would bring; she turns to a bot out of her reach only at 130%. 3b: 27 to 32 s once a wave plan is in, about nothing before; without it 2c wins nothing over 1 and 3a | none | row "Damage dealers hold fire at 90%"; decision 214 allows 3b |
| **4** | The push hold ends when the last add dies, or after 45 s (`State/DeathwhisperTick.cpp:144`) | It also ends when the next wave is due in the time her mana still needs (3 to 4 s) plus 1 s | -8 s and 0.2 deaths a pull; pulls that broke into a fresh wave took 61 s longer to 50% and hold 2 of 3 wipes | none | decision 291: stays, only its end moves |
| **5** | After the break nobody may hit her until a tank has held her 3 s, not even a hunter whose Misdirection runs on that tank (`Classes/DeathwhisperMultipliers.cpp:157`): 16 of 34 are wasted | A hunter under Misdirection or a rogue under Tricks on her pickup tank may hit her at once | her swings on others in the first 10 s are 22 deaths in 30 pulls, the largest cause there; about a third less (Estimate) | none | row "hold fire on her while she is on no tank": stays for all others |
| **6** | Melee run at a new phase 1 wave from its spawn | They stay on her until an add is within 12 yd of the front stands | 6 to 7 s with 4; 8 deaths out in the room | up to -700 yd | decision 42: order stays, only the start moves |
| **7** | The add tank has the second fanatic of a two-fanatic wave after 6.3 s | He stands ready before the spawn and takes both fanatics at once (with 2c all three adds), a hunter's Misdirection on the second fanatic; a death knight tank on her can Death Grip it to the pack, as P's does | 25 of 56 deaths in phase 2 of the kills are a fanatic on somebody else, 23 in those waves: up to 0.7 a kill (Estimate) | none | decision 61 stays |
| **8** | A bot on her platform walks back from 2.5 yd off its spot (`Jobs/DeathwhisperPlatform.cpp:126`) | Only when its target, for healers a tank, is out of reach or sight | 714 of 1,030 yd changed nothing | -700 yd | row "Platform spots held" |
| **9** | A non-tank leaves a fanatic's cleave cone whenever it is in it (`Jobs/DeathwhisperCleave.cpp`) | Only when the cleave can come within 2 s: from 12 s after the spawn, 7.5 s after the last one | no cleave came for 768 of 996 yd; about 2 s | up to -750 yd | row "step out of every fanatic's Shadow Cleave cone" |
| **10** | Ranged stand on her platform, 3 to 11 yd from her, when the barrier breaks: 23 of the 28 dead | At the push hold ranged walk out to the middle, where they go 20 s later anyway, and shoot the last adds from there | six Warmane raids stand on the floor 20 to 40 yd from her all through phase 1; K, on her steps, loses a mage within 3 s of the break | about none, only earlier | decision 212 for that part |
| **11** | In the push hold melee and casters both take fanatics first | Melee take adherents first there | about 2.5 s (Estimate) | none | decision 42 for the hold |
| **12**, not picked | Platform ring of 3.5 yd: a pool catches 11 to 12 bots | Grid of 4.6 by 5.4 yd: 5.9 bots | about -170 yd; `navprobe` still to do | -170 yd | decision 212 |

**The three wave plans**

| | 2a, adds come to her | 2b, she goes to them | 2c, small group only |
|---|---|---|---|
| How | The add tank waits 12 yd from the middle on the wave's side and holds the fanatics beside her. The 3 ranged nearest their threat stop shoot the adherents, all others stay on her | Her tank walks her to the door stand of the next wave about 5 s before it spawns, (-598, 2179) or (-598, 2243). The adds run into her melee, 3 ranged help | The add tank stays at the door; the 6 ranged nearest their stop take the wave, melee never leave her |
| Phase 2 with 1 and 3 (1 and 3a alone: 260 s) | 204 to 220 s | 204 to 215 s, if the walk costs melee 5 to 15% of their damage (assumed) | 236 to 240 s |
| Who does it | fur, ret, D, P, H, K: all with 1.4 times our damage or more | hol and R at our damage, S, X, F above it | ta, dis, loc, partly A |
| Walking | least of all: nobody crosses the room, healers have no second stand to walk to | her tank and all melee 64 yd a wave, against 34 extra yards a melee bot today; ranged and healers stand still | melee stop, 6 ranged go on |
| Risk | adherents don't come: they stop 35 yd from the middle whoever holds them (our 268), so they need the 3 ranged. Shadow Cleave (14 to 16k) near her melee, fanatics must face away | the same cleave risk, five dead melee in X; more walking | adds live 35 s, not 18; data past 30 s is thin |

**Picked: 2a.** It wins as much as 2b and walks least, which is what the user asked for since Putricide. 2b is the next try if the fanatics don't settle beside her, 2c the
safe way back. A wave group must be picked by who is nearest the threat stop: one fixed by name is slower than today (334 to 340 s).

**What it adds up to.** Phase 1 about 15 s, phase 2 about 60 to 80 s: a median kill near 6:20 instead of 7:44 (Estimate), inside the four like-with-like raids' 5:29 to 6:35.
Walking about 10,000 of 28,000 yd less (Estimate, parts overlap).

**Order (a proposal, the loop decides).** First window: 1, 3a, 4, 5, 6, 8, 9 and 11. Second window: 2a with 3b and 7, and 10. Ranged then already stand in the middle, where 2a
wants them, and the two can be told apart: 10 shows in the first 10 s after the break, 2a from 30 s on.

**Back-outs, over 30 pulls at 25H**

| # | Failed if |
|---|---|
| 1 | over 24 shade blasts (12), over 90 hits on bystanders (40) or over 4 deaths to one (1) |
| 2a | over 5 Shadow Cleave hits on melee a pull (2.3), over 30 deaths to adds in the kills (25), a wave alive at the next spawn in over 5 waves (1 of 152), or phase 2 not 30 s shorter than with 1 and 3 |
| 2b | as 2a, or melee over 230 yd a minute in phase 2 |
| 2c | the add deaths and late waves of 2a |
| 3 | over 8 deaths to her melee later than 30 s after the break in the kills (4), or ranged still stopped over 8% of the time (12.8%) |
| 4 | over 5 breaks with a wave under 10 s old (7), or median break past 3:10 |
| 5 | not under 18 deaths to her melee in the first 10 s (22) |
| 6 | over 1.2 adds alive at the next spawn (0.6), or tanks die to fanatics in over 2 pulls |
| 7 | not under 13 deaths in the kills to a fanatic on a non-tank (25) |
| 8 | ranged damage on her in phase 1 over 3% down, or more healer walks than now |
| 9 | over 13 cleave hits a pull on non-tanks (9.5); first check that the bots can see the last cleave |
| 10 | deaths to her melee in the first 10 s not fewer than with 5 alone, or a push hold over 24 s at the median (21.5) |
| 11 | a push hold over 24 s at the median (21.5) |

**Looked at and not proposed**
- **Only melee on the waves:** 382 s, worse than today; the ranged left on her stand at the threat stop half the time.
- **One tank for the whole of phase 2:** nine of nine Warmane raids and five of seven others do it, but the two others at our damage trade her as ours do.
- **More redirects:** ours send threat to her tanks 28 times a pull, one every 10 s, more than the 2010 raid that shows them. They pass Touch of Insignificance already
  (`ThreatManager.cpp:491`).
- **No push hold, Bloodlust at the pull or in the push, stands nearer her for area damage, a looser area hold at Dominate Mind:** no gain in the replays.
- **Kiting the adds** (pre) or **her** (dis): slowest kills; our Touch lands at any range. **A taunt before the break** (loc): she is immune on heroic.
- **Bloodlust with the first phase 2 wave** (R, T, M, A): not replayed; after a clean break ours already puts 222k a second on her for its 40 s.
- **Shorter shade runs:** a victim runs 12 to 14 yd too far, but real ones run as far, and the margin keeps the blasts at 12.

**Confirmed by the kills, keep:** the push hold itself, two tanks sharing her, ranged on her through phase 1, area damage stopped for Dominate Mind, Bloodlust after the break.

**Not settled:** 24 of 56 deaths in phase 2 of the kills are a dominated player's, mostly after a control broke. No video shows how fast real raids control them.

## First look (2026-12-25, our 30 pulls of window 199)

| | Phase 1 (barrier) | Phase 2 |
|---|---|---|
| Length, median [range] | 3:04 [2:29-3:57] | 4:41 [3:54-5:56] |
| Raid damage a second | 183k | 147k, though Bloodlust falls here (8 s after the break, median) |
| Share of it aimed at her | melee 14%, ranged 73% | melee 66%, ranged 65% |
| Melee moving, yards a minute | 47%, 192 | 56%, 228 |
| Ranged | 20%, 79 | 29%, 110 |
| Healers | 24%, 88 | 40%, 148 |

- **Every phase 2 wave takes the whole raid off her.** Damage dealt with her as target, in 15 s steps from the wave's spawn: 16k, 90-100k, 180k a second, the same in every wave of the fight.
  All damage dealers go to three adds at once, and the raid deals 130k a second then, not 190k.
- **The change of phase costs about 13 s of the raid's damage:** from 30 s before the break to 15 s after it she takes about 40k a second, not 110-150k (push hold, then
  open hold), but the adds killed meanwhile have to die anyway.
- The phase 1 walking holds the run-in from the stairs, the test's start: 24% of its yards.
- Phase 2 walks are ordered by `dodge` (melee 37%, ranged 55%, healers 48%), `reach melee` 40% and `reach spell` 38%. On the overhead recording the raid is
  spread over the whole room.
- 96 of the 199 deaths are in the 3 wipes.

Her mana is 18.2M and her health 34.8M here (1.3 times the original), so compare lengths with other servers by damage on her, not by time.

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/lady-deathwhisper.md) (mechanics, layout, duties, every decision with its reason, reader sections), round log
  [polish](../icc-test-runs/polish/lady-deathwhisper.md) and its `history/`, measured timers [facts](../icc-test-runs/facts/lady-deathwhisper.md), user decisions in
  [the loop's plan](../icc-test-runs/icc-test-runs.PLAN.md) (grep `Deathwhisper`), code `src/Ai/Raid/ICC/Deathwhisper/`.
- Guides already read: `build-icc-wt/_guides/text/lady-deathwhisper.*.md` (the `video` one ends with "On our server"), a guild's maps
  `build-icc-wt/_guides/img/sheet/lady-deathwhisper/`: phase 2 has her in the middle, melee behind her, ranged and healers in four groups at the floor's corners.
- Our overhead recording: `D:/OBSRecordings/raid-pov/lady-deathwhisper-25h-20261224-1946-overhead/pull1.mp4` (a kill in 9:37, 2 deaths; video time = pull time + about
  10 s; camera over (-596, 2211.5), her platform at the left edge, spec icons over the bots). Its trace is `631_184`, a newer build than the 30 pulls.

## The room

World coordinates. She starts at **(-634.7, 2211.4, 52.0)** on her platform; the entrance is on +x, "low" doors on -y, "high" doors on +y.

| Place | Where |
|---|---|
| Middle of the room, where her tank holds her in phase 2 | (-598.0, 2211.1, 50.0) |
| Low door spawns | (-619.3, 2154.5), (-598.9, 2155.0), (-578.7, 2154.2) |
| High door spawns | (-619.4, 2268.5), (-599.0, 2269.3), (-578.7, 2269.9) |
| Entrance spawn | (-524.2, 2211.9) |
| Torch posts, which block sight | near (-625.0, 2221.1) and (-625.0, 2201.7) |
| Phase 1 tanks | (-626.0, 2206.0), (-626.0, 2211.4), (-626.0, 2216.5) |
| Phase 1 ranged and healers | a 3.5 yd ring round (-641.5, 2211.4); hunters on x -650 |
| Phase 2 add tank | (-598.0, 2179.0) or (-598.0, 2243.3), by the next wave's side |

## The moments every sheet covers

For each: **where** tanks, melee, ranged and healers are (how sure), **who moves**, how far and why, **times**, **what each group hits**.

1. The pull and the first wave: where the raid sets up, who picks up which adds and where they are held.
2. Phase 1 waves: who kills adds, who stays on her, seconds until a wave is dead, her mana at each wave's spawn.
3. The push into phase 2: do they wait for a dead wave, how long, at how much mana; who stops hitting her.
4. The first 30 s of phase 2: who has her, how fast, where she is taken, when Bloodlust comes, who dies.
5. Phase 2 waves: who goes to them, who stays on her, how long they live, where the add tank holds them.
6. Shades: how far a victim runs, who else moves, whether she is moved, casts lost.
7. Dominate Mind: who controls whom, how fast, what the raid does with its area damage.
8. Deformed, reanimated and empowered adds; the frostbolt kicks; the volleys.
9. The end: length, her damage taken per second in each phase, deaths.
10. The recording player's own walking: share of time moving and yards a minute, per phase.

## Rules for every sheet

- Evidence first: a frame name or a trace name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or
  derived). Say what a video can't show.
- **Compare like with like.** Note each video's server, zone buff, raid setup (healers, tanks) and her health and mana pool. Ours: 30% buff at 25H by the scenario.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against the boss
  doc's Mechanics table, the facts sheet and "On our server".
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted before the pull.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section or a thumbnail. If a video would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki
  sites. The transcript wrapper of the `claude-transcribe:transcribe-media` skill is allowed.
- **Never read `env/dist/logs/botobs/` directly**: test raids fight back to back, and reading there stalls them. Work from the copies (Files). At most 2 trace-reading
  processes per agent. Keep 4 GB of memory free. Parse each trace once into a small cache in your scratch folder and work from that.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in files
  (`python -I <file>`), never inline.

## Files

- **Replays to judge a build against:** `D:/OBSRecordings/deathwhisper-study/replay/`, a working copy of the scripts and the parsed pulls; its `README.md` says which
  script gives which figure. The scratch folder below may be gone.
- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/`. Walk judges and replays of the earlier studies to adapt: `vd-walks/` (`lib.py`,
  `judge.py`, `sim.py`, `v5.py`), `bpc-walks/`.
- **Our pulls:** 25H, window 199, `631_1166` to `631_1196` without 1178, 27 kills and three wipes (1172, 1176, 1185), same Deathwhisper code as today. The recorded
  pull `631_184` is apart. Copies in `ldw/tr/`, parsed in `ldw/pk/*.pkl` by `ldw/extract.py` (fields there): snapshots about every 250 ms as `P[k,i]` = x y z o hp mana
  moving gen casting dealt per bot (`dealt` is cumulative), `T` targets, `mobs[kind][guid]` rows t x y z o hp mana target moving gen casting dealt, moves with the
  ordering action (`by`), casts, dmg, heal, auras, notes (`ldw.*`), deaths. An add that turned deformed, empowered or reanimated keeps its first kind there; the
  reader shows how to tell. First look: `ldw/first.py`, `ldw/p2loss.py`; later checks: `ldw/thr.py` (tanks and redirects), `ldw/v3.py` (cap, drops and wave plans
  together, on the phase 2 sheet's replay), `ldw/addpos.py` (where adds stop),
  `ldw/blastdelay.py` (bystanders starting later).
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`.
- Reader `tools/botobs/bosses/lady_deathwhisper.py`, format in `docs/systems/observability.md`.
- Videos (2026-12-25, the user's go for these 22 and no others): `D:/OBSRecordings/deathwhisper-study/<id>/<id>.mp4`. `VK0KstXjyqs` is `v-X3fkjsDFM`
  with commentary, `W64bCmigL1Q` the 10-man heroic. `ldw/th/<id>.txt` holds the path of each guide's transcript in `A:/Whisper/transcripts/`.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`. Transcripts: `A:/Whisper/transcripts/`.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/lady-deathwhisper-kill/<name>-MMSS.jpg` (video time).
- Floor and sight: `navprobe` as in [pitfalls](../../engine/pitfalls.md) (a throwaway container, map 631).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| `facts/ours-phase1.md` | our phase 1, the push and the first 30 s of phase 2: time, damage, walks, deaths, the rule behind each, replays | done |
| `facts/ours-phase2.md` | our phase 2 from 30 s after the break: waves, shades, walks, deaths, the rule behind each, replays | done |
| `facts/kills-warmane.md` | Warmane 25H, by recording player. With the 30% buff: tanks `EsbYzx6v4N8` (paladin), `6uEdtX3n-jI` (death knight); `GCvVIYr6j2I` hunter, `d2smS3jrBYc` demonology warlock, `_BFXE_Hvz0s` feral druid, `M_wYgRoXpGw` shadow priest. Without it (Lordaeron): `-z8zgP0DM48` restoration shaman, `Z8IfFiDoXcg` retribution paladin, `OaFxDrshJz8` fire mage, `H_GkggvohPI` demonology warlock, `ddSv-Fwc_nc` restoration shaman, speed kill with two healers | done |
| `facts/kills-classic.md` | Classic: tanks `v-X3fkjsDFM`, `VK0KstXjyqs` (commented); `ThGMZYagbLE` fury warrior, `HJpGpacB_VM` retribution paladin (commented), `aDV-_PD8t44` demonology warlock, `MkV3plVO80w` holy paladin. 2010: tanks `J2b-68A5Zi0`, `E5gmoO6Io3Y`; `zIX8grB4DjY`, "not a traditional strategy". Guides: animated `xuiYu3WyCCs`, Spanish tank guide `8NHSQ6gzeB8` (private server); by transcript only `87CHgLW3UVg`, `W64bCmigL1Q`, `EY0e5TtA1Fk`, `qHAXdyCcaVw` | done |
