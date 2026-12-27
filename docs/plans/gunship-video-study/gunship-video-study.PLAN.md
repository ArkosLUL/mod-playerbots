# Icecrown Gunship Battle 25 heroic: how real raids play it

The user's ask (2026-12-27): "Let's do the same research for gunship battle as I have a feeling that bots move too much than it is necessary", the same being
[Lord Marrowgar](../marrowgar-video-study/marrowgar-video-study.PLAN.md) and the studies before it. Research only: no code changes, the user picks what gets
built.

**Status:** research finished 2026-12-27: our 30 pulls of 2026-12-20, 32 pulls of the four builds before them, 32 kills on video (31 of them 25 heroic) and
three guides. **Picked by the user the same day: all six,** and for 1 the fix in the general bot code ("Pass all 6 suggestions and the fix"). Sent to the raid
progression loop. The bug behind 1 went to the session that does the upstream contributions too.

**Questions, in this order**
1. Which of our walks are not needed? Every proposal says what it does to walking.
2. Where does our time go? The enemy ship only loses health while our cannons shoot.
3. What do real raids do about rockets: who dodges, how far, do they walk back?
4. The freeze: who boards, how fast, where do they land, how fast does the mage die, what do the gunners do meanwhile?

**Our bots win this one every time** (25H 30 of 30 on 2026-12-20, median 2:37, range 1:35 to 3:37), without the zone buff.

## Results

1. **The feeling is right about the kinds of walk, not about the count.** A bot of ours walks about as much a minute as a real player of the same duty
   (boarder 150 yd against 141 to 262, home tank 70 against 62, healer 61 against 58 to 164; only our ranged walk more, 46 against 15 to 35). But real
   players' yards are crossings, one step out of a circle and plain fidgeting. No player walks back to a set place after a rocket, and none turns round
   between two orders ([ours](facts/ours.md), [boarders](facts/kills-boarders.md), [own ship](facts/kills-home.md)). About half of our 5,800 yd a pull buys
   nothing.
2. **A freeze is as long as the boarders are late.** Boarders on his deck before the mage casts: 6 to 16 s. At the cast or up to 7 s after it: 14 to 28 s.
   Ours land 16 s after it: 34.7 s. Once there, our boarders kill him as fast as the raid most like ours (108k damage a second against 104k).
3. **Good raids go on the captain's yell or the timer,** about 5 s before the ice. The tank jumps first, the others 2 to 4 s later. Nobody waits until he
   holds the captain.
4. **Our 15 s wait is the fallback of a check that can no longer succeed.** Since the upstream merge of 2026-12-20 our boarders stay passengers of their own
   ship, and the captain attacks only passengers of his. He ignored our tank in 59 of 59 freezes. Before the merge he fought back and we still won 32 of 32.
5. **Gunners wait beside their cannon** and all four shoot again 1.5 to 3.5 s after the thaw. Ours walk to an edge place and the fourth sits down after 13 s.
6. **Our cannons are not the problem:** the ship dies after 83 s of shooting, in the videos after 78 to 184 s (one weak raid 267 s). All our lost time is in
   the freezes.

## Proposals

Ranked by worth. Times come from a model of our 30 pulls (`model.py`), each row on top of the ones above it. The model says 2:30 for today, the real median is
2:37, so add a few seconds. Yards are for all 25 bots a pull, today 5,800.

