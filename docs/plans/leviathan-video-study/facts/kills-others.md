# Flame Leviathan 25, four towers: kills seen from siege engines, choppers, riders and a healer, plus two guides

Thirteen kills and two guides, all 25 players with all four tower buffs on him. Frames: `D:/OBSRecordings/leviathan-study/frames/<id>-MMSS.jpg`, video
time. **Inference** = not shown directly. **Estimate** = read off a camera or worked out. "Gap" = end of one Systems Shutdown to the start of the next.
Ours for comparison is [ours](ours.md): 4:23, two riders a wave, gap 39 s, 4.3 stuns, 5.4 of 10 stacks, 1.6 of 5 guns empty. Demolisher kills are in
[demolishers](kills-demolisher.md).

## TLDR

1. **The gun never stands empty, because every throwing demolisher has two gunners.** They take turns: one is on the boss, the other holds the gun. Shown
   in five raids and taught by TankSpot. The extra seats come from leaving one or two choppers and a siege engine or its gun empty.
2. **The partner is back before the next throw, not after it.** He is picked up in the stun, sits on a chopper beside his demolisher, and takes the gun
   the moment the other one loads. So the next wave loads 2 to 6 s after he wakes. Vodka had no partners and waited 10 to 38 s for its last rider.
3. **Two teams of three give a 21 s gap, the shortest seen** (ten stuns, 47% of the fight). The one raid that threw the same three every wave had 41 s, like
   our 39 s. Partners alone don't shorten the gap: two raids with pairs had 46 s (slow on the turrets) and 56 s (late launches). They keep the gun manned.
4. **Choppers are taxis in the stun and corner killers between stuns.** Three or four are manned, each tied to one demolisher. One raid used a chopper
   only for tar and horn in a corner. A crate carried on the back seat was seen once.
5. **A chased vehicle drives along the wall, and the raid stays in the middle, so he stays in everybody's range.** A chased demolisher either turns round
   for about 1.5 s, throws and turns back, or throws nothing and loses its stack.
6. **Nobody throws sideways or backwards, and a player can't.** The barrel leaves along the hull's front: the driver's bar only has aim up and aim down.
   Throwing at any angle would be something only a bot can do.

## 1. The raids

Kill time runs from the pull. Damage a second is his health over that time. Gear and buffs differ a lot, so **compare gaps and habits, not kill times**.

| Id | Camera | Server, date | His health | Kill | M dps | Stuns | Gap, median |
|---|---|---|---|---|---|---|---|
| `Z7FJb2jiCPY` | siege gunner | private, Whitemane 3.1, 2021-06-12 | about 700M (Inference) | 6:41 | 1.75 | 10 | **21 s** |
| `i2becZ3qPi4` Method | siege driver | retail, 2009-07 | 268.9M | about 3:55 (Estimate) | 1.1 | 5 | 28 s |
| `ooze-fl` | siege gunner, raid leader | Classic, 2023-02-03 | 331M | 5:36 | 0.99 | 6 | 31 s |
| `FMvu-LM8pkM` Reset | chopper | Classic, 2023-02-24 | 331M | 4:25 | 1.25 | 5 | 35 s |
| **ours, window 230** | | | 268.9M | 4:23 | 1.0 | 4.3 | **39 s** |
| `ML-OUyWa2h0` Vodka | demolisher driver (healer) | retail, 2009-05 | 354M | 6:05 | 0.97 | 6 | 41 s |
| `ndc18Vs54R4` | siege gunner (healer) | Classic, 2023-02-15 | 330.8M | 5:02 | 1.10 | 5 | 41 s |
| `p8WZqA_d8pw` | chopper | Classic, 2023-01-30 | 331M | 4:48 | 1.15 | 4 | 44 s |
| `SA_x4T8vJqg` | thrown priest | private, 2012 | 354.4M | 3:48 | 1.55 | 3 | 46 s |
| `starkadal` | siege driver | Classic, 2023-04-30, late gear | 331M | 3:10 | 1.75 | 3 | 37, 58 s |
| `brae-fl` | chopper | private, Warmane, 2026-06 | 268.9M | 4:56 | 0.91 | 4 | 53 s |
| `h82KE2d-5l4` | thrown moonkin | Classic, 2023-02-24 | 331M | 4:54 | 1.13 | 3 | 56 s |
| `9QGdN_MAnxU` KoK | siege driver | retail, 2009-06 | 268.9M | 4:09 | 1.08 | 3 | 58 s |
| `XGgFagQ_60o` Ego | siege driver | retail, 2009-07 | 268.9M | 4:47 | 0.94 | 3 | about 60 s (Estimate) |

