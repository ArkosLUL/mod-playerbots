# Halion 25 heroic: how real raids beat him, and what kills ours

The user's ask (2026-12-25): "Let's do additional research for 25 heroic RS, I've got some test pulls done but no kill in sight for now". That is Halion: the
three minibosses are the same fight on heroic and die. Research only: no code changes, the user picks what gets built, and only the picks go to the
progression loop.

**Status:** research finished 2026-12-25: our 34 pulls of window 225, 28 kills and one wipe on 30 videos. **Picked by the user the same day: 1, 2, 4, 5 and
the shout of 3, built in one round; 6 and 7 wait for their conditions (below).** The talent half of 3 is turned down: "Changing default bot talents is a no
go". Sent to the raid progression loop. While the study ran the user asked: "Maybe we can use predictive healing model for some abilities here?" That is
proposal 1, replayed on our tank deaths.

The earlier read of nine kills ([physical](../rs-rebuild/facts/video-halion-physical.md), [twilight](../rs-rebuild/facts/video-halion-twilight.md)) asked
where people stand and walk, and our strategy is built on it. Don't repeat it: this study asks **what keeps the tanks alive and what makes the kill fit in 8
minutes**.

**Questions, in this order**
1. The inside tank: how big are the hits, what does he use when, how low does he fall, who dies of what?
2. Who heals him: which healers go inside, does one of them cast on him without a break, or do they wait for the hit?
3. Do melee stand behind the dragon's shoulder, inside and outside?
4. Phase one: how many meteors before 75%, when is he at 75%, what is used for it?
5. The adds: who holds the Inferno and the Embers, where, who kills them, how long do they live; the same in phase three.
6. Who stays outside in phase two and what do they do there?
7. The clock: his health every 30 s, when Heroism falls, how much time is left at the kill.

## Results

1. **Our heroic pulls end when a tank dies, mostly the one inside, from 80% to dead in 3 s** (after a bug that round r3 already fixes: the area taunt of the
   Ember tank turned Halion on the raid). No kill in 34 pulls, best 15% left ([ours](facts/ours.md)).
2. **Their dragon hits as hard and as often as ours, but their tank is full again when the next hit comes.** Back at 90% in 0.7 to 1.3 s, ours in 2.0 s and
   one time in ten in 4.9 s ([inside](facts/kills-inside.md)). One raid prints the heals on their way to the tank: never zero in 125 frames.
3. **A holy paladin is inside in phase two in all ten raids whose healers can be read.** He heals the raid, and Beacon of Light copies every heal to the tank.
   Ours stands outside for those two minutes with nobody to heal.
4. **Something weakens the inside dragon's hits in all eight raids that can be read,** Vindication in four of them. Ours only when a paladin tanks: our
   retribution paladins, one or two in every raid, lack the talent.
5. **Our melee stand half in front of him inside,** theirs mostly behind his shoulder. He parries the ones in front, and each parry brings his next hit
   forward.
6. **The race is as tight as the tanks.** With nobody dead he would die at about 8:05, Berserk is at 8:00. Our raid does as much damage as theirs or more
   ([outside](facts/kills-outside.md)); his 76.1M health, 1.3 times the original, is the difference.

**Our raid:** 3 tanks, 5 healers (holy paladin, Discipline, holy priest, restoration druid, restoration shaman), 17 damage dealers, item level about 270, no
zone buff. Theirs bring 2 to 7 healers, most of them 5 or more, and six of ten have two holy paladins or more, one a side.

## Proposals

Ranked by worth. 1 to 5 fit together and can be built in one round; none makes the raid walk more. "Lives" is the share of our recorded killing bursts the
tank lives through in a replay, today 12% (phase two), 0% (phase three inside), 10% (outside); it says nothing about what comes after that burst.

