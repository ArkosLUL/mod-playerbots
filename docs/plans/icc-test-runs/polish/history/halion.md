# Polish history: Halion

Older rounds of [the polish log](../halion.md), oldest first.

## Round 1 (build `0cbe79887`, first pulls; judged on `3d49bc45e` in round 2)

**Read.** The first pulls ever, 25N on `0cbe79887`: `724_247` (A), `724_248` (B), `724_253` (C); `724_1`, `724_4`, `724_6`
froze for 10 s and served only to count examples. Window report w219, reader sections `--summary`, `--cutter`,
`--carriers`, `--covers`, `--realms`, `--tanks`, the new `--cones`.

**Deaths.** Cleave 100, his swings 44, Dark Breath 22, Dusk Shroud 12, Consumption patches 4, a beam 1, Flame Breath 1.
A (31): Cleave at 0:10, twilight tank 1:22, Cleave killed 6 at 2:26, the inside gone by 4:28, the outside lived to 8:10.
B (33): Cleave at 0:09, twilight tank 3:30, breath killed 9 at 3:35, the outside lived to 8:56. C (31): Cleave killed 5 at
0:28 and 6 at 2:06 and 2:16, twilight tank 3:22, five more under the loose dragon by 3:32, over at 4:03.

**Causes and fixes**

1. *The clump moves for the next volley up to 16 s before the twilight tank does.* It is placed for where he will stand
   when the beams start, but he stayed where the last volley had left him until 4 s before the next. Meanwhile it stood
   14-52° off the dragon's mouth, 90° planned. Over the six traces 26 twilight Cleaves hit others between volleys with a
   tank on him, 59 deaths; in 25 he still had 30° or more to walk. The dragon himself had hardly turned: under 25° in the
   6 s before in all but two. Now the tank goes there right after a volley, the nearer way (`TankWaitBearing`), and the
   clump is placed for that. In simulation members spent up to 6.7 s in the Cleave with the old timing, none with the
   new.
2. *The dragon off home.* The pull from 35 yd east left Halion moving for 11, 11 and 22 s while the ball followed him: Cleaves
   at 0:09, 0:10 and 0:28. Inside, the same pull-back dragged Twilight Halion up to 39 yd away (A, 1:24-1:57). The old
   rule sent the tank 20 yd past home from 3 yd off, just far enough for the dragon to run after him. Now one lead with
   a stop as he passes home (`SteerHome`, `HalionHoming.cpp`, node `rs halion halt`), ball and clump placed for home
   meanwhile. In simulation at rest within 4 yd after 4.8-7.2 s from the pull's 35 yd. A lead moves the ball to the
   other flank only while no meteor falls, or it would undo the dodge.
3. *No external at the entry.* The portal opens and the tank is in 0.4 s later (A 1:19.2, 1:19.6), the external
   was only allowed in between. Now 2 s before 75%, HoTs 6 s, his healers 1 s after him.
4. *Carriers.* A held it 24.8 and 30 s, B 22.2 s: hunters, who can't cure themselves, on a slot out of every
   dispeller's reach after the ball had changed flank. Blasts caught hunters in all three. Slots now keep 13 yd from
   everybody outside, lie within 36 yd of the ball for them, and follow the ball.
5. *Heroism.* A cast inside at 3:16.8, two seconds before those going out had left, the outside shaman among them.

**Reader.** `--cones` and `--guide` new. A job written again as it ended counted as a second job, so `--covers` reported
12 of 38 raid covers as never cast; all were cast in the three valid pulls. The dead no longer count as missing a realm.

**Next window must show** (25N): `--guide` with cones, entry and carriers passing; the dragon settled by 0:13 after one
lead (`--cones`, `hal.lead`); beams still hitting nobody; Heroism in both realms where two shamans live.

**Numbers changed, and when to go back**

| Number | Back to the old value if |
|---|---|
| Off home before a lead: 3 yd to 5 outside, 4 inside | beams hit the clump, or a dragon rests over 5 yd off for long |
| Waiting place from the end of a volley, was 4 s before | beams hit the tank, or Cleaves on others with a tank on him stay above 2 a pull (7, 4, 5 now) |
| Lead spot 20 yd past home to 8-19 | more than 2 leads a pull, or not settled by 0:13 |
| Healers 1 s after the tank, was 2 | a healer pulls the dragon at the entry |
| HoTs 6 s, external 2 s before 75%, was at the portal | the external has run out when he enters |
| Slots 13 yd from others, 36 yd from the ball | a carrier holds it over 12.5 s |

## Round 2 (build `3d49bc45e`; judged on `5f85eeacb` in round 3)

**Read.** Build `3d49bc45e`. 25H: `724_126_…7829` and `…8381` (A), `724_125_…7814` and `724_195_…8850` (B),
`724_129_…7820` (C); stopped, read for examples only: `724_194_…8827` (C), `724_195_…9398` (B). 25N: 13 pulls. New
reader section `--falls`.

**Verdict on round 1.** Works, table above; no back-out met. `beams` fails its check more often than before, but 11 of
the 14 hits came within 2.5 s of a Killing Spree, none from the tank's new waiting place.

**Causes and fixes**

1. *The first twilight tank* died with a breath 0.7-5.3 s before in 6 of 7. In 5 of 7 nothing was left to press, his
   own or an external. So part of it is supply (question 1), but two causes were bugs or late numbers:
   - Paladin tanks pressed Avenging Wrath in the first 9 s and again later, and it locks Divine Protection for 30 s. The
     tank dead at 0:02.5 and the outside tank dead at 4:40 both had it locked. Blocked for tanks now.
   - His own buttons came at 40%, but one hit takes 45-55% of him. On 25H now at 65% and at every breath, externals
     on top at 45%; in phase one only for the first 10 s, or they would be gone at the entry. 10H keeps 40%: nobody has
     measured his hits there, and the estimate is a quarter of 25H's.
2. *432 c.* The dragon stayed on players in the clump for 0.2-4 s, or 9-12.5 s when the next tank had to come in from
   outside. New step `rs halion lure`, planned before every other walk, a carrier's and a portal's too.