- `XGgFagQ_60o` plays about 1.4 times too fast (Inference: a 95 s buff runs out in 68 s), so its times are converted. Kill time from its boss mod
  (`-0336`).
- Number of stuns does not decide the kill time: `starkadal` won in 3:10 with three stuns on better gear, `Z7FJb2jiCPY` needed ten for its health pool.

## 2. Seats and throws

### Who sits where

| Raid | Siege engines | Demolishers | Choppers | Riders a wave | Evidence |
|---|---|---|---|---|---|
| Reset | 4 (7 people) | 5: five drivers, **four pairs of gunners**, one single gunner | 4 | 4 | seat plan `FMvu-LM8pkM-0012` |
| Z7 | 5 (9 people) | 5 with **13 people** | 3 | 3 | raid grid names each player's vehicle, `Z7FJb2jiCPY-0024`, `-0025` |
| TankSpot | 4 | 5 | 4 | 3, first wave 4 | text and `JvraP9VCkyk-0125`, `-0135` |
| ours | 5 (10) | 5 (10) | 5 | 2 | |

TankSpot at 1:22: "5 demolishers but only 4 siege engines and choppers", which leaves "3 extra players who we can cycle for launches". No raid flew
gunners off without a plan for the gun except Vodka, as far as seats can be seen.

### One full cycle

1. **He wakes, the gunner loads.** TankSpot at 2:53: the gunner waits for the end of the stun, since a loaded player locks the demolisher's weapons. The
   game says so itself, "Weapon systems offline until launched" (`ML-OUyWa2h0-0022`), and our server does the same (Passenger Loaded 62340). A Reset
   gunner on voice at 1:26: "Don't load in too early because now I can't keep the stacks up".
2. **The partner jumps from the chopper to the gun** in the same second (TankSpot at 3:11; `h82KE2d-5l4-0151`, `-0153`; `SA_x4T8vJqg-0059-0114-sheet`).
3. **The riders kill the turrets and fall off** 3 s into the stun.
4. **A chopper waits under him**, takes the rider, and parks on top of the demolisher until the next load. TankSpot at 2:39: it stays there until the
   passenger has moved over.

| Raid | Rider's way back, seconds after the stun starts | Back on a gun |
|---|---|---|
| Reset | chopper waiting at 1, rider on it at 10, at the demolisher 14 to 16 (`-0028`, `-0038`, `-0043`, `-0124`, `-0131`) | at the next load |
| Z7, 24 returns of six riders | in a vehicle again after 18 to 38, **median 24** (raid grid, `-raidgrid-sheet`) | at the partner's load, about 24 |
| `SA_x4T8vJqg` | walks, at his demolisher after 14 (`-0100`, `-0105`) | 28, as the partner loads |
| `h82KE2d-5l4` | lands beside a chopper at 10, at the demolisher 21 (`-0140`, `-0148`) | 27, as the partner loads |
| `brae-fl` | on the chopper at 6 to 8, dropped at 16 (`-0056`, `-0102`, `-0106`) | not seen |

**The return is no faster than ours could be. It costs nothing, because somebody else has the gun meanwhile.** Our thrown gunner's demolisher is without
him for a median 46 s ([boss doc](../../../raids/ulduar/flame-leviathan.md)).

### Teams

- **Z7: two fixed teams of three.** Druid, warlock and death knight fly waves 1, 3, 5, 7, 9; warlock, shaman and druid fly 2, 4, 6, 8, 10. Read off the raid
  grid for all ten waves. First stun 17 s after the pull.
- **Reset: a pair on each of four demolishers**, all casters: mage and warlock, moonkin and warlock, warlock and shaman, moonkin and mage. The fifth
  demolisher never throws. After waking the first rider lands in 6 to 10 s, the turrets need 23 to 39 s more.
- **`SA_x4T8vJqg`: two riders a wave from two pairs**, the same number as ours, and no gun empty. Its gap is still 46 s: the turrets take 35 to 40 s.
- **`h82KE2d-5l4`**: pairs too, but the second wave lands only about 21 s after he wakes (his "unauthorized entity" yell at 2:08, `-0148-0218-sheet`) and
  needs 34 s for the turrets, so 56 s.