| | Now | Change | Worth | Walking | Decisions |
|---|---|---|---|---|---|
| 1 | Healers start a big heal after the hit | **Predictive healing for the tank in each realm, heroic, from the entry at 75% on.** It sees the next swings (Halion's, the twilight dragon's, the Inferno's), the breath during its 2 s cast, and a Cleave that is due. The hits no heal can stop press his cooldown or an external | lives 61, 84, 82% | none | answers the loop's open question 1. Lay on Hands (its question 2) stays as it is: the user, "Let's wait for now" |
| 2 | Holy paladin outside in phase two, idle; Discipline inside | **They change places for phase two.** The paladin goes in with the raid once the last add is dead, Beacon on the inside tank, Holy Light without a break on whoever is hurt. At 50% he walks out as Discipline does today | with 1: lives 96% in phase two | the same portal walks, another player | none |
| 3 | A warrior or death knight tank fights a dragon at full strength | **A warrior tank keeps Demoralizing Shout up on a single boss too** (hits 15% smaller). Turned down: Vindication 2/2 for retribution paladins | 11 of the 23 inside deaths were warriors; with every tank covered 43% of all 23 live. Every raid boss gains | none | no change to default bot talents |
| 4 | Inside, 60% of the melee time is in his front half | The tank rests 45 to 50 degrees ahead of the next beam, not 30, so the group ends up behind the shoulder | his hits up to 20% rarer; about 7% more damage from those melee | none | none |
| 5 | Earth Shield stays on the tank outside, and Beacon would too | Both go to the tank of the caster's own realm | 39% of the inside deaths alone | none | none |
| 6 | Heroism in phase three | Heroism 12 to 15 s after the pull, so that some pulls reach 75% before the third meteor | about 10 s (Estimate) | none | against assumption 10 |
| 7 | The Ember tank waits outside in phase two | He goes in too and takes the dragon at once when the first tank dies | not measured | one player, two portal walks | none |

**Order:** 1 to 5 now, in one round. **6 only if clean pulls run out of time, before anybody touches his health; 7 only if the first tank still dies in
phase two.**

**The clock with all of it** (Estimate): 8:05 with nobody dead today, about 6 s less from 4, 10 s less from 6: about 7:50. That is a kill only when nearly
nobody dies. At the original health our pace would kill at about 6:15. The user's standing answer: if clean heroic pulls run out of time, come back with the
numbers.

**Not proposed:** more healers or a second holy paladin (roster); the paladin inside to the end, as the two raids known to have only one play it (in our
replay the outside tank then falls from 77 to 60 or 72%); both the paladin and Discipline inside in phase two (the outside tank lives through the first 25 s
after 50% in 51% of the replays, against 88% when they change places); forecasting Meteor Strike and the beams (walked out of, not healed); holding damage at
78% to skip a wave (a marked meteor brings it whatever his health).

## Details for the builder

- **Read the lane r3 first**, branch `rt/polish-halion-r3`: it changes the entry, the externals and the exits. Judge the pulls after it, not window 225.
- **1, wiring:** `RaidPredictiveHealing.h`, [how to turn it on](../../raids/README.md#predictive-tank-healing-raidpredictivehealingh). `InHealReach` checks
  distance and sight, not the realm, and both realms share the same coordinates. So keep **one `Prediction` a realm** and give each `Fight` only that realm's
  `members`, `tanks` and `attackers`. A player on the way through a portal belongs to neither.
- **1, `casts`:** the breath as `AddBreath` in `SindragosaPredict.cpp` (2 s cast). The Cleave is instant: add it from 8 s after the last one on (core timer 8
  to 10 s), about 0.6 s ahead, as `AddLightningCharge` in `ThorimPredict.cpp` does for a timer. The Inferno's swings come from `attackers`.
- **1, `healers`:** heals ahead from the paladin, the shaman and the holy priest; the druid and Discipline spikes only. The replay let 20% of the casts fail
  for walking. Outside in phase three the paladin heals ahead, Discipline answers spikes.
- **1, saves:** `afterSpikes` names `killMs`, `killSize` and `shortBy`. Use it to press the tank's own button, then an external of the same realm, before the
  health limits of round r2 and r3 (65 and 45%), and keep those as the fallback. Not replayed.
- **2, places:** `Duty` in `HalionPlan.h` is dealt once for the fight, two healers outside. Phase two needs its own: the outside healer with Beacon goes in
  after the last add, the other outside healer does not go in at all. In a raid without that pair nothing changes. The way out opens only at 50%
  (`spell_halion_twilight_division`), and Halion's first hit outside comes 0.2 s later.
- **2, the first seconds outside:** Discipline has a shield on the outside tank as 50% nears, and that tank opens with a strong button. The paladin leaves
  by the first safe gap between beams, today 2 to 21 s after 50%. Beacon moves to the outside tank as he comes out.
- **2 and 5, whom:** `PaladinTankToBeaconValue` picks by distance and sight and leaves the first tank only for one 75 points lower;
  `EarthShieldOnMainTankTrigger` and `BuffOnMainTankAction` take the *main tank*. Both need a realm check. `BeaconCopies` too, or a heal outside counts as a
  copy inside.
- **3, no talents:** never change a `Playerbots.PremadeSpecLink` template for this or any other gain, the user's word. So the dragon of a death knight tank
  stays at full strength (7 of the 23 inside deaths): no warrior deals damage inside in any pull that got there, and a cat would have to turn into a bear for
  the roar.
- **3, shout:** `TankWarriorStrategy::getDefaultActions` ranks it below Devastate and Revenge, so against one target it hardly comes. Trigger: none of
  Demoralizing Shout, Demoralizing Roar, Vindication, Curse of Weakness on the boss. `DebuffTrigger`s of the druid and the warlock already check that list.
- **4:** `TANK_REST_LEAD` in `HalionPlan.h` (30 degrees). Prove it in `tools/nativetest/halion_plan_test.cpp`: no beam nearer than today, the tail side stays
  under 139 degrees (Tail Lash), and the melee columns end 95 to 110 degrees off his mouth. The tank must also get out of phase two's first volley from there.
- **6:** the tank needs a firm hold first; Halion turned on a healer in the first second of some pulls. Every player gets it once, so none is left for phase
  three.

## What each must show

Per pull at 25H, against the build before it; 20 or more valid pulls.

| | Must show | Back out if |
|---|---|---|
| 1 | next big hit finds the tank under 80% in 10% of cases or fewer (20 and 16% now); first tank inside dead before 50% in at most 1 pull in 10 | raid deaths not caused by a dragon's mouth rise by more than 2 a pull |
| 2 | paladin casts 25 times a minute or more in phase two (7 now), Beacon on the inside tank 90% of it | outside tank dead in the first 25 s after 50% in more than 1 pull in 10 |
| 3 | his hits weakened 90% of the time wherever a warrior tanks him (66% outside in phase one, 0% inside now) | he loses a dragon to threat |
| 4 | melee time in his front half 20% or less (60 and 63% now) | a beam or a Tail Lash hits more often than now |
| 5 | Earth Shield on the inside tank 80% of phases two and three | none |

## The moments every sheet covers

1. **Raid:** tanks (class, health with buffs), healers (class, how many), damage dealers, buff on or off, server, date, his health if a frame shows it.
2. **Phase one:** who holds him and who the adds, where; each meteor's time and the health at it; when each add wave is dead; time of 75%.
3. **Going in and phase two:** who goes, who stays out and what they do; the inside tank's health second by second in at least three stretches of 20 s (raid
   frames, his own frame), the hits on him (combat text or log), every cooldown and external with its time, **who casts what on him** (cast bars, target
   frames, combat text of heals on the tank); where melee stand off the dragon's mouth, in degrees (Estimate), between and during beams.
4. **Phase three:** who leaves, healers a side, the same reading of both tanks, adds: who holds, where, how long each Inferno lives.
5. **The clock:** his health at every 30 s, Heroism, 75%, 50%, kill.
6. **Deaths:** who, when, of what; a tank's death and what the raid did next; battle resurrections.
7. Anything a voice call or a caption says about the tank, the healing or the adds.

## Rules for every sheet

- Evidence first: a frame name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say
  what a video can't show.
- **Compare like with like.** Note each video's server, gear and buffs. On Blizzard's 2024 servers the Embers' damage buff was broken, so their adds hit
  softer than ours. Private servers differ from ours too: check a tactic that depends on the script against [the boss
  doc](../../raids/ruby-sanctum/halion.md).
- Judge a tactic by what it does to the fight, not by the guild's fame.
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted
  before the pull. **Already decided, so no proposal against them:** no zone buff and Halion's health unchanged on heroic, 3 tanks and 5 healers, no cheats,
  no raid icons, middle of the room.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **No video downloads**, not even a section, a thumbnail or a transcript: the lead does those. If a video would settle something, name it in your report.
  Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- **Never read `env/dist/logs/botobs/` directly**: test raids are fighting on this PC. Start `ffmpeg` with `nice -n 10 -threads 2`, at most two at once.
- A script that measures something should finish in about a minute; split longer ones into independent parts that run side by side. Multi-line scripts go in
  files (`python -I <file>`), never inline.

## Files

- Our strategy: [boss doc](../../raids/ruby-sanctum/halion.md), round log [polish](../icc-test-runs/polish/halion.md), code `src/Ai/Raid/RS/Halion/`, core
  script `boss_halion.cpp` in the server repo, core facts [facts/halion](../rs-rebuild/facts/halion.md), guides
  [SOURCES](../rs-rebuild/rs-rebuild.SOURCES.md).
- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/hal/`: `tr/` copies of window 225's 34 pulls, `pk/` the parsed pulls,
  `extract.py` (fields at its end), `first.py` (loader), one script a finding, named in [ours](facts/ours.md). Kept for good:
  `D:/OBSRecordings/halion-study/replay/`.
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`. `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`.
- Videos: `D:/OBSRecordings/halion-study/<id>/<id>.mp4`, what YouTube says about each in `<id>.info.json` beside it. The earlier study's videos:
  `build-toc-wt/_guides-rs/video-raw/<name>/` in the server repo.
- Transcript of the commented kill `TkXva7EOwzo`: `A:/Whisper/transcripts/TkXva7EOwzo.txt`.
- Frames: `D:/OBSRecordings/halion-study/frames/<id>-MMSS.jpg` (video time).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| [ours](facts/ours.md) | why our tanks die, the race, replays of the changes | done |
| [inside](facts/kills-inside.md) | 15 kills seen by the inside tank or an inside healer | done |
| [outside](facts/kills-outside.md) | 13 kills and a wipe seen from outside, first kills of 2010, the clock | done |
