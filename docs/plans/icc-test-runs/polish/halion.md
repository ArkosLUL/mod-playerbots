# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each, design
A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 1, on the first pulls (25N, `0cbe79887`).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk after
8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two on
heroic turn through the middle every 29 s, 42-48k every 0.3 s on heroic. **What kills a normal raid is the dragon's mouth**:
his Cleave (9 people within 10 yd of the victim, front half) and breath take whole groups once he turns or stands
somewhere else than the raid was placed for. A dragon turns when his tank walks round him, moves when his tank gets
20.8 yd away, and turns on a damage dealer when his tank dies.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `0cbe79887` | 1 each (3 more spoiled by a 10 s server freeze) | wipes at 34%, 26%, 49%, 31-33 deaths |
| 25H, 10N, 10H | none | 0 | never pulled |

`--guide` there: beams, meteors and home outside pass in all three; cones, carriers and the external at the entry fail in
all three; home inside fails in A, the loose dragon in B.

**Open failures, ranked by pulls missed (25N)**

1. Cleave and breath on others: 6 of 6 pulls, 123 of 184 deaths. Three causes, two fixed in round 1 (the twilight
   tank's late walk, the dragon off home), the third is question 1 (the dragon of a dead tank).
2. The twilight tank enters without his external: 6 of 6, he died 3 s later in A. Fixed in round 1.
3. A Combustion carrier not clean in time, or his blast on hunters: 3 of 3 valid pulls. Fixed in round 1.
4. Heroism in one realm only: A (Exhaustion carried outside). C has one shaman alive by then, which is the design.
   Fixed in round 1.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works in every pull that got to the change; no composition lost time by it |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | need heroic, not seen yet |
| 1 | twilight tank stands for the next volley from the end of the last | next build |
| 1 | either dragon led home once and stopped there, raid placed for home meanwhile | next build |
| 1 | HoTs 6 s and external 2 s before 75%, healers in 1 s after the tank | next build |
| 1 | carrier slot 13 yd from others and in a dispeller's reach | next build |
| 1 | Heroism waits until those leaving the realm have left | next build |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`)

- Pulling back to a fixed spot 20 yd past home from 3 yd off (the old rule): the running dragon follows the tank past
  home and never rests there, up to 15 yd off for 12 s and led again and again.
- Leading home without the stop: same, he runs into the tank.
- `WALK_KEEP` at 3.0 yd with the dragon 3-5 yd off home: beams pass 2.4 yd from members; 3.4 keeps 2.5 yd.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers**; the raid needs about 230,000
damage a second at 25 and 42,000 at 10. 4: tanks and healers as above. 10: Heroism in phase three, one per realm. 15:
Death Grip, the druids' shift and the cooldown hold.

**Open questions**

1. When a dragon's tank dies, the dragon turns on a damage dealer or healer who stands in the group, and his mouth points
   at everybody there until another tank taunts him. In one pull (B, 3:33-3:36) one breath then killed nine people, in
   another (C, 3:22-3:32) five died that way. Should the player the dragon turns to, when he isn't a tank, run to where
   the tank stood until a tank has the dragon? He probably dies either way, the others live. **Recommended: yes**, in
   both realms and on every size.

**Figures still open.** Heroic: the 25H swing (35k estimated) and Ember health (263k). Any size: the marker's facing against
its arms, the beams' speed, whether a carrier's death leaves a patch, how far Combustion throws.

## Round 1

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