- **`ooze-fl`, voice**: 1:04 "passengers in the catapults have changed over", 1:12 "from the mopeds change into the catapults", 2:26 "mopeds, pick up the
  people". At 4:14 only one moped was left, and the next gap grew to 43 s.
- **Vodka: the same three mages every wave.** First landing 7 to 14 s after waking, the last load 10 to 38 s after waking, because everybody has to come
  back first (`ML-OUyWa2h0-0110`). Gaps 31, 52, 49, 41, 41 s.
- TankSpot adds a **fourth rider in the first wave only**, from a demolisher without a partner, and keeps the two best geared demolishers out of the
  rotation.

| Riders a wave | First landing to stun |
|---|---|
| 3, high damage (Z7, first wave) | 12 s |
| 4 (Reset) | 23, 29, 23, 39 s |
| pairs (`h82KE2d-5l4`) | 26, 34 s |
| 2 (ours, from the second landing) | 29 s |
| 2 (`SA_x4T8vJqg`) | 40, 37, 35 s |

### What that would mean for us (Estimate, not in any video)

- **Our "four riders at once is break-even" assumes two more empty guns.** With partners no gun is empty, so that result does not cover this scheme.
- Two riders a wave from two pairs need **two extra gunners**. Four choppers and one siege gun less, or three choppers, frees them. The waiting partner
  sits on a chopper's rear seat, which our bots already ride. Five chopper drivers deal 1.1% of our damage, five siege guns 7.6%.
- With our measured losses (0.57% a second in a stun, 0.30% outside) a gap of 30 s instead of 39 s is worth about 10 s, a gap of 21 s about 20 s. That is on
  top of the "gun always manned" replay (4:09 against 4:29). The sure part is the manned gun: more riders did not always mean faster turrets, Reset's four
  took as long as our two.
- The risk: a fixed pair breaks when one of the two dies. Reset needed a "new driver" at 1:01 and "a new person" at 2:43 on voice and
  its last gap grew to 46 s.

## 3. What choppers are for

| Raid | Manned | What they do |
|---|---|---|
| Reset (`FMvu-LM8pkM`) | 4, each marked to one demolisher | taxi in the stun, then Sonic Horn on plants near its demolisher (0:44 to 0:55, 1:44 to 1:56) |
| `brae-fl` | not counted | taxi, then waits at a Freya corner and horns each wave as it spawns (`-0118`), once a crate ferry |
| `p8WZqA_d8pw` | not counted | never carries anybody: tar and horn in one corner all fight |
| Z7 | 3 | three taxis, one per throwing pair (Inference, from its on-screen assignment note) |
| TankSpot | 4 | "watch for their assigned player", quick heal on board, often dead before the end |

**One minute of a taxi** (`FMvu-LM8pkM`, stun 0:27 to 0:47): 0:28 stands under him; 0:37 rider on board; 0:41 at the demolisher, voice "get close to the
demos"; 0:43 voice "load yourselves in now"; 0:44 to 0:55 horn on plants; 1:17 voice "choppers, pick up"; 1:25 second rider on board; 1:29 "five seconds
for choppers to be at the demolishers"; 1:31 there.

**One minute of a corner killer** (`p8WZqA_d8pw`): 0:39 tar on the ward's green beam before anything has spawned (`-0039`); 0:45.5 first horn; 0:47 another
vehicle's shell lights the tar (`-0047`); 0:55 the wave is dead (`-0055`). Same again at 1:22 and at 1:42 (`-0142`). It dealt 6.9M in the whole fight, nearly
all of it on plants (Inference), which is about 2% of his health.

**Grab Pyrite:** one raid, twice. `brae-fl` 2:45 takes a crate onto the rear seat (`-0245`, `-0247`), 2:49 stands at the demolisher (`-0249`), and does it
again 2:51 to 2:56 (`-0254`). Everybody else lets the gunner's hook do it.

## 4. What siege engines do

| Style | Raids | Plants |
|---|---|---|
| All at his nose and side | `starkadal` (five in a row, `-0204`), KoK (`-0105`, `-0234`), Method (`-0112`, `-0216`) | come to them, die to Ram and splash |
| One engine parked at one corner | Z7, Ego, `ooze-fl`, animated guide | die at the spawn point |
| Middle of the room, gunner turns to the corner | `ndc18Vs54R4` | 5 to 10 s of cannon a wave |

