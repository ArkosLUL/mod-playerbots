# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 2, on `3d49bc45e` (13 pulls at 25N, 5 valid and 2 stopped at 25H).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s, 42-48k every 0.3 s on heroic. **What kills a normal raid is the dragon's
mouth**, his Cleave and breath on whole groups once he turns away from his tank. **What kills a heroic raid is the first
dead tank inside**: swings of 34-36k (up to 50k), Cleaves of 22-32k and breaths of 25-39k come so close together that a
full tank dies within 2-4 s, and then the mouth is on the clump.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `3d49bc45e` | 4, 4, 5 | clean 4, 4, 4, kills at 4:42-4:54; one wipe in C (8:46) |
| 25H A, B, C | `3d49bc45e` | 2, 2, 1 | no kill; ended at 58% and 73%, 50% and 55%, 53% |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** Phase one runs at 220-233k a second with a living raid (173k in the pull that lost six at 0:10),
what the berserk asks for (about 230k). At the pace until the sixth death the kill would come at 8:29 (A), 8:46 (B),
7:51 (C): the numbers for the user only count once clean pulls exist.

**Open failures, ranked by cost (25H)**

1. The first tank inside dies 2:59-4:00 in the five valid pulls, and the raid with him. Round 2 spends his buttons
   earlier; the healing side is question 1.
2. The dragon of a dead tank kills the clump: 48 cone deaths in 7 pulls, 0 to 13 a pull. The one
   25N wipe is the same: tank dead at 4:29, six by one breath 3 s later. Round 2 (`rs halion lure`).
3. The outside tank or the first tank dies early: 0:02.5 (then a Cleave killed eight at 0:10), 4:40. Round 2.
4. Walking inside for nothing. Round 2.
5. Beams on rogues in Killing Spree: 11 of the 14 beam hits of all 20 pulls. Round 2.
6. A Combustion patch in the clump's way: seven died in ten seconds in one 25H pull (A). Round 2.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | seen working on 25H, no cost found |
| 1 | twilight tank stands for the next volley from the end of the last | works: 12 of 13 at 25N have at most 2 cones on others with a tank on him |
| 1 | either dragon led home once and stopped there | works: home 6-7 s after one lead 13 of 13, 6-8 s on heroic |
| 1 | HoTs 6 s and external 2 s before 75%, healers in 1 s after the tank | works on 25N (13 of 13); on 25H missed in 3 of 5 |
| 1 | carrier slot 13 yd from others and in a dispeller's reach | works: no carrier over 12.5 s |
| 1 | Heroism waits until those leaving the realm have left | works: both realms 13 of 13 |
| 2 | the lure, tank buttons on 25H, constant beam speed, shorter walks, no Killing Spree at volleys, walks inside go round patches, the survivor goes in | next build |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`)

- Pulling back to a fixed spot 20 yd past home from 3 yd off (the old rule): the running dragon follows the tank past
  home and never rests there. Leading home without the stop: same, he runs into the tank.
- `WALK_KEEP` at 3.0 yd with the dragon 3-5 yd off home: beams pass 2.4 yd from members; 3.4 keeps 2.5 yd.
- Measuring the beams' speed over 1 s samples: half of all forecasts for the next volley were off by 7.5° or more, the
  worst by 18.5°. A constant: 2.3° and 7.2°.
- The clump's tail side open to 14° with the shorter steps: a slow bot ends 138.8° off his mouth, Tail Lash starts at
  139°. 11° keeps it at 135.8°.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm. 15: Death Grip, the
druids' shift and the cooldown hold. **432 c** (`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him.

**Open questions**

1. On heroic a tank with full health dies to two or three hits within 2-4 s. In 5 of the 7 first tank deaths inside, all
   his own cooldowns and every other player's save for him had already been used, so only healing could have kept him
   alive. HoTs were on him, but the healers were casting on the raid, which stood at 75-91%. Other bosses of this fork
   have *predictive tank healing* (`RaidPredictiveHealing.h`): one or two healers start big heals on the tank before the
   next hits land. Should Halion's tanks get it on heroic? Yes: the tanks should live longer, the raid gets less
   healing. No: the tanks' lives rest on the earlier cooldowns alone. **Recommended: yes**, for the tank in each realm.

**Figures still open.** The marker's facing against its arms, how far Combustion throws.

## Round 2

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
