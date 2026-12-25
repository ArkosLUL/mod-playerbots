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