- **Parked in a corner:** Z7's gunner hits a fresh wave for 68,000 to 76,000 a shell, then drives out to shoot him during the stun and returns before the
  next wave. `ooze-fl` needs 5 to 6 s of cannon a wave and also joins the stun. Ego's engine never leaves its corner, not even in a stun, and dies there
  (`XGgFagQ_60o-0040`, `-0140`, `-0228`, `-0318`).
- **Turning the gun:** `ndc18Vs54R4` stays near him and turns only the cannon at 0:46, 1:21, 1:56, 2:21, 3:01, 3:26 and 4:06. One shell does 417,000 to
  a fresh wave of four (`-0220`). That is 5 to 10 s out of each 32 s.
- **In the stun** `starkadal` puts all five at his flank. Raids of this style had the fastest kills at 331M and 268.9M, but also the best gear or the most
  practised raid, so the videos do not prove the style itself is faster.
- **Interrupts:** KoK and Method always have several engines near enough for Electroshock, sometimes two at once (Method 2:16). `brae-fl` had none free at
  2:53, voice: "Someone needs to go and interrupt. We can't, because of fire".

**One minute of a parked engine** (Ego, video time): 0:30 at the corner; Ram each time a wave comes up, 21,000 to 24,000 on every plant; Steam Rush back
into place; Electroshock on a plant or him when he passes; shield against the barrage. It repeats that until 3:17.

## 5. The chase

| Chase | Vehicle | Path | Where he and the raid are |
|---|---|---|---|
| Vodka 3:05 to 3:36 | the camera's demolisher | west wall, middle to the north-west corner | he is 10 to 20 yd behind or beside (Estimate), the raid past him |
| Z7 6:31 to 6:54 | the camera's siege engine | south along the east wall | he is 25 to 30 yd off (Estimate), the raid all round him in the middle |
| `h82KE2d-5l4` 2:22 to 2:41 | the camera's demolisher | north along the west wall | he comes to about 15 yd (Estimate), the raid east and north of him |
| KoK 3:28 to 4:18 | two others in turn | north half, then south-east | the cluster moves with him, a third of the room at most (Estimate) |

Paths every 4 to 5 s, from the minimap (room = its open floor, west wall 0, east wall 1; Estimate):

| Vodka, demolisher | 3:03 | 3:08 | 3:13 | 3:18 | 3:23 | 3:28 | 3:33 | 3:38 |
|---|---|---|---|---|---|---|---|---|
| place | in the group | west side | at the wall | wall, north | wall, north | wall, north | near corner | in the corner |
| raid from it | round it | north-east | east | east | south-east | two beside it | two beside it | one beside it |

| Z7, siege engine | 6:28 | 6:32 | 6:36 | 6:40 | 6:44 | 6:48 | 6:52 | 6:56 (stunned) |
|---|---|---|---|---|---|---|---|---|
| across the room | 0.75 | 0.8 | 0.85 | 0.9 | 0.95 | 0.95 | 0.85 | 0.7 |
| raid | west, close | west | west and south | all over the middle | middle | middle | middle | round him |

Sheets: `ML-OUyWa2h0-chase1-sheet`, `-chase2-sheet`, `-chase-map-sheet`; `Z7FJb2jiCPY-chase-sheet`, `-chase-map-sheet`; `h82KE2d-5l4-chase-map-sheet`;
`9QGdN_MAnxU-map-0326-0418-sheet`.

- **Does it pull him away?** No, in these four (read off the minimap, Estimate). The chased one runs along the edge, he cuts the corner inside it, and the
  raid in the middle keeps its range. The animated guide shows the same: the chased vehicle goes round the edge, the rest stay inside (`MATW4YM5R2U-0442`,
  `-0550`).
- **Does a chased demolisher keep its stack?** Mixed. Vodka's threw its last boulder at 3:06, nothing for 31 s, lost its stack and hit again at about 3:40;
  its tank was at 0% till 3:31 as well (`-0322`, `-0333`). `h82KE2d-5l4` kept throwing the whole chase and pulled a crate about every 7 s from a row
  lying along the wall. The guide at 4:57: a chased demolisher "can do double takes to keep up the stacks ideally, or they can just ride it out".

### Which way does the front point when a chased demolisher throws?