3. *Walking.* The beams' speed was measured each second and carried up to 16 s ahead, so the place for the next volley
   moved back and forth: 60-120° of turns for nothing between two volleys (each valid heroic pull's median). And the
   tank walked on in the gap's middle to the end of a volley, then 25° back. Now a constant speed, and tank and clump
   step only as far as the volley's end asks. On the orbs' real path a heroic bot walks 21.6 yd a volley instead of
   34.4, between volleys 0.05 s instead of 1.3; smallest distance to a beam 2.94 yd (2.86 before). With the dragon 4 yd
   off home it is 2.74 (2.82).
4. *Survivor.* A holy paladin left outside in phase two kept three pulls open to 14-15 min: the core ends the pull only
   when nobody lives in either realm. When nobody alive belongs inside, those left now go in. That Halion then resets on
   the survivor's death is read from the code, not seen yet.
5. *Killing Spree* held inside from 6 s before a volley to its end.
6. *Patches.* In A (`…8381`) a carrier died near the ball at 2:49. His patch was still there when the raid went in at
   3:44, and the walk to the clump led straight through it, 7k a second. Walks inside now go round (`AroundFires`),
   except from 6 s before a volley, when the beams come first.

`rs halion cross` is left as it is: 91% of it (25H) was needed once the reader knew a meteor's 13 yd impact, which it
does now (`walk_areas`). Heroic walking outside is the dodge of meteors, one of them every 40 s.

**Reader.** `--falls`, wasted turns in `--cutter`, `walk_areas`. `--guide`: a pet with the dragon is no loose dragon, a
lone shaman's Heroism from 53% is not early.

**Next pulls must show, and when to go back**

| Change | Must show | Back if |
|---|---|---|
| Tank buttons on 25H (`LOW_HARD_PCT`, `DESPERATE_HARD_PCT`, `OPENING_MS`) | first tank inside lives past 4:00 in 3 of 5; none dead before 0:30 | the external at the entry is missing in more pulls than now (3 of 5), he dies before 3:00 in 2 of 5, or the outside tank dies to an Inferno with every cooldown used in 2 of 5 |
| Lure | at most 2 cone deaths a pull in `--falls` (0-13 now), `lured` for a bot in every fall that lasts over 1 s | cone deaths stay above 5 a pull, or a dragon rests over 6 yd off home after a lure |
| Constant beam speed, short steps | wasted turns between volleys 20° or less (60-120 now), `rs halion stand` inside down by a third | beams hit the clump or a tank outside a Killing Spree in more than 1 volley in 10 |
| No Killing Spree at volleys | no rogue hit by a beam in it | rogues lose over 3% damage at 25N |
| Round the patches | nobody in `--carriers` for more than 2 ticks in a patch on his way in | beams hit a bot still on its way to the clump in 1 volley of 10 |
| Avenging Wrath off for tanks | Divine Protection in `--falls` never left | the outside tank loses the dragon to a damage dealer in 2 pulls of 10 |
| Survivor | raid reset within 1 min of the last death inside | the pull still runs over 2 min after it, or someone alive outside goes in while anyone inside lives |
| 25N | 8 of 10 clean per design still | a design below that |

## Round 3 (build `5f85eeacb`; judged on its own pulls, once they are in, in the log)

**Read.** Build `5f85eeacb`. 25H: 22 valid pulls, `rsh1` to `rsh22` (A 8, B 7, C 7), named by pool below. 25N: 23 pulls,
scoreboard only. New reader section `--opening`.

**Verdict on round 2** (A, B, C). First tank inside past 4:00 in 4 of 8, 5 of 6, 4 of 5: met in B and C. Dead before
3:00 in 3 of 19, before 0:30 one (`rsh2`): no back-out. Lure: median 4.5, 5 and 5 cone deaths a pull against a goal of
2, but the shout made most of them; a dragon rested over 6 yd off home after a lure in 4 pulls, which meets the back-out by
its letter. It stays, because standing still costs more (432 c) and the pet that drags him before the entry is part of
it. The rest is in the table above.

**Causes and fixes**

1. *Area shout.* Since `decaf4036` the Ember tank casts Challenging Shout or Roar on the first wave, at 0:35-0:48 in
   22 of 22. The core adds the target's reach (18) to its 10 yd, so from the ball it always hits Halion. 11 cones with
   Halion on the shouter killed 86, 25 cones with him on another killed nobody. Now never within 30 yd of him.
2. *Alone inside.* In `rsh1`, `rsh6`, `rsh7` and `rsh22` adds held the tank until 13-16 s after 75%. The volley came at
   21 s, healers and raid could only come out 15-17 s after him, and he was dead 7-13 s after going in. The plan
   believed the clock started with him. Now he goes only when everybody fits before the volley, else after it.
   A human tank who goes in earlier is followed without that wait.
3. *External at the door.* Dealt, then dropped 0.1-0.4 s later because he had stepped through (`rsh9`, `rsh12`,
   `rsh22`). He waits for it, 1.5 s at most.
4. *Into the mouth at the portal.* `rsh19`: a pet had dragged the dragon 10-17 yd, the raid came out beside the led tank
   and a breath killed 9. `rsh15`: a Cleave killed 4 the same way. Healers and raid now wait for a breath to end,
   the raid also for the lead.
5. *Shield Wall never pressed.* A running Last Stand counted as cover, so protection warriors died with Shield Wall
   ready in `rsh1`, `rsh2`, `rsh7`, `rsh19` and `rsh22`. On 25H a button that only adds health no longer counts.
6. *Opening.* Behind a protection warrior the paladin's resistance aura and the first heals turned Halion on a healer in
   the first second in 5 of 7; a priest died at 0:01 in `rsh2` and `rsh17`. And melee ran through his mouth during the
   first lead: a Cleave at 0:05 killed 6 (`rsh17`) and 1 (`rsh14`). Both wait now, melee standing 9 s at most.
7. *Patches at the exits.* `rsh10`: a patch 8 yd from the west exit killed 6 at 4:04, `rsh5` lost 4. Slots keep 12 yd off
   them where the beams allow, portal walks go round patches.
8. *Killing Spree* held until 10 s after a volley starts, 9 s let one hit through (`rsh13`).

The waits in 2, 4 and 6 hold bots still where they stand; the only new walking is the detour round a patch.

**Reader.** Beam hits up to 0.5 s after a volley now count for it.

**Next pulls must show, and when to go back**

| Change | Must show | Back if |
|---|---|---|
| Area taunt | no "turned on him" in `--opening`; no cone deaths 0:30-1:00 (95 now) | Embers kill 3 or more a pull in phase one in 3 of 10 |
| All or nobody | first healer inside at most 5 s after the tank in every entry; tank dead within 15 s of it in at most 1 of 10 (6 of 19 now) | the raid enters over 35 s after 75%, or healthy pulls reach 50% after 4:30 |
| External at the door | missing in at most 2 of 10 (8 of 19 now) | he waits at the portal and still goes without in 3 of 10 |
| Raid waits for breath and lead | no breath or Cleave deaths in the 5 s after the raid enters | he dies in those 4.5 s in 2 of 10 |
| Shield Wall over Last Stand | never left in `--falls` | tanks without a button before 3:30 in more pulls than now |
| Opening | nobody but a tank has Halion over 0.5 s in the first 9 s, no Cleave on others there | the tank dies before 0:15 in 2 of 10, or the 25N kill takes over 5 s longer |
| Slots off the exits | no patch deaths at an exit | a carrier holds it over 12.5 s or is hit by a beam |
| 25N | 8 of 10 clean per design still | a design below that |

## Round 4 (judged on `79cf53b7c` in round 5, with round 3's values beside it)

**Read.** The plan `plans/halion-r4-build.md` and the study behind it. Round 3's pulls (window 227) were not in when this
was built, so **round 3 is not judged and its values are missing below**; the figures are those of `5f85eeacb`. Get round
3's before judging this one: `python tools/botobs/bosses/halion.py --ahead --window <window 227's 25H reports>`.

**Changes** (reasons in the study, how each works in `docs/raids/ruby-sanctum/halion.md`)

1. *Beacon and Earth Shield* went to the main tank or by distance, and the realms share their coordinates: Earth Shield
   never sat on the tank inside, Beacon 27% of phase two. Halion's own row now picks the tank of the caster's realm.
   Sacred Shield too, without pulling it off the tank about to go in: in `724_17_halion_1798216473` it changed tanks
   every second for 6 s there.
2. *The paladin goes in, Discipline stays out* for phase two. He follows the tank after the adds, 20 s after 75% at the
   latest. The outside tank presses his button 2 s before 50%, one that cuts hits first.
3. *Predictive healing*, heroic from 75% on, one prediction a realm. The Cleave's time comes from a new cast script. A
   death no heal stops presses his button, then an external of his realm.
4. *Rest angle* 30 to 47°. That alone didn't hold in simulation, so his wait window (30-62°, goal 58°), the flank (90 to
   97°) and the melee columns (4° apart, was 6) moved with it. Melee time in front: 57 to about 10-19% under two beams, 33 to
   about the same under one. His walk stays 17 yd a cycle, 1-2 of them now between volleys. Nearest beam to the clump as
   before, to the tank 6.0 yd instead of 7.0. Worst angle to the tail 138° (was 137), Tail Lash starts at 139°.
5. *Demoralizing Shout* had no trigger and was the last default action. Now it is kept up on any boss, above Shield Slam,
   Revenge and Devastate. Anub'arak holds the class shout, whose threat pulls loose burrowers; his own node stays.

The new walking is only the tank's 1-2 yd between volleys, so that the clump doesn't start in the mouth. The five don't
work against each other. 1 rests on 2: without the paladin inside there is no Beacon there.

**Reader.** `--ahead` prints every figure below, `--ahead --window` sums them over a window.

**Next pulls must show, and when to go back** (25H, 20 or more valid pulls)

| Change | Figure | `5f85eeacb`, 31 pulls past 75% | Must show | Back if |
|---|---|---|---|---|
| Predictive healing | his next big hit finds the tank inside under 80%, phase 2 and 3 | 25%, 20% | 10% | deaths by anything but a mouth 2 a pull over round 3's (2.6 here) |
| | first tank inside dead before 50% | 12 of 30 pulls | 1 in 10 | |
| | a tank dead within 4 s from 60% or more | 12 deaths in 10 pulls | falls | healer mana at +60 s under half of 67% |
| | cast heal under way at a big hit | 18% | rises | |
| Paladin in | his casts a minute in phase 2 | 7 | 25 | |
| | Beacon on the tank inside, phase 2 | 27% | 90% | |
| | outside tank dead within 25 s after 50% | 3 of 23 | 1 in 10 | over 1 in 10 |
| Shout | Halion's attack power lowered under a warrior, phase 1 and 3 | 70%, 20% | 90% | he loses a dragon to threat |
| | the same inside, phase 2 and 3 | 0%, 0% | 90% | |
| Rest angle | melee in the front half, phase 2 and 3 | 59%, 63% | 20% | |
| | beam hits, Tail Lash hits a minute inside | 0.07, 0.16 | no more | either rises |
| Earth Shield | on the tank inside, phases 2 and 3 | 0% | 80% | |
| 25N | clean pulls a design | 8, 8, 7 of 8, 8, 7 | 8 of 10 | a design below that |

**Watch on other bosses:** a warrior tank's shout takes a global cooldown every 30 s and its threat reaches 10 yd.
**Places.** No new fixed ones, every stand is relative to the dragon.

**Where the study was off.** Its "45-50°, no extra walking" holds only with the changes in 4. `BeaconCopies` needs no realm
check, since each realm's `Fight` holds only its own members. Its 20 and 16% under 80% read 25 and 20% with the reader's rule.

## Round 5

**Read.** The plan `plans/halion-r5-tactics.md`, its counts run again over the 30 parsed pulls of `79cf53b7c`.

**Round 4: every change stays.** By `--ahead --window` (25H; round 3's build `d7d266eda`, 29 pulls; round 4's, 30):

| Figure | Aim | Before 3 | Round 3 | Round 4 |
|---|---|---|---|---|
| a tank dead within 4 s from 60% or more, the raid up | falls | 10 of 31 | 20 of 29 | **5 of 30** |
| first tank inside dead before 50% | 1 in 10 | 12 of 30 | 12 of 29 | **4 of 30** |
| big hit finds the inside tank under 80%, phase 2, 3 | 10% | 25%, 20% | 22%, 23% | **4%, 10%** |
| outside tank dead within 25 s after 50% | 1 in 10 | 3 of 23 | 3 of 21 | **0 of 26** |
| paladin's casts a minute in phase 2 | 25 | 7 | 8 | **42** |
| Beacon, Earth Shield on the inside tank | 90, 80% | 27, 0% | 36, 0% | **95, 93%** |
| cast heal under way at a big hit | rises | 18% | 16% | **63%** |
| healer mana at +60, +120 s | over 34% | 67, 61% | 70, 65% | 73, 62% |
| melee in the front half, phase 2, 3 | 20% | 59, 63% | 68, 61% | 30, 29% |
| beam hits, Tail Lash hits a minute | no more | 0.07, 0.16 | 0.09, 0.48 | 0.03, 0.13 |
| warrior's shout outside, phase 1, 3 | 90% | 70, 20% | 73, 27% | 91, 93% |
| the same inside, phase 2, 3 | 90% | 0, 0% | 0, 0% | 94, 96% |
| raid deaths by anything but a mouth, a pull | under +2 | 2.6 | 2.1 | 7.8 |

A, B, C had 1, 0 and 4 pulls with such a tank death (6, 6, 8 on round 3's build). The last line met its back-out, but
healing isn't the cause: raids now live into phase three (698 big hits on its inside tank, 309 before), and 4.1 of the 5.2
such deaths with 20 up fall there. None of them is the berserk's, the reader stops at half the raid dead.

**Picked and changed** (how each works: `docs/raids/ruby-sanctum/halion.md`)

1. *The Inferno.* The tank hit Halion 79% of the time an Inferno was on him, at 1.1k a second on it instead of 3.2k, because he
   left Halion only when the next there was under 70% of his threat. Now he stays on the Inferno until somebody reaches
   90%, then on Halion until that is under 80%. The raid brakes at 90% of **his** threat while the Inferno is within 15 yd of
   him, its victim too. Both stand in front of him (within 90° of each other in 99% of the samples). Hunters shoot early only under Misdirection and keep it at 50%: in five pulls the first Inferno came
   22 to 27 s later without one, all five broke. Replay of 122 Infernos: lost ones 30 to 0 in phase one, 19 to 2 in three.
2. *The way in.* The raid went in from the ball, 15 yd out: 488 of 627 arrived in his front half. Now, heroic, each waits at
   the portal on the clump's bearing, and nobody but his tank goes in during a breath. Replay against his real Cleaves and
   breaths: hit 61 times as it was, 7 from 6 yd out, 1 from 11.
3. *Last moment.* With the Inferno dead and five Embers left the tank goes in the last 1.5 s before the first volley shuts the
   door. The raid waits at the portal, so 8.5 s before a volley do instead of 9.5: up to 4.5 s behind him, then 4 s to spare for
   whoever already stands at his place there. All six late pulls fit.
4. *Carriers*, heroic: dispelled from 60% health, healers from 90%, or after 8 s. Freedom first, healers first, the nearest
   healer heals him meanwhile.
5. *Burn.* Ranged finish a living Inferno first.

New walking: only the raid's way at 75% from the ball to the far side of the portal, median 25 yd (22 to 26 by role). They walk it
while the tank goes in. Replayed over the 30 pulls, healers come in 2.5 s after him (median, 1.5 before), the others
2.4 to 3.0 s as before; the clump's bearing turns by over 40° meanwhile in 16 pulls, the walk follows it.

**Where the plan was changed.** Its change 4, Heroism at the pull, is out until the user answers (§ State). Ring at 11 yd, not 6, for
the replay above; the portal works from up to 18 yd, so without a rule about the side bots clicked it from the ball on their way. The
brake falls back to the old rule for an Inferno out of the tank's reach or without threat on him. The way in and the carriers' rules run on 10H too. "The Ember tank never targets the Inferno" was already so. Its back-out for the outside in phase two stands on 1 of 30.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Infernos on the tank 80% of their time, phase 3 (phase 1) | 49% (71%) | 80% | Halion over 1 s a pull on a non-tank after 50% (0.1) |
| 2 | dead by his mouth within 4 s of going in | 1.4 a pull | 0.3 | |
| 3 | tank in later than 20 s after 75% | 6 of 30 | none | an outside tank or healer dead in phase two in over 2 of 30 (1) |
| 4 | carriers dead within 4 s of the dispel | 10% | 4% | over 1 in 10 held past 8 s (1%), or blasts hit others more |
| 5 | alive 30 s into the burn, from 18 up | 6, 14, 8 | 18 | he loses health slower than before it |
| all | 25N | 30 of 30 | 8 of 10 a design | below that |

**Places** (map 724, height 72.9): a ring 11 yd round the portal, (3156.04, 533.27) give or take the 6 yd Halion is off
home. No new floor needed: the room is probed flat out to 50 yd.

## Round 6 (build `be4cc1a46`, judged in round 7)

**Read.** The 30 pulls at 25H of round 5's build `f7be4cbe4` (window 231) against round 4's `79cf53b7c`; an analyst's report,
its counts run again where a change stands on them.

**Verdict on round 5**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 Inferno | on the tank 80% of their time, phase 1, 3 | 71, 49% | 80% | **84, 70%** | stays, its swings go back to Halion |
| | Halion on no tank after 50%, s a pull (a minute) | 0.1 (0.08) | under 1 | **1.4 (1.21)** | back-out met: two causes below, neither the Inferno itself |
| 2 way in | dead by his mouth within 4 s of going in, a pull | 1.4 | 0.3 | **0.1** | stays |
| 3 last moment | tank in later than 20 s | 6 of 30 | none | 3 of 30 | stays; outside dead in phase two 1 of 30 |
| 4 carriers | dead within 4 s of the dispel | 10% | 4% | 6% | stays, gate changed |
| | held over 8 s | 1% | under 10% | **11%** | back-out met: the rule's own waiting, below |
| 5 burn | alive 30 s into it, from 18 up | 6, 14, 8 | 18 | no pull began it with 18 | not judged |
| all | 25N | 30 of 30 | 24 | 30 of 30 | |

- **Outside tank dead within 25 s after 50%, 5 of 29** (0 of 26): no one rule. One pull at the Berserk, one died at +0.3 s
  still in an add fight, one was short of outside healers, two had a loose dragon.
- **Deaths by anything but a mouth, 6.1 a pull:** fewer than round 4's 7.8; the 2.6 was the reader's old text, now corrected.
  A minute of phase three has 3.43, 3.51 before.
- Per design they lose alike: 0 of 10 each, sixth death at 5:05 (A), 4:30 (B), 5:12 (C). A is named weakest by a tie.

**Heroism at the pull stays out.** None of the 30 had 20 alive at 7:30; 22 still ran, with a median 6 and at most 15 alive, at best
11% left. 439's condition, clean pulls that run out of time, isn't met.

**Picked and changed** (how each works: `docs/raids/ruby-sanctum/halion.md`)

1. *Halion circles his own tank.* The core moves a creature round its victim once something else hits that victim too, unless
   the victim's melee target is that creature. Round 5 put the tank's swings on the Inferno: with the tank standing, Halion set off
   79 times in phase one, 6.8 a minute, against 0.02 with the swings on him. Led home again, he swept his cones through
   the raid: 32 dead in phase one (none before), 47 in all with 20 up. He also slept through phase two up to 13 yd off home (2.7 at
   most before), so the tank led him in the first 3 s after 50% in 5 pulls, and he got loose in all 5. **Now the
   tank's abilities stay on the Inferno and his swings on Halion.** It costs a paladin up to a third of his damage on it.
2. *No Misdirection at 50%.* 28 casts on the outside tank in 19 pulls became 1 in 28; loose in the first 20 s went from 1.4 to 22.9 s.
   **Now one hunter keeps his for the Inferno, the other gives it to Halion's tank.**
3. *The brake let go when it was needed.* It compared with the dragon's victim only if that was a tank. In 724_2, 724_18 and
   724_26 almost every hold went to `none` within 0.2 s of him turning on a caster; he then went through three to six players until the next
   taunt, 8 s later. The same after a tank came back by Soulstone, with no threat (724_10, 724_13, 724_18). **Now it
   compares with the realm's living tank.** On every size.
4. *Raid damage opened during the lead after 50%*, when the tank makes no threat. **From 50% on, the 2 s count from its end**, 5 s after
   his first victim at the latest.
5. *Carriers held late.* Of 26, 9 (8 healers) never reached the gate alone, 8 did but each dip began the 1.5 s wait for Freedom
   anew. Freedom decides who lives: healers dispelled at 70-90%, both builds, died in 0 of 13 with it and 6 of 23 without. **Now
   the wait runs once, and a healer goes from 70% under Freedom**, still from 90% without.
6. *The ball changed sides under a falling meteor* for a late Combustion (724_12, 9 dead; 1 of 145 meteors). **It waits for the impact.**
7. *A Consumption taken outside* (724_26, 8 dead by its patch in the ball): it landed 0.1 s after the bot had used the portal, and nobody
   tracked it there. **It is now carried out like a Combustion.**

Reader: `--ahead` counts how often he circles and his loose seconds a minute; the guide's opening check passes at 0.5 s, two
snapshots, which was all that failed in 7 pulls.

New walking: none, the first change removes some.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Halion sets off while his tank stands, an Inferno on that tank | 3.5 a minute (0.3 in round 4) | under 0.5 | over 2: the swings don't stay on him |
| 1 | Infernos on the tank 80% of their time, phase 1, 3 | 84, 70% | 80% | under 75 or 55%: his threat there is too low |
| 1 | dead by his cones in phase one, with 20 up | 32 | under 5 | |
| 2-4 | Halion on no tank after 50%, a minute | 1.21 s | 0.1 s | over 0.8 |
| 2 | first Inferno of phase three on the tank | 70% | 80% | under 55%: give both Misdirections back to it |
| 3, 4 | his health lost a second in the first 40 s of phase three, 23 up | 0.248% (round 4) | the same | under 0.22% |
| 5 | carriers held over 8 s; dead within 4 s | 11%; 6% | 4%; 4% | dead over 8% |
| 6, 7 | flank changes under a meteor; Consumption outside untracked | 1; 1 | none | |
| all | 25N | 30 of 30 | 8 of 10 a design | below that |

**Not traced:** the inside tank went in without an external in 7 of 30 (0 before), none of them died within 15 s; 11 flame deaths in
phase three; Tail Lash stunning a crossing under a meteor (724_23, 5 dead).

**Places.** None new.

## Round 7 (build `748899009`, judged in round 8)

**Read.** The 30 pulls at 25H of round 6's build `be4cc1a46` (window 234), and the plan `../plans/halion-r7-tactics.md`, its counts run
again where a change stands on them. 2 kills (A, 8:00 and 8:14), best wipe 3.3%; 25N 30 of 30 at 4:53.

**Verdict on round 6**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 swings on Halion | sets off from a standing tank, a minute | 3.5 | under 0.5 | **0.0** | stays |
| 2-4 brake, Misdirection split, lead | Halion on no tank after 50%, s a minute | 1.21 | 0.1 | **0.18** | stay |
| 2 | Infernos on the tank 80% of their time, phase 3 | 70% | 80% | **81%** | stays |
| 1, 2 | the same, phase 1 | 84% | 80%, out under 75 | **73%** | back-out met, stays: 39 waves got away there and killed 7 in all. Judged by phase three only from now on |
| 5 carriers | dead within 4 s | 6% | 4%, out over 8 | **10%** | back-out met: **the 70% goes**, change 5 |
| | held over 8 s | 11% | 4% | 7% | |
| 6, 7 | flank change under a meteor, Consumption outside | 1, 1 | none | not counted again | stay |

**Raid deaths did not rise.** The reader's 2.17 a minute (1.47) counts until the first tank dies after 75%, and tanks live longer now.
With 20 up the plan counts 1.64 a minute, 2.00 in window 231, and 4.0 in phase three, 6.6 before (the reader's new line: 1.57 and
4.03). Outside, cones, swings and Meteor fell from 116 dead to 38. Inside, Dusk Shroud rose from 12 to 60, patches from 19 to 30, the
mouth from 8 to 42.

**What breaks a raid.** Of 24 that reached phase three with 20 up, 11 bled out inside, 9 broke on a loose Inferno. **439's condition for
Heroism at the pull is met:** 3 pulls had 20 up at 7:30 (none in window 231), with 8, 7 and 3% left: a wipe at 3.3%, kills at 8:14 and
8:00.

**Changed, each its own commit. 1 and 4 run at every size (the class nodes know no realm anywhere, decision 30), 2 and 3 are
about adds only 25H has, 5 is heroic, 6 is 25H only (439)**

1. *Group heals inside in phase three* (`62d2a23a7`). Priest, shaman and druid heal less there than in phase two. The class trigger
   does open, but the class heals go to `party member to heal`, which knows no realm: while the lowest stands outside, no group heal
   can be cast and `rs halion realm heal` gives single heals. Now two nodes of Halion's own, with their own count and target. The
   shaman's sits above the class node for Mana Tide, so under 40% mana it casts the totem itself. Waiting for the class node would have
   held Chain Heal back while the other heals beat the totem: 449 s in 26 pulls with three hurt inside, up to 64 s in one.
2. *A loose Inferno burns* (`354b06c21`). 3.7 of 9.4 ranged shot at it, 8.8 of 9.6 on the tank: the brake compared them with its victim,
   and each time it left the tank the 14 s wait came back.
3. *The Ember tank spares it* (`994cda830`). Bears took it with Maul, Mangle and Swipe in 3 waves, 36 dead. `IsRaidAreaDamage` doesn't
   know Maul: its second target comes from the glyph, Mangle's from Berserk. Chain targets are now counted with the bot's own spell
   mods, which covers Heart Strike and Hammer of the Righteous too.
4. *Innervate* (`14461ec49`) to the emptiest healer of the restoration druid's realm. Moonkins and cats keep their class nodes; cats
   already gave the shaman 12.
5. *A healer is dispelled from 90% again, Freedom or not* (`4d4e4c206`).
6. *Heroism at the pull* (the round's last commit, can go out alone): one shaman, once a tank has held Halion for 5 s. None is left for
   phase three.

New walking: none.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Circle of Healing and Chain Heal a minute inside | 2.2 and 6.5 | 5 and 12 | |
| 1 | dead by Dusk Shroud with 20 up | 65 | 20 | |
| 1 | first to die inside after 50% is the tank | 4 of 27 | the same | over 9 of 30 |
| 2, 3 | Infernos of phase three on the tank 80% of their time | 81% | 90% | |
| 2, 3 | waves that killed three or more | 11 of 73 | 3 | |
| 2 | a loose one lives, median | 38 s | 20 s | over 30 s |
| 3 | healers killed by Embers with 20 up | 0 | 0 | more than now |
| 4 | the shaman's mana 2 min after 50% | 15% | 30% | the druid under 15% with 20 up in more than 3 pulls |
| 5 | carriers dead within 4 s; held over 8 s | 10%; 7% | 6% | over 12% held |
| 6 | 75% at a median | 2:04.5 | 1:55 | under 5 s gained, or Halion on no tank in the first minute above 0.2 s a pull |
| all | 25N | 30 of 30 | 30 of 30 | below 8 of 10 a design |

**Not in the plan, not traced:** Divine Hymn and Tranquility are mostly spent by 4:15, raids break from 5:15; no source shows when
real raids use them.

**Places.** None new.

## Round 8 (build `3a9b15526`, judged in round 9)

**Read.** The 30 pulls at 25H of round 7's build `748899009` (window 237), 30 valid, with the analyst's report; 25N 30 of 30 at 4:48.
0 kills (2), 7 pulls under 10% (4), best 1.8%, 2.9% at 8:00.

**Verdict on round 7**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 group heals | Circle of Healing; dead by Dusk Shroud | 2.2; 65 | 5; 20 | 6.7; 13 | stays |
| 1 | Chain Heal | 6.5 | 12 | 7.4 | aim gone: his minute is full, 14 Healing Waves for the tank, 6 Riptides, 5 totems. More would cost the tank |
| 1 | tank dies first inside | 4 of 27 | out over 9 of 30 | 6 of 24 | stays |
| 2, 3 | held four fifths, phase 3 | 81% | 90% | 82% (`--ahead` with 22 up: 87) | stay |
| 2 | loose one lives | 38 s | 20, out over 30 | 35 s | the reader's fault: it counted those that outlived the raid. Killed ones 25 s (23) |
| 2, 3 | waves that killed three | 11 | 3 | 15, 9 of them before the Berserk | reader mended |
| 3 | healers by Embers | 0 | 0 | 1 | back-out met by one death; stays, its waves cost 12 to 36 |
| 4 | shaman's mana; druid dry | 15%; 3 | 30%; out over 3 | 35%; 4 | back-out met by one pull; stays for the shaman's mana, whether a dry druid cost a raid isn't traced |
| 5 | carriers dead; held | 10; 7% | 6%; out over 12 | 6; 9% | stays |
| 6 Heroism | 75% | 2:04.5 | 1:55, out under 5 s | 1:54.9 | **stays for one more window**, below |

**Why the tank is late: Heroism put 75% onto the third wave.** It is marked at 1:45. At 75% an Inferno lived in 22 of 30 pulls (16 of
29) and in 10 it died 11.6-14.9 s later, just after the door had shut: tank and raid must fit before the first volley at 21 s, so he
goes by 12 s or after 30. The rule is as in round 6. Worse, in 6 the meteor was still falling: two raids walked into it (41, 51), three
left its wave alive outside (33, 45, 50: 6 Embers and the Inferno at 50%, 13 to 17 dead in the next minute), one was lost before (60).

**Heroism at the pull is worth 1 to 2 s once the raid is inside, not 10.** 75% is 10 s earlier, but half the damage dealers go in 16.0 s after
it, 7.8 before. 50% comes at 4:08 (3:57). Without late or falling waves it is still 3:58 against 3:50: phase two deals 187k a second (209k), not
all traced: the damage dealers have no target 8.9% of the time (5.6), the threat brake 5.3% (3.5). Phase three without it
loses 16 and 25k in its first two 40 s.

**Changed, each its own commit**

1. *The add tank spares a passing Inferno* (`73f5e180b`). The first moment on Halion's tank ended the ban, and Swipe at +4.0 and
   +6.7 s took it from 4-11 yd (40: 12 dead; 55). Now until 14 s while it is within 14 yd.
2. *A meteor falling at 75% counts as adds* (`82b2d27c5`), every size: nobody goes in until 1 s after it lands, no external before.
   Cooldowns wait the 20 s of adds only on 25H.
3. *Tank and healers ahead at the last moment* (`1edaeb724`): Inferno at 45% or less, seven Embers at most; the raid follows when it is
   dead and five live. Played over the 30 recorded pulls the raid gets in at 14.6-15.4 s in all 10 late ones (33.7-40.1), 17 being the last
   chance. A new walk: the raid waits at the portal while it shoots, a walk it had to make anyway.
4. *Nobody arrives before his mouth* (`83aaee216`), heroic: 16 died within 4 s of going in, 14 in two pulls (48, 53). In 53 the tank came from
   the ball, on the clump's side, and the healers 1 s behind him. Now they wait, 4.5 s at most, while he is led or
   faces within 60° of their place.
5. *Reader*: a line on the way in, one on adds left at 50% with its time, loose waves split, no deaths after the Berserk, the opening
   check passes at 0.6 s.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | waves another tank took | 5 of 68 | 2 | healers killed by Embers over 3 |
| 2 | an add alive at 50%; outside tank or healer dead in phase two | 3 of 24; 6 of 30 | none | over 2 of 30 |
| 3 | tank later than 20 s | 10 of 30 | only under a falling meteor | |
| 3 | half the damage dealers inside, no falling meteor | 16.0 s, slowest 40.1 | 15, slowest 17 | the raid splits before a volley in over 3 |
| 4 | dead by the mouth within 4 s of going in | 0.5 a pull | 0.1 | first healer over 6 s after the tank (now 2.2) |
| 1 to 4 | first tank inside dead before 50% with 20 up | 0 of 30 | 0 | over 3 |
| 2, 3 and Heroism | 50% at a median | 4:08 | 3:50 | **over 3:57: Heroism goes back to phase three** (`dcd7ea0e0`) |
| 2 | 25N | 30 of 30, 4:48 | the same | below 8 of 10 a design |

**Places.** None new.

## Round 9

**Read.** The 30 pulls at 25H of `3a9b15526` (window 242), the plan `plans/halion-r9-tactics.md`, and its replays run again.

**Verdict on round 8.** 0 of 10 in A, B and C, 28 of 30 ended by the Berserk. All of it stays.

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| 1 Ember tank's ban | waves another tank took | 5 of 68 | 2 | 9 of 111, healers killed by Embers 0: aim missed, not worse |
| 2 falling meteor | an add alive at 50%; outside tank or healer dead in phase two | 3 of 24; 6 | none, out over 2 | 0 of 27; 1 |
| 3 last moment | tank later than 20 s | 10 | falling meteor only | 2, as many as had one falling |
| 3 | half the damage dealers inside; the slowest | 16.0; 40.1 s | 15; 17 | 8.1; 30.3 s |
| 4 mouth | dead on arrival; first healer after the tank | 0.5; 2.2 s | 0.1, out over 6 s | 0.0; 4.0 s |
| all | first tank inside dead before 50% | 0 | 0, out over 3 | 3: at the limit, watch |
| Heroism | 50% | 4:08 | 3:50, out over 3:57 | gone back to phase three (449): 4:01.5 |

**Changed**, the plan's four, in its order

1. *Nobody stops for corporeality.* Every second damage dealer stopped at step 3 or lower, 129 s a pull. Without: 3.6 s sooner (A 2.4,
   B 6.1, C 3.6), steps 7 and up as rare as with it (25 pulls replayed).
2. *Threat.* The brake lets go later (90/80% for 20 s after a dragon wakes, then 100/95%), and inside every ready Tricks and
   Misdirection goes to the tank: 88% went to damage dealers, who then overtook him. Replay: 4.3 s (A 6.0, B 6.9, C 0.6), crossings of
   110% from 4 to 0. All who go out at 50% save theirs from 57% on, both hunters too: the second gives his to Halion's tank as he wakes.
   Halion's tank leaves the Inferno for Halion at the same limits (`BrakeOf`): at the old 90/80% dealers now running at 90 to 100%
   would have kept him off it. Not replayed.
3. *Expose Armor for a realm without a warrior or worm*: B's inside dragon wore no armor debuff at all, C's 19% of phase three. The class
   trigger looks at the whole raid.
4. *Ember tank 3 yd past the ball's middle, phase three only*: Embers beside the Inferno 21% less of the time, a melee reach of 77% (95).
   Worth nearer 1 s than the plan's 3 to 4.
5. *Reader*: `--ahead` has five lines on the race. The walk judge knows the beams, from the new probe `hal.beam`: old traces show no
   angle. For that `Area` got `hits` (shared, `raidobs/areas.py`, `walks.py`).

**New walking.** The Ember tank's place only; he walks to the ball anyway.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | left at 8:00 with 22 or more up | 2.9 to 7.5% | 2% or dead | |
| 1 | stopped for corporeality | 129 s | 0 | step 8 or higher over 2% of the time with 21 alive, or tanks dead at step 7 and up in 3 more pulls (`--corporeality`) |
| 2 | stopped for threat in phase two | 109 s | 30 s | a dragon on no tank over 0.3 s a minute after 50% (0.15), or one turned dragon kills three in 2 pulls: brake back to 90/80%, redirects stay |
| 2 | redirects inside on a tank | 12% of 6.3 a pull | 90% | |
| 2 | outside tank dead within 25 s after 50% | 0 of 27 | 0 | over 3 |
| 2 | Infernos held four fifths of their time in phase three, 22 up | 81% | 81% | under 73% |
| 3 | armor debuff inside, B; C in phase three | 0; 19% | 85% | B's melee in phase two gain under 3% on its casters while not stopped |
| 4 | Ember health in phase three | 1.58 | 1.45 | over 1.50, or Embers kill more |

**The plan, checked.** Wrong or missing: the edge of the ball ignores the melee's reach (4); row 29 of the tactic table did hold a stop
for corporeality, tunable and now changed there; saving Misdirection for one hunter only would have undone round 6's split; Tricks
needs 20 yd and rogues stand 23 yd from the tank by centres, but combat reach counts and it still goes out 2.6 to 3.1 times a rogue.

**Places.** Ember tank in phase three, inside the ball already probed: (3165.4, 519.0) and (3162.8, 550.0), z 72.9, 17.6 yd from
Halion. They turn with him.

## Round 10 (build `1a067e078`, judged in round 11)

**Read.** The 30 pulls at 25H of `a5e750673`, the analyst report on them, and all its claims that carry a change run again. Extra:
292 volleys and 383 carriers read one by one, the planner replayed over 290 recorded volleys with seven forecast errors each (-9° to 9°).

**Verdict on round 9.** Kills 0 to 8 (A 4, B 1, C 3).

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| 1 corporeality | step 8 or higher with 21 up | 1.2% | out over 2% | **2.2%** (A 3.9, B 2.6, C 0.4): out met, replaced by change 3 |
| 1 | pulls with a tank dead at step 7 or higher | 19 | out at 22 | 18 |
| 2 threat | stopped in phase two; redirects on a tank | 109 s; 12% | 30 s; 90% | 0 s; 100% of 416: stays |
| 2 | dragon on no tank after 50% | 0.34 s a minute | out over 0.3 | 0.18 |
| 2 | Infernos held in phase three | 81% | out under 73% | 95% |
| 3 Expose | armor debuff inside, phases two and three | 58, 34% | 85% | 79, 69% (B 55, 59; C's phase three 54): stays, repaired |
| 4 Ember tank | Ember health in phase three | 1.58 | 1.45 | 1.38: stays |
| all | left at 8:00 with 22 up | 2.9 to 7.5% | 2% or dead | 0.2 to 4.7%, four of six under 2 |

**Changed**

1. *The clump never takes the tank's gap* (`HalionPlan.h`, `HalionClump.cpp`). In 4 of 292 volleys three or more of it stood in the gap
   before his mouth as the beams began, and those four pulls hold 31 of the 37 dead. In all four a
   Consumption patch had moved the flank (72 to 112° for 97); the flank was picked by patches alone, and the gap by the
   lead modulo 90°, so the tank's gap looked as good as the next one. Then the beams held them there for 9 s. Now the lead
   counts from the tank's own gap and a flank or a side step that ends in it loses to any other. Replay: 40 people in
   the wrong gap before, 0 of 24,192 after; beam time 3.5 s before, 0.3 s at most after, over 290 volleys; 0.05 s
   a head and volley in a patch; walks 0.4 to 0.6 yd longer, for a place out of his mouth.
2. *Points saved for Expose Armor.* 91 gaps, median 39.5 s between two, longer than it lasts: Rupture and Slice and Dice took the points
   just before it ended, and a rogue needs about 10 s for new ones. From 11 s before the end he keeps them; refresh at 5 s (3).
3. *Every second damage dealer stops at step 2 or lower*, not in the burn. Round 9's out was met; the old limit, 3, cost 129 s.
4. *Externals not on a healthy tank*: at 80% health or more no longer for a volley or an Inferno (25H, from phase two on). Half of all
   280 went up there. In replay none of the 36 in phase three was needed that early; 6 of 28 dead tanks would have had one.
5. *A healing paladin gives Sacrifice from 90%.* 2 of 16 who gave it at 80 to 89% died of it, 0 of 54 from 90% with 15 or more up. Both pulls were lost.
   The class node keeps to it too (`RsHalionHelpMultiplier`): it gave 2 of the 84, at 55 and 64%, to a caster nearly dead, who now gets
   Hand of Protection instead.
6. *Carriers dispelled from 75%*, healers still 90%: at 60 to 79% 6 of 79 died, from 80% on 3 of 170.
7. *Reader*: `--ahead` has five lines on tanks and Cleaves (`guard_row`). The front-half line no longer aims at 20%: the flank is
   planned 97° off, so 30% in front of 90° is the plan.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | kills | 8 of 30 | 15 | under 8 |
| 1 | killed by a Cleave under a tank before 8:00 | 37 | 6 | beams hit over 0.07 a minute (0.03) |
| 2 | armor debuff inside | 79, 69% | 85% in both | the inside rogues' damage a second falls over 3% against the casters' |
| 3 | step 8 or higher with 21 up | 2.2% | 1.2% | stopped over 20 s a pull (median) |
| 4 | bursts before 8:00; externals at 80% or more | 10; 50% | 7; 25% | over 80 tanks dead in phase three before 8:00 (80), or an outside tank dead within 10 s of taking an Inferno in 3 pulls |
| 5 | healing paladins dead of Sacrifice | 3 of 84 | 0 | first tank inside dead before 50% in over 3 of 30 (0) |
| 6 | carriers dead | 7% | 5% | held over 8 s over 12% (6) |
| all | 25N | 30 of 30, 4:30 | the same | below 8 of 10 a design |

**Analyst and task, checked.** The walk into his mouth starts with the flank picked after a patch, not with the beam dodge. The 16 burst
deaths hold 6 at the Berserk. One back-out was met after all (change 1).

**Places.** None new: all lie in the ring of 12 to 28 yd round the middle that is probed.

**Result** (window 250, `1a067e078`, 30 pulls at 25H):

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| all | kills; clean | 8; 5 | 15 | 8; 8: just above its back-out, no gain |
| 1 | killed by a Cleave under a tank before 8:00; beams | 37; 0.03 | 6; out over 0.07 | 19; 0.04: stays, half the aim |
| 2 | armor debuff inside, phases two and three | 79, 69% | 85% | 81, 73%; the rogues' damage not read |
| 3 | step 8 or higher with 21 up; stopped a pull | 2.2%; 0 s | 1.2%; out over 20 s | 1.8%; 13 s: stays |
| 4 | bursts before 8:00; externals at 80% or more | 10; 50% | 7; 25% | 15; 31% |
| 4 | tanks dead in phase three before 8:00 | 80 | out over 80 | 80 |
| 5 | healing paladins dead of Sacrifice | 3 of 84 | 0 | 3 of 67 |
| 6 | carriers dead; held over 8 s | 7; 6% | 5%; out over 12% | 5; 7%: stays |
| all | raid deaths a minute in phase three | 1.91 | none | 2.44 |
| all | 25N | 30 of 30, 4:30 | the same | 29 of 30, 4:30 |

The 25N loss (`rsn6`, 724_62): at 2:51 one Cleave of the physical dragon, on his tank and 4 yd off home, killed 8 ranged outside.

**Window 251** (`cae373483`, 30 more at 25H): 3 kills, both columns side by side in round 11.

**The countdown** (15 pulls each, without against with): 25H 5 and 3 kills, 75% at 1:59.8 and 1:53.9; 25N 15 and 14 kills, 4:31.5 and
4:25.8. 30 more pulls at 25H in window 251. Three faults for round 11, from its session:

1. The main tank walks on 0.6 to 0.7 s after the taunt, so Halion still runs 18 yd off (3 of 30 counted pulls: 724_52, 724_56, 724_90). He
   stands still from the taunt until Halion rests.
2. A second death knight tank took him at 2.7, 4.3 and 7.0 s with Icy Touch (3 of 15 counted pulls with one: 724_32, 724_52, 724_66), and the
   only two deaths of the first 40 s are in two of them. The other tanks wait longer than the damage dealers.
3. `WaitsForTheFirstLead` can end once he rests at home instead of after 3 s.

## Round 11

**Read.** The 60 pulls at 25H of windows 250 and 251, the plan `plans/halion-r11-tactics.md`, and each claim that carries a change
run again.

**Verdict on round 10** (30 and 30 pulls; kills A 4+1, B 2+1, C 2+1, was 8 in 30)

| Change | Figure | Aim | 250 / 251 | Verdict |
|---|---|---|---|---|
| 1 clump | Cleave deaths, 37 before; beams a minute | 6; out over 0.07 | 19 / 18; 0.04 / 0.12 | stays: 10 of 251's 20 hits are one pull (724_98), 0.06 without it |
| 2 Expose | armor debuff inside, phases two and three | 85% | 81, 73 / 80, 72% | stays |
| 3 corporeality stop | stopped a pull; step 8 or higher | out over 20 s; 1.2% | 13 / 26 s; 1.8 / 1.9% | outside replaced by change 1 below, inside stays. The seconds counted dead bots too: living ones, 20 up, 10 and 12 s added up |
| 4 externals | tanks dead in phase three; bursts | out over 80; 7 | 80 / 91; 15 / 20 | stays though its limit was met in 251: replay 23-24 of these deaths with it, 26 without |
| 5 Sacrifice from 90% | healing paladins dead | 0 | 3 of 67 / 3 of 70 | stays |
| 6 carriers from 75% | dead; held over 8 s | 5%; out over 12% | 5, 7 / 6, 11% | stays; healers 15% dead, change 4 below |

**Changed**, one commit each

1. *Nothing touches an Inferno before Halion's tank has held it 2 s* (`964eab1b5`). The wait bound only the chosen target; area
   spells and damage over time hit it first in nearly every wave. 35 of 210 waves reached him later than 4.2 s and hold 217 of 288
   Inferno deaths. In nine waves the hunters shot under 3 times (95 dead): it runs to one within 3 s and stops 10 yd off,
   and both stand on one spot. The one it is not after now steps aside in their ring. Starfall waits from the marker on.
   Soulshatter stays free (912 of 1591 casts came within 20 s of a wave).
2. *Outside dealers balance the dragons by what they shoot* (`9319d7e75`). At step 7 or higher 15.1% of the time, and 16 of 37 first
   tank deaths fall there. From 6 up nobody takes an Ember, at 7 half the ranged leave the Inferno for Halion, at 4 or lower no
   more on Halion than dealers inside (6, then 4). Replay: 7.0 and 8.4% to 0.8 and 3.2%; 9 of 17 first deaths survive.
3. *The next inside tank waits at the portal* (`9477b2541`). He stood 33 yd off until the beams ended. Replay: 5.1 s for 8.5.
4. *A healer with Consumption heals himself* (`93e973849`). 0.7 of his 2.9 casts went to himself; 22 of 146 died, 11 still waiting for
   90%. Freedom comes once he stands.
5. *The first tank stands until Halion rests, other tanks wait until the first lead is over* (`01afa96c7`, `72eeb9510`). In 724_52 and
   724_56 he halted at 0.6 s and led on at 0.9 s, Halion still running: 18 yd off. Only for a tank within 25 yd of home, where
   Halion comes to rest by himself (32 of 60 pulls, 3 of them ran 6-19 yd off); the 28 taunted from farther were all led home once, in
   6-10 s, and standing first would cost 4 s (simulation).
6. *Reader* (`43bb6f0dc`): five lines at the end of `--ahead`, `balance_row`. The old corporeality seconds are gone.

Walks: only the hunters' step aside (20 yd at most, else no shot) and the next tank's way to the portal are new.

**Next 60 pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | kills | 11 | 19 | no verdict from kills alone |
| all | raid deaths a minute, phase three, 20 up | 2.4-2.8 | 1.7 | over 2.8 |
| 1 | Infernos late on his tank; waves killing three | 35 of 210; 27 | 12; 10 | held in phase three under 85% (89, 85) |
| 2 | step 7 or higher, 20 up; first tank deaths there | 15.1%; 16 of 37 | 5%; 5 | over 10%, over 12, or over 60 s of living dealers' time stopped a pull (11) |
| 3 | next tank inside after a death there | 8.1 s (n 27) | 5.5 s | over 10 dead within 5 s of coming in (8) |
| 4 | healer carriers dead | 15% (n 146) | 7% | over 15%, or all carriers held over 8 s over 12% (7, 11) |
| 5 | 50% | 3:56, 3:57 | the same | later than 3:57 |
| all | 25N | 59 of 60, 4:30 | the same | under 57, or after 4:40 |

**The plan, checked.** Its limit for change 3, three tanks dead within 5 s of arriving, was already passed: 8 of 27. The warlock's spell
came first in 209 of 210 waves, not 206. Change 1's gain is a guess on the high side: area damage and damage over time on a fresh Inferno
hardly differ between late and prompt waves (18 and 15k), so the hunters' missing shots may weigh more. Two of the nine waves
had both hunters 37-53 yd off: not answered. The plan left new places for hunters to `raid-positions`; their step aside stays in the
old ring instead. Its limit for change 4, healers held over 8 s, was already passed (16%), so all carriers are counted.

**Places.** 6 yd round the entry portals (3191.0, 533.3, 72.9) and (3121.0, 533.3, 72.9): floor on all sixteen points probed. The
hunters' ring is the old one.

**Result** (window 255, 60 pulls at 25H, `--ahead --window`): 3 kills (A 2, B 1, C 0), 25N 29 of 30 at 4:34.

| Change | Figure | Aim | Out | Measured |
|---|---|---|---|---|
| all | raid deaths a minute, phase three, 20 up | 1.7 | 2.8 | 2.77 |
| 1 | Infernos late on his tank; waves killing three | 6%; 5 in 30 | held in phase three under 85% | 20%; 31 in 60; held 87% (84% in phase one) |
| 2 | step 7 or higher; first tank deaths there | 5%; 5 of 40 | 10%; 12; 60 s stopped | 8.7%; 5 of 37; 54 s (6 before) |
| 3 | next tank inside after a death there | 5.5 s | over 10 dead in 5 s | 5.9 s; 8 |
| 4 | healer carriers dead | 7% | 15% | 11% |
| 5 | 50% | 3:56 | 3:57 | 3:58, **out** |

75% falls at 2:16.7 (1:58). **He keeps more health from the first seconds on**, median % left of the pulls that got that far:

| At | Rounds 9 and 10 (windows 246, 250, 251) | Round 11 |
|---|---|---|
| 0:15 | 97.0 to 97.4 | 97.6 |
| 1:00 | 86.8 | 88.0 |
| 1:30 | 81.3 | 83.0 |
| 1:45 | 77.5 | 79.5 |
| 4:00 | 48.2 to 48.6 | 51.4 |

That is about 8% less damage in phase one. The server isn't the cause: window 251 had more snapshots late and was as fast as 246. The server's
combat logs of these 60 pulls and the 120 before (Chronicle, damage to each unit in 5 s steps) locate it, 1.41M less on Halion by 1:45:

- 0.20M in the first 15 s: the first tank stands until Halion rests (`01afa96c7`).
- 0.74M round the first wave, 0.47M round the second: in their first 10 s Embers take 151k a second (186k) and Infernos 42k (68k), then live
  5 to 10 s longer. That is most likely the hold on area spells near a fresh Inferno (`964eab1b5`), and it did not make the waves safer.

## Round 12 (build `cbb942fba`, judged in round 13)

**Read.** The 60 pulls of round 11, the 90 before them with a trace, the combat logs of 180, the plan `plans/halion-r12-build.md` and the second study
(`docs/plans/halion-breakthrough-study/`).

**Verdict on round 11** (its table is in the history)

| Change | Aim | Out | Measured | Verdict |
|---|---|---|---|---|
| 1 Inferno left alone until held | 6% late | held under 85% | 20% late, held 87% | hold out, the hunters' step aside stays |
| 2 dealers balance the dragons | step 7+ 5% | 10%; 12; 60 s | 8.7%; 5 of 37; 54 s | stays |
| 3 next tank at the portal | 5.5 s | over 10 dead | 5.9 s; 8 | stays |
| 4 healer heals himself | 7% dead | 15% | 11% | stays |
| 5 first tank stands | 50% 3:56 | 3:57 | 3:58 | out |

**Part A, the lost damage** (`692f790f5`, `c355a2787`). The hold is the cause: Embers and Inferno of the first wave took 1165k a second at 0:30 to 0:40 in round
10 and 930k in 11, Seed of Corruption, Blizzard, Mind Sear, Hurricane and Consecration missing at the wave's start. It goes whole; a shorter one
had nothing to show for its cost. Soulshatter keeps its exception, the Ember tank's own multiplier reads the same list. The first tank's stand cost
0.06 to 0.09M, not 0.20M: 32 of the 120 earlier pulls had the countdown. It repaired 1 pull in 90, so it goes too.

**Part B**, one commit each, by the study's proposal numbers

- **1** *Melee stay on Halion while Embers are up* (`4ee7e7cb1`). They had him as target for 8% of a wave's life. The class's area rows count enemies round the
  target, and Embers stand 12 yd from his middle, so Halion's own rows start the class spells from three awake Embers within 8 yd of the bot. At step 4 or lower in phase
  three, or held back, they take Embers as before, so round 11's rule keeps its fillers.
- **3** *The last waves are the Ember tank's* (`a708c3c78`). A wave seen from 6:15 on, the one nearest 6:35. The study's 6:42 and 7:22 are no fixed waves: landings spread
  evenly over 5:40 to 8:00. Replay: 7 s sooner, 23 of 28 make it. One melee goes inside for good.
- **4** *One retribution paladin judges Light inside* (`7bfa17bf6`).

*Reader*: `stay_row`, seven lines at the end of `--ahead`; `hal.left`. All `src/` changes are in Halion's folder. Walks: one more melee through the portal,
in a calm gap. **Places:** none new.

**Next pulls must show** (60 at 25H, 30 at 25N, countdown on in all, `--ahead --window`). The two columns before round 11: 32 pulls with it, 58 without

| Change | Its own figure | Counted / not | Round 11 | Must show | Back if |
|---|---|---|---|---|---|
| A | his health at 1:00, 1:45, 4:00 | 86.3, 76.8, 48.4 / 87.0, 77.7, 48.1% | 87.9, 79.4, 49.5% | the counted column or less | no return: these are reverts |
| A | Halion on a healer or dealer, first 10 s | 0.0 / 0.2 s a pull | 0.2 s | 0.2 s | over 0.4 s |
| 2 countdown | health at 0:20 | 94.6 / 95.6% | 95.8% | under 95% | the same line |
| 1 | melee on Halion while Embers live | 9 / 7% | 8% | 80% | none |
| 1 | damage on Embers by those with another target, a wave | 1119 / 1247k | 1425k | no less than 1250k | under 1100k |
| 1 | an Ember over 35 s before 75%; over 8 alive at 75% | 2 of 32, 1 of 58; 0 | 6 of 60; 0 | the same | over 6 in 60; any |
| 1 | 75% | 1:56 / 1:59 | 2:16 | 1:52 | later than 1:56 |
| 3 | his pace a living dealer, 7:20 on against 6:00 to 6:40 | +4 / +4% | +9% (n 9) | +10% | none |
| 3 | Ember tank dead from 6:35 with 20 up | 2 of 32, 5 of 55 | 6 of 57 | the same | over 1 in 10 |
| 4 | Light on the inside dragon, phase three | 6 / 5% | 7% | 90% | none |
| all | living dealers stopped for corporeality | 11 s | 54 s | 54 s | over 60 s |
| all | 25N | 59 of 60, 4:30 | 29 of 30, 4:34 | the same | under 28, or after 4:40 |

**If the sum is worse**, they go out in this order: 3 when its own two figures fail (it only acts after 6:15), then 1 (health at 1:45 and 75% are its own once part A is back at
the counted column at 0:20, before the first Embers), 4 last, it costs one judgement. Part A doesn't come back.

**The Ember tank's limit is close already** (6 of 57). Judge it against that, not against zero.

**Seen, not built.** Embers stand over 15 yd from the Inferno for only 44 to 59% of their life in phase one. With 7 or fewer alive and one realm empty he heals
0.2% a second.

**Result** (windows 258 and 259, 60 pulls at 25H, `--ahead --window`): 23 kills (A 11, B 7, C 5), 25N 29 of 30 at 4:34. Three reports, 20 pulls each

| Change | Figure | Must show | Back if | Measured |
|---|---|---|---|---|
| A | health at 1:00, 1:45, 4:00 | 86.3, 76.8, 48.4% | | 85.4/85.9/85.5, 74.9/75.6/74.7, 46.5/48.7/47.0% |
| A | Halion on a healer or dealer, first 10 s | 0.2 s | 0.4 s | 0.04 to 0.11 s |
| 2 | health at 0:20 | under 95% | | 94.8/94.8/95.0% |
| 1 | melee on Halion while Embers live | 80% | | 100% |
| 1 | damage on Embers by those with another target, a wave | 1250k | under 1100k | about 2000k |
| 1 | 75% | 1:52 | after 1:56 | 1:48/1:51/1:47 |
| 3 | pace from 7:20 | +10% | | +16 to 19% |
| 3 | Ember tank dead from 6:35 | 1 in 10 | over it | 9 of 59, real one 1 of 59 |
| 4 | Light inside | 90% | | 97% |
| all | dealers stopped for corporeality | 54 s | 60 s | 78/102/64 s, **missed** |

All four proposals stay. The stops came with them, but step 7 or higher stands at 8.2%, so the stop itself can't be loosened.

## Round 13 (build `a008c11cb`, judged in round 14)

**Verdict** (60 pulls at 25H, 30 at 25N): everything stays.

| Figure | Must show | Measured (A/B/C) |
|---|---|---|
| 75% before the third meteor | 48 of 60 | 57 (20/19/18) |
| 75% | 1:39 | 1:39 |
| his health at 0:20, 1:00, 1:45, 4:00 | 94, 84, 73.5, 47% | 93.9, 83.3, 73.7, 41.3% |
| Halion loose, first 10 s | 0.2 s | 0.0 s |
| Infernos late; waves killing three | 6%; 10 | 2% (1/0/4); 17, **missed** |
| both hunters 10k or more | 75% | 72% |
| tank's ranged pull within 3 s | 80% | 78% (91/50/97): B, a warrior, stands on its limit |
| dealers stopped for corporeality | 60 s | 73 s (103/57/58), **missed**, decision 471 answers it |
| real Ember tank dead from 6:35 | 1 in 10 | 0 of 57 |
| kills | | 22 of 60 (8/8/6), clean 6/8/5; 25N 30 of 30 |

**Read.** The 60 pulls of round 12 at 25H (221 waves in phase three), its three reader reports, the brief and the analyst's report. The verdict on round 12 is with it
in the history: all stays, only the dealers' stops missed.

**1. Heroism at the pull** (`3e3fda1a8`, the user's, 464). One shaman, once a tank has held Halion for 5 s, every size. The shaman who changed realms for
it stays where his job is. By round 12's times, 10 s sooner puts 75% ahead of the third mark in 46 of 60 pulls, just under the 48 asked for,
and a meteor still falls at 75% in 11 (21). So the late way in is not mended apart.

**2. Late Infernos** (`e98b91fe0`). Threat summed from the recorded hits names the holder at 6 s in 213 of 221 waves, so a late wave is one where Halion's
tank gets no lead: 0 at 4 s, 22k in a prompt one, the best other raider 10k in both. Two causes:

- *Misdirection runs out on the wrong target.* Its 4 s start with the first hostile hit of any kind.

  | Started by | Brings | Under 10k |
  |---|---|---|
  | a hit on the Inferno | 22k | 7% |
  | a shot in flight at Halion | 13k | 30% |
  | an Explosive Shot's tick on Halion | 10k | 50% |
  | a Combustion mark | 0.6k | |

  Hunter's Mark was cast in 206 of 384 windows.
- *The tank does nothing until it stands beside him.* In 99 of 149 paladin waves Avenger's Shield flew within seconds of the landing, at Halion.

Now hunters with Misdirection ready stop shooting 3 s before a landing in phase three and cast it 0.7 s before; while it runs they do only what brings the
Inferno threat. The tank pulls from afar, a death knight with Death Coil when Icy Touch is out of reach or its rune is spent. Replay, held by 5 s: 84% as it was, 88% with the pull, 94% with the hunters, 96% with both; never by 6 s 13.6
to 3.2%. Cost: about 3.7k damage a hunter a wave. Nobody walks for it, and hunters mostly stood still then (7 to 11% moving).

**Not mended**

- *Stops for corporeality*: the cause is the head count, see the open question.
- *Ember tank dead from 6:35* (9 of 59): the reader's rule. One was the real Ember tank, five melee death knights standing in, three
  dealers inside. The reader counts real tanks only now (`bf38be2b5`), with rows for Misdirection's delivery and the tank's pull.
- *`--guide`'s bars.* A first healer 6.5 s behind the tank passes now (5 s): 14 of 60 pulls missed it and 7 of them won. Embers left to their
  tank no longer count as a living wave.

**The analyst's report, checked.** "Cast Misdirection only when the Inferno is the next target": waiting after the landing is worse, the pause must lie before it. "Stand-in
Ember tanks lack heals because prediction and externals ask for a tank": externals go to whoever holds the dragon, and the prediction counts no
Ember for any tank.

**Places:** none new. **Shared code:** none.

**Next 60 pulls at 25H must show** (`--ahead --window`; 25N where named)

| Change | Figure | Round 12 | Must show | Back if |
|---|---|---|---|---|
| 1 | 75% before the third meteor's mark | 17 of 60 | 48 of 60 | under 36: back to phase three |
| 1 | Halion loose, first 10 s | 0.1 s | 0.2 s | over 0.4 s |
| 1 | 75% | 1:49 | 1:39 | the health limits |
| 1 | his health at 0:20, 1:00, 1:45, 4:00 | 94.8, 85.4, 74.9, 47.6% | 94, 84, 73.5, 47% | over 86, 76 or 48.5% at the last three |
| 2 | Infernos late; waves killing three | 20%; 23 | 6%; 10 | over 20% |
| 2 | both hunters 10k or more on it | 48% | 75% | 48% or less: the pause goes, the pull stays |
| 2 | tank's ranged pull within 3 s | hardly any | 80% | under 50%: he stops saving his throw, the pull stays |
| none | dealers stopped for corporeality | 81 s | 60 s, only with the question's yes | over 81 s: Heroism or the pause made it worse |
| none | real Ember tank dead from 6:35 | 1 of 59 | 1 in 10 | over it: round 12's last waves |
| all | 25N | 29 of 30, 4:34 | the same | under 28, or after 4:40 |

## Round 14 (build `cc967baf5`, judged in round 15)

**Read.** The 60 pulls of round 13 at 25H, the brief and the analyst's report. Round 13 stays whole, its table is in the history.

**1. One melee more inside from 50% on** (471). `DamageInside` 0.41 for 25H: 7 inside, 10 outside, dealt at 50%. The next by rank is a melee in every design (A,
B a rogue; C its cat or a rogue). The single melee sent in at 6:15 is gone with it.

**2. Other tanks and healers leave a waking dragon to his tank.** In the first 20 s another tank took Halion off his tank in 8 pulls at the pull (Icy Touch as the opener
ends, 2.4 s) and in 22 of 58 at 50%, a healer in 10 at 50% (the Discipline priest's shield, Renew and Penance ahead). His tank taunts him back, and is then without a taunt when
a mage crits:

| A dealer pulled him at 50% | Cases | Killed |
|---|---|---|
| taunt ready | 10 | 0 |
| taunt spent in the 8 s before | 13 | 9 |

With one of the raid killed by a swing there 2 of 10 pulls were won, else 20 of 48. C lost two pulls (24 dead) in the opening this way. Now the other tanks hold
off a dragon for 12 s after he wakes, while his tank lives, and the healers outside for 2.5 s at 50%, below 80% health excepted. Cost: 64k a spare tank, 0.2% of him at most.
Not covered: heals on a forecast hit still go, and a Renew cast up to 3 s before 50% ticks on. In 3 of the 10 pulls the priest's shield was such an answer.

**3. No walk past his mouth.** 24 of the 43 Cleave deaths under a tank were on a walk to a place. In two pulls 6 and 5 came out of the exit portal and went straight to the
ball on the other flank, 8 to 10 yd from the tank. Walks to a place, a portal or a carrier's slot now go round a 13 yd circle about the tank, or his stand-in, who holds him. Replay of 60
pulls: 4.3 s a pull in Cleave's reach before, none after, 0.9 s more walking a pull. A meteor's crossing stays straight, and inside nothing changes from 6 s before a volley.

**4. Out of the patch under beams.** A carrier drops his patch, a volley is due, and the rule "hold your own gap" held him in the fire: 29 of 304 stays of 4 ticks or more, 17
dead. Now he takes the nearest clear spot that no beam reaches on the way, not nearer the mouth. Simulated from 516 starts in a patch of 9 yd: over 3 s in the fire
in 82, 468 before, no beam within 2.9 yd. The reason to walk: 9k a tick, once a second.

**The reader.** Rows for all four. A tank dead again within 5 s of his last death counts once (28 bursts, 34 before).

**Not mended.** His tank's burst: no one thing found, see State. The rest of the Cleave deaths come as he turns.

**The analyst's report, checked.** Wrong: "he is free to others 2 s after a tank holds him" as the cause of the deaths at 50% and of C's opening (the other tanks
and the spent taunt are); "C's death knight inside is likely its shortfall" (deaths 10, 11 and 10). Right: C is not too slow.

**Places:** none new. **Shared code:** none.

**Next 60 pulls at 25H must show** (`--ahead --window`)

| Change | Figure | Round 13 | Must show | Back if |
|---|---|---|---|---|
| 1 | dealers stopped for corporeality | 73 s | 55 s | over 81 s, or over 20 s inside |
| 1 | step 7 or higher in phase three | 9.3% | 7% | over 10% |
| 1 | Tail Lash inside | 0.35 a minute | the same | over 0.6 |
| 2 | another tank took him, first 20 s: pull, 50% | 8; 22 of 58 | 2; 4 | 8 or 22 |
| 2 | killed by his swings in the 20 s after 50% | 11 | 3 | 11 |
| 2 | outside tank dead within 25 s after 50% | 2 of 58 | the same | over 1 in 10: the healers' 2.5 s go, the tanks' 12 s stay |
| 3 | Cleave deaths under a tank; on a walk | 43; 24 | 20; 5 | 43 or 20 |
| 3 | ranged casting lost to `rs halion stand` | 83 s | the same | over 95 s |
| 4 | stays of 4 ticks or more; dead there | 29; 17 | 8; 8 | 29 or 17 |
| 4 | beams hit | 0.03 a minute | the same | over 0.07 |
| all | 25N | 30 of 30 | the same | under 28 |
| none | tank dead in one burst before 8:00 | 26 | 15 | no limit, watched |

## Round 15 (build `ec1f000a6`, judged in round 16)

**Read.** The 60 pulls of round 14 at 25H beside the 60 of round 13, the brief and the analyst's report.

**Round 14 stays.** 21 kills of 60 (22), 25N 30 of 30, median 7:14 (7:28). Two of its limits broke, both mended here.

| Figure | Round 13 | Round 14 | Limit | |
|---|---|---|---|---|
| another tank took him, first 20 s: pull, 50% | 8, 22 | 0, 0 | 8, 22 | met |
| killed by his swings in the 20 s after 50% | 11 | 16 | 11 | **broken**, 1 |
| outside tank dead within 25 s after 50% | 2 of 58 | 3 of 60 | 1 in 10 | met |
| Cleave deaths under a tank; on a walk | 43; 24 | 36; 7 | 43; 20 | met, aim 20 missed |
| patch stays of 4 ticks or more; dead there | 29; 17 | 4; 5 | 29; 17 | met |
| dealers stopped for corporeality | 73 s | 9 s | 81 s | met |
| step 7 or higher in phase three; first tank dead there | 9.3%; 6 of 37 | 19.9%; 10 of 41 | 10%; 12 | **broken**, 2 |
| Tail Lash, beams hit, a minute | 0.35, 0.03 | 0.18, 0.04 | 0.6, 0.07 | met |

The spare tanks' 12 s are not what the dealers pay for: no turn began with a spare tank.

**1. A dealer brings his threat out of the twilight realm.** 37 turns on a dealer in the 20 s after 50% (25 in round 13), 11 of them before he had cast anything at Halion.
Damage on one dragon is dealt again to the other by the same attacker (`SPELL_COPY_DAMAGE`), and it makes threat there once he stands in that realm. So a bolt in flight or a
dot still ticking on the inside dragon counts outside, and the hold on casting cannot stop it.

- Seven turns came 0.7 to 2.4 s after 50%, by 7 to 20k, before the tank had any threat. They cost him his taunt.
- A mage's Ignite adds up while he crits: each crit pushes the tick 2 s back. It pays 45 to 190k in one tick, about 2 s after his last crit. 20 such ticks fell within 4 s of leaving (8 in round
  13), against 13k that the tank had dealt. 11 turns were mages, 6 of them died.
- 22 turns were warlocks, 5 died: four of the early ones, the rest at 4 to 19 s by what they cast outside. Only the second taunt and a taunt not spent before help there.

*Change.* Dealers who go out stay on the inside dragon until the tank outside has held Halion (`WaitsForOutsideTank`), 8 s at most. Hunters and rogues with a redirect ready go at once, for it is the tank's best early threat (two early turns were hunters). A mage with 20k or
more a tick stops casting and waits at the exit until the Ignite is gone (`WaitsForIgnite`). Nobody waits when the next volley would close the way. The dealer who waited longer *outside* was turned down in round 14; this one goes on
casting, and the new evidence is where the threat comes from.

*Second taunt.* Death follows a turn by 0 to 1.4 s with the taunt spent. A paladin who tanks a dragon now casts Righteous Defense on the victim: no global cooldown, 8 s, 40 yd (`GetHalionDefended`). By the
recorded turns it was in time for 8 to 10 of the 16; it was never cast before.

**2. The dealers turned back to Halion too late.** 52 of the 56 first stays at step 7 had the inside ahead. Over a whole pull the two sides are level (75 and 69k a second), but each wave takes the outside dealers for 20 to 30 s: checks went up in 65, 82 and
39% of cases 0-10, 10-20 and 20-30 s after a wave, 8% later. With the seventh dealer inside the steps swing round 5.7 (5.0 to 5.4 before), and the
rules only answered at 6 and 7. *Change:* no Ember for outside dealers from step 5, every second ranged off a held Inferno from 6; the cap at 4 stays.

| Replay of the checks | step 7 or higher | step 3 or lower | ranged on Embers |
|---|---|---|---|
| as it was (recorded 18.6%) | 20% | 1.5% | 22.9k a second |
| all three one lower | 5.6% | 2.2% | 14.4k |
| **5 and 6, cap at 4** | 5.7% | 2.9% | 11.6k |
| Embers only | 13% | 2.3% | 10.9k |
| Inferno only | 7.8% | 1.7% | 32.2k |
| one melee out, one ranged in | 17% | 1.6% | |

471's split stays: another split does less than the thresholds.

**3. Not built: B's paladin outside, its warrior inside.** Tanks lost a minute of holding were 0.36 (warrior outside) and 0.00 (paladin inside) in B, elsewhere 0.23 (paladin outside)
and 0.12 (warrior inside), so 0.35 for 0.36. See Open questions.

**The reader.** Three lines (`left_row`): dealers turned on in the first 7 s, when they left and big ticks after it; Righteous Defense; tanks lost a minute by dragon and class.

**The analyst's report, checked.** Wrong: that the dealers dealt their 46 to 240k to Halion before a turn (much of it fell on the inside dragon), and that the cause can't be found in the traces. State's "12 holder deaths for 21" by the swap does not
come out again.

**Places:** none new. **Shared code:** none. **New probe names:** none; `hal.hold` `opener` inside is now a mage waiting for his Ignite.

**Next 60 pulls at 25H must show** (`--ahead --window`)

| Change | Figure | Round 14 | Must show | Back if |
|---|---|---|---|---|
| 1 | killed by his swings in the 20 s after 50% | 16 | 6 | 11 |
| 1 | pulls a dealer had him: first 7 s, first 20 s | 20, 30 | 8, 18 | 20, 30 |
| 1 | ticks of 45k within 4 s of leaving | 20 | 4 | 20: the Ignite wait goes |
| 1 | dealers leave, median | 3.6 s | 5 s | over 7 s |
| 1 | Righteous Defense | none | 10 casts | none: the node does not fire |
| 2 | step 7 or higher; first tank dead there | 19.9%; 10 of 41 | 7%; 5 | 10%; over 12 |
| 2 | dealers stopped for corporeality, outside | 9 s | 40 s | over 73 s |
| 2 | health an Ember took in phase three | 1.37 | 1.45 | over 1.50 |
| 2 | Infernos that killed three or more | 40 | 40 | over 50 |
| all | 25N | 30 of 30 | the same | under 28 |
| none | tank dead in one burst before 8:00 | 31 | 15 | no limit, watched |

## Round 16 (build `ec5f27c32`, judged in round 17)

**Read.** The 60 pulls of round 15 at 25H with the reader's new lines, and the plan `plans/halion-r16-tactics.md` from the 240 pulls of rounds 12 to 15.

**Picked.** Tanks die in phase three, outside most, because the outside dragon stands at step 6 or higher for half of it since 471, and because he is weakened only by what the
tanks do themselves.

**1. The inside slows down when the outside dragon grows.** At outside step 6 one in three inside dealers stops, at 7 or higher two in three (2 and 5 of 7), nobody where fewer than three live
there. The burn ends it. It replaces the stop at inside step 2. Paladins and rogues stop last, or Judgement of Light and Expose Armor would end with every stop (this order is not
in the plan). Replayed with these numbers over round 15: tank deaths a minute 0.329 to 0.268, step 7 or higher 11.9 to 3.8%, damage in phase three 7% less; over round 14 0.377 to
0.315 and 20.3 to 12.5%.

**2. A warlock keeps Curse of Weakness on Halion**, one a realm, in every phase, not under a warrior tank; inside once more at 52%. It is an own action in Halion's folder: the class
action casts only at the current target, and he shoots Infernos and Embers for 20 to 30 s a wave. Three things the plan left out:

- "curse of agony on attacker" is blocked too: it picks any attacker without his Agony, the dragon included, and would throw the curse off.
- A destruction warlock is never picked. He keeps Curse of the Elements, 13% for all casters.
- The dragon counts as weakened by any aura that lowers his attack power, so the list needs no names.

*Checked first.* Spell group 1062 (Demoralizing Shout and Roar, Vindication, Curse of Weakness) has stack rule 4, the strongest stays: `Unit::IsHighestExclusiveAuraEffect` takes a weaker one off
when the stronger lands and refuses the weaker when it comes second. Shout 411, Roar 411, the curse 478, Vindication 574 at level 80. The curse's 5% armor shares a group with Faerie Fire under rule
3, so both auras stay and the larger counts. Halion's mechanics mask 1301708542 is on all eight entries, both dragons in four sizes; the curse has no mechanic, so nothing refuses it.

By round 15's gaps he casts six to nine times a pull, about five of them in phase three, each time Vindication has run out. Gaps of a median 7 to 9 s shrink to the first 1 to 2 s, which
leaves the dragon weakened about 93% of the time; aim 85% for his walks and casts.

**The plan, checked.** Its "now" figures come out of the reader (step 7 or higher 12.8%, stopped 3 s, weakened 61, 0 and 79%, outside 0.28 a minute), but 47 pulls lose a tank, not 46. Its replay
stops dealers for about 150 s a pull, not 190. It also wanted change 1 at 25H only. Decision 30 allows that only for a mechanic that exists nowhere else, and corporeality
exists in every size, so the stop runs everywhere: with 9 dealers inside at 25N three or six stop, with 3 at 10N one or two, with 2 at 10H none. Only 25H was replayed.

**Places:** none new. **Shared code:** none. **New node:** `rs halion curse`.

**Next pulls must show** (`--ahead --window`, 60 at 25H)

| Change | Figure | Round 15 | Must show | Back if |
|---|---|---|---|---|
| 1 | a dragon at step 7 or higher | 12.8% | 6% | 12% or more |
| 1 | dealers stopped inside | 3 s | 150 s | over 280 s |
| 1 | median kill | 7:15 | 7:35 | over 7:45, or 3 pulls at the Berserk with 20 up |
| 1 | Light and an armor debuff inside, phase three | 94%, 76% | the same | under 80%, 60%: another order of who stops |
| 2 | outside dragon weakened, phase three, paladin tank | 61% | 85% | under 70% |
| 2 | inside dragon weakened, phase two, death knight tank | 0% | 80% | under 50% |
| 2 | outside dragon weakened, phase three, warrior tank | 79% | 79% | under 72% |
| 2 | Curse of Weakness casts a pull | none | 7 | none: the node does not fire |
| both | pulls losing a tank in phase three before 8:00 | 47 | 40 | over 48 |
| both | outside tanks lost a minute held | 0.28 | 0.21 | over 0.30 |
| none | Cleave under a tank, dead | 49 | 38 | none, it follows the tank |
| all | 25N | 30 of 30, 4:24 | 30 of 30 | under 30, or a median over 4:44 |
