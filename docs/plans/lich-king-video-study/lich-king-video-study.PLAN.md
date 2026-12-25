# The Lich King 25 heroic: how real raids beat him

The user's ask (2026-12-25): "Do the same research on heroic 25 Lich King", the same being [Lady Deathwhisper](../deathwhisper-video-study/deathwhisper-video-study.PLAN.md),
[Valithria](../valithria-video-study/valithria-video-study.PLAN.md), [Blood Prince Council](../council-video-study/council-video-study.PLAN.md) and
[Putricide](../putricide-video-study/putricide-video-study.PLAN.md). Research only: no code changes, the user picks what gets built.

**Status:** research finished 2026-12-25, all five sheets done. **Picked by the user the same day ("Agree with all recommendations"): 1 to 13 and 15 to 17.** 14 waits for a
replay, 18 until 25H reaches phase three, and the Val'kyrs keep their 1.3 until 4 is tested. Sent to the raid polish loop, which builds and tests them on the user's order there; its
plan and log hold what came of each.

**Our bots have never killed him.** 25H: best 48%, median about 65%, every pull ends in phase two. 25N reaches phase three in a quarter of the pulls, best 29%. So this study asks first
what a raid like ours needs to live, then where it wastes time and steps.

**Questions, in this order**
1. **What ends our pulls?** In each phase, the first death that starts the wipe, the rule that let it happen, and what real raids do at that moment.
2. **Where does the damage go?** What each phase takes us and takes them, for the same health and damage; which rule costs the difference; is his 15 minute berserk in reach?
3. **Where do real raids stand, who moves, what do they hit** in each phase: camps, tanks, Shamblings, spirits, Val'kyrs, Defile, Vile Spirits, Frostmourne.
4. **Which of our walks are not needed**, and which rule orders them? ("I still want to cut the unnecessary walks, I think currently bots move too much", the user on Putricide.)

Every proposal says what it does to walking, and names the user's decision it changes, if any: he is the boss with the most of them.

## Results (2026-12-25): sixteen raids' kills on video against our pulls

**The answer.** Our raid breaks when phase one's winter ends, not in phase one: in the 27 seconds round the change to phase two it loses 6 (window 217) to 10
(round 45) players, because the Raging Spirits' tanks run in with the raid and the spirits scream into it. Real raids walk their spirit in on its own line and
lose nobody. What is left then dies in phase two at the first or second wave of Val'kyrs. There we lose a wave because the three carriers fly apart: she flies
to the nearest of ten points at the edge, and our camp stands beside the one gap between them. Real raids stand in one pile, all three fly one line, and area
damage hits them all and him.

**The limit.** Even without mistakes his berserk at 15:00 is out of reach at 25H today. One raid on video (`onyp`, gear score 5.9k, no zone buff) does the
damage we do with it, and has him at 10% after 13:06. With the health our server gives him and his adds the same play takes about **19 minutes** (**Estimate**,
`lk/clock.py`; with their health it gives 13:42):

| Damage of the raid | Health in all pulls so far | Adds at their own level (from the next server build) | Adds with original health, he as now |
|---|---|---|---|
| as `onyp`, which is ours in phase one and more than ours later (233k a second against 178k in phase two) | 19.5 min | 18.5 | 17 |
| 15% more than that | 16 | 15.5 | 14.5 |
| 30% more | 14 | 13.5 | 13 |

So the proposals aim at phase three at 25H, and at kills at 25N, where he has 79.3M and a Val'kyr 1.0M.

**The adds' health changes with the next server build** (the user, 2026-12-25: "Disable the setting that increases summon level"). `DungeonScale` gave every summoned
add its summoner's level, so Val'kyrs, ghouls, Ice Spheres and Vile Spirits, level 80, had level 83 health (10.7% more) under the 1.3 for bosses and their
summons. The new option `DungeonScale.SummonsMatchSummonerLevel` is off in `configurationOverrides/DungeonScale.env`. A Val'kyr goes from 4.31M to 3.89M, a full
wave from 6.46M to 5.84M; by the replay of `ours-late` section 3 that alone frees about 1.0 a wave instead of 0.87. He, Shamblings and Raging Spirits, level 83,
stay as they are. Every figure in this study is from before.