| Case | Front when the barrel leaves |
|---|---|
| `h82KE2d-5l4` 2:27.8 to 2:29.5 | **turns round to him, throws at 2:28.5, turns back**: about 1.5 s in all (`-0226-0230-sheet`) |
| `h82KE2d-5l4` 2:34.0 to 2:35.3 | the same again, about 1.3 s (`-0234-0235-sheet`) |
| `h82KE2d-5l4` 2:39.5 to 2:42 | stays turned to him, two or three barrels straight ahead from about 15 yd until the stun (`-0239-0242-sheet`) |
| Vodka 3:06 | straight ahead, before it turns away (`-chase1-sheet`) |
| Vodka 3:06 to 3:37 | front away from him, **no throw at all** (`-0322`, `-0333`) |
| Vodka about 3:40 | straight ahead, after turning round (`-chase2-sheet`) |

- No throw to the side or rear and no driving backwards while throwing in any case I could see. Dodging a beam with a throw was not caught on camera.
- **A player can't do it.** The demolisher's bar has two aim buttons, up and down, and none for left and right (`ML-OUyWa2h0-0309`, left of the boulder
  button). The yellow aim marker always lies in line with the hull (`-0322`, `-0328`).
- **Checked against our data:** Hurl Boulder 62306, Hurl Pyrite Barrel 62490, Mortar 62634 and Throw Passenger 62324 all use target type 89, a path given by
  height angle and speed. Our server accepts any landing point the client sends, so it would not stop a bot. That a player's client only sends points in
  front is Inference from the bar and the marker.
- So the honest version of "throw at any angle" is the turn: **1.3 to 1.5 s from turning to him to driving on, once per 8.4 s refresh**. Our `ThrowInPassing`
  avoids exactly that turn today. Whether a hull at our speed can afford it in front of him needs a replay.

## 6. The adds of Freya's tower

- Killed in the corner they spawn in or on the way to him; never held, never ignored. A wave every 32 s, as on our server.
- Best single trick: **tar on the beam before the wave appears, any shell lights it, horn on top**, dead 10 s after the spawn (`p8WZqA_d8pw`). The animated
  guide gives the same recipe and says tar does nothing to him (`MATW4YM5R2U-0104`).
- Cheapest: one cannon, 5 to 10 s a wave, without the engine leaving him (`ndc18Vs54R4`).
- `brae-fl`'s leader calls "kill the trees, the plants, the adds" several times: they do get forgotten.

## 7. The beams

- **Hodir:** a frozen vehicle shows up in at least four raids (`p8WZqA_d8pw-0127`, `starkadal-0116`, `-0324`, `ML-OUyWa2h0-0223`). In `p8WZqA_d8pw` it is the
  chased one (Inference, from the purple marker), stands in ice from 1:25 to at least 1:32, and he drives up to it (`-0122-0132-sheet`). Nobody freed it at
  once.
- **How to get free:** Reset's chat before the pull, "pls unfreeze people"; `ooze-fl`'s chat (`-0004`), the passenger of a frozen vehicle drops a shell under
  itself; the guide, any gunner's Mortar or rocket. That matches our boss doc: Mortar and Boulder flames free it.
- **Riders on foot** die to beams: `ndc18Vs54R4`'s chat, "jeez got trown straight in blue beam", then "im dead".
- Guide's rule for Hodir's beam: it needs a vehicle to stand still for 3 s, so drive off as soon as it comes near, 9 yd is enough. Thorim's comes once a pull.

## 8. The clock

His health in percent, seconds after the pull, between readings interpolated (Estimate). Sheets `<id>-health-sheet`.

| Raid | 0:30 | 1:00 | 1:30 | 2:00 | 2:30 | 3:00 | 3:30 | 4:00 | 4:30 | 5:00 |
|---|---|---|---|---|---|---|---|---|---|---|
| `starkadal` 331M | 85 | 69 | 53 | 36 | 22 | 6 | dead | | | |
| `SA_x4T8vJqg` 354M | 86 | 71 | 58 | 45 | 34 | 23 | 8 | dead | | |
| Method 269M | 89 | 70 | 54 | 40 | 25 | 17 | 7 | | | |
| KoK 269M | 93 | 81 | 66 | 53 | 38 | 23 | 16 | 3 | | |
| `p8WZqA_d8pw` 331M | 90 | 76 | 65 | 54 | 44 | 35 | 27 | 19 | 7 | |
| `brae-fl` 269M | 92 | 83 | 72 | 62 | 52 | 42 | 31 | 21 | 12 | |
| `ndc18Vs54R4` 331M | 90 | 81 | 71 | 59 | 50 | 36 | 26 | 13 | 7 | dead |
| `ooze-fl` 331M | 91 | 82 | 73 | 63 | 53 | 42 | 31 | 21 | 13 | 7 |
| Vodka 354M | 95 | 83 | 73 | 65 | 59 | 51 | 44 | 34 | 28 | 20 |

