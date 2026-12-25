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