| | Real raids | Ours, 25H |
|---|---|---|
| 31M off him in phase one | 1:43 to 2:24 | 2:24, but we need 40M: 3:19 |
| Players lost round the change to phase two | 0 in the four raids whose frames show it | 5.7 to 10.3 |
| Three Val'kyrs on one line | every wave seen | 5 of 20 |
| Let go in time, a wave | all, or a warlock who saves himself | 0.87 of 2.6 |
| Raid damage while they carry, against calm | 1.4 to 1.7 times, to the end | twice at 9 s, as calm at 18 s |
| Damage spent on siphoning Val'kyrs | 0.05 to 0.2M a wave | 1.75M |
| Raid cooldown on an Infest | every one | the first four mostly, 5 and 6 hardly |
| Defile | the target runs | everybody spreads, up to 24 yd |
| Vile Spirits | the free tank meets them alone, or loose under shields | tight stack, the soaker gets one to four of ten |

### Proposals

In order of worth within each part. "Replay" means our own pulls played again with the new rule. Yards are for each member. More on each, with code lines and
risks, in the sheet named last.

**The change to phase two**

| # | Now | Change | Why | Walking | Touches | Sheet |
|---|---|---|---|---|---|---|
| **1** | At the Quake cast the spirits' tanks run in with the raid, stand among it, then lead the spirits through it | The tank who won't hold him takes every living spirit at the cast and waits at (180, 38), 33 to 36 yd from the camp, until each has shrieked once; then it brings them beside him. A cooldown for it there | Soul Shriek hits on the raid 158 to 19 in the replay. All five raids checked send the spirit its own way | that tank +10 to 20 yd, others 0 | 324: only the arrival changes | `ours-early` 1 |
| **2** | Everybody leaves the winter places at the cast, waits at 38 yd, then runs into the last Ice Sphere | They stay 3 s longer, walk straight in, and ranged stop to shoot while a sphere is within 25 yd | with 1: Shriek hits 5, Ice Bursts 12 to 3. **Only with 1**: straight in at the cast alone nearly triples the bursts | same yards, one stop less | the 38 yd wait | `ours-early` 2 |
| **3** | The tank taunts a new spirit only once it is unrooted, a few tenths of a second after its first swing | Taunt 0.5 to 1 s before | 34 deaths in 45 pulls | 0 | none | `ours-early` 3 |

**Phase two**