| | Now | Change | Worth | Walking | Risk |
|---|---|---|---|---|---|
| 1 | The captain ignores everyone who boards | **A bot that lands on his ship counts as its passenger,** so he fights our tank again | none, it makes the fight honest again | none | he hits hard, but we won 32 of 32 against him |
| 2 | The party waits for the freeze, then 15 s more | **Go when the mage appears** (the captain's yell, 5.4 s before the ice): tank first, the party as soon as he has landed | freeze 35 to about 17 s, kill 1:55 | about -800: the waiting at the jump point | the wave of that minute is left to the home tank, the ranged and the gunners for about 20 s |
| 3 | Everybody leaves a circle at once and walks back to an exact place, often through a circle | **Step out when 5 s are left, stay where the step ended,** and never plan a walk through a circle | more casting, fewer hits (4.4 to 0.1 on these bots in the replay) | **about -1,650** for ranged, healers and gunners, more for the melee | a crowd may drift: only range to the targets brings a bot back |
| 4 | One fixed jump of 24 yd, the rest on foot | **Jump up to 40 yd from where the bot stands,** landing beside the mage, and home the same way | freeze about 3 s shorter, kill 1:49 | about -690 | landing places must be checked, clear of the captain |
| 5 | Gunners go to an edge place in a freeze and dodge when they should sit down | **Wait beside the own cannon, sit down at the thaw** whatever lies on it | kill 1:40 | -270 | a gunner beside the ice may take a rocket (8k) |
| 6 | Six ranged and the four gunners stay home in a freeze | The home ranged cross too and shoot the mage from the near rail | 4 to 5 s a freeze (Estimate) | **+200 to 300** (Estimate) | more people near the captain, only the tank and the healers left with the wave |

**Order:** 1 and 2 in one round, because an early party must be tested against a captain who fights. 3 and 5 can go into the same round, 4 after 2 is seen to
work. 6 comes last: it adds walking, and 2 and 4 bring most of its gain, so measure it on its own.

**All of 1 to 5 together:** a kill in about 1:45 instead of 2:37 and about 2,500 yd instead of 5,800 (Estimate).

**Works if** (25H, at least 20 pulls): every pull a kill, freeze 20 s or less, kill 2:00 or less, 3,500 yd or less, the captain on the board tank for most of
every freeze, all four cannons shooting 4 s after the thaw. **Back out if** deaths rise above 1 a pull (today 0.4) or a wave overruns the home deck.

**Not proposed**

| Idea | Why not |
|---|---|
| Stay on the enemy ship between two freezes (fastest raid, 1:55) | our captain gets a stack every 1.9 s, twice as fast as there, and our own rule sends everyone home at 17 |
| Kill the mage before he casts | 1.52M in 5.4 s, about 2.6 times our damage |
| Hold the mage on his run | he is immune to grip, root, stun, snare and polymorph |
| Gunners shoot the mage from our rail | he stands 48 yd away on our server |
| Incinerating Blast at low heat, as on Warmane | another formula; ours grows with the square of the heat |
| Whole raid finishes the wave before boarding | the raid that does it has freezes of 31 to 37 s |

## Details for the builder

- **1, where:** general code, `PlayerbotAI::UpdateAI`, the check `nextTransportCheck`. `shipPassenger` skips the check for every ship that moves. The line
  below it already treats ships of an instance differently (`!Instanceable()`); the same condition on `shipPassenger` gives back the behaviour from before the
  merge (`2b308c666`, upstream #3057) and leaves the open sea as it is. The bug is upstream too. Not tested yet. Axe throwers may only attack players who are
  not on their ship, so boarders also lose the axes they get today.
- **2, signal:** the freeze mage on the enemy deck, more than 5 yd from (-372, 1994) and on his way there. `state.mage` already falls back to a mage who
  channels nothing, so it finds him on the run. The two portal mages have the same entry and look the same until they channel: tell them apart by where they
  run.
- **2, code:** `BoardsAtFreeze` and `DeriveBoard` ask for `state.frozen` first. `GSB_NO_TANK_GO_MS` becomes a short wait for the tank's landing (2 s), and
  `CaptainHeld` is no longer a condition. `LandingClear` stays.
- **2, what must follow:** Heroism at the first boarding (decision 286) and the burst window for the first mage (297) start with the party. The retreat at 17
  stacks (about 32 s) stays; a freeze of 17 s with the tank over 5 s early ends at about 12.
- **2, the wave:** the first one lands 13.5 s after the start, one attacker every 3 s. When the mage appears two of six are alive, at the freeze three. They
  hit for about 1,250. Home are the tank, six ranged, two healers, and the gunners from the ice on. With short freezes the second mage appears about when the
  second wave lands (73.6 s), so those six are the real test of the home side.
- **2, Horde raids:** the mage of the other side runs a shorter way (about 3 s warning). The same signal works, with less gain.
- **3, times:** a rocket hits 10.9 s after its cast starts: 5 s cast, then the marker lies on the deck for about 6 s. Players see only the marker. Leaving on
  the marker is the 5 s row of the replay.
- **3, code:** `BuildHazards` takes the cast's target; use it to choose places, and only the marker to start a dodge. The stand keeps a bot within 2.5 yd of
  an edge slot: drop that for home ranged, healers and gunners, and send a bot back only when a target or a boarder on our deck is out of its range.
  `SpotCovered` is asked for the end of a walk only: ask for the way too, or wait until the rocket has hit.
- **3, melee and tanks:** after a step they go on from where they are, as today. Tank and wave drift with them; the home tank keeps his place when no attacker
  lives.
- **4, places:** from the launch point toward the mage the pack reaches (-377.6, 2007.9), 14 yd from him and a median 16 yd from where the captain stood
  before the merge. Boarders walk over that part of the deck today. Check the height and the arc with a test jump. Home: any clear place on our deck within 40
  yd.
- **5, seat:** `GsbWantsCannon` and the row "enter cannon" (RAID+5) lose to "dodge" (EMERGENCY+6): 20 to 40 switches a thaw. In the last seconds before the
  thaw and during it a gunner within reach of his cannon sits down first. A seat belongs to one gunner, not to the nearest.
- **6, who and where:** the six home ranged, not the gunners. One jump with no walk, to a place on the near rail within 30 yd of the mage, at least 12 yd from
  the captain and out of his front. They go home with the party. In the videos all four casters who don't sit in a cannon play it this way ([own
  ship](facts/kills-home.md), section 4).
- **Decisions these touch:** 286 (captain on the near rail) and 295 stay. The 15 s wait and the edge slots are our own constants, never ordered by the user.

## First look (30 pulls, 25H, 2026-12-20)

- 5,800 yd walked a pull by all 25, 2,250 a minute. Dodging rockets 1,770, walking back to a place 1,500, the way to and from a jump 1,190, melee reaching a
  target 820, nothing we can name 450, "stand behind" 170, to a cannon 120.