Stun starts, video time:

| Raid | Stuns | Gaps |
|---|---|---|
| Z7 (pull 0:22) | 0:39, 1:24, 2:10, 2:58, 3:36, 4:15, 4:54, 5:30, 6:10, 6:54 | 25, 26, 28, 18, 19, 19, 16, 21, 24 |
| Method | 0:59, 1:50, 2:36, 3:28, 4:13 | 31, 26, 33, 25 |
| `ooze-fl` (0:05) | 0:46, 1:35, 2:26, 3:24, 4:11, 5:14 | 29, 31, 38, 27, 43 |
| Reset (0:00) | 0:27, 1:17, 2:13, 3:07, 4:13 | 30, 36, 34, 46 |
| Vodka (0:12) | 0:36, 1:27, 2:41, 3:51, 4:53, 5:55 | 31, 52, 49, 41, 41 |
| `ndc18Vs54R4` (0:06) | 0:42, 1:33, 2:44, 3:36, 4:50 | 29, 50, 31, 53 |
| `p8WZqA_d8pw` (0:12) | 0:54, 1:58, 3:02, 4:09 | 44, 44, 47 |
| `SA_x4T8vJqg` (0:03) | 0:46, 1:52, 2:59 | 46, 47 |
| `starkadal` (0:22) | 0:56, 1:53, 3:12 | 37, 58 |
| `brae-fl` (0:01) | 0:50, 2:09, 3:22, 4:31 | 58, 53, 49 |
| `h82KE2d-5l4` (0:03) | 1:26, 2:42, 3:57 | 56, 55 |
| KoK (0:49) | 1:47, 3:04, 4:22 | 57, 58 |

- **Stacks, read off his debuffs every 15 to 30 s (Estimate, sum over five demolishers divided by five):** Vodka 5.3, `ndc18Vs54R4` 7.4, `brae-fl` 9.3; KoK
  five times ten between two stuns (`-0336`); Z7 five times ten 56 s after the pull (`-0118`). Of the three averaged, only Vodka, the
  raid without partners, is as low as our 5.4.
- **In the 20 s stun:** demolishers throw everything, siege engines drive to him, choppers fetch riders. The guide at 5:57: about 10 of the 20 s go to
  fetching.
- **Losses:** Reset lost at least five of its gunners by the end, Ego many players; `starkadal` had one death by 3:24 (`-0324`). Mostly riders on foot
  (Inference). Vehicles lost could not be counted from one camera.

## 9. What the guides teach

| Point | TankSpot (`JvraP9VCkyk`, 2009) | Animated guide (`MATW4YM5R2U`, 2023) |
|---|---|---|
| First launch | at the pull, four riders | all demolishers build ten stacks first, then a countdown and all launch |
| Riders | two teams of three: two ranged and one who can heal, mages best since they Blink back | melee work, ranged can help on the next turret |
| Gun meanwhile | the partner from the chopper | driver alone holds the stack until the gunner is back (5:37) |
| Choppers | taxi near him, then on top of the demolisher | one in each corner, tar stacked and lit |
| Siege engines | interrupt "the moment he casts Flame Vents" | three in corners, the interrupter about 25 yd off him |
| Pyrite | space barrels out with boulders when short, throw faster in a stun | siege gunner shoots lifts when short, him otherwise |

The two disagree on the first launch. Z7 and `SA_x4T8vJqg` launched at the pull (riders on him 3 to 5 s after it) and had their first stun at 17 and 43 s;
Vodka 24 s; Reset 27 s; `h82KE2d-5l4` built up first and had it at 83 s.

## 10. Left open

- **Where the partner waits when there is no chopper.** In `SA_x4T8vJqg` he is on or right behind his demolisher for 14 s with the gun taken; the picture does
  not show whether he sits (`-0059-0114-sheet`).
- Seat counts of the other eleven raids. Only Reset and Z7 show all 25.
- Dodging a beam and throwing at the same time: not on any of these cameras.
- How long the turn for a throw takes a demolisher on our server, and whether he gains on it meanwhile.
- How often a frozen vehicle is freed early, and vehicles lost per raid.

## Dropped

`lESR2uGJpAk` (25, no towers), `qyohVIJijzs` (nine players, no towers), `OuG8XKMehIw` and `TdE2zL96iAk` (10 players, `-0354`), `unQ7mS129MM` (its own
description says easy mode; not watched).