| # | Now | Change | Why | Walking | Touches | Sheet |
|---|---|---|---|---|---|---|
| **4** | Camp at (180, 5): two thirds of the grabs split between bearings 125 and 241 | Camp about 10 yd out at bearing 250 for the grab (lane tunes 8 to 12), him beside it with the raid at his back as now, the pile as tight as it goes from 2 s before the summon; area spells into the pile while the carriers are within 8 yd of each other, single target ones on the called one | One line in 32% of grabs now, 100% from there with a pile of 4 yd, 83% with 6, 46% with 8 (my own model agrees with the sheet's). Our own waves: one line 1.0 freed and 0.8 lost, three lines 0.7 and 1.8. She flies 38 yd instead of 44 to the edge, so without the area spells it gains only 8% | camp 6 yd nearer the winter's places | 416 stays | `kills-phase2` 1, 2 |
| **5** | All but tanks run apart 3 s before each Defile, up to 24 yd | Only the target runs; who stands within 13 yd of the puddle steps off | Replay: 0.4 to 0.8 others caught against 0.65 now. +8% raid damage (**Estimate**), and healers stand as the second Infest lands | **-33 to -45 yd a Defile** | **86, 146, 173** | `ours-late` 1 |
| **6** | Ranged shoot every siphoning Val'kyr before him | Him first; a siphoner only while more than 6 are up or it is under 10% | they take 39k a second of our damage, he gets 40k; all together they do 4% of what hurts the raid | 0 | none | `ours-late` 5 |
| **7** | Ranged and healers walk after him while she carries; healers skip carried players | They stand; a ranged walks only once the called Val'kyr is past 38 yd. Carried players get heals and shields | healers cast through the Infest that lands in every carry; 42 of 184 carried players died of it in her arms | **-33 to -44 yd a wave** | 416 (follow him) | `ours-late` 4, 6 |
| **8** | One raid cooldown an Infest in turn, so 5 and 6 go without; shields start 8 s ahead | A plan made at the Quake: one for each, Hymn and Tranquility for those in a carry (2, 4, 6, 8). The discipline priest shields from 5 s after an Infest to the next. For 4 s after a hit only one healer looks after the tanks | Infests in a carry kill 1.3 to 1.8 players, the others 0.5. Real raids: a cooldown on each, 60 to 100% shielded before it (ours 30 to 45%) | 0 | 227, 413, 424 | `ours-late` 2, 7; `kills-phase2` 3 |
| **9** | After a Soul Reaper his doubled swings are met with the smallest button that covers the next hit | For those 5 s a strong one: the tank's own, else Pain Suppression or Guardian Spirit, Hand of Sacrifice last | holder dead in 9 of 29 with a small button, 0 of 10 with his own strong one | 0 | 414, and 174 and 190, which saved for the Reaper's hit instead of the 5 s after it | `ours-late` 3 |

**Phase one**

| # | Now | Change | Why | Walking | Touches | Sheet |
|---|---|---|---|---|---|---|
| **10** | The free tank's spot creeps with its Shamblings, up to 19 yd from its place on the ring | Never more than 5 yd from it | all three phase one wipes of round 45: no healer in reach for 3 to 12 s | less for it | 309, 386, in their spirit | `ours-early` 4 |
| **11** | One new trap moves all three lines (him, camp, Shamblings) | Only the place the trap fouls moves, to the nearest clear spot | half of the ranged and healer yards changed nothing; up to 10 s of raid damage | **camp 142 to 65 yd, him 138 to 21** | **386, 402** | `ours-early` 6 |
| **12** | Every dealer stops at 90% of his tank's threat | Lady Deathwhisper's rules (431): ranged stop at 100%, Soulshatter, Feign Death and Vanish, then Hand of Salvation; a warrior holds him if there is one | 70% comes 11 to 15 s sooner. Before the fourth Shambling (3:17) no pull carried one into phase two (0 of 32), after it 12 of 15 did, and one costs 11 to 16 deaths | 0 | **402** ("the 90% threat brake stays") | `ours-early` 5 |
| **13** | Fan of Knives, Swipe, Flamestrike, Shadowfury and Explosive Trap into the ghouls | Single target on him | 4 to 5 s sooner, 2.9M less on ghouls (**Estimate**) | 0 | extends 349 | `ours-early` 7 |
| **14** | A plague goes straight onto a Shambling; a carrier over 30 yd away walks off and is cured alone | The free tank taunts one to three ghouls under 28% to its Shambling as a plague lands, each dies to it and adds a stack; far carriers run to the pile | first Shambling dead after 65 to 75 s there, 123 s here. No replay yet | 0 | **372, 386**, 308 | `kills-phase1` 3; `ours-early` 8 |
| **15** | Melee walk round him to stand behind him | Only when they stand in his front | 67% of those steps changed nothing | up to -350 yd a pull over all melee (**Estimate**) | none | `ours-early` 9 |

**After 40% (25N gets there; 25H has not)**

| # | Now | Change | Why | Walking | Touches | Sheet |
|---|---|---|---|---|---|---|
| **16** | The second winter's places are always north; from 43% a Defile target runs outward | The three groups on the side where he is held at 40%, or away from a puddle; from 43% the target runs inward | 4 of 16 winters at 25N died to a puddle beside the places. Nine of ten raids stay where they pushed him | less | 232, 410 | `kills-phase3` 3, 4 |
| **17** | An immune dealer waits 10 yd ahead of the stack and takes Vile Spirits within 8 yd; the tanks swap at every Soul Reaper | The free tank stands 20 to 25 yd ahead and walks to each landing spirit, with a 12 s button and a healer or two; the other tank keeps him for that Reaper with a strong save; shields on all from the cast. Without a soaker: 6 yd apart | one burst took 9 to 10 of a tight stack three times at 25N. Seven raids do this | that tank about 40 yd a wave | none | `kills-phase3` 1, 2, 5 |
| **18** | Second Bloodlust once every Vile Spirit is dead | At the second return from Frostmourne; one raid cooldown 2 s after each return, one as the spirits land | six of ten raids; only worth it once 25H gets there | 0 | none | `kills-phase3` 6, 7 |

**Picked:** 1 to 13 and 15 to 17. So 5 replaces 86, 146 and 173, 11 changes the ring walk of 386 and 402 (the three lines no longer step together), 12 replaces the
90% threat stop of 402 with 431's rules. 14 only after a replay: it could bring back what 372 ran into. 18 when 25H reaches phase three.

**Order for the builds.** 1 to 3 with 10 first: they decide how many enter phase two, and one living member more is worth 226k damage on a wave. Then 4 to 7 in
one build (they all keep the raid in one place, and 8 only works on such a raid), then 8 and 9, then 11 to 13 and 15, then 16 and 17.

**Judge, and way back** (30 pulls a size on a server without freezes, against window 217):

| # | Good when | Back out when |
|---|---|---|
| 1 to 3 | under 3 deaths from 7 s before to 20 s after phase two starts (5.7); under 3 Shriek hits on non-tanks there | the spirits' tank dies there in more than 1 of 5 pulls |
| 4 | one line in 70% of full waves (13 to 25%); 1.3 freed a wave (0.52 in window 217, 0.87 with 416, about 1.0 with the lower health) | fewer freed than now |
| 5 | walks down, damage up; others hit as it lands no more than now (0.6 a Defile) | more than 1.0 others hit as it lands, or a wipe by a puddle in the camp in 2 of 30 |
| 6 | 60k a second on him (40k) | Infest deaths rise with more than 6 siphoners up |
| 7, 8 | Infests 2, 4, 6 kill as few as 3 and 5 | more tanks dead a minute than now |
| 9 | no holder dead in those 5 s with a strong save | no strong save left for 1 in 3 windows |
| 11 | camp under 80 yd a pull | more phase one deaths to Shockwave than in window 217 |

### Checked on window 217

The replays and counts of round 45 once more on the 29 clean 25H pulls of window 217 (round 42, `9bf26f496`, before 414 and 416):

| # | Round 45 | Window 217 | So |
|---|---|---|---|
| 1 | Shriek hits on the raid 158 to 19 | 168 to 30 | holds |
| 2 | bursts 12 to 3, slow setting 21 to 13 | 38 to 4, slow setting 48 to 27 | holds. A tank that leaves 3.8 s after the cast is still past 46 yd at the shatter: it must leave at the cast |
| 4 | one line in 5 of 20 full waves | 6 of 48; each yard between carriers costs 14k damage on them (17k) | the split is worse than thought. Freed a wave: one line 0.50, two 0.64, three 0.12, so without the area spells only "never three" pays |
| 5 | 0.4 to 0.8 others caught without the spread, 0.65 with it | 0.3 to 1.3 without, 0.57 with it | less sure: 1.3 when the target runs as far as today, 0.3 when it runs 12 yd. They need 1 to 6 yd and have 3 s |
| 8 | Infests in a carry kill 1.3 to 1.8, the others 0.5 | numbers 2, 4, 6, 8: 2.3, 1.1, 1.8, 3.4; numbers 1, 3, 5, 7: 0.1, 0.3, 0.6, 0.3 | holds, stronger |
| 11 | camp 142 to 65 yd, him 138 to 21, Shamblings 97 to 20 | 140 to 62, 142 to 24, 97 to 22 | holds |
| 12 | 70% 11 to 15 s sooner | 6 to 8 s | smaller where 70% already comes at 3:03: build it after 11 |

Not repeated there: 3, 6, 7, 9, 10, 13, 15. The logs of 217 already back 3 (`ours-early` section 5).

### Left out

- **Spirits at one end of the raid in the winter** (9 of 10 raids): our gaps between the groups work in the winter itself (0.5 to 1.1 Shriek hits a pull), and 1
  fixes the only moment they don't. It would change 410 and put a tank 44 yd from its healer.
- **4 yd between neighbours in the winter:** 8% of its damage, but it closes the gaps that 410 keeps.
- **All dealers on the spirit while the third Shambling is left:** plausible, needs a replay first, touches 402.
- **A grabbed warlock teleporting back** and his Val'kyr skipped: worth 2.15M of 6.46M in every third wave, but a falling bot must be allowed to act and the
  circle must lie near the flight line. After 4, when the line is known.
- Five warlocks, three holy paladins, four healers: roster. More stuns on Val'kyrs: ours are slowed 90 to 94% of a carry already.

### Not settled

- How much an area spell lands on three carriers in one line here: about 16k a cast second against 8.7k (**Estimate**). Only a test window can show it.
- How many Vile Spirits one tank bot catches, and whether he lives.
- All videos are kills; how often those raids wipe is unknown.

**Replays kept:** `D:/OBSRecordings/lich-king-study/replay/` (its `README.md` names each script).

## First look (2026-12-25)

Counted by what dealers aimed at. By what the damage landed on, phase one's shares are him 67%, ghouls 28%, Shamblings 5% (`ours-early` section 2).

19 pulls at 25H and 10 at 25N without a server freeze, build of round 45 (`7a4835dc6`, `0cbe79887`; the predicted heals on in some, off in others). Freezes of 2 s and more spoiled
the rest of the day's 188 pulls and add deaths in phase one, so the clean window 217 (round 42) is the reference for deaths.

| | Phase one | First winter | Phase two | Second winter (25N) | Phase three (25N) |
|---|---|---|---|---|---|
| Length, median | 3:14 (25N 2:17) | 1:13 | 0:59, all wipe there (25N 4:30 when finished) | 1:11 | 1:43, all wipe |
| Raid damage a second | 293k (25N 227k) | 196k | 116k (25N 101k) | 63k | 67k |
| Share of it on him | 85% | 2% | 11% (25N 44%) | 8% | 42% |
| Rest goes to | Shamblings 5, ghouls 5 | spirits 52, Shamblings 21, ghouls 11, spheres 9 | Val'kyrs 63 (48), spirits 13 | spirits 78, spheres 10 | spirits 46, Vile Spirits 5 |
| Deaths a pull | 5.9 (window 217: 0.3) | 5.3 (3.0) | 23.6 | 5.8 | 27 |
| Killers | Shambling melee and Shockwave | Soul Shriek, spirit melee | Infest 109, Soul Shriek 82, his melee 69, spirit melee 49 | Defile 18 of 23 | Spirit Burst 24, Soul Shriek 20, his melee 20 |

Walking over all 88 pulls without a freeze past 3 s, yards a minute alive: phase one melee 119, ranged 57, healers 57, tanks 90; first winter melee 95, others about 40; phase two
melee 177, tanks 166, ranged 136, healers 118. Ordered by: phase one `icc lich king stand` 86 to 95% for all but melee (`reach melee` 49%, stand 26%, `set behind` 13%); phase two
`icc lich king stack` 59 to 88%, `icc lich king defile` 5 to 19%, `reach melee` 18% for melee.

- **Phase two is where the damage disappears.** Three Val'kyrs come every 46 s and take two thirds of it at 25H. He lost 5% in the median 180 s of window 217.
- His health is 134.1M here (1.3 times the original 103.2M), a Shambling 7.8M, a Raging Spirit and a Val'kyr as in the boss doc. With the 30% zone buff at 25H this is close to a raid
  with no buff on another server: compare lengths by damage on him, not by time.

## What we have

- Our strategy: [boss doc](../../raids/icecrown-citadel/the-lich-king.md) (mechanics, layout, duties with the reason of each, known gaps, what a trace answers), round log
  [polish](../icc-test-runs/polish/the-lich-king.md) (State, Fight model, Open failures, Ideas tried and rejected, User answers in force) and its `history/`, measured timers
  [facts](../icc-test-runs/facts/the-lich-king.md), user decisions in [the loop's plan](../icc-test-runs/icc-test-runs.PLAN.md) (grep `Lich King`), code `src/Ai/Raid/ICC/LichKing/`.
- An earlier study of two kills, [2026-12-19](../icc-test-runs/facts/the-lich-king-video.md): its three questions became decisions 322 to 324. Don't redo it, build on it.
- Guides already read: `build-icc-wt/_guides/text/the-lich-king.*.md` (the `video` one holds the animated guide, a guild's assignment sheet, and what differs "On our server").
- Our overhead recording: `D:/OBSRecordings/raid-pov/the-lich-king-25h-20261225-1201-overhead/pull1.mp4` (wipe at 70% in 6:15), and `…-20261224-2337-overhead`.
- Next to come in the raid polish loop: "the Lich King (Infest under predictive healing, then phase one)".

## The room

Polar `(θ, r)` from C (503.63, -2124.66, 840.857), θ from +x (north) toward +y (west), yards. He is pulled at (465.07, -2123.47), the foot of the throne stairs, so at about (178, 39).
The platform reaches 66 to 74 yd until the first winter ends, then 46 to 50. Our places are in the boss doc's Layout table.

## The moments the sheets cover

For each: **where** tanks, melee, ranged and healers are (how sure), **who moves**, how far and why, **times**, **what each group hits**, **who dies of what**.

| Part | Moments |
|---|---|
| Phase one | the pull and who holds him; where the raid, he and the adds stand, and how that shifts as Shadow Traps land; how often and how far the raid moves; Shamblings: who holds them, faced where, what kills them, Enrage; plague: where carriers go, who dispels, stacks; Infest: how many are hurt how long; his health a second; Shamblings alive at 70% |
| First winter | groups and their distances; where spirits are held and faced; when each dies, how many are alive at the Quake; leftover Shamblings; spheres; Pain and Suffering; who dies |
| Phase two | who carries what over from the winter; the stack's place; Infest and what the raid does before and after it; Soul Reaper and who takes his hits with which cooldown; Defile: who runs where, how far the others spread, how fast they are back; Val'kyrs: where the raid stacks for the grab, which way they fly, stuns and slows in order, who hits which one, seconds until each lets go, how many freed, whether he is moved, what happens to the heroic siphoners; damage on him between waves; pushing 40% |
| Second winter | where they wait for it, spirits, what is left at its end |
| Phase three | where he is held; Vile Spirits: who does what; Harvest Soul or Frostmourne: how they live through the room; Defile after the return; Soul Reaper; spirits left over; Bloodlust; the last 10% |
| All | length of each phase, damage on him a second, healers and tanks brought, the recording player's own walking (share of time moving, yards a minute) |

## Rules for every sheet

- Evidence first: a frame name or a trace name with its time next to each claim. Mark **Inference** (not shown directly) and **Estimate** (read off a camera or derived). Say what a
  video can't show.
- **Compare like with like.** Note each video's server, zone buff, raid setup (healers, tanks) and his health. Ours: 25H with the 30% buff, 2 tanks, 5 healers, item level about 265.
- Judge a tactic by what it does to the fight, not by the guild's fame. One that relies on server behaviour we don't have is worthless to us: check it against the boss doc's Mechanics,
  the facts sheet and "On our server".
- What the user tends to turn down: gains depending on gear, changes that make players move more, tactics too fine to script, roster changes, time wasted before the pull. No cheats
  (decision 405). A tactic the polish log lists as tried and rejected needs a reason why it would go differently now.
- Write for the next session: short, tables where they carry data, a TLDR of at most six points first. Lines up to 160 characters, no em or en dashes.
- Read-only everywhere but your own sheet, frames and scratch folder. No git writes, no Docker writes, nothing in other worktrees, no code changes.
- **Only the lead downloads videos.** If one would settle something, name it in your report. Never open wowhead, noobtoboss, Icy Veins or wiki sites.
- **Never read `env/dist/logs/botobs/` directly**: test raids fight back to back, and reading there stalls them. Work from the parsed copies (Files). **One heavy process at a time an
  agent, at below-normal priority, ffmpeg with `-threads 2`**: a study once took the processor from the test server and voided its pulls. Keep 4 GB of memory free.
- A script that measures something should finish in about a minute; split longer ones into independent parts, run one after the other. Multi-line scripts go in files
  (`python -I <file>`), never inline.

## Files

- Scratch: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/lk/`. Walk judges and replays of the earlier studies to adapt: `../vd-walks/`, `../bpc-walks/`, `../ldw-p2/`.
- **Our pulls**, parsed into `lk/pk/*.pkl` by `lk/extract.py`, one line of facts each in `lk/facts.tsv` (name, build, difficulty 3 = 25H and 1 = 25N, snapshots, longest gap in ms,
  length, his lowest health, his full health, phases reached, end). A pull is clean when its longest gap is 2000 or less; `gaps` in the cache holds every gap over 1 s with its time.
  - Round 45, today's code: 19 clean at 25H, 10 at 25N (build stamps `1798188773000`, `1798185021000`), and 119 with freezes (use only stretches away from a gap).
  - Round 42, window 217, `9bf26f496` (build stamp `1798130635000`): 29 clean at 25H and 30 at 25N. What came after it: 414 and 416 (phase two), 423, 424.
- Fields: snapshots about every 250 ms as `P[k,i]` = x y z o hp mana moving gen casting dealt per bot (`dealt` is cumulative), `T` targets, `mobs[kind][guid]` rows t x y z o hp mana target
  moving gen casting dealt (kinds `lk ghoul shambling spirit sphere valkyr vile wicked trap defile warden terenas fm`), moves with the ordering action, casts, dmg, heal, auras, notes
  (`lk.*`, meanings in the boss doc's "What a trace answers"), deaths. First look: `lk/first.py`, `lk/show2.py`.
- Python with numpy: `A:/Whisper/venv/Scripts/python.exe -I <file>`. Reader `tools/botobs/bosses/the_lich_king.py`, format in `docs/systems/observability.md`.
- Videos: `D:/OBSRecordings/lich-king-study/<id>/<id>.mp4`, ids under Sheets. Already on disk from the earlier study: `build-icc-wt/_guides/video-raw/lk-kill-T-DvQn1b65E`,
  `lk-kill-zephyr-rl`, `lk-guide-hk1zwGAl0-4`. `lk/th/<id>.txt` holds the path of each transcript in `A:/Whisper/transcripts/`, `lk/meta/<id>.json` each video's description.
- `ffmpeg`: `A:/Whisper/ffmpeg/bin/ffmpeg.exe`.
- Frames: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-icc-wt/_guides/img/video/the-lich-king-study/<name>-MMSS.jpg` (video time).

## Sheets

| Sheet | Holds | State |
|---|---|---|
| `facts/ours-early.md` | our phase one, first winter and the first 20 s of phase two: what kills, time, damage, walks, the rule behind each, replays | done |
| `facts/ours-late.md` | our phase two, second winter, phase three and Frostmourne: the same | done |
| `facts/kills-phase1.md` | real raids in phase one and the first winter | done |
| `facts/kills-phase2.md` | real raids in phase two | done |
| `facts/kills-phase3.md` | real raids in the second winter, phase three and Frostmourne | done |

### Videos

The short name goes in front of each frame's file name and into the sheets.

| Short: id | What | View |
|---|---|---|
| `onym`: `Lz0DIO2in70`, `onyp`: `6ugKIg-4fHs` | Warmane Onyxia, September 2026, realm first in week one at gear score 5.9k, **no zone buff**, no wipe; four bosses, he comes last (about 25:55 in `onyp`) | fire mage, holy paladin |
| `aft`: `phus9Bc3Yag`, `inv`: `V17LsT72S7U`, `imp`: `_9iKKkSc-w0` | Warmane Icecrown, no buff: Afterlight; Invisus (2 tanks, 5 healers); Impera | holy priest and protection warrior; bear, balance, holy priest, holy paladin; holy paladin |
| `ill`: `V3aKb7HJSGw`, `tra`: `_2py9uEu-jQ`, `for`: `gsF9T0bTiWc`, `lor`: `I5IVjJDxzpk`, `pas`: `zU5Pi23ME-o` | Warmane Lordaeron, no buff: Illusion's fastest (2 tanks, 3 healers); Transcendence; Forgotten Brothers; a third kill with raid leader voice; Passionne | mixed; bear, retribution, hunter; demonology warlock; restoration shaman; enhancement shaman |
| `hota`: `QitKZb7bp2Y` | gamer-district, no buff, a guild's 200th kill | protection warrior |
| `pal`: `CUAzk70-ozk`, `dk`: `yEdNomSEMKo`, `off`: `DeIDy6I6PDQ`, `hun`: `HSZ64u8Gtm0`, `dis`: `ycWPJ8Y-RIk` | Warmane Icecrown with the buff | protection paladin, blood death knight, off-tank paladin, marksman hunter, discipline priest who leads the raid |
| `cow`: `-xz44j5xhgk`, `big`: `U9dBEAd6XQk`, `lim`: `j6m9Q40oZe4`, `foj`: `TY7bZY3yA70`, `rog`: `ODAjb-bSOYQ` | Classic 2023 to 2024: adds in phase one, then him; his tank; a server first; Fojji leading an inexperienced raid; no buff | protection paladin, protection warrior, protection paladin, fire mage, combat rogue |
| `tak`: `FC7C_s2tlWQ`, `cm`: `06XnAnqB8a0` | TakenoteTV's guide (27 min); a commented kill | guide, restoration shaman |
| `jd`, `zr1`, `zr2`, `ag` | on disk since 2026-12-19: Joardee's kill, Zephyr's two parts (2010), the animated guide | healer; holy paladin, then balance druid; guide |