- 49 rockets a pull (4 rocketeers, one salvo every 9 s, the marked circle is 4 yd), 395 dodges a pull. A rocket that hits does 8k.
- The cannons are frozen for 47% of a pull. A freeze lasts 34.7 s (median): 16 s until our boarders land, 4 s on his deck, 14 s to kill the mage (1.52M
  health).
- After a freeze the fourth cannon is often empty: 36% of gunners need more than 6 s to sit down, 18 of 236 never do.

## The fight

Our raid is Alliance: our ship is the Skybreaker (gold metal deck), the enemy's Orgrim's Hammer (wooden deck). A Horde raid is the mirror image.

| What | Rule |
|---|---|
| Win | the enemy ship's health falls only from our 4 cannons |
| Freeze (Below Zero) | a mage comes onto the enemy deck and freezes all 4 cannons until he dies; the first at about 26 s, then 30 to 33.5 s after the last one died |
| Enemy captain | attacks who stands on his deck, never dies, each hit makes him stronger (Battle Fury); resets when everyone leaves |
| Boarding waves | 4 reavers and 2 sergeants through a portal onto our deck, first at about 12 s, then every minute |
| Rocketeers | 4 on the enemy's far side, a salvo every 9 s at players' places; 5 s of warning, a marked circle, 4 yd; knocks back on heroic |
| Axe throwers | 8 on the enemy's near rail, throw at our deck |
| Rocket pack | a jump of up to 40 yd |

## The moments every sheet covers

One row a video: server, faction, difficulty, zone buff (its icon or the ship's name of the server), tanks, healers, who records; **seconds from the first
cannon shot or "in combat" to the end, start and end of every freeze** (the boss mod's "Below Zero" bar or cast bar, the blue ice blocks on the cannons),
boarders on his deck.

Then, for each: **where**, **who moves**, how far and why, **times**.

1. The pull: where everyone stands as it starts, who sits in the cannons, who waits at the rail.
2. A freeze: seconds from the mage's cast until the first and most boarders land; do they wait for the tank; are they already on his deck before the mage
   comes; which roles board and how many; where they take off and land, how far they run to the mage; seconds from the first hit to his death; when and how
   they leave.
3. The captain: who holds him and where, does he reach the others, does the raid lose people to him.
4. Gunners in a freeze: where they stand, what they do, seconds from the mage's death until they shoot again.
5. Rockets: does the recording player step out of a circle, how far, does he walk back, how often is he hit; do the others move or stay; are tank and melee
   moved by them; do healers and ranged stand together or spread.
6. Boarding waves: where they are tanked, who kills them, how long they live, what the raid does with the last ones when a freeze starts.
7. What ranged damage dealers and healers do all fight: place, targets, walking.
8. **The recording player's own walking:** share of time moving on his own deck and on his, needless walks included.
9. Deaths and their cause.

## Rules for every sheet

- Evidence first: a frame name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say
  what a video can't show.
- **Compare like with like.** Note each video's server, zone buff, health of the mage if shown, and the length.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against
  the boss doc's table and the core script.
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted
  before the pull.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads** and no requests to YouTube. If a video would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or
  wiki sites.
- **Never read `env/dist/logs/botobs/`.** Keep 4 GB of memory free, `ffmpeg` with `-threads 2` and `nice -n 10`, at most three at a time: raids are fighting
  on this PC.
- A script finishes in about a minute; split longer ones. Multi-line scripts go in files (`python -I <file>`), never inline.

## Files

- Our strategy: [boss doc](../../raids/icecrown-citadel/icecrown-gunship-battle.md), round log [polish](../icc-test-runs/polish/icecrown-gunship-battle.md),
  [facts](../icc-test-runs/facts/icecrown-gunship-battle.md), code `src/Ai/Raid/ICC/Gunship/`, core script
  `src/server/scripts/Northrend/IcecrownCitadel/boss_icecrown_gunship_battle.cpp` in the server repo.
- Guides already read: `build-icc-wt/_guides/text/icecrown-gunship-battle.*.md`.
- Our overhead recordings: `D:/OBSRecordings/raid-pov/icecrown-gunship-battle-25h-20261224-2134-overhead/pull1.mp4` and `...-2002-overhead/pull1.mp4`.
- Videos: `D:/OBSRecordings/gunship-study/<id>/<id>.mp4`, what YouTube says about each in `<id>.info.json` beside it.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/gunship-kill/<name>-MMSS.jpg` (video time).
- Scripts and our parsed pulls: `D:/OBSRecordings/gunship-study/replay/`, start with its `README.md`.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`; Python with numpy: `A:/Whisper/venv/Scripts/python.exe`.

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [ours](facts/ours.md) | our walks, freezes, cannons and the rule behind each | done |
| [boarders](facts/kills-boarders.md) | videos recorded by tanks and melee, who cross to the enemy ship | done |
| [own ship](facts/kills-home.md) | videos recorded by ranged, healers and gunners, plus the video guides | done |
